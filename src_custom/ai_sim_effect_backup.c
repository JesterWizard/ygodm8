#include "global.h"
#include "ai_sim_effect_backup.h"
#include "effect_skeleton.h"
#include "effect_atk_scale.h"
#include "effect_events.h"
#include "effect_synchro_record.h"
#include "effect_once_per_duel.h"
#include "effect_attack_target.h"
#include "dynamic_equip.h"
#include "removed_from_play.h"
#include "effect_mark_target.h"
#include "effect_zone_lock.h"
#include "xyz_duel.h"

/* Tables of the effect system that the AI simulation can change. Each one is declared here with the size its ram map
 * entry gives (asm/ram_map_ewram.s); gEffectBindings and gRemovedFromPlay have no header declaration this file can use,
 * so they are declared locally. Save and Restore visit them in the same order. */
extern u8 gEffectBindings[];               /* struct EffectBinding[2][MAX_ZONES_IN_ROW], effect_bind.c */
extern u16 gEffectOptUsedIds[EFFECT_OPT_MAX_CARDS];
extern u8 gEffectOptUsedCount;
extern u16 gRemovedFromPlay[2][REMOVED_FROM_PLAY_CAPACITY];
/* B3: the Xyz Material tables (xyz_duel.c). SK_DETACH_MATERIAL (Thunder End Dragon's IGNITION cost) changes them, so a simulated
 * run restores them as the other effect tables are restored. */
extern u8 gXyzOverlayCount[2][MAX_ZONES_IN_ROW];
extern u16 gXyzOverlayIds[2][MAX_ZONES_IN_ROW][XYZ_MAX_OVERLAYS];
/* APPEND_DATA state moved to EWRAM (asm/ram_map_ewram.s); each is declared here with its ram map size. */
extern u16 gEffectOncePerDuelKeys[EFFECT_ONCE_PER_DUEL_MAX];
extern u8 gEffectOncePerDuelMask[EFFECT_ONCE_PER_DUEL_MAX];
extern u8 gEffectOncePerDuelCount;
extern u8 gTourOfDoomPendingBlockFixed;
extern u8 gGladiatorBeastBattlePhaseActive;
extern u8 gDrawhandStandbyPending;
extern u8 gJenisDeckMilledThisTurn[2];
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
/* Batch B: activated-effect state moved to EWRAM, backed up in this order. */
extern u8 gHangmanTargetRow;
extern u8 gHangmanBurnTarget;
extern u8 gLamiaHandZone;
extern u8 gScoutsProtect;
extern u8 gCrimsonLockFixed;
extern u8 gCrimsonLockArmed;
extern u8 gLantronNoDamageDuelist;
extern u16 gDoomLordReturnCardId;
extern u8 gDoomLordReturnOppFixed;
extern u8 gDoomLordReturnOwnerFixed;
extern u8 gDoomLordReturnStandbys;
extern u8 gDreamerPendingBanish;
extern u8 gCaptainTenaciousBattleDestroyPending;
extern u8 gCuriousPendingController;
extern u8 gHeliosDuoPending;
extern u8 gDeciderEpPending;
extern u8 gDynatagMonRow;
extern u8 gDreadnoughtServantSummonerFixed;
extern s8 gDreadnoughtServantGyIndex;
extern u8 gBrionacBounceRemaining;
extern u8 gArcanaXvMarkOpt;
extern u8 gGungnirDestroyRemaining;
extern u8 gCyberSlashPendingController;
extern u16 gCyberSlashPendingCardId;
extern u8 gCyberSlashPendingFixedRow;
extern u8 gCyberSlashPendingCol;
extern u8 gArmedDragonLv7Pending;
extern u8 gConductorProtectOptUsed;
/* Batch C: spell_effects state moved to EWRAM, backed up in this order. */
extern u8 gDrillLockActive;
extern u16 gDrillLockedCardId;
extern u8 gDrillLockedFixedRow;
extern u8 gDrillLockedFixedCol;
extern u16 gAncientGearFactoryRevealId;
extern u8 gAromaGardenBoostMaskPlayer;
extern u8 gAromaGardenBoostMaskOpponent;
extern u8 gAromaGardenBoostTurnsLeft;
extern u8 gAromaGardenBoostController;
extern u8 gBerserkerSoulDirectDamageFlag;
extern u8 gCelestialSwordLeaveBanishCount;
extern u8 gCelestialSwordLeaveController;
extern u8 gChainSummoningExtraPending;
extern u8 gChickenGameIgnitionNoResponse;
extern u8 gColdWaveLockController;
extern u8 gColdWaveLockActive;
extern u8 gColosseumPendingDeckSummonController;
extern u8 gContactGateFusionOnlyLock;
extern u8 gContactGateFusionReturnController;
extern u16 gCyberneticZoneCardId;
extern u8 gCyberneticZoneFixedDuelist;
extern u8 gCyberneticZonePhase;
extern u16 gCyberneticZoneBoardCell;
extern u8 gDarkFusionProtectedMaskOpponentRow;
extern u8 gDarkFusionProtectedMaskPlayerRow;
extern u8 gDarkMagicalCircleTriggerOwner;
extern u8 gDarkMagicianCircleTriggerOwner;
extern u16 gCapsuleBanishedCard[];
extern u8 gEnEngageNeoSpaceFusionOnlyLock;
extern u8 gEvilAssaultExtraDeckHeroOnlyLock;
extern u8 gEvilAssaultSentToGyThisTurn;
extern u8 gEvilAssaultGyUsedThisTurn;
extern u8 gFlavianDeckSummonMask;
extern struct DuelCard *gFlavianBattleProtectedZone;
extern u16 gFlavianBattleProtectedId;
extern u8 gForbiddenChaliceNegated[];
extern u8 gForbiddenDressProtection[];
extern u8 gEffectAttackLock[];
extern s16 gEffectOppEndAtkDelta[2][MAX_ZONES_IN_ROW];  /* B2: UNTIL_OPP_TURN_END deltas, effect_stat_delta.c */
extern s16 gEffectOppEndDefDelta[2][MAX_ZONES_IN_ROW];
extern u8 gFusionDeploymentFusionOnlyLock;
extern u8 gFusionDestinyDestroyStamps[];
extern u16 gFusionDestinyStampedCardIds[];
extern u8 gFusionDestinyDarkHeroSpecialSummonLock;
extern u8 gGadgetBoxTokenControllers[];
/* Batch D: remaining spell_effects state moved to EWRAM, backed up in this order. */
extern u16 gGenerationNextLockedCardId;
extern u8 gInscriptionMode;
extern u8 gInscriptionTurnsLeft;
extern u8 gPhoenixMaxTargets;
extern u8 gPhoenixDestroyed;
extern u16 gPhoenixHighestAtk;
extern u8 gPhoenixPicking;
extern u8 gHarpiesHuntingGroundSummonController;
extern u8 gHystericSignPendingDuelistMask;
extern struct DuelCard *gInfectedMailDirectAttackTarget;
extern u16 gInfectedMailDirectAttackTargetId;
extern u16 gInstantContactStampedCardIds[20];
extern struct DuelCard *gLevelTuningTarget;
extern u16 gLevelTuningTargetId;
extern u8 gLightBarrierNegated[2];
extern u8 gLightForceNegated[2];
extern u8 gLightForceSpecialSummonLocked[2];
extern u8 gMoltingEscapeBoostCells[20];
extern u8 gNepheReqRow;
extern u8 gNepheReqCol;
extern u8 gNepheReqSet;
extern u8 gNeutronBlastAttacksUsed;
extern u8 gNeutronBlastBlockOppEffects;
extern u8 gOverDestinyStampRow;
extern u8 gOverDestinyStampCol;
extern u16 gOverDestinyStampId;
extern u8 gParallelWorldFusionSpecialSummonLock;
extern u8 gSecondCoinTossUsedPlayer;
extern u8 gSecondCoinTossUsedOpponent;
extern u8 gShiningSarcophagusSearchUsed;
extern u8 gSupremeKingsCastleBattleUsed;
extern u16 gHermosChosenFusion;
extern u8 gHermosRequiredType;
extern u8 gGazeStampRow;
extern u8 gGazeStampCol;
extern u16 gGazeStampId;
extern u8 gGazeStampTurnsLeft;
extern u8 gEffectAtkDefSwapUntil[20];
/* Batch E: pending Hangman reference, per duel (struct DuelCard *, 4 bytes). */
extern struct DuelCard *gHangmanSelf;
/* Name lock (effect_name_lock.c): one card id per fixed duelist, 4 bytes. */
extern u16 gNameLockCardId[2];
/* Stat deltas (SK_STAT_DELTA, effect_stat_delta.c): s16[2][MAX_ZONES_IN_ROW] each. */
extern s16 gEffectScanAtkDelta[2][MAX_ZONES_IN_ROW];
extern s16 gEffectScanDefDelta[2][MAX_ZONES_IN_ROW];
extern s16 gEffectLastingDefDelta[2][MAX_ZONES_IN_ROW];
/* UNTIL_EOT stat deltas (effect_stat_delta.c): s16[2][MAX_ZONES_IN_ROW] each. */
extern s16 gEffectEotAtkDelta[2][MAX_ZONES_IN_ROW];
extern s16 gEffectEotDefDelta[2][MAX_ZONES_IN_ROW];
/* Tribute summon record (summon_tribute.c): 3 card ids and the tribute units paid, 7 bytes. */
extern u16 gTributeSummonTributedIds[3];
extern u8 gTributeSummonTributedCount;
extern u8 gEffectCountdownTurns[4];        /* effect_countdown.c (SK_WIN_COUNTDOWN) */
extern u8 gEffectCountdownOwners[4];
extern u8 gEffectBattlePhaseEnded;         /* effect_battle_phase.c (SK_END_BATTLE_PHASE) */
extern u64 gEffectTimedRuleLocks;          /* effect_timed_locks.c (SK_TIMED_LOCK, PG21) */
extern u8 gEffectMonsterLocks[];           /* struct EffectMonsterLock[2][MAX_ZONES_IN_ROW], effect_bind.c (PG23) */
extern u8 gEffectBattleKillCardIds[4];     /* PG28: Vampire Baby's remembered battle kills, effect_battle_phase.c */
extern u64 gEffectTimedGrantRules[2];      /* PG30: SK_TIMED_GRANT masks per duelist, effect_timed_grants.c */
extern u16 gEffectTimedGrantFilter[2];      /* PG30: SK_TIMED_GRANT filter index per duelist */
extern u8 gEffectMarkCell[2][MAX_ZONES_IN_ROW];    /* PG32: Mask of Dispel marked cell + 1 per backrow Spell, effect_mark_target.c */
extern u16 gEffectMarkCardId[2][MAX_ZONES_IN_ROW]; /* PG32: the card id each backrow Spell marked */
extern u8 gEffectZoneLockCells[2][MAX_ZONES_IN_ROW][2]; /* PG32: Ground Collapse locked cells + 1, effect_zone_lock.c */
extern u8 gEffectCellBattleKill[2][MAX_ZONES_IN_ROW]; /* PG37: battle kill this turn per fixed monster cell, effect_cell_battle_kill.c */
extern u64 gEffectTimedSelfLocks[2];       /* PG38: SK_TIMED_LOCK "who" SELF masks per fixed duelist, effect_timed_locks.c */
extern u16 gEffectEndPhaseReturnIds[2][MAX_ZONES_IN_ROW]; /* PG40: End Phase Extra Deck return records, effect_skeleton_delayed.c */
extern u8 gEffectDrawWatch[0x12];      /* PG42: the draw watches (struct EffectDrawWatch x3), effect_timed_watch.c */
extern u8 gEffectCellGbMarks[2][MAX_ZONES_IN_ROW]; /* GB1: the per-cell Gladiator Beast summon and battled marks, effect_cell_gb.c */
extern u16 gNoEffectDamageThisTurn[2]; /* DT9: per fixed duelist, Cyber Kirin's no-effect-damage flag, effect_no_effect_damage.c */
extern u8 gNormalSummonedThisTurn[2]; /* DT8a: per fixed duelist, a monster was placed from the hand this turn (effect_normal_summon.c) */
extern u8 gHandLevelDeltaTurn[2];          /* PG33: Cost Down hand Level reduction per fixed duelist, effect_hand_level_delta.c */

