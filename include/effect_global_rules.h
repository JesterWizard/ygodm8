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

u8 OneAttackPerTurn_CanAttack(void);
void OneAttackPerTurn_MarkUsed(void);
void OneAttackPerTurn_ResetTurn(void);

#endif // GUARD_EFFECT_GLOBAL_RULES_H
