#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_jinzo.h"

/*
 * Jinzo: its parts slide together out of the card, its eyes light up, sights
 * lock on to each Trap it is about to destroy, beams run from its eyes to
 * them, the Traps shatter and it goes back into the card.
 *
 * The figure is cut out of the card art (head, torso, legs and two arms).
 * The sights, beams and shards follow however many Traps there are.
 */

#define TILE_ARM_L CARD_ANIM_TILE(0, 0)
#define TILE_ARM_R CARD_ANIM_TILE(4, 0)
#define TILE_TORSO CARD_ANIM_TILE(8, 0)
#define TILE_HEAD CARD_ANIM_TILE(12, 0)
#define TILE_LEGS CARD_ANIM_TILE(12, 4)
#define TILE_BEAM CARD_ANIM_TILE(0, 8)
#define TILE_SIGHT CARD_ANIM_TILE(4, 8)
#define TILE_BURST CARD_ANIM_TILE(8, 8)
#define TILE_EYE CARD_ANIM_TILE(12, 8)
#define TILE_SHARD_A CARD_ANIM_TILE(14, 8)
#define TILE_SHARD_B CARD_ANIM_TILE(12, 10)
#define TILE_MOTE CARD_ANIM_TILE(14, 10)

/* sprite ids, front to back */
#define ID_SHARDS 0  /* 4 to a Trap (also the motes) */
#define ID_BURSTS 20 /* 1 to a Trap */
#define ID_SIGHTS 25 /* 1 to a Trap */
#define ID_EYES 30   /* 2 */
#define ID_BEAMS 32  /* 2 to a Trap */
#define ID_HEAD 42
#define ID_ARM_L 43
#define ID_ARM_R 44
#define ID_TORSO 45
#define ID_LEGS 46
#define ID_CORE 47   /* the light it forms from */

/* matrices */
#define MTX_PARTS 0  /* 5 */
#define MTX_SIGHTS 5
#define MTX_BEAMS 10
#define MTX_BURSTS 15
#define MTX_CORE 20

#define PAL_BODY CARD_ANIM_PAL_A
#define PAL_ARMS CARD_ANIM_PAL_B
#define PAL_FX CARD_ANIM_PAL_C

#define WHITE CARD_ANIM_RGB(31, 31, 31)
#define SHADE CARD_ANIM_RGB(4, 0, 7) /* a deep violet */

#define CENTER_X 120
#define CENTER_Y 84

/* the frame each part of the animation starts on */
#define AT_FORM 6    /* the parts come out of the card */
#define AT_SCAN 30   /* sights find the Traps */
#define AT_FIRE 56
#define AT_HIT 66    /* the Traps break */
#define AT_LEAVE 90
#define AT_END 114

#define SPRITES_USED 48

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

/* ---- the figure ------------------------------------------------------ */

struct Pose {
  s16 x;
  s16 y;
  s16 size;   /* 256 is the size of the art */
  s16 spread; /* how far apart the parts are: 256 is assembled */
};

/* The figure's middle, in art pixels. */
#define MID_X 40
#define MID_Y 42

static void Part(const struct Pose *p, u8 id, s16 artX, s16 artY, u8 height,
                 u16 tile, u8 palette, u8 matrix) {
  s32 x = (artX - MID_X) * p->size / 256 * p->spread / 256;
  s32 y = (artY - MID_Y) * p->size / 256 * p->spread / 256;

  CardAnim_AffineSprite(id, p->x + x, p->y + y, 32, height, tile, palette, 0,
                        MTX_PARTS + matrix, p->size, p->size, 0);
}

static void Figure(const struct Pose *p) {
  Part(p, ID_HEAD, 40, 16, 32, TILE_HEAD, PAL_BODY, 0);
  Part(p, ID_TORSO, 40, 58, 64, TILE_TORSO, PAL_BODY, 1);
  Part(p, ID_LEGS, 40, 72, 32, TILE_LEGS, PAL_BODY, 2);
  Part(p, ID_ARM_L, 22, 70, 64, TILE_ARM_L, PAL_ARMS, 3);
  Part(p, ID_ARM_R, 58, 70, 64, TILE_ARM_R, PAL_ARMS, 4);
}

