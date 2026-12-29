#include "global.h"
#include "card.h"
#include "duel.h"
#include "gba/syscall.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_brain_frames.h"

/*
 * Brain Control: the other side's strongest monster changes sides. The brain
 * from the card's art rises out of it and pulses; its green hands go out to the
 * monster, close on it and drag it across, turning it round, to the zone it now
 * holds. God cards can't be taken. See tools/mods/gen_brain_frames.py.
 */

#define TILE_HAND CARD_ANIM_TILE(0, 0)
#define TILE_BRAIN CARD_ANIM_TILE(8, 0)
#define TILE_RING CARD_ANIM_TILE(0, 8)

#define ID_HANDS 0 /* left and right, over the card */
#define ID_CARD 2
#define ID_BRAIN 3
#define ID_RINGS 4
#define RINGS 2 /* more would cost too much drawing time */
#define SPRITES_USED 6

#define MTX_LEFT 0
#define MTX_RIGHT 1
#define MTX_CARD 2
#define MTX_BRAIN 3
#define MTX_RINGS 4 /* and the two after it */

#define PAL CARD_ANIM_PAL_A

#define BRAIN_X 120
#define BRAIN_Y 128
#define APART 40       /* a hand's middle from the card's, clutching */
#define AT_BRAIN 6
#define AT_REACH 22    /* the hands set out */
#define AT_GRIP 40
#define AT_TAKE 52     /* the card comes away */
#define AT_DRAG 56
#define DRAG_TICKS 30
#define AT_DROP (AT_DRAG + DRAG_TICKS)
#define AT_LEAVE (AT_DROP + 8)
#define AT_END (AT_LEAVE + 24)

void PlayMusic(int);

struct Taking {
  u16 given; /* the new zone's sprite, off the screen until the card is there */
};

void CardAnim_PrepareBrain(const struct CardAnimContext *ctx) {
  struct Taking *taking = ctx->work;

  taking->given = CardAnim_TakeCard(ctx->raisedCard);
  CardAnim_SetPalette(PAL, gBrainPalette);
  /* the brain waits unpacked behind the hand */
  LZ77UnCompWram(gBrain, ctx->frames);
  CardAnim_QueueTiles(ctx->frames, TILE_BRAIN, 8, 8);
  CardAnim_Frame();
  LZ77UnCompWram(gBrainRing, ctx->frames);
  CardAnim_QueueTiles(ctx->frames, TILE_RING, 8, 4);
  CardAnim_Frame();
  LZ77UnCompWram(gBrainHands[0], ctx->large);
  CardAnim_QueueTiles(ctx->large, TILE_HAND, 8, 8);
}

/* The two hands either side of a point; half is how far each is from it. */
static void Hands(s16 x, s16 y, s16 half, s16 size, u8 flags) {
  CardAnim_AffineSprite(ID_HANDS, x - half, y, 64, 64, TILE_HAND, PAL, flags,
                        MTX_LEFT, size, size, 0);
  CardAnim_AffineSprite(ID_HANDS + 1, x + half, y, 64, 64, TILE_HAND, PAL,
                        flags, MTX_RIGHT, -size, size, 0);
}

/* Rings spreading from the brain while it has hold of something. */
static void Rings(u16 t) {
  u8 i;

  for (i = 0; i < RINGS; i++) {
    u8 k = (t + i * 12) % 24;

    if (t < AT_GRIP || t >= AT_DROP)
      CardAnim_Hide(ID_RINGS + i);
    else
      /* twice its size at the most: any more would be clipped */
      CardAnim_AffineSprite(ID_RINGS + i, BRAIN_X, BRAIN_Y - k / 2, 64, 32,
                            TILE_RING, PAL, k > 16 ? CARD_ANIM_BLEND : 0,
                            MTX_RINGS + i, 220 + k * 12, 220 + k * 12, 0);
  }
}

/* The fingers ripple while the hands travel, close, then keep adjusting their
   grip while they drag. */
static u8 Pose(u16 t) {
  if (t >= AT_DROP + 4 || t < AT_GRIP)
    return (t / 3) % 4;
  if (t < AT_GRIP + 4)
    return 4;
  if (t < AT_DRAG)
    return t < AT_TAKE ? 5 : 6;
  if (t < AT_DROP)
    return ((t - AT_DRAG) / 5) & 1 ? 5 : 6;
  return 4;
}

