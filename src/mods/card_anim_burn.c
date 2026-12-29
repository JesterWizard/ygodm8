#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "gba/syscall.h"
#include "card_anim_fx.h"
#include "card_anim_burn_frames.h"

/*
 * The cards that burn the other player: Sparks, Hinotama, Final Flame, Ookazi,
 * Tremendous Fire and Restructer Revolution. The card flies out of its slot
 * and opens into its own art, alive (tools/mods/gen_burn_frames.py). It hurls
 * fire at the other player's life points, more of it the harder the card
 * burns, the damage comes up, and the picture goes back into the slot.
 */

/* tiles, columns 12 to 15 */
#define TILE_BALL(n) CARD_ANIM_TILE(12, (n) * 4)
#define TILE_BURST(n) TILE_BALL(n) /* the ball's second frame gives way */
#define TILE_BLAZE CARD_ANIM_TILE(12, 4)
#define TILE_DIGIT(n) CARD_ANIM_TILE(12 + ((n) & 1) * 2, 8 + ((n) >> 1) * 2)

#define ID_DIGITS 0 /* 5 */
#define ID_CARD 5
#define ID_BURST 6  /* 8 */
#define ID_BALL 14  /* 8, each with its trail 8 on */
#define SPRITES_USED 34

#define MTX_FIGURE 0
#define MTX_BALL 1   /* 8 */
#define MTX_BURST 9  /* 8 */
#define MTX_DIGITS 17
#define MTX_CARD 18

#define PAL CARD_ANIM_PAL_B
#define CENTER_X 120
#define CENTER_Y 82
#define BIG_SIZE 304

#define AT_OPEN 8
#define AT_CAST 40
#define FLIGHT 16
#define SPREAD 18 /* from the first ball thrown to the last */
#define LEAVE_TICKS 18
#define MINUS 10

void PlayMusic(int);

struct Burning {
  u16 card;
  const struct FxScene *scene;
  u8 count; /* fireballs */
};

static const struct Burning sBurnings[] = {
  {SPARKS, &gFxSparks, 2},
  {HINOTAMA, &gFxHinotama, 3},
  {FINAL_FLAME, &gFxFinalFlame, 4},
  {OOKAZI, &gFxOokazi, 6},
  {TREMENDOUS_FIRE, &gFxTremendous, 8},
  {RESTRUCTER_REVOLUTION, &gFxRevolution, 5},
};

static const struct Burning *Find(u16 card) {
  u8 i;

  for (i = 0; i < ARRAY_COUNT(sBurnings) - 1; i++)
    if (sBurnings[i].card == card)
      break;
  return &sBurnings[i];
}

/* One 16 x 16 picture of the strip of digits. */
static void LoadDigit(u8 digit, u16 tile) {
  struct CardAnimGfx one;

  one.tiles = gFxDigits.tiles + digit * 4 * TILE_SIZE_4BPP;
  one.width = 2;
  one.height = 2;
  CardAnim_Upload(&one, tile);
}

/* The minus sign and the figures of the damage: the tile of each, loading each
   figure once. Returns how many there are. */
static u8 LoadNumber(u16 n, u16 *tiles) {
  u8 digits[5];
  u8 loaded[4];
  u8 slots = 0;
  u8 length = 0;
  u8 i;
  u8 j;

  if (n == 0)
    return 0;
  while (n && length < 4) {
    digits[4 - length++] = n % 10;
    n /= 10;
  }
  digits[4 - length] = MINUS;
  for (i = 0; i <= length; i++) {
    u8 digit = digits[4 - length + i];

    for (j = 0; j < slots && loaded[j] != digit; j++)
      ;
    if (j == slots) {
      if (slots == 4) /* five different figures: none has been met yet */
        j = 3;
      else {
        loaded[slots++] = digit;
        LoadDigit(digit, TILE_DIGIT(j));
      }
    }
    tiles[i] = TILE_DIGIT(j);
  }
  return length + 1;
}

