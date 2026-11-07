#ifndef GUARD_EFFECT_STAT_DELTA_H
#define GUARD_EFFECT_STAT_DELTA_H

#include "global.h"

/* Signed ATK / DEF changes of skeleton entries (SK_STAT_DELTA, effect_stat_delta.c). Both stores are per fixed monster cell
 * [2][MAX_ZONES_IN_ROW], index 0 = PLAYER_MONSTER_ROW, s16 each, in EWRAM (asm/ram_map_ewram.s):
 *   gEffectScanAtkDelta / gEffectScanDefDelta: SCAN deltas (a PERMANENT entry). Rebuilt by every permanent scan: the scan
 *     clears them where it clears the tempStages, then each SCAN row adds its change again.
 *   gEffectLastingDefDelta: LASTING DEF. A one-shot change that stays until the cell is cleared. LASTING ATK is stored in
 *     gEffectAtkScaleDelta (effect_atk_scale.c), which is cleared the same way.
 *   gEffectEotAtkDelta / gEffectEotDefDelta: UNTIL_EOT deltas (SK_STAT_DELTA "UNTIL_EOT", SK_STAT_COPY and the Riryoku
 *     halving). A one-shot change that ends at the End Phase (EffectStatDelta_ClearEot, at the turn boundary), or when the
 *     cell is cleared.
 *   gEffectOppEndAtkDelta / gEffectOppEndDefDelta (B2, Aromage Bergamot): UNTIL_OPP_TURN_END deltas, s16 each, per cell with
 *     index 0 = PLAYER_MONSTER_ROW. A cell's change ends at the End Phase of the duelist that does not control the cell
 *     (EffectStatDelta_OnEndPhase), or when the cell is cleared.
 * The stat pipeline adds these to the monster's ATK / DEF with ApplyEffectStatDeltasToCardInfo. */

extern s16 gEffectScanAtkDelta[2][MAX_ZONES_IN_ROW];
extern s16 gEffectScanDefDelta[2][MAX_ZONES_IN_ROW];
extern s16 gEffectLastingDefDelta[2][MAX_ZONES_IN_ROW];
extern s16 gEffectEotAtkDelta[2][MAX_ZONES_IN_ROW];
extern s16 gEffectEotDefDelta[2][MAX_ZONES_IN_ROW];
extern s16 gEffectOppEndAtkDelta[2][MAX_ZONES_IN_ROW];
extern s16 gEffectOppEndDefDelta[2][MAX_ZONES_IN_ROW];

/* TRUE when zone is a fixed monster cell (one of the stores' cells). */
u8 EffectStatDelta_IsMonsterCell(const struct DuelCard *zone);
/* Adds a SCAN change to the monster on zone (a fixed monster cell; ignored for any other zone). */
void EffectStatDelta_AddScan(struct DuelCard *zone, s32 atkDelta, s32 defDelta);
/* Adds a LASTING DEF change to the monster on zone (a fixed monster cell; ignored for any other zone). */
void EffectStatDelta_AddLastingDef(struct DuelCard *zone, s32 defDelta);
/* Adds an UNTIL_EOT change to the monster on zone (a fixed monster cell; ignored for any other zone). */
void EffectStatDelta_AddEot(struct DuelCard *zone, s32 atkDelta, s32 defDelta);
/* The turn boundary (TryActivatingTurnEffects__Replacement): clears the UNTIL_EOT deltas of every cell. */
void EffectStatDelta_ClearEot(void);
/* UNTIL_OPP_TURN_END (B2): adds the change to the monster on zone (a fixed monster cell; ignored for any other zone). */
void EffectStatDelta_AddOppEnd(struct DuelCard *zone, s32 atkDelta, s32 defDelta);
/* The End Phase of endedFixed (TryActivatingTurnEffects__Replacement): clears the UNTIL_OPP_TURN_END deltas of the cells
 * whose controller is the other duelist (their change ends with that duelist's End Phase). */
void EffectStatDelta_OnEndPhase(u8 endedFixed);
/* The permanent scan's reset: clears the SCAN deltas of every cell (next to ResetTempStagesForAllCards). */
void EffectStatDelta_ResetScan(void);
/* ClearZone: a monster cell that is cleared loses its SCAN, LASTING DEF and UNTIL_EOT deltas. Other zones: nothing. */
void EffectStatDelta_OnZoneCleared(const struct DuelCard *zone);
/* Duel start: clears every store. */
void EffectStatDelta_ResetAll(void);
/* Stat pipeline: adds the SCAN ATK / DEF, the LASTING DEF and the UNTIL_EOT ATK / DEF of zone's cell to gCardInfo.atk / def,
 * clamped and floored at 0 (card_hooks.c, next to ApplyEffectAtkScaleToCardInfo). */
void ApplyEffectStatDeltasToCardInfo(const struct DuelCard *zone);

#endif /* GUARD_EFFECT_STAT_DELTA_H */
