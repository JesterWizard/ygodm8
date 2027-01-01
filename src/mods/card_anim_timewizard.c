#include "global.h"
#include "mods.h"
#include "duel.h"
#include "constants/music_ids.h"
#include "card_anim_fx.h"
#include "card_anim_timewizard_frames.h"

/*
 * Time Wizard: a thousand years go by for its owner's Baby Dragons and Dark
 * Magicians, which become Thousand Dragons and Dark Sages. The card opens into
 * a dial of green light and he leaps out of it. He winds himself up like the
 * watch he is, staff low, its wheel and the hands on his face whirring; all
 * stops for a breath; then he throws the staff up, and a curl of time goes from
 * its wheel to each of those monsters. A dial opens under the card, its hands
 * race, the card whirls over it and comes down grown old. He leaps back into his
 * card. With nobody to age, time passes and nothing comes of it.
 * See tools/mods/gen_timewizard_frames.py.
 */

/* The speeds, in 60ths of a second. */
#define DUSK_TICKS 7
#define SLIDE_TICKS 13  /* the board making room for him */
#define TURN_TICKS 6    /* his card turning edge-on, and back at the end */
#define AT_LEAP 2
#define LEAP_TICKS 11
#define LAND_TICKS 3    /* each of the two drawings of landing */
#define WIND_TICKS 3    /* each of the three of winding up */
#define WHIRR_TICKS 6   /* wound up tight */
#define BREATH_TICKS 5
#define THROW_TICKS 2   /* the staff on its way up */
#define FLIGHT_TICKS 9  /* a curl of time to its card */
#define STAGGER 3       /* from one card to the next */
#define AGE_TICKS 24    /* a thousand years */
#define CHANGE_AT 16    /* of these, when it is edge-on and becomes the other */
#define FADE_TICKS 8    /* the dial going, once the card is down */
#define IDLE_TICKS 16   /* how long he waits when there is nobody */
#define SHRUG_TICKS 12  /* and then he shrugs */
#define BOW_TICKS 3     /* each of the two drawings before he leaves */
#define BACK_TICKS 10   /* his leap back */

/* the drawings */
#define LEAP 0
#define LAND 3
#define REST 5
#define WIND 6
#define WHIRR 9
#define BREATH 12
#define THROW 13
#define THROWN 14
#define RUN 15
#define RUNS 6
#define DONE 21
#define BACK 23
#define SHRUG 25

#define AT_LAND (AT_LEAP + LEAP_TICKS)
#define AT_WIND (AT_LAND + 2 * LAND_TICKS + 1)
#define AT_WHIRR (AT_WIND + 3 * WIND_TICKS)
#define AT_BREATH (AT_WHIRR + WHIRR_TICKS)
#define AT_THROW (AT_BREATH + BREATH_TICKS)
#define AT_HIT (AT_THROW + THROW_TICKS)
#define AT_RUN (AT_HIT + 3)

/* how dark, of 16, and toward what */
#define NIGHT CARD_ANIM_RGB(1, 7, 6)
#define DIM 12
#define DIM_CARDS 4
#define DIM_BREATH 14
#define DIM_CARDS_BREATH 9

/* where the row is brought, and the middle of his drawing: he stands between
   the two sides */
#define MY_ROW 116
#define MY_PLACE 54
#define THEIR_ROW 40
#define THEIR_PLACE 112
#define HALF_WIDTH 48
/* the wheel from there, with the staff up */
#define WHEEL_X -16
#define WHEEL_Y -40

#define DIAL_Y 13     /* a dial, below the middle of the card */
#define FLAT 110      /* how flat its hands lie, of 256 */
#define DOOR_Y 4      /* and the one that took his card's place */
#define LIFT 11       /* how high a card hangs over it */

/* tiles, columns 12 to 15 */
#define TILE_DIAL(half) CARD_ANIM_TILE(12, (half) * 4)
#define TILE_HAND CARD_ANIM_TILE(12, 8) /* its upper half */
#define TILE_MOTE CARD_ANIM_TILE(12, 10)
#define TILE_GLINT CARD_ANIM_TILE(14, 10)

