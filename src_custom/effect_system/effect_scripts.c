#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "duel.h"
#include "ai_sim.h"
#include "arcana_force_coin.h"
#include "duel_helpers.h"
#include "dynamic_equip.h"
#include "effect_conditions.h"
#include "effect_events.h"
#include "effect_ops.h"
#include "effect_optional.h"
#include "effect_scripts.h"
#include "effect_selectors.h"
#include "effect_skeleton.h"
#include "effect_system.h"
#include "effect.h"
#include "card.h"
#include "constants/spell_effects.h"

/* Filter table, step arrays + sEffectScripts[] from the JSON manifest. */
#include "../generated/effect_scripts_table.inc"

const struct EffectFilter *EffectFilter_Get(u16 index)
{
  if (index < ARRAY_COUNT(sEffectFilters))
    return &sEffectFilters[index];
  return NULL;
}

/* SK_BIND / SK_EQUIP keep a 64-bit RULE mask in sEffectStepRuleMasks; the step's s0 is its index (s0 is only 32 bits). */
u64 EffectStep_RuleMask(const struct EffectScriptStep *step)
{
  if (step->s0 < 0 || step->s0 >= ARRAY_COUNT(sEffectStepRuleMasks))
    return 0;
  return sEffectStepRuleMasks[step->s0];
}

/* The ids of an id set are sorted (the generator sorts them), so a binary search finds one. */
u8 EffectIdSet_Contains(u8 setIndex, u16 cardId)
{
  const struct EffectIdSet *set;
  u16 lo;
  u16 hi;

  if (setIndex == 0 || setIndex >= ARRAY_COUNT(sEffectIdSets) || cardId == CARD_NONE)
    return FALSE;
  set = &sEffectIdSets[setIndex];
  lo = 0;
  hi = set->count;
  while (lo < hi) {
    u16 mid = (u16)((lo + hi) / 2);
    u16 id = set->ids[mid];

    if (id == cardId)
      return TRUE;
    if (id < cardId)
      lo = (u16)(mid + 1);
    else
      hi = mid;
  }
  return FALSE;
}

const struct EffectScript *EffectScript_Find(u16 cardId, u8 kind)
{
  u8 i;

  for (i = 0; i < ARRAY_COUNT(sEffectScripts); i++) {
    if (sEffectScripts[i].cardId == cardId && sEffectScripts[i].kind == kind)
      return &sEffectScripts[i];
  }

  return NULL;
}

const struct EffectScript *EffectScript_FindAny(u16 cardId)
{
  u8 i;

  for (i = 0; i < ARRAY_COUNT(sEffectScripts); i++) {
    if (sEffectScripts[i].cardId == cardId)
      return &sEffectScripts[i];
  }

  return NULL;
}

const struct EffectScript *EffectScript_GetByIndex(u16 index)
{
  if (index < ARRAY_COUNT(sEffectScripts))
    return &sEffectScripts[index];
  return NULL;
}

u8 EffectMeta_HasConvertedScript(u16 cardId)
{
  return Effect_HasCard(cardId) || EffectScript_FindAny(cardId) != NULL;
}

static u8 EffectMeta_GetCategoryLegacy(u16 cardId)
{
  if (cardId == CARD_NONE)
    return EFFECT_META_NONE;

  SetCardInfo(cardId);

  switch (gCardInfo.spellEffect) {
  case SPELL_EFFECT_RAIGEKI:
  case SPELL_EFFECT_DARK_HOLE:
  case SPELL_EFFECT_HEAVY_STORM:
  case SPELL_EFFECT_HARPIES_FEATHER_DUSTER:
  case SPELL_EFFECT_WARRIOR_ELIMINATION:
  case SPELL_EFFECT_LAST_DAY_OF_WITCH:
  case SPELL_EFFECT_EXILE_OF_THE_WICKED:
  case SPELL_EFFECT_STAIN_STORM:
  case SPELL_EFFECT_ERADICATING_AEROSOL:
  case SPELL_EFFECT_BREATH_OF_LIGHT:
  case SPELL_EFFECT_ETERNAL_DROUGHT:
  case SPELL_EFFECT_CRUSH_CARD:
  case SPELL_EFFECT_WIDESPREAD_RUIN:
  case SPELL_EFFECT_TORRENTIAL_TRIBUTE:
    return EFFECT_META_DESTROY;
  case SPELL_EFFECT_SPARKS:
  case SPELL_EFFECT_HINOTAMA:
  case SPELL_EFFECT_FINAL_FLAME:
  case SPELL_EFFECT_OOKAZI:
  case SPELL_EFFECT_TREMENDOUS_FIRE:
  case SPELL_EFFECT_RESTRUCTER_REVOLUTION:
    return EFFECT_META_BURN;
  case SPELL_EFFECT_MOOYAN_CURRY:
  case SPELL_EFFECT_RED_MEDICINE:
  case SPELL_EFFECT_GOBLINS_SECRET_REMEDY:
  case SPELL_EFFECT_SOUL_OF_THE_PURE:
  case SPELL_EFFECT_DIAN_KETO_THE_CURE_MASTER:
    return EFFECT_META_HEAL;
  case SPELL_EFFECT_POT_OF_GREED:
    return EFFECT_META_DRAW;
  default:
    return EFFECT_META_NONE;
  }
}

