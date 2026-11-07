#include "global.h"
#include "common-chax.h"
#include "configs/runtime.h"
#include "constants/card_ids.h"
#include "card.h"
#include "dynamic_equip.h"
#include "duel.h"
#include "duel_helpers.h"
#include "archlord_kristya.h"
#include "effect.h"
#include "effect_events.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "expanded_graveyard.h"
#include "fusion_recipes.h"
#include "player_decks.h"

/* PG40 De-Fusion (ACTIVATE SPELL, quick-play as the legacy card):
 *
 * SK_RETURN_TO_EXTRA_DECK (who BOTH, one pick of a Fusion Monster on either side): the picked monster leaves the field and goes to
 * its owner's Extra Deck. The player's monster goes to the active Extra Deck (ExtraDeck_AddCard, the list De-Synchro and the
 * Contact Fusion End Phase return use). An AI monster has no Extra Deck list in this engine, so it only leaves the field. The
 * zone is noted as LAST CARD (ActOnFieldZoneNoting), so the next step sees the Fusion.
 *
 * SK_SPECIAL_SUMMON_MATERIALS (optional_step, after SK_RETURN_TO_EXTRA_DECK): the Fusion Materials are the recipe's concrete
 * materials of the LAST CARD (FusionRecipe_FindByResult), the same record the legacy card read. A generic material (a name or
 * attribute wildcard) names no card, so it is not summoned, as the legacy. If every concrete material is in the controller's
 * Graveyard (and each can be Special Summoned, and the monster row has a zone for each), they are taken from the Graveyard and
 * Special Summoned face-up in Attack Position. If any is missing, nothing is taken and nothing is summoned. The legacy card summoned
 * the materials without a Graveyard check and as many as fitted; the approved text needs all of them. */

#define DEFUSION_MATERIAL_MAX FUSION_MAX_MATERIALS

void ExtraDeck_AddCard(u16 cardId);

static u8 FixedOfController(const struct EffectRunCtx *run)
{
  return Duel_FixedDuelistForTurnDuelist(run->controller);
}

enum DuelActionResult EffectSkeleton_ReturnMonsterToExtraDeck(struct DuelCard *zone)
{
  struct DuelCard *cell;
  u8 fixedRow;
  u8 fixedCol;
  u8 fixedDuelist;
  u16 cardId;

  if (zone == NULL || zone->id == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;
  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return DUEL_ACTION_INVALID;

  cell = zone;
  fixedDuelist = Duel_FixedDuelistForMonsterRow(fixedRow);
  cardId = cell->id;

  /* As ReturnZoneToExtraDeck (permanent_effects/contact_fusion_end_phase.c): no Graveyard send event, the leave events, then the
   * list. ClearZone also drops an End Phase return record of the cell (EffectSkeleton_ForgetEndPhaseReturn). */
  EffectEvent_ClearZoneNoSend(cell);
  NotifyDynamicEquipFieldChanged();
  EffectEvent_EmitSimple(EFFECT_EVENT_ON_LEAVE_FIELD, cardId, NULL);
  EffectEvent_EmitSimple(EFFECT_EVENT_ON_FIELD_CHANGE, CARD_NONE, NULL);

  if (fixedDuelist == DUEL_PLAYER && gRuntimeConfig.enable_extra_deck)
    ExtraDeck_AddCard(cardId);
  return DUEL_ACTION_OK;
}

/* The concrete materials of the recipe of cardId. Returns their count (0 when there is no recipe). */
static u8 ConcreteMaterialsOf(u16 cardId, u16 *out, u8 maxOut)
{
  const struct FusionRecipe *recipe;
  u8 count = 0;
  u8 i;
  u8 n;

  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return 0;
  recipe = FusionRecipe_FindByResult(cardId);
  if (recipe == NULL)
    return 0;

  n = FusionRecipe_MaterialCount(recipe);
  for (i = 0; i < n && count < maxOut; i++) {
    u16 material = FusionRecipe_MaterialAt(recipe, i);

    if (material == CARD_NONE || !FusionRecipe_MaterialIsConcrete(material))
      continue;
    out[count++] = material;
  }
  return count;
}

/* The materials the step summons. The recipe of the LAST CARD (De-Fusion), or with a1 EFFECT_MATERIALS_SYNCHRO_RECORD (DT8b, De-Synchro)
 * the LAST CARD's Synchro record, only when the record's summoner is the controller ("your Graveyard"). */
static u8 LastMaterials(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u16 *out, u8 maxOut)
{
  u8 i;

  if (run == NULL || run->last == NULL || run->last->cardId == CARD_NONE)
    return 0;
  if (step != NULL && (step->a1 & EFFECT_MATERIALS_SYNCHRO_RECORD)) {
    u8 count = run->last->materialCount;

    if (count == 0 || count > maxOut || run->last->materialOwner != FixedOfController(run))
      return 0;
    for (i = 0; i < count; i++)
      out[i] = run->last->materials[i];
    return count;
  }
  return ConcreteMaterialsOf(run->last->cardId, out, maxOut);
}

static u8 CountEmptyTurnRowZones(u8 turnDuelist)
{
  struct DuelCard *zone;
  u8 col;
  u8 count = 0;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gTurnZones[Duel_TurnMonsterRowForDuelist(turnDuelist)][col];
    if (zone != NULL && zone->id == CARD_NONE)
      count++;
  }
  return count;
}

