#include "global.h"
#include "common-chax.h"
#include "archlord_kristya.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "six_card_hand.h"

void UpdateDuelGfxExceptField(void);
void CheckWinConditionExodia(unsigned char);
void TryActivatingPermanentEffects(void);

static const char sMorphtronicName[] APPEND_RODATA = "Morphtronic";

static u8 IsMorphtronicMonster(u16 cardId)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  return Duel_CardNameContains(cardId, sMorphtronicName);
}

static s8 FindOtherMorphtronicHandZone(u8 exceptZone)
{
  u8 i;
  u8 max = IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW;

  for (i = 0; i < max; i++) {
    if (i == exceptZone)
      continue;

    if (IsMorphtronicMonster(
            SixCardHand_ZoneAtHandRow(gTurnHands[ACTIVE_DUELIST], i)->id))
      return (s8)i;
  }

  return -1;
}

u8 CanSpecialSummonMorphtronicScannenFromHand(u8 handZone)
{
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];

  if (handZone >= (IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW))
    return FALSE;

  if (SixCardHand_ZoneAtHandRow(handRow, handZone)->id != MORPHTRONIC_SCANNEN)
    return FALSE;

  if (FindOtherMorphtronicHandZone(handZone) < 0)
    return FALSE;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return FALSE;

  return FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) >= 0;
}

u8 TrySpecialSummonMorphtronicScannenFromHand(u8 handZone)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);
  s8 banishZone;

  if (!CanSpecialSummonMorphtronicScannenFromHand(handZone))
    return FALSE;

  Duel_ShowEffectTextTyped(MORPHTRONIC_SCANNEN, 2);

  if (IsDuelOver() == TRUE)
    return TRUE;

  banishZone = FindOtherMorphtronicHandZone(handZone);
  if (banishZone < 0)
    return FALSE;

  if (Duel_BanishZone(SixCardHand_ZoneAtHandRow(gTurnHands[ACTIVE_DUELIST], (u8)banishZone),
                      TRUE)
      == DUEL_ACTION_DUEL_OVER)
    return TRUE;

  if (IsDuelOver() == TRUE)
    return TRUE;

  if (Duel_SpecialSummonFromHandZone(ACTIVE_DUELIST, handZone, opts) != DUEL_ACTION_OK)
    return FALSE;

  UpdateDuelGfxExceptField();
  CheckWinConditionExodia(WhoseTurn());
  if (IsDuelOver() != TRUE)
    TryActivatingPermanentEffects();
  return TRUE;
}

#if !defined(__GNUC__)
u8 CanSpecialSummonMorphtronicScannenFromHand(u8 handZone);
u8 TrySpecialSummonMorphtronicScannenFromHand(u8 handZone);
#endif
