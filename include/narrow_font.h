#ifndef GUARD_NARROW_FONT_H
#define GUARD_NARROW_FONT_H

#include "gba/types.h"

/* 5 rows of 2 tiles by 14 columns: the same 140 tiles the retail text uses. */
#define NARROW_DESC_COLS 14
#define NARROW_DESC_ROWS 5
#define NARROW_DESC_TILES (NARROW_DESC_COLS * NARROW_DESC_ROWS * 2)
#define NARROW_ROW_PX 112

u8 NarrowDescriptionPrepare(const u8 *text);
void NarrowDescriptionRender(u16 *tiles, u8 page, u8 pageCount);
void NarrowFontApplyDescriptionTilemap(void);

#endif
