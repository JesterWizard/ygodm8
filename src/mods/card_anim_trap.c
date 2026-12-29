#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "gba/syscall.h"
#include "card_anim_fx.h"
#include "card_anim_trap_frames.h"

/*
 * The traps that spring on an attacker: House of Adhesive Tape, Eatgaboon,
 * Invisible Wire, Acid Trap Hole, Widespread Ruin and Torrential Tribute. The
 * trap flies to its victim and opens into its own art, which does what the
 * card does to the victim's card, then folds back into the trap's slot. See
 * tools/mods/gen_trap_frames.py.
 */

#define TILE_CARDS CARD_ANIM_TILE(12, 0)
#define TILE_SHARD(n) CARD_ANIM_TILE(12 + ((n) & 1) * 2, 8 + ((n) >> 1) * 2)

#define ID_SHARD 0  /* 8 */
#define ID_TRAP 8
#define ID_FRONT 10 /* 5 victims before the figure */
#define ID_BEHIND 40 /* and after it */
#define SPRITES_USED 45

#define MTX_FIGURE 0
#define MTX_VICTIM 1 /* 5 */
#define MTX_SHARD 6  /* 8 */
#define MTX_TRAP 14

#define PAL CARD_ANIM_PAL_B

#define AT_OPEN 8
#define AT_ACT 18 /* the frames start */
#define LEAVE_TICKS 18
#define BIG_SIZE 304 /* the figure; 256 is the size it was painted */

void PlayMusic(int);

struct Step {
  u8 frame;
  u8 ticks;
};

struct Trap {
  u16 card;
  const struct FxScene *scene;
  const struct Step *steps;
  u8 count;
  u8 hit;    /* the step at which the victim goes */
  s8 below;  /* how far under the figure's middle the victim is caught */
  u16 flash; /* the light as it goes */
};

static const struct Step sAdhesive[] = {
  {0, 5}, {1, 5}, {2, 5}, {0, 5}, {3, 5}, {4, 5}, {5, 8},
  {6, 6}, {7, 6}, {8, 8}, {9, 5}, {8, 10},
};
static const struct Step sEatgaboon[] = {
  {0, 5}, {1, 5}, {2, 5}, {3, 5}, {0, 5}, {1, 5},
  {4, 3}, {5, 8}, {6, 5}, {7, 5}, {6, 5}, {5, 8},
};
static const struct Step sWire[] = {
  {0, 4}, {1, 4}, {2, 4}, {3, 4}, {4, 4}, {2, 3},
  {3, 3}, {4, 3}, {5, 12}, {6, 6}, {7, 8}, {7, 6},
};
static const struct Step sAcid[] = {
  {0, 4}, {1, 4}, {2, 5}, {3, 5}, {4, 5}, {5, 5}, {2, 5}, {3, 5},
  {4, 5}, {6, 6}, {7, 6}, {5, 5}, {1, 4}, {0, 4},
};
static const struct Step sRuin[] = {
  {0, 5}, {1, 4}, {2, 5}, {3, 6}, {4, 7}, {5, 7},
  {4, 6}, {5, 6}, {6, 7}, {7, 9},
};
static const struct Step sTorrential[] = {
  {0, 5}, {1, 5}, {2, 5}, {3, 5}, {4, 5}, {5, 5}, {6, 5},
  {3, 5}, {4, 5}, {5, 5}, {6, 5}, {7, 6}, {8, 6},
};

#define STEPS(x) x, ARRAY_COUNT(x)

