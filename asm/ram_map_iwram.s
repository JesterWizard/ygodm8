@ =============================================================================
@ IWRAM free space
@ =============================================================================
@ Range: 0x03001678–0x03007E00 (hot paths, tiny scratch, time-sensitive state)

SET_DATA FreeRamSpaceTop,     0x03001678
SET_DATA FreeRamSpaceBottom,  0x03007E00
SET_DATA UsedFreeRamSpaceTop, FreeRamSpaceBottom

.macro _kernel_malloc name, size
    .set UsedFreeRamSpaceTop, UsedFreeRamSpaceTop - \size
    SET_DATA \name, UsedFreeRamSpaceTop
.endm

@ -- Fixed audio buffers (first bytes of IWRAM free space) ---------------------

@ m4a HQ mixer 16-bit mix buffer (0x580 bytes).
SET_DATA gM4aHqMixBuffer, 0x03001678

@ HQ mixer IWRAM execution buffer (MixerSize bytes, copied from ROM at init).
SET_DATA MixerBuffer, 0x03001BF8

@ -- Card economy & stat scratch -----------------------------------------------

@ Randomized card costs (one u16 per card ID).
_kernel_malloc sRandomizedCardCosts, CARD_COST_TABLE_BYTES

@ ponytail: 1-byte pad where the Copycat reentrancy guard was (removed with the Copycat card). Keeps the IWRAM u16
@ allocations after it 2-byte aligned, so the layout does not move.
_kernel_malloc gComputingCopycatStatsPad, 1
@ Reentrancy guard while Neos Alius patches display name from SetCardInfo.
_kernel_malloc gApplyingNeosAliusCardInfo, 1
@ ponytail: pad so following IWRAM u16 allocations stay 2-byte aligned.
_kernel_malloc gApplyingNeosAliusCardInfoPad, 1

@ -- Extra Normal Summon -------------------------------------------------------

@ Ultimate Offering extra-summon state for the active duelist's turn.
_kernel_malloc gUltimateOfferingExtraSummonPending, 1
_kernel_malloc gUltimateOfferingExtraSummonUsed, 1

@ Executor Makyura: owner may activate eligible traps from hand this turn.
_kernel_malloc gExecutorMakyuraActivePlayer, 1
_kernel_malloc gExecutorMakyuraActiveOpponent, 1
_kernel_malloc gExecutorMakyuraPendingPopup, 1

@ Double Summon extra-summon state for the active duelist's turn.
_kernel_malloc gDoubleSummonExtraSummonPending, 1
_kernel_malloc gDoubleSummonExtraSummonUsed, 1

@ -- Duel HUD & debug menus ----------------------------------------------------

@ Duel board HUD turn/timer value + timed-duel frame accumulator (0..59).
@ ponytail: 2-byte frames keep gDuelBoardTurnCount even-aligned (ARM7 u16).
_kernel_malloc gTimedDuelTimerFrames, 2
_kernel_malloc gDuelBoardTurnCount, 2

@ Debug Match Setter: selected duelist table index + 1, or 0 for none.
_kernel_malloc gDebugMatchSetterSelection, 1

@ Map Teleport viewer: overworld map id when the viewer opened (0xFF = no pending change).
_kernel_malloc gDebugMenuMapViewerInitialLocation, 1

@ Scene viewer: reload overworld and run on-enter script after the menu closes (0xFF = none).
_kernel_malloc gDebugMenuPendingSceneActive, 1
_kernel_malloc gDebugMenuPendingSceneMapId, 1
_kernel_malloc gDebugMenuPendingSceneState, 1
_kernel_malloc gDebugMenuPendingSceneConnection, 1

@ -- Tribute summon & Soul Exchange --------------------------------------------

@ Active while Soul Exchange lets the player tribute opponent monsters this turn.
_kernel_malloc gSoulExchangeActive, 1

@ Active while Cybernetic Fusion Support lets fusion spells use hand/field/GY materials.
@ Also keeps gPendingTributeSummonCardId 2-byte aligned (replaces former pad byte).
_kernel_malloc gCyberneticFusionSupportActive, 1

@ Counts as one paid tribute when an opponent monster was used for Soul Exchange.
_kernel_malloc gSoulExchangeTributeCredit, 1

@ Tribute count paid for the most recent monster Normal Summon placement.
_kernel_malloc gPendingSummonTributeCount, 1

