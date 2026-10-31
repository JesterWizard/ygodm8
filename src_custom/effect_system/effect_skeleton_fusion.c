#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "fusion_duel.h"

/* SK_FUSION_SUMMON: a Spell Fusion Summons one Fusion Monster. The materials come from the zones in the step's mask
 * (FusionDuel_CollectSourcesFromZones), the recipes from the shared Fusion machinery (FusionDuel_BuildFeasibleRecipeIndices,
 * the Extra Deck gate FusionDuel_FilterIndicesByExtraDeck, FusionDuel_PlayerConfirmFusionPick, FusionDuel_AiPickBestRecipeIndexFromList).
 * The SEND case is Polymerization's execute, the BANISH case is Miracle Fusion's. The Spell itself is sent to the GY by the
 * Fusion execute (as Polymerization does); the generator's SK_DESTROY_SELF then finds the zone empty.
 *
 * The filter is matched against the Fusion result (EffectFilter_MatchCard with no zone and no run), after the feasible
 * list is built. The filter cannot be passed into FusionDuel_BuildFeasibleRecipeIndices as a context-free callback without
 * static state, and custom code has no writable RAM (only .text is kept), so the filter runs as a second pass. The generator
 * refuses the flags that need a zone (face_up_only, face_down_only, exclude_self, defense_only, special_summoned,
 * highest_atk, atk_max_lp). */

/* Every Fusion recipe fits (there are about 33), so the feasible list is never cut short by the output size. */
#define FUSION_SUMMON_CANDIDATE_MAX 64

static u8 StepIsValid(const struct EffectScriptStep *step)
{
  u8 zoneMask = step->a1 & (EFFECT_FUSION_FROM_HAND | EFFECT_FUSION_FROM_FIELD | EFFECT_FUSION_FROM_GRAVEYARD);

  if (zoneMask == 0 || zoneMask != step->a1)
    return FALSE;
  if (step->s0 != EFFECT_FUSION_SEND && step->s0 != EFFECT_FUSION_BANISH)
    return FALSE;
  return TRUE;
}

static u8 ZoneMaskOf(const struct EffectScriptStep *step)
{
  u8 mask = 0;

  if (step->a1 & EFFECT_FUSION_FROM_HAND)
    mask |= FUSION_SOURCE_ZONE_HAND;
  if (step->a1 & EFFECT_FUSION_FROM_FIELD)
    mask |= FUSION_SOURCE_ZONE_FIELD;
  if (step->a1 & EFFECT_FUSION_FROM_GRAVEYARD)
    mask |= FUSION_SOURCE_ZONE_GRAVEYARD;
  return mask;
}

/* Keeps the indices whose Fusion result matches the filter, in place (order kept). Returns the new count. */
static u8 KeepMatchingResults(u8 filterIndex, u8 *indices, u8 count)
{
  u8 kept = 0;
  u8 i;

  for (i = 0; i < count; i++) {
    if (EffectFilter_MatchCard(filterIndex, gFusionRecipes[indices[i]].result, NULL, NULL))
      indices[kept++] = indices[i];
  }
  return kept;
}

/* The recipes the activator can Fusion Summon now: feasible from the step's materials and matching the filter. The player's
 * list is cut to the Extra Deck (as Polymerization's). Reads state only. */
static u8 CollectCandidates(const struct EffectScriptStep *step, struct FusionMaterialSource *sources,
                            u8 *sourceCount, u8 *indices)
{
  u8 count;

  if (FusionRecipe_Count() > FUSION_SUMMON_CANDIDATE_MAX)
    return 0;
  *sourceCount = FusionDuel_CollectSourcesFromZones(ZoneMaskOf(step), sources, FUSION_MAX_SOURCES);
  count = FusionDuel_BuildFeasibleRecipeIndices(sources, *sourceCount, indices, FUSION_SUMMON_CANDIDATE_MAX, NULL);
  count = KeepMatchingResults((u8)step->filter, indices, count);
  if (WhoseTurn() == DUEL_PLAYER)
    count = FusionDuel_FilterIndicesByExtraDeck(indices, count);
  return count;
}

u8 EffectSkeleton_FusionSummonHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct FusionMaterialSource sources[FUSION_MAX_SOURCES];
  u8 indices[FUSION_SUMMON_CANDIDATE_MAX];
  u8 sourceCount = 0;

  if (step == NULL || run == NULL || !StepIsValid(step))
    return FALSE;
  if (FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return FALSE;
  return CollectCandidates(step, sources, &sourceCount, indices) > 0;
}

enum DuelActionResult EffectSkeleton_FusionSummon(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct FusionMaterialSource sources[FUSION_MAX_SOURCES];
  u8 indices[FUSION_SUMMON_CANDIDATE_MAX];
  u8 sourceCount = 0;
  u8 candidateCount;
  const struct FusionRecipe *recipe;
  s8 bestIdx;

  if (step == NULL || run == NULL || !StepIsValid(step))
    return DUEL_ACTION_INVALID;
  if (FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return DUEL_ACTION_NO_ZONE;

  candidateCount = CollectCandidates(step, sources, &sourceCount, indices);
  if (candidateCount == 0)
    return DUEL_ACTION_NO_TARGET;

  if (WhoseTurn() != DUEL_PLAYER) {
    bestIdx = FusionDuel_AiPickBestRecipeIndexFromList(sources, sourceCount, indices, candidateCount);
    if (bestIdx < 0)
      return DUEL_ACTION_NO_TARGET;
    recipe = &gFusionRecipes[bestIdx];
  } else {
    recipe = FusionDuel_PlayerConfirmFusionPick(indices, candidateCount);
    if (recipe == NULL)
      return DUEL_ACTION_NO_TARGET;
  }

  if (step->s0 == EFFECT_FUSION_BANISH)
    FusionDuel_ExecuteMiracleFusion(recipe, sources, sourceCount, run->cardId, FALSE);
  else
    FusionDuel_ExecutePolymerization(recipe, sources, sourceCount, run->cardId, FALSE);
  return DUEL_ACTION_OK;
}