/* Finds each wanted card in the Graveyard of fixedDuelist, each Graveyard slot used once. indices[i] = the slot for wanted[i].
 * Returns FALSE when one is missing. */
static u8 FindMaterialsInGraveyard(u8 fixedDuelist, const u16 *wanted, u8 count, u8 *indices)
{
  u8 used[EXPANDED_GRAVEYARD_CAPACITY];
  u8 gyCount = GraveyardExpand_GetCount(fixedDuelist);
  u8 i;
  u8 j;

  for (j = 0; j < EXPANDED_GRAVEYARD_CAPACITY; j++)
    used[j] = FALSE;

  for (i = 0; i < count; i++) {
    u8 found = FALSE;

    for (j = 0; j < gyCount; j++) {
      if (used[j] || GraveyardExpand_GetCardAt(fixedDuelist, j) != wanted[i])
        continue;
      used[j] = TRUE;
      indices[i] = j;
      found = TRUE;
      break;
    }
    if (!found)
      return FALSE;
  }
  return TRUE;
}

static u8 MaterialsCanBeSummoned(const u16 *wanted, u8 count)
{
  u8 i;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return FALSE;
  for (i = 0; i < count; i++) {
    if (Duel_CardCannotBeSpecialSummoned(wanted[i]) || ArchlordKristya_BlocksSpecialSummon(wanted[i]))
      return FALSE;
  }
  return TRUE;
}

/* The whole set: every concrete material in the Graveyard, summonable, and a zone for each. */
static u8 SummonMaterialsReady(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u16 *wanted, u8 *count,
                               u8 *indices)
{
  u8 fixedDuelist = FixedOfController(run);

  *count = LastMaterials(step, run, wanted, DEFUSION_MATERIAL_MAX);
  if (*count == 0)
    return FALSE;
  if (!FindMaterialsInGraveyard(fixedDuelist, wanted, *count, indices))
    return FALSE;
  if (!MaterialsCanBeSummoned(wanted, *count))
    return FALSE;
  return CountEmptyTurnRowZones(run->controller) >= *count;
}

u8 EffectSkeleton_SummonMaterialsHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u16 wanted[DEFUSION_MATERIAL_MAX];
  u8 indices[DEFUSION_MATERIAL_MAX];
  u8 count = 0;

  (void)step;
  if (run == NULL)
    return FALSE;
  /* Before the LAST CARD exists (the gate runs before the return step), the summon's own check decides at resolve. */
  if (run->last == NULL || run->last->cardId == CARD_NONE)
    return TRUE;
  return SummonMaterialsReady(step, run, wanted, &count, indices);
}

enum DuelActionResult EffectSkeleton_SummonMaterials(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u16 wanted[DEFUSION_MATERIAL_MAX];
  u8 indices[DEFUSION_MATERIAL_MAX];
  u8 count = 0;
  u8 fixedDuelist;
  u8 i;
  u8 summoned = 0;
  struct DuelSummonOpts opts;

  (void)step;
  if (run == NULL)
    return DUEL_ACTION_INVALID;
  if (!SummonMaterialsReady(step, run, wanted, &count, indices))
    return DUEL_ACTION_NO_TARGET;

  fixedDuelist = FixedOfController(run);
  /* Take them out of the Graveyard from the highest slot down, so the lower indices stay valid. */
  for (i = count; i > 0; i--) {
    u8 slot = indices[i - 1];

    if (GraveyardExpand_RemoveAtFixed(fixedDuelist, slot) != wanted[i - 1])
      return DUEL_ACTION_INVALID;
  }

  opts = Duel_DefaultSpecialSummonOpts(TRUE);
  opts.summonFrom = EFFECT_SUMMON_FROM_GRAVEYARD;
  for (i = 0; i < count; i++) {
    if (Duel_SpecialSummonMonsterId(run->controller, wanted[i], opts) == DUEL_ACTION_OK)
      summoned++;
    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
  }
  return summoned > 0 ? DUEL_ACTION_OK : DUEL_ACTION_NO_ZONE;
}
