#ifndef GUARD_EFFECT_UNIQUE_H
#define GUARD_EFFECT_UNIQUE_H

#include "global.h"

/* DT6 "You can only control 1 <card>": the cards whose text limits the copies a duelist controls to one. Soul Levy is the
 * only one so far. Read at every placement path (the player's Set from hand, the AI's Set from hand, SK_SET_FROM_DECK) and by
 * the Trap's own row (effect_skeleton_triggers.c). */
u8 EffectUnique_IsUniqueOnField(u16 cardId);
/* The copies of cardId (Set or face-up) on fixedDuelist's backrow. */
u8 EffectUnique_FixedBackrowCopies(u8 fixedDuelist, u16 cardId);
/* TRUE when cardId is unique and fixedDuelist already controls one: that copy may not be placed or Set. */
u8 EffectUnique_BlocksPlacement(u8 fixedDuelist, u16 cardId);
/* The AI's candidate action index is a Set from hand that the uniqueness rule refuses (the active duelist already controls one). */
u8 EffectUnique_AiSetBlocked(u16 actionIndex);

#endif /* GUARD_EFFECT_UNIQUE_H */
