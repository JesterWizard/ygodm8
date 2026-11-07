#include "global.h"
#include "common-chax.h"
#include "constants/card_enums.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "fusion_recipes.h"

/* ponytail: shared fusion recipe table for Polymerization, Miracle Fusion, Overload Fusion, Power Bond, and De-Fusion. */

APPEND_RODATA const struct FusionRecipe gFusionRecipes[] = {
  { FLAME_SWORDSMAN, FLAME_MANIPULATOR, MASAKI_THE_LEGENDARY_SWORDSMAN, 0, 0 },
  { THOUSAND_DRAGON, TIME_WIZARD, BABY_DRAGON, 0, 0 },
  { GAIA_THE_DRAGON_CHAMPION, GAIA_THE_FIERCE_KNIGHT, CURSE_OF_DRAGON, 0, 0 },
  { ALLIGATORS_SWORD_DRAGON, ALLIGATORS_SWORD_DRAGON, BABY_DRAGON, 0, 0 },
  { B_SKULL_DRAGON, SUMMONED_SKULL, RED_EYES_B_DRAGON, 0, 0 },
  { BLUE_EYES_ULTIMATE_DRAGON, BLUE_EYES_WHITE_DRAGON, BLUE_EYES_WHITE_DRAGON,
    BLUE_EYES_WHITE_DRAGON, 0 },
  { ELEMENTAL_HERO_MUDBALLMAN, ELEMENTAL_HERO_BUBBLEMAN, ELEMENTAL_HERO_CLAYMAN, 0, 0 },
  { ELEMENTAL_HERO_RAMPART_BLASTER, ELEMENTAL_HERO_CLAYMAN, ELEMENTAL_HERO_BURSTINATRIX, 0, 0 },
  { ELEMENTAL_HERO_STEAM_HEALER, ELEMENTAL_HERO_BURSTINATRIX, ELEMENTAL_HERO_BUBBLEMAN, 0, 0 },
  { ELEMENTAL_HERO_PHOENIX_ENFORCER, ELEMENTAL_HERO_AVIAN, ELEMENTAL_HERO_BURSTINATRIX, 0, 0 },
  { ELEMENTAL_HERO_FLAME_WINGMAN, ELEMENTAL_HERO_AVIAN, ELEMENTAL_HERO_BURSTINATRIX, 0, 0 },
  { ELEMENTAL_HERO_SHINING_PHOENIX_ENFORCER, ELEMENTAL_HERO_PHOENIX_ENFORCER,
    ELEMENTAL_HERO_SPARKMAN, 0, 0 },
  { ELEMENTAL_HERO_SHINING_FLARE_WINGMAN, ELEMENTAL_HERO_FLAME_WINGMAN,
    ELEMENTAL_HERO_SPARKMAN, 0, 0 },
  { ELEMENTAL_HERO_TEMPEST, ELEMENTAL_HERO_AVIAN, ELEMENTAL_HERO_SPARKMAN,
    ELEMENTAL_HERO_BUBBLEMAN, 0 },
  { ELEMENTAL_HERO_WILDEDGE, ELEMENTAL_HERO_WILDHEART, ELEMENTAL_HERO_BLADEDGE, 0, 0 },
  { ELEMENTAL_HERO_WILD_WINGMAN, ELEMENTAL_HERO_WILDHEART, ELEMENTAL_HERO_AVIAN, 0, 0 },
  { ELEMENTAL_HERO_THUNDER_GIANT, ELEMENTAL_HERO_SPARKMAN, ELEMENTAL_HERO_CLAYMAN, 0, 0 },
  { ELEMENTAL_HERO_MARINER, ELEMENTAL_HERO_BUBBLEMAN, ELEMENTAL_HERO_AVIAN, 0, 0 },
  { ELEMENTAL_HERO_ELECTRUM, ELEMENTAL_HERO_AVIAN, ELEMENTAL_HERO_BURSTINATRIX,
    ELEMENTAL_HERO_CLAYMAN, ELEMENTAL_HERO_BUBBLEMAN },
  { ELEMENTAL_HERO_GREAT_TORNADO, FUSION_RECIPE_ELEMENTAL_HERO, FUSION_RECIPE_ATTRIBUTE_WIND, 0, 0 },
  { ELEMENTAL_HERO_TERRA_FIRMA, ELEMENTAL_HERO_OCEAN, ELEMENTAL_HERO_WOODSMAN, 0, 0 },
  { ELEMENTAL_HERO_ABSOLUTE_ZERO, FUSION_RECIPE_ELEMENTAL_HERO, FUSION_RECIPE_ATTRIBUTE_WATER, 0, 0 },
  { ELEMENTAL_HERO_GAIA, FUSION_RECIPE_ELEMENTAL_HERO, FUSION_RECIPE_ATTRIBUTE_EARTH, 0, 0 },
  { ELEMENTAL_HERO_ESCURIDAO, FUSION_RECIPE_ELEMENTAL_HERO, FUSION_RECIPE_ATTRIBUTE_SHADOW, 0, 0 },
  { ELEMENTAL_HERO_THE_SHINING, FUSION_RECIPE_ELEMENTAL_HERO, FUSION_RECIPE_ATTRIBUTE_LIGHT, 0, 0 },
  { ELEMENTAL_HERO_INFERNO, ELEMENTAL_HERO_HEAT, ELEMENTAL_HERO_LADY_HEAT, 0, 0 },
  { ELEMENTAL_HERO_NECROID_SHAMAN, ELEMENTAL_HERO_WILDHEART, ELEMENTAL_HERO_NECROSHADE, 0, 0 },
  { ELEMENTAL_HERO_PLASMA_VICE, ELEMENTAL_HERO_SPARKMAN, ELEMENTAL_HERO_BLADEDGE, 0, 0 },
  { ELEMENTAL_HERO_CORE, FUSION_RECIPE_ELEMENTAL_HERO, FUSION_RECIPE_ELEMENTAL_HERO,
    FUSION_RECIPE_ELEMENTAL_HERO, 0 },
  { ELEMENTAL_HERO_SUNRISE, FUSION_RECIPE_ELEMENTAL_HERO, FUSION_RECIPE_ELEMENTAL_HERO, 0, 0 },
  /* ponytail: material2+ are variable Machines; fusion_duel selects 2–4 materials. */
  { CHIMERATECH_OVERDRAGON, FUSION_RECIPE_MACHINE, FUSION_RECIPE_MACHINE, 0, 0 },
  { AMULET_DRAGON, DARK_MAGICIAN, FUSION_RECIPE_DRAGON, 0, 0 },
  { .result=CYBER_TWIN_DRAGON, .material1=CYBER_DRAGON, .material2=CYBER_DRAGON, 0, 0},
  { .result=CYBER_END_DRAGON, .material1=CYBER_DRAGON, .material2=CYBER_DRAGON, CYBER_DRAGON, 0},
  /* R0 adds the missing recipes. Skipped (material not in the build): ST_JOAN (THE_FORGIVING_MAIDEN),
   * DARK_BLADE_THE_DRAGON_KNIGHT (DARK_BLADE, PITCH_DARK_DRAGON), KING_DRAGUN (DIVINE_DRAGON_RAGNAROK),
   * OJAMA_KING (OJAMA_GREEN, OJAMA_YELLOW, OJAMA_BLACK). */
  { EL_SHADDOLL_CONSTRUCT, FUSION_RECIPE_SHADDOLL, FUSION_RECIPE_ATTRIBUTE_LIGHT, 0, 0 },
  { EL_SHADDOLL_WINDA, FUSION_RECIPE_SHADDOLL, FUSION_RECIPE_ATTRIBUTE_SHADOW, 0, 0 },
  { EL_SHADDOLL_ANOYATYLLIS, FUSION_RECIPE_SHADDOLL, FUSION_RECIPE_ATTRIBUTE_WATER, 0, 0 },
  { EL_SHADDOLL_GRYSTA, FUSION_RECIPE_SHADDOLL, FUSION_RECIPE_ATTRIBUTE_FIRE, 0, 0 },
  { EL_SHADDOLL_SHEKHINAGA, FUSION_RECIPE_SHADDOLL, FUSION_RECIPE_ATTRIBUTE_EARTH, 0, 0 },
  { EL_SHADDOLL_WENDIGO, FUSION_RECIPE_SHADDOLL, FUSION_RECIPE_ATTRIBUTE_WIND, 0, 0 },
  { REAPER_ON_THE_NIGHTMARE, SPIRIT_REAPER, NIGHTMARE_HORSE, 0, 0 },
  { DESTINY_END_DRAGOON, DESTINY_HERO_PLASMA, DESTINY_HERO_DOGMA, 0, 0 },
  { ARCANA_KNIGHT_JOKER, QUEENS_KNIGHT, JACKS_KNIGHT, KINGS_KNIGHT, 0 },
  { DARK_MAGICIAN_THE_DRAGON_KNIGHT, DARK_MAGICIAN, FUSION_RECIPE_DRAGON, 0, 0 },
  { DARK_MAGICIAN_GIRL_THE_DRAGON_KNIGHT, DARK_MAGICIAN_GIRL, FUSION_RECIPE_DRAGON, 0, 0 },
  { VISION_HERO_ADORATION, FUSION_RECIPE_HERO, FUSION_RECIPE_HERO, 0, 0 },
  { VISION_HERO_TRINITY, FUSION_RECIPE_HERO, FUSION_RECIPE_HERO, FUSION_RECIPE_HERO, 0 },
  { ULTIMATE_ANCIENT_GEAR_GOLEM, ANCIENT_GEAR_GOLEM, FUSION_RECIPE_ANCIENT_GEAR,
    FUSION_RECIPE_ANCIENT_GEAR, 0 },
  { CHAOS_ANCIENT_GEAR_GIANT, FUSION_RECIPE_ANCIENT_GEAR, FUSION_RECIPE_ANCIENT_GEAR,
    FUSION_RECIPE_ANCIENT_GEAR, FUSION_RECIPE_ANCIENT_GEAR },
  { AMAZONESS_PET_LIGER, AMAZONESS_TIGER, FUSION_RECIPE_AMAZONESS, 0, 0 },
};

