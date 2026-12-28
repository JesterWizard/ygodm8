#include "global.h"
#include "mods.h"
#include "duel.h"
#include "gfx_reg_buffers.h"
#include "text.h"
#include "ui_mods.h"

#if MOD_PASSWORD_FEEDBACK

#define TEXT_TILE   0x180
#define FRAME_Y     7
#define FRAME_PAL   0xE000
#define TEXT_PAL    0xF000
#define SHOW_FRAMES 60

void WaitForVBlank(void);
void LoadBgOffsets(void);
void LoadPalettes(void);
void LoadCharblock2(void);
void LoadCharblock3(void);
void LZ77UnCompWram(const void *src, void *dest);

/* The link duel menu's frame. */
extern const u8 gCbb0TilesE[];
extern const u16 gBgFillTileE[];
extern const u16 gPaletteRowFixed80[];

static const u8 sText_Accepted[] = "Password accepted.";
static const u8 sText_Rejected[] = "Password not found.";

static void ClearPopupTilemaps(void) {
  u32 y;

  for (y = 0; y < 32; y++) {
    CpuFill16(0, gBgVram.sbb1D[y], 64);
    CpuFill16(0, gBgVram.sbb1E[y], 64);
  }
}

static void DrawPopup(const u8 *text) {
  u32 x, y, length, left;
  u16 blank = (gBgFillTileE[30 + 2] & 0x0FFF) | FRAME_PAL;

  CpuFill16(0, gBgVram.cbb2, 0x4000);
  ClearPopupTilemaps();
  LZ77UnCompWram(gCbb0TilesE, gBgVram.cbb2);
  CpuCopy16(gPaletteRowFixed80, gPaletteBuffer + 0xE0, 32);
  gPaletteBuffer[0xF0] = 0;
  gPaletteBuffer[0xF1] = 0x7FFF;
  gPaletteBuffer[0xF2] = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb2 + TEXT_TILE * 32, text, 0x101);

  for (y = 0; y < 6; y++)
    for (x = 0; x < 30; x++)
      gBgVram.sbb1D[FRAME_Y + y][x] = (gBgFillTileE[y * 30 + x] & 0x0FFF) | FRAME_PAL;
  for (y = 1; y < 5; y++)
    for (x = 2; x < 28; x++)
      gBgVram.sbb1D[FRAME_Y + y][x] = blank;

  for (length = 0; text[length] != 0; length++)
    ;
  left = (30 - length) / 2;
  for (x = 0; x < length; x++) {
    u16 tile = TEXT_TILE + x / 2 * 4 + (x & 1);

    gBgVram.sbb1E[FRAME_Y + 2][left + x] = TEXT_PAL | tile;
    gBgVram.sbb1E[FRAME_Y + 3][left + x] = TEXT_PAL | (tile + 2);
  }

  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(30);
  REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(29);
  gBG0HOFS = 0;
  gBG0VOFS = 0;
  gBG1HOFS = 0;
  gBG1VOFS = 0;
  REG_DISPCNT |= DISPCNT_BG0_ON | DISPCNT_BG1_ON;
  LoadBgOffsets();
  LoadPalettes();
  LoadCharblock2();
  LoadCharblock3();
}

void ShowPasswordResult(bool8 accepted) {
  u32 i;

  DrawPopup(accepted ? sText_Accepted : sText_Rejected);
  for (i = 0; i < SHOW_FRAMES; i++)
    WaitForVBlank();
  ClearPopupTilemaps();
  LoadCharblock3();
  REG_DISPCNT &= ~(DISPCNT_BG0_ON | DISPCNT_BG1_ON);
}

#endif
