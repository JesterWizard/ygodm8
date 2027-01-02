#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "ui_mods.h"

#if MOD_RANDOMIZE_CARD_COSTS
#define SORT_CARD_COST(id) GetConfiguredCardCost(id)
#else
#define SORT_CARD_COST(id) gCardCosts[id]
#endif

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

void BuildTrunkOwnedSortKeysByCardId (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

//card shop buy sort by number
void BuildBuyShopSortKeysByCardId (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

//card shop sell sort by number
void BuildSellShopSortKeysByCardId (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

void BuildTrunkSortKeysByCardId (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

void BuildTrunkOwnedSortKeysByName (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortKeyTable[gLanguage][gCardSortContext.cards[i]];
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

void BuildBuyShopSortKeysByName (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortKeyTable[gLanguage][gCardSortContext.cards[i]];
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

void BuildSellShopSortKeysByName (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortKeyTable[gLanguage][gCardSortContext.cards[i]];
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

void BuildTrunkSortKeysByName (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortKeyTable[gLanguage][gCardSortContext.cards[i]];
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey += 800;
  }
}

__attribute__((section(".text5_8034A8C")))
void SortCardsDescendingIfCountInRange (void) {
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
void CopyCardSortContextCardsToSortableEntries (void) {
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
void ClearSortableEntriesBuffer (void) {
  CpuFill16(0, gSharedMem, 0x4314);
}

// Placed in its own section so it lands at 0x08034E1C at the end of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
// Zeroes the whole card-sort context.
__attribute__((section(".text_8034E1C")))
void ClearCardSortContext (void) {
  gCardSortContext.cards = NULL;
  gCardSortContext.reservedWord = 0;
  gCardSortContext.cardCount = 0;
  gCardSortContext.sortMode = 0;
}
__attribute__((section(".text5_8032E98")))
void BuildTrunkOwnedSortKeysByAtk (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardAtks[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

extern u16 gSortableCardIdsE[];

__attribute__((section(".text5_8034AF0")))
void BuildSortKeysByNumberFromRomCardList (void) {
  unsigned i;
  // Reading cardCount into a local before the loop is load-bearing for
  // matching: it makes the compiler load gCardSortContext before
  // initializing i, as in retail.
  u16 count = gCardSortContext.cardCount;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gSortableCardIdsE[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
  }
  (void)count;
}

__attribute__((section(".text5_8034B44")))
void BuildSortKeysByName (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortKeyTable[gLanguage][gCardSortContext.cards[i]];
  }
}

extern u16 gSortableCardIdsC[];

__attribute__((section(".text5_8034C00")))
void CopyRomCardListToSortableEntriesMode4 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gSortableCardIdsC[i];
    gSortableEntries[i].sortKey = 0;
  }
}

extern u16 gSortableCardIdsB[];

__attribute__((section(".text5_8034C44")))
void CopyRomCardListToSortableEntriesMode5 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gSortableCardIdsB[i];
    gSortableEntries[i].sortKey = 0;
  }
}

extern u16 gSortableCardIdsA[];

__attribute__((section(".text5_8034C88")))
void CopyRomCardListToSortableEntriesMode6 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gSortableCardIdsA[i];
    gSortableEntries[i].sortKey = 0;
  }
}

__attribute__((section(".text5_8034CCC")))
void BuildDeckSortKeysByCardId (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortContext.cards[i];
  }
}

__attribute__((section(".text5_8034D18")))
void BuildDeckSortKeysByName (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = 800 - gCardSortKeyTable[gLanguage][gCardSortContext.cards[i]];
  }
}

extern u16 gSortableCardIdsD[];

__attribute__((section(".text5_8034BBC")))
void CopyRomCardListToSortableEntriesMode3 (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gSortableCardIdsD[i];
    gSortableEntries[i].sortKey = 0;
  }
}

extern u8 gCardAttributes[];

