#include "global.h"
#include "common-chax.h"
#include "archlord_kristya.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "six_card_hand.h"

void UpdateDuelGfxExceptField(void);

static u8 IsForbiddenOneMonster(u16 cardId)
{
  return cardId == RIGHT_LEG_OF_THE_FORBIDDEN_ONE
      || cardId == LEFT_LEG_OF_THE_FORBIDDEN_ONE
      || cardId == RIGHT_ARM_OF_THE_FORBIDDEN_ONE
      || cardId == LEFT_ARM_OF_THE_FORBIDDEN_ONE
      || cardId == EXODIA_THE_FORBIDDEN_ONE;
}

static struct DuelCard *FindForbiddenOneTribute(void)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][col];

    if (zone != NULL && IsForbiddenOneMonster(zone->id))
      return zone;
  }

  return NULL;
}

u8 CanSpecialSummonTheLegendaryExodiaIncarnateFromHand(u8 handZone)
{
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];

  if (handZone >= (IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW))
    return FALSE;

  if (SixCardHand_ZoneAtHandRow(handRow, handZone)->id != THE_LEGENDARY_EXODIA_INCARNATE)
    return FALSE;

  if (FindForbiddenOneTribute() == NULL)
    return FALSE;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return FALSE;

  /* Tribute frees its zone for the SS. */
  return TRUE;
}

u8 TrySpecialSummonTheLegendaryExodiaIncarnateFromHand(u8 handZone)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);
  struct DuelCard *tribute;

  if (!CanSpecialSummonTheLegendaryExodiaIncarnateFromHand(handZone))
    return FALSE;

  Duel_ShowEffectTextTyped(THE_LEGENDARY_EXODIA_INCARNATE, 2);

  if (IsDuelOver() == TRUE)
    return TRUE;

  tribute = FindForbiddenOneTribute();
  if (tribute == NULL)
    return FALSE;

  if (Duel_DestroyZone(tribute, ACTIVE_DUELIST, FALSE) == DUEL_ACTION_DUEL_OVER)
    return TRUE;

  if (IsDuelOver() == TRUE)
    return TRUE;

  if (Duel_SpecialSummonFromHandZone(ACTIVE_DUELIST, handZone, opts) != DUEL_ACTION_OK)
    return FALSE;

  UpdateDuelGfxExceptField();
  return TRUE;
}

#if !defined(__GNUC__)
u8 CanSpecialSummonTheLegendaryExodiaIncarnateFromHand(u8 handZone);
u8 TrySpecialSummonTheLegendaryExodiaIncarnateFromHand(u8 handZone);
#endif
