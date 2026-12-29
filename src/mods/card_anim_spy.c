#include "global.h"
#include "mods.h"
#include "card.h"
#include "duel.h"
#include "gba/syscall.h"
#include "constants/music_ids.h"
#include "mini_card.h"
#include "ui_mods.h"
#include "card_anim.h"
#include "card_anim_spy_frames.h"

/*
 * The Inexperienced Spy: the other hand is turned face up. The spy pops out of
 * the card, the board slides to the hand, he looks along it and each card flips
 * over as his light reaches it; he tips his hat and slips back into the card.
 * Against the player the hand is the one at the bottom. See
 * tools/mods/gen_spy_frames.py.
 */

#define FIGURE_TILE CARD_ANIM_TILE(0, 0)
#define TILE_LIGHT(k) CARD_ANIM_TILE(12, (k) * 4)

#define ID_LIGHT 0
#define ID_CARDS 1 /* and the four after it */
#define ID_FIGURE 6
#define SPRITES_USED 10

#define MTX_FIGURE 0
#define MTX_LIGHT 1
#define MTX_CARDS 2

#define PAL CARD_ANIM_PAL_A

#define PLAYER_ROW 4
#define HAND_SLOT (PLAYER_ROW * MAX_ZONES_IN_ROW)
/* the board's offset that shows the other player's hand (ui_mods.h) */
#define THEIR_HAND_VOFS 16

#define AT_PAN 14
#define PAN_TICKS 18
#define AT_LOOK (AT_PAN + PAN_TICKS + 4)
#define CARD_TICKS 8 /* from one card to the next */
#define FLIP_TICKS 10
#define AT_FLASH (AT_LOOK + MAX_ZONES_IN_ROW * CARD_TICKS + 4)
#define AT_TIP (AT_FLASH + 10)
#define AT_LEAVE (AT_TIP + 12)
#define LEAVE_TICKS 18
#define AT_END (AT_LEAVE + LEAVE_TICKS + 6)

void PlayMusic(int);
extern u16 gMiniCardTileOffsets[];

struct Reading {
  u16 taken[MAX_ZONES_IN_ROW]; /* the player's own hand sprites */
  u8 theirs;                   /* the hand read is the one above the board */
  u8 held;                     /* bit per column that has a card */
};

/* The card shown in a column of the hand being read. */
static struct DuelCard *Read(u8 theirs, u8 column) {
  if (theirs)
    return gTurnHands[INACTIVE_DUELIST][MAX_ZONES_IN_ROW - 1 - column];
  return gFixedZones[PLAYER_ROW][column];
}

/* Draws one side of a card into the buffer of a hand slot's sprite. */
static void Draw(struct DuelCard *card, u8 column, u8 faceUp) {
  u8 *tiles = gBgVram.cbb4 +
              gMiniCardTileOffsets[HAND_SLOT + column] * TILE_SIZE_4BPP;

  if (faceUp) {
    CopyMiniCardTiles(tiles, card->id);
    CopyFieldMiniCardAttributeIconTile(tiles, card->id);
    CopyFieldMiniCardNumTributesTile(tiles, card->id);
    CopyMiniCardAtkOverlayTiles(tiles, card);
    CopyMiniCardDefOverlayTiles(tiles, card);
  }
  else
    CopyFaceDownCardTiles(tiles);
}

void CardAnim_PrepareSpy(const struct CardAnimContext *ctx) {
  struct Reading *reading = ctx->work;
  u8 i;

  CardAnim_SetPalette(PAL, gSpyPalette);
  for (i = 0; i < 2; i++)
    CardAnim_Upload(&gSpyLights[i], TILE_LIGHT(i));
  LZ77UnCompWram(gSpyFrames[SPY_AHEAD], ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, SPY_FRAME_TILES,
                      SPY_FRAME_TILES);
  reading->theirs = gTurnHands[INACTIVE_DUELIST][0] != gFixedZones[PLAYER_ROW][0];
  reading->held = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (Read(reading->theirs, i)->id != CARD_NONE)
      reading->held |= 1 << i;
}

