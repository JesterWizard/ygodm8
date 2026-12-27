# agbcc matching tricks

Codegen tells that pointed to the right C, collected over ~100 hard functions in a
previous complete GBA decomp (function names/addresses below are that project's, kept
as worked examples). **Read this before spending time on a same-size or size DIFF.**
Append new entries as you learn them: symptom → cause → the C that fixed it.

Learned while matching size-DIFF / WIP functions (2026-09-27):

- **Default to data symbols.** Retail used real symbols for globals and ROM tables. A `*(T **)0x0300xxxx` macro or `(T *)0x08xxxxxx` literal changes pool sharing, constant folding (`base+0x80` folded into one literal) and reload/CSE behaviour. Add `SET_DATA gData_X` in `asm/data_symbols.s` plus an extern in `data_symbols.h`. This alone fixed sub_080474AC, sub_0802FA94, sub_08033188, sub_08045D3C and sub_08035D68.
- A global pointer that is not reloaded after a u16/u32 struct store (but is reloaded after a u8 store) is a scalar symbol (`extern T *gData_X;`), not `gData_X[0]`.
- A table base kept as `base + 0x18` across a loop is a typed struct-array symbol, not a u8 array cast.
- `bl _call_via_r0..r3` (libgcc `bx rN; nop` thunks, located automatically in the baserom) is an indirect call. Write the source as a function-pointer call (`((void (*)(T *))p->cb)(a)`) and let the compiler choose the register.
- Stack param loaded at entry with no truncation, only used as `x & 3`: it is a `u8` param.
- `muls` by a constant materialized after a call: the constant came from a local variable.
- A grouped `(expr | CONST)` or `(a - 1) + b` that agbcc re-associates can be pinned with an inline assignment `(t = expr | CONST)`.
- A giv counter such as `y = 0x40; y += 16` that retail spills to the stack is usually written as `i * 16 + 0x40` in the source.
- Callers built against an older prototype use a cast macro at the call site (`#define f(a,b,c) ((void (*)(s8, s8, u8))f)(a,b,c)`).
- Permuter output dirs (`nonmatchings/<fn>/output-N-*`) are worth reading early: low-score diffs often show a one-token type fix (e.g. `u8 flag` → `int flag`, `s32 index` → `s16`).
- Only one `permuter/auto.py` can run at a time. A second one reaps the first.

- Block-scoped temporaries matter: `{ s32 *pos = f(); ... }` inside the if matched sub_080436B0 where a function-level `pos` got an extra copy.
- Splitting a compare into separate statements (`off = ...; end = ...; lookup = base + off;`) fixed instruction order in sub_08068598.
- A missing `return` on one path (retail UB) can be the match: sub_080739E8 returns the NULL arg by falling off the end.
- `-O1` functions (EEPROM code, sub_08067504/sub_08067584): the permuter's compile.sh ignores `-O1`; add it by hand in nonmatchings/<fn>/compile.sh and run tools/decomp-permuter/permuter.py directly.

- `x / n` compiles to `bl __divsi3`. Set `DIVSI3_ADDR` in `project.mk` to your ROM's `__divsi3` (the `bl` target of a known signed divide) and match_function.py maps the call to it, so plain `/` matches.
- Retail loading a mask constant into a register before the load (`movs r4,#0x1F; ands r4,r1`) = constant in a local: `r = 0x1F; r &= color;`.
- Duplicated param copies (arg kept in a reg and on the stack) mean two locals: `e1 = e; e2 = e;` one per call site (sub_08069270, still unmatched).
- Typed prototypes (u16/u8 params, struct pointers) instead of `void *`/u32 + local copies often fix param register order; check callers still match.

**Why:** each of these took many variants to find.
**How to apply:** check these first when a draft is a size DIFF.

Added 2026-09-28 (parked-WIP retry, 6/10 matched):
- **Register-priority debugging:** compile with `-dl -dg` and read `x.i.lreg` ("Register N used R times across L insns") and `.greg` (conflicts, preferences, dispositions). Global alloc order = floor_log2(R)*R/L. In pass 0, find_reg skips regs other conflicting allocnos prefer *and* regs that are not yet live. Refs are counted after CSE, so literal 0s that CSE folds into a zero variable still count as its refs.
- **Same variable in different regs in two parts of a function** means two pseudos: use a block-scoped second set of locals (sub_08030F38).
- **`cmp rX, rY` against a constant too big for an immediate** (e.g. 0x100) means the constant came from a variable (`step = 0x100`); a literal becomes `cmp #0xff`.
- **Retail reloads addresses after a join where ours keeps them in r8+:** `-fcse-skip-blocks` carried them across. An assignment inside the condition, `if ((flag = a != NULL) || b != NULL)`, breaks the skip (sub_08062F90). Test the theory with `-fno-cse-skip-blocks`.
- **Loop "found" blocks ending in `return` get moved out of the loop** by loop.c `find_and_verify_loops` unless a label, jump or loop note sits inside the block (sub_08038438, unsolved).
- All EEPROM library functions (0x080674xx-0x080677xx) need `/* match-flags: -O1 */`.
- Pointer init order: `&buf[n + 0x43]` then `ptr--` gave `(n*2 + sp) + 0x84` operand order; `&buf[n + 0x42]` did not.
- **`ldr base; add #0x80; ldr [r0]` for a global field beyond ldr's 124-byte immediate:** the global is a struct *symbol* (`gData_X.unk80`). A literal-address macro folds to a single constant (sub_08043C70).
- **Retail keeps `asr` on an s16 before a subtract** (ours drops it): compute into an `s32` temp first, `s32 v = (s16)x - step; x = v;` (sub_08065CD0).
- **Narrowing a callee's params breaks callers** that pass wider values: keep the prototype params `u32` and narrow into `u8`/`u16` locals in the body. It gives identical callee code (sub_08061EF8, sub_08043C70).
- **Run `make audit` after changing prototypes:** naked readable-Thumb stubs with the old signature break the compile, but `make compare` doesn't notice. `make repair-signatures` fixes them.

Added 2026-09-28 (final sweep, +11):
- **`make compare` never compiles `src/matched/*.c`** (C_SRCS is empty; the ROM links asm/matchings). After any header/type/symbol change, re-verify all semantic C with `python3 tools/decomp/matched_rescore.py --kind semantic --jobs 4`. 3 known pre-existing non-matches: sub_08038314, sub_0807309C, sub_08047594.
- **`(base + K) + i*size` vs `ldrh [x, #K]`:** gcc adds the field offset to the base first only when the field's mode alignment equals the element alignment. An `s16` read of a 4-aligned element folds. Retail read an **s32 field narrowed to s16**, which gives `ldrh` with the pre-add (sub_0806F05C/6EEC8).
- **Extern `u8 gData_X[]` stores expand as bit-field (and 0 | v) RTL** and change CSE/reassociation. When a byte global is a scalar, declare it `extern u8 gData_X;` (sub_08068BD4, 03000108/1B0/1A8).
- **Zero register shared by NULL stores and a later pointer local** (`movs r4,#0` early, `str r4` after frees, later `r4 = icon`): initialise the pointer local to NULL at that point (`icon = NULL;`) (sub_0804D420, sub_08056BA4).
- **Table base loaded before the index** for a `u8 *[]` string table: use a local `strings = (u8 **)gData_X; strings[idx]` (sub_08053690). For struct arrays inside loops this was NOT solved (sub_08044648/447E8: a local gets hoisted by loop.c).
- **Retail merges two switch cases mid-block** (`ldr r1,=A; b shared`): write both cases in full with identical tails (a macro is fine). jump2 cross-jumping produces the merge; a `goto` does not (sub_08054120).
- **Param copied before narrowing another param** (`adds r7,r0` first): take the struct pointer as the typed parameter, not `void *` plus a local, and cast at the callers (sub_08068BD4/68A08).
- **Early exits that jump straight to the epilogue with r0 already 0:** the source fell off the end with no return (sub_08070930).
- The sprite-group functions around 0x080709xx/0AF8 want old_agbcc.

Added 2026-09-29 (sub_0806B764 matched; 08067CE8/0806E060/08060E48 near):
- **Diff workflow that works:** compile scratch with `cc -O2`, assemble both retail `asm/nonmatchings/<fn>.s` and ours, `objdump -d -M force-thumb`, strip addresses, `diff`. Normalising registers to `rX` (`sed -E 's/\br[0-9]+\b/rX/g'`) separates structural diffs from regalloc diffs. `match_function.py`'s byte % is useless for size-mismatch tuning; the permuter score is noisy (thousands) until sizes are equal.
- **Try `old_agbcc` first** for anything near 0x0806xxxx text/sprite code: sub_0806B764 jumped 31% -> 61% just from the switch. Check a 3-line mini test (`w->penX += w->spacing`) under both compilers against the retail prologue to pick the compiler.
- **`vu16 *reg` for a pointer returned by a register accessor** (`BgGetCntReg`): retail loads `ldrh` before materialising the `0x80` mask; a plain `u16 *` puts `movs #0x80` first. Only volatile flips it.
- **`int pin; ... (pin = base + (start << 5))` inside a sum** stops agbcc reassociating `(charBlock << 14) + (0x06000000 + (start << 5))` (permuter found it: score 790 -> 230; combined with s32 loop counters it matched).
- **Loop counters `while (n-- != 0)` must be signed `s32`**, unsigned makes agbcc compare against -1 after pre-decrement.
- **`u8 a1 = ...; ... (mask & 3)` constant that keeps its `lsls/asrs` sign-extension** in retail = mask lives in a local `m3` (`(x & (m3 = 3))` at first use, later `& m3`). A literal 3 lets combine drop the sext.
- **Stack locals passed by address to a callback can be bigger than what you read** (sub_08067CE8: `s32 out[3]` although only [0],[1] read); frame size tells you.
- **A struct-typed prototype in unknown-functions.h** (not `void *`) avoids a param alias copy (`adds r2,r4,#0` at entry).
- **Free-path-before-draw layout:** `if (!visible) { free; return; }` with the draw code inline afterwards, not `if (visible) {draw} else {free}`.
- `pkill -f` from Bash kills your own shell (pattern matches the command line): kill by pid from `pgrep`.
- `prune_drafts.py --apply` was blocked by the auto-mode classifier; stale draft for a landed function has to be pruned by the user.

Added 2026-09-29 (parked-WIP sweep):
- **Score every parked draft under BOTH compilers before hand-tuning.** sub_08045C5C sat at 127/136 (agbcc) through several sessions; the same source is 136/136 under old_agbcc. Cheap sweep: strip/add the `match-compiler` line and run match_function.py on each draft (also on older `git show <rev>:` revisions).
- `-fno-gcse` / `-dG` dump: agbcc runs PRE gcse; "PRE/HOIST: end of bb N" copies of an address load explain an unexpected `adds rX, r0, #0` copy before a compare.
- auto.py's `reap_stale_permuters` SIGKILLs any `permuter.py` launched by absolute path from another process tree (e.g. a second agent). Launch by relative path (`python3 tools/decomp-permuter/permuter.py nonmatchings/<fn>`) to coexist.
- **Constant kept in a stack slot / not rematerialised** (sub_08043DB4, solved by permuter): write a neighbouring test so it uses the same constant, e.g. `if (ok > (0 - 1))` instead of `ok >= 0` next to `none = -1;`. The shared -1 pseudo loses its REG_EQUIV and spills like retail.
- `agent_packet.py` (even `--help`) also runs reap_stale_permuters and kills another session's live permuter workers. Don't run it while another agent is permuting.
- **Spill slot order follows declaration order** (sub_0806C7D4, 91% -> 100%): stack slots for spilled pseudos go in pseudo-number order, i.e. the order locals are declared. Read retail's sp offsets, then declare function-level locals in that order (loop-scoped declarations came out in the wrong order).
- Reusing one local for two sweeps (y then x) forces it to the stack; retail kept the second sweep in registers, so it had separate locals.

Added 2026-10-01 (sub_08040680 matched after a long hunt):
- **Copy-from-r0 quantities allocate first.** local-alloc.c (source at ../agbcc/gcc) sorts qtys with hard-reg suggestions ahead of the rest, so a call result copied `(set p (reg r0))` grabs r0 and pushes later temps (store address) to r1. Retail had the result in r1 and the address in r0 -> the result stayed live past the next `r0 = arg` set, i.e. it was passed as an extra (ignored) argument to the next call: `_080408E4(value, buf)`. Any "result in r1, address in r0" swap: look for a later call the value silently rides into as arg 2/3.
- Source for the compiler is in ../agbcc/gcc (local-alloc.c, global.c); read it instead of guessing; `-dl -dg` dumps + QTY_CMP_PRI = floor_log2(refs)*refs*size/life.

**Debug agbcc build (2026-10-01):** `/tmp/v/agbcc_dbg/gcc/agbcc` = copy of ../agbcc built with `ALLOCDBG=1` traces (local-alloc sugg/priority passes: qty regs/birth/death/refs/pri/-> reg; global alloc order per pseudo). Rebuild: `cp -r ../agbcc /tmp/v/agbcc_dbg && make -C gcc` and patch fprintf into local-alloc.c (~line 1359/1415) and global.c (~line 580). Output is byte-identical to tools/agbcc/bin/agbcc apart from -g. /tmp is volatile: rebuild if missing.
- Loop-depth weighting works as a priority knob: a `do { stmt } while (0);` around a statement multiplies refs of pseudos referenced inside (used on sub_08038D68: 86 -> 104/112). Priority = floor_log2(refs)*refs*size/len, so crossing a power of two (refs 8, 16) is what flips order.
- Big-constant address adds (`a + 0x2FC`) are NOT pseudos: `const_int` inside `plus`, reload picks the scratch via order_regs_for_reload (first call-used reg with no live pseudo, r0..r3), then reload_cse_move2add turns a second `movs r1,#0x300` into `adds r1,#4` when r1 still holds 0x2FC. Retail using a different scratch (r3) means some pseudo in the lower scratch reg was live across that insn.

Added 2026-10-01 (sub_08038D68 matched after hours of reload-scratch chasing):
- **Scratch register of a big-constant add (r1 vs r3) is decided by the function-wide reload spill list**, not per insn: finish_spills builds `spill_regs` = union of every chain's spill regs, and allocate_reload_reg round-robins through it from `last_spill_reg`. r3 appears in retail's list only if some other insn *reloads* a constant (r0-r2 busy). If ours keeps that constant as a shared pseudo, the list is {r1} and earlier adds all use r1 (+ move2add `adds r1,#4`).
- **Constant forced into a pseudo (expand_binop, cost>2) is CSE-shared across stores** (cse and cse2). `(x << 11) + 0x7800` twice = one pseudo. Source written as `(x * 8 + 0x78) << 8` has no big constant until combine pushes the shift through the plus, so each use reloads it (inheriting the reg). Look for `(a + small) << n` / `(a + small) * 2^n` whenever retail re-materialises a big constant at each use.
- Debug-build hack knobs (in /tmp/v/agbcc_dbg, volatile): env `NOCV=<int,..>` stops combine merging a const set, `NOCSEK=<int>` makes cse skip const sets, `RLDBG=1` prints reload needs/live sets. Running the experiment that makes retail match (NOCSEK) then asking "what source gives that RTL" found it fast. Rebuilding the dbg compiler while a parallel search runs kills the search (binary replaced).

Added 2026-10-01 (sub_080447E8 matched; sub_0803E0CC analysed):
- **Always try `/* match-compiler: old_agbcc */` on a draft first** (sub_080447E8: 98.9% -> 100%): agbcc ties a byte load to its shift result (`ldrb r1; lsl r1,r1`), old_agbcc keeps them apart as retail does. Several verified matched functions (sub_08062790) rely on it. `/tmp/v/agbcc_dbg_old/gcc/agbcc` is the OLD compiler source (the `old_agbcc` file in that dir is stale).
- **Two pseudos that share one local (`def` used in two branches) get refs/priority summed**; retail used separate variables per branch -> different hi-reg assignment. And `tbl = gData_X; def = &tbl[id];` makes the symbol load precede id*28 (table-base-first) while other field reads still use the symbol directly.
- Global alloc facts (global.c): order = int(floor_log2(refs)*refs/len*10000) then pseudo number; callee-saved lo regs first, then caller-save (only if 4*calls < refs) *before* the alt (hi-reg) class pass; hi regs are handed out r8,r9,r10 in allocation order. A reload eviction (retry_global_alloc) can re-home a pseudo later. Reload scratch = lowest `uses` (sum of refs of pseudos live in that reg), ties by regno; final scratch picked round-robin over the function-wide spill list.
- Debug-compiler env hooks used (volatile, /tmp/v/agbcc_dbg*): REFADJ, NOCS, NOLOCAL, NOTIE, SPILLEQ, NOCV, NOCSEK, RLDBG, ALLOCDBG. Searching "what single hack makes retail match" first is much faster than blind source mutation.

- **Check DebugPrint (sub_08067B98) format strings for hidden varargs** (sub_0803E0CC, solved after hours of allocator archaeology): read the string at the r0 literal in baserom; `%d`/`%s` means extra args in r2/r3 that retail sets with no visible move when the value already sits there. An unexplained value "alive" in r2/r3 across to a call, or an unused `add sp,#-4` caller-save slot, is the tell.
- Reload evicts the pseudo whose hard reg has the lowest summed REG_N_REFS among live pseudos (order_regs_for_reload); an evicted caller-saved pseudo is re-homed by retry_global_alloc after the others, and its stack slot stays allocated but unused.
- `pkill -f`/`pgrep -f` with a plain pattern matches the calling shell too: use `pgrep -f "tmp/v/[g]s.py"`.
- **Flag variable kept in a stack slot (`str 1,[sp]` then `ldr/cmp`)**: write the loop body as `if (ok) { body } else done = TRUE;` so the done=1 block comes after the body. With `if (!ok) done = TRUE; else {...}`, cse threads it to the exit and `done` disappears (sub_080737C0).
- **A value that retail re-reads from its stack slot right after storing it** means a label separates the store from the use. Splitting the last `|| x == 0` of an early-return chain into its own `if (x == 0) return -1;` creates that label, and it also decides which `return -1` copy cross-jumping keeps (sub_080737C0).
- **Two-pseudo register swap workflow** (sub_08035054): use `/tmp/v/ga.sh file.c` to get the global-alloc order with refs and len. Test the swap with `REFADJ=pseudo:+N` on the debug old compiler, then make it real with a `do { do { set; } while (0); } while (0);` around a single set of that variable. Each nesting level adds +1 weight per ref inside it. Put a comment in the source saying the nesting is load-bearing (precedent: sub_08033158).
- **Retail register/stack pairs (rX at loop head + sp slot across the inner loop + reload at the bottom)** are gcse PRE copies. Write the update (`rows -= 8; yt++;`) at the END of the loop body; PRE hoists it to the head and leaves a copy (sub_08060E48).
- **Loop-invariant hoisting order follows the first textual occurrence in the loop.** Locals like `u32 shl = sx * 4;` declared in the innermost loop control which invariant lands in which register. To get "copy then shift-in-place" for two shifts of one value, write `hi = v; v <<= shl; hi >>= rsh;` (sub_08060E48).
- **`ptr + int` canonicalises with the pointer first.** To get retail's `add rd, rIdx, rBase` operand order, make the base a `u32` and write `(T *)(idx + base)` (sub_08060E48).

Added 2026-10-01 (sub_08044A8C / SaveDataVerify matched, after the permuter had stalled at 425):
- **A global-pointer load (`ldr rX,[pc]` of `gData_X`) used before AND inside a nested loop** gets a loop.c-hoisted second pseudo (preheader `(set G2 G1)` copy). The allocator then refuses to share one reg between them unless the function's *later* pseudos leave r4 free; otherwise G1 is pushed to r8 (`ldr r1; mov r8,r1`, a `sub sp,#4`, n/invalid shifted to r10/r9). Truncating the function (`return` after loop N) and watching where the symbol load lands bisects which later statement is the cause.
- **Culprit was a reused local (`hdr = base; hdr += i;` used twice).** Retail has no such local: the second access was a direct `((T *)&gData->unk1688[i])->field` and the FIRST was `((T *)&gData->unk1688[i])->unk04 != SaveDataChecksum(...)`. Direct field access forces the address (`adds r4, rIdx, rBase`, index first, kept across the call) while the load happens after the call. Reusing one named pointer for two checks changes pseudo priorities and the `adds` operand order (base,idx vs idx,base) at once. When retail shows two different regs for "the same" pointer in sequential checks, drop the local and index directly.
- A plain constant store `gData->f = 0;` (zero materialised AFTER the address `ldr/adds`) plus a later `for (i = 0;` / `REG_IME = 0` / `invalid = 0` CSE-shared into one zero pseudo (=i, copied to r8 for invalid) reproduces `ldr; adds; movs r6,#0; strb r6`. `f = i = 0;` puts the `movs` before the address.
- `*(buf = *h)` chain vs separate `buf = *h;` AFTER the second store: separate gives retail's `ldr r3,[r5]; str r3; ... adds r7,r3,#0`.
- Fast toolkit: `/tmp/.../scratchpad/dis.py` style diff (compile via match_function.compile_c, objdump both, normalise) + `-dg -dl -dj -ds -dL -dt -dN` dumps; one compile is ~0.1s so sweeps of a few hundred source variants are cheap; declaration order of locals did NOT matter here (5040-perm sweep all identical).

Added 2026-10-01 (sub_08067CE8 / AnimObjDraw matched, 548/548):
- **Two-register swap of a param vs a local (retail px=r4, a=r5)**: `REFADJ=<pseudo>:+N /tmp/v/ga.sh file.c` showed px needed ~+18 refs to outrank `a` (prio = floor_log2(refs)*refs/len). Made real with a single statement nested 9 deep in `do { } while (0)` (macro `PX_WEIGHT`); wrapping several px statements shallower also works only at depth 5 each, and wrapping `slot->unk08 = px << 8` breaks slot CSE (new `adds r4,r5,#184` pseudo).
- **`m3` mask var only where retail needs it**: first AND terms use literal `& 3` (cse shares the const pseudo, giving `mov r2,r8; ands r2,r3` operand order); `m3 = 3` inline in the *third* term only (`(a->unk39 & (m3 = 3))`) keeps the later `(s8)x & m3` sext. Inline in the first term gives `[unk38, tmp]` operand order instead.
- A lone global/field address pseudo (`a->unkB8` slot ptr, `&a->unk31`) needs no explicit local: cse shares `a+const` addresses; naming `fp`/`slot` locals changed the code.

Added 2026-10-01 (sub_08044648, a spawn-list loader, matched 364/364, ~10 min):
- Recipe that solved it immediately: `/* match-compiler: old_agbcc */` + `s16 key = *ids` local reused by both GetIndexedRecordWord calls + `tbl = gData_X; def = &tbl[id];` (table-base-first). agbcc (new) was same-size but never reached it; old_agbcc dupes the loop-test load unless `key` exists. Try this trio first on any "table base before id*size" draft.

Added 2026-10-01 (sub_080618EC / TextTypewriterTick parked at 375/428, not matched):
- **`x | 0xFF` stored to a byte folds to a constant** in combine unless the OR operand has unknown nonzero bits (combine.c: `(ior A C) is C if nonzero_bits(A)` covered; also QI-narrowed store forces it). Retail's `movs r0,#255; orrs r0,r3` survives only when the operand is an unnamed gcse-PRE reaching reg (write `t->state |= 0xFF` with NO local for t->state): that gives the right OR but a `ldrb r0; adds r3,r0,#0` copy that retail lacks. Any user local loaded once from the u8 field folds it (u8/u32/s32/s16 all tried); a second sign-extending set of the local (`state = (s8)t->state` in the early return) keeps the OR and matches the OR lines but costs an extra copy in the return path.
- The same PRE-copy shape appears for `gData_X` loaded once and used by two ANDs (`ldrh r1; adds r0,r1,#0`): retail has the load straight into the reg and the AND operand order [temp, keys]; commutative operand order follows pseudo number, so retail's `keys` is a high-numbered PRE temp, not a local.
- `old_agbcc` + no `goto` + `if (t != NULL) {...} else return -1;` gave same-size 428 where the plain `if (t == NULL) return -1;` stayed at 432.

Added 2026-10-01 (sub_080618EC parked again; one-line diff left):
- Fold mechanism: combine folds `(ior A 255)` stored to a byte only when `reg_nonzero_bits[A]` is known (reg set directly from a mem load). A pseudo set by a reg-reg copy (e.g. gcse PRE reaching reg) or multi-set has unknown bits -> OR survives. PRE's copy insn is invisible to the second cprop pass, so `ldrb r0; adds r3,r0,#0` stays.
- Constant 255 held in a user var set in an earlier block (`done = 0xFF` before the timer test) keeps `movs r0,#255; orrs` unfolded and makes the state a global pseudo with a direct `ldrb r3`; with `s8 done` regs/operand order match retail but a `lsls/asrs #24` appears.
- Commutative operand order `gData_X & t->skipKeys` (global first) made keys load straight into r2 as retail. Case order in a switch changes the `bne default; b end` polarity (case 10 first).
- Tools used: debug compiler copy /tmp/v/agbcc_dbg3 (TCDBG/TCPAT combine traces, LAFORCE=pseudo:minreg local-alloc hack, GCDBG gcse); scratchpad dmetric.py counts differing instruction lines vs retail (better than byte score when a 2-byte shift misaligns everything).

Added 2026-10-01 (sub_080618EC / TextTypewriterTick matched 428/428 after two parked sessions):
- **`ldrb r3` direct + unfolded `state | 0xFF` later:** `s8 state; if ((state = t->state) != 1) return (s8)t->state; ... t->state |= 0xFF;` with old_agbcc. Brute-forcing local type x init form x OR form (a 30-line script, 0.1s/compile) found it in one pass; hand variants had missed the *signed* local. Do that sweep before reasoning about gcse/combine. Cause: PRE inserts a second QI load (REG_N_SETS=0 pseudo => unknown nonzero bits), which is why the plain `t->state` form copies via r0.
- When a function sits at "N diff lines, all register choice", write the diff metric (normalise `[pc,#n]`/branch targets, count differing insns vs retail objdump) and sweep the cross product of the 3-4 knobs mechanically.
- sub_08035624 (parked): K/L2 address regs r4/r2 not reproduced; forcing them in a debug compiler (FORCEREG hook in global.c) makes the rest equal retail, so only that choice is open.

Added 2026-10-01 (sub_08038438 / PaletteSlotAcquire matched after a long-parked "loop.c moves found block" case):
- The real fix for the "found block hoisted out of the loop + *slots hoisted" blocker was NOT the found-body wrapper but (a) reading the global pointer directly (`gData_030003CC->x`, no `**slots` local), and (b) wrapping the *whole `if` of each loop body* in `do { } while (0)` (depth 2/1): loop notes then sit in the found block, so it stays inline and the memory load stays non-invariant.
- Hi-reg order: the FIRST hi pseudo allocated gets r12 (ip), the next r8, then r9... To swap which pseudo lands in ip vs r8 flip their GA priority; priority = floor_log2(refs)*refs/len so +3 refs on the long-life pseudo is enough. Done by nesting depth on loop 0 (k=3), loop 1 body (2) and loop 2 body (1); then nest on `i++` (2) flipped the r1/r2 order of the sign-extended index vs i*2.
- Workflow that found it in ~1 hour: debug compiler (agbcc_x with REFADJ=pseudo:+N and FORCEREG hooks) to learn which refs adjustments reach retail, then a mechanical sweep of nest depths per statement group scored by diff-line count vs retail (sc.sh-style). Do the sweep first next time; each compile is 0.1s.
- `s16 key` (not u16) makes `key++` compile as `(key<<16)+0x10000` shared with the `(s16)key*4` index, as retail.

Added 2026-10-01 (sub_0806EC20, sub_0807309C, sub_08038314 and sub_08047594 all matched):
- **`(base + K) + idx*stride` with K added before the index** (`adds rX, rB, #0; adds rX, #K; adds rX, rX, rI`) only comes from an array *member* (`p->arr[i].f`). `p[i].f` folds to `ldr [r, #K]`. Model the param as a struct holding the array (MapOrigins).
- **`movs #2; negs; ldrb; ands; strb` (old_agbcc) is a 1-bit bitfield clear.** Prefer a bitfield over the `s32 m = -2` local trick; check sibling functions that touch the same byte.
- **An `orrs` whose destination is the mask, not the accumulator**, means the accumulator is a full-width int with a `(u8)(...)` truncation. A `u8` accumulator makes the front end narrow `1 << i`, and regmove then ties the result to the variable (more refs, higher alloc priority).
- **Global-alloc priority = floor_log2(refs)*refs/live_length.** Live length counts insns as they stood *before combine*, so constants and loads that combine later folds still count. Use `prio.sh`-style dumps (`-dl -dg`, then read `.lreg` / `.greg`) to see the tie, and the flow-vs-lreg insn diff to see what combine removed.
- Ways to shorten a pointer's live length without changing the code: take generic params (`void *view, void *table, u32 mode, void *origins`) and copy them into typed locals, which keeps the original copy order; use a `do { } while (++i <= 3)` loop instead of `for` (saves the initial jump); write the sign extension as `(bits << 24) >> 16` with `s32 bits` instead of `(s8)bits << 8` (saves one).
- **Spill-slot order follows pseudo (declaration) order, not assignment order.** Declare a local early and assign it later to swap two stack slots (`u16 dispcnt;` before `pos = origins`, then `dispcnt = mode;`).
- agbcc expands `u8field = 0xFF` as load, ior 0xFF, store (combine folds it later), so it costs 2 extra pre-combine insns.
- Retail `ldr rX,[sp]` zero stores before any use mean the 0 was CSE'd into a spilled user variable (the bitmask). Check that variable's priority, not the stores.
- A null check followed by `table = g` that loads `g` before the copy: write `if (g == 0) return 0; table = g;` (sub_0807309C).

Added 2026-10-01 (sub_0806E060):
- **`muls` by a register constant that gets rematerialized (`movs r5,#0xC0; lsls r5,#1` repeated)** = a function-scope local set once at the top (`s32 radius = 0x180;`). A literal gets synth_mult'd into shifts. A block-scoped local keeps a hard reg. Because the top-level local lives a long time, it has low priority, so it spills and reload rebuilds it from REG_EQUIV.
- **Variable reuse matters a lot.** Retail reused locals: the midpoint was written back into `x`, the final result was assigned to `x` before both `out[]` stores, and `next -= 0x80` reused the heading variable. Using fresh temps for each step raised register pressure and moved the global regs. A fast sweep with `itertools.product` over these source shapes (difflib ratio against an objdump of the retail bytes, ~0.1s each) found the match in a few minutes.
- `ldrh` in both branches followed by a single `lsls/lsrs #24` after the join means an s16/u16 variable used as `(u8)v`. A `u8` variable narrows the load to `ldrb`.
- Other Claude sessions may run `make` in this repo at the same time. A race leaves 0xFF-filled 4 KB pages in the .gba and gives a false `make compare` FAILED. Run `make -B compare` before you treat it as real.

