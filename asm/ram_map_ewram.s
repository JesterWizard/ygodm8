@ =============================================================================
@ EWRAM free space
@ =============================================================================
@ Range: 0x02025840–0x02040000 (larger runtime arrays and duel state)
@
@ EWRAM layout below the bump pool (0x02000400–0x02025840):
@
@   0x02000000  gPaletteBuffer         1 KB     Palette shadow
@   0x02000400  gBgVram / gVr /
@               gVramBuffer           96 KB     Tile/screenblock data buffer
@   0x02018400  gOamBuffer             1 KB     Sprite attribute shadow
@   0x02018800  gSharedMem            ~17 KB    Decompression scratch / palette+OAM backup
@   0x0201CB20  Vanilla .bss globals  ~35 KB    card.o, ai.o, deck_menu.o, gDuel, etc.
@   0x02025840  FreeEwramSpaceTop     —         Bump allocator pool start

SET_DATA FreeEwramSpaceTop,     0x02025840
SET_DATA FreeEwramSpaceBottom,  0x02040000
SET_DATA UsedFreeEwramSpaceTop, FreeEwramSpaceBottom

.macro _kernel_malloc_ewram name, size
    .set UsedFreeEwramSpaceTop, UsedFreeEwramSpaceTop - \size
    .set UsedFreeEwramSpaceTop, UsedFreeEwramSpaceTop & ~3
    SET_DATA \name, UsedFreeEwramSpaceTop
.endm

.macro _kernel_malloc_ewram_array name, size
    .set UsedFreeEwramSpaceTop, UsedFreeEwramSpaceTop - \size
    .set UsedFreeEwramSpaceTop, UsedFreeEwramSpaceTop & ~3
    SET_ARRAY \name, UsedFreeEwramSpaceTop, \size
.endm

@ -- Cost seed & delayed effects -----------------------------------------------

@ Persistent randomized-cost seed record lives in the save slot buffer.
_kernel_malloc_ewram sStoredCostSeedRecord, 0x8

@ Bitfield for one-shot delayed duel effects keyed by duelist.
_kernel_malloc_ewram_array gDelayedDuelEffects, 0x2

@ -- Expanded graveyard (two duelists x 40 u16 card IDs = 0xA0 bytes total) ------------
@ See documentation/expanded-graveyard.md

_kernel_malloc_ewram_array gExpandedGraveyard, 0xA0

@ -- Removed from play (two duelists x 40 u16 card IDs = 0xA0 bytes total) -----------
@ See documentation/removed-from-play.md

_kernel_malloc_ewram_array gRemovedFromPlay, 0xA0

@ -- Hand modifiers & board stat overlays --------------------------------------

@ Active while Cost Down reduces monster levels in the active duelist's hand.
_kernel_malloc_ewram gCostDownActive, 1
@ DUEL_PLAYER or DUEL_OPPONENT; set when Cost Down resolves.
_kernel_malloc_ewram gCostDownTargetDuelist, 1

@ Per-board-cell Copycat stats copied on activation (20 cells x 5 bytes).
_kernel_malloc_ewram_array gCopycatBoardStats, 0x64

@ Active Mage Power / United We Stand equip links (5 slots x 16 bytes).
_kernel_malloc_ewram_array gDynamicEquipLinks, 0x50

@ Riryoku pending target zones during two-step activation.
_kernel_malloc_ewram gRiryokuSourceRow, 1
_kernel_malloc_ewram gRiryokuSourceCol, 1
_kernel_malloc_ewram gRiryokuRecipientRow, 1
_kernel_malloc_ewram gRiryokuRecipientCol, 1

@ Creature Swap pending target zones during activation.
_kernel_malloc_ewram gCreatureSwapPlayerRow, 1
_kernel_malloc_ewram gCreatureSwapPlayerCol, 1
_kernel_malloc_ewram gCreatureSwapOppRow, 1
_kernel_malloc_ewram gCreatureSwapOppCol, 1

@ Riryoku ATK deltas keyed by gDuel.board cell index (20 cells x 2 bytes).
_kernel_malloc_ewram_array gRiryokuAtkDelta, 0x28

@ Light End Dragon ATK/DEF stage reduction per opponent column (6 cells x 1 byte = 5 cols + sentinel).
@ Value = number of stages (each = 500 ATK/DEF). e.g. -3 = -1500 ATK and -1500 DEF.
_kernel_malloc_ewram_array gLightEndDragonDefStages, 0x6

@ Power Bond ATK bonus keyed by gDuel.board cell index (20 cells x 2 bytes).
_kernel_malloc_ewram_array gPowerBondAtkBonus, 0x28
@ Power Bond End Phase burn pending for the turn player (2 bytes).
_kernel_malloc_ewram gPowerBondEndPhaseBurn, 2

_kernel_malloc_ewram gCyberBarrierDragonUsedMask, 4

@ Gaia fusion effect: permanent target ATK delta keyed by board cell (20 cells x 2 bytes).
_kernel_malloc_ewram_array gElementalHeroGaiaTargetAtkDelta, 0x28
@ Board cell index for Gaia's active ATK boost (0xFFFF = none).
_kernel_malloc_ewram gElementalHeroGaiaBoostCellIndex, 2
@ ATK Gaia gained from its fusion effect while still on field.
_kernel_malloc_ewram gElementalHeroGaiaBoostAmount, 2

@ Zone used by the most recent GetFinalStage call before SetFinalStat.
_kernel_malloc_ewram gSetFinalStatZone, 4

@ Embodiment of Apophis trap/monster zone pairs (5 slots x 5 bytes).
_kernel_malloc_ewram_array gApophisLinks, 0x19
@ Re-entrancy guard while clearing linked Apophis zones.
_kernel_malloc_ewram gApophisClearingPartner, 1

@ Bitfield for one-shot shiny-zone pickups: 16 bytes, 1 bit per flag.
_kernel_malloc_ewram_array gShinyZoneFlags, 0x10

@ Active custom field spell runtime state.
_kernel_malloc_ewram gActiveCustomFieldSpellId, 1
_kernel_malloc_ewram gActiveFieldSpellZoneRow, 1
_kernel_malloc_ewram gActiveFieldSpellZoneCol, 1
_kernel_malloc_ewram gActiveFieldSpellController, 1

@ -- Custom card inventory (EWRAM; flash mirrors in SRAM below) ----------------
@ CUSTOM_CARD_QTY_BYTES is sized from CUSTOM_CARD_QTY_BYTES (even, floor 0x200).
@ Keep this block contiguous; do not interleave other symbols between qty arrays.

@ Expanded card-shop sorted list, padded to full 7-card rows for every generated card.
_kernel_malloc_ewram_array gCustomShopCardList, CUSTOM_SHOP_CARD_LIST_BYTES

