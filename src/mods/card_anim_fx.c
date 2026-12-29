#include "global.h"
#include "gba/syscall.h"
#include "card_anim_fx.h"

#define FIGURE_TILE CARD_ANIM_TILE(0, 0)
#define FIGURE_TILES 12

void CardAnim_FxPrepare(const struct CardAnimContext *ctx,
                        const struct FxScene *scene) {
  CardAnim_SetPalette(CARD_ANIM_PAL_A, scene->palette);
  LZ77UnCompWram(scene->frames[0], ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, FIGURE_TILES, FIGURE_TILES);
}

void CardAnim_FxFrame(const struct CardAnimContext *ctx,
                      const struct FxScene *scene, u8 *shown, u8 frame) {
  if (frame == *shown)
    return;
  /* a copy still waiting (a skipped frame) mustn't read half of this one */
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, 0, 0);
  LZ77UnCompWram(scene->frames[frame], ctx->large);
  CardAnim_QueueTiles(ctx->large, FIGURE_TILE, FIGURE_TILES, FIGURE_TILES);
  *shown = frame;
}

void CardAnim_FxFigure(s16 x, s16 y, s16 scaleX, s16 scaleY, u8 flags) {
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

  if (scaleX == 0 || scaleY == 0) {
    CardAnim_HideRange(CARD_ANIM_FX_FIGURE, 4);
    return;
  }
  for (i = 0; i < 4; i++)
    CardAnim_AffineSprite(CARD_ANIM_FX_FIGURE + i,
                          x + sParts[i][0] * scaleX / 256,
                          y + sParts[i][1] * scaleY / 256, sParts[i][2],
                          sParts[i][3], sTiles[i], CARD_ANIM_PAL_A, flags, 0,
                          scaleX, scaleY, 0);
}
