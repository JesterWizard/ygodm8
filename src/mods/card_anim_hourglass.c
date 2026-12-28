#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_hourglass.h"

/*
 * Hourglass of Life: the winged hourglass from the card art bursts out of
 * the card, flaps while its sand runs down, spins over, slams down and
 * sends its light to each of the owner's monsters before flying off.
 *
 * The character is cut into five parts of the art (two wings, the glass, the
 * moon cap and the pedestal) that move together, each with its own matrix.
 */

#define TILE_WING_L CARD_ANIM_TILE(0, 0)
#define TILE_WING_R CARD_ANIM_TILE(4, 0)
#define TILE_GLASS CARD_ANIM_TILE(8, 0)
#define TILE_TOP CARD_ANIM_TILE(12, 0)
#define TILE_BASE CARD_ANIM_TILE(12, 4)
#define TILE_RAYS CARD_ANIM_TILE(0, 8)
#define TILE_RING CARD_ANIM_TILE(4, 8)
#define TILE_SHADOW CARD_ANIM_TILE(8, 8)
#define TILE_PUFF CARD_ANIM_TILE(8, 10)
#define TILE_STAR_SMALL CARD_ANIM_TILE(10, 10)
#define TILE_STAR_BIG CARD_ANIM_TILE(12, 8)
#define TILE_FEATHER CARD_ANIM_TILE(14, 8)
#define TILE_PLUS CARD_ANIM_TILE(12, 10)

/* sprite ids, front to back */
#define ID_SPARKS 0    /* 16 */
#define ID_PUFFS 16    /* 6 */
#define ID_PLUS 22     /* 5 */
#define ID_RINGS 27    /* 5 */
#define ID_TOP 32
#define ID_BASE 33
#define ID_GLASS 34
#define ID_WING_L 35
#define ID_WING_R 36
#define ID_FEATHERS 37 /* 6 */
#define ID_BURST 43    /* the big shock wave */
#define ID_SHADOW 44
#define ID_RAYS 45

#define SPARK_COUNT 16
#define PUFFS 6
#define FEATHERS 6

/* matrices */
#define MTX_TOP 0
#define MTX_BASE 1
#define MTX_GLASS 2
#define MTX_WING_L 3
#define MTX_WING_R 4
#define MTX_SHADOW 5
#define MTX_RAYS 6
#define MTX_BURST 7
#define MTX_RINGS 8 /* 5 */
#define MTX_PLUS 13 /* 5 */

#define PAL_WINGS CARD_ANIM_PAL_A
#define PAL_BODY CARD_ANIM_PAL_B
#define PAL_FX CARD_ANIM_PAL_C

#define WHITE CARD_ANIM_RGB(31, 31, 31)
#define TEAL CARD_ANIM_RGB(1, 5, 8)

#define CENTER_X 120
#define CENTER_Y 76
#define GROUND_Y 124

void PlayMusic(int);

struct Pose {
  s16 x;    /* where the middle of the character is */
  s16 y;
  s16 sx;   /* squash and stretch */
  s16 sy;
  u8 lean;  /* turns the whole character */
  s8 flap;  /* wings: positive is up */
  s16 fold; /* wings: 256 is spread */
  s16 hop;  /* the moon cap lifts off by this much */
};

static void Reset(struct Pose *p) {
  p->x = CENTER_X;
  p->y = CENTER_Y;
  p->sx = 256;
  p->sy = 256;
  p->lean = 0;
  p->flap = 0;
  p->fold = 256;
  p->hop = 0;
}

/* ---- motion ---------------------------------------------------------- */

/* A swing of +-amount that dies away over 'total' frames. */
static s16 Spring(u16 t, u16 total, s16 amount, u8 speed) {
  s32 left;

  if (t >= total)
    return 0;
  left = (total - t) * 256 / total;
  return amount * CardAnim_Cos(t * speed) / 256 * (left * left / 256) / 256;
}

/* 0 to 256, fast at first. */
static s32 EaseOut(u16 t, u16 total) {
  s32 left = 256 - (t >= total ? 256 : t * 256 / total);

  return 256 - left * left / 256;
}

