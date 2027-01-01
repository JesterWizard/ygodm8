#ifndef GUARD_CARD_ANIM_FX_H
#define GUARD_CARD_ANIM_FX_H

#include "card_anim.h"

/* What the painted card effects share: a 96 x 96 figure drawn frame by frame
   (tools/mods/fxkit.py), shown large over the dimmed board. */

struct FxScene {
  const u16 *palette;
  const u8 *const *frames; /* LZ77 compressed 4bpp tiles in row order */
  u8 count;
};

/* The figure takes sprite ids CARD_ANIM_FX_FIGURE and the three after it,
   matrix 0, palette A and tile columns 0 to 11. Effects have columns 12 to
   15. */
#define CARD_ANIM_FX_FIGURE 30

void CardAnim_FxPrepare(const struct CardAnimContext *ctx,
                        const struct FxScene *scene);
/* Unpacks a frame if it isn't the one shown; shown starts at 0. */
void CardAnim_FxFrame(const struct CardAnimContext *ctx,
                      const struct FxScene *scene, u8 *shown, u8 frame);
/* 256 is the size it was painted; 0 hides it. */
void CardAnim_FxFigure(s16 x, s16 y, s16 scaleX, s16 scaleY, u8 flags);
/* Loads the 16 x 16 figures a number needs, one to a slot, from a strip of 0 to
   9 and a sign, and gives the tile of each place, the sign first. Returns how
   many there are, none for 0. Numbers have at most four figures; with a slot too few the
   last is shared. */
u8 CardAnim_FxNumber(const struct CardAnimGfx *strip, u16 n, const u16 *slots,
                     u8 slotCount, u16 *tiles);

#endif
