#include "global.h"
#include "ai_sim_effect_backup.h"
#include "effect_skeleton.h"
#include "effect_atk_scale.h"
#include "effect_events.h"
#include "dynamic_equip.h"
#include "removed_from_play.h"

/* Tables of the effect system that the AI simulation can change. Each one is declared here with the size its ram map
 * entry gives (asm/ram_map_ewram.s); gEffectBindings and gRemovedFromPlay have no header declaration this file can use,
 * so they are declared locally. Save and Restore visit them in the same order. */
extern u8 gEffectBindings[];               /* struct EffectBinding[2][MAX_ZONES_IN_ROW], effect_bind.c */
extern u16 gEffectOptUsedIds[EFFECT_OPT_MAX_CARDS];
extern u8 gEffectOptUsedCount;
extern u16 gRemovedFromPlay[2][REMOVED_FROM_PLAY_CAPACITY];

#define AI_SIM_SIZE_ZONE_COUNTERS          0xA
#define AI_SIM_SIZE_BINDINGS               0x64
#define AI_SIM_SIZE_DELAYED_DESTROY_IDS    0x14
#define AI_SIM_SIZE_SPECIAL_SUMMONED       0xA
#define AI_SIM_SIZE_ATK_SCALE_DELTA        0x14
#define AI_SIM_SIZE_ATK_TRAP_IDS           0x14
#define AI_SIM_SIZE_ATK_TRAP_AMOUNTS       0x14
#define AI_SIM_SIZE_ATK_BATTLE_ONLY        0xA
#define AI_SIM_SIZE_OPT_USED_IDS           0x60
#define AI_SIM_SIZE_OPT_USED_COUNT         0x1
#define AI_SIM_SIZE_DYNAMIC_EQUIP_LINKS    0x50
#define AI_SIM_SIZE_REMOVED_FROM_PLAY      0xA0

static u8 *AiSimEffectBackupOut(u8 *cursor, const void *table, u32 size)
{
  const u8 *src = table;
  u32 i;

  for (i = 0; i < size; i++)
    cursor[i] = src[i];
  return cursor + size;
}

static u8 *AiSimEffectBackupIn(u8 *cursor, void *table, u32 size)
{
  u8 *dst = table;
  u32 i;

  for (i = 0; i < size; i++)
    dst[i] = cursor[i];
  return cursor + size;
}

void AiSimEffectBackup_Save(void)
{
  u8 *b = gAiSimEffectBackup;

  b = AiSimEffectBackupOut(b, gEffectZoneCounters, AI_SIM_SIZE_ZONE_COUNTERS);
  b = AiSimEffectBackupOut(b, gEffectBindings, AI_SIM_SIZE_BINDINGS);
  b = AiSimEffectBackupOut(b, gEffectDelayedDestroyIds, AI_SIM_SIZE_DELAYED_DESTROY_IDS);
  b = AiSimEffectBackupOut(b, gEffectSpecialSummoned, AI_SIM_SIZE_SPECIAL_SUMMONED);
  b = AiSimEffectBackupOut(b, gEffectAtkScaleDelta, AI_SIM_SIZE_ATK_SCALE_DELTA);
  b = AiSimEffectBackupOut(b, gEffectAtkTrapIds, AI_SIM_SIZE_ATK_TRAP_IDS);
  b = AiSimEffectBackupOut(b, gEffectAtkTrapAmounts, AI_SIM_SIZE_ATK_TRAP_AMOUNTS);
  b = AiSimEffectBackupOut(b, gEffectAtkBattleOnly, AI_SIM_SIZE_ATK_BATTLE_ONLY);
  b = AiSimEffectBackupOut(b, gEffectOptUsedIds, AI_SIM_SIZE_OPT_USED_IDS);
  b = AiSimEffectBackupOut(b, &gEffectOptUsedCount, AI_SIM_SIZE_OPT_USED_COUNT);
  b = AiSimEffectBackupOut(b, gDynamicEquipLinks, AI_SIM_SIZE_DYNAMIC_EQUIP_LINKS);
  b = AiSimEffectBackupOut(b, gRemovedFromPlay, AI_SIM_SIZE_REMOVED_FROM_PLAY);
}

void AiSimEffectBackup_Restore(void)
{
  u8 *b = gAiSimEffectBackup;

  b = AiSimEffectBackupIn(b, gEffectZoneCounters, AI_SIM_SIZE_ZONE_COUNTERS);
  b = AiSimEffectBackupIn(b, gEffectBindings, AI_SIM_SIZE_BINDINGS);
  b = AiSimEffectBackupIn(b, gEffectDelayedDestroyIds, AI_SIM_SIZE_DELAYED_DESTROY_IDS);
  b = AiSimEffectBackupIn(b, gEffectSpecialSummoned, AI_SIM_SIZE_SPECIAL_SUMMONED);
  b = AiSimEffectBackupIn(b, gEffectAtkScaleDelta, AI_SIM_SIZE_ATK_SCALE_DELTA);
  b = AiSimEffectBackupIn(b, gEffectAtkTrapIds, AI_SIM_SIZE_ATK_TRAP_IDS);
  b = AiSimEffectBackupIn(b, gEffectAtkTrapAmounts, AI_SIM_SIZE_ATK_TRAP_AMOUNTS);
  b = AiSimEffectBackupIn(b, gEffectAtkBattleOnly, AI_SIM_SIZE_ATK_BATTLE_ONLY);
  b = AiSimEffectBackupIn(b, gEffectOptUsedIds, AI_SIM_SIZE_OPT_USED_IDS);
  b = AiSimEffectBackupIn(b, &gEffectOptUsedCount, AI_SIM_SIZE_OPT_USED_COUNT);
  b = AiSimEffectBackupIn(b, gDynamicEquipLinks, AI_SIM_SIZE_DYNAMIC_EQUIP_LINKS);
  b = AiSimEffectBackupIn(b, gRemovedFromPlay, AI_SIM_SIZE_REMOVED_FROM_PLAY);
}
