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

@ -- Cost seed ---------------------------------------------------------------

@ Persistent randomized-cost seed record lives in the save slot buffer.
_kernel_malloc_ewram sStoredCostSeedRecord, 0x8

@ -- Expanded graveyard (two duelists x 40 u16 card IDs = 0xA0 bytes total) ------------
@ See documentation/expanded-graveyard.md

_kernel_malloc_ewram_array gExpandedGraveyard, 0xA0

@ -- Removed from play (two duelists x 40 u16 card IDs = 0xA0 bytes total) -----------
@ See documentation/removed-from-play.md

_kernel_malloc_ewram_array gRemovedFromPlay, 0xA0

@ -- Hand modifiers & board stat overlays --------------------------------------

@ PG33 Cost Down (SK_LEVEL_DELTA_HAND_TURN, effect_hand_level_delta.c): the Level reduction of each fixed duelist's hand for
@ this turn, [0] DUEL_PLAYER, [1] DUEL_OPPONENT; 0 = none. Set when Cost Down resolves, cleared at every turn boundary. AI-backed.
_kernel_malloc_ewram_array gHandLevelDeltaTurn, 2

@ Active Mage Power / United We Stand equip links (5 slots x 16 bytes).
_kernel_malloc_ewram_array gDynamicEquipLinks, 0x50

@ Creature Swap pending target zones during activation.
_kernel_malloc_ewram gCreatureSwapPlayerRow, 1
_kernel_malloc_ewram gCreatureSwapPlayerCol, 1
_kernel_malloc_ewram gCreatureSwapOppRow, 1
_kernel_malloc_ewram gCreatureSwapOppCol, 1

@ Riryoku ATK deltas keyed by gDuel.board cell index (20 cells x 2 bytes).
_kernel_malloc_ewram_array gRiryokuAtkDelta, 0x28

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

@ Trunk era filter (trunk_hooks.c): 0 = all eras, N = only CardEra N-1 is listed (1 byte).
_kernel_malloc_ewram gTrunkEraFilter, 0x1
@ Armed latch for the R-tap that cycles gTrunkEraFilter: set on R press, cleared by D-pad or R release (1 byte).
_kernel_malloc_ewram gTrunkRTapArmed, 0x1
@ Set only while the out-of-duel trunk menu runs (start_menu_hooks.c brackets TrunkMenuMain); gates the era filter and R-tap (1 byte).
_kernel_malloc_ewram gTrunkEraFilterEnabled, 0x1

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
_kernel_malloc_ewram gMechanicsTutorialActiveId, 2
_kernel_malloc_ewram gMechanicsTutorialIntroDone, 1
@ ponytail: pad keeps gMechanicsTutorialPendingCardId on an even EWRAM address.
_kernel_malloc_ewram gMechanicsTutorialPendingCardId_Align, 1
_kernel_malloc_ewram gMechanicsTutorialPendingCardId, 2

@ Status menu: one byte per Millennium Item (nonzero = owned).
_kernel_malloc_ewram_array gMillenniumItemsOwned, 7

@ Duelist Kingdom: active duelist already attacked this turn.
_kernel_malloc_ewram gDebugRulesetTurnAttackUsed, 1

@ The Dark Door: active duelist already attacked this turn while it is on the field.
_kernel_malloc_ewram gOneAttackPerTurnUsed, 1

@ TRUE while AiSimulateAllCandidateActions runs; must be EWRAM (not APPEND_DATA/ROM).
_kernel_malloc_ewram gAiSimInBatch, 1
_kernel_malloc_ewram gAiSimInBatchPad, 1
@ Fast-AI board scan flags for one think (see AiSimBoardCtx in ai_sim_fast.c).
_kernel_malloc_ewram gAiSimBoard, 8

@ AI simulation: saved per-turn attack flags while vanilla AI save/restore runs.
_kernel_malloc_ewram gAiSimSavedDebugRulesetTurnAttackUsed, 1
_kernel_malloc_ewram gAiSimSavedOneAttackPerTurnUsed, 1
_kernel_malloc_ewram gAiSimSavedNoAttackOnSummonTurnMaskOpponentRow, 1
_kernel_malloc_ewram gAiSimSavedNoAttackOnSummonTurnMaskPlayerRow, 1
_kernel_malloc_ewram gAiSimSavedSummonedOrFlippedMaskOpponentRow, 1
_kernel_malloc_ewram gAiSimSavedSummonedOrFlippedMaskPlayerRow, 1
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