void CardAnim_Brain(const struct CardAnimContext *ctx) {
  const struct Taking *taking = ctx->work;
  u8 from = ctx->gone[0];
  u8 to = ctx->raisedCard;
  struct CardAnimPoint a = CardAnim_CardCenter(from);
  struct CardAnimPoint b = CardAnim_CardCenter(to);
  s16 wasTurned = CardAnim_CardAngle(from);
  s16 turns = CardAnim_CardAngle(to) - wasTurned;
  u8 shown = 0;
  u16 t;

  for (t = 0; t < AT_END; t++) {
    u8 pose = Pose(t);
    s16 cx = a.x;
    s16 cy = a.y;
    s16 size = 256;

    CardAnim_Frame();
    if (pose != shown) {
      /* a copy still waiting (a skipped frame) mustn't read half of this
         one */
      CardAnim_QueueTiles(ctx->large, TILE_HAND, 0, 0);
      LZ77UnCompWram(gBrainHands[pose], ctx->large);
      CardAnim_QueueTiles(ctx->large, TILE_HAND, 8, 8);
      shown = pose;
    }

    /* the brain: out of the card, beating, and back into it */
    if (t < AT_BRAIN)
      CardAnim_Hide(ID_BRAIN);
    else if (t < AT_END - 6) {
      s32 along = CardAnim_EaseOut(t - AT_BRAIN, 16);
      s16 beat = 256 + ((t % 16) < 4 ? 28 : (t % 16) < 8 ? 12 : 0);

      if (t >= AT_LEAVE)
        along = 256 - CardAnim_EaseInOut(t - AT_LEAVE, AT_END - 6 - AT_LEAVE);
      beat = beat * CardAnim_Mix(48, 256, along) / 256;
      CardAnim_AffineSprite(ID_BRAIN, CardAnim_Mix(ctx->source.x, BRAIN_X, along),
                            CardAnim_Mix(ctx->source.y, BRAIN_Y, along), 64, 64,
                            TILE_BRAIN, PAL, 0, MTX_BRAIN, beat, beat, 0);
    }
    else
      CardAnim_Hide(ID_BRAIN);
    if (t == AT_BRAIN)
      CardAnim_HideCard(ctx->sourceCard);
    Rings(t);

    /* the card being dragged */
    if (t >= AT_DRAG) {
      s32 along = CardAnim_EaseInOut(t - AT_DRAG, DRAG_TICKS);
      s16 lift = CardAnim_Sin((t < AT_DROP ? t - AT_DRAG : DRAG_TICKS) * 128 /
                              DRAG_TICKS);

      cx = CardAnim_Mix(a.x, b.x, along);
      cy = CardAnim_Mix(a.y, b.y, along) - lift * 14 / 256;
      size = 256 + lift * 72 / 256;
    }
    if (t == AT_TAKE)
      CardAnim_HideCard(from);
    if (t >= AT_TAKE && t < AT_DROP) {
      s32 along = CardAnim_EaseInOut(t - AT_DRAG, DRAG_TICKS);
      /* it fights the grip before it comes */
      s16 twist = t < AT_DRAG ? ((t & 2) ? 5 : -5) : 0;

      CardAnim_CardSprite(ID_CARD, cx, cy, from, MTX_CARD, size, size,
                          wasTurned + turns * along / 256 + twist);
    }
    else
      CardAnim_Hide(ID_CARD);
    /* the new board: the card is the player's from here on */
    if (t == AT_DROP) {
      CardAnim_RevealBoard();
      CardAnim_ReturnCard(to, taking->given, 0);
      PlayMusic(SFX_ATTACK_SUCCESSFUL);
    }

    if (t < AT_REACH)
      CardAnim_HideRange(ID_HANDS, 2);
    else if (t < AT_GRIP) { /* out from the brain to either side of it */
      s32 along = CardAnim_EaseInOut(t - AT_REACH, AT_GRIP - AT_REACH);

      Hands(CardAnim_Mix(BRAIN_X, a.x, along),
            CardAnim_Mix(BRAIN_Y - 16, a.y, along), CardAnim_Mix(30, 56, along),
            CardAnim_Mix(96, 256, along), 0);
    }
    else if (t < AT_TAKE) /* closing */
      Hands(a.x + (t >= AT_GRIP + 6 ? ((t & 2) ? 1 : -1) : 0), a.y,
            CardAnim_Mix(56, APART, CardAnim_EaseOut(t - AT_GRIP, 8)), 256, 0);
    else if (t < AT_DROP)
      Hands(cx, cy, APART + (size - 256) / 8, 256, 0);
    else if (t < AT_END - 8) { /* they let go and draw back to the brain */
      s32 along = CardAnim_EaseInOut(t - AT_DROP, AT_END - 8 - AT_DROP);

      Hands(CardAnim_Mix(b.x, BRAIN_X, along),
            CardAnim_Mix(b.y, BRAIN_Y - 8, along), CardAnim_Mix(APART, 34, along),
            CardAnim_Mix(256, 96, along),
            t > AT_LEAVE ? CARD_ANIM_BLEND : 0);
    }
    else
      CardAnim_HideRange(ID_HANDS, 2);

    if (t == AT_BRAIN)
      PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
    if (t == AT_TAKE)
      PlayMusic(SFX_ATTACK_EXPLOSION_1);

    /* dark red, a jolt as the card is torn off, and daylight again */
    if (t <= 16)
      CardAnim_TintApart(CARD_ANIM_RGB(3, 0, 4), CardAnim_Lerp(9, 12, t, 16),
                         CardAnim_Lerp(9, 5, t, 16));
    else if (t >= AT_TAKE && t <= AT_TAKE + 8)
      CardAnim_TintApart(CARD_ANIM_RGB(8, 0, 2),
                         CardAnim_Lerp(9, 12, t - AT_TAKE, 8),
                         CardAnim_Lerp(2, 5, t - AT_TAKE, 8));
    else if (t >= AT_LEAVE && t <= AT_END - 2)
      CardAnim_TintApart(CARD_ANIM_RGB(1, 5, 8),
                         CardAnim_Lerp(12, 9, t - AT_LEAVE, AT_END - 2 - AT_LEAVE),
                         CardAnim_Lerp(5, 9, t - AT_LEAVE, AT_END - 2 - AT_LEAVE));
    CardAnim_Shake(t >= AT_TAKE && t < AT_TAKE + 10
                     ? ((t & 2) ? 2 : -2)
                     : 0);
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
