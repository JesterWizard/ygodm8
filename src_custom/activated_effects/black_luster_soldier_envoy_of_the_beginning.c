#include "global.h"
#include "common-chax.h"
#include "black_luster_soldier_envoy_of_the_beginning.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "expanded_graveyard.h"
#include "six_card_hand.h"

#define BLS_BANISH_INDEX_NONE 0xFF

static u8 FixedDuelistYouControl(void)
{
  return WhoseTurn() == DUEL_PLAYER ? DUEL_PLAYER : DUEL_OPPONENT;
}

static u8 GraveyardMonsterHasAttribute(u16 cardId, u16 attribute)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  SetCardInfo(cardId);
  return gCardInfo.attribute == attribute;
}

static u8 FindGraveyardMonsterByAttribute(u8 fixedDuelist, u16 attribute, u8 skipIndex,
                                          u8 *outIndex)
{
  u8 i;
  u8 count;

  if (!GraveyardExpand_IsEnabled()) {
    u16 cardId = gDuel.duelistbattleState[fixedDuelist].graveyard;

    if (!GraveyardMonsterHasAttribute(cardId, attribute))
      return FALSE;

    *outIndex = 0;
    return TRUE;
  }

  count = GraveyardExpand_GetCount(fixedDuelist);
  for (i = 0; i < count; i++) {
    u16 cardId;

    if (skipIndex != BLS_BANISH_INDEX_NONE && i == skipIndex)
      continue;

    cardId = GraveyardExpand_GetCardAt(fixedDuelist, i);
    if (!GraveyardMonsterHasAttribute(cardId, attribute))
      continue;

    *outIndex = i;
    return TRUE;
  }

  return FALSE;
}

static u8 GraveyardHasLightAndDarkMonsters(u8 fixedDuelist)
{
  u8 lightIndex;
  u8 darkIndex;

  if (!FindGraveyardMonsterByAttribute(fixedDuelist, ATTRIBUTE_LIGHT, BLS_BANISH_INDEX_NONE,
                                      &lightIndex))
    return FALSE;

  return FindGraveyardMonsterByAttribute(fixedDuelist, ATTRIBUTE_SHADOW, lightIndex, &darkIndex);
}

static void BanishGraveyardCardAt(u8 fixedDuelist, u8 index)
{
  Duel_BanishGraveyardAtFixed(fixedDuelist, index);
  GraveyardExpand_RefreshDisplay();
}

static u8 BanishLightAndDarkFromGraveyard(u8 fixedDuelist)
{
  u8 lightIndex;
  u8 darkIndex;

  if (!FindGraveyardMonsterByAttribute(fixedDuelist, ATTRIBUTE_LIGHT, BLS_BANISH_INDEX_NONE,
                                      &lightIndex))
    return FALSE;

  if (!FindGraveyardMonsterByAttribute(fixedDuelist, ATTRIBUTE_SHADOW, lightIndex, &darkIndex))
    return FALSE;

  if (lightIndex > darkIndex) {
    BanishGraveyardCardAt(fixedDuelist, lightIndex);
    BanishGraveyardCardAt(fixedDuelist, darkIndex);
  } else {
    BanishGraveyardCardAt(fixedDuelist, darkIndex);
    BanishGraveyardCardAt(fixedDuelist, lightIndex);
  }

  return TRUE;
}

u8 CanSpecialSummonBlackLusterSoldierEnvoyOfTheBeginningFromHand(u8 handZone)
{
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];
  u8 fixedDuelist = FixedDuelistYouControl();

  if (handZone >= (IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW))
    return FALSE;

  if (SixCardHand_ZoneAtHandRow(handRow, handZone)->id != BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING)
    return FALSE;

  if (FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return FALSE;

  return GraveyardHasLightAndDarkMonsters(fixedDuelist);
}

static void EnsureBlackLusterSoldierSummonedFaceUp(void)
{
  u8 col;
  struct DuelCard *zone;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][col];
    if (zone->id != BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING)
      continue;

    zone->isFaceUp = TRUE;
    zone->isDefending = FALSE;
    zone->isLocked = FALSE;
    UnlockCard(zone);
    Duel_NotifyMonsterZoneChanged(zone);
    return;
  }
}

u8 TrySpecialSummonBlackLusterSoldierEnvoyOfTheBeginningFromHand(u8 handZone)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);
  u8 fixedDuelist = FixedDuelistYouControl();

  if (!CanSpecialSummonBlackLusterSoldierEnvoyOfTheBeginningFromHand(handZone))
    return FALSE;

  if (!BanishLightAndDarkFromGraveyard(fixedDuelist))
    return FALSE;

  if (Duel_SpecialSummonFromHandZone(ACTIVE_DUELIST, handZone, opts) != DUEL_ACTION_OK)
    return FALSE;

  EnsureBlackLusterSoldierSummonedFaceUp();
  BlockTurnSummoning(ACTIVE_DUELIST);
  return TRUE;
}