#define AI_SIM_SIZE_ZONE_COUNTERS          0xA
#define AI_SIM_SIZE_BINDINGS               0xA0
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
#define AI_SIM_SIZE_ONCE_PER_DUEL_KEYS     0x10
#define AI_SIM_SIZE_ONCE_PER_DUEL_MASK     0x8
#define AI_SIM_SIZE_ONCE_PER_DUEL_COUNT    0x1
#define AI_SIM_SIZE_ATTACK_TARGET_ID       0x2
#define AI_SIM_SIZE_ATTACK_TARGET_ROW      0x1
#define AI_SIM_SIZE_ATTACK_TARGET_COL      0x1
#define AI_SIM_SIZE_TOUR_OF_DOOM_PENDING   0x1
#define AI_SIM_SIZE_GLADIATOR_BATTLE       0x1
#define AI_SIM_SIZE_DRAWHAND_PENDING       0x1
#define AI_SIM_SIZE_JENIS_MILLED           0x2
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
#define AI_SIM_SIZE_HANGMAN_TARGET_ROW         0x1
#define AI_SIM_SIZE_HANGMAN_BURN_TARGET        0x1
#define AI_SIM_SIZE_LAMIA_HAND_ZONE            0x1
#define AI_SIM_SIZE_SCOUTS_PROTECT             0x1
#define AI_SIM_SIZE_CRIMSON_LOCK_FIXED         0x1
#define AI_SIM_SIZE_CRIMSON_LOCK_ARMED         0x1
#define AI_SIM_SIZE_LANTRON_NO_DAMAGE          0x1
#define AI_SIM_SIZE_DOOM_LORD_CARD_ID          0x2
#define AI_SIM_SIZE_DOOM_LORD_OPP_FIXED        0x1
#define AI_SIM_SIZE_DOOM_LORD_OWNER_FIXED      0x1
#define AI_SIM_SIZE_DOOM_LORD_STANDBYS         0x1
#define AI_SIM_SIZE_DREAMER_PENDING_BANISH     0x1
#define AI_SIM_SIZE_CAPTAIN_TENACIOUS_PENDING  0x1
#define AI_SIM_SIZE_CURIOUS_PENDING            0x1
#define AI_SIM_SIZE_HELIOS_DUO_PENDING         0x1
#define AI_SIM_SIZE_DECIDER_EP_PENDING         0x1
#define AI_SIM_SIZE_DYNATAG_MON_ROW            0x1
#define AI_SIM_SIZE_SERVANT_SUMMONER_FIXED     0x1
#define AI_SIM_SIZE_SERVANT_GY_INDEX           0x1
#define AI_SIM_SIZE_BRIONAC_BOUNCE             0x1
#define AI_SIM_SIZE_ARCANA_XV_MARK_OPT         0x1
#define AI_SIM_SIZE_GUNGNIR_DESTROY            0x1
#define AI_SIM_SIZE_CYBER_SLASH_CONTROLLER     0x1
#define AI_SIM_SIZE_CYBER_SLASH_CARD_ID        0x2
#define AI_SIM_SIZE_CYBER_SLASH_FIXED_ROW      0x1
#define AI_SIM_SIZE_CYBER_SLASH_COL            0x1
#define AI_SIM_SIZE_ARMED_DRAGON_LV7_PENDING   0x1
#define AI_SIM_SIZE_CONDUCTOR_OPT_USED         0x1
#define AI_SIM_SIZE_DRILL_LOCK_ACTIVE 0x1
#define AI_SIM_SIZE_DRILL_LOCKED_CARD_ID 0x2
#define AI_SIM_SIZE_DRILL_LOCKED_FIXED_ROW 0x1
#define AI_SIM_SIZE_DRILL_LOCKED_FIXED_COL 0x1
#define AI_SIM_SIZE_ANCIENT_GEAR_FACTORY_REVEAL_ID 0x2
#define AI_SIM_SIZE_AROMA_GARDEN_BOOST_MASK_PLAYER 0x1
#define AI_SIM_SIZE_AROMA_GARDEN_BOOST_MASK_OPPONENT 0x1
#define AI_SIM_SIZE_AROMA_GARDEN_BOOST_TURNS_LEFT 0x1
#define AI_SIM_SIZE_AROMA_GARDEN_BOOST_CONTROLLER 0x1
#define AI_SIM_SIZE_BERSERKER_SOUL_DIRECT_DAMAGE_FLAG 0x1
#define AI_SIM_SIZE_CELESTIAL_SWORD_LEAVE_BANISH_COUNT 0x1
#define AI_SIM_SIZE_CELESTIAL_SWORD_LEAVE_CONTROLLER 0x1
#define AI_SIM_SIZE_CHAIN_SUMMONING_EXTRA_PENDING 0x1
#define AI_SIM_SIZE_CHICKEN_GAME_IGNITION_NO_RESPONSE 0x1
#define AI_SIM_SIZE_COLD_WAVE_LOCK_CONTROLLER 0x1
#define AI_SIM_SIZE_COLD_WAVE_LOCK_ACTIVE 0x1
#define AI_SIM_SIZE_COLOSSEUM_PENDING_DECK_SUMMON_CONTROLLER 0x1
#define AI_SIM_SIZE_CONTACT_GATE_FUSION_ONLY_LOCK 0x1
#define AI_SIM_SIZE_CONTACT_GATE_FUSION_RETURN_CONTROLLER 0x1
#define AI_SIM_SIZE_CYBERNETIC_ZONE_CARD_ID 0x2
#define AI_SIM_SIZE_CYBERNETIC_ZONE_FIXED_DUELIST 0x1
#define AI_SIM_SIZE_CYBERNETIC_ZONE_PHASE 0x1
#define AI_SIM_SIZE_CYBERNETIC_ZONE_BOARD_CELL 0x2
#define AI_SIM_SIZE_DARK_FUSION_PROTECTED_MASK_OPPONENT_ROW 0x1
#define AI_SIM_SIZE_DARK_FUSION_PROTECTED_MASK_PLAYER_ROW 0x1
#define AI_SIM_SIZE_DARK_MAGICAL_CIRCLE_TRIGGER_OWNER 0x1
#define AI_SIM_SIZE_DARK_MAGICIAN_CIRCLE_TRIGGER_OWNER 0x1
#define AI_SIM_SIZE_CAPSULE_BANISHED_CARD 0x14
#define AI_SIM_SIZE_EN_ENGAGE_NEO_SPACE_FUSION_ONLY_LOCK 0x1
#define AI_SIM_SIZE_EVIL_ASSAULT_EXTRA_DECK_HERO_ONLY_LOCK 0x1
#define AI_SIM_SIZE_EVIL_ASSAULT_SENT_TO_GY_THIS_TURN 0x1
#define AI_SIM_SIZE_EVIL_ASSAULT_GY_USED_THIS_TURN 0x1
#define AI_SIM_SIZE_FLAVIAN_DECK_SUMMON_MASK 0x1
#define AI_SIM_SIZE_FLAVIAN_BATTLE_PROTECTED_ZONE 0x4
#define AI_SIM_SIZE_FLAVIAN_BATTLE_PROTECTED_ID 0x2
#define AI_SIM_SIZE_FORBIDDEN_CHALICE_NEGATED 0x14
#define AI_SIM_SIZE_FORBIDDEN_DRESS_PROTECTION 0x14
#define AI_SIM_SIZE_ATTACK_LOCK 0x04
#define AI_SIM_SIZE_EFFECT_OPP_END_ATK_DELTA 0x14
#define AI_SIM_SIZE_EFFECT_OPP_END_DEF_DELTA 0x14
/* B3: gXyzOverlayCount[2][MAX_ZONES_IN_ROW] (u8) and gXyzOverlayIds[2][MAX_ZONES_IN_ROW][XYZ_MAX_OVERLAYS] (u16). */
#define AI_SIM_SIZE_XYZ_OVERLAY_COUNT 0x0A
#define AI_SIM_SIZE_XYZ_OVERLAY_IDS 0x64
#define AI_SIM_SIZE_FUSION_DEPLOYMENT_FUSION_ONLY_LOCK 0x1
#define AI_SIM_SIZE_FUSION_DESTINY_DESTROY_STAMPS 0x14
#define AI_SIM_SIZE_FUSION_DESTINY_STAMPED_CARD_IDS 0x28
#define AI_SIM_SIZE_FUSION_DESTINY_DARK_HERO_SPECIAL_SUMMON_LOCK 0x1
#define AI_SIM_SIZE_GADGET_BOX_TOKEN_CONTROLLERS 0x14
#define AI_SIM_SIZE_GENERATION_NEXT_LOCKED_CARD_ID 0x2
#define AI_SIM_SIZE_INSCRIPTION_MODE 0x1
#define AI_SIM_SIZE_INSCRIPTION_TURNS_LEFT 0x1
#define AI_SIM_SIZE_PHOENIX_MAX_TARGETS 0x1
#define AI_SIM_SIZE_PHOENIX_DESTROYED 0x1
#define AI_SIM_SIZE_PHOENIX_HIGHEST_ATK 0x2
#define AI_SIM_SIZE_PHOENIX_PICKING 0x1
#define AI_SIM_SIZE_HARPIES_HUNTING_GROUND_SUMMON_CONTROLLER 0x1
#define AI_SIM_SIZE_HYSTERIC_SIGN_PENDING_DUELIST_MASK 0x1
#define AI_SIM_SIZE_INFECTED_MAIL_DIRECT_ATTACK_TARGET 0x4
#define AI_SIM_SIZE_INFECTED_MAIL_DIRECT_ATTACK_TARGET_ID 0x2
#define AI_SIM_SIZE_INSTANT_CONTACT_STAMPED_CARD_IDS 0x28
#define AI_SIM_SIZE_LEVEL_TUNING_TARGET 0x4
#define AI_SIM_SIZE_LEVEL_TUNING_TARGET_ID 0x2
#define AI_SIM_SIZE_LIGHT_BARRIER_NEGATED 0x2
#define AI_SIM_SIZE_LIGHT_FORCE_NEGATED 0x2
#define AI_SIM_SIZE_LIGHT_FORCE_SPECIAL_SUMMON_LOCKED 0x2
#define AI_SIM_SIZE_MOLTING_ESCAPE_BOOST_CELLS 0x14
#define AI_SIM_SIZE_NEPHE_REQ_ROW 0x1
#define AI_SIM_SIZE_NEPHE_REQ_COL 0x1
#define AI_SIM_SIZE_NEPHE_REQ_SET 0x1
#define AI_SIM_SIZE_NEUTRON_BLAST_ATTACKS_USED 0x1
#define AI_SIM_SIZE_NEUTRON_BLAST_BLOCK_OPP_EFFECTS 0x1
#define AI_SIM_SIZE_OVER_DESTINY_STAMP_ROW 0x1
#define AI_SIM_SIZE_OVER_DESTINY_STAMP_COL 0x1
#define AI_SIM_SIZE_OVER_DESTINY_STAMP_ID 0x2
#define AI_SIM_SIZE_PARALLEL_WORLD_FUSION_SPECIAL_SUMMON_LOCK 0x1
#define AI_SIM_SIZE_SECOND_COIN_TOSS_USED_PLAYER 0x1
#define AI_SIM_SIZE_SECOND_COIN_TOSS_USED_OPPONENT 0x1
#define AI_SIM_SIZE_SHINING_SARCOPHAGUS_SEARCH_USED 0x1
#define AI_SIM_SIZE_SUPREME_KINGS_CASTLE_BATTLE_USED 0x1
#define AI_SIM_SIZE_HERMOS_CHOSEN_FUSION 0x2
#define AI_SIM_SIZE_HERMOS_REQUIRED_TYPE 0x1
#define AI_SIM_SIZE_GAZE_STAMP_ROW 0x1
#define AI_SIM_SIZE_GAZE_STAMP_COL 0x1
#define AI_SIM_SIZE_GAZE_STAMP_ID 0x2
#define AI_SIM_SIZE_GAZE_STAMP_TURNS_LEFT 0x1
#define AI_SIM_SIZE_EFFECT_ATK_DEF_SWAP_UNTIL 0x14
#define AI_SIM_SIZE_HANGMAN_SELF 0x4
#define AI_SIM_SIZE_NAME_LOCK_CARD_ID 0x4
#define AI_SIM_SIZE_EFFECT_SCAN_ATK_DELTA 0x14
#define AI_SIM_SIZE_EFFECT_SCAN_DEF_DELTA 0x14
#define AI_SIM_SIZE_EFFECT_LASTING_DEF_DELTA 0x14
#define AI_SIM_SIZE_EFFECT_EOT_ATK_DELTA 0x14
#define AI_SIM_SIZE_EFFECT_EOT_DEF_DELTA 0x14
#define AI_SIM_SIZE_TRIBUTE_SUMMON_IDS 0x6
#define AI_SIM_SIZE_TRIBUTE_SUMMON_COUNT 0x1
#define AI_SIM_SIZE_COUNTDOWN_TURNS 0x4
#define AI_SIM_SIZE_COUNTDOWN_OWNERS 0x4
#define AI_SIM_SIZE_BATTLE_PHASE_ENDED 0x1
#define AI_SIM_SIZE_TIMED_RULE_LOCKS 0x8
#define AI_SIM_SIZE_MONSTER_LOCKS 0xA0
#define AI_SIM_SIZE_BATTLE_KILL_CARD_IDS 0x4
#define AI_SIM_SIZE_TIMED_GRANT_RULES 0x10
#define AI_SIM_SIZE_TIMED_GRANT_FILTER 0x4
#define AI_SIM_SIZE_MARK_CELL 0xA
#define AI_SIM_SIZE_MARK_CARD_ID 0x14
#define AI_SIM_SIZE_ZONE_LOCK_CELLS 0x14
#define AI_SIM_SIZE_HAND_LEVEL_DELTA_TURN 0x2
#define AI_SIM_SIZE_CELL_BATTLE_KILL 0xA
/* PG38: gEffectTimedSelfLocks u64[2]. */
#define AI_SIM_SIZE_TIMED_SELF_LOCKS 0x10
/* PG40: gEffectEndPhaseReturnIds u16[2][5]. */
/* PG42: gEffectDrawWatch, 3 structs of 6 bytes. */
#define AI_SIM_SIZE_DRAW_WATCH 0x12
/* GB1: gEffectCellGbMarks, u8[2][5]. */
#define AI_SIM_SIZE_CELL_GB_MARKS 0xA

