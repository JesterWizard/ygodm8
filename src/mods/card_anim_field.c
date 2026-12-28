#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_field.h"

/*
 * Hoshiningen and Witch's Apprentice, the two field boosts that mirror each
 * other: one raises LIGHT and lowers SHADOW monsters, the other the reverse.
 *
 * Each figure is cut out of its card art, grows out of the card, puts on its
 * own show and then sends something to every monster it changes, which gets an
 * arrow up or down as the new ATK and DEF appear.
 */

#define TILE_GLOW CARD_ANIM_TILE(8, 8)
#define TILE_SHOT_UP CARD_ANIM_TILE(12, 8)
#define TILE_SHOT_DOWN CARD_ANIM_TILE(12, 10)
#define TILE_UP CARD_ANIM_TILE(14, 8)
#define TILE_DOWN CARD_ANIM_TILE(14, 10)

/* sprite ids, front to back */
#define ID_ARROWS 0  /* 1 to a target */
#define ID_HITS 10   /* 1 to a target */
#define ID_SHOTS 20  /* 1 to a target */
#define ID_FIGURE 30 /* 8 */
#define ID_GLOW 38
#define ID_SPARKS 39 /* 8, behind the figure */

#define SPRITES_USED 47

/* matrices: the figure's parts have 0..7 */
#define MTX_GLOW 8
#define MTX_SHOT 9 /* up, down */
#define MTX_HIT 11 /* up, down */
#define MTX_SPARK 13

#define PAL_FIGURE CARD_ANIM_PAL_A
#define PAL_FX CARD_ANIM_PAL_C

#define GOLD CARD_ANIM_RGB(31, 27, 10)
#define VIOLET CARD_ANIM_RGB(15, 4, 22)
#define TEAL CARD_ANIM_RGB(1, 5, 8) /* what the board is dimmed to */

#define CENTER_X 120
#define CENTER_Y 80
#define MID_X 40 /* the middle of the art, which the figure is placed by */
#define MID_Y 40

/* the frame each part of the animation starts on */
#define AT_RISE 4   /* it comes out of the card */
#define AT_SHOW 30  /* it winds up */
#define AT_CAST 58  /* and lets go */
#define AT_HIT 76   /* the monsters change */
#define AT_LEAVE 104
#define AT_END 128

void PlayMusic(int);

struct Pose {
  s16 x;
  s16 y;
  s16 size; /* 256 is the size of the art */
  u8 angle; /* the whole figure turned */
};

/* A part of the figure: the box it was cut from, turned by 'turn' about a
   point of the art (the joint that keeps it attached) and squeezed to 'width'
   of its own. */
static void Part(const struct Pose *p, u8 n, const struct CardAnimLayer *layer,
                 u16 tile, s16 pivotX, s16 pivotY, s16 turn, s16 width) {
  u8 own = turn;
  s32 x = (layer->left + 16 - pivotX) * width / 256;
  s32 y = layer->top + layer->height / 2 - pivotY;
  s32 ax = pivotX - MID_X + (x * CardAnim_Cos(own) - y * CardAnim_Sin(own)) / 256;
  s32 ay = pivotY - MID_Y + (x * CardAnim_Sin(own) + y * CardAnim_Cos(own)) / 256;
  s32 sx = (ax * CardAnim_Cos(p->angle) - ay * CardAnim_Sin(p->angle)) / 256;
  s32 sy = (ax * CardAnim_Sin(p->angle) + ay * CardAnim_Cos(p->angle)) / 256;

  CardAnim_AffineSprite(ID_FIGURE + n, p->x + sx * p->size / 256,
                        p->y + sy * p->size / 256, 32, layer->height, tile,
                        PAL_FIGURE, 0, n, p->size * width / 256, p->size,
                        p->angle + own);
}

/* Out of the card to the middle of the screen, and back into it at the end.
   Returns FALSE while there is nothing to show. */
static u8 Place(struct Pose *p, u16 t, s16 cardX, s16 cardY) {
  s32 along = t < AT_LEAVE
                ? CardAnim_EaseInOut(t - AT_RISE, AT_SHOW - AT_RISE)
                : 256 - CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4);

  p->x = CardAnim_Mix(cardX, CENTER_X, along);
  p->y = CardAnim_Mix(cardY, CENTER_Y, along);
  p->size = CardAnim_Mix(40, 256, along);
  p->angle = 0;
  if (t < AT_RISE || t >= AT_END - 4) {
    CardAnim_HideRange(ID_FIGURE, 8);
    return FALSE;
  }
  return TRUE;
}

