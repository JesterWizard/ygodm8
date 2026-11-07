#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect_hand_level_delta.h"
#include "six_card_hand.h"

/* PG33 Cost Down (SK_LEVEL_DELTA_HAND_TURN). Replaces the legacy spell_effects/cost_down.c and include/cost_down.h. The state is
 * gHandLevelDeltaTurn[fixed duelist] (0 = none). The hand reads are the legacy ones: the cards in the slots of the duelist's hand. */

static u8 IsMonsterCardId(u16 cardId)
{
  if (cardId >= NUM_TOTAL_CARDS)
    return FALSE;

  return gCardData_NEW[cardId].type < TYPE_SPELL;
}

static u8 IsCardInDeltaHandSlot(u8 fixedDuelist, u8 handSlot, u16 cardId)
{
  struct DuelCard *zone;
  u8 maxSlot = ExpandedHand_MaxSlots() - 1;

  if (handSlot > maxSlot || cardId == CARD_NONE)
    return FALSE;

  if (fixedDuelist == DUEL_PLAYER)
    zone = SixCardHand_GetPlayerHandZone(handSlot);
  else
    zone = SixCardHand_GetFixed(fixedDuelist, handSlot);

  return zone != NULL && zone->id == cardId;
}

static u8 MaxHandLevelDelta(void)
{
  u8 i;
  u8 best = 0;

  for (i = 0; i < HAND_LEVEL_DELTA_MAX_DUELISTS; i++) {
    if (gHandLevelDeltaTurn[i] > best)
      best = gHandLevelDeltaTurn[i];
  }

  return best;
}

void HandLevelDelta_SetForDuelist(u8 fixedDuelist, u8 amount)
{
  if (fixedDuelist >= HAND_LEVEL_DELTA_MAX_DUELISTS)
    return;

  gHandLevelDeltaTurn[fixedDuelist] = amount;
}

void HandLevelDelta_ClearTurn(void)
{
  u8 i;

  for (i = 0; i < HAND_LEVEL_DELTA_MAX_DUELISTS; i++)
    gHandLevelDeltaTurn[i] = 0;
}

u8 HandLevelDelta_IsActive(void)
{
  return MaxHandLevelDelta() != 0;
}

u8 GetHandLevelDeltaAdjustedLevel(u16 cardId, u8 baseLevel)
{
  u8 amount;

  if (cardId < NUM_TOTAL_CARDS)
    baseLevel = gCardData_NEW[cardId].level;

  amount = MaxHandLevelDelta();
  if (amount == 0 || !IsMonsterCardId(cardId))
    return baseLevel;

  if (baseLevel <= amount)
    return 1;

  return baseLevel - amount;
}

u8 ShouldApplyHandLevelDeltaForTribute(u16 cardId)
{
  u8 i;
  u8 maxSlot;
  u8 slot;

  if (!HandLevelDelta_IsActive() || !IsMonsterCardId(cardId))
    return FALSE;

  maxSlot = ExpandedHand_MaxSlots() - 1;
  for (i = 0; i < HAND_LEVEL_DELTA_MAX_DUELISTS; i++) {
    if (gHandLevelDeltaTurn[i] == 0)
      continue;
    for (slot = 0; slot <= maxSlot; slot++) {
      if (IsCardInDeltaHandSlot(i, slot, cardId))
        return TRUE;
    }
  }

  return FALSE;
}

u8 ShouldApplyHandLevelDeltaForHandSlot(u8 handSlot, u16 cardId)
{
  u8 i;

  if (!HandLevelDelta_IsActive() || !IsMonsterCardId(cardId))
    return FALSE;

  for (i = 0; i < HAND_LEVEL_DELTA_MAX_DUELISTS; i++) {
    if (gHandLevelDeltaTurn[i] != 0 && IsCardInDeltaHandSlot(i, handSlot, cardId))
      return TRUE;
  }

  return FALSE;
}
