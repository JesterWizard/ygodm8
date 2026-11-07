#ifndef GUARD_EFFECT_GLOBAL_RULES_H
#define GUARD_EFFECT_GLOBAL_RULES_H

#include "global.h"

/* Per-turn state of the PG5 global RULE flags (src_custom/effect_system/effect_global_rules.c). The storage is in EWRAM/IWRAM
 * (asm/ram_map_iwram.s, asm/ram_map_ewram.s). */
extern u8 gNoAttackOnSummonTurnMaskOpponentRow;
extern u8 gNoAttackOnSummonTurnMaskPlayerRow;
extern u8 gOneAttackPerTurnUsed;

u8 NoAttackOnSummonTurn_CanMonsterAttack(const struct DuelCard *zone);
void NoAttackOnSummonTurn_ClearAllMarks(void);
void NoAttackOnSummonTurn_ClearZoneMark(struct DuelCard *zone);
void NoAttackOnSummonTurn_TransferZoneMark(struct DuelCard *dst, struct DuelCard *src);
void NoAttackOnSummonTurn_OnMonsterPlacement(struct DuelCard *zone);
void NoAttackOnSummonTurn_OnFlipSummon(struct DuelCard *zone);

/* PG24: the summoned-or-flipped marks (EWRAM/IWRAM gSummonedOrFlippedMask*, asm/ram_map_iwram.s). Set by a face-up Summon
 * (EffectEvent_EmitSummon) or a flip to face-up (EffectEvent_EmitFlipped). Read by the WHILE condition
 * SUMMONED_OR_FLIPPED_THIS_TURN. Cleared after the End Phase events of each turn boundary. */
extern u8 gSummonedOrFlippedMaskOpponentRow;
extern u8 gSummonedOrFlippedMaskPlayerRow;
void EffectMark_SummonedOrFlipped(struct DuelCard *zone);
u8 EffectMark_IsSummonedOrFlipped(const struct DuelCard *zone);
void EffectMark_ClearSummonedOrFlippedAfterEndPhase(void);

/* PG30 (Tornado Wall): the legacy FieldHasUmi test: gDuel.field is Umi, Legendary Ocean is active, or Umi / A Legendary Ocean is
 * face-up in either backrow. Read by the WHILE condition UMI_ON_FIELD (effect.c). */
u8 EffectUmi_OnField(void);
/* PG30: TRUE when a face-up card of the duelist's own side (its monster or Spell & Trap row) has NO_BATTLE_DAMAGE_TO_CONTROLLER: the
 * duelist takes no battle damage (battle_damage_hooks.c). */
u8 Effect_ControllerTakesNoBattleDamage(u8 fixedDuelist);
/* PG32 (Kaiser Colosseum): TRUE when the monster placement into fixedMonsterRow is allowed by OPP_MONSTER_CAP_BY_MINE (the opponent's
 * placements are capped at the controller's monster count while the controller has one or more). Read by the placement sites. */
u8 Effect_OppMonsterCapAllows(u8 fixedMonsterRow);

/* PG43 (Imperial Order): TRUE while a face-up card on either side has NEGATE_SPELL_EFFECTS (card rows only, no bindings). The
 * readers in effect_global_rules.c use it; the Spell checks elsewhere use Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS). */
u8 Effect_SpellNegationOnField(void);

u8 OneAttackPerTurn_CanAttack(void);
void OneAttackPerTurn_MarkUsed(void);
void OneAttackPerTurn_ResetTurn(void);

#endif // GUARD_EFFECT_GLOBAL_RULES_H
