#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_crush.h"

/*
 * Crush Card Virus: the big virus grows out of the card, throws off smaller
 * ones that circle it, then those fly to each monster it is strong enough to
 * destroy, swell on it and burst. What is left shrinks back into the card.
 *
 * The viruses are cut out of the card art. There is one flying to each target,
 * so the animation follows the board.
 */

#define TILE_BIG_L CARD_ANIM_TILE(0, 0)
#define TILE_BIG_R CARD_ANIM_TILE(4, 0)
#define TILE_SMALL_A CARD_ANIM_TILE(8, 0)
#define TILE_SMALL_B CARD_ANIM_TILE(12, 0)
#define TILE_HAZE CARD_ANIM_TILE(0, 8)
#define TILE_BURST CARD_ANIM_TILE(4, 8)
#define TILE_SPLAT_A CARD_ANIM_TILE(8, 8)
#define TILE_SPLAT_B CARD_ANIM_TILE(10, 8)
#define TILE_MOTE CARD_ANIM_TILE(12, 8)

/* sprite ids, front to back */
#define ID_SPLATS 0  /* 4 to a target */
#define ID_BURSTS 20 /* 1 to a target */
#define ID_SMALL 25  /* 1 to a target */
#define ID_ORBIT 30  /* 4 */
#define ID_BIG 34    /* 2 */
#define ID_HAZE 36   /* 3 */

/* matrices */
#define MTX_BIG 0
#define MTX_SMALL 1  /* 5 */
#define MTX_ORBIT 6  /* 4 */
#define MTX_BURSTS 10 /* 5 */
#define MTX_HAZE 15  /* 3 */

#define PAL_VIRUS CARD_ANIM_PAL_A
#define PAL_FX CARD_ANIM_PAL_C

#define WHITE CARD_ANIM_RGB(31, 31, 31)
#define ROT CARD_ANIM_RGB(8, 0, 8)

#define CENTER_X 120
#define CENTER_Y 76

/* the frame each part of the animation starts on */
#define AT_FORM 6    /* it comes out of the card */
#define AT_BUD 30    /* small ones come off it */
#define AT_FLY 50    /* and make for the targets */
#define AT_HIT 80    /* they burst */
#define AT_LEAVE 94
#define AT_END 118

#define SPRITES_USED 39

void PlayMusic(int);

/* ---- motion ---------------------------------------------------------- */

/* 0 to 256, fast at first. */
static s32 EaseOut(s16 t, u16 total) {
  s32 left = 256 - (t >= total ? 256 : t <= 0 ? 0 : t * 256 / total);

  return 256 - left * left / 256;
}

/* 0 to 256, slow at both ends. */
static s32 EaseInOut(s16 t, u16 total) {
  s32 u = t >= total ? 256 : t <= 0 ? 0 : t * 256 / total;

  return u * u / 256 * (768 - 2 * u) / 256;
}

static s16 Mix(s16 from, s16 to, s32 amount) {
  return from + (to - from) * amount / 256;
}

static void HideRange(u8 first, u8 count) {
  u8 i;

  for (i = 0; i < count; i++)
    CardAnim_Hide(first + i);
}

/* A whole virus at one scale: its halves overlap by eight pixels. */
static void Big(s16 x, s16 y, s16 size) {
  CardAnim_AffineSprite(ID_BIG, x - 12 * size / 256, y, 32, 64, TILE_BIG_L,
                        PAL_VIRUS, 0, MTX_BIG, size, size, 0);
  CardAnim_AffineSprite(ID_BIG + 1, x + 12 * size / 256, y, 32, 64, TILE_BIG_R,
                        PAL_VIRUS, 0, MTX_BIG, size, size, 0);
}

static void Small(u8 id, u8 matrix, u8 kind, s16 x, s16 y, s16 size, u8 angle) {
  CardAnim_AffineSprite(id, x, y, 32, 32, kind & 1 ? TILE_SMALL_B : TILE_SMALL_A,
                        PAL_VIRUS, 0, matrix, size, size, angle);
}

/* ---- preparing ------------------------------------------------------- */