/* DT8a: gNormalSummonedThisTurn, u8[2]. */
#define AI_SIM_SIZE_NORMAL_SUMMONED_THIS_TURN 0x2
/* DT8b: gSynchroMaterialRecord, struct SynchroMaterialRecord[2][5] (12 bytes each). */
#define AI_SIM_SIZE_SYNCHRO_MATERIAL_RECORD 0x78
/* DT9: gNoEffectDamageThisTurn, u8[2]. */
#define AI_SIM_SIZE_NO_EFFECT_DAMAGE_THIS_TURN 0x4
/* DT9 (revision 1): gEffectTurnSerial, u16. */
#define AI_SIM_SIZE_EFFECT_TURN_SERIAL 0x2
extern u16 gEffectTurnSerial;
#define AI_SIM_SIZE_END_PHASE_RETURN_IDS 0x14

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
  b = AiSimEffectBackupOut(b, gEffectOncePerDuelKeys, AI_SIM_SIZE_ONCE_PER_DUEL_KEYS);
  b = AiSimEffectBackupOut(b, gEffectOncePerDuelMask, AI_SIM_SIZE_ONCE_PER_DUEL_MASK);
  b = AiSimEffectBackupOut(b, &gEffectOncePerDuelCount, AI_SIM_SIZE_ONCE_PER_DUEL_COUNT);
  b = AiSimEffectBackupOut(b, &gTourOfDoomPendingBlockFixed, AI_SIM_SIZE_TOUR_OF_DOOM_PENDING);
  b = AiSimEffectBackupOut(b, &gGladiatorBeastBattlePhaseActive, AI_SIM_SIZE_GLADIATOR_BATTLE);
  b = AiSimEffectBackupOut(b, &gDrawhandStandbyPending, AI_SIM_SIZE_DRAWHAND_PENDING);
  b = AiSimEffectBackupOut(b, gJenisDeckMilledThisTurn, AI_SIM_SIZE_JENIS_MILLED);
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
  b = AiSimEffectBackupOut(b, &gHangmanTargetRow, AI_SIM_SIZE_HANGMAN_TARGET_ROW);
  b = AiSimEffectBackupOut(b, &gHangmanBurnTarget, AI_SIM_SIZE_HANGMAN_BURN_TARGET);
  b = AiSimEffectBackupOut(b, &gLamiaHandZone, AI_SIM_SIZE_LAMIA_HAND_ZONE);
  b = AiSimEffectBackupOut(b, &gScoutsProtect, AI_SIM_SIZE_SCOUTS_PROTECT);
  b = AiSimEffectBackupOut(b, &gCrimsonLockFixed, AI_SIM_SIZE_CRIMSON_LOCK_FIXED);
  b = AiSimEffectBackupOut(b, &gCrimsonLockArmed, AI_SIM_SIZE_CRIMSON_LOCK_ARMED);
  b = AiSimEffectBackupOut(b, &gLantronNoDamageDuelist, AI_SIM_SIZE_LANTRON_NO_DAMAGE);
  b = AiSimEffectBackupOut(b, &gDoomLordReturnCardId, AI_SIM_SIZE_DOOM_LORD_CARD_ID);
  b = AiSimEffectBackupOut(b, &gDoomLordReturnOppFixed, AI_SIM_SIZE_DOOM_LORD_OPP_FIXED);
  b = AiSimEffectBackupOut(b, &gDoomLordReturnOwnerFixed, AI_SIM_SIZE_DOOM_LORD_OWNER_FIXED);
  b = AiSimEffectBackupOut(b, &gDoomLordReturnStandbys, AI_SIM_SIZE_DOOM_LORD_STANDBYS);
  b = AiSimEffectBackupOut(b, &gDreamerPendingBanish, AI_SIM_SIZE_DREAMER_PENDING_BANISH);
  b = AiSimEffectBackupOut(b, &gCaptainTenaciousBattleDestroyPending, AI_SIM_SIZE_CAPTAIN_TENACIOUS_PENDING);
  b = AiSimEffectBackupOut(b, &gCuriousPendingController, AI_SIM_SIZE_CURIOUS_PENDING);
  b = AiSimEffectBackupOut(b, &gHeliosDuoPending, AI_SIM_SIZE_HELIOS_DUO_PENDING);
  b = AiSimEffectBackupOut(b, &gDeciderEpPending, AI_SIM_SIZE_DECIDER_EP_PENDING);
  b = AiSimEffectBackupOut(b, &gDynatagMonRow, AI_SIM_SIZE_DYNATAG_MON_ROW);
  b = AiSimEffectBackupOut(b, &gDreadnoughtServantSummonerFixed, AI_SIM_SIZE_SERVANT_SUMMONER_FIXED);
  b = AiSimEffectBackupOut(b, &gDreadnoughtServantGyIndex, AI_SIM_SIZE_SERVANT_GY_INDEX);
  b = AiSimEffectBackupOut(b, &gBrionacBounceRemaining, AI_SIM_SIZE_BRIONAC_BOUNCE);
  b = AiSimEffectBackupOut(b, &gArcanaXvMarkOpt, AI_SIM_SIZE_ARCANA_XV_MARK_OPT);
  b = AiSimEffectBackupOut(b, &gGungnirDestroyRemaining, AI_SIM_SIZE_GUNGNIR_DESTROY);
  b = AiSimEffectBackupOut(b, &gCyberSlashPendingController, AI_SIM_SIZE_CYBER_SLASH_CONTROLLER);
  b = AiSimEffectBackupOut(b, &gCyberSlashPendingCardId, AI_SIM_SIZE_CYBER_SLASH_CARD_ID);
  b = AiSimEffectBackupOut(b, &gCyberSlashPendingFixedRow, AI_SIM_SIZE_CYBER_SLASH_FIXED_ROW);
  b = AiSimEffectBackupOut(b, &gCyberSlashPendingCol, AI_SIM_SIZE_CYBER_SLASH_COL);
  b = AiSimEffectBackupOut(b, &gArmedDragonLv7Pending, AI_SIM_SIZE_ARMED_DRAGON_LV7_PENDING);
  b = AiSimEffectBackupOut(b, &gConductorProtectOptUsed, AI_SIM_SIZE_CONDUCTOR_OPT_USED);
  b = AiSimEffectBackupOut(b, &gDrillLockActive, AI_SIM_SIZE_DRILL_LOCK_ACTIVE);
  b = AiSimEffectBackupOut(b, &gDrillLockedCardId, AI_SIM_SIZE_DRILL_LOCKED_CARD_ID);
  b = AiSimEffectBackupOut(b, &gDrillLockedFixedRow, AI_SIM_SIZE_DRILL_LOCKED_FIXED_ROW);
  b = AiSimEffectBackupOut(b, &gDrillLockedFixedCol, AI_SIM_SIZE_DRILL_LOCKED_FIXED_COL);
  b = AiSimEffectBackupOut(b, &gAncientGearFactoryRevealId, AI_SIM_SIZE_ANCIENT_GEAR_FACTORY_REVEAL_ID);
  b = AiSimEffectBackupOut(b, &gAromaGardenBoostMaskPlayer, AI_SIM_SIZE_AROMA_GARDEN_BOOST_MASK_PLAYER);
  b = AiSimEffectBackupOut(b, &gAromaGardenBoostMaskOpponent, AI_SIM_SIZE_AROMA_GARDEN_BOOST_MASK_OPPONENT);
  b = AiSimEffectBackupOut(b, &gAromaGardenBoostTurnsLeft, AI_SIM_SIZE_AROMA_GARDEN_BOOST_TURNS_LEFT);
  b = AiSimEffectBackupOut(b, &gAromaGardenBoostController, AI_SIM_SIZE_AROMA_GARDEN_BOOST_CONTROLLER);
  b = AiSimEffectBackupOut(b, &gBerserkerSoulDirectDamageFlag, AI_SIM_SIZE_BERSERKER_SOUL_DIRECT_DAMAGE_FLAG);
  b = AiSimEffectBackupOut(b, &gCelestialSwordLeaveBanishCount, AI_SIM_SIZE_CELESTIAL_SWORD_LEAVE_BANISH_COUNT);
  b = AiSimEffectBackupOut(b, &gCelestialSwordLeaveController, AI_SIM_SIZE_CELESTIAL_SWORD_LEAVE_CONTROLLER);
  b = AiSimEffectBackupOut(b, &gChainSummoningExtraPending, AI_SIM_SIZE_CHAIN_SUMMONING_EXTRA_PENDING);
  b = AiSimEffectBackupOut(b, &gChickenGameIgnitionNoResponse, AI_SIM_SIZE_CHICKEN_GAME_IGNITION_NO_RESPONSE);
  b = AiSimEffectBackupOut(b, &gColdWaveLockController, AI_SIM_SIZE_COLD_WAVE_LOCK_CONTROLLER);
  b = AiSimEffectBackupOut(b, &gColdWaveLockActive, AI_SIM_SIZE_COLD_WAVE_LOCK_ACTIVE);
  b = AiSimEffectBackupOut(b, &gColosseumPendingDeckSummonController, AI_SIM_SIZE_COLOSSEUM_PENDING_DECK_SUMMON_CONTROLLER);
  b = AiSimEffectBackupOut(b, &gContactGateFusionOnlyLock, AI_SIM_SIZE_CONTACT_GATE_FUSION_ONLY_LOCK);
  b = AiSimEffectBackupOut(b, &gContactGateFusionReturnController, AI_SIM_SIZE_CONTACT_GATE_FUSION_RETURN_CONTROLLER);
  b = AiSimEffectBackupOut(b, &gCyberneticZoneCardId, AI_SIM_SIZE_CYBERNETIC_ZONE_CARD_ID);
  b = AiSimEffectBackupOut(b, &gCyberneticZoneFixedDuelist, AI_SIM_SIZE_CYBERNETIC_ZONE_FIXED_DUELIST);
  b = AiSimEffectBackupOut(b, &gCyberneticZonePhase, AI_SIM_SIZE_CYBERNETIC_ZONE_PHASE);
  b = AiSimEffectBackupOut(b, &gCyberneticZoneBoardCell, AI_SIM_SIZE_CYBERNETIC_ZONE_BOARD_CELL);
  b = AiSimEffectBackupOut(b, &gDarkFusionProtectedMaskOpponentRow, AI_SIM_SIZE_DARK_FUSION_PROTECTED_MASK_OPPONENT_ROW);
  b = AiSimEffectBackupOut(b, &gDarkFusionProtectedMaskPlayerRow, AI_SIM_SIZE_DARK_FUSION_PROTECTED_MASK_PLAYER_ROW);
  b = AiSimEffectBackupOut(b, &gDarkMagicalCircleTriggerOwner, AI_SIM_SIZE_DARK_MAGICAL_CIRCLE_TRIGGER_OWNER);
  b = AiSimEffectBackupOut(b, &gDarkMagicianCircleTriggerOwner, AI_SIM_SIZE_DARK_MAGICIAN_CIRCLE_TRIGGER_OWNER);
  b = AiSimEffectBackupOut(b, gCapsuleBanishedCard, AI_SIM_SIZE_CAPSULE_BANISHED_CARD);
  b = AiSimEffectBackupOut(b, &gEnEngageNeoSpaceFusionOnlyLock, AI_SIM_SIZE_EN_ENGAGE_NEO_SPACE_FUSION_ONLY_LOCK);
  b = AiSimEffectBackupOut(b, &gEvilAssaultExtraDeckHeroOnlyLock, AI_SIM_SIZE_EVIL_ASSAULT_EXTRA_DECK_HERO_ONLY_LOCK);
  b = AiSimEffectBackupOut(b, &gEvilAssaultSentToGyThisTurn, AI_SIM_SIZE_EVIL_ASSAULT_SENT_TO_GY_THIS_TURN);
  b = AiSimEffectBackupOut(b, &gEvilAssaultGyUsedThisTurn, AI_SIM_SIZE_EVIL_ASSAULT_GY_USED_THIS_TURN);
  b = AiSimEffectBackupOut(b, &gFlavianDeckSummonMask, AI_SIM_SIZE_FLAVIAN_DECK_SUMMON_MASK);
  b = AiSimEffectBackupOut(b, &gFlavianBattleProtectedZone, AI_SIM_SIZE_FLAVIAN_BATTLE_PROTECTED_ZONE);
  b = AiSimEffectBackupOut(b, &gFlavianBattleProtectedId, AI_SIM_SIZE_FLAVIAN_BATTLE_PROTECTED_ID);
  b = AiSimEffectBackupOut(b, gForbiddenChaliceNegated, AI_SIM_SIZE_FORBIDDEN_CHALICE_NEGATED);
  b = AiSimEffectBackupOut(b, gForbiddenDressProtection, AI_SIM_SIZE_FORBIDDEN_DRESS_PROTECTION);
  b = AiSimEffectBackupOut(b, &gFusionDeploymentFusionOnlyLock, AI_SIM_SIZE_FUSION_DEPLOYMENT_FUSION_ONLY_LOCK);
  b = AiSimEffectBackupOut(b, gFusionDestinyDestroyStamps, AI_SIM_SIZE_FUSION_DESTINY_DESTROY_STAMPS);
  b = AiSimEffectBackupOut(b, gFusionDestinyStampedCardIds, AI_SIM_SIZE_FUSION_DESTINY_STAMPED_CARD_IDS);
  b = AiSimEffectBackupOut(b, &gFusionDestinyDarkHeroSpecialSummonLock, AI_SIM_SIZE_FUSION_DESTINY_DARK_HERO_SPECIAL_SUMMON_LOCK);
  b = AiSimEffectBackupOut(b, gGadgetBoxTokenControllers, AI_SIM_SIZE_GADGET_BOX_TOKEN_CONTROLLERS);
  b = AiSimEffectBackupOut(b, &gGenerationNextLockedCardId, AI_SIM_SIZE_GENERATION_NEXT_LOCKED_CARD_ID);
  b = AiSimEffectBackupOut(b, &gInscriptionMode, AI_SIM_SIZE_INSCRIPTION_MODE);
  b = AiSimEffectBackupOut(b, &gInscriptionTurnsLeft, AI_SIM_SIZE_INSCRIPTION_TURNS_LEFT);
  b = AiSimEffectBackupOut(b, &gPhoenixMaxTargets, AI_SIM_SIZE_PHOENIX_MAX_TARGETS);
  b = AiSimEffectBackupOut(b, &gPhoenixDestroyed, AI_SIM_SIZE_PHOENIX_DESTROYED);
  b = AiSimEffectBackupOut(b, &gPhoenixHighestAtk, AI_SIM_SIZE_PHOENIX_HIGHEST_ATK);
  b = AiSimEffectBackupOut(b, &gPhoenixPicking, AI_SIM_SIZE_PHOENIX_PICKING);
  b = AiSimEffectBackupOut(b, &gHarpiesHuntingGroundSummonController, AI_SIM_SIZE_HARPIES_HUNTING_GROUND_SUMMON_CONTROLLER);
  b = AiSimEffectBackupOut(b, &gHystericSignPendingDuelistMask, AI_SIM_SIZE_HYSTERIC_SIGN_PENDING_DUELIST_MASK);
  b = AiSimEffectBackupOut(b, &gInfectedMailDirectAttackTarget, AI_SIM_SIZE_INFECTED_MAIL_DIRECT_ATTACK_TARGET);
  b = AiSimEffectBackupOut(b, &gInfectedMailDirectAttackTargetId, AI_SIM_SIZE_INFECTED_MAIL_DIRECT_ATTACK_TARGET_ID);
  b = AiSimEffectBackupOut(b, gInstantContactStampedCardIds, AI_SIM_SIZE_INSTANT_CONTACT_STAMPED_CARD_IDS);
  b = AiSimEffectBackupOut(b, &gLevelTuningTarget, AI_SIM_SIZE_LEVEL_TUNING_TARGET);
  b = AiSimEffectBackupOut(b, &gLevelTuningTargetId, AI_SIM_SIZE_LEVEL_TUNING_TARGET_ID);
  b = AiSimEffectBackupOut(b, gLightBarrierNegated, AI_SIM_SIZE_LIGHT_BARRIER_NEGATED);
  b = AiSimEffectBackupOut(b, gLightForceNegated, AI_SIM_SIZE_LIGHT_FORCE_NEGATED);
  b = AiSimEffectBackupOut(b, gLightForceSpecialSummonLocked, AI_SIM_SIZE_LIGHT_FORCE_SPECIAL_SUMMON_LOCKED);
  b = AiSimEffectBackupOut(b, gMoltingEscapeBoostCells, AI_SIM_SIZE_MOLTING_ESCAPE_BOOST_CELLS);
  b = AiSimEffectBackupOut(b, &gNepheReqRow, AI_SIM_SIZE_NEPHE_REQ_ROW);
  b = AiSimEffectBackupOut(b, &gNepheReqCol, AI_SIM_SIZE_NEPHE_REQ_COL);
  b = AiSimEffectBackupOut(b, &gNepheReqSet, AI_SIM_SIZE_NEPHE_REQ_SET);
  b = AiSimEffectBackupOut(b, &gNeutronBlastAttacksUsed, AI_SIM_SIZE_NEUTRON_BLAST_ATTACKS_USED);
  b = AiSimEffectBackupOut(b, &gNeutronBlastBlockOppEffects, AI_SIM_SIZE_NEUTRON_BLAST_BLOCK_OPP_EFFECTS);
  b = AiSimEffectBackupOut(b, &gOverDestinyStampRow, AI_SIM_SIZE_OVER_DESTINY_STAMP_ROW);
  b = AiSimEffectBackupOut(b, &gOverDestinyStampCol, AI_SIM_SIZE_OVER_DESTINY_STAMP_COL);
  b = AiSimEffectBackupOut(b, &gOverDestinyStampId, AI_SIM_SIZE_OVER_DESTINY_STAMP_ID);
  b = AiSimEffectBackupOut(b, &gParallelWorldFusionSpecialSummonLock, AI_SIM_SIZE_PARALLEL_WORLD_FUSION_SPECIAL_SUMMON_LOCK);
  b = AiSimEffectBackupOut(b, &gSecondCoinTossUsedPlayer, AI_SIM_SIZE_SECOND_COIN_TOSS_USED_PLAYER);
  b = AiSimEffectBackupOut(b, &gSecondCoinTossUsedOpponent, AI_SIM_SIZE_SECOND_COIN_TOSS_USED_OPPONENT);
  b = AiSimEffectBackupOut(b, &gShiningSarcophagusSearchUsed, AI_SIM_SIZE_SHINING_SARCOPHAGUS_SEARCH_USED);
  b = AiSimEffectBackupOut(b, &gSupremeKingsCastleBattleUsed, AI_SIM_SIZE_SUPREME_KINGS_CASTLE_BATTLE_USED);
  b = AiSimEffectBackupOut(b, &gHermosChosenFusion, AI_SIM_SIZE_HERMOS_CHOSEN_FUSION);
  b = AiSimEffectBackupOut(b, &gHermosRequiredType, AI_SIM_SIZE_HERMOS_REQUIRED_TYPE);
  b = AiSimEffectBackupOut(b, &gGazeStampRow, AI_SIM_SIZE_GAZE_STAMP_ROW);
  b = AiSimEffectBackupOut(b, &gGazeStampCol, AI_SIM_SIZE_GAZE_STAMP_COL);
  b = AiSimEffectBackupOut(b, &gGazeStampId, AI_SIM_SIZE_GAZE_STAMP_ID);
  b = AiSimEffectBackupOut(b, &gGazeStampTurnsLeft, AI_SIM_SIZE_GAZE_STAMP_TURNS_LEFT);
  b = AiSimEffectBackupOut(b, gEffectAtkDefSwapUntil, AI_SIM_SIZE_EFFECT_ATK_DEF_SWAP_UNTIL);
  b = AiSimEffectBackupOut(b, &gHangmanSelf, AI_SIM_SIZE_HANGMAN_SELF);
  b = AiSimEffectBackupOut(b, gNameLockCardId, AI_SIM_SIZE_NAME_LOCK_CARD_ID);
  b = AiSimEffectBackupOut(b, gEffectScanAtkDelta, AI_SIM_SIZE_EFFECT_SCAN_ATK_DELTA);
  b = AiSimEffectBackupOut(b, gEffectScanDefDelta, AI_SIM_SIZE_EFFECT_SCAN_DEF_DELTA);
  b = AiSimEffectBackupOut(b, gEffectLastingDefDelta, AI_SIM_SIZE_EFFECT_LASTING_DEF_DELTA);
  b = AiSimEffectBackupOut(b, gEffectEotAtkDelta, AI_SIM_SIZE_EFFECT_EOT_ATK_DELTA);
  b = AiSimEffectBackupOut(b, gEffectEotDefDelta, AI_SIM_SIZE_EFFECT_EOT_DEF_DELTA);
  b = AiSimEffectBackupOut(b, gTributeSummonTributedIds, AI_SIM_SIZE_TRIBUTE_SUMMON_IDS);
  b = AiSimEffectBackupOut(b, &gTributeSummonTributedCount, AI_SIM_SIZE_TRIBUTE_SUMMON_COUNT);
  b = AiSimEffectBackupOut(b, gEffectCountdownTurns, AI_SIM_SIZE_COUNTDOWN_TURNS);
  b = AiSimEffectBackupOut(b, gEffectCountdownOwners, AI_SIM_SIZE_COUNTDOWN_OWNERS);
  b = AiSimEffectBackupOut(b, &gEffectBattlePhaseEnded, AI_SIM_SIZE_BATTLE_PHASE_ENDED);
  b = AiSimEffectBackupOut(b, &gEffectTimedRuleLocks, AI_SIM_SIZE_TIMED_RULE_LOCKS);
  b = AiSimEffectBackupOut(b, gEffectMonsterLocks, AI_SIM_SIZE_MONSTER_LOCKS);
  b = AiSimEffectBackupOut(b, gEffectBattleKillCardIds, AI_SIM_SIZE_BATTLE_KILL_CARD_IDS);
  b = AiSimEffectBackupOut(b, gEffectTimedGrantRules, AI_SIM_SIZE_TIMED_GRANT_RULES);
  b = AiSimEffectBackupOut(b, gEffectTimedGrantFilter, AI_SIM_SIZE_TIMED_GRANT_FILTER);
  b = AiSimEffectBackupOut(b, gEffectMarkCell, AI_SIM_SIZE_MARK_CELL);
  b = AiSimEffectBackupOut(b, gEffectMarkCardId, AI_SIM_SIZE_MARK_CARD_ID);
  b = AiSimEffectBackupOut(b, gEffectZoneLockCells, AI_SIM_SIZE_ZONE_LOCK_CELLS);
  b = AiSimEffectBackupOut(b, gHandLevelDeltaTurn, AI_SIM_SIZE_HAND_LEVEL_DELTA_TURN);
  b = AiSimEffectBackupOut(b, gEffectCellBattleKill, AI_SIM_SIZE_CELL_BATTLE_KILL);
  b = AiSimEffectBackupOut(b, gEffectTimedSelfLocks, AI_SIM_SIZE_TIMED_SELF_LOCKS);
  b = AiSimEffectBackupOut(b, gEffectEndPhaseReturnIds, AI_SIM_SIZE_END_PHASE_RETURN_IDS);
  b = AiSimEffectBackupOut(b, gEffectDrawWatch, AI_SIM_SIZE_DRAW_WATCH);
  b = AiSimEffectBackupOut(b, gEffectCellGbMarks, AI_SIM_SIZE_CELL_GB_MARKS);
  b = AiSimEffectBackupOut(b, gEffectAttackLock, AI_SIM_SIZE_ATTACK_LOCK);
  b = AiSimEffectBackupOut(b, gEffectOppEndAtkDelta, AI_SIM_SIZE_EFFECT_OPP_END_ATK_DELTA);
  b = AiSimEffectBackupOut(b, gEffectOppEndDefDelta, AI_SIM_SIZE_EFFECT_OPP_END_DEF_DELTA);
  b = AiSimEffectBackupOut(b, gXyzOverlayCount, AI_SIM_SIZE_XYZ_OVERLAY_COUNT);
  b = AiSimEffectBackupOut(b, gXyzOverlayIds, AI_SIM_SIZE_XYZ_OVERLAY_IDS);
  b = AiSimEffectBackupOut(b, &gEffectAttackTargetId, AI_SIM_SIZE_ATTACK_TARGET_ID);
  b = AiSimEffectBackupOut(b, &gEffectAttackTargetRow, AI_SIM_SIZE_ATTACK_TARGET_ROW);
  b = AiSimEffectBackupOut(b, &gEffectAttackTargetCol, AI_SIM_SIZE_ATTACK_TARGET_COL);
  b = AiSimEffectBackupOut(b, gNormalSummonedThisTurn, AI_SIM_SIZE_NORMAL_SUMMONED_THIS_TURN);
  b = AiSimEffectBackupOut(b, gSynchroMaterialRecord, AI_SIM_SIZE_SYNCHRO_MATERIAL_RECORD);
  b = AiSimEffectBackupOut(b, gNoEffectDamageThisTurn, AI_SIM_SIZE_NO_EFFECT_DAMAGE_THIS_TURN);
  b = AiSimEffectBackupOut(b, &gEffectTurnSerial, AI_SIM_SIZE_EFFECT_TURN_SERIAL);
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
  b = AiSimEffectBackupIn(b, gEffectOncePerDuelKeys, AI_SIM_SIZE_ONCE_PER_DUEL_KEYS);
  b = AiSimEffectBackupIn(b, gEffectOncePerDuelMask, AI_SIM_SIZE_ONCE_PER_DUEL_MASK);
  b = AiSimEffectBackupIn(b, &gEffectOncePerDuelCount, AI_SIM_SIZE_ONCE_PER_DUEL_COUNT);
  b = AiSimEffectBackupIn(b, &gTourOfDoomPendingBlockFixed, AI_SIM_SIZE_TOUR_OF_DOOM_PENDING);
  b = AiSimEffectBackupIn(b, &gGladiatorBeastBattlePhaseActive, AI_SIM_SIZE_GLADIATOR_BATTLE);
  b = AiSimEffectBackupIn(b, &gDrawhandStandbyPending, AI_SIM_SIZE_DRAWHAND_PENDING);
  b = AiSimEffectBackupIn(b, gJenisDeckMilledThisTurn, AI_SIM_SIZE_JENIS_MILLED);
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
  b = AiSimEffectBackupIn(b, &gHangmanTargetRow, AI_SIM_SIZE_HANGMAN_TARGET_ROW);
  b = AiSimEffectBackupIn(b, &gHangmanBurnTarget, AI_SIM_SIZE_HANGMAN_BURN_TARGET);
  b = AiSimEffectBackupIn(b, &gLamiaHandZone, AI_SIM_SIZE_LAMIA_HAND_ZONE);
  b = AiSimEffectBackupIn(b, &gScoutsProtect, AI_SIM_SIZE_SCOUTS_PROTECT);
  b = AiSimEffectBackupIn(b, &gCrimsonLockFixed, AI_SIM_SIZE_CRIMSON_LOCK_FIXED);
  b = AiSimEffectBackupIn(b, &gCrimsonLockArmed, AI_SIM_SIZE_CRIMSON_LOCK_ARMED);
  b = AiSimEffectBackupIn(b, &gLantronNoDamageDuelist, AI_SIM_SIZE_LANTRON_NO_DAMAGE);
  b = AiSimEffectBackupIn(b, &gDoomLordReturnCardId, AI_SIM_SIZE_DOOM_LORD_CARD_ID);
  b = AiSimEffectBackupIn(b, &gDoomLordReturnOppFixed, AI_SIM_SIZE_DOOM_LORD_OPP_FIXED);
  b = AiSimEffectBackupIn(b, &gDoomLordReturnOwnerFixed, AI_SIM_SIZE_DOOM_LORD_OWNER_FIXED);
  b = AiSimEffectBackupIn(b, &gDoomLordReturnStandbys, AI_SIM_SIZE_DOOM_LORD_STANDBYS);
  b = AiSimEffectBackupIn(b, &gDreamerPendingBanish, AI_SIM_SIZE_DREAMER_PENDING_BANISH);
  b = AiSimEffectBackupIn(b, &gCaptainTenaciousBattleDestroyPending, AI_SIM_SIZE_CAPTAIN_TENACIOUS_PENDING);
  b = AiSimEffectBackupIn(b, &gCuriousPendingController, AI_SIM_SIZE_CURIOUS_PENDING);
  b = AiSimEffectBackupIn(b, &gHeliosDuoPending, AI_SIM_SIZE_HELIOS_DUO_PENDING);
  b = AiSimEffectBackupIn(b, &gDeciderEpPending, AI_SIM_SIZE_DECIDER_EP_PENDING);
  b = AiSimEffectBackupIn(b, &gDynatagMonRow, AI_SIM_SIZE_DYNATAG_MON_ROW);
  b = AiSimEffectBackupIn(b, &gDreadnoughtServantSummonerFixed, AI_SIM_SIZE_SERVANT_SUMMONER_FIXED);
  b = AiSimEffectBackupIn(b, &gDreadnoughtServantGyIndex, AI_SIM_SIZE_SERVANT_GY_INDEX);
  b = AiSimEffectBackupIn(b, &gBrionacBounceRemaining, AI_SIM_SIZE_BRIONAC_BOUNCE);
  b = AiSimEffectBackupIn(b, &gArcanaXvMarkOpt, AI_SIM_SIZE_ARCANA_XV_MARK_OPT);
  b = AiSimEffectBackupIn(b, &gGungnirDestroyRemaining, AI_SIM_SIZE_GUNGNIR_DESTROY);
  b = AiSimEffectBackupIn(b, &gCyberSlashPendingController, AI_SIM_SIZE_CYBER_SLASH_CONTROLLER);
  b = AiSimEffectBackupIn(b, &gCyberSlashPendingCardId, AI_SIM_SIZE_CYBER_SLASH_CARD_ID);
  b = AiSimEffectBackupIn(b, &gCyberSlashPendingFixedRow, AI_SIM_SIZE_CYBER_SLASH_FIXED_ROW);
  b = AiSimEffectBackupIn(b, &gCyberSlashPendingCol, AI_SIM_SIZE_CYBER_SLASH_COL);
  b = AiSimEffectBackupIn(b, &gArmedDragonLv7Pending, AI_SIM_SIZE_ARMED_DRAGON_LV7_PENDING);
  b = AiSimEffectBackupIn(b, &gConductorProtectOptUsed, AI_SIM_SIZE_CONDUCTOR_OPT_USED);
  b = AiSimEffectBackupIn(b, &gDrillLockActive, AI_SIM_SIZE_DRILL_LOCK_ACTIVE);
  b = AiSimEffectBackupIn(b, &gDrillLockedCardId, AI_SIM_SIZE_DRILL_LOCKED_CARD_ID);
  b = AiSimEffectBackupIn(b, &gDrillLockedFixedRow, AI_SIM_SIZE_DRILL_LOCKED_FIXED_ROW);
  b = AiSimEffectBackupIn(b, &gDrillLockedFixedCol, AI_SIM_SIZE_DRILL_LOCKED_FIXED_COL);
  b = AiSimEffectBackupIn(b, &gAncientGearFactoryRevealId, AI_SIM_SIZE_ANCIENT_GEAR_FACTORY_REVEAL_ID);
  b = AiSimEffectBackupIn(b, &gAromaGardenBoostMaskPlayer, AI_SIM_SIZE_AROMA_GARDEN_BOOST_MASK_PLAYER);
  b = AiSimEffectBackupIn(b, &gAromaGardenBoostMaskOpponent, AI_SIM_SIZE_AROMA_GARDEN_BOOST_MASK_OPPONENT);
  b = AiSimEffectBackupIn(b, &gAromaGardenBoostTurnsLeft, AI_SIM_SIZE_AROMA_GARDEN_BOOST_TURNS_LEFT);
  b = AiSimEffectBackupIn(b, &gAromaGardenBoostController, AI_SIM_SIZE_AROMA_GARDEN_BOOST_CONTROLLER);
  b = AiSimEffectBackupIn(b, &gBerserkerSoulDirectDamageFlag, AI_SIM_SIZE_BERSERKER_SOUL_DIRECT_DAMAGE_FLAG);
  b = AiSimEffectBackupIn(b, &gCelestialSwordLeaveBanishCount, AI_SIM_SIZE_CELESTIAL_SWORD_LEAVE_BANISH_COUNT);
  b = AiSimEffectBackupIn(b, &gCelestialSwordLeaveController, AI_SIM_SIZE_CELESTIAL_SWORD_LEAVE_CONTROLLER);
  b = AiSimEffectBackupIn(b, &gChainSummoningExtraPending, AI_SIM_SIZE_CHAIN_SUMMONING_EXTRA_PENDING);
  b = AiSimEffectBackupIn(b, &gChickenGameIgnitionNoResponse, AI_SIM_SIZE_CHICKEN_GAME_IGNITION_NO_RESPONSE);
  b = AiSimEffectBackupIn(b, &gColdWaveLockController, AI_SIM_SIZE_COLD_WAVE_LOCK_CONTROLLER);
  b = AiSimEffectBackupIn(b, &gColdWaveLockActive, AI_SIM_SIZE_COLD_WAVE_LOCK_ACTIVE);
  b = AiSimEffectBackupIn(b, &gColosseumPendingDeckSummonController, AI_SIM_SIZE_COLOSSEUM_PENDING_DECK_SUMMON_CONTROLLER);
  b = AiSimEffectBackupIn(b, &gContactGateFusionOnlyLock, AI_SIM_SIZE_CONTACT_GATE_FUSION_ONLY_LOCK);
  b = AiSimEffectBackupIn(b, &gContactGateFusionReturnController, AI_SIM_SIZE_CONTACT_GATE_FUSION_RETURN_CONTROLLER);
  b = AiSimEffectBackupIn(b, &gCyberneticZoneCardId, AI_SIM_SIZE_CYBERNETIC_ZONE_CARD_ID);
  b = AiSimEffectBackupIn(b, &gCyberneticZoneFixedDuelist, AI_SIM_SIZE_CYBERNETIC_ZONE_FIXED_DUELIST);
  b = AiSimEffectBackupIn(b, &gCyberneticZonePhase, AI_SIM_SIZE_CYBERNETIC_ZONE_PHASE);
  b = AiSimEffectBackupIn(b, &gCyberneticZoneBoardCell, AI_SIM_SIZE_CYBERNETIC_ZONE_BOARD_CELL);
  b = AiSimEffectBackupIn(b, &gDarkFusionProtectedMaskOpponentRow, AI_SIM_SIZE_DARK_FUSION_PROTECTED_MASK_OPPONENT_ROW);
  b = AiSimEffectBackupIn(b, &gDarkFusionProtectedMaskPlayerRow, AI_SIM_SIZE_DARK_FUSION_PROTECTED_MASK_PLAYER_ROW);
  b = AiSimEffectBackupIn(b, &gDarkMagicalCircleTriggerOwner, AI_SIM_SIZE_DARK_MAGICAL_CIRCLE_TRIGGER_OWNER);
  b = AiSimEffectBackupIn(b, &gDarkMagicianCircleTriggerOwner, AI_SIM_SIZE_DARK_MAGICIAN_CIRCLE_TRIGGER_OWNER);
  b = AiSimEffectBackupIn(b, gCapsuleBanishedCard, AI_SIM_SIZE_CAPSULE_BANISHED_CARD);
  b = AiSimEffectBackupIn(b, &gEnEngageNeoSpaceFusionOnlyLock, AI_SIM_SIZE_EN_ENGAGE_NEO_SPACE_FUSION_ONLY_LOCK);
  b = AiSimEffectBackupIn(b, &gEvilAssaultExtraDeckHeroOnlyLock, AI_SIM_SIZE_EVIL_ASSAULT_EXTRA_DECK_HERO_ONLY_LOCK);
  b = AiSimEffectBackupIn(b, &gEvilAssaultSentToGyThisTurn, AI_SIM_SIZE_EVIL_ASSAULT_SENT_TO_GY_THIS_TURN);
  b = AiSimEffectBackupIn(b, &gEvilAssaultGyUsedThisTurn, AI_SIM_SIZE_EVIL_ASSAULT_GY_USED_THIS_TURN);
  b = AiSimEffectBackupIn(b, &gFlavianDeckSummonMask, AI_SIM_SIZE_FLAVIAN_DECK_SUMMON_MASK);
  b = AiSimEffectBackupIn(b, &gFlavianBattleProtectedZone, AI_SIM_SIZE_FLAVIAN_BATTLE_PROTECTED_ZONE);
  b = AiSimEffectBackupIn(b, &gFlavianBattleProtectedId, AI_SIM_SIZE_FLAVIAN_BATTLE_PROTECTED_ID);
  b = AiSimEffectBackupIn(b, gForbiddenChaliceNegated, AI_SIM_SIZE_FORBIDDEN_CHALICE_NEGATED);
  b = AiSimEffectBackupIn(b, gForbiddenDressProtection, AI_SIM_SIZE_FORBIDDEN_DRESS_PROTECTION);
  b = AiSimEffectBackupIn(b, &gFusionDeploymentFusionOnlyLock, AI_SIM_SIZE_FUSION_DEPLOYMENT_FUSION_ONLY_LOCK);
  b = AiSimEffectBackupIn(b, gFusionDestinyDestroyStamps, AI_SIM_SIZE_FUSION_DESTINY_DESTROY_STAMPS);
  b = AiSimEffectBackupIn(b, gFusionDestinyStampedCardIds, AI_SIM_SIZE_FUSION_DESTINY_STAMPED_CARD_IDS);
  b = AiSimEffectBackupIn(b, &gFusionDestinyDarkHeroSpecialSummonLock, AI_SIM_SIZE_FUSION_DESTINY_DARK_HERO_SPECIAL_SUMMON_LOCK);
  b = AiSimEffectBackupIn(b, gGadgetBoxTokenControllers, AI_SIM_SIZE_GADGET_BOX_TOKEN_CONTROLLERS);
  b = AiSimEffectBackupIn(b, &gGenerationNextLockedCardId, AI_SIM_SIZE_GENERATION_NEXT_LOCKED_CARD_ID);
  b = AiSimEffectBackupIn(b, &gInscriptionMode, AI_SIM_SIZE_INSCRIPTION_MODE);
  b = AiSimEffectBackupIn(b, &gInscriptionTurnsLeft, AI_SIM_SIZE_INSCRIPTION_TURNS_LEFT);
  b = AiSimEffectBackupIn(b, &gPhoenixMaxTargets, AI_SIM_SIZE_PHOENIX_MAX_TARGETS);
  b = AiSimEffectBackupIn(b, &gPhoenixDestroyed, AI_SIM_SIZE_PHOENIX_DESTROYED);
  b = AiSimEffectBackupIn(b, &gPhoenixHighestAtk, AI_SIM_SIZE_PHOENIX_HIGHEST_ATK);
  b = AiSimEffectBackupIn(b, &gPhoenixPicking, AI_SIM_SIZE_PHOENIX_PICKING);
  b = AiSimEffectBackupIn(b, &gHarpiesHuntingGroundSummonController, AI_SIM_SIZE_HARPIES_HUNTING_GROUND_SUMMON_CONTROLLER);
  b = AiSimEffectBackupIn(b, &gHystericSignPendingDuelistMask, AI_SIM_SIZE_HYSTERIC_SIGN_PENDING_DUELIST_MASK);
  b = AiSimEffectBackupIn(b, &gInfectedMailDirectAttackTarget, AI_SIM_SIZE_INFECTED_MAIL_DIRECT_ATTACK_TARGET);
  b = AiSimEffectBackupIn(b, &gInfectedMailDirectAttackTargetId, AI_SIM_SIZE_INFECTED_MAIL_DIRECT_ATTACK_TARGET_ID);
  b = AiSimEffectBackupIn(b, gInstantContactStampedCardIds, AI_SIM_SIZE_INSTANT_CONTACT_STAMPED_CARD_IDS);
  b = AiSimEffectBackupIn(b, &gLevelTuningTarget, AI_SIM_SIZE_LEVEL_TUNING_TARGET);
  b = AiSimEffectBackupIn(b, &gLevelTuningTargetId, AI_SIM_SIZE_LEVEL_TUNING_TARGET_ID);
  b = AiSimEffectBackupIn(b, gLightBarrierNegated, AI_SIM_SIZE_LIGHT_BARRIER_NEGATED);
  b = AiSimEffectBackupIn(b, gLightForceNegated, AI_SIM_SIZE_LIGHT_FORCE_NEGATED);
  b = AiSimEffectBackupIn(b, gLightForceSpecialSummonLocked, AI_SIM_SIZE_LIGHT_FORCE_SPECIAL_SUMMON_LOCKED);
  b = AiSimEffectBackupIn(b, gMoltingEscapeBoostCells, AI_SIM_SIZE_MOLTING_ESCAPE_BOOST_CELLS);
  b = AiSimEffectBackupIn(b, &gNepheReqRow, AI_SIM_SIZE_NEPHE_REQ_ROW);
  b = AiSimEffectBackupIn(b, &gNepheReqCol, AI_SIM_SIZE_NEPHE_REQ_COL);
  b = AiSimEffectBackupIn(b, &gNepheReqSet, AI_SIM_SIZE_NEPHE_REQ_SET);
  b = AiSimEffectBackupIn(b, &gNeutronBlastAttacksUsed, AI_SIM_SIZE_NEUTRON_BLAST_ATTACKS_USED);
  b = AiSimEffectBackupIn(b, &gNeutronBlastBlockOppEffects, AI_SIM_SIZE_NEUTRON_BLAST_BLOCK_OPP_EFFECTS);
  b = AiSimEffectBackupIn(b, &gOverDestinyStampRow, AI_SIM_SIZE_OVER_DESTINY_STAMP_ROW);
  b = AiSimEffectBackupIn(b, &gOverDestinyStampCol, AI_SIM_SIZE_OVER_DESTINY_STAMP_COL);
  b = AiSimEffectBackupIn(b, &gOverDestinyStampId, AI_SIM_SIZE_OVER_DESTINY_STAMP_ID);
  b = AiSimEffectBackupIn(b, &gParallelWorldFusionSpecialSummonLock, AI_SIM_SIZE_PARALLEL_WORLD_FUSION_SPECIAL_SUMMON_LOCK);
  b = AiSimEffectBackupIn(b, &gSecondCoinTossUsedPlayer, AI_SIM_SIZE_SECOND_COIN_TOSS_USED_PLAYER);
  b = AiSimEffectBackupIn(b, &gSecondCoinTossUsedOpponent, AI_SIM_SIZE_SECOND_COIN_TOSS_USED_OPPONENT);
  b = AiSimEffectBackupIn(b, &gShiningSarcophagusSearchUsed, AI_SIM_SIZE_SHINING_SARCOPHAGUS_SEARCH_USED);
  b = AiSimEffectBackupIn(b, &gSupremeKingsCastleBattleUsed, AI_SIM_SIZE_SUPREME_KINGS_CASTLE_BATTLE_USED);
  b = AiSimEffectBackupIn(b, &gHermosChosenFusion, AI_SIM_SIZE_HERMOS_CHOSEN_FUSION);
  b = AiSimEffectBackupIn(b, &gHermosRequiredType, AI_SIM_SIZE_HERMOS_REQUIRED_TYPE);
  b = AiSimEffectBackupIn(b, &gGazeStampRow, AI_SIM_SIZE_GAZE_STAMP_ROW);
  b = AiSimEffectBackupIn(b, &gGazeStampCol, AI_SIM_SIZE_GAZE_STAMP_COL);
  b = AiSimEffectBackupIn(b, &gGazeStampId, AI_SIM_SIZE_GAZE_STAMP_ID);
  b = AiSimEffectBackupIn(b, &gGazeStampTurnsLeft, AI_SIM_SIZE_GAZE_STAMP_TURNS_LEFT);
  b = AiSimEffectBackupIn(b, gEffectAtkDefSwapUntil, AI_SIM_SIZE_EFFECT_ATK_DEF_SWAP_UNTIL);
  b = AiSimEffectBackupIn(b, &gHangmanSelf, AI_SIM_SIZE_HANGMAN_SELF);
  b = AiSimEffectBackupIn(b, gNameLockCardId, AI_SIM_SIZE_NAME_LOCK_CARD_ID);
  b = AiSimEffectBackupIn(b, gEffectScanAtkDelta, AI_SIM_SIZE_EFFECT_SCAN_ATK_DELTA);
  b = AiSimEffectBackupIn(b, gEffectScanDefDelta, AI_SIM_SIZE_EFFECT_SCAN_DEF_DELTA);
  b = AiSimEffectBackupIn(b, gEffectLastingDefDelta, AI_SIM_SIZE_EFFECT_LASTING_DEF_DELTA);
  b = AiSimEffectBackupIn(b, gEffectEotAtkDelta, AI_SIM_SIZE_EFFECT_EOT_ATK_DELTA);
  b = AiSimEffectBackupIn(b, gEffectEotDefDelta, AI_SIM_SIZE_EFFECT_EOT_DEF_DELTA);
  b = AiSimEffectBackupIn(b, gTributeSummonTributedIds, AI_SIM_SIZE_TRIBUTE_SUMMON_IDS);
  b = AiSimEffectBackupIn(b, &gTributeSummonTributedCount, AI_SIM_SIZE_TRIBUTE_SUMMON_COUNT);
  b = AiSimEffectBackupIn(b, gEffectCountdownTurns, AI_SIM_SIZE_COUNTDOWN_TURNS);
  b = AiSimEffectBackupIn(b, gEffectCountdownOwners, AI_SIM_SIZE_COUNTDOWN_OWNERS);
  b = AiSimEffectBackupIn(b, &gEffectBattlePhaseEnded, AI_SIM_SIZE_BATTLE_PHASE_ENDED);
  b = AiSimEffectBackupIn(b, &gEffectTimedRuleLocks, AI_SIM_SIZE_TIMED_RULE_LOCKS);
  b = AiSimEffectBackupIn(b, gEffectMonsterLocks, AI_SIM_SIZE_MONSTER_LOCKS);
  b = AiSimEffectBackupIn(b, gEffectBattleKillCardIds, AI_SIM_SIZE_BATTLE_KILL_CARD_IDS);
  b = AiSimEffectBackupIn(b, gEffectTimedGrantRules, AI_SIM_SIZE_TIMED_GRANT_RULES);
  b = AiSimEffectBackupIn(b, gEffectTimedGrantFilter, AI_SIM_SIZE_TIMED_GRANT_FILTER);
  b = AiSimEffectBackupIn(b, gEffectMarkCell, AI_SIM_SIZE_MARK_CELL);
  b = AiSimEffectBackupIn(b, gEffectMarkCardId, AI_SIM_SIZE_MARK_CARD_ID);
  b = AiSimEffectBackupIn(b, gEffectZoneLockCells, AI_SIM_SIZE_ZONE_LOCK_CELLS);
  b = AiSimEffectBackupIn(b, gHandLevelDeltaTurn, AI_SIM_SIZE_HAND_LEVEL_DELTA_TURN);
  b = AiSimEffectBackupIn(b, gEffectCellBattleKill, AI_SIM_SIZE_CELL_BATTLE_KILL);
  b = AiSimEffectBackupIn(b, gEffectTimedSelfLocks, AI_SIM_SIZE_TIMED_SELF_LOCKS);
  b = AiSimEffectBackupIn(b, gEffectEndPhaseReturnIds, AI_SIM_SIZE_END_PHASE_RETURN_IDS);
  b = AiSimEffectBackupIn(b, gEffectDrawWatch, AI_SIM_SIZE_DRAW_WATCH);
  b = AiSimEffectBackupIn(b, gEffectCellGbMarks, AI_SIM_SIZE_CELL_GB_MARKS);
  b = AiSimEffectBackupIn(b, gEffectAttackLock, AI_SIM_SIZE_ATTACK_LOCK);
  b = AiSimEffectBackupIn(b, gEffectOppEndAtkDelta, AI_SIM_SIZE_EFFECT_OPP_END_ATK_DELTA);
  b = AiSimEffectBackupIn(b, gEffectOppEndDefDelta, AI_SIM_SIZE_EFFECT_OPP_END_DEF_DELTA);
  b = AiSimEffectBackupIn(b, gXyzOverlayCount, AI_SIM_SIZE_XYZ_OVERLAY_COUNT);
  b = AiSimEffectBackupIn(b, gXyzOverlayIds, AI_SIM_SIZE_XYZ_OVERLAY_IDS);
  b = AiSimEffectBackupIn(b, &gEffectAttackTargetId, AI_SIM_SIZE_ATTACK_TARGET_ID);
  b = AiSimEffectBackupIn(b, &gEffectAttackTargetRow, AI_SIM_SIZE_ATTACK_TARGET_ROW);
  b = AiSimEffectBackupIn(b, &gEffectAttackTargetCol, AI_SIM_SIZE_ATTACK_TARGET_COL);
  b = AiSimEffectBackupIn(b, gNormalSummonedThisTurn, AI_SIM_SIZE_NORMAL_SUMMONED_THIS_TURN);
  b = AiSimEffectBackupIn(b, gSynchroMaterialRecord, AI_SIM_SIZE_SYNCHRO_MATERIAL_RECORD);
  b = AiSimEffectBackupIn(b, gNoEffectDamageThisTurn, AI_SIM_SIZE_NO_EFFECT_DAMAGE_THIS_TURN);
  b = AiSimEffectBackupIn(b, &gEffectTurnSerial, AI_SIM_SIZE_EFFECT_TURN_SERIAL);
}
