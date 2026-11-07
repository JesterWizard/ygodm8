#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* INF9 (Elemental HERO Captain Gold, HAND_IGNITION): the activation gate. The legacy hand discard (code_8043EF4_hooks.c, the
 * hand path of the player) was player-only, and the AI never used it. The row keeps that: only the player's turn counts, so the
 * AI's hand ignition (HandIgnition_AiTryOne) never offers it. The PERMANENT destroy clause is not gated (it runs for both sides,
 * as the legacy sPermanentEffects row did). */
u8 CanActivateELEMENTAL_HERO_CAPTAIN_GOLD(void)
{
  /* The legacy hand path also needed a Skyscraper in the Deck (CanActivateElementalHeroCaptainGoldFromHand). The SK_SEARCH step
   * gate checks the same Deck match, so this test keeps the legacy condition explicit (layout 495: refused, nothing moves). */
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER])
    return FALSE;
  return Duel_FindDeckCardIndex(ACTIVE_DUELIST, SKYSCRAPER) >= 0;
}