static void HideRange(u8 first, u8 count) {
  u8 i;

  for (i = 0; i < count; i++)
    CardAnim_Hide(first + i);
}

/* ---- preparing ------------------------------------------------------- */

void CardAnim_PrepareJinzo(const struct CardAnimContext *ctx) {
  const struct CardAnimLayer *body[3];
  const struct CardAnimLayer *arms[2];
  u8 bodyColors[64];
  u8 armColors[64];
  u8 *art;

  CardAnim_SetPalette(PAL_FX, gJinzoAnimPalette);
  CardAnim_Upload(&gJinzoAnimBeam, TILE_BEAM);
  CardAnim_Upload(&gJinzoAnimSight, TILE_SIGHT);
  CardAnim_Upload(&gJinzoAnimBurst, TILE_BURST);
  CardAnim_Upload(&gJinzoAnimEye, TILE_EYE);
  CardAnim_Upload(&gJinzoAnimShardA, TILE_SHARD_A);
  CardAnim_Upload(&gJinzoAnimShardB, TILE_SHARD_B);
  CardAnim_Upload(&gJinzoAnimMote, TILE_MOTE);

  body[0] = &gJinzoAnimHead;
  body[1] = &gJinzoAnimTorso;
  body[2] = &gJinzoAnimLegs;
  arms[0] = &gJinzoAnimArmL;
  arms[1] = &gJinzoAnimArmR;
  art = CardAnim_LoadArt(JINZO);
  CardAnim_ArtPalette(JINZO, art, body, 3, PAL_BODY, bodyColors);
  CardAnim_ArtPalette(JINZO, art, arms, 2, PAL_ARMS, armColors);
  CardAnim_UploadLayer(JINZO, art, body[0], bodyColors, 32, TILE_HEAD);
  CardAnim_UploadLayer(JINZO, art, body[1], bodyColors, 64, TILE_TORSO);
  CardAnim_UploadLayer(JINZO, art, body[2], bodyColors, 32, TILE_LEGS);
  CardAnim_UploadLayer(JINZO, art, arms[0], armColors, 64, TILE_ARM_L);
  CardAnim_UploadLayer(JINZO, art, arms[1], armColors, 64, TILE_ARM_R);
}

/* ---- the script ------------------------------------------------------ */

