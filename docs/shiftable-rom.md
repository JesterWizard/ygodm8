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
relocated=37394  relocated-mirror=1  fixed-symbol=1372  fixed-other=3382  other=0
reviewed-fixed-symbol=157  reviewed-fixed-other=25845
```

(Counts after the runtime-driven fixes below. `fixed-symbol` rose because the
interior labels created for those fixes are now symbols; their unconverted
pointer candidates are in the unreviewed count.)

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

Result: PASSES for 900 frames. Every frame matches retail on video and IWRAM
hashes (`boot_shifted.py --frames 900`). Before the last fixes the first
difference was at frame 636 (originally frame 5).

Final fixes for the frame 636 difference (`make compare` green):
- `gTitlePalette` and the three title tile pointers after it at 0x08E0CDA0..
  0x08E0CDAC (sources 0x080DA878, 0x080DAA78, 0x080DB3D8, 0x080DD3D8) are
  ROM-relative references. The palette buffer at EWRAM 0x02000000 was filled
  from these CpuSet sources, so the wrong pointers gave the wrong colours.

Shift check after these fixes: relocated=41983, fixed-symbol=1330,
fixed-other=1430, other=5, relocated-mirror=1. The 5 `other` words are the
three unaligned track-stream pointers (0x08D28821, 0x08D2882B, 0x08D28835).
The word-level classifier splits them and cannot see them as pointers. The
byte-level result is correct (the runtime check passes), so the classifier
needs an unaligned-pointer rule; `other` is not a real shift error.

Progress since the first write-up (all `make compare` green, pushed to
claude/project-thread-cavgbm):
- Record-shaped wave/keysplit pointers (record types 0x00-0x0F and the 0x40
  keysplit flag, 1,700 fields) and three unaligned track-stream addresses at
  0x08D28821/0x08D2882B/0x08D28835 are ROM-relative references. The first
  control-flow split moved from frame ~718 to frame ~1393 (lockstep).
- The first visible difference is still frame 636. The earliest memory split is
  the palette source buffer at EWRAM 0x02000000, written differently at frame
  634 (retail 0x000038C0, shifted 0xFFFFFFFF). IWRAM DMA source pointers
  (0x03007EE8/0x03007EEC) are correctly relocated, so the bad data is in a ROM
  read or a DMA source, not in those pointers. The writer is not yet identified.
  Next: trace the DMA/BIOS copy into 0x02000000 during frames 633-634.

Method (lockstep): run retail and shifted cores one instruction at a time with
the same key schedule, compare canonical PCs, and on the first split print the
registers. The unrelocated value is then traced to the data word that holds it.

Pointers the runtime test found and fixed (each byte-identical, `make compare`
green after each step):
- `MPlayOpen` wrote the MPlayMain Thumb address as a literal integer. MPlayMain
  is now a symbol in `asm/code_80584B4.s`.
- Two words of the SoundMainRAM blob are Thumb code, not pointers (0x08C91976
  and 0x0849C601 at blob offsets 0x64 and 0x6C). They are back to retail bytes.
  The harness hashes IWRAM 0x03000064 raw (`IWRAM_RAW`, set by boot_shifted.py).
- `gTitleSpriteTiles`, the title sprite group table (6 struct pointers, 6
  sub-sprite pointers), the song table (`gSongInfoTable`, 2274 pointers), and
  the pointer table at 0x08D2915C (41 pointers) are now references.

Why the value-based review is not a gate: `reviewed_residue.txt` lists 25,845
fixed-other words as data, judged by value. Many of them are real pointers.
About 5,900 of them sit in the song table, and the runtime test reads them. The
static check passing does not show the shifted build is correct.

Converting every candidate (the `fixed-symbol` set, 1,240 fields) moved the
first difference earlier, to frame 629, so that set is not all pointers. A
clustered bulk conversion (9,215 fields) broke byte identity through label
placement, and was reverted. Converting the unreviewed identical runs (3,706
fields, ROM-relative, no labels) also moved the first difference to frame 629.
Neither bulk set is safe to take whole; they need per-table typing.

Blind spots to close before a PASS:
- The reviewed "data" list (`reviewed_residue.txt`) accepted real pointers. It
  is not a gate; the runtime check is. Do not regenerate it to make the static
  check pass.
- `shift_check` ignores retail words in the 0x09 window except mirror
  relocations. 90 retail words in 0x09 match a symbol through the mirror; most
  look like coincidences, but none has been checked.
- The runtime check covers only the title screen (900 frames, Start/A
  presses). Pointers on other screens are untested.
- The 3,382 unreviewed fixed-other words and 1,372 fixed-symbol words are not
  classified. Pointer-typed tables (song data, title groups) need owner types.
- Two SoundMainRAM code words (0x080589FC, 0x08058A04) match symbols by
  coincidence and are code, not data; they are not yet in the reviewed list.

## Status after the screen tests

Random button schedules now drive the shifted build through menus, the naming
screen, the cutscenes and the sound data. Each run is compared frame by frame
with retail on video and IWRAM hashes.

- Title-screen run (`boot_shifted.py --frames 900`): every frame matches.
- Eight 3,000-frame and 24 10,000-frame seeded runs: every frame matches.
- Fixes in this pass (all `make compare` green): the naming-screen mode-icon
  tables, the track-stream pointers after 0xB2/0xB3 (5,885 unaligned words),
  the sprite-record pointers at 0x08AAE07C/0x08AAE08C, and the cutscene OAM
  source table at 0x08A52500-0x08A52600.

Static counts after these fixes: relocated=43523, fixed-symbol=1330,
fixed-other=1430, other=5893, relocated-mirror=1. The `other` count is the
unaligned track pointers: the word classifier splits them. They are correctly
relocated, because the runtime checks pass.

Not covered yet: screens and inputs beyond these random schedules, the 0x09
window words, and the rest of the unclassified fixed-other words.

## Status after the in-game route test

A 60,000-frame route (`/tmp/play/s_rand.txt`, seeded directional, A and B
presses from the title through the plaza) was run retail against shifted,
splitting video and IWRAM per frame.

- Fixed in this pass (`make compare` green): the 0x09000000 mirror literals in
  ten data words (c5176455); the world-map cursor frames 0043-0055 and location
  frames 0056-0068, 130 raw sprite pointers in incbin blocks (decd414b). After
  these, the world map, a shop-style interior, the Trunk and NPC dialogue match
  in video.
- IWRAM hashes differ only where ROM pointers are shifted (0x08xxxxxx vs
  0x088xxxxx); each differing word maps to the same ROM offset. The canonical
  check finds no other IWRAM difference.
- Resolved later (see the update below): the sound envelope divergence and the
  duel effect difference.
- The 0x03007F88 word is written by the stack sort in SortOverworldObjectsByY,
  with the same raw value in both builds; the earlier flag was a checker error.

Shifted for full decomp is not yet proven. The duel, card shop and full
world-map route need a clean run once the sound driver's envelope state
matches.

## Update: sound, mini-icon, slash and template fixes

Fixes after the route test above, all with `make compare` green:

- Sound driver: `asm/code_80584B4.s:138` holds a code word (`muls r0,r5` /
  `lsrs r5,r0,#4`), not a pointer. A `ROM_MIRROR_BASE` macro turned it into a
  pointer in the shifted build, so the second instruction became `lsrs r5,r0,#2`
  and the envelope state diverged. The word is kept raw (7aa5311b).