void CardAnim_PrepareBurn(const struct CardAnimContext *ctx) {
  struct CardAnimGfx ball;

  CardAnim_FxPrepare(ctx, Find(ctx->cardId)->scene);
  CardAnim_SetPalette(PAL, gFxBurnStampPalette);
  ball = gFxFireball;
  ball.height = 4;
  CardAnim_Upload(&ball, TILE_BALL(0));
  ball = gFxBurst;
  ball.height = 4;
  CardAnim_Upload(&ball, TILE_BLAZE);
}

/* The angle whose "up" points along x, y. */
static u8 Heading(s32 x, s32 y) {
  s32 best = -0x7FFFFFFF;
  u8 angle = 0;
  u16 a;

  for (a = 0; a < 256; a += 4) {
    s32 along = CardAnim_Sin(a) * x - CardAnim_Cos(a) * y;

    if (along > best) {
      best = along;
      angle = a;
    }
  }
  return angle;
}

/* Where ball i is k ticks after it is thrown: out to the side and then in. */
static void Path(u8 i, u8 count, s16 aim, s16 k, s16 *x, s16 *y) {
  s16 spot = CENTER_X + (2 * i - (count - 1)) * (count > 5 ? 11 : 17);
  s32 along = k * k * 256 / (FLIGHT * FLIGHT) / 2 + k * 128 / FLIGHT;
  s16 side = (i & 1 ? 1 : -1) * (36 + i * 4);

  *x = CardAnim_Mix(CENTER_X, spot, along) +
       CardAnim_Sin(along / 2) * side / 256;
  *y = CardAnim_Mix(CENTER_Y - 6, aim, along);
}

