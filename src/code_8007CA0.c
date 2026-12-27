#include "global.h"

extern u16 gDivisorTableB[];
extern u8 gTrunkTileIndexTable[];
extern u16 *gStringTilePtrs[];

union {
  u8 tileSet[0x8000];
  u16 tileMap[0x4000];
} extern gVr;

// Draws a 13-digit number into the status screen's tile map.
__attribute__((section(".text_8007CA0")))
void DrawStatusMoney(void)
{
  u64 divisors[13];
  u8 i;
  u8 started = 0;
  memcpy(divisors, gDivisorTableB, 0x68);
  for (i = 0; i <= 12; i++) {
    u8 digit = (u8)(*(u64 *)gStringTilePtrs[6] / divisors[i] % 10);
    if (digit != 0) {
      u8 col = i + 8;
      gVr.tileMap[0x7E20 + col] |= gTrunkTileIndexTable[digit] + 1;
      gVr.tileMap[0x7E40 + col] |= gTrunkTileIndexTable[digit] + 3;
      started = 1;
    } else if (started == 1) {
      u8 col = i + 8;
      gVr.tileMap[0x7E20 + col] |= gTrunkTileIndexTable[0] + 1;
      gVr.tileMap[0x7E40 + col] |= gTrunkTileIndexTable[0] + 3;
    } else if (i == 12) {
      u32 col;
      u32 off;
      u8 *base;

      // The do-while(0)s hide col and base from constant folding, which
      // keeps retail's register use and base-first address add.
      do { col = 12; } while (0);
      col += 8;
      do { base = gVr.tileSet; } while (0);
      off = (0x7E20 + col) * 2;
      *(u16 *)(base + off) |= gTrunkTileIndexTable[0] + 1;
      gVr.tileMap[0x7E54] |= gTrunkTileIndexTable[0] + 3;
    } else {
      u8 col = i + 8;
      gVr.tileMap[0x7E20 + col] |= gTrunkTileIndexTable[10] + 1;
      gVr.tileMap[0x7E40 + col] |= gTrunkTileIndexTable[10] + 3;
    }
  }
}
