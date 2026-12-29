#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "gba/syscall.h"
#include "card_anim_fx.h"
#include "card_anim_spell_frames.h"

/*
 * The cards that act on others on the field: Raigeki, Stop Defense, Heavy
 * Storm, Cyclon Laser, Beckon to Darkness, Dragon Capture Jar, Dark Necrofear
 * and Castle of Dark Illusions. The card flies out of its slot and opens into
 * its own art, which does what the card does to the cards in play, then goes
 * back. See tools/mods/gen_spell_frames.py.
 */

#define TILE_BEAM CARD_ANIM_TILE(12, 0)
#define TILE_STAMP CARD_ANIM_TILE(12, 4)
#define TILE_UP CARD_ANIM_TILE(12, 8)
#define TILE_MOTE CARD_ANIM_TILE(14, 8)

#define ID_FX 0      /* 15: stamps and lines */
#define ID_SOURCE 15
#define ID_CARD 16   /* 10 */
#define ID_SMALL 34  /* 12, behind the figure */
#define SPRITES_USED 46

#define MTX_FIGURE 0
#define MTX_CARD 1   /* 10, one to a card */
#define MTX_FX 11    /* 10 */
#define MTX_SOURCE 21

#define PAL CARD_ANIM_PAL_B
#define MAX_CARDS 10

#define AT_OPEN 8
#define AT_ACT 18
#define LEAVE_TICKS 18

void PlayMusic(int);

struct Step {
  u8 frame;
  u8 ticks;
};

struct Spell {
  u16 card;
  const struct FxScene *scene;
  const struct Step *steps; /* or none: the frames loop */
  u8 count;                 /* steps, or ticks the loop runs after AT_ACT */
  u8 hit;                   /* the tick after AT_ACT that the effect lands */
  u16 size;
  u16 flash;
};

static const struct Step sRaigeki[] = {
  {0, 6}, {1, 6}, {2, 4}, {3, 4}, {4, 4}, {5, 4}, {2, 4},
  {3, 4}, {4, 4}, {5, 4}, {2, 4}, {3, 4}, {1, 4}, {0, 4},
};
static const struct Step sKnight[] = {
  {0, 8}, {1, 8}, {0, 6}, {2, 8}, {3, 8}, {4, 10}, {3, 10}, {4, 10},
};
static const struct Step sLaser[] = {
  {0, 8}, {1, 6}, {1, 6}, {2, 3}, {3, 3}, {4, 3}, {5, 3}, {2, 3},
  {3, 3}, {4, 3}, {5, 3}, {2, 3}, {3, 3}, {4, 3}, {5, 3}, {1, 6}, {0, 8},
};
static const struct Step sClaw[] = {
  {0, 6}, {1, 6}, {0, 6}, {2, 4}, {3, 6}, {4, 6}, {3, 6}, {4, 8},
  {3, 6}, {4, 10},
};
static const struct Step sJar[] = {
  {0, 5}, {1, 5}, {2, 5}, {3, 5}, {4, 5}, {5, 5}, {4, 5},
  {5, 5}, {4, 5}, {5, 5}, {4, 5}, {5, 5}, {0, 5}, {1, 5},
};

#define STEPS(x) x, ARRAY_COUNT(x)

static const struct Spell sSpells[] = {
  {RAIGEKI, &gFxRaigeki, STEPS(sRaigeki), 14, 320, CARD_ANIM_RGB(31, 29, 14)},
  {STOP_DEFENSE, &gFxKnight, STEPS(sKnight), 22, 232, CARD_ANIM_RGB(24, 18, 31)},
  {HEAVY_STORM, &gFxStorm, 0, 76, 40, 320, CARD_ANIM_RGB(18, 28, 31)},
  {CYCLON_LASER, &gFxLaser, STEPS(sLaser), 24, 352, CARD_ANIM_RGB(14, 26, 31)},
  {BECKON_TO_DARKNESS, &gFxClaw, STEPS(sClaw), 26, 256,
   CARD_ANIM_RGB(26, 4, 6)},
  {DRAGON_CAPTURE_JAR, &gFxJar, STEPS(sJar), 30, 272,
   CARD_ANIM_RGB(16, 22, 31)},
  {DARK_NECROFEAR, &gFxNecrofear, 0, 66, 46, 256, CARD_ANIM_RGB(24, 8, 28)},
  {CASTLE_OF_DARK_ILLUSIONS, &gFxCastle, 0, 64, 34, 288,
   CARD_ANIM_RGB(10, 2, 14)},
};

