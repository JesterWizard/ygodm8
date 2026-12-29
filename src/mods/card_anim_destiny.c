#include "global.h"
#include "card.h"
#include "duel.h"
#include "gba/syscall.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_destiny_frames.h"

/*
 * Final Destiny: every card on the board and in the hands is destroyed. The
 * board goes dark; the card leaves its slot, turns to a point of light and
 * falls. It goes off in a white flash and the mushroom cloud from its art goes
 * up. A ring of fire races out and throws every card it reaches, the camera
 * following to the hand and then to the far side; the cloud comes apart into
 * smoke and embers. God cards are untouched.
 * See tools/mods/gen_destiny_frames.py.
 */

#define FIGURE_TILE CARD_ANIM_TILE(0, 0)
#define TILE_PUFF(k) CARD_ANIM_TILE(12, (k) * 4)

#define ID_PUFFS 0  /* the ring, and afterwards the embers */
#define PUFFS 16
#define ID_CARDS 16 /* one to a card thrown */
#define ID_BOMB 41  /* the card itself on its way up */
#define ID_FIGURE 44
#define SPRITES_USED 48

#define MTX_FIGURE 0
#define MTX_CARDS 1 /* shared out among the cards */
#define CARD_MATRICES 22
#define MTX_BOMB 23

#define PAL CARD_ANIM_PAL_A

#define CENTER_X 120
/* where the column meets the ground, and the ring starts */
#define FOOT_X 120
#define FOOT_Y 104
#define SIZE_REST 288
/* the frame's ground is 36 pixels under its middle */
#define GROUND_BELOW(size) (36 * (size) / 256)

#define AT_DROP 12   /* the card is a point of light, and falls */
#define AT_BLAST 18
#define RISE_TICKS 3
#define AT_ROLL (AT_BLAST + 6 + DESTINY_RISE_FRAMES * RISE_TICKS)
#define AT_WAVE 32 /* once the cloud is up */
#define WAVE_SPEED 6 /* pixels a tick, across */
#define AT_TO_HAND (AT_WAVE + 4)
#define AT_TO_FAR (AT_WAVE + 24)
#define AT_HOME (AT_WAVE + 44)
#define PAN_TICKS 10
#define AT_FADE (AT_HOME + 6)
#define FADE_TICKS 5
#define AT_END (AT_FADE + DESTINY_FADE_FRAMES * FADE_TICKS + 14)
#define THROW_TICKS 22

void PlayMusic(int);

void CardAnim_PrepareDestiny(const struct CardAnimContext *ctx) {
  u8 i;

  CardAnim_SetPalette(PAL, gDestinyPalette);
  for (i = 0; i < 3; i++)
    CardAnim_Upload(&gDestinySprites[i], TILE_PUFF(i));
  LZ77UnCompWram(gDestinyFrames[0], ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, DESTINY_FRAME_TILES,
                      DESTINY_FRAME_TILES);
}

/* The 96 pixel square frame as four sprites. */
static void Figure(s16 x, s16 y, s16 size, u8 flags) {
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
                          sParts[i][3], sTiles[i], PAL, flags, MTX_FIGURE,
                          size, size, 0);
}

static s16 Move(u16 t, u16 start, s16 a, s16 b) {
  return CardAnim_Mix(a, b, CardAnim_EaseInOut(t - start, PAN_TICKS));
}

/* The board slides to show the hand as the ring reaches it, then the far side. */
static s16 Camera(u16 t, s16 toHand, s16 toFar) {
  if (t < AT_TO_FAR)
    return Move(t, AT_TO_HAND, 0, -toHand);
  if (t < AT_HOME)
    return Move(t, AT_TO_FAR, -toHand, toFar);
  return Move(t, AT_HOME, toFar, 0);
}

/* The tick the ring reaches a point; it is wider than it is tall. */
static u16 ReachTick(struct CardAnimPoint point) {
  s16 dx = point.x - FOOT_X;
  s16 dy = (point.y - FOOT_Y) * 3 / 2;

  if (dx < 0)
    dx = -dx;
  if (dy < 0)
    dy = -dy;
  return AT_WAVE + (dx > dy ? dx + dy / 2 : dy + dx / 2) / WAVE_SPEED;
}