/* Does this target gain from a boost to 'attribute'? */
static u8 Gains(const struct CardAnimContext *ctx, u8 i, u8 attribute) {
  u8 zone = ctx->targetCards[i];

  SetCardInfo(gFixedZones[zone / MAX_ZONES_IN_ROW][zone % MAX_ZONES_IN_ROW]->id);
  return gCardInfo.attribute == attribute;
}

/* The board slides to bring the other side's monsters into view, and back. */
static s16 Slide(const struct CardAnimContext *ctx, u16 t) {
  s16 slid = CardAnim_Mix(0, CardAnim_Pan(ctx),
                          t < AT_LEAVE
                            ? CardAnim_EaseInOut(t - AT_SHOW, AT_CAST - AT_SHOW - 4)
                            : 256 - CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4));

  CardAnim_Shake(slid);
  return slid;
}

/* What the figure sends out from x,y, and the arrows where it lands. */
static void Boosts(const struct CardAnimContext *ctx, u16 gains, u16 t, s16 x,
                   s16 y, s16 slid) {
  u8 i;

  for (i = 0; i < ctx->targetCount; i++) {
    u8 up = gains >> i & 1;
    s16 tx = ctx->targets[i].x;
    s16 ty = ctx->targets[i].y + slid;
    s16 flight = t - AT_CAST - (i & 3); /* they don't leave as one */
    s16 age = t - AT_HIT;
    s32 along = CardAnim_EaseInOut(flight, AT_HIT - AT_CAST - 3);

    if (flight >= 0 && t < AT_HIT) {
      /* in an arc: the gifts go high, the curses low */
      s16 bend = CardAnim_Sin(along / 2) * (up ? -34 : 26) / 256;
      s16 scale = up ? 320 : 280;

      CardAnim_AffineSprite(ID_SHOTS + i, CardAnim_Mix(x, tx, along),
                            CardAnim_Mix(y, ty, along) + bend, 16, 16,
                            up ? TILE_SHOT_UP : TILE_SHOT_DOWN, PAL_FX, 0,
                            MTX_SHOT + !up, scale, scale, t * (up ? 12 : -8));
    }
    else
      CardAnim_Hide(ID_SHOTS + i);

    if (age >= 0 && age < 14) {
      s16 scale = CardAnim_Mix(160, 500, CardAnim_EaseOut(age, 14));

      CardAnim_AffineSprite(ID_HITS + i, tx, ty, 16, 16,
                            up ? TILE_SHOT_UP : TILE_SHOT_DOWN, PAL_FX,
                            age > 6 ? CARD_ANIM_BLEND : 0, MTX_HIT + !up, scale,
                            scale, age * (up ? 9 : -9));
    }
    else
      CardAnim_Hide(ID_HITS + i);

    if (age >= 2 && t < AT_END - 14) {
      s16 drift = CardAnim_Mix(8, -6, CardAnim_EaseOut(age - 2, 30));

      CardAnim_Sprite(ID_ARROWS + i, tx, ty + (up ? drift : -drift), 16, 16,
                      up ? TILE_UP : TILE_DOWN, PAL_FX, 0);
    }
    else
      CardAnim_Hide(ID_ARROWS + i);
  }
}

static u16 Gainers(const struct CardAnimContext *ctx, u8 attribute) {
  u16 gains = 0;
  u8 i;

  for (i = 0; i < ctx->targetCount; i++)
    if (Gains(ctx, i, attribute))
      gains |= 1 << i;
  return gains;
}

/* Cuts the parts out of the art, one palette between them. */
static void Cut(u16 cardId, const struct CardAnimLayer *const *layers,
                const u16 *tiles, u8 count) {
  u8 colors[64];
  u8 *art = CardAnim_LoadArt(cardId);
  u8 i;

  CardAnim_ArtPalette(cardId, art, layers, count, PAL_FIGURE, colors);
  for (i = 0; i < count; i++)
    CardAnim_UploadLayer(cardId, art, layers[i], colors, layers[i]->height,
                         tiles[i]);
}

