#ifndef GUARD_EFFECT_TRAP_WINDOW_H
#define GUARD_EFFECT_TRAP_WINDOW_H

#include "global.h"

/* Which trap window IsTrapTriggered is checking (gTrapWindowKind, EWRAM, asm/ram_map_ewram.s).
 * NONE: every window other than the ones below. ATTACK: an opponent's monster declares an attack
 * (sub_8044570__Replacement, TryAttackWithMonster__Replacement, AiTryActivateTrapOnAttack). Only ATTACK
 * opens TRAP_ON_ATTACK trap rows (CheckTrapActivationConditions__Hook, trap_effect_hooks.c). SPELL: a
 * spell's activation (Duel_TryResolveSpellThroughTrapsEx). It has no registry rows yet. */
enum TrapWindowKind {
  TRAP_WINDOW_NONE = 0,
  TRAP_WINDOW_ATTACK,
  TRAP_WINDOW_SPELL
};

extern u8 gTrapWindowKind;

/* IsTrapTriggered() with gTrapWindowKind set to window for that call only, then reset to NONE. Scoped to the
 * call, so a window cannot stay open on an early return or a short-circuited condition. Defined in
 * trap_effect_hooks.c. */
bool32 TrapWindow_IsTriggered(u8 window);

/* Called where an attack goes on after the attack window (the code that sets the pending action). Runs the TRAP_ON_ATTACK
 * rows that do not negate (no SK_NEGATE_ATTACK), for each face-up or Set trap of the defender that passes its gate, then
 * re-syncs the battle stats. Such a row never cancels the attack; Mirror Wall halves the attacker here. */
void TrapWindow_RunAttackPassThrough(void);

#endif /* GUARD_EFFECT_TRAP_WINDOW_H */
