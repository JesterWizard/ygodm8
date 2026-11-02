#ifndef GUARD_EFFECT_COST_RULES_H
#define GUARD_EFFECT_COST_RULES_H

#include "gba/types.h"

struct DuelCard;

/* PG16 cost rules (effect_cost_rules.c): the LP and mill costs that the RULE flags ATTACK_COST_LP, ATTACK_COST_MILL_OPP and
 * HAND_PLAY_COST_LP charge. */
u8 TryPayAttackFieldCosts(void);
u8 AttackFieldCostsRequireCoTHResumeSkip(void);
u8 TryPayHandPlayLpCost(void);
u8 ShouldPayHandPlayLpCostForHandToFieldCopy(const struct DuelCard *dst, const struct DuelCard *src);

#endif // GUARD_EFFECT_COST_RULES_H