_kernel_malloc_ewram_array gCustomTrunkCardQty, CUSTOM_CARD_QTY_BYTES
_kernel_malloc_ewram_array gCustomShopCardQty, CUSTOM_CARD_QTY_BYTES
_kernel_malloc_ewram_array gCustomPlayerTempCardQty, CUSTOM_CARD_QTY_BYTES
@ Entropy seed mixed into cost randomization LFSR when randomize_card_costs_at_start.
_kernel_malloc_ewram gCostEntropyState, 0x4

@ Trunk + deck ownership totals for custom card IDs (grows with CUSTOM_CARD_QTY_BYTES).
_kernel_malloc_ewram_array gCustomTotalCardQty, CUSTOM_CARD_QTY_BYTES

@ Card-shop session stock for custom card IDs (mirrors gCustomShopCardQty while shopping).
_kernel_malloc_ewram_array gCustomShopTempCardQty, CUSTOM_CARD_QTY_BYTES

@ Card-sort working set (vanilla gSortableEntries @ 0x2018800 only fits 800 × 12-byte entries).
@ ponytail: ceiling = NUM_TOTAL_CARDS; 12-byte SortableEntry layout must match card_sort_hooks.c.
@ CUSTOM_CARD_QTY_BYTES is multiple of 4 so this lands 4-byte aligned for u64 sortKey.
_kernel_malloc_ewram_array gExpandedSortableEntries, SORTABLE_ENTRIES_BYTES

@ -- Trunk menu ----------------------------------------------------------------

@ Custom trunk menu list tail (u16 card IDs) and sort scratch (vanilla + custom entries).
_kernel_malloc_ewram_array gTrunkMenuCustomCards, TRUNK_MENU_CUSTOM_CARD_BYTES
_kernel_malloc_ewram_array gTrunkMenuSortCards, TRUNK_MENU_SORT_LIST_BYTES
@ Cached trunk list size when hide_unowned_trunk_cards is enabled (avoids full scans per scroll).
@ ponytail: CUSTOM_CARD_QTY_BYTES is kept even (add_card_art.py) so these u16s stay aligned;
@ a 1-byte pad here would *break* that when qty is even.
_kernel_malloc_ewram gTrunkVisibleCardCount, 0x2
_kernel_malloc_ewram gTrunkVisibleStandardCount, 0x2

@ Trunk sub-menu extension framework (up to 5 custom options).
_kernel_malloc_ewram gTrunkSubMenuCustomCount, 0x1
_kernel_malloc_ewram gTrunkSubMenuCustomOptions, 0x28
@ Set by custom actions to request sub-menu loop exit (e.g. after switching to extra deck view).
_kernel_malloc_ewram gTrunkSubMenuExitRequest, 0x1

@ Extra deck view active flag (1 = trunk shows extra deck instead of trunk cards).
_kernel_malloc_ewram gTrunkExtraDeckViewActive, 0x1

@ -- Player decks --------------------------------------------------------------

.set PLAYER_DECK_CARD_BYTES, 0x50

@ Multiple player decks (decks 1/2/3 card lists in EWRAM; deck 1 also mirrored in vanilla save).
_kernel_malloc_ewram_array gPlayerDeck1Cards, PLAYER_DECK_CARD_BYTES
_kernel_malloc_ewram_array gPlayerDeck2Cards, PLAYER_DECK_CARD_BYTES
_kernel_malloc_ewram_array gPlayerDeck3Cards, PLAYER_DECK_CARD_BYTES
@ Extra decks (15 u16 per deck = 30 bytes).
.set EXTRA_DECK_CARD_BYTES, 0x1E
_kernel_malloc_ewram_array gPlayerDeck1ExtraDeck, EXTRA_DECK_CARD_BYTES
_kernel_malloc_ewram_array gPlayerDeck2ExtraDeck, EXTRA_DECK_CARD_BYTES
_kernel_malloc_ewram_array gPlayerDeck3ExtraDeck, EXTRA_DECK_CARD_BYTES

@ XYZ overlay units: count[2][5] + ids[2][5][5] u16 (max 5 mats/zone).
.set XYZ_OVERLAY_COUNT_BYTES, 0x0A
.set XYZ_OVERLAY_IDS_BYTES, 0x64
_kernel_malloc_ewram_array gXyzOverlayCount, XYZ_OVERLAY_COUNT_BYTES
_kernel_malloc_ewram_array gXyzOverlayIds, XYZ_OVERLAY_IDS_BYTES

@ Legacy-reserved capacity slots. Runtime deck capacity is the single vanilla gDeckCapacity.
_kernel_malloc_ewram gPlayerDeck2Capacity, 0x4
_kernel_malloc_ewram gPlayerDeck3Capacity, 0x4
_kernel_malloc_ewram gActiveDeckIndex, 0x1

@ -- Expanded hand (overflow slots per duelist; DuelCard is 8 bytes) -----------
@ ponytail: board stays MAX_ZONES_IN_ROW; only hands grow via these extras.
@ 2 duelists * 5 extras * 8 bytes = 0x50.
_kernel_malloc_ewram_array gHandExtraSlots, 0x50

@ -- Runtime config EWRAM mirror (debug-menu-toggleable) -----------------------

@ Mirror of RuntimeConfig in EWRAM so the debug menu can toggle configs at runtime.
@ Initialized from the const ROM copy (gRuntimeConfigRom) at boot.
@ sizeof(RuntimeConfig) ≈ 0x48; allocate 0x60 for padding headroom.
@ expanded_card_hand added — keep padding above sizeof(RuntimeConfig).
_kernel_malloc_ewram_array gRuntimeConfigEwram, 0x60

@ -- Debug menu & duel rulesets ------------------------------------------------

@ Debug menu: AI controls both duelists when enabled.
_kernel_malloc_ewram gDebugAiBothSidesMode, 1
@ Start/debug menu cursor icon (eye / kuriboh / puzzle).
_kernel_malloc_ewram gMenuCursorId, 1
_kernel_malloc_ewram gDebugSaveAnywhereData, 0xC
_kernel_malloc_ewram gDebugMenuPendingSaveAnywhere, 0x1
_kernel_malloc_ewram gDebugSaveAnywherePendingCapture, 0x1
_kernel_malloc_ewram gDebugSaveAnywhereRestorePending, 0x1
@ Continue path: defer optional flash extras until after Game Menu / first map load.
_kernel_malloc_ewram gLoadCustomSaveExtrasPending, 0x1
_kernel_malloc_ewram gDebugSaveAnywhereApplyCoordsPending, 0x1
_kernel_malloc_ewram gDebugSaveAnywhereOpenDialogPending, 0x1
_kernel_malloc_ewram gDebugSaveAnywhereOpenDialogReady, 0x1

@ Debug menu: active duel ruleset (default / Duelist Kingdom).
_kernel_malloc_ewram gDebugRuleset, 1

@ Timed duel puzzles: active id (index + 1), pending menu selection, completion bitfield.
_kernel_malloc_ewram gTimedDuelActiveId, 1
_kernel_malloc_ewram gDebugMenuPendingTimedDuelIndex, 1
_kernel_malloc_ewram_array gTimedDuelCompletionFlags, 0x10

