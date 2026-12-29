#include "global.h"
#include "card.h"
#include "duel.h"
#include "gba/syscall.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_pot_frames.h"

/*
 * Pot of Greed: draw two cards. The pot is alive, and in the card game's lore
 * it bursts when the hand that reached into it comes out. It grows out of the
 * card, chuckling; a hand reaches into it and draws two cards out; its eyes
 * snap open, it cracks and shatters while the hand holds the cards clear; then
 * they drift into the hand slots they fill (the board slides down to show them)
 * and the shards fall back into the card. See tools/mods/gen_pot_frames.py.
 */

#define FIGURE_TILE CARD_ANIM_TILE(0, 0)
#define TILE_HAND CARD_ANIM_TILE(12, 0)
#define TILE_CARD CARD_ANIM_TILE(12, 8)

#define ID_CARDS 0  /* 2 */
#define ID_FIGURE 6 /* 4 */
#define ID_HAND 10  /* behind the pot, so it can reach inside */
#define SPRITES_USED 11
#define ID_HAND_OUT 2 /* in front of the shards, once it is out */

#define MTX_FIGURE 0
#define MTX_CARDS 1 /* and 2 */

#define PAL_FIGURE CARD_ANIM_PAL_A
#define PAL_HAND CARD_ANIM_PAL_B

#define CENTER_X 120
#define HOME_Y 102
#define MOUTH_X 126

#define RISE 18
#define AT_DIP 32  /* the hand goes in */
#define AT_PULL 54 /* and comes out with the cards */
#define AT_BREAK 88
#define AT_BACK 102  /* the shards start back to the card */
#define AT_THROW 108 /* the hand lets the cards go */
#define FLIGHT 24
#define AT_DRAWN (AT_THROW + 4 + FLIGHT) /* both cards have landed */
#define AT_END 150
/* a landed card stays in front of the passing shards until then */
#define AT_SETTLE (AT_END - 8)

/* the height the hand row is slid up to, so that all of a card shows */
#define HAND_ROW_Y 140

/* the hand's centre: out of sight, over the pot, inside it, holding up */
#define HAND_AWAY -34
#define HAND_OVER 28
#define HAND_IN 52
#define HAND_UP 18

void PlayMusic(int);

void CardAnim_PreparePot(const struct CardAnimContext *ctx) {
  u16 *taken = ctx->work; /* the drawn cards' sprites, until they land */
  u8 i;

  CardAnim_RevealBoard(); /* their pictures, while they are off the board */
  for (i = 0; i < ctx->drawnCount; i++)
    taken[i] = CardAnim_TakeCard(ctx->drawnCards[i]);
  CardAnim_SetPalette(PAL_FIGURE, gPotPalette);
  CardAnim_SetPalette(PAL_HAND, gPotHandPalette);
  CardAnim_Upload(&gPotHandOpen, TILE_HAND);
  CardAnim_Upload(&gPotCard, TILE_CARD);
  LZ77UnCompWram(gPotFrames[0].tiles, ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, POT_FRAME_TILES,
                      POT_FRAME_TILES);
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
                          sParts[i][3], sTiles[i], PAL_FIGURE, 0, MTX_FIGURE,
                          size, size, 0);
}

/* Goes from a to b between the ticks start and end. */
static s16 Move(u16 t, u16 start, u16 end, s16 a, s16 b) {
  return CardAnim_Mix(a, b, CardAnim_EaseInOut(t - start, end - start));
}

static void Hand(u16 t) {
  s16 x = MOUTH_X;
  s16 y;

  if (t < AT_DIP)
    y = Move(t, RISE + 4, AT_DIP - 4, HAND_AWAY, HAND_OVER);
  else if (t < AT_PULL) {
    y = Move(t, AT_DIP, AT_DIP + 10, HAND_OVER, HAND_IN);
    if (t >= AT_DIP + 10) { /* rummaging */
      x += CardAnim_Sin(t * 20) * 3 / 256;
      y += CardAnim_Sin(t * 27) * 2 / 256;
    }
  }
  else if (t < AT_THROW)
    y = Move(t, AT_PULL, AT_PULL + 14, HAND_IN, HAND_UP);
  else
    y = Move(t, AT_THROW, AT_THROW + 14, HAND_UP, HAND_AWAY);
  if (t >= AT_BREAK && t < AT_BREAK + 16) /* it flinches from the blast */
    y -= CardAnim_Sin((t - AT_BREAK) * 8) * 5 / 256;

  CardAnim_Hide(ID_HAND);
  CardAnim_Hide(ID_HAND_OUT);
  if (t >= RISE + 4 && t < AT_THROW + 14)
    CardAnim_Sprite(t < AT_BREAK ? ID_HAND : ID_HAND_OUT, x, y, 32, 64,
                    TILE_HAND, PAL_HAND, 0);
}

/* How far up the board has slid to show the hand. */
static s16 Pan(const struct CardAnimContext *ctx, u16 t) {
  s16 full = ctx->drawnCount ? ctx->drawn[0].y - HAND_ROW_Y : 0;

  if (full <= 0)
    return 0;
  if (t < AT_DRAWN + 4)
    return Move(t, AT_THROW - 6, AT_THROW + 14, 0, full);
  return Move(t, AT_DRAWN + 4, AT_END - 2, full, 0);
}

/* The two cards, from the fingers to the hand. Each turns over on the way to
   show what it is, and settles as the hand's own sprite. The other player's hand
   is off the screen, and a card with no room in the hand fades away. */
