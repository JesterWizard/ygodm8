#include "global.h"

union {
  unsigned char a[0x4000];
  unsigned short b[0x2000];
}extern gVr;

extern unsigned short gOamBuffer[];

unsigned short GetNthCardOnScreen (unsigned char);
unsigned char GetTrunkCardQuantity (unsigned short);
unsigned char GetDeckCardQty (unsigned short);
unsigned char GetPlayerDeckSize (void);
unsigned short GetPlayerDeckCost (void);
void SetTrunkScrollbarPosition (void);
void UpdateListScrollbarThumbOam (void);
unsigned short GetDeckCostValidityPaletteBank (void);
unsigned short GetDeckSizeCompletenessPaletteBank (void);
unsigned short GetCardAddValidityPaletteBank (unsigned short);
void CopyMiniCardTiles (void *, unsigned short);

//almost same as DrawDuelTrunkCardList (copied from that func, minor differences)
//many stack swaps
//relPlus3/relPlus4 inline assignments in the LoopC/LoopD stores are
//load-bearing (loop.c giv-ifies them into the setup cluster, as in
//DrawTrunkCardNameTiles/DrawDuelTrunkNoDetailTiles). The declaration order (rel before count)
//and the inline relPlus2 assignment in the first loop are also
//load-bearing: they order the GCSE spill slots and the setup cluster
//to match retail.
__attribute__((section(".text_8009A94")))
void DrawTrunkCardsOnScreen (void) {
  unsigned char sp[41];
  unsigned char i;
  unsigned char j;
  struct OamData *oam;
  unsigned char rel;
  unsigned char count;
  unsigned int nameOff;
  const unsigned char *cardName;
  unsigned short qtyPal;
  unsigned char dstIdx;
  unsigned int relPlus3;
  unsigned int relPlus4;
  unsigned int relPlus2;

  CpuFill32(0, gVr.b + 0xDF00 / 2, 0x1900);
  for (i = 0; i < 5; i++) {
    SetCardInfo(GetNthCardOnScreen(i));
    rel = 0;
    if (i > 1) {
      rel = 2;
      if (i == 2)
        rel = 1;
    }
    ConvertU16ToDigitBuffer(gCardInfo.id, 1);
    j = 0;
    for (; j < 4; j++)
      gVr.b[(0x7C01 + j) + (i * 3 + (relPlus2 = rel + 2)) * 32] = gDigitBufferU16[j] + 9 | 0x5000;
    cardName = gCardInfo.name;
    cardName = GetCurrentLanguageString(cardName);
    count = 0;
    j = 0;
    dstIdx = 0;
    while (cardName[j] != 0 && cardName[j] != 0x24) {
      if ((signed char)cardName[j] >= 0) {
        if (count < 20) {
          sp[dstIdx] = cardName[j];
          dstIdx++;
        }
        j++;
      } else {
        if (count < 20) {
          sp[dstIdx] = cardName[j];
          sp[dstIdx + 1] = cardName[j + 1];
          dstIdx += 2;
        }
        j += 2;
      }
      count++;
    }
    sp[dstIdx] = 0;
    nameOff = i * 0x280 + 0xF80;
    CopyStringTilesToVRAMBuffer(gVr.b + 0x6000 + nameOff, sp, 0x901);
    relPlus2 = rel + 2;
    for (j = 0; j < 12; j++) {
      if (j < gCardInfo.level)
        gVr.b[0x7C10 - j + (i * 3 + relPlus2) * 32] = 0x5001;
      else
        gVr.b[0x7C10 - j + (i * 3 + relPlus2) * 32] = 0x5000;
    }
    qtyPal = GetCardAddValidityPaletteBank(GetNthCardOnScreen(i));
    ConvertU16ToDigitBuffer(GetTrunkCardQuantity(gCardInfo.id), 1);
    for (j = 0; j < 3; j++)
      gVr.b[(0x7C17 + j) + (i * 3 + (relPlus3 = rel + 3)) * 32] = gDigitBufferU16[j] + 9 | qtyPal;
    ConvertU16ToDigitBuffer(GetDeckCardQty(gCardInfo.id), 0);
    for (j = 0; j < 3; j++)
      gVr.b[(0x7C17 + j) + (i * 3 + (relPlus4 = rel + 4)) * 32] = gDigitBufferU16[j + 2] + 9 | 0x5000;
    CopyMiniCardTiles(gVr.b + ((i % 4 * 256) | (i / 4 * 4096) + 0x10400) / 2, gCardInfo.id);
    oam = (struct OamData *)gOamBuffer + i;
    oam->shape = 0;
    oam->size = 2;
    if (i == 2)
      oam->objMode = 1;
    else
      oam->objMode = 0;
    oam->bpp = 1;
    oam->priority = 2;
    oam->y = i * 32 + 12;
    oam->x = 210;
    oam->tileNum = i % 4 * 8 + 32 + i / 4 * 128;
  }
  qtyPal = GetDeckCostValidityPaletteBank();
  ConvertU16ToDigitBuffer(GetPlayerDeckCost(), 0);
  for (j = 0; j < 5; j++) {
    gVr.b[0x5C2A + j] = gDigitBufferU16[j] + 0x209;
    gVr.b[0x5C2A + j] += qtyPal;
  }
  qtyPal = GetDeckSizeCompletenessPaletteBank();
  ConvertU16ToDigitBuffer(GetPlayerDeckSize(), 0);
  for (j = 0; j < 2; j++) {
    gVr.b[0x5C36 + j] = gDigitBufferU16[j + 3] + 0x209;
    gVr.b[0x5C36 + j] += qtyPal;
  }
  SetTrunkScrollbarPosition();
  UpdateListScrollbarThumbOam();
}

