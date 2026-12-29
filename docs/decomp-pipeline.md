# Decomp pipeline (adapted from gba-decomp-template)

This branch incorporates the workflow of
[JesterWizard/gba-decomp-template](https://github.com/JesterWizard/gba-decomp-template)
— lessons docs, size-ordered work queue, analysis-first naming — adapted to
ygodm8's existing layout instead of its day-zero bootstrap layout.

## What was adopted from the template

| Template piece | Here |
|---|---|
| `docs/lessons/agbcc-matching-tricks.md`, `workflow.md` | Copied verbatim into `docs/lessons/` (MIT). Tool names inside refer to the template's pipeline; the *tricks* (codegen tells) apply unchanged. |
| Size-ordered queue (`next_queue.py`/`function_scores.py`) | `tools/decomp/remaining_functions.py` — same idea, computed from `ygodm8.elf` symbols + `asm/*.s` labels, sorted by byte size descending. It prints the list to stdout. |
| Per-function objects at fixed VMAs (`rom_layout.ld`) | **Already the model here**, differently implemented: `ldscript.ld` lists every vanilla object in retail order inside one `.text` section, with absolute symbols for RAM/ROM data. No re-split into ~4,000 per-function objects — the file-level layout already byte-matches. |
| `make compare` gate | Same: clean rebuild + sha1 vs retail. |
| RAM symbols via `asm/ram_map*.s`, no hard-coded addresses | Same (fragments stripped to free-space markers on this branch). |
| Analysis DB / symbols.json / generated docs | Not ported. Naming knowledge lives in headers + ldscript comments; function sizes/queue are regenerated on demand by `remaining_functions.py`. |

## Conversion loop for one asm function

1. Pick from the `remaining_functions.py` list. Note its file in `asm/` and retail address.
2. Disassemble retail bytes (from `baserom.gba` at `addr-0x08000000`) and the
   current asm source side by side.
3. Write semantic C in the owning `src/` file (grouped by subsystem file, the
   way the existing C is organized). Use real types from `include/*.h`; add
   missing struct fields/symbols as you discover them.
4. Delete the asm body from its `asm/*.s` file (keep surrounding labels/data).
5. `make compare` — must print `ygodm8.gba: OK`. On DIFF: normalized objdump
   diff of the function, read `docs/lessons/agbcc-matching-tricks.md`, sweep
   small source variants (arg types, K&R vs prototyped calls, `u8` vs `int`,
   statement shapes). The branch-creation fixes are worked examples:
   - libgcc members reordered to retail order in `ldscript.ld` (archive
     extraction order ≠ retail order; 8,458 diff bytes were just `bl`
     displacements to misplaced libgcc).
   - `ActivateTrapEffect(0)` → `ActivateTrapEffect()` (K&R prototype: retail
     never materializes the zero argument).
   - Digit cases removed from `RenderNextTextToken`'s switch (retail digits
     fall through to `default`).
   - `gTrunkMenuSnapshot` ldscript value corrected 0x02021AB8 → 0x02021AB4;
     `TYPE_FISH`/`TYPE_REPTILE` un-swapped in `card_enums.h`;
     `SetBg3Regs` BG3CNT restored to retail 0x1783;
     `InitStartMenuData()` custom call in `StartMenuMain` reverted to retail
     `LoadStartMenuGraphics()`.
6. Refresh the queue table in README.

## Layout notes

- `src/` — matched C, grouped by subsystem file (duel/, overworld/, menus…).
- `asm/` — not-yet-decompiled functions, interleaved in retail order by the
  ldscript (some files split `.text` across several C objects).
- `data/*.s` — retail data blobs via `.incbin "baserom.gba"` (graphics,
  music/voice PCM, text, maps). Byte-identical placement; structuring these
  as C data is future work after the asm queue.
- `ldscript.ld` — object order + ~670 absolute RAM/ROM symbols. Treat symbol
  addresses as ground truth; fix the value, not the code, when a pool word
  disagrees with retail.
