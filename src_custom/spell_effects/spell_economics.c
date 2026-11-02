#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "spell_economics.h"
#include "duel_helpers.h"
#include "effect.h"

/* PG9: Spell Economics is the NO_SPELL_LP_COST global rule (effect_global_rules.c, the RULE row in the effect scripts manifest).
 * This is the legacy LP-cost sites' question: does the active duelist's own side have the rule. Imperial Order negation and
 * the face-up test are in the rule reader. The skeleton Spell costs read the same rule (effect_skeleton_ops.c). */
u8 IsSpellEconomicsActiveForActiveDuelist(void)
{
  u8 duelist;

  if (WhoseTurn() == DUEL_PLAYER)
    duelist = DUEL_PLAYER;
  else
    duelist = DUEL_OPPONENT;

  return Effect_GlobalRuleOfDuelist(EFFECT_RULE_NO_SPELL_LP_COST, duelist);
}

APPEND_TEXT void EffectSpellEconomics(void)
{
  struct DuelCard *zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];

  Duel_ActivateContinuousZone(zone);

  if (!gHideEffectText) {
    gCardEffectTextData.cardId = SPELL_ECONOMICS;
    ActivateCardEffectText();
    ResetCardEffectTextData();
  }
}
