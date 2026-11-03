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

/* PG24 MUST_ATTACK (Berserk Gorilla, EFFECT_RULE_MUST_ATTACK): the monster must attack when it can. MustAttackCanAttack: the
 * zone has the rule, is in Attack Position, has not declared an attack this turn (gMonstersDeclaredAttackThisTurn) and can
 * declare one now. MustAttackPending: one monster of the turn duelist's row is in that state. The player's End Turn refuses
 * while it is pending (BMenuMain*, duel_opponent_hand_scroll_hooks.c); the AI attacks with it instead of ending (ai_hooks.c). */
u8 EffectBattlePhase_MustAttackCanAttack(const struct DuelCard *zone);
u8 EffectBattlePhase_MustAttackPending(void);

/* PG28 (Vampire Baby): the monster card a Vampire Baby of fixedDuelist destroyed by battle this turn (CARD_NONE for none). Set by
 * SK_NOTE_BATTLE_KILL (ON_BATTLE_DESTROYS), read at the Battle Phase end (EFFECT_EVENT_ON_END_OF_BATTLE_PHASE), forgotten when
 * SK_SPECIAL_SUMMON "remembered" takes it, and cleared at every turn boundary and at duel start. AI-backed (gEffectBattleKillCardIds). */
void EffectBattlePhase_RememberKill(u8 fixedDuelist, u16 cardId);
u16 EffectBattlePhase_RememberedKill(u8 fixedDuelist);
void EffectBattlePhase_ForgetKill(u8 fixedDuelist);
void EffectBattlePhase_ClearKills(void);

#endif // GUARD_EFFECT_BATTLE_PHASE_H
