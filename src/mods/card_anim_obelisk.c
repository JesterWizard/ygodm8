#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_obelisk.h"

/*
 * Obelisk the Tormentor: the god rises out of its card and roars with its arms
 * flung wide, gathers light in its fists, punches at the other side with one
 * and then the other, the damage is struck up where their monsters stood, and
 * it sinks back into the card.
 *
 * The god is cut out of the card art as a body, two arms that swing from the
 * shoulders and two fists that can leave them. There is a burst to each monster
 * destroyed.
 */

#define TILE_BODY CARD_ANIM_TILE(0, 0)
#define TILE_ARM_L CARD_ANIM_TILE(4, 0)
#define TILE_ARM_R CARD_ANIM_TILE(8, 0)
#define TILE_FIST_L CARD_ANIM_TILE(12, 0)
#define TILE_FIST_R CARD_ANIM_TILE(12, 4)
#define TILE_BURST CARD_ANIM_TILE(0, 8)
#define TILE_GLOW CARD_ANIM_TILE(4, 8)
#define TILE_MINUS CARD_ANIM_TILE(8, 8)
#define TILE_FOUR CARD_ANIM_TILE(10, 8)
#define TILE_ZERO CARD_ANIM_TILE(12, 8)

/* sprite ids, front to back */
#define ID_DIGITS 0   /* 5 */
#define ID_BURSTS 5   /* 1 to a target */
#define ID_IMPACTS 10 /* 2, one to a fist */
#define ID_GLOWS_F 12 /* 2, on the fists */
#define ID_FISTS 14   /* 2: left, right */
#define ID_ARMS 16    /* 2 */
#define ID_BODY 18
#define ID_MOTES 19   /* 8, behind the god */

/* matrices */
#define MTX_DIGITS 0  /* 5 */
#define MTX_BURSTS 5  /* 5 */
#define MTX_IMPACTS 10 /* 2 */
#define MTX_GLOWS_F 12 /* 2 */
#define MTX_FISTS 14  /* 2 */
#define MTX_ARMS 16   /* 2 */
#define MTX_BODY 18
#define MTX_MOTES 19  /* 4, shared in pairs */

#define PAL_GOD CARD_ANIM_PAL_A
#define PAL_FX CARD_ANIM_PAL_C

#define WHITE CARD_ANIM_RGB(31, 31, 31)
#define STORM CARD_ANIM_RGB(0, 3, 10)

#define CENTER_X 120
#define CENTER_Y 80

/* the middle of the art, which the figure is placed by */
#define MID_X 40
#define MID_Y 40

/* the frame each part of the animation starts on */
#define AT_RISE 4    /* it comes out of the card */
#define AT_ROAR 26   /* the arms fly open */
#define AT_CHARGE 40 /* and curl back in */
#define AT_PUNCH 56  /* right, then left */
#define AT_HIT 62    /* the first lands: the monsters are destroyed */
#define AT_SECOND 66
#define AT_DAMAGE 76
#define AT_LEAVE 104
#define AT_END 126

#define SPRITES_USED 27

void PlayMusic(int);

struct Pose {
  s16 x;
  s16 y;
  s16 size;  /* 256 is the size of the art */
  s16 flare; /* how far each arm is swung out, in 256ths of a turn */
};

/* Where a point of the art is, once its arm (side -1 left, 1 right) has swung
   out about the shoulder. */
static struct CardAnimPoint OnArm(const struct Pose *p, s8 side, s16 artX,
                                  s16 artY) {
  struct CardAnimPoint point;
  u8 angle = -side * p->flare;
  s16 shoulderX = MID_X + side * 18;
  s16 dx = artX - shoulderX;
  s16 dy = artY - 22;
  s16 x = shoulderX + (dx * CardAnim_Cos(angle) - dy * CardAnim_Sin(angle)) / 256;
  s16 y = 22 + (dx * CardAnim_Sin(angle) + dy * CardAnim_Cos(angle)) / 256;

  point.x = p->x + (x - MID_X) * p->size / 256;
  point.y = p->y + (y - MID_Y) * p->size / 256;
  return point;
}

