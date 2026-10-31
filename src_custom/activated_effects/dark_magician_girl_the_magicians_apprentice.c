#include "global.h"
#include "common-chax.h"
#include "archlord_kristya.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "dynamic_equip.h"
#include "six_card_hand.h"

void UpdateDuelGfxExceptField(void);

static u8 HandHasOtherCard(u8 selfHandZone)
{
  u8 i;
  u8 max = IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW;

  for (i = 0; i < max; i++) {
    if (i == selfHandZone)
      continue;

    if (SixCardHand_ZoneAtHandRow(gTurnHands[ACTIVE_DUELIST], i)->id != CARD_NONE)
      return TRUE;
  }

  return FALSE;
}

static u8 DiscardOtherCardExceptZone(u8 exceptZone)
{
  u8 i;
  u8 max = IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW;

  for (i = 0; i < max; i++) {
    struct DuelCard *slot;

    if (i == exceptZone)
      continue;

    slot = SixCardHand_ZoneAtHandRow(gTurnHands[ACTIVE_DUELIST], i);
    if (slot->id == CARD_NONE)
      continue;

    return Duel_DestroyZone(slot, ACTIVE_DUELIST, TRUE) != DUEL_ACTION_DUEL_OVER;
  }

  return FALSE;
}

u8 CanSpecialSummonDarkMagicianGirlTheMagiciansApprenticeAltFromHand(u8 handZone)
{
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];

  if (handZone >= (IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW))
    return FALSE;

  if (SixCardHand_ZoneAtHandRow(handRow, handZone)->id
      != DARK_MAGICIAN_GIRL_THE_MAGICIANS_APPRENTICE)
    return FALSE;

  if (!HandHasOtherCard(handZone))
    return FALSE;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return FALSE;

  return FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) >= 0;
}

u8 TrySpecialSummonDarkMagicianGirlTheMagiciansApprenticeAltFromHand(u8 handZone)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);

  if (!CanSpecialSummonDarkMagicianGirlTheMagiciansApprenticeAltFromHand(handZone))
    return FALSE;

  Duel_ShowEffectTextTyped(DARK_MAGICIAN_GIRL_THE_MAGICIANS_APPRENTICE, 2);

  if (IsDuelOver() == TRUE)
    return TRUE;

  if (!DiscardOtherCardExceptZone(handZone))
    return FALSE;

  if (IsDuelOver() == TRUE)
    return TRUE;

  /* Name=Dark Magician Girl via DarkMagicianGirlTheMagiciansApprentice_TreatsNameAsDarkMagicianGirl
   * + Duel_ZoneEffectCardId. */
  if (Duel_SpecialSummonFromHandZone(ACTIVE_DUELIST, handZone, opts) != DUEL_ACTION_OK)
    return FALSE;

  UpdateDuelGfxExceptField();
  return TRUE;
}

#if !defined(__GNUC__)
u8 CanSpecialSummonDarkMagicianGirlTheMagiciansApprenticeAltFromHand(u8 handZone);
u8 TrySpecialSummonDarkMagicianGirlTheMagiciansApprenticeAltFromHand(u8 handZone);
#endif
