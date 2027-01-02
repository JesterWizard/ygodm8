#include "global.h"
#include "mod_settings.h"
#include "ui_mods.h"

static void LoadCopyrightScreensGfx (void);
static void EmptyFunc_8026BA4 (void);
static void LoadFirstKonamiScreenGfx (void);
static void LoadSecondKonamiScreenGfx (void);
static void EmptyFunc_8026C28 (void);
static void LoadLicensedByNintendoGfx (void);
static void LoadLicensedByNintendoPalette (void);
static void LoadFirstKonamiScreenPalette (void);
static void LoadSecondKonamiScreenPalette (void);
static void VBlankCbCopyrightScreensBlank (void);
static void VBlankCbLicensedByNintendoScreen (void);
static void VBlankCbFirstKonamiScreen (void);
static void VBlankCbSecondKonamiScreen (void);

extern u8 gCopyrightBlendTimer;
extern u8 gCopyrightBlendValue;

extern u32 gKonamiLogoBlockA[];
extern u32 gKonamiLogoBlockB[];
extern u32 gLicensedLogoTiles[];

extern u32 gBgTilesLargeA[];
extern u32 gBgTilesLargeB[]; //continuation of gBgTilesLargeA. for some reason it's split
extern u32 gCbb1BlockB[]; //same ^
extern u32 gCbb1BlockA[]; //same ^

extern u16 gSbb1FRowsE[][32];
extern u16 gSbb1FRowsD[][32];
extern u16 gSbb1FRowsC[][32];
extern u16 gSbb1FRowsB[][32];
extern u16 gSbb1FRowsH[][32];
extern u16 gSbb1FRowsF[][32];
extern u16 gSbb1ERowsB[][32];
extern u16 gLicensedLogoRows[][32];
extern u16 gSbb1ERowsA[][32];

extern u16 gLicensedLogoPalette[];
extern u16 gPaletteBlockC[];
extern u16 gPaletteBlockB[];
extern u16 gPaletteBlockA[];


void CopyrightScreensMain (void) {
  u8 i;
#if MOD_SKIP_TO_DUEL
  if (TrySkipToDuel())
    return;
#endif
#if MOD_BOOT_SCREENS
  if (MOD_ON(BOOT_SCREENS)) {
    ShowBootScreens();
    return;
  }
#endif
  LoadCopyrightScreensGfx();
  SetVBlankCallback(VBlankCbLicensedByNintendoScreen);
  WaitForVBlank();
  for (i = 0; i < 120; i++)
    WaitForVBlank();
  LoadFirstKonamiScreenPalette();
  SetVBlankCallback(VBlankCbFirstKonamiScreen);
  REG_BLDCNT = 0x3FFF;
  gCopyrightBlendValue = 16; //blend value
  gCopyrightBlendTimer = 0; //blend timer
  WaitForVBlank();
  while (gCopyrightBlendValue) {
    if (++gCopyrightBlendTimer > 3) {
      if (gCopyrightBlendValue != 0)
        gCopyrightBlendValue--;
      gCopyrightBlendTimer = 0;
    }
    REG_BLDY = gCopyrightBlendValue;
    WaitForVBlank();
  }
  for (i = 0; i < 120; i++)
    WaitForVBlank();
  gCopyrightBlendValue = 0;
  gCopyrightBlendTimer = 0;
  while (gCopyrightBlendValue < 16) {
    if (++gCopyrightBlendTimer > 3) {
      if (gCopyrightBlendValue < 16)
        gCopyrightBlendValue++;
      gCopyrightBlendTimer = 0;
    }
    REG_BLDY = gCopyrightBlendValue;
    WaitForVBlank();
  }
  LoadSecondKonamiScreenPalette();
  SetVBlankCallback(VBlankCbSecondKonamiScreen);
  REG_BLDCNT = 0x3FFF;
  gCopyrightBlendValue = 16;
  gCopyrightBlendTimer = 0;
  WaitForVBlank();
  while (gCopyrightBlendValue) {
    if (++gCopyrightBlendTimer > 3) {
      if (gCopyrightBlendValue != 0)
        gCopyrightBlendValue--;
      gCopyrightBlendTimer = 0;
    }
    REG_BLDY = gCopyrightBlendValue;
    WaitForVBlank();
  }
  for (i = 0; i < 120; i++)
    WaitForVBlank();
  gCopyrightBlendValue = 0;
  gCopyrightBlendTimer = 0;
  while (gCopyrightBlendValue < 16) {
    if (++gCopyrightBlendTimer > 3) {
      if (gCopyrightBlendValue < 16)
        gCopyrightBlendValue++;
      gCopyrightBlendTimer = 0;
    }
    REG_BLDY = gCopyrightBlendValue;
    WaitForVBlank();
  }
  REG_BLDCNT = 0x3FFF;
  gCopyrightBlendValue = 16;
  gCopyrightBlendTimer = 0;
  REG_BLDY = gCopyrightBlendValue;
}

static void LoadCopyrightScreensGfx (void) {
  EmptyFunc_8026BA4();
  SetVBlankCallback(VBlankCbCopyrightScreensBlank);
  WaitForVBlank();
  LoadLicensedByNintendoGfx();
  LoadFirstKonamiScreenGfx();
  LoadSecondKonamiScreenGfx();
  EmptyFunc_8026C28();
  LoadVRAM();
  LoadLicensedByNintendoPalette();
}

