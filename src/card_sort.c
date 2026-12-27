#include "global.h"

//TODO: rename file to card_sort.c; are some of these funcs used elsewhere (not just trunk)?
//macroize these functions? they pretty much have the same structure


struct SortRange {
  u16 startIndex;
  u16 endIndex;
};

struct SortRangeStack {
  struct SortRange entries[32]; // stack of ranges awaiting processing
  u32 size; // number of entries (used like a stack pointer)
} extern * gSortRangeStack;


struct SortableEntry {
  u16 cardId;
  u64 sortKey;
} extern * gSortableEntries; // temporary working array/buffer that gets sorted

void ClearSortRangeStack (void);
void PushSortRange (struct SortRange*);
void PopSortRange (struct SortRange*);

// in-place, iterative quicksort
void SortCardsDescending (void) {
  struct SortableEntry tempEntry;
  struct SortRange currentRange;
  struct SortRange newRange;
  if (gCardSortContext.cardCount < 2)
    return;
  ClearSortRangeStack();
  currentRange.startIndex = 0;
  currentRange.endIndex = gCardSortContext.cardCount - 1;
  PushSortRange(&currentRange);
  while (gSortRangeStack->size) {
    u64 pivot;
    u16 left, right;
    PopSortRange(&currentRange);
    right = currentRange.startIndex;
    left = currentRange.endIndex;
    pivot = gSortableEntries[(right + left) / 2].sortKey;
    while (1) {
      while (gSortableEntries[right].sortKey > pivot)
        right++;
      while (pivot > gSortableEntries[left].sortKey)
        left--;
      if (right >= left)
        break;
      tempEntry = gSortableEntries[right];
      gSortableEntries[right] = gSortableEntries[left];
      gSortableEntries[left] = tempEntry;
      right++;
      left--;
    }
    if (left + 1 < currentRange.endIndex) {
      newRange.startIndex = left + 1;
      newRange.endIndex = currentRange.endIndex;
      PushSortRange(&newRange);
    }
    if (currentRange.startIndex < right - 1) {
      newRange.startIndex = currentRange.startIndex;
      newRange.endIndex = right - 1;
      PushSortRange(&newRange);
    }
  }
}

void sub_80329C8 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

//card shop buy sort by number
void sub_8032A50 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

//card shop sell sort by number
void sub_8032AD0 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

void sub_8032B50 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

void sub_8032BD8 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - g80D0444[gLanguage][gCardSortContext.cards[i]];
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

void sub_8032C88 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - g80D0444[gLanguage][gCardSortContext.cards[i]];
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

void sub_8032D38 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - g80D0444[gLanguage][gCardSortContext.cards[i]];
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

void sub_8032DE8 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - g80D0444[gLanguage][gCardSortContext.cards[i]];
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

__attribute__((section(".text5_8034A8C")))
void sub_8034A8C (void) {
  if (gCardSortContext.cardCount != 0) {
    if (gCardSortContext.cardCount <= 800) {
      gSortRangeStack->size = 0;
      SortCardsDescending();
    }
  }
}

// Placed in its own section so it lands at 0x08034AB8 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
// Copies the sorted card ids back into the card list referenced by
// gCardSortContext.
__attribute__((section(".text_8034AB8")))
void sub_8034AB8 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
  }
}

extern u8 gSharedMem[];

// Placed in its own section so it lands at 0x08034DF8 at the end of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
// Zeroes gSharedMem.
__attribute__((section(".text_8034DF8")))
void sub_8034DF8 (void) {
  CpuFill16(0, gSharedMem, 0x4314);
}

// Placed in its own section so it lands at 0x08034E1C at the end of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
// Zeroes the whole card-sort context.
__attribute__((section(".text_8034E1C")))
void sub_8034E1C (void) {
  gCardSortContext.cards = NULL;
  gCardSortContext.unk4 = 0;
  gCardSortContext.cardCount = 0;
  gCardSortContext.sortMode = 0;
}
__attribute__((section(".text5_8032E98")))
void sub_8032E98 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardAtks[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

extern u16 g80CDEC4[];

__attribute__((section(".text5_8034AF0")))
void sub_8034AF0 (void) {
  unsigned i;
  // Reading cardCount into a local before the loop is load-bearing for
  // matching: it makes the compiler load gCardSortContext before
  // initializing i, as in retail.
  u16 count = gCardSortContext.cardCount;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = g80CDEC4[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
  }
  (void)count;
}

__attribute__((section(".text5_8034B44")))
void sub_8034B44 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - g80D0444[gLanguage][gCardSortContext.cards[i]];
  }
}