u8 FusionRecipe_Count(void)
{
  return sizeof(gFusionRecipes) / sizeof(gFusionRecipes[0]);
}

const struct FusionRecipe *FusionRecipe_FindByResult(u16 result)
{
  u8 i;
  u8 count = FusionRecipe_Count();

  for (i = 0; i < count; i++) {
    if (gFusionRecipes[i].result == result)
      return &gFusionRecipes[i];
  }

  return NULL;
}

u8 FusionRecipe_MaterialCount(const struct FusionRecipe *recipe)
{
  if (recipe == NULL)
    return 0;

  if (recipe->material4 != CARD_NONE && recipe->material4 != 0)
    return 4;

  if (recipe->material3 != CARD_NONE && recipe->material3 != 0)
    return 3;

  return 2;
}

u16 FusionRecipe_MaterialAt(const struct FusionRecipe *recipe, u8 index)
{
  if (recipe == NULL)
    return CARD_NONE;

  switch (index) {
  case 0:
    return recipe->material1;
  case 1:
    return recipe->material2;
  case 2:
    return recipe->material3;
  case 3:
    return recipe->material4;
  default:
    return CARD_NONE;
  }
}

u8 FusionRecipe_MaterialIsConcrete(u16 material)
{
  if (material == CARD_NONE || material == FUSION_RECIPE_WILDCARD)
    return FALSE;

  if (material == FUSION_RECIPE_ELEMENTAL_HERO)
    return FALSE;

  if (material == FUSION_RECIPE_MACHINE)
    return FALSE;

  if (material == FUSION_RECIPE_DRAGON)
    return FALSE;

  /* R0 name wildcards (also inside the attribute mask range below). */
  if (material == FUSION_RECIPE_AMAZONESS || material == FUSION_RECIPE_ANCIENT_GEAR
      || material == FUSION_RECIPE_HERO || material == FUSION_RECIPE_SHADDOLL)
    return FALSE;

  if ((material & ~FUSION_RECIPE_ATTRIBUTE_VALUE_MASK) == FUSION_RECIPE_ATTRIBUTE_BASE)
    return FALSE;

  return TRUE;
}

