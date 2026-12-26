#include "global.h"

extern u16 gUnk_8088778[][30];
extern u8 g8DF811C[];
extern u16 gUnk_8088E5A[];
extern u16 *gUnk_8E0CD14[];

union {
  u8 tileSet[0x8000];
  u16 tileMap[0x4000];
} extern gVr;

__attribute__((section(".text_80079C4")))
void sub_80079C4(void)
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
/*
void StatusMenu (void) {
  u8 i;
  u16 r8, r6;
  for (i = 0; i < 20; i++)
    CpuCopy16(gUnk_8088778[i], gBgVram.sbb1F, 60);
  r8 = gBgVram.sbb1F[1][1];
  r6 = gBgVram.sbb1F[2][2] & 0xFF00;
  for (i = 0; i < 7; i++) {
    u8 temp = i + 2;
    u16 temp2 = r6 | i + 25;
    void *ptr = &((u8*)&gBgVram)[(0x7C20 + temp) * 2];
    *(u16*)ptr = temp2;
  }
  for (i = 0; i < 3; i++) {
    u8 temp = i + 2;
    void *ptr = &((u8*)&gBgVram)[(0x7C40 + temp) * 2];
    *(u16*)ptr = r8;
  }
  for (i = 0; i < 8; i++) {
    u8 temp = i + 3;
    //sb = g8DF811C
    u16 temp2 = r6 | g8DF811C[i] + 0x5C;
    void *ptr;
    u16 temp3 = temp + 0x60;
    ptr = &((u8*)&gBgVram)[(0x7C00 + temp3) * 2];
    *(u16*)ptr = temp2;
  }
}*/

extern u16 gUnk_8088E62[];

__attribute__((section(".text_8007AB8")))
void sub_8007AB8(void) {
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
void sub_8007BB0(void) {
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
void sub_8007DE4(void)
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
void sub_8007EA8(void)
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