extern u16 g80CF184[];

__attribute__((section(".text5_8034C00")))
void sub_8034C00 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = g80CF184[i];
    gSortableEntries[i].sortKey = 0;
  }
}

extern u16 g80CF7C4[];

__attribute__((section(".text5_8034C44")))
void sub_8034C44 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = g80CF7C4[i];
    gSortableEntries[i].sortKey = 0;
  }
}

extern u16 g80CFE04[];

__attribute__((section(".text5_8034C88")))
void sub_8034C88 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = g80CFE04[i];
    gSortableEntries[i].sortKey = 0;
  }
}

__attribute__((section(".text5_8034CCC")))
void sub_8034CCC (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
  }
}

__attribute__((section(".text5_8034D18")))
void sub_8034D18 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - g80D0444[gLanguage][gCardSortContext.cards[i]];
  }
}

extern u16 g80CEB44[];

__attribute__((section(".text5_8034BBC")))
void sub_8034BBC (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = g80CEB44[i];
    gSortableEntries[i].sortKey = 0;
  }
}

extern u8 gCardAttributes[];

// Placed in its own section so it lands at 0x08033AE0 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text5_8033AE0")))
void sub_8033AE0 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

extern u8 gCardLevels[];

// Placed in its own section so it lands at 0x080341F4 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text5_80341F4")))
void sub_80341F4 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardLevels[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

int GetDeckCardQty (u16);

__attribute__((section(".text5_80345A4")))
void sub_80345A4 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)GetDeckCardQty(gCardSortContext.cards[i]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_803462C")))
void sub_803462C (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gTotalCardQty[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

extern u8 gCardMonsterEffects[];
extern u8 gUnk8094CC3[];

// Placed in its own section so it lands at 0x08034778 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text5_80346B4")))
void sub_80346B4 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 cardId = gCardSortContext.cards[i];
    gSortableEntries[i].cardId = cardId;
    gSortableEntries[i].sortKey = 800 - cardId;
    if (gTotalCardQty[cardId])
      gSortableEntries[i].sortKey += 0x640;
    if (gCardMonsterEffects[cardId] || gUnk8094CC3[cardId])
      gSortableEntries[i].sortKey += 0x320;
  }
}

__attribute__((section(".text5_8034778")))
void sub_8034778 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 cardId = gCardSortContext.cards[i];
    gSortableEntries[i].cardId = cardId;
    gSortableEntries[i].sortKey = 800 - cardId;
    if (gCardMonsterEffects[cardId] || gUnk8094CC3[cardId])
      gSortableEntries[i].sortKey += 0x320;
  }
}

// Placed in its own section so it lands at 0x080348D0 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
// Placed in its own section so it lands at 0x0803480C in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text5_803480C")))
void sub_803480C (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 cardId = gCardSortContext.cards[i];
    gSortableEntries[i].cardId = cardId;
    gSortableEntries[i].sortKey = 800 - cardId;
    if (gCardMonsterEffects[cardId] || gUnk8094CC3[cardId])
      gSortableEntries[i].sortKey += 0x320;
    if (gPlayerTempCardQty[cardId])
      gSortableEntries[i].sortKey += 0x640;
  }
}

__attribute__((section(".text5_80348D0")))
void sub_80348D0 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 cardId = gCardSortContext.cards[i];
    gSortableEntries[i].cardId = cardId;
    gSortableEntries[i].sortKey = 800 - cardId;
    if (gCardMonsterEffects[cardId] || gUnk8094CC3[cardId])
      gSortableEntries[i].sortKey += 0x320;
    if (gShopTempCardQty[cardId])
      gSortableEntries[i].sortKey += 0x640;
  }
}