void CardAnim_Jinzo(const struct CardAnimContext *ctx) {
  struct CardAnimPoint targets[MAX_ZONES_IN_ROW];
  struct Pose p;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  s16 pan = 0;
  u16 t;
  u8 i;
  u8 n;

  /* If the Traps are in a row near or past the edge of the screen, the board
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

  p.spread = 256;
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 slid; /* how far the board has moved */
    s16 eyeX;
    s16 eyeY;

    CardAnim_Frame();

    slid = Mix(0, pan, t < AT_LEAVE ? EaseInOut(t - 8, 22)
                                    : 256 - EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 2));
    CardAnim_Shake(slid);
    for (i = 0; i < ctx->targetCount; i++) {
      targets[i].x = ctx->targets[i].x;
      targets[i].y = ctx->targets[i].y + slid;
    }

    /* ---- the figure */
    if (t < AT_SCAN) {
      /* out of the card: growing, and the parts closing up */
      s32 along = EaseInOut(t - AT_FORM, AT_SCAN - AT_FORM);

      p.x = Mix(sx, CENTER_X, along);
      p.y = Mix(sy + slid, CENTER_Y, along);
      p.size = Mix(48, 256, along);
      p.spread = Mix(560, 256, EaseInOut(t - AT_FORM - 4, AT_SCAN - AT_FORM - 4));
    }
    else if (t < AT_LEAVE) {
      s16 kick = 0; /* it rocks back as it fires */

      if (t >= AT_FIRE && t < AT_HIT + 8)
        kick = Mix(5, 0, EaseOut(t - AT_FIRE, AT_HIT + 8 - AT_FIRE));
      p.x = CENTER_X;
      p.y = CENTER_Y + CardAnim_Sin((t - AT_SCAN) * 4) * 2 / 256 + kick;
      p.size = 256;
      p.spread = 256;
    }
    else {
      /* it goes back into its card, the way it came out */
      s32 along = EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4);
      s16 from = CENTER_Y + CardAnim_Sin((AT_LEAVE - AT_SCAN) * 4) * 2 / 256;

      p.x = Mix(CENTER_X, sx, along);
      p.y = Mix(from, sy + slid, along);
      p.size = Mix(256, 48, along);
      p.spread = Mix(256, 420, along);
    }
    if (t < AT_FORM || t >= AT_END - 4)
      HideRange(ID_HEAD, 5);
    else
      Figure(&p);
    eyeX = p.x;
    eyeY = p.y + (17 - MID_Y) * p.size / 256;

    /* the light it forms from and returns to */
    if (t < AT_FORM + 12) {
      s16 scale = t < AT_FORM ? Mix(32, 400, EaseOut(t, AT_FORM))
                              : Mix(400, 0, EaseInOut(t - AT_FORM, 12));

      CardAnim_AffineSprite(ID_CORE, t < AT_FORM ? sx : p.x, t < AT_FORM ? sy + slid : p.y,
                            32, 32, TILE_BURST, PAL_FX, CARD_ANIM_BLEND, MTX_CORE,
                            scale, scale, t * 5);
    }
    else if (t >= AT_END - 10) {
      s16 scale = Mix(360, 0, EaseInOut(t - (AT_END - 10), 10));

      CardAnim_AffineSprite(ID_CORE, p.x, p.y, 32, 32, TILE_BURST, PAL_FX,
                            CARD_ANIM_BLEND, MTX_CORE, scale, scale, t * 5);
    }
    else
      CardAnim_Hide(ID_CORE);

    /* motes drawn into the eyes while it takes aim */
    if (t >= AT_SCAN && t < AT_FIRE) {
      for (i = 0; i < 8; i++) {
        u8 age = (t + i * 5) % 20;
        u8 angle = i * 32 + t;
        s16 radius = Mix(46, 4, EaseInOut(age, 20));

        CardAnim_Sprite(ID_SHARDS + i, eyeX + radius * CardAnim_Cos(angle) / 256,
                        eyeY + radius * CardAnim_Sin(angle) / 320, 16, 16,
                        TILE_MOTE, PAL_FX, 0);
      }
    }
    if (t == AT_FIRE)
      HideRange(ID_SHARDS, 20);

    /* ---- the eyes: they light up, and flare when it fires */
    if (t >= AT_SCAN - 4 && t < AT_LEAVE && !(t < AT_SCAN + 4 && (t & 2))) {
      CardAnim_Sprite(ID_EYES, eyeX - 3, eyeY, 16, 16, TILE_EYE, PAL_FX, 0);
      CardAnim_Sprite(ID_EYES + 1, eyeX + 3, eyeY, 16, 16, TILE_EYE, PAL_FX, 0);
    }
    else
      HideRange(ID_EYES, 2);

    /* ---- sights find each Trap, one after another */
    for (i = 0; i < ctx->targetCount; i++) {
      s16 age = t - AT_SCAN - 4 - i * 3;

      if (age < 0 || t >= AT_HIT) {
        CardAnim_Hide(ID_SIGHTS + i);
        continue;
      }
      if (age == 10)
        PlayMusic(SFX_DUEL_COMPUTER_BEEP);
      CardAnim_AffineSprite(ID_SIGHTS + i,
                            Mix(eyeX, targets[i].x, EaseOut(age, 10)),
                            Mix(eyeY, targets[i].y, EaseOut(age, 10)), 32, 32,
                            TILE_SIGHT, PAL_FX, 0, MTX_SIGHTS + i,
                            Mix(440, 256, EaseOut(age, 14)),
                            Mix(440, 256, EaseOut(age, 14)),
                            Mix(96, 0, EaseOut(age, 14)));
    }

    /* ---- beams from the eyes */
    if (t == AT_FIRE)
      PlayMusic(SFX_ATTACK_SUCCESSFUL);
    for (i = 0; i < ctx->targetCount; i++) {
      s32 reach = EaseOut(t - AT_FIRE, 8);

      if (t < AT_FIRE || t >= AT_HIT + 8) {
        HideRange(ID_BEAMS + i * 2, 2);
        continue;
      }
      CardAnim_Line(ID_BEAMS + i * 2, 2, eyeX, eyeY,
                    Mix(eyeX, targets[i].x, reach), Mix(eyeY, targets[i].y, reach),
                    TILE_BEAM, PAL_FX, MTX_BEAMS + i,
                    t < AT_HIT ? 256 + (t & 2 ? 48 : -48)
                               : Mix(304, 16, EaseInOut(t - AT_HIT, 8)));
    }

    /* the Traps shake under the beams */
    if (t >= AT_FIRE + 6 && t < AT_HIT)
      for (i = 0; i < ctx->targetCount; i++)
        CardAnim_JitterCard(ctx->targetCards[i], t & 2 ? 2 : -2);

    /* ---- and break */
    if (t == AT_HIT) {
      CardAnim_RevealBoard();
      PlayMusic(SFX_DESTROY_CARD);
    }
    if (t >= AT_HIT && t < AT_LEAVE) {
      s16 age = t - AT_HIT;

      for (i = 0; i < ctx->targetCount; i++) {
        s16 scale = Mix(96, 400, EaseOut(age, 10));

        if (age < 12)
          CardAnim_AffineSprite(ID_BURSTS + i, targets[i].x, targets[i].y, 32, 32,
                                TILE_BURST, PAL_FX, age > 5 ? CARD_ANIM_BLEND : 0,
                                MTX_BURSTS + i, scale, scale, age * 4);
        else
          CardAnim_Hide(ID_BURSTS + i);
        /* four pieces of the card fly apart and fall */
        for (n = 0; n < 4; n++) {
          s16 vx = n & 1 ? 26 + n * 3 : -26 - n * 3; /* in eighths of a pixel */
          s16 vy = n < 2 ? -34 : -18;

          if (age > 16 && ((age + n) & 1))
            CardAnim_Hide(ID_SHARDS + i * 4 + n);
          else
            CardAnim_Sprite(ID_SHARDS + i * 4 + n, targets[i].x + vx * age / 8,
                            targets[i].y + (vy * age + 2 * age * age) / 8, 16, 16,
                            (n + i) & 1 ? TILE_SHARD_B : TILE_SHARD_A, PAL_FX, 0);
        }
      }
    }
    if (t == AT_LEAVE) {
      HideRange(ID_SHARDS, 20);
      PlayMusic(SFX_TRIBUTE);
    }

    /* ---- flashes */
    if (t >= AT_FIRE && t < AT_FIRE + 6)
      CardAnim_TintBoard(WHITE, CardAnim_Lerp(6, 0, t - AT_FIRE, 5));
    else if (t == AT_FIRE + 6)
      CardAnim_TintBoard(SHADE, 9);
    else if (t >= AT_HIT && t <= AT_HIT + 10)
      CardAnim_TintBoard(t < AT_HIT + 4 ? WHITE : SHADE,
                         t < AT_HIT + 4 ? CardAnim_Lerp(9, 0, t - AT_HIT, 4)
                                        : CardAnim_Lerp(0, 9, t - AT_HIT - 4, 6));
  }
  HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
