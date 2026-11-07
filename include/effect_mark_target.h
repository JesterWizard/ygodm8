#ifndef GUARD_EFFECT_MARK_TARGET_H
#define GUARD_EFFECT_MARK_TARGET_H

#include "global.h"
#include "duel.h"

/* PG32 (Mask of Dispel): a Spell (the Mask) marks one face-up Spell on either side (SK_MARK_TARGET, effect_skeleton_ops.c). The
 * mark is kept per Spell zone of the Mask's backrow: gEffectMarkCell (asm/ram_map_ewram.s, AI backed) holds the marked card's
 * cell as ((fixedRow << 4) | col) + 1 (0 = no mark), gEffectMarkCardId the card id it marked. The row index is 0 for the
 * opponent's backrow (OPPONENT_BACKROW), 1 for the player's (PLAYER_BACKROW), then the column. Cleared at duel start and when
 * the Mask's zone is cleared (effect_mark_target.c). */
extern u8 gEffectMarkCell[2][MAX_ZONES_IN_ROW];
extern u16 gEffectMarkCardId[2][MAX_ZONES_IN_ROW];

void EffectMarkTarget_Set(const struct DuelCard *source, const struct DuelCard *target);
/* TRUE when source (a backrow Spell) holds a mark; *fixedDuelist is the duelist whose backrow holds the marked card. */
u8 EffectMarkTarget_ControllerOf(const struct DuelCard *source, u8 *fixedDuelist);
/* TRUE when source holds a mark and the marked card is no longer in its cell (the WHILE marked_gone condition). */
u8 EffectMarkTarget_Gone(const struct DuelCard *source);
void EffectMarkTarget_OnZoneLeave(const struct DuelCard *zone);
void EffectMarkTarget_ResetDuelState(void);

#endif // GUARD_EFFECT_MARK_TARGET_H