@ Mechanics tutorials: active id (index + 1), intro-shown flag, pending summon card.
_kernel_malloc_ewram gMechanicsTutorialActiveId, 1
_kernel_malloc_ewram gMechanicsTutorialIntroDone, 1
@ ponytail: pad keeps gMechanicsTutorialPendingCardId on an even EWRAM address.
_kernel_malloc_ewram gMechanicsTutorialPendingCardId_Align, 1
_kernel_malloc_ewram gMechanicsTutorialPendingCardId, 2

@ Status menu: one byte per Millennium Item (nonzero = owned).
_kernel_malloc_ewram_array gMillenniumItemsOwned, 7

@ Duelist Kingdom: active duelist already attacked this turn.
_kernel_malloc_ewram gDebugRulesetTurnAttackUsed, 1

@ The Dark Door: active duelist already attacked this turn while it is on the field.
_kernel_malloc_ewram gTheDarkDoorTurnAttackUsed, 1

@ TRUE while AiSimulateAllCandidateActions runs; must be EWRAM (not APPEND_DATA/ROM).
_kernel_malloc_ewram gAiSimInBatch, 1
_kernel_malloc_ewram gAiSimInBatchPad, 1
@ Fast-AI board scan flags for one think (see AiSimBoardCtx in ai_sim_fast.c).
_kernel_malloc_ewram gAiSimBoard, 8

@ AI simulation: saved per-turn attack flags while vanilla AI save/restore runs.
_kernel_malloc_ewram gAiSimSavedDebugRulesetTurnAttackUsed, 1
_kernel_malloc_ewram gAiSimSavedTheDarkDoorTurnAttackUsed, 1
_kernel_malloc_ewram gAiSimSavedVengefulBogSpiritMaskOpponentRow, 1
_kernel_malloc_ewram gAiSimSavedVengefulBogSpiritMaskPlayerRow, 1
_kernel_malloc_ewram gAiSimSavedCyberBarrierDragonUsedMask, 4

@ -- IWRAM bump (mid-EWRAM block; uses _kernel_malloc above) -------------------
@ Smarter AI, overworld, and intro state need IWRAM but sit mid-EWRAM for stable layout.

@ Smarter AI duel-local memory (last action, board knowledge, attack order).
_kernel_malloc gAiDuelMemory, 40

@ Skip one overworld end-frame after a submenu (debug menu, deck viewer, etc.).
_kernel_malloc gSkipOverworldEndFrameAfterSubmenu, 1

@ World-map thought bubble visibility (u8 avoids unaligned IWRAM access).
_kernel_malloc gShowThoughtBubbles, 1

@ Shiny-zone sparkle animation frame timer (0..59).
_kernel_malloc gShinySparkleAnimTimer, 1

@ -- Overworld duel icon cache -------------------------------------------------
@ Per-NPC eligibility (15 x 8-byte entries). Must be RAM — APPEND_DATA is ROM.
_kernel_malloc_ewram gDuelIconCache, 0x78

@ -- Debug deck swap & save restore --------------------------------------------

@ Debug deck preset swap: original deck 1 backup in EWRAM (40 x u16) while a preset is active.
_kernel_malloc_ewram_array gDebugDeckSwapBackup, PLAYER_DECK_CARD_BYTES
@ Original Extra Deck 1 backup (15 x u16) paired with gDebugDeckSwapBackup.
_kernel_malloc_ewram_array gDebugDeckSwapExtraBackup, EXTRA_DECK_CARD_BYTES
_kernel_malloc_ewram gDebugDeckSwapActivePreset, 1
@ TRUE when gDebugDeckSwapBackup holds the saved original deck (also mirrored to flash on save).
_kernel_malloc_ewram gDebugDeckSwapBackupValid, 1

@ Active deck index while sub_80351F8 builds the vanilla 0x747 blob.
_kernel_malloc_ewram gPlayerDeckSaveRestoreActiveDeck, 0x1

@ -- Draw-phase skip flags -----------------------------------------------------

@ DUEL_PLAYER/DUEL_OPPONENT whose next draw phase is skipped by Yata Garasu, else 0xFF.
_kernel_malloc_ewram gYataGarasuSkipDrawDuelist, 1
@ DUEL_PLAYER/DUEL_OPPONENT whose next draw phase is skipped by Time Seal, else 0xFF.
_kernel_malloc_ewram gTimeSealSkipDrawDuelist, 1
@ DUEL_PLAYER/DUEL_OPPONENT whose draw phases are skipped by Reckless Greed, else 0xFF.
_kernel_malloc_ewram gRecklessGreedSkipDrawDuelist, 1
@ Remaining draw phases to skip for Reckless Greed (0 when inactive).
_kernel_malloc_ewram gRecklessGreedSkipDrawRemaining, 1
@ Nonzero while the draw-phase normal draw is running (Drop Off gate).
_kernel_malloc_ewram gDrawPhaseNormalDrawActive, 1
@ DUEL_PLAYER/DUEL_OPPONENT whose next draw phase is skipped by Fenrir, else 0xFF.
_kernel_malloc_ewram gFenrirSkipDrawDuelist, 1
@ DUEL_PLAYER/DUEL_OPPONENT whose next draw phase is skipped by Yowie, else 0xFF.
_kernel_malloc_ewram gYowieSkipDrawDuelist, 1

@ -- Title screen & video player -----------------------------------------------

@ Title screen idle frame counter (u16, counts frames with no button press).
@ ponytail: pad keeps gTitleScreenIdleFrames on an even EWRAM address.
_kernel_malloc_ewram gTitleScreenIdleFrames_Align, 1
_kernel_malloc_ewram gTitleScreenIdleFrames, 2

@ Set to 1 after the intro video finishes playing. Lives in IWRAM so it survives the
@ COMET blob's bx 0x08000000 cold boot (crt0 / AgbMain don't clear IWRAM). The blob
@ copies code to 0x03000000-0x03001524; our IWRAM pool is at 0x03007xxx, well above
@ the overwritten range.
_kernel_malloc gIntroVideoPlayed, 1

@ Video player state: 1 = playing, 0 = idle.
_kernel_malloc_ewram gVideoPlayerState, 1
@ Current frame index being played.
@ ponytail: pad keeps gVideoPlayerFrameIndex on an even EWRAM address.
_kernel_malloc_ewram gVideoPlayerFrameIndex_Align, 1
_kernel_malloc_ewram gVideoPlayerFrameIndex, 2

@ -- End-of-turn field spell destruction ---------------------------------------

