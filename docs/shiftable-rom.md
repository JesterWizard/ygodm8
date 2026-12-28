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
relocated=35017  fixed-symbol=207  fixed-other=32926  other=0
```

`other = 0` holds, and `make compare` is byte-identical. The counts moved
from `relocated=7836  fixed-symbol=2875  fixed-other=57439` at the first
measurement.

Converted so far (each is a `.4byte` reference, so the linker moves it):

- Typed function-pointer tables: 605 entries (PR #216).
- `gMapData` and the `MapData`/`Script` structs it reaches: 15865 fields
  (PR #217).
- The 588-record `Script` array at `0x08F04040` plus 31 records reached from
  it: 1767 fields (PR #218).
- Deck records (`gDataBlock_0143`, 164 records of 44 bytes, four pointers
  each): 656 fields.
- Pointer tables whose runs are at least 16 words long and whose owners are
  declared as pointer arrays in C (card text and graphics tables, duelist
  table, sprite animation table, map tilesets, and similar): about 8200
  fields. Targets inside `.4byte` regions get labels too.
- The MP2K command tables `gRomPtr_57` (36) and `gXcmdTable` (12). Two asm
  labels became `.global` (`ply_fine`, `ply_goto`), and one interior asm
  address got a label (`_08058D3C`). No bytes changed.

Residue (what the check still reports):

- `fixed-symbol = 207`. 201 are single words whose value equals a symbol by
  coincidence, such as `0x08040404` = `DecrementTempStage` in a graphics blob.
  They stay as data. The rest are two-word pairs:
  - `gNullScript` flags in two `Script` records (`0x08E7E020`, `0x08EFB48C`)
    that no walk reaches. A `Script` pointer table in the 588-record array
    refers to them.
  - `gDataPtr_08070806` and `gDataPtr_08EE3CA4`/`08F0404C` pairs in data.
  - `asm/code_80584B4.s` `0x08059210`: a hand-encoded `.byte` literal pool
    holding `0x08AEA8D0`.
- `fixed-other = 32926`:
  - 29057 isolated words. Many fall in graphics, palette and music blobs,
    where the high halfword of `u16` data often reads as `0x08xx`. They
    look like coincidences, but this is not proven, and the check cannot
    prove it either.
  - 1143 runs of two or three words, and 182 runs of four to fifteen words.
    These need owner types before any conversion.
  - 4 runs of sixteen or more words. The largest is the `__clz_tab` byte
    table (`0x08080808`), which is not a pointer table.
  - 8200 targets are not inside an incbin piece. Some are code, which needs
    `.global` symbols in the asm; the rest are inside `.4byte` regions, which
    the converter labels only when the target starts an item it can anchor.
  - Sentinel words equal to `0x08000000` (ROM header address) are now
    excluded from symbol matching; they stay as data.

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

## Status after the task 2-7 pass

Static (`shift_check.py` at 0x00800000):

```
relocated=35067  relocated-mirror=1  fixed-symbol=4  fixed-other=3869  other=0
reviewed-fixed-symbol=157  reviewed-fixed-other=29053
```

`fixed-symbol=4` are code literals that must stay literal until the C is
changed (gTargetedSlashState x2, gLinkDuelSpriteGroupIndices,
gLinkDuelItemIndexTable). `fixed-other=3869` are words in runs of two or more
fixed-other words; they need owner types (task 6b). The 29053 isolated words
and 157 symbol coincidences are reviewed as data by value
(`reviewed_residue.txt`, task 6a).

The check exits 1 until those are resolved. Reviewed words are listed in
`tools/decomp/shiftable/reviewed_residue.txt`, which the check reads.

Converted in this pass (all byte-identical, `make` restores the retail sha1):
the two unwalked Script records, the MP2K literal pool at 0x08059210, 38
pointer words in record tables, the RAM-resident helper literal pool, and the
SoundMainRAM blob (three literal pointers, one of them a 0x09 mirror pointer
now written as `ROM_MIRROR_BASE+0x54368`).

## Runtime check (task 7)

- `make shifted-rom` builds `shiftable-work/ygodm8_shifted.gba`: a 32 MiB
  cartridge image. The shifted image is at file offset 0x800000, and the
  header at 0 has its entry branch changed to the shifted crt0. There is no
  code stub; a stub adds cycles, which changes VCOUNT-timed loops.
- `tools/decomp/shiftable/mgba_frames.c` uses the libmgba C API (libmgba-dev).
  The Python `mgba` bindings are not available here (no PyPI package, and the
  apt package has only the C library).
- `tools/decomp/shiftable/boot_shifted.py` runs retail and the shifted image
  through the same input for 900 frames and compares video and IWRAM hashes.

Result: FAILS. The shifted image boots and runs init. Video matches retail for
frames 0-9, then the screen stays blank, and retail shows the title by frame
~150. The first IWRAM difference is frame 5. The shifted run never reaches
`InitializeInterruptHandlers` on the same schedule (retail copies IntrMain to
IWRAM there). Causes not yet found.

Blind spots to close before a PASS:
- `shift_check` ignores retail words in the 0x09 window except mirror
  relocations. 90 retail words in 0x09 match a symbol through the mirror; most
  look like coincidences, but none has been checked.
- Interior pointers into data blobs that the value test accepted as data. The
  runtime test found three (all in SoundMainRAM); more may exist.
- The 3,869 run words are unclassified.
