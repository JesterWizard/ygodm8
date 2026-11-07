#ifndef GUARD_EFFECT_ATK_DEF_SWAP_H
#define GUARD_EFFECT_ATK_DEF_SWAP_H

#include "global.h"

struct DuelCard;
struct EffectRunCtx;

/* PG29 SK_SWAP_ATK_DEF (Weapon Change): the ATK and DEF of a monster are switched until the End Phase of a given duelist
 * (the opponent of the Spell's controller, "until the end of your opponent's next turn"). The swap is stored per board cell
 * (src_custom/effect_system/effect_atk_def_swap.c, gEffectAtkDefSwapUntil). */

/* Makes the swap on zone's board cell; untilFixed is the duelist whose End Phase ends it. Refreshes the field stat overlays. */
void EffectAtkDefSwap_Mark(struct DuelCard *zone, u8 untilFixed);
/* The stat pipeline: swaps gCardInfo ATK and DEF when zone's cell is swapped (AI-backed cell state). */
void EffectAtkDefSwap_ApplyToCardInfo(const struct DuelCard *zone);
/* The End Phase of endedFixed: every swap that ends there is cleared. */
void EffectAtkDefSwap_OnEndPhase(u8 endedFixed);
/* A monster leaves its zone: that cell's swap is cleared. */
void EffectAtkDefSwap_OnZoneCleared(const struct DuelCard *zone);
/* The automatic target of SK_SWAP_ATK_DEF (the AI, a hidden text): the first matching monster of the controller's own row in fixed
 * column order (NULL when none). */
struct DuelCard *EffectAtkDefSwap_AutoTarget(u16 filter, const struct EffectRunCtx *run);
/* Per-duel reset (InitBoard). */
void EffectAtkDefSwap_ResetDuel(void);

#endif /* GUARD_EFFECT_ATK_DEF_SWAP_H */