__attribute__((section(".text5_80343CC")))
void sub_80343CC (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardLevels[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8034474")))
void sub_8034474 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardLevels[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_8033FF0")))
void sub_8033FF0 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gTrunkCardQty[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

void sub_800BD44 (void);

__attribute__((section(".text5_8034078")))
void sub_8034078 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gShopSelectedCard.cardId = gCardSortContext.cards[i];
    gShopSelectedCard.shopQty = gShopTempCardQty[gCardSortContext.cards[i]];
    sub_800BD44();
    gSortableEntries[i].sortKey = gShopSelectedCard.buyPrice * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_8033210")))
void sub_8033210 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardDefs[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033380")))
void sub_8033380 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardDefs[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033438")))
void sub_8033438 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardDefs[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_80334D0")))
void sub_80334D0 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardDefs[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

extern u8 gCardTypes[];

__attribute__((section(".text5_8033588")))
void sub_8033588 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(255 - gCardTypes[gCardSortContext.cards[i]]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033008")))
void sub_8033008 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardAtks[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_80330C0")))
void sub_80330C0 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardAtks[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_8033158")))
void sub_8033158 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardAtks[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8032F50")))
void sub_8032F50 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardAtks[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_80332C8")))
void sub_80332C8 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardDefs[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_80336E0")))
void sub_80336E0 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(255 - gCardTypes[gCardSortContext.cards[i]]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_803378C")))
void sub_803378C (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(255 - gCardTypes[gCardSortContext.cards[i]]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_8033634")))
void sub_8033634 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(255 - gCardTypes[gCardSortContext.cards[i]]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033A2C")))
void sub_8033A2C (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000ULL;
  }
}

__attribute__((section(".text5_80338C4")))
void sub_80338C4 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033978")))
void sub_8033978 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

extern u32 gCardCosts[];

__attribute__((section(".text5_8033CB4")))
void sub_8033CB4 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardCosts[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033D60")))
void sub_8033D60 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardCosts[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033E0C")))
void sub_8033E0C (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardCosts[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033818")))
void sub_8033818 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(255 - gCardTypes[gCardSortContext.cards[i]]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033B74")))
void sub_8033B74 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033C28")))
void sub_8033C28 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardCosts[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_80344FC")))
void sub_80344FC (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardLevels[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8034324")))
void sub_8034324 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardLevels[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000ULL;
  }
}

__attribute__((section(".text5_803427C")))
void sub_803427C (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardLevels[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

void sub_800BDA0(void);

__attribute__((section(".text5_8034120")))
void sub_8034120 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gShopSelectedCard.cardId = gCardSortContext.cards[i];
    gShopSelectedCard.shopQty = gShopTempCardQty[gCardSortContext.cards[i]];
    sub_800BDA0();
    gSortableEntries[i].sortKey = (u64)gShopSelectedCard.sellPrice * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033F44")))
void sub_8033F44 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardCosts[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033EB8")))
void sub_8033EB8 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardCosts[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

// Placed in its own section so it lands at 0x08034D90 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text_8034D90")))
void PushSortRange (struct SortRange *range) {
  if (gSortRangeStack->size > 31)
    while (1) {}
  gSortRangeStack->entries[gSortRangeStack->size++] = *range;
}
asm(".align 2, 0");

// Placed in its own section so it lands at 0x08034DC4 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text_8034DC4")))
void PopSortRange (struct SortRange *range) {
  if (gSortRangeStack->size == 0)
    return;
  *range = gSortRangeStack->entries[--gSortRangeStack->size];
}

__attribute__((section(".text_8034DE8")))
void ClearSortRangeStack (void) {
  gSortRangeStack->size = 0;
}
asm(".align 2, 0");

// Placed in its own section so it lands at 0x08034994 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
// Bubble-sorts gSortableEntries by sortKey, ascending, until a pass
// makes no swaps.
__attribute__((section(".text5_8034994")))
void sub_8034994 (void) {
  struct SortableEntry tempEntry;
  u16 i;
  u16 pass;
  int swapped;
  pass = 0;
  do {
    swapped = 0;
    for (i = 0; i < gCardSortContext.cardCount - 1 - pass; i++) {
      if (gSortableEntries[i].sortKey < gSortableEntries[i + 1].sortKey) {
        tempEntry = gSortableEntries[i];
        gSortableEntries[i] = gSortableEntries[i + 1];
        gSortableEntries[i + 1] = tempEntry;
        swapped = 1;
      }
    }
    pass++;
  } while (swapped == TRUE);
}
asm(".align 2, 0");

extern void (*g8E0CC28[])(void);
__attribute__((section(".text_8034A38")))
void SortCardsAccordingToContext (void) {
  u32 i;
  if (gCardSortContext.sortMode > 57)
    return;
  sub_8034DF8();
  g8E0CC28[gCardSortContext.sortMode]();
  SortCardsDescending();
  for (i = 0; i < gCardSortContext.cardCount; i++)
    gCardSortContext.cards[i] = gSortableEntries[i].cardId;
}
asm(".align 2, 0");
