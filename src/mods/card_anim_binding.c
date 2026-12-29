#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_binding.h"

/*
 * Spellbinding Circle: the circle on the card rises out of it and comes to
 * life, its wheel turning one way and its middle the other. Then it throws a
 * small circle onto each of the other side's monsters, which closes around it
 * and takes its strength.
 */

#define PIECES 9 /* four jewels, four arcs and the middle */

#define TILE_PIECE(i) CARD_ANIM_TILE(((i) & 3) * 4, ((i) >> 2) * 4)
#define TILE_BINDING CARD_ANIM_TILE(4, 8)
#define TILE_GLOW CARD_ANIM_TILE(8, 8)
#define TILE_DOWN CARD_ANIM_TILE(12, 8)
#define TILE_SPARK CARD_ANIM_TILE(14, 8)

/* sprite ids, front to back */
#define ID_ARROWS 0   /* 5 */
#define ID_BINDINGS 5 /* 5 */
#define ID_PIECES 10  /* 9 */
#define ID_GLOW 19
#define ID_SPARKS 20  /* 8 */
#define SPRITES_USED 28

/* matrices */
#define MTX_WHEEL 0
#define MTX_MIDDLE 2
#define MTX_GLOW 3
#define MTX_BINDINGS 4 /* 5 */

#define PAL_ART CARD_ANIM_PAL_A
#define PAL_FX CARD_ANIM_PAL_C

#define CYAN CARD_ANIM_RGB(8, 31, 26)
#define NIGHT CARD_ANIM_RGB(1, 3, 7)

#define CENTER_X 120
#define CENTER_Y 80
#define ART_CX 40 /* the middle of the circle on the art */
#define ART_CY 40

/* the frame each part of the animation starts on */
#define AT_RISE 4   /* it comes out of the card */
#define AT_SPIN 28  /* and starts to turn */
#define AT_CAST 58  /* the small circles leave */
#define AT_CLOSE 76 /* they close */
#define AT_HIT 86   /* the monsters weaken */
#define AT_LEAVE 116
#define AT_END 140

void PlayMusic(int);

/* One piece of the circle, turned about its middle. size is 256 for the size of
   the art. */
static void Piece(u8 n, const struct CardAnimLayer *layer, s16 x, s16 y,
                  s16 size, u8 turn, u8 matrix) {
  s32 ax = layer->left + 16 - ART_CX;
  s32 ay = layer->top + 16 - ART_CY;
  s32 rx = (ax * CardAnim_Cos(turn) - ay * CardAnim_Sin(turn)) / 256;
  s32 ry = (ax * CardAnim_Sin(turn) + ay * CardAnim_Cos(turn)) / 256;

  CardAnim_AffineSprite(ID_PIECES + n, x + rx * size / 256, y + ry * size / 256,
                        32, 32, TILE_PIECE(n), PAL_ART, 0, matrix, size, size,
                        turn);
}

static const struct CardAnimLayer *const sPieces[PIECES] = {
  &gBindingAnimJewelTop,    &gBindingAnimJewelRight, &gBindingAnimJewelBottom,
  &gBindingAnimJewelLeft,   &gBindingAnimArcSE,      &gBindingAnimArcSW,
  &gBindingAnimArcNW,       &gBindingAnimArcNE,      &gBindingAnimMiddle,
};

/* The band and its jewels turn as one wheel (they only fit together that way)
   and the middle turns against it. More sprites than these overrun what the
   screen can draw on one line. */
static void Circle(s16 x, s16 y, s16 size, u8 wheel, u8 middle) {
  u8 i;

  for (i = 0; i < PIECES - 1; i++)
    Piece(i, sPieces[i], x, y, size, wheel, MTX_WHEEL);
  Piece(PIECES - 1, sPieces[PIECES - 1], x, y, size, middle, MTX_MIDDLE);
}

void CardAnim_PrepareBinding(const struct CardAnimContext *ctx) {
  u8 colors[64];
  u8 *art;
  u8 i;

  CardAnim_SetPalette(PAL_FX, gBindingAnimPalette);
  CardAnim_Upload(&gBindingAnimBinding, TILE_BINDING);
  CardAnim_Upload(&gBindingAnimGlow, TILE_GLOW);
  CardAnim_Upload(&gBindingAnimDown, TILE_DOWN);
  CardAnim_Upload(&gBindingAnimSpark, TILE_SPARK);

  art = CardAnim_LoadArt(SPELLBINDING_CIRCLE);
  CardAnim_ArtPalette(SPELLBINDING_CIRCLE, art, sPieces, PIECES, PAL_ART, colors);
  for (i = 0; i < PIECES; i++)
    CardAnim_UploadLayer(SPELLBINDING_CIRCLE, art, sPieces[i], colors, 32,
                         TILE_PIECE(i));
}