static void UploadCommon(void) {
  CardAnim_SetPalette(PAL_FX, gFieldAnimPalette);
  CardAnim_Upload(&gFieldAnimUp, TILE_UP);
  CardAnim_Upload(&gFieldAnimDown, TILE_DOWN);
}

/* ---- Hoshiningen ----------------------------------------------------- */

/*
 * The star tumbles out of its card with its ribbons streaming, rocks and kicks
 * its boots, turns one cartwheel and flings stars: gold ones to the LIGHT
 * monsters, cold ones to the SHADOW monsters.
 */

void CardAnim_PrepareHoshiningen(const struct CardAnimContext *ctx) {
  const struct CardAnimLayer *layers[7];
  u16 tiles[7];

  UploadCommon();
  CardAnim_Upload(&gFieldAnimGoldGlow, TILE_GLOW);
  CardAnim_Upload(&gFieldAnimGoldStar, TILE_SHOT_UP);
  CardAnim_Upload(&gFieldAnimDimStar, TILE_SHOT_DOWN);

  layers[0] = &gFieldAnimStarL;
  tiles[0] = CARD_ANIM_TILE(0, 0);
  layers[1] = &gFieldAnimStarR;
  tiles[1] = CARD_ANIM_TILE(4, 0);
  layers[2] = &gFieldAnimRibbonTop;
  tiles[2] = CARD_ANIM_TILE(8, 0);
  layers[3] = &gFieldAnimRibbonLow;
  tiles[3] = CARD_ANIM_TILE(8, 4);
  layers[4] = &gFieldAnimRibbonSide;
  tiles[4] = CARD_ANIM_TILE(12, 0);
  layers[5] = &gFieldAnimLegL;
  tiles[5] = CARD_ANIM_TILE(12, 4);
  layers[6] = &gFieldAnimLegR;
  tiles[6] = CARD_ANIM_TILE(0, 8);
  Cut(HOSHININGEN, layers, tiles, 7);
}

void CardAnim_Hoshiningen(const struct CardAnimContext *ctx) {
  struct Pose p;
  u16 gains = Gainers(ctx, ATTRIBUTE_LIGHT);
  u16 t;
  u8 i;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 slid;

    CardAnim_Frame();
    slid = Slide(ctx, t);
    if (Place(&p, t, ctx->source.x, ctx->source.y + slid)) {
      s16 wave = CardAnim_Sin(t * 9);
      s16 kick = CardAnim_Sin(t * 13);

      p.y += CardAnim_Sin(t * 6) * 3 / 256;
      if (t < AT_SHOW) /* tumbling out of the card, one full turn */
        p.angle = CardAnim_Mix(0, 256, CardAnim_EaseOut(t - AT_RISE, AT_SHOW - AT_RISE));
      else if (t < AT_CAST - 14) /* a jaunty rock from side to side */
        p.angle = CardAnim_Sin((t - AT_SHOW) * 9) * 18 / 256;
      else if (t < AT_CAST + 6) {
        /* the cartwheel that throws the stars */
        s32 along = CardAnim_EaseInOut(t - AT_CAST + 14, 20);

        p.angle = CardAnim_Mix(0, 256, along);
        p.size = 256 + CardAnim_Sin(along / 2) * 48 / 256;
      }
      else if (t >= AT_LEAVE) /* and it spins back in */
        p.angle = CardAnim_Mix(0, -256, CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4));

      Part(&p, 0, &gFieldAnimLegL, CARD_ANIM_TILE(12, 4), 22, 58, kick * 26 / 256, 256);
      Part(&p, 1, &gFieldAnimLegR, CARD_ANIM_TILE(0, 8), 54, 47, -kick * 26 / 256, 256);
      Part(&p, 2, &gFieldAnimStarL, CARD_ANIM_TILE(0, 0), 34, 30, 0, 256);
      Part(&p, 3, &gFieldAnimStarR, CARD_ANIM_TILE(4, 0), 34, 30, 0, 256);
      Part(&p, 4, &gFieldAnimRibbonTop, CARD_ANIM_TILE(8, 0), 50, 16, wave * 16 / 256, 256);
      Part(&p, 5, &gFieldAnimRibbonLow, CARD_ANIM_TILE(8, 4), 26, 62,
           CardAnim_Sin(t * 9 + 80) * 18 / 256, 256);
      Part(&p, 6, &gFieldAnimRibbonSide, CARD_ANIM_TILE(12, 0), 18, 64,
           CardAnim_Sin(t * 9 + 160) * 16 / 256, 256);
    }

    /* little stars circling it */
    for (i = 0; i < 8; i++) {
      u8 angle = i * 32 + t * 3;
      s16 radius = CardAnim_Mix(12, 58, CardAnim_EaseOut(t - AT_SHOW + 8, 20));
      s16 scale = 128 + CardAnim_Sin(t * 10 + i * 64) * 56 / 256;

      if (t < AT_SHOW - 8 || t >= AT_CAST)
        CardAnim_Hide(ID_SPARKS + i);
      else
        CardAnim_AffineSprite(ID_SPARKS + i, p.x + CardAnim_Cos(angle) * radius / 256,
                              p.y + CardAnim_Sin(angle) * radius / 320, 16, 16,
                              TILE_SHOT_UP, PAL_FX, 0, MTX_SPARK, scale, scale,
                              t * 4);
    }
    /* light bursts out behind it as it throws */
    if (t >= AT_CAST - 6 && t < AT_CAST + 12) {
      s16 scale = CardAnim_Mix(96, 500, CardAnim_EaseOut(t - AT_CAST + 6, 18));

      CardAnim_AffineSprite(ID_GLOW, p.x, p.y, 32, 32, TILE_GLOW, PAL_FX,
                            CARD_ANIM_BLEND, MTX_GLOW, scale, scale, 0);
    }
    else
      CardAnim_Hide(ID_GLOW);

    Boosts(ctx, gains, t, p.x, p.y, slid);
    if (t == AT_CAST)
      PlayMusic(SFX_TRIBUTE);
    if (t == AT_HIT) {
      CardAnim_RevealBoard();
      PlayMusic(SFX_ATTACK_SUCCESSFUL);
    }
    if (t >= AT_CAST && t < AT_CAST + 8)
      CardAnim_TintBoard(GOLD, CardAnim_Lerp(10, 0, t - AT_CAST, 8));
    else if (t >= AT_HIT + 8 && t <= AT_HIT + 20) /* and the dark comes back */
      CardAnim_TintBoard(TEAL, CardAnim_Lerp(0, 9, t - AT_HIT - 8, 12));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}

