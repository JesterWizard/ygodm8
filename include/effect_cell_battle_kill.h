#ifndef GUARD_EFFECT_CELL_BATTLE_KILL_H
#define GUARD_EFFECT_CELL_BATTLE_KILL_H

#include "global.h"
#include "duel.h"

/* PG37 battle-kill marks per fixed monster cell (effect_cell_battle_kill.c). One flag per cell, TRUE while the monster in it
 * destroyed a monster by battle this turn. Allocated in asm/ram_map_ewram.s as gEffectCellBattleKill[2][MAX_ZONES_IN_ROW]. */
extern u8 gEffectCellBattleKill[2][MAX_ZONES_IN_ROW];

/* TRUE if the zone is a fixed monster cell whose monster destroyed a monster by battle this turn. FALSE for NULL and empty zones. */
u8 EffectCellBattleKill_Get(const struct DuelCard *zone);
/* Marks a fixed monster cell (the winner of a battle that destroyed the other monster). Does nothing for any other zone. */
void EffectCellBattleKill_Set(const struct DuelCard *zone);
/* Clears every mark (after the turn-standby event, and at duel start). */
void EffectCellBattleKill_ResetAll(void);

#endif // GUARD_EFFECT_CELL_BATTLE_KILL_H