@ Generic Draw Phase skips (SK_SKIP_DRAW_PHASE, effect_skip_draw.c). Index 0 = DUEL_PLAYER, 1 = DUEL_OPPONENT: the number
@ of that duelist's next draw phases to skip (0..3).
_kernel_malloc_ewram_array gEffectSkipDrawCount, 2
@ Nonzero while the draw-phase normal draw is running (the Drop Off window, effect_events.c).
_kernel_malloc_ewram gDrawPhaseNormalDrawActive, 1
@ PG28 (Drop Off): the Draw Phase normal draw's hand card, noted by the draw code and read by EffectEvent_EmitDraw. 0xFF = no note.
_kernel_malloc_ewram gEffectDrawNoteFixed, 1
@ PG28: the hand slot of that card (the duelist's hand, ExpandedHand_GetFixed). Transient: no AI-sim backup (no Draw Phase in the AI sim).
_kernel_malloc_ewram gEffectDrawNoteHandSlot, 1
@ INF4: nonzero while the permanent scan that follows a battle runs (EffectEvent_RescanPermanentsAfterBattle, effect_events.c). Transient: no AI-sim backup.
_kernel_malloc_ewram gPermanentScanAfterBattleActive, 1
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
@ Skeleton SK_TAKE_CONTROL until END_OF_TURN (effect_skeleton_control.c): 4 slots. Ids (CARD_NONE = empty), the fixed cell
@ each monster holds (low byte row, high byte column), and the fixed duelist whose side it returns to (u8[4]).
_kernel_malloc_ewram_array gEffectControlReturnIds, 0x8
_kernel_malloc_ewram_array gEffectControlReturnCells, 0x8
_kernel_malloc_ewram_array gEffectControlReturnOwners, 0x4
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
@ TRUE for the next ClearZone that is not a send (a copy to or from a hand slot, or EffectEvent_ClearZoneNoSend): no ON_SENT_TO_GY (effect_events.c).
_kernel_malloc_ewram gSuppressSentToGyEvent, 1
_kernel_malloc_ewram gElementalHeroFlashBattleDestroyPending, 1

@ -- Battle destruction triggers (per-card pending state) ------------------------

@ Bitmask: DUEL_PLAYER/DUEL_OPPONENT had Giant Rat destroyed in battle.
_kernel_malloc_ewram gGiantRatBattleDestroyMask, 1
@ TRUE when the next hand ClearZone is a graveyard send, not summon cleanup.
_kernel_malloc_ewram gAbsoluteZeroHandGyClearPending, 1
@ TRUE while hand ClearZone is summon placement cleanup, not a leave.
_kernel_malloc_ewram gAbsoluteZeroHandSummonCleanupPending, 1
@ TRUE while fusion material payment / result summon runs.
_kernel_malloc_ewram gAbsoluteZeroSuppressLeave, 1
@ Arcana Force VII Heads: controller who steals the destroyed monster, else 0xFF.
_kernel_malloc_ewram gArcanaForceViiChariotPendingController, 1
@ Fixed duelist whose GY holds Chariot's battle-destroyed monster.
_kernel_malloc_ewram gArcanaForceViiChariotPendingGraveyardDuelist, 1
@ Amazoness Spy battle-destroy recycle controller, else 0xFF.
_kernel_malloc_ewram gAmazonessSpyPendingController, 1
@ Amazoness Trainee: defender returned to deck bottom (row/col), else 0xFF row.
_kernel_malloc_ewram gAmazonessTraineePendingDefenderRow, 1
_kernel_malloc_ewram gAmazonessTraineePendingDefenderCol, 1
_kernel_malloc_ewram gAmazonessTraineePendingAttackerRow, 1
_kernel_malloc_ewram gAmazonessTraineePendingAttackerCol, 1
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
@ Per-board-cell Gemini awakened state for Elemental HERO Neos Alius (4 rows x 5 cols).
_kernel_malloc_ewram_array gNeosAliusAwakenedBoard, 0x14
@ TRUE while Yubel evolution special summons bypass the normal SS lock.
_kernel_malloc_ewram gYubelOwnEffectSummon, 1
@ TRUE when Yubel destroys itself during its End Phase tribute check.
_kernel_malloc_ewram gYubelSelfDestructActive, 1
@ TRUE when face-up Yubel left the monster field (not End Phase self-destruct).
_kernel_malloc_ewram gYubelLeftFieldPending, 1
@ Fixed row/col/owner while Yubel End Phase tribute targeting is active.
_kernel_malloc_ewram gYubelTributeOriginRow, 1
_kernel_malloc_ewram gYubelTributeOriginCol, 1
_kernel_malloc_ewram gYubelTributeOwner, 1
@ TRUE after this turn's Yubel/Terror End Phase chain has been started.
_kernel_malloc_ewram gYubelEndPhaseResolvedThisTurn, 1
@ TRUE when base Yubel reflected attack damage; popup_2 runs after battle anim.
_kernel_malloc_ewram gYubelAttackedReflectPending, 1
@ Fixed monster rows/cols for pending Neo-Spacian Grand Mole dual bounce, else 0xFF.
_kernel_malloc_ewram gPendingNeoSpacianGrandMoleRow0, 1
_kernel_malloc_ewram gPendingNeoSpacianGrandMoleCol0, 1
_kernel_malloc_ewram gPendingNeoSpacianGrandMoleRow1, 1
_kernel_malloc_ewram gPendingNeoSpacianGrandMoleCol1, 1
@ TRUE while Neo-Spacian Glow Moss draw/type branch is pending.
_kernel_malloc_ewram gPendingNeoSpacianGlowMossDraw, 1
@ TRUE while Neo-Spacian Twinkle Moss draw/type branch is pending.
_kernel_malloc_ewram gPendingNeoSpacianTwinkleMossDraw, 1
@ TRUE while Reptilianne Gorgon post-battle ATK zero is pending.
_kernel_malloc_ewram gPendingReptilianneGorgonZeroAtk, 1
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
@ Continuous Destruction Punch pending attacker destroy (same shape as Des Kangaroo).
_kernel_malloc_ewram gPendingContinuousDestructionPunchAttackerRow, 1
_kernel_malloc_ewram gPendingContinuousDestructionPunchAttackerCol, 1
@ Amazoness Heirloom pending defender destroy after damage calc.
_kernel_malloc_ewram gPendingAmazonessHeirloomDefenderRow, 1
_kernel_malloc_ewram gPendingAmazonessHeirloomDefenderCol, 1

@ -- LP event latch (effect skeleton) ----------------------------------------------

@ Depth of skeleton LP trigger runs (EffectOp_RunScript: a trigger on ON_LP_GAIN / ON_LP_LOSS holding its steps). The ON_LP_GAIN
@ and ON_EFFECT_DAMAGE guards refuse at depth 2 or more (a two-card cycle stops there).
_kernel_malloc_ewram gLpEventDepth, 1
@ Card whose trigger run is the one at the current depth (saved and restored around each run). The guards refuse when that
@ card is the trigger's own: a card never answers its own LP change.
_kernel_malloc_ewram gLpEventSourceCard, 2

@ -- Draw event latch (effect skeleton) -------------------------------------------

@ Depth of skeleton ON_DRAW trigger runs (EffectOp_RunScript: a trigger on an ON_DRAW event holding its steps). The
@ TRAP_ON_OPP_DRAW / TRAP_ON_MY_DRAW guards refuse at depth 2 or more.
_kernel_malloc_ewram gDrawEventDepth, 1
@ Card whose ON_DRAW trigger run is the one at the current depth (saved and restored around each run). The guards refuse when
@ that card is the trigger's own: a card never answers the draws its own run made.
_kernel_malloc_ewram gDrawEventSourceCard, 2

@ -- Maju Garzett tribute capture ------------------------------------------------

@ Great Maju Garzett tribute capture + per-cell atk/def/active (10 cells, 0x32 total).
_kernel_malloc_ewram_array gGreatMajuGarzettBoardAtk, 0x14
_kernel_malloc_ewram_array gGreatMajuGarzettBoardDef, 0x14
_kernel_malloc_ewram_array gGreatMajuGarzettBoardActive, 0xA
_kernel_malloc_ewram_array gGreatMajuGarzettTributeTotals, 0x4
_kernel_malloc_ewram gGreatMajuGarzettPendingSummon, 1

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
@ PickZone targeting callbacks for Duel_BeginPickZone (4 function pointers = 16 bytes).
_kernel_malloc_ewram gPickZoneState, 0x10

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
@ Handlers: EFFECT_EVENT_COUNT(23) * EFFECT_EVENT_MAX_SUBSCRIBERS(32) * 4 = 2944
_kernel_malloc_ewram_array gEffectEventHandlers, 0xB80
_kernel_malloc_ewram_array gEffectEventHandlerCounts, 23
@ EffectEvent_EnsureInit done flag (1 byte); was APPEND_DATA, which is ROM, so the write was lost.
_kernel_malloc_ewram gEffectEventsInited, 1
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
@ Each slot is struct EffectBinding (effect_bind.c): 16 bytes (u64 rules), 2 * MAX_ZONES_IN_ROW(5) = 10 slots = 160 bytes.
_kernel_malloc_ewram_array gEffectBindings, 0xA0
@ Set when Duel_EnterPickZoneTargetingFromRow runs; cleared before each PickZone resolver (1 byte).
@ Tells a resolver that re-entered targeting apart from one that only recorded a choice.
_kernel_malloc_ewram gPickZoneReentered, 1
@ Trap window being checked by IsTrapTriggered (TRAP_WINDOW_* in include/effect_trap_window.h); 1 byte, 0 = none.
_kernel_malloc_ewram gTrapWindowKind, 1
@ Skeleton Special Summon marks (effect_special_summon.c): u8[2][MAX_ZONES_IN_ROW], row 0 = player monster row. 1 = the
@ monster in the fixed cell was Special Summoned (filter "special_summoned", Jowgen).
_kernel_malloc_ewram_array gEffectSpecialSummoned, 0xA
@ The cause of the ClearZone send in progress (EFFECT_EVENT_SENT_BY_BATTLE 0x10 / _BY_EFFECT 0x20; effect_events.c). Set
@ right before a sender's ClearZone and read and cleared by EffectEvent_EmitSentToGraveyard (1 byte, 0 = no known cause).
_kernel_malloc_ewram gSentToGyPendingCause, 1
@ DT6 (Soul Levy): 1 while the SK_TOKEN batch is summoning its later monsters (effect_skeleton_ops.c SummonTokensFor). Set only
@ around each Duel_SpecialSummonMonsterId call and read by the TRAP_ON_OPP_SUMMON guard (effect_events.c). 1 byte, 0 = none.
_kernel_malloc_ewram gSummonBatchFollower, 1

@ Graveyard viewer (duel_gy_viewer.c): TRUE while the viewer lets A ignite a Graveyard effect (the player's own Graveyard on
@ the player's turn). 1 byte. Was a static APPEND_DATA (ROM-backed, so every write was dropped and A never ignited).
_kernel_malloc_ewram gViewerAllowGyIgnition, 1
@ Graveyard viewer: the fixed duelist (DUEL_PLAYER / DUEL_OPPONENT) whose Graveyard the viewer shows. 1 byte.
_kernel_malloc_ewram gViewerFixedDuelist, 1

@ -- Moved from APPEND_DATA (ROM, writes lost) to EWRAM. Each entry names its owner file. Zero-initialised unless
@ the comment says otherwise. Per-duel entries are reset in InitBoard__Replacement (code_803F02C_hooks.c).
@ AI-sim backed-up entries are listed in the AI backup block below.

@ trap_effects/light_spiral.c: re-entry guard for the Light Spiral mill (1 byte).
_kernel_malloc_ewram gLightSpiralReentry, 1
@ effect_system/effect_attack_target.c (INF20, Lightsworn Barrier): the defending monster of the attack window (card id, fixed row, fixed
@ column; CARD_NONE for a direct attack). Set by the attack paths before IsTrapTriggered. AI backup.
_kernel_malloc_ewram gEffectAttackTargetId, 2
_kernel_malloc_ewram gEffectAttackTargetRow, 1
_kernel_malloc_ewram gEffectAttackTargetCol, 1
@ effect_system/effect_once_per_duel.c (PG31, INF20): once-per-Duel marks, keyed per script entry like the OPT marks. Keys are
@ EffectOptKey values (0x8000 | scriptIndex); the mask holds one bit per fixed duelist (bit 0 player, bit 1 opponent).
@ EFFECT_ONCE_PER_DUEL_MAX(8) entries; reset at duel start. AI backup.
_kernel_malloc_ewram_array gEffectOncePerDuelKeys, 0x10
_kernel_malloc_ewram_array gEffectOncePerDuelMask, 0x8
_kernel_malloc_ewram gEffectOncePerDuelCount, 1
@ trap_effects/tour_of_doom.c: pending NS/Flip block for a fixed duelist, 0xFF = none (1 byte). AI backup.
_kernel_malloc_ewram gTourOfDoomPendingBlockFixed, 1
@ trap_effects/light_of_destruction.c: re-entry guard for the Light of Destruction mill (1 byte).
_kernel_malloc_ewram gLightOfDestructionReentry, 1
@ ai_decision/ai_decision_core.c: TRUE after the player's turn, so the opponent-turn start is noted once. Initialised
@ to TRUE in InitBoard__Replacement (1 byte).
_kernel_malloc_ewram gAiWasPlayerTurn, 1
@ duel_helpers.c: card id and predicate of the hand-select filter (u16 + fn pointer). CARD_NONE is set in InitBoard.
_kernel_malloc_ewram gSelectHandCardId, 2
_kernel_malloc_ewram gSelectHandPred, 4
@ duel_helpers.c: face-up backrow snapshot (FACEUP_BACKROW_CACHE_MAX(8) * 8-byte entries = 0x40), count and depth.
_kernel_malloc_ewram_array gFaceUpBackrowCache, 0x40
_kernel_malloc_ewram gFaceUpBackrowCacheCount, 1
_kernel_malloc_ewram gFaceUpBackrowCacheDepth, 1
@ duel_helpers.c: spell and monster effect resolve depth counters (1 byte each).
_kernel_malloc_ewram gSpellEffectResolveDepth, 1
_kernel_malloc_ewram gMonsterEffectResolveDepth, 1
@ INF23 (Elemental HERO Wildheart): Trap effect resolve depth (duel_helpers.c, 1 byte). Transient like the Spell and monster depths; not backed up.
_kernel_malloc_ewram gTrapEffectResolveDepth, 1
@ DT9 (duel_helpers.c, Duel_PayLpCost / Duel_ChangeLp): LP cost marker depth (1 byte). Set while a card's LP cost is paid (a
@ Spell or monster activation cost, the Skill Drain or Chicken Game payment); read and cleared on entry to Duel_ChangeLp, so a cost
@ is never confused with effect damage. Transient: not backed up.
_kernel_malloc_ewram gLpCostDepth, 1
@ DT9 (revision 1): nonzero while the End Phase group of TryActivatingTurnEffects__Replacement runs (1 byte). Transient: not backed up.
_kernel_malloc_ewram gLpEndPhaseMarker, 1
@ DT9 (revision 1, duel_helpers.c ApplyLpDelta): set while Duel_ChangeLp applies its own change through the vanilla setters, so the vanilla
@ setter gate (code_803F02C_hooks.c) does not gate it twice (1 byte). Transient: not backed up.
_kernel_malloc_ewram gLpApplyingDelta, 1
@ ai_spell_hooks.c: spell effect id of the card the AI is scoring (1 byte, scratch).
_kernel_malloc_ewram gAiScoringSpellEffect, 1
@ battle_effects/gladiator_beast_battled.c: TRUE while the battle phase is active (1 byte). AI backup.
_kernel_malloc_ewram gGladiatorBeastBattlePhaseActive, 1
@ permanent_effects/destiny_hero_drawhand_standby.c: bit 0 = player, bit 1 = opponent pending (1 byte). AI backup.
_kernel_malloc_ewram gDrawhandStandbyPending, 1
@ permanent_effects/jenis_lightsworn_mender.c: per fixed duelist, milled this turn (2 bytes). AI backup.
_kernel_malloc_ewram_array gJenisDeckMilledThisTurn, 2
@ permanent_effects/garoth_lightsworn_warrior.c: re-entry guard for the Garoth mill (1 byte).
_kernel_malloc_ewram gGarothMillReentry, 1
@ permanent_effects/el_shaddoll_winda.c: Special Summon used this turn, bit 0 = active, bit 1 = inactive (1 byte). AI backup.
_kernel_malloc_ewram gWindaSsUsed, 1
@ permanent_effects/harpie_perfumer.c: Oracle GY pending and opt-used bits (1 byte each). AI backup.
_kernel_malloc_ewram gHarpieOracleGyPending, 1
_kernel_malloc_ewram gHarpieOracleGyOptUsed, 1
@ flag_hooks.c: id of the latest SetFlag, 0xFFFF = none (u16). Set to none in InitFlags__Replacement.
_kernel_malloc_ewram gLatestThoughtBubbleEventFlag, 2
@ card_passives/chaos_command_magician.c: origin card id of the blocked monster effect, CARD_NONE = none (u16). AI backup.
_kernel_malloc_ewram gChaosCommandMagicianBlockedOriginMonsterEffectId, 2
@ card_passives/harpie_lady_elegance_lock.c: Wind-only summon lock turn duelist (0xFF = none) and active flag (1 byte each).
@ AI backup.
_kernel_malloc_ewram gWindOnlyLockTurnDuelist, 1
_kernel_malloc_ewram gWindOnlyLockActive, 1
@ casino/casino_common.c: play-field darken latch (UI, 1 byte).
_kernel_malloc_ewram gPlayFieldKeepDark, 1
@ draining_shield_hooks.c: attack resume record, struct DrainingShieldAttackResume (6 bytes). AI backup.
_kernel_malloc_ewram gDrainingShieldAttackResume, 6
@ call_of_the_haunted_hooks.c: attack resume record, struct CallOfTheHauntedAttackResume (6 bytes). AI backup.
_kernel_malloc_ewram gCallOfTheHauntedAttackResume, 6
@ call_of_the_haunted_hooks.c: revived monster column (0xFF = none), toll already paid, AI resimulate attacker row and
@ column (0xFF = none), 1 byte each. AI backup.
_kernel_malloc_ewram gRevivedMonsterTurnCol, 1
_kernel_malloc_ewram gAttackTollAlreadyPaid, 1
_kernel_malloc_ewram gAiResimulateAttackerRow, 1
_kernel_malloc_ewram gAiResimulateAttackerCol, 1
@ custom_decks/custom_decks.c: pending card-shop duel record, struct PendingCardShopDuel (3 bytes, UI / overworld).
_kernel_malloc_ewram gPendingCardShopDuel, 3

@ -- Moved from APPEND_DATA (ROM, writes lost) to EWRAM, batch B: activated effects. Zero-initialised at boot.
@ Per-duel entries are reset in the owning file's *_ResetDuelState, called from InitBoard__Replacement
@ (src_custom/code_803F02C_hooks.c). Entries marked AI backup are listed in the AI backup block below.
@ Non-zero initial values are the 0xFF 'none' sentinels (CARD_NONE is 0); the reset sets them, not the map.

@ arcana_force_xii_the_hangman.c: gHangmanTargetRow (1 byte). AI backup.
_kernel_malloc_ewram gHangmanTargetRow, 1

@ arcana_force_xii_the_hangman.c: gHangmanBurnTarget (1 byte). AI backup.
_kernel_malloc_ewram gHangmanBurnTarget, 1

@ reptilianne_lamia.c: gLamiaHandZone (1 byte). AI backup.
_kernel_malloc_ewram gLamiaHandZone, 1

@ amazoness_scouts.c: gScoutsProtect (1 byte). AI backup.
_kernel_malloc_ewram gScoutsProtect, 1

@ crimson_blader.c: gCrimsonLockFixed (1 byte). AI backup.
_kernel_malloc_ewram gCrimsonLockFixed, 1

@ crimson_blader.c: gCrimsonLockArmed (1 byte). AI backup.
_kernel_malloc_ewram gCrimsonLockArmed, 1

@ weiss_lightsworn_archfiend.c: gWeissMillReentry (1 byte). Re-entry guard, not backed up.
_kernel_malloc_ewram gWeissMillReentry, 1

@ morphtronic_lantron.c: gLantronNoDamageDuelist (1 byte). AI backup.
_kernel_malloc_ewram gLantronNoDamageDuelist, 1

@ destiny_hero_doom_lord_standby.c: gDoomLordReturnCardId (2 bytes). AI backup.
_kernel_malloc_ewram gDoomLordReturnCardId, 2

@ destiny_hero_doom_lord_standby.c: gDoomLordReturnOppFixed (1 byte). AI backup.
_kernel_malloc_ewram gDoomLordReturnOppFixed, 1

@ destiny_hero_doom_lord_standby.c: gDoomLordReturnOwnerFixed (1 byte). AI backup.
_kernel_malloc_ewram gDoomLordReturnOwnerFixed, 1

@ destiny_hero_doom_lord_standby.c: gDoomLordReturnStandbys (1 byte). AI backup.
_kernel_malloc_ewram gDoomLordReturnStandbys, 1

@ destiny_hero_dreamer.c: gDreamerPendingBanish (1 byte). AI backup.
_kernel_malloc_ewram gDreamerPendingBanish, 1

@ destiny_hero_captain_tenacious_standby.c: gCaptainTenaciousBattleDestroyPending (1 byte). AI backup.
_kernel_malloc_ewram gCaptainTenaciousBattleDestroyPending, 1

@ curious_the_lightsworn_dominion.c: gCuriousPendingController (1 byte). AI backup.
_kernel_malloc_ewram gCuriousPendingController, 1

@ helios_duo_megistus.c: gHeliosDuoPending (1 byte). AI backup.
_kernel_malloc_ewram gHeliosDuoPending, 1

@ destiny_hero_decider_hooks.c: gDeciderEpPending (1 byte). AI backup.
_kernel_malloc_ewram gDeciderEpPending, 1

@ destiny_hero_dynatag.c: gDynatagMonRow (1 byte). AI backup.
_kernel_malloc_ewram gDynatagMonRow, 1

@ destiny_hero_dreadnought_servant.c: gDreadnoughtServantSummonerFixed (1 byte). AI backup.
_kernel_malloc_ewram gDreadnoughtServantSummonerFixed, 1

@ destiny_hero_dreadnought_servant.c: gDreadnoughtServantGyIndex (1 byte). AI backup.
_kernel_malloc_ewram gDreadnoughtServantGyIndex, 1


@ brionac_dragon_of_the_ice_barrier.c: gBrionacBounceRemaining (1 byte). AI backup.
_kernel_malloc_ewram gBrionacBounceRemaining, 1

@ arcana_force_xv_the_fiend.c: gArcanaXvMarkOpt (1 byte). AI backup.
_kernel_malloc_ewram gArcanaXvMarkOpt, 1

@ gungnir_dragon_of_the_ice_barrier.c: gGungnirDestroyRemaining (1 byte). AI backup.
_kernel_malloc_ewram gGungnirDestroyRemaining, 1

@ cyber_slash_harpie_lady.c: gCyberSlashPendingController (1 byte). AI backup.
_kernel_malloc_ewram gCyberSlashPendingController, 1

@ cyber_slash_harpie_lady.c: gCyberSlashPendingCardId (2 bytes). AI backup.
_kernel_malloc_ewram gCyberSlashPendingCardId, 2

@ cyber_slash_harpie_lady.c: gCyberSlashPendingFixedRow (1 byte). AI backup.
_kernel_malloc_ewram gCyberSlashPendingFixedRow, 1

@ cyber_slash_harpie_lady.c: gCyberSlashPendingCol (1 byte). AI backup.
_kernel_malloc_ewram gCyberSlashPendingCol, 1

@ armed_dragon_lv7.c: gArmedDragonLv7Pending (1 byte). AI backup.
_kernel_malloc_ewram gArmedDragonLv7Pending, 1

@ harpie_conductor.c: gConductorProtectOptUsed (1 byte). AI backup.
_kernel_malloc_ewram gConductorProtectOptUsed, 1

@ harpie_conductor.c: gConductorProtectBusy (1 byte). Re-entry guard, not backed up.
_kernel_malloc_ewram gConductorProtectBusy, 1
@ -- Batch C: spell_effects APPEND_DATA moved to EWRAM (26 files, 45 variables). Each entry names its owner file.
@ Zero-initialised unless the owner reset (*_ResetDuelState, called from InitBoard__Replacement) says otherwise.
@ Per-duel reset in each owner file. Entries marked AI backup are in the AI-sim block below.
@ spell_effects/ancient_gear_drill.c: sDrillLockActive (1 bytes). AI backup.
_kernel_malloc_ewram gDrillLockActive, 1
@ spell_effects/ancient_gear_drill.c: sDrillLockedCardId (2 bytes). AI backup.
_kernel_malloc_ewram gDrillLockedCardId, 2
@ spell_effects/ancient_gear_drill.c: sDrillLockedFixedRow (1 bytes). AI backup.
_kernel_malloc_ewram gDrillLockedFixedRow, 1
@ spell_effects/ancient_gear_drill.c: sDrillLockedFixedCol (1 bytes). AI backup.
_kernel_malloc_ewram gDrillLockedFixedCol, 1
@ spell_effects/ancient_gear_factory.c: sAncientGearFactoryRevealId (2 bytes). AI backup.
_kernel_malloc_ewram gAncientGearFactoryRevealId, 2
@ spell_effects/aroma_garden.c: sAromaGardenBoostMaskPlayer (1 bytes). AI backup.
_kernel_malloc_ewram gAromaGardenBoostMaskPlayer, 1
@ spell_effects/aroma_garden.c: sAromaGardenBoostMaskOpponent (1 bytes). AI backup.
_kernel_malloc_ewram gAromaGardenBoostMaskOpponent, 1
@ spell_effects/aroma_garden.c: sAromaGardenBoostTurnsLeft (1 bytes). AI backup.
_kernel_malloc_ewram gAromaGardenBoostTurnsLeft, 1
@ spell_effects/aroma_garden.c: sAromaGardenBoostController (1 bytes). AI backup.
_kernel_malloc_ewram gAromaGardenBoostController, 1
@ spell_effects/berserker_soul.c: sBerserkerSoulDirectDamageFlag (1 bytes). AI backup.
_kernel_malloc_ewram gBerserkerSoulDirectDamageFlag, 1
@ spell_effects/celestial_sword_eatos.c: sCelestialSwordLeaveBanishCount (1 bytes). AI backup.
_kernel_malloc_ewram gCelestialSwordLeaveBanishCount, 1
@ spell_effects/celestial_sword_eatos.c: sCelestialSwordLeaveController (1 bytes). AI backup.
_kernel_malloc_ewram gCelestialSwordLeaveController, 1
@ spell_effects/chain_summoning.c: sChainSummoningExtraPending (1 bytes). AI backup.
_kernel_malloc_ewram gChainSummoningExtraPending, 1
@ spell_effects/chicken_game.c: sChickenGameIgnitionNoResponse (1 bytes). AI backup.
_kernel_malloc_ewram gChickenGameIgnitionNoResponse, 1
@ spell_effects/cold_wave.c: sColdWaveLockController (1 bytes). AI backup.
_kernel_malloc_ewram gColdWaveLockController, 1
@ spell_effects/cold_wave.c: sColdWaveLockActive (1 bytes). AI backup.
_kernel_malloc_ewram gColdWaveLockActive, 1
@ spell_effects/colosseum_cage_of_the_gladiator_beasts.c: sColosseumPendingDeckSummonController (1 bytes). AI backup.
_kernel_malloc_ewram gColosseumPendingDeckSummonController, 1
@ spell_effects/contact_gate.c: sContactGateFusionOnlyLock (1 bytes). AI backup.
_kernel_malloc_ewram gContactGateFusionOnlyLock, 1
@ spell_effects/contact_gate.c: sContactGateFusionReturnController (1 bytes). AI backup.
_kernel_malloc_ewram gContactGateFusionReturnController, 1
@ spell_effects/cybernetic_zone.c: sCyberneticZoneCardId (2 bytes). AI backup.
_kernel_malloc_ewram gCyberneticZoneCardId, 2
@ spell_effects/cybernetic_zone.c: sCyberneticZoneFixedDuelist (1 bytes). AI backup.
_kernel_malloc_ewram gCyberneticZoneFixedDuelist, 1
@ spell_effects/cybernetic_zone.c: sCyberneticZonePhase (1 bytes). AI backup.
_kernel_malloc_ewram gCyberneticZonePhase, 1
@ spell_effects/cybernetic_zone.c: sCyberneticZoneBoardCell (2 bytes). AI backup.
_kernel_malloc_ewram gCyberneticZoneBoardCell, 2
@ spell_effects/dark_fusion.c: sDarkFusionProtectedMaskOpponentRow (1 bytes). AI backup.
_kernel_malloc_ewram gDarkFusionProtectedMaskOpponentRow, 1
@ spell_effects/dark_fusion.c: sDarkFusionProtectedMaskPlayerRow (1 bytes). AI backup.
_kernel_malloc_ewram gDarkFusionProtectedMaskPlayerRow, 1
@ spell_effects/dark_magical_circle.c: sDarkMagicalCircleTriggerOwner (1 bytes). AI backup.
_kernel_malloc_ewram gDarkMagicalCircleTriggerOwner, 1
@ spell_effects/dark_magician_circle.c: sDarkMagicianCircleTriggerOwner (1 bytes). AI backup.
_kernel_malloc_ewram gDarkMagicianCircleTriggerOwner, 1
@ spell_effects/different_dimension_capsule.c: sCapsuleBanishedCard (20 bytes). AI backup.
_kernel_malloc_ewram_array gCapsuleBanishedCard, 20
@ spell_effects/en_engage_neo_space.c: sEnEngageNeoSpaceFusionOnlyLock (1 bytes). AI backup.
_kernel_malloc_ewram gEnEngageNeoSpaceFusionOnlyLock, 1
@ spell_effects/en_shuffle.c: sEnShuffleExcludeId (2 bytes). Write-only scratch: set and cleared in the same call, never read. Not backed up.
_kernel_malloc_ewram gEnShuffleExcludeId, 2
@ spell_effects/evil_assault.c: sEvilAssaultExtraDeckHeroOnlyLock (1 bytes). AI backup.
_kernel_malloc_ewram gEvilAssaultExtraDeckHeroOnlyLock, 1
@ spell_effects/evil_assault.c: sEvilAssaultSentToGyThisTurn (1 bytes). AI backup.
_kernel_malloc_ewram gEvilAssaultSentToGyThisTurn, 1
@ spell_effects/evil_assault.c: sEvilAssaultGyUsedThisTurn (1 bytes). AI backup.
_kernel_malloc_ewram gEvilAssaultGyUsedThisTurn, 1
@ spell_effects/flavian_colosseum_of_the_gladiator_beasts.c: sFlavianDeckSummonMask (1 bytes). AI backup.
_kernel_malloc_ewram gFlavianDeckSummonMask, 1
@ spell_effects/flavian_colosseum_of_the_gladiator_beasts.c: sFlavianBattleProtectedZone (4 bytes). AI backup.
_kernel_malloc_ewram gFlavianBattleProtectedZone, 4
@ spell_effects/flavian_colosseum_of_the_gladiator_beasts.c: sFlavianBattleProtectedId (2 bytes). AI backup.
_kernel_malloc_ewram gFlavianBattleProtectedId, 2
@ spell_effects/forbidden_chalice.c: sForbiddenChaliceNegated (20 bytes). AI backup.
_kernel_malloc_ewram_array gForbiddenChaliceNegated, 20
@ spell_effects/forbidden_dress.c: sForbiddenDressProtection (20 bytes). AI backup.
_kernel_malloc_ewram_array gForbiddenDressProtection, 20
@ spell_effects/fusion_deployment.c: sFusionDeploymentFusionOnlyLock (1 bytes). AI backup.
_kernel_malloc_ewram gFusionDeploymentFusionOnlyLock, 1
@ spell_effects/fusion_destiny.c: sFusionDestinyDestroyStamps (20 bytes). AI backup.
_kernel_malloc_ewram_array gFusionDestinyDestroyStamps, 20
@ spell_effects/fusion_destiny.c: sFusionDestinyStampedCardIds (40 bytes). AI backup.
_kernel_malloc_ewram_array gFusionDestinyStampedCardIds, 40
@ spell_effects/fusion_destiny.c: sFusionDestinyDarkHeroSpecialSummonLock (1 bytes). AI backup.
_kernel_malloc_ewram gFusionDestinyDarkHeroSpecialSummonLock, 1
@ spell_effects/future_fusion.c: sSuppressFutureFusionLink (1 bytes). Re-entry guard: set TRUE around Duel_DestroyZone and cleared in the same call. Not backed up.
_kernel_malloc_ewram gSuppressFutureFusionLink, 1
@ spell_effects/gadget_box.c: sGadgetBoxTokenControllers (20 bytes). AI backup.
_kernel_malloc_ewram_array gGadgetBoxTokenControllers, 20

@ -- Moved from APPEND_DATA (ROM, writes lost) to EWRAM, batch D: remaining spell_effects. Every entry is
@ per-duel and reset in InitBoard__Replacement (code_803F02C_hooks.c) through the owning file's *_ResetDuelState.
@ Old initialisers: the 0xFF controller/stamp sentinels are the only non-zero ones; CARD_NONE, NULL and FALSE
@ are zero. morphtronic_converter.c sMorphConverterExcludeId stays in APPEND_DATA (never written).

@ spell_effects/generation_next.c: sGenerationNextLockedCardId (2 bytes). AI backup.
_kernel_malloc_ewram gGenerationNextLockedCardId, 2
@ spell_effects/gravekeepers_inscription.c: sInscriptionMode (1 bytes). AI backup.
_kernel_malloc_ewram gInscriptionMode, 1
@ spell_effects/gravekeepers_inscription.c: sInscriptionTurnsLeft (1 bytes). AI backup.
_kernel_malloc_ewram gInscriptionTurnsLeft, 1
@ spell_effects/harpie_lady_phoenix_formation.c: sPhoenixMaxTargets (1 bytes). AI backup.
_kernel_malloc_ewram gPhoenixMaxTargets, 1
@ spell_effects/harpie_lady_phoenix_formation.c: sPhoenixDestroyed (1 bytes). AI backup.
_kernel_malloc_ewram gPhoenixDestroyed, 1
@ spell_effects/harpie_lady_phoenix_formation.c: sPhoenixHighestAtk (2 bytes). AI backup.
_kernel_malloc_ewram gPhoenixHighestAtk, 2
@ spell_effects/harpie_lady_phoenix_formation.c: sPhoenixPicking (1 bytes). AI backup.
_kernel_malloc_ewram gPhoenixPicking, 1
@ spell_effects/harpies_hunting_ground.c: sHarpiesHuntingGroundSummonController (1 bytes). AI backup.
_kernel_malloc_ewram gHarpiesHuntingGroundSummonController, 1
@ spell_effects/hysteric_sign.c: sHystericSignPendingDuelistMask (1 bytes). AI backup.
_kernel_malloc_ewram gHystericSignPendingDuelistMask, 1
@ spell_effects/infected_mail.c: sInfectedMailDirectAttackTarget (4 bytes). AI backup.
_kernel_malloc_ewram gInfectedMailDirectAttackTarget, 4
@ spell_effects/infected_mail.c: sInfectedMailDirectAttackTargetId (2 bytes). AI backup.
_kernel_malloc_ewram gInfectedMailDirectAttackTargetId, 2
@ spell_effects/instant_contact.c: sInstantContactStampedCardIds[20] (40 bytes). AI backup.
_kernel_malloc_ewram_array gInstantContactStampedCardIds, 40
@ spell_effects/level_tuning.c: sLevelTuningTarget (4 bytes). AI backup.
_kernel_malloc_ewram gLevelTuningTarget, 4
@ spell_effects/level_tuning.c: sLevelTuningTargetId (2 bytes). AI backup.
_kernel_malloc_ewram gLevelTuningTargetId, 2
@ spell_effects/light_barrier.c: sLightBarrierNegated[2] (2 bytes). AI backup.
_kernel_malloc_ewram_array gLightBarrierNegated, 2
@ spell_effects/light_force.c: sLightForceNegated[2] (2 bytes). AI backup.
_kernel_malloc_ewram_array gLightForceNegated, 2
@ spell_effects/light_force.c: sLightForceSpecialSummonLocked[2] (2 bytes). AI backup.
_kernel_malloc_ewram_array gLightForceSpecialSummonLocked, 2
@ spell_effects/molting_escape.c: sMoltingEscapeBoostCells[20] (20 bytes). AI backup.
_kernel_malloc_ewram_array gMoltingEscapeBoostCells, 20
@ spell_effects/nephe_shaddoll_fusion.c: sNepheReqRow (1 bytes). AI backup.
_kernel_malloc_ewram gNepheReqRow, 1
@ spell_effects/nephe_shaddoll_fusion.c: sNepheReqCol (1 bytes). AI backup.
_kernel_malloc_ewram gNepheReqCol, 1
@ spell_effects/nephe_shaddoll_fusion.c: sNepheReqSet (1 bytes). AI backup.
_kernel_malloc_ewram gNepheReqSet, 1
@ spell_effects/neutron_blast.c: sNeutronBlastAttacksUsed (1 bytes). AI backup.
_kernel_malloc_ewram gNeutronBlastAttacksUsed, 1
@ spell_effects/neutron_blast.c: sNeutronBlastBlockOppEffects (1 bytes). AI backup.
_kernel_malloc_ewram gNeutronBlastBlockOppEffects, 1
@ spell_effects/over_destiny.c: sOverDestinyStampRow (1 bytes). AI backup.
_kernel_malloc_ewram gOverDestinyStampRow, 1
@ spell_effects/over_destiny.c: sOverDestinyStampCol (1 bytes). AI backup.
_kernel_malloc_ewram gOverDestinyStampCol, 1
@ spell_effects/over_destiny.c: sOverDestinyStampId (2 bytes). AI backup.
_kernel_malloc_ewram gOverDestinyStampId, 2
@ spell_effects/parallel_world_fusion.c: sParallelWorldFusionSpecialSummonLock (1 bytes). AI backup.
_kernel_malloc_ewram gParallelWorldFusionSpecialSummonLock, 1
@ spell_effects/second_coin_toss.c: sSecondCoinTossUsedPlayer (1 bytes). AI backup.
_kernel_malloc_ewram gSecondCoinTossUsedPlayer, 1
@ spell_effects/second_coin_toss.c: sSecondCoinTossUsedOpponent (1 bytes). AI backup.
_kernel_malloc_ewram gSecondCoinTossUsedOpponent, 1
@ spell_effects/shining_sarcophagus.c: sShiningSarcophagusSearchUsed (1 bytes). AI backup.
_kernel_malloc_ewram gShiningSarcophagusSearchUsed, 1
@ spell_effects/supreme_kings_castle.c: sSupremeKingsCastleBattleUsed (1 bytes). AI backup.
_kernel_malloc_ewram gSupremeKingsCastleBattleUsed, 1
@ spell_effects/the_claw_of_hermos.c: sHermosChosenFusion (2 bytes). AI backup.
_kernel_malloc_ewram gHermosChosenFusion, 2
@ spell_effects/the_claw_of_hermos.c: sHermosRequiredType (1 bytes). AI backup.
_kernel_malloc_ewram gHermosRequiredType, 1
@ spell_effects/the_gaze_of_timaeus.c: sGazeStampRow (1 bytes). AI backup.
_kernel_malloc_ewram gGazeStampRow, 1
@ spell_effects/the_gaze_of_timaeus.c: sGazeStampCol (1 bytes). AI backup.
_kernel_malloc_ewram gGazeStampCol, 1
@ spell_effects/the_gaze_of_timaeus.c: sGazeStampId (2 bytes). AI backup.
_kernel_malloc_ewram gGazeStampId, 2
@ spell_effects/the_gaze_of_timaeus.c: sGazeStampTurnsLeft (1 bytes). AI backup.
_kernel_malloc_ewram gGazeStampTurnsLeft, 1
@ PG29 (Weapon Change, SK_SWAP_ATK_DEF; effect_atk_def_swap.c): gEffectAtkDefSwapUntil[20], per board cell the fixed duelist whose
@ End Phase ends the ATK/DEF swap there (0xFF = not swapped). Replaces the legacy Weapon Change pair (PG29). AI backup.
_kernel_malloc_ewram_array gEffectAtkDefSwapUntil, 20

@ -- Moved from APPEND_DATA (ROM, writes lost) to EWRAM, batch E: Hangman pending reference. gHangmanSelf is per duel
@ (NULL in Hangman_ResetDuelState) and AI-backed. Zero-initialised at boot.

@ arcana_force_xii_the_hangman.c: gHangmanSelf (4 bytes, struct DuelCard *). AI backup.
_kernel_malloc_ewram gHangmanSelf, 4

@ -- Name lock (per turn, src_custom/effect_system/effect_name_lock.c) -----------------------------------------------
@ gNameLockCardId[DUEL_PLAYER / DUEL_OPPONENT]: the card id whose activations and effects the fixed duelist cannot use
@ for the rest of the turn (Sangan, Witch of the Black Forest; SK_SEARCH "lock_name"). CARD_NONE (0) = no lock. Cleared at
@ each turn boundary (NameLock_OnTurnBoundary) and at duel start (NameLock_ResetDuelState). AI-backed (+4 bytes).
_kernel_malloc_ewram_array gNameLockCardId, 4

@ -- Stat deltas (SK_STAT_DELTA, src_custom/effect_system/effect_stat_delta.c) ------------------------------------------
@ SCAN deltas: s16[2][MAX_ZONES_IN_ROW] per fixed monster cell, index 0 = PLAYER_MONSTER_ROW. Rebuilt by every permanent scan;
@ zeroed where the scan clears its tempStages (EffectStatDelta_ResetScan) and when the cell is cleared. AI-backed (+0x28 bytes).
_kernel_malloc_ewram_array gEffectScanAtkDelta, 0x14
_kernel_malloc_ewram_array gEffectScanDefDelta, 0x14
@ LASTING DEF deltas: s16[2][MAX_ZONES_IN_ROW] per fixed monster cell, cleared with the cell (LASTING ATK uses gEffectAtkScaleDelta).
@ AI-backed (+0x14 bytes).
_kernel_malloc_ewram_array gEffectLastingDefDelta, 0x14
@ UNTIL_EOT deltas: s16[2][MAX_ZONES_IN_ROW] per fixed monster cell, index 0 = PLAYER_MONSTER_ROW. SK_STAT_DELTA "UNTIL_EOT",
@ SK_STAT_COPY and the Riryoku halving write them; cleared by EffectStatDelta_ClearEot at the turn boundary
@ (TryActivatingTurnEffects__Replacement), with the cell (EffectStatDelta_OnZoneCleared) and at duel start. AI-backed (+0x28 bytes).
_kernel_malloc_ewram_array gEffectEotAtkDelta, 0x14
_kernel_malloc_ewram_array gEffectEotDefDelta, 0x14
@ UNTIL_OPP_TURN_END deltas (B2, Aromage Bergamot): s16[2][MAX_ZONES_IN_ROW] per fixed monster cell, index 0 = PLAYER_MONSTER_ROW.
@ Written by SK_STAT_DELTA mode UNTIL_OPP_TURN_END (EffectStatDelta_AddOppEnd); cleared by EffectStatDelta_OnEndPhase (the End Phase
@ of the duelist that does not control the cell), with the cell (EffectStatDelta_OnZoneCleared) and at duel start. AI-backed (+0x28 bytes).
_kernel_malloc_ewram_array gEffectOppEndAtkDelta, 0x14
_kernel_malloc_ewram_array gEffectOppEndDefDelta, 0x14

@ -- Tribute summon record (src_custom/summon_tribute.c) ---------------------------------------------------------------
@ The cards paid as tributes for the current Tribute Summon, in payment order (CARD_NONE = unused slot), and the tribute
@ units paid (the same units as GetPendingSummonTributeCount: Kaiser Sea Horse counts 2, Soul Exchange credit 1, an
@ AI Double Coston one-card payment 2). Filled where a tribute is paid, read by EffectCond_SkelSelfSummoned (ON_SUMMON
@ "tributes" / "tributed_filter"). Reset with ResetNumTributes, at the start of an AI or script Tribute Summon, at duel
@ start, and by ClearPendingTributeSummonCardId (after the summon event). AI-backed (+7 bytes).
_kernel_malloc_ewram_array gTributeSummonTributedIds, 6
_kernel_malloc_ewram gTributeSummonTributedCount, 1
@ Skeleton SK_WIN_COUNTDOWN (Final Countdown, effect_countdown.c): 4 slots. Turns still to count (0 = empty; each turn start takes
@ one off, and the other duelist loses when it reaches 0), and the fixed duelist who activated the card. Reset at duel start.
_kernel_malloc_ewram_array gEffectCountdownTurns, 4
_kernel_malloc_ewram_array gEffectCountdownOwners, 4
@ Skeleton SK_END_BATTLE_PHASE (Negate Attack, effect_battle_phase.c): nonzero once the turn duelist's Battle Phase has ended this
@ turn (no more attack declarations by that duelist). Cleared at every turn switch and at duel start.
_kernel_malloc_ewram gEffectBattlePhaseEnded, 1
@ PG21 timed rule locks (effect_timed_locks.c): the global RULE locks that SK_TIMED_LOCK sets (NO_SPELLS / NO_TRAPS, both players)
@ until the turn boundary (Sasuke Samurai #2). Cleared at every turn boundary and at duel start. AI-backed (+0x08 bytes).
_kernel_malloc_ewram gEffectTimedRuleLocks, 8
@ PG30 timed grants (effect_timed_grants.c, SK_TIMED_GRANT / Charm of Shabti): per fixed duelist, the RULE mask and the filter
@ index of the monsters it reaches. Cleared at every turn boundary and at duel start. AI-backed (+0x12 bytes).
_kernel_malloc_ewram gEffectTimedGrantRules, 16
_kernel_malloc_ewram_array gEffectTimedGrantFilter, 4
@ PG32 (Mask of Dispel, effect_mark_target.c): the card each backrow Spell marked, per backrow row (0 opponent, 1 player) and column:
@ the marked cell + 1 (u8, 0 = none; gEffectMarkCell 10 bytes) and the marked card id (u16; gEffectMarkCardId 20 bytes). Cleared at
@ duel start and when the Spell's zone is cleared. AI-backed (+0x1E bytes).
_kernel_malloc_ewram_array gEffectMarkCell, 10
_kernel_malloc_ewram_array gEffectMarkCardId, 20
@ PG32 (Ground Collapse, effect_zone_lock.c): the two monster cells each backrow Spell locks, per backrow row (0 opponent, 1 player),
@ column and slot: ((fixedRow << 4) | col) + 1 (0 = none). Read by Effect_ZoneLocked while the Spell is face-up. Cleared at duel start
@ and when the Spell's zone is cleared. AI-backed (+0x14 bytes).
_kernel_malloc_ewram_array gEffectZoneLockCells, 20
@ PG23 turn-counted monster locks (effect_bind.c, SK_BIND "until": "OPP_NEXT_2_TURNS", Harpie Lady #3): [duelist][column], each
@ struct EffectMonsterLock (12 bytes with agbcc's 4-byte u64 alignment: u16 targetId, u8 turnsLeft, u8 unused, u64 rules).
@ 2 * MAX_ZONES_IN_ROW(5) slots = 120 bytes used; the 0xA0 allocation keeps 40 bytes spare.
@ Cleared at the duel start; a lock ends when its target leaves its cell or its turns run out. AI-backed (+0xA0 bytes).
_kernel_malloc_ewram_array gEffectMonsterLocks, 0xA0
@ effect_system/effect_attack_lock.c: gEffectAttackLock (B1, Ancient Gear Soldier: active, attacker row, attacker column; 4 bytes). AI backup.
_kernel_malloc_ewram_array gEffectAttackLock, 4
@ PG28 (Vampire Baby, effect_battle_phase.c): the monster card a Vampire Baby of each duelist destroyed by battle this turn. Two
@ entries of two bytes (little-endian card id) per fixed duelist: [0..1] DUEL_PLAYER, [2..3] DUEL_OPPONENT; 0 = none. Set by
@ SK_NOTE_BATTLE_KILL, read at the Battle Phase end, cleared at every turn boundary and at duel start. AI-backed (+0x04 bytes).
_kernel_malloc_ewram_array gEffectBattleKillCardIds, 4
@ PG37 (effect_cell_battle_kill.c): u8[2][MAX_ZONES_IN_ROW], row 0 = player monster row. 1 = the monster in that cell destroyed a
@ monster by battle this turn (while self_battle_killed_this_turn: Armed Dragon LV5, Horus LV4). Set by the ON_BATTLE_DESTROYS event,
@ cleared after the turn-standby event (the End Phase rows run first) and at duel start. AI-backed (+0x0A bytes).
_kernel_malloc_ewram_array gEffectCellBattleKill, 0xA
@ PG38 (effect_timed_locks.c): the timed locks of one fixed duelist (SK_TIMED_LOCK "who" SELF, NO_ACTIVATIONS): u64[2]. Cleared
@ at every turn boundary and at duel start, as gEffectTimedRuleLocks. AI-backed (+0x10 bytes).
_kernel_malloc_ewram gEffectTimedSelfLocks, 16
@ PG40 (Magical Scientist, effect_skeleton_delayed.c): u16[2][MAX_ZONES_IN_ROW] card ids (0 = empty), row 0 = player monster row. A
@ monster summoned by SK_SPECIAL_SUMMON return_to_extra_at_end is recorded here: it returns to its owner's Extra Deck at the End
@ Phase, and it cannot attack the opponent directly while recorded. Cleared when the cell is cleared. AI-backed (+0x14 bytes).
_kernel_malloc_ewram_array gEffectEndPhaseReturnIds, 0x14
@ PG42 (Deck Destruction Virus, effect_timed_watch.c): 3 draw watches of struct EffectDrawWatch (6 bytes each: the watched fixed duelist,
@ End Phases still to come, the ATK at or below which a drawn monster goes to the Graveyard, the card that started it). Cleared at
@ duel start. AI-backed (+0x12 bytes).
_kernel_malloc_ewram_array gEffectDrawWatch, 0x12
@ GB1 (effect_cell_gb.c): u8[2][MAX_ZONES_IN_ROW] per fixed monster cell, row 0 = player monster row. 0x01 = the monster was Special Summoned
@ by the effect of a Gladiator Beast (summon_tag GB, the legacy tag-out summons); 0x02 = it attacked or was attacked this turn. The
@ summon mark is set at placement and cleared with the cell; the battled mark is set by the battle damage hook and cleared at the turn
@ boundary, with the cell, and at duel start. Read by while self_summoned_by_gb and self_battled_this_turn. AI-backed (+0x0A bytes).
_kernel_malloc_ewram_array gEffectCellGbMarks, 0xA

@ DT8a (effect_normal_summon.c): gNormalSummonedThisTurn[2] (u8 each, indexed by fixed duelist: 0 = player, 1 = AI). Set when a
@ monster is placed from the hand on the monster row (the Normal Summon event: the player commit and the AI summon copy), cleared at
@ the turn start and at duel start. Read by SK_REQUIRE normal_summoned_this_turn (HAND_IGNITION, Turbo Booster). AI-backed (+0x02 bytes).
_kernel_malloc_ewram_array gNormalSummonedThisTurn, 0x2

@ DT8b (effect_synchro_record.c): gSynchroMaterialRecord[2][5] (struct SynchroMaterialRecord, 12 bytes each: u16 cardIds[5], u8 count,
@ u8 owner; row 0 = player monster row). The materials of the Synchro Monster in each cell, written by SynchroDuel_Execute and read by
@ SK_SPECIAL_SUMMON_MATERIALS "source" SYNCHRO_RECORD (De-Synchro). Cleared with the cell (ClearZone), on a control change and at duel
@ start. AI-backed (+0x78 bytes).
_kernel_malloc_ewram_array gSynchroMaterialRecord, 0x78

@ DT9 (effect_no_effect_damage.c): gNoEffectDamageThisTurn[2] (u8 each, indexed by fixed duelist: 0 = player, 1 = AI). Set by the
@ Kirin IGNITION (SK_NO_EFFECT_DAMAGE_THIS_TURN, Cyber Kirin); while set, Duel_ChangeLp takes an effect damage of that duelist as 0.
@ Costs and battle damage are not effect damage. Cleared at the turn start and at duel start. AI-backed (+0x02 bytes).
_kernel_malloc_ewram_array gNoEffectDamageThisTurn, 0x4
@ DT9 (revision 1): the turn serial of the Kirin resolution (u16[2], 0 = none). A flag counts for the current turn serial, and for the
@ previous one only inside the End Phase group of TryActivatingTurnEffects (gLpEndPhaseMarker). AI-backed (+0x04 bytes).
_kernel_malloc_ewram_array gNoEffectDamageThisTurn, 0x4
@ DT9 (revision 1): gEffectTurnSerial (u16): the number of turn starts so far in this duel (TryActivatingTurnEffects__Replacement adds
@ one; duel start resets it). AI-backed (+0x02 bytes).
_kernel_malloc_ewram_array gEffectTurnSerial, 0x2

@ -- AI simulation effect-table backup (src_custom/ai_sim_effect_backup.c) ----------
@ Saved by sub_800EE24__Replacement and restored by sub_800EE94__Replacement, once per candidate, so a simulated
@ effect run does not change the real duel's effect tables. Layout (byte offsets in this order):
@   gEffectZoneCounters 0xA, gEffectBindings 0xA0, gEffectDelayedDestroyIds 0x14, gEffectSpecialSummoned 0xA,
@   gEffectAtkScaleDelta 0x14, gEffectAtkTrapIds 0x14, gEffectAtkTrapAmounts 0x14, gEffectAtkBattleOnly 0xA,
@   gEffectOptUsedIds 0x60, gEffectOptUsedCount 1, gDynamicEquipLinks 0x50, gRemovedFromPlay 0xA0,
@   then the APPEND_DATA state moved to EWRAM (game state a simulated activation changes; see the entries above):
@   gEffectOncePerDuelKeys 0x10, gEffectOncePerDuelMask 0x8, gEffectOncePerDuelCount 1, gTourOfDoomPendingBlockFixed 1,
@   gGladiatorBeastBattlePhaseActive 1, gDrawhandStandbyPending 1, gJenisDeckMilledThisTurn 2, 
@   gWindaSsUsed 1, gHarpieOracleGyPending 1, gHarpieOracleGyOptUsed 1, gChaosCommandMagicianBlockedOriginMonsterEffectId 2,
@   gWindOnlyLockTurnDuelist 1, gWindOnlyLockActive 1, gDrainingShieldAttackResume 6, gCallOfTheHauntedAttackResume 6,
@   gRevivedMonsterTurnCol 1, gAttackTollAlreadyPaid 1, gAiResimulateAttackerRow 1, gAiResimulateAttackerCol 1,
@   then the batch B state (activated effects, see the block above): gHangmanTargetRow 1, gHangmanBurnTarget 1,
@   gLamiaHandZone 1, gScoutsProtect 1, gCrimsonLockFixed 1, gCrimsonLockArmed 1,
@   gLantronNoDamageDuelist 1, gDoomLordReturnCardId 2, gDoomLordReturnOppFixed 1, gDoomLordReturnOwnerFixed 1,
@   gDoomLordReturnStandbys 1, gDreamerPendingBanish 1, gCaptainTenaciousBattleDestroyPending 1,
@   gCuriousPendingController 1, gHeliosDuoPending 1, gDeciderEpPending 1, gDynatagMonRow 1,
@   gDreadnoughtServantSummonerFixed 1, gDreadnoughtServantGyIndex 1,
@   gBrionacBounceRemaining 1, gArcanaXvMarkOpt 1, gGungnirDestroyRemaining 1,
@   gCyberSlashPendingController 1, gCyberSlashPendingCardId 2, gCyberSlashPendingFixedRow 1, gCyberSlashPendingCol 1,
@   gArmedDragonLv7Pending 1, gConductorProtectOptUsed 1.
@   then batch C state (spell_effects, see the batch C block above): gDrillLockActive 1, gDrillLockedCardId 2, gDrillLockedFixedRow 1, gDrillLockedFixedCol 1, gAncientGearFactoryRevealId 2, gAromaGardenBoostMaskPlayer 1, gAromaGardenBoostMaskOpponent 1, gAromaGardenBoostTurnsLeft 1, gAromaGardenBoostController 1, gBerserkerSoulDirectDamageFlag 1, gCelestialSwordLeaveBanishCount 1, gCelestialSwordLeaveController 1, gChainSummoningExtraPending 1, gChickenGameIgnitionNoResponse 1, gColdWaveLockController 1, gColdWaveLockActive 1, gColosseumPendingDeckSummonController 1, gContactGateFusionOnlyLock 1, gContactGateFusionReturnController 1, gCyberneticZoneCardId 2, gCyberneticZoneFixedDuelist 1, gCyberneticZonePhase 1, gCyberneticZoneBoardCell 2, gDarkFusionProtectedMaskOpponentRow 1, gDarkFusionProtectedMaskPlayerRow 1, gDarkMagicalCircleTriggerOwner 1, gDarkMagicianCircleTriggerOwner 1, gCapsuleBanishedCard 20, gEnEngageNeoSpaceFusionOnlyLock 1, gEvilAssaultExtraDeckHeroOnlyLock 1, gEvilAssaultSentToGyThisTurn 1, gEvilAssaultGyUsedThisTurn 1, gFlavianDeckSummonMask 1, gFlavianBattleProtectedZone 4, gFlavianBattleProtectedId 2, gForbiddenChaliceNegated 20, gForbiddenDressProtection 20, gForbiddenLanceSpellTrapImmunity 20, gFusionDeploymentFusionOnlyLock 1, gFusionDestinyDestroyStamps 20, gFusionDestinyStampedCardIds 40, gFusionDestinyDarkHeroSpecialSummonLock 1, gGadgetBoxTokenControllers 20.
@   then batch D state (remaining spell_effects, see the batch D block above): gGenerationNextLockedCardId 2, gInscriptionMode 1, gInscriptionTurnsLeft 1, gPhoenixMaxTargets 1, gPhoenixDestroyed 1, gPhoenixHighestAtk 2, gPhoenixPicking 1, gHarpiesHuntingGroundSummonController 1, gHystericSignPendingDuelistMask 1, gInfectedMailDirectAttackTarget 4, gInfectedMailDirectAttackTargetId 2, gInstantContactStampedCardIds 40, gLevelTuningTarget 4, gLevelTuningTargetId 2, gLightBarrierNegated 2, gLightForceNegated 2, gLightForceSpecialSummonLocked 2, gMoltingEscapeBoostCells 20, gNepheReqRow 1, gNepheReqCol 1, gNepheReqSet 1, gNeutronBlastAttacksUsed 1, gNeutronBlastBlockOppEffects 1, gOverDestinyStampRow 1, gOverDestinyStampCol 1, gOverDestinyStampId 2, gParallelWorldFusionSpecialSummonLock 1, gSecondCoinTossUsedPlayer 1, gSecondCoinTossUsedOpponent 1, gShiningSarcophagusSearchUsed 1, gSupremeKingsCastleBattleUsed 1, gHermosChosenFusion 2, gHermosRequiredType 1, gGazeStampRow 1, gGazeStampCol 1, gGazeStampId 2, gGazeStampTurnsLeft 1, gVipersStampRow 1, gVipersStampCol 1, gVipersStampId 2, gEffectAtkDefSwapUntil 20 (PG29: the Weapon Change pair was replaced by this array).
@   then batch E state (see the batch E block above): gHangmanSelf 4.
@   then the name lock (see the name lock block above): gNameLockCardId 4.
@   then the stat deltas (see the stat delta block above): gEffectScanAtkDelta 0x14, gEffectScanDefDelta 0x14, gEffectLastingDefDelta 0x14,
@   gEffectEotAtkDelta 0x14, gEffectEotDefDelta 0x14,
@   then the tribute summon record (see its block above): gTributeSummonTributedIds 6, gTributeSummonTributedCount 1,
@   then the PG18 state (see their blocks above): gEffectCountdownTurns 4, gEffectCountdownOwners 4, gEffectBattlePhaseEnded 1,
@   then the PG21 timed rule locks: gEffectTimedRuleLocks 8,
@   then the PG23 monster locks: gEffectMonsterLocks 0xA0,
@   then the PG28 Vampire Baby kills: gEffectBattleKillCardIds 4,
@   then the PG30 timed grants (effect_timed_grants.c): gEffectTimedGrantRules 0x10, gEffectTimedGrantFilter 0x4.
@   then the PG32 marks (effect_mark_target.c): gEffectMarkCell 0xA, gEffectMarkCardId 0x14,
@   then the PG32 zone locks (effect_zone_lock.c): gEffectZoneLockCells 0x14,
@   then the PG33 hand Level reductions (effect_hand_level_delta.c): gHandLevelDeltaTurn 0x2,
@   then the PG37 battle kills this turn (effect_cell_battle_kill.c): gEffectCellBattleKill 0xA,
@   then the PG38 per-duelist timed locks (effect_timed_locks.c): gEffectTimedSelfLocks 0x10,
@   then the PG40 end-phase return records (effect_skeleton_delayed.c): gEffectEndPhaseReturnIds 0x14,
@   then the PG42 draw watches (effect_timed_watch.c): gEffectDrawWatch 0x12,
@   then the GB1 per-cell Gladiator Beast marks (effect_cell_gb.c): gEffectCellGbMarks 0xA,
@   then the B1 attack lock (effect_attack_lock.c): gEffectAttackLock 0x4,
@   then the B2 UNTIL_OPP_TURN_END deltas (effect_stat_delta.c): gEffectOppEndAtkDelta 0x14, gEffectOppEndDefDelta 0x14.
@   then the DT8a Normal Summon record (effect_normal_summon.c): gNormalSummonedThisTurn 0x2,
@   then the DT8b Synchro material record (effect_synchro_record.c): gSynchroMaterialRecord 0x78,
@   then the DT9 Cyber Kirin record (effect_no_effect_damage.c): gNoEffectDamageThisTurn 0x4, then the turn serial gEffectTurnSerial 0x2.
@ Total 0x6C5 = 1733 bytes (DT9 revision 1: gNoEffectDamageThisTurn grows to u16[2] (+2) and gEffectTurnSerial (2 bytes) is added at the end of the list. Before that, 0x6C1 = 1729 bytes (DT9: gNoEffectDamageThisTurn (2 bytes) is added at the end of the list. Before DT9, 0x6BF = 1727 bytes. DT8b: gSynchroMaterialRecord (0x78 bytes) is added at the end of the list. Before DT8b, 0x647 = 1607 bytes (DT8a: gNormalSummonedThisTurn (2 bytes) is added at the end of the list. Before DT8a, 0x645 = 1605 bytes (DT7: gDmPendingCardId (2) and gDmPendingController (1) removed with the Black Magic legacy revive; before DT7 0x648 = 1608 bytes. DT5: gEffectTimedGrantFilter widens to u16[2], +0x2; Filter index u16 for the 256-entry filter table. Before DT5, 0x646 = 1606 bytes (INF20: gEffectAttackTargetId (2 bytes), gEffectAttackTargetRow and gEffectAttackTargetCol (1 byte each), the attack
@ window's defender, are added at the end of the list). Before that, 0x642 = 1602 bytes (INF20: gEffectOncePerDuelUsed (1 byte) is replaced by the keyed table gEffectOncePerDuelKeys (0x10),
@ gEffectOncePerDuelMask (0x8) and gEffectOncePerDuelCount (1): 0x19 bytes, +0x18 over the old byte; gInstantFusionStampedCardIds (0x28 bytes) is removed with the Instant Fusion legacy, -0x28). Before INF20, 0x652 = 1618 bytes (INF3: gVipersStampRow, gVipersStampCol and gVipersStampId (4 bytes) are removed with the Viper's Rebirth legacy). Before INF3, 0x656 = 1622 bytes (B3: gXyzOverlayCount (0x0A bytes) and gXyzOverlayIds (0x64 bytes), the Xyz Material tables SK_DETACH_MATERIAL changes, are added at the end). Before B3, 0x5E8 = 1512 bytes (B2: the two UNTIL_OPP_TURN_END stores (0x28 bytes) are added at the end). Before B2, 0x5C0 = 1472 bytes (B1: gEffectAttackLock (0x4 bytes) is added at the end; gForbiddenLanceSpellTrapImmunity (0x14 bytes) is
@ removed with the Forbidden Lance legacy, which the B1 Forbidden Lance row replaces). Before B1, 0x5D0 = 1488 bytes (GB1: gEffectCellGbMarks (0xA bytes) is added at the end). Before GB1, 0x5C6 = 1478 bytes (PG44: the Pandemonium search level (0x2 bytes) is removed with the Pandemonium legacy; the Field Spell search reads LAST CARD). Before PG44, 0x5C8 = 1480 bytes (PG42: gEffectDrawWatch (0x12 bytes) is added at the end). Before PG42, 0x5B6 = 1462 bytes (PG40: gEffectEndPhaseReturnIds (0x14 bytes) is added at the end). Before PG40, 0x5A2 = 1442 bytes (PG38: gEffectTimedSelfLocks (0x10 bytes) is added at the end). Before PG38, 0x592 = 1426 bytes (PG37: the battle-kill cells (0xA bytes) are added; the Horus LV4 and Armed Dragon LV5 pending bytes (2) are removed). Before PG37, 0x58A = 1418 bytes (PG32: the Coffin Seller leave mask (2 bytes) is removed with its legacy trap; the Mask of Dispel marks (0x1E bytes) and the Ground Collapse locks (0x14 bytes) are added; PG33: the Cost Down reductions (2 bytes) replace the two legacy Cost Down bytes, which were not backed up, and add 2 backed bytes); the module asserts each size against these constants (tests/host).
.set AI_SIM_EFFECT_BACKUP_BYTES, 0x6C5
_kernel_malloc_ewram_array gAiSimEffectBackup, AI_SIM_EFFECT_BACKUP_BYTES

@ -- Debug menu glass panel (src_custom/debug/debug_menu_panel.c) ----------
@ Back buffer canvas (504 panel tiles x 32 bytes), dedup cellmap/representatives,
@ and the panel state struct. Scratch only while the debug menu is open;
@ not backed up and not persistent.
_kernel_malloc_ewram_array gDebugPanelCanvas, 0x3F00
_kernel_malloc_ewram_array gDebugPanelCellmap, 0x1F8
_kernel_malloc_ewram_array gDebugPanelReps, 0x3F0
_kernel_malloc_ewram_array gDebugPanelState, 0x100