/* The 96 pixel square frame as four sprites. */
static void Figure(s16 x, s16 y, s16 size) {
  static const s8 sParts[4][4] = {
    /* from the middle: x, y; width, height */
    {-16, -16, 64, 64},
    {32, -16, 32, 64},
    {-16, 32, 64, 32},
    {32, 32, 32, 32},
  };
  static const u16 sTiles[4] = {
    CARD_ANIM_TILE(0, 0), CARD_ANIM_TILE(8, 0),
    CARD_ANIM_TILE(0, 8), CARD_ANIM_TILE(8, 8),
  };
  u8 i;

  for (i = 0; i < 4; i++)
    CardAnim_AffineSprite(ID_FIGURE + i, x + sParts[i][0] * size / 256,
                          y + sParts[i][1] * size / 256, sParts[i][2],
                          sParts[i][3], sTiles[i], PAL, 0, MTX_FIGURE, size,
                          size, 0);
}

/* The hand is drawn as sprites of the script's own while it is read: the faces
   down first, then each turned over. */
static void Cards(u16 t, const struct Reading *reading, s16 top) {
  u8 column;

  for (column = 0; column < MAX_ZONES_IN_ROW; column++) {
    s16 k = t - (AT_LOOK + column * CARD_TICKS);
    s16 width = 256;
    s16 lift = 0;

    if (!(reading->held & (1 << column)))
      continue;
    if (k >= 0 && k < FLIP_TICKS) {
      s16 half = FLIP_TICKS / 2;

      width = k < half ? CardAnim_Mix(256, 16, k * 256 / half)
                       : CardAnim_Mix(16, 256, (k - half) * 256 / half);
      lift = CardAnim_Sin(k * 128 / FLIP_TICKS) * 5 / 256;
      if (k == half) {
        CardAnim_LoadSlot(HAND_SLOT + column);
        PlayMusic(SFX_MOVE_CURSOR);
      }
    }
    CardAnim_SlotSprite(ID_CARDS + column,
                        GetFieldCardXCoord(column, PLAYER_ROW) + 16,
                        top - lift, HAND_SLOT + column, MTX_CARDS + column,
                        width, 256);
  }
}

