#include "global.h"
#include "duel.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_hourglass.h"

/*
 * Hourglass of Life: the hourglass rises out of the card, its sand runs
 * down, it turns over, and its light strengthens each of the owner's
 * monsters.
 */

#define TILE_GLASS CARD_ANIM_TILE(0, 0)
#define TILE_HALO CARD_ANIM_TILE(8, 0)
#define TILE_STAR_SMALL CARD_ANIM_TILE(0, 8)
#define TILE_STAR_MID CARD_ANIM_TILE(2, 8)
#define TILE_STAR_BIG CARD_ANIM_TILE(4, 8)
#define TILE_ARROW CARD_ANIM_TILE(6, 8)
#define TILE_RING_SMALL CARD_ANIM_TILE(8, 8)
#define TILE_RING_BIG CARD_ANIM_TILE(12, 8)

/* sprite ids, front to back */
#define ID_STARS 0   /* 16 of them */
#define ID_ARROWS 16 /* one per monster */
#define ID_RINGS 21  /* one per monster */
#define ID_GLASS 26
#define ID_HALO 27

#define CENTER_X 120
#define CENTER_Y 72

#define RISE_FRAMES 32
#define SAND_FRAMES 18
#define FLIP_FRAMES 28
#define FLY_FRAMES 30
#define BURST_FRAMES 40

void PlayMusic(int);

static u16 StarTile(u8 n) {
  if (n % 3 == 0)
    return TILE_STAR_SMALL;
  if (n % 3 == 1)
    return TILE_STAR_MID;
  return TILE_STAR_BIG;
}

/* Sparks circling the hourglass. */
static void Orbit(u16 frame, s16 radius) {
  u8 i;

  for (i = 0; i < 8; i++) {
    u8 angle = i * 32 + frame * 2;

    CardAnim_Sprite(ID_STARS + i,
                    CENTER_X + radius * CardAnim_Cos(angle) / 256,
                    CENTER_Y + radius * CardAnim_Sin(angle) / 256,
                    16, 16, StarTile(i + frame / 6), 0);
  }
}

static void Halo(u16 frame, u16 scale) {
  CardAnim_AffineSprite(ID_HALO, CENTER_X, CENTER_Y, 64, 64, TILE_HALO,
                        CARD_ANIM_BLEND, 1, scale, frame);
}

static void Glass(s16 x, s16 y, u16 scale, u8 angle) {
  CardAnim_AffineSprite(ID_GLASS, x, y, 64, 64, TILE_GLASS, 0, 0, scale, angle);
}