static const struct Trap sTraps[] = {
  {HOUSE_OF_ADHESIVE_TAPE, &gFxAdhesive, STEPS(sAdhesive), 9, 32,
   CARD_ANIM_RGB(31, 27, 8)},
  {EATGABOON, &gFxEatgaboon, STEPS(sEatgaboon), 7, 0,
   CARD_ANIM_RGB(28, 6, 4)},
  {INVISIBLE_WIRE, &gFxWire, STEPS(sWire), 9, 0, CARD_ANIM_RGB(24, 31, 31)},
  {ACID_TRAP_HOLE, &gFxAcid, STEPS(sAcid), 9, 12, CARD_ANIM_RGB(8, 28, 20)},
  {WIDESPREAD_RUIN, &gFxRuin, STEPS(sRuin), 1, 0, CARD_ANIM_RGB(31, 28, 16)},
  {TORRENTIAL_TRIBUTE, &gFxTorrential, STEPS(sTorrential), 7, 24,
   CARD_ANIM_RGB(14, 24, 31)},
};

static const struct Trap *Find(u16 card) {
  u8 i;

  for (i = 0; i < ARRAY_COUNT(sTraps) - 1; i++)
    if (sTraps[i].card == card)
      break;
  return &sTraps[i];
}

void CardAnim_PrepareTrap(const struct CardAnimContext *ctx) {
  u8 i;

  CardAnim_FxPrepare(ctx, Find(ctx->cardId)->scene);
  CardAnim_SetPalette(PAL, gFxTrapStampPalette);
  for (i = 0; i < 4; i++) {
    struct CardAnimGfx one;

    one.tiles = gFxShards.tiles + i * 4 * TILE_SIZE_4BPP;
    one.width = 2;
    one.height = 2;
    CardAnim_Upload(&one, TILE_SHARD(i));
  }
}

/* When step n starts. */
static u16 StepAt(const struct Trap *trap, u8 n) {
  u16 at = AT_ACT;
  u8 i;

  for (i = 0; i < n && i < trap->count; i++)
    at += trap->steps[i].ticks;
  return at;
}

struct Victim {
  s16 x;
  s16 y;
  s16 scaleX;
  s16 scaleY;
  s16 angle; /* added to how the card lay */
  u8 shown;
  u8 front;
  u8 blend;
};

/* What the trap does to the card in front of it: where it is at tick t, being
   caught at x, y by a figure whose middle is at fx, fy. */
static void Seize(const struct Trap *trap, u16 t, s16 fx, s16 fy,
                  struct Victim *v) {
  u16 hit = StepAt(trap, trap->hit);
  s16 k = t - hit;

  switch (trap->card) {
  case HOUSE_OF_ADHESIVE_TAPE:
    /* stuck to the end of the tape and hauled in at the door */
    k = t - StepAt(trap, 7);
    if (k >= 0) {
      s32 along = CardAnim_EaseInOut(k, hit - StepAt(trap, 7));

      v->y = CardAnim_Mix(v->y, fy - 2, along);
      v->scaleX = v->scaleY = CardAnim_Mix(256, 48, along);
      v->angle = CardAnim_Sin(k * 20) * 20 / 256;
      v->front = 1;
    }
    v->shown = t < hit;
    break;
  case EATGABOON:
    if (t >= StepAt(trap, 1) && t < StepAt(trap, 6))
      v->x += t & 2 ? 1 : -1;
    v->shown = t < hit;
    break;
  case INVISIBLE_WIRE:
    if (t >= StepAt(trap, 2) && t < hit) {
      v->x += t & 2 ? 1 : -1;
      if (t >= StepAt(trap, 8)) {
        v->scaleX = 208;
        v->scaleY = 296;
      }
    }
    v->shown = t < hit;
    break;
  case ACID_TRAP_HOLE:
    /* down into it, turning */
    k = t - StepAt(trap, 3);
    v->front = 1;
    if (k >= 0) {
      s32 along = CardAnim_EaseInOut(k, hit - StepAt(trap, 3));

      v->y += CardAnim_Mix(0, 10, along);
      v->scaleX = CardAnim_Mix(256, 96, along);
      v->scaleY = CardAnim_Mix(256, 48, along);
      v->angle = k * 3;
      v->blend = along > 160 && (t & 2);
    }
    v->shown = t < hit;
    break;
  case WIDESPREAD_RUIN:
    v->shown = t < hit;
    break;
  }
}