/* 0 to 256, going past the end and coming back. */
static s32 Overshoot(u16 t, u16 total) {
  s32 u = (t >= total ? 256 : t * 256 / total) - 256;
  s32 square = u * u / 256;

  return 256 + 3 * (square * u / 256) + 2 * square;
}

static s16 Mix(s16 from, s16 to, s32 amount) {
  return from + (to - from) * amount / 256;
}

/* A hop from 0 up to 'height' and down again. */
static s16 Arc(u16 t, u16 total, s16 height) {
  if (t >= total)
    return 0;
  return height * CardAnim_Sin(t * 128 / total) / 256;
}

/* ---- the character --------------------------------------------------- */

/* Puts the point ax,ay of the art (ax,ay relative to the character's middle)
   on the screen for this pose. */
static struct CardAnimPoint Place(const struct Pose *p, s16 ax, s16 ay) {
  struct CardAnimPoint point;
  s32 x = ax * p->sx / 256;
  s32 y = ay * p->sy / 256;

  point.x = p->x + (x * CardAnim_Cos(p->lean) - y * CardAnim_Sin(p->lean)) / 256;
  point.y = p->y + (x * CardAnim_Sin(p->lean) + y * CardAnim_Cos(p->lean)) / 256;
  return point;
}

/* The character's middle, in art pixels. */
#define MID_X 40
#define MID_Y 42

static void Part(const struct Pose *p, u8 id, s16 artX, s16 artY, u8 height,
                 u16 tile, u8 palette, u8 matrix) {
  struct CardAnimPoint at = Place(p, artX - MID_X, artY - MID_Y);

  CardAnim_AffineSprite(id, at.x, at.y, 32, height, tile, palette, 0, matrix,
                        p->sx, p->sy, p->lean);
}

/* A wing turns about its shoulder. side is -1 for left, 1 for right. */
static void Wing(const struct Pose *p, s8 side, u8 id, s16 artX, s16 shoulderX,
                 u16 tile, u8 matrix) {
  u8 angle = -side * p->flap;
  s32 dx = (artX - shoulderX) * p->fold / 256;
  s32 dy = 40 - 27;
  s16 x = shoulderX + (dx * CardAnim_Cos(angle) - dy * CardAnim_Sin(angle)) / 256;
  s16 y = 27 + (dx * CardAnim_Sin(angle) + dy * CardAnim_Cos(angle)) / 256;
  struct CardAnimPoint at = Place(p, x - MID_X, y - MID_Y);

  CardAnim_AffineSprite(id, at.x, at.y, 32, 64, tile, PAL_WINGS, 0, matrix,
                        p->sx * p->fold / 256, p->sy, p->lean + angle);
}

static void Character(const struct Pose *p) {
  s16 height = GROUND_Y - p->y;
  s16 size;

  Part(p, ID_TOP, 41, 16 - p->hop, 32, TILE_TOP, PAL_BODY, MTX_TOP);
  Part(p, ID_BASE, 37, 79, 32, TILE_BASE, PAL_BODY, MTX_BASE);
  Part(p, ID_GLASS, 41, 49, 64, TILE_GLASS, PAL_BODY, MTX_GLASS);
  Wing(p, -1, ID_WING_L, 17, 33, TILE_WING_L, MTX_WING_L);
  Wing(p, 1, ID_WING_R, 64, 48, TILE_WING_R, MTX_WING_R);

  /* the higher it is, the smaller its shadow */
  size = 430 - height * 3;
  if (size < 96)
    size = 96;
  if (size > 400)
    size = 400;
  CardAnim_AffineSprite(ID_SHADOW, p->x, GROUND_Y, 32, 16, TILE_SHADOW, PAL_FX,
                        CARD_ANIM_BLEND, MTX_SHADOW, size * p->sx / 256, size, 0);
}

