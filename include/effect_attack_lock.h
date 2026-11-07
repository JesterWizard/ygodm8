#ifndef GUARD_EFFECT_ATTACK_LOCK_H
#define GUARD_EFFECT_ATTACK_LOCK_H

#include "global.h"

struct DuelCard;

/* [0] active, [1] attacker fixed row, [2] attacker fixed column (asm/ram_map_ewram.s, AI-backed). */
extern u8 gEffectAttackLock[4];

/* B1 attack lock (Ancient Gear Soldier, RULE ATTACK_LOCKS_OPP_SPELL_TRAP). Begin records the attacker when it has the flag (and
 * clears the lock otherwise), End ends it at the end of the Damage Step, ResetAll clears it at a turn boundary and at duel start.
 * BlocksDuelist is TRUE while the lock holds for a Spell or Trap of fixedDuelist (Duel_IsCardActivationBlockedById reads it). */
void EffectAttackLock_Begin(const struct DuelCard *attacker);
void EffectAttackLock_End(void);
void EffectAttackLock_ResetAll(void);
u8 EffectAttackLock_BlocksDuelist(u8 fixedDuelist);

#endif /* GUARD_EFFECT_ATTACK_LOCK_H */
