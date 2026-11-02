#ifndef GUARD_EFFECT_COUNTDOWN_H
#define GUARD_EFFECT_COUNTDOWN_H

#include "global.h"

/* SK_WIN_COUNTDOWN (Final Countdown, PG18). A countdown records the turns still to count and the fixed duelist who activated the
 * card. The turn-start tick (EffectCountdown_TurnStart, called where the legacy Final Countdown aged, TryActivatingTurnEffects)
 * takes one turn off each active countdown; when a countdown reaches 0 its owner wins, which is the other duelist losing.
 * With 20 turns the win comes at the start of the 21st turn, after the 20th turn (the activation turn counts as the 1st), as the
 * legacy card did. The countdown does not depend on the card: the Spell leaves the field when it resolves. Nothing is counted
 * while Imperial Order negates Spells. Storage: gEffectCountdownTurns / gEffectCountdownOwners (asm/ram_map_ewram.s), reset at
 * duel start and kept in the AI simulation's backup. */

#define EFFECT_COUNTDOWN_SLOTS 4

/* Records a countdown of turns (1..255) for fixedDuelist. FALSE when every slot is in use. */
u8 EffectCountdown_Start(u8 fixedDuelist, u8 turns);
/* The turn-start tick of every active countdown; a countdown that reaches 0 ends the duel. */
void EffectCountdown_TurnStart(void);
/* Clears every slot (duel start). */
void EffectCountdown_ResetAll(void);

#endif // GUARD_EFFECT_COUNTDOWN_H