static void HideCharacter(void) {
  CardAnim_Hide(ID_TOP);
  CardAnim_Hide(ID_BASE);
  CardAnim_Hide(ID_GLASS);
  CardAnim_Hide(ID_WING_L);
  CardAnim_Hide(ID_WING_R);
  CardAnim_Hide(ID_SHADOW);
}

/* ---- effects --------------------------------------------------------- */

static void Rays(s16 x, s16 y, s16 scale, u8 angle) {
  CardAnim_AffineSprite(ID_RAYS, x, y, 32, 32, TILE_RAYS, PAL_FX,
                        CARD_ANIM_BLEND, MTX_RAYS, scale, scale, angle);
}

static void Burst(s16 x, s16 y, u16 t, u16 total) {
  s16 scale = Mix(40, 500, EaseOut(t, total));

  if (t >= total) {
    CardAnim_Hide(ID_BURST);
    return;
  }
  CardAnim_AffineSprite(ID_BURST, x, y, 32, 32, TILE_RING, PAL_FX,
                        t > total / 2 ? CARD_ANIM_BLEND : 0, MTX_BURST, scale,
                        scale, 0);
}

static void Spark(u8 n, s16 x, s16 y, u8 big) {
  CardAnim_Sprite(ID_SPARKS + n, x, y, 16, 16,
                  big ? TILE_STAR_BIG : TILE_STAR_SMALL, PAL_FX, 0);
}

/* Sparks on a circle, flattened so it looks tilted. */
static void SparkCircle(u16 frame, s16 x, s16 y, s16 radius, u8 count, u8 speed) {
  u8 i;

  for (i = 0; i < count; i++) {
    u8 angle = i * 256 / count + frame * speed;

    Spark(i, x + radius * CardAnim_Cos(angle) / 256,
          y + radius * CardAnim_Sin(angle) / 384, (i + frame / 4) & 1);
  }
}

static void HideRange(u8 first, u8 count) {
  u8 i;

  for (i = 0; i < count; i++)
    CardAnim_Hide(first + i);
}

/* Dust clouds rolling out to both sides. */
static void Dust(s16 x, s16 y, u16 t, u16 total) {
  u8 i;

  if (t >= total) {
    HideRange(ID_PUFFS, PUFFS);
    return;
  }
  for (i = 0; i < PUFFS; i++) {
    s16 side = i & 1 ? 1 : -1;
    s16 reach = 12 + (i / 2) * 14;

    /* flicker out at the end */
    if (t > total * 2 / 3 && ((t + i / 2) & 1))
      CardAnim_Hide(ID_PUFFS + i);
    else
      CardAnim_Sprite(ID_PUFFS + i, x + side * (6 + reach * EaseOut(t, total) / 256),
                      y - Arc(t, total, 4 + i), 16, 16, TILE_PUFF, PAL_FX, 0);
  }
}

/* Feathers shaken loose, swaying as they fall. */
static void Feathers(u16 t, s16 x, s16 y) {
  u8 i;

  for (i = 0; i < FEATHERS; i++) {
    s16 age = t - i * 5;
    s16 side = i & 1 ? 1 : -1;

    if (age < 0 || age > 56)
      CardAnim_Hide(ID_FEATHERS + i);
    else
      CardAnim_Sprite(ID_FEATHERS + i,
                      x + side * (30 + i * 3) + CardAnim_Sin(age * 5 + i * 40) / 24,
                      y - 8 + age, 16, 16, TILE_FEATHER, PAL_FX, 0);
  }
}

/* ---- the sand -------------------------------------------------------- */

#define SAND_STATES 4

struct Sand {
  u8 clearTop[CARD_ANIM_ART_SIZE];
  u8 clearBottom[CARD_ANIM_ART_SIZE];
  u8 sand[CARD_ANIM_ART_SIZE];
};

