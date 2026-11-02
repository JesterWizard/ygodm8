#ifndef GUARD_AI_SIM_EFFECT_BACKUP_H
#define GUARD_AI_SIM_EFFECT_BACKUP_H

#include "global.h"

/* Effect-system tables that a simulated candidate can change (src_custom/ai_sim_effect_backup.c). The AI saves them with
 * the duel state (sub_800EE24__Replacement) and restores them with it (sub_800EE94__Replacement), so a simulated run
 * leaves the real duel's tables as they were. Sum of the table sizes; the buffer is gAiSimEffectBackup in
 * asm/ram_map_ewram.s. tests/host/test_ai_sim_effect_backup.py pins these values against the ram map. */
#define AI_SIM_EFFECT_BACKUP_BYTES 0x42F

extern u8 gAiSimEffectBackup[AI_SIM_EFFECT_BACKUP_BYTES];

/* Copies every listed table into gAiSimEffectBackup. */
void AiSimEffectBackup_Save(void);
/* Copies gAiSimEffectBackup back into every listed table (same order as Save). */
void AiSimEffectBackup_Restore(void);

#endif
