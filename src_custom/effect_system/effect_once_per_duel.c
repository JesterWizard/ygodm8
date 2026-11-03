#include "global.h"
#include "effect_once_per_duel.h"

/* PG31: the once-per-Duel mark of a duelist (see effect_once_per_duel.h). Fixed duelists only (0 player, 1 opponent). */

u8 EffectOncePerDuel_IsUsed(u8 fixedDuelist)
{
  if (fixedDuelist > 1)
    return TRUE;
  return (gEffectOncePerDuelUsed & (1 << fixedDuelist)) != 0;
}

void EffectOncePerDuel_MarkUsed(u8 fixedDuelist)
{
  if (fixedDuelist > 1)
    return;
  gEffectOncePerDuelUsed |= (u8)(1 << fixedDuelist);
}

/* Duel start (InitBoard__Replacement). */
void EffectOncePerDuel_ResetDuelState(void)
{
  gEffectOncePerDuelUsed = 0;
}