u8 EffectMeta_GetCategory(u16 cardId)
{
  u8 cat = Effect_GetCategory(cardId);

  if (cat != EFFECT_META_NONE)
    return cat;

  {
    const struct EffectScript *script = EffectScript_FindAny(cardId);

    if (script != NULL)
      return script->meta.category;
  }

  /* Legacy fallback for unconverted cards with known spellEffect tags. */
  return EffectMeta_GetCategoryLegacy(cardId);
}

/* DT4 (Blowback Dragon, "toss a coin 3 times"): tosses coins, each one RandRangeU8 and each announced (the Heads / Tails popup,
 * ArcanaForce_AnnounceCoinResult, skipped in an AI simulation). TRUE when at least needHeads of them land heads. */
static u8 MultiTossHeadsEnough(const struct EffectRunCtx *run, u8 tosses, u8 needHeads)
{
  u8 heads = 0;
  u8 k;
  u8 roll;

  /* A roll of 0 is heads (the SK_COIN runner's tailsRoll: 0 takes the heads branch). */
  for (k = 0; k < tosses; k++) {
    roll = RandRangeU8(0, 1);
    if (roll == 0)
      heads++;
    if (!gAiSimInBatch)
      ArcanaForce_AnnounceCoinResult(run->cardId, roll == 0);
  }
  return heads >= needHeads;
}

