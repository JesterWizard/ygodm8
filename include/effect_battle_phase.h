#ifndef GUARD_EFFECT_BATTLE_PHASE_H
#define GUARD_EFFECT_BATTLE_PHASE_H

#include "global.h"

/* SK_END_BATTLE_PHASE (Negate Attack, PG18). The duelist whose turn it is has its Battle Phase ended for the rest of the turn:
 * Duel_CanMonsterDeclareAttackWithCachedRestrictions refuses every attack declaration by a monster of that turn (the player's
 * attack menu, the AI's attack checks). The flag is gEffectBattlePhaseEnded in asm/ram_map_ewram.s, cleared at every turn switch
 * and at duel start, and kept in the AI simulation's backup. Module: src_custom/effect_system/effect_battle_phase.c. */

void EffectBattlePhase_End(void);
u8 EffectBattlePhase_HasEnded(void);
void EffectBattlePhase_ClearTurn(void);

#endif // GUARD_EFFECT_BATTLE_PHASE_H
