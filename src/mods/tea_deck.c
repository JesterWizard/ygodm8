/*
 * Tea's card shop deck and rewards, from old-mods (100% retail cards).
 * Talking to Tea in the card shop duels her with this deck instead of
 * her story deck, with its own drops, capacity and domino range.
 */
#include "global.h"
#include "mods.h"
#include "custom_decks.h"

#if MOD_CUSTOM_DECKS

#define CUSTOM_DIALOGUE_BODY(line1, line2) line1 "#0" line2 "#1"

static const u8 sTeaCardShopDuelBody[] =
  CUSTOM_DIALOGUE_BODY("You want to duel me, #5?.", "Alright, if it'll help you.");

static const u16 sTeaCustomDeck[40] = {
  MYSTICAL_ELF,
  MYSTICAL_ELF,
  MYSTICAL_ELF,
  PETIT_ANGEL,
  PETIT_ANGEL,
  PETIT_ANGEL,
  HAPPY_LOVER,
  HAPPY_LOVER,
  HAPPY_LOVER,
  HARPIE_LADY,
  HARPIE_LADY,
  HARPIE_LADY,
  MAGICIAN_OF_FAITH,
  MAGICIAN_OF_FAITH,
  MAGICIAN_OF_FAITH,
  WITCH_OF_THE_BLACK_FOREST,
  WITCH_OF_THE_BLACK_FOREST,
  WITCH_OF_THE_BLACK_FOREST,
  SANGAN,
  SANGAN,
  SANGAN,
  HANE_HANE,
  HANE_HANE,
  HANE_HANE,
  DANCING_ELF,
  DANCING_ELF,
  DANCING_ELF,
  FAITH_BIRD,
  FAITH_BIRD,
  FAITH_BIRD,
  NEMURIKO,
  NEMURIKO,
  NEMURIKO,
  KURIBOH,
  KURIBOH,
  KURIBOH,
  DARK_MAGICIAN_GIRL,
  SPIRIT_OF_THE_HARP,
  FAIRY_DRAGON,
  AQUA_MADOOR
};

static const CustomDeckEntry sTeaCardShopEntries[] = {
  {
    SPRITE_TEA,
    LOCATION_CARD_SHOP_INSIDE,
    PORTRAIT_TEA,
    DUELIST_TEA_132,
    sTeaCustomDeck,
    sTeaCardShopDuelBody
  }
};

static const u16 sTeaNormalDrops[] = {
  MYSTICAL_ELF,
  PETIT_ANGEL,
  HAPPY_LOVER,
  DARK_MAGICIAN_GIRL
};

static const u16 sTeaLowDrops[] = {
  HANE_HANE,
  NEMURIKO,
  FAITH_BIRD
};

static const CustomDuelRewardEntry sTeaCardShopRewards[] = {
  {
    SPRITE_TEA,
    LOCATION_CARD_SHOP_INSIDE,
    sTeaNormalDrops,
    ARRAY_COUNT(sTeaNormalDrops),
    sTeaLowDrops,
    ARRAY_COUNT(sTeaLowDrops),
    10,
    1000,
    3000
  }
};

const u16 *TeaCustomDeck_GetNewGameDeck(void) {
  return NULL;
}

const u16 *TeaCustomDeck_GetDuelDeck(void) {
  return sTeaCustomDeck;
}

const CustomDeckEntry *TeaCustomDeck_GetCardShopEntries(unsigned *count) {
  if (count != NULL)
    *count = ARRAY_COUNT(sTeaCardShopEntries);
  return sTeaCardShopEntries;
}

const CustomDuelRewardEntry *TeaCustomDeck_GetCardShopRewards(unsigned *count) {
  if (count != NULL)
    *count = ARRAY_COUNT(sTeaCardShopRewards);
  return sTeaCardShopRewards;
}

#endif
