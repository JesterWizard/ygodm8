#include "global.h"
#include "mods.h"
#include "duel.h"
#include "constants/music_ids.h"
#include "card_anim_fx.h"
#include "card_anim_keto_frames.h"

/*
 * Dian Keto the Cure Master: 5000 life points for whoever plays it. The card
 * turns into a pool of light and she rises out of it with the orb in her hands,
 * as on her card. The orb swells, she opens her hands, and it flies to that
 * player's life points on the board, which count up as it goes into them. She
 * sinks back into the light. See tools/mods/gen_keto_frames.py.
 */

/* The speeds, in 60ths of a second. */
#define CARD_TICKS 9   /* the card turns into light */
#define RISE_TICKS 4   /* each drawing of her coming up */
#define HOLD_TICKS 4   /* and of the orb swelling */
#define OPEN_TICKS 3   /* and of her hands opening */
#define FLIGHT_TICKS 20
#define COUNT_TICKS 30 /* the life points counting up */
#define STAY_TICKS 10  /* how long she stays after they start to */
#define SINK_TICKS 4
#define AFTER_TICKS 10 /* a look at the new number */

/* the drawings */
#define RISE 0
#define HOLD 5
#define OPEN 11
#define SINK 15
#define FRAMES 19
#define HELD 2 /* of the opening ones, how many still have the orb */

#define AT_RISE 6
#define AT_HOLD (AT_RISE + (HOLD - RISE) * RISE_TICKS)
#define AT_OPEN (AT_HOLD + (OPEN - HOLD) * HOLD_TICKS)
#define AT_FLY (AT_OPEN + HELD * OPEN_TICKS)
#define AT_HIT (AT_FLY + FLIGHT_TICKS)
#define AT_SINK (AT_HIT + STAY_TICKS)
#define AT_GONE (AT_SINK + (FRAMES - SINK) * SINK_TICKS)
#define AT_COUNTED (AT_HIT + COUNT_TICKS)
#define AT_END (AT_COUNTED + AFTER_TICKS)

/* tiles, columns 12 to 15 */
#define TILE_ORB CARD_ANIM_TILE(12, 0)
#define TILE_RING CARD_ANIM_TILE(12, 4) /* its upper half */
#define TILE_SPARK CARD_ANIM_TILE(12, 6)

#define GLINTS 8
#define ID_DIGITS 0 /* 5 */
#define ID_SPARK 5
#define ID_ORB 13
#define ID_RING 14 /* 2 */
#define ID_CARD 16
#define SPRITES_USED 34

#define MTX_ORB 1
#define MTX_RING 2 /* 2 */
#define MTX_DIGITS 4
#define MTX_CARD 5
#define MTX_SPARK 6 /* 8 */

#define PAL CARD_ANIM_PAL_B
#define DUSK CARD_ANIM_RGB(1, 3, 7)
#define SPRING CARD_ANIM_RGB(18, 31, 20)

#define FLOOR 40      /* her pool, below the middle of the drawing */
#define HALF_WIDTH 46
#define ARC 6          /* how high the orb swings on its way */
#define THEIR_LIFE_Y 100 /* where the board slides to for the opponent */

void PlayMusic(int);

void CardAnim_PrepareKeto(const struct CardAnimContext *ctx) {
  struct CardAnimGfx ring = gFxKetoRing;

  CardAnim_FxPrepare(ctx, &gFxKeto);
  CardAnim_SetPalette(PAL, gFxKetoStampPalette);
  CardAnim_Upload(&gFxKetoOrb, TILE_ORB);
  ring.height = 2;
  CardAnim_Upload(&ring, TILE_RING);
  CardAnim_Upload(&gFxKetoSpark, TILE_SPARK);
}

static u8 FrameAt(u16 t) {
  u16 n;

  if (t < AT_RISE)
    return RISE;
  if (t < AT_HOLD)
    return RISE + (t - AT_RISE) / RISE_TICKS;
  if (t < AT_OPEN)
    return HOLD + (t - AT_HOLD) / HOLD_TICKS;
  if (t < AT_SINK) {
    n = (t - AT_OPEN) / OPEN_TICKS;
    /* then she stays, breathing */
    return n < SINK - OPEN ? OPEN + n : SINK - 1 - n / 2 % 2;
  }
  n = (t - AT_SINK) / SINK_TICKS;
  return n < FRAMES - SINK ? SINK + n : FRAMES - 1;
}

/* The orb k ticks after she lets it go: off her hands to the side, clear of
   her face, and into the life points. */
