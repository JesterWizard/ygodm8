#ifndef GUARD_RIRYOKU_H
#define GUARD_RIRYOKU_H

#define MAX_DUEL_BOARD_CELLS (4 * MAX_ZONES_IN_ROW)

/* The per-board-cell ATK store of AddRiryokuAtkDelta (src_custom/effect_system/riryoku_atk_delta.c). Riryoku itself uses the
 * UNTIL_EOT store (effect_stat_delta.h). */
extern s16 gRiryokuAtkDelta[MAX_DUEL_BOARD_CELLS];
/* The monster whose final stats SetFinalStat is computing (card_hooks.c); declared here for the files that read it. */
extern struct DuelCard *gSetFinalStatZone;

void ClearRiryokuAtkDeltaForZone(const struct DuelCard *zone);
void ClearAllRiryokuAtkDeltas(void);
void AddRiryokuAtkDelta(struct DuelCard *zone, s16 amount);
void ApplyRiryokuAtkDeltaToCardInfo(const struct DuelCard *zone);

#endif // GUARD_RIRYOKU_H
