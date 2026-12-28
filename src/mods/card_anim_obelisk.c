#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_obelisk.h"

/*
 * Obelisk the Tormentor: the god rises out of its card, gathers light into its
 * chest, drives it at the other side in a shock wave that destroys their
 * monsters, the damage is struck up where they stood, and it sinks back into
 * the card.
 *
 * The god is cut out of the card art, as three parts that move and scale as
 * one. There is a burst to each monster destroyed.
 */

#define TILE_LEFT CARD_ANIM_TILE(0, 0)
#define TILE_MIDDLE CARD_ANIM_TILE(4, 0)
#define TILE_RIGHT CARD_ANIM_TILE(8, 0)
#define TILE_BURST CARD_ANIM_TILE(0, 8)
#define TILE_GLOW CARD_ANIM_TILE(4, 8)
#define TILE_MINUS CARD_ANIM_TILE(12, 0)
#define TILE_FOUR CARD_ANIM_TILE(12, 4)
#define TILE_ZERO CARD_ANIM_TILE(12, 8)

/* sprite ids, front to back */
#define ID_DIGITS 0  /* 5 */
#define ID_BURSTS 5  /* 1 to a target */
#define ID_CORE 10
#define ID_GOD 11    /* 3 */
#define ID_GLOWS 14  /* 8, behind the god: the light it gathers, then the wave */

/* matrices */
#define MTX_GOD 0
#define MTX_DIGITS 1 /* 5 */
#define MTX_BURSTS 6 /* 5 */
#define MTX_CORE 11
#define MTX_GLOWS 12 /* 8 */

#define PAL_GOD CARD_ANIM_PAL_A
#define PAL_FX CARD_ANIM_PAL_C

#define WHITE CARD_ANIM_RGB(31, 31, 31)
#define STORM CARD_ANIM_RGB(0, 3, 10)

#define CENTER_X 120
#define CENTER_Y 82

/* the frame each part of the animation starts on */
#define AT_RISE 4    /* it comes out of the card */
#define AT_CHARGE 30
#define AT_STRIKE 56
#define AT_HIT 62    /* the monsters are destroyed */
#define AT_DAMAGE 68
#define AT_LEAVE 100
#define AT_END 124

#define SPRITES_USED 22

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

/* The three parts are 24 art pixels apart, around the middle one. */
static void God(s16 x, s16 y, s16 size) {
  CardAnim_AffineSprite(ID_GOD, x - 24 * size / 256, y, 32, 64, TILE_LEFT,
                        PAL_GOD, 0, MTX_GOD, size, size, 0);
  CardAnim_AffineSprite(ID_GOD + 1, x, y, 32, 64, TILE_MIDDLE, PAL_GOD, 0,
                        MTX_GOD, size, size, 0);
  CardAnim_AffineSprite(ID_GOD + 2, x + 24 * size / 256, y, 32, 64, TILE_RIGHT,
                        PAL_GOD, 0, MTX_GOD, size, size, 0);
}

/* "-4000", each figure landing a moment after the last. */
static void Damage(s16 age, s16 y) {
  u8 i;

  for (i = 0; i < 5; i++) {
    s16 own = age - i * 2;
    s16 scale = Mix(440, 304, EaseOut(own, 7));
    u16 tile = i == 0 ? TILE_MINUS : i == 1 ? TILE_FOUR : TILE_ZERO;

    if (own < 0)
      CardAnim_Hide(ID_DIGITS + i);
    else
      CardAnim_AffineSprite(ID_DIGITS + i, CENTER_X + (i - 2) * 17,
                            y - (256 - EaseOut(own, 7)) * 10 / 256, 32, 32, tile,
                            PAL_FX, 0, MTX_DIGITS + i, scale > 340 ? 340 : scale,
                            scale > 340 ? 340 : scale, 0);
  }
}

/* ---- preparing ------------------------------------------------------- */

