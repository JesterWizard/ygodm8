# RAM Map

## Index

- [Introduction](#introduction)
- [Plan](#plan)
- [Code Locations](#code-locations)
- [TODO](#todo)
- [Limitations & Bugs](#limitations--bugs)

## Introduction

`asm/ram_map.s` is the central address registry for the project. It `.include`s three region sources that assemble into a single `ram_map.o`:

| File | Region |
|------|--------|
| `asm/ram_map_iwram.s` | IWRAM (`0x03001678`–`0x03007E00`) |
| `asm/ram_map_ewram.s` | EWRAM (`0x02025840`–`0x02040000`) |
| `asm/ram_map_sram.s` | Flash/SRAM (`0x0E000000`–`0x0E008000`) |

The fragments are not compiled as separate objects; they are included so bump-allocator cursors stay consistent across regions.

It exists so custom code can refer to concrete IWRAM, EWRAM, and Flash/SRAM locations by symbol instead of hard-coding addresses throughout the C code. That keeps the memory layout readable, keeps symbol names stable, and makes it easier to move allocations later without touching every call site.

The file does not contain runtime logic. It defines linker-visible symbols and helper macros that describe where each region begins, where free space starts, and how custom persistent data is laid out.

The current layout is organized by memory region:

| Region | Purpose | Notes |
|--------|---------|-------|
| IWRAM | Fast runtime state and small scratch buffers | Used for hot paths and transient data |
| EWRAM | Larger runtime arrays and slower state | Used when size matters more than access speed |
| Flash/SRAM | Persistent save data | Only the lower `0x8000` bytes are currently used |

## Plan

Use `ram_map.s` as a single source of truth for memory placement.

### Region model

| Region | How it is allocated | Typical use |
|--------|---------------------|-------------|
| IWRAM | Direct `SET_DATA` symbols or `_kernel_malloc` downward from `UsedFreeRamSpaceTop` | Small, performance-sensitive state |
| EWRAM | Direct `SET_DATA` symbols or `_kernel_malloc_ewram` downward from `UsedFreeEwramSpaceTop` | Larger mutable buffers |
| Flash/SRAM | Direct `SET_DATA`/`SET_ARRAY` symbols, `_kernel_malloc_flash` for mirrored save pairs, `_kernel_malloc_flash_free` for downward free-space allocations | Save data and mirrored persistent state |

### Macro usage

`SET_DATA`

- Use for a single absolute symbol.
- Use when the address is fixed and no `End` symbol is needed.

`SET_ARRAY`

- Use for a contiguous block.
- Emits both `name` and `nameEnd`.
- Use when the code treats the symbol as a byte range rather than a single pointer.

`_kernel_malloc`, `_kernel_malloc_ewram`, `_kernel_malloc_flash`, `_kernel_malloc_flash_free`

- Use for free-space allocations that should grow downward from the region’s free-space ceiling.
- `_kernel_malloc_flash` is special here: it allocates both flash mirrors for a named block and advances the primary/backup cursors together.
- `_kernel_malloc_flash_free` is the downward allocator for flash free space if you need an absolute scratch allocation.
- These are best for scratch buffers or internal runtime allocations that do not need a hard-coded absolute start.

### Practical rules

1. Put shared macros in `asm/ram_map.s` (before the `.include` lines).
2. Add symbols to the matching region file (`ram_map_iwram.s`, `ram_map_ewram.s`, or `ram_map_sram.s`).
3. Use `SET_DATA` for fixed addresses and `SET_ARRAY` for spans.
4. Prefer cursor-based placement only when a region contains a sequence of adjacent arrays.
5. Do not assume the whole nominal GBA SRAM window is available; this project only uses the lower `0x8000` bytes for save storage.

### Example

```asm
SET_DATA FreeFlashSpaceTop,    0x0E000000
SET_DATA FreeFlashSpaceBottom, 0x0E008000
SET_DATA UsedFreeFlashSpaceTop, FreeFlashSpaceBottom

SET_ARRAY gSaveSlotPrimary, 0x0E000040, 0x747
SET_ARRAY gSaveSlotBackup,   0x0E004020, 0x747

SET_DATA gCustomCardQtyFlashPrimaryStart, 0x0E000788
SET_DATA gCustomCardQtyFlashBackupStart,  0x0E004768
```

This layout means:

- the save slots are fixed at known flash offsets
- the custom mirrored arrays start from a defined point and advance in order
- the free-space boundary still reflects the portion of flash the game actually uses

## Code Locations

| Feature | Location | Description |
|--------|----------|-------------|
| Core memory map | `asm/ram_map.s` + `asm/ram_map_{iwram,ewram,sram}.s` | Defines the IWRAM, EWRAM, and Flash/SRAM symbols used across the build |
| IWRAM free-space allocation | `ram_map_iwram.s` | Reserves fast runtime memory from the top of free IWRAM downward |
| EWRAM free-space allocation | `ram_map_ewram.s` | Reserves larger runtime buffers from the top of free EWRAM downward |
| Flash free-space and save slots | `ram_map_sram.s` | Defines the persistent save areas, usable flash window, and mirrored flash pairs |
| Custom flash mirrors | `ram_map_sram.s` | Places the custom trunk/shop/player-temp card quantity mirrors in flash |
| Symbol consumers | `src_custom/card_hooks.c`, `src_custom/code_800AC64_hooks.c`, `src_custom/card_shop_hooks.c` | Read and write the symbols defined in the map |
| Expanded graveyard buffers | `gExpandedGraveyard*`, `gAiSimSaved*`, `gAiBatchCheckpoint*` in `asm/ram_map_ewram.s` | Three EWRAM layers for live GY stacks and AI sim bookkeeping; see [expanded-graveyard.md](expanded-graveyard.md) |
| Removed-from-play buffers | `gRemovedFromPlay` in `asm/ram_map_ewram.s` | Two 40-card banish lists (80 bytes per duelist); see [removed-from-play.md](removed-from-play.md) |
| LP event latch | `gLpEventDepth` (u8) and `gLpEventSourceCard` (u16) in `asm/ram_map_ewram.s` | The depth of skeleton trigger runs on an LP event, and the card whose run is at that depth. `EffectOp_RunScript` (effect.c) saves both, sets depth + 1 and the source card for the run, and restores them after. The ON_LP_GAIN and ON_EFFECT_DAMAGE guards (`effect_skeleton_triggers.c`) refuse at depth 2 or more, and when the trigger's own card is the source. Declared in `include/effect_events.h` |
| Draw event latch | `gDrawEventDepth` (u8) and `gDrawEventSourceCard` (u16) in `asm/ram_map_ewram.s` | The depth of skeleton trigger runs on an ON_DRAW event, and the card whose run is at that depth. `EffectOp_RunScript` (effect.c) saves both, sets depth + 1 and the source card for the run, and restores them after. The TRAP_ON_OPP_DRAW / TRAP_ON_MY_DRAW guards (`effect_skeleton_triggers.c`) refuse at depth 2 or more, and when the trigger's own card is the source. Declared in `include/effect_events.h` |
| Per-turn name lock | `gNameLockCardId[2]` (u16 each, index DUEL_PLAYER / DUEL_OPPONENT) in `asm/ram_map_ewram.s`, placed after `gHangmanSelf` and before the AI backup block | The card id each fixed duelist cannot activate (or use the effects of) for the rest of the turn: Sangan and Witch of the Black Forest, and SK_SEARCH `"lock_name": true` (a1 `EFFECT_STEP_LOCK_NAME`). One id per duelist; a later Set overwrites. Set by `NameLock_Set` (`src_custom/effect_system/effect_name_lock.c`), read by `NameLock_IsLocked` at the activation gates, cleared by `NameLock_OnTurnBoundary` (`TryActivatingTurnEffects__Replacement`) and `NameLock_ResetDuelState` (`InitBoard__Replacement`). AI-backed (+4 bytes) |
| Timed rule locks (SK_TIMED_LOCK, PG21) | `gEffectTimedRuleLocks` (u64, 8 bytes) in `asm/ram_map_ewram.s`, after `gEffectBattlePhaseEnded` | The NO_SPELLS / NO_TRAPS bits of Sasuke Samurai #2's lock, for both duelists. OR-ed by `EffectTimedLocks_Add`, read by `Effect_GlobalRuleLocks` (`effect.c`) and `EffectTimedLocks_Has`, cleared by `EffectTimedLocks_OnTurnBoundary` (`EffectEvent_OnTurnBoundary`) and `EffectTimedLocks_ResetAll` (`InitBoard`). AI-backed (+0x08 bytes, `AI_SIM_SIZE_TIMED_RULE_LOCKS`) |
| Mask of Dispel marks (PG32) | `gEffectMarkCell` (u8 `[2][5]`, the marked cell + 1, 0 = none) and `gEffectMarkCardId` (u16 `[2][5]`) in `asm/ram_map_ewram.s`, after `gEffectTimedGrantFilter` | Per backrow zone of a Mask of Dispel: the Spell it marked (`SK_MARK_TARGET`, `src_custom/effect_system/effect_mark_target.c`). Read by `who MARKED_CONTROLLER` (ON_STANDBY) and by the `marked_gone` while. Cleared when the Mask leaves its zone (`EffectMarkTarget_OnZoneLeave`) and at duel reset. AI-backed (10 + 20 bytes) |
| Ground Collapse zone locks (PG32) | `gEffectZoneLockCells` (u8 `[2][5][2]`, `CellValue` of a locked Main Monster Zone, 0 = none) in `asm/ram_map_ewram.s`, after `gEffectMarkCardId` | Per backrow zone of a Ground Collapse: the two Main Monster Zones it locks (`SK_LOCK_ZONES`, `src_custom/effect_system/effect_zone_lock.c`). Read by `Effect_ZoneLocked(fixedRow, col)` at the placement and summon sites (both sides). Cleared when the Spell leaves its zone (`EffectZoneLock_OnZoneLeave`) and at duel reset. AI-backed (20 bytes) |
| Turn-counted monster locks (SK_BIND `until` `OPP_NEXT_2_TURNS`, PG23) | `gEffectMonsterLocks` (`struct EffectMonsterLock[2][5]`, 12-byte slots = 120 bytes used of the 0xA0 allocation) in `asm/ram_map_ewram.s`, after `gEffectTimedRuleLocks` | Per fixed duelist and monster column: the target card id, its rules (u64) and the controller's turns left (3 when locked in its own turn, else 2; one off at each of its End Phases). Written by `EffectBind_RecordMonsterLock`, read by `EffectBind_ZoneHasRule` / `EffectBind_HasMonsterTurnLock` (`effect_bind.c`), cleared when the target leaves and at duel start (`EffectBind_ResetAll`). AI-backed (+0xA0 bytes, `AI_SIM_SIZE_MONSTER_LOCKS`) |
| Stat deltas (SK_STAT_DELTA) | `gEffectScanAtkDelta[2][5]`, `gEffectScanDefDelta[2][5]`, `gEffectLastingDefDelta[2][5]`, `gEffectEotAtkDelta[2][5]`, `gEffectEotDefDelta[2][5]` (s16 each, 0x14 bytes each) in `asm/ram_map_ewram.s`, placed after `gNameLockCardId` and before the AI backup block | Per fixed monster cell (index 0 = player monster row). SCAN ATK / DEF: the continuous changes of SK_STAT_DELTA `SCAN` (PERMANENT entries), rebuilt by every permanent scan; zeroed where the scan clears its tempStages (`EffectStatDelta_ResetScan`, three sites in `permanent_effect_hooks.c`), at duel start (`EffectStatDelta_ResetAll`, `code_803F02C_hooks.c`) and per cell when the monster leaves (`EffectStatDelta_OnZoneCleared`). LASTING DEF: the one-shot DEF change, cleared when the cell is cleared. LASTING ATK is kept in `gEffectAtkScaleDelta`. UNTIL_EOT (PG11): `gEffectEotAtkDelta` / `gEffectEotDefDelta`, written by SK_STAT_DELTA `UNTIL_EOT`, SK_STAT_COPY and the Riryoku halving; cleared at the turn boundary (`EffectStatDelta_ClearEot`, `TryActivatingTurnEffects__Replacement`, beside `ClearAllRiryokuAtkDeltas`), with the cell (`EffectStatDelta_OnZoneCleared`) and at duel start (`EffectStatDelta_ResetAll`). Read by `ApplyEffectStatDeltasToCardInfo` (`effect_stat_delta.c`) in both stat overlay lists. AI-backed (+0x28 SCAN, +0x14 LASTING DEF, +0x28 UNTIL_EOT) |
| Draw Phase skip counters | `gEffectSkipDrawCount[2]` in `asm/ram_map_ewram.s` | 2 bytes, index DUEL_PLAYER / DUEL_OPPONENT: the number of that duelist's next Draw Phases skipped (0..3), written by `SK_SKIP_DRAW_PHASE` and read by the Draw Phase hook in `duel_main_hooks.c` (`effect_skip_draw.c`). Reset at duel start. Yowie keeps its own byte (`gYowieSkipDrawDuelist`); Yata-Garasu's skip uses this counter (PG24) |
| Final Countdown slots | `gEffectCountdownTurns[4]`, `gEffectCountdownOwners[4]` in `asm/ram_map_ewram.s` | PG18, 4 slots for `SK_WIN_COUNTDOWN` (`effect_countdown.c`): the turns still to count (0 = empty; each turn start takes one off, and at 0 the other duelist loses) and the fixed duelist who activated the card. Reset at duel start; in the AI backup |
| Battle Phase ended flag | `gEffectBattlePhaseEnded` in `asm/ram_map_ewram.s` | PG18, one byte for `SK_END_BATTLE_PHASE` (`effect_battle_phase.c`): nonzero once the turn duelist's Battle Phase has ended (no attack declaration by that duelist for the rest of the turn). Cleared at every turn switch and at duel start; in the AI backup |
| Vampire Baby battle kills (PG28) | `gEffectBattleKillCardIds` (4 bytes, 2 per fixed duelist, little-endian card id) in `asm/ram_map_ewram.s` after `gEffectMonsterLocks` | Set by `SK_NOTE_BATTLE_KILL`, read by the Battle Phase end row, forgotten by `SK_SPECIAL_SUMMON` `remembered`; cleared at every turn boundary and at duel start (`effect_battle_phase.c`). AI-backed (+0x04 bytes) |
| Battle kill this turn per monster cell (PG37, Armed Dragon LV5 / Horus LV4 End Phase) | `gEffectCellBattleKill` (10 bytes, `u8[2][5]`, row 0 = player monster row) in `asm/ram_map_ewram.s` after `gEffectBattleKillCardIds` | Set for the winner's cell by `EffectEvent_EmitBattleDestroys`, read by `while` `self_battle_killed_this_turn` (`effect_cell_battle_kill.c`); cleared after the turn-standby event (the End Phase rows run first) and at duel start. AI-backed (+0x0A bytes) |
| Draw Phase note (PG28, Drop Off) | `gEffectDrawNoteFixed`, `gEffectDrawNoteHandSlot` in `asm/ram_map_ewram.s` (Moved next to `gDrawPhaseNormalDrawActive`) | The Draw Phase normal draw's hand card, noted by the draw code and read by `EffectEvent_EmitDraw` (`effect_events.c`). Transient: no AI-sim backup (no Draw Phase in the simulation) |
| Control change return slots | `gEffectControlReturnIds[4]`, `gEffectControlReturnCells[4]`, `gEffectControlReturnOwners[4]` in `asm/ram_map_ewram.s` | 4 slots for `SK_TAKE_CONTROL` with `until` `END_OF_TURN` (`effect_skeleton_control.c`): the card id (`CARD_NONE` = empty), the fixed cell it holds (row low byte, column high byte) and the fixed duelist it returns to. Read at the turn boundary after the End Phase (`TryActivatingTurnEffects__Replacement`); cleared at duel start (`InitBoard__Replacement`) and after each return. Not written in the AI batch simulation |
| Trunk era filter | `gTrunkEraFilter`, `gTrunkRTapArmed`, `gTrunkEraFilterEnabled` in `asm/ram_map_ewram.s` | Out-of-duel trunk era filter (0 = all, N = CardEra N-1), R-tap arm latch, and the out-of-duel-only gate set around `TrunkMenuMain` in `start_menu_hooks.c`; filter reset in `InitTrunkData__Replacement` |
| Tribute summon record | `gTributeSummonTributedIds[3]` (u16 each, CARD_NONE = unused) and `gTributeSummonTributedCount` (u8) in `asm/ram_map_ewram.s`, placed after `gEffectLastingDefDelta` and before the AI backup block | The cards paid for the current Tribute Summon in payment order, and the tribute units paid (the units `gNumTributes` counts). Filled by `AddTributeCredit` (`kaiser_sea_horse.c`), `ApplyMonsterTributeFromFixedRow` (`soul_exchange.c`), `PayTributesFromMonsterRow` (`duel_helpers.c`) and `RecordAiTributeSummonTributes` (`ai_tribute_hooks.c`); reset by `ResetNumTributes`, the start of an AI or script Tribute Summon, `InitBoard__Replacement` (duel start, `code_803F02C_hooks.c`) and `ClearPendingTributeSummonCardId` (after the summon event). Read by `SummonTributeInfoMatches` (`effect_skeleton_triggers.c`, ON_SUMMON `tributes` / `tributed_filter`). AI-backed (+7 bytes) |
| AI simulation effect-table backup | `gAiSimEffectBackup` (1426 = 0x592 bytes after PG37: `gEffectCellBattleKill` (10 bytes) is added at the end of the list; `gHorusPending` (1 byte) and `gArmedDragonLv5Pending` (1 byte) are removed with their legacy files; Maju Garzett's RAM was never backed up. 1418 = 0x58A bytes after PG33: `gHandLevelDeltaTurn` (2 bytes, Cost Down) is added after `gEffectZoneLockCells`; the Cost Down bytes `gCostDownActive` and `gCostDownTargetDuelist` (not backed up) are removed; 1416 = 0x588 bytes after PG32: the Coffin Seller leave mask (`gCoffinSellerTriggeredLeaveMask`, 2 bytes) is removed with its legacy trap, and `gEffectMarkCell` (10 bytes), `gEffectMarkCardId` (20 bytes) and `gEffectZoneLockCells` (20 bytes) are added after `gEffectTimedGrantFilter`; 1368 = 0x558 bytes after PG31, unchanged size: `gEffectOncePerDuelUsed` (1 byte) replaces `gExchangeOfTheSpiritUsed`; after PG30: the Charm of Shabti byte (`gCharmProtectMask`) is removed, `gEffectTimedGrantRules` 16 and `gEffectTimedGrantFilter` 2 are added at the end, and the Coffin Seller leave mask (`gCoffinSellerTriggeredLeaveMask`, 2 bytes) was kept while its legacy trap was back (PG32 removes it); 1351 = 0x547 bytes after PG29, which replaces the 21 Weapon Change bytes with the 20-byte `gEffectAtkDefSwapUntil`; last allocation in `asm/ram_map_ewram.s`; PG28 adds 4 bytes for `gEffectBattleKillCardIds` (the last entry of the list; Vampire Baby's remembered battle kills per duelist); PG23 adds 160 bytes for `gEffectMonsterLocks` (the last entry of the list; it removes the Harpie Lady 3 counters and the D.D. Warrior / Des Kangaroo / Hyper Hammerhead pending bytes, which were not backed up); PG21 adds 8 bytes for `gEffectTimedRuleLocks` (SK_TIMED_LOCK, the last entry of the list); PG18 adds 9 bytes for `gEffectCountdownTurns`, `gEffectCountdownOwners` and `gEffectBattlePhaseEnded`, the three entries before it; PG11 adds 40 bytes for `gEffectEotAtkDelta` and `gEffectEotDefDelta`; the u32 RULE widening adds 20 bytes (`gEffectBindings` 0x64 to 0x78, 12-byte slots); the u64 RULE widening adds 40 bytes (`gEffectBindings` 0x78 to 0xA0, 16-byte slots); batch C adds 204 bytes, batch D adds 178 bytes, batch E adds 4 bytes (`gHangmanSelf`), the name lock adds 4 bytes (`gNameLockCardId`) and the stat deltas add 60 bytes (`gEffectScanAtkDelta`, `gEffectScanDefDelta`, `gEffectLastingDefDelta`), and the tribute summon record adds 7 bytes (`gTributeSummonTributedIds`, `gTributeSummonTributedCount`), each listed in its own row) | One copy of the effect-system tables a simulated candidate can change: `gEffectZoneCounters`, `gEffectBindings`, `gEffectDelayedDestroyIds`, `gEffectSpecialSummoned`, `gEffectAtkScaleDelta`, `gEffectAtkTrapIds`, `gEffectAtkTrapAmounts`, `gEffectAtkBattleOnly`, `gEffectOptUsedIds`, `gEffectOptUsedCount`, `gDynamicEquipLinks`, `gRemovedFromPlay`, then the per-duel state moved out of APPEND_DATA (`gExchangeOfTheSpiritUsed`, `gTourOfDoomPendingBlockFixed`, `gGladiatorBeastBattlePhaseActive`, `gDrawhandStandbyPending`, `gJenisDeckMilledThisTurn`, `gWindaSsUsed`, `gHarpieOracleGyPending`, `gHarpieOracleGyOptUsed`, `gChaosCommandMagicianBlockedOriginMonsterEffectId`, `gWindOnlyLockTurnDuelist`, `gWindOnlyLockActive`, `gDrainingShieldAttackResume`, `gCallOfTheHauntedAttackResume`, `gRevivedMonsterTurnCol`, `gAttackTollAlreadyPaid`, `gAiResimulateAttackerRow`, `gAiResimulateAttackerCol`, then the batch B activated-effect state: `gHangmanTargetRow`, `gHangmanBurnTarget`, `gLamiaHandZone`, `gScoutsProtect`, `gCrimsonLockFixed`, `gCrimsonLockArmed`, `gLantronNoDamageDuelist`, `gDoomLordReturnCardId`, `gDoomLordReturnOppFixed`, `gDoomLordReturnOwnerFixed`, `gDoomLordReturnStandbys`, `gDreamerPendingBanish`, `gCaptainTenaciousBattleDestroyPending`, `gCuriousPendingController`, `gHeliosDuoPending`, `gDeciderEpPending`, `gDynatagMonRow`, `gDreadnoughtServantSummonerFixed`, `gDreadnoughtServantGyIndex`, `gDmPendingCardId`, `gDmPendingController`, `gBrionacBounceRemaining`, `gArcanaXvMarkOpt`, `gGungnirDestroyRemaining`, `gCyberSlashPendingController`, `gCyberSlashPendingCardId`, `gCyberSlashPendingFixedRow`, `gCyberSlashPendingCol`, `gArmedDragonLv7Pending`, `gConductorProtectOptUsed`), then `gEffectCellBattleKill` (PG37, `u8[2][5]`). `AiSimEffectBackup_Save` / `AiSimEffectBackup_Restore` (`src_custom/ai_sim_effect_backup.c`) run in `sub_800EE24__Replacement` / `sub_800EE94__Replacement`, once per AI candidate. Sizes are the ram-map sizes; `tests/host/test_ai_sim_effect_backup.py` checks the order, sizes and sum. Add a table here and in the module, and bump the size, together |
| APPEND_DATA moved to EWRAM (per-duel, AI-backed) | `asm/ram_map_ewram.s` block "Moved from APPEND_DATA"; reset in `InitBoard__Replacement` (`src_custom/code_803F02C_hooks.c`) | Each variable was a `static ... APPEND_DATA` in ROM, so writes were lost. Now EWRAM, zero at boot. Trap/permanent/call-of-the-haunted/draining-shield/Harpie/Winda/Horus/Jenis/Gladiator Beast/Drawhand/Tour of Doom/Chaos Command Magician/Harpie Lady Elegance state is listed in the AI-sim backup row above. Reset functions: `ExchangeOfTheSpirit_ResetDuelState`, `TourOfDoom_ResetDuelState`, `AiDecision_ResetDuelState`, `DuelHelpers_ResetDuelState` (`src_custom/duel_helpers.c`), `DestinyHeroDrawhand_ResetDuelState`, `HorusEndPhase_ResetDuelState`, `ChaosCommandMagician_ResetDuelState`, `DrainingShield_ResetDuelState`, `CallOfTheHaunted_ResetDuelState` |
| APPEND_DATA moved to EWRAM, batch B (activated effects, per-duel) | Block "Moved from APPEND_DATA, batch B" in `asm/ram_map_ewram.s`; one `*_ResetDuelState` per owning file in `src_custom/activated_effects/`, called from `InitBoard__Replacement` (`src_custom/code_803F02C_hooks.c`) | 34 former `static ... APPEND_DATA` variables (Hangman, Lamia, Scouts, Crimson Blader, Weiss re-entry, Armed Dragon Lv5/Lv7, Lantron, Doom Lord, Dreamer, Captain Tenacious, Curious, Helios Duo, Decider, Dynatag, Dreadnought Servant, Dark Magician, Brionac, Arcana XV, Charm of Shabti, Gungnir, Cyber Slash, Harpie Conductor). Non-zero resets are the 0xFF sentinels only (CARD_NONE is 0). 32 are AI-backed; `gWeissMillReentry` and `gConductorProtectBusy` are re-entry guards and not backed up. `gDynatagMonRow` is written by `CanActivateDestinyHeroDynatagGy` and is backed up for that reason |
| APPEND_DATA moved to EWRAM, batch C (spell effects, per duel) | Block "Moved from APPEND_DATA, batch C" in `asm/ram_map_ewram.s`; one `*_ResetDuelState` per owning file in `src_custom/spell_effects/` (26 files), called from `InitBoard__Replacement` (`src_custom/code_803F02C_hooks.c`) | 45 former `static ... APPEND_DATA` variables. Non-zero resets are the 0xFF controller sentinels only: `gAromaGardenBoostController`, `gColdWaveLockController`, `gColosseumPendingDeckSummonController`, `gContactGateFusionReturnController`, `gDarkMagicalCircleTriggerOwner`, `gDarkMagicianCircleTriggerOwner`. The rest reset to their old initialisers (0, NULL, CARD_NONE = 0). 43 are AI-backed (block bytes added to `gAiSimEffectBackup`, 204 bytes, 818 = 0x332 total). Not backed up: `gSuppressFutureFusionLink` (re-entry guard) and `gEnShuffleExcludeId` (write-only scratch). Reset functions: `AncientGearDrill_ResetDuelState`, `AncientGearFactory_ResetDuelState`, `AromaGarden_ResetDuelState`, `BerserkerSoul_ResetDuelState`, `CelestialSwordEatos_ResetDuelState`, `ChainSummoning_ResetDuelState`, `ChickenGame_ResetDuelState`, `ColdWave_ResetDuelState`, `ColosseumCageOfTheGladiatorBeasts_ResetDuelState`, `ContactGate_ResetDuelState`, `CyberneticZone_ResetDuelState`, `DarkFusion_ResetDuelState`, `DarkMagicalCircle_ResetDuelState`, `DarkMagicianCircle_ResetDuelState`, `DifferentDimensionCapsule_ResetDuelState`, `EnEngageNeoSpace_ResetDuelState`, `EnShuffle_ResetDuelState`, `EvilAssault_ResetDuelState`, `FlavianColosseum_ResetDuelState`, `ForbiddenChalice_ResetDuelState`, `ForbiddenDress_ResetDuelState`, `ForbiddenLance_ResetDuelState`, `FusionDeployment_ResetDuelState`, `FusionDestiny_ResetDuelState`, `FutureFusion_ResetDuelState`, `GadgetBox_ResetDuelState` |
| APPEND_DATA moved to EWRAM, batch D (remaining spell effects, per duel, AI-backed) | Block "Moved from APPEND_DATA, batch D" in `asm/ram_map_ewram.s`; one `*_ResetDuelState` per owning file in `src_custom/spell_effects/` (24 files: `GenerationNext_ResetDuelState`, `GravekeepersInscription_ResetDuelState`, `HarpieLadyPhoenixFormation_ResetDuelState`, `HarpiesHuntingGround_ResetDuelState`, `HystericSign_ResetDuelState`, `InfectedMail_ResetDuelState`, `InstantContact_ResetDuelState`, `InstantFusion_ResetDuelState`, `LevelTuning_ResetDuelState`, `LightBarrier_ResetDuelState`, `LightForce_ResetDuelState`, `MoltingEscape_ResetDuelState`, `NepheShaddollFusion_ResetDuelState`, `NeutronBlast_ResetDuelState`, `OverDestiny_ResetDuelState`, `Pandemonium_ResetDuelState`, `ParallelWorldFusion_ResetDuelState`, `SecondCoinToss_ResetDuelState`, `ShiningSarcophagus_ResetDuelState`, `SupremeKingsCastle_ResetDuelState`, `TheClawOfHermos_ResetDuelState`, `TheGazeOfTimaeus_ResetDuelState`, `VipersRebirth_ResetDuelState`; `WeaponChange_ResetDuelState` was replaced by `EffectAtkDefSwap_ResetDuel` in PG29), called from `InitBoard__Replacement` (`src_custom/code_803F02C_hooks.c`) | 44 former `static ... APPEND_DATA` variables, 178 bytes added to `gAiSimEffectBackup` (all 44 are backed up; none is a re-entry guard or init latch). The bump allocator adds alignment padding, so the block spans 278 bytes. PG29 (Weapon Change): `gWeaponChangeSwapCells` (20) and `gWeaponChangeClearOnEndedFixed` (1) are replaced by `gEffectAtkDefSwapUntil[20]` (`src_custom/effect_system/effect_atk_def_swap.c`, one byte per board cell: the fixed duelist whose End Phase ends the ATK/DEF swap, `0xFF` = not swapped, reset to `0xFF` by `EffectAtkDefSwap_ResetDuel`). `AI_SIM_EFFECT_BACKUP_BYTES` goes from `0x548` to `0x547`. Non-zero resets are the 0xFF sentinels only: `gHarpiesHuntingGroundSummonController`, `gOverDestinyStampRow` / `gOverDestinyStampCol`, `gGazeStampRow` / `gGazeStampCol`, `gVipersStampRow` / `gVipersStampCol`. `CARD_NONE`, `NULL` and `FALSE` are 0 and reset to 0. `sMorphConverterExcludeId` (`morphtronic_converter.c`) stays in APPEND_DATA: it is never written, so its ROM initialiser is always correct. |
| APPEND_DATA moved to EWRAM, batch E (Hangman pending reference) | Block "Moved from APPEND_DATA, batch E" in `asm/ram_map_ewram.s`, just before the AI backup block; `Hangman_ResetDuelState` (`src_custom/activated_effects/arcana_force_xii_the_hangman.c`) | `gHangmanSelf` (`struct DuelCard *`, 4 bytes): the Hangman whose burn is pending. It was written and read in `arcana_force_xii_the_hangman.c`, but ROM dropped the write. Per duel: NULL at duel start, AI-backed (+4 bytes). |
| Writable APPEND_DATA left on purpose | `ALLOWLIST` in `tests/host/test_no_writable_append_data.py` | 28 `*_EnsureInit` latches (`static u8 ...Init APPEND_DATA`), each guarding only `EffectEvent_Subscribe`, which ignores duplicate handlers. `gSortableEntries` (pointer, never reassigned) and `sMorphConverterExcludeId` (never written). Any other writable APPEND_DATA fails the test: put that state in EWRAM instead |
| Light Spiral / Light of Destruction / Garoth guards | `gLightSpiralReentry`, `gLightOfDestructionReentry`, `gGarothMillReentry` (u8) | Mill re-entry guards (not backed up; set and cleared in the same call). Coffin Seller's leave mask was removed in PG32 (the Coffin Seller row is a skeleton TRAP_ON_CARD_SENT_TO_GY) |
| Duel helpers: hand select, face-up backrow cache, effect depths | `gSelectHandCardId` (u16), `gSelectHandPred` (fn pointer), `gFaceUpBackrowCache` (0x40), `gFaceUpBackrowCacheCount`, `gFaceUpBackrowCacheDepth`, `gSpellEffectResolveDepth`, `gMonsterEffectResolveDepth` (u8) in `src_custom/duel_helpers.c` | Transient selection filter, scoped face-up snapshot (8 entries of 8 bytes) and resolve-depth counters. Not backed up. Depths and cache state are reset at duel start |
| Once-per-duel activations / Tour of Doom / AI player-turn latch | `gEffectOncePerDuelUsed` (bit per fixed duelist, 1 = player, 2 = opponent; PG31, was `gExchangeOfTheSpiritUsed`), `gTourOfDoomPendingBlockFixed` (0xFF), `gAiWasPlayerTurn` (TRUE) | Once-per-duel marks (AI-backed, reset at duel start by `EffectOncePerDuel_ResetDuelState`), pending coin block (AI-backed), and AI opponent-turn tracking (not backed up, set to TRUE at duel start) |
| Thought bubble latest flag | `gLatestThoughtBubbleEventFlag` (u16, 0xFFFF = none) in `src_custom/flag_hooks.c` | Last flag set by `SetFlag`. Set to none in `InitFlags__Replacement` (not per duel, not backed up) |
| Wind-only summon lock | `gWindOnlyLockTurnDuelist` (0xFF), `gWindOnlyLockActive` in `src_custom/card_passives/harpie_lady_elegance_lock.c` | Summon lock for Harpie Lady Elegance (AI-backed). Cleared through `HarpieLadyElegance_ClearOnTurnBoundary` at duel start |
| Call of the Haunted / Draining Shield attack resume | `gCallOfTheHauntedAttackResume` (6 bytes), `gRevivedMonsterTurnCol` (0xFF), `gAttackTollAlreadyPaid`, `gAiResimulateAttackerRow` (0xFF), `gAiResimulateAttackerCol` (0xFF), `gDrainingShieldAttackResume` (6 bytes) | Pending attack resume and toll state (AI-backed). Named structs `DrainingShieldAttackResume` and `CallOfTheHauntedAttackResume` |
| Casino / custom card-shop pending duel | `gPlayFieldKeepDark` (`src_custom/casino/casino_common.c`), `gPendingCardShopDuel` (`src_custom/custom_decks/custom_decks.c`, struct `PendingCardShopDuel`) | UI and overworld state. Not backed up, no duel-start reset (zero at boot) |
| Battle phase, standby and mill state | `gGladiatorBeastBattlePhaseActive`, `gDrawhandStandbyPending`, `gJenisDeckMilledThisTurn` (2), `gWindaSsUsed`, `gHarpieOracleGyPending`, `gHarpieOracleGyOptUsed`, `gChaosCommandMagicianBlockedOriginMonsterEffectId` (u16) | Per-duel and per-turn state (AI-backed). Turn-boundary clears already existed; the duel-start reset covers the rest |
| AI scoring scratch | `gAiScoringSpellEffect` in `src_custom/ai_spell_hooks.c` | Spell effect id being scored (scratch, not backed up) |

Not moved, on purpose: the init latches `sFeatherStormInit`, `sHystericPartyInit`, `sTempleInit` and `sEffectEventsInited`, and the batch B latches (`sWendigoInit`, `sCameranInit`, `sBabyInit`, `sDreamerInit`, `sDarkestKnightInit`, the `inited` in `TryApplyDestinyHeroCaptainTenaciousStandby`, `sMegatonInit`, `sColossalInit`, `sMucusInit`, `sJetInit`, `sCuriousInit`, `sNoblemanInit`, `sNordenInit`, `sEmpressInit`, `sClawsInit`, `sCrossKeeperInit`, `sShaddollDragonInit`, `sBaboonInit`, `sAromaLpInit`, `sDmDestroyInit`, `sDenierInit`, `sCyberSlashInit`, `sDariusInit`, `sHarpieConductorInit`; each only calls `EffectEvent_Subscribe`, which dedupes, so a ROM latch that never sticks is harmless), and `sHangmanSelf` (never read or written). The batch A/B rule for latches: a latch that does more than subscribe would be moved and the `gSortableEntries` pointer (never reassigned, so the ROM copy is correct).

## TODO

- Consider renaming the save-slot symbols to make the primary/backup relationship more explicit.
- Add a short comment near each region boundary explaining why that boundary is safe.
- If more persistent data is added, split the flash section into subgroups for save blocks, mirrored arrays, and one-off records.

## Limitations & Bugs

- `ram_map.s` is only a declaration file; it does not enforce bounds at runtime.
- If a symbol is assigned the wrong address, the compiler and linker will usually not catch the logic error.
- The flash region only reserves the lower `0x8000` bytes because that is the portion the current save code actually uses.
- Cursor-based placement is only safe when the sequence length is updated consistently with the backing storage and all consumers.
