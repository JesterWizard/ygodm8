#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "card.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "deck_menu.h"
#include "duel.h"
#include "graveyard.h"

#if MOD_EXPANDED_GRAVEYARD

#define GRAVEYARD_SIZE 40

struct Graveyards {
  u16 cards[2][GRAVEYARD_SIZE];
  u8 count[2];
};

extern struct Graveyards gGraveyards;
extern struct Graveyards gGraveyardsSaved;

void InitDeckData(void);
void InitTrunkData(void);
void ClearGraphicsBuffers(void);
void LoadVRAM(void);
void LoadOam(void);
void LoadPalettes(void);
void DisableDisplay(void);

void ResetGraveyards(void) {
  gGraveyards.count[DUEL_PLAYER] = 0;
  gGraveyards.count[DUEL_OPPONENT] = 0;
}

void AddToGraveyardHistory(const u16 *zone, u16 card) {
  u32 duelist = zone == &gDuel.duelistbattleState[DUEL_PLAYER].graveyard ? DUEL_PLAYER : DUEL_OPPONENT;
  u32 i;

  if (gGraveyards.count[duelist] == GRAVEYARD_SIZE) {
    for (i = 1; i < GRAVEYARD_SIZE; i++)
      gGraveyards.cards[duelist][i - 1] = gGraveyards.cards[duelist][i];
    gGraveyards.count[duelist]--;
  }
  gGraveyards.cards[duelist][gGraveyards.count[duelist]++] = card;
}

u16 PopGraveyardHistory(u8 duelist) {
  if (!MOD_ON(EXPANDED_GRAVEYARD))
    gGraveyards.count[duelist] = 0;
  if (gGraveyards.count[duelist] != 0)
    gGraveyards.count[duelist]--;
  if (gGraveyards.count[duelist] == 0)
    return CARD_NONE;
  return gGraveyards.cards[duelist][gGraveyards.count[duelist] - 1];
}

void SaveGraveyardHistory(void) {
  gGraveyardsSaved = gGraveyards;
}

void RestoreGraveyardHistory(void) {
  gGraveyards = gGraveyardsSaved;
}

bool8 ShowGraveyard(u8 duelist) {
  u8 saved[sizeof(gDeckMenu)];
  u32 i;

  if (!MOD_ON(EXPANDED_GRAVEYARD) || gGraveyards.count[duelist] == 0)
    return FALSE;

  /* The list screen works on gDeckMenu, so the player's deck is set aside. */
  for (i = 0; i < sizeof(gDeckMenu); i++)
    saved[i] = ((u8 *)&gDeckMenu)[i];
  for (i = 0; i < GRAVEYARD_SIZE; i++)
    gDeckMenu.cards[i] = i < gGraveyards.count[duelist] ? gGraveyards.cards[duelist][i] : CARD_NONE;
  InitDeckData();

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  InitTrunkData();
  PlayMusic(SFX_SELECT);
  DisableDisplay();
  DeckMenuMainReadOnly();
  DisableDisplay();

  for (i = 0; i < sizeof(gDeckMenu); i++)
    ((u8 *)&gDeckMenu)[i] = saved[i];
  return TRUE;
}

#endif
