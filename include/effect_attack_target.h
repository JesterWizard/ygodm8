#ifndef GUARD_EFFECT_ATTACK_TARGET_H
#define GUARD_EFFECT_ATTACK_TARGET_H

#include "global.h"

struct DuelCard;

/* INF20: the monster an attack declares against, read by the attack window's TRAP_ON_ATTACK rows that have an event_filter (Lightsworn
 * Barrier). Each attack path sets it before IsTrapTriggered: the defending monster's card id and fixed monster cell, or CARD_NONE for a
 * direct attack. Asm/ram_map_ewram.s (AI backed, src_custom/ai_sim_effect_backup.c). Read through EffectAttackTarget_Zone. */
extern u16 gEffectAttackTargetId;
extern u8 gEffectAttackTargetRow;
extern u8 gEffectAttackTargetCol;

void EffectAttackTarget_SetNone(void);
void EffectAttackTarget_SetZone(const struct DuelCard *zone);
/* TRUE and *outZone set while the recorded monster still stands in its cell (a direct attack, or a cell that changed, is FALSE). */
u8 EffectAttackTarget_Zone(struct DuelCard **outZone);

#endif // GUARD_EFFECT_ATTACK_TARGET_H
