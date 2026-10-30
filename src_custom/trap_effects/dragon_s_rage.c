#include "global.h"
#include "common-chax.h"
#include "constants/card_enums.h"
#include "constants/card_ids.h"
#include "dragon_s_rage.h"
#include "duel_helpers.h"

/* DRAGON_S_RAGE: the PIERCING grant is a RULE row (sEffectGrantRows, manifest "grant"), read by the battle code through
 * Effect_ZoneHasRule. This file keeps the turn-start flip only. The old turn-start destroy is dropped (suggestions.json),
 * so the trap stays face-up for its grant. */
static void ActivateDRAGON_S_RAGEZone(struct DuelCard *zone)
{
  Duel_ActivateContinuousZone(zone);
  Duel_ShowEffectTextTyped(DRAGON_S_RAGE, 3);
}

void TryActivateDRAGON_S_RAGEOnOpponentTurnStart(void)
{
  Duel_TryActivateBackrowTrapOnTurnStart(DRAGON_S_RAGE, ActivateDRAGON_S_RAGEZone);
}
