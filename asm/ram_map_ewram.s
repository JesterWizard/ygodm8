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
@ Vanilla-only branch: custom allocations were stripped with src_custom/.
@ Add new decomp-discovered globals here (see docs/ram-map.md).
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

@ mods build only (include/card_anim.h); the retail ROM never touches it
_kernel_malloc_ewram gCardAnimSpeed, 4
@ mods build only (include/duel_mods.h)
_kernel_malloc_ewram gDuelTurnNumber, 4
@ mods build only (include/ui_mods.h)
_kernel_malloc_ewram gCardDetailNav, 4
_kernel_malloc_ewram gShopDrops, 8
_kernel_malloc_ewram gShinyZoneFlags, 16
_kernel_malloc_ewram gShinySparkleTimer, 4
_kernel_malloc_ewram gMillenniumItemsOwned, 8
_kernel_malloc_ewram gNarrowProseBuffer, 0x400
_kernel_malloc_ewram gNarrowWrapBuffer, 0x400
_kernel_malloc_ewram gNarrowPageStarts, 0x24
_kernel_malloc_ewram gShopPackView, 4
_kernel_malloc_ewram gShopPackStock, 0x10
_kernel_malloc_ewram gShopPackSavedCursor, 4
_kernel_malloc_ewram gTitleIdleFrames, 4
_kernel_malloc_ewram gGraveyards, 0xA4
_kernel_malloc_ewram gGraveyardsSaved, 0xA4
_kernel_malloc_ewram gModVoiceSong, 0x40
_kernel_malloc_ewram gModMusicSong, 0x40
_kernel_malloc_ewram gThoughtBubbleShown, 4
_kernel_malloc_ewram gThoughtBubbleFlag, 4
_kernel_malloc_ewram gModDecks, 240
_kernel_malloc_ewram gModActiveDeck, 4
_kernel_malloc_ewram gCasinoScreen, 0xC
_kernel_malloc_ewram gModBgmDucked, 4
_kernel_malloc_ewram gDebugWarp, 4
_kernel_malloc_ewram gListScreen, 0x28
_kernel_malloc_ewram gAiBothSides, 4
_kernel_malloc_ewram gSavedSpot, 0xC
_kernel_malloc_ewram gModSettings, 0x28
_kernel_malloc_ewram gDebugMenu, 0xD0
_kernel_malloc_ewram gRuleset, 4
_kernel_malloc_ewram gRulesetAttacked, 4
_kernel_malloc_ewram gMenuCursor, 4
_kernel_malloc_ewram gMatchSetter, 4
_kernel_malloc_ewram gMatchSetterSlot, 4
_kernel_malloc_ewram gDeckBackup, 0x54
_kernel_malloc_ewram gHandExtraSlots, 0x50
_kernel_malloc_ewram gHandExtraSlotsSaved, 0x50
_kernel_malloc_ewram gPendingCardShopDuel, 4
_kernel_malloc_ewram gTimedDuelsDone, 4
_kernel_malloc_ewram gPuzzleDuel, 0x10
_kernel_malloc_ewram gDebugPanel, 0x5800
