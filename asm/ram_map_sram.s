@ =============================================================================
@ Flash storage (SRAM)
@ =============================================================================
@ Range: 0x0E000000–0x0E008000 (persistent save data; lower 32 KiB only)

SET_DATA FreeFlashSpaceTop,     0x0E000000
SET_DATA FreeFlashSpaceBottom,  0x0E008000
SET_DATA UsedFreeFlashSpaceTop, FreeFlashSpaceBottom

.macro _kernel_malloc_flash_free name, size
    .set UsedFreeFlashSpaceTop, UsedFreeFlashSpaceTop - \size
    SET_DATA \name, UsedFreeFlashSpaceTop
.endm

.macro _kernel_malloc_flash name, size
    SET_ARRAY \name\()FlashPrimary, CustomCardQtyFlashPrimaryCursor, \size
    .set CustomCardQtyFlashPrimaryCursor, CustomCardQtyFlashPrimaryCursor + \size
    SET_ARRAY \name\()FlashBackup, CustomCardQtyFlashBackupCursor, \size
    .set CustomCardQtyFlashBackupCursor, CustomCardQtyFlashBackupCursor + \size
.endm

@ -- Fixed save slots -----------------------------------------------------------

SET_ARRAY gSaveFlashPrimaryBase, 0x0E000000, 0x1

@ Vanilla save slots stored in flash.
SET_ARRAY gSaveSlotPrimary, 0x0E000040, 0x747
SET_ARRAY gSaveSlotBackup,  0x0E004020, 0x747

