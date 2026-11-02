#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "kishido_spirit.h"
#include "spell_effects.h"

/* PG12: the equal-ATK protection is the BATTLE_IMMUNE_EQUAL_ATK RULE row (effect_global_rules.c, read by duel_helpers.c). This
 * file keeps the activation (the card is placed as a continuous zone) and the zone test the activated-backrow check uses. */
u8 IsActivatedKishidoSpiritZone(const struct DuelCard *zone)
{
  return zone != NULL && zone->id == KISHIDO_SPIRIT && zone->isFaceUp == TRUE;
}

APPEND_TEXT void EffectKishidoSpirit(void)
{
  struct DuelCard *zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

  Duel_ActivateContinuousZone(zone);
  Duel_ShowEffectText(KISHIDO_SPIRIT);
}
