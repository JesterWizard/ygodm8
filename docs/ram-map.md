# RAM map (vanilla branch)

Memory layout is defined by `ldscript.ld` (vanilla absolute symbols) plus
`asm/ram_map*.s` (free-space markers for decomp-discovered globals).

| Region | Range | Notes |
|---|---|---|
| EWRAM buffers | 0x02000000–0x0201CB20 | `gPaletteBuffer` (1 KB), `gBgVram`/`gVramBuffer` (96 KB), `gOamBuffer`, `gSharedMem` (~17 KB decompression scratch; also holds the 800×12-byte card-sort work buffer reached via the ROM pointer at 0x08E0CC20) |
| EWRAM globals | 0x0201CB20–0x02025840 | Vanilla `.bss` (`card.o`, `ai.o`, `deck_menu.o` pinned in ldscript) + ldscript absolute symbols (`gDuel` 0x02023EC0, `gOverworld` 0x02024270, `gTrunkMenu`, …). ~62% semantically named; rest are address-named (`gDigitBufferA`…) — known addresses, unknown purpose |
| EWRAM free | 0x02025840–0x02040000 | `FreeEwramSpaceTop` bump pool (no allocations on this branch) |
| IWRAM | 0x03000000–0x03008000 | Vanilla hot code/state (`IntrMain` copy at 0x03000400, linker symbols in ldscript); free pool marker `FreeRamSpaceTop` 0x03001678 |
| Flash/SRAM | 0x0E000000–0x0E008000 | Vanilla save slots: primary 0x0E000040 (0x747 B), backup 0x0E004020 (0x747 B) |

Rules (from the template): fixed addresses belong in `ldscript.ld` (retail
truth) or `asm/ram_map*.s` (new globals) — not as literals in C. ROM data
pointers used by decompiled code should be named symbols in the ldscript.
