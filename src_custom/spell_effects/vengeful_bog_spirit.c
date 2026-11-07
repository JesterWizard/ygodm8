#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "spell_effects.h"
#include "vengeful_bog_spirit.h"

/* Vengeful Bog Spirit's text is the NO_ATTACK_ON_SUMMON_TURN global rule (effect_global_rules.c). This file keeps only the
 * card's own activation: the continuous zone and the text. */
u8 IsActivatedVengefulBogSpiritZone(const struct DuelCard *zone)
{
  return zone != NULL && zone->id == VENGEFUL_BOG_SPIRIT && zone->isFaceUp == TRUE;
}

APPEND_TEXT void EffectVengefulBogSpirit(void)
{
  struct DuelCard *zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

  Duel_ActivateContinuousZone(zone);
  Duel_ShowEffectText(VENGEFUL_BOG_SPIRIT);
}

#if defined(DUEL_HELPERS_SELF_CHECK)
void VengefulBogSpirit_SelfCheck(void)
{
  struct DuelCard zone;

  zone.id = VENGEFUL_BOG_SPIRIT;
  zone.isFaceUp = TRUE;
  if (!IsActivatedVengefulBogSpiritZone(&zone))
    __builtin_trap();
}
#endif
