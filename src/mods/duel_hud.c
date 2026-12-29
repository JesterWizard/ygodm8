#include "global.h"
#include "mods.h"
#include "duel.h"
#include "digit.h"
#include "text.h"
#include "duel_mods.h"
#include "debug_tools.h"

#if MOD_BOARD_HUD

/* Both players' life points and the turn number, on the bottom row of the duel
 * field's map (BG2, screen block 27), in the small font. */
#define MAP_OFFSET   0xD800
#define MAP_ROW      19
#define FIRST_TILE   0x380
#define TILE_ATTR    0x3000 /* BG palette 3, as the info bar uses */

extern u16 gDuelPaletteRow30[];

/* Draws text at column x, using char tiles from `tile` on. */
static void DrawText(const u8 *text, u32 length, u32 x, u16 tile) {
  u16 *map = (u16 *)(gBgVram.cbb0 + MAP_OFFSET) + MAP_ROW * 32 + x;
  u32 i;

  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + tile * 32, (u8 *)text, 0x001);
  for (i = 0; i < length; i++)
    map[i] = (map[i] & 0x0C00) | TILE_ATTR | (tile + i);
  CpuCopy16(gBgVram.cbb0 + tile * 32, (u8 *)BG_VRAM + tile * 32, length * 32);
}

/* Draws the last `digits` digits of value. */
static void DrawNumber(u16 value, u8 digits, u8 x, u16 tile) {
  u8 text[MAX_U16_DIGITS + 1];
  u32 i;

  ConvertU16ToDigitBuffer(value, DIGIT_FLAG_DISPLAY_LEADING_ZEROES);
  for (i = 0; i < digits; i++) {
    u8 digit = gDigitBufferU16[MAX_U16_DIGITS - digits + i];

    text[i] = '0' + (digit == DIGIT_TERMINATOR ? 0 : digit);
  }
  text[digits] = 0;
  DrawText(text, digits, x, tile);
}

static void LoadPalette(void) {
  CpuCopy16(gDuelPaletteRow30, gPaletteBuffer + 0x30, 32);
  CpuCopy16(gDuelPaletteRow30, (u16 *)PLTT + 0x30, 32);
}

static void LoadMapRow(void) {
  u32 row = MAP_OFFSET + MAP_ROW * 64;

  CpuCopy16(gBgVram.cbb0 + row, (u8 *)BG_VRAM + row, 64);
}

#if MOD_DEBUG_MENU
/* Where the turn number is otherwise. */
void DrawPuzzleClock(void) {
  const u8 *clock = PuzzleClock();
  u32 length = strlen((const char *)clock);

  LoadPalette();
  DrawText(clock, length, 15 - length / 2, FIRST_TILE + 10);
  LoadMapRow();
}
#endif

/* Runs right after the duel's buffers are loaded, still in VBlank. */
void DrawDuelBoardHud(void) {
  LoadPalette();
  DrawNumber(gDuelLifePoints[DUEL_PLAYER], 5, 1, FIRST_TILE);
  DrawNumber(gDuelLifePoints[DUEL_OPPONENT], 5, 24, FIRST_TILE + 5);
#if MOD_DEBUG_MENU
  if (!IsTimedDuel())
#endif
  DrawNumber(gDuelTurnNumber, 3, 14, FIRST_TILE + 10);
  LoadMapRow();
}

#endif
