#ifndef GUARD_EFFECT_NO_EFFECT_DAMAGE_H
#define GUARD_EFFECT_NO_EFFECT_DAMAGE_H

#include "global.h"

/* DT9 (Cyber Kirin, "You can Tribute this card to make any effect damage you take this turn 0."). Revision 1: the flags are turn
 * serials. gNoEffectDamageThisTurn[fixed duelist] (u16, asm/ram_map_ewram.s, AI-backed) holds the value of gEffectTurnSerial when
 * Kirin resolved (0 = none). The flag covers the current turn; inside the End Phase group of TryActivatingTurnEffects (the one
 * the turn that just ended runs at the next turn start, gLpEndPhaseMarker) it also covers the turn before. A Standby burn of the
 * next turn is not covered. Costs and battle damage are not effect damage (Duel_PayLpCost, the cost marker, is checked first). */
extern u16 gNoEffectDamageThisTurn[2];
extern u16 gEffectTurnSerial;
extern u8 gLpEndPhaseMarker;
extern u8 gLpApplyingDelta;

/* One turn start has passed (TryActivatingTurnEffects__Replacement). */
void EffectNoEffectDamage_AdvanceTurn(void);
/* Sets the flag for a fixed duelist to the current turn (SK_NO_EFFECT_DAMAGE_THIS_TURN). */
void EffectNoEffectDamage_Set(u8 fixedDuelist);
/* TRUE if an effect damage of the fixed duelist is 0 now. */
u8 EffectNoEffectDamage_Blocks(u8 fixedDuelist);
/* Duel start: the serial and both flags go. */
void EffectNoEffectDamage_ResetAll(void);

#endif
