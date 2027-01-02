/*
 * Custom decks, from old-mods. Only Tea's card shop deck exists, and
 * it is made of retail cards, so it ports whole; decks needing custom
 * cards stay out until those land. gPendingCardShopDuel is allocated
 * in asm/ram_map_ewram.s.
 */
#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "custom_decks.h"

#if MOD_CUSTOM_DECKS

typedef struct {
  const u16 *(*getNewGameDeck)(void);
  const CustomDeckEntry *(*getCardShopEntries)(unsigned *count);
  const CustomDuelRewardEntry *(*getCardShopRewards)(unsigned *count);
} CustomDeckModule;

#define CUSTOM_DIALOGUE_PREFIX_BYTES 0x23, 0x34, 0, 0, PORTRAIT_POSITION_AUTO

static const u8 sCardShopDuelPrefix[] = {CUSTOM_DIALOGUE_PREFIX_BYTES};

static const CustomDeckModule sCustomDeckModules[] = {
  {
    TeaCustomDeck_GetNewGameDeck,
    TeaCustomDeck_GetCardShopEntries,
    TeaCustomDeck_GetCardShopRewards
  }
};

static const CustomDeckEntry *FindCustomDeckEntry(u8 spriteId, u8 locationId) {
  unsigned moduleIndex;

  for (moduleIndex = 0; moduleIndex < ARRAY_COUNT(sCustomDeckModules); moduleIndex++) {
    const CustomDeckModule *module = &sCustomDeckModules[moduleIndex];
    const CustomDeckEntry *entries;
    unsigned entryCount;
    unsigned entryIndex;

    entries = module->getCardShopEntries(&entryCount);
    for (entryIndex = 0; entryIndex < entryCount; entryIndex++) {
      if (entries[entryIndex].spriteId == spriteId && entries[entryIndex].locationId == locationId)
        return &entries[entryIndex];
    }
  }

  return NULL;
}

static const CustomDuelRewardEntry *FindCustomDuelRewardEntry(u8 spriteId, u8 locationId) {
  unsigned moduleIndex;

  for (moduleIndex = 0; moduleIndex < ARRAY_COUNT(sCustomDeckModules); moduleIndex++) {
    const CustomDeckModule *module = &sCustomDeckModules[moduleIndex];
    const CustomDuelRewardEntry *entries;
    unsigned entryCount;
    unsigned entryIndex;

    entries = module->getCardShopRewards(&entryCount);
    if (entries == NULL)
      continue;
    for (entryIndex = 0; entryIndex < entryCount; entryIndex++) {
      if (entries[entryIndex].spriteId == spriteId && entries[entryIndex].locationId == locationId)
        return &entries[entryIndex];
    }
  }

  return NULL;
}

u8 CustomDecks_IsEnabled(void) {
  return MOD_ON(CUSTOM_DECKS);
}

const u16 *CustomDecks_GetNewGameDeck(void) {
  unsigned i;

  for (i = 0; i < ARRAY_COUNT(sCustomDeckModules); i++) {
    const u16 *deck = sCustomDeckModules[i].getNewGameDeck();

    if (deck != NULL)
      return deck;
  }

  return NULL;
}

u8 CustomDecks_ShouldUseCardShopDuel(u8 spriteId, u8 locationId) {
  return FindCustomDeckEntry(spriteId, locationId) != NULL;
}

const CustomDuelRewardEntry *CustomDecks_FindCardShopDuelRewardEntry(u8 spriteId, u8 locationId) {
  if (!CustomDecks_IsEnabled())
    return NULL;
  return FindCustomDuelRewardEntry(spriteId, locationId);
}

void CustomDecks_SetPendingCardShopDuel(u8 spriteId, u8 locationId) {
  gPendingCardShopDuel.spriteId = spriteId;
  gPendingCardShopDuel.locationId = locationId;
  gPendingCardShopDuel.isActive = FindCustomDeckEntry(spriteId, locationId) != NULL;
}

const u16 *CustomDecks_GetPendingCardShopDuelDeck(void) {
  const CustomDeckEntry *entry;

  if (!gPendingCardShopDuel.isActive)
    return NULL;

  entry = FindCustomDeckEntry(gPendingCardShopDuel.spriteId, gPendingCardShopDuel.locationId);
  if (entry == NULL)
    return NULL;
  return entry->deck;
}

const CustomDuelRewardEntry *CustomDecks_GetPendingCardShopDuelRewardEntry(void) {
  const CustomDuelRewardEntry *entry;

  if (!gPendingCardShopDuel.isActive)
    return NULL;

  entry = FindCustomDuelRewardEntry(gPendingCardShopDuel.spriteId, gPendingCardShopDuel.locationId);
  if (entry == NULL)
    return NULL;
  return entry;
}

void CustomDecks_ClearPendingCardShopDuel(void) {
  gPendingCardShopDuel.isActive = 0;
}

u8 CustomDecks_IsPendingCardShopDuel(void) {
  return gPendingCardShopDuel.isActive;
}

const u8 *CustomDecks_BuildCardShopDuelText(u8 *buffer, unsigned bufferSize, u8 spriteId, u8 locationId) {
  const CustomDeckEntry *entry = FindCustomDeckEntry(spriteId, locationId);
  const u8 *body;
  unsigned i;
  unsigned prefixLen = ARRAY_COUNT(sCardShopDuelPrefix);

  if (entry == NULL || bufferSize == 0)
    return NULL;

  if (bufferSize <= prefixLen + 8)
    return NULL;

  for (i = 0; i < prefixLen; i++)
    buffer[i] = sCardShopDuelPrefix[i];
  buffer[2] = entry->portraitId;
  i = prefixLen;
  body = entry->dialogueBody;

  buffer[i++] = 0x24;
  buffer[i++] = 0x30;
  while (*body != 0 && i < bufferSize - 6)
    buffer[i++] = *body++;
  buffer[i++] = 0x24;
  buffer[i++] = 0x36;

  buffer[i++] = 0x40;
  buffer[i++] = '0';
  buffer[i++] = entry->duelistId;
  buffer[i] = 0;
  return buffer;
}

struct Script CustomDecks_BuildCardShopDuelScript(u8 *buffer, unsigned bufferSize, u8 spriteId, u8 locationId, const struct Script *fallbackScript) {
  struct Script script;

  script.start = (u8 *)CustomDecks_BuildCardShopDuelText(buffer, bufferSize, spriteId, locationId);
  script.scriptFlagClear = fallbackScript->scriptFlagClear;
  script.scriptFlagSet = fallbackScript->scriptFlagSet;
  return script;
}

#endif
