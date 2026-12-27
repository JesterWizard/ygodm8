# Shiftable ROM

Goal: the ROM still works when its origin moves (for example, to make room for
a larger image). The default build links at `ROM_BASE = 0x08000000`.

## How to check

```bash
python3 tools/decomp/shift_check.py            # shift by 0x00800000 (default)
python3 tools/decomp/shift_check.py --shift 0x00400000 --list 20
```

The script builds the ROM at `ROM_BASE = retail + shift`, then compares it
word by word with `baserom.gba`. The shifted image starts at `ROM_BASE`, so
retail offset `o` sits at offset `o` in the shifted image, and an absolute ROM
address `R` should now read `R + shift`. It rebuilds the retail ROM at the end.

Each changed word falls into one class:

| Class | Meaning | Action |
|---|---|---|
| `relocated` | shifted == retail + shift | Correct: the linker moved a pointer. |
| `fixed-symbol` | shifted == retail, and the retail value is a symbol address | A ROM pointer that did not move. Needs a relocation. |
| `fixed-other` | shifted == retail, ROM-range value that is not a symbol address | Usually instruction or data bytes that happen to be in range. Not a bug by itself. |
| `other` | anything else | Bytes changed by the shift. A bug. |

`other` must be 0. `fixed-symbol` must be 0 for a shiftable ROM. The script
exits non-zero while `fixed-symbol` or `other` is non-zero.

Words are attributed to their object through `ygodm8.map`, so data blobs
(`data/*.o`) and code are reported separately.

## Pieces in place

- `ldscript.ld`: the origin is `ROM_BASE`, defaulting to `0x08000000`. There
  are no other absolute ROM placements; the 100 redundant ones were removed.
- `Makefile`: `ROM_BASE ?= 0x08000000`. The link receives
  `--defsym=ROM_BASE=...`, and the image pads to `ROM_BASE + 16 MiB`. Changing
  `ROM_BASE` relinks the ELF (stamp file `build/rom_base.txt`), so a plain
  `make` after a shifted build returns to the retail origin.
- Retail-gap pads are per object (`.align` and `.short` in the Makefile rules
  for the MP2K objects). They depend only on section-relative placement, and
  the shift test reports no `other` change, so they survive a shift.

## Status (shift 0x00800000)

```
relocated=26073  fixed-symbol=380  fixed-other=41697  other=0
```

Progress since the first measurement (relocated 7836, fixed-symbol 2875):

- Typed function-pointer tables (PR #216): 605 entries.
- `gMapData` fields and the `Script` structs they reach (PR #217): 15865 fields.
- `gNullScript` region (this change): the 588-record `Script` array at
  `0x08F04040` (plus 31 records reached from it by flag pointers, validated
  as `Script` records) is 1767 more fields. `gNullScript` itself is a
  `struct Script` object, not a pointer.

- `other = 0`: no byte changes beyond the pointer moves. The linker relocates
  every reference that goes through a symbol.
- `fixed-symbol = 380`:
  - 368 are in data blobs (`data/data4.o` holds 334 of them; not yet decoded).
  - 12 are in code-section objects:
    - `asm/code_80584B4.o` (`0x08059210`): a literal pool hand-encoded as
      `.byte` lines, holding `0x08AEA8D0`. The `.4byte` pool
      conversion does not reach it.
    - `src/duel/duel_main.o` (2): the table reads at `0x080C184B` and
      `0x080C1844`, which stay literal (see below).
    - `src/monster_attack_screen.o` (2): a pointer table inside a C object's
      `.text` section.
    - `src/card_passwords.o` (3) and `src/data/cards_data.o` (4): the cards
      data words holding `0x08000000` may be a sentinel rather than a pointer
      to ROM start. Needs a decision per table.

## What is blocking the rest

1. **Literal ROM addresses that stay literal.** Converting them changes the
   generated code, so byte matching breaks:
   - `src/trade_menu.c`: `LoadTradeReceivedBackgroundTiles`,
     `LoadTradeTrunkColumnHeaderText`, `LoadTradeTrunkSortMenuHeader`
     (5 sites). Each one alone changes a later, unrelated function.
   - `src/duel/duel_main.c`: `WriteLinkDuelMenuOptionSpritesMessageDisplay`
     (2 table reads).
   - `src/code_80584B4.c`: the MP2K hook `0x08058FB5`. It points at a
     hand-encoded asm body whose Thumb address needs the low bit set, and a
     plain symbol gives the even address. Decompiling that function fixes it.
2. **Data-blob pointers.** Most `fixed-symbol` hits in data blobs are isolated
   words, and many are coincidental matches. The run-length test showed about
   3,000 singletons across the ROM, so a symbol-address test alone cannot tell
   pointer tables from chance. Converting a coincidence into a relocation would
   make the shifted build silently wrong, and `make compare` cannot catch that.
   Each table needs its type known, either from its C definition or from
   decomp notes, before its words become `.4byte sym + delta`.
3. **Interior pointers.** A pointer to the middle of a blob (for example
   `gTradeTextTilesJ + 0x190`) is not a symbol address, so it appears as
   `fixed-other`. The check cannot see these yet.

## Verification path

- Default build: `make compare` (must print `ygodm8.gba: OK`).
- Shifted build: `shift_check.py`, with `other = 0` and `fixed-symbol = 0` as
  the target.
- A third path (not yet built): a smoke test in an emulator for the shifted
  image, to catch pointer errors that a byte test cannot see.