static const struct Spell *Find(u16 card) {
  u8 i;

  for (i = 0; i < ARRAY_COUNT(sSpells) - 1; i++)
    if (sSpells[i].card == card)
      break;
  return &sSpells[i];
}

void CardAnim_PrepareSpell(const struct CardAnimContext *ctx) {
  CardAnim_FxPrepare(ctx, Find(ctx->cardId)->scene);
  CardAnim_SetPalette(PAL, gFxSpellStampPalette);
  CardAnim_Upload(ctx->cardId == RAIGEKI ? &gFxSpark : &gFxArc, TILE_BEAM);
  CardAnim_Upload(ctx->cardId == STOP_DEFENSE ? &gFxCross : &gFxStrike,
                  TILE_STAMP);
  CardAnim_Upload(&gFxUp, TILE_UP);
  CardAnim_Upload(&gFxMote, TILE_MOTE);
}

struct Show {
  const struct CardAnimContext *ctx;
  u16 t;
  s16 act;  /* ticks since AT_ACT */
  s16 age;  /* ticks since the effect landed */
  s16 x;    /* the figure */
  s16 y;
  u16 size;
  u8 cards[MAX_CARDS];
  struct CardAnimPoint at[MAX_CARDS];
  u8 count;
  s16 pan; /* how far the board is slid to bring the far row in */
  s16 home[MAX_CARDS];
};

/* One of the field's cards drawn where the effect has it. */
static void Card(const struct Show *s, u8 i, s16 x, s16 y, s16 scale,
                 s16 angle) {
  CardAnim_CardSprite(ID_CARD + i, x, y, s->cards[i], MTX_CARD + i, scale,
                      scale, CardAnim_CardAngle(s->cards[i]) + angle);
}

static void Stamp(u8 id, u8 matrix, s16 x, s16 y, u16 tile, s16 scale,
                  u8 angle, u8 flags) {
  CardAnim_AffineSprite(ID_FX + id, x, y, 32, 32, tile, PAL, flags,
                        MTX_FX + matrix, scale, scale, angle);
}

static void Little(u8 i, s16 x, s16 y, u16 tile, u8 flags) {
  CardAnim_Sprite(ID_SMALL + i, x, y, 16, 16, tile, PAL, flags);
}

/* Lightning on each card: the sky's bolt, a burst, and it burns away. */
static void Raigeki(struct Show *s) {
  u8 i;

  for (i = 0; i < s->count; i++) {
    s16 age = s->age - i * 3;
    s16 x = s->at[i].x;
    s16 y = s->at[i].y;

    if (age >= -3 && age < 12 && (age & 3) != 3)
      CardAnim_Line(ID_FX + i * 2, 2, s->x + (age & 2 ? 8 : -8),
                    s->y + 34 * (s16)s->size / 256, x, y, TILE_BEAM, PAL,
                    MTX_FX + i, age < 6 ? 224 : 112);
    else
      CardAnim_HideRange(ID_FX + i * 2, 2);
    if (age >= 0 && age < 14) {
      s16 scale = CardAnim_Mix(128, 400, CardAnim_EaseOut(age, 14));

      Stamp(10 + i, 5 + i, x, y, TILE_STAMP, scale, age * 9,
            age > 8 ? CARD_ANIM_BLEND : 0);
    }
    else
      CardAnim_Hide(ID_FX + 10 + i);
    if (age < 0)
      Card(s, i, x, y, 256, 0);
    else if (age < 18)
      Card(s, i, x + (age & 2 ? 2 : -2), y, CardAnim_Mix(256, 0, CardAnim_EaseInOut(age - 6, 12)),
           age > 6 ? (age - 6) * 4 : 0);
    else
      CardAnim_Hide(ID_CARD + i);
    if (age == 0)
      PlayMusic(SFX_ATTACK_EXPLOSION_1);
  }
}