static enum DuelActionResult RunStep(const struct EffectScript *script,
                                     const struct EffectScriptStep *step,
                                     const struct EffectRunCtx *run)
{
  struct DuelCard *spellZone;
  struct DuelCard *target;
  u8 fixedRow;
  u8 col;
  enum DuelActionResult result;

  if (EffectSkeleton_IsSkeletonOp(step->op))
    return EffectSkeleton_RunStep(step, run);

  switch (step->op) {
  case EFFECT_SCRIPT_END:
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_SHOW_TEXT:
    Duel_ShowEffectText(script->cardId);
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_OK;

  case EFFECT_SCRIPT_DRAW:
    return Op_Draw(step->a0, step->a1, step->a2);

  case EFFECT_SCRIPT_CHANGE_LP:
    return Op_ChangeLp(step->a0, step->s0, step->a2);

  case EFFECT_SCRIPT_DESTROY_ALL_MONSTERS_ROW:
    return Op_DestroyAllMonstersInRow(step->a0, NULL, step->a2);

  case EFFECT_SCRIPT_DESTROY_ACTIVATING_SPELL:
    spellZone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];
    return Op_DestroyZone(spellZone, step->a0, step->a2);

  case EFFECT_SCRIPT_OPT_REQUIRE:
    if (EffectOpt_IsUsed(script->cardId))
      return DUEL_ACTION_BLOCKED;
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_OPT_MARK:
    EffectOpt_MarkUsed(script->cardId);
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_REQUIRE_COND:
    if (!EffectSel_ExistsByCond(step->a0))
      return DUEL_ACTION_BLOCKED;
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_DESTROY_FIRST_BY_COND:
    if (!EffectSel_FirstByCond(step->a0, &fixedRow, &col))
      return DUEL_ACTION_NO_TARGET;
    target = gFixedZones[fixedRow][col];
    return Op_DestroyZone(target, GetDuelistForZone(target), step->a2);

  case EFFECT_SCRIPT_BURN_THROUGH_TRAPS:
    if (step->s0 <= 0)
      return DUEL_ACTION_INVALID;
    result = Duel_TryResolveBurnSpellThroughTraps(script->cardId, step->s0);
    if (result == DUEL_ACTION_BLOCKED)
      return DUEL_ACTION_BLOCKED;
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : result;

  case EFFECT_SCRIPT_HEAL_THROUGH_TRAPS:
    if (step->s0 <= 0)
      return DUEL_ACTION_INVALID;
    result = Duel_TryResolveHealSpellThroughTraps(script->cardId, step->s0);
    if (result == DUEL_ACTION_BLOCKED)
      return DUEL_ACTION_BLOCKED;
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : result;

  case EFFECT_SCRIPT_DESTROY_INACTIVE_MONSTERS_THROUGH_TRAPS:
    result = Duel_TryResolveDestroyInactiveMonstersThroughTraps(script->cardId);
    if (result == DUEL_ACTION_BLOCKED)
      return DUEL_ACTION_BLOCKED;
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : result;

  case EFFECT_SCRIPT_SEARCH_DECK_BY_ID:
    if (step->s0 <= 0)
      return DUEL_ACTION_INVALID;
    return Op_SearchDeckById(step->a0, (u16)step->s0, step->a2);

  case EFFECT_SCRIPT_DESTROY_ALL_MONSTERS_OF_TYPE:
    return Duel_DestroyAllMonstersOfType(step->a0, step->a1, step->a2);

  case EFFECT_SCRIPT_DESTROY_ALL_IN_TURN_ROW:
    return Duel_DestroyAllInTurnRow(step->a0, step->a1, step->a2);

  case EFFECT_SCRIPT_STEAL_LP_THROUGH_TRAPS:
    if (step->s0 <= 0)
      return DUEL_ACTION_INVALID;
    result = Duel_TryResolveStealLpThroughTraps(script->cardId, step->s0);
    if (result == DUEL_ACTION_BLOCKED)
      return DUEL_ACTION_BLOCKED;
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : result;

  case EFFECT_SCRIPT_UPSTART_THROUGH_TRAPS:
    if (step->s0 <= 0)
      return DUEL_ACTION_INVALID;
    result = Duel_TryResolveUpstartThroughTraps(script->cardId, step->s0);
    if (result == DUEL_ACTION_BLOCKED)
      return DUEL_ACTION_BLOCKED;
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : result;

  case EFFECT_SCRIPT_BOTH_PLAYERS_HEAL_THROUGH_TRAPS:
    if (step->s0 <= 0)
      return DUEL_ACTION_INVALID;
    result = Duel_TryResolveBothPlayersHealThroughTraps(script->cardId, step->s0);
    if (result == DUEL_ACTION_BLOCKED)
      return DUEL_ACTION_BLOCKED;
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : result;

  case EFFECT_SCRIPT_DESTROY_ALL_HAND_EXCEPT_GODS:
    return Duel_DestroyAllHandCardsExceptGods(step->a0, step->a2);

  case EFFECT_SCRIPT_DESTROY_MONSTERS_FINAL_ATK_GTE:
    if (step->s0 <= 0)
      return DUEL_ACTION_INVALID;
    return Duel_DestroyMonstersInRowWithFinalAtkGte(step->a0, (u16)step->s0, step->a2);

  case EFFECT_SCRIPT_DESTROY_HIGHEST_ATK_IN_ROW:
    return Duel_DestroyHighestAtkMonsterInRow(step->a0, step->a2);

  case EFFECT_SCRIPT_BURN_PER_OPP_HAND_CARD:
    if (step->s0 <= 0)
      return DUEL_ACTION_INVALID;
    return Duel_BurnPerOpponentHandCard((u16)step->s0, step->a2);

  case EFFECT_SCRIPT_FACE_UP_MONSTERS_IN_ROW:
    Duel_FaceUpMonstersInTurnRow(step->a0);
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_FACE_UP_HAND:
    Duel_FaceUpHandCards(step->a0);
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_DECREMENT_PERM_STAGE_ROW:
    Duel_DecrementPermStageInTurnRow(step->a0, step->a1);
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_RESET_NEGATIVE_PERM_STAGE_ROW:
    Duel_ResetNegativePermStagesInTurnRow(step->a0);
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_APPLY_STOP_DEFENSE:
    Duel_ApplyStopDefense();
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_ACTIVATE_CONTINUOUS_ZONE:
    spellZone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];
    Duel_ActivateContinuousZone(spellZone);
    if (spellZone != NULL) {
      if (step->a0 == 1)
        spellZone->unk4 = step->a1;
      else if (step->a0 == 2)
        ResetPermStage(spellZone);
    }
    return DUEL_ACTION_OK;

  case EFFECT_SCRIPT_MILL_DECK_DIFFERENCE_TO_OPP:
    return Duel_MillDeckDifferenceToMatchOpponent(step->a2);

  case EFFECT_SCRIPT_DESTROY_ACTIVE_MONSTERS_BURN_PER_THROUGH_TRAPS:
    if (step->s0 <= 0)
      return DUEL_ACTION_INVALID;
    result = Duel_TryResolveDestroyActiveMonstersBurnPerThroughTraps(script->cardId,
                                                                     (u16)step->s0);
    if (result == DUEL_ACTION_BLOCKED)
      return DUEL_ACTION_BLOCKED;
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : result;

  default:
    return DUEL_ACTION_INVALID;
  }
}

