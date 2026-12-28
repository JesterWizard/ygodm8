# Agent notes — finishing the ygodm8 matching decomp

This branch (`decomp/finish-matching`) is the **vanilla-only** tree: all ROM-hack
custom functionality was stripped so decompilation work happens against a clean,
byte-comparable baseline. The custom game lives on `master` (`src_custom/`,
LynJump, manifests) — **do not reintroduce it here**, and do not merge this branch
back wholesale; cherry-pick matching fixes instead.

## The `mods` branch

`mods` is this tree plus the mods being ported from `master`. Mods are allowed
here only when gated by `include/mods.h`, so the default build stays retail.
Read [docs/mods.md](docs/mods.md) first.

## Hard rules

- **`make compare` must stay green.** It rebuilds from clean and checks
  `sha1sum -c ygodm8.sha1` (retail: `dad3aa7dd470c9b475236fed2ea867b04ab1b089`).
  Never commit on a red compare.
- **One ROM**: `ygodm8.gba` (+ `.elf`/`.map`). Never commit ROMs/build output
  (`baserom.gba` is required locally, never committed).
- **Always run `make` after editing and report the result explicitly.**
- Vanilla code lives in `src/`, `asm/`, `data/`, `include/`. The linker script
  (`ldscript.ld`) pins every object at its retail address — placement is the
  matching mechanism (see `docs/decomp-pipeline.md`).
- Convert asm→C one function at a time: write the C in the owning `src/` file,
  delete the asm body, keep `make compare` green. Sizes in README's remaining
  table are the work queue (largest first; smallest are good warm-ups).
- Regenerate the README table after each batch:
  `python3 tools/decomp/remaining_functions.py` (needs a built `ygodm8.elf`).
- On any same-size DIFF, read `docs/lessons/agbcc-matching-tricks.md` first,
  then `docs/lessons/workflow.md`. Root-cause with a normalized objdump diff
  (retail bytes vs `arm-none-eabi-objdump -d ygodm8.elf`) instead of guessing.
- Names/types/RAM: edit `include/*.h` and `ldscript.ld` symbols; new fixed
  addresses go through `asm/ram_map*.s` (template rule: no hard-coded
  IWRAM/EWRAM literals in C where a symbol belongs — see `docs/ram-map.md`).
- No C99-isms in matching paths beyond what agbcc accepts here; no
  `register` locals, offset-casts, or asm-mimicry in semantic C. Write readable
  C; if it won't byte-match yet, it stays asm (that's what the queue is for).

## Status snapshot (at branch creation)

- `make compare`: **OK** (byte-identical to retail).
- Remaining asm→C: **482 functions, 22,576 bytes** — full size-sorted list in
  `README.md`.
- Already matching C but still `sub_XXXXXXXX`-named: ~2,213 functions (naming
  is a separate axis; bodies already byte-match).
- ROM data blobs (`data/*.s` incbins: graphics/music/text/maps) are placed
  byte-identically but mostly not yet structured as C data.

## Session loop

```bash
python3 tools/decomp/remaining_functions.py --c-subs   # naming backlog, by size
make compare                                           # baseline must be OK
# pick next function from README table, decompile, delete asm body
make compare                                           # must stay OK
python3 tools/decomp/remaining_functions.py > /tmp/opencode/remaining_asm.md  # refresh queue
```
