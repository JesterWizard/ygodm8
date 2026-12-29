#include "global.h"
#include "card.h"
#include "duel.h"
#include "gba/syscall.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_hole_frames.h"

/*
 * Dark Hole: every monster on the field is destroyed. The card's picture grows
 * out of its slot into a turning whirl, its disc opens like an eye, and one
 * after another the monsters are torn out of their slots, wound round it and
 * drawn out thin into its heart, which watches each of them go. It snaps shut,
 * falls back into the card and swallows that too. God cards stay where they
 * are. See tools/mods/gen_hole_frames.py.
 */

#define FIGURE_TILE CARD_ANIM_TILE(0, 0)
#define TILE_HEART CARD_ANIM_TILE(12, 0)

#define ID_HEART 0 /* the cards pass behind it */
#define ID_CARDS 1 /* one to a monster */
#define ID_FIGURE 40
#define SPRITES_USED 44

#define MTX_FIGURE 0
#define MTX_CARDS 1 /* one to a monster, then the card itself */

#define PAL CARD_ANIM_PAL_A
#define CENTER_X 120
#define FULL 340 /* the whirl's size at its widest; 256 is 96 pixels */
/* monsters: two rows */
#define MAX_PULLED (2 * MAX_ZONES_IN_ROW)

#define RISE 18
#define AT_OPEN 18
#define OPEN_TICKS 3
#define AT_PULL 34
#define FLIGHT 34    /* a monster's way in */
#define SPREAD 36    /* from the first monster leaving to the last */
#define TWIST 170    /* how far round it goes on the way; 256 is a turn */

void PlayMusic(int);

struct Pulled {
  u8 card;
  u8 angle; /* from the middle of the whirl; 256 is a turn */
  s16 radius;
  s16 facing; /* how the card lay in its slot */
};

