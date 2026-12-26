---
name: documentation-style-docs
description: "Use when creating or updating a project doc in documentation/: H1 title, --- rule, Index, Introduction, optional feature-specific middle sections (Plan, player flow, access, authoring, API, persistence), Code Locations table, TODO, and Limitations & Bugs — matching the existing docs in this repo. Trigger on requests like create docs, write documentation, add design document, feature spec, system write-up, architecture note, or document a feature. Always use the bundled template at templates/DocumentationStyleTemplate.md."
---

# Documentation Style Docs

Create markdown documentation matching the structure and tone of the
existing feature docs in `documentation/` in this repo (52 of the 59
top-level files there follow the pattern below; the exceptions are
generated backlog lists such as `STUB_EFFECTS.md` — do not mimic those).

## Bundled Template — Start Here

- Template: `templates/DocumentationStyleTemplate.md` (next to this file;
  repo path `.agents/skills/documentation-style-docs/templates/DocumentationStyleTemplate.md`)
- Copy the template as the skeleton, replace every `<placeholder>`, strip
  the `<!-- authoring notes -->`, keep only the middle sections the
  feature actually needs, then rebuild the Index to match the final
  headings. Never ship the template's guidance comments or placeholders.

Reference docs in `documentation/` for variants, read one before drafting
if the shape is not obvious:

| Variant | Read | Notes |
|---------|------|-------|
| Minimal feature | `card-cost-randomizer.md` | Index → Introduction → Plan → Code Locations → TODO → Limitations & Bugs, nothing else |
| Authoring / asset pipeline | `event-cg.md`, `adding-custom-cards.md` | Adds Authoring Assets / Manifest and build sections between Plan and Code Locations |
| Player flow + API | `xyz-summoning.md`, `thought-bubbles.md` | Adds Player flow / Access before or after Plan, API after the flow sections |
| Runtime toggle / persistence | `expanded-graveyard.md`, `save-anywhere.md` | Adds Runtime toggle, Player access, Save Data sections |

## Output Contract

Write to `documentation/<kebab-case-name>.md` unless the user names a
different path. Sections in this order unless the user asks otherwise:

1. H1 title — plain feature name in title case (e.g. `# Thought Bubbles`),
   not a slogan.
2. Horizontal rule (`---`) on the line after the H1. Most repo docs have
   it; keep it for consistency.
3. `## Index` — bullet list of anchor links to every `##` section below,
   in document order. Anchor for `Limitations & Bugs` is
   `#limitations--bugs` (the `&` drops out, leaving a double hyphen).
4. `## Introduction` — what the feature is, the problem or vanilla
   behaviour it replaces, and the design goal. Name the runtime toggle,
   button, or menu entry here if one gates it, and cross-link sibling
   docs with relative links (e.g. `[duelist-deck-viewer.md](duelist-deck-viewer.md)`).
5. Optional feature-specific middle sections (see Variants below),
   including `## Plan` when the feature has stages, rules, or a flow
   worth a table. `Plan` is present in most docs but is not mandatory if
   e.g. a Player flow section carries the behaviour.
6. `## Code Locations` — responsibility table (format below).
7. `## TODO` — short bullet list of concrete follow-ups.
8. `## Limitations & Bugs` — short bullet list of known constraints.

Headings are exactly `Code Locations`, `TODO`, and `Limitations & Bugs`
(title case) — that is the majority spelling in `documentation/`.

Repo docs do **not** use a centered image/GIF visual block under the
title. Do not add one unless the user provides an asset or asks for it.

## Optional Middle Sections

Insert between Introduction and Code Locations, in reading order
(setup/access first, then behaviour, then API/persistence):

- `## Access` — runtime config flag, debug-menu route, or button press,
  as a table (toggle docs: `thought-bubbles.md`, `ante-card-viewer.md`).
- `## Plan` — staged model, rules table (`| Rule | Behavior |`), flow
  table (`| Stage | Location | Result |`), or behaviour matrix
  (config/state vs result). Use `###` subsections for sub-models.
- `## Player flow` / `## Player Flow` — ordered steps the player takes,
  usually a `| Step | What happens |` table.
- `## Authoring Assets` / `## Authoring Workflow` — asset drop folders,
  manifest/schema, build pipeline, and "what make does for you" steps
  (`event-cg.md`, `custom-music.md`, `adding-custom-cards.md`).
- `## API` — public functions/constants other code calls.
- `## Persistence` / `## Save Data` / `## Runtime toggle` — EWRAM/RAM
  symbols (`asm/ram_map.s`), flash save layout, config flags.

Delete any that do not apply. Do not leave empty or placeholder sections.

## Code Locations Table Format

Use this 3-column format (46 of the feature docs use exactly it):

| Feature | Location | Description |
|--------|----------|-------------|
| Feature slice | `FunctionName` in `path/to/file.c` | What this code is responsible for |

Rules:

- `Location` is backticked: a function name plus its file, a bare path
  for tools/assets/generated files, or a symbol plus `asm/ram_map.s`.
- Include wiring rows when they exist: `src_custom/LynJump.event`,
  `configs/runtime.c` / `configs/runtime.h`, build rules in `graphics.mk`
  or the Makefile, generators under `tools/`, generated output under
  `src_custom/generated/`.
- One row per responsibility, not per function. Group tightly-coupled
  helpers in one row.

## Style Rules

- Practical, contributor-focused tone. Explain player-facing impact
  first (how you reach it, what changes), then implementation details.
- Short paragraphs and compact bullet lists; prefer tables for rules,
  behaviour matrices, staged flows, and file responsibilities.
- Backtick every file path, function, symbol, config flag, address, and
  enum/constant. Bold player inputs (**L**, **START**) and hard values.
- Keep claims concrete and verifiable in code. If a value, address, or
  flag is stated, it must exist in the tree as written.
- Cross-link sibling docs by relative filename where behaviour touches
  them; do not link with absolute paths or bare mentions.
- Do not document generated backlogs by hand; if the doc is a generated
  list, say which tool generates it instead of describing rows.

## Authoring Workflow

1. Identify the feature's player-facing goal, how it is reached
   (toggle/button/menu), and the problem it solves.
2. Locate the implementation: grep for the new functions, config flags,
   manifest entries, and LynJump wiring; collect exact names/paths.
3. Draft from `templates/DocumentationStyleTemplate.md`: fill
   Introduction, pick middle sections, build the Plan/flow table if the
   feature has states or stages.
4. Fill Code Locations from the files found in step 2 — every row must
   resolve to a real path/symbol.
5. Rebuild the Index last, from the final headings; verify each anchor
   against its heading (lowercase, spaces → `-`, punctuation dropped).
6. Write TODO as specific follow-ups (not wishes) and Limitations &
   Bugs as concrete constraints (bounds, manual steps, hardware notes).
7. If code changed with the doc, run `make` before finishing.

## Quality Checklist

- H1, `---`, Index, Introduction, Code Locations, TODO, and
  Limitations & Bugs present, in order; no placeholder text remains.
- Every Index anchor resolves to a real heading; every heading except
  Index appears in the Index.
- Every file, function, symbol, and config flag named in tables and
  prose exists in the repo with that exact spelling.
- Behaviour/Plan table covers all states/modes with no ambiguous or
  missing transition.
- TODO and Limitations & Bugs are present and specific, even if brief.
- Template guidance comments (`<!-- ... -->`) have been removed.
- Tone matches contributor documentation, not marketing copy.
