/* The list screen of the ante viewer and the debug menu. */
#include "global.h"
#include "mods.h"
#include "list_screen.h"
#include "text.h"

#if MOD_ANTE_VIEWER || MOD_DEBUG_MENU

#define CHARS        16
#define TEXT_BLOCKS  (CHARS / 2)
#define TEXT_TILE    0x81
#define TEXT_PAL     15
#define GOLD_PAL     14
#define CURSOR_PAL   11 /* above the mini card colours, below a portrait's */
#define BG_ROWS      20

extern u8 gStartMenuBgTiles[];
extern u16 gStartMenuBgPalette[];
extern u16 gRomPalette_005[];
extern u16 gRomTileRows_003[][30];
extern u16 gRomTileRows_004[][30];
extern u16 gRomTileRows_005[][30];
extern u16 gRomTileRows_006[][30];
extern struct OamData gOamBuffer[];
extern u16 gPressedButtons;
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;

void StartMenuWindowsVBlank(void);
void CopyCharTilesToVRAMBuffer(void *, u16, u16);
void ClearGraphicsBuffers(void);
void LoadBgVRAM(void);
void LoadVRAM(void);
void LoadCharblock2(void);
void LoadCharblock3(void);
void LoadCharblock4(void);
void LoadObjVRAM(void);
void LoadPalettes(void);
void LoadBgOffsets(void);
void LoadOam(void);
void DisableDisplay(void);
void SetVBlankCallback(void (*)(void));
void WaitForVBlank(void);
void LZ77UnCompWram(const void *src, void *dest);

/* From the old mods' cursor_eye.png. */
static const u8 sCursorTiles[] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11,
  0x00, 0x00, 0x11, 0x22, 0x10, 0x11, 0x26, 0x77, 0x51, 0x27, 0x32, 0x62,
  0x21, 0x33, 0x56, 0x35, 0x14, 0x56, 0x11, 0x72, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x11, 0x00, 0x00, 0x00, 0x22, 0x11, 0x00, 0x00,
  0x33, 0x62, 0x11, 0x01, 0x26, 0x23, 0x72, 0x15, 0x53, 0x65, 0x33, 0x12,
  0x23, 0x11, 0x65, 0x41, 0x21, 0x33, 0x56, 0x35, 0x51, 0x27, 0x32, 0x62,
  0x14, 0x11, 0x25, 0x77, 0x40, 0x44, 0x11, 0x26, 0x00, 0x00, 0x44, 0x11,
  0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x53, 0x65, 0x33, 0x12, 0x26, 0x23, 0x72, 0x15, 0x33, 0x52, 0x11, 0x41,
  0x62, 0x11, 0x44, 0x04, 0x11, 0x44, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
static const u16 sCursorPalette[] = {
  0x0000, 0x110C, 0x133E, 0x27BF, 0x08A7, 0x0DB1, 0x1278, 0x67BE,
};

static void FrameVBlank(void) {
  StartMenuWindowsVBlank();
  gBG2HOFS = 0xFFB0 + 28;
  gBG2VOFS = 0xFFD4;
  LoadBgOffsets();
  REG_WIN0H = 0x20D8;
  /* Room for all five rows. */
  REG_WIN0V = 0x2480;
}

