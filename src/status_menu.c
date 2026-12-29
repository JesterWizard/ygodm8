#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "ui_mods.h"

extern u16 gRomTileRows_009[][30];
extern u8 gTrunkTileIndexTable[];
extern u16 gDivisorTableC[];
extern u16 *gStringTilePtrs[];

union {
  u8 tileSet[0x8000];
  u16 tileMap[0x4000];
} extern gVr;

extern u16 gRomPalette_008[];
extern u8 gRomStringTiles_001[], gRomStringTiles_002[], gRomStringTiles_003[], gRomStringTiles_004[], gRomStringTiles_005[];
extern u8 gRomStringTiles_006[], gRomStringTiles_007[], gRomStringTiles_008[], gRomStringTiles_009[], gRomStringTiles_010[];
extern u8 gRomStringTiles_011[], gRomStringTiles_012[], gRomStringTiles_013[], gRomStringTiles_014[], gRomStringTiles_015[];
extern u8 gRomStringTiles_016[], gRomStringTiles_017[], gRomStringTiles_018[];
extern u16 gNewButtons;

void CopyStringTilesToVRAMBuffer(void *, const u8 *, unsigned);
void SetVBlankCallback(void (*)(void));
void PlayMusic(int);
void LoadCharblock3(void);
void LoadPalettes(void);
void WaitForVBlank(void);
void DrawStatusDuelistLevel(void);
void DrawStatusDeckCapacity(void);
void DrawStatusLifePoints(void);
void DrawStatusMoney(void);
void VBlankCbStatusMenuDisplay(void);
void VBlankCbStatusMenuLoading(void);

static inline void SetTile(u8 x, u8 y, u16 offset, u16 tile)
{
  gVr.tileMap[offset / 2 + y * 32 + x] = tile;
}

__attribute__((section(".text_80075DC")))
void StatusMenu(void)
{
  u8 i;
  u16 blank, palette;

  for (i = 0; i < 20; i++)
    CpuCopy16(gRomTileRows_009[i], gVr.tileSet + 0xF800 + i * 64, 60);

  blank = gVr.tileMap[0x7C00 + 1 * 32 + 1];
  palette = gVr.tileMap[0x7C00 + 2 * 32 + 2];
  palette &= 0xFF00;

  for (i = 0; i < 7; i++)
    SetTile(i + 2, 1, 0xF800, palette | (i + 0x19));
  for (i = 0; i < 3; i++)
    SetTile(i + 2, 2, 0xF800, blank);
  for (i = 0; i < 8; i++) {
    SetTile(i + 3, 3, 0xF800, palette | (gTrunkTileIndexTable[i] + 0x5C));
    SetTile(i + 3, 4, 0xF800, palette | (gTrunkTileIndexTable[i] + 0x5E));
  }
  for (i = 0; i < 20; i++)
    SetTile(i % 10 + 2, i / 10 + 6, 0xF800, palette | (i + 0x20));
  for (i = 0; i < 20; i++)
    SetTile(i % 10 + 13, i / 10 + 1, 0xF800, palette | (i + 0x34));
  for (i = 0; i < 20; i++)
    SetTile(i % 10 + 13, i / 10 + 6, 0xF800, palette | (i + 0x48));
  for (i = 0; i < 10; i++)
    SetTile(i + 1, 16, 0xF800, palette | (i + 0x6C));
  for (i = 0; i < 8; i++)
    SetTile(i + 22, 18, 0xF800, palette | (i + 0x76));

  CpuCopy16(gRomPalette_008, gPaletteBuffer, 0x20);

  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[0] + 1) * 32, gRomStringTiles_001, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[1] + 1) * 32, gRomStringTiles_002, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[2] + 1) * 32, gRomStringTiles_003, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[3] + 1) * 32, gRomStringTiles_004, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[4] + 1) * 32, gRomStringTiles_005, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[5] + 1) * 32, gRomStringTiles_006, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[6] + 1) * 32, gRomStringTiles_007, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[7] + 1) * 32, gRomStringTiles_008, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[8] + 1) * 32, gRomStringTiles_009, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (gTrunkTileIndexTable[9] + 1) * 32, gRomStringTiles_010, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 118 * 32, gRomStringTiles_011, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 22 * 32, gRomStringTiles_012, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 25 * 32, gRomStringTiles_013, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 32 * 32, gRomStringTiles_014, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 52 * 32, gRomStringTiles_015, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 72 * 32, gRomStringTiles_016, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 92 * 32, (u8 *)gStringTilePtrs[0], 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 108 * 32, gRomStringTiles_017, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 118 * 32, gRomStringTiles_018, 0x801);

  SetVBlankCallback(VBlankCbStatusMenuLoading);
  DrawStatusDuelistLevel();
  DrawStatusDeckCapacity();
  DrawStatusLifePoints();
  DrawStatusMoney();
#if MOD_MILLENNIUM_TRACKER
  if (MOD_ON(MILLENNIUM_TRACKER))
    DrawMillenniumTracker();
#endif
  LoadCharblock3();
  LoadPalettes();
  SetVBlankCallback(VBlankCbStatusMenuDisplay);
  WaitForVBlank();
  while (1) {
    if (gNewButtons & B_BUTTON) {
      PlayMusic(0x38);
      break;
    }
    WaitForVBlank();
  }
}
asm(".align 2, 0"); // zero padding after StatusMenu

