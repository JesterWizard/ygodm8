---
name: documentation-style-docs
description: "Use when creating or updating a feature/design doc: H1 title, --- rule, Index, Introduction, optional feature-specific middle sections (Plan, player flow, access, authoring, API, persistence), Code Locations table, TODO, and Limitations & Bugs. Trigger on requests like create docs, write documentation, add design document, feature spec, system write-up, architecture note, or document a feature. Self-contained: the full template is inline in this file — no external files needed."
---

# Documentation Style Docs

Create markdown documentation with a predictable, contributor-friendly
structure. This skill is **self-contained**: the template is inline at
the bottom of this file. Copy it, fill it in, and adapt it to the
target repo — nothing else needs to be read or referenced.

## How to Use the Template

1. Copy everything inside the ```` ```markdown ```` fence in
   [Template](#template) below into the new doc file, at the repo's
   documentation location (commonly `documentation/<kebab-case-name>.md`).
2. Replace every `<placeholder>` with real content for this feature.
3. Delete the sections marked `OPTIONAL` that the feature does not
   need, and any table/note variants that do not apply.
4. Strip all `<!-- authoring notes -->` comments.
5. Rebuild the Index last so it lists every remaining `##` heading, in
   order. Never ship guidance comments or placeholders.

If an existing doc in the target repo already uses a house style, the
house style wins over this template — match its headings and table
formats instead of forcing these.

## Output Contract

Sections in this order unless the user asks otherwise:

1. H1 title — plain feature name in title case, not a slogan.
2. Horizontal rule (`---`) on the line after the H1.
3. `## Index` — bullet list of anchor links to every `##` section
   below, in document order. Anchors are the heading lowercased, with
   punctuation dropped and spaces turned into `-`; e.g.
   `Limitations & Bugs` → `#limitations--bugs` (double hyphen, because
   the `&` drops out and both surrounding spaces become hyphens).
4. `## Introduction` — what the feature is, the problem or previous
   behaviour it replaces, and the design goal. Name the config toggle,
   command, button, or menu entry that gates it here if one exists,
   and cross-link sibling docs with relative links when behaviour
   touches them.
5. Optional feature-specific middle sections (below), including
   `## Plan` when the feature has stages, rules, or a flow worth a
   table. `Plan` is common but not mandatory if e.g. a Player flow
   section already carries the behaviour.
6. `## Code Locations` — responsibility table (format below).
7. `## TODO` — short bullet list of concrete follow-ups.
8. `## Limitations & Bugs` — short bullet list of known constraints.

Headings are exactly `Code Locations`, `TODO`, and
`Limitations & Bugs` (title case).

Docs in this style do not use a decorative image/GIF block under the
title. Do not add one unless the user provides an asset or asks for it.

## Optional Middle Sections

Insert between Introduction and Code Locations, in reading order
(setup/access first, then behaviour, then API/persistence). Delete
any that do not apply; never leave an empty or placeholder section.

- `## Access` — how the feature is turned on or reached: config flag,
  menu route, command, or button press, usually as a small table.
- `## Plan` — staged model, rules table (`| Rule | Behavior |`), flow
  table (`| Stage | Location | Result |`), or behaviour matrix
  (config/state vs result). Use `###` subsections for sub-models.
- `## Player flow` — the ordered steps a user/player takes, usually a
  `| Step | What happens |` table.
- `## Authoring Assets` / `## Authoring Workflow` — files to drop in,
  manifest/schema format, build pipeline, and "what the build does
  for you" steps.
- `## API` — public functions/constants other code calls, and what
  callers use them for.
- `## Persistence` / `## Save Data` / `## Runtime toggle` — where
  state lives (memory symbols, files, save layout), lifetimes, and
  the flags that enable/disable the feature.

## Code Locations Table Format

Use this 3-column format:

| Feature | Location | Description |
|--------|----------|-------------|
| Feature slice | `FunctionName` in `path/to/file.ext` | What this code is responsible for |

Rules:

- `Location` is backticked: a function name plus its file, a bare path
  for tools/assets/generated files, or a symbol plus the file that
  declares it. Use paths as they exist in the target repo.
- Include wiring rows when they exist: hook/registration files,
  config files, build rules, generators/scripts, and generated
  output — again with the target repo's real paths.
- One row per responsibility, not per function. Group
  tightly-coupled helpers in a single row.

## Style Rules

- Practical, contributor-focused tone. Explain user-facing impact
  first (how you reach it, what changes), then implementation details.
- Short paragraphs and compact bullet lists; prefer tables for rules,
  behaviour matrices, staged flows, and file responsibilities.
- Backtick every file path, function, symbol, config flag, command,
  address, and constant. Bold user inputs (buttons, keys, commands)
  and hard values.
- Keep claims concrete and verifiable in the target repo's code. If
  a value, address, or flag is stated, it must exist as written.
- Cross-link sibling docs by relative path where behaviour touches
  them; do not link with absolute paths.
- Do not hand-document generated lists; if a doc is generated, say
  which tool generates it instead of describing rows.

## Authoring Workflow

1. Identify the feature's user-facing goal, how it is reached
   (toggle/button/command/menu), and the problem it solves.
2. Locate the implementation in the target repo: search for the new
   functions, config flags, manifests/schemas, and wiring; collect
   exact names and paths.
3. Draft from the template below: fill Introduction, pick the middle
   sections it needs, and build the Plan/flow table if the feature
   has states or stages.
4. Fill Code Locations from the files found in step 2 — every row
   must resolve to a real path/symbol in the target repo.
5. Rebuild the Index from the final headings; verify each anchor.
6. Write TODO as specific follow-ups (not wishes) and Limitations &
   Bugs as concrete constraints (bounds, manual steps, edge cases).
