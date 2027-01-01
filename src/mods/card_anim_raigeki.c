#include "global.h"
#include "card.h"
#include "duel.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_raigeki_frames.h"

/*
 * Raigeki: every monster on the other side is destroyed. The card's lightning
 * leaps out of it into the sky while the night falls; then a leader feels its
 * way down and one bolt after the other strikes a monster, which shows cracked
 * in the glare and flies apart. All goes dark for a breath, and the greatest
 * bolt, the one on the card, takes the last of them, twice over. God cards are
 * not struck.
 * See tools/mods/gen_raigeki_frames.py.
 */

/* The speeds, in 60ths of a second. */
#define DUSK_TICKS 7    /* until the board is dark */
#define SLIDE_TICKS 11  /* the board bringing the struck row to its place */
#define TURN_AT 2       /* the card turns edge-on once its lightning is out */
#define TURN_TICKS 7
#define AT_LEADER 9     /* the first leader comes down */
#define AT_LEADER_NEAR 7 /* and when the card lies at the top of the screen */
#define LEADER_TICKS 5
#define STAGGER 4       /* from one small bolt to the next */
#define BREATH 5        /* after the last small bolt: dark, a leader creeps */
#define CRACKED 4       /* how long a struck card holds together */
#define CRACKED_LAST 3
#define PIECES_TICKS 15 /* how long its pieces fly */
#define EMBERS_TICKS 16
/* with four or five cards to break, less of what is small and many */
#define PIECES_TICKS_CROWD 11
#define EMBERS_TICKS_CROWD 10
#define AFTER_TICKS 14  /* the great bolt blazes, before the light returns */
#define DAWN_TICKS 12
#define AGAIN 6         /* into it, it strikes a second time */

/* how dark: 16 is all night */
#define DIM 13
#define DIM_CARDS 6
#define DIM_BREATH 15
#define DIM_CARDS_BREATH 9
#define NIGHT CARD_ANIM_RGB(2, 1, 7)
#define GLARE CARD_ANIM_RGB(31, 30, 26)

#define ROW_Y 64  /* where the struck row is brought */
#define FOOT 10   /* a bolt's foot, below the middle of the card */
#define SMALL_FOOT 74 /* and from the top of its drawing */
#define GREAT_FOOT 89
#define SKY 160

/* tiles: one great drawing, or two small ones side by side, in rows 0 to 9 */
#define TILE_SLOT(s) CARD_ANIM_TILE((s) * 8, 0)
#define TILE_CRACK CARD_ANIM_TILE(0, 10)
#define TILE_EMBERS CARD_ANIM_TILE(8, 10)
#define TILE_RAIN CARD_ANIM_TILE(12, 10)
#define TILE_SPARK CARD_ANIM_TILE(14, 10)

/* four to a card: its pieces share them */
#define MTX_CARD(i) ((i) * 4)
#define MTX_SOURCE 20
#define MTX_MIRROR 21

#define DROPS 10 /* three threads each */
#define DROPS_CROWD 6
#define MAX_STRUCK MAX_ZONES_IN_ROW

enum { HOT = CARD_ANIM_PAL_A, ASH = CARD_ANIM_PAL_B };

void PlayMusic(int);

struct Struck {
  u8 card;
  s16 x;
  s16 y;
  u16 at; /* the tick it is hit */
};

struct Storm {
  u16 t;
  u8 next;  /* sprites are given out front to back */
  s16 slide;
  struct Struck struck[MAX_STRUCK]; /* in the order they are hit */
  u8 count;
  s16 x;    /* where the great bolt goes in */
  s16 y;
  u16 hit;  /* and when */
  u16 first; /* when the first leader starts down */
  u8 crowd;
  u8 board; /* the light as last set */
  u8 cards;
};

