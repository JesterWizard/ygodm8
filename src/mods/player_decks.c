/*
 * Three decks. The one in use is the game's own deck (gDeckMenu.cards), so
 * duels and the retail save see it; the other two are kept here and saved by
 * extra_save.c.
 */
#include "global.h"
#include "mods.h"
#include "ui_mods.h"

#if MOD_MULTIPLE_DECKS

void InitDeckData(void);

const u8 gModDeckNames[MOD_DECK_COUNT][7] = {"Deck 1", "Deck 2", "Deck 3"};

void SelectPlayerDeck(u32 deck) {
  if (deck != gModActiveDeck && deck < MOD_DECK_COUNT) {
    CpuCopy16(gDeckMenu.cards, gModDecks[gModActiveDeck], sizeof(gModDecks[0]));
    CpuCopy16(gModDecks[deck], gDeckMenu.cards, sizeof(gModDecks[0]));
    gModActiveDeck = deck;
  }
  InitDeckData();
}

void ResetPlayerDecks(void) {
  CpuFill16(0, gModDecks, sizeof(gModDecks));
  gModActiveDeck = 0;
}

#endif