Added 2026-10-01 (sub_0804BD38 + sub_0804C8BC matched; both had been parked for several sessions):
- **Retail reloading a global address at every use (`ldr rX,=sym` each time) inside a loop** usually means the address *was* hoisted, lost global alloc and was **rematerialized by reload** from its REG_EQUIV. Don't fake it with alias symbols (`gData_X_A/_B`). A local `s16 *top = &gData_X;` set before the loop gets REG_EQUIV, so its live length doubles and it loses the register cleanly.
- Reload picks spill regs **round-robin**, so the scratch regs further down depend on how many reloads came earlier. A table base that retail loads *after* the index (`labels = gData_T;` local, spilled and rematerialized) adds a reload and shifts every later scratch reg by one.
- Pass-1 vs pass-2 loop hoisting shows in the pre-loop order. A constant (e.g. 0) whose init comes *after* the giv inits was hoisted by the second loop pass. That happens when an earlier pass-1 move lowered `threshold` by 3 (in BD38 an in-loop `labels = gData_T;` did that).
- **combine_givs has a bug** (the second penalty loop indexes `can_combine[m*n + j]` with j as both a sort position and an array index), so which identical giv becomes the representative depends on list positions. That controls where the increment goes (rep = first-discovered giv means its increment comes last). Semantically equal rewrites of *other* givs move it: `(u16)(2 * i + 7)` / `(u16)((i + 4) * 2)` instead of `i * 2 + 7/8`, or `((i << 4) + 0x38) << 8` instead of `(i * 16 + 0x38) << 8`.
- Workflow that worked: a debug compiler copy of ~/Github/agbcc/gcc in scratch with env hooks (GIVREP=uid:+N to bias combine stats, FORCEGIV=uid / FORCEUSER to force reduction, REFADJ=regno:+N to adjust allocno refs). First prove "only knobs X and Y differ", then sweep natural source forms with the real compiler (sweep.py with an @{a|b}@ template, about 40 variants/s on 8 cores).
- A short-lived block-local pseudo landing in a callee-saved reg (r4) can't come from local-alloc, which picks the lowest free reg and has no r4 suggestion source. It has to be a global allocno whose r0..r3 are excluded by conflicts. Debug hooks in the scratch agbcc copy (worth rebuilding: `make old -j1` for old_agbcc): FORCEHARD=regno:hard (override before reload), NOLOCAL=regno,..., GADBG=1 (find_reg sets), RLDBG=1 (reload order/live sets). sub_08035624's open problem is in its notes.
- **Redundant store inside the `if` = retail's callee-saved address reg** (sub_08035624, solved 2026-10-01 after 7 sessions): `p->key = v; if (p->list) { p->key = v; Resort(p->list, v); }`. The second store keeps the key address live past the list load, so it becomes a global allocno that conflicts with r0..r3 (gets r4), and reload_cse_noop_set_p deletes the store afterwards, leaving no code. Same reload_cse rule also deletes a re-load of a value a reg already holds. Short-lived address in r4 with no visible later use -> try a duplicated store/load. Do-while(0) wrappers break it (loop labels reset reload_cse).
- Global-alloc order fix: an `s8` param instead of `s32` + `(s8)` cast in the body removed one ref from another pseudo's competition (REFADJ `25:-1` showed it first). Check caller types before widening params.

Added 2026-11-12 (round 6, small near-misses; sub_080E2CFC, sub_080ED030, sub_080DD78C, sub_080A5D10, sub_08059E90, sub_080BEBA0, sub_080E1FF0, sub_080B21F4 matched):
- **Zero (or any shared constant) materialised BEFORE the first halfword store, retail has it after:** a store to a `u16` *struct member* (`e[0].unk6 = b`) expands as a bit-field insert `(old & 0) | v` on agbcc; the `& 0` constant is CSE-shared with the later `= 0` stores and hoisted to the first store. Stores through a plain array/pointer index (`u16 (*e)[4]; e[0][3] = b;`) do not, so the `movs r0,#0` lands after the first `strh` (sub_080E2CFC, 40/40).
- **Retail reloads a pointer slot before every access although nothing stores to it (`ldr r1,[r3]` twice per iteration):** the slot is volatile. `u16 * volatile unk00;` in the record struct reproduces it; `vu16 *`/`volatile` on the target does not (sub_080ED030).
- **Dead `lsrs`/`lsls` result left in r0 right before a `ldr r0,=table; bx lr`:** the source had a `switch` on the extracted value whose cases all return the same table. Keep the (identical) cases in full under old_agbcc; also write the earlier `f == A || f == B` test as `switch (f) { case A: return X; case B: return X; }` to get two `cmp/beq` instead of the `subs; cmp #1; bhi` range test (sub_080DD78C).
- **`ldrh; lsls #19; cmp #0` / `lsls #19; lsrs #19` field read:** a bit-field member gives an and-mask (`ldr r5,=0x1FFF; ands`). Use a plain `u16` member and write `(p->h << 19) != 0` and `(((u32)p->h << 19) >> 19) == key` (the `u32` cast gives `lsrs` instead of `asrs`). The same function needed three pointer locals (`b = tbl; p = b; q = p;` and `p++; q++` in the loop) to get `adds r1,r5,#0; adds r2,r1,#0` (sub_08059E90).
- **`movs #9; negs; ldrb; ands; movs #17; negs; ands; strb` (two chained `&= ~bit` on one byte, constants kept as -9/-17):** `m = p->f & -9; m &= -17; p->f = m;` with `s32 m` (a literal `p->f &= ~8` folds to 0xF7). Init the loop counter before the pointer local (`i = 0; q = ...;`) to keep `movs r4,#0` ahead of the address (sub_080A5D10).
- **Pointer params that retail copies into typed locals at entry:** keep the header prototype `void *`/`const void *` and cast into `u8 *a = a0;` locals; matched on the first try (sub_080E1FF0).
- **Narrow `u16 idx = (x - i + 16) % 16`** (`u16` result of a signed modulo) reproduced the `lsls #16; lsrs #16` after the asr/lsl modulo sequence (sub_080B21F4, sibling of FindNext...).
- **Loop `for (col = 11; col >= 0; col--)` vs `for (col = 0; col <= 11; col++)`** changes where the `movs r4,#11` lands relative to the outer `row + 1` copy; try the other direction when the only diff is the order of two preheader `movs` (sub_080BEBA0). A `u16 x; x = x % 0xD8; v = x; x++;` chain gives the two separate `lsls/lsrs` narrowings.
- Tests of several bit-field members in one `&&` chain are merged by the front end into one mask compare; assign each field to its own local (`y = rec->f.b;`) in nested `if`s to keep separate tests (`lsls #27; cmp #0; bge` is the 1-bit field read plus `!= 0`).

Added 2026-11-12 (round 7, S5; sub_080D9248, sub_0801F884, sub_080269D0, sub_0807B22C, sub_0807FC28, sub_080CF620, sub_0806E534 matched):
- **Try `old_agbcc` first on every old draft.** sub_080D9248 sat at 98/108 under agbcc; the same source is 108/108 under old_agbcc (the `movs r0,#1` mask before the `ldrb` is an old_agbcc-only schedule).
- **`x == 0x18B8` against a table element that retail compares as `ldr r1,=0x18B8` right before the `cmp`:** write `table[..] - 0x18B8 != 0` (sub_0806E534). The `==` form hoists the constant into a callee-saved reg out of the loop.
- **Table base `ldr` before the index add (`ldr r2,=tbl; adds r1,r4,r1`) with the `+4` half still folded into a separate `adds r2,#4`:** keep a `const T *tbl = gData_X;` local used ONLY for the first read (`lo = tbl[i].unk0`), and read the second half through the symbol (`((const T *)&gData_X[0].unk4)[i].unk0`). Using `tbl` for both folds the `+4` into `ldrh [r0,#4]`; naming no local puts the `adds` (b + off) after the multiply. Also `idx = b + off;` as an explicit local, `a * 15 + idx`, and `do { if (b > 10) off = 0; } while (0)` (sub_0807B22C / sub_0807FC28, 68/68 and 110/110).
- **A struct of size < 8 read through bitfields compiles to an SImode `ldr` of the whole struct, a bigger struct (>= 8 bytes of members/pad) gives `ldrb`.** sub_080C38E4 (parked at 107/120): enlarging `struct Unk02019D50` with `u8 pad[6]` moved it from 79 to 107; the rest is r4/r5 swap of the dst pointer and the `1` mask.
- **A switch whose bodies end in different calls but whose default is identical to an earlier `return f(a)` gets cross-jumped** when the default arm is last; `switch (f) { case 0x15: case 0x16: ... }` inside `if (f <= 0x16)` gives retail's separate `cmp #0x16 / cmp #0x15` pair instead of the range test (sub_080B5C7C parked at 109/112: only the order of the final three call blocks differs).

Added 2026-11-13 (parallel worker rounds, ~90 matches). Every idiom below was re-checked against the landed source (`python3 tools/decomp/groups.py where <fn>`, then read `build/split/<Name>.c`); names in parentheses are the worked examples.
- **Which compiler first:** `/* match-compiler: old_agbcc */` on line 1 was decisive for about half of the matches. Try both before touching the source shape.
- **Record address with the base added LAST** (retail `idx*0x50 + bank*0x2B08`, then `+ gData_02022250`): `bank[b].rec[i]` puts the base first. Compute the offset into a `u32 off` first and add the base at the end: `u8 *base = (u8 *)&gData_02022250; mask = 0x7F; off = (arg1 & mask) * sizeof(struct Unk02022250Rec); off += ((arg1 & 0x80) >> 7) * sizeof(gData_02022250.bank[0]); p = (struct Unk02022250Rec *)(base + off);` (sub_0802A460 = IsUnk02022250EntryReady). The `(u32)&gData_02022250 + off` form works too (sub_0802D130 = HasUnk02022250ListCode).
  - **Prefer the style-compliant form first:** write each access as a direct member lvalue, with no `&` and no `rec` pointer local: `gData_02022250.bank[(a & 0x80) >> 7].rec[a & 0x7F].unk30.f.unk30_12 = 0x80;`. agbcc then sums `lo*0x50 + hi*0x2B08` first and adds the base last, which is retail order, and CSE reuses the address for later uses in the same basic block (not across a join, so keep the uses in one block, e.g. nest `if (kind == 5 || kind == 10) { ... }` rather than early-return). This matched sub_0807380C (= UpdateUnk02022250SlotAttrs) without any offset cast. Only fall back to the offset form above when the direct-member form has been tried and fails.
- **Keep 0x7F in a register:** `m = 0x7F; m &= base->bank[..].rec[..].unk30.f.unk30_12;` with `struct Unk02022250 *base = &gData_02022250;` (sub_0802A1B8 = IsUnk02022250RecordActive). Repeat the whole `base->bank[(arg1 & 0x80) >> 7].rec[arg1 & 0x7F]` expression for each later field instead of caching a record pointer when retail recomputes it.
- **Local overlay struct on a RAM global** when the header struct lacks the view: `struct LRec { u8 pad0[0x24]; u16 unk24_id:15; ... s8 f4:1; }` cast over `(u32)&gData_02022250 + off`. A signed 1-bit member tested `rec->f4 >= 0` gives `lsls #27; cmp #0; bge`; the header's unsigned bit gives `ands #0x10` (sub_0802D130).
- **`(long long)` cast on one use of a repeated bit-field read** keeps it in its own pseudo: `slot = &gData_0200BBB0.slots[(long long)gData_0200BBB0.unkE188.bits.slot];` (RefreshUnk0200BBB0Slot). Sweep which of the uses gets the cast.
- **Constant kept in a local so the compare immediate survives:** `one = 1; if (type < one) {} else {...}` keeps `cmp #1; blt` where the literal folds to `cmp #0; ble` (sub_08003004 = AppendEntrySprites).
- **Region test** `(gData_080000AE >> 8) ^ 0x4A` turned into 0/1: `(0 - ((hi = gData_080000AE >> 8) ^ 0x4A)) >> 31` (DrawCodedTextRow).
- **`do { if (b > 10) { off = 0; } } while (0);`** was load-bearing for register order in sub_0807B22C (GetUnk097D6530Pair); a `const T *tbl = gData_X;` local used for the first read only keeps retail's base-before-index load.
- **Pointer to an UNMATCHED function** must be written `(u32)sub_X + 1` (SetupTimer2Irq, ResetUnk0200BBB0State). Gap labels are untyped, so a plain function-pointer cast does not set the Thumb bit.
- **Index forms instead of pointer increments** (`tbl[i]`, `p[col]; p += 0x20;`) fix register allocation in loops; the same goes for writing `p[CONST + i]` to get retail's pointer-IV order.
- **A match that needs `goto` labels does not count** (report it, do not integrate).
- **Do-while(0) wrapper + redundant re-read, both load-bearing** (sub_080A16D4 and sibling sub_080A15E4, found by the permuter, hand-cleaned): a draft with the straight-line body was 139/140, failing only on retail `lsls r0,r0,#16` vs ours `lsls r0,r1,#16` (the `(s16)p->unk26 == 0` test at the end). It matches with `do { if ((s16)v < 0) { w = 0; } p->unk26 = w; d = SwiDiv(...); e = SwiDiv(...); } while (0);` around the middle AND a `v = p->unk26; if ((s16)v == 0)` re-read at the end. Either piece alone stays 139/140; a plain `{ }` block instead of the do-while also fails. Only the register-address macros (REG_WIN0H ...) and the `new_var` temp were pure junk.

### Open problems (not solved as of 2026-11-13)
1. Retail `ands rMask, rVal` versus `mov r0,rMask; and r0,rVal` operand order for 0x7F/0x80 masks on gData_02022250 records (sub_0802C788, sub_0802BA8C, sub_0802A670, sub_0802A540, sub_0802AABC, sub_080019CC, ...) is not reproduced by any source form tried.
2. A pointer to an unmatched function needs `(u32)sub_X + 1`, and such a C reference cannot be integrated until that function itself is matched.
3. `matched_rescore.py` scores functions that live in group files (src/text.c, ...) against the whole group file and reports false non-matches. Score them from the `build/split/` view instead.
4. Near misses the permuter could not finish (budget 300 s each): sub_08002DAC (107/108, retail copies the loop counter `adds r4,r0,#1 ... adds r0,r4,#0; cmp r0,#1` where we compare r4 directly; do-while/while/temp variants do not move it), sub_0809CCD4 (122/124, retail `cmp #0; beq; cmp #1; bgt` for `case 0: case 1:` where we emit `blt`; `case 1: case 0:` ordering and if-chains do not help), sub_08098784 (126/128, `adds r0,r0,r1; subs r5,r0,r2` vs our r5-first add).
5. **sub_803FC24 / sub_803FC64 (ygodm8, parked 2026-12-27 after ~600 variants):** fields draft differs only in guard-operand registers (retail guard loads into r1/r2 + `cmp r1,r2`; ours r0/r1 + `cmp r0,r1`, FC24 also 6 bytes oversize from the extra `adds`). RTL dumps (`-dl -dg`): the guard's left operand is a block-0-local quantity in local-alloc with no overlapping quantity assigned r0 at its interval, so it lands in r0. In the matched siblings sub_803FA08/sub_803FA4C the two guards make those pseudos cross-block (global-alloc r2/r1); FC24/FC64 retail have a single guard cmp, so that mechanism is unavailable, and the two-guard source emits two cmps (72b). All-locals form gets guard regs right (r1/r2, base r3, life r4) but flips the head (`ldr r1/movs r0` vs retail `ldr r0/movs r1`), moves the life load before the guard branch, and drops the inner defense reload. Next step if revisited: debug-agbcc local-alloc trace for block 0 (sugg/prio pass) to find what quantity retail had assigned r0 there.

Added 2026-11-13 (near-miss second pass + compiler study):
- **Why `ands rVal, rMask` cannot be flipped by spelling (open problem 1):** cse.c `fold_rtx` ("place a constant integer as the second operand") swaps a commutative op whenever one operand is a REG that cse knows holds a constant set earlier in the same extended basic block (EBBs only end at a CODE_LABEL). So `m & v`, `v & m`, `t = m; t &= v` all become `(and v m)`. `m = 0x7F; m &= field;` still gets the in-place `ands rM, rV` (sub_0802A1B8). Retail's copy form `adds r1,rM,#0; ands r1,rV` means the mask was NOT const-known to cse at that insn (a label between the mask set and its use, or an opaque mask). No natural source form found yet; a debug agbcc that skips the swap would confirm it.
- **Range test `cmp #0; beq; cmp #1; bgt`:** `one = 1; if (x == 0 || x <= one)`. A switch or a literal `<= 1` folds to one compare (sub_0809CCD4). Same idea: `lim = 0x54; if (v < lim)` keeps `cmp #0x54; bcs`.
- **Address-sum association:** build it in one expression with the constant first (`off = 0x200 - a + (row << 5);`, sub_08098784), or in two steps `q = base; q = (T *)((u32)q + off);` with `off` computed first and the low component (`col = a & 3`) before the high one (sub_080EA8BC). Split multiply and add (`x = v / 8 * 0x10; x += 2;`, sub_080034FC).
- **Loop register roles swapped:** try `for (i = 0; i < cnt; i++)` with the offset recomputed from `i` (giv) instead of a hand-written down-counter (sub_0809451C); store through `p[j]` with a separate `row = p + 0x20; ... p = row;` instead of `*p++` (sub_08089850).
- **Byte extraction:** `fill = (u32)(e << 24) >> 24;` matched where `(u8)e` / `e & 0xFF` changed which pseudo was spilled (sub_08002254).
- **Permuter finds worth trying by hand first:** wrap the middle of the function in `do { ... } while (0)` and re-read a field before the final compare (sub_080A16D4/sub_080A15E4, sub_0807D208); hoist a constant into a local assigned before an `if` (`flag = 0x40; if (...) {...} g->x |= flag;`, sub_080D9114).
- **Still open:** signed up-counting loop that retail does not reverse (sub_0806DFE8); delayed `lsr` of a bitfield extract (`lsl; <address insns>; lsr`, sub_080B0488/sub_080B0234); cross-jump merging two identical call blocks (sub_080B5C7C).

Added 2026-11-13 (answer to open problem 1: which operand becomes the `and` destination; verified with an instrumented cse.c):
1. After tree fold / expand_binop / cse `fold_rtx`, the RTL is essentially always `(and V M)` (a literal or const-known mask is moved second). The cse swap alone is rarely decisive.
2. regmove ties DEST to op1 first, op2 second, and SKIPS any operand that is not a plain REG. If V dies in the block, dest := V (`ands rV, rM`, our usual output).
3. A narrow-mode AND (QImode/HImode) on a narrow TEMPORARY — a direct u8/u16 memory read, a bitfield test merged by fold_truthop, `(u8)` of a non-promoted value — makes V a paradoxical `(subreg:SI (reg:QI t))`. regmove skips it, so: mask dies -> in-place `movs rM,#K; ands rM,rV`; mask lives -> copy form `adds rD,rM,#0; ands rD,rV`. A u8 LOCAL does not work (locals are promoted SImode REGs): apply the mask to the memory/bitfield expression inline (`0x7F & list[i]`, sub_08033BE0; bitfield tests on a hardware-register overlay, sub_080DDEE0).
4. `param &= K` on a parameter moves the dest onto the fresh mask register; write `(param & K)` inside a new expression to keep the param register in place (sub_080BD394).
5. `m = K; m &= v;` gives in-place `ands rM,rV` (sub_0802A1B8).
6. Small literal masks (< 256) are shared by cse only within one block; across a branch the mask must be a variable. Constants >= 256 are always shared.
7. `static inline` IS inlined at -O2 by both compilers (plain `static` is not).
- Still unmatched in this family: sub_080019CC (`movs r2,#1` emitted before the load instead of after), sub_0802C788 / sub_0802A670 (only a register swap from global-alloc priority left), sub_0802BA8C, sub_0802CCD4, sub_08009EE8.

Added 2026-11-13 (mechanisms behind the other open patterns; verified with RTL dumps):
- **A. Delayed `lsr` of a bitfield extract (`lsl; <other insns>; lsr`):** combine merges the extract's final `lsr` into the last narrowing copy that uses it. So the lsr moves to the use site when the value is narrowed there: the source bitfield's container (u16/u32) is wider than the destination's (u8 field), or there is an explicit `(u8)`/`(u16)` cast in the compare. The read must feed the store/compare directly, with no temporary. Fix by declaring the source overlay with a u16 container (`u16 unk0_0:8; u16 unk1_0:1; u16 unk1_1:5; u16 unk1_6:2;`) and assigning field-to-field (sub_080B0488, sub_080B0234); `if ((u8)fa == (u8)fb)` (sub_08085D34); `(u8)` of a 14-bit field in a u16 container gives `ldrb rX; lsls r0,rX` (sub_080860B8).
- **B. Loop reversal:** loop.c `check_dbra_loop` reverses a counter whenever the biv is used only for counting and the only exit is the fall-through. A redundant `if (i > 4) { break; }` at the top of a do-while body blocks it and is deleted later by jump threading (sub_0806DFE8). Conversely, writing a down-counter as `for (n = 0; n < N; n++)` lets loop.c reverse it and puts `movs rN,#N` last in the preheader.
- **C. Cross-jumping / block layout:** `return f(x);` emits a `(use r0)` after the call; `rec = f(x); break; ... return rec;` does not. jump2 `find_cross_jump` stops at the first mismatch, so mixing the two forms keeps identical call blocks apart (sub_080B5C7C: first switch `return f(id)`, second switch `rec = f(id); break;`); use the same form in every arm to get sharing. Jumps are processed forwards, so the earlier copy is redirected to the later one.
- **D. Copies retail kept:** a user variable stays cse's canonical register only if it is used after a CODE_LABEL beyond the other register's last use — `if (idx == -1) { i = 0; } else { ...loops... } return i;` keeps `adds r0,r4,#0; cmp r0,#1`, an early `return 0` loses it (sub_08002DAC). Global-alloc ties and spill stack slots follow pseudo number = declaration order, parameters first: a narrowed parameter (`u16 c` in the prototype, used directly) and a local copy (`pal = c`) get swapped slots (sub_08002138). Reusing one local for two roles (`ret` for the product, then for a constant) makes it a global allocno with the later role's register (sub_080F14D4; also `*(tbl + c)` vs `tbl[c]` differ in operand order). An unexpected register on a load next to a call often means the value is an extra call argument (sub_080D16F0: `_080D2574(i, v)`).
- **E. Not really constant folding:** `subs r1,#4` after `ldr r1,=0x70C4` is postreload `reload_cse_move2add` and depends on which hard register is free, i.e. on allocation, not on source folding (sub_080B6190 has it, sub_080B88E8 does not). `(x + 1) & 1` -> `eor #1` is combine's nonzero_bits; `(u8)(bit + 1) & 1` blocks it. A multiply in its own statement keeps `muls` then `lsl` instead of one synthesised constant (sub_080D4EE4).
- **Store-then-reload of a byte:** store the field inside each branch (`self->unk0C = ...` in all three arms); cross-jumping merges the stores and the later test re-reads memory (sub_080E4784).
- **Still open:** single-use zero-extending load merged into its user so a `movs` lands above the `ldrh` (sub_0808C178); backward cross-jump direction (sub_08008BB4); goto-free binary search with three exits to a shared tail (sub_080B5B64); cse reusing a register known == 1 after `cmp #1` where retail emits a fresh `movs` (sub_080A0408).

Added 2026-11-13 (refinements from applying the mechanisms across the parked near-misses):
- **Narrow temp via a packed 1-byte struct:** `struct F { u8 v; } __attribute__((packed)) f; f = rec->flags; m = 1; if ((f.v & m) == 0) return 0; return (f.v >> 1) & m;` — the struct lives in a QImode pseudo, the `ldrb` cannot be combined into the `and`, and you get the mask-copy form with the load emitted before the mask set (sub_080019CC). Without `packed` the struct is SImode and it fails; a packed u16 struct goes to the stack.
- **`(u8)id & 0x80`** on a live u16/u32 value gives the copy `adds r0,rId,#0; ands r0,rMask` (sub_080816A8). `(u8)m & (u8)field` on a u32:8 bitfield gives the narrow and, but combine shortens the `lsl; lsr` extract unless the shifted value is shared with another use.
- **`m = K; m &= field;` placement:** put `m = 0x80` after the record-index term of the address (`off = (id & 0x7F) * 0x50; m = 0x80; off += ((s32)(id & m) >> 7) * 0x2B08; m &= rec->field;`, sub_08018850). `(id & 0x80) >> 7` compiles to `asrs` when `id` is s32 — retail `asrs #7` means a signed id.
- **Allocation priority:** a pseudo set once to a constant gets its live length doubled (`update_equiv_regs`), lowering its global-alloc priority; ties break by pseudo number, i.e. declaration order. Moving one declaration to the top fixed two swapped loop registers (sub_08083480: `s32 j;` first). Splitting one logical local into two (`d` for block 1, `e` for block 2) reproduces retail using two registers (sub_080ED3CC).
- **Loop counter kept as copy:** `for (i = 0; i <= N; i = k) { k = i + 1; ... }` gives `adds rK,rI,#1` at the top plus a later copy back.
- **Narrowed param feeding a shift:** `u8 c` with `pal = c << 4;` assigned just before the loop merges the entry `lsrs` into a delayed `lsrs #20`; passing a value through a `u8 t` local to a u8 argument separates the `orrs` from the narrowing (sub_0808F314).
- **Twins:** when one of two near-identical functions matches, port its exact shape including param types (sub_0807D184 from sub_0807FBA0: `s32 side, s32 step`, `n = step;` placed after the `cnt` computation).
- **Order hints:** `a + b` vs `b + a` on two address sums flips which pool word / `ldr` comes first; `p = base; p += arg;` as two statements stops `p + K` folding into its own pool constant; `p6 = base + i;` in the loop body (a giv) instead of `p6++` moves the preheader `ldr`; evaluating a masked flag test into a local before `r = CONST` moves the `movs` below the load.
- **Still open (most remaining near-misses):** two values whose registers are swapped by global-alloc priority with identical refs/live length (sub_080D4EE4, sub_080D6688, sub_080AF4E8, sub_080EF164, sub_080AA198, sub_08088760, sub_080B96E8); retail keeping a full `lsl 12; lsr 24` extract while still tying the `and` destination to the mask (sub_0802BA8C, sub_0802AABC, sub_08019718, sub_0802A670, first test of sub_0802CCD4 / sub_0802A540); a loop that must stay un-reversed AND un-strength-reduced (sub_0809AAB4, loop 2 of sub_080D7190); block layout with a shared `return` placed early and reached by backward jumps (sub_0802A108, sub_080AB5D0, sub_08008BB4).

Added 2026-11-13 (SOLVED: full bitfield extract kept AND the `and` destination is the mask register):
- **Symptom:** retail `lsls r0,#12; lsrs r0,#24` (full SI extract of `rec->unk30.f.unk30_12`) followed by in-place `ands rMask,r0` or the copy form `adds r1,rMask,#0; ands r1,r0`; ours ties the result to the value (`ands r0,rMask`), or shortens the extract when narrow casts are used.
- **Mechanism (verified with instrumented regmove.c / global.c):** regmove's backward and forward scans stop at a CODE_LABEL, a JUMP or a `NOTE_INSN_LOOP_BEG/END`. An empty `do { } while (0)` emits only loop notes, so it stops regmove tying the AND result to the extracted value, keeps the full SI extract (combine has nothing to shorten), and cuts cse's block so the mask's `movs #K` counts as set in another block (`reg_is_remote_constant_p`). regmove then copies mask -> result; if the mask dies at the AND the copy is coalesced (`ands rM,rV`), if it lives on you get `adds rD,rM,#0; ands rD,rV`.
- **Recipe:**
  1. Keep the mask in a variable that is also used for the index: `m = 0x7F; off = (id & m) * 0x50; ...`.
  2. Read the bitfield into a plain local inside an empty loop, then AND outside it: `do { v = rec->unk30.f.unk30_12; } while (0); kind = m & v;` (`v = F; do { } while (0);` or `for (;;) { v = F; break; }` work the same; `m & v` vs `v & m` does not matter).
  3. If the AND result is consumed in the same block (e.g. `(u16)t >> 7` passed straight to a call), wrap the AND too: `do { t = m & v; } while (0);` (sub_08019718).
  4. Use a separate result variable (`kind`, `t`, `sw`); do not write `m &= v` when the mask has an earlier use.
  5. Declaration order is irrelevant here.
- **Examples:** sub_0802A670, sub_0802AABC, sub_08019718. About 100 unmatched functions show `ands rMask,rV` after a 12/24 extract — try this first on any gData_02022250 record function.
- **Still open in this family:** when a second extract of the same field follows, GCSE reuses the first `lsr` where retail recomputes it (sub_0802CCD4, sub_0802A540); a switch value landing in r2 instead of r1 because a lower-priority allocno prefers r1 (sub_0802BA8C).
- **Shared `return K` blocks (pattern 4, NOT solved):** jump1 merges all identical `return K` blocks into one copy (the `(use r0)` gives a 2-insn match; the jumping copy is deleted), and jump2 redirects a conditional jump around `r0=K; b end` to any identical copy and deletes the local one. Retail's early surviving copy therefore means the later copies never existed as separate blocks at jump time. `||`/`&&`, inversions, result variables, do/for wrappers and arm reordering did not reproduce it (sub_0802A108, sub_080AB5D0, sub_08008BB4).

Added 2026-11-13 (SOLVED in most cases: two values in swapped registers; loops that must stay un-reversed and un-reduced). Tools: `tools/decomp/agbcc-debug/`.
**Swapped registers — decision procedure**
1. Dump `-dl -dg -df` and list the global order (`pri.py`): priority = `(int)(floor_log2(refs) * refs / live_length * 10000)`, ties go to the lower pseudo number.
2. refs / live length are counted in flow, BEFORE combine, so insns combine later deletes still count. A pseudo whose first set (in insn order) has a constant `REG_EQUAL` — loop counters, `p = &sym`, reversed counters — has its live length DOUBLED.
3. Block-local values (`.lreg` ";; Register N in M") are placed by local-alloc first: priority = refs / (death - birth); an in-place `adds rX,#k` ties two pseudos into one qty and sums their refs. Fix by changing locality (literal instead of a variable, or one variable per branch).
4. If both are global, compute the live-length / ref delta that flips the order, then apply exactly that:
   - +1/+2 live insns on the longer-lived one: a no-op narrowing cast inside its range (`code = (u16)t;`, sub_080ADE9C);
   - split a statement in two (`row = bits + 1; row = (u8)row & 1;`, sub_080D4EE4);
   - -2 per loop-body insn: a `u32` temp instead of `u16` (drops a zero_extend pair before flow; shortening the body helps a doubled counter twice as fast, sub_080D4EE4);
   - shorten a variable by assigning it after preceding calls (`flag = arg2;` after the setup calls, sub_0809AAB4).
5. A large gap means the wrong KIND of pseudo:
   - constants stored to IO registers: write literals so cse makes per-mode constant pseudos, not `one = 1; zero = 0;` locals (sub_080AF4E8);
   - IO pointers: use `REG_xxx` / `REG_ADDR_xxx` so cse derives related addresses as separate qtys (sub_080EF164);
   - a second row / array: index from the primary pointer (`p8[0x20]`, `p8[0x21]`, `p8 += 0x40`) so it becomes a loop.c DEST_ADDR giv; u16 fields of a VRAM row STRUCT expand as bitfield inserts with a hoisted 0 constant that lengthens neighbours — use `u16 *` (sub_08088760);
   - reading a global inside a loop through its absolute expression (not a pre-loop pointer) gives a fresh hoisted copy and frees the pre-loop pointer to be block-local (sub_080AA198, 98.6%).
- Unsolved examples: sub_080B96E8 (dst must not be doubled), sub_080D6688 (gap too large), sub_08009EE8 (exact tie between two params; needs +1 ref on one without moving code), sub_0802C788.
**Loop kept up-counting AND recomputing `(i << k) + ...` each iteration**
1. `-dL` shows "giv at N reduced" / "Reversed loop". Only multi-insn linear chains (shift plus add/sub of invariants) are worth reducing; a lone `i << k` (benefit 0) is not.
2. Build the value in a user variable assigned more than once in the loop — `x = i << 5; x -= arg0; x += 0x238; f(x | y, ...);` — a multiply-set pseudo is never a giv, so nothing is reduced, and `i` is used in the body, so the loop is not reversed (sub_0809AAB4). Alternative (matched twin sub_0809AB18): `k = CONST;` inside the loop, added as a separate term.
3. Constants inside a loop with a call stay rematerialised.
4. loop.c emits a reversed counter's init LAST in the preheader (after a PRE-hoisted `row + 1`): write `for (c = 0; c < N; c++)` to get `movs rC,#N-1` after `adds rRow,#1`, an explicit down-counter to get it before (sub_080D7190).
- A function pointer to a function that has since been matched must drop the `+ 1` (it is a typed Thumb symbol now).

- **Replacing gotos copied from retail control flow:** when retail checks a condition before a loop *and again* at the loop bottom (looks like a peeled first iteration), with `beq` jumps into shared "set idx / check idx" tails, write one `for (;;)` whose body runs the checks in source order, each with `idx = x; break;`, and one exit `if (idx >= 0) return table + idx; return NULL;`. agbcc rotates the loop and jump-threads the constant first-iteration cases (e.g. `lo == 0` makes `idx >= 0` known true) on its own. `sub_080B5B64` matched this way after a goto-based draft had been parked.

- **`ldrh; ands #3; orrs (x << 2); strh` with no mask on x = a u16 bitfield store**, not a union with manual masking. Declare `u16 lo:2; u16 hi:14;` and write `p->hi = x;`. agbcc drops the 14-bit mask because `strh` truncates anyway, and the register/zero scheduling around it then matches (`sub_08000B14`, stuck at 161/166 with the union form).

