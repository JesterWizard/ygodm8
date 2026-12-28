#include "global.h"
#include "card.h"
#include "duel.h"
#include "gba/syscall.h"
#include "constants/music_ids.h"
#include "card_anim.h"
#include "card_anim_reaper_frames.h"
#include "card_anim_show.h"

/*
 * Reaper of the Cards: a figure drawn for the animation (see
 * tools/mods/gen_reaper_frames.py) rather than cut from the card art, played
 * frame by frame. It rises from its card, hovers, draws the scythe back, cuts,
 * and the slash lands on the trap it destroys.
 */

#define FIGURE_TILE CARD_ANIM_TILE(0, 0)
#define TILE_STROKE CARD_ANIM_TILE(12, 0)
#define TILE_BURST CARD_ANIM_TILE(12, 4)
#define TILE_SPARK CARD_ANIM_TILE(12, 8)

#define ID_FX 0      /* 3: two cuts and a burst */
#define ID_FIGURE 6  /* 4 */
#define ID_SPARKS 10 /* 8 */
#define SPRITES_USED 18

#define MTX_FIGURE 0
#define MTX_SLASH 1 /* and 2 */
#define MTX_BURST 3

#define PAL_FIGURE CARD_ANIM_PAL_A
#define PAL_FX CARD_ANIM_PAL_C

#define CENTER_X 120
#define HOME_Y 84

/* drawn frames that the script keys its effects to */
#define F_REST 0
#define F_IDLE 8  /* frames of hovering */
#define F_HELD 13 /* drawn back, eyes alight */
#define F_BLOW 16
#define F_HIT 19

#define RISE 18
#define LEAVE 18

void PlayMusic(int);

void CardAnim_PrepareReaper(const struct CardAnimContext *ctx) {
  CardAnim_SetPalette(PAL_FIGURE, gReaperPalette);
  CardAnim_SetPalette(PAL_FX, gShowAnimPalette);
  CardAnim_Upload(&gReaperSlash, TILE_STROKE);
  CardAnim_Upload(&gShowAnimBurstViolet, TILE_BURST);
  CardAnim_Upload(&gShowAnimSparkViolet, TILE_SPARK);
  LZ77UnCompWram(gReaperFrames[F_REST].tiles, ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, REAPER_FRAME_TILES,
                      REAPER_FRAME_TILES);
}

/* The 96 pixel square frame as four sprites; mirrored to face right. */
static void Figure(s16 x, s16 y, s16 size, u8 mirrored) {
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

  for (i = 0; i < 4; i++) {
    s16 dx = sParts[i][0] * size / 256;

    CardAnim_AffineSprite(ID_FIGURE + i, x + (mirrored ? -dx : dx),
                          y + sParts[i][1] * size / 256, sParts[i][2],
                          sParts[i][3], sTiles[i], PAL_FIGURE, 0, MTX_FIGURE,
                          mirrored ? -size : size, size, 0);
  }
}

struct Where {
  struct CardAnimPoint source;
  struct CardAnimPoint target;
  u8 aimed; /* there is a trap to cut */
  u8 mirrored;
  s16 pan;
};

/* The slash and burst on the trap, and the sparks that scatter from it. */
static void Cut(const struct Where *w, s16 age, s16 slid) {
  s16 tx = w->target.x;
  s16 ty = w->target.y + slid;
  s16 side = w->mirrored ? -1 : 1;
  u8 i;

  if (age < 0 || age >= 24 || !w->aimed) {
    CardAnim_HideRange(ID_FX, 3);
    CardAnim_HideRange(ID_SPARKS, 8);
    return;
  }
  /* two crescent cuts that sweep across the card, crossing */
  for (i = 0; i < 2; i++) {
    s16 t = age - i * 5;
    s16 way = i ? -side : side;
    s32 along = CardAnim_EaseOut(t, 10);
    s16 size = CardAnim_Mix(256, 576, along);

    if (t >= 0 && t < 13)
      CardAnim_AffineSprite(ID_FX + i, tx + way * CardAnim_Mix(14, -8, along),
                            ty + CardAnim_Mix(-14, 8, along), 32, 32,
                            TILE_STROKE, PAL_FIGURE,
                            t > 8 ? CARD_ANIM_BLEND : 0, MTX_SLASH + i,
                            way > 0 ? size : -size, size,
                            way * CardAnim_Mix(-24, 12, along));
    else
      CardAnim_Hide(ID_FX + i);
  }
  if (age >= 3 && age < 19) {
    s16 scale = CardAnim_Mix(128, 512, CardAnim_EaseOut(age - 3, 14));

    CardAnim_AffineSprite(ID_FX + 2, tx, ty, 32, 32, TILE_BURST, PAL_FX,
                          age > 11 ? CARD_ANIM_BLEND : 0, MTX_BURST, scale,
                          scale, age * 4);
  }
  else
    CardAnim_Hide(ID_FX + 2);
  for (i = 0; i < 8; i++) {
    s16 radius = CardAnim_Mix(4, 46, CardAnim_EaseOut(age - 4, 20));
    u8 angle = i * 32 + 11;

    if (age >= 4 && (age < 18 || (age & 2)))
      CardAnim_Sprite(ID_SPARKS + i, tx + CardAnim_Cos(angle) * radius / 256,
                      ty + CardAnim_Sin(angle) * radius / 256 + (age - 4) / 2, 16,
                      16, TILE_SPARK, PAL_FX, 0);
    else
      CardAnim_Hide(ID_SPARKS + i);
  }
}

