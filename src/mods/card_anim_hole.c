#include "global.h"
#include "card.h"
#include "duel.h"
#include "gba/syscall.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_hole_frames.h"

/*
 * Dark Hole: every monster on the field is destroyed. The board goes almost
 * black; the card flies out of its slot and becomes a knot between the rows,
 * which bursts in lightning into a slanted whirl. The monsters are torn off
 * the board, circle it, behind and in front, and fall in. It closes to a line,
 * sparks and leaves a ring that sweeps the board. God cards stay where they
 * are. See tools/mods/gen_hole_frames.py.
 */

#define FIGURE_TILE CARD_ANIM_TILE(0, 0)

#define ID_FRONT 0   /* a card passing before the whirl; one id a monster */
#define ID_FIGURE 20
#define ID_BEHIND 30 /* and behind it */
#define SPRITES_USED 41

#define MTX_FIGURE 0
#define MTX_CARDS 1 /* one to a monster, then the card itself */

#define PAL CARD_ANIM_PAL_A
#define CENTER_X 120
/* monsters: two rows */
#define MAX_PULLED (2 * MAX_ZONES_IN_ROW)

/* the whirl's slant and how flat it lies, out of 256 (gen_hole_frames.py) */
#define SLANT_COS 234
#define SLANT_SIN -104
#define FLAT 154

#define AT_BORN 9    /* the card reaches the middle */
#define SEED_TICKS 4
#define AT_BURST (AT_BORN + 2 * SEED_TICKS)
#define BURST_TICKS 3
#define AT_LOOP (AT_BURST + HOLE_BURST * BURST_TICKS)
#define AT_PULL (AT_BURST + 3)
#define FLIGHT 36    /* a monster's way in */
#define SPREAD 8     /* from the first monster leaving to the last */
#define TWIST 288    /* how far round it goes; 256 is a turn */

void PlayMusic(int);

struct Pulled {
  u8 card;
  u8 angle;   /* on the whirl's plane; 256 is a turn */
  s16 radius;
  s16 facing; /* how the card lay in its slot */
};

void CardAnim_PrepareHole(const struct CardAnimContext *ctx) {
  CardAnim_SetPalette(PAL, gHolePalette);
  LZ77UnCompWram(gHoleFrames[0], ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, HOLE_FRAME_TILES,
                      HOLE_FRAME_TILES);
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
                          sParts[i][3], sTiles[i], PAL, flags, MTX_FIGURE, size,
                          size, 0);
}

/* A point of the whirl's plane on the screen, from its middle. */
static void OnScreen(s16 radius, u8 angle, s16 *x, s16 *y) {
  s32 u = CardAnim_Cos(angle) * radius / 256;
  s32 v = CardAnim_Sin(angle) * radius / 256 * FLAT / 256;

  *x = (u * SLANT_COS - v * SLANT_SIN) / 256;
  *y = (u * SLANT_SIN + v * SLANT_COS) / 256;
}

/* Where each monster lies on the whirl's plane. */
static u8 Survey(const struct CardAnimContext *ctx, s16 cy,
                 struct Pulled *pulled) {
  u8 n = 0;
  u8 i;

  for (i = 0; i < ctx->goneCount && n < MAX_PULLED; i++) {
    struct CardAnimPoint point = CardAnim_CardCenter(ctx->gone[i]);
    s32 dx = point.x - CENTER_X;
    s32 dy = point.y - cy;
    s32 u = (dx * SLANT_COS + dy * SLANT_SIN) / 256;
    s32 v = (-dx * SLANT_SIN + dy * SLANT_COS) / FLAT;
    struct Pulled *one = &pulled[n++];
    u16 angle;

    one->card = ctx->gone[i];
    one->angle = 0;
    one->radius = 0;
    one->facing = CardAnim_CardAngle(one->card);
    for (angle = 0; angle < 256; angle += 2) {
      s16 along = (CardAnim_Cos(angle) * u + CardAnim_Sin(angle) * v) / 256;

      if (along > one->radius) {
        one->radius = along;
        one->angle = angle;
      }
    }
  }
  return n;
}

/* A monster k ticks after it is torn off: it swings out on to the whirl, goes
   round with it ever faster and shrinks into the middle. */
static void Pull(u8 i, const struct Pulled *one, s16 k, s16 cy) {
  s32 p = k * 256 / FLIGHT;
  s32 gone = p * p / 256;
  /* first in to the rim of the whirl, then down it */
  s16 rim = one->radius < 60 ? one->radius : 60;
  s16 radius = p < 64 ? CardAnim_Mix(one->radius, rim, CardAnim_EaseOut(p, 64))
                      : rim - rim * (p - 64) * (p - 64) / (192 * 192);
  u8 angle = one->angle + TWIST * (p + gone) / 512;
  s16 size = CardAnim_Mix(256, 40, gone);
  s16 turn = one->facing + k * k / 10;
  u8 behind = CardAnim_Sin(angle) < 0 && k > 6;
  s16 x;
  s16 y;

  OnScreen(radius, angle, &x, &y);
  CardAnim_Hide((behind ? ID_FRONT : ID_BEHIND) + i);
  CardAnim_CardSprite((behind ? ID_BEHIND : ID_FRONT) + i, CENTER_X + x,
                      cy + y, one->card, MTX_CARDS + i, size, size, turn);
}