/* Keep a row of clear glass from each bulb and a row of sand to paint with. */
static void SampleSand(u8 *art, struct Sand *s) {
  u8 x;

  for (x = 0; x < CARD_ANIM_ART_SIZE; x++) {
    u8 from = x < 32 ? 32 : x > 49 ? 49 : x;

    if (from == 40)
      from = 39; /* the falling stream is painted separately */

    s->clearTop[x] = *CardAnim_ArtPixel(art, from, 24);
    s->clearBottom[x] = *CardAnim_ArtPixel(art, from, 47);
    s->sand[x] = *CardAnim_ArtPixel(art, from, 60);
  }
}

/* state 0: all the sand is up; 3: it has all run down. */
static void PaintSand(u8 *art, const struct Sand *s, u8 state) {
  static const u8 sTopLevel[SAND_STATES] = {22, 26, 31, 37};
  static const u8 sBottomLevel[SAND_STATES] = {62, 58, 54, 49};
  u8 x;
  u8 y;

  for (y = 20; y <= 66; y++) {
    u32 mask;
    u32 inside; /* the glass, just within its rim */

    if (y > 36 && y < 42)
      continue; /* the neck */
    mask = gHourglassAnimGlass.mask[y - gHourglassAnimGlass.top];
    inside = mask & (mask << 1) & (mask >> 1);
    for (x = gHourglassAnimGlass.left; x < gHourglassAnimGlass.left + 32; x++) {
      u8 full;

      if (!(inside >> (x - gHourglassAnimGlass.left) & 1))
        continue;
      full = y < 40 ? y >= sTopLevel[state] : y >= sBottomLevel[state];
      if (full || (y >= 42 && x == 40 && state > 0 && state < 3))
        *CardAnim_ArtPixel(art, x, y) = s->sand[x == 40 ? 36 : x];
      else
        *CardAnim_ArtPixel(art, x, y) = y < 40 ? s->clearTop[x] : s->clearBottom[x];
    }
  }
}

/* ---- the script ------------------------------------------------------ */

#define CHARGE_FRAMES 8
#define POP_FRAMES 14
#define LAND_FRAMES 12
#define BEAT_FRAMES 8
#define BEATS 3 /* one for each step of the sand */
#define CROUCH_FRAMES 8
#define SPIN_FRAMES 16
#define DROP_FRAMES 4
#define SLAM_FRAMES 12
#define SEND_FRAMES 12
#define BLESS_FRAMES 14
#define EXIT_FRAMES 14
#define RELEASE_Y 54

/* what preparing leaves for the script */
struct Work {
  const u8 *glass; /* one sprite for each stage of the sand */
};

#define GLASS_BYTES (32 * 64 / 2)

static void ShowGlass(const struct Work *work, u8 state) {
  struct CardAnimGfx gfx;

  gfx.tiles = work->glass + state * GLASS_BYTES;
  gfx.width = 4;
  gfx.height = 8;
  CardAnim_Upload(&gfx, TILE_GLASS);
}

