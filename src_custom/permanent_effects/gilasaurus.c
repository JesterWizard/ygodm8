#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "six_card_hand.h"

extern const u8 gActivationDescription_Gilasaurus_Popup1[];

static void ShowGilasaurusActivationText(void)
{
  u8 hideEffectText = gHideEffectText;

  gHideEffectText = FALSE;
  ResetCardEffectTextData();
  gCardEffectTextData.cardId = GILASAURUS;
  PlayMusic(SFX_SPELL_ACTIVATION_START);
  sub_8041C94(
      (u8 *)gActivationDescription_Gilasaurus_Popup1,
      GILASAURUS,
      CARD_NONE,
      0,
      0);
  SetCardInfo(GILASAURUS);
  PlayMusic(SFX_SPELL_ACTIVATION_END);
  gHideEffectText = hideEffectText;
}

u8 CanSpecialSummonGilasaurusFromHand(u8 handZone)
{
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];

  if (handZone >= (IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW))
    return FALSE;

  if (SixCardHand_ZoneAtHandRow(handRow, handZone)->id != GILASAURUS)
    return FALSE;

  if (FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return FALSE;

  return TRUE;
}

u8 TrySpecialSummonGilasaurusFromHand(u8 handZone)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(FALSE);

  if (!CanSpecialSummonGilasaurusFromHand(handZone))
    return FALSE;

  ShowGilasaurusActivationText();

  /* PG38: the opponent's Graveyard Special Summon is the registry's ON_SUMMON row (summon_from HAND, decider OPP). */
  if (Duel_SpecialSummonFromHandZone(ACTIVE_DUELIST, handZone, opts) != DUEL_ACTION_OK)
    return FALSE;

  return TRUE;
}
