#ifndef GUARD_HAND_IGNITION_H
#define GUARD_HAND_IGNITION_H

#include "global.h"
#include "duel.h"

/* Player hand ignition: the A press on a card of the player's hand (code_8043EF4_hooks.c, PLAYER_HAND). Runs the card's
 * HAND_IGNITION row when its gate passes (the cost, then the steps). Returns TRUE only when the operation ran; FALSE leaves the
 * press to the rest of the hand path (the normal summon of a monster). */
u8 HandIgnition_TryAt(struct DuelCard *handZone);

/* AI hand ignition: one HAND_IGNITION activation of the active duelist's own hand (hand order, first hand card whose gate
 * passes). TRUE if one ran. Called once per decision step from AI_Main (ai_main_hooks.c). Not in the AI batch simulation. */
u8 HandIgnition_AiTryOne(void);

#endif /* GUARD_HAND_IGNITION_H */