- **`(s64)` on the `gData_0200BBB0.unkE188.bits.slot` index stops a cross-access CSE.** In the 0x70C4-stride slot functions, retail recomputes `slot * 0x70C4` per access where plain C lets agbcc share one product. Writing `gData_0200BBB0.slots[(s64)gData_0200BBB0.unkE188.bits.slot]` at the right sites, often only the first one, reproduces retail. Matched this way: sub_080B9B90, sub_080B5014 and sub_080B6190; sub_080B3314 went from a size mismatch to same-size.
- **Always test both compilers.** A parked draft (sub_080A58C0) was already byte-exact under `old_agbcc` but had only ever been compiled with `agbcc`.

- **The `gData_02022250` bank card count `unk1B_7 | ((unk1C & 0x3F) << 1)`.** When retail reads bit 7 of byte 0x1B *first* and ORs it as the second operand (`orrs r0,r1` order), write the read order explicitly with a comma expression and two `u32` locals:
  `(s32)((bit = bank.hdr.unk1B_7), (((0x3F & (c = bank.hdr.unk1C.unk1C)) << 1) | bit))`.
  Plain `unk1B_7 | ((0x3F & unk1C) << 1)` scores 258/262 with the operands swapped. Matched this way: sub_08059EDC and sub_0804FFC0.

- **Jump-threaded `||` flag.** If retail's `bne` after the first compare skips straight past the second compare into the taken block (rather than landing on `movs r0,#1`), write the flag as an explicit if/else-if chain:
  `diff = 0; if (a != x) diff = 1; else if (b != y) diff = 1; if (diff) {...}`.
  `diff = a != x || b != y;` comes out 1 byte short of that threading (sub_080A8A88).