void CardAnim_PrepareRaigeki(const struct CardAnimContext *ctx) {
  u8 i;

  for (i = 0; i < 2; i++)
    CardAnim_SetPalette(i, gRaigekiPalettes[i]);
  CardAnim_Upload(&gRaigekiCrack, TILE_CRACK);
  CardAnim_Upload(&gRaigekiEmbers, TILE_EMBERS);
  CardAnim_Upload(&gRaigekiRain, TILE_RAIN);
  CardAnim_Upload(&gRaigekiSparks, TILE_SPARK);
  CardAnim_QueueTiles(gRaigekiSmall[RAIGEKI_LAUNCH], TILE_SLOT(1), 8, 10);
}

/* The next free sprite; the furthest back go without when there are none. */
static u8 Take(struct Storm *s) {
  return s->next < CARD_ANIM_SPRITES ? s->next++ : CARD_ANIM_SPRITES;
}

static void Put(struct Storm *s, s16 x, s16 y, u8 width, u8 height, u16 tile,
                u8 palette, u8 flags) {
  u8 id = Take(s);

  if (id < CARD_ANIM_SPRITES)
    CardAnim_Sprite(id, x, y, width, height, tile, palette, flags);
}

/* ---- the lightning ------------------------------------------------------ */

static void SmallBolt(struct Storm *s, u8 slot, s16 x, s16 foot, u8 flags) {
  s16 top = foot - SMALL_FOOT;

  Put(s, x, top + 32, 64, 64, TILE_SLOT(slot), HOT, flags);
  Put(s, x - 16, top + 72, 32, 16, TILE_SLOT(slot) + 8 * 32, HOT, flags);
  Put(s, x + 16, top + 72, 32, 16, TILE_SLOT(slot) + 8 * 32 + 4, HOT, flags);
}

static void GreatBolt(struct Storm *s, s16 x, s16 foot) {
  static const s8 sParts[8][6] = {
    /* from the foot's column and the top; width, height; tile column and row */
    {-16, 32, 64, 64, 0, 0}, {32, 32, 32, 64, 8, 0},
    {-48, 80, 32, 32, 12, 0}, {48, 80, 32, 32, 12, 4},
    {-16, 72, 32, 16, 0, 8}, {16, 72, 32, 16, 4, 8},
    {-16, 88, 32, 16, 8, 8}, {16, 88, 32, 16, 12, 8},
  };
  u8 i;

  for (i = 0; i < 8; i++)
    Put(s, x + sParts[i][0], foot - GREAT_FOOT + sParts[i][1], sParts[i][2],
        sParts[i][3], CARD_ANIM_TILE(sParts[i][4], sParts[i][5]), HOT, 0);
}

static void DrawSmall(u8 slot, u8 drawing) {
  CardAnim_QueueTiles(gRaigekiSmall[drawing], TILE_SLOT(slot), 8, 10);
}

static void DrawGreat(u8 drawing) {
  CardAnim_QueueTiles(gRaigekiGreat[drawing], TILE_SLOT(0), 16, 10);
}

/* The card's own lightning on its way up. */
static void Launch(struct Storm *s, s16 x, s16 foot) {
  static const u8 sDrawing[] = {0, 0, 1, 2, 3, 4, 5, 3};
  static const u8 sUp[] = {0, 0, 0, 0, 12, 36, 70, 112, 160};

  if (s->t >= ARRAY_COUNT(sUp))
    return;
  /* one drawing goes up a tick: the leader's come first */
  if (s->t > 1 && s->t < ARRAY_COUNT(sDrawing) && s->t < s->first)
    DrawSmall(1, RAIGEKI_LAUNCH + sDrawing[s->t]);
  SmallBolt(s, 1, x, foot - sUp[s->t], 0);
}

/* ---- the cards ---------------------------------------------------------- */

/* A point of a card's picture, from its middle, as the card lies. */
static struct CardAnimPoint Lay(s16 x, s16 y, u8 facing) {
  struct CardAnimPoint point;
  s16 c = CardAnim_Cos(facing);
  s16 n = CardAnim_Sin(facing);