static void Body(const struct Pose *p) {
  u8 i;

  CardAnim_AffineSprite(ID_BODY, p->x, p->y + (32 - MID_Y) * p->size / 256, 32,
                        64, TILE_BODY, PAL_GOD, 0, MTX_BODY, p->size, p->size, 0);
  for (i = 0; i < 2; i++) {
    s8 side = i ? 1 : -1;
    struct CardAnimPoint at = OnArm(p, side, MID_X + side * 24, 32);

    CardAnim_AffineSprite(ID_ARMS + i, at.x, at.y, 32, 64,
                          i ? TILE_ARM_R : TILE_ARM_L, PAL_GOD, 0, MTX_ARMS + i,
                          p->size, p->size, -side * p->flare);
  }
}

/* A fist on the end of its arm, or on its way to strike: out is 0 on the arm
   and 256 where it lands, twice the size. Returns where it is. */
static struct CardAnimPoint Fist(const struct Pose *p, u8 which, s32 out,
                                 s8 toward, s16 lift) {
  s8 side = which ? 1 : -1;
  struct CardAnimPoint at = OnArm(p, side, MID_X + side * 25, which ? 62 : 64);
  s16 size = CardAnim_Mix(p->size, 512, out);

  at.y += lift;
  at.x = CardAnim_Mix(at.x, CENTER_X + side * 36, out);
  at.y = CardAnim_Mix(at.y, CENTER_Y + toward * 36, out);
  CardAnim_AffineSprite(ID_FISTS + which, at.x, at.y, 32, 32,
                        which ? TILE_FIST_R : TILE_FIST_L, PAL_GOD, 0,
                        MTX_FISTS + which, size, size,
                        -side * CardAnim_Mix(p->flare, 0, out));
  return at;
}

/* "-4000", each figure landing a moment after the last. */
static void Damage(s16 age, s16 y) {
  u8 i;

  for (i = 0; i < 5; i++) {
    s16 own = age - i * 2;
    s16 scale = CardAnim_Mix(510, 400, CardAnim_EaseOut(own, 7));
    u16 tile = i == 0 ? TILE_MINUS : i == 1 ? TILE_FOUR : TILE_ZERO;

    if (own < 0)
      CardAnim_Hide(ID_DIGITS + i);
    else
      CardAnim_AffineSprite(ID_DIGITS + i, CENTER_X + (i - 2) * 16,
                            y - (256 - CardAnim_EaseOut(own, 7)) * 12 / 256, 16,
                            16, tile, PAL_FX, 0, MTX_DIGITS + i, scale, scale, 0);
  }
}

/* ---- preparing ------------------------------------------------------- */

void CardAnim_PrepareObelisk(const struct CardAnimContext *ctx) {
  const struct CardAnimLayer *layers[5];
  u8 colors[64];
  u8 *art;
  u8 i;

  CardAnim_SetPalette(PAL_FX, gObeliskAnimPalette);
  CardAnim_Upload(&gObeliskAnimBurst, TILE_BURST);
  CardAnim_Upload(&gObeliskAnimGlow, TILE_GLOW);
  CardAnim_Upload(&gObeliskAnimMinus, TILE_MINUS);
  CardAnim_Upload(&gObeliskAnimFour, TILE_FOUR);
  CardAnim_Upload(&gObeliskAnimZero, TILE_ZERO);

  layers[0] = &gObeliskAnimBody;
  layers[1] = &gObeliskAnimArmL;
  layers[2] = &gObeliskAnimArmR;
  layers[3] = &gObeliskAnimFistL;
  layers[4] = &gObeliskAnimFistR;
  art = CardAnim_LoadArt(OBELISK_THE_TORMENTOR);
  CardAnim_ArtPalette(OBELISK_THE_TORMENTOR, art, layers, 5, PAL_GOD, colors);
  for (i = 0; i < 5; i++)
    CardAnim_UploadLayer(OBELISK_THE_TORMENTOR, art, layers[i], colors,
                         i < 3 ? 64 : 32,
                         i == 0   ? TILE_BODY
                         : i == 1 ? TILE_ARM_L
                         : i == 2 ? TILE_ARM_R
                         : i == 3 ? TILE_FIST_L
                                  : TILE_FIST_R);
}

