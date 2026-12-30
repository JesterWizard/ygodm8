/*
 * Three pictures of our own in place of the retail boot splashes, faded as
 * those are. Any button skips them. See documentation/opening-screens.md.
 */
#include "global.h"
#include "mod_settings.h"
#include "ui_mods.h"

#if MOD_BOOT_SCREENS

#define HOLD_FRAMES  120
#define FADE_FRAMES  3 /* frames between brightness steps */
#define BG2_SETTINGS 0x1F82 /* 256 colours, tiles in block 0, map in block 31 */

extern u8 gCopyrightBlendTimer;
extern u8 gCopyrightBlendValue;

static const u32 sTiles1[] = INCBIN_U32("graphics/mods/boot_screens/screen_1.8bpp.lz");
static const u32 sTiles2[] = INCBIN_U32("graphics/mods/boot_screens/screen_2.8bpp.lz");
static const u32 sTiles3[] = INCBIN_U32("graphics/mods/boot_screens/screen_3.8bpp.lz");
static const u16 sPalette1[] = INCBIN_U16("graphics/mods/boot_screens/screen_1.gbapal");
static const u16 sPalette2[] = INCBIN_U16("graphics/mods/boot_screens/screen_2.gbapal");
static const u16 sPalette3[] = INCBIN_U16("graphics/mods/boot_screens/screen_3.gbapal");

static void VBlankBlank(void) {
  REG_DISPCNT = DISPCNT_FORCED_BLANK;
  REG_BLDCNT = 0;
  REG_BLDALPHA = 0;
  REG_BLDY = 0;
}

static void VBlankShow(void) {
  LoadPalettes();
  gBG2VOFS = 0;
  gBG2HOFS = 0;
  LoadBgOffsets();
  REG_BG2CNT = BG2_SETTINGS;
  REG_DISPCNT = DISPCNT_BG2_ON;
}

static bool8 WaitOrSkip(void) {
  WaitForVBlank();
  return (~REG_KEYINPUT & 0x3FF) != 0;
}

/* Steps the darkening from where it is to "target", 0 to 16. */
static bool8 Fade(u8 target) {
  gCopyrightBlendTimer = 0;
  while (gCopyrightBlendValue != target) {
    if (++gCopyrightBlendTimer > FADE_FRAMES) {
      gCopyrightBlendValue += target > gCopyrightBlendValue ? 1 : -1;
      gCopyrightBlendTimer = 0;
    }
    REG_BLDY = gCopyrightBlendValue;
    if (WaitOrSkip())
      return TRUE;
  }
  return FALSE;
}

static bool8 ShowScreen(const u32 *tiles, const u16 *palette, u32 paletteSize, bool8 fadeIn) {
  u32 x, y;
  u32 i;

  LZ77UnCompWram(tiles, gBgVram.cbb0);
  CpuFill16(0, gPaletteBuffer, 0x200);
  CpuCopy16(palette, gPaletteBuffer, paletteSize);
  for (y = 0; y < 20; y++)
    for (x = 0; x < 30; x++)
      gBgVram.sbb1F[y][x] = y * 30 + x;
  LoadVRAM();
  LoadPalettes();
  SetVBlankCallback(VBlankShow);
  REG_BLDCNT = 0x3FFF; /* darken every layer */
  gCopyrightBlendValue = fadeIn ? 16 : 0;
  REG_BLDY = gCopyrightBlendValue;
  WaitForVBlank();

  if (Fade(0))
    return TRUE;
  for (i = 0; i < HOLD_FRAMES; i++)
    if (WaitOrSkip())
      return TRUE;
  return Fade(16);
}

void ShowBootScreens(void) {
  SetVBlankCallback(VBlankBlank);
  WaitForVBlank();

  if (!ShowScreen(sTiles1, sPalette1, sizeof(sPalette1), FALSE) &&
      !ShowScreen(sTiles2, sPalette2, sizeof(sPalette2), TRUE))
    ShowScreen(sTiles3, sPalette3, sizeof(sPalette3), TRUE);

  REG_BLDCNT = 0x3FFF;
  gCopyrightBlendValue = 16;
  gCopyrightBlendTimer = 0;
  REG_BLDY = 16;
  REG_DISPCNT = 0;
}

#endif
