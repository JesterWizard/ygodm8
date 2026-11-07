#include "global.h"
#include "effect.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "level_limit_area_b.h"
#include "spell_effects.h"

static u8 MonsterLevelIsRestrictedByLevelLimitAreaB(u16 cardId)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  SetCardInfo(cardId);
  return gCardInfo.level >= LEVEL_LIMIT_AREA_B_MIN_RESTRICTED_LEVEL;
}

u8 IsActivatedLevelLimitAreaBZone(const struct DuelCard *zone)
{
  return zone != NULL && zone->id == LEVEL_LIMIT_AREA_B && zone->isFaceUp == TRUE;
}

u8 IsLevelLimitAreaBActiveOnField(void)
{
  if ((GetTypeGroup(LEVEL_LIMIT_AREA_B) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)))
    return FALSE;

  return Duel_IsBackrowCardOnField(LEVEL_LIMIT_AREA_B, TRUE);
}

u8 LevelLimitAreaB_CannotUseAttackPosition(u16 cardId)
{
  if (!IsLevelLimitAreaBActiveOnField())
    return FALSE;

  return MonsterLevelIsRestrictedByLevelLimitAreaB(cardId);
}

u8 LevelLimitAreaB_CanMonsterAttack(const struct DuelCard *zone)
{
  if (!IsLevelLimitAreaBActiveOnField())
    return TRUE;

  if (zone == NULL || zone->id == CARD_NONE)
    return TRUE;

  if (!MonsterLevelIsRestrictedByLevelLimitAreaB(zone->id))
    return TRUE;

  // Lv4+ cannot declare an attack while LLAB is active.
  return FALSE;
}

APPEND_TEXT void EffectLevelLimitAreaB(void)
{
  struct DuelCard *zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

  Duel_ActivateContinuousZone(zone);
  Duel_ShowEffectText(LEVEL_LIMIT_AREA_B);
}

#if defined(DUEL_HELPERS_SELF_CHECK)
void LevelLimitAreaB_SelfCheck(void)
{
  struct DuelCard zone;

  zone.id = LEVEL_LIMIT_AREA_B;
  zone.isFaceUp = TRUE;
  if (!IsActivatedLevelLimitAreaBZone(&zone))
    __builtin_trap();
}
#endif
