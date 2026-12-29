#include "global.h"
#include "card.h"
#include "duel.h"
#include "gba/syscall.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_destiny_frames.h"

/*
 * Final Destiny: every card on the board and in the hands is destroyed. The
 * card's picture grows out of its slot and the mushroom cloud goes up under a
 * red sky; a ring of fire races out from it and each card burns as the ring
 * reaches it, the camera following to the hand and then to the far side. The
 * cloud falls back into the card, which burns last. God cards are untouched.
 * See tools/mods/gen_destiny_frames.py.
 */

#define FIGURE_TILE CARD_ANIM_TILE(0, 0)
#define TILE_SPRITES CARD_ANIM_TILE(12, 0) /* 5 of 4x4, one below another */
#define TILE_PUFF(k) CARD_ANIM_TILE(12, (k) * 4)
#define TILE_CHARRED CARD_ANIM_TILE(0, 12)
#define TILE_CRUMBS CARD_ANIM_TILE(4, 12)

#define ID_ASH 0   /* one to a card, in front of the ring */
#define PUFFS 16
#define ID_PUFFS 26
#define ID_FIGURE 42
#define SPRITES_USED 46

#define MTX_FIGURE 0
#define MTX_ASH 1 /* and the 22 after it, one to a card */

#define PAL CARD_ANIM_PAL_A

#define CENTER_X 120
#define HOME_Y 70
/* where the column meets the ground, and the ring starts */
#define FOOT_X 122
#define FOOT_Y 100

#define RISE 18
#define AT_BLOOM 18
#define BLOOM_TICKS 3
#define AT_FLASH 42
#define AT_WAVE 44
#define WAVE_SPEED 4 /* pixels a tick, across */
#define AT_BACK 100  /* the cloud starts down into the card */
#define AT_GONE 124
#define AT_END 144
#define BURN_TICKS 20

void PlayMusic(int);

void CardAnim_PrepareDestiny(const struct CardAnimContext *ctx) {
  u8 i;

  CardAnim_SetPalette(PAL, gDestinyPalette);
  for (i = 0; i < 3; i++)
    CardAnim_Upload(&gDestinySprites[i], TILE_PUFF(i));
  CardAnim_Upload(&gDestinySprites[3], TILE_CHARRED);
  CardAnim_Upload(&gDestinySprites[4], TILE_CRUMBS);
  LZ77UnCompWram(gDestinyFrames[0], ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, DESTINY_FRAME_TILES,
                      DESTINY_FRAME_TILES);
}

/* The 96 pixel square frame as four sprites. */
static void Figure(s16 x, s16 y, s16 size, u8 flags) {
  static const s8 sParts[4][4] = {
    /* from the middle: x, y; width, height */
    {-16, -16, 64, 64},
    {32, -16, 32, 64},
    {-16, 32, 64, 32},
    {32, 32, 32, 32},
  };
  static const u16 sTiles[4] = {
    CARD_ANIM_TILE(0, 0), CARD_ANIM_TILE(8, 0),
    CARD_ANIM_TILE(0, 8), CARD_ANIM_TILE(8, 8),
  };
  u8 i;

  for (i = 0; i < 4; i++)
    CardAnim_AffineSprite(ID_FIGURE + i, x + sParts[i][0] * size / 256,
                          y + sParts[i][1] * size / 256, sParts[i][2],
                          sParts[i][3], sTiles[i], PAL, flags, MTX_FIGURE,
                          size, size, 0);
}

/* The card's crimson sky, cross fading from and back to the engine's tint. */
static void Sky(u16 t, u16 start, u16 end, u8 from, u8 to, u8 amount) {
  static const u8 sColors[3][3] = {{1, 5, 8}, {10, 1, 4}, {16, 1, 4}};
  u8 c[3];
  u8 i;

  for (i = 0; i < 3; i++)
    c[i] = CardAnim_Lerp(sColors[from][i], sColors[to][i], t - start, end - start);
  CardAnim_TintBoard(CARD_ANIM_RGB(c[0], c[1], c[2]), amount);
}

static s16 Move(u16 t, u16 start, u16 end, s16 a, s16 b) {
  return CardAnim_Mix(a, b, CardAnim_EaseInOut(t - start, end - start));
}

/* The board slides to show the hand as the ring reaches it, then the far side. */
static s16 Camera(u16 t, s16 toHand, s16 toFar) {
  if (t < AT_WAVE + 30) /* the hand burns before it turns away */
    return Move(t, AT_WAVE - 6, AT_WAVE + 12, 0, -toHand);
  if (t < AT_BACK)
    return Move(t, AT_WAVE + 30, AT_WAVE + 44, -toHand, toFar);
  return Move(t, AT_BACK, AT_BACK + 20, toFar, 0);
}

/* The tick the ring reaches a point; it is wider than it is tall. */
static u16 ReachTick(struct CardAnimPoint point) {
  s16 dx = point.x - FOOT_X;
  s16 dy = (point.y - FOOT_Y) * 3 / 2;

  if (dx < 0)
    dx = -dx;
  if (dy < 0)
    dy = -dy;
  return AT_WAVE + (dx > dy ? dx + dy / 2 : dy + dx / 2) / WAVE_SPEED;
}

/* A card that has burnt: black, then in pieces, blown away from the blast. */
static void Ash(u8 id, struct CardAnimPoint from, s16 since, s16 offset) {
  s16 out = from.x < FOOT_X ? -1 : 1;
  s32 along = CardAnim_EaseOut(since, BURN_TICKS);
  s16 size = since < 8 ? 256 : CardAnim_Mix(256, 80, (since - 8) * 256 / (BURN_TICKS - 8));

  if (since < 0 || since >= BURN_TICKS) {
    CardAnim_Hide(id);
    return;
  }
  CardAnim_AffineSprite(id, from.x + out * along * 14 / 256,
                        from.y + offset - along * 18 / 256, 32, 32,
                        since < 8 ? TILE_CHARRED : TILE_CRUMBS, PAL, 0,
                        MTX_ASH + (id - ID_ASH) % 23, size, size, out * since * 3);
}

