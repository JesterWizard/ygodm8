#include "global.h"
#include "effect_skeleton.h"

/* PG30 timed grants (SK_TIMED_GRANT, Charm of Shabti): a RULE mask (CANNOT_BE_DESTROYED_BY_BATTLE) that a duelist's face-up monsters
 * matching one filter have until the turn boundary (the End Phase of the turn it was set in; EffectTimedLocks_OnTurnBoundary clears
 * it, as it clears the timed locks). Per fixed duelist: gEffectTimedGrantRules[duelist] (0 = none) and the filter index
 * gEffectTimedGrantFilter[duelist] (sEffectFilters). Stored in EWRAM (asm/ram_map_ewram.s) and AI-backed (ai_sim_effect_backup.c).
 *
 * The filter is per duelist: a second grant in the same turn (a second Charm) ORs its mask in and takes its filter. Charm of Shabti's
 * filter is the same for every copy, so the two agree. */

u64 gEffectTimedGrantRules[2];
u16 gEffectTimedGrantFilter[2];

void EffectTimedGrant_Set(u8 fixedDuelist, u64 rules, u16 filter)
{
  if (fixedDuelist > DUEL_OPPONENT || rules == 0)
    return;
  gEffectTimedGrantRules[fixedDuelist] |= rules;
  gEffectTimedGrantFilter[fixedDuelist] = filter;
}

/* TRUE when the face-up monster in zone is its duelist's and that duelist has a grant of rule whose filter matches it. */
u8 EffectTimedGrant_ZoneHasRule(const struct DuelCard *zone, u64 rule)
{
  u8 monsterRow;
  u8 monsterCol;
  u8 duelist;

  if (zone == NULL || zone->id == CARD_NONE || !EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  if (!Duel_FindFixedMonsterZone((struct DuelCard *)zone, &monsterRow, &monsterCol))
    return FALSE;
  duelist = Duel_FixedDuelistForMonsterRow(monsterRow);
  if (duelist > DUEL_OPPONENT || (gEffectTimedGrantRules[duelist] & rule) == 0)
    return FALSE;
  return EffectFilter_MatchCardOwnedBy(gEffectTimedGrantFilter[duelist], zone->id, zone, zone->id);
}

void EffectTimedGrants_ResetAll(void)
{
  gEffectTimedGrantRules[DUEL_PLAYER] = 0;
  gEffectTimedGrantRules[DUEL_OPPONENT] = 0;
  gEffectTimedGrantFilter[DUEL_PLAYER] = 0;
  gEffectTimedGrantFilter[DUEL_OPPONENT] = 0;
}
