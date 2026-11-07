#ifndef GUARD_FUSION_RECIPES_H
#define GUARD_FUSION_RECIPES_H

#include "constants/card_enums.h"

#define FUSION_RECIPE_WILDCARD 0xFFFF
#define FUSION_RECIPE_ELEMENTAL_HERO 0xFFFE
#define FUSION_RECIPE_MACHINE 0xFFFD
#define FUSION_RECIPE_DRAGON 0xFFFC
#define FUSION_RECIPE_ATTRIBUTE_BASE 0xFF80
#define FUSION_RECIPE_ATTRIBUTE_VALUE_MASK 0x007F
#define FUSION_RECIPE_ATTRIBUTE_WIND (FUSION_RECIPE_ATTRIBUTE_BASE | ATTRIBUTE_WIND)
#define FUSION_RECIPE_ATTRIBUTE_WATER (FUSION_RECIPE_ATTRIBUTE_BASE | ATTRIBUTE_WATER)
#define FUSION_RECIPE_ATTRIBUTE_EARTH (FUSION_RECIPE_ATTRIBUTE_BASE | ATTRIBUTE_EARTH)
#define FUSION_RECIPE_ATTRIBUTE_SHADOW (FUSION_RECIPE_ATTRIBUTE_BASE | ATTRIBUTE_SHADOW)
#define FUSION_RECIPE_ATTRIBUTE_LIGHT (FUSION_RECIPE_ATTRIBUTE_BASE | ATTRIBUTE_LIGHT)
#define FUSION_RECIPE_ATTRIBUTE_FIRE (FUSION_RECIPE_ATTRIBUTE_BASE | ATTRIBUTE_FIRE)
/* Name wildcards (R0 adds the missing recipes): a monster whose name contains the text. They sit in 0xFFF8-0xFFFB,
 * which the attribute family mask (0xFF80 | 0..127) also covers. The Attribute checks (FusionRecipe_MaterialMatches and
 * fusion_duel.c MaterialMatches) therefore accept only 1..11 (ATTRIBUTE_SHADOW..ATTRIBUTE_DIVINE, card_enums.h). */
#define FUSION_RECIPE_AMAZONESS 0xFFF8
#define FUSION_RECIPE_ANCIENT_GEAR 0xFFF9
#define FUSION_RECIPE_HERO 0xFFFA
#define FUSION_RECIPE_SHADDOLL 0xFFFB
/* Hand (5) + field (5); Chimeratech has no fixed material cap beyond available monsters. */
#define FUSION_MAX_MATERIALS 10

struct FusionRecipe {
  u16 result;
  u16 material1;
  u16 material2;
  u16 material3;
  u16 material4;
};

extern const struct FusionRecipe gFusionRecipes[];

u8 FusionRecipe_Count(void);

const struct FusionRecipe *FusionRecipe_FindByResult(u16 result);
u8 FusionRecipe_MaterialCount(const struct FusionRecipe *recipe);
u16 FusionRecipe_MaterialAt(const struct FusionRecipe *recipe, u8 index);
u8 FusionRecipe_MaterialIsConcrete(u16 material);
u8 FusionRecipe_MaterialMatches(u16 need, u16 cardId);
u8 FusionRecipe_CardIsFusionMaterial(u16 cardId);

#endif // GUARD_FUSION_RECIPES_H