__attribute__((section(".text_80079C4")))
void DrawStatusDuelistLevel(void)
{
    u16 divisors[4];
    u8 i;
    u8 started = 0;

    memcpy(divisors, gDivisorTableC, 8);
    for (i = 0; i < 4; i++) {
        u8 digit = (u8)((u16)(*gStringTilePtrs[1] / divisors[i]) % 10);

        if (digit != 0) {
            gVr.tileMap[0x7D00 + (u8)(i + 3)] |= gTrunkTileIndexTable[digit] + 1;
            gVr.tileMap[0x7D20 + (u8)(i + 3)] |= gTrunkTileIndexTable[digit] + 3;
            started = 1;
        } else if (started == 1) {
            gVr.tileMap[0x7D00 + (u8)(i + 3)] |= gTrunkTileIndexTable[0] + 1;
            gVr.tileMap[0x7D20 + (u8)(i + 3)] |= gTrunkTileIndexTable[0] + 3;
        } else {
            gVr.tileMap[0x7D00 + (u8)(i + 3)] |= gTrunkTileIndexTable[10] + 1;
            gVr.tileMap[0x7D20 + (u8)(i + 3)] |= gTrunkTileIndexTable[10] + 3;
        }
    }
}
extern u16 gDivisorTableA[];

__attribute__((section(".text_8007AB8")))
void DrawStatusDeckCapacity(void) {
  u16 divisors[5];
  u8 i;
  u8 started = 0;
  memcpy(divisors, gDivisorTableA, 10);
  for (i = 0; i <= 4; i++) {
    u8 digit = (u8)((u16)(*(u16 *)gStringTilePtrs[2] / divisors[i]) % 10);
    if (digit != 0) {
      u8 col = i + 14;
      gVr.tileMap[0x7C60 + col] |= gTrunkTileIndexTable[digit] + 1;
      gVr.tileMap[0x7C80 + col] |= gTrunkTileIndexTable[digit] + 3;
      started = 1;
    } else if (started == 1) {
      u8 col = i + 14;
      gVr.tileMap[0x7C60 + col] |= gTrunkTileIndexTable[0] + 1;
      gVr.tileMap[0x7C80 + col] |= gTrunkTileIndexTable[0] + 3;
    } else {
      u8 col = i + 14;
      gVr.tileMap[0x7C60 + col] |= gTrunkTileIndexTable[10] + 1;
      gVr.tileMap[0x7C80 + col] |= gTrunkTileIndexTable[10] + 3;
    }
  }
}

__attribute__((section(".text_8007BB0")))
void DrawStatusLifePoints(void) {
  u16 divisors[5];
  u8 i;
  u8 started = 0;
  memcpy(divisors, gDivisorTableA, 10);
  for (i = 0; i <= 4; i++) {
    u8 digit = (u8)(gLifePointsOutsideDuel / divisors[i] % 10);
    if (digit != 0) {
      u8 col = i + 14;
      gVr.tileMap[0x7D00 + col] |= gTrunkTileIndexTable[digit] + 1;
      gVr.tileMap[0x7D20 + col] |= gTrunkTileIndexTable[digit] + 3;
      started = 1;
    } else if (started == 1) {
      u8 col = i + 14;
      gVr.tileMap[0x7D00 + col] |= gTrunkTileIndexTable[0] + 1;
      gVr.tileMap[0x7D20 + col] |= gTrunkTileIndexTable[0] + 3;
    } else {
      u8 col = i + 14;
      gVr.tileMap[0x7D00 + col] |= gTrunkTileIndexTable[10] + 1;
      gVr.tileMap[0x7D20 + col] |= gTrunkTileIndexTable[10] + 3;
    }
  }
}

__attribute__((section(".text_8007DE4")))
void VBlankCbStatusMenuDisplay(void)
{
  REG_BG2CNT = 0x1F0E;
  REG_BG3CNT = 0x1E03;
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_DISPCNT = 0x6C00;
  gBG2HOFS = 0;
  gBG2VOFS = 0;
  gBG3HOFS = 0;
  gBG3VOFS = 0;
  LoadBgOffsets();
#if MOD_MILLENNIUM_TRACKER /* the panel reaches down over the icons */
  if (MOD_ON(MILLENNIUM_TRACKER)) {
    REG_WIN0H = 0x08F0;
    REG_WIN0V = 0x0878;
  }
  else
#endif
  {
    REG_WIN0H = 0x08C7;
    REG_WIN0V = 0x084F;
  }
  REG_WIN1H = 0x08EF;
  REG_WIN1V = 0x7F97;
  *((vu8 *)REG_ADDR_WININ) = 0x2C;
  *((vu8 *)(REG_ADDR_WININ + 1)) = 0x2C;
  *((vu8 *)REG_ADDR_WINOUT) = 8;
  gBLDCNT = 0xE8;
  gBLDY = 6;
  LoadBlendingRegs();
}

__attribute__((section(".text_8007EA8")))
void VBlankCbStatusMenuLoading(void)
{
  REG_BG2CNT = 0x1F0E;
  REG_BG3CNT = 0x1E03;
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_DISPCNT = 0x6C00;
  gBG2HOFS = 0;
  gBG2VOFS = 0;
  gBG3HOFS = 0;
  gBG3VOFS = 0;
  LoadBgOffsets();
#if MOD_MILLENNIUM_TRACKER /* the panel reaches down over the icons */
  if (MOD_ON(MILLENNIUM_TRACKER)) {
    REG_WIN0H = 0x08F0;
    REG_WIN0V = 0x0878;
  }
  else
#endif
  {
    REG_WIN0H = 0x08C7;
    REG_WIN0V = 0x084F;
  }
  REG_WIN1H = 0x08EF;
  REG_WIN1V = 0x7F97;
  *((vu8 *)REG_ADDR_WININ) = 8;
  *((vu8 *)(REG_ADDR_WININ + 1)) = 8;
  *((vu8 *)REG_ADDR_WINOUT) = 8;
  gBLDCNT = 0xE8;
  gBLDY = 6;
  LoadBlendingRegs();
}