static void OrbAt(struct CardAnimPoint from, struct CardAnimPoint to, s16 k,
                  s16 *x, s16 *y) {
  s32 up = CardAnim_EaseInOut(k, FLIGHT_TICKS);
  s32 along = (CardAnim_EaseOut(k, FLIGHT_TICKS) + up) / 2;
  s32 over = k < 0 ? 0 : k >= FLIGHT_TICKS ? 128 : k * 128 / FLIGHT_TICKS;

  *x = CardAnim_Mix(from.x, to.x, along);
  *y = CardAnim_Mix(from.y, to.y, up) - CardAnim_Sin(over) * ARC / 256;
}

static void Spark(u8 i, s16 x, s16 y, s16 size) {
  CardAnim_AffineSprite(ID_SPARK + i, x, y, 16, 16, TILE_SPARK, PAL, 0,
                        MTX_SPARK + i, size, size, 0);
}

/* A trail behind the orb, then glints going up from the life points. */
static void Sparks(u16 t, struct CardAnimPoint from, struct CardAnimPoint life) {
  u8 i;

  for (i = 0; i < GLINTS; i++) {
    s16 born = AT_FLY + 3 + i * 2;
    s16 age = t - born;

    if (age >= 0 && age < 12 && born < AT_HIT) {
      s16 x, y;

      OrbAt(from, life, born - AT_FLY - 2, &x, &y);
      Spark(i, x + (i & 1 ? 4 : -4), y + age / 2, CardAnim_Lerp(240, 40, age, 12));
      continue;
    }
    age = t - AT_HIT - i * 3;
    if (t >= AT_HIT && age >= 0 && age < 18) {
      Spark(i, life.x - 21 + i * 3 % 8 * 6, life.y + 2 - age * (3 + (i & 1)) / 4,
            CardAnim_Sin(age * 7) * 220 / 256);
      continue;
    }
    CardAnim_Hide(ID_SPARK + i);
  }
}

