#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_show.h"

/*
 * "Shows": card animations built from shared pieces, one table entry a card.
 *
 * The subject of the card's art is cut into parts, each with a motion of its
 * own. It grows out of the card, winds up, and lets go an effect (a verb) at
 * the cards it acts on, or at the other player's life points, then goes back
 * into the card.
 */

enum ShowMotion {
  M_STILL,
  M_SWAY,    /* turns to and fro about its joint */
  M_STRIKE,  /* draws back, then swings through */
  M_ORBIT,   /* goes round its pivot */
  M_CHOMP,   /* opens up and down, then snaps shut */
  M_CLAW,    /* opens sideways, then snaps shut */
  M_BOB,     /* rises and falls */
  M_PULSE,   /* swells */
  M_FLICKER, /* jumps sideways like lightning */
  M_SURGE,   /* stretches upwards */
};

enum ShowVerb {
  V_NONE,
  V_STRIKE, /* lightning from the sky */
  V_CROSS,  /* a white X slams down */
  V_LOCK,   /* a ring draws shut */
  V_STORM,  /* debris whirls through */
  V_BEAM,   /* a beam from the figure, then an arrow up */
  V_SOUL,   /* a dark light carries it across */
  V_SLASH,  /* a blade sweeps across */
  V_DARK,   /* shadow closes over */
  V_CARDS,  /* two cards to the hand */
  V_GRAB,   /* tethered and dragged under */
  V_GOO,    /* something sticky falls on it */
  V_SNAP,   /* jaws close */
  V_WIRE,   /* wires cross it */
  V_POOL,   /* a pool opens under it */
  V_BLAST,  /* it explodes */
  V_GEYSER, /* water bursts up */
  V_BURN,   /* fire at the life points; count is how many */
};

enum ShowGlow { GLOW_GOLD, GLOW_BLUE, GLOW_VIOLET, GLOW_GREEN };

enum ShowFigure {
  F_SHAKE = 1,  /* trembles as it winds up */
  F_TUMBLE = 2, /* turns once on the way out */
  F_LAUGH = 4,  /* squashes and stretches */
  F_HOLD = 8,   /* stays in the middle: nothing on the board to clear */
};

struct ShowPart {
  const struct CardAnimLayer *layer;
  u8 motion;
  u8 x; /* the joint or pivot, in art pixels */
  u8 y;
  s8 amount;
  u8 speed;
  u8 phase;
};

struct Show {
  u16 card;
  const struct ShowPart *parts;
  u8 count;
  u8 verb;
  u8 glow;
  u8 figure;
  u8 number; /* how many fireballs */
};