void CardAnim_Reaper(const struct CardAnimContext *ctx) {
  struct Where w;
  u16 frame = 0;
  u8 held = 0; /* ticks the frame has been up */
  u8 shown = 0;
  s16 sinceHit = -1;
  u16 length = 0;
  u16 blow = 0; /* when the cut begins */
  u16 t;
  u16 i;

  w.source = ctx->source;
  w.aimed = ctx->targetCount != 0;
  w.target = w.aimed ? ctx->targets[0] : ctx->source;
  w.mirrored = w.aimed && w.target.x > CENTER_X;
  w.pan = w.aimed && w.target.y < 48 ? 48 - w.target.y : 0;
  for (i = 0; i < REAPER_FRAMES; i++) {
    if (i == F_BLOW)
      blow = length;
    length += gReaperFrames[i].ticks;
  }

  PlayMusic(SFX_MONSTER_EFFECT_ACTIVATION);
  for (t = 0; t < RISE + length + LEAVE; t++) {
    s16 slid;
    s16 x = CENTER_X;
    s16 y = HOME_Y;
    s16 size = 256;
    s32 lunge;
    s16 sinceBlow = t - RISE - blow;

    CardAnim_Frame();
    slid = CardAnim_Mix(0, w.pan,
                        t < RISE + length
                          ? CardAnim_EaseInOut(t - 4, RISE + 8)
                          : 256 - CardAnim_EaseInOut(t - RISE - length, LEAVE - 2));
    CardAnim_Shake(slid + (sinceHit >= 3 && sinceHit < 15
                             ? (t & 2 ? 1 : -1) * ((18 - sinceHit) / 4)
                             : 0));

    /* it lunges at the trap as it cuts, then drifts back */
    lunge = sinceBlow < 0 ? 0
            : sinceBlow < 10 ? CardAnim_EaseOut(sinceBlow, 10)
                             : 256 - CardAnim_EaseInOut(sinceBlow - 24, 22);
    if (w.aimed) {
      x += (w.target.x - CENTER_X) * lunge / 640;
      y -= 20 * lunge / 256;
    }
    if (t < RISE) {
      s32 along = CardAnim_EaseInOut(t, RISE);

      x = CardAnim_Mix(w.source.x, CENTER_X, along);
      y = CardAnim_Mix(w.source.y + slid, HOME_Y, along);
      size = CardAnim_Mix(48, 256, along);
    }
    else if (t >= RISE + length) {
      s32 along = CardAnim_EaseInOut(t - RISE - length, LEAVE - 2);

      x = CardAnim_Mix(CENTER_X, w.source.x, along);
      y = CardAnim_Mix(HOME_Y, w.source.y + slid, along);
      size = CardAnim_Mix(256, 40, along);
    }
    else {
      if (held >= gReaperFrames[frame].ticks && frame < REAPER_FRAMES - 1) {
        frame++;
        held = 0;
      }
      held++;
    }
    /* unpacked here, copied to the sprite tiles in the next blank */
    if (frame != shown) {
      LZ77UnCompWram(gReaperFrames[frame].tiles, ctx->large);
      CardAnim_QueueTiles(ctx->large, FIGURE_TILE, REAPER_FRAME_TILES,
                          REAPER_FRAME_TILES);
      shown = frame;
    }
    if (t >= RISE + length + LEAVE - 3)
      CardAnim_HideRange(ID_FIGURE, 4);
    else
      Figure(x, y, size, w.mirrored);

    if (sinceHit >= 0)
      sinceHit++;
    else if (frame == F_HIT)
      sinceHit = 0;
    Cut(&w, sinceHit, slid);

    if (t == RISE + blow)
      PlayMusic(SFX_TRIBUTE);
    if (sinceHit == 3) {
      CardAnim_RevealBoard();
      PlayMusic(SFX_ATTACK_SUCCESSFUL);
    }
    if (sinceHit >= 3 && sinceHit < 11)
      CardAnim_TintBoard(CARD_ANIM_RGB(20, 8, 26),
                         CardAnim_Lerp(13, 0, sinceHit - 3, 8));
    else if (sinceHit >= 11 && sinceHit <= 23)
      CardAnim_TintBoard(CARD_ANIM_RGB(1, 3, 8),
                         CardAnim_Lerp(0, 9, sinceHit - 11, 12));
  }
  CardAnim_HideRange(0, SPRITES_USED);
  CardAnim_Shake(0);
}
