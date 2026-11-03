#include "global.h"
#include "effect_skeleton.h"

/* PG21 timed rule locks (SK_TIMED_LOCK, Sasuke Samurai #2): global RULE locks (NO_SPELLS, NO_TRAPS) that hold until the turn
 * boundary, the End Phase of the turn they were set in. The locks are OR-ed into gEffectTimedRuleLocks (EWRAM, asm/ram_map_ewram.s)
 * and read by Effect_GlobalRuleLocks (effect.c), which every activation check uses. They apply to both duelists.
 *
 * The turn boundary (EffectEvent_OnTurnBoundary) clears them, as it clears the other until-end-of-turn tables, and duel start
 * clears them too (InitBoard). The AI batch simulation restores the table with the rest of the effect tables (ai_sim_effect_backup.c). */

u64 gEffectTimedRuleLocks;
/* PG38 (Chaos Emperor Dragon - Envoy of the End): the timed locks of one duelist only, per fixed duelist (SK_TIMED_LOCK "who" SELF).
 * Same clearing as gEffectTimedRuleLocks; asm/ram_map_ewram.s holds it (AI-backed). */
u64 gEffectTimedSelfLocks[2];

void EffectTimedLocks_Add(u64 rules)
{
  gEffectTimedRuleLocks |= rules;
}

u8 EffectTimedLocks_Has(u64 rule)
{
  return (gEffectTimedRuleLocks & rule) != 0;
}

void EffectTimedLocks_AddFor(u8 fixedDuelist, u64 rules)
{
  if (fixedDuelist > DUEL_OPPONENT)
    return;
  gEffectTimedSelfLocks[fixedDuelist] |= rules;
}

/* TRUE if the fixed duelist's own timed lock holds the rule (the locks of the other duelist do not count). */
u8 EffectTimedLocks_HasFor(u8 fixedDuelist, u64 rule)
{
  if (fixedDuelist > DUEL_OPPONENT)
    return FALSE;
  return (gEffectTimedSelfLocks[fixedDuelist] & rule) != 0;
}

void EffectTimedLocks_OnTurnBoundary(void)
{
  gEffectTimedRuleLocks = 0;
  gEffectTimedSelfLocks[DUEL_PLAYER] = 0;
  gEffectTimedSelfLocks[DUEL_OPPONENT] = 0;
  EffectTimedGrants_ResetAll();
}

void EffectTimedLocks_ResetAll(void)
{
  gEffectTimedRuleLocks = 0;
  gEffectTimedSelfLocks[DUEL_PLAYER] = 0;
  gEffectTimedSelfLocks[DUEL_OPPONENT] = 0;
  EffectTimedGrants_ResetAll();
}
