#ifndef GUARD_GRAVEYARD_H
#define GUARD_GRAVEYARD_H

/*
 * The mods build keeps every monster in each graveyard. The retail field in
 * gDuel stays the top card, so card effects read it as before.
 * Duelists are the fixed ones: DUEL_PLAYER and DUEL_OPPONENT.
 */
void ResetGraveyards(void);
/* zone is one of the two gDuel graveyard fields. */
void AddToGraveyardHistory(const u16 *zone, u16 card);
/* Drops the top card and returns the one under it, or CARD_NONE. */
u16 PopGraveyardHistory(u8 duelist);
/* Around the AI's trial runs, which put gDuel back the same way. */
void SaveGraveyardHistory(void);
void RestoreGraveyardHistory(void);
/* FALSE if that graveyard is empty; otherwise lists it until B. */
bool8 ShowGraveyard(u8 duelist);

#endif