static void LoadCountryFlagTilemap (u8 arg0) { //country flag tilemaps
  u32 i;
  arg0--;
  switch (arg0) {
    case 1:
      for (i = 0; i < 20; i++)
        CpuCopy16(gSbb1FRowsE[i], gBgVram.sbb1F[i], 64);
      break;
    case 2:
      for (i = 0; i < 20; i++)
        CpuCopy16(gSbb1FRowsD[i], gBgVram.sbb1F[i], 64);
      break;
    case 3:
      for (i = 0; i < 20; i++)
        CpuCopy16(gSbb1FRowsC[i], gBgVram.sbb1F[i], 64);
      break;
    case 4:
      for (i = 0; i < 20; i++)
        CpuCopy16(gSbb1FRowsB[i], gBgVram.sbb1F[i], 64);
      break;
    default:
      for (i = 0; i < 20; i++)
        CpuCopy16(gSbb1FRowsH[i], gBgVram.sbb1F[i], 64);
      break;
  }
}

static void EmptyFunc_8026BA4 (void) {
}

static void LoadFirstKonamiScreenGfx (void) {
  u32 i;
  //copying past src buffer?
  CpuCopy16(gKonamiLogoBlockA, gBgVram.cbb0, 0x2000); //first Konami screen tiles
  for (i = 0; i < 20; i++)
    CpuCopy16(gSbb1FRowsF[i], gBgVram.sbb1F[i], 64); //tilemap
}

static void LoadSecondKonamiScreenGfx (void) {
  u32 i;
  CpuCopy16(gKonamiLogoBlockB, gBgVram.cbb1, 0xFC0); //second Konami screen tils
  for (i = 0; i < 20; i++)
    CpuCopy16(gSbb1ERowsB[i], gBgVram.sbb1E[i], 64); //tilemap
}

static void EmptyFunc_8026C28 (void) {
}

static void LoadLicensedByNintendoGfx (void) {
  u32 i;
  CpuCopy16(gLicensedLogoTiles, gBgVram.sbb18, 0x3C0); //Licensed by Nintendo tiles
  for (i = 0; i < 20; i++)
    CpuCopy16(gLicensedLogoRows[i], gBgVram.sbb1C[i], 64); //Licensed by Nintendo tilemap
}

static void LoadLanguageSelectionGfx (void) { //language selection gfx
  u32 i;
  CpuCopy16(gBgTilesLargeA, gBgVram.cbb0, 0x2000);
  CpuCopy16(gBgTilesLargeB, &gBgVram.cbb0[0x2000], 0x2000);
  CpuCopy16(gCbb1BlockB, gBgVram.cbb1, 0x2000);
  CpuCopy16(gCbb1BlockA, &gBgVram.cbb1[0x2000], 160);
  for (i = 0; i < 20; i++)
    CpuCopy16(gSbb1ERowsA[i], gBgVram.sbb1E[i], 64);
  LoadCountryFlagTilemap(1);
}

static void LoadLicensedByNintendoPalette (void) {
  CpuCopy16(gLicensedLogoPalette, gPaletteBuffer, 32); //gPaletteBuffer + (LICENSED_BY_NINTENDO_PAL_INDEX/BANK = 0) * (COLORS_PER_PALETTE = 16)
}

static void LoadFirstKonamiScreenPalette (void) {
  CpuCopy16(gPaletteBlockC, gPaletteBuffer, 512);
}

static void LoadSecondKonamiScreenPalette (void) {
  CpuCopy16(gPaletteBlockB, gPaletteBuffer, 64);
}

static void EmptyFunc_8026D38 (void) {
}

static void LoadLanguageSelectionPalette (void) {
  CpuCopy16(gPaletteBlockA, gPaletteBuffer, 512);
}

static void VBlankCbCopyrightScreensBlank (void) {
  REG_DISPCNT = DISPCNT_FORCED_BLANK;
  REG_BLDCNT = 0;
  REG_BLDALPHA = 0;
  REG_BLDY = 0;
}

static void VBlankCbLicensedByNintendoScreen (void) {
  LoadPalettes();
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LoadBgOffsets();
  REG_BG3CNT &= 0xE0F3;
  REG_BG3CNT |= 0x1C00;
  REG_BG3CNT |= 0xC;
  REG_DISPCNT = DISPCNT_BG3_ON;
}

static void VBlankCbLanguageSelectionScreen (void) {
  LoadPalettes();
  gBG2VOFS = 0;
  gBG2HOFS = 0;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LoadBgOffsets();
  REG_BG2CNT &= 0xE0F3;
  REG_BG2CNT |= 0x1F00;
  REG_BG2CNT = REG_BG2CNT;
  REG_BG3CNT &= 0xE0F3;
  REG_BG3CNT |= 0x1E00;
  REG_BG3CNT = REG_BG3CNT;
  REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_BG3_ON;
}

static void VBlankCbFirstKonamiScreen (void) {
  LoadPalettes();
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LoadBgOffsets();
  REG_BG3CNT &= 0xE0F3;
  REG_BG3CNT |= 0x1F00;
  REG_BG3CNT = REG_BG3CNT;
  REG_DISPCNT = DISPCNT_BG3_ON;
}

static void VBlankCbSecondKonamiScreen (void) {
  LoadPalettes();
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LoadBgOffsets();
  REG_BG3CNT &= 0xE0F3;
  REG_BG3CNT |= 0x1E00;
  REG_BG3CNT |= 4;
  REG_DISPCNT = DISPCNT_BG3_ON;
}

static void VBlankCbBg3Screenbase29 (void) {
  LoadPalettes();
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LoadBgOffsets();
  REG_BG3CNT &= 0xE0F3;
  REG_BG3CNT |= 0x1D00;
  REG_BG3CNT |= 8;
  REG_DISPCNT = DISPCNT_BG3_ON;
}