static void Wave(u16 t, s16 offset) {
  s16 r = (t - AT_WAVE) * WAVE_SPEED + 12;
  u8 i;

  for (i = 0; i < PUFFS; i++) {
    u8 angle = i * 256 / PUFFS;

    if (t < AT_WAVE || r > 170)
      CardAnim_Hide(ID_PUFFS + i);
    else
      CardAnim_Sprite(ID_PUFFS + i, FOOT_X + CardAnim_Cos(angle) * r / 256,
                      FOOT_Y + offset + CardAnim_Sin(angle) * r / 384, 32, 32,
                      TILE_PUFF((i + t / 4) % 3), PAL,
                      r > 120 ? CARD_ANIM_BLEND : 0);
  }
}

void CardAnim_Destiny(const struct CardAnimContext *ctx) {
  u8 frame = 0;
  u8 shown = 0;
  s16 sx = ctx->source.x;
  s16 sy = ctx->source.y;
  s16 toHand = CardAnim_CardCenter(4 * MAX_ZONES_IN_ROW).y - 136;
  s16 toFar = 28 - CardAnim_CardCenter(0).y;
  u16 t;
  u8 i;

  if (toHand < 0)
    toHand = 0;
  if (toFar < 0)
    toFar = 0;
  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < AT_END; t++) {
    s16 x = CENTER_X;
    s16 y = HOME_Y;
    s16 size = 288;
    s16 offset = Camera(t, toHand, toFar);
    s16 shake = 0;

    CardAnim_Frame();
    if (t >= AT_FLASH && t < AT_FLASH + 24)
      shake = (t & 2 ? 1 : -1) * ((AT_FLASH + 27 - t) / 5);
    CardAnim_Shake(offset + shake);

    if (t < RISE) {
      s32 along = CardAnim_EaseInOut(t, RISE);

      x = CardAnim_Mix(sx, CENTER_X, along);
      y = CardAnim_Mix(sy, HOME_Y, along);
      size = CardAnim_Mix(40, 288, along);
    }
    else if (t >= AT_BACK) {
      s32 along = CardAnim_EaseInOut(t - AT_BACK, AT_GONE - AT_BACK);

      x = CardAnim_Mix(CENTER_X, sx, along);
      y = CardAnim_Mix(HOME_Y, sy + offset, along);
      size = CardAnim_Mix(288, 32, along);
    }

    if (t >= AT_BLOOM) {
      u16 n = (t - AT_BLOOM) / BLOOM_TICKS + 1;

      frame = n <= DESTINY_BLOOM
                ? n
                : DESTINY_BLOOM + 1 + (n - DESTINY_BLOOM - 1) % DESTINY_ROLL;
    }
    if (frame != shown) {
      /* a copy still waiting (a skipped frame) mustn't read half of this one */
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, 0, 0);
      LZ77UnCompWram(gDestinyFrames[frame], ctx->large);
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, DESTINY_FRAME_TILES,
                          DESTINY_FRAME_TILES);
      shown = frame;
    }
    if (t >= AT_GONE)
      CardAnim_HideRange(ID_FIGURE, 4);
    else /* the cards burn behind it, so it thins while the ring is out */
      Figure(x, y, size,
             t >= AT_WAVE + 4 && t < AT_BACK ? CARD_ANIM_BLEND : 0);

    Wave(t, offset);
    for (i = 0; i < ctx->goneCount; i++) {
      u8 card = ctx->gone[i];
      struct CardAnimPoint point = CardAnim_CardCenter(card);
      u16 reach = ReachTick(point);

      if (t == reach) {
        CardAnim_HideCard(card);
        PlayMusic(SFX_DESTROY_CARD);
      }
      Ash(ID_ASH + i, point, t - reach, offset);
    }
    /* the card itself, once the cloud is back in it */
    if (t == AT_GONE) {
      CardAnim_HideCard(ctx->sourceCard);
      PlayMusic(SFX_DESTROY_CARD);
    }
    Ash(ID_ASH + ctx->goneCount, ctx->source, t - AT_GONE, offset);

    if (t == AT_FLASH)
      PlayMusic(SFX_ATTACK_EXPLOSION_1);
    if (t == AT_END - 4)
      CardAnim_RevealBoard();

    if (t <= 12)
      Sky(t, 0, 12, 0, 1, 9);
    else if (t <= AT_FLASH - 4)
      Sky(t, 12, AT_FLASH - 4, 1, 1, CardAnim_Lerp(9, 13, t - 12, AT_FLASH - 16));
    else if (t >= AT_FLASH && t <= AT_FLASH + 6)
      CardAnim_TintBoard(CARD_ANIM_RGB(31, 29, 20),
                         CardAnim_Lerp(16, 0, t - AT_FLASH, 6));
    else if (t >= AT_FLASH + 8 && t <= AT_FLASH + 20)
      Sky(t, AT_FLASH + 8, AT_FLASH + 20, 2, 2,
          CardAnim_Lerp(2, 10, t - AT_FLASH - 8, 12));
    else if (t >= AT_BACK && t <= AT_END - 2)
      Sky(t, AT_BACK, AT_END - 4, 2, 0, CardAnim_Lerp(10, 9, t - AT_BACK, 20));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
