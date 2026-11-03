#include "global.h"
#include "effect_skeleton.h"

/* PG21 timed rule locks (SK_TIMED_LOCK, Sasuke Samurai #2): global RULE locks (NO_SPELLS, NO_TRAPS) that hold until the turn
 * boundary, the End Phase of the turn they were set in. The locks are OR-ed into gEffectTimedRuleLocks (EWRAM, asm/ram_map_ewram.s)
 * and read by Effect_GlobalRuleLocks (effect.c), which every activation check uses. They apply to both duelists.
 *
 * The turn boundary (EffectEvent_OnTurnBoundary) clears them, as it clears the other until-end-of-turn tables, and duel start
 * clears them too (InitBoard). The AI batch simulation restores the table with the rest of the effect tables (ai_sim_effect_backup.c). */

u64 gEffectTimedRuleLocks;

void EffectTimedLocks_Add(u64 rules)
{
  gEffectTimedRuleLocks |= rules;
}

u8 EffectTimedLocks_Has(u64 rule)
{
  return (gEffectTimedRuleLocks & rule) != 0;
}

void EffectTimedLocks_OnTurnBoundary(void)
{
  gEffectTimedRuleLocks = 0;
  EffectTimedGrants_ResetAll();
}

void EffectTimedLocks_ResetAll(void)
{
  gEffectTimedRuleLocks = 0;
  EffectTimedGrants_ResetAll();
}
