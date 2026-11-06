#include "global.h"
#include "effect_once_per_duel.h"

/* PG31 / INF20: the once-per-Duel mark of a duelist for one script entry (see effect_once_per_duel.h). Fixed duelists only
 * (0 player, 1 opponent). */

static s16 EffectOncePerDuelFind(u16 key)
{
  u8 i;

  for (i = 0; i < gEffectOncePerDuelCount; i++) {
    if (gEffectOncePerDuelKeys[i] == key)
      return (s16)i;
  }
  return -1;
}

u8 EffectOncePerDuel_IsUsed(u16 key, u8 fixedDuelist)
{
  s16 slot;

  if (fixedDuelist > 1)
    return TRUE;
  slot = EffectOncePerDuelFind(key);
  if (slot < 0)
    return FALSE;
  return (gEffectOncePerDuelMask[slot] & (1 << fixedDuelist)) != 0;
}

void EffectOncePerDuel_MarkUsed(u16 key, u8 fixedDuelist)
{
  s16 slot;

  if (fixedDuelist > 1)
    return;
  slot = EffectOncePerDuelFind(key);
  if (slot < 0) {
    if (gEffectOncePerDuelCount >= EFFECT_ONCE_PER_DUEL_MAX)
      return;
    slot = gEffectOncePerDuelCount;
    gEffectOncePerDuelKeys[slot] = key;
    gEffectOncePerDuelMask[slot] = 0;
    gEffectOncePerDuelCount++;
  }
  gEffectOncePerDuelMask[slot] |= (u8)(1 << fixedDuelist);
}

/* Duel start (InitBoard__Replacement). */
void EffectOncePerDuel_ResetDuelState(void)
{
  u8 i;

  for (i = 0; i < EFFECT_ONCE_PER_DUEL_MAX; i++) {
    gEffectOncePerDuelKeys[i] = 0;
    gEffectOncePerDuelMask[i] = 0;
  }
  gEffectOncePerDuelCount = 0;
}
