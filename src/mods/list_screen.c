/* The list screen of the ante viewer and the debug menu. */
#include "global.h"
#include "mods.h"
#include "gfx_reg_buffers.h"
#include "list_screen.h"
#include "text.h"

#if MOD_ANTE_VIEWER || MOD_DEBUG_MENU || MOD_CASINO

#define TEXT_BLOCKS  (LIST_CHARS / 2)
#define ROW_TILES    (TEXT_BLOCKS * 4)
#define TEXT_TILE    1 /* up to 0x150; the background's map is at 0x180 */
#define TEXT_PAL     15
#define GOLD_PAL     14
#define CURSOR_PAL   11 /* above the mini card colours, below a portrait's */
#define BG_ROWS      20
#define OAM_ENTRIES  128

/* Where the first name is on the screen. */
#define TEXT_X       36
#define TEXT_Y       24

/* A selected name that is too long slides along: frames per character, and
 * for a rest at either end. */
#define SLIDE_STEP   8
#define SLIDE_REST   45

struct ListScreen {
  const u8 *names[LIST_ROWS];
  u8 goldRows;
  u8 chars;
  u8 row;
  u8 slide; /* characters the selected name has moved */
  u8 timer;
  /* what the next vertical blank has to do */
  u8 opening;
  u8 textChanged;
  u8 pictureChanged;
};

extern struct ListScreen gListScreen;
extern u8 gStartMenuBgTiles[];
extern u16 gStartMenuBgPalette[];
extern u16 gRomPalette_005[];
extern u16 gRomTileRows_003[][30];
extern struct OamData gOamBuffer[];
extern u16 gPressedButtons;
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;

void StartMenuWindowsVBlank(void);
void CopyCharTilesToVRAMBuffer(void *, u16, u16);
void ClearGraphicsBuffers(void);
void LoadVRAM(void);
void LoadPalettes(void);
void LoadBgOffsets(void);
void LoadOam(void);
void DisableDisplay(void);
void SetVBlankCallback(void (*)(void));
void WaitForVBlank(void);
void LZ77UnCompWram(const void *src, void *dest);

