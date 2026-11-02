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
#include "harpie_lady_3.h"
#include "morphtronic_bind.h"
#include "cannot_attack_this_turn.h"
#include "destiny_hero_doom_lord.h"
#include "morphtronic_magnen_bar.h"
#include "spell_effects.h"

void Duel_ResetAttackRestrictions(void)
{
  gDuelAttackRestrictionsActive = 0;
}

void Duel_RefreshAttackRestrictions(void)
{
  u8 flags = 0;
  u8 currentTurn;

  /* Decrement Harpie Lady 3 attack-lock turn counters once per turn change */
  currentTurn = WhoseTurn();
  if (currentTurn != gHarpieLady3LastProcessedTurn) {
    u8 i;
    for (i = 0; i < 10; i++) {
      if (gHarpieLady3RestrictTurns[i] > 0)
        gHarpieLady3RestrictTurns[i]--;
    }
    gHarpieLady3LastProcessedTurn = currentTurn;
  }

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

  /* Harpie Lady 3: check per-zone attack lock */
  {
    u8 fixedRow;
    u8 col;
    u8 offset;

    if (Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &col)) {
      offset = (fixedRow == 1) ? 5 : 0;
      if (gHarpieLady3RestrictTurns[offset + col] > 0)
        return FALSE;
    }
  }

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