void CardAnim_PrepareHourglassOfLife(const struct CardAnimContext *ctx) {
  struct Work *work = ctx->work;
  const struct CardAnimLayer *wings[2];
  const struct CardAnimLayer *body[3];
  u8 wingColors[64];
  u8 bodyColors[64];
  struct Sand sand;
  u8 *art;
  u8 state;

  CardAnim_SetPalette(PAL_FX, gHourglassAnimPalette);
  CardAnim_Upload(&gHourglassAnimRays, TILE_RAYS);
  CardAnim_Upload(&gHourglassAnimRing, TILE_RING);
  CardAnim_Upload(&gHourglassAnimShadow, TILE_SHADOW);
  CardAnim_Upload(&gHourglassAnimPuff, TILE_PUFF);
  CardAnim_Upload(&gHourglassAnimStarSmall, TILE_STAR_SMALL);
  CardAnim_Upload(&gHourglassAnimStarBig, TILE_STAR_BIG);
  CardAnim_Upload(&gHourglassAnimFeather, TILE_FEATHER);
  CardAnim_Upload(&gHourglassAnimPlus, TILE_PLUS);

  wings[0] = &gHourglassAnimWingL;
  wings[1] = &gHourglassAnimWingR;
  body[0] = &gHourglassAnimGlass;
  body[1] = &gHourglassAnimTop;
  body[2] = &gHourglassAnimBase;
  art = CardAnim_LoadArt(HOURGLASS_OF_LIFE);
  CardAnim_ArtPalette(HOURGLASS_OF_LIFE, art, wings, 2, PAL_WINGS, wingColors);
  CardAnim_ArtPalette(HOURGLASS_OF_LIFE, art, body, 3, PAL_BODY, bodyColors);
  CardAnim_UploadLayer(HOURGLASS_OF_LIFE, art, wings[0], wingColors, 64, TILE_WING_L);
  CardAnim_UploadLayer(HOURGLASS_OF_LIFE, art, wings[1], wingColors, 64, TILE_WING_R);
  CardAnim_UploadLayer(HOURGLASS_OF_LIFE, art, body[1], bodyColors, 32, TILE_TOP);
  CardAnim_UploadLayer(HOURGLASS_OF_LIFE, art, body[2], bodyColors, 32, TILE_BASE);
  SampleSand(art, &sand);
  /* backwards, so that the first stage is the one left to start with */
  for (state = SAND_STATES; state-- > 0;) {
    PaintSand(art, &sand, state);
    CardAnim_RenderLayer(HOURGLASS_OF_LIFE, art, body[0], bodyColors, 64,
                         ctx->frames + state * GLASS_BYTES);
  }
  work->glass = ctx->frames;
  ShowGlass(work, 0);
}

