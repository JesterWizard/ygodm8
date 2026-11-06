#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* INF18 (King of the Swamp, HAND_IGNITION): the activation gate. This card has no legacy effect (its monster effect slot is 0), so
 * there is no legacy AI use to keep. The gate follows Captain Gold (INF9): only the player's turn counts, so the AI's hand ignition
 * (HandIgnition_AiTryOne) never discards it. Designer decision: the text allows either player to use it on their own turn; the AI
 * gating is recorded in the INF18 notes. */
u8 CanActivateKING_OF_THE_SWAMP(void)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER])
    return FALSE;
  /* SK_SEARCH checks the same Deck match; this keeps the Polymerization test explicit. */
  return Duel_FindDeckCardIndex(ACTIVE_DUELIST, POLYMERIZATION) >= 0;
}