- **Switch emitted as `blt`/`bgt` compare tree with an unsigned `bhi` guard before it:** the guard local is `u32` (`kind <= 0x14` → `bhi`) and the switch value a separate `s32` local (signed `blt`/`bgt`); source case order `case 2: case 3:` before `case 1:` fixed block layout (sub_080AF788).
- **Loop over a product bound that retail re-evaluates each pass with a `t = nt` step:** `for (t = 0; t < w * h; t = nt) { src = base + t * 64; nt = t + 1; ... }` with width read first; `dst++` before `src += 4` in the inner loop (sub_080E0BAC, clone of sub_080E0FC8).
- **`ands rMask, rField` (dest = register already holding the CSE'd 0x7F) before `cmp #0x0D`:** assign a base pointer local first, then a mask local, and reuse the mask for the index: `g = &gData_02022250; m = 0x7F; m &= g->bank[(u16)(b & 0x80) >> 7].rec[b & m].unk30.f.unk30_12; if (m == 0x0D ...)`. Putting `m = 0x7F` before `g = ...` swaps the `ldr`/`movs` order (sub_080855A8).
- **Retail has ONE `__modsi3` call for a mode-dependent divisor:** compute the divisor with a nested ternary inside a single `%` and keep the result in a `u32` temp: `q = (u16)(a % (mode != 2 ? (mode == 6 ? 9 : 14) : 7)); t = q;` (sub_080AF278, overlay copied from sub_080AF39C).
- **Retail jumps from one guard straight into a later `if (flag)` body:** no goto needed. Set the flag in an if/else-if chain under the outer guard: `if (kind >= (lo = 3)) { if (kind <= 7) flag = 1; else if (kind == 8 && !x) flag = 1; } if (flag) {...}`. jump threading produces the direct branch; the `(lo = 3)` inline assignment keeps `cmp #3; blt` instead of `cmp #2; ble` (sub_08025538).
- **Count-down `k = 15; do {} while (--k >= 0)` vs count-up:** when the matched sibling uses `for (k = 0; k < 16; k++)`, so does the clone; the count-down form moved `movs r6,#15` ahead of a literal-pool load (sub_080E0A84, sibling of sub_080E0FC8/sub_080E0BAC).
- **Callee returns u16 by definition but retail tests the full r0:** keep the true prototype in the header and cast at the call site, `((u32 (*)(void))sub_080A84E8)()` (sub_080A985C).
- **Retail returns garbage r0 on an early exit of a non-void function:** a bare `return;` reproduces it (r0 keeps the last loaded value). Guard it: `#ifdef BUGFIX return 0; #else return; #endif` (sub_08000C7C).
- **Switch cases that each `return 1;` instead of `break`** are load-bearing for block layout (sub_080738B4). A two-bank overlay `struct { ... bank[2]; }` indexed `->bank[side]` beat a one-bank overlay by 6 bytes.
- **Confirmed here (sub_08075E6C, 418->420):** after ~60 natural forms failed to flip `adds r0,rBase,rIdx` to retail `adds r0,rIdx,rBase` in a byte-array loop, `u32 qb = (u32)&arr[11]; id = *(u8 *)(j + qb);` matched. Use only after natural forms are exhausted, with a comment.
- **Call args loaded r1-first (`movs r1,#0; movs r0,#1`) where a sibling call loads r0 first:** the second argument was a field just set to that constant. Pass the field (`sub_080AA968(1, OV->unk180C_5)` right after `OV->unk180C_5 = 0;`); cse knows it is 0 and the move is scheduled first (sub_080ACBE0).
- **Switch case lists recovered by simulating the retail compare tree:** when agbcc rebuilds a binary-search tree from a case list, the exact case SET (not order) decides the tree; enumerate the leaves from the asm. Range tests that agbcc folds need nested ifs with inline constants: `if (k >= 0) { if (k <= 3) { if (k >= (lo = 2)) return 1; } }` (sub_080DD328).
- **A slot pointer local and an idx local broke block order in a final else branch;** one direct-lvalue expression for the entry (no `slot`/`idx` locals) matched (sub_080D55B8).
- **Splitting an OR into two statements (`pos = X; pos |= Y;`) swapped two low registers into retail order; inlining a temp into the call argument fixed the high-register order (sub_080D7978).**
- **Retail shares one call block across case-2 paths (backward jump):** end each path with its own call + `return 0;` instead of `break` and a trailing call; cross-jumping merges the identical tails. A bool assignment `kind = x > 5;` gave retail's copy through r0 (sub_080A8B7C).
- **Moving `i++` out of the for header into `do { i++; } while (0);` at the bottom of the body** fixed two swapped strength-reduced pointers (loop-depth weight; sub_08022868).
- **Retail block B is a switch even when an if-chain reads the same:** `switch (m) { case 0: case 5: case 0xA: case 0xD: break; default: f(a, 0xE); break; }` gave the `cmp; beq; b` tail that case A cross-jumps into (sub_0801D32C).
- **Moving `cnt = &slot->field;` into `do { ... } while (0);`** moved cnt r6 -> r4 (sub_080AAD88).
- **Two ROM addresses in one table region (0x0946D60C, 0x0946C92A) written as `gData_0946C858 + 0xDB4` / `+ 0xD2`** let agbcc CSE them off one base register (`add r3, r10` with pool word 0xFFFFF24C) as retail does (sub_080C4914).
- **Constant must be the in-place OR destination (`ldr r1,=K; orrs r1,rId`):** build it as its own statement, `t = K; t |= id;`, then use `t`; the inline `(t = K) | id` keeps the swapped order (sub_08077078).
- **Passing `(u8)id` to a call swapped the r0/r1 argument-load order to retail's** (sub_08071E94). A byte read at an odd offset in a big struct (0x561B) needs a real array member in an overlay, not `slots[0xB + i]` arithmetic.
- **ldrb + ldrh from one address:** an overlay `union { u16 hw[8]; u8 b[16]; }` (arrays, not a per-entry union of u16/u8 which has the wrong stride). Comparing as `tbl[x] - 0x165D == 0` put the pool ldr before the ldrh; `(u16)((one = 1) << a)` restored the ldr-before-movs order (sub_0801F980).
- **Old near misses closed by the weight wrapper on a single pointer/index assignment:** `do { p = dst; } while (0);` before a zero-fill loop fixed `movs r1,#0` order (sub_080C7214); `for (row = 0; row <= 9; row = k)` with `k = row + 1;` wrapped in TWO nested `do { } while (0)` (one level was not enough) (sub_080D6688). Re-run old same-size drafts with these.
- **Wide (s32) wrap-loop variables plus `do { w = t; } while (0);` around the copy** stopped the compare being strength-reduced (sub_080EC2D4).
- **`u8 x = one & flag;` (u8, not u32/s32) with a separate `one = 1` local** gave retail's `movs r0,#1; mov r1,r9; ands r1,r0` (sub_080E46C0). A struct-typed view of a `void *` parameter read through an overlay macro `#define SELF ((struct T *)self)` matched where a typed local `struct T *self = a;` lost 12 bytes; keep the header's `void *`.
- **Instruction-diff scoring beats byte scoring on large functions** (a 2-byte shift hides a near match): sub_08096A5C went 201 -> 827 -> 956/956 bytes while its instruction diff went 130 -> 12 -> 0. Last fixes: a dedicated `s32 k = ...unk24_id - 1;` temp for a 16-byte-stride table index (gives `lsrs; subs #0x10; adds`), and two separate locals `out0`/`out1` instead of `u32 out[2]` passed by address (moves the cached value to retail's register).

### Round 43 levers

- **ands-dest on 0x80 masks (partial fix of the open problem):** keep the mask in its own local and AND into it: `q = 0x80; q &= id; off += ((u32)(q << 24) >> 31) * sz;`. Use `u32 q` or `s32 q`; `u8 q` breaks it. Together with `m = 0x3F; m &= field;` this matched sub_08011A08, where retail had `ands r0,r2` and ours had `ands r2,r0`.
- **Base symbol vs local for addresses:** `lst = &gData_02022250.bank[0].lists.unk2824[off];` (global symbol, not a `p` local) gives retail's `base+0x2824` first, then `+off`.
- **Field post-increment as the call argument:** `if (s->frame > 8) {...} f(s->frame++);` instead of `x = s->frame; ... f(x); s->frame = x + 1;` gives `ldrb r0; adds r1,r0,#0` (sub_080B7998).
- **Block-scoped index temp:** `{ s32 k = 1 - arg->flag; slot = tbl[k][i]; }` reorders the pool load and the `movs #1` (sub_0803A1B0).
- **Dead-but-live call result:** retail kept an unused `u16` call result in r6. `return r == r + 1;` (always 0) keeps it live; `r - r`, `r & 0`, `r * 0` and `(void)r` all let agbcc drop it (sub_0802A8A4).
- **Callee return width:** when a caller does not extend a call result, check the callee's prototype. Widening `u8 sub_0800E888` to `u32` kept the callee matching, because its 1-bit field return already yields 0/1.
- **Signed compares:** `ble`/`bgt` on a value derived from `u16 >> 8` means the local is `s32`.
- **Check the arity before tuning.** sub_0800E918's draft had 3 params; retail takes 4 with r0 unused (`u16 unused, u16 a, u16 b, u16 c`). With the right signature, plain `gData_02022250.bank[(b & 0x80) >> 7].rec[b & 0x7F].unk3C = c;` matched once `STRUCT_PAD(0x3C,0x3E)` was replaced with named `unk3C`/`unk3D` fields. The agent's u32-base/offset-macro form was not needed.
- **`if (a != 0) { ...; return 1; } return 0;`** rather than an early `if (a == 0) return 0;` changed the block layout in sub_080DD9A4 (12 → 152/160).
- **Inline the giv into the call arguments.** When a hoisted pre-loop `off` variable lands in the wrong place, drop it and write the expression in the loop's call argument (args are evaluated right to left). Grouping, e.g. `(hi + 0x100)`, then sets the add operand order (sub_080C3C2C).
- **Stop cross-jumping with separate tails.** Give each switch case its own `x++; return 1;` tail instead of a shared one; agbcc then keeps the copies (sub_08079ED0).
- **Constant ROM-header reads.** `*(u16 *)0x080000AE` (now `ROM_HEADER_GAME_CODE_HI`) is not CSE'd the way `gData_080000AE` is. Use the macro when retail re-reads the header.
- **Narrowed masks.** agbcc narrows `u16 & small_mask` to `ldrb`. Retail `ldrb; ands #7` on a u16 field is plain `key & 7`, not a bitfield.
- **Unions round up.** A union containing a u16 is padded to 4 bytes, so offset-based overlays built with unions put their fields at the wrong place.
- **Re-check draft field choices against the asm.** sub_08022A88's draft read the wrong offset (unk2 instead of unk0) and cleared the wrong bitfields. Once the fields were correct, separate `(*p)++; return 1;` tails per case (no cross-jump) and `t = 0x20; t |= *q; ... t &= ~0xF;` closed it. Fields missing from the header struct go through a local overlay macro (`#define OV_X ((struct View *)&gData_X)`).
- **`break;` vs `return 0;` picks which tail survives.** In sub_08099AB8, ending case 2 with `break;` (jumping to the shared `return 0;` after the switch) instead of its own `return 0;` changed which copy agbcc cross-jumped into, and that matched.
- **Statement order is a big lever.** In sub_080E63BC, moving `p = &gData_02000000.unk4F04[1];` above an unrelated store `rec->unk3_7 = 0;` (plus old_agbcc) took the score from 35 to 130. A `u32 j` with `j > i` gives `bls`. `if (i == 0x180) return 0; return 1;` gives retail's cmp/beq/movs form, where `return i != 0x180;` gives eors/negs/orrs.
- **The signed `/8` fixup (`cmp #0; bge; adds #7`) disappears in combine.** It survives only when `hi` is modified by an unknown op (`hi |= k`, `hi += k`) between its set and the divide, or when a non-empty label (a loop, or an `if` with a call) separates them while `hi` has multiple sets. Empty labels (`do{}while(0)`, `if(k){}`) do not stop the fold. This blocks sub_080DEBA4 and sub_080DEAA4.
- **Narrow local types.** Retyping a `u32` local to `u8`/`u16` fixed argument order in sub_0808C178 (276 → 288) and the instruction count in sub_080C6604. Retail often keeps narrow locals even where the extension looks redundant.
- **Undefined data symbol shows as identical_diff.** When the only differing bytes are one literal-pool word for a `gData_X` with no `SET_ROM_DATA`, define the symbol (asm/data_symbols.s plus data_symbols.h, then gen_rom_layout.py) and the function matches (sub_0800169C).
- **Second pointer local for a different record.** In sub_08084758 the loop kept `p` and the final record used a fresh `q = &OV->rec8;`, which fixed the p/offset register swap (405 → 420). `r = (u16)(r + 1);` as its own statement fixed the argument order.
- **Same pointer, different view.** In sub_080AAAE0 the second bitfield write went through `((struct UnkEntry0200BBB0Bytes *)ent)->unk2_3` (the existing entry pointer cast to its byte view) rather than re-indexing `slot->...entriesBytes[c]`. That kept one pointer register. Together with a `switch (m) { case 1: case 2: default: return 0; }` it matched.
- **Define every gData symbol drafts use.** A draft referencing an undefined `gData_X` compiles with 0 in the literal pool, a fake 4-byte diff per use. In round 49, 110 such symbols were defined at once (SET_DATA / SET_ROM_DATA, then gen_rom_layout.py). When adding a new draft symbol, define it too.
- **Veneer callees need a header prototype.** A matched function calling ROM-gap code `_08XXXXXX` links only once the prototype is in include/unknown-functions.h, because gen_rom_layout reads veneer labels from there. A local prototype in the .c gives "undefined reference" (sub_0808B7DC/_0808AF3C).
- **Several switches may be needed together.** sub_080B72F4 jumped from 75 to 344 only once both of its if-ladders became switches (`switch (f)` with default, and `switch (x) { case 0: case 1: case 2: case 3: }` for a range test). Narrowing the index local to `u16` and dropping the `(u16)` cast then fixed the literal-pool order.
- **Check bitfield widths against the mask.** sub_080A9048 cleared only bits 1–2 (`movs r1,#7; negs` gives ~6), not the header's `unk13_0:3`. A local overlay with `unk13_0:1; unk13_1:2;` was the first fix.
- **Plain temp after a conditional constant.** `k0 = 0; if (c) k0 = 1; kind = k0;` reproduces retail's `adds rN,r0,#0` copy.
- **Duplicate one statement per branch.** Putting only the store that is followed by a reload in each branch, while the rest of the tail stays shared, reproduces retail's reload.
- **Reuse a dead parameter.** Using a no-longer-needed parameter as the working variable instead of a new local changes allocation a lot (sub_080B3480: 83 → 373).
- **Find wrong constants mechanically.** Compile each draft and diff the immediates/shift amounts against retail (SCRATCH m52b/imm.py). This is far more productive than scanning bitfield masks by hand. `unk70BC` in Unk0200BBB0Slot is a nibble bitfield (movs #0x10; negs), not a plain u8.
- **Narrowing sweep.** Narrowing locals (u32 → u16/s16/s8) across 81 drafts of 401–900 bytes improved 28 of them, some hugely (sub_0803123C 52 → 476 with `s8 kind`, sub_0807EEC4 323 → 562). Try it early on any draft.
- **Byte-copy before a shift.** sub_0807CCE0: retail took `hi` from the zero-extended u8 copy (`lsrs r7,r4,#4`). `s32 cc = c; hi = ((u8)cc >> 4) & 7;` reproduces it; cc must be s32.
- **Automated narrowing finds matches.** A greedy steepest-ascent retype search (SCRATCH m53a/nar3.py) over every local and param matched sub_080234F4 (`u32 m` → `s8`), sub_0806E39C (`u32 id` → `u16`) and sub_080B88E8 (`s32 kind` → `u16`), and improved 104 drafts. Run it on every new draft.
- **Wrapping one statement reorders two stores.** In sub_08022B6C, writing the stores in retail order directly blew the size up. `do { a |= K; } while (0); b = 0;` kept retail order and matched. Prefer this wrapper form to an empty `do {} while (0);` barrier.
- **Automated statement-wrapper sweep.** Trying `do { stmt } while (0);` (depth 1–2) on every simple statement, singly and in pairs (SCRATCH m55a/wrap.py), matched sub_0803B334, sub_080D9B1C, sub_080A96A0 and sub_080BB8C0 in one pass. Run it, together with the narrowing search, on every near-miss.
- **Typed pointer local for a ROM table.** In sub_0800E1B0, `tb = gData_08F243CC; e = (union X *)(tb + id);` moved the table pool load to retail's register (r1); the direct `(U *)gData + id` form scored 304.
- **Stack manual fixes with the search.** sub_080D2A2C needed a nibble overlay (retail `movs #16; negs` vs the draft's folded 0xF0), one loop variable shared by both loops, a plain temp after a conditional constant, and a call-argument temp. Only after those did the search find the final `u16` retype. Re-run `tools/decomp/mutate.py` after every manual change.
- **Nested `!=` for re-tested values.** When retail re-evaluates a test (`cmp #0x16; beq; cmp #0x15; beq`) with the else body first, write `if (k != 0x16) { if (k != 0x15) A else B } else C`.
- **`(v - 1) << 7` indexing.** Retail's `x - 0x80 + base` usually comes from `(v - 1) << 7` added to the table base; gcc distributes the multiply.
- **New large drafts reference new symbols.** Re-run the undefined-symbol scan (nm the ELF, compare against draft gData_ references) after each batch of first drafts. sub_0801AE7C matched once gData_09472396 was defined.
- **Large functions can match on the first draft.** sub_080CDB68 (2316 bytes) matched in one agent pass. What it needed: separate overlay structs for overlapping halfword and byte fields, a nested `if` to stop a range fold, and a block-scoped `u32 t` to get the right register.
- **Decode big functions mechanically.** For sub_080CE838 (3 KB) a small symbolic Thumb simulator decoded every record stanza's field order and constants, and the C was generated from that. It reached the same size and 65% at once. sub_0808A4F8 (2.6 KB) matched on its first draft once 8 undefined ROM symbols were defined.
- **Dummy case to fix a case-tree root.** gcc balances switch trees by cost. Adding a case that targets the default (`case 0x157C: break;`) can shift the median so the root and pivots match retail without changing behaviour (sub_0806EA1C: 719 → 1166/1208).
- **Swap independent adjacent statements** (mutate.py `swap`): sub_080B86A8 matched only after five swaps of
  independent init statements (`row = 3; pal = 2;` vs the slot/kind loads, and `e = rec->ent` vs the attr
  pack). Source order of independent assignments steers agbcc's register allocation and scheduling.
- **if/else branch swap** (mutate.py `ifswap`): writing `if (!c) { B } else { A }` instead of
  `if (c) { A } else { B }` changes agbcc's block layout; it was the winning mutation in 21 of 38 pass-4
  improvements (sub_0808C2F8 393 -> 564).
- **Move case labels between same-body groups to fix a shared branch tail** (sub_0806DCC0, 617 → 618/618):
  several `case ...: return 0;` groups look interchangeable, but jump-tail merging only joins leaves that
  target the *same* case label. Retail's `0xFDE..0xFDF` range leaf branched to the tail shared with the
  `0x1643..0x1645` leaf, so those two labels belonged in the second `return 0;` group, not the first.
  If one `b` offset is wrong in a switch, check which group each range's leaf jumps to.
- **Keep a compare on the original, not its copy** (sub_080EC48C, 754 → 756/756): retail
  `adds rB,rA,#0; lsls rA,rA,#16` tests the original while the copy survives; ours tested the copy
  (`lsls r0,r1`). CSE makes the longer-lived of two equal regs canonical, and regmove
  (`optimize_reg_copy_1`) rewrites uses of a dying source to the copy. Fix: sign-extend in place
  (`v <<= 16; v >>= 16; if (v < 0) ...`) so the test insn writes `v`, plus a later use of `v`
  (`t = v;` after the store, even if dead) so `v` outlives the copy at CSE time.
- **Keep the constant as the OR destination** (sub_08004244, 237 → 240/240): CSE always puts a
  const-known pseudo second, and when combine folds the OR into a zero-extend with a fresh dest,
  regmove ties that dest to the shift (`lsls r2; ... orrs r2,r0`). Retail had the constant in the
  dest. Fix: `hi = bit << 24; arg = 0x70000; arg |= hi; arg >>= 16;` as separate statements (shift
  computed before the constant load). combine can't merge the OR, so its dest stays `arg`.
- **`% 2^N` for a copy-then-mask idiom** (sub_080D6CC0, 279 → 284/284): retail
  `adds rB,rA,#0; asrs rB,#8; lsls rB,#8; subs rB,rA,rB` is a signed `v % 256` on an `s32` known
  non-negative, not hand shifts. Expand emits the modulo rounding sequence, combine folds the sign
  term to 0, and the copy appears only after CSE, so CSE's REG-copy swap can't move the long-lived
  value. Pair it with a separate local for any later reuse so `y` dies inside the CSE block.
- **Narrower declared bitfield type reorders the store-address add** (sub_080B3AE0, 292 → 296/296):
  the only diff was a bitfield's new value (`+1`) computed before the store address, where retail
  has it after. `u32 count:12` → `u16 count:12` (same bits 6..17; Thumb has no
  PCC_BITFIELD_TYPE_MATTERS, so it still straddles and is accessed as a word). The HImode value
  forces a zero-extend after the address calc; combine merges and re-splits add+zext+mask and
  leaves the add where retail has it. Expression rewrites and the permuter cannot reach this.
- **"Copy the mask, then AND into it"** (sub_0802BA8C, 161 → 164/164): retail `adds r1,r5,#0; ands r1,r0`
  (hoisted 0x7F mask copied into `kind`, field ANDed in) is regmove's backward-pass
  `copy_src_to_dest` fallback. In the plain form regmove retargets the field's `lsrs` straight into
  `kind` (`ands r0,r5`). Read the field into a temp first, `f = rec.field;`, and put
  `kind = f & 0x7F;` inside `do { do { ... } while (0); } while (0);`. The loop notes stop the backward
  scan. Then tune the temp/dest width (`s16` both here) until the shift kind (`lsrs` vs `asrs`) and
  the register line up.
- **Early `if (...) return 0;` keeps a recompute retail has** (sub_0802B02C, 192 → 196/196): reload1.c's
  post-reload CSE deletes a second `lsrs` as a no-op when a register already holds the value. A
  separate `if (!A) return 0;` leaves a code label until reload, which flushes the known register
  values, so the recompute survives (jump2 removes the label later). Here it was paired with a local
  overlay declaring the straddling field `u16 unk30_12:8`. The HImode value becomes a subreg operand,
  which regmove's fixup loop skips, so the result ties to the dying 0x80 constant register
  (`ands r4,r1`).
- **Reuse the parameter as the working variable** (sub_080DE8A8, 328 → 336/336): when retail
  zero-extends the argument into rN, copies it out for a call, then writes a loaded value back into
  the same rN, the argument and the result are one pseudo. Write `a = table[f(a)]; switch (a)` on a
  `u16 a` parameter instead of a separate local.
- **Reload scratch registers rotate; a hoisted pointer local shifts the rotation** (sub_080D1D14,
  446 → 456/456): three wrong regs in a loop came from reload1.c `allocate_reload_reg`, which hands
  out spill regs round-robin from [r0..r3] across the whole function. Retail reloads the
  `gData_0203CD66` address once more before the table access; ours didn't, because the loop pass
  refused to hoist a life-1 constant ("move-insn savings 1 not desirable"). `vals = gData_0203CD66;`
  before the `for` loop, then `vals[slot]`, gets a spilled pseudo whose `ldr` is rematerialised as a
  reload and puts the rotation back in step. Debug idea: patch a scratch copy of old_agbcc to print
  each reload's chosen register.
- **Literal address vs data symbol for an indexed ROM/RAM table** (sub_080AC4BC, 242 → 248/248):
  `(const u8 *)gUnk_02004AE8 + i*36` folds the address into the add, and reload then picks a spill
  reg from its round-robin (r2). Declaring `extern const u8 gData_02004AE8[];`
  (include/data_symbols.h) loads it into an ordinary pseudo instead (r0, as retail). Also: compute
  `v = i*4; v += i; v *= 4; v += 0x142;` step by step to keep every step in v's register.
- **Suspect an untouched pass-through argument** (sub_08045DBC, 152 → 156/156): when the first
  reload register is one higher than expected, an incoming arg may be live in it. Here `u32 b`
  arrives in r1 and goes straight to `sub_08034DE8(a, b)`. `order_regs_for_reload` drops live hard
  regs, so r1 is not a spill candidate at the first reload and the whole round-robin shifts.
- **Block gcse PRE hoisting from a guarded do-while** (sub_08095898, 316 → 322/322):
  `if (cnt != 0) { k = cnt; do { ... } while (--k != 0); }` gets retail's test-before-copy, but the
  single-successor `k = cnt` block lets gcse PRE hoist an invariant (`-dG`: "PRE/HOIST: end of bb N").
  A no-op re-truncation at the end of the body (`size = (u8)size;`, with `size` declared u16) makes
  the operand non-transparent, and combine deletes the no-op later. `size = (u8)size >> 1;` for the
  halving step then breaks a global-alloc priority tie the right way.
- **Three views of one load** (sub_0807F350, 228 → 234/234): retail `ldrh r3; lsls r0,r3,#16; lsrs r4,r0,#16`
  keeps the raw load (r3, used by the `±scale` math), a u16 copy (r4, zero test + store) and the
  `lsls` result (r0, reused by the `(s16)` sign test). `s32 q = field; u16 pos = q;` then
  `if ((s16)q < 0) ... q ± scale` reproduces it; an `s16 pos` emits `ldrsh` instead.
- **A callee's missing argument can move a load** (sub_0808C178, 288 → 296/296): `_0800BD0C` is a
  switch on r0, and retail leaves the just-loaded table value there. With a `(void)` prototype the
  load has one use, combine folds it into the shift count, and reload emits the `ldrh` late. As
  `_0800BD0C(sh)` the load gets a second use and stays put. ROM-gap `_08…` prototypes must live in
  include/unknown-functions.h, then run gen_rom_layout.py, or the call won't link.
- **Let the loop pass build the pointer and the countdown** (sub_08098884, 212 → 220/220): retail's
  `adds r3,r7,#0` pointer copy and `movs r6,#0xFF; ...; subs; bge` countdown came from a plain
  `for (k = 0; k < 256; k++) { ... row[k] = h; }`. A hand-written `p = row; *p = h; p++;` with a
  manual countdown put the copy before the outer `r+1` increment and its spill.
- **One base local per section so local-alloc ties the address chain** (sub_08002CB0, 242 → 252/252):
  `s = rec[a].s1; n = strlen_like(s); p = s + (n - 1);` with a separate `t` for the second section.
  `s`/`t` live in one block each (local-alloc, call-saved r4 across the call), so the `a*20` temps
  tie into them (`lsls r4,r7,#2; adds r4,r4,r7; ...`), and global `p` then prefers r4 through the
  add where `s` dies. One shared pointer, or one shared `s`, goes global and loses the tie. The
  parentheses in `s + (n - 1)` matter.
- **2D table type fixes index order** (sub_0807D24C, 446 → 464/464): `extern const struct Rec tbl[][15];`
  with `tbl[big][small + cell]` loads the base, adds `small+cell`, then `big*15`, as retail does.
  Two more steps: a block-scoped `s32 q` temp (local, not global, pseudo), and separate
  `dst`/`gfx` locals declared in retail's order for the first call's arguments.
- **A literal RAM address lets combine rewrite `rec+K` as `(ior rec K)`** (sub_080D4558, 481 → 500/500):
  with a literal base combine knows the low bits are zero and turns the field address into an IOR.
  That is not a valid address, so the `ldrb` can't fold into the `orr`/`and`. A data symbol
  (`SET_DATA gData_0203CDE0` + an extern in include/data_symbols.h, then gen_rom_layout.py) avoids
  it. A bitfield read (`OV->unk76_2`) instead of `(u8)(h >> 2)` stops reload reusing the dying
  address register.
- **A named stride local reproduces retail's spilled-constant reload** (sub_08072D44, 376 → 392/392):
  a `muls` constant in the wrong register, with the following reloads one step out of the
  round-robin, means retail's 11 was a long-lived spilled pseudo reloaded before each `muls`. A
  literal is a one-insn pseudo (not hoisted, "move-insn savings 1"). `stride = 11;` before the
  loops, then `row = i * stride;`, adds the reload and realigns the rotation. Keep the literal
  wherever retail does (here the third loop).
- **Comma expression inside an argument to schedule a temp** (sub_0808CEF8, 211 → 220/220): for
  `f(K, ((a & 0x1F) * 8) | b, ...)`, cse puts the masked half as the `|` destination, which matches
  retail only when the shifted half `b` is its own variable. As a statement before the call, the
  `ldr =K` for the first argument is scheduled after the shift (wrong). Assigning it inside the
  argument list keeps retail's order: `f(K, (t2 = x >> 5, ((y & 0x1F) * 8) | t2), ...)`, with a fresh
  block-local `t2`. Also drop `(m = 0x1F)` tricks: gcse shares the literal constant by itself.
- **Entry pointer + inline bitfield reads to order a pool load** (sub_080888C0, 180 → 188/188): a
  separate `v = tbl[a].f11;` read the byte before the `&gData_02022250` pool load. Retail computes
  the entry address, loads the base, then reads. `e = &tbl[a];` followed by
  `gData_02022250.bank[(e->f11 & 0x80) >> 7].rec[e->f11 & 0x7F]` gives that order. Fully inline
  (no `e`) loads the base too early.
- **A real array element instead of a cast-pointer row** (sub_0806FE4C, 253 → 264/264):
  `((struct Row *)gData_097DFF44)[code].count` emits `code<<3` before the table's pool load.
  A real `gData_097DFF44[code].unk4` (field added to the existing header struct) loads the table
  into r0 first, and that shifts the following register picks into retail's.
- **A base-pointer local keeps an address computation off a symbol literal** (sub_080B8244,
  506 → 528/528): `q = &gData_0200BBB0.unkE188...` expands to one `sym+0xE188` literal. If written
  before the next field read, CSE folds every E18x access into it (wrong size); if written after,
  it is scheduled late. `b = &gData_0200BBB0; q = &b->unkE188...;` makes q a reg+const add that CSE
  doesn't merge, so it can go first, as in retail. Also `p = base; p += 0x1E - n;` instead of
  `p = base + (0x1E - n)` computes the base before the offset.
- **Data symbol for a RAM overlay flips local-alloc priority** (sub_08061F14, 283 → 296/296):
  `(*(union Ov *)gUnk_02020C20).f = 0` with a literal address makes the short-lived mask pseudos
  outrank the pointer pseudo in local-alloc (2.0 vs 0.71, seen with LADBG), so the mask takes r0.
  A real object `extern union Ov gData_02020C20;` (SET_DATA already existed) gives retail's
  pointer-in-r0. sub_0807B270 matched with the same 2D-table trick as sub_0807D24C.
- **Tied global-alloc priority between params** (sub_08009FE4, 282 → 296/296): params `a` and `b`
  tied exactly (refs 8, live 102, priority 2352), and the tie goes to the lower pseudo number, so
  `a` took r7. Wrapping only the `switch (b)` in `do { } while (0);` adds loop-depth weight to that
  one use of `b`, so `b` wins. Dump with `-dl -dg` to spot exact ties.
- **`x += 1 + n` vs `x = x + 1 + n`** (sub_080039E8, 224 → 240/240): with a shared bitfield read,
  the expanded form is reassociated to `x + (n+1)` (`lsrs; adds #1; add x`). The compound
  assignment keeps retail's `(x+1)+n` (`adds r0,r2,#1` first, then the shifted field). It also made
  five nested mutate-run `do { } while (0)` wraps unnecessary.
- **In-place decrement on a widened copy of the parameter** (sub_080DD9A4, 152 → 160/160):
  `s32 i = id; if (i != 0) { tbl = gData_090A053E; i--; rec = &tbl[i]; ... }`. The `tbl` local plus
  the in-place `i--` let `i`'s pseudo become `rec`'s register (`subs r4,#1; lsls r4,#4; adds r4,r4,r0`).
  `&tbl[a - 1]` without the decrement, or no `tbl` local, lose it. Fields `unk0`/`unk8..unkE` were
  added to `UnkRomRecord_090A053E`.
- **Split-load key = one word-crossing signed bitfield** (sub_080718B4, 250 → 270/270): a key
  rebuilt as `((h2 >> 3) | (b4 << 13)) << 11` (retail `ldrh` + `ldrb`, shift, `orr`, `lsl #11`, signed
  compare) is a single `s32 key:21 __attribute__((packed));` over bits 19..39. `packed` stops it
  moving to the next word. Combine drops the matching `asr #11` on both sides of `b->key > a->key`.
  The neighbour `b0:1` must be declared `u32`.
- **Copy a matched sibling's address-building shape** (sub_0802B20C, 126 → 136/136): the sibling
  sub_0802A670 builds `rec` from `base = (u8 *)&gData_02022250; off = (id & m) * sizeof(rec); off += bank * sizeof(bank);`
  and uses `do { v = rec->field; } while (0); kind = m & v;` for retail's mask copy. Reusing both
  idioms closed it; rewriting the field reads on their own could not.
- **`gData_02020C20` swap + callee arity** (sub_0806A7E4, 224 → 240/240): the real object fixed the
  tail, a `u32` temp for `h2 &= 0xFFFF807F` gave the right pool literal, and `_080F23D4` takes two
  args (its header prototype was right; the draft dropped the second one).
- **Pointer-cast indexing vs array element: index vs base first** (sub_0800360C, 842 → 892/892):
  `((u32 *)sym)[i]` expands `i*4` before the base's pool load. An array reference
  (`((struct { u32 w[1]; } *)sym)->w[i]`, or a real array) loads the base first, as retail. Use a
  non-const overlay when the header's const array would cache loads across calls. Also:
  `if (f <= 0x16 && f >= 0x15)` → `switch (f) { case 0x15: case 0x16: }`, `if/else` for two-way
  assigns, a plain indexed tile loop, and an entry-time `jp = 0x4A;` constant local.
- **Wrap only the use that should win a priority tie** (sub_08009EE8, 107 → 116/116):
  `do { if (b > 10) return; } while (0);` doubles the weight of `b`'s one reference, so `b` beats
  `a` in global-alloc. Wrapping the whole body weights both and changes nothing. Also: a callee
  result narrowed into `u16 w` then `(w & 7) << 4` gives retail's `lsl #16; and; lsr #12`.
- **Inline the loop expression; reuse a head variable to make it global** (sub_080AA198,
  196 → 212/212): `t = (x + 16 - i) % 16` instead of a separate `k = i - 16` lets the field load be
  scheduled first. Reusing `n` for a later call argument (`n = i + 5;`) makes it a global pseudo,
  so local-alloc can't tie the shift temp into it (`ldrh r1; lsls r0,r1,#21; lsrs r1,r0,#28`).
- **Table-base local assigned inside the loop** (sub_0809E4B0, 96 → 104/104): for
  `f(p + 2, *e)` with `e = &tab[idx]` built in its own statement, a `tab = gData_X;` set inside
  the loop body is a hoistable invariant (goes to r6), and in the same block CSE sees it equals the
  symbol, so it lands second in the add (`add r1,r1,r6`). Set before the loop it isn't
  CSE-equivalent (`add r1,r6,r1`); without the local the base stays in the loop.
- **A callee "never reads r0" can still be passed one** (sub_080028F0, 419 → 454/454): retail built
  `code` in r0 right before `bl sub_080DE6C8`, so the call is `w = sub_080DE6C8(code);`, even though
  the leaf ignores r0. The shared prototype was made unprototyped (`s32 sub_080DE6C8();`, C89),
  so other callers stay argument-free. Plus `u16 code` and a separate width local per branch.
- **Split one variable used for a test and an address into two** (sub_08091714, 487 → 528/528):
  `s16 kind` for the range test and a separate `u8 bank` for `tbl + (bank << 5)` drops the
  sign-extension and gets retail's r0→r1 copy and r8/r9 order. Also: `gRom_` local externs don't
  resolve; use the `gData_` names that `SET_ROM_DATA` defines.
- **Control flow can stop reload_cse_move2add** (sub_08008FF8, 144 → 156/156): reload put `0x100` in
  r1 correctly, but move2add rewrote it as `sub r1,#0x48` because r1 still held 0x148. Making the
  first test an early `return 0;` (keeping the second block nested) changes the label layout
  enough that move2add no longer fires. Also: plain global field stores beat the draft's
  `p = &gData_X` join-pointer workaround.
- **Narrow packed bitfield keeps loop hoisting partial** (sub_080E0EA4, 269 → 292/292): a word
  field `u32 h:8` at bits 10..17 had its whole extract hoisted out of the outer loop. Declared
  `u16 h:8 __attribute__((packed))`, it stays a word `ldr`, but the final shift writes a subreg,
  which old gcc's loop pass won't hoist. Only the load and left shift move out, and `lsrs #24` is
  redone at the loop bottom, as in retail. Prototype `sub_080E0EA4(u16 *a, u16 b)` replaces `void *a`.
- **Assign a pointer inside the store's RHS to shorten its live range** (sub_0800F174, 226 → 248/248):
  `rec.unk28 = ((*(tb = gData_08F243CC, e = &tb[k]) & 0x3FE00) >> 9) * 10;`. gcc computes the store
  address first, so `e` set inside the RHS has a shorter live range and wins local-alloc priority
  over the `&rec.unk28` temp. The comma with `tb` places the symbol load between the store address
  and the `k*4` shift, as retail does. Setting `tb` in its own statement loads it too early, and
  indexing the symbol directly loads it too late.
- **A cast overlay on `&array[i].rec[j]` flips index-term order** (sub_0800FA38, sub_0800FBDC,
  401 → 420/420): `((struct Ov *)&REC(id))->unk38 = 0xFFFF` builds bank part + record part, while a
  real member `REC(id).unk38 = ...` does the record part first, as retail. When only one store's
  address order differs, add the field to the header struct (here `u16 unk38` in
  `Unk02022250Rec`, carved from padding). Also check drafts for wrong constants: FBDC's tag was
  `| 0x0B`, retail `| 0x0C`.
- **Remove the mutate-search hacks first** (sub_08010814, 501 → 538/538): a 3-level
  `do { } while (0)` wrap from the mutate run was itself the cause of an r3/r4 swap. Removing it
  gave +29. One `s32 v` shared across switch cases and the tail put `v` in r1; per-use locals
  (`id`, `code`) and switching directly on the table read fixed the rest. `cmp #2; bge` still needs
  `lim = 2;` in a local. Signature fix: `b` is `s32` (signed compare).
- **Rebuild a value the way a sibling block does** (sub_0808EE60, 153 → 170/170): the tail built
  its tile word as `(c ? 0x5000 : 0x6000) | (c ? 0x1D4 : 0x1D6)`, two ternaries joined by `|` as in
  the loop above it. One arm folds to a pool literal; the other keeps two `movs/lsls` plus `orrs`,
  as in retail. Operand order matters: `(palette) | (tile)`.
- **Don't narrow straddling bitfields in bulk** (tried 2026-11-21): narrowing all 17 straddling
  `u32 f:N` fields in unknown-types.h to `u16` kept `make compare` OK, but changed 23 parked drafts:
  19 got worse (tuned to the old types) and only 4 improved (sub_080D2E50 395→525,
  sub_08063D04 160→174, sub_080BFA24, sub_080E5A74). Reverted. Narrow one field at a time, only
  when a specific match needs it.
- **A counting-up loop whose counter isn't used** (sub_080E0CB8, 140 → 156/156): retail's
  count-down inner loop came from `for (j = 0; j < 32; j++)` with `j` unused. gcc reverses it
  itself. The hand-written `for (j = 31; j >= 0; j--)` put the outer `i + 1` after the inner counter,
  so `i` overlapped `j` and the r3/r4 pair swapped. Prototype `sub_080E0CB8(u16 *a, u16 b)` (was
  `u32 a`); four callers' `(u32)` casts became pointers.
- **Find the one field behind a bulk-narrowing gain** (sub_08063D04, 160 → 188/188): of the 17
  straddling fields, only `unk5630.w.unk15` mattered (`u16 unk15:8`). It also fixed the
  second-index CSE (retail recomputes `lsrs` from the kept `w<<9`). The tail then needed
  `if (flag) cmd = 0x8019; else cmd = 0x19;` instead of a preset plus override.
- **Put the loop's final store inside the exit branch** (sub_080CE7DC, 81 → 92/92):
  `for (;;) { count++; if (f(key - count, b) == 0) { tbl[slot].x = before - count; break; } }`.
  The loop pass then hoists the store address into r8 (retail's separate `mov r0,r2; add r0,r1`).
  A store after a `do`/`while` gives a different CSE shape. The `key = a;` parameter copy is still
  needed (r5/r6).
- **Wrap only the call whose loop-end should split CSE** (sub_080DBBC0, 122 → 136/136): retail keeps
  the 0x83C offset in one register live into the success block. Ours rebuilt it there, so it
  stayed block-local and won r4. `do { ok = f(...); } while (0);` (result in a local) makes the
  loop-end note split cse's block before the success path. gcse then stops folding the constants,
  and global-alloc orders base/0x83C/0x49E as retail. `-fno-gcse` confirms the cause. The
  mutate-run wrap on a different statement was a red herring.
- **Check `/` vs `%` against the libgcc call** (sub_080BDA90, 292 → 328/328): the draft used `%`
  where retail calls `__udivsi3`. match_function maps libgcc relocations alike, so the wrong
  operator scored deceptively well. Also: `switch (i) { case 0x17: case 0x18: case 0x19: }` for
  retail's `cmp #0x19; bgt; cmp #0x17; blt`; a real array element (`tbl[i].unkC`, fields added to
  `UnkRomRecord_097F2844`) in one loop, but the pointer form `(&tbl[i])->unkA` in the other to keep
  its `i*16` offset counter.
- **Single-field narrowing in a local overlay** (sub_080D2E50, 395 → 736/736): the bulk-narrowing
  gain came from one field, `Unk0200BBB0SelBits.slot:4`, narrowed in a file-local overlay
  (`u32 :15; u16 slot:4; u32 :13`), and the same for `count:12` at 0x1804, so no other matched user
  of those fields is affected. Also needed:
  - `s32 i` (not u16);
  - an if/else-if loop exit (not `||`);
  - the flag read into a temp before the cmp;
  - a bitfield store for the QImode `-2` mask;
  - an inlined tail compare;
  - `u8 kind` (found by the permuter).
- **A ROM table as a symbol instead of a literal integer** (sub_080B84CC, 121 → 124/124): with
  `base + 0x0945C338` written as an integer, reload materialised the constant late in r0 and
  pushed the following `0x300` into r1. A ROM data symbol (`SET_ROM_DATA gData_0945C338` + an
  extern in data_symbols.h + gen_rom_layout.py) removes that reload, and `0x300` lands in r0.
- **u16 slot overlay keeps two multiplies apart** (sub_080BA09C, 503 → 552/552): retail computes
  `slot * 0x70C4` twice; ours CSE'd them into one. Reading the slot and the word index through a
  file-local overlay with `u16 slot:4` / `u16 unk70C0_0:12`, inline (`((struct Ov *)&gData_X)->...`,
  not a local pointer), keeps the two copies distinct until after CSE. A later pass removes the
  dead extra code, so both multiplies survive. Same lever as sub_080D2E50.
- **Loop body size decides whether a multiply is hoisted** (sub_08072378, 270 → 312/312): retail
  recomputes `a*0x2B08` inside the loop, with a separate `i*0x50` counter. Our smaller loop body let
  the loop pass hoist the multiply and merge `&bank[a].rec[i]` into one pointer. Narrow locals
  (`u16 h`, `u16 t`, a `u16 id` temp) add zero-extends that grow the body past the hoisting threshold,
  and combine removes them later. Padding with ~3 statements reproduced the shape and confirmed the cause.
- **Same bits, narrower view of a union field** (sub_0806C578, 214 → 248/248): read the field through
  the u16 bitfield view `unk30.h.unk32_4`, not the u32 `unk30.f.unk30_20` (same bits). With the u32
  view, CSE folds `f >> 7` into `(x << 20) >> 31` and kills `f` early. Also a `u16 t` temp, assigned
  twice, so the store masks reuse the constant-1 register, plus sibling sub_0806C670's `m`/`one` locals.

### sub_08010270 — literal `0x02000008` is a struct member of `gData_02000000`
A hoisted `0x02000008` base in r10 came from `gData_02000000.unk8[id - 1].unk0`
(a file-local overlay with a 12-byte entry array at +8), not from a separate
symbol. Real callee prototypes taking `u8 id` (`sub_0800FBDC`, `sub_0800FA38`)
supplied the `lsl/lsr #24` truncations retail emits. 312/312 on old_agbcc.

### sub_08072ECC — far-offset struct member gets hoisted; a plain byte symbol does not
The byte at 0x0201A635 had to be read as a member >= 0x20 bytes from a struct base
(`gData_0201A550.unkE5`): CSE folds base+offset into one literal, the longer-lived
address register then passes loop.c's hoist threshold and lands in r7 like retail.
A plain `u8 gData_0201A635` is not hoisted (-12 bytes). Also: the do-loop bound in a
second variable (`last = n - 1` right after `i = 0`, then `end = last`) put it on
the stack (+40 bytes); `swapped` must be s16/s8 and declared before `end`; the real
prototype `u32 sub_08072ECC(u16 a, u32 b)` replaced the void naked-stub one.

### sub_080AD9E0 — table pointer as its own statement; u16-cast arg with its own local
- Retail loads the table literal between the two byte loads. Reproduced by splitting the
  id: `hi <<= 8;` as its own statement, then `tbl = gData_087A8620;`, then `id = hi | lo;`.
  Initialising `tbl` in its declaration: 174/220; shifting inside `(hi << 8) | lo`: 212.
- `ldr rX,=K; adds rY,rX,#0` before an `orr` into a u16 arg came from casting the argument
  `(u16)((pal << 12) | 0xB18)` with `pal` in its own local (reusing the 0x390 local kept a
  redundant lsl/lsr #16). old_agbcc only (agbcc: 191/220).

### sub_08094E64 — fold the inner index into the tile index
Two strength-reduced row pointers in a nested loop were set up in the wrong order and
the second reloaded the base constant. Writing the non-top rows as
`VRAM + 0x10000 + (x + i * 32 + j) * 32` instead of `(x + i * 32) * 32 + j * 32` made
retail's order (top row, `h-1`, then current row from the same base via `adds r4,r1,#0`).
Keep the `j == 0` cases as `(x + i * 32) * 32` and the top row as `top + j * 32`.

### sub_0804FDD8 — ternary condition fixes tail branch polarity; masks straight on bitfields
- Retail `bgt ret0; b join` vs ours `ble join; b ret0` for
  `if (e) { lim = X; if (cnt > lim) return 0; } else lim = X;`: a nested `return 0`
  expands to set/use/jump and jump threading retargets the branch to the join. Fold it:
  `if (e != 0 ? cnt > (lim = X) : (lim = X, 0)) return 0;` (or `: (lim = X) < 0`).
- Apply masks directly to the bitfield with no local: `switch (0x7F & rec.unk30.f.unk30_12)`,
  `(u16)(0x80 & f) >> 7 != a`, `(u16)(0x7F & f) == 0` — the `(u16)` cast is size-critical,
  and the literal beat a named `m` constant here. Prototype 4th arg `s32 d` (signed blt/bge).

### sub_080009DC — own local for a callee result; build u16 on both branches
- Reusing the switch variable `mode` for the SwiDiv result swapped p/mode (r4/r5);
  a separate `u32 lvl` fixed it.
- Inline the ternary in the divide argument (`sub_080F2200((v > 6 ? 12 - x : x) * 15, 6)`)
  instead of a temp: fixes r0/r1 order around ldsh/subs.
- Retail's `lsl/lsr #16` before a single `strh` to REG_MOSAIC came from assigning a
  `u16 r` on both branches, then one store. Per-branch stores / ternary: size mismatch.
- `case 4: ... break; case 0: default:` gave retail's `cmp #0; beq; cmp #4; bne`.

### sub_080AD870 — packed 12-bit id store; `x = cond; x = x ? A : B;` keeps a reg copy
- A 12-bit id at odd offset 0x18DB is one packed `u16 id:12` bitfield store
  (`OV->id = a;`), giving retail's unaligned byte stores; split lo/hi writes were worse.
- Retail's `movs r0,#10/#12; adds r6,r0,#0` copy after a two-way constant select only
  survives cse2 (`make_regs_eqv` canonical-reg rule) if the target var is mentioned
  earlier: `pal2 = bit; pal2 = pal2 ? 0x0C : 0x0A;` (the first store is CSE'd away).
- Loop-invariant add written inside the loop (`*dst++ = *src++ + ((p << 12) + (p << 4));`)
  is hoisted in retail's order; a pre-loop `add` local caused an extra row copy.

### sub_080A8938 — `lsls #4` before `ldrb` means a `u8 :4` bitfield store
`lsls r1,v,#4; movs r0,#0xF; ldrb r3,[base]; ands r0,r3; orrs r0,r1; strb` is a high-nibble
bitfield store (`u8 unk2_4:4`), not hand-written `(x & 0xF) | (v << 4)` (which loads first).
`(u16)` cast on the switch operand reproduced the callee-result truncation; `s32 hi = lo + 1`
avoided an `s8` sign-extend. Plain agbcc over-merged the switch cases; old_agbcc matched.

### sub_080B663C — data symbols vs literal ROM addresses; `/ 8` vs `>> 3`
- `(u8 *)gData_08F2B950 + gData_08F58294[i]` instead of casting literal addresses moved the
  table-base load before the index load (165 -> 175); every literal-address rewrite stayed 165.
- `(cnt + 7) / 8` on an unsigned bitfield still emits `asrs #3` but changes register
  allocation (sum in r1, extra pointer copies) vs `>> 3` (175 -> 212).
- Retail didn't narrow `sub_0808581C`'s (u16) result in this caller: local `s32` prototype.

### sub_08027140 — `bics` via `(u8)~(x & 0x80) & 0x80`; `% 0x80` to drop a copy
- `(x & 0x80) ^ 0x80` -> eors; `0x80 & ~(x & 0x80)` -> mvns + lsl/lsr #24. The `(u8)~` keeps
  the NOT byte-wide so 0x80 becomes a separate (hoisted) byte reg and combine forms `bics`.
- Low part as `x % 0x80` instead of `x & 0x7F`: `& 0x7F` keeps the byte load in byte mode
  and leaves a spare `adds r0,r2,#0` after bics; `%` loads a plain zero-extended int.
- Remaining reg swaps were global-alloc priority (`floor_log2(refs)*refs/live_length`,
  measured pre-combine): a redundant `& 0xFF00` (deleted by combine) added just enough
  pre-combine insns to reorder the pseudos. Diagnose with `-dc -dl -dg -df` dumps.

### sub_080DC594 — all-u16 locals; split index truncation and mask before the store
- Making every local `u16` fixed size and gave retail's `[sp+4]` VRAM-base spill; s16/u32/(u8)
  mixes caused the wrong spill, a `ble`, and lsl/lsr #24 pairs.
- `x += a; w1 &= 0x3FF; dst[x] = attr | (w1 + c) | ((b >> 4) << 12);` reproduced retail's
  add / and / address / value order; one-expression `dst[(u16)(x + a)]` did not. old_agbcc only.

### sub_080089FC — u16 bitfield on the global; `for (f = 0; !((1 << f) & a); f += 1);`
- A `u16 unk5:4` bitfield view (`union Unk02019F00_18.hb`) gives retail's `0xFFFFFE1F` mask
  literal and old_agbcc keeps the field in a register through the loop (154 -> 186); the
  hand-written `& 0xFE1F` gave the wrong literal.
- `field += 1` instead of `field++` fixed pre-loop order; the retail `a & 1` pre-test is the
  folded first loop test — a separate `if` swapped r6/r7. `1u <<` became a right shift.

### sub_08099668 — re-read the field instead of caching it; u16 mask locals
- A 2-byte size gap from one extra copy after `ldrh` came from a cached `u16 v = p->unk04`
  local: drop it and write `p->unk04 = p->unk04 & ~flag` (`&=` did not match).
- `u16` mask/flag locals were decisive (s32/u32: ~98 and wrong size); a separate
  `flag = mask;` gave retail's `adds r3,r0,#0`; set `p = OV;` after the switch. old_agbcc.

### sub_08008BB4 / sub_08008C6C / sub_08008ACC — siblings of sub_080089FC (all old_agbcc)
- BB4: a tail (mode increment) shared across switch cases landed in the wrong copy after
  cross-jumping; ending the earlier case with `return 0;` instead of `break;` kept retail's copy.
- C6C: `u8 bank = (u8)(id & 0x80) >> 7` gives `lsls #24; lsrs #31`; `u32 idx` gives unsigned
  `bcs`; a bitfield bit in its own statement (`bit = ...unk1B_7;`) fixed a reg swap.
- ACC: empty-body loop with the pre-increment inside the shift:
  `while (!((w.unk9 >> ++hb.unk5) & 1));` — increment in the loop body: 7/200.

### sub_080DC76C — natural count-up 2-D loops; typed narrow parameters
- For a tilemap blit, `for (y...) { for (x = 0; x < cols; x++) dst[x] = ...; dst += 0x20; }`
  lets loop.c build retail's down-counter, row pointer and per-row constants (51 -> 148);
  hand-written down-counters / `p++` capped at 51.
- Prototype `(u16 *dst, const u16 *src, u16 size, u8 pal, u16 off)` fixed entry order
  (u32 + narrowing locals: 137; void * pointers: 51-133). Callers passing `const u8[]` data
  symbols need `(const u16 *)` casts (cast after any byte offset).

### sub_080E1D84 — DMA chunk loop: fresh `vu32 *dmaRegs` block per set and per wait
Writing each DMA set and each busy-wait as its own `{ vu32 *dmaRegs = (vu32 *)REG_ADDR_DMA3; ... }`
block (pokeemerald DmaSet/DmaWait style) stopped loop.c hoisting the `0xFFFFFF00` step constant
and spilling it to r8 (one shared pointer: 144 bytes vs 132). Statement order
`size -= 0x100; dst += 0x100; src += 0x100;` mattered (dst/src swapped: 130).

### sub_080ADABC — packed `x | (y << 16)` with `y` in a local; tile ids from the loop index
- `movs r1,#0x40; lsls r5,r1,#16` (vs a folded `movs #0x80; lsls #15`) only appears when the
  shift is a real shift of a register holding 0x40: keep `y = 0x40` in a local (-> 213).
- Tile ids as `i * 3 + 0xA0` / `i * 3 + 0xA2` let loop.c build retail's two separate
  down-counters; hand-written `q -= 3; r -= 3` got merged into one counter (220 bytes).
  `pos -= x` stays explicit (an `i * x` giv negates the step).

### sub_080AAEEC — index records by the loop counter; fresh local for tail stores
- `gData_02000000Ov12[i - 1]` inside a count-up `for` let loop.c build retail's r6 pointer
  counter (a hand `rec++` do-while broke pre-loop setup and add order).
- `last = &gData_0200BBB0.slots[a];` before the final two stores gave one `muls; add` with
  both offsets; direct global access recomputed the base, reusing `slot` broke regalloc.
- Entry pointer (file-local union of the three entry views) assigned before the `if` gave
  retail's early `r3 = slot + n*4` (direct accesses: 63/220).

### sub_0802ABAC — repeat the full array expression; split `||` into two ifs
- Writing `gData_02022250.bank[(id & 0x80) >> 7].rec[id & 0x7F]` in full in each condition
  (as in sub_0802B2E4) gave retail's address order; a `rec *r` local: 54/112.
- Two separate `if`s instead of `||` gave retail's prologue (`id` narrowed in r1, copied to r5).
- `== 0x0A` -> return call, then final `return 0` gave retail's block order (`!=`: 79).

### sub_08081D88 — block strength reduction with a twice-assigned temp; separate sum local
- Retail keeps `lsls r2,r4,#2` + reload of 0x240 each iteration: `tile = i << 2; tile += 0x240;`
  (a multiply-assigned var isn't a giv) took it 10 -> 74.
- x coordinate as `(i * 32 + 32)` instead of a hand `sh += 0x20` kept a/2a in r5/r6.
- `attr = a << 7; tile = ...; tile += 0x240; attr += tile;` gave retail's `adds r2,r7,r2`;
  `tile = (a << 7) + tile` swapped operands, and putting the sum right after the two tile
  statements re-folded the chain into a reduced counter (6/200).

### sub_080E5A74 / sub_080E5C78 — u16 bitfield straddling the halfword (`hy` view)
agbcc's thumb target lacks PCC_BITFIELD_TYPE_MATTERS, so `u16 unk0_11:7` at bit 11 may
straddle 16 bits: same `ldr; lsl #14; lsr #25` as the u32 view, but the value lives in a
16-bit (subreg) register. That stopped loop.c hoisting the in-loop `lsr` (E5A74) and, read
straight from memory in `if (b.unk0_0 + hy.unk0_11 <= 0x62)`, gave retail's `adds; cmp #0x62`
plus the `adds r0,r1,#0` copy (E5C78; the `x <= 0x62 - y` locals form capped at 198).

### sub_0806E4C0 / sub_080E5BA4 — more straddling-bitfield wins
- E4C0: `u32 unk1C_w13:7` let loop.c hoist the whole count extract (ldr/lsl/lsr); making it
  `u16 unk1C_w13:7 __attribute__((packed))` (same layout) keeps the final `lsrs r0,r6,#25` in
  the loop as retail. All other matched users of the field still match.
- E5BA4: same branch-1 form as sub_080E5C78 via the `hy` view (198 -> 212).

### sub_080D9874 / sub_0806178C / sub_08001A08 — small-batch levers
- D9874: base pointer in two statements (`p = (u16 *)(VRAM + 0x1000); p += x;`) — one expression
  folded the `+0x40` row offset into a constant. A `u16 tile` local with `tile + 1..5`.
- 6178C: same shape as sub_08015B80; full `gData_02022250.bank[..].rec[..]` path each time.
- 1A08: mixed operands `if (state == 0 || s <= 2)` with `s32 s = state` keep both signed
  compares (all-u16 merges into one unsigned `bhi`); a `u16 v` join local + single store.
- B3788 (65/84, parked): CSE merges retail's two `row << 19` shifts in every shape tried.

### sub_08018794 — literal flag mask; a named compare constant shifts alloc priority
- `field & 0x80` with the literal (not an `m = 0x80` local) gives retail's fresh-register and
  (`adds r1,r7,#0; ands r1,r0`) — 146 -> 178. Repeat the full rec expression; ternary args.
- Last r5/r6 swap (rec pointer vs `a & 0x7F`) fixed by comparing against `u16 cardId = 0x1482;`
  instead of the literal (permuter find): the extra local changes global-alloc priorities.

### sub_080E64BC — insertion sort: union record copy, pointer walk, u32 key + (u16) compare
- Record temp as a file-local `union { struct Rec r; u32 w[2]; }` (aligned, 8 bytes) lives in
  r4/r5 like retail; pointer walk (`cur`, `p = cur - 1`) — index forms changed size.
- Key loaded once into a local before the inner while; increments `cur++, i++` in the for header.
- `u32 key` holding a u16 load, compared as `p->unk0 < (u16)key`, splits the load register
  (`ldrh r0; adds r3,r0,#0`) and freed r3 for `i` (u16 key: 151; u32 without cast: 62).

### sub_080D65DC — one local reused for two call results
Reusing `hdr` for both `sub_080DD78C(a)` and the later `sub_080DD7C4(a)` result made the
pseudo span two blocks, so it got r2 at both sites: retail's `adds r2,r0,#0` after each call
and `adds r1,r2,#0` before the copy (separate `pal` local tied it to r1): 130 -> 163, then
old_agbcc fixed the remaining reg choices -> 172. Callee `sub_080D650C` must be seen with u32
last params (u16 makes the caller narrow: 122).

### sub_080618F8 — u32 bitfield view shortens a param's live range (alloc priority)
A param/shared-constant r4/r5 swap was a 1-2 insn priority gap (b: 4 refs/68 live vs the
doubled-live 0x7F constant). The header's `u8 unk33_4:1` test emits a QImode extract plus a
pre-flow lsl/lsr #24 zero-extend pair in the stretch where only b is live; re-declaring the
bit as `u32 unk33_4:1` (file-local overlay view) drops them, b's live length becomes 66 and it
wins r4. Final code for the test is identical (`ldrb; lsls #27; cmp; bge`). Use
tools/decomp/agbcc-debug/pri.py to read priorities.

### sub_080AFDE0 — 2-row tile gauge: pointer walk, plain constants, `p++, i++`
Base pointer set before the loop with `p[0]` / `p[0x20]` stores reproduced retail's literal
load before `movs r4,#0` (indexing by `i` loaded it after). Plain constants 0x90AC/0x90AD let
the compiler derive `adds r7,#1` itself (a `v`/`v++` local was worse). `p++, i++` order: 144
(`i++, p++`: 142).

### sub_080E0DDC — assemble from matched siblings
Outer structure copied from sub_080E0EA4 and inner body from sub_080E0CB8 (same file-local
overlay with the packed `u16 unk08_10:8` straddling field): 127 -> 200 in one pass. Plain
`s32` count-up loops; the draft's hand-written `s16 n` down-counter caused the size mismatch.

### sub_080E2B1C — OAM pointer in two statements; load buf inside the loop
- `p = (u16 *)OAM; p += i * 4;` stops CSE folding `(i*8 + 0x07000000) + 2` into a new
  `0x07000002` literal (one-expression `&((OamEntry *)OAM)[i].attr0` did).
- Loading `buf = gData_03000040.unk1BC` inside the loop adds two first-pass hoists, lowering
  loop.c's move threshold so 0xC00 is hoisted in the rerun pass instead -> retail's
  zero/index/0xC00 constant order (fragile: it passed at exactly 44 >= 44).

### sub_080EEF60 / sub_08059F90
- EEF60: a plain (non-volatile) `u16 *reg = (u16 *)REG_ADDR_SOUNDCNT_H;` local avoided the extra
  `ldrh; adds` copy the volatile macro forces. `u32 snd; snd &= ~0x3300;` keeps the 0xFFFFCCFF
  literal (u16 narrows it to 0xCCFF). Field read once into `u16 prev`; stores re-use the field.
- 59F90: assembled from CheckUnk02022250EntryReady / IsUnk02022250RecTarget — record pointer in
  steps (x*0x50, then bank*0x2B08, then + base); the early-return branch keeps the full array
  expression (a `rec` local there put it in r2); one combined tail condition with `return 0` last.
- Score by instruction diff (agent's tv2.py) is a better sweep metric than bytes: the 58/96
  draft was really 17 instructions off.

### sub_080D84D0 / sub_0809A9EC
- D84D0: circular search — plain `for (i = 1; i < 0x30; i++)` with `(pos + 0x30 - i) % 0x30`
  (loop.c builds the down-counter); the bit test as one ternary inside the `if` gave retail's
  duplicated high-branch tail. The draft's nested `do { one = 1; } while (0)` was unnecessary.
- 9A9EC: byte flag load merged into the `and` only via a data symbol (new SET_DATA
  gData_02028200); `(rec = &gData_02028200)->unk2` assigned twice per iteration stops hoisting;
  `(u16)(T | (tile = ya))` keeps the OR in 32-bit mode while still emitting lsl/lsr.
- 26B94 (86/158, parked): every natural loop is strength-reduced; retail's increment is one
  loop.c doesn't recognise as `i + 1` — open problem.

### sub_080C96AC / sub_08023978
- C96AC: an early `if (cond) break;` at the top of a for/do loop gets rotated to the bottom by
  stmt.c expand_end_loop (duplicated exit test); write `if (!cond) { body } else break;` to keep
  retail's shape (~70 bytes). `(u16)((s16)(expr) | (s16)0x8800)` keeps 0xFFFF8800 + narrowing.
  A u16 temp `x = cnt + j * 0x38` lets loop.c build the shifted counter itself.
- 23978: repeat the full rec expression for every read (no `v`/`rec` locals): 167 -> 205. For a
  switch tree that must be `cmp #15; bne default; b call`, put `case 15` first with its own copy
  of the shared call so cross-jumping merges it into the later copy (205 -> 208). `s32 b` for
  signed asrs/bgt; range check as two tests with a named `lo` constant (sibling idiom).

### sub_080D1C48 — callee prototype must not narrow; u16 local narrowing
- Retail never truncated args 2/3 at the call sites (one is wider than 16 bits), so
  `sub_080E3764` becomes `(u32, u32, u32, u32)`; its definition keeps the narrowing internally
  with `u16 b; b = shape;` as the FIRST statement (after `cc = c`: 222/496).
- `c1 = c * 128 + 0x100` in a u16 local gives retail's lsl/add/lsr; the 4th arg inline in both
  calls lets CSE share 0x01000000. Entry pointer copied from the callee's
  `(T *)(count * sizeof(T) + (u32)buf)` form fixed every reload-register diff at once.

### sub_080C3FFC — byte overlay instead of a :3 bitfield for `ldrb`
`unk00_0:3` always compiled to `ldr` (both compilers); retail's `ldrb; lsls #29; lsrs #29`
came from a file-local `struct { u8 unk00; }` overlay read as `(u32)(OV.unk00 << 29) >> 29`
(same as sibling sub_080C3C2C, minus its cast). A separate `xs = x << 16` local gave retail's
`adds; lsls r7`. Rewritten on the sibling's structure (106 -> 184).

### sub_080C1788 — local base pointers; signed counter + `[count + i]`
`bb = &gData_0200BBB0; aa = &gData_0200A2A0;` kept the bases in r7/r6 with no in-loop reloads.
`for (s32 i = 0; i < n; i++)` with `[count + i]` let loop.c build retail's down-counter plus a
2-byte pointer walk (unsigned `i` or `count++`: size mismatch; 28 -> ~175). Position as
`(i + 2) << 20` instead of a running `pos`. `(u16)(...| 0x3800)` on an arg the prototype takes
as u32 still changes how the constant reaches a register.

### sub_08002090 / sub_080908CC
- 02090: all-u16 coordinate locals let the compiler derive retail's `lsrs #18` / 0x30000 mask
  and the odd r8 7-mask itself (no `m` trick); unpack as `buf[0] = (u16)w; buf[1] = (u16)w >> 8;
  buf[2] = w >> 16; buf[3] = (u16)(w >> 16) >> 8;` (mutating `w` was 2 insns off).
- 908CC: keep the original sign in `value = n` before abs; sign call inside the `for (;;)` loop
  so loop.c hoists the `lsls #16` (do/while + call after loop spilled it); a separate
  `u32 hi = y << 16;` won the alloc-priority race that in-place `y <<= 16` lost (pri.py).

### sub_0801C80C / sub_0802A108
- 1C80C: index as `unk5610_slots[i * 11 + j]` with `for (j = 0; j <= 10; j++)` so loop
  strength reduction builds `i*11 + (r9 + 0x5610)` (a `p = &slots[i*11]; p++` pointer folded
  to one literal). Loop bound comma-expression copied from sub_0804FFC0.
- 2A108: return-block placement after jump.c merges identical returns (the first examined is
  removed). Have switch cases set `r` and end with `return r;` (reload's USE marker delays the
  merge), put `else { return 0; }` between the switch and the `return r`, and don't make
  `return r` the last statement: cases then fold into the earlier `return 1`, default into the
  final `return 0` (direct case returns: 162/176).

### sub_080B3230 / sub_080B3314 — (s64) slot index blocks CSE of the slot multiply
Built like sibling sub_080B3AE0: `(s64)gData_0200BBB0.unkE188.bits.slot` as the slot index makes
the compiler redo the `>>28` and `*0x70C4` per use (retail keeps only `word<<13` in r9). A separate
`idx = lists.unk12E8[kind][pos];` statement before taking the entry address loads the index before
the re-multiply (88 -> 0 insn diffs). `entry` is uninitialised on the untaken path, as in retail.

### sub_080B3A0C — mirror of sub_080B3AE0
Copying the matched mirror's file-local slot overlay and `(s64)` slot macro word for word
(25 -> 212 in one pass) beat any pointer-local rewrite: the per-access `lsrs #28; lsls #2; add`
sequence needs the full expression at every access.

### sub_08085150 — `switch ((u8)(u16)bitfield)` with in-place increment (sibling sub_08099AB8)
Switching on `(u8)(u16)gData_02028160.w00.bits.unk09` and incrementing the field in place keeps
the read live; without the double cast the compiler knows the field is 0 in case 0 and folds the
store to a constant (size mismatch). One `s32 x` local reused for call result and width
(`x = f(str); x = (0xE0 - x) / 2;`) gave retail's r4/r5. `default: return 1;` last.

### sub_08079200 (1072 bytes) — full expressions replace dead pointers and `e` locals
Repeating `gData_02022250.bank[..].rec[..].unk24_id` in full replaced a dead
`pre = &bank[0].rec[...]` assignment (retail's add order), and repeating the
`lists.unk28A4[i]` read for both the `& 0x80` bank and `& 0x7F` record index (no `u8 e`
local) fixed an r8/ip loop-invariant swap: 1029 -> 1072.

### sub_0809A1E0 (724 bytes) — PRE splits a loop counter; share it with a later loop
old_agbcc's PRE (gcse/lcm.c) hoisted loop 1's `i - 1` to the outer body top and split the counter
into two regs. Counting loop 1 up with the same `y` that loop 2 computes `ny = y + 1` from keeps
the latch increment in place; loop.c then reverses it into retail's `movs r5,#19 ... bge`.
Also: `u16 tile` (retail ldrh), a separate `out` dest pointer for loop 2, and gfx pointers assigned
inside the call args (`f(dst, gfx = gData_..., ...)`) to fix pool-load order. 673 -> 724.

### sub_080981B4 (848 bytes) — mask pseudo set in an earlier block
Retail's `adds r0,r5,#0; movs r1,#127; ands r0,r1` (copy, rematerialised constant) came from
`mask = 0x7F;` set once near the top (a different block) and used only in `rec[id & mask]`:
regmove can no longer tie the and's output to a dying constant reg. `u8 low = cur & 0x7F`
before the call gave its own QImode constant. End section: full rec expression instead of a
`g` local + `m = 0x7F; m &= ...` scaffolding fixed an r3/r4 swap. 788 -> 848.

### sub_080F2334 / sub_080197A8 / sub_08032CE4
- F2334 (SDK copy-to-stack-and-run): an unrotated loop (branch to a bottom test) in library code
  means `-O1` (`/* match-flags: -O1 */`). Call through a function pointer to get
  `bl _call_via_r3`; mask the thumb bit in two statements for `movs #1; bics`.
- 197A8: reading the list entry twice (`hi = e[i] >> 8; id = e[i];`) beat one `u16 e` local.
- 32CE4: the existing packed `union UnkArg_08039FF4 *` arg gave retail's ldrb/ldrh access; a
  two-pointer local pair (`struct { Bank *cur, *next; }`) closed the last 25-insn regalloc diff
  (permuter find; artificial but load-bearing, commented in source).

### sub_0800250C — counting loop for a 2-step column draw; unsigned modulo type
`for (i = 0; i < 2; i++)` with `0x1B - i * 5` columns let loop.c build retail's down-counter
plus step-5 offset and hoist the 999 constant first. `u16` time fields give the unsigned modulo
(the draft's `s32` gave the signed libgcc call). Operand order in only the first call
(`(pal << 12) | (h % 10 + 999)`) computes the shift before the modulo call.

### sub_0808C2F8 (764 bytes)
- Switch on the classification expression itself cast to `(s32)` (switching on a `kind` local
  added a copy; no cast gave unsigned compares). `u8 kind` for a plain `lsls #5`.
- One `u16 *row` reused for three different destinations fixed r4/r5 swaps; loop counter `y`
  shared between the tile loop and final loop (PRE lesson from sub_0809A1E0).
- Callee result used without a `3 &` mask through `((s32 (*)(u16))f)(id)` (sibling idiom) gave
  retail's `ands` operand order. Draft bug: `row[x] = tile += 1` vs retail `tile++`.

### sub_08064FA8 (792 bytes) — duplicated fallthrough case body shifts alloc priority
Repeating the 0x1406 case body in 0x13F3/0x13F0 instead of falling through (cross-jumping merges
the copies back) raised `f4`'s refs above `side`'s, so global-alloc gave f4 r5 like retail
(fallthrough: 432/792). Re-reading the field for `side` and `low` instead of a shared `x` local
let the 0x80 constant reg be tied in place (regmove otherwise copies x). Retail's
`ldrX r0; lsls r1, r0` load-then-shift-into-another-reg is an old_agbcc tell. `s32 b` (asrs).

### sub_080903E0 (612 bytes) — block-scoped per-case locals
A function-wide `pos` became one global pseudo with the wrong register; wrapping each mode case in
`{ u32 pos = i * 11 + 0x65; ... }` gave each its own pseudo (419 -> 538, also fixed a loop r5/r6
swap). Final loop: `off = 0x220 + i * 0x28;` inside a count-up loop lets loop.c strength-reduce
it after the hoisted constants (a user `off += 0x28` put the init first: 603). OR operand order
per call (`pos | (y << 16)` vs `(y << 16) | pos`) picks in-place `orrs`.

### sub_080856C4 — sibling of sub_080AD870; `% 16` bitfield store; split pointer offset
`OV->hi = (a >> 8) % 16;` put `movs r1,#15` before the address load. One `u16 idx` reused for
all three ternaries gave retail's `movs r0,#10/12; adds r6,r0` copy. `i = 0;` before the `add`
computation then `for (; i < 4; i++)` avoided a PRE counter split. `pp = tbl; pp += 0xC0;` as two
statements kept the offset out of the literal. Draft had a mutate.py bug (`++dst; *dst = ...`).

### sub_080B7464 — quicksort with a comparator callback; preheader pointers vs loop thresholds
- The comparator is an indirect call through `CmpFn gData_02019D40` (agbcc emits
  `bl _call_via_r3` itself — never call `_080F23DC` directly). A `CmpFn *nv = &gData_02019D40`
  local fixed the tie-break allocation (direct call: 238).
- Retail computes `&row[j]` before the hoisted `a*0x70C4` multiply because loop.c only moves the
  multiply in the rerun pass (threshold -= 3 per move). Explicit preheader pointers in an
  `if (j <= hi) do { ...; pj++; j++; } while (j <= hi);` loop reproduce it; `pj = row - (-j)`
  gives the `adds r6,r0,r7` operand order (`row + j`: 258).

### sub_080C1508 — block-local pointers steer a register preference
Retail's `adds r4,r5,#0` copy in part 1 only appeared once part 2 used its own block-local
`u16 *row2` (r4) before assigning the shared `tile`: tile then preferred r4, so part 1 needed
the copy. Pass the table data symbol straight to the part-1 calls (one shared table local gave
the wrong regs). `if (n != 0) { i = n; do {...} while (--i != 0); }` gave retail's
`cmp r6,#0; beq`. Draft's `gData_*_c` rename hack zeroed the literal-pool pointers (-16 bytes).

### sub_080DEE70 — keep an XOR in SImode for reload's move2add
Retail derives -2 as `subs r0,#0x4C` from the 0x4A already in r0 (reload move2add), which only
fires if 0x4A was set in >= SImode. `(gData_080000AE >> 8) ^ 0x4A` got narrowed to HImode; routing
through a `u32 region` assigned inside the expression (`(0 - ((region = x >> 8) ^ 0x4A)) >> 31`)
kept SImode and fixed the load order. A 10-bit field straddling bytes +0x0B/+0x0C as one packed
`u32 :10` reproduced retail's split `ands #0xF; lsls #4` store.

### sub_080117A0 / sub_080202DC
- 117A0: full `bank[hi].rec[idx]` expressions (no rec local) fixed the record add order; `u8 bit`
  (not u32) for the single-bit temp moved `a`/0x2B08 into retail's r2/r3; `m = 0x3F` right after
  the `bit` load placed `movs #63; mov ip`; `& m` on the 6-bit store reuses ip.
- 202DC: dropping the mutate.py `(a & (m = 0x80))` mask-in-expression scaffolding and copying the
  sibling's `(u16)(field & 0x80) >> 7` macro matched on the first try (394 -> 502).

### sub_080E3574 — sibling of sub_080E3764 (OAM add)
Copied sub_080E3764 verbatim and changed only the two spots where the retail asm differs: the
`dhi = d >> 16;` before `dlo = d;` order and the callee/argument order (`sub_080E2D24(aff, dhi,
dlo)`). Draft's narrow params, early returns and `&buf->entries[..]` indexing were all wrong.

### sub_080617EC / sub_080DF700 / sub_0801A600 / sub_080AB268
- 617EC: indexing a ROM table through its declared struct type (new `u16 unk2` field in
  UnkRomPair_097D6830) allocated differently from a file-local cast-macro overlay (257/266).
  Call a `u8` callee through `((s32 (*)(s32))f)` to skip a zero-extend.
- DF700: block-local base pointer + offset temp (`u8 *q = ...; s32 o = px + py * 8;
  q[o + (tile << 6)]`) fixed sum order and stopped `py*8` hoisting; undo mutate.py's swapped
  `px = 0; bx++`.
- 1A600: block-local `w`/`t` temps (`t = (c & 0xFF) | K; f(w | t)`) keep retail's association
  (inline, combine hoists K outward); a 2-case switch on a table read fixed an r1/r2 compare.
- AB268: a redundant `& 0xF` on an already 4-bit value adds pre-combine insns inside `slot`'s
  live range, lowering its global-alloc priority just below a loop-hoisted pseudo so it spills
  to `[sp,#4]` like retail (without: 400 bytes).

### sub_080A6634 (538 bytes) — write a shared switch tail out in every case
Retail had one shared tail (copy loop + count + optional suffix) that the `%` case reaches by
`b` and the `$` case falls into, with `default` placed after it. Writing the full tail in both
cases, each ending in `break`, let cross-jumping merge them back into retail's layout and removed
a pre-test copy on the copy loop that a shared-tail-after-switch / `hit` flag form produced
(262 -> 538). Retail quirks kept: `$` advances fmt only 4 times; `s` stale for some values.

### sub_0807FC98 (538 bytes) — reach an object through its parent overlay
Retail derives 0x02028160 as `r4 - 0x4C` from the 0x020281AC literal: declaring the object as a
member (`obj` at +0x4C) of a file-local `gData_02028160` overlay and taking `obj = &OV->obj`
made both addresses symbol+offset (439 -> 526). `do { kind = t; } while (0);` then swapped
kind/p into retail's r6/r7 (same idiom as sub_0807F350). Modelled on sibling sub_0807D24C.

### sub_080C395C (720 bytes) — function-scope `w` for global alloc; block-local table base
A `u16 w` used across several blocks at function scope goes to global alloc; block-scoped it was
local-alloc tied to `x` (extra `adds`). String addresses as `gData_0946C858 + off` let the
compiler form retail's `subs r7,#6` / `adds rX,r7,#0xA02`. `base = tbl; ent = &base[i];`
block-local loads the symbol before the index shift (713 -> 720).

### sub_0807EEC4 (744 bytes) — reuse a dead loop variable for a tail value
A separate tail local landed in a caller-saved reg and was spilled (sp #28 vs retail #24);
reusing the dead row variable `x` (r8 in retail) closed it (735 -> 744). Casting tail calls
through a `(u32, u16, u16)` function-pointer type made the constants halfword (retail's
`movs; lsls; adds` copy form). `(u8)` on inner bit tests keeps the `1` mask block-local.

### sub_080D6EDC — a reused generic pointer kept alive across a loop
Reusing one `void *ptr` (VRAM, then the map table, live through the loop in r6) kept `dst` off
r6 and gave retail's `adds r3,r6,#0` copy (a plain `dst = VRAM` was CSE-tied to the constant's
reg). Count-up `for` loops (y shared between both) let loop.c reverse them with the start value
emitted after hoisted constants. `src = tbl; src += 4;` reused for the palette pointer gave the
unfolded `ldr; adds #8` and raised src's alloc priority (permuter find).

### sub_0807AD7C, sub_0807F6D0, sub_080DF5F0 (Haiku sibling-copy trial)
All three were found by `find_siblings.py` (shape 1.00 / 1.00 / 0.89) and matched by a Haiku
agent in 3–9 tool calls: copy the matched sibling (sub_0807CCE0 / sub_080DF228), swap the
callees, fix the one differing constant (`0x70` in the hi==6 case of sub_0807F6D0). For
sub_080DF5F0 the queued draft's 16-bit mask shape was kept and only the sibling's block-local
`base`/`idx` 8bpp store was grafted in.

### sub_080DA438 / DrawPackedTileMapEntries (Sonnet escalation, 107 → 228/228)
Haiku stalled at 107 tweaking the draft. Sonnet rewrote it in the sibling DrawBgTilemapRecords
(sub_080DC594) style. Decisive: compute the VRAM base inline in each `dst =` assignment
(`dst = (u16 *)(VRAM + ((e >> 8) << 11))`, `+ 0x800` in the `y > 0x1F` branch) with no
base/off local — loop.c then hoists `(e>>8)<<11` into ip like retail, and the stack spills vanish
(a hoisted local gave 71). The record pointer must be `&d->data[d->count + 4] + list[0] * 16`;
folding `list[0]*16` inside the index gives 59.

### sub_080B0EB4 / AppendUnk0200A2A0OamColumn (Haiku 254 → Sonnet 256/256)
Size came from the sibling AppendOamPanelFrame: keep the high halfword as `u32 hi = 0x40` used as
`hi << 16` / `(hi + 4) << 16`, not folded literals; `x -= step` without a `(u8)` narrowing. The last
2 bytes were a register swap of the two loop temps (i*3+0xA0 / i*3+0xA2): it flipped only with
**both** the statement order (`z = 0xA0 + i * 3;` written before `y`) and swapping which call
consumes which local. Either change alone stayed at 250–254. The permuter sat at score 10 for 8 min;
a 28-variant hand sweep found it.

### sub_080026DC (Haiku 260 → 436, Sonnet → 532/532)
Haiku fixed the size (u16 code in branch A, block-level `u16 code2` in B, fall-through
`if (nx <= 0x5C) {...} else ok = 0;`). Sonnet's structural levers, from the sibling sub_080028F0:
`ok2 = 1` after the `p = ...` load (+16); pass the code to the unprototyped `sub_080DE6C8(code)` —
retail loads it into r0 even though the callee ignores it (+34); `code2 = (ch << 8) | p[1]` with no
cast (+37); a separate pointer `q` and `nxa` for branch A (fixes the last p/nx swap, +9).

### sub_080A0408 (Sonnet, 163 → 168/168)
CSE equated a constant `m = 1` with the call result just compared `== 1`, so retail's `movs r0,#1`
became a register copy. Fix: use `m` (u32) on only ONE of the two ORs and a literal `1` on the other
(`x = m | O->unk4D7C; y = 1 | O->unk4D88;`, u16 x/y). Found by a 256-variant type/operand sweep.

### sub_0807C78C (Haiku 339 → 546, Sonnet 604, Opus 684/684)
Retail loaded constants 0x138/0x400 into a temp then copied (`movs r1,#156; lsls r1,#1; adds
r4,r1,#0`); without the copies the build was 4 bytes short. Calling through the sibling's cast
`((void (*)(u32, u16, u16))sub_080E2DF4)(...)` narrows the args to u16 and restores the temp+copy.
Then writing `(z << 16)` in both calls instead of folding `z <<= 16` into the first shortened z's
live range and fixed the right/z (r7/r6) swap. Sibling sub_0807EEC4 used both forms.

### sub_080A4980 (Haiku 204 → 208, Sonnet 300/300)
The draft's `do { } while (0)` wrappers were not standing in for anything: once the packed argument
was written `obj->unk4C4 | (obj->unk4C6 << 16)` (low half first) instead of `(hi << 16) | lo`, agbcc
formed the pointers and loads in retail order and every regalloc diff vanished, wrappers removed.

### sub_080A0164 (≈2100 variants over several tiers; Opus 676/676)
All earlier variants assumed the source tested `t & a`. The original tests the constant bit:
`if (OV->u4D70_0 == 0 && ... > 0x3D) OV->u4D70_0 = 1;` with 0x4D70 as `u8 u4D70_0:1; u8 u4D70_1:7;`.
In case 1 CSE knows `a == 1` and substitutes the register holding `a` for the constant, which is
where retail's operand order came from. **Lesson:** when a switch case ANDs/ORs with a register equal
to the case value, try the literal constant (or a bitfield) before operand-order variants.

### sub_0808B51C (Haiku/Sonnet no gain, Opus 704/704)
The draft's `do{do{...}while(0)}while(0)` stood in for a **struct member**: gData_097F3D14 is a
struct of two `s32[2]` tables; `((const struct { s32 a[2]; s32 b[2]; } *)gData_097F3D14)->b[i]`
(COMPONENT_REF then ARRAY_REF) expands as base + index + 8, giving retail's unfolded `adds r2,#8`.
Then: `v = cur * 120; v = v / secs;`; a separate text pointer `t2` in the `unk5631_3` block
(pri.py: x priority 8333 beat the merged text pointer 2142 — splitting reorders global alloc);
bitfield store `->unk20E_4 = v` without the `& 0x7F` mask fixed the final address order.

### sub_080B7C4C (Haiku found a draft bug; Sonnet 416/416)
The queued draft stored through `slots[0]` instead of the current slot — its 274 score was a
coincidence. With the semantic fix, the sibling sub_080B9B90's `(s64)` cast on the FIRST slot-index
use (`&gData_0200BBB0.slots[(s64)gData_0200BBB0.unkE188.bits.slot]`) kept the index shift live for
the later call argument and gave retail's register assignment.

### sub_0806E22C (Haiku found u8-key bug; Sonnet 256/256)
Dropping the hoisted `key = gData_087A8624[b]` local and comparing `tbl[i].unk0 == gData_087A8624[b]`
inside the loop condition stopped the compiler reusing the table-address register in the second
loop (retail reloads `ldr r6,=087A8624` there). That one change also removed the need for the draft's
`(u8)(flags | 1)` and `do { found = -1; } while (0)` hacks; `u16 flags` with plain `|=` gives
retail's narrowing pattern by itself.

### sub_080C6604 (two Opus passes + Haiku/Sonnet; Opus 296/296)
cse reused the compare value `w >> 26` in the else branch (retail re-extracts `lsrs #26; subs #4`).
Fix: compare through a narrowing — `u8 hi = w >> 24; if (hi >> 2 <= 3)` — so cse records
`(lshiftrt (zero_extend (subreg:QI ...)) 2)`, which it cannot merge with a plain `w >> 26`; combine
later simplifies the compare to `lsrs #26; cmp #3`. Both branches then extract `w >> 26` afresh, which
also gives retail's post-branch copy. **Lesson:** to stop cse reusing a compare value, route the
compare through a narrower type.

### sub_080ADC6C (Haiku found 3 draft bugs; Sonnet 560/560)
Draft bugs: u16 x lost the position half; unsigned divide where retail calls signed `_080F240C`
(`(s32)` the dividend); narrow p/n. Match levers: read the globals directly first, then take base
pointers `bb = &gData_0200BBB0; a2 = &gData_0200A2A0;` and use them for every later access (gives
retail's base copies in sl/r9); one `%` with a nested-ternary divisor instead of three `%` sites;
a separate `u16 t` temp for the rounded value; `(p - w) * count` operand order.

### sub_08090A28 (Haiku no gain, Sonnet 289, Opus 316/316)
Loop 1: `y = w >> 8; y = (y & 0xF) | ((y >> 4) << 8);` shares the byte. Loop 2: swap the roles of x/y
(the second load into y, the index into x) to free r3 for 0xFFF; compute the store address into a
fresh loop-local pointer before the value (`map = (u16 *)VRAM; p = &map[(u16)(x + a)]; ... *p = y;`).
Last 2 diffs: the load landed in the address's reload register because combine folded the mem into
the shift `(ashift (subreg:SI (mem:HI)) 16)`. A volatile read (`w = *(vu16 *)src;`) is never merged
by combine, so the `ldrh` stays its own insn in retail's register. **Symptom:** "load lands in the
reload register instead of the shift's output register".

### sub_08004078 (Haiku 305 → 312, Sonnet structure, Opus 460/460)
The `f1 << 24` temp outranked mode because regmove's fixup_match_1 tied the IOR result to the dying
temp in `(0x70000 | (f1 << 24)) >> 16` (extra set + use). Writing it like sibling sub_08004244 —
`hi = f1 << 24; arg = 0x70000; arg |= hi; arg >>= 16;` (constant as the OR destination) — leaves the
temp with one set, so it spills as in retail. First call `arg = (hi >> 16) | 8` keeps shift-then-OR.
Removing mutate.py's do-while wrappers on `k = 1`/`p = str` dropped k below mode. Needs old_agbcc.

### sub_080BE55C (≈1200 Haiku/Sonnet variants; Opus 192/192)
Four separate causes: (1) old_agbcc; (2) `u16 pal; pal = d ? 4 : 7;` — a ternary gives ONE spill
store at the join, `if` gives a store after each set; (3) do the whole tile sum in each branch
(`if (c <= 19) tile = c % 10 + (c / 10) * 32 + tile; else { s32 t = c - 20; ... }`) instead of
col/row locals live across the join — local-alloc then picks retail's regs and jump2 cross-jumps the
tail; (4) an early `ldr r1,=table` before the index means the base is a SYMBOL — a literal-cast
address is folded into the add. Added gData_097F2D84 to asm/data_symbols.s.

### sub_080B6048 (Haiku/Sonnet 224 / 40 insn diffs; Opus 326/326)
Unfolded `adds r0,r6,#4; adds r0,r2; ldrh [r0]` before the index: agbcc's ARRAY_REF expansion puts
`base + bitpos/8` in a register when the outer object is BLKmode and the element is 2-aligned — make
the field `u16 e[N][2]` (a u16 row, not a struct {u16,u16}, which is 4-aligned) with total size not
1/2/4/8. `other = (bank + 1) & 1` inside the loop (loop.c hoists only the plus after the entry test);
call sub_080AA57C through a `(u32, u16)` cast (retail passes the value unextended);
`lo = unk18EE >> 4; x = ((unk18F0 & 3) << 12) | lo;` ties the IOR to the <<12 value.

### sub_080B3480 (Haiku 476, Sonnet 501, Opus 776/776)
Retail shared the `lsl #14` of a 12-bit field but recomputed the `lsr #20` in the equal arm: cse
follows the beq and reuses an identical extract. Read the compare side through a WIDER field with the
same top bit and shift the difference: `(OV->l.lo >> 6)` where `lo:18` covers the 6 flag bits plus
the count. cse sees `(lshiftrt ... 14) >> 6`, combine merges it to `lsrs #20`, and the arm builds a
fresh one. Then: index into a local before the slot address; block-scoped `ram = &gData_0200A2A0`
pointers per block (a function-wide one was spilled); reuse `row` for the first arg; drop a named `n`
local that outranked `row` (12/28 vs 12/36 refs/len).

## Session levers, 2026-11-27 (GX Duel Academy long-tail rounds)

- **Dead pass-through argument (unused-param lever).** Symptom: one scratch register differs at entry (`ldrb` into r1 vs r2). Cause: local-alloc tie-break; the incoming r1 is free. Fix: add a second parameter and forward it to an existing call. It is already in r1, emits no code, and keeps r1 live so `find_free_reg` skips it. Matched `sub_0803DCE0` (772/772). The reload-scratch variant (r1 live so `spill_regs` becomes {0,2}) matched `sub_080528B0` (232/232).
- **Split one local into two per-site pseudos.** Symptom: cyclic rotation among callee-saved registers, or one value needed in two registers in two loops. Fix: `id`/`id2`, `flag1`/`flag2`. Matched `sub_080580E0` (416/416) and `sub_0804E0C4` (612/612).
- **Loop-local base copy (`b = p;`) splits a live range.** Symptom: base lands in ip/sl instead of retail's split (entry reg + loop copy). Fix: assign a loop-local copy in the preheader. Matched `sub_08044CC0` (248/248).
- **Fold a pointer assignment into the address (comma).** Fix: `ARR = (p = base, p[i + 9]) >> 11;` makes the giv init and the pointer def the same expression. Matched `sub_0803912C` (466/466).
- **SImode constant with life 1 stops loop.c hoisting.** Symptom: compare constant hoisted into r9 plus prologue moves. Fix: assign to a `u32` temp inside the `&&` chain (`&& (t = gData_X[id]) == 0x1193`), so its only use is the compare. Matched `sub_08051F10` (560/560).
- **Redundant set of a REG_EQUIV symbol local.** Symptom: a base pointer's priority is just below its rival and no shape changes it. Cause: `local-alloc` doubles `REG_LIVE_LENGTH` once per set-insn carrying `REG_EQUIV`. Fix: add a redundant `p = &gData_X;` at the top of the loop body; CSE deletes the store, but the flow-time length is multiplied. Matched `sub_080332D4` (156/156): p 136 -> 276, priority 735 -> 507, p moves ip -> r8.
- **Nested `do{}while(0)` weights `REG_N_REFS` by loop depth.** Fix: 5-6 nested `do{}while(0)` around a branch-free statement; no code emitted, but the pseudo outranks its rival. Matched `sub_0804B700` (232/232).
- **Duplicate the tail per case so jump2 cross-jumps it.** Fix: write the increment + return inside every case (nothing after the switch). Matched `sub_0802EFAC` (376/376).
- **Cross-jump survival: fallthrough + label order.** Fix: make each tail the fallthrough of its conditional (`if (len == 0) goto retN; return len;`) and emit constant-return blocks after both tails. Matched `sub_080DE75C` (330/330); hybrid shared body + hoisted value matched `sub_080430AC` (392/392).
- **Three-step u32 address split for two-literal pool loads.** Fix: `row = (u32)base; row += 0x5610; p = (u8 *)(idx + row);` with `idx = i * 11`. Matched `sub_08049944` (298/298).
- **Redundant `& 1` on a 1-bit bitfield.** Symptom: a stray `movs rX,#1` must sit in one block and the AND destination must tie to it. Fix: put a redundant `& 1` on the 1-bit field inside a flags word so the constant-1 pseudo starts there and dies later. Matched `sub_0803BE9C` (412/412).
- **HImode bitfield declaration for counter fields.** Fix: `u16 name:4` (HImode), not `u32:4`. Matched `sub_0804EB18` (290/290).
- **Two-literal symbol + offset string pair.** Fix: `sub_080E1F00(buf, _09468766, _09468766 + 0x3562)` emits two pool words + `adds`; a single folded literal cannot match. Used in `sub_08054F48`.
- **`(u8)(id) >> 7` as an anti-CSE guard.** Fix: compute the bank index through a cast so it is not the same expression as other uses, stopping cross-call CSE that forces an extra callee-saved register.

Added 2026-12-03 (sub_0800FF40 matched):
- **Loaded field that must live in an unnamed temp pseudo:** do not hold it in a named local (`v = rec->field;` ties the lsr destination to the shifted source through regmove). Read the field once per use with literal masks and no `mask`/`mask80` locals: `bank = (rec->unk30.f.cardKind & 0x80) >> 7; id = rec->unk30.f.cardKind & 0x7F;`. cse merges the two loads into an unnamed pseudo with a different local-alloc priority, which gives retail's `lsrs r2,r0,#24` + `adds r0,r2,#0` copy and the `lsls #16; lsrs #23` bank extract. The `u16` view of the field (not the `u32` word view) is needed here; keep the `do { y = rec->...unk30_20; } while (0);` wrap on a third extract (sub_0800FF40).
- **In-place narrowed param kept as a separate copy (`lsrs r1,r1,#16; adds r6,r1,#0`):** declare the parameter `u16`, then put the copy chain and the first use in ONE `do { s1 = id; s2 = s1; idx = id & 0x7F; } while (0);`; later uses read the copy `s2`. The use of `id` inside the loop keeps the narrowed pseudo alive at combine time (no merge into `lsrs r6,r1,#16`); a do-while *between* the copy and the AND would block regmove `optimize_reg_copy_1` from rewriting the AND onto the copy, and no do-while at all lets cse1 flip the copy (sub_0802C610).
- **Swapped registers of two live values decided by `set_preference` operand order:** in `(u16)(attr | (val % 10 + 0x12))` the first `ior` operand gets a preference for the call-argument temp's register (global.c `set_preference`, merged by `expand_preferences` when the other value dies in the insn). Put the long-lived value first (`attr2 | (...)`) to move `pal` to r2 and force `cnt` to r12 (sub_080993B4). Keep the single-statement `do { } while (0)` wrappers: they raise the loop-depth-weighted ref counts that set allocation priority; `hi = (u16)hi;` inside loop 1 stops gcse hoisting `hi << 16` there.

Added 2026-12-03 (sub_0801A36C, sub_08003CFC matched):
- **Record lvalue macro at every site, no named mask locals:** `#define REC(x) gData_02022250.bank[((x) & 0x80) >> 7].cardRecords[(x) & 0x7F]` used at each access (no held pointer, no `mask`/`m` locals) gives retail's idx-first address order and recomputes the record pointer per block; `(u16)` params (`b`, `c`, `d`) plus literal `b & 0xFF`, and an argument built in two statements (`arg = A | (v << 25); w = (b & 0xFF) | 0x600000; f(arg | w, b);`) stop tree-level reassociation loading `0x600000` first (sub_0801A36C).
- **Narrow `u16` counters written as post-increments** (`*map++ = t++ | pal;`) give `adds; lsls #16; lsrs #16` and keep `t` in place; drop a named `w*h` local (a cse temp gets a higher regno and the retail spill order), re-read the field (`t = obj->unk2_0 + w * h;`) so two locals coalesce, use `j` rather than `i` for the inner counter to match register order, and write the last element as `{ u16 last = t + 1; *map = last | pal; }` (sub_08003CFC).

Added 2026-12-03 (sub_08010060, sub_0806C344 matched):
- **Two loops sharing a bound that must hoist differently:** write the second as `i = 0; if (i < CNT) do { ... i++; } while (i < CNT);` instead of a `for`. The pre-test and bottom test then get separate pseudos, so loop.c hoists the bottom test's bank pointer (retail `str r1,[sp]` / `ldr r1,[sp]`). For a shuffle loop, `b *= CNT; for (i = 0; i < b; i++)` with an unused counter is converted to a down-counter and gives the in-place `muls r1,r0`; `do { } while (0)` wrappers on the loop-2 statements inflated a constant's ref count and cost the register (sub_08010060). A local that retail reads before it is set is declared and left unassigned.
- **Commutative AND copying the wrong operand (`adds r0,r1,#0; ands r0,r7` vs retail `adds r0,r7,#0; ands r0,r1`):** cse1 swaps the operands so a constant-valued register ends up second, and regmove then copies the first. Read the field through the other union view (`unk30.h.unk32_4` instead of `unk30.f.unk30_20`), use `s32 m` for the mask and `u32 f` for the field (`f & m`), and build the nibble as `nib = (c >> 21) & 0xF; field = nib;` (sub_0806C344, same idiom as sibling sub_0806C578).
- **Switch whose case blocks land in the wrong order:** with a `1..20` range of labels sharing one block plus separate `0x15`/`0x16` blocks, write the two single-value cases textually BEFORE the range block; the layout (the `bgt` to the 0x16 test and the two trailing `sub_08002C4C` blocks) then equals retail. Replace an `a || b` tail with a nested `if`/`else` that calls the shared function in two places, spell `k - 1` at each use instead of a `t` local, and keep an unused `u8 pad[0x40]` local when the retail frame needs `sub sp,#0x44` (sub_08002E18).
- **Record fields read through direct global lvalues, separate pointer locals per phase (sub_0803BC28):** extract bank/kind/bit4/bit5 into locals before the first compare (no short-circuit); `>> 7` on `cardKind` gives `lsls #12; lsrs #31`; read `attack` / `pendingCardId` through a `struct DuelState *` local (gives the `off + (base+0x28)` form); put `d = &gData_02022250;` inside the loop body so loop.c hoists its own base pseudo; use a second pointer (`duel2`) in the later block and a separate id local; `do { v = REC(...).attack; } while (0);` raises the base pseudo's priority; take an address outside a `do { } while (0)` that wraps only the load to lift the loaded value's priority without lifting the pointer's; put the success path first and the error call falling into a shared `return` so jump2 cross-jumps the tail.

Added 2026-12-03 (sub_080B9E4C matched):
- **Reload scratch-register rotation decides which register two switch cases use (and whether jump2 folds them):** after `finish_spills`, a reload's candidate set is the function-wide spill set minus registers of pseudos live there, chosen round-robin from `last_spill_reg`. If a register (here r3) never enters the function-wide spill set, two cases reload into identical registers and jump2 folds their bodies (524 B instead of 592). A named-local pointer used ONCE (`ram = (u32 *)&gData_0200A2A0;` assigned right after the if/else calls in case 1, used only in the first overlay access) forces the A2A0 pool load earlier, which puts r3 in the spill set and restores retail's rotation and pool-word order. Using it at three or more sites regresses (532-536 B). Replace `(s8)` hacks on a slot index by one macro `(s64)...selectionWord.bits.slot` (sub_080B9E4C). The 'needs a pseudo in r2' wall for this function was wrong.

Added 2026-12-03 (sub_080B6710 matched):
- **Two globals that sit in the same struct:** read both fields through the struct (`gData_0200A2A0.unk18E4`, `.rowCursor`) instead of a separate extern for the second address or a pointer local; that is what gave the retail register allocation (variants with a separate extern stayed at 275/280). A dead `v = 0;` on a loop's break path stops loop.c hoisting `(v >> 1) << 5` and makes `v` spill as in retail; one `(u16)(...)` assignment avoids a double set of `v` (sub_080B6710).

Added 2026-12-03 (sub_080462BC matched):
- **Retail `adds r0,r1,#0; cmp r0,#1; bhi` after a count dispatch, and a layout with the default block after the dispatch:** write the count test as `switch (cnt) { case 0: ...; case 1: ...; default: ... }` over the 4-bit field (flow.c `merge_blocks` moves the default block to follow the dispatch compare chain) and re-read the field in the default branch (`if (ARG->unk08_0 > 1)` rather than `cnt > 1`): cse turns the reload into a copy of `cnt` in a new extended basic block, which gives the copy; `cnt > 1` loses it. Writing the default as `if (flag) { A1; A2 } else { M }` in that textual order gives retail's `beq M; b La` and the [Lb][La][M] layout without gotos; `do`/`while` + `break` wrappers and `if (!flag) { M } A` order do not (sub_080462BC).

Added 2026-12-03 (sub_0803D3A8 matched):
- **Retail loads the bank base once (`ldr r0,=gData; mov ip,r0`) and rebuilds list addresses as `base + 0x2824` in the loop with a fresh literal:** declare a function-scope `struct DuelState *p = &gData_02022250;` at the top, otherwise unused, and keep the real accesses as direct `gData_02022250.bank[side]...`. cse then rewrites the symbol as `p + 0x2824` (reg + const, unfolded) and leaves `p`'s load alone in ip. A `union DuelBank *p` indexed through `p[0]...` folds into one pseudo and never gets there. Matched siblings sub_08048ABC and sub_08032CE4 use the same idiom.
- **Constants 1 and 63 hoisted into r9/sl before a k-loop:** write the 1-bit field as `((x->f & 1) << 15) | 1` (redundant `& 1`), and use an `s32` loop counter (no `lsls/lsrs #24`, no u16 truncation on `i++`). Put the header bit first in `hdr.b | ((0x3F & hdr.n) << 1)` so the `ldrb` order matches.
- **Two side variables** (`side`, `side2`) when retail uses r1 in one case and r2 in the other; a one-statement `do { side = ...; } while (0);` raises `k`'s allocation priority (refs*log2/live_length) when a 154-insn live length otherwise drops it below a hoisted pointer pseudo (sub_0803D3A8). Found by a one-statement do-while wrap sweep.

Added 2026-12-05 (sub_080474C8 matched):
- **Bank bit that retail hoists into the inner-loop preheader (`movs r3,#1; mov r9,r3; ands; lsls r3,r0,#7` after the count test):** build the record id inline in the call and narrow the whole expression, `sub_08022034(flag ? 0x803B : 0x3B, (u16)(((i & 1) << 7) | (j & 0x7F)), 0x19)`. loop.c then hoists `(i & 1) << 7` and the constant 1 (shared with the later `a->unk0 & 1` test) out of the j loop. A `bankBit` local in the outer loop, at the top, or in the if gives 438–500/550; the unnarrowed inline form drops to 56/550.
- **`adds r0,r7,r0` vs `adds r0,r0,r7` for `j*0x50 + i*0x2B08`:** read the record fields as `gDuelState.bank[i].cardRecords[j].field` instead of `(&gDuelState.bank[i].cardRecords[j])->field` (sub_080474C8).
- **Scoring sweeps:** a `test_variants`/`match_function` wrapper that greps `instruction diffs:` misses `MATCH` results, which print no such line. Check the first output line too.

Added 2026-12-05 (sub_08071778 matched):
- **Card id stored as an 8-bit field inside a u32 bitfield word (retail `ldr; lsls #11; lsrs r1,r2,#24; ... lsrs r2,r2,#24; movs r0,#0x80; ands r0,r2; lsls #16; lsrs #23`):** declare the field as `u16 id:8` in the middle of the `u32` bitfields (`u32 a:13; u16 id:8; u32 b:11;`) and use the plain `REC` form `bank[(u16)(x & 0x80) >> 7].cardRecords[x & 0x7F]`. The two extractions then stay separate and allocate as in retail. Casts on the index (`(u8)(x & 0x7F)`, a `u8`/`u16` id local) only get close (17 or 10 insn diffs). The matched sibling `ClearKind11Targets` (sub_080204D4) uses the same struct.
- **Split `& 0x1FFF` / `lsls #3` halfword store plus `lsrs #13` byte store:** this is a packed `s32 key:21 __attribute__((packed))` at bit 3 of +2 (store_split_bit_field), not two fields. Use the real record layout from the reader sibling (`IsBetterCardMatch`): `u8 id; u8 unk1; u32 b0:1; u32 kind:2; s32 key:21 packed`. The `u32` storage for `b0`/`kind` also stopped CSE from hoisting the `& 1` constant into a callee-saved register.
- **`k = p->kind; p->kind = cond ? (k | 2) : k;` with `s32 k`** gives retail's `adds r1,r2,#0` else-copy and no `& 3` mask. With u8/u16/u32 `k` the size or the mask changes. Read the global through a pointer local (`g = &gData;`) so the switch reuses the same base register.

Added 2026-12-05 (sub_0808897C parked, progress lessons):
- **A u16 bitfield read gives `ldr` where retail has `ldrh`:** check the size of the overlay union. A union that is exactly 4 bytes (`u32 word` + bitfield structs) gets SImode, and extract_bit_field then reads every member, even `u16 cnt:10`, with a word `ldr`. Add a member that makes the union larger than a word, so it becomes BLKmode (the `k` member of `union Cur_08088F00`: `STRUCT_PAD(0,8); u16 kind:12;`). `u16` members are then read with `ldrh` and `u32` members with `ldr`. A plain cast-struct of the same address did not help.
- **Retail failure exits that share one `bl print; bl ...; return 0` tail, with each `ldr r0,=msg` branching into it:** write every exit as its own complete block (`print(MSG_n); f(); g(3); return 0;`). Cross-jumping merges the identical tails and the last exit falls into the shared code. A `msg` local set in an if/else chain moves the success path between the tests.

Added 2026-12-05 (sub_080373A8 matched):
- **gcc moves the second exit test to the top of a `do { } while (i <= N && !(r & 1));` loop, with entry branching into the body:** retail tests `i` and then `r` at the bottom (`cmp i; bgt exit; ands; beq top`). Write `while (1) { ...; i++; if (i > N) break; if (r & 1) break; }`. Every do-while or `||` form tried kept the rotation.
- **`cmp r0,#0x16; bgt; cmp r0,#0x15; blt` (the lower bound kept as 0x15 with `blt`):** this is a two-case `switch (type) { case 0x15: case 0x16: ... }`. fold rewrites `type >= 0x15` to `> 0x14` (`cmp #20; ble`), and `&&` folds into a `subs; cmp #1; bhi` range test.
- **A loop-2 base `ldr r6,=gData_02022250` hoisted ahead of the other invariants, with the slot list read through a `ldr =0x02027860` literal:** read the list as `gData_02022250.zoneSlots[...]` (= 0x02027860), not through the `gData_02027860` alias. The hoisted gData pseudo then comes first and gets the low register. A spilled `gData + 0x5610` is rematerialised as the literal.
- **`ldrb r0; adds r2,r0,#0` vs retail `ldrb r2` for a slot id:** hold it in a `u32` local, not a `u8` one. The parameter must be a BLKmode type (`union EffectCommand`, 0x18 bytes) for `p->byte.side` to give `ldrb`. A 1-byte struct is rounded to 4 bytes and read with `ldr`.

Added 2026-12-05 (sub_080AC14C / FillCardListScreenTilemap matched; sub_080841EC parked at 2 diffs):
- **Retail strength-reduces an outer-loop row offset (`adds r5,#0x40` per row, inner pointer `r1 = r5 + ip`) but ours recomputes `lsls r<<6; adds base` each row:** GCSE (PRE) has hoisted `r << 6` from a 2-D `map[r][c]` into one pseudo, shared by every loop over the same `r`. That pseudo is set in several places, so loop.c treats the giv as non-replaceable and finds it "not worth while". `-fno-gcse` gives the retail shape. The source fix is a **1-D row-major index `map[r * 32 + c]`**: the expression varies with `c`, so PRE cannot hoist it. That took the function from 81 to 34 diffs.
- **Row counter compared with `ble`/`bgt` and no `lsls/lsrs` narrowing:** it is `s32`, not `u16`.
- **Retail does `adds r3,r4,#1` (`r + 1`) in both arms of an if inside the loop and copies it at the bottom (`adds r4,r3,#0`):** a plain `r++` already gives this. GCSE PREs `r + 1` into each arm, inserting at the end of each arm's block, which is *after* that arm's `c = 9` loop init. For retail's order `r + 1; 2; 9` write `for (...; r = next)`. Then put `next = r + 1;` as the first statement of the else arm (and after the call in the then arm), followed by `v = 2;` before `for (c = 9; ...)` with `map[...] = v`. A store constant that loop.c hoists out of the inner loop lands *after* the loop init. A value variable assigned before the init keeps it ahead.
- **sub_080841EC, the one remaining 2-insn diff (`ldrh r0; adds r1,r0` vs ours `ldrh r1; adds r0,r1`):** CSE makes the user variable `v` the canonical register of the load (it lives past the cse block), so the `& 0xFF00` test reads `v` and needs a copy. Retail tests the load temp instead. About 20 spellings and a 900 s permuter run did not change it. It is parked with notes.

Added 2026-12-05 (sub_080AD2B4 parked; loop-shape and mask lessons):
- **An unrotated `for` loop (`movs; mov r9; b test` with `cmp; bcc body` at the bottom) at -O2:** jump.c's `duplicate_loop_exit_test` copies the exit test to the top unless the test holds a CODE_LABEL, a call, or a LOOP_BEG/LOOP_CONT note. Every plain `for`, `while`, and `do`+`break` form gets rotated.
  - A short-circuit `a && b` whose `b` is not a simple operand leaves do_jump's drop-through label in the test, so gcc does not rotate the loop. `i < *map && *map` gives the shape, plus a leftover `cmp; bne`.
  - Before reaching for `-O1`, check whether the retail test is a compound condition.
- **Retail `ldr =0xFFFFF000; ands; lsls #16; lsrs #16` into a u16:** a literal mask is shortened at tree level (convert_to_integer) to `& 0xF000`. Put the mask in a `u32 mask = 0xFFFFF000;` local set before the loop. A `u32` temp for the AND does not help: combine still folds it.

Added 2026-12-05 (sub_0807F51C / DrawUnkObjVramRows matched):
- **A down-counter in a callee-saved register copied from a low register just before the loop (`movs r2,#16 ... cmp r2,#0; beq end; ... mov r9,r2` then `add r9,#-1; cmp; bne`), where the body never uses the counter:** write `for (i = 0; i < count; i++)` with `s32 i, count`. loop.c reverses the unused biv into a new down-counter pseudo initialised from `count`, which is why there are two registers. A `while (count != 0) { ...; count--; }` loop keeps one pseudo and allocates differently. That change took the function from 64 to 18 diffs.
- **The record address computed in a low register and moved to `r8` only inside the loop preheader (after the count test):** drop the `rec = &tbl[a * 15 + pal]` pointer local and write `tbl[a * 15 + pal].field` at every use. CSE shares the address in the straight-line code, and loop.c hoists its own copy for the loop. The pointer local is one pseudo live across both, and gets `r8` from the start.
- **`ldrb r1,[rec,#2]; subs r1,#1; subs r1,r1,lo` (retail keeps `(w - 1) - lo`) vs ours `adds lo,#1; subs w,lo`:** declare `lo` (and `hi`) as `u8`. With `u32`/`s32` the fold rewrites the expression to `w - (lo + 1)`.
- **Byte-then-halfword reads of one stream entry (`ldrb r2,[r6]; ldrh r3,[r6]; lsrs #8`):** keep the stream `const u16 *` and assign `*src & 0xFF` (or plain `*src`) to a `u8`. combine narrows it to `ldrb`. A `union { u16 h; u8 b; }` element is rounded to 4 bytes by agbcc and doubles the stride.

Added 2026-12-05 (sub_080F0BEC / StepSoundEngineState matched):
- **Retail `ldsh r1,[unk36A]; adds r0,r4,#0; cmp r1,r0`, a register copy of the already-loaded `idx` just for the compare:** re-read the source field in the compare, `base->unk36A != (s16)base->unk366`, and don't reuse `idx`. CSE finds the earlier `ldsh` value and hands it back through a new pseudo, which leaves the copy. Comparing with `idx`, `(s16)idx` or an s16 local gives `cmp r1,r4` and a different register for the `ldsh` offset zero. The `(u16)idx` form that came closest (34 diffs) was a semantic change.
- **The record base and the following stream pointer share one register that is incremented in place (`adds r2,r0,r1 ... ldrh [r2]; ldrh [r2,#2]; ... adds r2,#4`):** walk the record as one halfword stream: `src = &tbl[idx].unk00; x = src[0] | (src[1] << 16); src += 2;`. With a `rec` pointer plus `src = rec->unk04`, `rec` is a block-local pseudo that local-alloc ties to the dying index temp, and the low registers come out swapped.
- **`f = (f | 0x80) & 0xAFFF` on a u16 field gives `ldr r3,=0xAFFF; adds r1,r3,#0`:** write it as two statements, `f |= 0x80; f &= 0xAFFF;`. They still combine into one load and store, with retail's register use.
- Reversing a counting loop (`for (idx = 0; idx < 16; idx++)` with the counter unused) moved the `movs r4,#15` init after the hoisted invariants here as well. This is the same rule as in sub_0807F51C.

Added 2026-12-05 (sub_080A8194 / AllocTextSpriteObjects matched):
- **Call arguments narrowed `lsls #16; asrs #16` at the call site while the callee's matched definition narrows `lsls; lsrs` at entry:** the caller saw `s16` parameters. Retail callers do not tell you the callee's declared type. Check whether the callee still matches with the signed type (sub_080A80D4 does, because its args are only stored as halfwords) and fix the shared prototype; do not use a `_hdr` redefine hack.
- **Every argument setup duplicated in both arms of an `if`, the arms joining just before the `bl`, and `*out` reloaded (`str r0,[r6]; ldr r0,[r6]`) right after the store:** these are two whole call statements, `if (f) *out = g(x, y, A); else *out = g(x, y, B);`. Cross-jumping merges the common tail. The reload happens because CSE does not see the store across the join. A `pos` temp or a `?:` argument computes the operand once and keeps the stored value in a register, so the unk0A/unk09 writes and the whole register map differ. That one change took the function from 132 diffs to a match.
- **Retail `ldr r1,[sp,#4]; subs r2,r1,r4; ldr r1,[sp,#12]; adds r2,r1,r2` (dw + (cw - wrem)):** write `dw + (cw - wrem)` with the parentheses. `cw - wrem + dw` or `(cw - wrem) + dw` misses by 2 or 87 insns.

Added 2026-12-05 (sub_080BE6CC / DrawCalendarMonthCells matched):
- **Retail `adds r1,rD,#0; ldr r2,=0xFFFF; ands r1,r2; adds r0,r2,#0; ldrh r3,[..]; ands r0,r3; cmp r1,r0` (both sides masked with 0xFFFF, the memory side loaded with `ldrh` and still masked):** this is `fold_truthop` merging adjacent bitfield compares. Write the compare field by field, `d.f.year == x.f.year && d.f.month == x.f.month && d.f.day == x.f.day`. fold turns it into one `(d & mask) == (mem & mask)` test over the smallest load that covers the fields. A `u16` view, `(u16)` casts or explicit `& 0xFFFF` masks never give the masked `ldrh` side. The masked form is not shared between two such compares in different blocks, as in retail. That change took the function from 55 diffs to 26.
- **Calls to `_080F24A4` / `_080F240C` (`__modsi3` / `__divsi3`) in a loop where retail spills one result to `[sp]`, keeps the other in a high register, and rematerialises a hoisted base address at every use:** write `i % 7` / `i / 7` instead of calling the helpers by name. The libcall sequence (REG_LIBCALL/REG_RETVAL + REG_EQUAL) changes global-alloc pressure. With explicit calls the base kept a register and the 26 remaining diffs were all allocation; with the operators the function matched.
- **One caller narrows a `u16`-returning callee's result (`bl; lsls #16; lsrs #16`) and another does not:** give the shared prototype the full-width return type (`u32`, with the callee's `return (u16)(...)` keeping its own narrowing) and write the explicit `(u16)` cast at the narrowing call site. GetDaysInMonth and ConvertDayCountToDate both still match that way.

Added 2026-12-05 (sub_080B0FB4 matched):
- **Retail materialises `0x5C0000` with `movs #0xB8; lsls #15` and then ORs a small constant into it at runtime (`movs r0,#0x18; ...; orrs r0,r3`), and hoists `0x580000` into a high register before the loop, all for coordinate arguments:** the constants are derived from a coordinate variable, `((y + 0x1C) << 16) | 0x18` with `y = 0x40` set at function entry. GCSE constant propagation folds `(y + k) << 16` to a constant but leaves the `| 0x18` as a runtime OR. A literal `0x18 | 0x5C0000` folds to one pool word, and a separate `z = 0x580000` local loads it from the pool. That change took the function from 81 diffs to 34.
- **A final `orrs r0,r4` where ours has `orrs r4,r0` (the `y << 16` value is the second operand):** write the OR with the computed part first, `(n * 8 + 0x18) | (y << 16)`.
- Once the structure matches, re-check mutate.py's `do { } while (0)` wrappers. Here they had been added to chase byte score and were what blocked the match; the plain statements matched.

Added 2026-12-05 (parked-draft audits):
- **Check overlay/table struct sizes against the retail stride before chasing allocation.** sub_0804FC14's
  ROM row struct carried an extra `pad[8]` (24-byte rows, `idx * 3 * 8`) where retail indexes with
  `lsls #4` (16-byte rows). Fixing the size took it from 103 diffs to 43. sub_080DEAA4's draft had
  `b <<= 16` before `lo = (u8)b`, so `lo` was always 0. A large instruction-count gap is more often a
  semantic slip in the draft than a compiler wall.

Added 2026-12-05 (parked-draft rewrites):
- **Retail `movs r0,#1; cmp r0,#0; bne` (a constant test left in the code) right before a call:**
  a local set to a constant at function entry (`ok = 1`) and tested much later. It lives across the
  whole function, gets no register, and reload rematerialises the constant at the test, after CSE
  could have folded it (sub_0806E094).
- **Every failure path branching to a single `movs r0,#0` block just before the epilogue:** write
  nested `if (...) { ... }` with one final `return 0;`. Early `return 0;` statements put the block
  inline after the first test (sub_080DBF90: 221 → 73 diffs).
- **A stack record built with one word read-modify-write per 32-bit word (`ldr; and; orr; and; orr;
  str`):** the record is a plain `struct` local with `u32` bitfields; flow deletes the intermediate
  word stores. Wrapping it in a padded struct with the date in front (sub_080CD2A4) moved it and broke the pattern.
  Copy the matched sibling's layout (sub_080CDB68).
- Check drafts for mutate.py byte-score "fixes" that changed semantics: sub_080CD2A4 had
  `% 6 == 7` (never true) where retail does `% 7 == 6`.

Added 2026-12-05 (regmove / CSE operand order, sub_080BACC0):
- **Retail `movs r0,#K; ands r0,rF` straight into the call-argument register, where ours has
  `movs r0,#K; ands rF,r0; adds r0,rF,#0`:** regmove rewrites a two-address AND into its first
  operand when that operand is a REG that dies there (`f & K` with `f` a local). A SUBREG operand is
  skipped, so the constant's register is tied instead. Read the bitfield again in that expression
  (`OBJ->f & 0x7F`, not `f & 0x7F`). The shortened narrow AND then gets the subreg operand and the
  retail form.
- **Retail `adds r0,rM,#0; ands r0,rF` (copy of the mask local, then AND) where ours copies the
  value instead:** CSE `fold_rtx` swaps a commutative operation's operands when operand 0 is
  equivalent to a constant. A mask local set to a constant in the same block (`m = 0x80;
  if (m & f)`) therefore becomes `(f & m)`. When `m` was set in an earlier block, the order stays
  `(m & f)`. A test whose other side is a memory load in a later block shows the retail form.

Added 2026-12-05 (sub_080CD2A4 matched):
- **A 2-bit counter field incremented with a word RMW (`lsls #14; lsrs #30; adds #1; ands r2(=3)`),
  but tested as `lsrs r0,r0,#16; ands r2,r0; cmp r2,#3` (shift by 16 only, AND reuses the
  increment's `3` register, output tied to that register):** the test reads a *wider* bitfield over
  the same bits. Put the record in a union with a second view `struct { u32 lo:16; u32 hi:16; ... }`
  and test `(rec.h.hi & 3) == 3`. The 16-bit field extracts with a single `lsrs #16`, and the
  bitfield-typed AND keeps the retail register tie. Reading the 2-bit field itself
  (`rec.f.f16 & 3`) gives `lsls #14; lsrs #30`. `(rec.w >> 16) & 3` on a plain `u32` view gets the
  shift right but ties the AND to the shifted value. `(u8)(...)` casts move the `3` into QImode, so
  it is no longer CSE-shared.

Added 2026-12-05 (draft rewrites: sub_08088B58, sub_080AEC28, sub_080DEAA4, sub_080B002C):
- **Retail `ldr r7,=K; adds r0,r7,#0; strh; adds r7,#1; adds r0,r7,#0; strh; ...` (a constant
  stepped by 1 between consecutive stores):** the source stores literals (`p[0] = 0xF2D8;
  p[1] = 0xF2D9; ...`), and post-reload move2add turns each load into `adds #1`. An `s16 t; t++`
  variable makes CSE fold the values into separate constants and hoist them.
- **Retail's loop body reuses the value computed in the loop condition (no reload after the
  duplicated exit test):** assign it in the condition,
  `for (i = 0; i < n && (idx = base + i) < cap; i++)`. Assigning `idx` in the body re-reads
  everything.
- **One `bl __divsi3` whose divisor register is set per switch arm (`movs r1,#7` / `#9` / `#14`,
  each `b` to the shared call):** the source divides by a literal in each arm (`q = a / 7;` ...),
  and cross-jumping merges the call tails. A `dv` local and a single `a / dv` gives a different
  layout.
- **A huge size gap with a long run of single-trip `do { } while (0)` in the draft:** strip them
  first. They are mutate.py byte-score artifacts. 15 drafts lost diffs without them
  (sub_08001518 99 → 63).
- **Scan for type slips by comparing load/store opcode counts** (ldr/ldrh/ldrb/str/strh/strb)
  between retail and the draft. `ldrh` where retail has `ldr` found an s16 count read from a u32
  table (sub_080DEAA4), and `ldrb` vs `ldrh` found an s8 that should be u16 (sub_080994C8).

Added 2026-12-05 (sub_08039FF4 matched):
- **Two guard checks on the same record, where retail's second check reuses the first check's
  extracted id register (`adds r1, r2, #0`) and ours re-extracts it (`lsrs r1, r3, #24` twice):**
  join the guards with `||` in one `if (... || ...) return 0;`. Two separate `if ... return 0;`
  statements re-extract the id (31 → 12 diffs became 0).
- **Retail's compare of bit 7 of two kinds keeps both `ands` and both `lsrs #7`, with 0x80 in a
  register that is not hoisted out of the loop:** write the loop's bank index as
  `((x) & 0x80) >> 7`, not `(x) >> 7`. Expanding the AND makes a 0x80 pseudo that CSE shares with
  the kind compare. With no foldable constant, combine cannot strip the shifts.
- `(base + 0x561A) + i * 11` (the slot-id byte): use the `unk561A[]` overlay member, as in
  sub_080111B8. `zoneSlots[i * 11 + 10]` adds the 0x561A last.

Added 2026-12-05 (gcse PRE; sub_08079B6C, sub_08037E34, sub_080731B8, sub_0809C9FC):
- **A copy `adds rX, rY, #0` right after an expression's first computation, with later uses
  reading rX:** this is gcse PRE (pre_insert_copies), not a source variable. The source repeats
  the expression inline (`side << 4` in every mask test). A `s = side << 4` variable gives one
  register and no copy, or a copy in the wrong place. Check the `.gcse` dump (`-da`): inserted
  insns carry uids above the function's range.
- **Two loop-invariant copies in a loop pre-test block appear in the wrong order:** gcse
  pre_insert emits insertions in expression-index order, i.e. the order in which each expression
  first occurs (block order). In this gcse.c, SYMBOL_REF hashes by name, not address, so inert
  declarations do not change it.
- **Retail does not hoist a table base that ours hoists into a callee-saved register:** write the
  index first, `*(idx + table)`. loop.c's move test is
  `threshold * savings * lifetime >= insn_count`. With the base loaded after the index
  computation, its lifetime is ~1 and it stays in the loop (sub_080731B8).
- **`v = v + 29 - w` compiles to `v - (w - 29)`** (fold, at expand time), and loop.c then hoists
  `w - 29`. Write `v += 29; v -= w;` for retail's `adds #29; subs` (sub_080B2D54/2BC0).
- **A redundant second `cmp rX, #0; beq` in a clamp** (`cmp 0; beq L0; cmp 29; bgt L30;
  cmp 0; beq L0; w = x`): fold distributes the inner conditional of
  `MIN(MAX(x, 0), 30)` over the outer comparison. Write the nested MIN/MAX macro with a signed
  (promoted u16) operand (sub_0809C9FC).
- **Retail reads a 16-bit table through a `code` local** (`ldr =0x1906` before the `ldrh`):
  `code = table[i]; if (code == 0x1906 ...)` changes the constant's placement. The inline
  compare puts the `ldr` after the load (sub_08037E34, 16 → 3 diffs).

Added 2026-12-05 (sub_080C4E78 matched, 136 → 0):
- **Retail shares a bitfield's word load but extracts the field twice** (`ldr; lsls #11`, then
  `lsrs r0, r1, #26` for x and `lsrs r1, r1, #26` for y): x and y read the field through two
  views with different declared types (a u16-typed `unk15:6` overlay and the u32 `bits.unk15`).
  The extraction RTL then differs, so CSE keeps both. The same holds for a halfword field (`ldrh`):
  u16 and u32 overlays, both `__attribute__((packed, aligned(2)))` so the access is a halfword
  and does not CSE with an earlier word load of the same address.
- **`adds r1, r3, #0; asrs r1, r1, #2` (copy, then an in-place shift) for a quotient:** the
  source is `k / 4` with a signed `k` holding a zero-extended u16. expand_divmod copies the operand
  for the negative fixup, which combine then deletes (sign bit known 0). `k >> 2` gives a plain
  `asrs r1, r3, #2`. `k % 4` → `k - (k/4)*4` reuses it.
- **A 2-D table address added in the wrong operand order** (`adds r1, r1, r2` vs retail
  `adds r2, r2, r1`): `T[row][k]` expands the row offset first. Write the column first,
  `*(T[0] + k + row * 8)`, so the dying `k*2` register is the tie target.
- **Dead stores can be load-bearing:** `k = SEL;` before code that reads `SEL` directly (the
  loop then reloads k) changes allocation. Removing it cost 6-8 diffs.

- **An argument pseudo can be the missing r1 conflict (sub_08041104):** retail put a `? 0x8001 : 1`
  call flag in r2 where ours used r1. Holding the card as `s32 card` and passing `card & 0xFF` (the
  `slot & 0xFF` idiom of the matched `sub_08022084` callers) creates the extra argument pseudo that
  blocks r1. Sweep `x & 0xFF` / `(u16)x` / `(u8)x` with the local's type before calling it a global-alloc wall.
- **Type and statement order must be swept together (sub_08079B6C):** `bank`-before-`idx` lost with
  `s32 bank` and was ruled out, but with `u32 bank` it matched outright. One-axis sweeps miss this.
- **A reused local pins a scratch value to a callee-saved register (sub_0800040C):** reusing `s` for a
  second string kept it in r7; a fresh local `t` (not live across a call) went to retail's r3.
- **Scan for signedness-only branch diffs first (sub_08088B58):** a diff line that is only `blt`/`bcc`,
  `bge`/`bcs`, `bgt`/`bhi` or `ble`/`bls` means a local has the wrong signedness. `s32 n` plus
  `field < (u32)n` for the one unsigned compare took 28 diffs to 6 in one step.
- **A constant pointer that retail does not fold after a branch (sub_08088B58):** the fold of `p++`
  into a pool constant in the else block comes from GCSE cprop (gone with `-fno-gcse`), not CSE.
  gcse.c only records `(set reg CONST_INT)` whose operands stay unmodified to block end, so retail's
  `p` probably had a non-CONST_INT source; no source shape found yet.
- **Global-alloc order is `floor_log2(refs) * refs / live_length`, and flow weights refs by loop depth
  (sub_0804FC14):** our `c` (4 refs / 112 insns = 714) lost r8 to `idx` (3 / 39 = 769). Print the
  "regs to allocate" order and `Register N used R times across L insns` from the `-dg` dump and
  compute the priorities before sweeping blind. Wrapping the loop that uses `c` in
  `do { ... } while (0)` adds a loop level, so `c`'s use there counts +1 (5 refs = 884) and
  retail's r8/r9 order comes back with no `swap-r8-r9` fixup. Temp copies and switch-value locals
  did not move `live_length`: cse merges them first.
- **A table address computed as `(p + 4) + offset`, not folded into `ldrh [rX, #4]`
  (sub_0804FC14):** index a struct view that starts 4 bytes before the column you read
  (`struct { u16 hdr[2]; u16 rows[][8]; }`, `p->rows[idx][i * 2]`). Assigning `p = TABLE` *inside*
  the loop body and indexing `p->rows` makes cse rewrite `TABLE + 4` as `(plus p 4)`, with the
  offset operand first. That gave retail's `adds r0,r0,r6; adds r1,r7,#4; adds r0,r0,r1`.
- **Retail rematerialises a table constant through reload in a loop branch (sub_08076660):** the
  shape `lsls r0,r7,#2; ldr r2,=K; adds r1,r0,r2; ldrh r3,[r1,#2]` (three distinct registers, the
  constant in r2) is a spilled pseudo with a REG_EQUIV constant, not a local load. loop.c judged the
  in-loop `K + 8` load "not desirable" (`-dL` dump: `savings 1 not desirable`), so ours stayed local.
  A pointer set once at function entry (`dt = gData_0201A550 + 2;` before everything, `dt[cls]` in
  the loop) lives across the whole function, gets spilled, and reload brings back retail's register
  choice in *both* branches and at the loop end. Setting the same pointer just before the loop got worse.
- **A 2-address op that retail does *not* tie to its dying input is regmove, not local-alloc
  (sub_0807CB74):** retail `adds r1,r7,#0; ands r1,r4` vs ours `ands r4,r7`. The `-dl` dump already
  shows `(set (reg h) (and (reg h) ...))`: regmove's forward pass (`fixup_match_1`) rewrote the output
  to the dying input. Its scan for the output's death stops at a CODE_LABEL, a jump or a
  `NOTE_INSN_LOOP_BEG/END`, so `fl = h & 0x400; do { flip = fl; } while (0);` puts a loop note
  between the AND and the use of its result and blocks the rewrite.
- **Narrowed constants do not merge across cse2 (sub_0807CB74):** `u16 flip = h & 0x400` is
  expanded as an HImode AND, so its `0x400` pseudo is HImode and cse2 cannot merge it with the
  SImode `0x400` that loop.c hoists for `flip == 0x400` in the loop. A `u32 fl = h & 0x400;` temp
  keeps the AND in SImode. cse2 then reuses the head constant in the preheader, the pseudo becomes
  global and spilled, and reload brings back retail's `movs r7,#0x80; lsls r7,#3` at the head and
  `movs r0,#0x80; lsls r0,#3; cmp r8,r0` in the loop.
- **Loop-counter init after the hoisted invariants means loop reversal (sub_0807CB74):** retail's
  `str count,[sp]` came *after* the hoisted `(c >> 4) << 12`. That is loop.c reversing
  `for (i = 0; i < count; i++)` (i unused in the body), not `for (i = count; i != 0; i--)`. Drop
  any separate `if (count == 0) return;`, or the entry test is emitted twice.
- **A user variable shared by two tail blocks takes one register for both (sub_0807303C):** retail
  had `lsrs r2` for the bit in the switch head and `lsrs r3` in the default loop, so they were two
  variables. One `bit` reused in both made a single global pseudo that took r3 and pushed `g` off
  r3. A second local for the default loop's copy fixed four registers at once.
- **`ldrb rN; adds r0,rN,#0` before a return with rN not r0 (sub_0807303C):** combine merges the
  load into `ldrb r0` whenever the return needs a conversion (an `s32` local returned from a `u8`
  function). Retail's register was the dying `best` (r7), which happens with `best = list[best];
  return best;` *and* a `u32` return type, so the return is a plain copy. Check for callers before
  you widen a return type.
- **Raise a hoisted-base copy's global-alloc priority with do/while(0) around the code after the
  loop (sub_0807303C):** the loop's copy of `&gData_02022250` (6 refs) lost `ip` to `min` (7
  depth-weighted refs). Wrapping the switch tail in `do { } while (0)` counts its base uses at
  depth 2, which gave retail's `min` = r8 and base copy = `ip`.
- **cse picks which equivalent register a read uses; flipping a test changes it (sub_0807303C):**
  case 2's first `list[0]` read used the loop-hoisted copy, but retail used the base in `ip`.
  `if (list[0] == b) return list[1]; return list[0];` (instead of `!= b ... return list[0]`)
  produces the same branches, and cse picks the base register.
- **Reload registers rotate round-robin through the function's spill set (sub_080BACC0):** old
  agbcc's `allocate_reload_reg` starts each search after the last spill reg it used
  (`last_spill_reg`). `spill_regs` is the regno-sorted set of every register used for a reload
  anywhere in the function. One extra reload in that set (here r2, from an HImode `REG_WIN0H =
  0x5050` literal) shifted every later reload: `ldrh r2/r3` instead of retail's `r7/r0`, and
  `ldr r2,=0x50E0` instead of the `adds r7,#224` that reload_cse's move2add makes when r7 already
  holds 0x5000. Writing that store as `x = 0x50; REG_WIN0H = (u8)x | 0x5000` (the form the other
  branch uses) makes cse fold it to an SImode constant loaded straight into r0. That removed r2
  from the spill set and fixed the whole rotation. When reload temps sit "one register off" across
  a function, look for a constant store elsewhere that adds a spill reg.
- **`and #-33` on a byte is a 1-bit bitfield cleared to 0 (sub_080BACC0):** `b3 &= ~0x20` narrows
  to `movs #223` (0xDF). Retail's `movs r0,#33; negs r0,r0` is a bitfield store (`u8 b3_5:1;`
  `... b3_5 = 0;`), which builds the mask as `~0x20` in QImode. With the test written as
  `if (p->b3_5 != 0)`, cse also reuses the test's QI load for the store. That value is a gcse/cse
  pseudo with only 3 refs, so its low priority sends it to `ip`
  (`ldrb r1; mov ip,r1 ... mov r5,ip; ands r0,r5`) as in retail. A named local `b3` had 5 refs,
  because regmove tied `b3 & ~0x20` back into it, and took r2.
- **Fold `||` arms that do the same thing (sub_080BACC0):** `if (A) { s = st + 1; } else if (B)
  { s = st + 1; }` gives `st` two extra refs. That raised its global priority above case 1's base
  pointer, so `st` took r2 where retail has r3. `if (A || B) s = st + 1;` is the same code with
  retail's refs.

Added 2026-12-06 (sub_080553EC matched, 36 diffs -> 0):
- **Preheader copy pair `mov r8, rBase; adds rK, rStride, #0` before a bank-count loop**: the body's base and 0x2B08 stride are loop.c movables whose preheader insns cse2 turns into copies of the pretest regs. The stride only becomes a movable if **cse_around_loop** (cse.c) does not first replace the body's `(set K 11016)` by a REG_LOOP_TEST_P pseudo from the duplicated exit test. That happens whenever the exit test keeps a *test-only* stride pseudo, for example from the second `bank[sd]` access of the two-access `CNT(s)` statement expression. Reading the count as ONE packed 7-bit field (`struct { u8 pad[0x1B]; u8 lo:7; u32 cnt:7 __attribute__((packed)); } __attribute__((packed))`) gives the same two `ldrb` + shift/or code. With it, cse_around_loop still forwards the side byte (the retail body's `lsls r0, r3, #31` reuses the test's `ldrb r3`), and the stride is hoisted instead.
- `for (i = 0; p = &gData_02022250, i < CNT(p, side); i++)` (assignment inside the test) loads the base before the side byte in the pretest. `p` set outside the loop instead makes base a single long-lived pseudo (no `mov r8` copy). A hand-written `if (...) do {} while ()` pretest has no REG_LOOP_TEST_P pseudos at all, so the side byte is reloaded in the body.
- **Unexplained reload-scratch r2 (retail) vs r1 (ours) at several unrelated insns**: order_regs_for_reload prefers call-used regs with no live pseudo, lowest regno first. So retail had something live in r1 there. It was an unused second parameter `u32 b` passed straight through to a callee (`sub_080317F8(a, b)`): it lives in r1 from entry and needs no move. Effect-step functions in this family take `(a, b)`; check siblings' signatures before chasing allocator noise.
- Global-alloc tie on the hoisted stride vs the state-pointer copy (2857 vs 2903): dropping a load-bearing `do { do { } while (0); } while (0);` around the in-loop counter increment lowered the state pointer's refs, so the stride got r7 and the state got r9 as in retail.

Added 2026-12-06 (sub_0801231C / CountCardsWithCode matched, 6 diffs -> 0, old_agbcc):
- **Global-alloc priority is `floor_log2(refs) * refs / live_length`**, and both inputs can be tuned from C. Each `do { } while (0)` level adds 1 to the refs of every occurrence inside it, because the counted loop depth goes up. `REG_LIVE_LENGTH` is counted in flow, *before* combine. Redundant insns that combine deletes later still lengthen every pseudo live across them, which lowers their priority. Dump with `-dg` and read `Register N used R times across L insns`.
- **REG_EQUIV doubling:** local-alloc's `update_equiv_regs` doubles the live length of a pseudo whose single set has a constant `REG_EQUAL` note, such as a `gData` base reloaded inside a loop. That gives the base a low priority, which you cannot change from C.
- **Lengthen a loop-invariant pseudo without touching loop-local ones:** retail kept `a & 0x7F` in r6 and the in-loop gData base in r7; ours was reversed (7142 vs 6363). The invariant lives through the whole body, while the base is only live after the call. Redundant masking in the id-load/call region lengthened the invariant from 63 to 71 insns, and nothing else changed in the output: `u8 e; e = linkList[i]; id = e; id &= 0xFF; id = (u8)id;` plus a `(u16)(id & 0xFF)` call argument. Casts folded at tree level (`(u8)(s8)x`, `(c & 0xFFFF) != 0`) add no insns. Separate statements on a narrow temp do.
- **A signed parameter shows up as `asrs`:** `(a & 0x80) >> 7` compiles to `asrs` only when `a` is signed. The stub prototype guessed `u32 a`. Changing it to `s32` did not disturb any caller, but re-verify the callers after such a change.

Added 2026-12-06 (sub_080B002C matched, 8 diffs -> 0, old_agbcc):
- **Preheader order shows which loop pass emitted each insn.** loop.c runs twice (rerun_loop_opt). Within a pass, `move_movables` inserts the moved invariants before `loop_start` first, and `strength_reduce` then inserts the giv inits after them. Pass-2 output lands after all of pass 1. So retail's `K6 init; 258 (movs/lsls + copy); K26 init` means K6 was reduced in pass 1, and 258 was moved and K26 reduced in pass 2. Read the passes in `-dL` (`moved to`, `not desirable`, `reduced to`).
- **Two pass-2 mechanisms:** (1) A movable is "not desirable" when `threshold * savings * lifetime < insn_count`. The threshold starts at 26 (13 with a call) and drops by 3 for each earlier move, so a fourth invariant pushes a cheap constant into pass 2. (2) After `move_movables`, any candidate that was *not* moved counts as varying (`set_in_loop = n_times_set`). A giv whose address depends on it is not formed until pass 2, so its init lands after the pass-2 movables.
- **The source form that did it:** the tilemap row at 0x1400 is one 0x400-entry map at 0x1000. The second row written as `tbl1000[i + 0x226]` (base 0x1000, index constant 0x44C out of addend range) instead of `unk1400[i + 0x26]` gave retail's order exactly. Separate statements `a[i + 0x206] = i + 0xC2; a[i + 0x226] = i + 0x102;` also give the HImode temp+copy `movs r5,#129; lsls r5,#1; adds r4,r5,#0`. When a store's base or offset split looks arbitrary, try indexing from a lower base in the same struct.

Added 2026-12-06 (sub_0808897C matched, 39 diffs -> 0, old_agbcc):
- **Bitfield type decides whether cse reuses the extract.** Retail compared two 10-bit fields and then subtracted them, *re-extracting* both (`lsls r4,w,#11; ldrh; lsls r5,h,#21; lsrs r1,r4,#22; lsrs r0,r5,#22; cmp; bcc; adds r0,r1,#0; lsrs r1,r5,#22; subs`). A `u16 x:10` field expands to `(set (subreg:SI (reg:HI n)) (lshiftrt ...))`. cse records no equivalence for a subreg destination, so a later read of the same field is recomputed from the shifted value. A `u32 x:10` field lands in a full SImode pseudo and is reused. thumb.h does not define PCC_BITFIELD_TYPE_MATTERS, so a `u16 lim:10` field at bit 11 may straddle the halfword. Declare it inside the `u32` word struct and the load stays `ldr` + `lsls #11`. Combine and reload_cse turn the extra extracts into retail's copy-then-re-extract shape. Casts, temps and `?:` forms all came back CSE'd.
- **A pointer local equal to a global's address becomes a user-var pseudo.** cse then keeps that pseudo canonical over the gcse-inserted constant load. Retail had no `cur` variable: `CUR_X->field` through the cast macro everywhere let the gcse copy (`adds r3, r1, #0` after the first use) take every later use. The extra high reg (r9) went away.
- **a vs a*2 in r8/ip (refs via loop depth):** a `do { } while (0)` around `v = tbl[a] + d` raised the param's refs from 5 to 7 (`floor_log2` 2 → priority 0.119). That beat the gcse `a*2` pseudo (3 refs/33 insns = 0.091), so the param took ip. Dropping that wrapper gives retail's order: a*2 → ip, then a → r8.

Added 2026-12-06 (sub_080DFB58 / TextDrawGlyphWithFlags matched, 48 diffs -> 0, old_agbcc):
- **A call argument spilled across a call, then copied back (`adds r6,#1; str r6,[sp,#N]; ... bl; ldr r6,[sp,#N]`), is `f(..., y + 1, ...); y++;`**. cse makes the arg pseudo `y + 1` and rewrites `y++` as `y = P`. P is live across the call with low priority, so it gets no hard reg. That spill is also the extra 4 bytes of frame.
- **`ldr base; ... adds rB, #8; adds rI, rI, rB` (row offset not folded into the pool constant) comes from a struct member array.** `((const struct { s32 a[2]; s32 b[2]; } *)tbl)->b[i]` gives this shape. A cast to `(const u32 (*)[2])tbl` with `[1][i]`, or `tbl[2 + i]`, folds `sym+8` into the literal pool instead.
- **SImode vs QImode flag mask:** `u8 m = f & 0x80` with `s32 f` narrows the AND to QImode, whose constant is `-128` (`movs #128; negs`). It is then not shared with a later SImode `& 0x80` bitfield test. With `u8 f` (the high byte of `d`), retail's single `movs r1, #128` was reused for both.
- **`g = *src++ << k` evaluates the shift count before the load.** Retail loads and post-increments first, so split it: `g = *src++; g <<= 16 - shift;`.

Added 2026-12-06 (sub_080DDDA0 / SwapBufferPairIrqSafe matched, 9 diffs -> 0, old_agbcc):
- **A `gData_XXXXXXXX` that sits inside another struct's range is that struct's field.** The m2c seed read `gData_030005C8.unk00` in the loop. 0x030005C8 is `gData_03000270 + 0x358`, the field the head had just rotated (`S.unk428 = S.unk358; S.unk358 = S.unk354; S.unk354 = S.unk428;`). Writing it as `S.unk358` matched. cse2 (with follow-jumps) reuses the head's `&unk358` pseudo for the loop's address. That keeps the pseudo live into the then-block, so it becomes global (r6). That one change moves `&unk428` to r8, zero2 to r7 and the reload scratch to r7 (`adds r7, #220` via move2add). In the hoisted preheader insn, reload later rematerialises the pseudo from its REG_EQUIV, so the pool still shows the raw `0x030005C8` word. Check every pool address against nearby struct bases before chasing the allocator.
- **How it was found:** in gdb, emit `gen_rtx(USE, VOIDmode, regno_reg_rtx[N])` after chosen insns at `break life_analysis` (then `delete; continue`). That bisects where a pseudo must stay live. A 0-diff point means "retail uses this value here"; then look for the source of that use. Forcing `reg_n_info->data.reg[N]->deaths = 2` (making it global) got the head right but not the spill choice. The spill choice comes from liveness, not from local vs global.

Added 2026-12-06 (sub_080DEBA4 / BlitCardLabelGlyphRowSecondary matched, 47 diffs -> 0, old_agbcc):
- **A signed `/8` fixup (`adds r0,rY,#0; cmp rY,#0; bge; adds r0,rY,#7; asrs`) on a value known to be 0..255 means a label sits between its def and the division.** The natural source is a *preceding* division by a power of two. `tilex = tx / 8; tiley = ty / 8;` with both defined first: combine folds tx's own fixup (tx's def is in the same block), but the jump and label it leaves start a new block. That invalidates ty's `get_last_value`, so ty's fixup survives. tx's divide shows as `mov r1, r8; asrs r1, #3`: there is no reload inheritance across that label. A dead `if (tilex < 0) ty = 0;` guard does the same but is a hack.
- **`ldrh; lsls #22` early and `lsrs #24` much later (other code in between) is a bitfield read into an `s16` (or `s8`) local.** Thumb's PROMOTE_MODE sets `unsignedp = 1`, so short locals are stored zero-extended and the sign-extend is emitted at each *use*. Combine merges extract + extend and splits it back at the def (i2) and the use (i3). Directly using the field gives adjacent `lsls/lsrs`. A `u8` local gives `lsrs #2; lsls #24; lsrs #24`.
- **A preheader that computes a hoisted invariant (`adds r6,#1; mov r9,r6`) *before* `mov r6, ip` (the count-down counter) is a counting `for (n = 0; n < cnt; n++)`.** Loop opt reverses it into `subs; cmp #0; bne`, and its init lands after move_movables' insns. A hand-written `n = cnt; do { } while (--n);` puts the counter copy first.
- **A tile base held in a temp (`adds r0, r0, r1`) across unrelated statements, then `adds r4, r0, r1` into the pointer, is a separate pointer local** (`tile = ...; tx -= ...; ty -= ...; dst = tile + ty;`), not `dst = ...; dst += ty;`. The remaining global-alloc tie (r0 vs r1 for the tx/8 temp, sl vs r9) fell to a declaration-order sweep: 4 of 8 random orders matched.

Added 2026-12-06 (sub_080E6670 / FindDayScheduleEntry matched, 58 diffs -> 0, old_agbcc):
- **When retail keeps a binary-search `mid` and a later scan index in the same register, they are one variable.** Declaring `u32 mid` and reusing it for the two linear scans (`mid = found; do { ... mid++; } while (...)`) fixed the hi/mid register swap that no declaration order could. A temp that retail keeps in r0 (`lo = rec.unk2_0; if (lo == b)`) is an inline compare, not a reused local.
- **Store then reload of a field (`strb; ldrb` of the same address) without volatile:** a plain `u8` field reloads here. A `vu8` field adds an extra read before the store (sub_080472EC draft).

Added 2026-12-06 (sub_080DBF90 / AppendTileRowToList matched, 2 diffs -> 0, old_agbcc):
- **When a hoisted zero-extend (`lsls r0,rN,#24; lsrs; mov sl,r0`) should come *before* the loop's register copies (`mov r9,r4; adds r7,r5,#0`), assign the variable earlier.** `total = n;` placed right before the `for (;;)` left the copy of `total` after the copies loop.c added for the other pseudos. Moving it ahead of the first `if (n <= 6)` block (or to the top of the function) gives the extend retail's order. The `(u8)total | 0xB000` use stays where it was. Changing the type of `total` (u8/u16, `total = (u8)n`) restructured the whole function (72 diffs). Only the assignment's position mattered.

Added 2026-12-06 (sub_0806E094 matched, 29 diffs -> 0, old_agbcc):
- **A switch constant (`ldr r0,=0x129B`) reloaded every iteration means loop.c's threshold was already spent.** `move_movables` moves a constant only if `threshold * savings * lifetime >= insn_count`, and `threshold` starts at 26 and drops by 3 for *every* insn it moves (forced insns included). The second loop pass starts again at 26 and scans the body before an inverted loop's bottom test. So a life-3 switch constant gets hoisted in pass 2 (78 >= 73) unless some other body invariant is moved *ahead of it in the same pass*. Use `-dL` and read the `regno N (life L) ... moved to` lines for both passes.
- **The preheader's order of hoisted invariants follows expansion order.** Retail loaded the card table first, then `g`, then the stride, then `g + 0x2824`. That is the order gcc expands `table[bank[(list[i] & 0x80) >> 7].rec[0x7F & list[i]].id]` with the id-list element read *inline, twice* (cse merges the two reads). A separate `s2 = list[i];` statement puts the list address first and changes which pass moves what.
- **`movs r0,#1; cmp r0,#0; bne <epilogue>` (jumping past `movs r0,#1`) is `if (ok) return ok;`**, where `ok = 1` is never folded. `return 1` jumps to its own `movs r0,#1` block instead.

Added 2026-12-06 (sub_080C6BD8 / StepCollectionStatCounter matched, 59 diffs -> 0, old_agbcc):
- **`lsrs rA, rX, #30; adds rB, rA, #1; asrs rB, rB, #2` (a 3-address `adds`), with every value pinned in high or callee-saved registers (a byte in `ip`, `ldrb r0; mov ip, r0; mov r1, ip`), is `(x + 1) / 4`, not `>> 2`.** The signed divide expands to a bias sequence. combine folds it away because x is a 0..3 bitfield, but the extra pseudos stay. They raise the register pressure, so global-alloc ends up with retail's assignment. With `>> 2` the case read 59-83 diffs whatever else changed. With `/ 4` it matched at once.
- **A bitfield recomputed in an else-block (`lsrs r2, r2, #26` from the shared `word << 11`) instead of reusing the compare's `lsrs r6, r2, #26` means the field's declared type is narrow.** A `u32 x:6` field expands straight into an SImode pseudo, which cse records and reuses after `cse-follow-jumps`. A `u16 x:6` (or `u8`) field expands through a paradoxical `(subreg:SI (reg:QI))` destination, which cse does not record. agbcc does not move a `u16` field that crosses a 16-bit boundary here (bits 15-20 stayed at bits 15-20), so changing the type kept the layout and the other users matched.
- **`movs r0, #97; negs r0, r0; ands r0, rByte` (SImode `~0x60`) against a byte loaded at the top of the switch is the in-memory bitfield store `s.mode = 1;` with cse reusing the switch's load.** It is not a local byte copy: `u8 st; ... = (st & ~0x60) | 0x20` gives `movs #159` (a QImode constant). A 1-byte struct local is padded to 4 bytes on ARM (structure size boundary 32), so it loads a word.

Added 2026-12-06 (sub_080408F4 matched, 78 diffs -> 0, old_agbcc):
- **When two sibling loops (one per `switch` case) keep the same value in different registers (`ldrb r3` + `lsrs r2, r3, #7` in one, `ldrb r2` + `lsrs r2, r2, #7` in the other), each case has its own block-scoped variable.** A function-scope `u32 id` shared by both cases is one global pseudo with one hard reg. Declaring `u32 id;` inside each `case X: { ... }` gives two pseudos, and the second can tie in place. The knock-on effect was large: r3 freed, so global-alloc caller-saved the base pointer in r3 (`str r3, [sp]` / `ldr r3, [sp]` around the call, plus the 4-byte frame) and gave the card-table pointer sl. That fixed all 78 diffs with no other change.
- **How it was found:** `-dl` lists `Register N used R times across L insns`. Uses inside a doubly nested loop count 3 each, so the base had refs 7 against the table's 4. Setting the table's `refs` to 7 at `break global_alloc` (`set reg_n_info->data.reg[N]->refs = 7`) got sl right but rematerialised the base. That pointed at a lo reg missing in the loop, not at the priorities.

Added 2026-12-06 (sub_080AD2B4 / CopyBgTilemapRect matched, 54 diffs -> 0, old_agbcc):
- **A loop that branches to its test at the bottom (`b test` before the body) when you wrote a plain `for` is a test with a label in it.** `duplicate_loop_exit_test` refuses to copy an exit test that holds a CODE_LABEL. A `static inline` accessor in the condition (`i < MapCount(map)`) inlines with its own return label, so the loop keeps retail's `b test` shape.
- **A parameter in one register and a copy in another (`adds r5, r6, #0`, then `ldrh` through r5 and `adds r1, r6, #8` from r6) is a `const void *src` param plus a typed local `const u16 *data = src;`.** All the reads go through `data`, and the one pointer argument is `(const u16 *)src + 4`. Place the `data = src;` assignment where retail's copy appears: here, right after the `REG_BGxCNT & 0xC` read.
- **`(BGCNT & 0xC)` computed early and `<< 12` applied later, after unrelated pointer math, is a temporary used inside a reassociated sum.** `charBase = BGCNT & 0xC; ...; tileDst = VRAM + (charBase << 12) + tile * 32;` matched, while `(charBase << 12) + (VRAM + tile * 32)` gave 95 diffs.
- **The statement order inside the loop body decides where loads land.** `hi = e1 & 0xFF00; dst = dest; hi >>= 3;` put the `ldr r7, [sp]` (dest) between the `ands` and the `lsrs`. `pos += x; e2 &= 0x3FF; dst[pos] = attr | (flip | (e2 + tile));` put the mask after the index add, and reusing e2 for the mask (`ands r6, r2`) matched retail's in-place mask.
- Changing the prototype from `u32` to `u16` parameters (`dest` stays `void *`) kept all 16 callers matching, because they pass constants or u16 values.

Added 2026-12-06 (sub_08081E50 matched, 83 diffs -> 0, old_agbcc):
- **A global's literal reloaded at each use inside a loop (`ldr r2,=G; ldrb r2,[r2,#8]; ... ldr r1,=G; strb r0,[r1,#8]`), while the same global before the loop is loaded once, is a pointer local assigned before the loop.** `lr = &gData_02006190;` after the pre-loop uses (which keep the global), with `lr->` inside the loop. loop.c hoists the pointer, global-alloc gives it no register, and reload rematerialises the constant at every use. Its reload order also shifts reload-register round-robin for the rest of the body (several `ldrb rN` choices fixed at once). Assigning `lr` before the pre-loop uses makes cse route those through the spilled pointer too.
- **`subs r2, r0, #3` before `movs r0, #3` is `start = n - 3; cnt = 3;`** in that order, with `start` an `s32` (`ble` not `bls` for the later `start + i + 1 > 9`).
- **Two table lookups joined at one `adds r3, r1, r0` (t in r1, base in r0) are each `name = table[...] + base;` into a fresh local used only by the call.** Reusing an earlier call-crossing `s` put the sum in r4; separate `t`/`bs` locals tied bs to r3.
- **An else-arm that reloads the same literal for two calls (`ldr r3,=B; bl; ldr r0,=B`) while cse would share it needs a block boundary between them.** `do { call(x, 4, 6, B); } while (0); x += f(B);` gave it. A `B` vs `A + 22` spelling gives a separate `adds`.
- **Removing `do { do { r = ...; } while (0); } while (0);` weighting from the row pointer fixed the whole loop's register assignment** once the other statements were right. Weighting tricks from an older draft can work against later fixes.
- **Do not wrap a u16 bitfield in a union to get a byte view: agbcc pads every struct and union to 4 bytes,** so it moves the fields that follow. Split the field instead (`u16 unk428_0:4; u16 unk428_4:1; ...`): `if (s.unk428_4)` compiles to `ldrb; ands #0x10`. A `u8 x:3` declared after `u16 a:5; u16 b:8;` sits in bits 13..15 and keeps byte access for its other users.

Added 2026-12-06 (sub_08001518 / DrawSlotSpriteTriplet matched, 63 diffs -> 0, old_agbcc):
- **Each narrowed u16 parameter kept twice at entry (`lsrs r0,r0,#16; mov r8,r0; str r0,[sp,#4]`, `lsrs r6; mov ip,r6`, ...), with the copies used only by one switch arm's call, comes from `if (p == 0) return 1; if (idx >= p->slotCount) return 1;` written as two `if`s.** The combined `if (p == 0 || idx >= n) return 1;` merges the copies away (63 diffs). Explicit `i2 = idx;` copies never reproduced it: cse follows the switch's compare branches into the case and merges them. In a `do { } while (0)` the copies survive but land in the wrong registers (53 diffs). With the two-`if` guard the source needs no copy locals at all.
- **Retail's shared `ldrh; adds; strh` tail across switch cases, with the default arm doing `movs r0,#0; strh; movs r4,#1; str` in that order, is `default: p->unk08 = 0; res = 1;`.** The `res = 1;` first order makes cross-jumping share only the `strh`.
- Permuter fix in this change: `import.py` strips `__attribute__` (pycparser cannot parse it), so packed/aligned structs such as `union EffectCommand` had the wrong layout in every candidate. `import_function.py` now saves the attribute-preserving declarations as `prelude_full.c`, and `compile.sh` compiles them plus only the candidate's function.

Added 2026-12-06 (sub_080472EC matched, 2 diffs -> 0, old_agbcc):
- **A constant materialised *between* a store and the reload of the same byte (`strb r0,[r2]; movs r1,#127; ldrb r2,[r2]; adds r0,r2,#0; ands r0,r1`) comes from an earlier, unused computation with that constant: `ov->x = v; slot = ov->x & 0x7F; id = ov->x;` (`u8 slot` never read).** cse forwards the stored value into `slot`'s AND, then reuses that QImode `0x7F` pseudo for the later `(u8)(id & 0x7F)`. flow deletes the dead AND but keeps the constant set, so it sits above the `id` load. Expand alone always gives load-then-constant (`-fforce-mem` forces the MEM operand before `preserve_subexpressions` forces the constant). The sibling sub_08049B44 has the same `strb; movs r3,#127; ldrb` shape.
- **How it was found:** an earlier session moved the constant insn above the store with gdb at `local_alloc` and got 0 diffs, so the gap was only the constant's RTL position. A throwaway `junk = (u8)(i & 0x7F);` after the store matched at once, which confirmed the cse-reuse route; the readable form is the unused slot index.

Added 2026-12-06 (sub_08049B44 matched, 141 diffs -> 0, old_agbcc):
- **A loop-exit arm placed after the end of the function (after a later switch case) and reached by an inverted branch (`bne <far>` to `set flag; movs r0,#ret; b epilogue`) is an early `if (x) { ...; return ret; }` inside the loop.** loop.c's find_and_verify_loops moves a conditional arm that ends in a jump out of the loop to after the loop, and cross-jumping then keeps that copy of the shared `return ret` tail. Writing it as one if/else chain followed by a single `return ret;` keeps the arm in line (75 diffs).
- The same unused-local trick as sub_080472EC fixed the `strb; movs r3,#127; ldrb` order here: `slot = ov->unk7C8 & 0x7F;` right after the store.

## sub_08040080: shared return blocks need explicit gotos, and do-while can reorder global allocation
- agbcc does not cross-jump two `return K` blocks into one. When retail jumps backward or forward into a single `movs r0,#K; b end` block, write `goto label` to one copy of the return.
- Source order decides block order. Retail's `unk816 = n; return 0x7E` block came before the `sub_08009764(buf)` block, so the store goes inside the inner switch (case 0x14DD) and the print follows the switch.
- A `do { } while (0)` around one assignment raises that pseudo's global-alloc priority. Here `do { fmt = ...; } while (0)` on the multi-predecessor 0x133A case put fmt ahead of a shift temp, so the temp moved to r7 and `n` got r4. Do not wrap a statement in a block that cse should follow from the switch, such as the single-predecessor 0x1339 case: the wrapper starts a new block and loses the reuse of the earlier shift.

## DrawCardListPanelTilemap (sub_080AE6A0): s32 is long, a separate base symbol, and a u16 temp before an index
- `s32` is `int32_t`, which is `long` with this toolchain. A `long` loop counter compared against a ternary bound got a separate copy pseudo (`adds r1,r6,#1; adds r6,r1,#0`) and a constant-0 first test. `int j` gave retail's single register.
- When retail loads two literals for one global (here 0x0200A2A0 + 0x180C) while another access uses a literal 0x0200AAA0, the second access goes through a separate symbol (`gData_0200AAA0`), not `gData_0200A2A0.unk800`. Otherwise cse derives the first address from the second base and adds a copy pseudo that changes allocation.
- Retail's `col + 0x80` was kept as a spilled pseudo, not folded into the base literal. Assign it to a local in the for-init (`for (i = 0, base = col + 0x80; ...)`).
- `lsls #16; ldr base; lsrs #14` (base literal between the shifts) is a u16 temp: `id = f(); e = table[id];`. The zero-extend happens at the assignment, and combine folds the later shift into the index.
- A value the branches set and a later sum that reuses the same variable share one pseudo. Retail used a separate `row` temp, and `pos = n + row + j` got its own register.

- **Two loops sharing temps (sub_08035BA4):** when a function holds two similar loops, sharing locals between them (`m`, the table pointer) merges pseudos and skews allocation in *both* loops. Give loop 2 its own temps (`m2`, `tbl2`). A table load hoisted to the loop pre-header *before* other invariants needs `tbl = gData_...;` as the first statement of the loop body. A bound computed via `(q = BASE, p = &q[side], ...)` loads the base before the index, while `p = &BASE[side]` loads it after.

- **Cross-jump direction / reload round-robin (sub_080546C4):** a reload register one off (r2 vs r1) can mean retail had a *duplicated* tail that jump2 cross-jumped away; the extra reloads in the deleted copy advance reload's round-robin spill-reg counter. Writing the tail out fully restores the choice, but jump2 deletes whichever copy's jump it processes first. To keep the earlier copy, make both copies land on an existing label after their `r0 = 0` merge: put the `fail:` block at the end of the switch body, so it falls into the post-switch `return 0`, and the later case folds into the earlier one. New labels made by do_cross_jump (uid >= max_uid) are never in the jump chain.

- **Clone a matched sibling wholesale (sub_080AE8F4):** the slot-1 twin of DrawCardListPanelTilemap went from 163 to 2 diffs by rebuilding it on the sibling's exact source (u32 locals, `base = col + 0x80`, index loops `for (i = 0; i <= 9; i++) f(&buf[(i + 4) * 0x20])`, switch case order 0x16 then 0x15, old_agbcc). A pointer-walk loop with a hoisted zero that must come *before* the counter init means loop.c reversed an up-counting loop. Retail's store pointer still walks forwards, so write the index as `[(9 - i) * 0x20 + 0xA]` with `i` counting up. Reversal then flips the giv to forward.

GCSE PRE / global-alloc priority: when same-size diffs show odd copies like `mov ip,r3 ... mov r3,ip` around inner loops, move pointer increments to the end of the loop body so GCSE PRE reproduces them. When only high registers (r8-sl, ip) differ, it is global-alloc priority, and live lengths are counted before combine: an equivalent expression that makes more RTL (e.g. a u16 field narrowed with (u8) instead of a u8 field) can reorder allocation without changing the emitted code (sub_080A60A0).

Symbol vs integer base and SImode constants (sub_080C7AA4): when retail loads a RAM base from the literal pool and combine will not fold an ldrb into an and, retail used a real symbol, not an integer-constant address: add SET_DATA in asm/data_symbols.s. For `subs r0,#76` derived from a known register value (reload_cse_move2add), the constant must be loaded in SImode: `(u32)-((code = ROM_HEADER_GAME_CODE_HI >> 8) ^ 0x4A) >> 31` with a u32 temp embedded in the expression; a HImode constant fails move2add's mode-size check. Equal-priority pseudos are ordered by the gcse hash bucket order, which depends on the hash table size (n_insns/2 | 1), so such matches are fragile to insn-count changes.

Duplicate tails enable giv reduction (sub_080731B8): writing two separate `out[n++] = id` stores (jump2 cross-jumps them back into one) doubles the giv's uses, so loop.c's benefit check passes and out+n is strength-reduced into a pointer. To stop GCSE PRE reusing an earlier `id >> 7`, make id u16 and write `id & 0xFF` (combine drops the mask later). A long-lived `const u32 *stats = table;` local with no hard reg is rematerialised at each use, and those extra reloads shift reload's round-robin counter. Indexing `out[i]` directly instead of a u8 local avoids a regmove tie and gives retail's early-clobber mul reload (`mov r2,r8; muls r2,r0; adds r0,r2,#0`).

Loop-test duplication threshold (sub_0805A754): jump.c only copies a loop's exit test in front of the loop if the test is at most 30 RTL insns (LOOP_TEST_THRESHOLD). Retail with a rotated loop but ours jumping to a bottom test means the test is too long: shorten it with the comma idiom `(p = base, sd = side, bit = p[sd].x), (p[sd].y << 1) | bit`. After the copy, cse_around_loop lets the body reuse the test's registers. A GNU statement expression `({...})` there leaves BLOCK notes that disable cse_around_loop. A 7-bit count split across two bytes can be written as one packed bitfield (`u8 counter:7 __attribute__((packed))`), which reproduces the split byte read and store. agbcc pads a union to 4 bytes, so check field offsets after one.

Check the compiler first (sub_080994C8): a draft with no `/* match-compiler: old_agbcc */` comment builds with agbcc; a size mismatch with many register diffs may just be the wrong compiler. Separate temporaries per loop: when retail keeps a struct temp in different registers in two loops, give each loop its own temporaries; a shared one stays live across both loops and is spilled.

Pointer-add vs subscript (sub_080DA51C): `*(buf + idx)` and `buf[idx]` can allocate differently. With `buf[idx]` the address add lands in its own register group, which can leave two pseudos tied on local-alloc priority. With `*(buf + idx)` the add joins idx's group and breaks the tie. Splitting a long expression into separate statements changes which subexpressions loop.c hoists. `+ 0x20000u` (unsigned) turns an asrs into lsrs.

Volatile re-read and indexed loops (sub_0803FA8C): when retail reloads a field from memory right after storing it, write the store through a volatile local pointer (`vu8 *side = &s->f; *side = 1 - s->f;`); making the field itself volatile changes much more. For a nested loop where retail has `adds rX,ri,#1` before the row multiply, index the array inside the inner loop (`*(g->arr + i * 11 + j)`) rather than walking a precomputed row pointer, so strength reduction hoists the row pointer after loop.c's i+1.

Keep a zero-extend separate (sub_080DF814): `hi = (c & 0xF0) >> 4` instead of `c >> 4` stops CSE from merging the u8 zero-extend shift into `lsrs #28`; combine drops the mask later. A per-statement block `{ u8 *base = buf; s32 idx = ...; *(base + (idx + ...)) = v; }` gives base a valid REG_EQUIV, so local-alloc moves the load to just before its use. `tw * (y >> 3)` vs `(y >> 3) * tw` decides whether loop.c hoists y>>3 (short live range = not hoisted).

Struct copy for shared shifts (sub_080ABE58): reading two bitfields of one word through a register struct copy (`e = arr[i]; c += e.sub; b += e.cnt - e.sub;`) gives a shared `lsls` with separate `lsrs`, where explicit shifts get merged by CSE. Copying a switch selector into an `s8` local adds sign-extend insns that combine later removes; they lengthen the loop before register allocation and so change global-alloc priorities. Declaring a global as a struct larger than 4 bytes turns an `ldr` into an `ldrh` for its u16 bitfields.

Dead computation that survives (sub_080AEC28): when retail reads a value into a register and never uses it, then reads it again, try a computation whose result is unused but whose operand tests make branches: flow deletes the division, but the compares last until jump2, after reload delete_computation no longer removes the feeding insn, and the branch labels stop CSE reusing the first read. An unused if/switch that only assigns constants is removed too early by CSE. Use one local per repeated field read; a shared variable becomes one long-lived high-priority pseudo.

Use the real field instead of a pointer local (sub_080B2D54): a `sw = &arr[1]` pointer local gets merged with an address used just before it (a test of a neighbouring byte), keeping that address live and changing its register; reading `gData.arr[1].count` directly avoids it. Likewise use a variable directly instead of a copy (`z = x`) so the compiler spills the original as retail does.

Twin first (sub_080B2BC0): the function sat at 2 diffs after long hand-tuning, and cloning its freshly matched twin (sub_080B2D54) with the slot and constants changed matched at once. When a twin matches, re-derive the other one from it rather than tuning the old draft.

Identical arms leave a dead load (sub_080030A8): when retail loads a table value and throws it away, write `if (tbl[c] != c) { c = tbl[c]; A; } else { A; }`. jump2 merges the identical arms after reload, so only the load survives. Separate locals per phase (one set for measuring, one for drawing) took this function from 214 diffs to 33. Constant AND masks: keep `x = 2;` assigned and test `byte & 2`, so CSE reuses the register that holds the constant and puts it first in the and.

Stack slot order and allocation priority (sub_0809C9FC): two spilled temps get their stack slots in pseudo-number order, so declare the one that should get the higher slot in a nested block after the other (`{ u32 gap = 30 - w; src += gap; }`). Wrapping a loop's init in `do { i = 0; } while (0);` adds a weighted reference to i, enough to lift its global-alloc priority past a close rival.

Re-read after increment (sub_08026250): retail's `strb; movs rK,#C; ldrb; ands rX,rK` right after `f++` comes from copying the field into a u32 local and testing `(u8)(local & C) == 0`. The SImode zero-extending load stops CSE reusing the stored value. To keep separate range compares instead of a merged subtract-and-compare check, use nested ifs or a `switch` with case labels; `&&` folds them.

Constants held in variables (sub_08072AD8): when retail rebuilds a small constant with `movs #imm` right next to each use instead of hoisting it or folding it, assign it once to a variable at function level (`hiMask = 0x80; loMask = 0x7F;`). Reload then rematerialises it beside each use. Statement order of initialisations changes live lengths, and with them global-alloc priority (refs x log2 refs / live length): moving `bank = 0` earlier dropped it just below a rival and fixed an r8/r9/sl assignment.

Breaking an exact priority tie (sub_0802F73C): when two pseudos tie on global-alloc priority the lower pseudo number wins. Live length counts deleted NOTE insns, so an equivalent form that leaves folded notes inside a loop (`(x & 0x80) >> 7 ? A : B` instead of a plain test) lengthens a pseudo's live range and drops it below its rival, with no change to the emitted code. Separate locals per switch case took this function from 109 diffs to 7.

Iterate on the parameter itself (sub_080E03B8): when retail's prologue copies the pointer argument (`adds r4,r3,#0`) before extending another argument, the source walks the parameter directly. A local `p = d` copy swaps those two instructions; give the parameter the walked type (`const u8 *d`) instead. A range test like `c >= '0' && c <= '9'` gets canonicalised (`> 0x2f`); a nested switch with cases '0'..'9' keeps retail's `cmp #0x30; blt`.

Base pointer local vs direct global access (sub_0809269C): a `g = &gGlobal` local made every field a base+offset access; reading `gGlobal.bank[1].field` directly turns the bank-1 addresses into symbol+offset constants that loop.c hoists, as retail does (259 diffs to 63). To clear one flag bit as `movs #3; negs` (-3), clear a 1-bit field; `&= ~2` or `&= 0xFD` folds to #253.

Comparison constant held in a variable (sub_080B50B4): `a < 5` is canonicalised to `a <= 4` (`cmp #4; bhi`); keeping the 5 in an unsigned function-level variable (`u16 perPage = 5;`) preserves retail's `cmp #5; bcs`. An s32/int variable does not work.

Compiler choice can hinge on one idiom (sub_080F091C): old_agbcc folds `(s16)x & 0xFFF` into an ldrh, while agbcc keeps retail's `ldsh` + `ands`; if a draft plateaus, try the other compiler. Retail's register choices sometimes come from one variable reused for unrelated values (raising its priority); that is a legitimate C shape when separate locals cannot reproduce it. Loading a table address before computing its index keeps that register out of the spill set and fixes the round-robin reload registers across the function.

Straddling bitfields (sub_080E00C4): a value read as `(b0B >> 4) | ((b0C & 0x3F) << 4)` is one 10-bit field crossing a byte boundary. Declare it as a packed bitfield (`u16 lo4:4; u16 h10:10;` in a packed struct at 0x0B); agbcc then emits the split byte loads with retail's OR operand order, where explicit shifts left the OR result in the wrong register (2 diffs that no cast combination fixed).

Stopping loop rotation (sub_08071BA0): when retail keeps a call test at the top of a loop and ends with `movs r0,#1; cmp r0,#0`, the source is `do { ...; if (!f(&buf)) goto done; ... } while (more);` with `more = 1` set once. A `break` lets expand_end_loop roll the test to the bottom. The trailing compare is `more` rematerialised from its constant. An address built as `(base + 0x561B) + i` comes from a `[1][i]` index on a `[2][11]` array view, not `[11 + i]`.

Union padding shifts later fields (sub_080B8D90): agbcc pads a union inside a struct to 4 bytes, so every field declared after it lands 4 bytes too far; recheck later offsets (here unk18DE came out at 0x18E2) and size the STRUCT_PAD after the union. `do { stmt; } while (0)` around a statement that uses a variable raises that variable's weighted reference count, a reliable way to reorder two pseudos in global allocation.

Multi-set variables block range proofs (sub_080AEE08): when retail keeps a narrowing (`lsls/lsrs #16`) that ours drops because combine proved the value already fits, assign the value to the variable a second time (`w = (u16)(...); cnt = w;`). A multi-set pseudo loses combine's nonzero-bits knowledge. The reverse also holds: a variable set once instead of three times has lower allocation priority.

Let loop.c build the pointer (sub_0808F434): when retail's inner loop pointer setup comes after the per-case `i+1`, write the store address in full inside the inner loop (`((u16 *)(vram + row + col))[k] = h`) instead of a dst pointer set before it. loop.c then strength-reduces and reverses the counter itself, in retail's order. A plain outer `for` with no `i++` in the cases lets gcse produce retail's per-case `t = i + 1` and a single join copy.

- **sub_0809970C:** declaring a block's locals inside the else-branch gives them later pseudo numbers than a loop-hoisted symbol, which reorders their stack slots (hoisted symbol at sp+8, local at sp+12). An extra copy (`pos = a; f(pos)`) adds one RTL insn that keeps loop.c from hoisting a constant out of the loop.

- **sub_080A7E04:** `x |= cond ? K : 0;` reproduces retail's 'orr in the then-arm, zero-extend in the else-arm, copy at the join' flag building. Reading fields through `(*pp)->f` instead of a cached `r = *pp` keeps the per-test reloads (global CSE merges them through a local). An up-counting fixed-count clear loop is reversed and its counter dropped (`cmp r0,r1; bge`); a down-counting one keeps the counter.

- **sub_08097100:** a constant assigned to a variable at the top of the function (`s32 mask = 0xFFFB;`) gets no hard register, so reload rematerialises it right at the use (`ldr` after the `orrs`). Inline it becomes a HImode pseudo needing a reload copy; assigned just before the statement, the `ldr` moves above the `orrs`. Loop args written `(u16)(i * 4 + K)` stop loop.c's strength reduction and hoisting.

- **sub_08090BF4:** an `if (n >= 1)` test gets canonicalised to `n > 0` (`cmp #0; ble`); when retail has `cmp #1; blt` after a `cmp #K; bhi`, the source is a switch whose cases cover 1..K: the case-range tablejump fallback emits the upper bound test then `< 1` with the constants untouched.

- **sub_08054F48:** when retail merges several 'counter++; tail call' exits and ours comes out too long, route just one exit through a semantic `goto done` placed after the shared failure call; jump.c's cross-jump then merges the rest. Index arrays directly (`a[i * 11 + k]`) and let loop.c build the pointer: an explicit pointer local blocks retail's selective strength reduction.

- **sub_080412D4:** a u8-returning `static inline` getter for a byte field lets CSE share its load with a byte-width compare of the same field; the second use stops combine folding the `ldrb` into the `cmp`, reproducing retail's early address + separate load. Passing a pointer assignment as an inline's argument (`f(x, p = &a->b)`) fixes the evaluation order between the two arguments.

- **sub_080AF904:** copying a shared tail into an early exit (instead of `goto done`) still gets merged back by jump.c's cross-jumping, but the duplicate RTL shifts reload's register rotation by one, which can fix a last off-by-one register diff. A `switch` with `case K`/`default` keeps a bitfield's `lsls/lsrs; cmp #K` extraction where an `if` gets folded to `ands; cmp`.

- **sub_0808C658:** a count-down outer loop that contains an inner loop gets `i-1` hoisted before the inner loop by old_agbcc's lcm.c PRE (`subs rX,rI,#1` ... `adds rI,rX,#0` at the latch): write it count-up and loop.c reverses it to retail's shape. When retail reloads a constant (`movs #15` twice) but ours inherits it (`mov r8,r2`), a `(u16)` cast on the earlier AND changes its mode and blocks find_equiv_reg inheritance.

- **sub_08088494:** when retail computes an index shift *before* the array base (`lsls`; `ldr =K`; `adds base`; `adds`), and every pointer-local form emits the base first, write the access as a direct array assignment `arr[i] = arr[j];` (and re-read `arr[i]` later instead of through a saved pointer). expand_assignment expands the store address index first, and CSE still shares the base and keeps the address in a register.

- **sub_08092210:** gcse copies (`k+1`, `v+6`) are created in hash-bucket order, which follows the variables' register numbers, i.e. declaration order; spilled values then get stack slots in that order. When only stack slots are swapped, reorder local declarations. Declare a ROM table non-const when retail reloads it inside a loop (const lets loop.c hoist the load).

- **sub_080005D4:** a pointer increment computed into a register just before an unrelated loop-entry `cmp` is gcse PRE hoisting `p = p + 2` from `*p++ = A; *p = B;` written identically in both following arms; write the arms that way instead of with a `last` pointer or `p[1]`. Identical statements in both if/else arms are needed for jump2 cross-jumping to reproduce retail's merged copies.

- **sub_0803D844:** a `cmp; beq; cmp; beq; b` ladder on one value is a `switch` with two cases, not an if/else-if chain. When the order of argument moves flips at a call (`mov r0,r8` / `adds r1,rX`), check the parameter width in the prototype: a u16 parameter adds a narrowing that changes the evaluation order; retail's caller saw a full-word parameter.

- **sub_080258CC:** callees declared to return `u16` and stored straight into 1-bit bitfields (no `& 1`) change which constant-1 register gets priority: the test constant moves to a high register and each store mask becomes a fresh `movs #1`. A `|= 0x40` on a flags byte written as a 1-bit bitfield store (`p->f6 = 1`) lets local-alloc tie the OR result to the constant's register.

- **sub_080B1134:** one u16 variable can produce both a signed `ble` (against a ternary of s32 limits) and an unsigned `bhi` (`<= 4`): combine drops the zero-extend. A pointer local set to a global at one point and used only in the next block makes the address literal load before an index shift there, while the global form elsewhere keeps retail's register copies.

- **sub_08043424:** when retail merges identical `bl f` tails from several switch cases into one and ours keeps one separate, the last case is falling into the end label: flow.c leaves a `(use (const_int 0))` after the call that blocks jump2 cross-jumping. Add an explicit `default: return 0;` (or end that case with its own `return 0;`).

- **sub_080E487C:** splitting a loop counter's init into its own statement just before the loop (`rows = 0; t = ...; for (; rows < h; rows++)`) lengthens its live range by one insn, which lowers its global-alloc priority enough to swap it with a competing temporary.

- **sub_080E527C:** when two gcse-created spill slots are swapped (e.g. a `p - 8` copy and a hoisted shift), their order follows gcse hash-bucket order, which depends on the base variable's register number. Move that variable's declaration later (declare other blocks' locals at function level before it) until the slots flip.

- **sub_0801FC5C:** through a pointer, fold-const's optimize_bit_field_compare turns a bitfield test into `ands #mask`; reached through a variable array index (non-zero offset) it bails and keeps retail's `lsls #27; bge`. Switch cases written in retail's block order put a shared `movs r0,#0` return block first so every other `return 0` branches to it.

- **sub_08058E28:** when retail forms one global's address from another (`ldr =B; subs #0x18`), both must be reached from the same symbol (a struct array over the lower one). For a `sel = 0; return 1` exit shared by several switch cases, give each case its own copy and let one case `break` to a tail after the switch: cross-jump merges only from the common suffix, reproducing retail's partial merge; a `default:` tail does not.

- **sub_080B148C:** retail keeping one value in the same register across several unrelated phases (count, position, base, old value) is one multi-assigned local, not separate ones. A 2-byte shift across the whole tail can be a single missing reload: flip the if/else (`if (n <= 4) {..} else {..}`) so the else arm re-reads the value (`mov r0,r8; subs #5`).

- **sub_0803869C:** reading a value once into a `u16 code` local and comparing it with several constants keeps the constants as immediates; repeating the full lookup expression in each comparison makes the compiler hold the constants in registers. A callee declared u16 but called by retail as u32 (no `lsls #16` narrowing after the call) needs a function-pointer cast or a local u32 prototype.

- **sub_080E4C20:** retail holding a loaded byte in one register for compare/+1 and a separate spilled copy for a call is `cnt = *p; c2 = (u8)cnt;`: the cast stops CSE merging the two (combine reduces it to a plain copy later). Explicit `sub_080F2200(a, b)` SwiDiv calls are not the `/` operator (`__divsi3`).

- **sub_080303D8:** when retail spills a loop value to the stack because some register is occupied through the loop by a variable that is never read there, keep that variable live with an identical-arm test after the loop (`if (lo != j) return 0; else return 0;`): it counts for allocation, then jump2 cross-jumps the arms and deletes the compare after reload. Compare register-to-register (a high reg against 0 leaves a dead reload move) and nest `do{}while(0)` to restore the variable's priority.

- **sub_08011C10:** a list at a fixed offset inside a global struct must be a real member for the compiler to fold `base + off` into one constant; reaching it via a cast or by overindexing a neighbouring array (`unk29A4[0x80 + i]`) does not. A do-while(0) wrapper macro used at some (not all) write sites can tune one variable's allocation weight: too many sites overshoot and reshuffle other registers.

- **sub_0803C484:** loop.c hoists a constant used at several in-loop sites only when 13 * savings * lifetime >= the loop's insn count. If retail spills and rematerialises a constant that ours leaves inline, assign it to a variable one statement before its first use (`m = 0x7F; ... & m`) to lengthen the lifetime past the threshold. Prove such hypotheses quickly with `-fmove-all-movables`.

- **Landing check (sub_080030A8 / sub_08071BA0):** integrate_c.py compiles with -Werror while match_function.py does not, so a file can MATCH yet fail to integrate (e.g. a local prototype conflicting with the header). Check the commit contains the `src/` change and that `build/split/<fn>.c` is no longer naked.

- **sub_08071BA0 re-land:** a definition must agree with the header prototype or integrate_c.py's -Werror build rejects it. Take the header's `void *` and assign it to a typed local; codegen is unchanged.

- **sub_080EF2FC:** a single-use constant assigned to a variable is moved down to its use by local-alloc's update_equiv_regs; `do { k = 0xFF; } while (0);` doubles its ref weight and keeps it in its own register (retail's ip). A store through `*&p->field` avoids the union and/ior path that combine folds, keeping retail's movhi copy.

- **sub_0802F9C4:** when retail's high-register assignment (r8/r9/r10) is a permutation of ours, reuse the same counter variable across loops where retail uses the same register (e.g. removal loops on `j`, not a fresh `k`), and share a result variable between switch cases; one shared pseudo's higher priority cascades the whole order.

- **sub_08071518:** a `static inline` function's u16 return value is not promoted to SImode like a u16 local, so storing it into a bitfield emits the mask constant first and combine folds the load/shift into the later move (retail's `adds #48; movs #31; ldrh; lsrs; ands`). Wrap the call in a GNU statement expression `({ f(x); })` so it expands after the destination address.

- **sub_08032640:** cse2 follows at most 10 blocks per path (PATHLENGTH). Followable branches early in a function (entry null/side tests) use up slots, so later cases fall outside a path and keep or lose constant sharing differently. Route such tests through a shared multi-use label (`goto fail;`); a label with several uses is not followed. Each `do { } while (0)` around a statement adds +1 weighted ref to every pseudo in it, so a small solver over wrap sites can hit an exact priority order.

sub_080929EC: reading a bank count through its packed bitfield with a (u8) cast adds an RTL insn per read; enough of them push a loop past loop.c's 208-insn threshold so a constant stops being hoisted and the address gets retail's register. Use one local per case for saved values instead of a shared one.

sub_080CE838: a do{}while(0) wrapper inside a loop adds a loop-end note that blocks cse1 constant reuse there, so loop.c hoists the wrong constants; remove it. A comma-expression loop header (q = f(), q - base <= N) allocates q before the other loop vars.

TestCardMatchesEffectTarget: a dead 'r = 0;' under a lone case label keeps that label distinct from the next, adding a dispatch path step; that pushes a later case past cse's 10-step PATHLENGTH so a table address is reloaded fresh as in retail.

sub_08093678: initialising a pointer to NULL before its real assignment makes it multiply-set, so the compiler re-reads through it after stores like retail; nested do{}while(0) around a loop increment (5 levels) raises its alloc priority above a derived counter.

DrawCardDetailStats: loop-invariant shifts written inside a loop get hoisted by loop.c and that sets allocation; an extra '& 7' after a shift changes cse1's treatment so it hoists at the retail point; a separate 'kp = k + 6' local fixes combine's plus-to-ior and reload order.

BuildUnk020214E0CardList: a single-case switch instead of an if stops loop.c hoisting the compared constant; give each switch arm its own local rather than sharing one to fix global-alloc priorities; write 2D-ish indexes counter-first (j + k * 11).

BuildBattleBonusDescriptor: widening a loop variable from u16 to u32 removes zero-extend insns, shortening a competing pseudo's live length enough to flip global-alloc priority; u16 (not u8/u32) bitfields lengthen a constant's lifetime so loop.c hoists it in pass 1 and also give retail's regmove tie in a !x bitfield store.

RunCardEffectScript: when retail copies a value into a fresh register just before a call, check whether the C used a stack-homed variable (srcId) there: reload finds the value was just stored and copies it. Putting a mask in a local (u32 busy = 0xC0) schedules its load before an address computation; declaring a variable u16 instead of s32 adds pre-combine casts that lengthen live ranges and flip alloc priority.

sub_08019BDC: when one shared loop index collects register preferences from several loops, give each loop its own variable; a semantically equal test written as (id ^ 0xFF) == 0 adds pre-combine insns that lengthen a pseudo's live range just enough to drop its allocation priority into the needed window.

- **sub_0805AEB0 (26 KB, 127-way switch, old_agbcc):** block-scope every per-case temporary (`{ u16 x; ... }`) so global allocation keeps `side`/`id`/`code`/`i` in retail's registers; prefer single-case `switch` over `if (tbl[..] == K)`. To force a reload of a loop count in the inner preheader, read the entry test through a struct pointer local set at the top of the outer body (`s = &gData; if (j < s->count)`) while the inner loop uses the global directly (`p = gData.ids;` inside the loop) — the inner ids base stays a pool constant and cse2 derives the count as base-2. Retail re-reading a ROM table after calls means the table was declared non-const: use a non-const linker alias (`gCardStatsRW = gData_08F243CC;` in ld_script.ld — never a SET_ROM_DATA entry, which renames the peel label).

Added 2026-12-27 (sub_803DD68 matched):
- **Loop.c threshold boundary (1-insn margin):** the `&g->unkFBB` address movable must fall to pass 2 (last preheader insn) while the `0x400` constant must move in pass 1. Reached by (a) a branch-local `v400 = 0x400;` assigned between the masked store and its `|=`, giving the constant a 26-insn life so it passes `move_movables` in scan order after the mask; (b) reading the loop test as the global `gTradeState.unkFBB` and the frame table by symbol directly in the loop (no `frames` local) — the extra GCSE PRE copy insn for the symbol base raises the loop `insn_count` by one, which is exactly enough to make the 4027-constant movable "not desirable" in pass 1 (`23*2*2 < 93`) while the long-lived `v400` still passes. One insn the other way flips both. Tail: `u32 temp = g->unkFBB; temp = tbl[temp];` (two assignments, u32) makes the temp load reuse the address register while the shift dest takes r1.
- **sub_8006E84 (NamingScreen, agbcc -O2):** combine merges a constant OR out of a nested term into the accumulator chain (`(core | 0x2000000)` -> pool const `0x2000008`, and `((dw & 0x3FFF) << 16) | 8` -> `movs r0,#8; orrs` hoisted before the dw load). Both are stopped by inline assignments in the expression: `(core | (big = 0x2000000))` alone fixes the first term, but the plain `(eight = 8)` still folds (single-insn const) — pairing it with an inline-assigned temp for the other operand, `((d = ((u32)dw << 16)) | (eight = 8))`, keeps both ORs in place. `+ const` instead of `| const` also stops the merge but emits `adds` where retail has `orrs`.

## Added 2026-12-27

- **`r0` left unused after a call in a non-void function with no `return`:** the earlier callee was seen as returning a value. Cast at the call site (`((u8 (*)(void))SetFlag)()`), keep the callee `void`. (sub_803FC24, sub_803FC64)
- **Two-armed `if/else` assigning constants stays two-armed:** each arm has two statements (e.g. `x = 4; y = 94;` / `x = 122; y = 94;`); with one, jump.c rewrites it to `x = b; if (c) x = a;`. A constant rematerialised inside a later loop (`movs r2, #94`) is the other variable. (sub_801BFB0)
- **Pinning `(x | CONST)` inside a larger OR:** `a | (t = (x << 16) | CONST) | b`. (sub_801BE54)
- **No `i * 8` induction variable, loop ends `i = next`:** the source keeps `next = i + 1` separately, so `i` is not a basic induction variable. (sub_804F850)
- **`*(base + n) = v` and `base[n] = v` can compile differently:** the array form changes aliasing, so a scalar global pointer may or may not be reloaded between stores. (sub_80015A4)
- **Folded base address without reloading the struct pointer:** `(gOamBuffer + 8)[n * 4 + k]`. (sub_8003D10)
- **Table reloaded on every use:** declare it as a const pointer array and read it as `table[0]`. (sub_80015A4, sub_8003D10)
- **Zero bytes of padding in retail where C emits `nop` (`46C0`):** `asm(".align 2, 0");` after the function. (StatusMenu)
- **`(u16 *)buf` cast differs from a struct wrapping a `u16` array:** `((struct { u16 h[512]; } *)buf)->h[n]` gave retail's addressing where a plain cast was 47 lines off. (sub_804F850)
- **Extra copy to steer register allocation:** assigning inside the expression (`x | (attr0 = y & 0xFF00)`) can move another value into the right register. (sub_804F850)
- **Common statement lands after a test:** write it in both arms (`if (c) next = i + 1; else { next = i + 1; ... }`). (sub_804F850)