void CardAnim_Binding(const struct CardAnimContext *ctx) {
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  s16 pan = 0;
  u8 wheel = 0;
  u8 middle = 0;
  u16 t;
  u8 i;

  /* bring their row down to where the circles can be seen closing */
  if (ctx->targetCount && ctx->targets[0].y < 56)
    pan = 56 - ctx->targets[0].y;
  else if (ctx->targetCount && ctx->targets[0].y > 128)
    pan = 128 - ctx->targets[0].y;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 slid;
    s16 homeY;
    s16 speed;

    CardAnim_Frame();
    slid = CardAnim_Mix(0, pan,
                        t < AT_LEAVE
                          ? CardAnim_EaseInOut(t - AT_CAST + 8, 20)
                          : 256 - CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4));
    CardAnim_Shake(slid + (t >= AT_HIT && t < AT_HIT + 8 ? (t & 2 ? 2 : -2) : 0));
    homeY = CENTER_Y + slid / 4;

    /* ---- the circle */
    speed = t < AT_SPIN ? 1 : t < AT_CAST ? CardAnim_Mix(1, 7, CardAnim_EaseInOut(t - AT_SPIN, 26)) : 2;
    wheel += speed;
    middle -= speed * 3;
    if (t < AT_RISE || t >= AT_END - 4)
      CardAnim_HideRange(ID_PIECES, PIECES);
    else if (t < AT_SPIN) {
      s32 along = CardAnim_EaseInOut(t - AT_RISE, AT_SPIN - AT_RISE);

      Circle(CardAnim_Mix(sx, CENTER_X, along), CardAnim_Mix(sy, CENTER_Y, along),
             CardAnim_Mix(40, 256, along), 0, 0);
    }
    else if (t < AT_LEAVE) {
      s32 away = CardAnim_EaseInOut(t - AT_CAST, 18);
      /* it swells as it charges and snaps back as it lets go */
      s16 size = t < AT_CAST
                   ? CardAnim_Mix(256, 296, CardAnim_EaseInOut(t - AT_SPIN, AT_CAST - AT_SPIN)) +
                       CardAnim_Sin(t * 20) * (t - AT_SPIN) / 512
                   : CardAnim_Mix(296, 176, away);

      /* and then it drops clear of the monsters */
      Circle(CENTER_X, CardAnim_Mix(homeY, homeY + 48, away), size, wheel, middle);
    }
    else {
      s32 along = CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4);

      Circle(CardAnim_Mix(CENTER_X, sx, along),
             CardAnim_Mix(homeY + 48, sy + slid, along),
             CardAnim_Mix(176, 40, along), wheel, middle);
    }

    /* ---- a small circle to each monster */
    for (i = 0; i < ctx->targetCount; i++) {
      s16 flight = t - AT_CAST - i * 2;
      s16 tx = ctx->targets[i].x;
      s16 ty = ctx->targets[i].y + slid;
      s16 x = tx;
      s16 y = ty;
      s16 scale = 440;
      u8 turn = t * 5;
      u8 flags = 0;

      if (flight < 0 || t >= AT_LEAVE + 8) {
        CardAnim_Hide(ID_BINDINGS + i);
        CardAnim_Hide(ID_ARROWS + i);
        continue;
      }
      if (t < AT_CLOSE) {
        s32 along = CardAnim_EaseInOut(flight, 14);

        x = CardAnim_Mix(CENTER_X, tx, along);
        y = CardAnim_Mix(homeY, ty, along);
        scale = CardAnim_Mix(128, 440, along);
      }
      else if (t < AT_HIT)
        /* it draws tight, faster at the end */
        scale = CardAnim_Mix(440, 256, (t - AT_CLOSE) * (t - AT_CLOSE) * 256 /
                                         ((AT_HIT - AT_CLOSE) * (AT_HIT - AT_CLOSE)));
      else {
        turn = AT_HIT * 5 + (t - AT_HIT) * 2;
        scale = 256 + CardAnim_Sin((t - AT_HIT) * 14) * 20 / 256;
        if (t >= AT_LEAVE) { /* and sinks into the card */
          flags = CARD_ANIM_BLEND;
          scale = CardAnim_Mix(256, 64, CardAnim_EaseInOut(t - AT_LEAVE, 8));
        }
      }
      CardAnim_AffineSprite(ID_BINDINGS + i, x, y, 32, 32, TILE_BINDING, PAL_FX,
                            flags, MTX_BINDINGS + i, scale, scale, turn);
      if (t >= AT_HIT + 2 && t < AT_LEAVE)
        CardAnim_Sprite(ID_ARROWS + i, tx,
                        ty + CardAnim_Mix(-10, 6, CardAnim_EaseOut(t - AT_HIT - 2, 26)),
                        16, 16, TILE_DOWN, PAL_FX, 0);
      else
        CardAnim_Hide(ID_ARROWS + i);
    }

    /* ---- light drawn into the circle */
    for (i = 0; i < 8; i++) {
      u8 angle = i * 32 - t * 3;
      s16 radius = CardAnim_Mix(72, 20, CardAnim_EaseInOut((t + i * 3) % 16, 16));

      if (t < AT_SPIN || t >= AT_CAST)
        CardAnim_Hide(ID_SPARKS + i);
      else
        CardAnim_Sprite(ID_SPARKS + i, CENTER_X + CardAnim_Cos(angle) * radius / 256,
                        homeY + CardAnim_Sin(angle) * radius / 256, 16, 16,
                        TILE_SPARK, PAL_FX, 0);
    }
    if (t >= AT_CAST - 4 && t < AT_CAST + 14) {
      s16 scale = CardAnim_Mix(96, 500, CardAnim_EaseOut(t - AT_CAST + 4, 18));

      CardAnim_AffineSprite(ID_GLOW, CENTER_X, homeY, 32, 32, TILE_GLOW, PAL_FX,
                            CARD_ANIM_BLEND, MTX_GLOW, scale, scale, 0);
    }
    else
      CardAnim_Hide(ID_GLOW);

    /* ---- their strength is taken */
    if (t == AT_SPIN || t == AT_CAST)
      PlayMusic(SFX_TRIBUTE);
    if (t == AT_HIT) {
      CardAnim_RevealBoard();
      PlayMusic(SFX_ATTACK_SUCCESSFUL);
    }
    if (t >= AT_HIT && t < AT_HIT + 8)
      CardAnim_TintBoard(CYAN, CardAnim_Lerp(12, 0, t - AT_HIT, 8));
    else if (t >= AT_HIT + 8 && t <= AT_HIT + 20)
      CardAnim_TintBoard(NIGHT, CardAnim_Lerp(0, 9, t - AT_HIT - 8, 12));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
