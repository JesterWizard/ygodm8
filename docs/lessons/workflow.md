
> **Lead / integrator lessons.** `make compare`, permuter runs, commits, data-symbol
> additions, and parking are lead actions. Worker contract:
> [worker-playbook.md](worker-playbook.md).

# Workflow lessons

Process lessons from a previous complete GBA decomp. Each has a *why* so you can
judge edge cases.

## Matching

- **Root-cause, don't chase.** When a same-size DIFF remains: (1) decode both sides with a
  normalised objdump diff, (2) sweep small *semantically meaningful* source shapes with the
  0.1 s `match_function.py` loop (or `test_variants.py`), (3) bisect by truncating the
  function, (4) read allocator dumps (`-dl -dg`, see agbcc-matching-tricks). Park with notes
  only if that fails. *Why:* hand-reordering statements and long permuter runs (240 s+)
  burned hours and produced non-semantic C; the real answers always came from the dumps.
- **Bounded permuter only** (`permuter/auto.py`, 60 s, one at a time — a second instance
  reaps the first). Read `nonmatchings/<fn>/output-N-*` early: low-score diffs often show a
  one-token type fix (`u8` → `int`, `s32` → `s16`).
- **Score under both compilers** (`agbcc` and `old_agbcc`); a register-destination DIFF on a
  load/shift is often an `old_agbcc`-only match (`/* match-compiler: old_agbcc */`).
- **Data symbols first.** Retail addressed globals/ROM tables through symbols, not literals;
  a literal changes pool sharing and CSE. Add `SET_DATA`/`SET_ROM_DATA` in
  `asm/data_symbols.s` plus an extern in `include/data_symbols.h`.
- **Never accept without `make compare`.** `make audit` finds matched C that does not even
  compile (matched C is not linked by `make compare` until it is in the layout).

## Batch planning (measured 2026-11-27)

These came from measuring the backlog after 24 worker rounds, when yield had decayed
from 15 matches/batch to 1.

- **Select work by KIND of diff, not by byte score.** `make triage`
  (`tools/decomp/triage_diff.py`) classifies every parked draft by re-disassembling both
  sides and erasing registers/immediates/branch targets. Of 213 drafts: 117 `SIZE`
  (55%, a *rewrite*), 83 `SAME_SIZE`, 6 `REG_ONLY`, 6 already `MATCH`. Byte score
  cannot tell "one register away" from "needs a fresh draft", so score-ranked batches
  spent most agent effort on work that could not land. *Why:* a 40-byte gap made of
  register choices is a numeric knob; a 40-byte gap made of different instructions is a
  rewrite, and they look identical in the score column.
- **Plan batches with `make batches`** (`tools/decomp/pick_batch.py`): it groups by
  technique (REG_ONLY → allocator work; NEAR → tuning), defers `SIZE` drafts to a
  separate pipeline, and refuses to assign drafts that already match.
- **Run `make triage` before every batch.** It found `sub_080E282C` byte-perfect and
  unlanded since that morning, plus two more. Free matches sit in the backlog whenever a
  session is interrupted before integrating.
