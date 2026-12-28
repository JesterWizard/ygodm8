#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_hourglass.h"

/*
 * Hourglass of Life: the winged hourglass from the card art flies out of the
 * card, hovers while its sand runs down, gathers itself with a high wing
 * stroke, sends its light to each of the owner's monsters and flies away.
 *
 * The character is cut into five parts of the art (two wings, the glass, the
 * moon cap and the pedestal). Glass and metal don't bend, so they move as one
 * rigid body; only the wings move against it. One wing beat runs through the
 * whole animation and the body eases towards where it should be, so nothing
 * ever jumps.
 */

#define TILE_WING_L CARD_ANIM_TILE(0, 0)
#define TILE_WING_R CARD_ANIM_TILE(4, 0)
#define TILE_GLASS CARD_ANIM_TILE(8, 0)
#define TILE_TOP CARD_ANIM_TILE(12, 0)
#define TILE_BASE CARD_ANIM_TILE(12, 4)
#define TILE_RAYS CARD_ANIM_TILE(0, 8)
#define TILE_RING CARD_ANIM_TILE(4, 8)
#define TILE_SHADOW CARD_ANIM_TILE(8, 8)
#define TILE_STAR_SMALL CARD_ANIM_TILE(10, 10)
#define TILE_STAR_BIG CARD_ANIM_TILE(12, 8)
#define TILE_FEATHER CARD_ANIM_TILE(14, 8)
#define TILE_PLUS CARD_ANIM_TILE(12, 10)

/* sprite ids, front to back */
#define ID_SPARKS 0    /* 16 */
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

/* 0 to 256, fast at first. */
static s32 EaseOut(u16 t, u16 total) {
  s32 left = 256 - (t >= total ? 256 : t * 256 / total);

  return 256 - left * left / 256;
}

