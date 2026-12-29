# Agent notes — ygodm8 matching decomp

`master` is the matching decompilation, with no gameplay changes. Mods go on the
`mods` branch. `old-mods` holds the earlier ROM hack (`src_custom/`, LynJump,
manifests), kept only as the source for porting: do not reintroduce its layout
here.

## Hard rules

- **`make compare` must stay green.** It rebuilds from clean and checks
  `sha1sum -c ygodm8.sha1` (retail: `dad3aa7dd470c9b475236fed2ea867b04ab1b089`).
  Never commit on a red compare.
- **One ROM**: `ygodm8.gba` (+ `.elf`/`.map`). Never commit ROMs/build output
  (`baserom.gba` is required locally, never committed).
- **Always run `make` after editing and report the result explicitly.**
- Vanilla code lives in `src/`, `asm/`, `data/`, `include/`. The linker script
  (`ldscript.ld`) keeps objects in retail order — placement is the matching
  mechanism (see `docs/decomp-pipeline.md`). Refer to ROM data by symbol, never
  by numeric address, so it can move (`docs/shiftable-rom.md`).
- All game functions are C; only hand-written SDK asm remains.
  `python3 tools/decomp/remaining_functions.py` (needs a built `ygodm8.elf`)
  confirms it.
- On any same-size DIFF, read `docs/lessons/agbcc-matching-tricks.md` first,
  then `docs/lessons/workflow.md`. Root-cause with a normalized objdump diff
  (retail bytes vs `arm-none-eabi-objdump -d ygodm8.elf`) instead of guessing.
- Names/types/RAM: edit `include/*.h` and `ldscript.ld` symbols; new fixed
  addresses go through `asm/ram_map*.s` (template rule: no hard-coded
  IWRAM/EWRAM literals in C where a symbol belongs — see `docs/ram-map.md`).
- No C99-isms in matching paths beyond what agbcc accepts here; no
  `register` locals, offset-casts, or asm-mimicry in semantic C. Write readable
  C; if it won't byte-match yet, it stays asm (that's what the queue is for).