  point.x = (x * c - y * n) / 256;
  point.y = (x * n + y * c) / 256;
  return point;
}

/* The card whole, with the light breaking out of its cracks once it is hit. The
   bolt goes in front of it down to the middle, where it enters. */
static void Whole(struct Storm *s, u8 i, s16 y, s16 age) {
  const struct Struck *one = &s->struck[i];
  s16 facing = CardAnim_CardAngle(one->card);
  s16 x = one->x;
  u8 half;
  u8 id;

  if (age >= 0) {
    u8 last = i + 1 == s->count;

    /* of the drawing that is up, the bolt alone over the card's upper half */
    Put(s, x, y + FOOT - (last ? GREAT_FOOT - 72 : SMALL_FOOT - 56), 16, 16,
        last ? CARD_ANIM_TILE(3, 8) : TILE_SLOT(i & 1) + 6 * 32 + 3, HOT, 0);
    x += age & 1 ? 1 : -1;
    for (half = 0; half < 2; half++) {
      struct CardAnimPoint at = Lay(0, half ? 8 : -8, facing);

      id = Take(s);
      if (id < CARD_ANIM_SPRITES)
        CardAnim_AffineSprite(id, x + at.x, y + at.y, 32, 16, TILE_CRACK + half * 4,
                              HOT, 0, MTX_CARD(i), 256, 256, facing);
    }
  }
  id = Take(s);
  if (id < CARD_ANIM_SPRITES)
    CardAnim_CardSprite(id, x, y, one->card, MTX_CARD(i), 256, 256, facing);
}

/* k ticks after it flew apart. */
static void Pieces(struct Storm *s, u8 i, s16 y, s16 k, u8 ticks) {
  static const s8 sSpin[4] = {5, -8, 11, -6};
  /* how far each is thrown, and how high */
  static const u8 sFar[RAIGEKI_PIECES] = {52, 88, 110, 76, 96, 100, 62};
  static const u8 sHigh[RAIGEKI_PIECES] = {9, 20, 12, 6, 15, 4, 18};
  const struct Struck *one = &s->struck[i];
  s16 facing = CardAnim_CardAngle(one->card);
  s32 out = CardAnim_EaseOut(k + 2, ticks + 2);
  s16 scale = CardAnim_Mix(256, 120, CardAnim_EaseInOut(k, ticks));
  u8 p;

  for (p = 0; p < RAIGEKI_PIECES; p++) {
    const u8 *box = gRaigekiPieces[p];
    u8 turn = (p + i) & 3;
    struct CardAnimPoint at = Lay(box[0] + box[2] / 2 - 16, box[1] + box[2] / 2 - 16,
                                  facing);
    u8 way = (p + i * 2) % RAIGEKI_PIECES;
    s16 far = sFar[way] * (i + 1 == s->count ? 10 : 8);
    /* even the inner ones get away from the middle */
    s16 dx = at.x + (at.x < 0 ? -5 : 5);
    s16 dy = at.y + (at.y < 0 ? -5 : 5);
    u8 id = Take(s);

    if (id < CARD_ANIM_SPRITES)
      CardAnim_CardPiece(id, one->x + at.x + dx * (far * out / 256) / 256,
                         y + at.y + dy * (far * 3 / 4 * out / 256) / 256 -
                           k * sHigh[way] / 8 + k * k / 8,
                         one->card, box[0], box[1], box[2],
                         k >= ticks - 4 ? CARD_ANIM_BLEND : 0,
                         MTX_CARD(i) + turn, scale, facing + sSpin[turn] * (k + 2));
  }
}

/* The burnt ground it leaves. */
static void Embers(struct Storm *s, s16 x, s16 foot, s16 age, u8 ticks) {
  u8 palette = age < ticks / 3 ? HOT : ASH;
  u8 flags = palette == ASH ? CARD_ANIM_BLEND : 0;
  u8 id;

  Put(s, x - 16, foot - 3, 32, 16, TILE_EMBERS, palette, flags);
  id = Take(s);
  if (id < CARD_ANIM_SPRITES)
    /* a mirrored sprite leaves its first column empty */
    CardAnim_AffineSprite(id, x + 15, foot - 3, 32, 16, TILE_EMBERS, palette, flags,
                          MTX_MIRROR, -256, 256, 0);
}

