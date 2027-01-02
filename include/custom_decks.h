#ifndef GUARD_CUSTOM_DECKS_H
#define GUARD_CUSTOM_DECKS_H

#include "gba/types.h"

struct Script;

typedef struct CustomDeckEntry {
  u8 spriteId;
  u8 locationId;
  u8 portraitId;
  u8 duelistId;
  const u16 *deck;
  const u8 *dialogueBody;
} CustomDeckEntry;

typedef struct CustomDuelRewardEntry {
  u8 spriteId;
  u8 locationId;
  const u16 *normalDrops;
  unsigned normalDropCount;
  const u16 *lowDrops;
  unsigned lowDropCount;
  u32 capacityYield;
  u16 minDomino;
  u16 maxDomino;
} CustomDuelRewardEntry;

struct PendingCardShopDuel {
  u8 isActive;
  u8 spriteId;
  u8 locationId;
};

extern struct PendingCardShopDuel gPendingCardShopDuel;

u8 CustomDecks_IsEnabled(void);
const u16 *CustomDecks_GetNewGameDeck(void);
u8 CustomDecks_ShouldUseCardShopDuel(u8 spriteId, u8 locationId);
const CustomDuelRewardEntry *CustomDecks_FindCardShopDuelRewardEntry(u8 spriteId, u8 locationId);
void CustomDecks_SetPendingCardShopDuel(u8 spriteId, u8 locationId);
u8 CustomDecks_IsPendingCardShopDuel(void);
const u16 *CustomDecks_GetPendingCardShopDuelDeck(void);
const CustomDuelRewardEntry *CustomDecks_GetPendingCardShopDuelRewardEntry(void);
void CustomDecks_ClearPendingCardShopDuel(void);
const u8 *CustomDecks_BuildCardShopDuelText(u8 *buffer, unsigned bufferSize, u8 spriteId, u8 locationId);
struct Script CustomDecks_BuildCardShopDuelScript(u8 *buffer, unsigned bufferSize, u8 spriteId, u8 locationId, const struct Script *fallbackScript);

const u16 *TeaCustomDeck_GetNewGameDeck(void);
const u16 *TeaCustomDeck_GetDuelDeck(void);
const CustomDeckEntry *TeaCustomDeck_GetCardShopEntries(unsigned *count);
const CustomDuelRewardEntry *TeaCustomDeck_GetCardShopRewards(unsigned *count);

#endif
