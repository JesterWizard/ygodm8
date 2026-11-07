#!/usr/bin/env python3
"""The AI simulation effect-table backup (src_custom/ai_sim_effect_backup.c).

Parses the module source, the ram map and the header to check that every effect table the simulation can change is saved
and restored (same order, same sizes as the ram map), that the buffer size is the sum of those sizes, and that the AI
replacement calls Save and Restore.
"""

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MODULE = ROOT / "src_custom" / "ai_sim_effect_backup.c"
HEADER = ROOT / "include" / "ai_sim_effect_backup.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
HOOKS = ROOT / "src_custom" / "ai_simulation_hooks.c"

# (table symbol, size constant used in the module, ram map size token) in backup order.
EXPECTED_TABLES = [
    ("gEffectZoneCounters", "AI_SIM_SIZE_ZONE_COUNTERS", "gEffectZoneCounters"),
    ("gEffectBindings", "AI_SIM_SIZE_BINDINGS", "gEffectBindings"),
    ("gEffectDelayedDestroyIds", "AI_SIM_SIZE_DELAYED_DESTROY_IDS", "gEffectDelayedDestroyIds"),
    ("gEffectSpecialSummoned", "AI_SIM_SIZE_SPECIAL_SUMMONED", "gEffectSpecialSummoned"),
    ("gEffectAtkScaleDelta", "AI_SIM_SIZE_ATK_SCALE_DELTA", "gEffectAtkScaleDelta"),
    ("gEffectAtkTrapIds", "AI_SIM_SIZE_ATK_TRAP_IDS", "gEffectAtkTrapIds"),
    ("gEffectAtkTrapAmounts", "AI_SIM_SIZE_ATK_TRAP_AMOUNTS", "gEffectAtkTrapAmounts"),
    ("gEffectAtkBattleOnly", "AI_SIM_SIZE_ATK_BATTLE_ONLY", "gEffectAtkBattleOnly"),
    ("gEffectOptUsedIds", "AI_SIM_SIZE_OPT_USED_IDS", "gEffectOptUsedIds"),
    ("gEffectOptUsedCount", "AI_SIM_SIZE_OPT_USED_COUNT", "gEffectOptUsedCount"),
    ("gDynamicEquipLinks", "AI_SIM_SIZE_DYNAMIC_EQUIP_LINKS", "gDynamicEquipLinks"),
    ("gRemovedFromPlay", "AI_SIM_SIZE_REMOVED_FROM_PLAY", "gRemovedFromPlay"),
    ("gEffectOncePerDuelKeys", "AI_SIM_SIZE_ONCE_PER_DUEL_KEYS", "gEffectOncePerDuelKeys"),
    ("gEffectOncePerDuelMask", "AI_SIM_SIZE_ONCE_PER_DUEL_MASK", "gEffectOncePerDuelMask"),
    ("gEffectOncePerDuelCount", "AI_SIM_SIZE_ONCE_PER_DUEL_COUNT", "gEffectOncePerDuelCount"),
    ("gTourOfDoomPendingBlockFixed", "AI_SIM_SIZE_TOUR_OF_DOOM_PENDING", "gTourOfDoomPendingBlockFixed"),
    ("gGladiatorBeastBattlePhaseActive", "AI_SIM_SIZE_GLADIATOR_BATTLE", "gGladiatorBeastBattlePhaseActive"),
    ("gDrawhandStandbyPending", "AI_SIM_SIZE_DRAWHAND_PENDING", "gDrawhandStandbyPending"),
    ("gJenisDeckMilledThisTurn", "AI_SIM_SIZE_JENIS_MILLED", "gJenisDeckMilledThisTurn"),
    ("gWindaSsUsed", "AI_SIM_SIZE_WINDA_SS_USED", "gWindaSsUsed"),
    ("gHarpieOracleGyPending", "AI_SIM_SIZE_HARPIE_ORACLE_PENDING", "gHarpieOracleGyPending"),
    ("gHarpieOracleGyOptUsed", "AI_SIM_SIZE_HARPIE_ORACLE_OPT", "gHarpieOracleGyOptUsed"),
    ("gChaosCommandMagicianBlockedOriginMonsterEffectId", "AI_SIM_SIZE_CHAOS_BLOCKED_ID",
     "gChaosCommandMagicianBlockedOriginMonsterEffectId"),
    ("gWindOnlyLockTurnDuelist", "AI_SIM_SIZE_WIND_LOCK_DUELIST", "gWindOnlyLockTurnDuelist"),
    ("gWindOnlyLockActive", "AI_SIM_SIZE_WIND_LOCK_ACTIVE", "gWindOnlyLockActive"),
    ("gDrainingShieldAttackResume", "AI_SIM_SIZE_DRAINING_RESUME", "gDrainingShieldAttackResume"),
    ("gCallOfTheHauntedAttackResume", "AI_SIM_SIZE_HAUNTED_RESUME", "gCallOfTheHauntedAttackResume"),
    ("gRevivedMonsterTurnCol", "AI_SIM_SIZE_REVIVED_COL", "gRevivedMonsterTurnCol"),
    ("gAttackTollAlreadyPaid", "AI_SIM_SIZE_TOLL_PAID", "gAttackTollAlreadyPaid"),
    ("gAiResimulateAttackerRow", "AI_SIM_SIZE_RESIM_ROW", "gAiResimulateAttackerRow"),
    ("gAiResimulateAttackerCol", "AI_SIM_SIZE_RESIM_COL", "gAiResimulateAttackerCol"),    ("gHangmanTargetRow", "AI_SIM_SIZE_HANGMAN_TARGET_ROW", "gHangmanTargetRow"),
    ("gHangmanBurnTarget", "AI_SIM_SIZE_HANGMAN_BURN_TARGET", "gHangmanBurnTarget"),
    ("gLamiaHandZone", "AI_SIM_SIZE_LAMIA_HAND_ZONE", "gLamiaHandZone"),
    ("gScoutsProtect", "AI_SIM_SIZE_SCOUTS_PROTECT", "gScoutsProtect"),
    ("gCrimsonLockFixed", "AI_SIM_SIZE_CRIMSON_LOCK_FIXED", "gCrimsonLockFixed"),
    ("gCrimsonLockArmed", "AI_SIM_SIZE_CRIMSON_LOCK_ARMED", "gCrimsonLockArmed"),
    ("gLantronNoDamageDuelist", "AI_SIM_SIZE_LANTRON_NO_DAMAGE", "gLantronNoDamageDuelist"),
    ("gDoomLordReturnCardId", "AI_SIM_SIZE_DOOM_LORD_CARD_ID", "gDoomLordReturnCardId"),
    ("gDoomLordReturnOppFixed", "AI_SIM_SIZE_DOOM_LORD_OPP_FIXED", "gDoomLordReturnOppFixed"),
    ("gDoomLordReturnOwnerFixed", "AI_SIM_SIZE_DOOM_LORD_OWNER_FIXED", "gDoomLordReturnOwnerFixed"),
    ("gDoomLordReturnStandbys", "AI_SIM_SIZE_DOOM_LORD_STANDBYS", "gDoomLordReturnStandbys"),
    ("gDreamerPendingBanish", "AI_SIM_SIZE_DREAMER_PENDING_BANISH", "gDreamerPendingBanish"),
    ("gCaptainTenaciousBattleDestroyPending", "AI_SIM_SIZE_CAPTAIN_TENACIOUS_PENDING", "gCaptainTenaciousBattleDestroyPending"),
    ("gCuriousPendingController", "AI_SIM_SIZE_CURIOUS_PENDING", "gCuriousPendingController"),
    ("gHeliosDuoPending", "AI_SIM_SIZE_HELIOS_DUO_PENDING", "gHeliosDuoPending"),
    ("gDeciderEpPending", "AI_SIM_SIZE_DECIDER_EP_PENDING", "gDeciderEpPending"),
    ("gDynatagMonRow", "AI_SIM_SIZE_DYNATAG_MON_ROW", "gDynatagMonRow"),
    ("gDreadnoughtServantSummonerFixed", "AI_SIM_SIZE_SERVANT_SUMMONER_FIXED", "gDreadnoughtServantSummonerFixed"),
    ("gDreadnoughtServantGyIndex", "AI_SIM_SIZE_SERVANT_GY_INDEX", "gDreadnoughtServantGyIndex"),
    ("gBrionacBounceRemaining", "AI_SIM_SIZE_BRIONAC_BOUNCE", "gBrionacBounceRemaining"),
    ("gArcanaXvMarkOpt", "AI_SIM_SIZE_ARCANA_XV_MARK_OPT", "gArcanaXvMarkOpt"),
    ("gGungnirDestroyRemaining", "AI_SIM_SIZE_GUNGNIR_DESTROY", "gGungnirDestroyRemaining"),
    ("gCyberSlashPendingController", "AI_SIM_SIZE_CYBER_SLASH_CONTROLLER", "gCyberSlashPendingController"),
    ("gCyberSlashPendingCardId", "AI_SIM_SIZE_CYBER_SLASH_CARD_ID", "gCyberSlashPendingCardId"),
    ("gCyberSlashPendingFixedRow", "AI_SIM_SIZE_CYBER_SLASH_FIXED_ROW", "gCyberSlashPendingFixedRow"),
    ("gCyberSlashPendingCol", "AI_SIM_SIZE_CYBER_SLASH_COL", "gCyberSlashPendingCol"),
    ("gArmedDragonLv7Pending", "AI_SIM_SIZE_ARMED_DRAGON_LV7_PENDING", "gArmedDragonLv7Pending"),
    ("gConductorProtectOptUsed", "AI_SIM_SIZE_CONDUCTOR_OPT_USED", "gConductorProtectOptUsed"),
    ("gDrillLockActive", "AI_SIM_SIZE_DRILL_LOCK_ACTIVE", "gDrillLockActive"),
    ("gDrillLockedCardId", "AI_SIM_SIZE_DRILL_LOCKED_CARD_ID", "gDrillLockedCardId"),
    ("gDrillLockedFixedRow", "AI_SIM_SIZE_DRILL_LOCKED_FIXED_ROW", "gDrillLockedFixedRow"),
    ("gDrillLockedFixedCol", "AI_SIM_SIZE_DRILL_LOCKED_FIXED_COL", "gDrillLockedFixedCol"),
    ("gAncientGearFactoryRevealId", "AI_SIM_SIZE_ANCIENT_GEAR_FACTORY_REVEAL_ID", "gAncientGearFactoryRevealId"),
    ("gAromaGardenBoostMaskPlayer", "AI_SIM_SIZE_AROMA_GARDEN_BOOST_MASK_PLAYER", "gAromaGardenBoostMaskPlayer"),
    ("gAromaGardenBoostMaskOpponent", "AI_SIM_SIZE_AROMA_GARDEN_BOOST_MASK_OPPONENT", "gAromaGardenBoostMaskOpponent"),
    ("gAromaGardenBoostTurnsLeft", "AI_SIM_SIZE_AROMA_GARDEN_BOOST_TURNS_LEFT", "gAromaGardenBoostTurnsLeft"),
    ("gAromaGardenBoostController", "AI_SIM_SIZE_AROMA_GARDEN_BOOST_CONTROLLER", "gAromaGardenBoostController"),
    ("gBerserkerSoulDirectDamageFlag", "AI_SIM_SIZE_BERSERKER_SOUL_DIRECT_DAMAGE_FLAG", "gBerserkerSoulDirectDamageFlag"),
    ("gCelestialSwordLeaveBanishCount", "AI_SIM_SIZE_CELESTIAL_SWORD_LEAVE_BANISH_COUNT", "gCelestialSwordLeaveBanishCount"),
    ("gCelestialSwordLeaveController", "AI_SIM_SIZE_CELESTIAL_SWORD_LEAVE_CONTROLLER", "gCelestialSwordLeaveController"),
    ("gChainSummoningExtraPending", "AI_SIM_SIZE_CHAIN_SUMMONING_EXTRA_PENDING", "gChainSummoningExtraPending"),
    ("gChickenGameIgnitionNoResponse", "AI_SIM_SIZE_CHICKEN_GAME_IGNITION_NO_RESPONSE", "gChickenGameIgnitionNoResponse"),
    ("gColdWaveLockController", "AI_SIM_SIZE_COLD_WAVE_LOCK_CONTROLLER", "gColdWaveLockController"),
    ("gColdWaveLockActive", "AI_SIM_SIZE_COLD_WAVE_LOCK_ACTIVE", "gColdWaveLockActive"),
    ("gColosseumPendingDeckSummonController", "AI_SIM_SIZE_COLOSSEUM_PENDING_DECK_SUMMON_CONTROLLER", "gColosseumPendingDeckSummonController"),
    ("gContactGateFusionOnlyLock", "AI_SIM_SIZE_CONTACT_GATE_FUSION_ONLY_LOCK", "gContactGateFusionOnlyLock"),
    ("gContactGateFusionReturnController", "AI_SIM_SIZE_CONTACT_GATE_FUSION_RETURN_CONTROLLER", "gContactGateFusionReturnController"),
    ("gCyberneticZoneCardId", "AI_SIM_SIZE_CYBERNETIC_ZONE_CARD_ID", "gCyberneticZoneCardId"),
    ("gCyberneticZoneFixedDuelist", "AI_SIM_SIZE_CYBERNETIC_ZONE_FIXED_DUELIST", "gCyberneticZoneFixedDuelist"),
    ("gCyberneticZonePhase", "AI_SIM_SIZE_CYBERNETIC_ZONE_PHASE", "gCyberneticZonePhase"),
    ("gCyberneticZoneBoardCell", "AI_SIM_SIZE_CYBERNETIC_ZONE_BOARD_CELL", "gCyberneticZoneBoardCell"),
    ("gDarkFusionProtectedMaskOpponentRow", "AI_SIM_SIZE_DARK_FUSION_PROTECTED_MASK_OPPONENT_ROW", "gDarkFusionProtectedMaskOpponentRow"),
    ("gDarkFusionProtectedMaskPlayerRow", "AI_SIM_SIZE_DARK_FUSION_PROTECTED_MASK_PLAYER_ROW", "gDarkFusionProtectedMaskPlayerRow"),
    ("gDarkMagicalCircleTriggerOwner", "AI_SIM_SIZE_DARK_MAGICAL_CIRCLE_TRIGGER_OWNER", "gDarkMagicalCircleTriggerOwner"),
    ("gDarkMagicianCircleTriggerOwner", "AI_SIM_SIZE_DARK_MAGICIAN_CIRCLE_TRIGGER_OWNER", "gDarkMagicianCircleTriggerOwner"),
    ("gCapsuleBanishedCard", "AI_SIM_SIZE_CAPSULE_BANISHED_CARD", "gCapsuleBanishedCard"),
    ("gEnEngageNeoSpaceFusionOnlyLock", "AI_SIM_SIZE_EN_ENGAGE_NEO_SPACE_FUSION_ONLY_LOCK", "gEnEngageNeoSpaceFusionOnlyLock"),
    ("gEvilAssaultExtraDeckHeroOnlyLock", "AI_SIM_SIZE_EVIL_ASSAULT_EXTRA_DECK_HERO_ONLY_LOCK", "gEvilAssaultExtraDeckHeroOnlyLock"),
    ("gEvilAssaultSentToGyThisTurn", "AI_SIM_SIZE_EVIL_ASSAULT_SENT_TO_GY_THIS_TURN", "gEvilAssaultSentToGyThisTurn"),
    ("gEvilAssaultGyUsedThisTurn", "AI_SIM_SIZE_EVIL_ASSAULT_GY_USED_THIS_TURN", "gEvilAssaultGyUsedThisTurn"),
    ("gFlavianDeckSummonMask", "AI_SIM_SIZE_FLAVIAN_DECK_SUMMON_MASK", "gFlavianDeckSummonMask"),
    ("gFlavianBattleProtectedZone", "AI_SIM_SIZE_FLAVIAN_BATTLE_PROTECTED_ZONE", "gFlavianBattleProtectedZone"),
    ("gFlavianBattleProtectedId", "AI_SIM_SIZE_FLAVIAN_BATTLE_PROTECTED_ID", "gFlavianBattleProtectedId"),
    ("gForbiddenChaliceNegated", "AI_SIM_SIZE_FORBIDDEN_CHALICE_NEGATED", "gForbiddenChaliceNegated"),
    ("gForbiddenDressProtection", "AI_SIM_SIZE_FORBIDDEN_DRESS_PROTECTION", "gForbiddenDressProtection"),
    ("gFusionDeploymentFusionOnlyLock", "AI_SIM_SIZE_FUSION_DEPLOYMENT_FUSION_ONLY_LOCK", "gFusionDeploymentFusionOnlyLock"),
    ("gFusionDestinyDestroyStamps", "AI_SIM_SIZE_FUSION_DESTINY_DESTROY_STAMPS", "gFusionDestinyDestroyStamps"),
    ("gFusionDestinyStampedCardIds", "AI_SIM_SIZE_FUSION_DESTINY_STAMPED_CARD_IDS", "gFusionDestinyStampedCardIds"),
    ("gFusionDestinyDarkHeroSpecialSummonLock", "AI_SIM_SIZE_FUSION_DESTINY_DARK_HERO_SPECIAL_SUMMON_LOCK", "gFusionDestinyDarkHeroSpecialSummonLock"),
    ("gGadgetBoxTokenControllers", "AI_SIM_SIZE_GADGET_BOX_TOKEN_CONTROLLERS", "gGadgetBoxTokenControllers"),
    ("gGenerationNextLockedCardId", "AI_SIM_SIZE_GENERATION_NEXT_LOCKED_CARD_ID", "gGenerationNextLockedCardId"),
    ("gInscriptionMode", "AI_SIM_SIZE_INSCRIPTION_MODE", "gInscriptionMode"),
    ("gInscriptionTurnsLeft", "AI_SIM_SIZE_INSCRIPTION_TURNS_LEFT", "gInscriptionTurnsLeft"),
    ("gPhoenixMaxTargets", "AI_SIM_SIZE_PHOENIX_MAX_TARGETS", "gPhoenixMaxTargets"),
    ("gPhoenixDestroyed", "AI_SIM_SIZE_PHOENIX_DESTROYED", "gPhoenixDestroyed"),
    ("gPhoenixHighestAtk", "AI_SIM_SIZE_PHOENIX_HIGHEST_ATK", "gPhoenixHighestAtk"),
    ("gPhoenixPicking", "AI_SIM_SIZE_PHOENIX_PICKING", "gPhoenixPicking"),
    ("gHarpiesHuntingGroundSummonController", "AI_SIM_SIZE_HARPIES_HUNTING_GROUND_SUMMON_CONTROLLER", "gHarpiesHuntingGroundSummonController"),
    ("gHystericSignPendingDuelistMask", "AI_SIM_SIZE_HYSTERIC_SIGN_PENDING_DUELIST_MASK", "gHystericSignPendingDuelistMask"),
    ("gInfectedMailDirectAttackTarget", "AI_SIM_SIZE_INFECTED_MAIL_DIRECT_ATTACK_TARGET", "gInfectedMailDirectAttackTarget"),
    ("gInfectedMailDirectAttackTargetId", "AI_SIM_SIZE_INFECTED_MAIL_DIRECT_ATTACK_TARGET_ID", "gInfectedMailDirectAttackTargetId"),
    ("gInstantContactStampedCardIds", "AI_SIM_SIZE_INSTANT_CONTACT_STAMPED_CARD_IDS", "gInstantContactStampedCardIds"),
    ("gLevelTuningTarget", "AI_SIM_SIZE_LEVEL_TUNING_TARGET", "gLevelTuningTarget"),
    ("gLevelTuningTargetId", "AI_SIM_SIZE_LEVEL_TUNING_TARGET_ID", "gLevelTuningTargetId"),
    ("gLightBarrierNegated", "AI_SIM_SIZE_LIGHT_BARRIER_NEGATED", "gLightBarrierNegated"),
    ("gLightForceNegated", "AI_SIM_SIZE_LIGHT_FORCE_NEGATED", "gLightForceNegated"),
    ("gLightForceSpecialSummonLocked", "AI_SIM_SIZE_LIGHT_FORCE_SPECIAL_SUMMON_LOCKED", "gLightForceSpecialSummonLocked"),
    ("gMoltingEscapeBoostCells", "AI_SIM_SIZE_MOLTING_ESCAPE_BOOST_CELLS", "gMoltingEscapeBoostCells"),
    ("gNepheReqRow", "AI_SIM_SIZE_NEPHE_REQ_ROW", "gNepheReqRow"),
    ("gNepheReqCol", "AI_SIM_SIZE_NEPHE_REQ_COL", "gNepheReqCol"),
    ("gNepheReqSet", "AI_SIM_SIZE_NEPHE_REQ_SET", "gNepheReqSet"),
    ("gNeutronBlastAttacksUsed", "AI_SIM_SIZE_NEUTRON_BLAST_ATTACKS_USED", "gNeutronBlastAttacksUsed"),
    ("gNeutronBlastBlockOppEffects", "AI_SIM_SIZE_NEUTRON_BLAST_BLOCK_OPP_EFFECTS", "gNeutronBlastBlockOppEffects"),
    ("gOverDestinyStampRow", "AI_SIM_SIZE_OVER_DESTINY_STAMP_ROW", "gOverDestinyStampRow"),
    ("gOverDestinyStampCol", "AI_SIM_SIZE_OVER_DESTINY_STAMP_COL", "gOverDestinyStampCol"),
    ("gOverDestinyStampId", "AI_SIM_SIZE_OVER_DESTINY_STAMP_ID", "gOverDestinyStampId"),
    ("gParallelWorldFusionSpecialSummonLock", "AI_SIM_SIZE_PARALLEL_WORLD_FUSION_SPECIAL_SUMMON_LOCK", "gParallelWorldFusionSpecialSummonLock"),
    ("gSecondCoinTossUsedPlayer", "AI_SIM_SIZE_SECOND_COIN_TOSS_USED_PLAYER", "gSecondCoinTossUsedPlayer"),
    ("gSecondCoinTossUsedOpponent", "AI_SIM_SIZE_SECOND_COIN_TOSS_USED_OPPONENT", "gSecondCoinTossUsedOpponent"),
    ("gShiningSarcophagusSearchUsed", "AI_SIM_SIZE_SHINING_SARCOPHAGUS_SEARCH_USED", "gShiningSarcophagusSearchUsed"),
    ("gSupremeKingsCastleBattleUsed", "AI_SIM_SIZE_SUPREME_KINGS_CASTLE_BATTLE_USED", "gSupremeKingsCastleBattleUsed"),
    ("gHermosChosenFusion", "AI_SIM_SIZE_HERMOS_CHOSEN_FUSION", "gHermosChosenFusion"),
    ("gHermosRequiredType", "AI_SIM_SIZE_HERMOS_REQUIRED_TYPE", "gHermosRequiredType"),
    ("gGazeStampRow", "AI_SIM_SIZE_GAZE_STAMP_ROW", "gGazeStampRow"),
    ("gGazeStampCol", "AI_SIM_SIZE_GAZE_STAMP_COL", "gGazeStampCol"),
    ("gGazeStampId", "AI_SIM_SIZE_GAZE_STAMP_ID", "gGazeStampId"),
    ("gGazeStampTurnsLeft", "AI_SIM_SIZE_GAZE_STAMP_TURNS_LEFT", "gGazeStampTurnsLeft"),
    ("gEffectAtkDefSwapUntil", "AI_SIM_SIZE_EFFECT_ATK_DEF_SWAP_UNTIL", "gEffectAtkDefSwapUntil"),
    ("gHangmanSelf", "AI_SIM_SIZE_HANGMAN_SELF", "gHangmanSelf"),
    ("gNameLockCardId", "AI_SIM_SIZE_NAME_LOCK_CARD_ID", "gNameLockCardId"),
    ("gEffectScanAtkDelta", "AI_SIM_SIZE_EFFECT_SCAN_ATK_DELTA", "gEffectScanAtkDelta"),
    ("gEffectScanDefDelta", "AI_SIM_SIZE_EFFECT_SCAN_DEF_DELTA", "gEffectScanDefDelta"),
    ("gEffectLastingDefDelta", "AI_SIM_SIZE_EFFECT_LASTING_DEF_DELTA", "gEffectLastingDefDelta"),
    ("gEffectEotAtkDelta", "AI_SIM_SIZE_EFFECT_EOT_ATK_DELTA", "gEffectEotAtkDelta"),
    ("gEffectEotDefDelta", "AI_SIM_SIZE_EFFECT_EOT_DEF_DELTA", "gEffectEotDefDelta"),
    ("gTributeSummonTributedIds", "AI_SIM_SIZE_TRIBUTE_SUMMON_IDS", "gTributeSummonTributedIds"),
    ("gTributeSummonTributedCount", "AI_SIM_SIZE_TRIBUTE_SUMMON_COUNT", "gTributeSummonTributedCount"),
    ("gEffectCountdownTurns", "AI_SIM_SIZE_COUNTDOWN_TURNS", "gEffectCountdownTurns"),
    ("gEffectCountdownOwners", "AI_SIM_SIZE_COUNTDOWN_OWNERS", "gEffectCountdownOwners"),
    ("gEffectBattlePhaseEnded", "AI_SIM_SIZE_BATTLE_PHASE_ENDED", "gEffectBattlePhaseEnded"),
    ("gEffectTimedRuleLocks", "AI_SIM_SIZE_TIMED_RULE_LOCKS", "gEffectTimedRuleLocks"),
    ("gEffectMonsterLocks", "AI_SIM_SIZE_MONSTER_LOCKS", "gEffectMonsterLocks"),
    ("gEffectBattleKillCardIds", "AI_SIM_SIZE_BATTLE_KILL_CARD_IDS", "gEffectBattleKillCardIds"),
    # PG30 (SK_TIMED_GRANT, effect_timed_grants.c)
    ("gEffectTimedGrantRules", "AI_SIM_SIZE_TIMED_GRANT_RULES", "gEffectTimedGrantRules"),
    ("gEffectTimedGrantFilter", "AI_SIM_SIZE_TIMED_GRANT_FILTER", "gEffectTimedGrantFilter"),
    # PG32 (Mask of Dispel marks, effect_mark_target.c; Ground Collapse locks, effect_zone_lock.c)
    ("gEffectMarkCell", "AI_SIM_SIZE_MARK_CELL", "gEffectMarkCell"),
    ("gEffectMarkCardId", "AI_SIM_SIZE_MARK_CARD_ID", "gEffectMarkCardId"),
    ("gEffectZoneLockCells", "AI_SIM_SIZE_ZONE_LOCK_CELLS", "gEffectZoneLockCells"),
    ("gHandLevelDeltaTurn", "AI_SIM_SIZE_HAND_LEVEL_DELTA_TURN", "gHandLevelDeltaTurn"),  # PG33 (Cost Down)
    ("gEffectCellBattleKill", "AI_SIM_SIZE_CELL_BATTLE_KILL", "gEffectCellBattleKill"),  # PG37 (battle kill this turn)
    ("gEffectTimedSelfLocks", "AI_SIM_SIZE_TIMED_SELF_LOCKS", "gEffectTimedSelfLocks"),  # PG38 (per-duelist timed locks)
    ("gEffectEndPhaseReturnIds", "AI_SIM_SIZE_END_PHASE_RETURN_IDS", "gEffectEndPhaseReturnIds"),  # PG40 (End Phase return records)
    ("gEffectDrawWatch", "AI_SIM_SIZE_DRAW_WATCH", "gEffectDrawWatch"),  # PG42 (Deck Destruction Virus draw watches)
    ("gEffectCellGbMarks", "AI_SIM_SIZE_CELL_GB_MARKS", "gEffectCellGbMarks"),  # GB1 (per-cell Gladiator Beast marks, last)
    ("gEffectAttackLock", "AI_SIM_SIZE_ATTACK_LOCK", "gEffectAttackLock"),  # B1 (Ancient Gear Soldier attack lock)
    # B2 (Aromage Bergamot UNTIL_OPP_TURN_END stores, last)
    ("gEffectOppEndAtkDelta", "AI_SIM_SIZE_EFFECT_OPP_END_ATK_DELTA", "gEffectOppEndAtkDelta"),
    ("gEffectOppEndDefDelta", "AI_SIM_SIZE_EFFECT_OPP_END_DEF_DELTA", "gEffectOppEndDefDelta"),
    # B3: the Xyz Material tables (SK_DETACH_MATERIAL, Thunder End Dragon's cost), u8[2][5] then u16[2][5][5].
    ("gXyzOverlayCount", "AI_SIM_SIZE_XYZ_OVERLAY_COUNT", "gXyzOverlayCount"),
    ("gXyzOverlayIds", "AI_SIM_SIZE_XYZ_OVERLAY_IDS", "gXyzOverlayIds"),
    ("gEffectAttackTargetId", "AI_SIM_SIZE_ATTACK_TARGET_ID", "gEffectAttackTargetId"),  # INF20 (Lightsworn Barrier)
    ("gEffectAttackTargetRow", "AI_SIM_SIZE_ATTACK_TARGET_ROW", "gEffectAttackTargetRow"),
    ("gEffectAttackTargetCol", "AI_SIM_SIZE_ATTACK_TARGET_COL", "gEffectAttackTargetCol"),
    ("gNormalSummonedThisTurn", "AI_SIM_SIZE_NORMAL_SUMMONED_THIS_TURN", "gNormalSummonedThisTurn"),  # DT8a (Turbo Booster)
    ("gSynchroMaterialRecord", "AI_SIM_SIZE_SYNCHRO_MATERIAL_RECORD", "gSynchroMaterialRecord"),  # DT8b (De-Synchro)
    ("gNoEffectDamageThisTurn", "AI_SIM_SIZE_NO_EFFECT_DAMAGE_THIS_TURN", "gNoEffectDamageThisTurn"),  # DT9 (Cyber Kirin)
    ("gEffectTurnSerial", "AI_SIM_SIZE_EFFECT_TURN_SERIAL", "gEffectTurnSerial"),  # DT9 rev 1 (the turn serial), last
]

