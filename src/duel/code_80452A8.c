#include "global.h"
#include "mods.h"
#include "graveyard.h"

void InitDuelBoardAndLifePoints (void);
void SetWhoseTurnToPlayer (void);
void InitBoard (void);


void StartDuelAsPlayer (void) {
  InitDuelBoardAndLifePoints();
}

void InitDuelBoardAndLifePoints (void) {
  SetWhoseTurnToPlayer();
  InitBoard();
  InitDuelLifePoints();
}

void SetDuelTypeToIngameNormal (void) {
  gDuelType = DUEL_TYPE_INGAME;
}

void SetDuelType (u8 duelType) {
  gDuelType = duelType;
}

u16 GetGraveCardAndClearGrave2 (u8 turn) {
  u16 card = gDuel.duelistbattleState[turn].graveyard;
#if MOD_EXPANDED_GRAVEYARD
  gDuel.duelistbattleState[turn].graveyard = PopGraveyardHistory(turn);
#else
  gDuel.duelistbattleState[turn].graveyard = CARD_NONE;
#endif
  return card;
}

void PlaceMonsterCardInZone (u16 *zone, u16 card) {
  if (GetTypeGroup(card) == TYPE_GROUP_MONSTER) {
    *zone = card;
#if MOD_EXPANDED_GRAVEYARD
    AddToGraveyardHistory(zone, card);
#endif
  }
}

void ClearZoneAndSendMonToGraveyard2 (struct DuelCard *zone, u8 turn) {
  PlaceMonsterCardInZone(&gDuel.duelistbattleState[turn].graveyard, zone->id);
  ClearZone(zone);
}

void ClearZoneAndSendMonToGraveyard (struct DuelCard *zone, u8 turn) {
  PlaceMonsterCardInZone(&gTurnDuelistBattleState[turn]->graveyard, zone->id);
  ClearZone(zone);
}

u16 GetGraveCardAndClearGrave (u8 turn) {
  u16 card = gTurnDuelistBattleState[turn]->graveyard;
#if MOD_EXPANDED_GRAVEYARD
  gTurnDuelistBattleState[turn]->graveyard =
      PopGraveyardHistory(gTurnDuelistBattleState[turn] - gDuel.duelistbattleState);
#else
  gTurnDuelistBattleState[turn]->graveyard = CARD_NONE;
#endif
  return card;
}
