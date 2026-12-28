@ =============================================================================
@ IWRAM free space
@ =============================================================================
@ Range: 0x03001678–0x03007E00 (hot paths, tiny scratch, time-sensitive state)

SET_DATA FreeRamSpaceTop,     0x03001678
SET_DATA FreeRamSpaceBottom,  0x03007E00
SET_DATA UsedFreeRamSpaceTop, FreeRamSpaceBottom
@ Vanilla-only branch: custom allocations were stripped with src_custom/.
@ Add new decomp-discovered globals here (see docs/ram-map.md).
.macro _kernel_malloc name, size
    .set UsedFreeRamSpaceTop, UsedFreeRamSpaceTop - \size
    SET_DATA \name, UsedFreeRamSpaceTop
.endm

@ Set across the restart that follows the intro video.
_kernel_malloc gIntroVideoMagic, 4
_kernel_malloc gIntroVideoPlayed, 4