/* Sparks thrown up by a hit, falling again. */
static void Sparks(struct Storm *s, s16 x, s16 foot, s16 age, u8 count, u8 life,
                   u8 seed) {
  static const s8 sThrow[10][2] = {
    /* out and up, in 8ths of a pixel a tick */
    {-22, 30}, {19, 34}, {-10, 42}, {27, 22}, {9, 46},
    {-31, 20}, {14, 24}, {-16, 20}, {34, 30}, {-4, 34},
  };
  u8 i;

  for (i = 0; i < count; i++) {
    const s8 *throw = sThrow[(i + seed) % 10];
    u8 look = throw[0] > 0 ? 1 : 0;
    s16 last = life - i % 4 * 2;

    if (age < 0 || age >= last)
      continue;
    if (age > last / 2)
      look = age > last - 4 ? 3 : 2;
    Put(s, x + throw[0] * age / 8, foot - 6 - throw[1] * age / 8 + age * age / 7, 8, 8,
        TILE_SPARK + (look & 1) + (look >> 1) * 32, HOT, 0);
  }
}

/* ---- the sky ------------------------------------------------------------ */

static void Rain(struct Storm *s) {
  u8 i;

  for (i = 0; i < (s->crowd ? DROPS_CROWD : DROPS); i++) {
    u8 speed = 8 + (i * 5 & 3);
    s16 fallen = s->t * speed - i * (s->crowd ? 26 : 15);
    s16 age = s->t - s->hit;
    s16 pass;

    if (fallen < 0)
      continue;
    pass = fallen / (SKY + 24);
    fallen -= pass * (SKY + 24);
    /* no new ones once it is over, and none in the daylight */
    if (age >= AFTER_TICKS + 5 || (age > 6 && fallen / speed < age - 6))
      continue;
    Put(s, (i * 89 + pass * 67 + 21) % DISPLAY_WIDTH + 20 - fallen / 4, fallen - 12, 16,
        16, TILE_RAIN, HOT, age >= AFTER_TICKS ? CARD_ANIM_BLEND : 0);
  }
}

static void Light(struct Storm *s) {
  s16 age = s->t - s->hit;
  s16 board = CardAnim_Lerp(0, DIM, s->t + 1, DUSK_TICKS);
  s16 cards = CardAnim_Lerp(0, DIM_CARDS, s->t + 1, DUSK_TICKS);
  u8 i;

  for (i = 0; i + 1 < s->count; i++) {
    if (s->t == s->struck[i].at)
      board = DIM - 3;
  }
  if (age >= 0) {
    /* brighter than day, the field in its own colours for a moment, then the
       deepest dark until it strikes again */
    if (age == 0) {
      CardAnim_TintApart(GLARE, 6, 3);
      s->board = 255;
      return;
    }
    if (age < 3) {
      board = 5 + age;
      cards = 1 + age;
    }
    else {
      board = age < 5 || age == AGAIN + 1 ? 11 : age == AGAIN ? 8 : 14;
      cards = 4;
    }
    if (age >= AFTER_TICKS) {
      board = CardAnim_Lerp(14, 0, age - AFTER_TICKS, DAWN_TICKS);
      cards = CardAnim_Lerp(4, 0, age - AFTER_TICKS, DAWN_TICKS);
    }
  }
  else if (age >= -BREATH) {
    board = DIM_BREATH;
    cards = DIM_CARDS_BREATH;
  }
  /* it takes a while to work out */
  if (s->t && board == s->board && cards == s->cards)
    return;
  s->board = board;
  s->cards = cards;
  CardAnim_TintApart(NIGHT, board, cards);
}