#define MAX_AGED (MAX_ZONES_IN_ROW - 1)
#define GLINTS 3 /* to a card */

/* front to back; he has 30 to 33 */
#define ID_GLINT 0   /* 12 */
#define ID_CARD 16   /* 4 */
#define ID_HANDS 20  /* 8 */
#define ID_DIAL 34   /* 8; until it opens, the curl that flies there */
#define ID_FLARE 42  /* 2 */
#define ID_SOURCE 44
#define ID_DOOR 45   /* 2: the dial he comes out of */
#define SPRITES_USED 47

#define MTX_DOOR 1
#define MTX_SOURCE 2
#define MTX_FLARE 3  /* 2 */
#define MTX_CARD 5   /* 4 */
#define MTX_DIAL 9   /* 4, before that the curl's */
#define MTX_HANDS 13 /* 8 */

#define PAL CARD_ANIM_PAL_B

void PlayMusic(int);

void CardAnim_PrepareTimeWizard(const struct CardAnimContext *ctx) {
  struct CardAnimGfx hand = gFxWizardHand;
  struct CardAnimGfx dial;

  CardAnim_FxPrepare(ctx, &gFxWizard);
  CardAnim_SetPalette(PAL, gFxTimewizardStampPalette);
  dial.tiles = gWizardDials;
  dial.width = 4;
  dial.height = 8;
  CardAnim_Upload(&dial, TILE_DIAL(0));
  hand.height = 2;
  CardAnim_Upload(&hand, TILE_HAND);
  CardAnim_Upload(&gFxWizardMote, TILE_MOTE);
  CardAnim_Upload(&gFxWizardGlint, TILE_GLINT);
}

static u8 DrawingAt(u16 t, u16 done, u8 count) {
  if (t < AT_LAND)
    return t < AT_LEAP + 4 ? LEAP : t < AT_LEAP + 8 ? LEAP + 1 : LEAP + 2;
  if (t < AT_LAND + 2 * LAND_TICKS)
    return LAND + (t - AT_LAND) / LAND_TICKS;
  if (t < AT_WIND)
    return REST;
  if (t < AT_WHIRR)
    return WIND + (t - AT_WIND) / WIND_TICKS;
  if (t < AT_BREATH)
    return WHIRR + (t - AT_WHIRR) / 2 % 3;
  if (t < AT_THROW)
    return BREATH;
  if (t < AT_HIT)
    return THROW;
  if (t < AT_RUN)
    return THROWN;
  if (t < done)
    return RUN + (t - AT_RUN) / 2 % RUNS;
  t -= done;
  if (!count && t < SHRUG_TICKS)
    return SHRUG;
  if (!count)
    t -= SHRUG_TICKS;
  if (t < 2 * BOW_TICKS)
    return DONE + t / BOW_TICKS;
  return t < 2 * BOW_TICKS + BACK_TICKS / 2 ? BACK : BACK + 1;
}

/* All dials are one drawing, turned by loading the next. size is 256 at most:
   only one that opens or closes needs to be scaled, which costs the screen twice
   the time. */
static void Dial(u8 id, s16 x, s16 y, u8 matrix, s16 size, u8 flags) {
  u8 half;

  for (half = 0; half < 2; half++) {
    s16 dx = (half ? 16 : -16) * size / 256;

    if (size < 256)
      CardAnim_AffineSprite(id + half, x + dx, y, 32, 32, TILE_DIAL(half), PAL, flags,
                            matrix, size, size, 0);
    else
      CardAnim_Sprite(id + half, x + dx, y, 32, 32, TILE_DIAL(half), PAL, flags);
  }
}

/* A card turned k of 256 about its upright axis, however it lies. */
static void Whirl(u8 id, s16 x, s16 y, u8 card, u8 matrix, s16 size, u8 turn) {
  s16 facing = CardAnim_CardAngle(card);
  s16 wide = CardAnim_Cos(turn);

  if (wide < 0)
    wide = -wide;
  wide = wide * size / 256;
  if (wide < 20)
    wide = 20; /* edge-on, two dots */
  if (facing & 64)
    CardAnim_CardSprite(id, x, y, card, matrix, size, wide, facing);
  else
    CardAnim_CardSprite(id, x, y, card, matrix, wide, size, facing);
}