/* A card the ring has taken: flung up and away from the blast, tumbling. */
static void Throw(u8 i, u8 card, s16 since, s16 offset) {
  struct CardAnimPoint from = CardAnim_CardCenter(card);
  s16 dx = from.x - FOOT_X;
  s16 dy = from.y - FOOT_Y;
  s32 along = CardAnim_EaseOut(since, THROW_TICKS);
  s16 size = CardAnim_Mix(288, 48, since * 256 / THROW_TICKS);

  if (since < 0 || since >= THROW_TICKS) {
    CardAnim_Hide(ID_CARDS + i);
    return;
  }
  CardAnim_CardSprite(ID_CARDS + i, from.x + dx * along / 384,
                      from.y + offset + (dy / 3 - 34) * along / 256, card,
                      MTX_CARDS + i % CARD_MATRICES, size, size,
                      CardAnim_CardAngle(card) +
                        (dx < 0 ? -1 : 1) * since * 9);
}

/* A wall of fire running out over the ground: the puffs grow as they go, so
   they stay joined. */
/* A wall of fire running out over the ground. The puffs aren't scaled: more
   stretched sprites than this on a line and the hardware drops parts of the
   cloud. */
static void Wave(u16 t, s16 offset) {
  s16 r = (t - AT_WAVE) * WAVE_SPEED + 40;
  u8 i;

  for (i = 0; i < PUFFS; i++) {
    u8 angle = i * 256 / PUFFS + t;

    if (t < AT_WAVE || r > 176)
      CardAnim_Hide(ID_PUFFS + i);
    else
      CardAnim_Sprite(ID_PUFFS + i, FOOT_X + CardAnim_Cos(angle) * r / 256,
                      FOOT_Y + offset + CardAnim_Sin(angle) * r / 448, 32, 32,
                      TILE_PUFF((i + t / 3) % 3), PAL,
                      r > 104 ? CARD_ANIM_BLEND : 0);
  }
}

/* Sparks drifting up as the smoke goes. */
static void Embers(s16 since) {
  u8 i;

  for (i = 0; i < PUFFS; i++) {
    s16 k = since - (i * 5) % 14;
    s16 size = 56 - k;

    if (k < 0 || k >= 30) {
      CardAnim_Hide(ID_PUFFS + i);
      continue;
    }
    CardAnim_AffineSprite(ID_PUFFS + i,
                          FOOT_X + ((i * 37) % 112 - 56) +
                            CardAnim_Sin(k * 6 + i * 40) * 4 / 256,
                          30 + (i * 23) % 76 - k * (1 + i % 2), 32, 32,
                          TILE_PUFF(i % 3), PAL,
                          k > 18 ? CARD_ANIM_BLEND : 0, MTX_CARDS + i, size,
                          size, 0);
  }
}

static u8 FrameAt(u16 t) {
  if (t >= AT_FADE) {
    u16 n = (t - AT_FADE) / FADE_TICKS;

    return DESTINY_FADE +
           (n < DESTINY_FADE_FRAMES ? n : DESTINY_FADE_FRAMES - 1);
  }
  if (t >= AT_ROLL)
    return DESTINY_ROLL + (t - AT_ROLL) / 3 % DESTINY_ROLL_FRAMES;
  if (t >= AT_BLAST + 6)
    return DESTINY_RISE + (t - AT_BLAST - 6) / RISE_TICKS;
  if (t >= AT_BLAST)
    return DESTINY_IGNITE + (t - AT_BLAST) / 3;
  return 0;
}

/* The light goes out of the board, flashes, turns red and comes back. */
static void Sky(u16 t) {
  if (t <= AT_BLAST - 1)
    CardAnim_TintApart(CARD_ANIM_RGB(2, 0, 2), CardAnim_Lerp(9, 13, t, AT_BLAST),
                       CardAnim_Lerp(9, 4, t, AT_BLAST));
  else if (t <= AT_BLAST + 8)
    CardAnim_TintBoard(CARD_ANIM_RGB(31, 29, 22),
                       CardAnim_Lerp(16, 2, t - AT_BLAST, 8));
  else if (t <= AT_BLAST + 16)
    CardAnim_TintApart(CARD_ANIM_RGB(4, 0, 2),
                       CardAnim_Lerp(2, 12, t - AT_BLAST - 8, 8), 3);
  else if (t >= AT_FADE && t <= AT_END - 2) {
    u16 n = t - AT_FADE;
    u16 total = AT_END - 2 - AT_FADE;

    CardAnim_TintBoard(CARD_ANIM_RGB(CardAnim_Lerp(4, 1, n, total),
                                     CardAnim_Lerp(0, 5, n, total),
                                     CardAnim_Lerp(2, 8, n, total)),
                       CardAnim_Lerp(12, 9, n, total));
  }
}