@ Card being tribute summoned while the player is paying tributes.
_kernel_malloc gPendingTributeSummonCardId, 2

@ -- Per-card IWRAM flags --------------------------------------------------------

@ Sasuke Samurai #2: blocks inactive-duelist backrow trap activations until end phase.
_kernel_malloc gSasukeSamurai2InactiveBackrowTrapBlock, 1

@ Tribute-summon marks per fixed monster row (5 cols each; src_custom/tribute_summon_marks.c, PG36: was Blast Held by a Tribute).
_kernel_malloc gTributeSummonedMonsterMaskOpponentRow, 1
_kernel_malloc gTributeSummonedMonsterMaskPlayerRow, 1

@ Vengeful Bog Spirit: same-turn summon marks per fixed monster row (5 cols each).
_kernel_malloc gNoAttackOnSummonTurnMaskOpponentRow, 1
_kernel_malloc gNoAttackOnSummonTurnMaskPlayerRow, 1

@ PG24 (Yata-Garasu, the summoned-or-flipped condition): a monster Summoned face-up or flipped face-up this turn, per fixed
@ monster row (5 cols). Cleared after the turn boundary's End Phase events (EffectEvent_OnTurnBoundary).
_kernel_malloc gSummonedOrFlippedMaskOpponentRow, 1
_kernel_malloc gSummonedOrFlippedMaskPlayerRow, 1

@ Extra tribute credit from Double Coston's dark-only bonus (not generic).
_kernel_malloc gDoubleCostonDarkBonusPaid, 1

@ Slifer summon penalty waiting for summon placement to finish.
_kernel_malloc gSliferPendingPenaltyActive, 1
_kernel_malloc gSliferPendingPenaltyBoardRow, 1
_kernel_malloc gSliferPendingPenaltyCol, 1

@ Swords of Revealing Light: skip end-of-turn decrement on the activating turn.
_kernel_malloc gSorlSkipDecrementAfterActivation, 1
@ ponytail: keep downstream u16 symbols 2-byte aligned after the extra byte above.
_kernel_malloc gSorlSkipDecrementAfterActivationPad, 1

@ -- Shop, event CG, field restrictions ----------------------------------------

@ Duel win shop drop popup: count plus up to three (cardId, qty) pairs.
_kernel_malloc gDuelShopDropRecord, 0x10

@ Event CG session state (overworld dialogue cutscene graphics).
_kernel_malloc gCgSessionOpen, 1
_kernel_malloc gCgActive, 1
_kernel_malloc gCgFadeSpeed, 1
_kernel_malloc gCgId, 1
@ ponytail: pad so gCgSavedDispcnt lands on an even IWRAM address.
_kernel_malloc gCgSavedDispcntPad, 1
_kernel_malloc gCgSavedDispcnt, 2

@ Active attack-blocking field effects (SORL, Gravity Bind, Level Limit Area B).
_kernel_malloc gDuelAttackRestrictionsActive, 1

@ ponytail: pad so gWallOfRevealingLightAttackThreshold lands on an even IWRAM address.
_kernel_malloc gWallOfRevealingLightAttackThresholdPad, 1
_kernel_malloc gWallOfRevealingLightAttackThreshold, 2

@ World Suppression: field spell effects negated until end of turn.
_kernel_malloc gWorldSuppressionNegatesFieldSpells, 1

@ ponytail: 1-byte pad left where the Hamon battle-burn state (5 bytes) was, so the
@ allocations below keep their alignment (a net shift of 4 bytes).
_kernel_malloc gIwramFreedHamonPad, 1

@ Raviel, Lord of Phantasms: token-summon pending state
_kernel_malloc gRavielTokenSummonDuelist, 1
_kernel_malloc gRavielPendingTokenCount, 1

@ -- Custom map state (overworld map backgrounds) --------------------------------
@ Written by map_transition_hooks.c, read by overworld_hooks.c.
_kernel_malloc gCustomMapOverridePad, 2
_kernel_malloc gCustomMapActive, 4
_kernel_malloc gCustomMapOverridePending, 4
_kernel_malloc gCustomMapOverrideId, 2

@ -- Once per turn outline ----------------------------------------------------

@ Frame counter for the pulsing card outline (u16 keeps later allocations aligned).
_kernel_malloc gOncePerTurnRingFrame, 2
