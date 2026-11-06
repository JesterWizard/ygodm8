#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* INF18 (Zeradias, Herald of Heaven, HAND_IGNITION): the activation gate. The legacy hand path (code_8043EF4_hooks.c, the hand
 * branch of the player) was player-only, and the AI never used it (the legacy monster-effect gate returned FALSE). The row keeps
 * that: only the player's turn counts, so the AI's hand ignition (HandIgnition_AiTryOne) never offers it. The PERMANENT destroy
 * clause is not gated (it runs for both sides, as the legacy TryMaintainZeradiasHeraldOfHeaven did). */
u8 CanActivateZERADIAS_HERALD_OF_HEAVEN(void)
{
  /* The legacy hand path also needed The Sanctuary in the Sky in the Deck (CanActivateZERADIAS_HERALD_OF_HEAVENFromHand). The
   * SK_SEARCH step gate checks the same Deck match, so this test keeps the legacy condition explicit. */
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER])
    return FALSE;
  return Duel_FindDeckCardIndex(ACTIVE_DUELIST, THE_SANCTUARY_IN_THE_SKY) >= 0;
}