@ Skeleton SK_DESTROY_AT_END_PHASE: u16[2][MAX_ZONES_IN_ROW] card ids (0 = empty), row 0 = player monster row.
_kernel_malloc_ewram_array gEffectDelayedDestroyIds, 0x14
@ Skeleton Spell Counters (SK_ADD_COUNTER / SK_REMOVE_COUNTER): u8[2][MAX_ZONES_IN_ROW], row 0 = player monster row.
_kernel_malloc_ewram_array gEffectZoneCounters, 0xA
@ Skeleton TURN stages (SK_STAGE mode TURN / SELF_TURN, effect_turn_stages.c): card id per fixed monster cell,
@ u16[2][MAX_ZONES_IN_ROW] (0 = CARD_NONE, empty), row 0 = player monster row.
_kernel_malloc_ewram_array gEffectTurnStageIds, 0x14
@ Signed stage amount per cell (paired with gEffectTurnStageIds): s8[2][MAX_ZONES_IN_ROW].
_kernel_malloc_ewram_array gEffectTurnStageAmounts, 0xA
@ Skeleton ATK scale (SK_ATK_SCALE, effect_atk_scale.c): s16[2][MAX_ZONES_IN_ROW] ATK change per fixed monster cell.
_kernel_malloc_ewram_array gEffectAtkScaleDelta, 0x14
@ Attack trap that halved the cell's monster (u16[2][MAX_ZONES_IN_ROW], CARD_NONE = none) and the change it made (s16).
_kernel_malloc_ewram_array gEffectAtkTrapIds, 0x14
_kernel_malloc_ewram_array gEffectAtkTrapAmounts, 0x14
@ 1 = the cell's attack-trap change is battle-only (ATTACKER ZERO): EffectAtkScale_EndBattle undoes it (u8[2][MAX_ZONES_IN_ROW]).
_kernel_malloc_ewram_array gEffectAtkBattleOnly, 0xA
@ ponytail: pad keeps EWRAM layout stable; Heated Heart stats come from dynamic equip link.
_kernel_malloc_ewram gHeatedHeartPad, 2

@ -- Turn flow & AI re-simulation ----------------------------------------------

@ Set when The Unhappy Maiden ends the active duelist's turn during battle.
@ Allocated last so earlier EWRAM symbols (trunk/sort buffers) keep stable addresses.
_kernel_malloc_ewram gForceActiveTurnEnd, 1
@ Set when Call of the Haunted interrupts an AI attack; AI_Main re-simulates actions.
_kernel_malloc_ewram gAiResimulateAfterCallOfTheHaunted, 1
_kernel_malloc_ewram gAiSimSavedResimulateAfterCallOfTheHaunted, 1
@ Nonzero after battle destruction until effect text/turn-end resolve (see the_unhappy_maiden.c).
_kernel_malloc_ewram gPendingUnhappyMaiden, 1

@ -- Battle graveyard deferrals ------------------------------------------------

@ Set when Sangan/Witch is sent to graveyard during battle; cleared after battle UI.
_kernel_malloc_ewram gDeferGraveyardDrawBattleResolve, 1
@ DUEL_PLAYER/DUEL_OPPONENT draw pending after graveyard popup, else PENDING_GRAVEYARD_DRAW_NONE.
_kernel_malloc_ewram gPendingGraveyardDrawFixedDuelist, 1
@ TRUE when the most recent graveyard sentinel write came from a field zone, not hand.
_kernel_malloc_ewram gGraveyardSendWasFromField, 1
@ TRUE when the next field ClearZone came from a return-to-hand copy, not destruction (no ON_SENT_TO_GY event; effect_events.c).
_kernel_malloc_ewram gSuppressSentToGyEvent, 1
_kernel_malloc_ewram gFamiliarKnightBattleDestroyPending, 1
_kernel_malloc_ewram gElementalHeroFlashBattleDestroyPending, 1

@ -- Battle destruction triggers (per-card pending state) ------------------------