void CardAnim_HourglassOfLife(const struct CardAnimContext *ctx) {
  struct Work *work = ctx->work;
  struct Pose p;
  u16 frame = 0;
  u16 t;
  u8 i;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;

  Reset(&p);

  /* light gathers in the card */
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < CHARGE_FRAMES; t++, frame++) {
    CardAnim_Frame();
    Rays(sx, sy, Mix(40, 420, EaseOut(t, CHARGE_FRAMES)), frame * 8);
    for (i = 0; i < 8; i++) {
      u8 angle = i * 32 + frame * 7;
      s16 radius = Mix(44, 4, t * 256 / CHARGE_FRAMES);

      Spark(i, sx + radius * CardAnim_Cos(angle) / 256,
            sy + radius * CardAnim_Sin(angle) / 256, i & 1);
    }
  }
  HideRange(ID_SPARKS, SPARK_COUNT);

  /* it pops out, stretched by its own speed */
  PlayMusic(SFX_TRIBUTE);
  for (t = 0; t <= POP_FRAMES; t++, frame++) {
    s32 along = EaseOut(t, POP_FRAMES);
    s16 size = Mix(40, 256, Overshoot(t, POP_FRAMES));
    s16 stretch = Arc(t, POP_FRAMES, 64);

    CardAnim_Frame();
    CardAnim_TintBoard(t < 8 ? WHITE : TEAL,
                       t < 8 ? CardAnim_Lerp(14, 0, t, 8) : CardAnim_Lerp(0, 9, t - 8, 8));
    p.x = Mix(sx, CENTER_X, along);
    p.y = Mix(sy, CENTER_Y, along) - Arc(t, POP_FRAMES, 14);
    p.sx = size * (256 - stretch) / 256;
    p.sy = size * (256 + stretch) / 256;
    p.lean = (sx < CENTER_X ? 1 : -1) * Arc(t, POP_FRAMES, 18);
    p.flap = -28;
    p.fold = 150;
    Character(&p);
    Dust(sx, sy + 8, t, POP_FRAMES);
    Burst(sx, sy, t, 14);
    Rays(p.x, p.y, size, frame * 6);
  }
  HideRange(ID_PUFFS, PUFFS);

  /* it lands in mid air with a wobble and throws its wings open */
  PlayMusic(SFX_FIELD_ACTIVATED);
  for (t = 0; t < LAND_FRAMES; t++, frame++) {
    s16 wobble = Spring(t, LAND_FRAMES, 100, 18);

    CardAnim_Frame();
    Reset(&p);
    p.sx = 256 + wobble;
    p.sy = 256 - wobble * 3 / 4;
    p.y = CENTER_Y + wobble * 40 / 256;
    p.fold = Mix(150, 256, Overshoot(t, 9));
    p.flap = Mix(-28, 0, EaseOut(t, 7)) + Spring(t, LAND_FRAMES, 30, 14) * (t > 4);
    p.hop = Arc(t - 1, 8, 14) * (t >= 1) + Arc(t - 9, 3, 5) * (t >= 9);
    Character(&p);
    Burst(p.x, p.y, t, 12);
    Rays(p.x, p.y, 512, frame);
    for (i = 0; i < 10; i++) {
      u8 angle = i * 26 + 8;
      s16 radius = Mix(16, 84, EaseOut(t, LAND_FRAMES));

      if (!(t > 8 && ((t + i) & 1)))
        Spark(i, p.x + radius * CardAnim_Cos(angle) / 256,
              p.y + radius * CardAnim_Sin(angle) / 320, i & 1);
      else
        CardAnim_Hide(ID_SPARKS + i);
    }
  }
  HideRange(ID_SPARKS, SPARK_COUNT);
  CardAnim_Hide(ID_BURST);

  /* it flaps while the sand runs down */
  for (t = 0; t < BEAT_FRAMES * BEATS; t++, frame++) {
    u8 phase = (t % BEAT_FRAMES) * 256 / BEAT_FRAMES;
    s16 beat = CardAnim_Sin(phase);

    CardAnim_Frame();
    if (t % BEAT_FRAMES == 0) {
      ShowGlass(work, t / BEAT_FRAMES + 1);
      PlayMusic(SFX_MOVE_CURSOR);
    }
    Reset(&p);
    p.flap = beat * 26 / 256;
    p.fold = 256 - (beat > 0 ? beat * 40 / 256 : 0);
    /* the down stroke lifts it */
    p.y = CENTER_Y + CardAnim_Cos(phase) * 7 / 256;
    p.sx = 256 - CardAnim_Cos(phase - 32) * 14 / 256;
    p.sy = 256 + CardAnim_Cos(phase - 32) * 14 / 256;
    p.lean = CardAnim_Sin(t * 256 / (BEAT_FRAMES * 2)) * 6 / 256;
    p.hop = CardAnim_Sin(phase - 56) * 3 / 256 + 2;
    Character(&p);
    Rays(p.x, p.y, 512, frame);
    SparkCircle(frame, p.x, p.y + 8, 52, 6, 3);
    Feathers(t, p.x, p.y);
  }

  /* it crouches, drawing everything in */
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < CROUCH_FRAMES; t++, frame++) {
    s32 down = EaseOut(t, CROUCH_FRAMES);

    CardAnim_Frame();
    Reset(&p);
    p.sx = Mix(256, 320, down);
    p.sy = Mix(256, 180, down);
    p.y = Mix(CENTER_Y, CENTER_Y + 18, down);
    p.x = CENTER_X + (t > 3 ? (t & 2) - 1 : 0); /* it shivers */
    p.flap = Mix(0, 34, down);
    Character(&p);
    Rays(p.x, p.y, Mix(512, 200, down), frame * 4);
    SparkCircle(frame, p.x, p.y + 4, Mix(64, 14, down), 12, 7);
    Feathers(t + BEAT_FRAMES * BEATS, CENTER_X, CENTER_Y);
  }
  HideRange(ID_FEATHERS, FEATHERS);

  /* and leaps into a spin: the sand is back on top */
  PlayMusic(SFX_TRIBUTE);
  for (t = 0; t < SPIN_FRAMES; t++, frame++) {
    CardAnim_Frame();
    if (t == SPIN_FRAMES / 2)
      ShowGlass(work, 0);
    Reset(&p);
    p.y = Mix(CENTER_Y + 18, 56, Overshoot(t, SPIN_FRAMES));
    p.sx = 256 - Spring(t, 16, 70, 8);
    p.sy = 256 + Spring(t, 16, 90, 8);
    p.lean = EaseOut(t, SPIN_FRAMES);
    p.fold = 256 - Arc(t, SPIN_FRAMES, 150);
    p.flap = -Arc(t, SPIN_FRAMES, 24);
    p.hop = Arc(t, SPIN_FRAMES, 12);
    Character(&p);
    Rays(p.x, p.y, 440, frame * 8);
    SparkCircle(frame, p.x, p.y, Mix(20, 66, EaseOut(t, SPIN_FRAMES)), 10, 9);
    Dust(CENTER_X, GROUND_Y - 6, t, 14);
  }
  HideRange(ID_SPARKS, SPARK_COUNT);

  /* it slams down */
  for (t = 0; t < DROP_FRAMES; t++, frame++) {
    CardAnim_Frame();
    Reset(&p);
    p.y = Mix(56, 88, t * t * 256 / (DROP_FRAMES * DROP_FRAMES));
    p.sx = 200;
    p.sy = 320;
    p.flap = 34;
    p.hop = t * 3;
    Character(&p);
    CardAnim_Hide(ID_RAYS);
  }
  PlayMusic(SFX_FIELD_ACTIVATED);
  for (t = 0; t < SLAM_FRAMES; t++, frame++) {
    s16 squash = Spring(t, SLAM_FRAMES, 120, 17);

    CardAnim_Frame();
    CardAnim_TintBoard(t < 5 ? WHITE : TEAL,
                       t < 5 ? CardAnim_Lerp(15, 0, t, 5) : CardAnim_Lerp(0, 9, t - 5, 4));
    CardAnim_Shake(Spring(t, 12, 7, 64));
    Reset(&p);
    p.sx = 256 + squash;
    p.sy = 256 - squash * 3 / 4;
    p.y = Mix(88, RELEASE_Y, EaseOut(t < 5 ? 0 : t - 5, SLAM_FRAMES - 5)) +
          squash * 36 / 256;
    p.flap = Spring(t, SLAM_FRAMES, -30, 17);
    p.hop = Arc(t, 14, 18);
    Character(&p);
    Burst(CENTER_X, 104, t, 12);
    Dust(CENTER_X, GROUND_Y - 6, t, SLAM_FRAMES);
    for (i = 0; i < 12; i++) {
      u8 angle = 128 + i * 11 + 4; /* a fountain */

      if (!(t > 9 && ((t + i) & 1)))
        Spark(i, CENTER_X + Mix(8, 100, EaseOut(t, SLAM_FRAMES)) * CardAnim_Cos(angle) / 256,
              104 + (48 + (i % 3) * 14) * CardAnim_Sin(angle) / 256 * EaseOut(t, 8) / 256 +
                t * t / 10,
              i & 1);
      else
        CardAnim_Hide(ID_SPARKS + i);
    }
    Rays(p.x, p.y, Mix(100, 512, EaseOut(t, 10)), frame * 2);
  }
  CardAnim_Shake(0);
  CardAnim_TintBoard(TEAL, 9);
  HideRange(ID_PUFFS, PUFFS);
  HideRange(ID_SPARKS, SPARK_COUNT);
  CardAnim_Hide(ID_BURST);

  /* it throws its light to each monster */
  PlayMusic(SFX_HEAL_LP);
  for (t = 0; t <= SEND_FRAMES; t++, frame++) {
    s16 kick = Spring(t, SEND_FRAMES, 60, 20);

    CardAnim_Frame();
    Reset(&p);
    p.y = RELEASE_Y;
    p.sx = 256 - kick;
    p.sy = 256 + kick;
    p.flap = Spring(t, SEND_FRAMES, 36, 20);
    p.hop = Arc(t, 8, 8);
    Character(&p);
    Rays(p.x, p.y, 512, frame * 3);
    for (i = 0; i < ctx->targetCount; i++) {
      u8 tail;

      /* a big spark and two little ones behind it, on an arc */
      for (tail = 0; tail < 3; tail++) {
        u16 at = t > tail * 2 ? t - tail * 2 : 0;
        u16 flight = SEND_FRAMES - 4;
        s32 along;

        if (at > flight)
          at = flight;
        along = at * at * 256 / (flight * flight);
        Spark(i * 3 + tail, Mix(p.x, ctx->targets[i].x, along),
              Mix(p.y, ctx->targets[i].y, along) - Arc(at, flight, 30), tail == 0);
      }
    }
  }
  HideRange(ID_SPARKS, SPARK_COUNT);

  /* each monster is strengthened: the new numbers show in a flash */
  PlayMusic(SFX_HEAL_LP);
  CardAnim_RevealBoard();
  for (t = 0; t < BLESS_FRAMES; t++, frame++) {
    u8 phase = (t % BEAT_FRAMES) * 256 / BEAT_FRAMES;

    CardAnim_Frame();
    CardAnim_TintBoard(t < 6 ? WHITE : TEAL,
                       t < 6 ? CardAnim_Lerp(8, 0, t, 6) : CardAnim_Lerp(0, 9, t - 6, 8));
    Reset(&p);
    p.y = RELEASE_Y + CardAnim_Cos(phase) * 5 / 256;
    p.flap = CardAnim_Sin(phase) * 24 / 256;
    p.hop = CardAnim_Sin(phase - 56) * 3 / 256 + 2;
    Character(&p);
    Rays(p.x, p.y, Mix(512, 300, t * 256 / BLESS_FRAMES), frame * 2);
    for (i = 0; i < ctx->targetCount; i++) {
      s16 x = ctx->targets[i].x;
      s16 y = ctx->targets[i].y;
      s16 ring = Mix(60, 330, EaseOut(t, 12));
      s16 grow = Mix(32, 256, Overshoot(t, 9));

      if (t < 14)
        CardAnim_AffineSprite(ID_RINGS + i, x, y, 32, 32, TILE_RING, PAL_FX,
                              t > 7 ? CARD_ANIM_BLEND : 0, MTX_RINGS + i,
                              ring, ring * 3 / 4, 0);
      else
        CardAnim_Hide(ID_RINGS + i);
      CardAnim_AffineSprite(ID_PLUS + i, x, y - Mix(0, 20, EaseOut(t, BLESS_FRAMES)),
                            16, 16, TILE_PLUS, PAL_FX, 0, MTX_PLUS + i,
                            grow + Spring(t, 16, 50, 32), grow - Spring(t, 16, 50, 32),
                            Spring(t, 16, 20, 28));
      Spark(i * 2, x - 11, y + 8 - t / 2, (t / 4) & 1);
      Spark(i * 2 + 1, x + 11, y + 12 - t * 2 / 3, !((t / 4) & 1));
    }
  }
  HideRange(ID_SPARKS, SPARK_COUNT);
  HideRange(ID_PLUS, 5);
  HideRange(ID_RINGS, 5);

  /* a last crouch, and away */
  PlayMusic(SFX_TRIBUTE);
  for (t = 0; t < EXIT_FRAMES; t++, frame++) {
    CardAnim_Frame();
    Reset(&p);
    if (t < 6) {
      s32 down = EaseOut(t, 6);

      p.y = Mix(RELEASE_Y, RELEASE_Y + 16, down);
      p.sx = Mix(256, 310, down);
      p.sy = Mix(256, 190, down);
      p.flap = Mix(0, 34, down);
    }
    else {
      s32 gone = (t - 6) * (t - 6) * 256 / 49;

      p.y = RELEASE_Y + 16 - (gone > 512 ? 260 : gone * 130 / 256);
      p.sx = 180;
      p.sy = 340;
      p.flap = -30;
      p.hop = t - 6;
      Feathers(t - 6, CENTER_X, RELEASE_Y);
      Dust(CENTER_X, RELEASE_Y + 36, t - 6, EXIT_FRAMES - 6);
    }
    Character(&p);
    Rays(CENTER_X, RELEASE_Y, CardAnim_Lerp(300, 0, t, EXIT_FRAMES), frame * 4);
  }
  HideCharacter();
}