/* ---- who is struck, and when -------------------------------------------- */

/* From right to left, and the one nearest the middle last. */
static void Survey(const struct CardAnimContext *ctx, struct Storm *s, u8 row) {
  s16 nearest = 999;
  u8 last = 0;
  s8 col;
  u8 i;

  s->count = 0;
  for (col = MAX_ZONES_IN_ROW - 1; col >= 0; col--) {
    u8 card = row * MAX_ZONES_IN_ROW + col;
    struct CardAnimPoint at = CardAnim_CardCenter(card);
    s16 away = at.x < 120 ? 120 - at.x : at.x - 120;

    for (i = 0; i < ctx->goneCount && ctx->gone[i] != card; i++)
      ;
    if (i == ctx->goneCount)
      continue;
    s->struck[s->count].card = card;
    s->struck[s->count].x = at.x;
    s->struck[s->count].y = at.y;
    if (away < nearest) {
      nearest = away;
      last = s->count;
    }
    s->count++;
  }
  if (s->count) {
    struct Struck one = s->struck[last];

    for (i = last; i + 1 < s->count; i++)
      s->struck[i] = s->struck[i + 1];
    s->struck[i] = one;
    s->x = one.x;
    s->y = one.y;
    return;
  }
  /* nobody: it goes into an empty place, never into a god */
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    static const u8 sCols[] = {2, 1, 3, 0, 4};

    last = row * MAX_ZONES_IN_ROW + sCols[i];
    if (gFixedZones[row][sCols[i]]->id == CARD_NONE)
      break;
  }
  s->x = CardAnim_CardCenter(last).x;
  s->y = CardAnim_CardCenter(last).y;
}

