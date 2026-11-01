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
/* APPEND_DATA state moved to EWRAM (asm/ram_map_ewram.s); each is declared here with its ram map size. */
extern u16 gCoffinSellerTriggeredLeaveMask;
extern u8 gExchangeOfTheSpiritUsed;
extern u8 gTourOfDoomPendingBlockFixed;
extern u8 gGladiatorBeastBattlePhaseActive;
extern u8 gDrawhandStandbyPending;
extern u8 gJenisDeckMilledThisTurn[2];
extern u8 gHorusPending;
extern u8 gWindaSsUsed;
extern u8 gHarpieOracleGyPending;
extern u8 gHarpieOracleGyOptUsed;
extern u16 gChaosCommandMagicianBlockedOriginMonsterEffectId;
extern u8 gWindOnlyLockTurnDuelist;
extern u8 gWindOnlyLockActive;
extern u8 gDrainingShieldAttackResume[6];
extern u8 gCallOfTheHauntedAttackResume[6];
extern u8 gRevivedMonsterTurnCol;
extern u8 gAttackTollAlreadyPaid;
extern u8 gAiResimulateAttackerRow;
extern u8 gAiResimulateAttackerCol;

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
#define AI_SIM_SIZE_COFFIN_LEAVE_MASK      0x2
#define AI_SIM_SIZE_EXCHANGE_USED          0x1
#define AI_SIM_SIZE_TOUR_OF_DOOM_PENDING   0x1
#define AI_SIM_SIZE_GLADIATOR_BATTLE       0x1
#define AI_SIM_SIZE_DRAWHAND_PENDING       0x1
#define AI_SIM_SIZE_JENIS_MILLED           0x2
#define AI_SIM_SIZE_HORUS_PENDING          0x1
#define AI_SIM_SIZE_WINDA_SS_USED          0x1
#define AI_SIM_SIZE_HARPIE_ORACLE_PENDING  0x1
#define AI_SIM_SIZE_HARPIE_ORACLE_OPT      0x1
#define AI_SIM_SIZE_CHAOS_BLOCKED_ID       0x2
#define AI_SIM_SIZE_WIND_LOCK_DUELIST      0x1
#define AI_SIM_SIZE_WIND_LOCK_ACTIVE       0x1
#define AI_SIM_SIZE_DRAINING_RESUME        0x6
#define AI_SIM_SIZE_HAUNTED_RESUME         0x6
#define AI_SIM_SIZE_REVIVED_COL            0x1
#define AI_SIM_SIZE_TOLL_PAID              0x1
#define AI_SIM_SIZE_RESIM_ROW              0x1
#define AI_SIM_SIZE_RESIM_COL              0x1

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
  b = AiSimEffectBackupOut(b, &gCoffinSellerTriggeredLeaveMask, AI_SIM_SIZE_COFFIN_LEAVE_MASK);
  b = AiSimEffectBackupOut(b, &gExchangeOfTheSpiritUsed, AI_SIM_SIZE_EXCHANGE_USED);
  b = AiSimEffectBackupOut(b, &gTourOfDoomPendingBlockFixed, AI_SIM_SIZE_TOUR_OF_DOOM_PENDING);
  b = AiSimEffectBackupOut(b, &gGladiatorBeastBattlePhaseActive, AI_SIM_SIZE_GLADIATOR_BATTLE);
  b = AiSimEffectBackupOut(b, &gDrawhandStandbyPending, AI_SIM_SIZE_DRAWHAND_PENDING);
  b = AiSimEffectBackupOut(b, gJenisDeckMilledThisTurn, AI_SIM_SIZE_JENIS_MILLED);
  b = AiSimEffectBackupOut(b, &gHorusPending, AI_SIM_SIZE_HORUS_PENDING);
  b = AiSimEffectBackupOut(b, &gWindaSsUsed, AI_SIM_SIZE_WINDA_SS_USED);
  b = AiSimEffectBackupOut(b, &gHarpieOracleGyPending, AI_SIM_SIZE_HARPIE_ORACLE_PENDING);
  b = AiSimEffectBackupOut(b, &gHarpieOracleGyOptUsed, AI_SIM_SIZE_HARPIE_ORACLE_OPT);
  b = AiSimEffectBackupOut(b, &gChaosCommandMagicianBlockedOriginMonsterEffectId, AI_SIM_SIZE_CHAOS_BLOCKED_ID);
  b = AiSimEffectBackupOut(b, &gWindOnlyLockTurnDuelist, AI_SIM_SIZE_WIND_LOCK_DUELIST);
  b = AiSimEffectBackupOut(b, &gWindOnlyLockActive, AI_SIM_SIZE_WIND_LOCK_ACTIVE);
  b = AiSimEffectBackupOut(b, gDrainingShieldAttackResume, AI_SIM_SIZE_DRAINING_RESUME);
  b = AiSimEffectBackupOut(b, gCallOfTheHauntedAttackResume, AI_SIM_SIZE_HAUNTED_RESUME);
  b = AiSimEffectBackupOut(b, &gRevivedMonsterTurnCol, AI_SIM_SIZE_REVIVED_COL);
  b = AiSimEffectBackupOut(b, &gAttackTollAlreadyPaid, AI_SIM_SIZE_TOLL_PAID);
  b = AiSimEffectBackupOut(b, &gAiResimulateAttackerRow, AI_SIM_SIZE_RESIM_ROW);
  b = AiSimEffectBackupOut(b, &gAiResimulateAttackerCol, AI_SIM_SIZE_RESIM_COL);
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
  b = AiSimEffectBackupIn(b, &gCoffinSellerTriggeredLeaveMask, AI_SIM_SIZE_COFFIN_LEAVE_MASK);
  b = AiSimEffectBackupIn(b, &gExchangeOfTheSpiritUsed, AI_SIM_SIZE_EXCHANGE_USED);
  b = AiSimEffectBackupIn(b, &gTourOfDoomPendingBlockFixed, AI_SIM_SIZE_TOUR_OF_DOOM_PENDING);
  b = AiSimEffectBackupIn(b, &gGladiatorBeastBattlePhaseActive, AI_SIM_SIZE_GLADIATOR_BATTLE);
  b = AiSimEffectBackupIn(b, &gDrawhandStandbyPending, AI_SIM_SIZE_DRAWHAND_PENDING);
  b = AiSimEffectBackupIn(b, gJenisDeckMilledThisTurn, AI_SIM_SIZE_JENIS_MILLED);
  b = AiSimEffectBackupIn(b, &gHorusPending, AI_SIM_SIZE_HORUS_PENDING);
  b = AiSimEffectBackupIn(b, &gWindaSsUsed, AI_SIM_SIZE_WINDA_SS_USED);
  b = AiSimEffectBackupIn(b, &gHarpieOracleGyPending, AI_SIM_SIZE_HARPIE_ORACLE_PENDING);
  b = AiSimEffectBackupIn(b, &gHarpieOracleGyOptUsed, AI_SIM_SIZE_HARPIE_ORACLE_OPT);
  b = AiSimEffectBackupIn(b, &gChaosCommandMagicianBlockedOriginMonsterEffectId, AI_SIM_SIZE_CHAOS_BLOCKED_ID);
  b = AiSimEffectBackupIn(b, &gWindOnlyLockTurnDuelist, AI_SIM_SIZE_WIND_LOCK_DUELIST);
  b = AiSimEffectBackupIn(b, &gWindOnlyLockActive, AI_SIM_SIZE_WIND_LOCK_ACTIVE);
  b = AiSimEffectBackupIn(b, gDrainingShieldAttackResume, AI_SIM_SIZE_DRAINING_RESUME);
  b = AiSimEffectBackupIn(b, gCallOfTheHauntedAttackResume, AI_SIM_SIZE_HAUNTED_RESUME);
  b = AiSimEffectBackupIn(b, &gRevivedMonsterTurnCol, AI_SIM_SIZE_REVIVED_COL);
  b = AiSimEffectBackupIn(b, &gAttackTollAlreadyPaid, AI_SIM_SIZE_TOLL_PAID);
  b = AiSimEffectBackupIn(b, &gAiResimulateAttackerRow, AI_SIM_SIZE_RESIM_ROW);
  b = AiSimEffectBackupIn(b, &gAiResimulateAttackerCol, AI_SIM_SIZE_RESIM_COL);
}
