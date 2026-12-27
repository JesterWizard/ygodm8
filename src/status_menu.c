#include "global.h"

extern u16 gUnk_8088778[][30];
extern u8 g8DF811C[];
extern u16 gUnk_8088E5A[];
extern u16 *gUnk_8E0CD14[];

union {
  u8 tileSet[0x8000];
  u16 tileMap[0x4000];
} extern gVr;

extern u16 gUnk_8088288[];
extern u8 gUnk_8088C28[], gUnk_8088C2C[], gUnk_8088C30[], gUnk_8088C34[], gUnk_8088C38[];
extern u8 gUnk_8088C3C[], gUnk_8088C40[], gUnk_8088C44[], gUnk_8088C48[], gUnk_8088C4C[];
extern u8 gUnk_8088C50[], gUnk_8088C54[], gUnk_8088C58[], gUnk_8088C90[], gUnk_8088D14[];
extern u8 gUnk_8088D9C[], gUnk_8088DCC[], gUnk_8088E14[];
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
    CpuCopy16(gUnk_8088778[i], gVr.tileSet + 0xF800 + i * 64, 60);

  blank = gVr.tileMap[0x7C00 + 1 * 32 + 1];
  palette = gVr.tileMap[0x7C00 + 2 * 32 + 2];
  palette &= 0xFF00;

  for (i = 0; i < 7; i++)
    SetTile(i + 2, 1, 0xF800, palette | (i + 0x19));
  for (i = 0; i < 3; i++)
    SetTile(i + 2, 2, 0xF800, blank);
  for (i = 0; i < 8; i++) {
    SetTile(i + 3, 3, 0xF800, palette | (g8DF811C[i] + 0x5C));
    SetTile(i + 3, 4, 0xF800, palette | (g8DF811C[i] + 0x5E));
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

  CpuCopy16(gUnk_8088288, gPaletteBuffer, 0x20);

  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[0] + 1) * 32, gUnk_8088C28, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[1] + 1) * 32, gUnk_8088C2C, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[2] + 1) * 32, gUnk_8088C30, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[3] + 1) * 32, gUnk_8088C34, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[4] + 1) * 32, gUnk_8088C38, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[5] + 1) * 32, gUnk_8088C3C, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[6] + 1) * 32, gUnk_8088C40, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[7] + 1) * 32, gUnk_8088C44, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[8] + 1) * 32, gUnk_8088C48, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + (g8DF811C[9] + 1) * 32, gUnk_8088C4C, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 118 * 32, gUnk_8088C50, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 22 * 32, gUnk_8088C54, 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 25 * 32, gUnk_8088C58, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 32 * 32, gUnk_8088C90, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 52 * 32, gUnk_8088D14, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 72 * 32, gUnk_8088D9C, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 92 * 32, (u8 *)gUnk_8E0CD14[0], 0x901);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 108 * 32, gUnk_8088DCC, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.tileSet + 0xC000 + 118 * 32, gUnk_8088E14, 0x801);

  SetVBlankCallback(VBlankCbStatusMenuLoading);
  DrawStatusDuelistLevel();
  DrawStatusDeckCapacity();
  DrawStatusLifePoints();
  DrawStatusMoney();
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

    memcpy(divisors, gUnk_8088E5A, 8);
    for (i = 0; i < 4; i++) {
        u8 digit = (u8)((u16)(*gUnk_8E0CD14[1] / divisors[i]) % 10);

        if (digit != 0) {
            gVr.tileMap[0x7D00 + (u8)(i + 3)] |= g8DF811C[digit] + 1;
            gVr.tileMap[0x7D20 + (u8)(i + 3)] |= g8DF811C[digit] + 3;
            started = 1;
        } else if (started == 1) {
            gVr.tileMap[0x7D00 + (u8)(i + 3)] |= g8DF811C[0] + 1;
            gVr.tileMap[0x7D20 + (u8)(i + 3)] |= g8DF811C[0] + 3;
        } else {
            gVr.tileMap[0x7D00 + (u8)(i + 3)] |= g8DF811C[10] + 1;
            gVr.tileMap[0x7D20 + (u8)(i + 3)] |= g8DF811C[10] + 3;
        }
    }
}
extern u16 gUnk_8088E62[];

__attribute__((section(".text_8007AB8")))
void DrawStatusDeckCapacity(void) {
  u16 divisors[5];
  u8 i;
  u8 started = 0;
  memcpy(divisors, gUnk_8088E62, 10);
  for (i = 0; i <= 4; i++) {
    u8 digit = (u8)((u16)(*(u16 *)gUnk_8E0CD14[2] / divisors[i]) % 10);
    if (digit != 0) {
      u8 col = i + 14;
      gVr.tileMap[0x7C60 + col] |= g8DF811C[digit] + 1;
      gVr.tileMap[0x7C80 + col] |= g8DF811C[digit] + 3;
      started = 1;
    } else if (started == 1) {
      u8 col = i + 14;
      gVr.tileMap[0x7C60 + col] |= g8DF811C[0] + 1;
      gVr.tileMap[0x7C80 + col] |= g8DF811C[0] + 3;
    } else {
      u8 col = i + 14;
      gVr.tileMap[0x7C60 + col] |= g8DF811C[10] + 1;
      gVr.tileMap[0x7C80 + col] |= g8DF811C[10] + 3;
    }
  }
}

__attribute__((section(".text_8007BB0")))
void DrawStatusLifePoints(void) {
  u16 divisors[5];
  u8 i;
  u8 started = 0;
  memcpy(divisors, gUnk_8088E62, 10);
  for (i = 0; i <= 4; i++) {
    u8 digit = (u8)(gLifePointsOutsideDuel / divisors[i] % 10);
    if (digit != 0) {
      u8 col = i + 14;
      gVr.tileMap[0x7D00 + col] |= g8DF811C[digit] + 1;
      gVr.tileMap[0x7D20 + col] |= g8DF811C[digit] + 3;
      started = 1;
    } else if (started == 1) {
      u8 col = i + 14;
      gVr.tileMap[0x7D00 + col] |= g8DF811C[0] + 1;
      gVr.tileMap[0x7D20 + col] |= g8DF811C[0] + 3;
    } else {
      u8 col = i + 14;
      gVr.tileMap[0x7D00 + col] |= g8DF811C[10] + 1;
      gVr.tileMap[0x7D20 + col] |= g8DF811C[10] + 3;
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
  REG_WIN0H = 0x08C7;
  REG_WIN0V = 0x084F;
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
  REG_WIN0H = 0x08C7;
  REG_WIN0V = 0x084F;
  REG_WIN1H = 0x08EF;
  REG_WIN1V = 0x7F97;
  *((vu8 *)REG_ADDR_WININ) = 8;
  *((vu8 *)(REG_ADDR_WININ + 1)) = 8;
  *((vu8 *)REG_ADDR_WINOUT) = 8;
  gBLDCNT = 0xE8;
  gBLDY = 6;
  LoadBlendingRegs();
}
