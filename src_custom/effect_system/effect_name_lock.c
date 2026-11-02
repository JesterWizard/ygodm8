#include "global.h"
#include "duel.h"
#include "effect_name_lock.h"

/* Name lock state (see effect_name_lock.h). Index = fixed duelist. EWRAM in asm/ram_map_ewram.s. */
extern u16 gNameLockCardId[2];

void NameLock_Set(u8 fixedDuelist, u16 cardId)
{
  if (fixedDuelist > DUEL_OPPONENT)
    return;

  gNameLockCardId[fixedDuelist] = cardId;
}

u16 NameLock_LockedCardId(u8 fixedDuelist)
{
  if (fixedDuelist > DUEL_OPPONENT)
    return CARD_NONE;

  return gNameLockCardId[fixedDuelist];
}

u8 NameLock_IsLocked(u8 fixedDuelist, u16 cardId)
{
  if (cardId == CARD_NONE || fixedDuelist > DUEL_OPPONENT)
    return FALSE;

  return gNameLockCardId[fixedDuelist] == cardId;
}

void NameLock_OnTurnBoundary(void)
{
  gNameLockCardId[DUEL_PLAYER] = CARD_NONE;
  gNameLockCardId[DUEL_OPPONENT] = CARD_NONE;
}

void NameLock_ResetDuelState(void)
{
  gNameLockCardId[DUEL_PLAYER] = CARD_NONE;
  gNameLockCardId[DUEL_OPPONENT] = CARD_NONE;
}
