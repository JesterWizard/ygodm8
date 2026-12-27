#include "global.h"

struct TradeState {
  u8 filler0[0x321];
  u8 offerQty[801];
};

extern struct TradeState gTradeState;
extern u8 gTradeColOffsets[];
extern u8 gTradeRowOffsets[];
extern const u8 gTradeTextTilesA[];

/* Split TU for DrawTradeMenuCardCost (pseudo renumbering is load-bearing).
   The tile/k3..k6 register variables pin the block-1 quantities whose
   allocation otherwise collapses card/ptr/base to r3/r2/r5: tile must
   stay in r4 (assigned via wide so the copy from r0 is kept), the
   constants 3 and 5 in r2, and 4 and 6 in r1, loaded one store early.
   offset is built in two steps so row stays unshifted in its register
   and is re-shifted for the second row. */
__attribute__((section(".text6_803CB74")))
void DrawTradeMenuCardCost (u8 arg0) {
  u16 *ptr;
  u32 offset;
  struct CardInfo *card;
  register u16 tile asm("r4");
  u32 wide;
  u16 k2;
  register u16 k3 asm("r2");
  register u16 k4 asm("r1");
  register u16 k5 asm("r2");
  register u16 k6 asm("r1");
  u8 col;
  u8 row;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC040, gTradeTextTilesA, 0x801);
  col = gTradeColOffsets[arg0];
  row = gTradeRowOffsets[arg0];
  offset = row << 5;
  offset += 0x7C00;
  ptr = &((u16 *)gBgVram.cbb0)[col + offset];
  if (gTradeState.offerQty[gCardInfo.id] != 0) {
    card = &gCardInfo;
    wide = 0x5000;
    tile = wide;
    *ptr = tile;
    ptr++;
    k3 = 3;
    k2 = 2;
    *ptr = tile | k2;
    ptr++;
    k4 = 4;
    *ptr = tile | k3;
    ptr++;
    k5 = 5;
    *ptr = tile | k4;
    ptr++;
    k6 = 6;
    *ptr = tile | k5;
    ptr++;
    *ptr = tile | k6;
    ptr[1] = tile;
    ConvertU16ToDigitBuffer(card->cost, 0);
    ptr = &((u16 *)gBgVram.cbb0)[col + 0x7C20 + (row << 5)];
    *ptr = tile;
    ptr++;
    *ptr = gDigitBufferU16[0] + 7 | tile;
    ptr++;
    *ptr = gDigitBufferU16[1] + 7 | tile;
    ptr++;
    *ptr = gDigitBufferU16[2] + 7 | tile;
    ptr++;
    *ptr = gDigitBufferU16[3] + 7 | tile;
    ptr[1] = gDigitBufferU16[4] + 7 | tile;
  } else {
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr += 27;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
  }
}