/* One card growing old, k ticks after time left the wheel for it. */
static void Age(const struct CardAnimContext *ctx, u8 i, s16 k, s16 pan, s16 wheelX,
                s16 wheelY, u16 *taken, s16 *takenAt) {
  u8 card = ctx->targetCards[i];
  s16 x = ctx->targets[i].x;
  s16 y = ctx->targets[i].y + pan;
  u8 j;

  if (k >= 0 && k < FLIGHT_TICKS) {
    /* up off the wheel, over, and down in front of the card */
    s32 on = CardAnim_EaseInOut(k + 1, FLIGHT_TICKS);

    CardAnim_AffineSprite(ID_DIAL + i * 2, CardAnim_Mix(wheelX, x, on),
                          CardAnim_Mix(wheelY, y + DIAL_Y, on) -
                            CardAnim_Sin((k + 1) * 128 / FLIGHT_TICKS) * 14 / 256,
                          16, 16, TILE_MOTE, PAL, 0, MTX_DIAL + i,
                          CardAnim_Mix(200, 360, on), CardAnim_Mix(200, 250, on), k * 28);
  }

  k -= FLIGHT_TICKS;
  if (k < 0)
    return;
  if (k < AGE_TICKS) {
    s32 years = CardAnim_EaseInOut(k + 1, AGE_TICKS);
    s16 high = CardAnim_Sin((k + 1) * 128 / AGE_TICKS);
    /* round and round, faster, to the third time it is edge-on; then it only
       opens, so that the new picture is there to be seen */
    s16 turn = k <= CHANGE_AT
                 ? 320 * (k + 2) * (k + 2) / ((CHANGE_AT + 2) * (CHANGE_AT + 2))
                 : 320 + 64 * CardAnim_EaseOut(k - CHANGE_AT, AGE_TICKS - CHANGE_AT - 1) / 256;
    s16 size = CardAnim_EaseOut(k + 2, 7);

    if (k == 0) {
      *taken = CardAnim_TakeCard(card);
      *takenAt = pan;
      PlayMusic(SFX_FLIP_FACE_UP);
    }
    /* it is changed while the screen shows it edge-on */
    if (k == CHANGE_AT + 1)
      CardAnim_LoadSlot(card);
    Whirl(ID_CARD + i, x, y - high * LIFT / 256, card, MTX_CARD + i, 256, turn);
    Dial(ID_DIAL + i * 2, x, y + DIAL_Y, MTX_DIAL + i, size, 0);
    /* the long hand and the short one; over four cards the screen has no time
       left for the short ones */
    for (j = 0; j < (ctx->targetCount < MAX_AGED ? 2 : 1); j++) {
      s16 length = j ? size * 5 / 8 : size;

      CardAnim_FlatSprite(ID_HANDS + i * 2 + j, x, y + DIAL_Y, 32, 16, TILE_HAND, PAL, 0,
                          MTX_HANDS + i * 2 + j, length, length * FLAT / 256,
                          192 + (j ? years : years * 3));
    }
  }
  else {
    k -= AGE_TICKS;
    if (k == 0) {
      CardAnim_HideRange(ID_HANDS + i * 2, 2);
      PlayMusic(SFX_PLACE_CARD);
    }
    /* it lies in front of the dial until that has gone; the board may be on
       its way home by then */
    if (k < FADE_TICKS)
      Whirl(ID_CARD + i, x, y, card, MTX_CARD + i, 256, 0);
    else if (k == FADE_TICKS) {
      CardAnim_ReturnCard(card, *taken, pan - *takenAt);
      CardAnim_Hide(ID_CARD + i);
    }
    if (k < FADE_TICKS) {
      s16 size = 256 - CardAnim_EaseInOut(k, FADE_TICKS);

      Dial(ID_DIAL + i * 2, x, y + DIAL_Y, MTX_DIAL + i, size,
           k > 1 ? CARD_ANIM_BLEND : 0);
    }
    else
      CardAnim_HideRange(ID_DIAL + i * 2, 2);
    for (j = 0; j < GLINTS; j++) {
      static const s8 sAt[GLINTS][2] = {{-18, 8}, {18, 4}, {0, -16}};
      s16 age = k - j * 2; /* round the card, clear of its numbers */

      if (age < 0 || age >= 12)
        CardAnim_Hide(ID_GLINT + i * GLINTS + j);
      else
        CardAnim_Sprite(ID_GLINT + i * GLINTS + j, x + sAt[j][0],
                        y + sAt[j][1] - age * (11 + j * 2) / 8, 16, 16, TILE_GLINT, PAL,
                        age > 7 ? CARD_ANIM_BLEND : 0);
    }
  }
}