/* The white cross slams on each defender, which is made to stand. */
static void Cross(struct Show *s) {
  u8 i;

  for (i = 0; i < s->count; i++) {
    s16 age = s->age - i * 4;
    s16 x = s->at[i].x;
    s16 y = s->at[i].y;
    s16 stand = 64; /* the sideways it was */

    if (age > 6)
      stand = CardAnim_Mix(64, 0, CardAnim_EaseInOut(age - 6, 12));
    Card(s, i, x, y, 256, stand);
    if (age >= -6 && age < 18) {
      s16 scale = age < 0 ? CardAnim_Mix(511, 288, CardAnim_EaseInOut(age + 6, 6))
                          : 288;

      Stamp(i, i, x, y, TILE_STAMP, scale, 0, age > 10 ? CARD_ANIM_BLEND : 0);
    }
    else
      CardAnim_Hide(ID_FX + i);
    if (age == 0)
      PlayMusic(SFX_DESTROY_CARD);
  }
}

/* Every card is torn up into the whirl and flung away. */
static void Storm(struct Show *s) {
  u8 i;

  /* it sweeps across the field */
  s->x = CardAnim_Mix(72, 168, CardAnim_EaseInOut(s->act - 8, 56));
  for (i = 0; i < s->count; i++) {
    s16 k = s->act - 8 - i * 3;
    s16 x = s->at[i].x;
    s16 y = s->at[i].y;

    if (k < 0)
      Card(s, i, x + (s->act > 0 && (s->t & 2) ? 1 : 0), y, 256, 0);
    else if (k < 40) {
      s32 along = CardAnim_EaseInOut(k, 40);
      u8 angle = k * 9 + i * 37;
      s16 radius = 22 + i * 3;

      Card(s, i,
           CardAnim_Mix(x, s->x, along) + CardAnim_Cos(angle) * radius / 256,
           CardAnim_Mix(y, s->y, along) + CardAnim_Sin(angle) * radius / 512 -
             CardAnim_Mix(0, 96, k * k * 256 / 1600),
           CardAnim_Mix(256, 112, along), k * 11);
    }
    else
      CardAnim_Hide(ID_CARD + i);
  }
  if (s->act == 8)
    PlayMusic(SFX_TRIBUTE);
  if (s->age == 0)
    PlayMusic(SFX_ATTACK_EXPLOSION_1);
}

/* The laser's charge pours into its monster, which grows stronger. */
static void Power(struct Show *s) {
  u8 i;

  if (!s->count)
    return;
  Card(s, 0, s->at[0].x + (s->age >= -4 && s->age < 20 && (s->t & 2) ? 1 : -0),
       s->at[0].y,
       256 + (s->age >= 0 && s->age < 24 ? CardAnim_Sin(s->age * 128 / 24) / 3 : 0),
       0);
  for (i = 0; i < 4; i++) {
    s16 age = s->age - i * 6;

    if (age >= 0 && age < 24)
      CardAnim_Sprite(ID_FX + i, s->at[0].x + (i & 1 ? 14 : -14) + (i - 1) * 3,
                      s->at[0].y + 10 - age, 16, 16, TILE_UP, PAL,
                      age > 16 ? CARD_ANIM_BLEND : 0);
    else
      CardAnim_Hide(ID_FX + i);
  }
  if (s->age >= 0 && s->age < 14)
    Stamp(8, 8, s->at[0].x, s->at[0].y, TILE_STAMP,
          CardAnim_Mix(128, 448, CardAnim_EaseOut(s->age, 14)), s->age * 7,
          CARD_ANIM_BLEND);
  else
    CardAnim_Hide(ID_FX + 8);
  if (s->age == 0)
    PlayMusic(SFX_ATTACK_SUCCESSFUL);
}

/* The claw reaches down to its prey, shuts on it and drags it off into the
   dark. */
static void Drag(struct Show *s) {
  /* where the hand grips, from the figure's middle */
  s16 gx = -8 * (s16)s->size / 256;
  s16 gy = 8 * (s16)s->size / 256;
  s16 tx = s->count ? s->at[0].x : 120;
  s16 ty = s->count ? s->at[0].y : 60;
  s32 reach = CardAnim_EaseInOut(s->act - 6, 16);
  s32 haul = CardAnim_EaseInOut(s->age - 8, 34);

  if (s->t >= AT_OPEN) {
    s->x = CardAnim_Mix(tx - gx + 76, tx - gx, reach) + CardAnim_Mix(0, 110, haul);
    s->y = CardAnim_Mix(ty - gy - 44, ty - gy, reach) - CardAnim_Mix(0, 84, haul);
  }
  if (s->count) {
    if (s->age < 0)
      Card(s, 0, tx + (s->age > -8 && (s->t & 2) ? 1 : 0), ty, 256, 0);
    else
      Card(s, 0, s->x + gx + (s->age < 8 && (s->t & 2) ? 2 : 0), s->y + gy,
           CardAnim_Mix(256, 96, haul), CardAnim_Sin(s->age * 9) * 24 / 256);
  }
  if (s->age == 0)
    PlayMusic(SFX_DESTROY_CARD);
}