- Mini-icon attribute tiles: all 12 `gMiniIconAttributeTiles` pointers are now
  ROM-relative (bcb8e391, data5.s).
- Direct monster slash: the slash table pointers and the data block at
  0xE00614 are ROM-relative (899fab73).
- OAM template pointers: the `oam` pointer at +4 of each template struct
  (0x080B0D88..0x080B0E38) is ROM-relative (170dbbe7). The pointer at 0x080B0E18
  straddles `gDataPtr_080B0E1A`; that label is defined as `. - 2` so the word can
  be emitted whole.

Lesson: convert only 4-byte-aligned words. Three unaligned "pointers" in
data3.s (0x080B0E16, 0x080B0E26, 0x080B0E36) were bytes inside an aligned
pointer word, so converting them corrupted the OAM template pointer in the
shifted build. Those were reverted.

Route results (retail against shifted, 60,000 frames, video frames differing):

- seed 7 (`s_rand.txt`): 0
- seed 11 (`s_rand11.txt`): 0
- seed 21 (`s_rand21.txt`): 0
  (seeds 7, 11 and 21 ran before the last template pointer fix and were not rerun)
- seed 22 (`s_rand22.txt`): 0, after the template fix

The IWRAM hash count is not a valid check here: the raw 0x09054368 code word
differs from the shifted build's byte pattern, so every frame reports a
difference. Use the canonical IWRAM check for that.

Not yet covered: a card shop run. Random routes never write the shop state
(`gShopSelectedCard`, 0x02021AF0, and `sCardShop`, 0x02022450), so none of the
four routes entered CardShopBuyMain (0x0802BF70) or CardShopSellMain (0x0802C5B4).
The shop opens from a script special (command 17 buy, 18 sell), so a route
has to reach its NPC first. Until a shop run matches, full-decomp is not
proven fully shiftable.

## Update: data can change size

Moving the whole image was not enough: padding in front of the data broke the
title screen, because words written as `ROM_BASE+offset` follow the origin and
not their target. Now (all `make compare` green):

- `ROM_BASE+offset` words are symbol references (`symbolize_rom_base.py`).
- Words in samples, tile data, palettes and level tables that had been
  labelled as pointers are plain numbers again, and raw pointer tables are
  references. `pointer_audit.py` checks the sound data from its structures.
- `gDisplacementX`/`Y` hold all nine directions; their tails were separate
  objects.
- Seven numeric addresses in `trade_menu.c` and `duel_main.c` cannot be
  written as symbols in C without losing the match, so
  `symbolize_literals.py` rewrites them in the compiled assembly.

Functions and data may now change size in a plain `make`; the ROM grows past
16 MiB when they do.

`tools/decomp/shiftable/gap_test.py` is the check: it pads every data block and
compares the result with the normal build, frame by frame, under random input.
It does not reach duels, the card shop, trade or link play. Pointers outside
the sound data are not proven structurally, so a missed one on an untested
screen would show as wrong graphics or text after a size change.

The mods build uses the same sources; see [mods.md](mods.md).