- **`SIZE` drafts are not tuning jobs.** They need a fresh draft copied from a matched
  sibling's shape; handing them to a tuning worker burns the budget on an unwinnable diff.
  `make size` (`tools/decomp/size_pipeline.py`) is the entry point: it reports the length
  delta, the opcode multiset retail has that the draft lacks (missing loops/branches show
  up as e.g. `+adds x3 +subs x1`), the offset where the streams first diverge, and the top
  landed sibling to copy from. Validated against known solutions: it ranks the documented
  source of `sub_080B3A0C` **#1 of 874** candidates and of `sub_080E0DDC` **#2 of 920**
  (its #1 was the other sibling that doc names).
- **Grep `docs/lessons/tricks-index.md`, never the 149 KB source.** `make tricks`
  (`tools/decomp/tricks_index.py`) emits one line per idiom (title + keywords + source
  line number, 242 entries) from `agbcc-matching-tricks.md`. Search it by symptom
  (`--search "ands.*dest" --full`) and read only the matching bullets. Re-reading the
  whole doc was the largest per-agent token cost with the lowest hit rate.

## Repo hygiene

- **Manifests are tracked.** `analysis/matched.json` and `analysis/semantic_verified.json`
  are the identity/verification records. The original project kept them under `build/` and
  lost them to a `make tidy`; recovering took a reconstruction pass. Keep generated-and-
  ignored things regenerable, tracked things in tracked directories.
- **`asm/matchings/` is tracked** (sizes for gap peels); `asm/nonmatchings/` is regenerated
  from the ROM (`generate_asm.py --force`).
- **`prune_drafts.py --apply` has no per-function filter.** It wipes every superseded draft,
  including the user's own uncommitted work. Dry-run first; delete only your own drafts and
  call `queue_toml.remove_blocks({...})` for them.
- **Renames go through the tools.** `symbols.py set` → `fnfiles.py sync --apply` (renames
  `src/matched/sub_X.c` → `<Symbol>.c`, fixes `rom_layout.ld`); `rename_struct.py` for
  struct/member names (compiler-driven, because `unkNN` repeats across structs). A plain
  text replace corrupts `asm("...")` literals. Never assume `path.stem` is the function
  name — use `fnfiles.name_for/matched_file/stem_for`.
- **After a struct rename batch:** `audit_c_compiles.py --dirs matched` / `--dirs decompiled`,
  `matched_rescore.py --kind semantic`, then `make analyze document`; keep a baseline of
  known failures so regressions are visible.

## Emulator / save testing (if you add mods or runtime tests)

- `Emu(rom)` without an explicit `.sav` uses the repo-root real save and **clobbers it**.
  Always pass a copy.

## Agent etiquette (user preferences carried over)

- Lead/integrator: hands-off batches; commit only when asked and never with a failing
  `make compare`.
- Lead/integrator: run `tools/notify_done.sh "<game> decomp" "<summary>"` as the last
  step of any task.
- Lead/integrator: always run `make` after changes and say so explicitly, with the result.
  Workers do not run `make`.

## Parallel worker rounds (2026-11-13, ~90 matches)

- Fan out **read-only workers**: each gets a scratch directory and a packet per function, writes `<scratch>/<fn>.c`, and tests it with `match_function.py <fn> <file>` (it compiles in temp dirs, so many can run at once). Workers never touch the repo, run `make`, `integrate_c.py` or the permuter.
- A **single integrator** lands the winners with `integrate_c.py --skip-compare`, then runs `make compare` once for the batch (and `make -B compare` before believing a failure, see above).
- Write **sweep scripts** that generate source-shape variants (`@@BODY@@` templates, one token at a time) and loop `match_function.py` over them; one-token matches (old_agbcc, a `do { } while (0)`, a re-read, a cast) show up in minutes.
- Run **one permuter at a time**, with `--no-integrate`, and read its `exit=` result: exit 0 means a score-0 candidate that is still raw (junk temps, inlined addresses). Clean it one piece at a time, re-running `match_function.py` after every removal, and keep only what is load-bearing.
- Test a fix on **sibling functions** (same address range, same globals): the load-bearing idiom usually carries over (sub_080A16D4 and sub_080A15E4).

## Automated mutation search (`tools/decomp/mutate.py`)

Run this before any manual or agent work on a draft. It costs no model tokens.

- **What it does:** a greedy search over retypes of locals and params, cast removals, statement wraps (`do { stmt } while (0);` at depth 1–2), and declaration moves, followed by a pair pass.
- **Where results go:** `build/mutate/results.tsv`, with full matches listed in `build/mutate/MATCHES`.
- **Resumable:** functions already in results.tsv are skipped on the next run.
- **Track record:** it rediscovers the wrapper matches for sub_08003F24, sub_0803B334 and sub_080D9B1C in about a minute.

```
python3 tools/decomp/mutate.py --budget 120 --pair-budget 60 --jobs 3   # all drafts
python3 tools/decomp/mutate.py sub_X sub_Y                             # named
python3 tools/decomp/mutate.py --park                                  # park improvements
```

- **`integrate_c.py` prints "groups: sub_X.c duplicates a grouped function; remove one" and stops before the manifest:** the function's name has a group rule, so `groups.land` folded the C into `src/<group>.c` while the old naked stub `src/matched/sub_X.c` was still in the inbox. `git rm` the stub and re-run `integrate_c.py` (it replaces the grouped chunk in place) so that `analysis/matched.json` and `semantic_verified.json` record it. Otherwise `progress.py` keeps counting it as opcode.
- **A matched function calls an unmatched `_080XXXXX` entry and the link fails with an undefined
  reference:** declare it in `include/unknown-functions.h` (not in the `.c`), then rerun
  `python3 tools/decomp/gen_rom_layout.py`. `thunk_labels()` reads `_08XXXXXX` names only from
  that header, and adds the `.global`/`.thumb_func` label inside the `rom_gap_*.s` peel.