u8 EffectScript_RunAsCancellable(const struct EffectScript *script, const struct EffectRunCtx *run,
                                 u8 *outCancelled)
{
  u8 i;
  enum DuelActionResult result;
  u8 blocked = FALSE;
  u8 cancelled = FALSE;
  u8 skipFrom = 0; /* the steps in [skipFrom, skipTo) are the branch the coin did not land on */
  u8 skipTo = 0;
  u8 priorOk = FALSE; /* PG36: the previous step ran and returned DUEL_ACTION_OK (SK_CHANGE_LP "if_prior") */
  u8 handAdded = 0; /* INF22: the hand cards the steps run so far added (SK_DRAW / SK_SEARCH / SK_ADD_FROM_GY) */

  if (outCancelled != NULL)
    *outCancelled = FALSE;
  if (script == NULL || script->steps == NULL || run == NULL)
    return FALSE;

  if (script->canActivate != NULL && !script->canActivate()) {
    if (!gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
    return TRUE; /* handled — do not fall through to legacy */
  }

  for (i = 0; i < script->stepCount; i++) {
    if (script->steps[i].op == EFFECT_SCRIPT_END)
      break;
    if (script->steps[i].op == EFFECT_SCRIPT_SK_COIN) {
      /* A 50% toss (the game's RNG). a1 + 1 steps follow on heads, a0 steps on tails (SK_COIN in effect_scripts_table.inc).
       * Heads skips the tails steps, tails skips the heads steps. The generator checks the steps exist and hold no coin. */
      u8 heads = (u8)(script->steps[i].a1 + 1);
      u8 tails = script->steps[i].a0;
      u8 tailsRoll;

      /* An ON_SUMMON row of an Arcana Force card, summoned by its own owner: Light Barrier may choose the result
       * (ArcanaForce_SummonCoinHeads, arcana_force_coin.c). The result is announced. Any other coin is a plain toss. */
      if (script->steps[i].s0 > 1) {
        /* DT4 (Blowback Dragon): several tosses, the heads branch when at least a2 (or one) land heads. */
        tailsRoll = !MultiTossHeadsEnough(run, (u8)script->steps[i].s0, script->steps[i].a2 > 0 ? script->steps[i].a2 : 1);
      } else if (run->summonFixed <= DUEL_OPPONENT && run->eventCardId == run->cardId
          && ArcanaForce_IsArcanaForceCard(run->cardId))
        tailsRoll = !ArcanaForce_SkeletonSummonCoinHeads(run->summonFixed, run->cardId);
      else
        tailsRoll = RandRangeU8(0, 1);

      if (tailsRoll != 0) {
        skipFrom = (u8)(i + 1);
        skipTo = (u8)(i + 1 + heads);
      } else {
        skipFrom = (u8)(i + 1 + heads);
        skipTo = (u8)(skipFrom + tails);
      }
      continue;
    }
    if (script->steps[i].op == EFFECT_SCRIPT_SK_CHOICE) {
      /* INF12: the controller picks branch 1 (a1 + 1 steps after it) or branch 2 (a0 steps after branch 1). The branch not
       * picked is skipped. a2 is the AI's branch. The generator checks the steps exist and hold no choice, coin or END. */
      u8 first = (u8)(script->steps[i].a1 + 1);
      u8 second = script->steps[i].a0;
      u8 branch = EffectChoice_PickBranch(run, script->steps[i].a2);

      if (branch == 1) {
        skipFrom = (u8)(i + 1 + first);
        skipTo = (u8)(skipFrom + second);
      } else {
        skipFrom = (u8)(i + 1);
        skipTo = (u8)(i + 1 + first);
      }
      continue;
    }
    if (i >= skipFrom && i < skipTo) {
      priorOk = FALSE;
      continue;
    }
    /* PG29: an optional step ("optional_step") runs only when it has a target and the controller says yes. */
    if (EffectStep_IsOptional(&script->steps[i])
        && (!EffectSkeleton_StepHasTargetAfterHands(&script->steps[i], run, FALSE, FALSE, handAdded)
            || !EffectOptionalStep_AcceptsStep(&script->steps[i], run)))
      continue;

    /* PG36 "if_prior": an LP step that runs only when the step before it affected a card. */
    if (script->steps[i].op == EFFECT_SCRIPT_SK_CHANGE_LP && (script->steps[i].a2 & EFFECT_LP_IF_PRIOR_FLAG) != 0
        && !priorOk) {
      priorOk = FALSE;
      continue;
    }

    result = RunStep(script, &script->steps[i], run);
    priorOk = (u8)(result == DUEL_ACTION_OK);
    if (result == DUEL_ACTION_OK)
      handAdded = (u8)(handAdded + EffectSkeleton_StepHandAddCount(&script->steps[i]));
    if (result == DUEL_ACTION_CANCELLED) {
      /* A cancelled pick on an activated (IGNITION) effect stops it: the rest does not run, nothing is
       * marked and afterSteps is skipped. Every other kind keeps the old path (the step counts as no target). */
      if (script->kind == EFFECT_KIND_ACTIVATED) {
        cancelled = TRUE;
        break;
      }
      /* PG29: a cancelled tribute that ends the row: the steps up to the Spell's own Graveyard send are skipped. */
      if (script->steps[i].op == EFFECT_SCRIPT_SK_TRIBUTE && (script->steps[i].s0 & EFFECT_STEP_CANCEL_ENDS_ROW) != 0) {
        u8 j;

        for (j = (u8)(i + 1); j < script->stepCount && script->steps[j].op != EFFECT_SCRIPT_SK_DESTROY_SELF; j++)
          ;
        skipFrom = (u8)(i + 1);
        skipTo = j;
      }
      result = DUEL_ACTION_NO_TARGET;
    }
    if (result == DUEL_ACTION_BLOCKED) {
      blocked = TRUE;
      break;
    }
    if (result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE)
      break;
  }

  if (cancelled) {
    if (outCancelled != NULL)
      *outCancelled = TRUE;
    return TRUE;
  }

  if (!blocked && script->afterSteps != NULL && IsDuelOver() != TRUE)
    script->afterSteps();

  return TRUE;
}

u8 EffectScript_RunAs(const struct EffectScript *script, const struct EffectRunCtx *run)
{
  return EffectScript_RunAsCancellable(script, run, NULL);
}

u8 EffectScript_Run(const struct EffectScript *script)
{
  struct EffectRunCtx run;
  struct EffectLastCard last;
  struct EffectPriorCount prior;
  u8 dieResult = 0;

  run.controller = ACTIVE_DUELIST;
  run.cardId = script != NULL ? script->cardId : CARD_NONE;
  run.source = NULL;
  run.attacker = NULL;
  run.attackerFromEvent = FALSE;
  run.eventZone = NULL;
  run.eventCardId = CARD_NONE;
  run.eventDuelist = 0xFF;
  run.eventParam = 0;
  run.eventBattled = FALSE;
  run.summonFixed = 0xFF;
  run.gyFixed = 0xFF;
  run.gyIndex = 0xFF;
  EffectLastCard_Clear(&last);
  run.last = &last;
  EffectPriorCount_Clear(&prior);
  run.prior = &prior;
  run.die = &dieResult;
  run.declared = NULL;
  run.picked = NULL;
  return EffectScript_RunAs(script, &run);
}

/* A grant's source (a Spell or Trap of cardId) is in play when a face-up copy stands in fixedRow, and an Imperial Order
 * does not negate it (Imperial Order negates Spells only). */
static u8 GrantSourceIsInPlay(u16 cardId, u8 fixedRow)
{
  u8 col;

  if ((GetTypeGroup(cardId) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)))
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *source = gFixedZones[fixedRow][col];

    if (source != NULL && source->id == cardId && EffectZone_IsFaceUpForEffects(source))
      return TRUE;
  }
  return FALSE;
}