/* ---- the script ------------------------------------------------------ */

void CardAnim_Obelisk(const struct CardAnimContext *ctx) {
  struct CardAnimPoint targets[MAX_ZONES_IN_ROW];
  struct Pose p;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  /* the card sits on one side of the board: the blows go to the other */
  s8 toward = sy > DISPLAY_HEIGHT / 2 ? -1 : 1;
  s16 damageY = toward < 0 ? 34 : 122;
  s16 pan = CardAnim_Pan(ctx);
  u16 t;
  u8 i;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 slid; /* how far the board has moved */
    s16 shake = 0;
    s16 breathe = CardAnim_Sin(t * 7);

    CardAnim_Frame();

    slid = CardAnim_Mix(0, pan,
                        t < AT_LEAVE
                          ? CardAnim_EaseInOut(t - AT_ROAR, 24)
                          : 256 - CardAnim_EaseInOut(t - AT_LEAVE,
                                                     AT_END - AT_LEAVE - 4));
    /* the ground shakes with the roar and with each blow */
    if (t >= AT_ROAR && t < AT_CHARGE)
      shake = (t & 2 ? 1 : -1) * ((AT_CHARGE - t) / 5);
    else if (t >= AT_HIT && t < AT_SECOND + 14)
      shake = (t & 2 ? 1 : -1) * ((AT_SECOND + 17 - t) / 4);
    CardAnim_Shake(slid + shake);
    for (i = 0; i < ctx->targetCount; i++) {
      targets[i].x = ctx->targets[i].x;
      targets[i].y = ctx->targets[i].y + slid;
    }

    /* ---- the pose */
    p.x = CENTER_X;
    p.y = CENTER_Y + breathe * 2 / 256;
    p.size = 256;
    p.flare = breathe * 3 / 256;
    if (t < AT_ROAR) {
      /* out of the card, slow and heavy, arms folded */
      s32 along = CardAnim_EaseInOut(t - AT_RISE, AT_ROAR - AT_RISE);

      p.x = CardAnim_Mix(sx, CENTER_X, along);
      p.y = CardAnim_Mix(sy + slid, CENTER_Y, along);
      p.size = CardAnim_Mix(40, 256, along);
      p.flare = CardAnim_Mix(0, -10, along);
    }
    else if (t < AT_CHARGE) {
      /* the arms fly open and the chest swells */
      s32 along = CardAnim_EaseOut(t - AT_ROAR, 9);

      p.flare = CardAnim_Mix(-10, 30, along) + (t & 2 ? 1 : -1);
      p.size = CardAnim_Mix(256, 288, along);
    }
    else if (t < AT_PUNCH) {
      s32 along = CardAnim_EaseInOut(t - AT_CHARGE, AT_PUNCH - AT_CHARGE - 3);

      p.flare = CardAnim_Mix(30, -6, along);
      p.size = CardAnim_Mix(288, 240, along);
      p.y -= toward * CardAnim_Mix(0, 8, along);
    }
    else if (t < AT_LEAVE) {
      /* it throws its weight behind the blows */
      p.size = CardAnim_Mix(240, 256, CardAnim_EaseOut(t - AT_PUNCH, 8));
      if (t < AT_SECOND + 14) {
        p.y += toward * 8;
        p.x += t < AT_SECOND ? -6 : 6;
      }
      else
        p.y += toward * CardAnim_Mix(8, 0, CardAnim_EaseInOut(t - AT_SECOND - 14, 12));
    }
    else {
      s32 along = CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4);

      p.x = CardAnim_Mix(CENTER_X, sx, along);
      p.y = CardAnim_Mix(CENTER_Y, sy + slid, along);
      p.size = CardAnim_Mix(256, 40, along);
      p.flare = CardAnim_Mix(0, -10, along);
    }

    if (t < AT_RISE || t >= AT_END - 4) {
      CardAnim_HideRange(ID_FISTS, 5);
      CardAnim_HideRange(ID_GLOWS_F, 2);
      CardAnim_HideRange(ID_IMPACTS, 2);
    }
    else {
      Body(&p);
      for (i = 0; i < 2; i++) {
        /* the right fist strikes first */
        s16 punch = t - (i ? AT_PUNCH : AT_SECOND);
        s32 out = punch < 6 ? CardAnim_EaseInOut(punch, 6)
                            : 256 - CardAnim_EaseInOut(punch - 10, 10);
        s16 lift = 0; /* drawn back before it goes */
        struct CardAnimPoint at;

        if (t >= AT_CHARGE && punch < 0)
          lift = -toward * CardAnim_Mix(0, 14, CardAnim_EaseOut(t - AT_CHARGE, 12));
        at = Fist(&p, i, out, toward, lift);

        /* light gathers on it */
        if (t >= AT_CHARGE && punch < 6) {
          s16 scale = CardAnim_Mix(48, 208, CardAnim_EaseInOut(t - AT_CHARGE, 16)) +
                      (t & 2 ? 24 : -24);

          CardAnim_AffineSprite(ID_GLOWS_F + i, at.x, at.y, 32, 32, TILE_GLOW,
                                PAL_FX, CARD_ANIM_BLEND, MTX_GLOWS_F + i, scale,
                                scale, 0);
        }
        else
          CardAnim_Hide(ID_GLOWS_F + i);

        /* and where it lands */
        if (punch >= 6 && punch < 18) {
          s16 scale = CardAnim_Mix(128, 500, CardAnim_EaseOut(punch - 6, 10));

          CardAnim_AffineSprite(ID_IMPACTS + i, at.x, at.y, 32, 32, TILE_BURST,
                                PAL_FX, punch > 11 ? CARD_ANIM_BLEND : 0,
                                MTX_IMPACTS + i, scale, scale, punch * 6);
        }
        else
          CardAnim_Hide(ID_IMPACTS + i);
      }
    }

    /* ---- light pours into it as it curls up */
    for (i = 0; i < 8; i++) {
      u8 age = (t + i * 3) % 16;
      u8 angle = i * 32 + t;
      s16 radius = CardAnim_Mix(80, 8, CardAnim_EaseInOut(age, 16));
      s16 scale = CardAnim_Mix(120, 48, CardAnim_EaseInOut(age & 15, 16));

      if (t < AT_CHARGE || t >= AT_PUNCH)
        CardAnim_Hide(ID_MOTES + i);
      else
        CardAnim_AffineSprite(ID_MOTES + i, p.x + CardAnim_Cos(angle) * radius / 256,
                              p.y + CardAnim_Sin(angle) * radius / 300, 32, 32,
                              TILE_GLOW, PAL_FX, CARD_ANIM_BLEND,
                              MTX_MOTES + (i & 3), scale, scale, 0);
    }
    if (t == AT_ROAR)
      PlayMusic(SFX_TRIBUTE);
    if (t == AT_PUNCH || t == AT_SECOND)
      PlayMusic(SFX_ATTACK_SUCCESSFUL);

    /* ---- their monsters are destroyed */
    if (t == AT_HIT) {
      CardAnim_RevealBoard();
      PlayMusic(SFX_ATTACK_EXPLOSION_1);
    }
    for (i = 0; i < ctx->targetCount; i++) {
      s16 age = t - AT_HIT - i * 2;
      s16 scale = CardAnim_Mix(96, 320, CardAnim_EaseOut(age, 10));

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
      CardAnim_HideRange(ID_DIGITS, 5);

    /* ---- flashes */
    if (t >= AT_CHARGE && t < AT_PUNCH)
      CardAnim_TintBoard(STORM, CardAnim_Lerp(8, 13, t - AT_CHARGE, 14));
    else if (t >= AT_HIT && t < AT_HIT + 4)
      CardAnim_TintBoard(WHITE, CardAnim_Lerp(12, 0, t - AT_HIT, 4));
    else if (t >= AT_SECOND + 6 && t <= AT_SECOND + 16)
      CardAnim_TintBoard(t < AT_SECOND + 9 ? WHITE : STORM,
                         t < AT_SECOND + 9
                           ? CardAnim_Lerp(10, 0, t - AT_SECOND - 6, 3)
                           : CardAnim_Lerp(0, 9, t - AT_SECOND - 9, 7));
    else if (t == AT_HIT + 4)
      CardAnim_TintBoard(STORM, 9);
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
