#ifndef GUARD_EFFECT_ATK_SCALE_H
#define GUARD_EFFECT_ATK_SCALE_H

#include "global.h"

/* ATK scale of skeleton entries (SK_ATK_SCALE, effect_atk_scale.c): a change to a monster's final ATK that lasts while the
 * monster stays on its cell. It is separate from the Riryoku store (AddRiryokuAtkDelta), which the End Phase clears: a
 * doubled or halved monster keeps its change until it leaves or, for an attack trap, until that trap leaves.
 *
 * Storage (EWRAM, asm/ram_map_ewram.s), per fixed monster cell [2][MAX_ZONES_IN_ROW], index 0 = PLAYER_MONSTER_ROW:
 * gEffectAtkScaleDelta is the ATK change; gEffectAtkTrapIds / gEffectAtkTrapAmounts record the attack trap (its card id) that
 * halved the cell and the change it made, so that trap leaving undoes it. */

extern s16 gEffectAtkScaleDelta[2][MAX_ZONES_IN_ROW];
extern u16 gEffectAtkTrapIds[2][MAX_ZONES_IN_ROW];
extern s16 gEffectAtkTrapAmounts[2][MAX_ZONES_IN_ROW];
extern u8 gEffectAtkBattleOnly[2][MAX_ZONES_IN_ROW];

/* Applies the change to the monster on zone (a fixed monster cell; ignored for any other zone). */
void EffectAtkScale_AddDelta(struct DuelCard *zone, s32 delta);
/* TRUE when zone is a monster cell that an attack trap has already scaled (the attacker is not scaled twice). */
u8 EffectAtkScale_TrapHasScaled(const struct DuelCard *zone);
/* Scales zone by delta for the trap sourceId, recording it so that the trap leaving undoes it. */
void EffectAtkScale_RecordTrapDelta(struct DuelCard *zone, u16 sourceId, s32 delta);
/* Stat pipeline: adds the change of zone's cell to gCardInfo.atk (card_hooks.c, after the Riryoku delta). */
void ApplyEffectAtkScaleToCardInfo(const struct DuelCard *zone);
/* ClearZone: a monster cell that is cleared loses its change; a zone that is a trap undoes what it scaled. */
void EffectAtkScale_OnZoneCleared(const struct DuelCard *zone);
/* ATTACKER ZERO (SK_ATK_SCALE factor ZERO, an attack trap): the attacker's ATK becomes 0 for this battle only. Recorded as a
 * trap change (the trap leaving also undoes it), flagged so EffectAtkScale_EndBattle undoes it after damage. */
void EffectAtkScale_RecordBattleZero(struct DuelCard *zone, u16 sourceId);
/* After the battle: undoes every battle-only change (EffectEvent_AttackResolved, every attack flow). */
void EffectAtkScale_EndBattle(void);
/* Duel start. */
void EffectAtkScale_ResetAll(void);

#endif /* GUARD_EFFECT_ATK_SCALE_H */