void CardAnim_PrepareCrushCard(const struct CardAnimContext *ctx) {
  const struct CardAnimLayer *layers[4];
  u8 colors[64];
  u8 *art;

  CardAnim_SetPalette(PAL_FX, gCrushAnimPalette);
  CardAnim_Upload(&gCrushAnimHaze, TILE_HAZE);
  CardAnim_Upload(&gCrushAnimBurst, TILE_BURST);
  CardAnim_Upload(&gCrushAnimSplatA, TILE_SPLAT_A);
  CardAnim_Upload(&gCrushAnimSplatB, TILE_SPLAT_B);
  CardAnim_Upload(&gCrushAnimMote, TILE_MOTE);

  layers[0] = &gCrushAnimBigL;
  layers[1] = &gCrushAnimBigR;
  layers[2] = &gCrushAnimSmallA;
  layers[3] = &gCrushAnimSmallB;
  art = CardAnim_LoadArt(CRUSH_CARD);
  CardAnim_ArtPalette(CRUSH_CARD, art, layers, 4, PAL_VIRUS, colors);
  CardAnim_UploadLayer(CRUSH_CARD, art, layers[0], colors, 64, TILE_BIG_L);
  CardAnim_UploadLayer(CRUSH_CARD, art, layers[1], colors, 64, TILE_BIG_R);
  CardAnim_UploadLayer(CRUSH_CARD, art, layers[2], colors, 32, TILE_SMALL_A);
  CardAnim_UploadLayer(CRUSH_CARD, art, layers[3], colors, 32, TILE_SMALL_B);
}

/* ---- the script ------------------------------------------------------ */