7. Run the repo's build/tests if code changed alongside the doc.

## Quality Checklist

- H1, `---`, Index, Introduction, Code Locations, TODO, and
  Limitations & Bugs present, in order; no placeholder text remains.
- Every Index anchor resolves to a real heading; every heading except
  Index appears in the Index.
- Every file, function, symbol, and flag named exists in the target
  repo with that exact spelling.
- Behaviour/Plan table covers all states/modes with no ambiguous or
  missing transition.
- TODO and Limitations & Bugs are present and specific, even if brief.
- Template guidance comments (`<!-- ... -->`) have been removed.
- Tone matches contributor documentation, not marketing copy.

## Template

Copy everything in the fence below. Replace `<placeholder>`s, delete
unused `OPTIONAL` sections and inapplicable table variants, strip the
comments, then rebuild the Index.

```markdown
<!--
Feature doc template. To use:
1. Replace every <placeholder> with real content.
2. Delete sections marked OPTIONAL that this feature does not need,
   and table variants that do not apply.
3. Delete all of these comments before committing.
4. Rebuild the Index to list every ## heading, in order.
   Anchors: lowercase, spaces -> -, punctuation dropped
   (Limitations & Bugs -> #limitations--bugs).
-->

# <Feature Title>

---

## Index

- [Introduction](#introduction)
- [Plan](#plan)
<!-- OPTIONAL: list each optional section you keep, in document order, e.g.
- [Player flow](#player-flow)
- [Authoring Assets](#authoring-assets)
- [API](#api)
-->
- [Code Locations](#code-locations)
- [TODO](#todo)
- [Limitations & Bugs](#limitations--bugs)

## Introduction

<What this feature is, in 1-2 sentences. How the user reaches it
(button / menu / command) and any config flag that gates it,
e.g. `<config_flag>` in `<config file>`.>

<The problem: what existed before, or what was missing/broken.
Cross-link sibling docs with relative links, e.g.
[sibling-doc.md](sibling-doc.md).>

<The goal / design in one short paragraph. If there is a short
contributor workflow, list it numbered:>

1. <step the contributor takes>
2. <what the build/runtime does with it>
3. run the repo's build command

## Plan

<The model in one line, then the detail. Prefer a table:>

| Stage | Location | Result |
|-------|----------|--------|
| <stage 1> | `<FunctionName>` | <what happens> |
| <stage 2> | `<FunctionName>` | <what happens> |

<!-- Keep only the tables/notes below that apply; delete the rest. -->

Behaviour matrix when the feature has modes/config states:

| Config / state | Source | Result |
|----------------|--------|--------|
| default / off | <previous source> | Previous behavior |
| on | <new source> | <what changes> |

Implementation notes:

1. <key constraint: address, bound, ordering, alignment, ...>
2. <key constraint>
3. <sentinel/edge case deliberately preserved, e.g. `<SENTINEL>` stays `<value>`>

### <Sub-model name, if needed>

<Rules, grouped behaviour, or a second table. Common shapes:
### Rules with `| Rule | Behavior |`; ### Session flow with
`| Stage | Behavior |`; ### Asset rules with `| Requirement | Value |`.>

## Player flow

<!-- OPTIONAL — keep when the user/player steps are the spec.
Delete otherwise. Alternative heading: ## Access
(config toggle / how-to-reach table). -->

| Step | What happens |
|------|--------------|
| <input/action> | <result> |
| <input/action> | <result> |

## Authoring Assets

<!-- OPTIONAL — keep for asset/manifest-driven features.
Delete otherwise. -->

Drop a <required asset, format + size> into `<asset folder>/`. <What the
filename/entry becomes: id, manifest row, table entry, ...>

| File | <Generated id> | <Script/tool usage> |
|------|----------------|---------------------|
| `<stem>.ext` | `<GENERATED_ID>` | `<usage>` |

On build, the tooling automatically:

1. <validation step, e.g. `<path/to/validate script>`>
2. <generation step, e.g. `<path/to/generator>` → `<generated path>`>
3. <link/compile step>

No manual edits to `<files the build owns>` are required.

## API

<!-- OPTIONAL — keep when other code calls into this feature.
Delete otherwise. -->

| Function / symbol | Location | Purpose |
|-------------------|----------|---------|
| `<PublicFunction>` | `<path>` | <what callers use it for> |

<!-- OPTIONAL variants, rename to fit:
## Runtime toggle     config flag + default state
## Persistence        state/file layout, lifetimes, save/restore flow
## State allocations  symbols/storage, sizes, lifetime
Delete this comment and any unused variant headings.
-->

## Code Locations

| Feature | Location | Description |
|---------|----------|-------------|
| <responsibility> | `<FunctionName>` in `<path/to/file.ext>` | <what this code is responsible for> |
| <hook/wiring> | `<path/to/wiring file>` | Redirects/hooks the entry point(s) into the implementation |
| <runtime toggle> | `<config_flag>` in `<config file>` | Enables or disables the feature |
| <state symbol> | `<symbol>` in `<path/to/state file>` | <location, size, lifetime> |
| <generator/tool> | `<path/to/tool>` | <what it generates and where> |
| <generated output> | `<generated/path>` | <generated table/include the build owns> |

<!-- Delete rows above that do not apply. One row per responsibility,
not per function; group tightly-coupled helpers in a single row. -->

## TODO

- <concrete follow-up>
- <concrete follow-up>
- <verification step still needed, e.g. test note / smoke check>

## Limitations & Bugs

- <hard constraint the reader must not break>
- <manual step or assumption>
- <bound/coverage limit, and what must be revisited when it grows>
- <failure mode if the normal flow (save hook, teardown, ...) is bypassed>
```