void CardAnim_Destiny(const struct CardAnimContext *ctx) {
  u8 shown = 0;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  s16 toHand = CardAnim_CardCenter(4 * MAX_ZONES_IN_ROW).y - 136;
  s16 toFar = 28 - CardAnim_CardCenter(0).y;
  u16 t;
  u8 i;

  if (toHand < 0)
    toHand = 0;
  if (toFar < 0)
    toFar = 0;
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 offset = Camera(t, toHand, toFar);
    s16 shake = 0;

    CardAnim_Frame();
    if (t >= AT_BLAST && t < AT_BLAST + 27)
      shake = (t & 2 ? 1 : -1) * ((AT_BLAST + 30 - t) / 5);
    CardAnim_Shake(offset + shake);
    Sky(t);

    /* the card leaves its slot, up over the middle */
    if (t == 0)
      CardAnim_HideCard(ctx->sourceCard);
    if (t < AT_DROP) {
      s32 along = CardAnim_EaseOut(t, AT_DROP);
      s16 size = CardAnim_Mix(256, 96, along);

      CardAnim_CardSprite(ID_BOMB, CardAnim_Mix(sx, CENTER_X, along),
                          CardAnim_Mix(sy, 40, along), ctx->sourceCard,
                          MTX_BOMB, size, size,
                          CardAnim_Mix(0, 512, along));
      CardAnim_HideRange(ID_FIGURE, 4);
    }
    else {
      u8 frame = FrameAt(t);

      CardAnim_Hide(ID_BOMB);
      if (frame != shown) {
        /* a copy still waiting (a skipped frame) mustn't read half of this
           one */
        CardAnim_QueueTiles(ctx->large, FIGURE_TILE, 0, 0);
        LZ77UnCompWram(gDestinyFrames[frame], ctx->large);
        CardAnim_QueueTiles(ctx->large, FIGURE_TILE, DESTINY_FRAME_TILES,
                            DESTINY_FRAME_TILES);
        shown = frame;
      }
      if (t < AT_BLAST) { /* the point of light falling */
        s32 along = (t - AT_DROP) * (t - AT_DROP) * 256 /
                    ((AT_BLAST - AT_DROP) * (AT_BLAST - AT_DROP));

        Figure(CENTER_X, CardAnim_Mix(40, FOOT_Y - 4, along), 128, 0);
      }
      else if (t < AT_END - 12) {
        /* it bursts out too large and settles */
        s16 size = t < AT_BLAST + 12
                     ? CardAnim_Mix(352, SIZE_REST,
                                    CardAnim_EaseOut(t - AT_BLAST, 12))
                     : SIZE_REST;

        Figure(CENTER_X, FOOT_Y - GROUND_BELOW(size), size,
               t >= AT_FADE + FADE_TICKS ? CARD_ANIM_BLEND : 0);
      }
      else
        CardAnim_HideRange(ID_FIGURE, 4);
    }

    if (t >= AT_FADE)
      Embers(t - AT_FADE);
    else
      Wave(t, offset);

    for (i = 0; i < ctx->goneCount; i++) {
      u8 card = ctx->gone[i];
      u16 reach = ReachTick(CardAnim_CardCenter(card));

      /* the hand and the far row wait for the camera */
      if (card >= 4 * MAX_ZONES_IN_ROW && reach < AT_TO_HAND + PAN_TICKS - 2)
        reach = AT_TO_HAND + PAN_TICKS - 2;
      if (card < MAX_ZONES_IN_ROW && reach < AT_TO_FAR + PAN_TICKS)
        reach = AT_TO_FAR + PAN_TICKS;
      if (t == reach) {
        CardAnim_HideCard(card);
        PlayMusic(SFX_DESTROY_CARD);
      }
      Throw(i, card, t - reach, offset);
    }

    if (t == AT_BLAST)
      PlayMusic(SFX_ATTACK_EXPLOSION_1);
    if (t == AT_END - 4)
      CardAnim_RevealBoard();
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