static void Cards(const struct CardAnimContext *ctx, u16 t, s16 offset,
                  u8 top) {
  const u16 *taken = ctx->work;
  u8 i;

  for (i = 0; i < 2; i++) {
    s16 start = AT_THROW + i * 4;
    s32 along = CardAnim_EaseInOut(t - start, FLIGHT);
    s16 side = i ? 1 : -1;
    u8 kept = i < ctx->drawnCount;
    s16 x = CENTER_X + side * 44;
    s16 y = top ? -8 : HAND_ROW_Y;
    s16 size = CardAnim_Mix(256, kept ? 256 : top ? 192 : 16, along);
    s16 turn = side * CardAnim_Mix(-10, 0, along) +
               CardAnim_Sin(along / 2) * side * 24 / 256;

    if (kept) {
      x = ctx->drawn[i].x;
      y = ctx->drawn[i].y + offset;
    }
    x = CardAnim_Mix(MOUTH_X + side * 5, x, along);
    y = CardAnim_Mix(HAND_UP + 17, y, along) -
        CardAnim_Sin(along / 2) * 24 / 256;

    if (t == AT_SETTLE && kept)
      CardAnim_ReturnCard(ctx->drawnCards[i], taken[i], offset);
    if (t < AT_THROW || t >= (kept ? AT_SETTLE : start + FLIGHT))
      CardAnim_Hide(ID_CARDS + i);
    else if (!kept || along < 128) {
      /* the back, turning edge on halfway if it is to be seen */
      s16 wide = kept ? size * (128 - along) / 128 : size;

      CardAnim_AffineSprite(ID_CARDS + i, x, y, 32, 32, TILE_CARD, PAL_HAND, 0,
                            MTX_CARDS + i, wide < 16 ? 16 : wide, size, turn);
    }
    else {
      s16 wide = size * (along - 128) / 128;

      CardAnim_CardSprite(ID_CARDS + i, x, y, ctx->drawnCards[i], MTX_CARDS + i,
                          wide < 16 ? 16 : wide, size, turn);
    }
  }
}

void CardAnim_Pot(const struct CardAnimContext *ctx) {
  u8 frame = 0;
  u8 held = 0; /* ticks the frame has been up */
  u8 shown = 0;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  u8 top = sy < DISPLAY_HEIGHT / 2; /* the other player's card */
  u16 t;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 x = CENTER_X;
    s16 y = HOME_Y;
    s16 size = 256;
    s16 offset = -Pan(ctx, t);

    CardAnim_Frame();
    if (t >= AT_BREAK && t < AT_BREAK + 12)
      offset += (t & 2 ? 1 : -1) * ((AT_BREAK + 15 - t) / 3);
    CardAnim_Shake(offset);
    if (t < RISE) {
      s32 along = CardAnim_EaseInOut(t, RISE);

      x = CardAnim_Mix(sx, CENTER_X, along);
      y = CardAnim_Mix(sy, HOME_Y, along);
      size = CardAnim_Mix(40, 256, along);
    }
    else if (t >= AT_PULL + 18 && t < AT_BREAK) /* it trembles as it cracks */
      x += (t & 2 ? 1 : -1) * ((t - AT_PULL - 14) / 8);
    else if (t >= AT_BREAK) {
      /* the shards burst wide, then are drawn back into the card */
      s32 along = CardAnim_EaseInOut(t - AT_BACK, AT_END - AT_BACK - 2);

      size = CardAnim_Mix(256, 352, CardAnim_EaseOut(t - AT_BREAK, 14));
      x = CardAnim_Mix(CENTER_X, sx, along);
      y = CardAnim_Mix(HOME_Y, sy + offset, along);
      size = CardAnim_Mix(size, 40, along);
    }

    /* each frame is unpacked here and copied to the sprite tiles in the next
       blank */
    if (t > RISE && frame < POT_FRAMES - 1 && ++held >= gPotFrames[frame].ticks) {
      frame++;
      held = 0;
    }
    if (frame != shown) {
      /* a copy still waiting (a skipped frame) mustn't read half of this one */
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, 0, 0);
      LZ77UnCompWram(gPotFrames[frame].tiles, ctx->large);
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, POT_FRAME_TILES,
                          POT_FRAME_TILES);
      shown = frame;
    }
    if (t >= AT_END - 3)
      CardAnim_HideRange(ID_FIGURE, 4);
    else
      Figure(x, y, size);

    /* swapped while the fingers are out of sight inside the pot */
    if (t == AT_PULL - 1)
      CardAnim_Upload(&gPotHandHold, TILE_HAND);
    if (t == AT_THROW)
      CardAnim_Upload(&gPotHandOpen, TILE_HAND);
    Hand(t);
    Cards(ctx, t, offset, top);

    if (t == AT_PULL)
      PlayMusic(SFX_TRIBUTE);
    if (t == AT_BREAK)
      PlayMusic(SFX_ATTACK_EXPLOSION_1);
    if (t == AT_DRAWN) {
      CardAnim_RevealBoard();
      PlayMusic(SFX_ATTACK_SUCCESSFUL);
    }
    if (t >= AT_BREAK && t < AT_BREAK + 8)
      CardAnim_TintBoard(CARD_ANIM_RGB(24, 31, 18),
                         CardAnim_Lerp(14, 0, t - AT_BREAK, 8));
    else if (t >= AT_BREAK + 8 && t <= AT_BREAK + 20)
      CardAnim_TintBoard(CARD_ANIM_RGB(1, 3, 8),
                         CardAnim_Lerp(0, 9, t - AT_BREAK - 8, 12));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
