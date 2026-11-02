#ifndef GUARD_EFFECT_OPTIONAL_H
#define GUARD_EFFECT_OPTIONAL_H

#include "global.h"

struct EffectScript;

/* "optional" trigger rows (EFFECT_FLAG_OPTIONAL, src_custom/effect_system/effect_optional.c). Both answer TRUE to run the row
 * and FALSE to decline it. A decline runs no step and marks no OPT.
 *
 * The player's own row is asked with the labeled two-option prompt (Yes / No). cardId is the row's card. Returns TRUE for Yes. */
u8 EffectOptional_PlayerAccepts(u16 cardId);

/* The AI's answer for a row of script, owned by the fixed duelist controllerFixed (DUEL_PLAYER / DUEL_OPPONENT).
 * FALSE only when a step would badly hurt its own controller: a SELF mill of at least the controller's remaining Deck
 * size, or a SELF plain LP loss of at least its current LP. TRUE otherwise. */
u8 EffectOptional_AiAccepts(const struct EffectScript *script, u8 controllerFixed);

#endif /* GUARD_EFFECT_OPTIONAL_H */
