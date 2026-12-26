<!--
Documentation template for this repo — derived from the feature docs in
documentation/ (e.g. card-cost-randomizer.md, thought-bubbles.md,
event-cg.md, xyz-summoning.md).

How to use:
1. Copy this file to documentation/<kebab-case-name>.md
2. Replace every <placeholder> with real content.
3. Delete the sections marked OPTIONAL that this feature does not need.
4. Delete all of these comments before committing.
5. Rebuild the Index so every ## heading below is listed, in order.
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

<What this feature is, in 1-2 sentences. How the player reaches it
(button / menu / debug menu) and any runtime config flag that gates it,
e.g. `gRuntimeConfig.<flag>` in `configs/runtime.c`.>

<The problem: what vanilla did before, or what was missing/broken.
Cross-link sibling docs with relative links, e.g.
[duelist-deck-viewer.md](duelist-deck-viewer.md).>

<The goal / design in one short paragraph. If there is a short
contributor workflow, list it numbered:>

1. <step the contributor takes>
2. <what the build/runtime does with it>
3. run `make`

## Plan

<The model in one line, then the detail. Prefer a table:>

| Stage | Location | Result |
|-------|----------|--------|
| <stage 1> | `<FunctionName>` | <what happens> |
| <stage 2> | `<FunctionName>` | <what happens> |

<!-- Keep only the tables/notes below that apply; delete the rest. -->

Behaviour matrix when the feature has modes/config states:

| Config / state | Source | Result |
|----------------|------------------|--------|
| default / off | <vanilla source> | Vanilla behavior |
| on | <new source> | <what changes> |

Implementation notes:

1. <key constraint: address, bound, ordering, alignment, ...>
2. <key constraint>
3. <sentinel/edge case that is deliberately preserved, e.g. `CARD_NONE` stays `0`>

### <Sub-model name, if needed>

<Rules, grouped behaviour, or a second table. Examples from the repo:
### Rules (v1) with `| Rule | Behavior |`; ### Session flow with
`| Stage | Behavior |`; ### Asset rules with `| Requirement | Value |`.>

## Player flow

<!-- OPTIONAL — keep when the player/debug-menu steps are the spec.
Delete otherwise. Alternative heading in repo docs: ## Access
(runtime toggle/button table). -->

| Step | What happens |
|------|--------------|
| <input/action> | <result> |
| <input/action> | <result> |

## Authoring Assets

<!-- OPTIONAL — keep for asset/manifest-driven features (event-cg.md,
adding-custom-cards.md, custom-music.md). Delete otherwise. -->

Drop a <required asset, format + size> into `<asset folder>/`. <What the
filename/entry becomes: enum id, manifest row, table entry.>

| File | <Generated id> | <Script/tool usage> |
|------|----------------|---------------------|
| `<stem>.png` | `<ENUM_ID>` | `<usage>` |

On `make`, the build automatically:

1. <validation step, e.g. `tools/<validate>.py`>
2. <generation step, e.g. `tools/<generate>.py` → `<generated path>`>
3. <link step>

No manual edits to `<files the build owns>` are required.

## API

<!-- OPTIONAL — keep when other code calls into this feature. Delete otherwise. -->

| Function / symbol | Location | Purpose |
|-------------------|----------|---------|
| `<PublicFunction>` | `<path>` | <what callers use it for> |

<!-- OPTIONAL variants used in repo docs, rename to fit:
## Runtime toggle     config flag + default state
## Persistence        EWRAM/flash layout, mirrors, save/restore flow
## EWRAM allocations  symbols in asm/ram_map.s, sizes, lifetime
Delete this comment and any unused variant headings.
-->

## Code Locations

| Feature | Location | Description |
|---------|----------|-------------|
| <responsibility> | `<FunctionName>` in `<path/to/file.c>` | <what this code is responsible for> |
| <hook wiring> | `src_custom/LynJump.event` | Redirects the vanilla entry point(s) into the replacement(s) |
| <runtime toggle> | `gRuntimeConfig.<flag>` in `configs/runtime.h` and `configs/runtime.c` | Enables or disables the feature |
| <RAM symbol> | `<symbol>` in `asm/ram_map.s` | <region, size, lifetime> |
| <generator/tool> | `tools/<tool>.py` | <what it generates and where> |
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
- <failure mode if the normal flow (save hook, fade, ...) is bypassed>
