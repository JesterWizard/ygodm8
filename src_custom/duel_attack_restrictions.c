#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_attack_restrictions.h"
#include "effect_battle_phase.h"
#include "duel_helpers.h"
#include "effect.h"
#include "expanded_card_hand.h"
#include "level_limit_area_b.h"
#include "effect_global_rules.h"
#include "wall_of_revealing_light.h"
#include "morphtronic_bind.h"
#include "cannot_attack_this_turn.h"
#include "destiny_hero_doom_lord.h"
#include "morphtronic_magnen_bar.h"
#include "spell_effects.h"
#include "effect_skeleton.h"

void Duel_ResetAttackRestrictions(void)
{
  gDuelAttackRestrictionsActive = 0;
}

void Duel_RefreshAttackRestrictions(void)
{
  u8 flags = 0;

  if (gTurnDuelistBattleState[ACTIVE_DUELIST]->sorlTurns)
    flags |= DUEL_ATTACK_RESTRICT_SORL;

  if (IsLevelLimitAreaBActiveOnField())
    flags |= DUEL_ATTACK_RESTRICT_LEVEL_LIMIT_AREA_B;

  if (Effect_GlobalRuleActive(EFFECT_RULE_NO_ATTACK_ON_SUMMON_TURN))
    flags |= DUEL_ATTACK_RESTRICT_NO_ATTACK_ON_SUMMON_TURN;

  if (IsWallOfRevealingLightActiveOnField())
    flags |= DUEL_ATTACK_RESTRICT_WALL_OF_REVEALING_LIGHT;
  else
    WallOfRevealingLight_ClearThreshold();

  gDuelAttackRestrictionsActive = flags;
}

u8 SphereMode_CanDeclareAttack(const struct DuelCard *zone);

/* ATTACK_ONLY_IF_ALONE: TRUE when the zone's controller has no other card on its side of the field (the zone's own
 * monster row and backrow are the only cards) and an empty hand. */
static u8 ControllerHasOnlyThisMonsterAndEmptyHand(const struct DuelCard *zone)
{
  u8 fixedRow;
  u8 col;
  u8 duelist;
  u8 backrow;
  u8 i;

  if (!Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &col))
    return FALSE;
  if (Duel_CountMonstersOnFixedRow(fixedRow) != 1)
    return FALSE;

  duelist = Duel_FixedDuelistForMonsterRow(fixedRow);
  backrow = duelist == DUEL_PLAYER ? PLAYER_BACKROW : OPPONENT_BACKROW;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gFixedZones[backrow][i] != NULL && gFixedZones[backrow][i]->id != CARD_NONE)
      return FALSE;
  }

  return ExpandedHand_Count(duelist) == 0;
}

/* PG40 (Magical Scientist): TRUE when the monster's opponent has no monster, so its attack would be a direct attack. */
static u8 OpponentMonsterRowEmptyFor(const struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;
  u8 oppRow;

  if (!Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &fixedCol))
    return FALSE;
  oppRow = fixedRow == PLAYER_MONSTER_ROW ? OPPONENT_MONSTER_ROW : PLAYER_MONSTER_ROW;
  for (fixedCol = 0; fixedCol < MAX_ZONES_IN_ROW; fixedCol++) {
    if (gFixedZones[oppRow][fixedCol] != NULL && gFixedZones[oppRow][fixedCol]->id != CARD_NONE)
      return FALSE;
  }
  return TRUE;
}

u8 Duel_CanMonsterDeclareAttackWithCachedRestrictions(const struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;

  /* SK_END_BATTLE_PHASE (Negate Attack): the turn duelist's Battle Phase has ended, so no attack is declared this turn. */
  if (EffectBattlePhase_HasEnded())
    return FALSE;

  if (Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &fixedCol)
      && MysticMine_LocksFixedDuelist(Duel_FixedDuelistForMonsterRow(fixedRow)))
    return FALSE;

  if (!SphereMode_CanDeclareAttack(zone))
    return FALSE;

  if (!DestinyHeroDoomLord_CanDeclareAttack(zone))
    return FALSE;

  if (!CannotAttackThisTurn_CanDeclareAttack(zone))
    return FALSE;

  if (!MorphtronicMagnenBar_CanDeclareAttack(zone))
    return FALSE;

  if (Effect_ZoneHasRule(zone, EFFECT_RULE_CANNOT_ATTACK))
    return FALSE;

  /* PG40 (Magical Scientist): a monster recorded for the End Phase return cannot attack the opponent directly (a monster attack is
   * still allowed when the opponent has a monster). */
  if (EffectSkeleton_EndPhaseReturnHolds(zone) && OpponentMonsterRowEmptyFor(zone))
    return FALSE;

  if (Effect_ZoneHasRule(zone, EFFECT_RULE_ATTACK_ONLY_IF_ALONE)
      && !ControllerHasOnlyThisMonsterAndEmptyHand(zone))
    return FALSE;

  if (gDuelAttackRestrictionsActive == 0)
    return TRUE;

  if (gDuelAttackRestrictionsActive & DUEL_ATTACK_RESTRICT_SORL)
    return FALSE;

  if ((gDuelAttackRestrictionsActive & DUEL_ATTACK_RESTRICT_LEVEL_LIMIT_AREA_B)
      && !LevelLimitAreaB_CanMonsterAttack(zone))
    return FALSE;

  if ((gDuelAttackRestrictionsActive & DUEL_ATTACK_RESTRICT_NO_ATTACK_ON_SUMMON_TURN)
      && !NoAttackOnSummonTurn_CanMonsterAttack(zone))
    return FALSE;

  if ((gDuelAttackRestrictionsActive & DUEL_ATTACK_RESTRICT_WALL_OF_REVEALING_LIGHT)
      && !WallOfRevealingLight_CanMonsterAttack(zone))
    return FALSE;

  if (MorphtronicBind_BlocksAttack(zone))
    return FALSE;

  return TRUE;
}

u8 Duel_CanMonsterDeclareAttack(const struct DuelCard *zone)
{
  Duel_RefreshAttackRestrictions();
  return Duel_CanMonsterDeclareAttackWithCachedRestrictions(zone);
}

#if defined(DUEL_HELPERS_SELF_CHECK)
void DuelAttackRestrictions_SelfCheck(void)
{
  u8 saved = gDuelAttackRestrictionsActive;

  Duel_ResetAttackRestrictions();
  if (gDuelAttackRestrictionsActive != 0)
    __builtin_trap();

  gDuelAttackRestrictionsActive = DUEL_ATTACK_RESTRICT_SORL;
  if (!(gDuelAttackRestrictionsActive & DUEL_ATTACK_RESTRICT_SORL))
    __builtin_trap();

  gDuelAttackRestrictionsActive = saved;
}
#endif
