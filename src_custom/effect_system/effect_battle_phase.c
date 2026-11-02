#include "global.h"
#include "duel.h"
#include "duel_helpers.h"
#include "duel_attack_restrictions.h"
#include "effect.h"
#include "effect_battle_phase.h"
#include "effect_global_rules.h"
#include "red_dragon_archfiend.h"

/* The turn duelist's Battle Phase ended flag (see effect_battle_phase.h). EWRAM in asm/ram_map_ewram.s. */
extern u8 gEffectBattlePhaseEnded;

void EffectBattlePhase_End(void)
{
  gEffectBattlePhaseEnded = TRUE;
}

u8 EffectBattlePhase_HasEnded(void)
{
  return gEffectBattlePhaseEnded != FALSE;
}

void EffectBattlePhase_ClearTurn(void)
{
  gEffectBattlePhaseEnded = FALSE;
}

u8 EffectBattlePhase_MustAttackCanAttack(const struct DuelCard *zone)
{
  u8 fixedRow;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (!Effect_ZoneHasRule(zone, EFFECT_RULE_MUST_ATTACK) || zone->isDefending)
    return FALSE;
  if (!Duel_FindFixedZone((struct DuelCard *)zone, &fixedRow, &col))
    return FALSE;
  if (fixedRow > PLAYER_BACKROW || (gMonstersDeclaredAttackThisTurn[fixedRow] & (1u << col)) != 0)
    return FALSE;
  return Duel_CanMonsterDeclareAttack(zone) && NoAttackOnSummonTurn_CanMonsterAttack(zone);
}

u8 EffectBattlePhase_MustAttackPending(void)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (EffectBattlePhase_MustAttackCanAttack(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][col]))
      return TRUE;
  }
  return FALSE;
}