void CardAnim_HourglassOfLife(const struct CardAnimContext *ctx) {
  const struct CardAnimGfx *glass[4];
  u16 frame = 0;
  u16 t;
  u8 i;
  u8 sand;

  glass[0] = &gHourglassAnimGlass0;
  glass[1] = &gHourglassAnimGlass1;
  glass[2] = &gHourglassAnimGlass2;
  glass[3] = &gHourglassAnimGlass3;

  CardAnim_SetPalette(gHourglassAnimPalette);
  CardAnim_Upload(glass[0], TILE_GLASS);
  CardAnim_Upload(&gHourglassAnimHalo, TILE_HALO);
  CardAnim_Upload(&gHourglassAnimStarSmall, TILE_STAR_SMALL);
  CardAnim_Upload(&gHourglassAnimStarMid, TILE_STAR_MID);
  CardAnim_Upload(&gHourglassAnimStarBig, TILE_STAR_BIG);
  CardAnim_Upload(&gHourglassAnimArrow, TILE_ARROW);
  CardAnim_Upload(&gHourglassAnimRingSmall, TILE_RING_SMALL);
  CardAnim_Upload(&gHourglassAnimRingBig, TILE_RING_BIG);

  /* rise out of the card */
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t <= RISE_FRAMES; t++, frame++) {
    CardAnim_Frame();
    Glass(CardAnim_Lerp(ctx->source.x, CENTER_X, t, RISE_FRAMES),
          CardAnim_Lerp(ctx->source.y, CENTER_Y, t, RISE_FRAMES),
          CardAnim_Lerp(48, CARD_ANIM_FULL_SCALE, t, RISE_FRAMES), 0);
  }

  /* the sand runs down */
  for (sand = 0; sand < 4; sand++) {
    CardAnim_Frame();
    CardAnim_Upload(glass[sand], TILE_GLASS);
    PlayMusic(SFX_MOVE_CURSOR);
    for (t = 0; t < SAND_FRAMES; t++, frame++) {
      CardAnim_Frame();
      Glass(CENTER_X, CENTER_Y, CARD_ANIM_FULL_SCALE, 0);
      Halo(frame, CardAnim_Lerp(128, 320, sand * SAND_FRAMES + t, 2 * SAND_FRAMES));
      Orbit(frame, 40 + CardAnim_Sin(frame * 4) / 32);
    }
  }

  /* and turns over */
  PlayMusic(SFX_TRIBUTE);
  for (t = 0; t <= FLIP_FRAMES; t++, frame++) {
    CardAnim_Frame();
    Glass(CENTER_X, CENTER_Y, CARD_ANIM_FULL_SCALE,
          CardAnim_Lerp(0, 128, t, FLIP_FRAMES));
    Halo(frame, 320);
    Orbit(frame, CardAnim_Lerp(40, 52, t, FLIP_FRAMES));
  }
  CardAnim_Frame();
  CardAnim_Upload(glass[0], TILE_GLASS);
  Glass(CENTER_X, CENTER_Y, CARD_ANIM_FULL_SCALE, 0);

  /* light flies to each monster while the hourglass fades away */
  for (i = 0; i < 8; i++)
    CardAnim_Hide(ID_STARS + i);
  PlayMusic(SFX_HEAL_LP);
  for (t = 0; t <= FLY_FRAMES; t++, frame++) {
    CardAnim_Frame();
    Glass(CENTER_X, CENTER_Y,
          CardAnim_Lerp(CARD_ANIM_FULL_SCALE, 0, t, FLY_FRAMES),
          CardAnim_Lerp(0, 96, t, FLY_FRAMES));
    Halo(frame, CardAnim_Lerp(320, 0, t, FLY_FRAMES));
    for (i = 0; i < ctx->targetCount; i++) {
      u8 tail;

      /* a bright head and two smaller sparks behind it, on an arc */
      for (tail = 0; tail < 3; tail++) {
        u16 at = t > tail * 4 ? t - tail * 4 : 0;

        CardAnim_Sprite(ID_STARS + i * 3 + tail,
                        CardAnim_Lerp(CENTER_X, ctx->targets[i].x, at, FLY_FRAMES - 8),
                        CardAnim_Lerp(CENTER_Y, ctx->targets[i].y, at, FLY_FRAMES - 8)
                          - CardAnim_Sin(at * 128 / FLY_FRAMES) / 10,
                        16, 16, StarTile(2 - tail), 0);
      }
    }
  }
  CardAnim_Hide(ID_GLASS);
  CardAnim_Hide(ID_HALO);
  for (i = 0; i < 16; i++)
    CardAnim_Hide(ID_STARS + i);

  /* each monster is strengthened */
  PlayMusic(SFX_FIELD_ACTIVATED);
  for (t = 0; t < BURST_FRAMES; t++, frame++) {
    CardAnim_Frame();
    for (i = 0; i < ctx->targetCount; i++) {
      s16 x = ctx->targets[i].x;
      s16 y = ctx->targets[i].y;

      if (t % 16 < 6)
        CardAnim_Sprite(ID_RINGS + i, x, y + 6, 32, 32, TILE_RING_SMALL, 0);
      else
        CardAnim_Sprite(ID_RINGS + i, x, y + 6, 32, 32, TILE_RING_BIG, CARD_ANIM_BLEND);
      CardAnim_Sprite(ID_ARROWS + i, x, y - CardAnim_Lerp(0, 18, t, BURST_FRAMES),
                      16, 16, TILE_ARROW, 0);
      CardAnim_Sprite(ID_STARS + i, x + (i % 2 ? 9 : -9), y + 8 - t / 2,
                      16, 16, StarTile(t / 4 + i), 0);
    }
  }
}