/* Threads from the jar's mouth to each dragon, which is pulled down into
   defence. */
static void Capture(struct Show *s) {
  s16 my = s->y + 34 * (s16)s->size / 256;
  u8 i;

  for (i = 0; i < s->count; i++) {
    s16 age = s->age - i * 4;
    s16 x = s->at[i].x;
    s16 y = s->at[i].y;
    /* from upright on to its side */
    s16 turn = CardAnim_Mix(-64, 0, CardAnim_EaseInOut(age - 4, 16));

    Card(s, i, x + (age >= 0 && age < 20 && (s->t & 2) ? 1 : 0), y, 256, turn);
    if (age >= -8 && age < 22 && (age & 7) != 7)
      CardAnim_Line(ID_FX + i * 2, 2, s->x, my,
                    CardAnim_Mix(s->x, x, CardAnim_EaseOut(age + 8, 8)),
                    CardAnim_Mix(my, y, CardAnim_EaseOut(age + 8, 8)), TILE_BEAM,
                    PAL, MTX_FX + i, age < 14 ? 160 : 80);
    else
      CardAnim_HideRange(ID_FX + i * 2, 2);
    if (age == 0)
      PlayMusic(SFX_DESTROY_CARD);
  }
}

/* She gathers the other player's monster up and carries it over. */
static void Possess(struct Show *s) {
  struct CardAnimPoint to;
  s32 carry = CardAnim_EaseInOut(s->act - 18, 28);
  u8 i;
  s16 cx;
  s16 cy;

  if (!s->count || !s->ctx->raisedCount) {
    for (i = 0; i < 12; i++)
      CardAnim_Hide(ID_SMALL + i);
    return;
  }
  to = CardAnim_CardCenter(s->ctx->raisedCard);
  to.y += s->pan;
  cx = CardAnim_Mix(s->at[0].x, to.x, carry);
  cy = CardAnim_Mix(s->at[0].y, to.y, carry) - CardAnim_Sin(carry / 2) * 16 / 256;
  if (s->t >= AT_OPEN + 4 && s->act < 46) {
    s32 come = CardAnim_EaseInOut(s->t - AT_OPEN - 4, 16);

    s->x = CardAnim_Mix(120, cx, come);
    s->y = CardAnim_Mix(80, cy - 10, come);
  }
  else if (s->act >= 46) {
    s->x = to.x;
    s->y = to.y - 10;
  }
  if (s->act < 46)
    Card(s, 0, cx, cy, 256, 0);
  else /* it lands as its new owner's */
    Card(s, 0, to.x, to.y, 256,
         CardAnim_Mix(128, 0, CardAnim_EaseOut(s->act - 46, 10)));
  for (i = 0; i < 12; i++) {
    s16 age = (s->act + i * 5) % 30;

    if (s->act >= 0 && s->act < 56)
      Little(i, cx + CardAnim_Sin(i * 61 + s->t * 4) * 22 / 256, cy + 16 - age,
             TILE_MOTE, age > 18 ? CARD_ANIM_BLEND : 0);
    else
      CardAnim_Hide(ID_SMALL + i);
  }
  if (s->act == 18)
    PlayMusic(SFX_TRIBUTE);
}

/* The castle's darkness settles over its own side and hides it. */
static void Shroud(struct Show *s) {
  u8 i;

  for (i = 0; i < 12; i++) {
    u8 card = i % (s->count ? s->count : 1);
    s16 age = s->act - 10 - i * 2;

    if (s->count && age >= 0 && age < 26) {
      s32 along = CardAnim_EaseInOut(age, 26);

      CardAnim_Sprite(ID_FX + i, CardAnim_Mix(s->x, s->at[card].x, along) +
                                   CardAnim_Sin(age * 9 + i * 40) * 14 / 256,
                      CardAnim_Mix(s->y + 20, s->at[card].y, along), 16, 16,
                      TILE_MOTE, PAL, 0);
    }
    else
      CardAnim_Hide(ID_FX + i);
  }
  if (s->act == 10)
    PlayMusic(SFX_TRIBUTE);
}