@ Bitmask: DUEL_PLAYER/DUEL_OPPONENT had Giant Rat destroyed in battle.
_kernel_malloc_ewram gGiantRatBattleDestroyMask, 1
@ DUEL_PLAYER/DUEL_OPPONENT controller for a pending Vampire Baby battle summon, else 0xFF.
_kernel_malloc_ewram gVampireBabyPendingController, 1
@ Fixed duelist whose graveyard holds the destroyed monster for Vampire Baby.
_kernel_malloc_ewram gVampireBabyPendingGraveyardDuelist, 1
@ Card ID of the monster Vampire Baby destroyed in battle.
@ ponytail: pad keeps gVampireBabyPendingCardId on an even EWRAM address.
_kernel_malloc_ewram gVampireBabyPendingCardId_Align, 1
_kernel_malloc_ewram gVampireBabyPendingCardId, 2
@ TRUE when the next hand ClearZone is a graveyard send, not summon cleanup.
_kernel_malloc_ewram gAbsoluteZeroHandGyClearPending, 1
@ TRUE while hand ClearZone is summon placement cleanup, not a leave.
_kernel_malloc_ewram gAbsoluteZeroHandSummonCleanupPending, 1
@ TRUE while fusion material payment / result summon runs.
_kernel_malloc_ewram gAbsoluteZeroSuppressLeave, 1
@ DUEL_PLAYER/DUEL_OPPONENT controller for a pending Ghost Knight of Jackal battle summon, else 0xFF.
_kernel_malloc_ewram gGhostKnightOfJackalPendingController, 1
@ Fixed duelist whose graveyard holds the monster Jackal destroyed in battle.
_kernel_malloc_ewram gGhostKnightOfJackalPendingGraveyardDuelist, 1
@ Arcana Force VII Heads: controller who steals the destroyed monster, else 0xFF.
_kernel_malloc_ewram gArcanaForceViiChariotPendingController, 1
@ Fixed duelist whose GY holds Chariot's battle-destroyed monster.
_kernel_malloc_ewram gArcanaForceViiChariotPendingGraveyardDuelist, 1
@ Goyo Guardian battle-steal controller / GY owner, else 0xFF.
_kernel_malloc_ewram gGoyoGuardianPendingController, 1
_kernel_malloc_ewram gGoyoGuardianPendingGraveyardDuelist, 1
@ Destiny HERO Double Dude battle-destroy pending bits (1=player, 2=opp).
_kernel_malloc_ewram gDoubleDudeBattleDestroyedPending, 1
@ Amazoness Spy battle-destroy recycle controller, else 0xFF.
_kernel_malloc_ewram gAmazonessSpyPendingController, 1
@ Amazoness Trainee: defender returned to deck bottom (row/col), else 0xFF row.
_kernel_malloc_ewram gAmazonessTraineePendingDefenderRow, 1
_kernel_malloc_ewram gAmazonessTraineePendingDefenderCol, 1
_kernel_malloc_ewram gAmazonessTraineePendingAttackerRow, 1
_kernel_malloc_ewram gAmazonessTraineePendingAttackerCol, 1
@ Amazoness Sage end-of-Damage-Step fixed row/col, else 0xFF row.
_kernel_malloc_ewram gAmazonessSagePendingRow, 1
_kernel_malloc_ewram gAmazonessSagePendingCol, 1
@ DUEL_PLAYER/DUEL_OPPONENT LP gain pending for Guardian Angel Joan, else 0xFF.
_kernel_malloc_ewram gPendingGuardianAngelJoanDuelist, 1
@ Original ATK of the monster Joan destroyed in battle.
@ ponytail: pad keeps gPendingGuardianAngelJoanDestroyedAtk on an even EWRAM address.
_kernel_malloc_ewram gPendingGuardianAngelJoanDestroyedAtk_Align, 1
_kernel_malloc_ewram gPendingGuardianAngelJoanDestroyedAtk, 2
@ DUEL_PLAYER/DUEL_OPPONENT LP gain pending for Royal Knight, else 0xFF.
_kernel_malloc_ewram gPendingRoyalKnightDuelist, 1
@ Original DEF of the monster Royal Knight destroyed in battle.
@ ponytail: pad keeps gPendingRoyalKnightDestroyedDef on an even EWRAM address.
_kernel_malloc_ewram gPendingRoyalKnightDestroyedDef_Align, 1
_kernel_malloc_ewram gPendingRoyalKnightDestroyedDef, 2
@ DUEL_PLAYER/DUEL_OPPONENT LP gain pending for Elemental HERO Steam Healer, else 0xFF.
_kernel_malloc_ewram gPendingElementalHeroSteamHealerDuelist, 1
@ Original ATK of the monster Steam Healer destroyed in battle.
@ ponytail: pad keeps gPendingElementalHeroSteamHealerDestroyedAtk on an even EWRAM address.
_kernel_malloc_ewram gPendingElementalHeroSteamHealerDestroyedAtk_Align, 1
_kernel_malloc_ewram gPendingElementalHeroSteamHealerDestroyedAtk, 2
@ DUEL_PLAYER/DUEL_OPPONENT burn pending for Elemental HERO Flame Wingman, else 0xFF.
_kernel_malloc_ewram gPendingElementalHeroFlameWingmanDuelist, 1
@ Original ATK of the monster Flame Wingman destroyed in battle.
@ ponytail: pad keeps gPendingElementalHeroFlameWingmanDestroyedAtk on an even EWRAM address.
_kernel_malloc_ewram gPendingElementalHeroFlameWingmanDestroyedAtk_Align, 1
_kernel_malloc_ewram gPendingElementalHeroFlameWingmanDestroyedAtk, 2
@ Flame Wingman / Shining Flare Wingman card id for pending battle-burn text.
_kernel_malloc_ewram gPendingElementalHeroFlameWingmanEffectCardId, 2
@ Tempest anchor/protected fixed zones; 0xFF when inactive.
_kernel_malloc_ewram gElementalHeroTempestAnchorRow, 1
_kernel_malloc_ewram gElementalHeroTempestAnchorCol, 1
_kernel_malloc_ewram gElementalHeroTempestProtectedRow, 1
_kernel_malloc_ewram gElementalHeroTempestProtectedCol, 1
@ Tempest activation targeting scratch (pick phase + origin zone).
_kernel_malloc_ewram gElementalHeroTempestPickPhase, 1
_kernel_malloc_ewram gElementalHeroTempestOriginRow, 1
_kernel_malloc_ewram gElementalHeroTempestOriginCol, 1

