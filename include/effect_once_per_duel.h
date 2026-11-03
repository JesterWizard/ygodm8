#ifndef GUARD_EFFECT_ONCE_PER_DUEL_H
#define GUARD_EFFECT_ONCE_PER_DUEL_H

#include "global.h"

/* PG31: "once per Duel" activations of a skeleton row (manifest "once_per_duel": true, EFFECT_FLAG_ONCE_PER_DUEL). One bit
 * per FIXED duelist in gEffectOncePerDuelUsed (asm/ram_map_ewram.s, AI backed, so a simulated activation is undone): bit 0 is
 * the player (DUEL_PLAYER), bit 1 the opponent (DUEL_OPPONENT). Cleared at duel start (InitBoard__Replacement). */
extern u8 gEffectOncePerDuelUsed;

u8 EffectOncePerDuel_IsUsed(u8 fixedDuelist);
void EffectOncePerDuel_MarkUsed(u8 fixedDuelist);
void EffectOncePerDuel_ResetDuelState(void);

#endif // GUARD_EFFECT_ONCE_PER_DUEL_H