static u8 FrameAt(u16 t, u16 atClose) {
  if (t >= atClose + 11)
    return HOLE_RING;
  if (t >= atClose + 6)
    return HOLE_SPARK;
  if (t >= atClose)
    return HOLE_COLLAPSE + (t - atClose) / 3;
  if (t >= AT_LOOP)
    return HOLE_SEED + HOLE_BURST + (t / 2) % HOLE_LOOP;
  if (t >= AT_BURST)
    return HOLE_SEED + (t - AT_BURST) / BURST_TICKS;
  return t >= AT_BORN + SEED_TICKS;
}

void CardAnim_Hole(const struct CardAnimContext *ctx) {
  struct Pulled pulled[MAX_PULLED];
  u8 shown = 0;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  /* between the two rows of monsters */
  s16 cy = (CardAnim_CardCenter(MAX_ZONES_IN_ROW).y +
            CardAnim_CardCenter(2 * MAX_ZONES_IN_ROW).y) / 2;
  u8 count = Survey(ctx, cy, pulled);
  u8 stagger = count > 1 ? SPREAD / (count - 1) : 0;
  u16 atClose;
  u16 atRing;
  u16 t;
  u8 i;

  if (stagger > 4)
    stagger = 4;
  atClose = AT_PULL + (count ? stagger * (count - 1) : 0) + FLIGHT + 2;
  atRing = atClose + 11;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < atRing + 18; t++) {
    CardAnim_Frame();
    CardAnim_Shake(t >= AT_BURST && t < AT_BURST + 12
                     ? (t & 2 ? 1 : -1) * ((AT_BURST + 15 - t) / 4)
                     : 0);

    /* the card leaves its slot and spins away into the middle */
    if (t == 0)
      CardAnim_HideCard(ctx->sourceCard);
    if (t < AT_BORN + 2) {
      s32 along = CardAnim_EaseInOut(t, AT_BORN + 2);

      CardAnim_CardSprite(ID_FRONT + count, CardAnim_Mix(sx, CENTER_X, along),
                          CardAnim_Mix(sy, cy, along), ctx->sourceCard,
                          MTX_CARDS + count, CardAnim_Mix(256, 40, along),
                          CardAnim_Mix(256, 40, along),
                          CardAnim_Mix(0, 256, along));
    }
    else
      CardAnim_Hide(ID_FRONT + count);

    if (t >= AT_BORN) {
      u8 frame = FrameAt(t, atClose);

      if (frame != shown) {
        /* a copy still waiting (a skipped frame) mustn't read half of this
           one */
        CardAnim_QueueTiles(ctx->large, FIGURE_TILE, 0, 0);
        LZ77UnCompWram(gHoleFrames[frame], ctx->large);
        CardAnim_QueueTiles(ctx->large, FIGURE_TILE, HOLE_FRAME_TILES,
                            HOLE_FRAME_TILES);
        shown = frame;
      }
      if (t < AT_BURST)
        Figure(CENTER_X, cy, CardAnim_Mix(64, 256, CardAnim_EaseOut(t - AT_BORN, 8)), 0);
      else if (t < AT_LOOP) /* the lightning reaches well past it */
        Figure(CENTER_X, cy, 336, 0);
      else if (t < atClose)
        Figure(CENTER_X, cy, 312, 0);
      else if (t < atRing)
        Figure(CENTER_X, cy, 256, 0);
      else if (t < atRing + 16)
        /* the ring rushes out past the board and thins away */
        Figure(CENTER_X, cy, CardAnim_Mix(48, 576, CardAnim_EaseOut(t - atRing, 18)),
               t > atRing + 7 ? CARD_ANIM_BLEND : 0);
      else
        CardAnim_HideRange(ID_FIGURE, 4);
    }
    else
      CardAnim_HideRange(ID_FIGURE, 4);

    for (i = 0; i < count; i++) {
      s16 k = t - (AT_PULL + i * stagger);

      if (k == 0) {
        CardAnim_HideCard(pulled[i].card);
        PlayMusic(SFX_DESTROY_CARD);
      }
      if (k >= 0 && k < FLIGHT)
        Pull(i, &pulled[i], k, cy);
      else if (k >= FLIGHT) {
        CardAnim_Hide(ID_FRONT + i);
        CardAnim_Hide(ID_BEHIND + i);
      }
      else /* not yet torn off: it trembles in its slot */
        CardAnim_JitterCard(pulled[i].card,
                            t >= AT_BURST ? ((t + i) & 2 ? 1 : -1) : 0);
    }

    if (t == AT_BURST)
      PlayMusic(SFX_ATTACK_EXPLOSION_1);
    if (t == atRing)
      PlayMusic(SFX_ATTACK_SUCCESSFUL);
    if (t == atRing + 12)
      CardAnim_RevealBoard();

    /* the light goes out of the board, much less out of the cards, and comes
       back behind the ring */
    if (t <= AT_BURST)
      CardAnim_TintApart(CARD_ANIM_RGB(0, 2, 3),
                         CardAnim_Lerp(9, 13, t, AT_BURST),
                         CardAnim_Lerp(9, 5, t, AT_BURST));
    else if (t >= atRing && t <= atRing + 14)
      CardAnim_TintApart(CARD_ANIM_RGB(1, 5, 8),
                         CardAnim_Lerp(13, 9, t - atRing, 14),
                         CardAnim_Lerp(5, 9, t - atRing, 14));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