/* A card swept up in the water, the i-th of them. */
static void Sweep(const struct Trap *trap, u16 t, u8 i, struct Victim *v) {
  s16 k = t - (StepAt(trap, 1) + i * 3);
  u16 hit = StepAt(trap, trap->hit);

  if (k >= 0) {
    s32 along = CardAnim_EaseInOut(k, hit - StepAt(trap, 1));

    v->x += CardAnim_Sin(k * 9 + i * 50) * 14 / 256;
    v->y -= CardAnim_Mix(0, 56, along) + CardAnim_Sin(k * 12) * 3 / 256;
    v->scaleX = v->scaleY = CardAnim_Mix(256, 112, along);
    v->angle = k * (i & 1 ? 7 : -7);
    v->front = (k / 8 + i) & 1;
  }
  v->shown = t < hit;
}

static s16 Clamp(s16 value, s16 low, s16 high) {
  return value < low ? low : value > high ? high : value;
}

void CardAnim_Trap(const struct CardAnimContext *ctx) {
  const struct Trap *trap = Find(ctx->cardId);
  u8 flood = trap->card == TORRENTIAL_TRIBUTE;
  u8 count = flood ? (ctx->goneCount < 5 ? ctx->goneCount : 5)
                   : ctx->targetCount != 0;
  u8 cards[5];
  struct CardAnimPoint at[5];
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  s16 fx = 120;
  s16 fy = 80;
  u16 atHit = StepAt(trap, trap->hit);
  u16 atLeave = StepAt(trap, trap->count);
  u8 step = 0;
  u8 shown = 0;
  u16 t;
  u8 i;

  for (i = 0; i < count; i++) {
    cards[i] = flood ? ctx->gone[i] : ctx->targetCards[0];
    at[i] = flood ? CardAnim_CardCenter(cards[i]) : ctx->targets[0];
  }
  if (count && flood)
    fy = Clamp(at[0].y - 28, 56, 104);
  else if (count) {
    fx = Clamp(at[0].x, 56, 184);
    fy = Clamp(at[0].y - trap->below * BIG_SIZE / 256, 56, 104);
  }

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < atLeave + LEAVE_TICKS; t++) {
    s16 x = fx;
    s16 y = fy;
    s16 wide = 0;
    s16 tall = 0;
    u8 flags = 0;
    s16 age = t - atHit;

    CardAnim_Frame();
    while (step + 1 < trap->count && t >= StepAt(trap, step + 1))
      step++;
    CardAnim_FxFrame(ctx, trap->scene, &shown, trap->steps[step].frame);

    /* the trap leaps out of its slot */
    if (t == 0)
      CardAnim_HideCard(ctx->sourceCard);
    if (t < AT_OPEN + 4) {
      s32 along = CardAnim_EaseInOut(t, AT_OPEN + 4);
      s16 shrink = CardAnim_Mix(256, 96, along);

      CardAnim_CardSprite(ID_TRAP, CardAnim_Mix(sx, fx, along),
                          CardAnim_Mix(sy, fy, along), ctx->sourceCard,
                          MTX_TRAP, shrink, shrink, CardAnim_Mix(0, 256, along));
    }
    else
      CardAnim_Hide(ID_TRAP);

    if (t >= atLeave) {
      s32 along = CardAnim_EaseInOut(t - atLeave, LEAVE_TICKS - 2);

      x = CardAnim_Mix(fx, sx, along);
      y = CardAnim_Mix(fy, sy, along);
      wide = CardAnim_Mix(flood ? 512 : BIG_SIZE, 48, along);
      tall = CardAnim_Mix(BIG_SIZE, 48, along);
      if (t >= atLeave + LEAVE_TICKS / 2)
        flags = CARD_ANIM_BLEND;
    }
    else if (t >= AT_OPEN) {
      tall = CardAnim_Mix(64, BIG_SIZE, CardAnim_EaseOut(t - AT_OPEN, 10));
      wide = flood ? CardAnim_Mix(128, 512, CardAnim_EaseOut(t - AT_OPEN, 10)) : tall;
      if (trap->card == WIDESPREAD_RUIN && age >= 0)
        wide = tall = CardAnim_Mix(256, 384, CardAnim_EaseOut(age, 40));
    }
    CardAnim_FxFigure(x, y, wide, tall, flags);

    for (i = 0; i < count; i++) {
      struct Victim v;
      s32 along = CardAnim_EaseInOut(t - AT_ACT, 16);

      v.x = at[i].x;
      v.y = at[i].y;
      v.scaleX = v.scaleY = 256;
      v.angle = 0;
      v.shown = 1;
      v.front = 0;
      v.blend = 0;
      if (flood)
        Sweep(trap, t, i, &v);
      else {
        /* it is drawn to where the trap can have it */
        v.x = CardAnim_Mix(v.x, fx, along);
        v.y = CardAnim_Mix(v.y, fy + trap->below * BIG_SIZE / 256, along);
        Seize(trap, t, fx, fy, &v);
      }
      if (t == AT_ACT)
        CardAnim_HideCard(cards[i]);
      if (t < AT_ACT || !v.shown) {
        CardAnim_Hide(ID_FRONT + i);
        CardAnim_Hide(ID_BEHIND + i);
      }
      else {
        u8 id = (v.front ? ID_FRONT : ID_BEHIND) + i;

        CardAnim_Hide((v.front ? ID_BEHIND : ID_FRONT) + i);
        CardAnim_CardSprite(id, v.x, v.y, cards[i], MTX_VICTIM + i, v.scaleX,
                            v.scaleY, CardAnim_CardAngle(cards[i]) + v.angle);
      }
    }

    /* torn paper where the card was (the house and the pool keep theirs) */
    for (i = 0; i < 8; i++) {
      if (count && age >= 0 && age < 22 && trap->card != HOUSE_OF_ADHESIVE_TAPE &&
          trap->card != ACID_TRAP_HOLE) {
        u8 angle = i * 32 + 12;
        s16 reach = CardAnim_Mix(4, 46 + (i & 1) * 16, CardAnim_EaseOut(age, 22));
        s16 ox = flood ? at[i % count].x : fx;
        s16 oy = flood ? at[i % count].y - 56 : fy + trap->below * BIG_SIZE / 256;

        CardAnim_AffineSprite(ID_SHARD + i, ox + CardAnim_Cos(angle) * reach / 256,
                              oy + CardAnim_Sin(angle) * reach / 256 + age * age / 28,
                              16, 16, TILE_SHARD(i & 3), PAL,
                              age > 14 ? CARD_ANIM_BLEND : 0, MTX_SHARD + i, 256,
                              256, age * (i & 1 ? 11 : -13));
      }
      else
        CardAnim_Hide(ID_SHARD + i);
    }

    CardAnim_Shake(age >= 0 && age < 14 ? (age & 2 ? 1 : -1) * ((17 - age) / 5)
                                        : 0);
    if (t == AT_ACT)
      PlayMusic(SFX_TRIBUTE);
    if (age == 0)
      PlayMusic(count ? SFX_DESTROY_CARD : SFX_ATTACK_SUCCESSFUL);
    if (t == atHit + 12)
      CardAnim_RevealBoard();

    if (age >= 0 && age < 8)
      CardAnim_TintBoard(trap->flash, CardAnim_Lerp(8, 0, age, 8));
    else if (t < atLeave)
      CardAnim_TintApart(CARD_ANIM_RGB(1, 2, 4),
                         CardAnim_Lerp(9, 12, t, AT_ACT),
                         CardAnim_Lerp(9, 6, t, AT_ACT));
    else
      CardAnim_TintApart(CARD_ANIM_RGB(1, 5, 8),
                         CardAnim_Lerp(12, 9, t - atLeave, LEAVE_TICKS),
                         CardAnim_Lerp(6, 9, t - atLeave, LEAVE_TICKS));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
