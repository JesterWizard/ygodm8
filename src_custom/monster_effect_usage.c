#include "global.h"
#include "common-chax.h"
#include "monster_effect_usage.h"
#include "effect.h"
#include "duel.h"
#include "card.h"

extern const u8 gCardEffectUsage_Hook[];
extern const u8 gCardLockAfterActivation_Hook[];

u8 GetCardEffectUsage(u16 cardId)
{
  if (cardId >= NUM_TOTAL_CARDS)
    return EFFECT_USAGE_NONE;

  return gCardEffectUsage_Hook[cardId];
}

u8 CanUseMonsterEffect(struct DuelCard *zone)
{
  switch (GetCardEffectUsage(zone->id)) {
    case EFFECT_USAGE_ONCE:
      return zone->effectExhausted == FALSE;
    case EFFECT_USAGE_ONCE_PER_TURN:
    case EFFECT_USAGE_TURN:
    case EFFECT_USAGE_FLIP:
      return zone->effectUsedThisTurn == FALSE;
    case EFFECT_USAGE_MULTIPLE_PER_TURN:
      return TRUE;
    case EFFECT_USAGE_CONTINUOUS:
      return FALSE;
    case EFFECT_USAGE_NONE:
    default:
      return TRUE;
  }
}

void MarkMonsterEffectUsed(struct DuelCard *zone)
{
  switch (GetCardEffectUsage(zone->id)) {
    case EFFECT_USAGE_ONCE:
      zone->effectExhausted = TRUE;
      break;
    case EFFECT_USAGE_ONCE_PER_TURN:
    case EFFECT_USAGE_TURN:
    case EFFECT_USAGE_FLIP:
      zone->effectUsedThisTurn = TRUE;
      break;
    case EFFECT_USAGE_MULTIPLE_PER_TURN:
    case EFFECT_USAGE_CONTINUOUS:
    case EFFECT_USAGE_NONE:
    default:
      break;
  }

  if (gCardLockAfterActivation_Hook[zone->id])
    zone->isLocked = TRUE;
}

/* Usable again each turn while face-up: cards marked "turn", and skeleton activated effects not marked "flip". */
u8 MonsterEffectIsOncePerTurn(u16 cardId)
{
  switch (GetCardEffectUsage(cardId)) {
    case EFFECT_USAGE_TURN:
      return TRUE;
    case EFFECT_USAGE_FLIP:
      return FALSE;
    default:
      return Effect_HasCardKind(cardId, EFFECT_KIND_ACTIVATED) != 0;
  }
}

/* AI "can this monster activate" test (vanilla sub_8043714 took face-down monsters only). */
LYN_REPLACE_CHECK(sub_8043714);
bool32 sub_8043714__Replacement(struct DuelCard *zone)
{
  if (zone->id == CARD_NONE || zone->isLocked)
    return 0;
  SetCardInfo(zone->id);
  if (!gCardInfo.monsterEffect)
    return 0;
  if (!zone->isFaceUp)
    return 1;
  return MonsterEffectIsOncePerTurn(zone->id) && CanUseMonsterEffect(zone);
}
