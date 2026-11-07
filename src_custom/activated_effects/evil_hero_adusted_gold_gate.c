#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* INF10 (Evil HERO Adusted Gold, HAND_IGNITION): the activation gate. The legacy hand path (TryActivateEvilHeroAdustedGoldFromHand)
 * was player-only and the AI never used it, so the row keeps that: only the player's turn counts. The search's Deck candidates are
 * checked by the SK_SEARCH step gate (Dark Fusion or a card that names it). */
u8 CanActivateEVIL_HERO_ADUSTED_GOLD(void)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] != &gDuel.duelistbattleState[DUEL_PLAYER])
    return FALSE;
  return TRUE;
}
