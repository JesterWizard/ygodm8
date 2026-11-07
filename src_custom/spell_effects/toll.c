#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "spell_effects.h"

/* PG16: Toll's attack cost is the ATTACK_COST_LP RULE flag (effect_cost_rules.c, the RULE row in the effect scripts manifest).
 * This file keeps the activation: the card is placed as a continuous zone, and its effect text is shown. */
APPEND_TEXT void EffectToll(void)
{
  struct DuelCard *zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

  Duel_ActivateContinuousZone(zone);

  if (!gHideEffectText) {
    gCardEffectTextData.cardId = TOLL;
    ActivateCardEffectText();
    ResetCardEffectTextData();
  }
}