/* 0 to 256, slow at both ends. */
static s32 EaseInOut(u16 t, u16 total) {
  s32 u = t >= total ? 256 : t * 256 / total;

  return u * u / 256 * (768 - 2 * u) / 256;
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

  Part(p, ID_TOP, 41, 17 - p->hop, 32, TILE_TOP, PAL_BODY, MTX_TOP);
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

/* A few feathers shaken loose, swaying as they drift down. */
static void Feathers(s16 age, s16 x, s16 y) {
  u8 i;

  for (i = 0; i < FEATHERS; i++) {
    s16 own = age - i * 5;
    s16 side = i & 1 ? 1 : -1;

    if (own < 0 || own > 40)
      CardAnim_Hide(ID_FEATHERS + i);
    else
      CardAnim_Sprite(ID_FEATHERS + i,
                      x + side * (28 + i * 4 + own / 4) + CardAnim_Sin(own * 6 + i * 40) / 40,
                      y - 6 + own * 3 / 4, 16, 16, TILE_FEATHER, PAL_FX, 0);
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

/* the frame each part of the animation starts on */
#define AT_FLY 8          /* out of the card */
#define AT_HOVER 30
#define AT_GATHER 66      /* wings up */
#define AT_RELEASE 76     /* one strong stroke, and the light goes out */
#define AT_REVEAL 92      /* it reaches the monsters */
#define AT_LEAVE 112
#define AT_END 138

#define SAND_STEP 11      /* frames for each stage of the sand */
#define BEAT 22           /* frames for a wing beat */
#define HOVER_Y 72
#define RELEASE_Y 56
#define SEND_FRAMES (AT_REVEAL - AT_RELEASE)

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

/* Closes part of the distance to the target, fast at first and settling
   gently. All in 1/256 pixels. */
static s32 Follow(s32 value, s32 target, u8 slowness) {
  return value + (target - value) / slowness;
}

void CardAnim_HourglassOfLife(const struct CardAnimContext *ctx) {
  struct Work *work = ctx->work;
  struct Pose p;
  u16 t;
  u8 i;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  u8 phase = 0;               /* of the wing beat */
  s32 height = HOVER_Y * 256; /* where it hovers, before the beat lifts it */
  s32 reach = 24 * 256;       /* how far the wings swing */

  Reset(&p);
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 beat;
    s16 size = 256;

    CardAnim_Frame();

    /* ---- where it wants to be, and how hard it beats */
    if (t >= AT_LEAVE) {
      /* climbing away, gathering speed */
      height -= (t - AT_LEAVE) * 96;
      reach = Follow(reach, 30 * 256, 4);
    }
    else if (t >= AT_RELEASE) {
      height = Follow(height, RELEASE_Y * 256, 6);
      reach = Follow(reach, 22 * 256, 8);
    }
    else if (t >= AT_GATHER) {
      height = Follow(height, (HOVER_Y - 8) * 256, 6);
      reach = Follow(reach, 34 * 256, 4);
    }
    else
      height = Follow(height, HOVER_Y * 256, 6);

    if (t == AT_GATHER)
      phase = 0;
    if (t >= AT_GATHER && t < AT_RELEASE)
      phase += (64 - phase) / 3; /* the wings rise and hang there */
    else
      phase += 256 / BEAT;
    beat = CardAnim_Sin(phase);

    /* ---- the pose */
    Reset(&p);
    p.flap = beat * (reach / 256) / 256;
    /* feathers close up a little on the way up and spread to push down */
    p.fold = 256 - (CardAnim_Cos(phase) > 0 ? CardAnim_Cos(phase) * 44 / 256 : 0);
    /* each down stroke lifts the body, a moment behind the wings */
    p.y = height / 256 + CardAnim_Sin(phase - 16) * 4 / 256;
    p.x = CENTER_X + CardAnim_Sin(t * 2) * 3 / 256;
    p.lean = CardAnim_Sin(t * 2 + 40) * 4 / 256;

    if (t >= AT_FLY && t < AT_HOVER) {
      /* out of the card on a curve, growing as it comes towards us */
      s32 along = EaseInOut(t - AT_FLY, AT_HOVER - AT_FLY);

      size = Mix(48, 256, EaseOut(t - AT_FLY, AT_HOVER - AT_FLY));
      p.x = Mix(sx, p.x, along);
      p.y = Mix(sy, p.y, along) - Arc(t - AT_FLY, AT_HOVER - AT_FLY, 14);
      p.lean += (sx < CENTER_X ? 1 : -1) * Arc(t - AT_FLY, AT_HOVER - AT_FLY, 12);
    }
    p.sx = size;
    p.sy = size;

    if (t < AT_FLY)
      HideCharacter();
    else
      Character(&p);

    /* ---- the sand */
    if (t >= AT_HOVER && t <= AT_GATHER && (t - AT_HOVER) % SAND_STEP == 0) {
      ShowGlass(work, (t - AT_HOVER) / SAND_STEP);
      if (t > AT_HOVER)
        PlayMusic(SFX_MOVE_CURSOR);
    }
    if (t == AT_RELEASE) {
      ShowGlass(work, 0); /* life restored */
      PlayMusic(SFX_HEAL_LP);
    }
    if (t == AT_LEAVE)
      PlayMusic(SFX_TRIBUTE);

    /* ---- light */
    if (t < AT_HOVER) {
      /* it gathers in the card and follows the hourglass out */
      s16 glow = t < AT_FLY ? Mix(40, 400, EaseOut(t, AT_FLY)) : Mix(400, 160, EaseInOut(t - AT_FLY, 14));

      Rays(t < AT_FLY ? sx : p.x, t < AT_FLY ? sy : p.y, glow, t * 3);
    }
    else if (t < AT_LEAVE)
      Rays(p.x, p.y, 400, t);
    else
      Rays(p.x, p.y, Mix(440, 0, EaseInOut(t - AT_LEAVE, 16)), t);

    if (t >= AT_HOVER && t < AT_GATHER)
      HideRange(ID_SPARKS, SPARK_COUNT); /* nothing in front while the sand runs */
    else if (t < AT_RELEASE) {
      /* motes drawn in from all round */
      for (i = 0; i < 6; i++) {
        u8 angle = i * 43 + t * 3;
        u8 age = (t + i * 7) % 28;
        s16 radius = Mix(52, 14, EaseInOut(age, 28));
        s16 cx = t < AT_FLY ? sx : p.x;
        s16 cy = t < AT_FLY ? sy : p.y;

        Spark(i, cx + radius * CardAnim_Cos(angle) / 256,
              cy + radius * CardAnim_Sin(angle) / 320, age > 14);
      }
    }
    else if (t < AT_REVEAL) {
      u8 tail;

      HideRange(ID_SPARKS, SPARK_COUNT);
      /* a stream of light to each monster */
      for (i = 0; i < ctx->targetCount; i++)
        for (tail = 0; tail < 3; tail++) {
          s16 age = t - AT_RELEASE - tail * 2;
          s32 along;

          if (age < 0)
            continue;
          if (age > SEND_FRAMES - 4)
            age = SEND_FRAMES - 4;
          along = EaseInOut(age, SEND_FRAMES - 4);
          Spark(i * 3 + tail, Mix(p.x, ctx->targets[i].x, along),
                Mix(p.y, ctx->targets[i].y, along) - Arc(age, SEND_FRAMES - 4, 24), tail == 0);
        }
      Burst(p.x, p.y, t - AT_RELEASE, SEND_FRAMES);
    }

    /* ---- each monster is strengthened: a soft flash shows the new numbers */
    if (t == AT_REVEAL) {
      HideRange(ID_SPARKS, SPARK_COUNT);
      CardAnim_Hide(ID_BURST);
      CardAnim_RevealBoard();
    }
    if (t >= AT_REVEAL && t < AT_END - 8) {
      u16 age = t - AT_REVEAL;

      if (age <= 12)
        CardAnim_TintBoard(age < 4 ? WHITE : TEAL,
                           age < 4 ? CardAnim_Lerp(5, 0, age, 4) : CardAnim_Lerp(0, 9, age - 4, 8));
      for (i = 0; i < ctx->targetCount; i++) {
        s16 x = ctx->targets[i].x;
        s16 y = ctx->targets[i].y;
        s16 ring = Mix(80, 320, EaseOut(age, 18));
        s16 grow = Mix(64, 256, EaseOut(age, 8));

        if (age < 18)
          CardAnim_AffineSprite(ID_RINGS + i, x, y, 32, 32, TILE_RING, PAL_FX,
                                age > 6 ? CARD_ANIM_BLEND : 0, MTX_RINGS + i,
                                ring, ring * 3 / 4, 0);
        else
          CardAnim_Hide(ID_RINGS + i);
        if (age < 26)
          CardAnim_AffineSprite(ID_PLUS + i, x, y - Mix(0, 18, EaseOut(age, 26)), 16, 16,
                                TILE_PLUS, PAL_FX, 0, MTX_PLUS + i, grow, grow, 0);
        else
          CardAnim_Hide(ID_PLUS + i);
      }
    }

    /* a few feathers come loose on the strong stroke and as it leaves */
    if (t >= AT_LEAVE)
      Feathers(t - AT_LEAVE, CENTER_X, RELEASE_Y);
    else if (t >= AT_RELEASE)
      Feathers(t - AT_RELEASE, CENTER_X, RELEASE_Y);
  }
  HideCharacter();
  HideRange(ID_PLUS, 5);
  HideRange(ID_RINGS, 5);
}
