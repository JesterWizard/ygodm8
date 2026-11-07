#include "global.h"
#include "common-chax.h"
#include "archlord_kristya.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "dynamic_equip.h"
#include "expanded_graveyard.h"
#include "gladiator_beast_battled.h"
#include "monster_effect_usage.h"

void UpdateDuelGfxExceptField(void);

static const char sGladiatorBeastName[] APPEND_RODATA = "Gladiator Beast";

static u8 FixedDuelistForZone(struct DuelCard *zone)
{
  u8 fixed = GetDuelistForZone(zone);

  if (fixed <= DUEL_OPPONENT)
    return fixed;
  return WhoseTurn();
}

static u8 TurnDuelistForFixed(u8 fixedDuelist)
{
  return gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[fixedDuelist]
             ? ACTIVE_DUELIST
             : INACTIVE_DUELIST;
}

static u8 IsGladiatorBeastMonster(u16 cardId)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  return Duel_CardNameContains(cardId, sGladiatorBeastName);
}

static void TryDariusSsGbFromGy(struct DuelCard *self)
{
  u8 fixed = FixedDuelistForZone(self);
  u8 turn = TurnDuelistForFixed(fixed);
  u8 monRow = turn == ACTIVE_DUELIST ? ACTIVE_DUELIST_MONSTER_ROW
                                     : INACTIVE_DUELIST_MONSTER_ROW;
  struct DuelSummonOpts opts;
  u8 i;
  u16 cardId = CARD_NONE;
  u8 col;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return;
  if (FirstEmptyZoneInRow(gTurnZones[monRow]) < 0)
    return;

  opts = Duel_DefaultSpecialSummonOpts(TRUE);

  if (!GraveyardExpand_IsEnabled()) {
    cardId = gTurnDuelistBattleState[turn]->graveyard;
    if (!IsGladiatorBeastMonster(cardId) || cardId == GLADIATOR_BEAST_DARIUS)
      return;
    if (Duel_SpecialSummonFromGrave(turn, cardId, opts) != DUEL_ACTION_OK)
      return;
  } else {
    for (i = 0; i < GraveyardExpand_GetCount(fixed); i++) {
      u16 gyId = GraveyardExpand_GetCardAt(fixed, i);

      if (!IsGladiatorBeastMonster(gyId) || gyId == GLADIATOR_BEAST_DARIUS)
        continue;
      cardId = GraveyardExpand_RemoveAtFixed(fixed, i);
      GraveyardExpand_SyncLegacyTop(fixed);
      if (Duel_SpecialSummonMonsterId(turn, cardId, opts) != DUEL_ACTION_OK)
        return;
      break;
    }
    if (cardId == CARD_NONE)
      return;
  }

  Duel_ShowEffectTextTyped(GLADIATOR_BEAST_DARIUS, 8);
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gTurnZones[monRow][col];

    if (zone != NULL && zone->id == cardId) {
      zone->unk4 |= 0x80; /* effects negated stand-in */
      break;
    }
  }
  UpdateDuelGfxExceptField();
}

void GladiatorBeast_TryTagSummonTriggers(struct DuelCard *zone)
{
  if (zone == NULL || gHideEffectText)
    return;

  switch (zone->id) {
  case GLADIATOR_BEAST_DARIUS:
    TryDariusSsGbFromGy(zone);
    break;
  default:
    break;
  }
}
