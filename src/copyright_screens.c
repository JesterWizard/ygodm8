#include "global.h"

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

extern u32 gE01E50[];
extern u32 gE02E50[];
extern u32 gE01390[];

extern u32 gE04810[];
extern u32 gE06810[]; //continuation of gE04810. for some reason it's split
extern u32 gE08810[]; //same ^
extern u32 gE0A810[]; //same ^

extern u16 gE0B2B0[][32];
extern u16 gE0B7B0[][32];
extern u16 gE0BCB0[][32];
extern u16 gE0C1B0[][32];
extern u16 gE0ADB0[][32];
extern u16 gE02610[][32];
extern u16 gE03E10[][32];
extern u16 gE01750[][32];
extern u16 gE0A8B0[][32];

extern u16 gE01370[];
extern u16 gE01C50[];
extern u16 gE02E10[];
extern u16 gE04610[];


void CopyrightScreensMain (void) {
  u8 i;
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
        CpuCopy16(gE0B2B0[i], gBgVram.sbb1F[i], 64);
      break;
    case 2:
      for (i = 0; i < 20; i++)
        CpuCopy16(gE0B7B0[i], gBgVram.sbb1F[i], 64);
      break;
    case 3:
      for (i = 0; i < 20; i++)
        CpuCopy16(gE0BCB0[i], gBgVram.sbb1F[i], 64);
      break;
    case 4:
      for (i = 0; i < 20; i++)
        CpuCopy16(gE0C1B0[i], gBgVram.sbb1F[i], 64);
      break;
    default:
      for (i = 0; i < 20; i++)
        CpuCopy16(gE0ADB0[i], gBgVram.sbb1F[i], 64);
      break;
  }
}

static void EmptyFunc_8026BA4 (void) {
}

static void LoadFirstKonamiScreenGfx (void) {
  u32 i;
  //copying past src buffer?
  CpuCopy16(gE01E50, gBgVram.cbb0, 0x2000); //first Konami screen tiles
  for (i = 0; i < 20; i++)
    CpuCopy16(gE02610[i], gBgVram.sbb1F[i], 64); //tilemap
}

static void LoadSecondKonamiScreenGfx (void) {
  u32 i;
  CpuCopy16(gE02E50, gBgVram.cbb1, 0xFC0); //second Konami screen tils
  for (i = 0; i < 20; i++)
    CpuCopy16(gE03E10[i], gBgVram.sbb1E[i], 64); //tilemap
}

static void EmptyFunc_8026C28 (void) {
}

static void LoadLicensedByNintendoGfx (void) {
  u32 i;
  CpuCopy16(gE01390, gBgVram.sbb18, 0x3C0); //Licensed by Nintendo tiles
  for (i = 0; i < 20; i++)
    CpuCopy16(gE01750[i], gBgVram.sbb1C[i], 64); //Licensed by Nintendo tilemap
}

static void LoadLanguageSelectionGfx (void) { //language selection gfx
  u32 i;
  CpuCopy16(gE04810, gBgVram.cbb0, 0x2000);
  CpuCopy16(gE06810, &gBgVram.cbb0[0x2000], 0x2000);
  CpuCopy16(gE08810, gBgVram.cbb1, 0x2000);
  CpuCopy16(gE0A810, &gBgVram.cbb1[0x2000], 160);
  for (i = 0; i < 20; i++)
    CpuCopy16(gE0A8B0[i], gBgVram.sbb1E[i], 64);
  LoadCountryFlagTilemap(1);
}

static void LoadLicensedByNintendoPalette (void) {
  CpuCopy16(gE01370, gPaletteBuffer, 32); //gPaletteBuffer + (LICENSED_BY_NINTENDO_PAL_INDEX/BANK = 0) * (COLORS_PER_PALETTE = 16)
}

static void LoadFirstKonamiScreenPalette (void) {
  CpuCopy16(gE01C50, gPaletteBuffer, 512);
}

static void LoadSecondKonamiScreenPalette (void) {
  CpuCopy16(gE02E10, gPaletteBuffer, 64);
}

static void EmptyFunc_8026D38 (void) {
}

static void LoadLanguageSelectionPalette (void) {
  CpuCopy16(gE04610, gPaletteBuffer, 512);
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