_kernel_malloc_ewram gElementalHeroWildedgeAttackedMask, 1
_kernel_malloc_ewram gElementalHeroWildedgeEffectActive, 1
_kernel_malloc_ewram gElementalHeroWildedgeAnchorRow, 1
_kernel_malloc_ewram gElementalHeroWildedgeAnchorCol, 1
_kernel_malloc_ewram gElementalHeroNecroshadeUsed, 1
@ Elemental HERO Core: post-battle destroy origin zone (0xFF = none).
_kernel_malloc_ewram gElementalHeroCoreBattledRow, 1
_kernel_malloc_ewram gElementalHeroCoreBattledCol, 1
@ Elemental HERO Ice Edge: post-direct-attack destroy origin zone (0xFF = none).
_kernel_malloc_ewram gElementalHeroIceEdgeBattledRow, 1
_kernel_malloc_ewram gElementalHeroIceEdgeBattledCol, 1
@ Elemental HERO Blazeman: copied stats source + zone (until end of turn).
_kernel_malloc_ewram gElementalHeroBlazemanCopySourceId, 2
_kernel_malloc_ewram gElementalHeroBlazemanCopyRow, 1
_kernel_malloc_ewram gElementalHeroBlazemanCopyCol, 1
@ TRUE when Core was destroyed from field and revive may trigger.
_kernel_malloc_ewram gElementalHeroCoreRevivePending, 1
@ The Supremacy Sun: armed + next-standby-ready flags per fixed duelist.
@ ponytail: pad keeps gTheSupremacySunArmed on an even EWRAM address.
_kernel_malloc_ewram gTheSupremacySunArmed_Align, 1
_kernel_malloc_ewram_array gTheSupremacySunArmed, 2
_kernel_malloc_ewram_array gTheSupremacySunStandbyReady, 2
_kernel_malloc_ewram gTheSupremacySunOwnEffectSummon, 1
@ TRUE while resolving Archlord Kristya's own Special Summon effect.
_kernel_malloc_ewram gArchlordKristyaEffectSummon, 1
@ Elemental HERO Sunrise: once-per-turn flags + post-battle destroy origin (0xFF = none).
_kernel_malloc_ewram gElementalHeroSunriseSearchUsed, 1
_kernel_malloc_ewram gElementalHeroSunriseDestroyUsed, 1
_kernel_malloc_ewram gElementalHeroSunriseDestroyRow, 1
_kernel_malloc_ewram gElementalHeroSunriseDestroyCol, 1
@ Per-board-cell Gemini awakened state for Elemental HERO Neos Alius (4 rows x 5 cols).
_kernel_malloc_ewram_array gNeosAliusAwakenedBoard, 0x14
@ TRUE when Lesser Fiend destroyed an opponent's monster by battle and banish is pending.
_kernel_malloc_ewram gPendingLesserFiendBanishRow, 1
_kernel_malloc_ewram gPendingLesserFiendBanishCol, 1
@ DUEL_PLAYER/DUEL_OPPONENT draw-until-7 pending for Sasuke Samurai #3, else 0xFF.
_kernel_malloc_ewram gPendingSasukeSamurai3DrawDuelist, 1
@ DUEL_PLAYER/DUEL_OPPONENT controller for a pending Needle Burrower battle hit, else 0xFF.
_kernel_malloc_ewram gPendingNeedleBurrowerController, 1
@ Level of the monster Needle Burrower destroyed in battle (damage = level * 500 at resolve).
_kernel_malloc_ewram gPendingNeedleBurrowerLevel, 1
@ TRUE while Yubel evolution special summons bypass the normal SS lock.
_kernel_malloc_ewram gYubelOwnEffectSummon, 1
@ TRUE when Yubel destroys itself during its End Phase tribute check.
_kernel_malloc_ewram gYubelSelfDestructActive, 1
@ TRUE when face-up Yubel left the monster field (not End Phase self-destruct).
_kernel_malloc_ewram gYubelLeftFieldPending, 1
@ TRUE when face-up Terror Incarnate left the monster field.
_kernel_malloc_ewram gYubelTerrorLeftFieldPending, 1
@ Fixed row/col for Ultimate Nightmare post-battle destroy, else YUBEL_PENDING_DESTROY_NONE.
_kernel_malloc_ewram gPendingYubelUltimateDestroyRow, 1
_kernel_malloc_ewram gPendingYubelUltimateDestroyCol, 1
@ Fixed row/col/owner while Yubel End Phase tribute targeting is active.
_kernel_malloc_ewram gYubelTributeOriginRow, 1
_kernel_malloc_ewram gYubelTributeOriginCol, 1
_kernel_malloc_ewram gYubelTributeOwner, 1
@ TRUE after this turn's Yubel/Terror End Phase chain has been started.
_kernel_malloc_ewram gYubelEndPhaseResolvedThisTurn, 1
@ TRUE when base Yubel reflected attack damage; popup_2 runs after battle anim.
_kernel_malloc_ewram gYubelAttackedReflectPending, 1
@ TRUE when Terror Incarnate reflected attack damage; popup_1 runs after battle anim.
_kernel_malloc_ewram gYubelTerrorAttackedReflectPending, 1
@ Fixed monster row for a pending Hyper Hammerhead bounce, else 0xFF.
_kernel_malloc_ewram gPendingHyperHammerheadRow, 1
@ Fixed monster column for a pending Hyper Hammerhead bounce.
_kernel_malloc_ewram gPendingHyperHammerheadCol, 1
@ Fixed monster rows/cols for pending Neo-Spacian Grand Mole dual bounce, else 0xFF.
_kernel_malloc_ewram gPendingNeoSpacianGrandMoleRow0, 1
_kernel_malloc_ewram gPendingNeoSpacianGrandMoleCol0, 1
_kernel_malloc_ewram gPendingNeoSpacianGrandMoleRow1, 1
_kernel_malloc_ewram gPendingNeoSpacianGrandMoleCol1, 1
@ DUEL_PLAYER/DUEL_OPPONENT burn pending for Lightning Warrior, else 0xFF.
_kernel_malloc_ewram gPendingLightningWarriorDuelist, 1
@ ponytail: pad keeps gPendingLightningWarriorBurn on an even EWRAM address.
_kernel_malloc_ewram gPendingLightningWarriorBurn_Align, 1
_kernel_malloc_ewram gPendingLightningWarriorBurn, 2
_kernel_malloc_ewram gPendingLightningWarriorEffectCardId, 2
@ TRUE while Neo-Spacian Glow Moss draw/type branch is pending.
_kernel_malloc_ewram gPendingNeoSpacianGlowMossDraw, 1
@ TRUE while Neo-Spacian Twinkle Moss draw/type branch is pending.
_kernel_malloc_ewram gPendingNeoSpacianTwinkleMossDraw, 1
@ TRUE while Reptilianne Gorgon post-battle ATK zero is pending.
_kernel_malloc_ewram gPendingReptilianneGorgonZeroAtk, 1
@ DUEL_PLAYER/DUEL_OPPONENT discard/mill target for Don Zaloog, else 0xFF.
_kernel_malloc_ewram gPendingDonZaloogTargetDuelist, 1
@ Opponent fixed monster row for pending Red Dragon Archfiend board wipe, else 0xFF.
_kernel_malloc_ewram gPendingRedDragonArchfiendFixedRow, 1
@ Bitmask of fixed monster cols that declared an attack this turn (per fixed row 0..3).
_kernel_malloc_ewram gMonstersDeclaredAttackThisTurn, 4
@ Fear Monger destroyed-by-battle pending (bit0=player, bit1=opponent) until Standby resolve.
_kernel_malloc_ewram gFearMongerBattleDestroyedPending, 1
@ White Stone sent-to-GY this turn (bit0=player, bit1=opponent); aged to prev at turn boundary.
_kernel_malloc_ewram gWhiteStoneSentToGyThisTurn, 1
_kernel_malloc_ewram gWhiteStoneSentToGyPrevTurn, 1
@ Controller/graveyard duelists for pending Reptilianne Scylla revive, else 0xFF.
_kernel_malloc_ewram gPendingReptilianneScyllaController, 1
_kernel_malloc_ewram gPendingReptilianneScyllaGraveyardDuelist, 1
@ Fixed monster row/col for pending D.D. Warrior banish (warrior + battled monster), else 0xFF.
_kernel_malloc_ewram gPendingDDWarriorWarriorRow, 1
_kernel_malloc_ewram gPendingDDWarriorWarriorCol, 1
_kernel_malloc_ewram gPendingDDWarriorOtherRow, 1
_kernel_malloc_ewram gPendingDDWarriorOtherCol, 1
@ Fixed monster row/col for a pending Des Kangaroo attacker destroy, else 0xFF.
_kernel_malloc_ewram gPendingDesKangarooAttackerRow, 1
_kernel_malloc_ewram gPendingDesKangarooAttackerCol, 1
@ Continuous Destruction Punch pending attacker destroy (same shape as Des Kangaroo).
_kernel_malloc_ewram gPendingContinuousDestructionPunchAttackerRow, 1
_kernel_malloc_ewram gPendingContinuousDestructionPunchAttackerCol, 1
@ Amazoness Heirloom pending defender destroy after damage calc.
_kernel_malloc_ewram gPendingAmazonessHeirloomDefenderRow, 1
_kernel_malloc_ewram gPendingAmazonessHeirloomDefenderCol, 1
@ Amazoness Call GY multi-attack (Wildedge-shaped).
_kernel_malloc_ewram gAmazonessCallMultiAttackActive, 1
_kernel_malloc_ewram gAmazonessCallMultiAttackAnchorRow, 1
_kernel_malloc_ewram gAmazonessCallMultiAttackAnchorCol, 1
_kernel_malloc_ewram gAmazonessCallMultiAttackedMask, 1
@ Amazoness Secret Arts GY: Extra Deck Amazoness material once this turn.
_kernel_malloc_ewram gAmazonessSecretArtsExtraMaterial, 1
@ DUEL_PLAYER/DUEL_OPPONENT LP gain pending for Absorbing Kid from the Sky, else 0xFF.
_kernel_malloc_ewram gPendingAbsorbingKidFromTheSkyDuelist, 1
@ Level of the monster Absorbing Kid destroyed in battle (heal = level * 300 at resolve).
_kernel_malloc_ewram gPendingAbsorbingKidFromTheSkyLevel, 1
@ Pending Coffin Seller 300LP hits deferred until battle UI closes.
_kernel_malloc_ewram gPendingCoffinSellerDamageToPlayer, 1
_kernel_malloc_ewram gPendingCoffinSellerDamageToOpponent, 1