static u8 GrantWhoCoversDuelist(u8 who, u8 sourceDuelist, u8 zoneDuelist)
{
  if (who == EFFECT_WHO_BOTH)
    return TRUE;
  if (who == EFFECT_WHO_SELF)
    return sourceDuelist == zoneDuelist;
  return sourceDuelist != zoneDuelist;
}

/* A monster source (a grant on a monster card): a face-up copy of grant->cardId on a monster row that the who covers. Each
 * copy is a source, so a copy with "exclude_self" in its filter does not grant to itself, and the other copies still do. */
/* B2: the grant's while (EffectGrantRow.whileCond) on a face-up source of the grant: the first face-up copy of cardId on fixedRow.
 * The LP whiles read the source's side, so the copies of one row agree. */
static u8 GrantWhileHolds(const struct EffectGrantRow *grant, u8 fixedRow, u8 fixedDuelist)
{
  u8 col;

  if (grant->whileCond == EFFECT_WHILE_ALWAYS)
    return TRUE;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *source = gFixedZones[fixedRow][col];

    if (source != NULL && source->id == grant->cardId && EffectZone_IsFaceUpForEffects(source))
      return Effect_WhileHolds(grant->whileCond, source, fixedDuelist);
  }
  return FALSE;
}

static u8 MonsterGrantCovers(const struct EffectGrantRow *grant, const struct DuelCard *zone, u8 zoneDuelist)
{
  const struct EffectFilter *filter = EffectFilter_Get(grant->filter);
  u8 excludeSelf = (filter != NULL && (filter->flags & EFFECT_FILTER_EXCLUDE_SELF)) != 0;
  u8 side;
  u8 col;

  for (side = 0; side < 2; side++) {
    u8 row = side == 0 ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;
    u8 sourceDuelist = Duel_FixedDuelistForMonsterRow(row);

    if (!GrantWhoCoversDuelist(grant->who, sourceDuelist, zoneDuelist))
      continue;
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      const struct DuelCard *source = gFixedZones[row][col];

      if (source == NULL || source->id != grant->cardId || !EffectZone_IsFaceUpForEffects(source))
        continue;
      if (excludeSelf && source == zone)
        continue;
      if (!Effect_WhileHolds(grant->whileCond, source, sourceDuelist))
        continue;
      if (EffectFilter_MatchCardOwnedBy(grant->filter, zone->id, zone, grant->cardId))
        return TRUE;
    }
  }
  return FALSE;
}

