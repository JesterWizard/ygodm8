/* The start menu's cursor. The pictures are the old mods'. */
#include "global.h"
#include "mods.h"
#include "debug_tools.h"
#include "gfx_reg_buffers.h"

#if MOD_DEBUG_MENU

#define TILE_BYTES 32
#define ROW_BYTES  (32 * TILE_BYTES)

struct CursorArt {
  const u8 *tiles; /* the four tiles in reading order */
  const u16 *palette;
};

static const u8 sEyeTiles[] = INCBIN_U8("graphics/mods/cursors/cursor_eye.4bpp");
static const u8 sKuribohTiles[] = INCBIN_U8("graphics/mods/cursors/cursor_kuriboh.4bpp");
static const u8 sPuzzleTiles[] = INCBIN_U8("graphics/mods/cursors/cursor_puzzle.4bpp");
static const u16 sEyePalette[] = INCBIN_U16("graphics/mods/cursors/cursor_eye.gbapal");
static const u16 sKuribohPalette[] = INCBIN_U16("graphics/mods/cursors/cursor_kuriboh.gbapal");
static const u16 sPuzzlePalette[] = INCBIN_U16("graphics/mods/cursors/cursor_puzzle.gbapal");

static const struct CursorArt sCursors[MENU_CURSOR_COUNT] = {
  [MENU_CURSOR_EYE] = {sEyeTiles, sEyePalette},
  [MENU_CURSOR_KURIBOH] = {sKuribohTiles, sKuribohPalette},
  [MENU_CURSOR_PUZZLE] = {sPuzzleTiles, sPuzzlePalette},
};

extern u8 gStartMenuCursorTiles[];
extern u16 gStartMenuCursorPalette[];
extern u8 gSharedMem[];

void LZ77UnCompWram(const void *src, void *dest);

void CopyMenuCursorTiles(u32 cursor, u8 *dest) {
  const u8 *tiles = sCursors[cursor].tiles;

  if (tiles == NULL) {
    /* The retail ones are already in rows. */
    LZ77UnCompWram(gStartMenuCursorTiles, gSharedMem);
    CpuCopy16(gSharedMem, dest, 2 * TILE_BYTES);
    CpuCopy16(gSharedMem + ROW_BYTES, dest + ROW_BYTES, 2 * TILE_BYTES);
    return;
  }
  CpuCopy16(tiles, dest, 2 * TILE_BYTES);
  CpuCopy16(tiles + 2 * TILE_BYTES, dest + ROW_BYTES, 2 * TILE_BYTES);
}

void CopyMenuCursorPalette(u32 cursor, u16 *dest) {
  const u16 *palette = sCursors[cursor].palette;

  CpuCopy16(palette != NULL ? palette : gStartMenuCursorPalette, dest, 32);
}

void ApplyMenuCursor(void) {
  if (gMenuCursor == MENU_CURSOR_ORIGINAL)
    return;
  CopyMenuCursorTiles(gMenuCursor, gBgVram.cbb4);
  CopyMenuCursorPalette(gMenuCursor, gPaletteBuffer + 256);
}

#endif
