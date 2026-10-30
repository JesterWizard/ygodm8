# Effect Data System

---

## Index

- [Introduction](#introduction)
- [Plan](#plan)
- [Code Locations](#code-locations)
- [Skeleton effects](#skeleton-effects)
- [TODO](#todo)
- [Limitations & Bugs](#limitations--bugs)

## Introduction

Custom card effects today are **one C file per card** wired through LynJump hooks and ad hoc field/battle notifies. That cleared the stub backlog, but left ~874 **partial** ceilings in [`PARTIAL_EFFECTS.md`](PARTIAL_EFFECTS.md): the card body exists, yet a shared engine piece (OPT reset, destroy listener, Damage Step hook, continuous stat applier, …) does not.

Player-facing goal: keep the game playable while new cards get cheaper to add — prefer **reusable operations + events + metadata** over another thousand bespoke handlers.

Design goal: introduce a **data-driven effect layer** beside the legacy path. Unconverted cards keep working through existing handlers. Converted cards express behavior as ordered ops with conditions/selectors, and trigger cards subscribe to events instead of being polled or special-cased in `Duel_Check*AfterFieldChange`.

Related living lists:

- Stubs: [`STUB_EFFECTS.md`](STUB_EFFECTS.md) (TODO bodies — currently empty)
- Partials: [`PARTIAL_EFFECTS.md`](PARTIAL_EFFECTS.md) (`ponytail:` ceilings)
- Taxonomy: [`PARTIAL_EFFECTS_TAXONOMY.md`](PARTIAL_EFFECTS_TAXONOMY.md) (ceilings tagged by missing surface)
- Deferred gaps: [`DEFERRED_EFFECTS.md`](DEFERRED_EFFECTS.md) (plain engine-gap comments after Ceiling soft-clears)

## Plan

### Encoding policy (locked)

| Stage | Format | Rule |
|-------|--------|------|
| **Now (2A)** | Hand-authored ROM **C tables** / small `.inc` | Same spirit as spell dispatch and permanent override tables. Runtime is C only. |
| **Later (2B)** | JSON manifest → codegen | Generator emits the **identical** C table layout. |

**Freeze gate before 2B:** do not introduce JSON authoring until Phase 1–3 opcodes and event names stop churning. Premature schemas force constant generator rewrites.

### Target shape

```mermaid
flowchart LR
  hooks[LynJump hooks]
  dispatch[EffectDispatch]
  legacy[Legacy handlers]
  scripts[C effect tables]
  cond[Condition registry]
  sel[Selector registry]
  ops[Operation registry]
  events[Event bus]
  meta[Effect metadata]
  helpers[duel_helpers]
  hooks --> dispatch
  dispatch -->|unconverted| legacy
  dispatch -->|converted| scripts
  scripts --> cond
  scripts --> sel
  scripts --> ops
  events --> scripts
  ops --> helpers
  meta --> ai[AI / UI]
```

- **Dispatcher** — called from existing spell / trap / monster / permanent / turn / battle entrypoints; defaults to legacy.
- **Operations** — parameterized wrappers over [`duel_helpers.h`](../include/duel_helpers.h) (`Op_Draw(n)`, not `Draw2()`).
- **Conditions / selectors** — reusable predicates and target pickers.
- **Event bus** — subscribers for summon, destroy, battle-destroy, damage-calc, Standby, leave-field (replaces hard-coded notify chains over time).
- **Metadata** — category, timing, targeting, params, speed, OPT flags for AI/UI.

### Migration phases

| Phase | Goal | Unblocks PARTIAL cluster | Notes |
|------:|------|--------------------------|-------|
| 0 | `EffectDispatch(cardId, ctx)` → legacy | Foundation | Thin adapters in existing `*_hooks.c` |
| 1 | Op registry over `duel_helpers` | Search / draw / mill composition | Pilots: `one_day_of_peace`, `d_burst`, `grand_convergence` |
| 2 | Condition + selector registries | Choice / targeting debt | Share PickZone filters |
| 3 | Event bus + generic OPT clear on Standby | OPT (~largest), summon, destroy, battle, GY ignition | Highest ROI vs PARTIAL taxonomy |
| 4 | Effect scripts = ordered op sequences + metadata | Simple new cards without new `.c` | **2A C tables** |
| 4b | JSON → codegen same tables | Volume authoring | **2B after freeze gate** |
| 5 | AI reads metadata categories | Semantic ranking beyond action index | Extend `ai_decision/`; legacy fallback |

### How PARTIAL_EFFECTS feeds priority

Ceilings are missing **engine surfaces**, not missing card stubs. Work Phase 3 (events + OPT) before mass card rewrites. Tagging lives in [`PARTIAL_EFFECTS_TAXONOMY.md`](PARTIAL_EFFECTS_TAXONOMY.md) / [`DEFERRED_EFFECTS.md`](DEFERRED_EFFECTS.md); regenerate with `--write-list`.

**Fast clear order (no per-card LynJump):**

1. **List registers** — `GetSpellType` NORMAL (face-up OPT) / EQUIP + `IsActiveDynamicEquipSpellZone` (+ destroy-on-leave beside Premature Burial). One switch case clears many `equip.Register` / re-activate ceilings.
2. **CCTO row** — `Cond_*` / `Op_*` in the card file + one `effects` row in `tools/effect_scripts_manifest.json` (TRIGGER/CONTINUOUS), or a `sGyIgnitionTable` entry. Use `EFFECT_FLAG_OPT` + existing emits; do not add a new LynJump per card.
3. **Script activate** — simple draw/burn/destroy → `effect_scripts_manifest.json` (codegen), not a new `.c` body.
4. **Escape hatch** — only when text cannot share an event/op.

Do not delete `ponytail:` until the surface exists. Do not clone summon/destroy/battle hooks into each spell file.

### Compatibility rules

1. Unconverted card IDs always hit legacy handlers.
2. A converted card may keep a thin `.c` escape hatch for one-off text the op set cannot express.
3. Do not edit vanilla `src/` effect tables beyond LynJump entrypoints.
4. Removing a `ponytail:` requires the missing surface to exist — do not “fix” PARTIAL rows by deleting comments.

### Non-goals (early phases)

- Full TCG chain / Speed rules
- Rewriting all partials in one pass
- Runtime JSON / scripting VM on GBA
- Perfect print-accurate OPT for every card before a generic OPT primitive exists

## Code Locations

| Feature | Location | Description |
|--------|----------|-------------|
| Living partials | [`PARTIAL_EFFECTS.md`](PARTIAL_EFFECTS.md) | Auto from `ponytail:` via `stub_effect_queue.py --write-list` |
| Partial taxonomy | [`PARTIAL_EFFECTS_TAXONOMY.md`](PARTIAL_EFFECTS_TAXONOMY.md) | Same scan, tagged by missing event/op |
| Deferred gaps | [`DEFERRED_EFFECTS.md`](DEFERRED_EFFECTS.md) | Plain comments tagged by missing surface |
| Stub backlog | [`STUB_EFFECTS.md`](STUB_EFFECTS.md) | TODO effect bodies |
| Reusable ops today | `Duel_*` in [`duel_helpers.h`](../include/duel_helpers.h) / [`duel_helpers.c`](../src_custom/duel_helpers.c) | Draw, destroy, mill, discard, LP, search, summon, PickZone |
| Spell dispatch | [`spell_effect_hooks.c`](../src_custom/spell_effect_hooks.c) | Generated ID switch + vanilla table |
| Permanent overrides | [`permanent_effect_hooks.c`](../src_custom/permanent_effect_hooks.c) | `sPermanentEffectOverrides[]` |
| Turn overrides | [`turn_effect_hooks.c`](../src_custom/turn_effect_hooks.c) | `sTurnEffectOverrides[]` |
| Ad hoc field notifies | `Duel_NotifyMonsterZoneChanged` in `duel_helpers.c` | Hard-coded `Duel_Check*AfterFieldChange` — Phase 3 migration target |
| Smarter AI today | [`smarter-ai.md`](smarter-ai.md) / `src_custom/ai_decision/` | Action categories, not effect semantics |
| Planned system root | `src_custom/effect_system/` | Dispatch, ops, conditions, selectors, events, metadata |
| **Effect CCTO (uniform)** | [`effect.h`](../include/effect.h) / [`effect.c`](../src_custom/effect_system/effect.c) | YGOPRO-shaped type+code+cond/cost/target/op; activate + events |
| Generated Effect rows | [`effect_registry.inc`](../src_custom/generated/effect_registry.inc) | Every registry row: script ACTIVATE rows, skeleton trigger rows and the manifest `effects` array. Sorted by cardId, with a per-event index and kind mask, all generated at build time |
| Skeleton ops | [`effect_skeleton.h`](../include/effect_skeleton.h) / [`effect_skeleton_ops.c`](../src_custom/effect_system/effect_skeleton_ops.c) | `EFFECT_SCRIPT_SK_*` step ops, controller-relative targets, filter matching |
| Skeleton triggers | [`effect_skeleton_triggers.c`](../src_custom/effect_system/effect_skeleton_triggers.c) | `EffectCond_Skel*` guards and the activate target gate |
| Skeleton pick | [`effect_skeleton_pick.c`](../src_custom/effect_system/effect_skeleton_pick.c) | Duel cursor for `"pick": true` field steps (PickZone glue) |
| Phase 0 dispatch | `EffectDispatch_*` → `Effect_TryActivate` / `QueryShouldActivate` | Converted → CCTO; else legacy |
| Phase 0 header | [`effect_system.h`](../include/effect_system.h) | Kinds + result codes |
| Phase 1 ops | `Op_*` / `EffectOp_Run` in [`effect_ops.h`](../include/effect_ops.h) / [`effect_ops.c`](../src_custom/effect_system/effect_ops.c) | Draw, mill, destroy, LP, search-by-id |
| Phase 1 pilots | `one_day_of_peace.c`, `d_burst.c`, `grand_convergence.c` | Compose via `Op_*` |
| Phase 2 conditions | [`effect_conditions.h`](../include/effect_conditions.h) / [`effect_conditions.c`](../src_custom/effect_system/effect_conditions.c) | Opp S/T, face-up spell, opp monster, … |
| Phase 2 selectors | [`effect_selectors.h`](../include/effect_selectors.h) / [`effect_selectors.c`](../src_custom/effect_system/effect_selectors.c) | First/exists on field; AI first-match |
| Phase 2 pilots | `d_burst.c`, `dragon_spirit_of_white.c` | Shared PickZone validators |
| Phase 3 events | [`effect_events.h`](../include/effect_events.h) / [`effect_events.c`](../src_custom/effect_system/effect_events.c) | Subscribe/Emit + OPT; `Emit` → `Effect_DispatchEvent` |
| Phase 3 emit sites | `duel_helpers.c`, `battle_damage_hooks.c`, `turn_effect_hooks.c`, `spell_effect_hooks.c` | Summon / destroy / battle-destroy / turn boundary / LP / card activate |
| Phase 3 OPT pilots | `amazoness_call.c`, `d_burst.c` | `EffectOpt_*` cleared on turn boundary |
| Phase 3+ LP / activate | `EFFECT_EVENT_ON_LP_GAIN`/`ON_LP_LOSS`/`ON_CARD_ACTIVATE` + negate latch | `Duel_ChangeLp` → `EmitLpChange`; activate → `EmitCardActivate` + `ConsumeActivationNegate` |
| Phase 3+ LP pilots | `aroma_lp_gain.c` (Bergamot / Cananga / Jasmine) | OPT via `EffectOpt_*` on LP gain |
| Phase 4 scripts | [`effect_scripts.h`](../include/effect_scripts.h) / [`effect_scripts.c`](../src_custom/effect_system/effect_scripts.c) | Step tables = **operation backend** for ACTIVATE Effects |
| Phase 4 pilots | One Day of Peace, Pot of Greed, Grand Convergence | Routed via CCTO → `EffectOp_RunScript` |
| Phase 5 AI meta | `EffectMeta_GetCategory` + `AiMod_EffectSemantics` in [`ai_modifiers.c`](../src_custom/ai_decision/ai_modifiers.c) | Prefers `Effect_GetCategory`; legacy fallback |
| Phase 4b generator | [`tools/generate_effect_scripts.py`](../tools/generate_effect_scripts.py) + manifest | Emits scripts table **and** Effect registry |
| Field continuous | `EFFECT_EVENT_ON_FIELD_CHANGE` → Rivalry / Level Limit / Amazoness / Ring | Still `EffectEvent_Subscribe` handlers |
| Damage-calc continuous | CCTO `EFFECT_TYPE_CONTINUOUS` + `ON_DAMAGE_CALC` | Inferno / Skyscraper / Fighting Spirit in the manifest `effects` array |
| Burn scripts | `EFFECT_SCRIPT_BURN_THROUGH_TRAPS` | Sparks…Tremendous Fire, Meteor |
| Heal scripts | `EFFECT_SCRIPT_HEAL_THROUGH_TRAPS` | Mooyan Curry…Dian Keto |
| Destroy/search scripts | Dark Hole, Raigeki, Fusion Sage, type-wipes, Feather Duster | |
| LP scripts | Goblin Thief / Upstart / Rain of Mercy through-traps ops | |
| Battle destroy | Continuous Destruction Punch | Des Kangaroo-style pending |

## Uniform format (CCTO)

Public shape for converted effects (YGOPRO Structure of a card script, in C):

- `type` — ACTIVATE / TRIGGER / CONTINUOUS  
- `code` — `EFFECT_CODE_ACTIVATE` or `EFFECT_EVENT_*`  
- `condition` / `cost` / `target` / `operation` — function pointers (`EffectCheckFn` / `EffectResolveFn`)  

No Lua/VM. JSON scripts remain optional codegen for simple activate **steps**; complex cards use a custom `operation` on the same `struct Effect`. Unconverted LynJump cards stay legacy until wrapped.

## Skeleton effects

A **skeleton effect** is one entry in `tools/effect_scripts_manifest.json` under `"scripts"` with a `"trigger"` key. It needs no C. The generator ([`generate_effect_scripts.py`](../tools/generate_effect_scripts.py)) emits its step table and its registry row(s), and the shared guards and ops in `src_custom/effect_system/` do the rest. Authoring steps are in the [`add-card-effect-skeleton`](../.agents/skills/add-card-effect-skeleton/SKILL.md) skill.

Entries without `"trigger"` stay plain ACTIVATE script rows (`EffectCond_ScriptGate`, legacy `EFFECT_SCRIPT_*` ops).

### Authoring format

| Key | Used by | Meaning |
|-----|---------|---------|
| `cardId` | all | Card constant (`include/constants/card_ids.h`) |
| `trigger` | skeleton | One of the triggers below |
| `kind` | ACTIVATE, monster triggers | ACTIVATE needs `SPELL` or `TRAP`. Monster triggers take `SPELL`, `TRAP`, `PERMANENT` or `TURN` (default `PERMANENT`). IGNITION and PERMANENT force their kind |
| `steps` | all | Ordered list of `{ "op": "SK_...", ... }` objects. The generator adds the rest (see below) |
| `opt` | any trigger | `true` adds `EFFECT_FLAG_OPT` to every row (IGNITION and ON_OPP_ACTIVATE always have it) |
| `show_text` | any trigger | `false` skips the generated `SHOW_TEXT`. Default `true`, except PERMANENT |
| `stays_on_field` | ACTIVATE only | `true` skips the generated `SK_DESTROY_SELF` (continuous spell or trap) |
| `meta` | all | `NONE`, `DRAW`, `DESTROY`, `BURN`, `SEARCH` or `HEAL`. Feeds `Effect_GetCategory` for AI |
| `canActivate`, `afterSteps` | optional | Names of hand-written C functions. The generator only references them |
| `comment` | optional | Free text |

In a trigger entry, any other key is rejected. Each skeleton step may carry only its op's keys (table below).

### Triggers

| Trigger | Card kinds | When it fires | Guard (`effect_skeleton_triggers.c`) | Rows generated | OPT |
|---------|-----------|---------------|--------------------------------------|----------------|-----|
| `ACTIVATE` | Spell, Trap | Spell: the spell path, after the vanilla spell-table check (`spell_effect_hooks.c`). Trap: the trap's own handler (`trap_effects_hooks.c`) | `EffectCond_SkeletonGate` | 1 `ACTIVATE` | only with `opt` |
| `IGNITION` | Monster (kind forced ACTIVATED) | The monster's Effect command (`monster_effect_hooks.c`, gate at `CanActivateMonsterEffect`) | `EffectCond_SkeletonGate` | 1 `ACTIVATE` | always |
| `PERMANENT` | Any card with a field row (kind forced PERMANENT) | Each permanent scan (`permanent_effect_hooks.c`) | `EffectCond_SkelPermanent`: owner must be face-up on a field row | 1 `ACTIVATE` | only with `opt` |
| `ON_SUMMON` | Monster (kind per manifest) | `EFFECT_EVENT_ON_SUMMON` (`duel_helpers.c`, `ai_tribute_hooks.c`) | `EffectCond_SkelSelfSummoned`: owner is the summoned card and face-up | 1 `TRIGGER ON_SUMMON` | only with `opt` |
| `ON_DESTROYED` | Monster, Spell, Trap (kind per manifest) | Owner destroyed by any destroy (`EFFECT_EVENT_ON_DESTROY`, `Duel_DestroyZone`) or in battle (`ON_BATTLE_DESTROY`) | `EffectCond_SkelSelfEvent` | 2 rows: `TRIGGER ON_DESTROY`, `TRIGGER ON_BATTLE_DESTROY` | only with `opt` |
| `ON_BATTLE_DESTROYED` | Monster, Spell, Trap | Owner destroyed in battle (`battle_damage_hooks.c`) | `EffectCond_SkelSelfEvent` | 1 `TRIGGER ON_BATTLE_DESTROY` | only with `opt` |
| `ON_STANDBY` | Any (kind per manifest) | Turn boundary (`EffectEvent_OnTurnBoundary`, from `TryActivatingTurnEffects`). Fires for the duelist whose turn starts | `EffectCond_SkelStandby`: owner face-up on that duelist's side | 1 `TRIGGER ON_TURN_STANDBY` | only with `opt` |
| `ON_END_PHASE` | Any (kind per manifest) | Same turn-boundary event. Fires for the duelist whose turn just ended | `EffectCond_SkelEndPhase`: owner face-up on the other side | 1 `TRIGGER ON_TURN_STANDBY` | only with `opt` |
| `ON_OPP_ACTIVATE` | Any (kind per manifest) | `EFFECT_EVENT_ON_CARD_ACTIVATE`, emitted only in `ActivateSpellEffect` (`spell_effect_hooks.c`) | `EffectCond_SkelOppActivate`: owner face-up on the side that did not activate | 1 `TRIGGER ON_CARD_ACTIVATE` | always |

Only ACTIVATE and IGNITION run the target gate. Trigger guards never refuse for lack of targets. The op then returns `NO_TARGET` and the effect does nothing.

When the registry handles an IGNITION, `ActivateMonsterEffectBody` (`monster_effect_hooks.c`, ~1477–1479) calls `MarkMonsterEffectUsed(zone)`. That function (`monster_effect_usage.c`) sets `effectUsedThisTurn` for once-per-turn usage and sets `isLocked` when `gCardLockAfterActivation_Hook[cardId]` is 1. A locked monster cannot attack that turn. The entry does not need a step for this; it comes from the card's lock hook.

### What the generator adds

| Added | When | Notes |
|-------|------|-------|
| `SHOW_TEXT` (first step) | Every trigger except PERMANENT, unless `show_text: false` | Calls `Duel_ShowEffectText(cardId)`. Writing `SHOW_TEXT` as the first step is rejected while it is on |
| `SK_DESTROY_SELF` (after your steps) | `ACTIVATE` entries without `stays_on_field` | Destroys the spell or trap that resolved (`run->source`). Writing it by hand is rejected |
| `END` (last) | Every entry | Writing `END` by hand is rejected |
| `EFFECT_FLAG_OPT` | `opt: true`, IGNITION, ON_OPP_ACTIVATE | Keyed by card ID (see Limitations) |
| `EffectCond_*` and `EffectOp_RunScript` | Every trigger row | The `condition` and `operation` symbols of the row |
| Filter table row | Each distinct `filter` | Deduplicated into `sEffectFilters[]`. Index 0 matches any non-empty card |

`SK_NEGATE` is accepted only in an `ON_OPP_ACTIVATE` entry. `stays_on_field` is accepted only with `ACTIVATE`.

### Skeleton ops

`who` is `SELF`, `OPP` or `BOTH`, relative to the **controller** of the owning card (see "Controller" below). `BOTH` runs the controller first, then the opponent. A count applies to each duelist of `who`, not to the total.

| Op | JSON keys | Behaviour | Target order |
|----|-----------|-----------|--------------|
| `SK_DRAW` | `who`, `count` | Draw `count` for each duelist of `who`. `count` cannot be `ALL` | Per duelist |
| `SK_CHANGE_LP` | `who`, `amount` | Change LP by `amount` (non-zero, −32768..32767) | Per duelist |
| `SK_MILL` | `who`, `count` | Mill `count` from the top of the deck. `count` cannot be `ALL` | Per duelist |
| `SK_DISCARD` | `who`, `count` | Discard `count` at random from hand. `count` cannot be `ALL` | Per duelist |
| `SK_DESTROY` | `who`, `zone` (`MONSTERS`, `SPELL_TRAP`, `FIELD`), `count`, `filter`, `pick` | Destroy up to `count` matching zones per duelist. Gods are skipped | Monsters by final ATK, highest first (lower column on ties). Then spell/trap by lowest column. `FIELD` lists monsters, then spell/trap |
| `SK_RETURN_TO_HAND` | `who`, `count`, `filter`, `pick` | Return up to `count` matching monsters to hand. Gods are skipped | Same as monster order above |
| `SK_BANISH` | `who`, `zone` (`MONSTERS`, `SPELL_TRAP`, `FIELD`, `GRAVEYARD`), `count`, `filter`, `pick` | Banish up to `count` matching cards. Gods are skipped. `GRAVEYARD` is blocked by Necrovalley (stops the script) | Field: as `SK_DESTROY`. GY: newest entry first |
| `SK_SEARCH` | `count`, `filter` | Add up to `count` matching cards from the controller's deck to hand | Deck from the top. Automatic, no menu |
| `SK_ADD_FROM_GY` | `count`, `filter` | Add up to `count` matching cards from the controller's GY to hand. Blocked by Necrovalley. Needs a free hand slot | GY newest entry first. Automatic, no menu |
| `SK_SPECIAL_SUMMON` | `from` (`HAND`, `DECK`, `GRAVEYARD`), `count`, `filter` | Special Summon up to `count` monsters the controller owns. Only summonable monsters. Blocked by El Shaddoll Anoyatyllis (hand, GY) and Necrovalley / Gravekeeper's Inscription (GY) | Hand: lowest column. Deck: from the top. GY: newest first. Automatic, no menu |
| `SK_STAGE` | `who`, `mode` (`PERM`, `TEMP`, `SELF_PERM`, `SELF_TEMP`), `count`, `amount`, `filter`, `pick` | `PERM`/`TEMP`: change stages on up to `count` face-up monsters per duelist. `SELF_*`: change stages on the owning card only (`who` and `count` are not used). `amount` non-zero | Monsters by final ATK |
| `SK_STAGE_PER_COUNT` | `who`, `zone` (`MONSTERS`, `SPELL_TRAP`, `FIELD`, `HAND`, `GRAVEYARD`), `amount`, `filter` | Give the owning card temp stages: `amount` × number of matching cards in `zone` (counted for `who`) | n/a (counting only) |
| `SK_DESTROY_SELF` | none | Destroy the resolved spell or trap (`run->source`). Added by the generator | n/a |
| `SK_NEGATE` | none | Request negation of the activation in progress (`EffectEvent_RequestActivationNegate`). `ON_OPP_ACTIVATE` only | n/a |

Counting: `count` is an integer or `ALL` (`EFFECT_COUNT_ALL`). `ALL` is rejected by the generator for `SK_DRAW`, `SK_MILL` and `SK_DISCARD`.

A step that finds nothing returns `NO_TARGET` (or `NO_ZONE` for a full zone). Only `BLOCKED` and a duel end stop the script (see Limitations).

### Filter keys

Filters AND their keys together. Omitted keys do not restrict.

| Key | Meaning |
|-----|---------|
| `card_kind` | `ANY` (default), `MONSTER`, `SPELL`, `TRAP`, `SPELL_OR_TRAP` |
| `type` | `TYPE_*` name from `card.h` (for example `DRAGON`) |
| `attribute` | `ATTRIBUTE_*` name from `card.h` (for example `LIGHT`) |
| `level_min`, `level_max` | Level range from card data |
| `atk_min`, `atk_max`, `def_min`, `def_max` | Base ATK / DEF from card data (not the final value on the field) |
| `card_id` | Exact card constant |
| `name_contains` | Printable ASCII substring, matched with `Duel_CardNameContains` |
| `face_up_only` | Zone must be face-up. Entries with no zone (deck, GY) never match |
| `exclude_self` | Not the owning card. Compares zone pointers, so it has no effect on deck or GY entries |

### Controller

`who` is relative to the **controller** of the owning card, resolved in `ResolveController` (`effect.c`):

- Spell ACTIVATE: the active duelist.
- Trap ACTIVATE: the inactive duelist (traps resolve on the opponent's turn).
- IGNITION: the active duelist (`ResolveController` sets this for ACTIVATED rows; the zone comes from the monster menu).
- Monster and continuous triggers: the duelist whose field row holds the owning card. A trigger guard sets the zone, and `ResolveController` takes the duelist from that zone's row.

`SK_SEARCH`, `SK_ADD_FROM_GY` and `SK_SPECIAL_SUMMON` have no `who`. They always act on the controller.

### Pick rules

`"pick": true` is accepted only on `SK_DESTROY`, `SK_RETURN_TO_HAND`, `SK_BANISH` (zone `MONSTERS`, `SPELL_TRAP` or `FIELD`) and `SK_STAGE` (`PERM` or `TEMP`). The generator requires `count: 1`.

- **When the cursor opens:** the controller is the human player, it is the player's turn (`WhoseTurn() == DUEL_PLAYER`) and the AI simulation is not running (`gHideEffectText` is off). All three must hold.
- **Who gets the automatic choice:** the AI, the opponent's turn (including the player's own trap or trigger responses on the AI's turn), and the AI simulation. The automatic version of the step runs: the first matches in the target order above, up to `count` per duelist. With `who: BOTH`, that is one from each side.
- **Candidates:** matching zones of `who`, in the automatic order, capped at `EFFECT_SKEL_PICK_MAX` (20). Destroy, return and banish skip gods. Stage candidates must be face-up monsters.
- **BOTH:** one cursor choice covers both sides. The duelist that owns the chosen zone performs the act.
- **Cancel:** the step ends with `NO_TARGET`.

Pick state is kept in EWRAM through the RAM map. A nested pick saves and restores the outer chosen and cancelled values (`effect_skeleton_pick.c`).

### Activate gate

ACTIVATE and IGNITION use `EffectCond_SkeletonGate`. It runs `canActivate` first. Then it checks every step before `END`. Any targeting step with no target refuses the whole activation. Non-targeting steps always pass. The check counts targets only and never opens the cursor.

Player spells are checked in `code_8043EF4_hooks.c` (`Effect_HasCardKind` / `Effect_QueryShouldActivate`, around line 1413). A refused spell plays `SFX_FORBIDDEN` and the activation is cancelled. Player monsters are checked in `CanActivateMonsterEffect` (`monster_effect_hooks.c`, around line 1039).

### Effect-menu integration

Registry rows need no card-ID lists:

- `CanActivateMonsterEffect` (`monster_effect_hooks.c`, around line 1039) asks `Effect_HasCardKind(id, EFFECT_KIND_ACTIVATED)`.
- `MonsterActionMenu__Replacement` (`monster_effect_hooks.c`, around lines 2327 and 2337) uses the same check, so a registry ignition appears in the menu without adding its ID to the lists in that function.
- The permanent scan's AI rescan check (`permanent_effect_hooks.c`, around line 1054) asks `Effect_HasCardKind(id, EFFECT_KIND_PERMANENT)`.

### Worked example

The pilot entry for Blue-Eyes Alternative White Dragon, copied from `tools/effect_scripts_manifest.json` (lines 595–602):

```json
{
  "cardId": "BLUE_EYES_ALTERNATIVE_WHITE_DRAGON",
  "trigger": "IGNITION",
  "steps": [
    { "op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": true,
      "filter": { "face_up_only": true } }
  ]
}
```

What the generator makes (`src_custom/generated/effect_scripts_table.inc`, around line 382):

```c
static const struct EffectScriptStep sBLUE_EYES_ALTERNATIVE_WHITE_DRAGONSteps[] = {
  { EFFECT_SCRIPT_SHOW_TEXT, 0, 0, 0, 0, 0 },
  { EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_OPP, (EFFECT_ZONE_MONSTERS | EFFECT_STEP_PICK), 1, 0, 1 },
  { EFFECT_SCRIPT_END, 0, 0, 0, 0, 0 },
};
```

Filter index 1 is "any card, face-up only". The registry gets one row: kind `EFFECT_KIND_ACTIVATED`, type `EFFECT_TYPE_ACTIVATE`, flags `EFFECT_FLAG_OPT`, condition `EffectCond_SkeletonGate`, operation `EffectOp_RunScript`.

At runtime, the player's own turn with the cursor open lets the player choose one face-up opponent monster to destroy. Any other case uses the automatic choice. Using the effect also locks the monster for the turn (`lock_after_activation` through `MarkMonsterEffectUsed`), so it cannot attack. The entry itself has only the destroy step.

## Working agreement

- Prefer **≥10 script/effect items per pass** for effect-data work — avoid drip 1–3 card sessions unless debugging.
- New converted cards: register `struct Effect` (hand or generated). Do not invent a second public format.

## TODO

- [x] Phase 0–5 and prior follow-ups (see history above)
- [x] Large type-wipe / LP / Punch batch (30 scripts)
- [x] CCTO core + registry bridge for all scripted activates + damage-calc continuous
- [x] Heavy Storm / Final Destiny / Crush Card pack (+8 board/LP spells → 41 scripts)
- [x] Custom ID≥801 CCTO pack (14 continuous/resolve → 55 scripts)
- [x] Phase 3+ bus: `ON_LP_GAIN` / `ON_LP_LOSS` / `ON_CARD_ACTIVATE` + activation-negate latch (Aroma LP pilots)
- [x] Registry built at compile time (`effect_registry.inc`); the runtime index in APPEND_DATA (ROM) is gone
- [x] Skeleton step ops (`SK_*`) with controller-relative targets and filters
- [x] Skeleton triggers (ACTIVATE, IGNITION, PERMANENT, ON_SUMMON, ON_DESTROYED, ON_BATTLE_DESTROYED, ON_STANDBY, ON_END_PHASE, ON_OPP_ACTIVATE) and registry-driven menu gates
- [x] Human cursor pick for field ops (`"pick": true`)
- [x] Six pilot conversions: Blue-Eyes Alternative White Dragon, Doom Virus Dragon, Vision HERO Increase, Reptilianne Gardna, Stardust Dragon, Gravekeeper's Chief
- [ ] Migrate remaining LynJump/custom effects onto `struct Effect` rows (escape hatch = custom op)
- [ ] Next ≥10: coin/draw/discard composites (Cup of Ace, Graceful Charity, Card Destruction) or OPT/battle surfaces
- [ ] Full TCG-style chain / Speed (still non-goal for early phases; activate latch is lightweight only)
- [ ] Extra Deck model (Xyz / Link / Synchro) — deferred engine surface
- [ ] Costs other than LP (tribute, discard or banish as a cost)
- [ ] Deck and GY pick menus (`SK_SEARCH`, `SK_ADD_FROM_GY`, `SK_SPECIAL_SUMMON` take the first match today)
- [ ] RULE flags (cannot attack, cannot be destroyed, piercing, direct attack, extra attack)
- [ ] Conditions beyond target counts (an "if you control X" gate step)
- [ ] Delayed and until-end-of-turn effects
- [ ] Extra Deck summon action
- [ ] Trap-window templates (a trap ACTIVATE entry opens its own window)
- [ ] Cancelled picks and blocked steps must not count as an activation (see Limitations)

## Limitations & Bugs

- Activate/query/has/category use a **cardId-sorted index** (binary search over const rows); event dispatch uses **per-event lists**. Both are generated at build time. The old runtime index (`EnsureIndexes`, `sCardIndex`, `sEventFlat`) lived in `APPEND_DATA`, which is linked into ROM, so its writes were dropped and every lookup read zeros. Empty `EFFECT_KIND_*` still early-out via the generated kind mask.
- **Stat overlay performance:** `ApplyFieldZoneStatsToCardInfo` may call dozens of `Apply*` helpers per monster. New continuous ATK/DEF overlays **must** use `Duel_FindBackrowCard*` / `Duel_IsBackrowCardOnField` (face-up) so they hit `Duel_BeginFaceUpBackrowCache`, and must check field presence **before** `Duel_CardNameContains` / `SetCardInfo`. Do not hand-loop both backrows inside an overlay. Rule: `.cursor/rules/stat-overlay-perf.mdc`.
- Continuous/trigger ceilings in PARTIAL_EFFECTS shrink as Phase 3+ surfaces land; Extra Deck / full chain remain deferred.
- C-table scripts (2A) still need merge discipline; they do not by themselves make “thousands of cards” cheap — that is the 2B authoring step.
- Burn/heal script args must not stash in `APPEND_DATA` (ROM) — use `Duel_TryResolveBurn/HealSpellThroughTraps` helpers.
- Metadata for AI is useless until categories are stable and populated; do not block Phases 0–3 on AI work.
- Report gaps (missing taxonomy tags, wrong Phase ROI) against this doc or the taxonomy file.
- Further damage-calc subscribers (Supreme King's Castle OPT send, piercing, etc.) remain card-specific battle_effects work.
- CCTO does **not** mean every card is converted — only registry rows + legacy fallthrough.
- `EffectCondFn` / `EffectOpFn` in conditions/ops headers are **opcode registries**; CCTO uses `EffectCheckFn` / `EffectResolveFn` to avoid the name clash.
- `ON_CARD_ACTIVATE` + `RequestActivationNegate` is a one-shot latch before resolve — not a multi-link chain.

**Skeleton effects** (see [Skeleton effects](#skeleton-effects)):

- **Cancelled picks and blocked steps still count as an activation.** `EffectScript_RunAs` returns TRUE once the loop ends, and `EffectOp_RunScript` returns `DUEL_ACTION_OK` unless the duel ended. `NO_TARGET` (including a cancelled cursor) does not stop the script, so later steps run, `SK_DESTROY_SELF` still destroys the spell, and `EffectRunPipeline` marks OPT. Only `BLOCKED` stops the loop, and that is still reported as OK. Found in review, not fixed here (`effect_scripts.c` ~317–334, `effect.c` ~201–221 and ~236–258).
- **`SEARCH`, `ADD_FROM_GY` and `SPECIAL_SUMMON` pick the first match automatically.** Deck matches come from the top, GY matches newest first, hand matches from the lowest column. There is no deck or GY menu (`effect_skeleton_ops.c` `FindDeckIndex`, `FindGraveyardIndex`).
- **The activate gate reads the board before any step runs.** A later step's target can be used up by an earlier step, and the gate does not model that. Trigger guards never check targets (`effect_skeleton_triggers.c`).
- **`ON_OPP_ACTIVATE` only sees activations that pass through `ActivateSpellEffect`.** That is spells, plus the two traps that call it (Dust Tornado, Ring of Destruction). `EffectEvent_EmitCardActivate` is called only at `spell_effect_hooks.c:233`. Ordinary trap activations do not emit.
- **`ON_END_PHASE` and `ON_STANDBY` come from one event.** Both use `EFFECT_EVENT_ON_TURN_STANDBY`, emitted from `EffectEvent_OnTurnBoundary` after `WhoseTurn` has switched (`turn_effect_hooks.c:427`). END_PHASE checks the duelist whose turn just ended. STANDBY checks the duelist whose turn starts.
- **`ON_SUMMON` ignores face-down Sets.** The emit also runs for Sets, but `EffectCond_SkelSelfSummoned` requires `zone->isFaceUp`.
- **Trap ACTIVATE entries need the trap's vanilla window.** The row is reached from the trap's own handler (`trap_effects_hooks.c:217`). The trap window, its timing and its trigger still come from vanilla code.
- **`who: BOTH` with `pick` gives one choice across both sides.** The cursor offers candidates from both duelists. Without the cursor (AI, opponent's turn, AI simulation), `BOTH` takes one from each side (`effect_skeleton_ops.c` `CollectPickCandidates`, `PickFieldAndActOne`).
- **The AI does not read skeleton steps.** `AiMod_EffectSemantics` reads only `EffectMeta_GetCategory` (`ai_modifiers.c:596`). Skeleton rows have category `NONE` unless the entry sets `meta`.
- **The player spell gate runs before the spell's zone is set.** The gate in `code_8043EF4_hooks.c` (~1413) runs before `gSpellEffectData.row1/col1` are written (~1484–1486). At gate time `ResolveController` and `run->source` read the previous spell's data. `exclude_self` and other source-based checks are therefore unreliable for SPELL entries there. Found in T4.
- **`exclude_self` and `face_up_only` on deck and GY entries.** Both compare against the zone pointer, and deck or GY entries have no zone. `exclude_self` never excludes them. `face_up_only` rejects them all (`EffectFilter_MatchCard`, `SlotMatches`).
- **Spells in the vanilla spell-effect table range never reach the registry.** `spell_effect_hooks.c` (~249–253) returns before `EffectDispatch_TryActivate` (~255) when `spellEffect` is between `SPELL_EFFECT_FOREST` and `SPELL_EFFECT_YAMI`. None of the six pilots is affected, because all are monsters.
- **OPT is keyed by card ID, cleared at every turn boundary, and holds 48 cards.** `EffectOpt_IsUsed` and `EffectOpt_MarkUsed` use the card ID, so copies of a card share one OPT. `EffectEvent_OnTurnBoundary` clears the table on every turn change, for both duelists. After 48 distinct cards in one turn, `EffectOpt_MarkUsed` silently drops new marks (`effect_events.c`, `EFFECT_OPT_MAX_CARDS` in `include/effect_events.h`).
- **Legacy monsters still use hand-written ID lists.** Registry rows bypass them, but monsters without a registry row still depend on the lists in `MonsterActionMenu__Replacement` (`monster_effect_hooks.c`, ~2337).
