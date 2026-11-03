#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* PG30 (Charm of Shabti, HAND_IGNITION): the activation gate. The legacy window was the player's own turn, from the player's hand
 * (code_8043EF4_hooks.c, the hand path on the active duelist), and the AI never used the card (its field path returned FALSE).
 * The row keeps that: only the player's turn counts, so the AI's hand ignition (HandIgnition_AiTryOne) never offers it. */
u8 CanActivateCHARM_OF_SHABTI(void)
{
  return gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[DUEL_PLAYER];
}