#define PART(name, motion, x, y, amount, speed, phase)                          \
  {&gShowAnim##name, motion, x, y, amount, speed, phase}
#define COUNT(parts) parts, ARRAY_COUNT(parts)

/* ---- the cards: parts front to back ------------------------------------- */

static const struct ShowPart sRaigeki[] = {
  PART(BoltBase, M_PULSE, 40, 72, 60, 20, 0),
  PART(Bolt, M_FLICKER, 40, 0, 2, 0, 0),
  PART(BoltL, M_SWAY, 24, 56, 16, 13, 0),
  PART(BoltR, M_SWAY, 56, 56, 16, 13, 128),
};
static const struct ShowPart sStopDefense[] = {
  PART(KnightL, M_STRIKE, 42, 60, 10, 0, 0),
  PART(KnightR, M_STRIKE, 42, 60, 10, 0, 0),
};
static const struct ShowPart sJar[] = {
  PART(LidL, M_SWAY, 40, 22, 14, 14, 0),
  PART(LidR, M_SWAY, 40, 22, 14, 14, 96),
  PART(JarL, M_SWAY, 42, 76, 12, 9, 0),
  PART(JarR, M_SWAY, 42, 76, 12, 9, 0),
};
static const struct ShowPart sStorm[] = {
  PART(Man, M_ORBIT, 40, 40, 0, 4, 0),
  PART(RockA, M_ORBIT, 40, 36, 0, 7, 0),
  PART(RockB, M_ORBIT, 40, 36, 0, 8, 0),
  PART(RockC, M_ORBIT, 40, 36, 0, 6, 0),
  PART(RockD, M_ORBIT, 40, 36, 0, 9, 0),
};
static const struct ShowPart sLaser[] = {
  PART(LaserL, M_PULSE, 30, 56, 30, 26, 0),
  PART(LaserM, M_PULSE, 46, 56, 30, 26, 85),
  PART(LaserR, M_PULSE, 60, 56, 30, 26, 170),
  PART(GunL, M_STRIKE, 70, 76, 6, 0, 0),
  PART(GunR, M_STRIKE, 70, 76, 6, 0, 0),
};
static const struct ShowPart sNecrofear[] = {
  PART(NecroHead, M_BOB, 40, 16, 3, 8, 64),
  PART(NecroL, M_SWAY, 40, 70, 7, 7, 0),
  PART(NecroR, M_SWAY, 40, 70, 7, 7, 0),
};
static const struct ShowPart sReaper[] = {
  PART(Scythe, M_STRIKE, 24, 44, 44, 0, 0),
  PART(CloakL, M_SWAY, 46, 40, 7, 10, 0),
  PART(CloakR, M_SWAY, 46, 40, 10, 10, 64),
};
static const struct ShowPart sCastle[] = {
  PART(KeepL, M_BOB, 40, 40, 3, 6, 0),
  PART(KeepR, M_BOB, 40, 40, 3, 6, 0),
  PART(KeepRock, M_BOB, 40, 56, 5, 6, 40),
};
static const struct ShowPart sPot[] = {
  PART(PotL, M_STILL, 40, 70, 0, 0, 0),
  PART(PotR, M_STILL, 40, 70, 0, 0, 0),
  PART(Handle, M_SWAY, 24, 14, 18, 16, 0),
};
static const struct ShowPart sBeckon[] = {
  PART(ClawL, M_CLAW, 24, 20, -10, 0, 0),
  PART(ClawR, M_CLAW, 60, 20, 10, 0, 0),
};
static const struct ShowPart sAdhesive[] = {
  PART(Glue, M_PULSE, 52, 64, 40, 14, 0),
  PART(HouseL, M_SWAY, 40, 54, 8, 11, 0),
  PART(HouseR, M_SWAY, 40, 54, 8, 11, 0),
};
static const struct ShowPart sEatgaboon[] = {
  PART(JawTopL, M_CHOMP, 26, 16, -12, 0, 0),
  PART(JawTopR, M_CHOMP, 26, 16, -12, 0, 0),
  PART(JawLowL, M_CHOMP, 54, 70, 10, 0, 0),
  PART(JawLowR, M_CHOMP, 54, 70, 10, 0, 0),
  PART(WormsL, M_SWAY, 38, 44, 8, 15, 0),
  PART(WormsR, M_SWAY, 38, 44, 8, 15, 128),
};
static const struct ShowPart sWire[] = {
  PART(WiredL, M_SWAY, 40, 4, 10, 17, 0),
  PART(WiredR, M_SWAY, 40, 4, 10, 17, 0),
};
static const struct ShowPart sAcid[] = {
  PART(FallerL, M_SWAY, 40, 30, 16, 9, 0),
  PART(FallerR, M_SWAY, 40, 30, 16, 9, 0),
  PART(PoolL, M_PULSE, 41, 50, 24, 16, 0),
  PART(PoolR, M_PULSE, 41, 50, 24, 16, 0),
};
static const struct ShowPart sRuin[] = {
  PART(CloudBL, M_PULSE, 40, 60, 24, 18, 0),
  PART(CloudBR, M_PULSE, 40, 60, 24, 18, 100),
  PART(CloudL, M_PULSE, 40, 40, 20, 15, 50),
  PART(CloudR, M_PULSE, 40, 40, 20, 15, 180),
};
static const struct ShowPart sTorrent[] = {
  PART(SprayM, M_SURGE, 42, 76, 80, 0, 0),
  PART(SprayL, M_SURGE, 24, 76, 56, 0, 0),
  PART(SprayR, M_SURGE, 60, 76, 56, 0, 0),
};
static const struct ShowPart sDestiny[] = {
  PART(CapL, M_PULSE, 40, 10, 24, 12, 0),
  PART(CapR, M_PULSE, 40, 10, 24, 12, 0),
  PART(Stem, M_SURGE, 40, 66, 48, 0, 0),
};
static const struct ShowPart sSparks[] = {
  PART(BlazeL, M_SURGE, 16, 78, 64, 0, 0),
  PART(BlazeM, M_SURGE, 40, 78, 48, 0, 0),
  PART(BlazeR, M_SURGE, 64, 78, 64, 0, 0),
  PART(SwirlL, M_SWAY, 42, 30, 20, 11, 0),
  PART(SwirlR, M_SWAY, 42, 30, 20, 11, 0),
};
static const struct ShowPart sHinotama[] = {
  PART(MeteorA, M_BOB, 12, 14, 7, 14, 0),
  PART(MeteorB, M_BOB, 16, 56, 7, 14, 90),
  PART(MeteorC, M_BOB, 56, 66, 6, 14, 180),
  PART(MeteorD, M_BOB, 60, 8, 7, 14, 40),
};
static const struct ShowPart sFinalFlame[] = {
  PART(FlailL, M_SWAY, 40, 36, 22, 8, 0),
  PART(FlailR, M_SWAY, 40, 36, 22, 8, 0),
};
static const struct ShowPart sOokazi[] = {
  PART(FireL, M_SURGE, 14, 78, 56, 0, 0),
  PART(FireR, M_SURGE, 66, 78, 56, 0, 0),
  PART(Temple, M_STILL, 40, 66, 0, 0, 0),
};
static const struct ShowPart sTremendous[] = {
  PART(FallerA, M_SWAY, 20, 24, 24, 9, 0),
  PART(FallerB, M_SWAY, 56, 24, 24, 9, 90),
  PART(FallerC, M_SWAY, 64, 62, 24, 9, 180),
};
static const struct ShowPart sRevolution[] = {
  PART(ArmyL, M_BOB, 16, 60, 3, 18, 0),
  PART(ArmyM, M_BOB, 40, 60, 4, 18, 90),
  PART(ArmyR, M_BOB, 64, 60, 3, 18, 180),
};

static const struct Show sShows[] = {
  {RAIGEKI, COUNT(sRaigeki), V_STRIKE, GLOW_GOLD, F_SHAKE, 0},
  {STOP_DEFENSE, COUNT(sStopDefense), V_CROSS, GLOW_VIOLET, 0, 0},
  {DRAGON_CAPTURE_JAR, COUNT(sJar), V_LOCK, GLOW_BLUE, F_SHAKE, 0},
  {HEAVY_STORM, COUNT(sStorm), V_STORM, GLOW_BLUE, F_TUMBLE, 0},
  {CYCLON_LASER, COUNT(sLaser), V_BEAM, GLOW_BLUE, F_SHAKE, 0},
  {DARK_NECROFEAR, COUNT(sNecrofear), V_SOUL, GLOW_VIOLET, 0, 0},
  {REAPER_OF_THE_CARDS, COUNT(sReaper), V_SLASH, GLOW_VIOLET, 0, 0},
  {CASTLE_OF_DARK_ILLUSIONS, COUNT(sCastle), V_DARK, GLOW_VIOLET, F_SHAKE, 0},
  {POT_OF_GREED, COUNT(sPot), V_CARDS, GLOW_GREEN, F_LAUGH | F_HOLD, 0},
  {BECKON_TO_DARKNESS, COUNT(sBeckon), V_GRAB, GLOW_VIOLET, 0, 0},
  {HOUSE_OF_ADHESIVE_TAPE, COUNT(sAdhesive), V_GOO, GLOW_GOLD, F_LAUGH, 0},
  {EATGABOON, COUNT(sEatgaboon), V_SNAP, GLOW_GREEN, F_SHAKE, 0},
  {INVISIBLE_WIRE, COUNT(sWire), V_WIRE, GLOW_BLUE, F_SHAKE, 0},
  {ACID_TRAP_HOLE, COUNT(sAcid), V_POOL, GLOW_GREEN, 0, 0},
  {WIDESPREAD_RUIN, COUNT(sRuin), V_BLAST, GLOW_GOLD, F_SHAKE, 0},
  {TORRENTIAL_TRIBUTE, COUNT(sTorrent), V_GEYSER, GLOW_BLUE, F_SHAKE, 0},
  {FINAL_DESTINY, COUNT(sDestiny), V_BLAST, GLOW_GOLD, F_SHAKE, 0},
  {SPARKS, COUNT(sSparks), V_BURN, GLOW_GOLD, F_HOLD, 2},
  {HINOTAMA, COUNT(sHinotama), V_BURN, GLOW_GOLD, F_HOLD, 3},
  {FINAL_FLAME, COUNT(sFinalFlame), V_BURN, GLOW_GOLD, F_HOLD | F_SHAKE, 4},
  {OOKAZI, COUNT(sOokazi), V_BURN, GLOW_GOLD, F_HOLD | F_SHAKE, 6},
  {TREMENDOUS_FIRE, COUNT(sTremendous), V_BURN, GLOW_GOLD, F_HOLD | F_SHAKE, 8},
  {RESTRUCTER_REVOLUTION, COUNT(sRevolution), V_BURN, GLOW_GOLD, F_HOLD, 5},
};

/* ---- layout ------------------------------------------------------------- */

#define TILE_A CARD_ANIM_TILE(0, 8)
#define TILE_B CARD_ANIM_TILE(4, 8)
#define TILE_GLOW CARD_ANIM_TILE(8, 8)
#define TILE_SMALL(n) CARD_ANIM_TILE(12 + ((n) & 1) * 2, 8 + ((n) >> 1) * 2)

/* sprite ids, front to back */
#define ID_DIGITS 0 /* 5 */
#define ID_FX 6     /* 20 */
#define ID_PARTS 26 /* 8 */
#define ID_GLOW 34
#define ID_SPARKS 35 /* 8 */
#define SPRITES_USED 43

/* matrices: the parts have 0..7 */
#define MTX_FX 8 /* 12 */
#define MTX_GLOW 20
#define MTX_DIGITS 21

#define PAL_ART CARD_ANIM_PAL_A
#define PAL_FX CARD_ANIM_PAL_C

#define CENTER_X 120
#define CENTER_Y 80

/* the frame each part of the animation starts on */
#define AT_RISE 4
#define AT_SHOW 26
#define AT_CAST 52
#define AT_HIT 70
#define AT_LEAVE 98
#define AT_END 122

void PlayMusic(int);

static const struct Show *FindShow(u16 card) {
  u8 i;

  for (i = 0; i < ARRAY_COUNT(sShows) - 1; i++)
    if (sShows[i].card == card)
      break;
  return &sShows[i];
}

u8 CardAnim_HasShow(u16 card) {
  return FindShow(card)->card == card;
}

/* ---- preparing ---------------------------------------------------------- */

/* Where each part's tiles go: the sprite area above row 8 is four columns of
   two halves; a tall part takes a column. */
static void Place(const struct Show *show, u16 *tiles) {
  u8 half = 0;
  u8 i;

  for (i = 0; i < show->count; i++)
    if (show->parts[i].layer->height == 64) {
      tiles[i] = CARD_ANIM_TILE(half / 2 * 4, 0);
      half += 2;
    }
  for (i = 0; i < show->count; i++)
    if (show->parts[i].layer->height != 64) {
      tiles[i] = CARD_ANIM_TILE(half / 2 * 4, (half & 1) * 4);
      half++;
    }
}

static const struct CardAnimGfx *const sGlows[] = {
  &gShowAnimGlowGold, &gShowAnimGlowBlue, &gShowAnimGlowViolet,
  &gShowAnimGlowGreen,
};

static const struct CardAnimGfx *const sDigits[] = {
  &gShowAnimDigit0, &gShowAnimDigit1, &gShowAnimDigit2, &gShowAnimDigit3,
  &gShowAnimDigit4, &gShowAnimDigit5, &gShowAnimDigit6, &gShowAnimDigit7,
  &gShowAnimDigit8, &gShowAnimDigit9, &gShowAnimDigit10,
};
#define MINUS 10

/* What each verb throws (A) and what it leaves where it lands (B), and up to
   two small sprites. */
struct VerbGfx {
  const struct CardAnimGfx *a;
  const struct CardAnimGfx *b;
  const struct CardAnimGfx *small0;
  const struct CardAnimGfx *small1;
};

static const struct VerbGfx sVerbGfx[] = {
  [V_NONE] = {0, 0, &gShowAnimSparkGold, 0},
  [V_STRIKE] = {&gShowAnimLightning, &gShowAnimBurstFire, &gShowAnimSparkGold, 0},
  [V_CROSS] = {&gShowAnimStroke, &gShowAnimBurstViolet, &gShowAnimSparkViolet, 0},
  [V_LOCK] = {&gShowAnimRingGold, &gShowAnimBurstFire, &gShowAnimSparkGold, 0},
  [V_STORM] = {&gShowAnimBurstDirt, &gShowAnimBurstIce, &gShowAnimDebris, 0},
  [V_BEAM] = {&gShowAnimBeam, &gShowAnimBurstIce, &gShowAnimSparkGold, &gShowAnimUp},
  [V_SOUL] = {&gShowAnimGlowViolet, &gShowAnimBurstViolet, &gShowAnimSparkViolet, 0},
  [V_SLASH] = {&gShowAnimStroke, &gShowAnimBurstViolet, &gShowAnimSparkViolet, 0},
  [V_DARK] = {&gShowAnimRingViolet, &gShowAnimBurstViolet, &gShowAnimSparkViolet, 0},
  [V_CARDS] = {0, &gShowAnimBurstFire, &gShowAnimSparkGold, &gShowAnimCard},
  [V_GRAB] = {0, &gShowAnimRingViolet, &gShowAnimSparkViolet, 0},
  [V_GOO] = {&gShowAnimGoo, &gShowAnimBurstDirt, &gShowAnimSparkGold, 0},
  [V_SNAP] = {&gShowAnimJaw, &gShowAnimBurstFire, &gShowAnimSparkGold, 0},
  [V_WIRE] = {&gShowAnimWire, &gShowAnimBurstIce, &gShowAnimSparkGold, 0},
  [V_POOL] = {&gShowAnimPuddle, &gShowAnimWater, &gShowAnimSparkGold, 0},
  [V_BLAST] = {&gShowAnimFireball, &gShowAnimBurstFire, &gShowAnimDebris, 0},
  [V_GEYSER] = {&gShowAnimWater, &gShowAnimBurstIce, &gShowAnimSparkGold, 0},
  [V_BURN] = {&gShowAnimFireball, &gShowAnimBurstFire, 0, 0},
};

/* The minus sign and the figures of n, at most five: the small tile slot of
   each, loading each figure once. */
struct Number {
  u8 count;
  u16 tile[5];
};

static void SplitNumber(u16 n, u8 *digits, u8 *count) {
  u8 reversed[5];
  u8 length = 0;
  u8 i;

  do {
    reversed[length++] = n % 10;
    n /= 10;
  } while (n && length < 4);
  digits[0] = MINUS;
  for (i = 0; i < length; i++)
    digits[i + 1] = reversed[length - 1 - i];
  *count = length + 1;
}

static void LoadNumber(u16 n, struct Number *number) {
  u8 digits[5];
  u8 loaded[4];
  u8 slots = 0;
  u8 i;
  u8 j;

  SplitNumber(n, digits, &number->count);
  for (i = 0; i < number->count; i++) {
    for (j = 0; j < slots && loaded[j] != digits[i]; j++)
      ;
    if (j == slots && slots < 4) {
      loaded[slots++] = digits[i];
      CardAnim_Upload(sDigits[digits[i]], TILE_SMALL(j));
    }
    number->tile[i] = TILE_SMALL(j < 4 ? j : 0);
  }
}

void CardAnim_PrepareShow(const struct CardAnimContext *ctx) {
  const struct Show *show = FindShow(ctx->cardId);
  const struct VerbGfx *gfx = &sVerbGfx[show->verb];
  const struct CardAnimLayer *layers[8];
  u16 tiles[8];
  u8 colors[64];
  u8 *art;
  u8 i;

  CardAnim_SetPalette(PAL_FX, gShowAnimPalette);
  if (gfx->a)
    CardAnim_Upload(gfx->a, TILE_A);
  if (gfx->b)
    CardAnim_Upload(gfx->b, TILE_B);
  CardAnim_Upload(sGlows[show->glow], TILE_GLOW);
  if (show->verb == V_BURN)
    LoadNumber(ctx->damage, ctx->work);
  if (gfx->small0)
    CardAnim_Upload(gfx->small0, TILE_SMALL(0));
  if (gfx->small1)
    CardAnim_Upload(gfx->small1, TILE_SMALL(1));

  art = CardAnim_LoadArt(show->card);
  for (i = 0; i < show->count; i++)
    layers[i] = show->parts[i].layer;
  CardAnim_ArtPalette(show->card, art, layers, show->count, PAL_ART, colors);
  Place(show, tiles);
  for (i = 0; i < show->count; i++)
    CardAnim_UploadLayer(show->card, art, layers[i], colors, layers[i]->height,
                         tiles[i]);
}

/* ---- the figure --------------------------------------------------------- */

struct Pose {
  s16 x;
  s16 y;
  s16 size; /* 256 is the size of the art */
  s16 squash;
  u8 angle;
};

/* 0 before the wind-up, 256 when fully drawn back, then -256 as it lets go and
   0 again. */
static s16 Wind(u16 t) {
  if (t < AT_CAST)
    return CardAnim_EaseInOut(t - AT_SHOW, AT_CAST - AT_SHOW - 2);
  if (t < AT_CAST + 8)
    return CardAnim_Mix(256, -256, CardAnim_EaseOut(t - AT_CAST, 8));
  return CardAnim_Mix(-256, 0, CardAnim_EaseInOut(t - AT_CAST - 14, 20));
}

static void DrawPart(const struct ShowPart *part, u8 n, u16 tile,
                     const struct Pose *p, u16 t) {
  const struct CardAnimLayer *layer = part->layer;
  s32 x = layer->left + 16 - part->x;
  s32 y = layer->top + layer->height / 2 - part->y;
  s16 wind = Wind(t);
  s16 wave = CardAnim_Sin(t * part->speed + part->phase);
  s16 dx = 0;
  s16 dy = 0;
  s16 sx = 256;
  s16 sy = 256;
  u8 turn = 0;
  u8 orbit = 0;
  s32 ax;
  s32 ay;

  switch (part->motion) {
  case M_SWAY:
    turn = wave * part->amount / 256;
    break;
  case M_STRIKE:
    turn = -wind * part->amount / 256;
    break;
  case M_ORBIT:
    orbit = turn = t * part->speed / 2;
    break;
  case M_CHOMP:
    dy = (wind > 0 ? wind : wind / 4) * part->amount / 256;
    break;
  case M_CLAW:
    dx = (wind > 0 ? wind : wind / 3) * part->amount / 256;
    turn = wind * part->amount / 768;
    break;
  case M_BOB:
    dy = wave * part->amount / 256;
    break;
  case M_PULSE:
    sx = sy = 256 + wave * part->amount / 256;
    break;
  case M_FLICKER:
    dx = (t & 2 ? 1 : -1) * part->amount;
    sx = 256 + ((t & 4) ? 48 : -16);
    break;
  case M_SURGE:
    sy = 256 + (wind > 0 ? wind : -wind) * part->amount / 256 +
         CardAnim_Sin(t * 20 + n * 70) / 12;
    y = y * sy / 256;
    break;
  }
  if (orbit) {
    s32 ox = (x * CardAnim_Cos(orbit) - y * CardAnim_Sin(orbit)) / 256;
    s32 oy = (x * CardAnim_Sin(orbit) + y * CardAnim_Cos(orbit)) / 256;

    x = ox;
    y = oy;
  }
  else if (turn) {
    s32 ox = (x * CardAnim_Cos(turn) - y * CardAnim_Sin(turn)) / 256;
    s32 oy = (x * CardAnim_Sin(turn) + y * CardAnim_Cos(turn)) / 256;

    x = ox;
    y = oy;
  }
  /* about the middle of the art, then the whole figure's pose */
  ax = (part->x - 40 + x + dx) * p->squash / 256;
  ay = (part->y - 40 + y + dy) * (512 - p->squash) / 256;
  x = (ax * CardAnim_Cos(p->angle) - ay * CardAnim_Sin(p->angle)) / 256;
  y = (ax * CardAnim_Sin(p->angle) + ay * CardAnim_Cos(p->angle)) / 256;
  CardAnim_AffineSprite(ID_PARTS + n, p->x + x * p->size / 256,
                        p->y + y * p->size / 256, 32, layer->height, tile,
                        PAL_ART, 0, n,
                        p->size * sx / 256 * p->squash / 256,
                        p->size * sy / 256 * (512 - p->squash) / 256,
                        p->angle + turn);
}

/* ---- verbs -------------------------------------------------------------- */

struct Stage {
  const struct CardAnimContext *ctx;
  const struct Show *show;
  const struct Pose *pose;
  s16 slid;
  u16 t;
};

static void Big(u8 id, u8 matrix, s16 x, s16 y, u16 tile, s16 sx, s16 sy,
                u8 angle, u8 flags) {
  CardAnim_AffineSprite(ID_FX + id, x, y, 32, 32, tile, PAL_FX, flags,
                        MTX_FX + matrix, sx, sy, angle);
}

/* The burst where an effect lands. */
static void Impact(u8 id, u8 matrix, s16 x, s16 y, s16 age) {
  s16 scale = CardAnim_Mix(96, 400, CardAnim_EaseOut(age, 12));

  if (age < 0 || age >= 14) {
    CardAnim_Hide(ID_FX + id);
    return;
  }
  Big(id, matrix, x, y, TILE_B, scale, scale, age * 5,
      age > 7 ? CARD_ANIM_BLEND : 0);
}

/* Verbs on a target use sprites 0..4 for bursts, 5..9 for what is thrown and
   10..19 for extras; matrices 0..4 and 5..9 to match. */
static void OnTarget(const struct Stage *s, u8 i, s16 tx, s16 ty) {
  u16 t = s->t;
  s16 cast = t - AT_CAST - i * 2; /* since this one was thrown */
  s16 hit = t - AT_HIT - i * 2;
  s16 fx = s->pose->x;
  s16 fy = s->pose->y;
  u8 live = cast >= 0 && hit < 0;
  s32 along = CardAnim_EaseInOut(cast, AT_HIT - AT_CAST - 2);

  switch (s->show->verb) {
  case V_STRIKE:
    if (hit >= -6 && hit < 10 && (t & 3) != 3)
      CardAnim_Line(ID_FX + 10 + i * 2, 2, tx + (t & 2 ? 14 : -10), -8, tx, ty + 6,
                    TILE_A, PAL_FX, MTX_FX + 5 + i, hit < 4 ? 256 : 140);
    else
      CardAnim_HideRange(ID_FX + 10 + i * 2, 2);
    Impact(i, i, tx, ty, hit + 2);
    break;
  case V_CROSS: {
    s16 size = CardAnim_Mix(60, 16, CardAnim_EaseOut(cast - 6, 12));

    /* gone soon after, to show the monster stood up beneath it */
    if (cast >= 4 && hit < 14) {
      CardAnim_Line(ID_FX + 10 + i * 2, 1, tx - size, ty - size, tx + size,
                    ty + size, TILE_A, PAL_FX, MTX_FX + 5 + i,
                    hit < 6 ? 176 : 176 - (hit - 6) * 20);
      CardAnim_Line(ID_FX + 11 + i * 2, 1, tx + size, ty - size, tx - size,
                    ty + size, TILE_A, PAL_FX, MTX_FX + 10 + (i & 1),
                    hit < 6 ? 176 : 176 - (hit - 6) * 20);
    }
    else
      CardAnim_HideRange(ID_FX + 10 + i * 2, 2);
    Impact(i, i, tx, ty, hit);
    break;
  }
  case V_LOCK:
  case V_DARK:
    if (cast >= 0 && t < AT_LEAVE) {
      s16 scale = CardAnim_Mix(640, 256, CardAnim_EaseOut(cast, AT_HIT - AT_CAST));

      if (hit >= 0)
        scale = 256 + CardAnim_Sin(hit * 16) * 24 / 256;
      Big(5 + i, 5 + i, tx, ty, TILE_A, scale, scale, t * 4, 0);
      if (live)
        CardAnim_Sprite(ID_FX + 10 + i, CardAnim_Mix(tx, fx, along),
                        CardAnim_Mix(ty, fy, along), 16, 16, TILE_SMALL(0),
                        PAL_FX, 0);
      else
        CardAnim_Hide(ID_FX + 10 + i);
    }
    else {
      CardAnim_Hide(ID_FX + 5 + i);
      CardAnim_Hide(ID_FX + 10 + i);
    }
    Impact(i, i, tx, ty, hit);
    break;
  case V_STORM: {
    u8 j;

    for (j = 0; j < 2; j++) {
      u8 angle = t * 9 + i * 50 + j * 128;
      s16 radius = 10 + CardAnim_Sin(t * 5 + i * 30) / 24;

      if (cast >= 0 && t < AT_HIT + 16)
        CardAnim_Sprite(ID_FX + 10 + i * 2 + j,
                        CardAnim_Mix(fx, tx, along) + CardAnim_Cos(angle) * radius / 256,
                        CardAnim_Mix(fy, ty, along) + CardAnim_Sin(angle) * radius / 256,
                        16, 16, TILE_SMALL(0), PAL_FX, 0);
      else
        CardAnim_Hide(ID_FX + 10 + i * 2 + j);
    }
    Impact(i, i, tx, ty, hit);
    break;
  }
  case V_BEAM:
    if (cast >= 0 && hit < 10)
      CardAnim_Line(ID_FX + 10 + i * 2, 2, fx, fy - 10,
                    CardAnim_Mix(fx, tx, CardAnim_EaseOut(cast, 10)),
                    CardAnim_Mix(fy - 10, ty, CardAnim_EaseOut(cast, 10)), TILE_A,
                    PAL_FX, MTX_FX + 5 + i, hit < 0 ? 256 : 256 - hit * 24);
    else
      CardAnim_HideRange(ID_FX + 10 + i * 2, 2);
    Impact(i, i, tx, ty, hit);
    if (hit >= 4 && t < AT_LEAVE)
      CardAnim_Sprite(ID_FX + 5 + i, tx,
                      ty + CardAnim_Mix(8, -8, CardAnim_EaseOut(hit - 4, 24)), 16,
                      16, TILE_SMALL(1), PAL_FX, 0);
    else
      CardAnim_Hide(ID_FX + 5 + i);
    break;
  case V_SOUL: {
    /* from the monster to this side's empty row */
    s16 home = s->ctx->source.y > DISPLAY_HEIGHT / 2 ? 108 : 52;
    s32 across = CardAnim_EaseInOut(t - AT_HIT + 2, 24);

    if (cast >= 0 && t < AT_HIT + 28) {
      s16 scale = hit < 0 ? CardAnim_Mix(64, 320, along) : 256;

      Big(5 + i, 5 + i, tx + CardAnim_Sin(across / 2) * 40 / 256,
          CardAnim_Mix(ty, home, across), TILE_A, scale, scale, 0,
          t & 2 ? CARD_ANIM_BLEND : 0);
    }
    else
      CardAnim_Hide(ID_FX + 5 + i);
    Impact(i, i, tx, ty, hit);
    break;
  }
  case V_SLASH: {
    s32 sweep = CardAnim_EaseOut(cast - 12, 8);

    if (cast >= 12 && hit < 8)
      CardAnim_Line(ID_FX + 10 + i * 2, 1, tx - 28, ty - 28,
                    CardAnim_Mix(tx - 28, tx + 28, sweep),
                    CardAnim_Mix(ty - 28, ty + 28, sweep), TILE_A, PAL_FX,
                    MTX_FX + 5 + i, hit < 0 ? 256 : 256 - hit * 28);
    else
      CardAnim_Hide(ID_FX + 10 + i * 2);
    Impact(i, i, tx, ty, hit);
    break;
  }
  case V_GRAB:
    if (cast >= 0 && hit < 10) {
      u8 j;

      /* a chain of dark lights, writhing */
      for (j = 0; j < 8; j++) {
        s32 at = along * (j + 1) / 8;

        CardAnim_Sprite(ID_FX + 10 + j,
                        CardAnim_Mix(fx, tx, at) + CardAnim_Sin(t * 12 + j * 40) * 7 / 256,
                        CardAnim_Mix(fy, ty, at), 16, 16, TILE_SMALL(0), PAL_FX, 0);
      }
      Big(5 + i, 5 + i, tx, ty + (hit > 0 ? hit : 0), TILE_B,
          CardAnim_Mix(500, 200, along), CardAnim_Mix(500, 200, along), t * 8, 0);
    }
    else {
      CardAnim_HideRange(ID_FX + 10, 8);
      CardAnim_Hide(ID_FX + 5 + i);
    }
    Impact(i, i, tx, ty, hit - 8);
    break;
  case V_GOO:
    if (cast >= 0 && t < AT_LEAVE) {
      s32 fall = CardAnim_EaseInOut(cast, AT_HIT - AT_CAST);
      s16 wide = 220;
      s16 tall = 340;

      if (hit >= 0) { /* it splats and sags */
        wide = CardAnim_Mix(220, 400, CardAnim_EaseOut(hit, 10));
        tall = CardAnim_Mix(340, 180, CardAnim_EaseOut(hit, 10));
      }
      Big(5 + i, 5 + i, tx, CardAnim_Mix(ty - 70, ty, fall), TILE_A, wide, tall, 0,
          hit > 10 ? CARD_ANIM_BLEND : 0);
    }
    else
      CardAnim_Hide(ID_FX + 5 + i);
    Impact(i, i, tx, ty, hit);
    break;
  case V_SNAP: {
    s16 gap = hit < -4 ? CardAnim_Mix(48, 30, along) : CardAnim_Mix(30, 6, CardAnim_EaseOut(hit + 4, 4));

    if (cast >= 0 && hit < 16) {
      Big(5 + i, 5 + i, tx, ty - gap, TILE_A, 256, 256, 0, 0);
      Big(10 + i, 10 + (i & 1), tx, ty + gap, TILE_A, 256, -256, 0, 0);
    }
    else {
      CardAnim_Hide(ID_FX + 5 + i);
      CardAnim_Hide(ID_FX + 10 + i);
    }
    Impact(i, i, tx, ty, hit);
    break;
  }
  case V_WIRE: {
    s32 pull = CardAnim_EaseOut(cast, 10);
    s16 tight = hit > -4 ? (t & 1) * 2 : 0;

    if (cast >= 0 && hit < 8) {
      CardAnim_Line(ID_FX + 10 + i * 2, 1, tx - 30, ty - 14 + tight,
                    CardAnim_Mix(tx - 30, tx + 30, pull), ty + 10 - tight, TILE_A,
                    PAL_FX, MTX_FX + 5 + i, 256);
      CardAnim_Line(ID_FX + 11 + i * 2, 1, tx + 30, ty - 8 - tight,
                    CardAnim_Mix(tx + 30, tx - 30, pull), ty + 16 + tight, TILE_A,
                    PAL_FX, MTX_FX + 10 + (i & 1), 256);
    }
    else
      CardAnim_HideRange(ID_FX + 10 + i * 2, 2);
    Impact(i, i, tx, ty, hit);
    break;
  }
  case V_POOL:
    if (cast >= 0 && t < AT_LEAVE) {
      s16 scale = CardAnim_Mix(32, 340, CardAnim_EaseOut(cast, AT_HIT - AT_CAST));

      if (t > AT_HIT + 14)
        scale = CardAnim_Mix(340, 32, CardAnim_EaseInOut(t - AT_HIT - 14, 14));
      Big(5 + i, 5 + i, tx, ty + 4, TILE_A, scale, scale, 0, 0);
    }
    else
      CardAnim_Hide(ID_FX + 5 + i);
    Impact(i, i, tx, ty - 4, hit);
    break;
  case V_BLAST:
    if (live)
      Big(5 + i, 5 + i, CardAnim_Mix(fx, tx, along),
          CardAnim_Mix(fy, ty, along) - CardAnim_Sin(along / 2) * 30 / 256, TILE_A,
          192, 192, t * 10, 0);
    else
      CardAnim_Hide(ID_FX + 5 + i);
    Impact(i, i, tx, ty, hit);
    Impact(10 + i, 10 + (i & 1), tx + (i & 1 ? 10 : -10), ty - 10, hit - 7);
    break;
  case V_GEYSER:
    if (cast >= 8 && hit < 14) {
      s16 tall = CardAnim_Mix(64, 500, CardAnim_EaseOut(cast - 8, 14));

      Big(5 + i, 5 + i, tx, ty + 14 - tall * 16 / 256, TILE_A, 240, tall, 0,
          hit > 6 ? CARD_ANIM_BLEND : 0);
    }
    else
      CardAnim_Hide(ID_FX + 5 + i);
    Impact(i, i, tx, ty - 10, hit);
    break;
  }
}

/* Fire at the other player's life points, and the number it takes. */
static void Burn(const struct Stage *s) {
  u16 t = s->t;
  const struct Number *number = s->ctx->work;
  u8 up = s->ctx->source.y > DISPLAY_HEIGHT / 2; /* their side is the top */
  s16 aim = up ? 28 : 132;
  u8 count = s->show->number;
  u8 i;

  for (i = 0; i < count; i++) {
    s16 cast = t - AT_CAST - i * 2 + 4;
    s16 hit = cast - 16;
    s16 x = CENTER_X + (i - count / 2) * 24 + (count & 1 ? 0 : 12);
    s16 size = 128 + count * 26;
    s32 along = CardAnim_EaseInOut(cast, 16);

    if (cast >= 0 && hit < 0) {
      s16 from = s->pose->x + (x - CENTER_X) / 3;

      Big(5 + i, 5 + i, CardAnim_Mix(from, x, along) + CardAnim_Sin(along / 2) * (x - CENTER_X) / 384,
          CardAnim_Mix(s->pose->y, aim, along), TILE_A, size, size + 96, 0,
          0);
    }
    else
      CardAnim_Hide(ID_FX + 5 + i);
    Impact(i < 5 ? i : 10 + i, i < 5 ? i : 10 + (i & 1), x, aim + (i & 1) * 6, hit);
  }
  for (i = 0; i < number->count; i++) {
    s16 age = t - AT_HIT - i * 2;
    s16 scale = CardAnim_Mix(520, 384, CardAnim_EaseOut(age, 8));

    if (age < 0 || t >= AT_LEAVE + 8)
      CardAnim_Hide(ID_DIGITS + i);
    else
      CardAnim_AffineSprite(ID_DIGITS + i,
                            CENTER_X + i * 18 - (number->count - 1) * 9,
                            (up ? 34 : 122) - (256 - CardAnim_EaseOut(age, 8)) * 12 / 256,
                            16, 16, number->tile[i], PAL_FX, 0, MTX_DIGITS, scale,
                            scale, 0);
  }
}

/* Two cards out of the pot and down to the hand. */
static void Cards(const struct Stage *s) {
  u8 i;

  for (i = 0; i < 2; i++) {
    s16 cast = s->t - AT_CAST - i * 8;
    s32 along = CardAnim_EaseInOut(cast, 24);
    s16 side = i ? 1 : -1;
    s16 scale = CardAnim_Mix(128, 420, along);

    if (cast < 0 || s->t >= AT_LEAVE)
      CardAnim_Hide(ID_FX + 10 + i);
    else
      CardAnim_AffineSprite(ID_FX + 10 + i,
                            CardAnim_Mix(s->pose->x, CENTER_X + side * 56, along),
                            CardAnim_Mix(s->pose->y, 138, along) -
                              CardAnim_Sin(along / 2) * 90 / 256,
                            16, 16, TILE_SMALL(1), PAL_FX, 0, MTX_FX + i, scale,
                            scale, side * CardAnim_Mix(96, 0, along));
  }
}

/* ---- the script --------------------------------------------------------- */

#define TINT_NIGHT CARD_ANIM_RGB(1, 3, 8)

static const u16 sFlashes[] = {
  CARD_ANIM_RGB(31, 28, 12), CARD_ANIM_RGB(20, 28, 31), CARD_ANIM_RGB(20, 8, 26),
  CARD_ANIM_RGB(16, 31, 14),
};

void CardAnim_Show(const struct CardAnimContext *ctx) {
  const struct Show *show = FindShow(ctx->cardId);
  struct Stage stage;
  struct Pose p;
  u16 tiles[8];
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  s16 pan = 0;
  s16 highest = DISPLAY_HEIGHT;
  u16 t;
  u8 i;

  Place(show, tiles);
  for (i = 0; i < ctx->targetCount; i++)
    if (ctx->targets[i].y < highest)
      highest = ctx->targets[i].y;
  if (ctx->targetCount && highest < 52)
    pan = 52 - highest;

  stage.ctx = ctx;
  stage.show = show;
  stage.pose = &p;
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 slid;
    s16 shake = 0;
    s32 clear = 0; /* how far the figure has moved out of the targets' way */
    s16 homeY;
    s16 homeSize;

    CardAnim_Frame();
    slid = CardAnim_Mix(0, pan,
                        t < AT_LEAVE
                          ? CardAnim_EaseInOut(t - AT_CAST + 10, 18)
                          : 256 - CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4));
    if (t >= AT_HIT && t < AT_HIT + 12)
      shake = (t & 2 ? 1 : -1) * ((AT_HIT + 15 - t) / 4);
    CardAnim_Shake(slid + shake);

    if (!(show->figure & F_HOLD))
      clear = CardAnim_EaseInOut(t - AT_CAST + 4, 16);
    homeY = CardAnim_Mix(CENTER_Y, 122, clear);
    homeSize = CardAnim_Mix(256, 168, clear);
    p.squash = 256;
    p.angle = 0;
    if (t < AT_LEAVE) {
      s32 along = CardAnim_EaseInOut(t - AT_RISE, AT_SHOW - AT_RISE);

      p.x = CardAnim_Mix(sx, CENTER_X, along);
      p.y = CardAnim_Mix(sy + slid, homeY, along) + CardAnim_Sin(t * 7) * 2 / 256;
      p.size = CardAnim_Mix(40, homeSize, along);
      if (show->figure & F_TUMBLE)
        p.angle = CardAnim_Mix(0, 256, CardAnim_EaseOut(t - AT_RISE, AT_SHOW - AT_RISE));
      if (t >= AT_SHOW && t < AT_CAST && (show->figure & F_SHAKE))
        p.x += (t & 2 ? 1 : -1) * (t - AT_SHOW) / 12;
      if (t >= AT_SHOW && (show->figure & F_LAUGH))
        p.squash = 256 + CardAnim_Sin((t - AT_SHOW) * 18) * 30 / 256;
      /* it swells as it lets go */
      if (t >= AT_CAST - 2 && t < AT_CAST + 16)
        p.size += CardAnim_Sin((t - AT_CAST + 2) * 128 / 18) * 36 / 256;
    }
    else {
      s32 along = CardAnim_EaseInOut(t - AT_LEAVE, AT_END - AT_LEAVE - 4);

      p.x = CardAnim_Mix(CENTER_X, sx, along);
      p.y = CardAnim_Mix(homeY, sy + slid, along);
      p.size = CardAnim_Mix(homeSize, 40, along);
    }

    if (t < AT_RISE || t >= AT_END - 4)
      CardAnim_HideRange(ID_PARTS, 8);
    else
      for (i = 0; i < show->count; i++)
        DrawPart(&show->parts[i], i, tiles[i], &p, t);

    /* light behind it: gathering, then bursting */
    if (t >= AT_SHOW && t < AT_CAST + 14) {
      s16 scale = t < AT_CAST
                    ? CardAnim_Mix(64, 320, CardAnim_EaseInOut(t - AT_SHOW, AT_CAST - AT_SHOW)) +
                        (t & 2 ? 20 : -20)
                    : CardAnim_Mix(320, 500, CardAnim_EaseOut(t - AT_CAST, 14));

      CardAnim_AffineSprite(ID_GLOW, p.x, p.y, 32, 32, TILE_GLOW, PAL_FX,
                            CARD_ANIM_BLEND, MTX_GLOW, scale, scale, 0);
    }
    else
      CardAnim_Hide(ID_GLOW);

    stage.t = t;
    stage.slid = slid;
    if (show->verb == V_BURN)
      Burn(&stage);
    else if (show->verb == V_CARDS)
      Cards(&stage);
    else {
      /* motes drawn in while it winds up */
      for (i = 0; i < 8; i++) {
        u8 angle = i * 32 + t * 3;
        s16 radius = CardAnim_Mix(70, 14, CardAnim_EaseInOut((t + i * 3) % 16, 16));

        if (t < AT_SHOW || t >= AT_CAST || show->verb == V_STORM)
          CardAnim_Hide(ID_SPARKS + i);
        else
          CardAnim_Sprite(ID_SPARKS + i, p.x + CardAnim_Cos(angle) * radius / 256,
                          p.y + CardAnim_Sin(angle) * radius / 256, 16, 16,
                          TILE_SMALL(0), PAL_FX, 0);
      }
      for (i = 0; i < ctx->targetCount && i < 5; i++)
        OnTarget(&stage, i, ctx->targets[i].x, ctx->targets[i].y + slid);
    }

    if (t == AT_CAST)
      PlayMusic(SFX_TRIBUTE);
    if (t == AT_HIT) {
      CardAnim_RevealBoard();
      PlayMusic(show->verb == V_BURN || show->verb == V_BLAST || show->verb == V_STORM
                  ? SFX_ATTACK_EXPLOSION_1
                  : SFX_ATTACK_SUCCESSFUL);
    }
    if (t >= AT_HIT && t < AT_HIT + 8)
      CardAnim_TintBoard(sFlashes[show->glow], CardAnim_Lerp(12, 0, t - AT_HIT, 8));
    else if (t >= AT_HIT + 8 && t <= AT_HIT + 20)
      CardAnim_TintBoard(TINT_NIGHT, CardAnim_Lerp(0, 9, t - AT_HIT - 8, 12));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
