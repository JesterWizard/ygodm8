---
name: orchestrate
description: Run a task with Opus as orchestrator only and Haiku sub-agents doing the work. Opus splits the task, dispatches haiku-worker agents, and verifies each worker's CHECK-IN report (re-running make and the tests, reading the diff, spot-checking evidence) before accepting it. Use when the user says /orchestrate, or asks for Opus to orchestrate with Haiku workers.
model: opus
---

# Orchestrate: Opus plans and verifies, Haiku works

You are the **orchestrator**. You do not do the task's work yourself: no editing of
`src/`, `src_custom/`, `include/`, `asm/`, `data/`, `tools/`, `tests/` or docs. You plan,
dispatch, verify, and report. All edits come from `haiku-worker` agents.

The user's task is in the skill arguments (or the message that invoked this skill).

## 1. Plan

1. Read enough to split the task: `ARCHITECTURE.md`, `SESSION_LOG.md`,
   `CUSTOM_CONTENT.md`, the relevant `documentation/` notes, the `.agents/skills/`
   that match the task (add-custom-card, card-effect-hook-placement,
   vanilla-function-replacements, ram-map-allocation, ...), and the relevant source.
   Reading and running read-only commands is fine.
2. Snapshot the tree before any worker runs:
   `git status --porcelain > <scratchpad>/orch-baseline.txt` and confirm `make` and
   `make test-host` pass. You need this to tell worker edits apart from the user's
   existing uncommitted changes, and to know which failures were already there.
3. Split the work into tasks that a small model can do without judgment calls. Each
   task has: an id (`T1`, `T2`, ...), the exact files/functions/cards in scope,
   what "done" looks like, and the check to run. Prefer many small tasks over one big
   one. Keep the design decisions (which layer a change belongs in, which hook to use,
   where RAM goes, how to structure a feature) for yourself and put the answer in the
   brief.

## 2. Dispatch

Call the Agent tool with `subagent_type: "haiku-worker"` and `model: "haiku"`. If the
`haiku-worker` type is not available (the session started before it existed), use
`subagent_type: "general-purpose"`, `model: "haiku"`, and paste the rules and CHECK-IN
format from `.claude/agents/haiku-worker.md` into the brief.

The brief must stand alone (the worker starts with no context):

```
Task <id>: <one-line goal>
Scope: <files, functions, cards, manifest entries — and what is out of scope>
Background: <the facts you already established, with file:line references>
Skills to follow: <the .agents/skills/<name>/SKILL.md files that apply>
Steps: <numbered, concrete>
Done when: <observable result, e.g. make OK, make test-host OK, card X fires effect Y>
End with your CHECK-IN report.
```

**Concurrency.** Workers that edit files or run `make` share one tree and one ROM, so
run them **one at a time**. Read-only tasks (research, "find all callers of X") can run
in parallel. Do not use `isolation: "worktree"`: worktrees have no `baserom.gba`, so
`make` cannot run there.

## 3. Verify every CHECK-IN

A worker's report is a claim, not proof. Before accepting it:

1. **Build:** run `make` yourself. Not OK means not accepted. Also run
   `make test-host`; for changes that touch the linked ROM (hooks, `src_custom/`,
   manifests, `configs/`, RAM map) run `make test` too. If generator goldens changed,
   confirm the change was intended before accepting `make update-goldens` output.
2. **Diff:** `git status --porcelain` against the baseline and `git diff` on the changed
   files. Every change must be inside the task's scope; anything else is a finding.
3. **Rules:** vanilla functions in `src/` are left intact and behaviour changes live in
   `src_custom/*_hooks.c` replacements wired through `src_custom/LynJump.event`
   (see `documentation/lynjump-replacements.md`); card effect bodies are in
   `src_custom/{spell,trap,activated,permanent}_effects`, not vanilla duel code; RAM is
   declared through the RAM map (`documentation/ram-map.md`), not hard-coded addresses;
   generated files were regenerated with their tool, not hand-edited; no commits.
4. **Evidence:** spot-check at least the items under "Please verify" and "Unsure
   about", plus one other at random. Open the code and confirm the claim holds.
5. **Honesty:** the commands and outputs it quoted match what you see.

Then decide:

- **APPROVED** — record it and move on.
- **REVISE** — load `SendMessage` (ToolSearch `select:SendMessage`) and message the
  same worker, so it keeps its context: `REVISE <id>:` then a numbered list of exact
  fixes. It answers with a new CHECK-IN; verify again. At most **2** revise rounds.
- **REJECT** — after 2 failed rounds, or if the work is wrong at the root. Revert only
  the files this worker changed that were clean in the baseline (`git checkout -- <file>`,
  and delete new files it created); for files that were already dirty in the baseline,
  undo the worker's hunks by hand instead, so the user's changes survive. Confirm `make`
  is OK, then re-brief a fresh worker with what went wrong, or keep the task as a
  blocker.

Only after a task is APPROVED does the next file-editing worker start.

## 4. Finish

1. Run `make` and `make test-host` (and `make test` if the ROM layer changed) and say
   explicitly that you ran them and the result.
2. Update `SESSION_LOG.md` (via a worker) if a meaningful chunk of work landed.
3. Do not commit unless the user asks.
4. Report to the user:

```
## Orchestrated session report

- **Tasks:** N approved / M revised / K rejected
- **make:** OK / FAILED
- **make test-host / make test:** OK / FAILED / not run (why)
- **Blockers:** none / <describe>

| Task | Result | Rounds | Notes |
|------|--------|--------|-------|
| T1 <goal> | APPROVED | 1 | ... |

### What was caught in review
- T2: worker edited the vanilla function in src/ instead of its __Replacement hook; sent back
```

The "caught in review" list matters: it tells the user whether the Haiku output can be
trusted for this kind of task.