void CardAnim_PrepareHole(const struct CardAnimContext *ctx) {
  CardAnim_SetPalette(PAL, gHolePalette);
  CardAnim_Upload(&gHoleHeart, TILE_HEART);
  LZ77UnCompWram(gHoleFrames[0], ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, HOLE_FRAME_TILES,
                      HOLE_FRAME_TILES);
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

/* Where each monster lies from the middle, the nearest first. */
static u8 Survey(const struct CardAnimContext *ctx, s16 cy,
                 struct Pulled *pulled) {
  u8 n = 0;
  u8 i;

  for (i = 0; i < ctx->goneCount && n < MAX_PULLED; i++) {
    struct CardAnimPoint point = CardAnim_CardCenter(ctx->gone[i]);
    s16 dx = point.x - CENTER_X;
    s16 dy = point.y - cy;
    struct Pulled one;
    u16 angle;
    u8 at;

    one.card = ctx->gone[i];
    one.angle = 0;
    one.radius = 0;
    one.facing = CardAnim_CardAngle(one.card);
    for (angle = 0; angle < 256; angle += 2) {
      s16 along = (CardAnim_Cos(angle) * dx + CardAnim_Sin(angle) * dy) / 256;

      if (along > one.radius) {
        one.radius = along;
        one.angle = angle;
      }
    }
    for (at = n++; at > 0 && pulled[at - 1].radius > one.radius; at--)
      pulled[at] = pulled[at - 1];
    pulled[at] = one;
  }
  return n;
}

/* A monster k ticks into being drawn in: slowly out of its slot, then faster,
   turning its length toward the middle and drawn out thin. */
static void Pull(u8 i, const struct Pulled *one, s16 k, s16 cy) {
  s32 p = k * 256 / FLIGHT;
  s32 gone = p * p / 256;
  s16 radius = one->radius - one->radius * gone / 256;
  u8 angle = one->angle + TWIST * gone / 256;
  s16 lean = (s8)(angle - 64 - one->facing);
  s32 blend = CardAnim_EaseInOut(k, FLIGHT / 2);
  s16 wide;
  s16 tall;

  if (gone < 150) {
    wide = CardAnim_Mix(256, 150, gone * 256 / 150);
    tall = CardAnim_Mix(256, 400, gone * 256 / 150);
  }
  else {
    wide = CardAnim_Mix(150, 24, (gone - 150) * 256 / 106);
    tall = CardAnim_Mix(400, 72, (gone - 150) * 256 / 106);
  }
  CardAnim_CardSprite(ID_CARDS + i,
                      CENTER_X + CardAnim_Cos(angle) * radius / 256,
                      cy + CardAnim_Sin(angle) * radius / 256, one->card,
                      MTX_CARDS + i, wide, tall,
                      one->facing + lean * blend / 256);
}

void CardAnim_Hole(const struct CardAnimContext *ctx) {
  struct Pulled pulled[MAX_PULLED];
  u8 frame = 0;
  u8 shown = 0;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  /* between the two rows of monsters */
  s16 cy = (CardAnim_CardCenter(MAX_ZONES_IN_ROW).y +
            CardAnim_CardCenter(2 * MAX_ZONES_IN_ROW).y) / 2;
  u8 count = Survey(ctx, cy, pulled);
  u8 stagger = count > 1 ? SPREAD / (count - 1) : 0;
  u16 atShut;
  u16 atSwallow;
  u16 t;
  u8 i;

  if (stagger > 10)
    stagger = 10;
  atShut = AT_PULL + (count ? stagger * (count - 1) : 0) + FLIGHT + 2;
  atSwallow = atShut + 24;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < atSwallow + 18; t++) {
    s16 x = CENTER_X;
    s16 y = cy;
    s16 size = FULL;
    s16 lookX = 0;
    s16 lookY = 0;

    CardAnim_Frame();
    CardAnim_Shake(t >= atShut + 8 && t < atShut + 20
                     ? (t & 2 ? 1 : -1) * ((atShut + 23 - t) / 4)
                     : 0);

    if (t < RISE) {
      s32 along = CardAnim_EaseInOut(t, RISE);

      x = CardAnim_Mix(sx, CENTER_X, along);
      y = CardAnim_Mix(sy, cy, along);
      size = CardAnim_Mix(40, FULL, along);
    }
    else if (t >= atShut + 8) {
      s32 along = CardAnim_EaseInOut(t - atShut - 8, 16);

      x = CardAnim_Mix(CENTER_X, sx, along);
      y = CardAnim_Mix(cy, sy, along);
      size = CardAnim_Mix(FULL, 24, along);
    }
    else /* it breathes, and swells as it feeds */
      size += CardAnim_Sin(t * 7) * 10 / 256;

    if (t >= atShut) {
      s16 open = HOLE_OPEN - 1 - (t - atShut) / 2;

      frame = open > 0 ? open : 0;
    }
    else if (t >= AT_OPEN + HOLE_OPEN * OPEN_TICKS)
      frame = HOLE_OPEN + (t / 2) % HOLE_TURN;
    else if (t >= AT_OPEN)
      frame = (t - AT_OPEN) / OPEN_TICKS;
    if (frame != shown) {
      /* a copy still waiting (a skipped frame) mustn't read half of this one */
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, 0, 0);
      LZ77UnCompWram(gHoleFrames[frame], ctx->large);
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, HOLE_FRAME_TILES,
                          HOLE_FRAME_TILES);
      shown = frame;
    }
    if (t >= atSwallow)
      CardAnim_HideRange(ID_FIGURE, 4);
    else
      Figure(x, y, size);

    for (i = 0; i < count; i++) {
      s16 k = t - (AT_PULL + i * stagger);

      if (k == 0) {
        CardAnim_HideCard(pulled[i].card);
        PlayMusic(SFX_DESTROY_CARD);
      }
      if (k >= 0 && k < FLIGHT) {
        Pull(i, &pulled[i], k, cy);
        /* the heart turns to the newest to leave */
        lookX = CardAnim_Cos(pulled[i].angle + TWIST * k * k / FLIGHT / FLIGHT) * 5 / 256;
        lookY = CardAnim_Sin(pulled[i].angle + TWIST * k * k / FLIGHT / FLIGHT) * 4 / 256;
      }
      else
        CardAnim_Hide(ID_CARDS + i);
    }

    if (t >= AT_OPEN + HOLE_OPEN * OPEN_TICKS - 4 && t < atShut)
      CardAnim_Sprite(ID_HEART, x + 3 * size / 256 + lookX,
                      y - 4 * size / 256 + lookY, 16, 16, TILE_HEART, PAL, 0);
    else
      CardAnim_Hide(ID_HEART);

    /* last, the card goes into the point the whirl left */
    if (t >= atSwallow && t < atSwallow + 14) {
      s16 k = t - atSwallow;
      s16 scale = CardAnim_Mix(256, 16, CardAnim_EaseInOut(k, 14));

      if (k == 0) {
        CardAnim_HideCard(ctx->sourceCard);
        PlayMusic(SFX_DESTROY_CARD);
      }
      CardAnim_CardSprite(ID_CARDS + count, sx, sy, ctx->sourceCard,
                          MTX_CARDS + count, scale, scale, k * k);
    }
    else if (t >= atSwallow + 14)
      CardAnim_Hide(ID_CARDS + count);

    if (t == atShut + 8)
      PlayMusic(SFX_ATTACK_EXPLOSION_1);
    if (t == atSwallow + 14)
      CardAnim_RevealBoard();

    /* the night the streaks are painted on */
    if (t >= AT_OPEN && t <= AT_PULL)
      CardAnim_TintBoard(CARD_ANIM_RGB(1, 3, 6),
                         CardAnim_Lerp(9, 7, t - AT_OPEN, AT_PULL - AT_OPEN));
    else if (t >= atShut + 8 && t <= atShut + 16)
      CardAnim_TintBoard(CARD_ANIM_RGB(22, 31, 31),
                         CardAnim_Lerp(12, 0, t - atShut - 8, 8));
    else if (t >= atShut + 18 && t <= atShut + 28)
      CardAnim_TintBoard(CARD_ANIM_RGB(1, 5, 8),
                         CardAnim_Lerp(0, 9, t - atShut - 18, 10));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