/* Name wildcards match monsters only (spells named "Ancient Gear Fusion" are not materials). */
static const char sRecipeAmazonessName[] APPEND_RODATA = "Amazoness";
static const char sRecipeAncientGearName[] APPEND_RODATA = "Ancient Gear";
static const char sRecipeHeroName[] APPEND_RODATA = "HERO";
static const char sRecipeShaddollName[] APPEND_RODATA = "Shaddoll";

static u8 MaterialNameMatches(u16 cardId, const char *name)
{
  if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  return Duel_CardNameContains(cardId, name);
}

u8 FusionRecipe_MaterialMatches(u16 need, u16 cardId)
{
  u8 attribute;

  if (cardId == CARD_NONE)
    return FALSE;

  if (need == FUSION_RECIPE_WILDCARD)
    return TRUE;

  if (need == FUSION_RECIPE_ELEMENTAL_HERO)
    return Duel_IsElementalHeroCard(cardId);

  if (need == FUSION_RECIPE_MACHINE)
    return Duel_CardHasMonsterType(cardId, TYPE_MACHINE);

  if (need == FUSION_RECIPE_DRAGON)
    return Duel_CardHasMonsterType(cardId, TYPE_DRAGON);

  /* Name wildcards: their values are inside the attribute mask range, so the Attribute check also requires 1..11. */
  if (need == FUSION_RECIPE_AMAZONESS)
    return MaterialNameMatches(cardId, sRecipeAmazonessName);
  if (need == FUSION_RECIPE_ANCIENT_GEAR)
    return MaterialNameMatches(cardId, sRecipeAncientGearName);
  if (need == FUSION_RECIPE_HERO)
    return MaterialNameMatches(cardId, sRecipeHeroName);
  if (need == FUSION_RECIPE_SHADDOLL)
    return MaterialNameMatches(cardId, sRecipeShaddollName);

  /* Only a real Attribute value (1..11); the name wildcards above and the 0xFFFC-0xFFFE wildcards never reach here. */
  if ((need & ~FUSION_RECIPE_ATTRIBUTE_VALUE_MASK) == FUSION_RECIPE_ATTRIBUTE_BASE
      && (need & FUSION_RECIPE_ATTRIBUTE_VALUE_MASK) >= ATTRIBUTE_SHADOW
      && (need & FUSION_RECIPE_ATTRIBUTE_VALUE_MASK) <= ATTRIBUTE_DIVINE) {
    attribute = need & FUSION_RECIPE_ATTRIBUTE_VALUE_MASK;
    SetCardInfo(cardId);
    return gCardInfo.attribute == attribute;
  }

  return need == cardId;
}