void CardAnim_Spy(const struct CardAnimContext *ctx) {
  struct Reading *reading = ctx->work;
  u8 theirs = reading->theirs;
  /* how far the board slides, and where the hand and the spy are then */
  s16 pan = theirs ? gBG2VOFS - THEIR_HAND_VOFS : 0;
  s16 handY;
  s16 homeY;
  u8 shown = SPY_AHEAD;
  u8 i;
  u16 t;

  if (theirs)
    handY = 0x20 - THEIR_HAND_VOFS + 16;
  else {
    handY = CardAnim_CardCenter(HAND_SLOT + 2).y;
    if (handY > 140) {
      pan = 140 - handY;
      handY = 140;
    }
  }
  homeY = handY < 80 ? 108 : handY - 70;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s32 slide = CardAnim_EaseInOut(t - AT_PAN, PAN_TICKS);
    s16 offset;
    u8 frame = SPY_AHEAD;

    if (t >= AT_LEAVE)
      slide = 256 - CardAnim_EaseInOut(t - AT_LEAVE, PAN_TICKS);
    offset = pan * slide / 256;

    if (t >= AT_TIP)
      frame = SPY_TIP;
    else if (t >= AT_FLASH)
      frame = SPY_FLASH;
    else if (t >= AT_LOOK) {
      u8 column = (t - AT_LOOK) / CARD_TICKS;

      /* his head follows the light */
      frame = column < 2 ? SPY_LEFT : column > 2 ? SPY_RIGHT : SPY_AHEAD;
    }

    CardAnim_Frame();
    CardAnim_Shake(offset);
    if (frame != shown) {
      /* a copy still waiting (a skipped frame) mustn't read half of this
         one */
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, 0, 0);
      LZ77UnCompWram(gSpyFrames[frame], ctx->large);
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, SPY_FRAME_TILES,
                          SPY_FRAME_TILES);
      shown = frame;
    }

    /* the player's own hand lends its sprites' tiles to the hand being read,
       so it comes off the screen before the board moves */
    if (t == 0) {
      CardAnim_HideCard(ctx->sourceCard);
    }
    if (t == AT_PAN) {
      for (i = 0; i < MAX_ZONES_IN_ROW; i++)
        reading->taken[i] = CardAnim_TakeCard(HAND_SLOT + i);
    }
    if (theirs && t == AT_PAN + PAN_TICKS - 6) {
      /* above the screen by now: every back, to start with */
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        Draw(Read(theirs, i), i, 0);
        CardAnim_LoadSlot(HAND_SLOT + i);
        /* the face waits in the buffer until the light gets there */
        if (reading->held & (1 << i))
          Draw(Read(theirs, i), i, 1);
      }
    }

    if (t >= (theirs ? AT_PAN + PAN_TICKS - 6 : AT_PAN) && t < AT_LEAVE + 2)
      Cards(t, reading, handY - pan + offset);
    else
      CardAnim_HideRange(ID_CARDS, MAX_ZONES_IN_ROW);

    /* the light stepping along the hand */
    if (t >= AT_LOOK - 4 && t < AT_FLASH - 4) {
      s16 k = t - AT_LOOK + 4;
      s16 column = k / CARD_TICKS;
      s16 x;

      if (column > MAX_ZONES_IN_ROW - 1)
        column = MAX_ZONES_IN_ROW - 1;
      x = GetFieldCardXCoord(column, PLAYER_ROW) + 16;
      CardAnim_AffineSprite(ID_LIGHT, x, handY, 32, 32, TILE_LIGHT((k / 3) & 1),
                            PAL, 0, MTX_LIGHT, 320, 320, k * 4);
    }
    else
      CardAnim_Hide(ID_LIGHT);

    if (t < AT_PAN + PAN_TICKS) { /* out of the card to his place */
      s32 along = CardAnim_EaseOut(t - 4, AT_PAN + PAN_TICKS - 4);

      if (t < 4)
        CardAnim_HideRange(ID_FIGURE, 4);
      else
        Figure(CardAnim_Mix(ctx->source.x, 120, along),
               CardAnim_Mix(ctx->source.y, homeY, along) -
                 CardAnim_Sin(along / 2) * 24 / 256,
               CardAnim_Mix(48, 256, along));
    }
    else if (t < AT_LEAVE) /* he bobs, rubbing his hands */
      Figure(120, homeY + ((t / 8) & 1), 256);
    else if (t < AT_LEAVE + LEAVE_TICKS) {
      s32 along = CardAnim_EaseInOut(t - AT_LEAVE, LEAVE_TICKS);

      Figure(CardAnim_Mix(120, ctx->source.x, along),
             CardAnim_Mix(homeY, ctx->source.y, along),
             CardAnim_Mix(256, 32, along));
    }
    else
      CardAnim_HideRange(ID_FIGURE, 4);

    if (t == AT_FLASH)
      PlayMusic(SFX_ATTACK_SUCCESSFUL);

    if (t <= 16)
      CardAnim_TintApart(CARD_ANIM_RGB(4, 0, 3), CardAnim_Lerp(9, 11, t, 16),
                         CardAnim_Lerp(9, 2, t, 16));
    else if (t >= AT_LEAVE && t <= AT_END - 2)
      CardAnim_TintApart(CARD_ANIM_RGB(1, 5, 8),
                         CardAnim_Lerp(11, 9, t - AT_LEAVE, AT_END - 2 - AT_LEAVE),
                         CardAnim_Lerp(2, 9, t - AT_LEAVE, AT_END - 2 - AT_LEAVE));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
  /* the hand slots' tiles and sprites go back as they were */
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    CardAnim_ReturnCard(HAND_SLOT + i, reading->taken[i], 0);
  if (theirs) {
    RefreshAllFieldMiniCardsAndOam();
    CardAnim_RevealBoard();
  }
}