void CardAnim_CrushCard(const struct CardAnimContext *ctx) {
  struct CardAnimPoint targets[MAX_ZONES_IN_ROW];
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  s16 pan = 0;
  u16 t;
  u8 i;
  u8 n;

  /* If the targets are in a row near or past the edge of the screen, the board
     slides to bring them into view. */
  for (i = 0; i < ctx->targetCount; i++) {
    if (28 - ctx->targets[i].y > pan)
      pan = 28 - ctx->targets[i].y;
    else if (132 - ctx->targets[i].y < pan)
      pan = 132 - ctx->targets[i].y;
  }
  if (pan > 64)
    pan = 64;
  else if (pan < -64)
    pan = -64;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 slid; /* how far the board has moved */
    s16 x = CENTER_X;
    s16 y;
    s16 size = 256;
    s16 throb;

    CardAnim_Frame();

    slid = Mix(0, pan, t < AT_LEAVE
                         ? EaseInOut(t - AT_BUD, 24)
                         : 256 - EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4));
    CardAnim_Shake(slid);
    for (i = 0; i < ctx->targetCount; i++) {
      targets[i].x = ctx->targets[i].x;
      targets[i].y = ctx->targets[i].y + slid;
    }

    /* ---- the big virus */
    throb = CardAnim_Sin((t - AT_BUD) * 8) * 10 / 256;
    y = CENTER_Y + CardAnim_Sin((t - AT_BUD) * 4) * 2 / 256;
    if (t < AT_BUD) {
      s32 along = EaseInOut(t - AT_FORM, AT_BUD - AT_FORM);

      x = Mix(sx, CENTER_X, along);
      y = Mix(sy + slid, CENTER_Y, along);
      size = Mix(40, 256, along);
    }
    else if (t < AT_LEAVE)
      size += throb;
    else {
      s32 along = EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4);

      x = Mix(CENTER_X, sx, along);
      y = Mix(y, sy + slid, along);
      size = Mix(256, 40, along);
    }
    if (t < AT_FORM || t >= AT_END - 4)
      HideRange(ID_BIG, 2);
    else
      Big(x, y, size);

    /* a haze hangs behind it */
    for (i = 0; i < 3; i++) {
      u8 angle = i * 85 + t * 2;
      s16 scale = Mix(0, 440, EaseInOut(t - AT_FORM, 30)) * size / 256;

      if (t < AT_FORM || t >= AT_END - 6)
        CardAnim_Hide(ID_HAZE + i);
      else
        CardAnim_AffineSprite(ID_HAZE + i, x + CardAnim_Cos(angle) * 14 / 256,
                              y + CardAnim_Sin(angle) * 10 / 256, 32, 32,
                              TILE_HAZE, PAL_FX, CARD_ANIM_BLEND, MTX_HAZE + i,
                              scale, scale, angle);
    }

    /* ---- small ones come off it and circle */
    if (t == AT_BUD)
      PlayMusic(SFX_TRIBUTE);
    for (i = 0; i < 4; i++) {
      u8 angle = i * 64 + (t - AT_BUD) * 3;
      s16 out = Mix(8, 46, EaseOut(t - AT_BUD - i * 2, 16));

      if (t >= AT_LEAVE)
        out = Mix(46, 0, EaseInOut(t - AT_LEAVE, 14));
      if (t < AT_BUD + i * 2 || t >= AT_LEAVE + 14)
        CardAnim_Hide(ID_ORBIT + i);
      else
        Small(ID_ORBIT + i, MTX_ORBIT + i, i, x + CardAnim_Cos(angle) * out / 256,
              y + CardAnim_Sin(angle) * out / 384, 160, t * 3 + i * 64);
    }

    /* ---- one makes for each target and swells on it */
    if (t == AT_FLY)
      PlayMusic(SFX_ATTACK_SUCCESSFUL);
    for (i = 0; i < ctx->targetCount; i++) {
      s16 age = t - AT_FLY - i * 2;
      s32 along = EaseInOut(age, 18);
      s16 bend = CardAnim_Sin(along / 2) * (targets[i].x < CENTER_X ? -18 : 18) / 256;

      if (age < 0 || t >= AT_HIT) {
        CardAnim_Hide(ID_SMALL + i);
        continue;
      }
      Small(ID_SMALL + i, MTX_SMALL + i, i,
            Mix(CENTER_X, targets[i].x, along) + bend,
            Mix(y, targets[i].y, along),
            age < 18 ? 304 : 304 + (age - 18) * 8 + (t & 4 ? 24 : 0), t * 6);
      /* the monster shakes once it is infected */
      if (age >= 18)
        CardAnim_JitterCard(ctx->targetCards[i], t & 2 ? 2 : -2);
    }

    /* ---- and bursts */
    if (t == AT_HIT) {
      CardAnim_RevealBoard();
      if (ctx->targetCount != 0)
        PlayMusic(SFX_DESTROY_CARD);
    }
    if (t >= AT_HIT && t < AT_LEAVE + 6) {
      s16 age = t - AT_HIT;

      for (i = 0; i < ctx->targetCount; i++) {
        s16 scale = Mix(96, 400, EaseOut(age, 10));

        if (age < 12)
          CardAnim_AffineSprite(ID_BURSTS + i, targets[i].x, targets[i].y, 32, 32,
                                TILE_BURST, PAL_FX, age > 5 ? CARD_ANIM_BLEND : 0,
                                MTX_BURSTS + i, scale, scale, age * 5);
        else
          CardAnim_Hide(ID_BURSTS + i);
        for (n = 0; n < 4; n++) {
          s16 vx = n & 1 ? 20 + n * 4 : -20 - n * 4; /* in eighths of a pixel */
          s16 vy = n < 2 ? -30 : -12;

          if (age >= 19 || (age > 13 && ((age + n) & 1)))
            CardAnim_Hide(ID_SPLATS + i * 4 + n);
          else
            CardAnim_Sprite(ID_SPLATS + i * 4 + n, targets[i].x + vx * age / 8,
                            targets[i].y + (vy * age + 2 * age * age) / 8, 16, 16,
                            n == 3 ? TILE_MOTE
                                   : (n + i) & 1 ? TILE_SPLAT_B : TILE_SPLAT_A,
                            PAL_FX, 0);
        }
      }
    }
    if (t == AT_LEAVE + 6)
      HideRange(ID_SPLATS, 25);

    /* ---- flashes */
    if (t >= AT_BUD && t < AT_BUD + 6)
      CardAnim_TintBoard(ROT, CardAnim_Lerp(0, 9, t - AT_BUD, 5));
    else if (t >= AT_HIT && t <= AT_HIT + 10)
      CardAnim_TintBoard(t < AT_HIT + 4 ? WHITE : ROT,
                         t < AT_HIT + 4 ? CardAnim_Lerp(9, 0, t - AT_HIT, 4)
                                        : CardAnim_Lerp(0, 9, t - AT_HIT - 4, 6));
  }
  HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