void CardAnim_Burn(const struct CardAnimContext *ctx) {
  const struct Burning *burning = Find(ctx->cardId);
  u8 count = burning->count;
  u8 stagger = count > 1 ? SPREAD / (count - 1) : 0;
  u16 lastHit = AT_CAST + stagger * (count - 1) + FLIGHT;
  u16 atLeave = lastHit + 18;
  u8 up = ctx->source.y > DISPLAY_HEIGHT / 2; /* their side is the top */
  s16 aim = up ? 16 : 144;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  u16 digitTiles[5];
  u8 digits = LoadNumber(ctx->damage, digitTiles);
  u8 shown = 0;
  u16 t;
  u8 i;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < atLeave + LEAVE_TICKS; t++) {
    s16 shake = 0;
    s16 x = CENTER_X;
    s16 y = CENTER_Y;
    s16 size = 0;
    u8 flags = 0;
    u8 flash = 0;

    CardAnim_Frame();
    CardAnim_FxFrame(ctx, burning->scene, &shown,
                     (t / 4) % burning->scene->count);

    /* the card spins out of its slot */
    if (t == 0)
      CardAnim_HideCard(ctx->sourceCard);
    if (t < AT_OPEN + 4) {
      s32 along = CardAnim_EaseInOut(t, AT_OPEN + 4);
      s16 shrink = CardAnim_Mix(256, 96, along);

      CardAnim_CardSprite(ID_CARD, CardAnim_Mix(sx, CENTER_X, along),
                          CardAnim_Mix(sy, CENTER_Y, along), ctx->sourceCard,
                          MTX_CARD, shrink, shrink,
                          CardAnim_Mix(0, 256, along));
    }
    else
      CardAnim_Hide(ID_CARD);

    /* and the picture opens out of it */
    if (t >= atLeave) {
      s32 along = CardAnim_EaseInOut(t - atLeave, LEAVE_TICKS - 2);

      x = CardAnim_Mix(CENTER_X, sx, along);
      y = CardAnim_Mix(CENTER_Y, sy, along);
      size = CardAnim_Mix(BIG_SIZE, 48, along);
      if (t >= atLeave + LEAVE_TICKS / 2)
        flags = CARD_ANIM_BLEND;
    }
    else if (t >= AT_OPEN) {
      size = CardAnim_Mix(64, BIG_SIZE, CardAnim_EaseOut(t - AT_OPEN, 10));
      y += CardAnim_Sin(t * 5) * 3 / 256;
      /* it draws itself in, then lets go */
      if (t >= AT_CAST - 10 && t < AT_CAST)
        size -= CardAnim_EaseInOut(t - AT_CAST + 10, 10) * 40 / 256;
      else if (t >= AT_CAST && t < AT_CAST + 14)
        size += CardAnim_Mix(48, 0, CardAnim_EaseOut(t - AT_CAST, 14));
      if (t >= AT_CAST - 10 && t < AT_CAST)
        x += t & 2 ? 1 : -1;
    }
    CardAnim_FxFigure(x, y, size, size, flags);

    for (i = 0; i < count; i++) {
      s16 k = t - (AT_CAST + i * stagger);
      s16 age = k - FLIGHT;
      u8 n;

      /* many at once are drawn the cheap way, upright or head down and with
         no trail: the hardware can only draw so much on one line */
      for (n = 0; n < 2; n++) {
        s16 at = k - n * 2; /* the second is its trail */

        if (at >= 0 && age < 0 && (n == 0 || count <= 3)) {
          s16 px, py, nx, ny;
          s16 scale = CardAnim_Mix(160, 384 - n * 96, CardAnim_EaseOut(at, 6));

          Path(i, count, aim, at, &px, &py);
          Path(i, count, aim, at + 1, &nx, &ny);
          CardAnim_AffineSprite(ID_BALL + i + n * 8, px, py, 32, 32,
                                TILE_BALL(0), PAL, n ? CARD_ANIM_BLEND : 0,
                                MTX_BALL + i, count > 4 && scale > 256 ? 256 : scale,
                                count > 4 && scale > 256 ? 256 : scale,
                                count <= 4 ? Heading(nx - px, ny - py)
                                           : up ? 0 : 128);
        }
        else
          CardAnim_Hide(ID_BALL + i + n * 8);
      }
      if (age >= 0 && age < 14) {
        s16 px, py;
        s16 scale = CardAnim_Mix(160, 420, CardAnim_EaseOut(age, 14));

        Path(i, count, aim, FLIGHT, &px, &py);
        CardAnim_AffineSprite(ID_BURST + i, px, py, 32, 32, TILE_BLAZE, PAL,
                              age > 8 ? CARD_ANIM_BLEND : 0, MTX_BURST + i,
                              scale, scale, i * 29 + age * 3);
        if (age < 4)
          flash = 7 - age;
        shake = (age & 2 ? 1 : -1) * ((14 - age) / 5);
      }
      else
        CardAnim_Hide(ID_BURST + i);
      if (k == 0 && i == 0)
        PlayMusic(SFX_TRIBUTE);
      if (age == 0)
        PlayMusic(SFX_ATTACK_EXPLOSION_1);
    }

    for (i = 0; i < digits; i++) {
      s16 age = t - (AT_CAST + FLIGHT) - i * 2;
      s16 scale = CardAnim_Mix(520, 320, CardAnim_EaseOut(age, 8));

      if (age < 0 || t >= atLeave + 8)
        CardAnim_Hide(ID_DIGITS + i);
      else
        CardAnim_AffineSprite(ID_DIGITS + i,
                              CENTER_X + i * 17 - (digits - 1) * 17 / 2,
                              up ? 42 : 118, 16, 16, digitTiles[i], PAL, 0,
                              MTX_DIGITS, scale, scale, 0);
    }

    CardAnim_Shake(shake);
    if (t == lastHit)
      CardAnim_RevealBoard();
    if (flash)
      CardAnim_TintBoard(CARD_ANIM_RGB(31, 17, 4), flash);
    else if (t < atLeave)
      CardAnim_TintApart(CARD_ANIM_RGB(1, 2, 4),
                         CardAnim_Lerp(9, 12, t, AT_OPEN),
                         CardAnim_Lerp(9, 6, t, AT_OPEN));
    else
      CardAnim_TintApart(CARD_ANIM_RGB(1, 5, 8),
                         CardAnim_Lerp(12, 9, t - atLeave, LEAVE_TICKS),
                         CardAnim_Lerp(6, 9, t - atLeave, LEAVE_TICKS));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
