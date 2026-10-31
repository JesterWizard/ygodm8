#ifndef GUARD_FUSION_DUEL_H
#define GUARD_FUSION_DUEL_H

#include "fusion_recipes.h"

#define FUSION_MAX_SOURCES 40
#define FUSION_GY_INDEX_NONE 0xFF
/* FusionDuel_CollectSourcesFromZones zone mask (one bit per zone the activator's materials may come from). */
#define FUSION_SOURCE_ZONE_HAND 0x01
#define FUSION_SOURCE_ZONE_FIELD 0x02
#define FUSION_SOURCE_ZONE_GRAVEYARD 0x04

struct FusionMaterialSource {
  struct DuelCard *zone;
  u8 gyIndex;
  u16 cardId;
};

typedef u8 (*FusionRecipeFilterFn)(const struct FusionRecipe *recipe);

u8 FusionDuel_CollectHandAndFieldSources(struct FusionMaterialSource *out, u8 maxOut);
u8 FusionDuel_CollectFieldAndGraveyardSources(struct FusionMaterialSource *out, u8 maxOut);
u8 FusionDuel_CollectHandFieldAndGraveyardSources(struct FusionMaterialSource *out, u8 maxOut);
/* Hand+field, or hand+field+GY while Cybernetic Fusion Support is active this turn. */
u8 FusionDuel_CollectFusionSpellSources(struct FusionMaterialSource *out, u8 maxOut);
u8 FusionDuel_CollectGraveyardElementalHeroSources(struct FusionMaterialSource *out, u8 maxOut);
u8 FusionDuel_CollectDeckSources(struct FusionMaterialSource *out, u8 maxOut);
/* The activator's monsters from the zones in zoneMask (FUSION_SOURCE_ZONE_*), in hand, field, graveyard order. */
u8 FusionDuel_CollectSourcesFromZones(u8 zoneMask, struct FusionMaterialSource *out, u8 maxOut);
/* Extra Deck gate (Polymerization, Dragon's Mirror, the skeleton Fusion Summon): with enable_extra_deck, keeps only the
 * recipes whose result is in the active deck's Extra Deck. Compacts indices in place (order kept) and returns the new
 * count. Without the gate the list is returned unchanged. */
u8 FusionDuel_FilterIndicesByExtraDeck(u8 *indices, u8 count);
void FusionDuel_SpecialSummonResult(u16 resultId, u8 materialCount);
/* materialIds may be NULL when only the count is known (Chimeratech stamp still works). */
void FusionDuel_SpecialSummonResultWithMaterials(u16 resultId, u8 materialCount,
                                                 const u16 *materialIds);
u8 FusionRecipe_SelectedCountIsValid(const struct FusionRecipe *recipe, u8 selectedCount);
/* Player: pick Cyber Dragon then Machines; B cancels required picks, or stops once min met.
 * AI/non-player: greedy max materials. */
u8 FusionDuel_SelectOverdragonMaterials(const struct FusionMaterialSource *sources,
                                        u8 sourceCount,
                                        struct FusionMaterialSource *selected,
                                        u8 maxSelected, u8 playerControlled);
u8 FusionRecipe_IsFeasibleWithSources(const struct FusionRecipe *recipe,
                                      const struct FusionMaterialSource *sources,
                                      u8 sourceCount);
u8 FusionRecipe_SelectSources(const struct FusionRecipe *recipe,
                              const struct FusionMaterialSource *sources, u8 sourceCount,
                              struct FusionMaterialSource *selected, u8 maxSelected);
u8 FusionDuel_BuildFeasibleRecipeIndices(const struct FusionMaterialSource *sources,
                                         u8 sourceCount, u8 *outIndices, u8 maxOut,
                                         FusionRecipeFilterFn filter);
const struct FusionRecipe *FusionDuel_PlayerPickRecipe(const u8 *recipeIndices, u8 count);
const struct FusionRecipe *FusionDuel_PlayerConfirmFusionPick(const u8 *recipeIndices, u8 count);
void FusionDuel_ExecutePolymerization(const struct FusionRecipe *recipe,
                                    const struct FusionMaterialSource *sources,
                                    u8 sourceCount, u16 spellCardId, u8 showEffectText);
void FusionDuel_ExecuteMiracleFusion(const struct FusionRecipe *recipe,
                                     const struct FusionMaterialSource *sources,
                                     u8 sourceCount, u16 spellCardId, u8 showEffectText);
void FusionDuel_ExecutePowerBond(const struct FusionRecipe *recipe,
                                 const struct FusionMaterialSource *sources,
                                 u8 sourceCount, u16 spellCardId, u8 showEffectText);
s8 FusionDuel_AiPickBestRecipeIndex(const struct FusionMaterialSource *sources,
                                    u8 sourceCount, FusionRecipeFilterFn filter);
/* As above, over a list of recipe indices the caller has already checked (feasible and filtered). */
s8 FusionDuel_AiPickBestRecipeIndexFromList(const struct FusionMaterialSource *sources, u8 sourceCount,
                                            const u8 *indices, u8 count);

#if defined(DUEL_HELPERS_SELF_CHECK)
void FusionDuel_SelfCheck(void);
#endif

#endif // GUARD_FUSION_DUEL_H