void CardAnim_PrepareObelisk(const struct CardAnimContext *ctx) {
  const struct CardAnimLayer *layers[3];
  u8 colors[64];
  u8 *art;

  CardAnim_SetPalette(PAL_FX, gObeliskAnimPalette);
  CardAnim_Upload(&gObeliskAnimBurst, TILE_BURST);
  CardAnim_Upload(&gObeliskAnimGlow, TILE_GLOW);
  CardAnim_Upload(&gObeliskAnimMinus, TILE_MINUS);
  CardAnim_Upload(&gObeliskAnimFour, TILE_FOUR);
  CardAnim_Upload(&gObeliskAnimZero, TILE_ZERO);

  layers[0] = &gObeliskAnimLeft;
  layers[1] = &gObeliskAnimMiddle;
  layers[2] = &gObeliskAnimRight;
  art = CardAnim_LoadArt(OBELISK_THE_TORMENTOR);
  CardAnim_ArtPalette(OBELISK_THE_TORMENTOR, art, layers, 3, PAL_GOD, colors);
  CardAnim_UploadLayer(OBELISK_THE_TORMENTOR, art, layers[0], colors, 64,
                       TILE_LEFT);
  CardAnim_UploadLayer(OBELISK_THE_TORMENTOR, art, layers[1], colors, 64,
                       TILE_MIDDLE);
  CardAnim_UploadLayer(OBELISK_THE_TORMENTOR, art, layers[2], colors, 64,
                       TILE_RIGHT);
}

/* ---- the script ------------------------------------------------------ */

