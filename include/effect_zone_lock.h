#ifndef GUARD_EFFECT_ZONE_LOCK_H
#define GUARD_EFFECT_ZONE_LOCK_H

#include "global.h"

/* PG32 (Ground Collapse): a face-up Ground Collapse selects two empty Main Monster Zones; neither player may place a monster in them
 * (SK_LOCK_ZONES, effect_skeleton_ops.c). The cells are kept per backrow zone of the Spell (AI backed, asm/ram_map_ewram.s):
 * gEffectZoneLockCells[row][col][k] (row 0 = the opponent's backrow, 1 = the player's; k = 0, 1) holds the locked cell as
 * ((fixedRow << 4) | col) + 1, 0 = none. Only a face-up Ground Collapse counts, so a Spell that leaves the field stops locking;
 * the cells are also cleared when its zone is cleared and at duel start. */
extern u8 gEffectZoneLockCells[2][MAX_ZONES_IN_ROW][2];

/* TRUE when fixedRow / col is a zone a face-up Ground Collapse has locked (either side may not place a monster there). */
u8 Effect_ZoneLocked(u8 fixedRow, u8 col);
/* The first empty, unlocked monster zone of the turn row (turnRow is ACTIVE/INACTIVE_DUELIST_MONSTER_ROW), or -1 when there is none. */
s8 EffectZoneLock_FirstEmptyUnlockedTurnCol(u8 turnRow);
/* The empty Main Monster Zones of both sides (opponent's row first), up to EFFECT_SKEL_PICK_MAX; returns the count. */
u8 EffectZoneLock_CollectEmptyMonsterZones(struct DuelCard **candidates);
void EffectZoneLock_Set(const struct DuelCard *source, const struct DuelCard *first, const struct DuelCard *second);
void EffectZoneLock_OnZoneLeave(const struct DuelCard *zone);
void EffectZoneLock_ResetDuelState(void);

#endif // GUARD_EFFECT_ZONE_LOCK_H
