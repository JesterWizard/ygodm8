#ifndef GUARD_EFFECT_NORMAL_SUMMON_H
#define GUARD_EFFECT_NORMAL_SUMMON_H

#include "global.h"

/* DT8a (Turbo Booster, "If you have Normal Summoned a monster this turn"): one flag per fixed duelist in gNormalSummonedThisTurn
 * (asm/ram_map_ewram.s, u8[2], index 0 = player, 1 = AI, AI-backed). It is set when a monster is placed from the hand on the
 * monster row by a Normal or Tribute Summon (the player's hand placement and the AI's summon action, the events that carry
 * EFFECT_SUMMON_NORMAL). Special Summons never set it. Cleared at the turn start (TryActivatingTurnEffects) and at duel start. */
extern u8 gNormalSummonedThisTurn[2];

/* The active duelist (WhoseTurn) has Normal Summoned a monster this turn. */
void EffectNormalSummon_Mark(void);
/* TRUE if the fixed duelist has Normal Summoned a monster this turn. */
u8 EffectNormalSummon_Done(u8 fixedDuelist);
/* Turn start and duel start: both duelists' flags go. */
void EffectNormalSummon_ClearTurn(void);

#endif