void CardAnim_TimeWizard(const struct CardAnimContext *ctx) {
  u8 mine = WhoseTurn() == DUEL_PLAYER;
  u8 count = ctx->targetCount < MAX_AGED ? ctx->targetCount : MAX_AGED;
  s16 slide = (mine ? MY_ROW : THEIR_ROW) - ctx->source.y;
  s16 place = mine ? MY_PLACE : THEIR_PLACE;
  s16 x = ctx->source.x;
  u16 taken[MAX_AGED];
  s16 takenAt[MAX_AGED];
  u16 own = 0;
  u16 done;  /* his staff comes down */
  u16 back;  /* he leaps */
  u16 gone;  /* he is in his card */
  u16 end;
  u8 shown = 0;
  u8 dial = 0;
  u8 wait = 0;
  u8 board = 255;
  u8 cards = 255;
  s16 pan = 0;
  u16 t;
  u8 i;

  if (x < HALF_WIDTH)
    x = HALF_WIDTH;
  if (x > DISPLAY_WIDTH - HALF_WIDTH)
    x = DISPLAY_WIDTH - HALF_WIDTH;
  done = AT_HIT + (count ? (count - 1) * STAGGER + FLIGHT_TICKS + AGE_TICKS - 2 : IDLE_TICKS);
  back = done + 2 * BOW_TICKS + (count ? 0 : SHRUG_TICKS);
  gone = back + BACK_TICKS;
  end = gone + TURN_TICKS + 1;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t <= end; t++) {
    s16 shake = 0;
    s16 door;

    /* the board goes home as he does */
    pan = CardAnim_Mix(0, slide,
                       t < back ? CardAnim_EaseInOut(t, SLIDE_TICKS)
                                : 256 - CardAnim_EaseInOut(t - back, BACK_TICKS + 4));
    if (t >= AT_HIT && t < AT_HIT + 8)
      shake = (t & 2 ? 1 : -1) * ((AT_HIT + 11 - t) / 4);
    pan += shake;
    door = ctx->source.y + pan;

    CardAnim_Frame();
    CardAnim_FxFrame(ctx, &gFxWizard, &shown, DrawingAt(t, done, count));
    /* the dials turn when he leaves room for the copy */
    wait++;
    if (wait >= 2 && !CardAnim_TilesQueued() &&
        !(t >= AT_BREATH && t < AT_HIT)) {
      dial = (dial + 1) % WIZARD_DIALS;
      CardAnim_QueueTiles(gWizardDials + dial * 32 * TILE_SIZE_4BPP, TILE_DIAL(0), 4, 8);
      wait = 0;
    }

    /* his card: round to its edge and gone, and the other way at the end */
    if (t == 0)
      own = CardAnim_TakeCard(ctx->sourceCard);
    if (t < TURN_TICKS || (t >= gone - 1 && t < end)) {
      s16 k = t < TURN_TICKS ? t + 1 : end - t;

      Whirl(ID_SOURCE, ctx->source.x, door, ctx->sourceCard, MTX_SOURCE, 256,
            CardAnim_EaseInOut(k, TURN_TICKS + 1) / 4);
    }
    else
      CardAnim_Hide(ID_SOURCE);
    if (t == end)
      CardAnim_ReturnCard(ctx->sourceCard, own, pan);

    /* the dial it opens into, which waits for him */
    if (t < end - 2) {
      s16 size = t < gone ? CardAnim_EaseOut(t + 1, 8)
                          : CardAnim_Lerp(256, 30, t - gone, TURN_TICKS - 2);

      Dial(ID_DOOR, ctx->source.x, door + DOOR_Y, MTX_DOOR, size, 0);
    }
    else
      CardAnim_HideRange(ID_DOOR, 2);

    /* himself: up out of it on a curve, and back the way he came */
    if (t < AT_LEAP || t >= gone)
      CardAnim_FxFigure(0, 0, 0, 0, 0);
    else {
      s32 up = 256;
      s16 hop = 0;
      s16 size;

      if (t < AT_LAND) {
        up = CardAnim_EaseOut(t - AT_LEAP + 1, LEAP_TICKS);
        hop = CardAnim_Sin((t - AT_LEAP + 1) * 128 / LEAP_TICKS) * 12 / 256;
      }
      else if (t >= back) {
        up = 256 - CardAnim_EaseInOut(t - back + 1, BACK_TICKS + 1);
        hop = CardAnim_Sin((t - back + 1) * 128 / BACK_TICKS) * 14 / 256;
      }
      size = CardAnim_Mix(36, 256, up);
      CardAnim_FxFigure(CardAnim_Mix(ctx->source.x, x, up),
                        CardAnim_Mix(door, place, up) - hop, size, size, 0);
    }

    /* the wheel's light as the staff goes up */
    if (t >= AT_HIT && t < AT_HIT + 9) {
      static const u16 sSize[] = {460, 510, 510, 510, 440, 360, 280, 180, 80};
      s16 size = sSize[t - AT_HIT];

      if (!count)
        size /= 2; /* it sputters */


      CardAnim_AffineSprite(ID_FLARE, x + WHEEL_X, place + WHEEL_Y, 16, 16, TILE_GLINT,
                            PAL, 0, MTX_FLARE, size, size, 0);
      CardAnim_AffineSprite(ID_FLARE + 1, x + WHEEL_X, place + WHEEL_Y, 16, 16, TILE_GLINT,
                            PAL, 0, MTX_FLARE + 1, size, size, 32);
    }
    else
      CardAnim_HideRange(ID_FLARE, 2);

    if (t >= AT_WIND && t < AT_BREATH && (t - AT_WIND) % 4 == 0)
      PlayMusic(SFX_MOVE_CURSOR); /* he ticks */
    if (t == AT_HIT)
      PlayMusic(SFX_SPELL_ACTIVATION_START);

    CardAnim_Shake(pan);
    for (i = 0; i < count; i++)
      Age(ctx, i, t - AT_HIT - i * STAGGER, pan, x + WHEEL_X, place + WHEEL_Y, &taken[i], &takenAt[i]);

    {
      s16 b = CardAnim_Lerp(0, DIM, t + 1, DUSK_TICKS);
      s16 c = CardAnim_Lerp(0, DIM_CARDS, t + 1, DUSK_TICKS);

      if (t >= AT_BREATH && t < AT_HIT) {
        b = CardAnim_Lerp(DIM, DIM_BREATH, t - AT_BREATH + 1, 3);
        c = CardAnim_Lerp(DIM_CARDS, DIM_CARDS_BREATH, t - AT_BREATH + 1, 3);
      }
      else if (t >= AT_HIT && t < AT_HIT + 10) {
        b = CardAnim_Lerp(6, DIM, t - AT_HIT, 10);
        c = CardAnim_Lerp(1, DIM_CARDS, t - AT_HIT, 10);
      }
      else if (t >= back) {
        b = CardAnim_Lerp(DIM, 0, t - back, end - back);
        c = CardAnim_Lerp(DIM_CARDS, 0, t - back, end - back);
      }
      /* it takes a while to work out */
      if (b != board || c != cards)
        CardAnim_TintApart(NIGHT, b, c);
      board = b;
      cards = c;
    }
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_RevealBoard();
  CardAnim_Frame();
}