CALL_RE = re.compile(r"b = AiSimEffectBackup(Out|In)\(b, (&?\w+), (\w+)\);")
RAM_ALLOC_RE = re.compile(r"^_kernel_malloc_ewram(_array)?\s+(\w+),\s*(\S+)")
DEFINE_RE = re.compile(r"^#define\s+(\w+)\s+(0x[0-9A-Fa-f]+|\d+)\s*$", re.MULTILINE)
SET_RE = re.compile(r"^\.set\s+(\w+),\s*(0x[0-9A-Fa-f]+|\d+)\s*$", re.MULTILINE)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    open_brace = text.index("{", start)
    end = text.index("\n}", open_brace)
    return text[open_brace + 1 : end]


def _int(token: str) -> int:
    return int(token, 16) if token.lower().startswith("0x") else int(token, 10)


def _ram_map_sizes(text: str) -> dict[str, int]:
    consts = {name: _int(value) for name, value in SET_RE.findall(text)}
    sizes: dict[str, int] = {}
    for line in text.splitlines():
        stripped = line.split("@", 1)[0].strip()
        match = RAM_ALLOC_RE.match(stripped)
        if not match:
            continue
        _, name, token = match.groups()
        if token in consts:
            sizes[name] = consts[token]
        elif re.fullmatch(r"0x[0-9A-Fa-f]+|\d+", token):
            sizes[name] = _int(token)
    return sizes


class AiSimEffectBackupTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.module = _read(MODULE)
        cls.header = _read(HEADER)
        cls.ram_map = _read(RAM_MAP)
        cls.hooks = _read(HOOKS)
        cls.save_body = _function_body(cls.module, "void AiSimEffectBackup_Save(void)")
        cls.restore_body = _function_body(cls.module, "void AiSimEffectBackup_Restore(void)")
        cls.ram_sizes = _ram_map_sizes(cls.ram_map)
        cls.module_sizes = {name: _int(value) for name, value in DEFINE_RE.findall(cls.module)}
        cls.header_sizes = {name: _int(value) for name, value in DEFINE_RE.findall(cls.header)}
        cls.ram_consts = {name: _int(value) for name, value in SET_RE.findall(cls.ram_map)}

    def _calls(self, body: str):
        return [(direction, table, size) for direction, table, size in CALL_RE.findall(body)]

    def test_save_visits_every_table_in_order(self):
        calls = self._calls(self.save_body)
        self.assertEqual(
            [(table.lstrip("&"), size) for _, table, size in calls],
            [(table, size) for table, size, _ in EXPECTED_TABLES],
        )
        self.assertTrue(all(direction == "Out" for direction, _, _ in calls))

    def test_restore_visits_every_table_in_the_same_order(self):
        calls = self._calls(self.restore_body)
        self.assertEqual(
            [(table.lstrip("&"), size) for _, table, size in calls],
            [(table, size) for table, size, _ in EXPECTED_TABLES],
        )
        self.assertTrue(all(direction == "In" for direction, _, _ in calls))

    def test_every_table_is_in_the_ram_map(self):
        for table, _, ram_name in EXPECTED_TABLES:
            with self.subTest(table=table):
                self.assertIn(ram_name, self.ram_sizes)

    def test_module_size_constants_match_ram_map(self):
        for table, size_const, ram_name in EXPECTED_TABLES:
            with self.subTest(table=table):
                self.assertIn(size_const, self.module_sizes)
                self.assertEqual(self.module_sizes[size_const], self.ram_sizes[ram_name])

    def test_buffer_size_is_sum_of_table_sizes(self):
        total = sum(self.ram_sizes[ram_name] for _, _, ram_name in EXPECTED_TABLES)
        self.assertEqual(total, 1733)  # DT9 rev 1: 1727 plus gNoEffectDamageThisTurn (4) and gEffectTurnSerial (2). DT8b: 1607 plus gSynchroMaterialRecord (0x78). DT8a: 1605 plus gNormalSummonedThisTurn (2). DT7: 1608 minus gDmPendingCardId (2) and gDmPendingController (1). INF20: 1606 (gEffectOncePerDuelUsed, 1 byte, replaced by the 0x19-byte keyed table). INF3: 1618 (gVipersStamp* removed, 4 bytes). B3: 0x648 (gXyzOverlayCount, 0x0A bytes, and gXyzOverlayIds, 0x64 bytes, are added). B2: 0x5E8 (gEffectOppEndAtkDelta and gEffectOppEndDefDelta, 0x14 bytes each, are added). B1: 0x5C0 (gForbiddenLanceSpellTrapImmunity, 0x14 bytes, is removed; gEffectAttackLock, 0x4 bytes, is added). PG44: 0x5D0 (PG42 was 0x5D0 = 1480: gPandemoniumSearchMaxLevel, 2 bytes, is removed). PG42: 0x5C8 (PG40 was 0x5B6 = 1462; PG42 adds gEffectDrawWatch, 0x12 bytes)
        self.assertEqual(self.header_sizes["AI_SIM_EFFECT_BACKUP_BYTES"], total)
        self.assertEqual(self.ram_consts["AI_SIM_EFFECT_BACKUP_BYTES"], total)
        self.assertEqual(self.ram_sizes["gAiSimEffectBackup"], total)

    def test_buffer_is_allocated_at_end_of_ewram_map(self):
        names = [m.group(2) for m in (RAM_ALLOC_RE.match(l.split("@", 1)[0].strip()) for l in self.ram_map.splitlines()) if m]
        self.assertEqual(names[-1], "gAiSimEffectBackup")

    def test_sim_replacement_calls_save_and_restore(self):
        save_fn = _function_body(self.hooks, "void sub_800EE24__Replacement(void)")
        restore_fn = _function_body(self.hooks, "void sub_800EE94__Replacement(void)")
        self.assertEqual(save_fn.count("AiSimEffectBackup_Save();"), 1)
        self.assertEqual(restore_fn.count("AiSimEffectBackup_Restore();"), 1)


if __name__ == "__main__":
    unittest.main()