u8 EffectGrant_ZoneHasRule(const struct DuelCard *zone, u64 rule)
{
  u8 monsterRow;
  u8 monsterCol;
  u8 zoneDuelist;
  u16 i;

  if (zone == NULL || zone->id == CARD_NONE || !EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  if (!Duel_FindFixedMonsterZone((struct DuelCard *)zone, &monsterRow, &monsterCol))
    return FALSE;
  zoneDuelist = Duel_FixedDuelistForMonsterRow(monsterRow);

  for (i = 0; i < EFFECT_GRANT_ROW_COUNT; i++) {
    const struct EffectGrantRow *grant = &sEffectGrantRows[i];
    u8 side;
    u8 sourceRow;
    u8 sourceDuelist;

    if ((grant->rules & rule) == 0)
      continue;
    if (GetTypeGroup(grant->cardId) == TYPE_GROUP_MONSTER) {
      if (MonsterGrantCovers(grant, zone, zoneDuelist))
        return TRUE;
      continue;
    }

    /* The source's controller: the backrow of OPPONENT_BACKROW is the opponent's, PLAYER_BACKROW the player's. */
    for (side = 0; side < 2; side++) {
      sourceRow = side == 0 ? OPPONENT_BACKROW : PLAYER_BACKROW;
      sourceDuelist = side == 0 ? DUEL_OPPONENT : DUEL_PLAYER;
      if (!GrantWhoCoversDuelist(grant->who, sourceDuelist, zoneDuelist))
        continue;
      if (!GrantSourceIsInPlay(grant->cardId, sourceRow))
        continue;
      if (!GrantWhileHolds(grant, sourceRow, sourceDuelist))
        continue;
      if (EffectFilter_MatchCardOwnedBy(grant->filter, zone->id, zone, grant->cardId))
        return TRUE;
    }
  }
  return FALSE;
}
