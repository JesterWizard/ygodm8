#include "global.h"
#include "common-chax.h"
#include "archlord_kristya.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "expanded_graveyard.h"
#include "removed_from_play.h"
#include "six_card_hand.h"

void UpdateDuelGfxExceptField(void);

static const char sTheAgentName[] APPEND_RODATA = "The Agent";

static u8 FixedDuelistForActive(void)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[DUEL_PLAYER])
    return DUEL_PLAYER;

  return DUEL_OPPONENT;
}

static u8 IsTheAgentMonster(u16 cardId)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  if (cardId == MASTER_HYPERION)
    return FALSE;

  return Duel_CardNameContains(cardId, sTheAgentName);
}

static u8 HasTheAgentAccessible(void)
{
  u8 fixedDuelist = FixedDuelistForActive();
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (IsTheAgentMonster(gTurnHands[ACTIVE_DUELIST][i]->id))
      return TRUE;
  }

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    struct DuelCard *zone = gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][i];

    if (zone != NULL && IsTheAgentMonster(zone->id))
      return TRUE;
  }

  if (!GraveyardExpand_IsEnabled())
    return IsTheAgentMonster(gDuel.duelistbattleState[fixedDuelist].graveyard);

  for (i = 0; i < GraveyardExpand_GetCount(fixedDuelist); i++) {
    if (IsTheAgentMonster(GraveyardExpand_GetCardAt(fixedDuelist, i)))
      return TRUE;
  }

  return FALSE;
}

static u8 BanishOneTheAgent(void)
{
  u8 fixedDuelist = FixedDuelistForActive();
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];

    if (IsTheAgentMonster(SixCardHand_ZoneAtHandRow(handRow, i)->id)) {
      if (Duel_BanishZone(SixCardHand_ZoneAtHandRow(handRow, i), TRUE) == DUEL_ACTION_DUEL_OVER)
        return FALSE;
      return TRUE;
    }
  }

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    struct DuelCard *zone = gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][i];

    if (zone != NULL && IsTheAgentMonster(zone->id)) {
      if (Duel_BanishZone(zone, TRUE) == DUEL_ACTION_DUEL_OVER)
        return FALSE;
      return TRUE;
    }
  }

  if (!GraveyardExpand_IsEnabled()) {
    if (IsTheAgentMonster(gDuel.duelistbattleState[fixedDuelist].graveyard)) {
      Duel_BanishGraveyardTopTurn(ACTIVE_DUELIST);
      return TRUE;
    }
    return FALSE;
  }

  for (i = 0; i < GraveyardExpand_GetCount(fixedDuelist); i++) {
    if (IsTheAgentMonster(GraveyardExpand_GetCardAt(fixedDuelist, i))) {
      u16 cardId = GraveyardExpand_RemoveAtFixed(fixedDuelist, i);

      GraveyardExpand_SyncLegacyTop(fixedDuelist);
      RemovedFromPlay_PushFixed(fixedDuelist, cardId);
      return TRUE;
    }
  }

  return FALSE;
}

u8 CanSpecialSummonMasterHyperionFromHand(u8 handZone)
{
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];

  if (handZone >= (IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW))
    return FALSE;

  if (SixCardHand_ZoneAtHandRow(handRow, handZone)->id != MASTER_HYPERION)
    return FALSE;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return FALSE;

  if (FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return FALSE;

  return HasTheAgentAccessible();
}

u8 TrySpecialSummonMasterHyperionFromHand(u8 handZone)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);

  if (!CanSpecialSummonMasterHyperionFromHand(handZone))
    return FALSE;

  Duel_ShowEffectTextTyped(MASTER_HYPERION, 2);

  if (IsDuelOver() == TRUE)
    return TRUE;

  if (!BanishOneTheAgent())
    return FALSE;

  if (IsDuelOver() == TRUE)
    return TRUE;

  if (Duel_SpecialSummonFromHandZone(ACTIVE_DUELIST, handZone, opts) != DUEL_ACTION_OK)
    return FALSE;

  UpdateDuelGfxExceptField();
  return TRUE;
}

#if !defined(__GNUC__)
u8 CanSpecialSummonMasterHyperionFromHand(u8 handZone);
u8 TrySpecialSummonMasterHyperionFromHand(u8 handZone);
#endif