void CardAnim_Obelisk(const struct CardAnimContext *ctx) {
  struct CardAnimPoint targets[MAX_ZONES_IN_ROW];
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  /* the card sits on one side of the board: the blow goes to the other */
  s8 toward = sy > DISPLAY_HEIGHT / 2 ? -1 : 1;
  s16 damageY = toward < 0 ? 34 : 122;
  s16 pan = 0;
  u16 t;
  u8 i;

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
    s16 shake = 0;
    s16 x = CENTER_X;
    s16 y = CENTER_Y;
    s16 size = 256;

    CardAnim_Frame();

    slid = Mix(0, pan, t < AT_LEAVE
                         ? EaseInOut(t - AT_CHARGE, 24)
                         : 256 - EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4));
    /* the ground trembles as it charges, and jolts when it strikes */
    if (t >= AT_CHARGE + 8 && t < AT_STRIKE)
      shake = t & 2 ? 1 : -1;
    else if (t >= AT_HIT && t < AT_HIT + 16)
      shake = (t & 2 ? 1 : -1) * ((AT_HIT + 19 - t) / 4);
    CardAnim_Shake(slid + shake);
    for (i = 0; i < ctx->targetCount; i++) {
      targets[i].x = ctx->targets[i].x;
      targets[i].y = ctx->targets[i].y + slid;
    }

    /* ---- the god */
    if (t < AT_CHARGE) {
      /* slow and heavy */
      s32 along = EaseInOut(t - AT_RISE, AT_CHARGE - AT_RISE);

      x = Mix(sx, CENTER_X, along);
      y = Mix(sy + slid, CENTER_Y, along);
      size = Mix(40, 256, along);
    }
    else if (t < AT_STRIKE) {
      /* it draws back */
      s32 along = EaseInOut(t - AT_CHARGE, AT_STRIKE - AT_CHARGE);

      y = CENTER_Y - toward * Mix(0, 8, along);
      size = Mix(256, 228, along);
    }
    else if (t < AT_LEAVE) {
      /* and drives forward, then settles */
      s32 lunge = t < AT_HIT ? EaseOut(t - AT_STRIKE, AT_HIT - AT_STRIKE)
                             : 256 - EaseInOut(t - AT_HIT - 8, 20);

      y = CENTER_Y - toward * 8 + toward * Mix(0, 18, lunge);
      size = t < AT_HIT + 8 ? Mix(228, 256, lunge) : 256;
    }
    else {
      s32 along = EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4);

      x = Mix(CENTER_X, sx, along);
      y = Mix(CENTER_Y - toward * 8, sy + slid, along);
      size = Mix(256, 40, along);
    }
    if (t < AT_RISE || t >= AT_END - 4)
      HideRange(ID_GOD, 3);
    else
      God(x, y, size);

    /* ---- light pours into its chest, then bursts out in a wave */
    for (i = 0; i < 8; i++) {
      u8 angle = i * 32;
      s16 radius;
      s16 scale;
      s16 gy = y;

      if (t >= AT_CHARGE && t < AT_STRIKE - 4) {
        u8 age = (t + i * 3) % 16;

        angle += t;
        radius = Mix(70, 6, EaseInOut(age, 16));
        scale = Mix(100, 40, EaseInOut(age, 16));
      }
      else if (t >= AT_STRIKE && t < AT_HIT + 12) {
        s16 age = t - AT_STRIKE;

        radius = Mix(8, 130, EaseOut(age, 18));
        scale = Mix(256, 96, EaseInOut(age, 18));
        gy = y + toward * age * 3;
      }
      else {
        CardAnim_Hide(ID_GLOWS + i);
        continue;
      }
      CardAnim_AffineSprite(ID_GLOWS + i,
                            x + CardAnim_Cos(angle) * radius / 256,
                            gy + CardAnim_Sin(angle) * radius / 420, 32, 32,
                            TILE_GLOW, PAL_FX, CARD_ANIM_BLEND, MTX_GLOWS + i,
                            scale, scale, 0);
    }
    if (t >= AT_CHARGE && t < AT_HIT + 6) {
      s16 scale = t < AT_STRIKE ? Mix(40, 256, EaseInOut(t - AT_CHARGE, 26))
                  : t < AT_HIT ? 256 : Mix(256, 16, EaseOut(t - AT_HIT, 6));

      CardAnim_AffineSprite(ID_CORE, x, y, 32, 32, TILE_GLOW, PAL_FX,
                            t & 4 ? CARD_ANIM_BLEND : 0, MTX_CORE, scale, scale, 0);
    }
    else
      CardAnim_Hide(ID_CORE);
    if (t == AT_CHARGE)
      PlayMusic(SFX_TRIBUTE);

    if (t == AT_STRIKE)
      PlayMusic(SFX_ATTACK_SUCCESSFUL);

    /* ---- their monsters are destroyed */
    if (t == AT_HIT) {
      CardAnim_RevealBoard();
      PlayMusic(SFX_ATTACK_EXPLOSION_1);
    }
    for (i = 0; i < ctx->targetCount; i++) {
      s16 age = t - AT_HIT - i;
      s16 scale = Mix(96, 256, EaseOut(age, 10));

      if (age >= 0 && age < 16)
        CardAnim_AffineSprite(ID_BURSTS + i, targets[i].x, targets[i].y, 32, 32,
                              TILE_BURST, PAL_FX, age > 8 ? CARD_ANIM_BLEND : 0,
                              MTX_BURSTS + i, scale, scale, age * 4);
      else
        CardAnim_Hide(ID_BURSTS + i);
    }

    /* ---- 4000 damage */
    if (t == AT_DAMAGE)
      PlayMusic(SFX_DESTROY_CARD);
    if (t >= AT_DAMAGE && t < AT_LEAVE + 10)
      Damage(t - AT_DAMAGE, damageY);
    else
      HideRange(ID_DIGITS, 5);

    /* ---- flashes */
    if (t >= AT_CHARGE && t < AT_STRIKE)
      CardAnim_TintBoard(STORM, CardAnim_Lerp(8, 13, t - AT_CHARGE, 20));
    else if (t >= AT_HIT && t <= AT_HIT + 12)
      CardAnim_TintBoard(t < AT_HIT + 4 ? WHITE : STORM,
                         t < AT_HIT + 4 ? CardAnim_Lerp(12, 0, t - AT_HIT, 4)
                                        : CardAnim_Lerp(0, 9, t - AT_HIT - 4, 8));
  }
  HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