void CardAnim_Raigeki(const struct CardAnimContext *ctx) {
  static const u8 sGreat[] = {0, 1, 2, 3, 3, 4, 5, 5, 6, 6, 7, 7, 8, 9, 10};
  struct Storm s;
  u8 mine = WhoseTurn() == DUEL_PLAYER;
  s16 slide;
  s16 edge; /* of the card, where its lightning comes out */
  u16 end;
  u8 pieces;
  u8 embers;
  u8 facing = CardAnim_CardAngle(ctx->sourceCard);
  u8 i;

  Survey(ctx, &s, mine ? 1 : 2);
  slide = ROW_Y - s.y;
  s.crowd = s.count > 3;
  pieces = s.crowd ? PIECES_TICKS_CROWD : PIECES_TICKS;
  embers = s.crowd ? EMBERS_TICKS_CROWD : EMBERS_TICKS;
  /* only the near edge of theirs is on the screen */
  edge = mine ? -14 : 15;
  s.first = mine ? AT_LEADER : AT_LEADER_NEAR;
  if (s.count > 1) {
    for (i = 0; i < s.count; i++)
      s.struck[i].at = s.first + LEADER_TICKS + i * STAGGER;
    s.hit = s.struck[s.count - 2].at + STAGGER + 1 + BREATH;
  }
  else {
    s.first += 2; /* the whole sky has to be free for the great one */
    s.hit = s.first + LEADER_TICKS;
  }
  if (s.count)
    s.struck[s.count - 1].at = s.hit;
  end = s.hit + AFTER_TICKS + DAWN_TICKS;

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (s.t = 0; s.t <= end; s.t++) {
    s16 age = s.t - s.hit;
    s16 shake = 0;
    s16 y;

    s.slide = CardAnim_Mix(0, slide,
                           age < AFTER_TICKS - 2
                             ? CardAnim_EaseInOut(s.t - 1, mine ? SLIDE_TICKS : AT_LEADER_NEAR)
                             : 256 - CardAnim_EaseInOut(age - AFTER_TICKS + 2,
                                                        DAWN_TICKS));
    if (age >= 0 && age < 8)
      shake = (age & 2 ? 1 : -1) * ((11 - age) / 4);
    y = s.slide + shake;
    s.next = 0;

    CardAnim_Frame();

    if (s.t == 0)
      CardAnim_HideCard(ctx->sourceCard);

    /* in front: the cards that are hit, over the light that hits them */
    for (i = 0; i < s.count; i++) {
      s16 k = s.t - s.struck[i].at;
      s16 whole = i + 1 == s.count ? CRACKED_LAST : CRACKED;

      if (k == 1) { /* the bolt is on the screen and covers it */
        CardAnim_CutCard(s.struck[i].card, gRaigekiGaps);
        CardAnim_HideCard(s.struck[i].card);
      }
      if (k > 0 && k < whole)
        Whole(&s, i, s.struck[i].y + y, k);
      else if (k >= whole && k < whole + pieces)
        Pieces(&s, i, s.struck[i].y + y, k - whole, pieces);
    }
    if (!mine && s.t < s.first)
      Launch(&s, ctx->source.x, ctx->source.y + y + edge);
    if (s.t < TURN_AT + TURN_TICKS) {
      s16 wide = CardAnim_Mix(256, 8, CardAnim_EaseInOut(s.t - TURN_AT, TURN_TICKS));

      CardAnim_CardSprite(Take(&s), ctx->source.x, ctx->source.y + y, ctx->sourceCard,
                          MTX_SOURCE, wide, 256, facing);
    }

    /* the great bolt, and the leader it follows */
    if (age >= -LEADER_TICKS && age < (s16)ARRAY_COUNT(sGreat)) {
      u8 drawing = age < 0 ? RAIGEKI_GREAT_LEADER + LEADER_TICKS + age
                           : RAIGEKI_GREAT + sGreat[age];

      if (age <= 0 || sGreat[age] != sGreat[age - 1])
        DrawGreat(drawing);
      GreatBolt(&s, s.x, s.y + y + FOOT);
    }
    /* the small ones, in the two slots by turns */
    for (i = 0; i + 1 < s.count; i++) {
      s16 k = s.t - s.struck[i].at;
      s16 foot = s.struck[i].y + y + FOOT;
      u8 slot = i & 1;

      if (k >= (i ? 0 : -LEADER_TICKS) && k <= STAGGER) {
        if (k < STAGGER)
          DrawSmall(slot, k < 0 ? RAIGEKI_LEADER + LEADER_TICKS + k
                                : RAIGEKI_STRIKE + slot * 4 + k);
        SmallBolt(&s, slot, s.struck[i].x, foot, k < STAGGER ? 0 : CARD_ANIM_BLEND);
      }
      if (k == 0)
        PlayMusic(SFX_ATTACK_EXPLOSION_1);
    }
    if (mine && s.t < s.first + 2)
      Launch(&s, ctx->source.x, ctx->source.y + y + edge);

    for (i = 0; i + 1 < s.count; i++) {
      s16 k = s.t - s.struck[i].at;

      Sparks(&s, s.struck[i].x, s.struck[i].y + y + FOOT, k - 1,
             s.crowd ? 3 : 4, s.crowd ? 9 : 16, i * 3);
      if (k > STAGGER - 1 && k < embers)
        Embers(&s, s.struck[i].x, s.struck[i].y + y + FOOT, k, embers);
    }
    Sparks(&s, s.x, s.y + y + FOOT, age - 2, 10, AFTER_TICKS + DAWN_TICKS - 2, 0);
    if (age == 0)
      PlayMusic(SFX_ATTACK_EXPLOSION_2);

    /* gone before there is light enough to see it go */
    if (age > 2 && age < AFTER_TICKS + 5)
      Embers(&s, s.x, s.y + y + FOOT, age, AFTER_TICKS + 5);

    /* behind everything */
    Rain(&s);
    CardAnim_HideRange(s.next, CARD_ANIM_SPRITES - s.next);

    CardAnim_Shake(y);
    Light(&s);
  }
  CardAnim_Frame();
}