@ -- Deferred LP triggers (Dark Room, Fire Princess) -----------------------------

@ Dark Room of Nightmare deferred effect-damage trigger.
_kernel_malloc_ewram gSuppressDarkRoomDamage, 1
_kernel_malloc_ewram gPendingDarkRoomTarget, 1
@ Fire Princess deferred LP-gain burn trigger.
_kernel_malloc_ewram gSuppressFirePrincessDamage, 1
_kernel_malloc_ewram gPendingFirePrincessTarget, 1
@ Fire Princess: skip re-trigger until controller LP rises again (player, opponent).
_kernel_malloc_ewram gFirePrincessLpGainHandled, 1
@ ponytail: pad keeps gLastHandledLpGainLp on an even EWRAM address.
_kernel_malloc_ewram gLastHandledLpGainLp_Align, 1
_kernel_malloc_ewram_array gLastHandledLpGainLp, 2

@ -- Maju Garzett tribute capture ------------------------------------------------

@ Great Maju Garzett tribute capture + per-cell atk/def/active (10 cells, 0x32 total).
_kernel_malloc_ewram_array gGreatMajuGarzettBoardAtk, 0x14
_kernel_malloc_ewram_array gGreatMajuGarzettBoardDef, 0x14
_kernel_malloc_ewram_array gGreatMajuGarzettBoardActive, 0xA
_kernel_malloc_ewram_array gGreatMajuGarzettTributeTotals, 0x4
_kernel_malloc_ewram gGreatMajuGarzettPendingSummon, 1
@ Maju Garzett tribute capture + per-cell atk/active (10 cells, 0x1E total).
_kernel_malloc_ewram_array gMajuGarzettBoardAtk, 0x14
_kernel_malloc_ewram_array gMajuGarzettBoardActive, 0xA
@ ponytail: pad keeps gMajuGarzettTributeAtk on an even EWRAM address.
_kernel_malloc_ewram gMajuGarzettTributeAtk_Align, 1
_kernel_malloc_ewram_array gMajuGarzettTributeAtk, 0x2
_kernel_malloc_ewram gMajuGarzettPendingSummon, 1

@ The Tyrant Neptune tribute capture + per-cell atk/def/active/copy (10 cells).
_kernel_malloc_ewram_array gTheTyrantNeptuneBoardAtk, 0x14
_kernel_malloc_ewram_array gTheTyrantNeptuneBoardDef, 0x14
_kernel_malloc_ewram_array gTheTyrantNeptuneBoardActive, 0xA
_kernel_malloc_ewram_array gTheTyrantNeptuneCopiedCardId, 0x14
_kernel_malloc_ewram_array gTheTyrantNeptuneTributeTotals, 0x4
_kernel_malloc_ewram_array gTheTyrantNeptuneTributeIds, 0x6
_kernel_malloc_ewram gTheTyrantNeptuneTributeCount, 1
_kernel_malloc_ewram gTheTyrantNeptunePendingSummon, 1
@ Keep following Ring-of-Destruction byte + u16 pair halfword-aligned.

@ Chimeratech Overdragon: per-cell material count + attacks used this turn (10 cells each).
_kernel_malloc_ewram_array gChimeratechOverdragonMaterialCount, 0xA
_kernel_malloc_ewram_array gChimeratechOverdragonAttacksUsed, 0xA

@ Evil HERO Dark Gaia: per-cell fusion-material original ATK sum (10 u16 cells).
_kernel_malloc_ewram_array gEvilHeroDarkGaiaFusionAtk, 0x14

@ The Grand Jupiter: absorbed monsters in controller backrow (10 slots: opp 0-4, player 5-9).
_kernel_malloc_ewram_array gGrandJupiterEquipActive, 0xA
_kernel_malloc_ewram_array gGrandJupiterEquipOriginalAtk, 0x14
_kernel_malloc_ewram_array gGrandJupiterEquipJupiterRow, 0xA
_kernel_malloc_ewram_array gGrandJupiterEquipJupiterCol, 0xA

@ Future Fusion: material count for pending summons (fixed backrow: opp 0-4, player 5-9).
@ ponytail: cannot use tempStage — permanent effects zero it before the delayed summon.
_kernel_malloc_ewram_array gFutureFusionMaterialCount, 0xA

@ -- Misc duel UI state ----------------------------------------------------------

@ Debug menu: saved BG0CNT to restore overworld BG0 on exit (no flash storage needed).
_kernel_malloc_ewram gSavedDebugMenuBg0Cnt, 2
@ Card ID whose GY effect is negated by Harpie Lady 2, else CARD_NONE.
_kernel_malloc_ewram gHarpieLady2NegatedCardId, 2
@ Per-column turns remaining for Harpie Lady 3 attack lock (player row, opponent row).
_kernel_malloc_ewram gHarpieLady3RestrictTurns, 0xA
_kernel_malloc_ewram gHarpieLady3LastProcessedTurn, 1
@ PickZone targeting callbacks for Duel_BeginPickZone (4 function pointers = 16 bytes).
_kernel_malloc_ewram gPickZoneState, 0x10
@ ATK snapshot for The Big Saturn graveyard damage when destroyed by opponent effect.
@ ponytail: pad keeps gTheBigSaturnGyDamagePending on an even EWRAM address.
_kernel_malloc_ewram gTheBigSaturnGyDamagePending_Align, 1
_kernel_malloc_ewram gTheBigSaturnGyDamagePending, 2
@ Permanent-effect GY scan row (6 or 7) for pending Big Saturn damage.
_kernel_malloc_ewram gTheBigSaturnGyDamageTurnRow, 1
@ Field destroy (not hand) when pending was armed.
_kernel_malloc_ewram gTheBigSaturnGyDamageFromField, 1
@ Pending field wipe when The Wicked Eraser is sent to the Graveyard from the field.
_kernel_malloc_ewram gTheWickedEraserFieldWipePending, 1
@ Permanent-effect GY scan row (6 or 7) for pending Eraser field wipe.
_kernel_malloc_ewram gTheWickedEraserFieldWipeTurnRow, 1
@ Field destroy (not hand) when pending was armed.
_kernel_malloc_ewram gTheWickedEraserFieldWipeFromField, 1

_kernel_malloc_ewram gTheWickedAvatarLockFixedDuelist, 1
_kernel_malloc_ewram gTheWickedAvatarLockTurnsRemaining, 1

@ -- Ameba control-switch burn (deferred until field gfx refresh) ----------------

