#include "global.h"
#include "common-chax.h"
#include "archlord_kristya.h"
#include "constants/card_ids.h"
#include "constants/monster_effects.h"
#include "duel_helpers.h"
#include "monster_effect_usage.h"
#include "orichalcos_shunoros.h"
#include "six_card_hand.h"

void UpdateDuelGfxExceptField(void);

static u8 IsNormalMonsterId(u16 cardId)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  SetCardInfo(cardId);
  return gCardInfo.monsterEffect == MONSTER_EFFECT_NONE;
}

static u8 TurnDuelistForFixed(u8 fixedDuelist)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[fixedDuelist])
    return ACTIVE_DUELIST;
  return INACTIVE_DUELIST;
}

static u8 FindShunorosHandZone(u8 turnDuelist)
{
  u8 i;
  u8 max = IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW;

  for (i = 0; i < max; i++) {
    if (SixCardHand_ZoneAtHandRow(gTurnHands[turnDuelist], i)->id == ORICHALCOS_SHUNOROS)
      return i;
  }

  return 0xFF;
}

void TryOrichalcosShunorosSsAfterNormalMonsterBd(u8 fixedDuelist, u16 cardId)
{
  u8 handZone;
  u8 turnDuelist;

  if (!IsNormalMonsterId(cardId))
    return;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return;

  turnDuelist = TurnDuelistForFixed(fixedDuelist);
  if (FirstEmptyZoneInRow(gTurnZones[turnDuelist == ACTIVE_DUELIST
          ? ACTIVE_DUELIST_MONSTER_ROW
          : INACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return;

  handZone = FindShunorosHandZone(turnDuelist);
  if (handZone == 0xFF)
    return;

  TrySpecialSummonOrichalcosShunorosFromHand(handZone);
}

u8 CanSpecialSummonOrichalcosShunorosFromHand(u8 handZone)
{
  /* Hand SS only on Normal Monster battle destroy — TryOrichalcosShunorosSsAfterNormalMonsterBd. */
  (void)handZone;
  return FALSE;
}

u8 TrySpecialSummonOrichalcosShunorosFromHand(u8 handZone)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];
  u8 max = IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW;

  if (handZone >= max)
    return FALSE;

  if (SixCardHand_ZoneAtHandRow(handRow, handZone)->id != ORICHALCOS_SHUNOROS)
    return FALSE;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return FALSE;

  if (FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return FALSE;

  Duel_ShowEffectTextTyped(ORICHALCOS_SHUNOROS, 2);

  if (IsDuelOver() == TRUE)
    return TRUE;

  if (Duel_SpecialSummonFromHandZone(ACTIVE_DUELIST, handZone, opts) != DUEL_ACTION_OK)
    return FALSE;

  UpdateDuelGfxExceptField();
  return TRUE;
}

#if !defined(__GNUC__)
u8 CanSpecialSummonOrichalcosShunorosFromHand(u8 handZone);
u8 TrySpecialSummonOrichalcosShunorosFromHand(u8 handZone);
#endif
