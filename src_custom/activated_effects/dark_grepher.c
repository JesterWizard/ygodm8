#include "global.h"
#include "common-chax.h"
#include "archlord_kristya.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "six_card_hand.h"

static u8 IsDarkMonster(u16 cardId)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  SetCardInfo(cardId);
  return gCardInfo.attribute == ATTRIBUTE_SHADOW;
}

static u8 IsLevel5PlusDarkMonster(u16 cardId)
{
  if (!IsDarkMonster(cardId))
    return FALSE;

  return gCardInfo.level >= 5;
}

static u8 IsGrepherHandCost(u16 cardId)
{
  return IsLevel5PlusDarkMonster(cardId) && cardId != DARK_GREPHER;
}

static u8 HandHasGrepherHandCost(void)
{
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (IsGrepherHandCost(gTurnHands[ACTIVE_DUELIST][i]->id))
      return TRUE;
  }

  return FALSE;
}

static s8 FindHandZoneWithId(u16 cardId)
{
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnHands[ACTIVE_DUELIST][i]->id == cardId)
      return (s8)i;
  }

  return -1;
}

u8 CanSpecialSummonDarkGrepherFromHand(u8 handZone)
{
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];

  if (handZone >= (IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW))
    return FALSE;

  if (SixCardHand_ZoneAtHandRow(handRow, handZone)->id != DARK_GREPHER)
    return FALSE;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return FALSE;

  if (FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return FALSE;

  return HandHasGrepherHandCost();
}

u8 TrySpecialSummonDarkGrepherFromHand(u8 handZone)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);
  s8 grepherZone;

  if (!CanSpecialSummonDarkGrepherFromHand(handZone))
    return FALSE;

  Duel_ShowEffectTextTyped(DARK_GREPHER, 2);

  if (IsDuelOver() == TRUE)
    return TRUE;

  if (Duel_DiscardFromHand(ACTIVE_DUELIST, 1, IsGrepherHandCost, TRUE) != DUEL_ACTION_OK)
    return FALSE;

  if (IsDuelOver() == TRUE)
    return TRUE;

  grepherZone = FindHandZoneWithId(DARK_GREPHER);
  if (grepherZone < 0)
    return FALSE;

  return Duel_SpecialSummonFromHandZone(ACTIVE_DUELIST, grepherZone, opts) == DUEL_ACTION_OK;
}