@ Number of queued Ameba control-switch triggers (0..2).
_kernel_malloc_ewram gAmebaPendingCount, 1
@ DUEL_PLAYER/DUEL_OPPONENT damage target for each queued trigger.
_kernel_malloc_ewram gAmebaPendingDamageTarget0, 1
_kernel_malloc_ewram gAmebaPendingDamageTarget1, 1
@ Re-entry guard for flush during UpdateDuelGfxExceptField.
_kernel_malloc_ewram gAmebaFlushing, 1
@ AI sim snapshots (see ai_simulation_hooks.c).
_kernel_malloc_ewram gAiSimSavedAmebaPendingCount, 1
_kernel_malloc_ewram gAiSimSavedAmebaPendingDamageTarget0, 1
_kernel_malloc_ewram gAiSimSavedAmebaPendingDamageTarget1, 1
_kernel_malloc_ewram gAiSimSavedTheWickedAvatarLockFixedDuelist, 1
_kernel_malloc_ewram gAiSimSavedTheWickedAvatarLockTurnsRemaining, 1

@ -- Summon animation save buffers (~0x4403 bytes total) -------------------
@ gSummonAnimSavedPalette: full 512-entry palette (BG+OBJ) = 0x400 bytes.
@ Darkened during the fade and restored after.
_kernel_malloc_ewram_array gSummonAnimSavedPalette, 0x400
@ Saved REG_DISPCNT value to restore after animation.
_kernel_malloc_ewram gSummonAnimSavedDispCnt, 2
@ Saved cbb5 (hand-card / popup tile region, 0x4000 bytes). The effect
@ overwrites the mirror with popup tiles; restoring it brings hand cards
@ back instantly without waiting for the duel to reload.
_kernel_malloc_ewram_array gSummonAnimSavedCbb5, 0x4000

@ Pending graphic ID passed from phase 1 (TryPlaySummonAnimation) to
@ phase 2 (FinishSummonAnimation). Remains valid only until Finish is called.
_kernel_malloc_ewram gSummonAnimPendingGraphicId, 1

@ -- Card detail navigation context ------------------------------------------
@ Set when ShowCardDetailView is entered from deck or trunk; enables
@ DPAD left/right to switch between cards.
_kernel_malloc_ewram gCardDetailNavActive, 1
_kernel_malloc_ewram gCardDetailNavIndex, 1

@ Scratch for narrow/small description reflow (RecoverProse / NarrowFontWrapProse).
@ 0x400 holds full TCG text (~700 chars) plus reflow newlines across ≤9 pages.
_kernel_malloc_ewram_array gDescProseBuf, 0x400
_kernel_malloc_ewram_array gDescReflowBuf, 0x400

@ Domino casino: overworld win/lose banner (APPEND_DATA is ROM — writes must be EWRAM).
_kernel_malloc_ewram gCasinoOwResult, 12
_kernel_malloc_ewram_array gCasinoOwResultText, 96

@ Buy shop: R toggles pack art vs mini cards (APPEND_DATA is ROM).
_kernel_malloc_ewram gBuyShopPackView, 1
@ Per-pack remaining stock (max 16 packs; see NUM_CARD_PACKS).
_kernel_malloc_ewram_array gBuyShopPackStock, 16

@ Effect data system Phase 3+: event subscribers + generic OPT card ids.
@ Handlers: EFFECT_EVENT_COUNT(16) * EFFECT_EVENT_MAX_SUBSCRIBERS(32) * 4 = 2048
_kernel_malloc_ewram_array gEffectEventHandlers, 0x800
_kernel_malloc_ewram_array gEffectEventHandlerCounts, 16
@ OPT: EFFECT_OPT_MAX_CARDS(48) * u16 = 96
_kernel_malloc_ewram_array gEffectOptUsedIds, 96
_kernel_malloc_ewram gEffectOptUsedCount, 1
@ ON_CARD_ACTIVATE negate latch (1 byte)
_kernel_malloc_ewram gEffectActivationNegated, 1
@ Skeleton ops opt-in player pick ("pick": true; src_custom/effect_system/effect_skeleton_pick.c).
@ Chosen zone pointer, written by the PickZone resolver and read after the input loop (4 bytes).
_kernel_malloc_ewram gEffectSkelPickChosen, 4
@ Candidate zone pointers for the current pick: EFFECT_SKEL_PICK_MAX(20) * 4 = 80 bytes.
_kernel_malloc_ewram_array gEffectSkelPickCandidates, 0x50
@ Number of valid entries in gEffectSkelPickCandidates (1 byte).
_kernel_malloc_ewram gEffectSkelPickCount, 1
@ Set by the PickZone canceller (B button); 1 byte.
_kernel_malloc_ewram gEffectSkelPickCancelled, 1
@ Monster action menu (monster_action_menu_hooks.c): TRUE when the menu's monster was a Set (isDefending && !isFaceUp)
@ before the Attack/Defend preview cleared isDefending. The attack hooks (code_8043EF4_hooks.c) read it for ON_FLIP (1 byte).
_kernel_malloc_ewram gMonsterMenuWasSet, 1
@ Skeleton SK_BIND target bindings: [backrow slot][column], slot 0 = PLAYER_BACKROW, 1 = OPPONENT_BACKROW.
@ Each slot is struct EffectBinding (effect_bind.c): 10 bytes, 2 * MAX_ZONES_IN_ROW(5) = 10 slots = 100 bytes.
_kernel_malloc_ewram_array gEffectBindings, 0x64
@ Set when Duel_EnterPickZoneTargetingFromRow runs; cleared before each PickZone resolver (1 byte).
@ Tells a resolver that re-entered targeting apart from one that only recorded a choice.
_kernel_malloc_ewram gPickZoneReentered, 1
@ Trap window being checked by IsTrapTriggered (TRAP_WINDOW_* in include/effect_trap_window.h); 1 byte, 0 = none.
_kernel_malloc_ewram gTrapWindowKind, 1
@ Skeleton Special Summon marks (effect_special_summon.c): u8[2][MAX_ZONES_IN_ROW], row 0 = player monster row. 1 = the
@ monster in the fixed cell was Special Summoned (filter "special_summoned", Jowgen).
_kernel_malloc_ewram_array gEffectSpecialSummoned, 0xA
@ Per-board-cell marker bits (zone_marks.c, include/zone_marks.h): u32[4][MAX_ZONES_IN_ROW] by fixed row
@ (OPPONENT_BACKROW..PLAYER_BACKROW). One bit per meaning, owners in include/zone_marks.h and documentation/ram-map.md.
_kernel_malloc_ewram_array gZoneMarks, 0x50
@ Column payload beside gZoneMarks (u8[4][MAX_ZONES_IN_ROW]): Ojama King's locked opponent columns (bits 0-4).
_kernel_malloc_ewram_array gZoneMarkCols, 0x14
@ AI simulation copies of gZoneMarks / gZoneMarkCols (saved with gDuel in sub_800EE24, restored in sub_800EE94).
_kernel_malloc_ewram_array gAiSimSavedZoneMarks, 0x50
_kernel_malloc_ewram_array gAiSimSavedZoneMarkCols, 0x14