// Placed in its own section so it lands at 0x08033AE0 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text5_8033AE0")))
void BuildDeckSortKeysByAttribute (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
#if MOD_DISABLE_ELEMENT_SYSTEM
    if (MOD_ON(DISABLE_ELEMENT_SYSTEM))
      gSortableEntries[i].sortKey = (u64)(256 - ATTRIBUTE_NONE & 0xFF) * 0x10000;
    else
#endif
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

extern u8 gCardLevels[];

// Placed in its own section so it lands at 0x080341F4 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text5_80341F4")))
void BuildSortKeysByLevel (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardLevels[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

int GetDeckCardQty (u16);

__attribute__((section(".text5_80345A4")))
void BuildDeckSortKeysByQty (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)GetDeckCardQty(gCardSortContext.cards[i]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_803462C")))
void BuildTrunkSortKeysByTotalQty (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gTotalCardQty[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

extern u8 gCardMonsterEffects[];
extern u8 gMonsterEffectFlags[];

// Placed in its own section so it lands at 0x08034778 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text5_80346B4")))
void BuildTrunkSortKeysByEffect (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 cardId = gCardSortContext.cards[i];
    gSortableEntries[i].cardId = cardId;
    gSortableEntries[i].sortKey = 800 - cardId;
    if (gTotalCardQty[cardId])
      gSortableEntries[i].sortKey += 0x640;
    if (gCardMonsterEffects[cardId] || gMonsterEffectFlags[cardId])
      gSortableEntries[i].sortKey += 0x320;
  }
}

__attribute__((section(".text5_8034778")))
void BuildDeckSortKeysByEffect (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 cardId = gCardSortContext.cards[i];
    gSortableEntries[i].cardId = cardId;
    gSortableEntries[i].sortKey = 800 - cardId;
    if (gCardMonsterEffects[cardId] || gMonsterEffectFlags[cardId])
      gSortableEntries[i].sortKey += 0x320;
  }
}

// Placed in its own section so it lands at 0x080348D0 in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
// Placed in its own section so it lands at 0x0803480C in the middle of the
// still-asm trunk-sort block in asm/code3.s (see ldscript.ld).
__attribute__((section(".text5_803480C")))
void BuildSellShopSortKeysByEffect (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 cardId = gCardSortContext.cards[i];
    gSortableEntries[i].cardId = cardId;
    gSortableEntries[i].sortKey = 800 - cardId;
    if (gCardMonsterEffects[cardId] || gMonsterEffectFlags[cardId])
      gSortableEntries[i].sortKey += 0x320;
    if (gPlayerTempCardQty[cardId])
      gSortableEntries[i].sortKey += 0x640;
  }
}

__attribute__((section(".text5_80348D0")))
void BuildBuyShopSortKeysByEffect (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 cardId = gCardSortContext.cards[i];
    gSortableEntries[i].cardId = cardId;
    gSortableEntries[i].sortKey = 800 - cardId;
    if (gCardMonsterEffects[cardId] || gMonsterEffectFlags[cardId])
      gSortableEntries[i].sortKey += 0x320;
    if (gShopTempCardQty[cardId])
      gSortableEntries[i].sortKey += 0x640;
  }
}

__attribute__((section(".text5_80343CC")))
void BuildSellShopSortKeysByLevel (void) {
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
void BuildDeckSortKeysByLevel (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardLevels[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_8033FF0")))
void BuildSortKeysByTrunkQty (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gTrunkCardQty[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

void ScaleBuyPriceToQty (void);

__attribute__((section(".text5_8034078")))
void BuildBuyShopSortKeysByBuyPrice (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gShopSelectedCard.cardId = gCardSortContext.cards[i];
    gShopSelectedCard.shopQty = gShopTempCardQty[gCardSortContext.cards[i]];
    ScaleBuyPriceToQty();
    gSortableEntries[i].sortKey = gShopSelectedCard.buyPrice * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_8033210")))
void BuildTrunkOwnedSortKeysByDef (void) {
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
void BuildSellShopSortKeysByDef (void) {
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
void BuildDeckSortKeysByDef (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardDefs[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_80334D0")))
void BuildTrunkSortKeysByDef (void) {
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
void BuildTrunkOwnedSortKeysByType (void) {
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
void BuildSellShopSortKeysByAtk (void) {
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
void BuildDeckSortKeysByAtk (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(gCardAtks[gCardSortContext.cards[i]] + 1 & 0xFFFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_8033158")))
void BuildTrunkSortKeysByAtk (void) {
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
void BuildBuyShopSortKeysByAtk (void) {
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
void BuildBuyShopSortKeysByDef (void) {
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
void BuildSellShopSortKeysByType (void) {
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
void BuildDeckSortKeysByType (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)(255 - gCardTypes[gCardSortContext.cards[i]]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_8033634")))
void BuildBuyShopSortKeysByType (void) {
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
void BuildSellShopSortKeysByAttribute (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
#if MOD_DISABLE_ELEMENT_SYSTEM
    if (MOD_ON(DISABLE_ELEMENT_SYSTEM))
      gSortableEntries[i].sortKey = (u64)(256 - ATTRIBUTE_NONE & 0xFF) * 0x10000;
    else
#endif
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000ULL;
  }
}

__attribute__((section(".text5_80338C4")))
void BuildTrunkOwnedSortKeysByAttribute (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
#if MOD_DISABLE_ELEMENT_SYSTEM
    if (MOD_ON(DISABLE_ELEMENT_SYSTEM))
      gSortableEntries[i].sortKey = (u64)(256 - ATTRIBUTE_NONE & 0xFF) * 0x10000;
    else
#endif
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033978")))
void BuildBuyShopSortKeysByAttribute (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
#if MOD_DISABLE_ELEMENT_SYSTEM
    if (MOD_ON(DISABLE_ELEMENT_SYSTEM))
      gSortableEntries[i].sortKey = (u64)(256 - ATTRIBUTE_NONE & 0xFF) * 0x10000;
    else
#endif
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

extern u32 gCardCosts[];

__attribute__((section(".text5_8033CB4")))
void BuildTrunkOwnedSortKeysByCost (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)SORT_CARD_COST(gCardSortContext.cards[i]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033D60")))
void BuildBuyShopSortKeysByCost (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)SORT_CARD_COST(gCardSortContext.cards[i]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gShopTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033E0C")))
void BuildSellShopSortKeysByCost (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)SORT_CARD_COST(gCardSortContext.cards[i]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033818")))
void BuildTrunkSortKeysByType (void) {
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
void BuildTrunkSortKeysByAttribute (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
#if MOD_DISABLE_ELEMENT_SYSTEM
    if (MOD_ON(DISABLE_ELEMENT_SYSTEM))
      gSortableEntries[i].sortKey = (u64)(256 - ATTRIBUTE_NONE & 0xFF) * 0x10000;
    else
#endif
    gSortableEntries[i].sortKey = (u64)(256 - gCardAttributes[gCardSortContext.cards[i]] & 0xFF) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033C28")))
void BuildSortKeysByCost (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)SORT_CARD_COST(gCardSortContext.cards[i]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
  }
}

__attribute__((section(".text5_80344FC")))
void BuildTrunkSortKeysByLevel (void) {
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
void BuildBuyShopSortKeysByLevel (void) {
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
void BuildTrunkOwnedSortKeysByLevel (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)gCardLevels[gCardSortContext.cards[i]] * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTrunkCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

void ScaleSellPriceToQty(void);

__attribute__((section(".text5_8034120")))
void BuildSellShopSortKeysBySellPrice (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gShopSelectedCard.cardId = gCardSortContext.cards[i];
    gShopSelectedCard.shopQty = gShopTempCardQty[gCardSortContext.cards[i]];
    ScaleSellPriceToQty();
    gSortableEntries[i].sortKey = (u64)gShopSelectedCard.sellPrice * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gPlayerTempCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033F44")))
void BuildTrunkSortKeysByCost (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)SORT_CARD_COST(gCardSortContext.cards[i]) * 0x10000;
    gSortableEntries[i].sortKey |= (800 - gCardSortContext.cards[i]);
    if (gTotalCardQty[gCardSortContext.cards[i]])
      gSortableEntries[i].sortKey |= 0x1000000000000000;
  }
}

__attribute__((section(".text5_8033EB8")))
void BuildDeckSortKeysByCost (void) {
  unsigned i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    gSortableEntries[i].cardId = gCardSortContext.cards[i];
    gSortableEntries[i].sortKey = (u64)SORT_CARD_COST(gCardSortContext.cards[i]) * 0x10000;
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
void BubbleSortCardsDescending (void) {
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

extern void (*gCardSortFuncs[])(void);
__attribute__((section(".text_8034A38")))
void SortCardsAccordingToContext (void) {
  u32 i;
  if (gCardSortContext.sortMode > 57)
    return;
  ClearSortableEntriesBuffer();
  gCardSortFuncs[gCardSortContext.sortMode]();
  SortCardsDescending();
  for (i = 0; i < gCardSortContext.cardCount; i++)
    gCardSortContext.cards[i] = gSortableEntries[i].cardId;
#if MOD_OWNED_FIRST_SORT
  if (MOD_ON(OWNED_FIRST_SORT))
    SortOwnedCardsFirst();
#endif
}
asm(".align 2, 0");