u8 FusionRecipe_CardIsFusionMaterial(u16 cardId)
{
  u8 recipeCount = FusionRecipe_Count();
  u8 i;

  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  for (i = 0; i < recipeCount; i++) {
    const struct FusionRecipe *recipe = &gFusionRecipes[i];
    u8 matCount = FusionRecipe_MaterialCount(recipe);
    u8 m;

    for (m = 0; m < matCount; m++) {
      u16 need = FusionRecipe_MaterialAt(recipe, m);

      if (!FusionRecipe_MaterialIsConcrete(need))
        continue;
      if (need == cardId)
        return TRUE;
    }
  }

  return FALSE;
}

#if defined(DUEL_HELPERS_SELF_CHECK)
void FusionRecipes_SelfCheck(void)
{
  const struct FusionRecipe *recipe;

  if (FusionRecipe_Count() < 1)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(FLAME_SWORDSMAN);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(BLUE_EYES_ULTIMATE_DRAGON);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 3)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_TEMPEST);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 3)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_ELECTRUM);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 4)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_GREAT_TORNADO);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_TERRA_FIRMA);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_ABSOLUTE_ZERO);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_WILD_WINGMAN);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_GAIA);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_ESCURIDAO);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_THE_SHINING);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_INFERNO);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_NECROID_SHAMAN);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_PLASMA_VICE);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_CORE);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 3)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(ELEMENTAL_HERO_SUNRISE);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  recipe = FusionRecipe_FindByResult(CHIMERATECH_OVERDRAGON);
  if (recipe == NULL || FusionRecipe_MaterialCount(recipe) != 2)
    while (1)
      ;

  if (!FusionRecipe_MaterialMatches(FUSION_RECIPE_MACHINE, CYBER_DRAGON))
    while (1)
      ;

  if (FusionRecipe_MaterialMatches(FUSION_RECIPE_MACHINE, ELEMENTAL_HERO_AVIAN))
    while (1)
      ;

  if (!FusionRecipe_MaterialMatches(FUSION_RECIPE_ELEMENTAL_HERO, ELEMENTAL_HERO_AVIAN))
    while (1)
      ;

  if (!FusionRecipe_MaterialMatches(FUSION_RECIPE_ATTRIBUTE_WIND, ELEMENTAL_HERO_AVIAN))
    while (1)
      ;

  if (FusionRecipe_MaterialMatches(FUSION_RECIPE_ATTRIBUTE_WIND, ELEMENTAL_HERO_CLAYMAN))
    while (1)
      ;

  if (!FusionRecipe_MaterialMatches(FUSION_RECIPE_ATTRIBUTE_EARTH, ELEMENTAL_HERO_CLAYMAN))
    while (1)
      ;

  if (!FusionRecipe_MaterialMatches(FUSION_RECIPE_ATTRIBUTE_SHADOW, DARK_MAGICIAN))
    while (1)
      ;

  if (!FusionRecipe_MaterialMatches(FUSION_RECIPE_ATTRIBUTE_LIGHT, ELEMENTAL_HERO_SPARKMAN))
    while (1)
      ;

  if (FusionRecipe_MaterialMatches(FUSION_RECIPE_ATTRIBUTE_LIGHT, ELEMENTAL_HERO_CLAYMAN))
    while (1)
      ;

  if (FusionRecipe_FindByResult(CARD_NONE) != NULL)
    while (1)
      ;

  if (!FusionRecipe_CardIsFusionMaterial(ELEMENTAL_HERO_AVIAN))
    while (1)
      ;

  if (FusionRecipe_CardIsFusionMaterial(BATTLE_FOOTBALLER))
    while (1)
      ;

  if (FusionRecipe_CardIsFusionMaterial(WITCHS_APPRENTICE))
    while (1)
      ;

  if (FusionRecipe_CardIsFusionMaterial(DARK_MAGICIAN))
    while (1)
      ;
}
#endif
