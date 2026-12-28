# Shiftable ROM: remaining work

Hand-off for continuing the shiftable-ROM work (step 3). Read
`docs/shiftable-rom.md` first for what the check measures and what is done.

## Progress (after the task 1-7 pass)

- Task 1 (clean re-verify): counts match the table below before the pass.
- Task 2: done. Two Script records converted (commit d5de0cc4).
- Task 3: done. Literal pool 0x08059210 is `.4byte gRomPtr_58`.
- Task 4: partly done. 41 pointer words converted; 0x08070808/0x08070806
  byte envelopes left as data; 4 code literals blocked (need C changes).
- Task 5: no open-ended `.incbin` lines remain. The 12 skipped targets no
  longer reproduce: the screen step returns no fields for the current tree.
- Task 6: option (a) chosen per the user's YES. Isolated words and coincidence
  symbol matches are listed in `reviewed_residue.txt`; `shift_check.py` gates
  on the list. 3,869 words in runs remain unreviewed (need task 6b).
- Task 7: boot image (`make shifted-rom`, no stub), frame-compare harness and
  driver are in. The runtime check FAILS (see docs/shiftable-rom.md).
- Task 8: counts updated in docs/shiftable-rom.md.
- Branch rename and master/mods swap: NOT done. The condition ("once that is
  accomplished") is not met, and the branch notes say it is vanilla-only.

Current counts: `relocated=35067 relocated-mirror=1 fixed-symbol=4 fixed-other=3869 other=0`.

## Goal and done-when

The ROM is shiftable when `python3 tools/decomp/shift_check.py` exits 0,
which needs `fixed-symbol = 0` and `other = 0`, and `make compare` stays
`ygodm8.gba: OK`.

Current state (`shift_check.py` at 0x00800000, after PR #219):

```
relocated=35017  fixed-symbol=207  fixed-other=32926  other=0
```

`fixed-other` does not gate the exit code today. It is counted but not
classified, so it is the largest open risk (see task 6).

## Rules for every change

- Branch from `decomp/finish-matching`, open a PR into it, and merge it.
- Run `make compare` after every edit. It must print `ygodm8.gba: OK`. Never
  commit on a red compare.
- Changes must not alter bytes in the default build. A conversion from
  `.incbin` to `.4byte sym+delta` (or to a label) is byte-identical; check it.
- Do not touch `src_custom/`. Do not commit `*.gba`, `build/`, or
  `shiftable-work/`.
- Put a `Co-Authored-By` trailer on commits, and end PR bodies with the
  Claude Code line used in earlier PRs.

## Tools (in the repo)

Run from the repo root. Work files go to `shiftable-work/` (git-ignored).

| Step | Command | Output |
|---|---|---|
| 1. Symbol matches (fixed-symbol) | `python3 tools/decomp/shiftable/residue_symbols.py` | `shiftable-work/fs_rows.json`, `shift_built.gba` |
| 2. Other-value runs (fixed-other) | `python3 tools/decomp/shiftable/residue_runs.py` | `shiftable-work/fo_runs.json` |
| 3. Screen runs for pointer owners | `python3 tools/decomp/shiftable/screen_pointer_runs.py` | `shiftable-work/screen.json` |
| 4. Field list from screened runs | `python3 tools/decomp/shiftable/build_field_lists.py runs` | `shiftable-work/runs_fields.json` |
| 5. Convert fields to `.4byte` | `python3 tools/decomp/shiftable/convert_pointer_fields.py <fields.json>` | edits `data/*.s` |
| 6. Verify | `make compare`, then `python3 tools/decomp/shift_check.py --list 20` | counts |

`convert_pointer_fields.py` takes `{"fields": {"0xADDR": [value, "label"]}}`.
It places labels inside incbin pieces and at `.4byte` boundaries, uses
existing global symbols when they match, and skips anything it cannot anchor
(it reports the count). `walk_script_records.py` reproduces the
`gMapData`/`Script` walk. Its output is not yet wired into step 4.

Step 1 rebuilds the ROM twice, and so does `shift_check.py`. Expect several
minutes per run.

## Tasks

Each task below lists what is left and what to do. Do them in order where a
dependency is noted.

### 1. Re-verify the pipeline on a clean clone (first, quick)

Run steps 1–3 from a fresh clone and check that the counts match the table
above (`fixed-symbol=207`, `fixed-other=32926`). If they differ, the tree is
not the one this document describes. Stop and report it.

### 2. Unwalked `Script` records and their flag pairs

Four `fixed-symbol` words are `gNullScript` flags in two records that no walk
reaches: `0x08E7E020` (flags at `0x08E7E024`, `0x08E7E028`) and
`0x08EFB48C` (flags at `0x08EFB490`, `0x08EFB494`).

- Both records are referenced from the 588-record array at `0x08F04040`:
  `0x08F04D60` and `0x08F05A80`. Both are offset-0 (`start`) fields of array
  records, not flag fields. That array was converted with the assumption that
  every word in it is a `Script` field, and these two `start` fields point at
  other records, so the array's layout is not uniform. Confirm the record
  layout at those two positions before converting anything.
- Convert the two records' start and flag fields with
  `convert_pointer_fields.py`, once the layout is confirmed.

### 3. Literal pool in `asm/code_80584B4.s` at `0x08059210`

A hand-encoded `.byte` literal pool holds `0x08AEA8D0` (`gRomPtr_58`, the
MP2K command table). The pool is inside the MP2K hook body. Replace the
four pointer bytes with `.4byte gRomPtr_58` only if the instruction bytes
around them still assemble identically. Check with `make compare`.

### 4. Small pointer groups in data (fixed-symbol)

The remaining `fixed-symbol` words, after excluding the header address
(`Start`, 45 words, which is a sentinel and is intentionally not converted):

- `gDataPtr_08070808` (18 words), `gDataPtr_08070806` (9 words), and
  `gDataPtr_08AF6EC8` (16 words). These targets are labels created by
  earlier conversions. Most of the words sit in the song data
  (`gSongInfoTable`) and in the `gDataPtr_08D98441` blob, and their values
  look like byte patterns (`08 08 07 08`). Decide per word whether it is data
  (leave it, and record the decision) or a pointer (convert it).
- `gLinkHeaderBytes` (4 words, in `gLinkPacket*` tables) and
  `gTargetedSlashState`, `gLinkDuelSpriteGroupIndices`, `gLinkDuelItemIndexTable`
  (code literals in `src/`). The C side needs the literal to stay literal if
  converting changes codegen (see `src/duel/duel_main.c` and
  `src/trade_menu.c`); each one must be checked with `make compare`.
- Singleton symbol coincidences (for example `0x08040404` = `DecrementTempStage`
  in a graphics blob). Treat them as task 6.

### 5. Targets that the converter could not resolve

`convert_pointer_fields.py` reports skipped targets:

- 12 targets in the first run batch were `target not resolvable`. They are
  interior code addresses or `.4byte` boundaries with no label. Find them by
  re-running step 4 and reading the skip output (add a print of the address
  if needed). For code, add a `.global` (in the asm) or a label at the exact
  address, as was done for `_08058D3C` in `asm/code_80584B4.s`.
- Fields that the anchor pass could not place are reported as
  `field not in incbin/4byte of known address`. Check the open-ended `.incbin`
  lines (`.incbin "baserom.gba", 0xXXXX` with no size). The converter sizes
  them to the end of the ROM. Any new open-ended line must be handled the same
  way.

### 6. Fixed-other: 29,057 singletons and 1,325 shorter runs

These are the main open problem. Measured by `residue_runs.py`:

- 29,057 isolated words. Their targets are not symbols, and many fall in
  graphics, palette, and music blobs. Many look like `u16` data whose high
  halfword reads as `0x08xx`. The alignment and stride tests in
  `docs/shiftable-rom.md` suggest most are not pointers, but that is not proven.
- 1,143 runs of two or three words and 182 runs of four to fifteen (3,731
  words in all). The
  screen step (`screen_pointer_runs.py`) does not yet classify these, because
  its owner test is only meaningful for named C arrays.

Choose one of these approaches, and record the choice in the doc before
starting:

- (a) Accept the value-based assumption: treat isolated words as data. Add an
  explicit reviewed-list file that `shift_check.py` reads, so new unreviewed
  words are visible, and gate the exit code on it.
- (b) Type the blobs: for each unnamed `gDataBlock_NNNN` or graphics blob
  that holds fixed-other runs, find its C type from decomp notes or from the
  code that reads it, then convert the typed pointer fields.
- (c) Use the runtime test (task 7) as the arbiter for isolated words.

### 7. Runtime verification of a shifted build (third verification path)

Static checks cannot prove that every data pointer moved. A shifted build can
be run in an emulator and compared with retail.

- Blocker: a shifted image linked at `0x08800000` does not boot as it is. The
  BIOS reads the header at `0x08000000`. A boot stub must be placed at the
  start of the file. The stub copies the header (the first 0xC0 bytes of the
  shifted image) to `0x08000000` with a valid complement checksum, and branches
  to the shifted entry at `0x08800000`. The stub must be built by the Makefile
  as a separate target (`make shifted-rom`), not by hand.
- The Python `mgba` bindings are installed in the development environment
  (version 0.10.2). Confirm they import (`import mgba`) and that they can load
  a ROM and step frames before writing anything else.
- Test: run retail and shifted images for the same number of frames with the
  same inputs (title screen, then a fixed input script). Compare frame hashes
  and a few RAM regions. Any difference points to a missed pointer or a
  mis-converted word.
- Deliver `tools/decomp/shiftable/boot_shifted.py` and a short note in
  `docs/shiftable-rom.md`. Keep the runtime test separate from `make compare`.

### 8. Keep the document current

After each PR, update the counts in `docs/shiftable-rom.md` and in this file.
Record each new "leave as data" decision with its reason, in the same place
as the residue list.

## Open decisions (ask the user before doing these)

- Whether to accept the value-based assumption for isolated words (task 6a)
  or to type the blobs (task 6b).
- The boot stub's header handling and its checksum (task 7). This changes the
  ROM image, so it needs the user's approval.
