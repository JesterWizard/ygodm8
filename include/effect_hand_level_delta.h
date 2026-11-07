#ifndef GUARD_EFFECT_HAND_LEVEL_DELTA_H
#define GUARD_EFFECT_HAND_LEVEL_DELTA_H

#include "global.h"

/* PG33 Cost Down: SK_LEVEL_DELTA_HAND_TURN (effect_skeleton_ops.c) lowers the Level of the monsters in a duelist's hand for the
 * rest of the turn. The amount per fixed duelist is kept in gHandLevelDeltaTurn (asm/ram_map_ewram.s, AI backed), and cleared at
 * the turn boundary. Readers: the Tribute count, the hand Level in the info bar and the hand card stats, Elemental HERO Necroshade
 * and Kaiser Sea Horse. Scope is the legacy one (the hand only); the Level of a Summoned monster is not reduced. */
#define HAND_LEVEL_DELTA_MAX_DUELISTS 2

extern u8 gHandLevelDeltaTurn[HAND_LEVEL_DELTA_MAX_DUELISTS];

/* Sets the reduction of the hand of fixedDuelist for this turn (amount 1..9). Called by the skeleton op. */
void HandLevelDelta_SetForDuelist(u8 fixedDuelist, u8 amount);
/* Clears both duelists' reductions (the turn boundary). */
void HandLevelDelta_ClearTurn(void);
/* TRUE while any duelist has a reduction for this turn. */
u8 HandLevelDelta_IsActive(void);
/* Level of cardId with the reduction applied when it is a monster (the largest reduction of the turn, minimum Level 1). */
u8 GetHandLevelDeltaAdjustedLevel(u16 cardId, u8 baseLevel);
/* TRUE when cardId is a monster in the hand of a duelist with a reduction. */
u8 ShouldApplyHandLevelDeltaForTribute(u16 cardId);
/* TRUE when cardId is a monster in the hand slot handSlot of a duelist with a reduction. */
u8 ShouldApplyHandLevelDeltaForHandSlot(u8 handSlot, u16 cardId);

int GetNumRequiredTributesWithCostDown(u16 cardId);
int GetNumRequiredTributesForHandSlot(u8 handSlot, u16 cardId);

#endif