/* ---- Witch's Apprentice ---------------------------------------------- */

/*
 * The apprentice rises with her wings folded, opens them and beats them, draws
 * her broom back and sweeps it across: violet orbs go to the SHADOW monsters
 * and dark ones drag the LIGHT monsters down.
 */

#define GRIP_X 60 /* the hand the broom turns in */
#define GRIP_Y 38

void CardAnim_PrepareWitchsApprentice(const struct CardAnimContext *ctx) {
  const struct CardAnimLayer *layers[5];
  u16 tiles[5];

  UploadCommon();
  CardAnim_Upload(&gFieldAnimVioletGlow, TILE_GLOW);
  CardAnim_Upload(&gFieldAnimVioletOrb, TILE_SHOT_UP);
  CardAnim_Upload(&gFieldAnimNightOrb, TILE_SHOT_DOWN);

  layers[0] = &gFieldAnimWingL;
  tiles[0] = CARD_ANIM_TILE(0, 0);
  layers[1] = &gFieldAnimGirlL;
  tiles[1] = CARD_ANIM_TILE(8, 0);
  layers[2] = &gFieldAnimGirlR;
  tiles[2] = CARD_ANIM_TILE(12, 0);
  layers[3] = &gFieldAnimBroomTop;
  tiles[3] = CARD_ANIM_TILE(0, 8);
  layers[4] = &gFieldAnimBroomLow;
  tiles[4] = CARD_ANIM_TILE(4, 8);
  Cut(WITCHS_APPRENTICE, layers, tiles, 5);
}