void CardAnim_Spell(const struct CardAnimContext *ctx) {
  const struct Spell *spell = Find(ctx->cardId);
  struct Show s;
  u16 length = spell->count;
  u16 atLeave;
  s16 pan = 0; /* how far the board is slid at most */
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  u8 shown = 0;
  u8 step = 0;
  u16 stepEnd = 0;
  u16 taken[MAX_CARDS];
  u8 kept; /* whether the effect leaves those cards on the field */
  u8 i;

  s.ctx = ctx;
  s.size = spell->size;
  if (spell->steps) {
    length = 0;
    for (i = 0; i < spell->count; i++)
      length += spell->steps[i].ticks;
    stepEnd = spell->steps[0].ticks;
  }
  atLeave = AT_ACT + length;

  /* the cards the script moves: those the effect removed, or those it only
     changed */
  s.count = 0;
  switch (spell->card) {
  case RAIGEKI:
  case HEAVY_STORM:
  case BECKON_TO_DARKNESS:
  case DARK_NECROFEAR:
    for (i = 0; i < ctx->goneCount && s.count < MAX_CARDS; i++) {
      s.cards[s.count] = ctx->gone[i];
      s.at[s.count] = CardAnim_CardCenter(ctx->gone[i]);
      s.count++;
    }
    break;
  default:
    for (i = 0; i < ctx->targetCount && s.count < MAX_CARDS; i++) {
      s.cards[s.count] = ctx->targetCards[i];
      s.at[s.count] = ctx->targets[i];
      s.count++;
    }
    break;
  }

  kept = spell->card == STOP_DEFENSE || spell->card == CYCLON_LASER ||
         spell->card == DRAGON_CAPTURE_JAR ||
         spell->card == CASTLE_OF_DARK_ILLUSIONS;
  for (i = 0; i < s.count; i++) {
    /* the whirl needs no sliding: it takes the whole field */
    /* the claw and the lady need more room above their prey */
    s16 want = spell->card == BECKON_TO_DARKNESS ||
                   spell->card == DARK_NECROFEAR ? 74 : 58;

    s.home[i] = s.at[i].y;
    if (spell->card != HEAVY_STORM && want - s.at[i].y > pan)
      pan = want - s.at[i].y;
  }
  if (pan > 48)
    pan = 48;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (s.t = 0; s.t < atLeave + LEAVE_TICKS; s.t++) {
    s16 size = 0;
    u8 flags = 0;
    u8 frame;

    CardAnim_Frame();
    s.act = s.t - AT_ACT;
    s.age = s.act - spell->hit;
    if (spell->steps) {
      while (step + 1 < spell->count && s.act >= (s16)stepEnd)
        stepEnd += spell->steps[++step].ticks;
      frame = spell->steps[step].frame;
    }
    else
      frame = (s.t / 4) % spell->scene->count;
    CardAnim_FxFrame(ctx, spell->scene, &shown, frame);

    s.pan = CardAnim_Mix(0, pan,
                         s.t < atLeave
                           ? CardAnim_EaseInOut(s.t, AT_ACT)
                           : 256 - CardAnim_EaseInOut(s.t - atLeave,
                                                      LEAVE_TICKS - 2));
    for (i = 0; i < s.count; i++)
      s.at[i].y = s.home[i] + s.pan;
    s.x = 120;
    s.y = 76;
    if (spell->card == CYCLON_LASER && s.count) {
      /* the beam's end, up and to the left of the gun, on the monster */
      s16 reach = 30 * (s16)s.size / 256;

      s.x = s.at[0].x + reach > 196 ? 196 : s.at[0].x + reach;
      s.y = s.at[0].y + reach > 116 ? 116 : s.at[0].y + reach;
    }
    if (spell->card == RAIGEKI)
      s.y = 90;
    if (spell->card == STOP_DEFENSE)
      s.y = 106;
    if (spell->card == CASTLE_OF_DARK_ILLUSIONS)
      s.y = 64 + CardAnim_Sin(s.t * 4) * 4 / 256;

    if (s.t == 0) {
      CardAnim_HideCard(ctx->sourceCard);
      for (i = 0; i < s.count; i++)
        if (kept)
          taken[i] = CardAnim_TakeCard(s.cards[i]);
        else
          CardAnim_HideCard(s.cards[i]);
    }
    /* drawn as they lay until the effect reaches them */
    for (i = 0; i < s.count; i++) {
      s16 lie = spell->card == STOP_DEFENSE ? 64
                : spell->card == DRAGON_CAPTURE_JAR ? -64 : 0;

      Card(&s, i, s.at[i].x, s.at[i].y, 256, lie);
    }
    if (s.t >= AT_OPEN) {
      switch (spell->card) {
      case RAIGEKI:
        Raigeki(&s);
        break;
      case STOP_DEFENSE:
        Cross(&s);
        break;
      case HEAVY_STORM:
        Storm(&s);
        break;
      case CYCLON_LASER:
        Power(&s);
        break;
      case BECKON_TO_DARKNESS:
        Drag(&s);
        break;
      case DRAGON_CAPTURE_JAR:
        Capture(&s);
        break;
      case DARK_NECROFEAR:
        Possess(&s);
        break;
      case CASTLE_OF_DARK_ILLUSIONS:
        Shroud(&s);
        break;
      }
    }

    /* the card spins out of its slot and the picture opens out of it */
    if (s.t < AT_OPEN + 4) {
      s32 along = CardAnim_EaseInOut(s.t, AT_OPEN + 4);
      s16 shrink = CardAnim_Mix(256, 96, along);

      CardAnim_CardSprite(ID_SOURCE, CardAnim_Mix(sx, s.x, along),
                          CardAnim_Mix(sy, s.y, along), ctx->sourceCard,
                          MTX_SOURCE, shrink, shrink,
                          CardAnim_Mix(0, 256, along));
    }
    else
      CardAnim_Hide(ID_SOURCE);
    if (s.t >= atLeave) {
      s32 along = CardAnim_EaseInOut(s.t - atLeave, LEAVE_TICKS - 2);

      s.x = CardAnim_Mix(s.x, sx, along);
      s.y = CardAnim_Mix(s.y, sy, along);
      size = CardAnim_Mix(spell->size, 48, along);
      if (s.t >= atLeave + LEAVE_TICKS / 2)
        flags = CARD_ANIM_BLEND;
      /* Dark Necrofear stays on the field: she only fades */
      if (spell->card == DARK_NECROFEAR && (s.t & 1))
        size = 0;
    }
    else if (s.t >= AT_OPEN)
      size = CardAnim_Mix(64, spell->size, CardAnim_EaseOut(s.t - AT_OPEN, 10));
    /* the claw is gone into the dark */
    if (spell->card == BECKON_TO_DARKNESS && s.age > 40)
      size = 0;
    CardAnim_FxFigure(s.x, s.y, size, size, flags);

    CardAnim_Shake(s.pan + (s.age >= 0 && s.age < 16
                              ? (s.age & 2 ? 1 : -1) * ((19 - s.age) / 5)
                              : 0));
    if (s.act == (spell->hit > 16 ? spell->hit - 16 : 0))
      PlayMusic(SFX_TRIBUTE);
    if (s.t == AT_ACT + spell->hit + (length - spell->hit) * 3 / 4) {
      CardAnim_RevealBoard();
    }

    if (s.age >= 0 && s.age < 8)
      CardAnim_TintBoard(spell->flash, CardAnim_Lerp(9, 0, s.age, 8));
    else if (s.t < atLeave)
      CardAnim_TintApart(CARD_ANIM_RGB(1, 2, 4),
                         CardAnim_Lerp(9, 12, s.t, AT_ACT),
                         CardAnim_Lerp(9, 5, s.t, AT_ACT));
    else
      CardAnim_TintApart(CARD_ANIM_RGB(1, 5, 8),
                         CardAnim_Lerp(12, 9, s.t - atLeave, LEAVE_TICKS),
                         CardAnim_Lerp(5, 9, s.t - atLeave, LEAVE_TICKS));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
  if (kept)
    for (i = 0; i < s.count; i++)
      CardAnim_ReturnCard(s.cards[i], taken[i], 0);
}
