# Agent notes — ygodm8 mods

This is the `mods` branch: the matching decompilation on `master` plus mods
ported from `old-mods` (the earlier ROM hack, which used `src_custom/` and
LynJump). Mods are allowed here only when gated by `include/mods.h`, so the
default build stays retail. Read [docs/mods.md](docs/mods.md) first. Do not
reintroduce the `old-mods` layout.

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
- New card animation (mods branch): first read `.claude/skills/card-animations`
  (its `project.md` first) and `.claude/skills/sprites`.
- No C99-isms in matching paths beyond what agbcc accepts here; no
  `register` locals, offset-casts, or asm-mimicry in semantic C. Write readable
  C; if it won't byte-match yet, it stays asm (that's what the queue is for).