void CardAnim_WitchsApprentice(const struct CardAnimContext *ctx) {
  struct Pose p;
  struct Pose other;
  u16 gains = Gainers(ctx, ATTRIBUTE_SHADOW);
  u16 t;
  u8 i;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 broom = 0; /* the broom's turn, clockwise */
    s16 slid;

    CardAnim_Frame();
    slid = Slide(ctx, t);
    if (Place(&p, t, ctx->source.x, ctx->source.y + slid)) {
      /* the wings: folded in the card, then open and beating */
      s16 spread = CardAnim_Mix(96, 256, CardAnim_EaseOut(t - AT_SHOW + 8, 14));
      s16 beat = t < AT_SHOW + 4 ? 0 : CardAnim_Sin((t - AT_SHOW - 4) * 11);

      if (t >= AT_LEAVE)
        spread = CardAnim_Mix(256, 96, CardAnim_EaseInOut(t - AT_LEAVE, 14));
      p.y += beat * 3 / 256;
      if (t >= AT_SHOW + 6 && t < AT_CAST) /* she draws the broom back */
        broom = CardAnim_Mix(0, 30, CardAnim_EaseInOut(t - AT_SHOW - 6, 20));
      else if (t >= AT_CAST && t < AT_CAST + 10) /* and sweeps */
        broom = CardAnim_Mix(30, -72, CardAnim_EaseOut(t - AT_CAST, 10));
      else if (t >= AT_CAST + 10)
        broom = CardAnim_Mix(-72, 0, CardAnim_EaseInOut(t - AT_CAST - 22, 20));
      p.angle = broom / 8; /* she leans with it */

      Part(&p, 0, &gFieldAnimBroomTop, CARD_ANIM_TILE(0, 8), GRIP_X, GRIP_Y, broom, 256);
      Part(&p, 1, &gFieldAnimBroomLow, CARD_ANIM_TILE(4, 8), GRIP_X, GRIP_Y, broom, 256);
      Part(&p, 2, &gFieldAnimGirlL, CARD_ANIM_TILE(8, 0), MID_X, MID_Y, 0, 256);
      Part(&p, 3, &gFieldAnimGirlR, CARD_ANIM_TILE(12, 0), MID_X, MID_Y, 0, 256);
      Part(&p, 4, &gFieldAnimWingL, CARD_ANIM_TILE(0, 0), 28, 40, beat * 16 / 256, spread);
      other = p; /* the same wing, mirrored, on the other shoulder */
      other.x += 26 * p.size / 256;
      Part(&other, 5, &gFieldAnimWingL, CARD_ANIM_TILE(0, 0), 28, 40, -beat * 16 / 256, -spread);
    }

    /* motes drawn to the bristles as the broom goes back */
    for (i = 0; i < 8; i++) {
      u8 age = (t + i * 3) % 16;
      u8 angle = i * 32 - t * 2;
      s16 radius = CardAnim_Mix(48, 6, CardAnim_EaseInOut(age, 16));
      s16 scale = CardAnim_Mix(200, 80, CardAnim_EaseInOut(age, 16));

      if (t < AT_SHOW + 6 || t >= AT_CAST)
        CardAnim_Hide(ID_SPARKS + i);
      else
        CardAnim_AffineSprite(ID_SPARKS + i, p.x + 28 + CardAnim_Cos(angle) * radius / 256,
                              p.y - 24 + CardAnim_Sin(angle) * radius / 300, 16, 16,
                              TILE_SHOT_UP, PAL_FX, 0, MTX_SPARK, scale, scale, 0);
    }
    if (t >= AT_CAST && t < AT_CAST + 14) {
      s16 scale = CardAnim_Mix(128, 480, CardAnim_EaseOut(t - AT_CAST, 14));

      CardAnim_AffineSprite(ID_GLOW, p.x, p.y - 20, 32, 32, TILE_GLOW, PAL_FX,
                            CARD_ANIM_BLEND, MTX_GLOW, scale, scale, 0);
    }
    else
      CardAnim_Hide(ID_GLOW);

    Boosts(ctx, gains, t, p.x, p.y - 20, slid);
    if (t == AT_CAST)
      PlayMusic(SFX_TRIBUTE);
    if (t == AT_HIT) {
      CardAnim_RevealBoard();
      PlayMusic(SFX_ATTACK_SUCCESSFUL);
    }
    if (t >= AT_CAST && t < AT_CAST + 8)
      CardAnim_TintBoard(VIOLET, CardAnim_Lerp(12, 0, t - AT_CAST, 8));
    else if (t >= AT_HIT + 8 && t <= AT_HIT + 20) /* and the dark comes back */
      CardAnim_TintBoard(TEAL, CardAnim_Lerp(0, 9, t - AT_HIT - 8, 12));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