void CardAnim_Keto(const struct CardAnimContext *ctx) {
  static const u16 sSlots[5] = {
    CARD_ANIM_TILE(14, 6), CARD_ANIM_TILE(12, 8), CARD_ANIM_TILE(14, 8),
    CARD_ANIM_TILE(12, 10), CARD_ANIM_TILE(14, 10),
  };
  u8 player = ctx->healedPlayer;
  struct CardAnimPoint home = CardAnim_LifePoints(player);
  struct CardAnimPoint life = home;
  struct CardAnimPoint orb;
  u16 digitTiles[5];
  u8 digits = CardAnim_FxNumber(&gFxKetoDigits, ctx->healed, sSlots,
                                ARRAY_COUNT(sSlots), digitTiles);
  s16 slide = 0;
  /* she stands on the card, clear of the life points */
  s16 x = ctx->source.x;
  s16 floor = ctx->source.y;
  s16 first; /* the middle of the first figure of the number */
  u8 shown = 0;
  u16 t;
  u8 i;

  if (player == DUEL_PLAYER) {
    if (x < 56 + HALF_WIDTH)
      x = 56 + HALF_WIDTH;
    first = 10;
  }
  else {
    if (x > 184 - HALF_WIDTH)
      x = 184 - HALF_WIDTH;
    /* their card lies at the top: the board slides down to give her room, and
       she stands at the near edge of their side */
    slide = THEIR_LIFE_Y - home.y;
    first = DISPLAY_WIDTH - 10 - (digits - 1) * 11;
  }
  if (x < HALF_WIDTH)
    x = HALF_WIDTH;
  if (x > DISPLAY_WIDTH - HALF_WIDTH)
    x = DISPLAY_WIDTH - HALF_WIDTH;
  life.y = home.y + slide;
  orb.x = x + 3; /* where the last drawing with the orb has it */
  orb.y = (player == DUEL_PLAYER ? floor : THEIR_LIFE_Y) - FLOOR + 9;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 pan = CardAnim_Mix(0, slide,
                           t < AT_SINK
                             ? CardAnim_EaseInOut(t, AT_HOLD)
                             : 256 - CardAnim_EaseInOut(t - AT_GONE,
                                                        AT_END - AT_GONE - 1));
    s16 age = t - AT_HIT;

    if (t >= AT_HIT)
      life.y = home.y + pan;
    if (player != DUEL_PLAYER)
      floor = home.y + pan;

    CardAnim_Frame();
    CardAnim_FxFrame(ctx, &gFxKeto, &shown, FrameAt(t));

    /* the card comes off its slot and lies down into the light */
    if (t == 0)
      CardAnim_HideCard(ctx->sourceCard);
    if (t < CARD_TICKS) {
      s32 along = CardAnim_EaseInOut(t, CARD_TICKS);

      CardAnim_CardSprite(ID_CARD, CardAnim_Mix(ctx->source.x, x, along),
                          CardAnim_Mix(ctx->source.y + pan, floor, along),
                          ctx->sourceCard, MTX_CARD, CardAnim_Mix(256, 320, along),
                          CardAnim_Mix(256, 24, along), 0);
    }
    else
      CardAnim_Hide(ID_CARD);
    {
      /* the pool opens from a spot, and closes to one */
      s16 size = t < AT_RISE || t >= AT_GONE ? 0
                 : t < AT_RISE + RISE_TICKS
                   ? CardAnim_Lerp(128, 256, t - AT_RISE, RISE_TICKS)
                 : CardAnim_Lerp(64, 256, AT_GONE - t, SINK_TICKS);

      CardAnim_FxFigure(x, floor - FLOOR * size / 256, size, size, 0);
    }

    if (t >= AT_FLY && t < AT_HIT + 4) {
      s16 ox, oy;
      s16 size = CardAnim_Mix(276, 150, CardAnim_EaseInOut(t - AT_FLY, FLIGHT_TICKS));

      OrbAt(orb, life, t - AT_FLY, &ox, &oy);
      if (age > 0) /* into the figures */
        size = CardAnim_Lerp(150, 20, age, 4);
      CardAnim_AffineSprite(ID_ORB, ox, oy, 32, 32, TILE_ORB, PAL, 0, MTX_ORB,
                            size, size, 0);
    }
    else
      CardAnim_Hide(ID_ORB);
    Sparks(t, orb, life);

    for (i = 0; i < 2; i++) {
      if (age >= 0 && age < 14) {
        s32 along = CardAnim_EaseOut(age, 14);
        s16 tall = CardAnim_Mix(40, 224, along);

        CardAnim_AffineSprite(ID_RING + i, life.x,
                              life.y + (i ? 8 : -8) * tall / 256, 32, 16, TILE_RING,
                              PAL, age > 8 ? CARD_ANIM_BLEND : 0, MTX_RING + i,
                              CardAnim_Mix(128, 500, along), i ? -tall : tall, 0);
      }
      else
        CardAnim_Hide(ID_RING + i);
    }

    for (i = 0; i < digits; i++) {
      s16 k = age - 3 - i * 2;

      if (k < 0 || t >= AT_END - 2)
        CardAnim_Hide(ID_DIGITS + i);
      else
        CardAnim_Sprite(ID_DIGITS + i, first + i * 11,
                        life.y - CardAnim_EaseOut(k, 8) * 17 / 256, 16, 16,
                        digitTiles[i], PAL, t >= AT_END - 6 ? CARD_ANIM_BLEND : 0);
    }
    if (age >= 0 && age <= COUNT_TICKS && ((age & 1) == 0 || age == COUNT_TICKS))
      CardAnim_ShowLifePoints(player, ctx->lifeBefore +
                                        ctx->healed * CardAnim_EaseOut(age, COUNT_TICKS) / 256);
    if (age == 0) {
      PlayMusic(SFX_HEAL_LP);
      CardAnim_RevealBoard();
    }

    CardAnim_Shake(pan);
    /* dusk while she is there, with a breath of green as the light goes in */
    if (age >= 0 && age < STAY_TICKS)
      CardAnim_TintApart(CARD_ANIM_RGB(CardAnim_Lerp(3, 1, age, STAY_TICKS),
                                       CardAnim_Lerp(13, 3, age, STAY_TICKS),
                                       CardAnim_Lerp(8, 7, age, STAY_TICKS)),
                         CardAnim_Lerp(10, 12, age, STAY_TICKS),
                         CardAnim_Lerp(5, 7, age, STAY_TICKS));
    else if (t < AT_SINK)
      CardAnim_TintApart(DUSK, CardAnim_Lerp(9, 12, t, AT_HOLD),
                         CardAnim_Lerp(9, 7, t, AT_HOLD));
    else
      CardAnim_TintApart(CARD_ANIM_RGB(1, 5, 8),
                         CardAnim_Lerp(12, 9, t - AT_SINK, AT_END - AT_SINK),
                         CardAnim_Lerp(7, 9, t - AT_SINK, AT_END - AT_SINK));
    /* the life points come out of the dusk as the orb nears them */
    if (t >= AT_COUNTED)
      CardAnim_TintLifePoints(CARD_ANIM_RGB(1, 5, 8),
                              CardAnim_Lerp(0, 9, t - AT_COUNTED, AFTER_TICKS));
    else if (t >= AT_HIT)
      CardAnim_TintLifePoints(SPRING, CardAnim_Lerp(12, 0, age, COUNT_TICKS));
    else if (t >= AT_FLY)
      CardAnim_TintLifePoints(DUSK, CardAnim_Lerp(12, 0, t - AT_FLY, FLIGHT_TICKS));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