static void LoadScreen(void) {
  u32 i;

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();
  LZ77UnCompWram(gStartMenuBgTiles, gBgVram.cbb0);
  for (i = 0; i < BG_ROWS; i++)
    CpuCopy16(gRomTileRows_003[i], gBgVram.sbb1E[i], 60);
  CpuCopy16(gRomPalette_005, gPaletteBuffer + TEXT_PAL * 16, 32);
  CpuCopy16(gRomPalette_005, gPaletteBuffer + GOLD_PAL * 16, 32);
  gPaletteBuffer[GOLD_PAL * 16 + 1] = 0x031F;

  /* The cursor is 16x16 in 2D-mapped OBJ memory. */
  CpuFill16(0, gBgVram.cbb4, 34 * 32);
  CpuCopy16(sCursorTiles, gBgVram.cbb4, 64);
  CpuCopy16(sCursorTiles + 64, gBgVram.cbb4 + 32 * 32, 64);
  for (i = 0; i < BG_ROWS; i++) {
    CpuCopy16(gRomTileRows_004[i], gBgVram.sbb1F[i], 60);
    CpuCopy16(gRomTileRows_005[i], gBgVram.sbb1D[i], 60);
    CpuCopy16(gRomTileRows_006[i], gBgVram.sbb1C[i], 60);
  }
  CpuCopy16(gStartMenuBgPalette, gPaletteBuffer, 32);
  CpuCopy16(sCursorPalette, gPaletteBuffer + 256, sizeof(sCursorPalette));
}

void LoadListCursorPalette(void) {
  CpuCopy16(sCursorPalette, gPaletteBuffer + 256 + CURSOR_PAL * 16, sizeof(sCursorPalette));
}

static u16 ReadGlyph(const u8 **text) {
  const u8 *c = *text;

  if (*c == 0 || *c == '$')
    return gCharWidthTable[0][1] << 8 | gCharWidthTable[0][0];
  if (*c <= 127) {
    *text = c + 1;
    return gCharWidthTable[*c - ' '][1] << 8 | gCharWidthTable[*c - ' '][0];
  }
  *text = c + 2;
  return c[1] << 8 | c[0];
}

void LoadListCursorPalette(void);

void OpenListScreen(void) {
  LoadScreen();
  SetVBlankCallback(FrameVBlank);
  LoadBgVRAM();
  LoadCharblock2();
  LoadCharblock3();
  LoadPalettes();
  CpuCopy32(gBgVram.sbb1D, (void *)0x0600E800, BG_ROWS * 64);
  LoadCharblock4();
  LoadListCursorPalette();
  LoadPalettes();
  WaitForVBlank();
  gPressedButtons = ~REG_KEYINPUT;
  gNewButtons = 0;
  gRepeatedOrNewButtons = 0;
}

void DrawListRows(const u8 *const names[LIST_ROWS], u32 goldRows) {
  u32 row, i;

  for (row = 0; row < LIST_ROWS; row++) {
    u8 *dest = (u8 *)gBgVram.sbb18 + (TEXT_TILE + row * TEXT_BLOCKS * 4) * 32;
    const u8 *name = names[row] != NULL ? names[row] : (const u8 *)"";
    u32 palette = goldRows & (1 << row) ? GOLD_PAL : TEXT_PAL;

    for (i = 0; i < CHARS; i++)
      CopyCharTilesToVRAMBuffer(dest + (i / 2 * 4 + (i & 1)) * 32, ReadGlyph(&name), 0x901);
    for (i = 0; i < TEXT_BLOCKS; i++) {
      u32 tile = TEXT_TILE + row * TEXT_BLOCKS * 4 + i * 4;
      u16 entry = (palette << 12) | tile;

      gBgVram.sbb1F[row * 2][i * 2] = entry;
      gBgVram.sbb1F[row * 2][i * 2 + 1] = entry + 1;
      gBgVram.sbb1F[row * 2 + 1][i * 2] = entry + 2;
      gBgVram.sbb1F[row * 2 + 1][i * 2 + 1] = entry + 3;
    }
  }
  LoadCharblock3();
  CpuCopy32(gBgVram.sbb1F, (void *)BG_SCREEN_ADDR(31), BG_ROWS * 64);
}

void PlaceListCursor(u32 row) {
  u32 *oam = (u32 *)gOamBuffer;

  oam[0] = ((row << 4) + 40) | ((u32)(0x4040 - 28) << 16);
  oam[1] = 0x800 | (CURSOR_PAL << 12);
}

void CloseListScreen(u16 button) {
  while (gPressedButtons & button)
    WaitForVBlank();
  HideOamSprite(gOamBuffer + 1);
  LoadOam();
  DisableDisplay();
}

#endif
