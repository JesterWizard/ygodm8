#include "global.h"
#include "card.h"
#include "duel.h"
#include "gba/syscall.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_reborn_frames.h"

/*
 * Monster Reborn: the monster last sent to the other side's graveyard comes
 * back on the player's row. The ankh rises out of the card and hangs before its
 * blue rays over the zone to be filled, plunges into it, and a dome of light
 * opens there; the monster rises out of the pool and the dome falls apart in
 * drops. See tools/mods/gen_reborn_frames.py.
 */

#define FIGURE_TILE CARD_ANIM_TILE(0, 0)

#define ID_MONSTER 0
#define ID_FIGURE 1
#define SPRITES_USED 5

#define MTX_FIGURE 0
#define MTX_MONSTER 1

#define PAL CARD_ANIM_PAL_A

#define AT_OUT 6     /* the ankh leaves the card */
#define AT_HOVER 24
#define AT_DIVE 50
#define AT_OPEN 60
#define OPEN_TICKS 4
#define AT_DOME (AT_OPEN + REBORN_OPEN_FRAMES * OPEN_TICKS)
#define AT_MONSTER (AT_OPEN + 6)
#define RISE_TICKS 22
#define AT_BREAK (AT_MONSTER + RISE_TICKS + 8)
#define BREAK_TICKS 6
#define AT_END (AT_BREAK + REBORN_BREAK_FRAMES * BREAK_TICKS + 6)

void PlayMusic(int);

/* The monster's own sprite is taken off before anything is shown, and given
   back when it has risen. */
void CardAnim_PrepareReborn(const struct CardAnimContext *ctx) {
  u16 *taken = ctx->work;

  *taken = CardAnim_TakeCard(ctx->raisedCard);
  CardAnim_SetPalette(PAL, gRebornPalette);
  LZ77UnCompWram(gRebornFrames[0], ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, REBORN_FRAME_TILES,
                      REBORN_FRAME_TILES);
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
                          sParts[i][3], sTiles[i], PAL, flags, MTX_FIGURE, size,
                          size, 0);
}

static u8 FrameAt(u16 t) {
  if (t >= AT_BREAK) {
    u16 n = (t - AT_BREAK) / BREAK_TICKS;

    return REBORN_BREAK +
           (n < REBORN_BREAK_FRAMES ? n : REBORN_BREAK_FRAMES - 1);
  }
  if (t >= AT_DOME)
    return REBORN_SHIMMER + (t - AT_DOME) / 3 % REBORN_SHIMMER_FRAMES;
  if (t >= AT_OPEN)
    return REBORN_OPEN + (t - AT_OPEN) / OPEN_TICKS;
  return t / 4 % REBORN_RAYS;
}

