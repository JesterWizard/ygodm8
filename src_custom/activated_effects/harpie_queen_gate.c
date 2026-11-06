#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* INF18 (Harpie Queen, HAND_IGNITION): the activation gate. The legacy hand path (code_8043EF4_hooks.c, the hand branch of the
 * player) was player-only, and the AI never used it (the legacy monster-effect gate returned FALSE). The row keeps that: only the
 * player's turn counts, so the AI's hand ignition (HandIgnition_AiTryOne) never offers it. The name clause ("this card's name
 * becomes Harpie Lady") stays in permanent_effects/harpie_perfumer.c (HarpiePerfumer_TreatsNameAsHarpieLady). */
u8 CanActivateHARPIE_QUEEN(void)
{
  /* The legacy hand path also needed Harpies' Hunting Ground in the Deck (CanActivateHARPIE_QUEENFromHand). The SK_SEARCH step
   * gate checks the same Deck match, so this test keeps the legacy condition explicit. */
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER])
    return FALSE;
  return Duel_FindDeckCardIndex(ACTIVE_DUELIST, HARPIES_HUNTING_GROUND) >= 0;
}
