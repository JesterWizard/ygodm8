#include "global.h"
#include "mods.h"
#include "ui_mods.h"

#if MOD_OWNED_FIRST_SORT

extern u8 gTotalCardQty[];
extern u8 gShopTempCardQty[];
extern u8 gPlayerTempCardQty[];

/* The quantities that a shop or trunk sort mode lists, or NULL elsewhere. */
static const u8 *QuantitiesForSortMode(u32 mode) {
  if ((mode >= 20 && mode <= 27) || mode == 9 || mode == 57)
    return gShopTempCardQty;
  if ((mode >= 28 && mode <= 35) || mode == 10 || mode == 56)
    return gPlayerTempCardQty;
  if (mode >= 45 && mode <= 54)
    return gTotalCardQty;
  return NULL;
}

/* Moves owned cards ahead of the rest, keeping the sorted order within each. */
void SortOwnedCardsFirst(void) {
  const u8 *quantities = QuantitiesForSortMode(gCardSortContext.sortMode);
  u16 *cards = gCardSortContext.cards;
  u16 unowned[NUM_CARDS];
  u32 i, owned = 0, rest = 0;

  if (quantities == NULL)
    return;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    if (quantities[cards[i]])
      cards[owned++] = cards[i];
    else
      unowned[rest++] = cards[i];
  }
  for (i = 0; i < rest; i++)
    cards[owned + i] = unowned[i];
}

#endif