void CardAnim_Reborn(const struct CardAnimContext *ctx) {
  const u16 *taken = ctx->work;
  struct CardAnimPoint to = CardAnim_CardCenter(ctx->raisedCard);
  s16 facing = CardAnim_CardAngle(ctx->raisedCard);
  /* where the ankh hangs: above the zone, all of it on the screen */
  s16 hx = to.x < 48 ? 48 : to.x > 192 ? 192 : to.x;
  s16 hy = to.y - 34 < 50 ? 50 : to.y - 34;
  u8 shown = 0;
  u16 t;

  for (t = 0; t < AT_END; t++) {
    u8 frame = FrameAt(t);

    CardAnim_Frame();
    if (frame != shown) {
      /* a copy still waiting (a skipped frame) mustn't read half of this
         one */
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, 0, 0);
      LZ77UnCompWram(gRebornFrames[frame], ctx->large);
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, REBORN_FRAME_TILES,
                          REBORN_FRAME_TILES);
      shown = frame;
    }

    if (t < AT_OUT)
      CardAnim_HideRange(ID_FIGURE, 4);
    else if (t < AT_HOVER) { /* up and out of the card, growing */
      s32 along = CardAnim_EaseOut(t - AT_OUT, AT_HOVER - AT_OUT);
      s16 size = CardAnim_Mix(48, 256, along);

      Figure(CardAnim_Mix(ctx->source.x, hx, along),
             CardAnim_Mix(ctx->source.y, hy, along), size, 0);
    }
    else if (t < AT_DIVE) /* hanging there, barely moving */
      Figure(hx, hy + CardAnim_Sin((t - AT_HOVER) * 9) * 3 / 256, 256, 0);
    else if (t < AT_OPEN) { /* down into the zone, faster all the way */
      s32 along = (t - AT_DIVE) * (t - AT_DIVE) * 256 /
                  ((AT_OPEN - AT_DIVE) * (AT_OPEN - AT_DIVE));

      Figure(CardAnim_Mix(hx, to.x, along), CardAnim_Mix(hy, to.y, along),
             CardAnim_Mix(256, 40, along), 0);
    }
    else if (t < AT_END - 4) /* the dome stands round the zone */
      Figure(to.x, to.y + 8 - (76 - 48), 256,
             t >= AT_BREAK + BREAK_TICKS ? CARD_ANIM_BLEND : 0);
    else
      CardAnim_HideRange(ID_FIGURE, 4);

    if (t == AT_OUT)
      CardAnim_HideCard(ctx->sourceCard);
    /* the new board: the monster's picture is in memory from here on */
    if (t == AT_OPEN)
      CardAnim_RevealBoard();

    if (t >= AT_MONSTER && t < AT_MONSTER + RISE_TICKS) {
      s16 k = t - AT_MONSTER;
      s32 along = CardAnim_EaseOut(k, 14);
      /* out of the pool, a little too high, and down on to the zone */
      s16 lift = k < 14 ? CardAnim_Mix(-12, 14, along)
                        : CardAnim_Mix(14, 0, CardAnim_EaseInOut(k - 14, 8));

      CardAnim_CardSprite(ID_MONSTER, to.x, to.y - lift, ctx->raisedCard,
                          MTX_MONSTER, CardAnim_Mix(160, 256, along),
                          CardAnim_Mix(24, 256, along), facing);
    }
    else
      CardAnim_Hide(ID_MONSTER);
    if (t == AT_MONSTER + RISE_TICKS)
      CardAnim_ReturnCard(ctx->raisedCard, *taken, 0);

    if (t == 0)
      PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
    if (t == AT_OPEN)
      PlayMusic(SFX_ATTACK_SUCCESSFUL);

    /* a deep teal dusk, a flash where it strikes, and daylight again */
    if (t <= AT_OUT + 12)
      CardAnim_TintApart(CARD_ANIM_RGB(0, 3, 6),
                         CardAnim_Lerp(9, 12, t, AT_OUT + 12),
                         CardAnim_Lerp(9, 8, t, AT_OUT + 12));
    else if (t >= AT_OPEN && t <= AT_OPEN + 10)
      CardAnim_TintApart(CARD_ANIM_RGB(12, 26, 31),
                         CardAnim_Lerp(12, 4, t - AT_OPEN, 10),
                         CardAnim_Lerp(10, 0, t - AT_OPEN, 10));
    else if (t > AT_OPEN + 10 && t <= AT_OPEN + 20)
      CardAnim_TintApart(CARD_ANIM_RGB(0, 3, 6),
                         CardAnim_Lerp(4, 11, t - AT_OPEN - 10, 10),
                         CardAnim_Lerp(0, 6, t - AT_OPEN - 10, 10));
    else if (t >= AT_BREAK && t <= AT_END - 2)
      CardAnim_TintApart(CARD_ANIM_RGB(1, 5, 8),
                         CardAnim_Lerp(11, 9, t - AT_BREAK, AT_END - 2 - AT_BREAK),
                         CardAnim_Lerp(6, 9, t - AT_BREAK, AT_END - 2 - AT_BREAK));
  }
  CardAnim_HideRange(0, SPRITES_USED);
}
