#ifndef GUARD_EFFECT_CELL_GB_H
#define GUARD_EFFECT_CELL_GB_H

#include "global.h"

struct DuelCard;

/* GB1 (Gladiator Beast tag-out): two marks per fixed monster cell, in gEffectCellGbMarks (asm/ram_map_ewram.s, u8[2][MAX_ZONES_IN_ROW],
 * row 0 = player monster row, AI-backed). Read by the while conditions self_summoned_by_gb and self_battled_this_turn
 * (effect.c, EFFECT_WHILE_SUMMONED_BY_GB / EFFECT_WHILE_BATTLED_THIS_TURN). They are kept apart from DuelCard.unk4, which other
 * effects overwrite (for example unk4 = 2 on a Special Summon), so a legacy zone mark cannot clear them. */
#define EFFECT_CELL_GB_SUMMONED_BY_GB 0x01 /* the monster in the cell was Special Summoned by the effect of a Gladiator Beast */
#define EFFECT_CELL_GB_BATTLED        0x02 /* the monster in the cell attacked or was attacked this turn */
#define EFFECT_CELL_EXTRA_ATTACK      0x04 /* an effect granted this monster a second attack (BUG1: not a generic unk4 >= 2) */

extern u8 gEffectCellGbMarks[2][MAX_ZONES_IN_ROW];

/* A monster is placed in its cell (InitMonsterZone): its GB summon mark is set from summonByGb, and it has not battled. The
 * extra-attack grant is cleared by the placement too: a grant is stamped after the placement (TryMarkBuiltInExtraAttackOnPlacement). */
void EffectCellGb_OnPlace(const struct DuelCard *zone, u8 summonByGb);
/* The cell is cleared (ClearZone, a send or a move away): both marks go. */
void EffectCellGb_OnZoneCleared(const struct DuelCard *zone);
/* The monster in the cell battled (an attack or an attacked monster; the battle damage hook). */
void EffectCellGb_SetBattled(const struct DuelCard *zone);
/* Turn boundary (TryActivatingTurnEffects): every battled mark goes. The GB summon marks stay while the monster is on the field. */
void EffectCellGb_ClearBattled(void);
/* Duel start (InitBoard): every mark goes. */
void EffectCellGb_ResetAll(void);
/* An effect grants the monster in the cell a second attack (Ancient Gear Golem - Ultimate Pound, Evil Hero Infernal Gainer's target). The
 * grant goes with the monster: a send, a clear or a move away takes it (as the other marks). Special Summons never set it. */
void EffectCellGb_GrantExtraAttack(const struct DuelCard *zone);

u8 EffectCellGb_SummonedByGb(const struct DuelCard *zone);
u8 EffectCellGb_Battled(const struct DuelCard *zone);
u8 EffectCellGb_ExtraAttackGranted(const struct DuelCard *zone);
/* A monster moved to another cell (a hand placement, a control switch) keeps its marks: read them before the source cell is cleared,
 * then set them on the new cell. A zone that is not a fixed monster cell reads 0 and takes nothing. */
u8 EffectCellGb_MarksOf(const struct DuelCard *zone);
void EffectCellGb_SetMarks(const struct DuelCard *zone, u8 marks);

#endif /* GUARD_EFFECT_CELL_GB_H */