/* From the old mods' cursor_eye.png. */
const u8 gListCursorTiles[] = {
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
const u16 gListCursorPalette[] = {
  0x0000, 0x110C, 0x133E, 0x27BF, 0x08A7, 0x0DB1, 0x1278, 0x67BE,
};

/* Everything on the screen changes here, as the vertical blank starts. By the
 * time WaitForVBlank returns, the sound has been mixed and the screen is being
 * drawn again. */
static void ShowFrame(void) {
  struct ListScreen *list = &gListScreen;

  LoadOam();
  if (list->textChanged) {
    CpuFastCopy(gBgVram.sbb18, (void *)BG_CHAR_ADDR(3),
                (TEXT_TILE + LIST_ROWS * ROW_TILES + 7) / 8 * 8 * 32);
    CpuFastCopy(gBgVram.sbb1F, (void *)BG_SCREEN_ADDR(31), BG_ROWS * 64);
    list->textChanged = FALSE;
  }
  if (list->pictureChanged) {
    CpuFastCopy(gBgVram.cbb4 + LIST_PICTURE_OFFSET,
                (void *)(BG_CHAR_ADDR(4) + LIST_PICTURE_OFFSET), LIST_PICTURE_BYTES);
    LoadPalettes();
    list->pictureChanged = FALSE;
  }
  if (list->opening) {
    StartMenuWindowsVBlank();
    gBG2HOFS = -TEXT_X;
    gBG2VOFS = -TEXT_Y;
    LoadBgOffsets();
    REG_WIN0H = 0x10E8;
    REG_WIN0V = (TEXT_Y - 4) << 8 | (TEXT_Y + LIST_ROWS * 16 + 4);
    list->opening = FALSE;
  }
}

/* Turns the display off between two frames rather than halfway down one. */
static void BlankScreen(void) {
  SetVBlankCallback(DisableDisplay);
  WaitForVBlank();
}

void LoadListCursorPalette(void) {
  CpuCopy16(gListCursorPalette, gPaletteBuffer + 256 + CURSOR_PAL * 16, sizeof(gListCursorPalette));
}

void OpenListScreen(void) {
  u32 i;

  BlankScreen();
  ClearGraphicsBuffers();
  for (i = 0; i < OAM_ENTRIES; i++)
    HideOamSprite(&gOamBuffer[i]);
  LZ77UnCompWram(gStartMenuBgTiles, gBgVram.cbb0);
  for (i = 0; i < BG_ROWS; i++)
    CpuCopy16(gRomTileRows_003[i], gBgVram.sbb1E[i], 60);
  CpuCopy16(gStartMenuBgPalette, gPaletteBuffer, 32);
  CpuCopy16(gRomPalette_005, gPaletteBuffer + TEXT_PAL * 16, 32);
  CpuCopy16(gRomPalette_005, gPaletteBuffer + GOLD_PAL * 16, 32);
  gPaletteBuffer[GOLD_PAL * 16 + 1] = 0x031F;
  LoadListCursorPalette();
  /* The cursor is 16x16 in 2D-mapped OBJ memory. */
  CpuCopy16(gListCursorTiles, gBgVram.cbb4, 64);
  CpuCopy16(gListCursorTiles + 64, gBgVram.cbb4 + 32 * 32, 64);
  LoadVRAM();

  /* The first ShowListFrame turns the display on, with the names drawn. */
  gListScreen.opening = TRUE;
  gListScreen.pictureChanged = TRUE;
  gPressedButtons = ~REG_KEYINPUT;
  gNewButtons = 0;
  gRepeatedOrNewButtons = 0;
}

static bool8 IsNameEnd(const u8 *c) {
  return *c == 0 || *c == '$';
}

static const u8 *NextGlyph(const u8 *c) {
  return c + (*c <= 127 ? 1 : 2);
}

static u32 NameLength(const u8 *name) {
  u32 length = 0;

  if (name != NULL)
    for (; !IsNameEnd(name); name = NextGlyph(name))
      length++;
  return length;
}

static u16 Glyph(const u8 *c) {
  if (*c <= 127)
    return gCharWidthTable[*c - ' '][1] << 8 | gCharWidthTable[*c - ' '][0];
  return c[1] << 8 | c[0];
}

static void DrawRow(u32 row, u32 skip) {
  struct ListScreen *list = &gListScreen;
  u32 tile = TEXT_TILE + row * ROW_TILES;
  u8 *dest = (u8 *)gBgVram.sbb18 + tile * 32;
  u32 palette = list->goldRows & (1 << row) ? GOLD_PAL : TEXT_PAL;
  const u8 *c = list->names[row];
  u32 i;

  CpuFill32(0, dest, ROW_TILES * 32);
  if (c != NULL) {
    for (; skip != 0 && !IsNameEnd(c); skip--)
      c = NextGlyph(c);
    for (i = 0; i < list->chars && !IsNameEnd(c); i++) {
      CopyCharTilesToVRAMBuffer(dest + (i / 2 * 4 + (i & 1)) * 32, Glyph(c), 0x901);
      c = NextGlyph(c);
    }
  }
  for (i = 0; i < TEXT_BLOCKS; i++) {
    u16 entry = palette << 12 | (tile + i * 4);

    gBgVram.sbb1F[row * 2][i * 2] = entry;
    gBgVram.sbb1F[row * 2][i * 2 + 1] = entry + 1;
    gBgVram.sbb1F[row * 2 + 1][i * 2] = entry + 2;
    gBgVram.sbb1F[row * 2 + 1][i * 2 + 1] = entry + 3;
  }
  list->textChanged = TRUE;
}

void DrawListRows(const u8 *const names[LIST_ROWS], u32 goldRows, u32 chars) {
  struct ListScreen *list = &gListScreen;
  u32 row;

  list->goldRows = goldRows;
  list->chars = chars;
  list->slide = 0;
  list->timer = 0;
  for (row = 0; row < LIST_ROWS; row++) {
    list->names[row] = names[row];
    DrawRow(row, 0);
  }
}

void ListPictureChanged(void) {
  gListScreen.pictureChanged = TRUE;
}

/* Slides the selected name if it doesn't fit. */
static void SlideName(u32 row) {
  struct ListScreen *list = &gListScreen;
  u32 length;
  u32 last;

  if (row != list->row) {
    if (list->slide != 0)
      DrawRow(list->row, 0);
    list->row = row;
    list->slide = 0;
    list->timer = 0;
  }
  length = NameLength(list->names[row]);
  if (length <= list->chars)
    return;
  last = length - list->chars;
  if (++list->timer < (list->slide == 0 || list->slide == last ? SLIDE_REST : SLIDE_STEP))
    return;
  list->timer = 0;
  list->slide = list->slide == last ? 0 : list->slide + 1;
  DrawRow(row, list->slide);
}

void ShowListFrame(u32 row) {
  u32 *oam = (u32 *)gOamBuffer;

  SlideName(row);
  oam[0] = (row * 16 + TEXT_Y - 1) | (u32)(0x4000 | (TEXT_X - 18)) << 16;
  oam[1] = 0x800 | (CURSOR_PAL << 12);
  SetVBlankCallback(ShowFrame);
  WaitForVBlank();
}

void WaitForListRelease(u16 button) {
  while (gPressedButtons & button)
    WaitForVBlank();
}

void CloseListScreen(u16 button) {
  WaitForListRelease(button);
  BlankScreen();
}

#endif
