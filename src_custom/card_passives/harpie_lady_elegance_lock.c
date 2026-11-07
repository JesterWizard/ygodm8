#include "global.h"
#include "common-chax.h"
#include "harpie_lady_elegance_lock.h"
#include "constants/card_enums.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"

extern u8 gWindOnlyLockTurnDuelist;
extern u8 gWindOnlyLockActive;

void HarpieLadyElegance_MarkWindOnlyLock(u8 turnDuelist)
{
  gWindOnlyLockTurnDuelist = turnDuelist;
  gWindOnlyLockActive = TRUE;
}

void HarpieLadyElegance_ClearOnTurnBoundary(void)
{
  gWindOnlyLockTurnDuelist = 0xFF;
  gWindOnlyLockActive = FALSE;
}

u8 HarpieLadyElegance_BlocksSpecialSummon(u8 turnDuelist, u16 cardId)
{
  if (!gWindOnlyLockActive || turnDuelist != gWindOnlyLockTurnDuelist)
    return FALSE;

  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  SetCardInfo(cardId);
  return gCardInfo.attribute != ATTRIBUTE_WIND;
}

#if !defined(__GNUC__)
void HarpieLadyEleganceLock_SelfCheck(void);
#endif

void HarpieLadyEleganceLock_SelfCheck(void)
{
  HarpieLadyElegance_MarkWindOnlyLock(ACTIVE_DUELIST);
  if (!HarpieLadyElegance_BlocksSpecialSummon(ACTIVE_DUELIST, BLUE_EYES_WHITE_DRAGON))
    return;
  if (!HarpieLadyElegance_BlocksSpecialSummon(INACTIVE_DUELIST, BLUE_EYES_WHITE_DRAGON))
    return;
  HarpieLadyElegance_ClearOnTurnBoundary();
  if (HarpieLadyElegance_BlocksSpecialSummon(ACTIVE_DUELIST, BLUE_EYES_WHITE_DRAGON))
    return;
}
