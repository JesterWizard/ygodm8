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
| Passive RULE table | `sEffectRuleRows` in [`effect_registry.inc`](../src_custom/generated/effect_registry.inc) | One row per RULE card: cardId and `EFFECT_RULE_*` mask, sorted by cardId |
| RULE queries | `Effect_CardRules`, `Effect_CardHasRule`, `Effect_ZoneHasRule`, `Effect_RowHasRule` in [`effect.c`](../src_custom/effect_system/effect.c) | Binary search over the RULE table; the zone form is FALSE for face-down cards unless a binding holds them |
| Stays-on-field and leave hooks | `Effect_CardStaysOnField` and `Effect_OnZoneLeave` in [`effect.c`](../src_custom/effect_system/effect.c) / [`effect_bind.c`](../src_custom/effect_system/effect_bind.c) | Continuous skeleton spells (activated backrow, AI); bindings end when a zone leaves (called from `ClearZone`) |
| Generated Effect rows | [`effect_registry.inc`](../src_custom/generated/effect_registry.inc) | Every registry row: script ACTIVATE rows, skeleton trigger rows and the manifest `effects` array. Sorted by cardId, with a per-event index and kind mask, all generated at build time |
| Skeleton ops | [`effect_skeleton.h`](../include/effect_skeleton.h) / [`effect_skeleton_ops.c`](../src_custom/effect_system/effect_skeleton_ops.c) | `EFFECT_SCRIPT_SK_*` step ops, controller-relative targets, filter matching |
| Skeleton triggers | [`effect_skeleton_triggers.c`](../src_custom/effect_system/effect_skeleton_triggers.c) | `EffectCond_Skel*` guards and the activate target gate |
| Skeleton pick | [`effect_skeleton_pick.c`](../src_custom/effect_system/effect_skeleton_pick.c) | Duel cursor for `"pick": true` field steps (PickZone glue) |
| Spell Counters | [`effect_counters.c`](../src_custom/effect_system/effect_counters.c) | `gEffectZoneCounters`, per fixed monster zone: `EffectCounters_Add` / `_Remove` / `_Get` / `_ResetZone` / `_ResetAll` |
| Delayed destroy | [`effect_skeleton_delayed.c`](../src_custom/effect_system/effect_skeleton_delayed.c) | `SK_DESTROY_AT_END_PHASE` records (`gEffectDelayedDestroyIds`) and the End Phase destroy |
| Target bindings | [`effect_bind.c`](../src_custom/effect_system/effect_bind.c) | `SK_BIND` records (`gEffectBindings`), `EffectBind_ZoneHasRule`, `Effect_OnZoneLeave` |
| Fusion Summon | [`effect_skeleton_fusion.c`](../src_custom/effect_system/effect_skeleton_fusion.c) | `SK_FUSION_SUMMON` (a Spell Fusion Summons from the materials of `from`; [Fusion Summon](#fusion-summon)) |
| Draw Phase skips | [`effect_skip_draw.c`](../src_custom/effect_system/effect_skip_draw.c) | `SK_SKIP_DRAW_PHASE` counter (`gEffectSkipDrawCount`): `EffectSkipDraw_Add` / `_ShouldSkip` / `_Consume` / `_Reset`; the Draw Phase check is in [`duel_main_hooks.c`](../src_custom/duel_main_hooks.c) |
| Control change | [`effect_skeleton_control.c`](../src_custom/effect_system/effect_skeleton_control.c) | `SK_TAKE_CONTROL` return table (`gEffectControlReturnIds` / `Cells` / `Owners`, [Control change](#control-change)); the take and the swap are `TakeControlOp` / `SwapControlOp` in `effect_skeleton_ops.c`, and `Duel_TakeControlZone` / `Duel_SwapControlZones` in `duel_helpers.c` |
| Equip Spells | [`effect_skeleton_equip.c`](../src_custom/effect_system/effect_skeleton_equip.c) | `SK_EQUIP` (the picked monster gets the link and the stages; the link and the rules are in [`dynamic_equip.c`](../src_custom/spell_effects/dynamic_equip.c); [Equip Spells](#equip-spells)) |
| Turn stages | [`effect_turn_stages.c`](../src_custom/effect_system/effect_turn_stages.c) | `SK_STAGE` `TURN` / `SELF_TURN` records (`gEffectTurnStageIds`, `gEffectTurnStageAmounts`), re-applied by the permanent scan, cleared at the turn boundary |
| Face-up for effects | [`effect_zone_state.c`](../src_custom/effect_system/effect_zone_state.c) | `EffectZone_IsFaceUpForEffects`: the face-up test the skeleton uses (see [Face-up for effects](#face-up-for-effects)) |
| Phase 0 dispatch | `EffectDispatch_*` → `Effect_TryActivate` / `QueryShouldActivate` | Converted → CCTO; else legacy |
| Phase 0 header | [`effect_system.h`](../include/effect_system.h) | Kinds + result codes |
| Phase 1 ops | `Op_*` / `EffectOp_Run` in [`effect_ops.h`](../include/effect_ops.h) / [`effect_ops.c`](../src_custom/effect_system/effect_ops.c) | Draw, mill, destroy, LP, search-by-id |
| Phase 1 pilots | `one_day_of_peace.c`, `d_burst.c`, `grand_convergence.c` | Compose via `Op_*` |
| Phase 2 conditions | [`effect_conditions.h`](../include/effect_conditions.h) / [`effect_conditions.c`](../src_custom/effect_system/effect_conditions.c) | Opp S/T, face-up spell, opp monster, … |
| Phase 2 selectors | [`effect_selectors.h`](../include/effect_selectors.h) / [`effect_selectors.c`](../src_custom/effect_system/effect_selectors.c) | First/exists on field; AI first-match |
| Phase 2 pilots | `d_burst.c`, `dragon_spirit_of_white.c` | Shared PickZone validators |
| Phase 3 events | [`effect_events.h`](../include/effect_events.h) / [`effect_events.c`](../src_custom/effect_system/effect_events.c) | Subscribe/Emit + OPT; `Emit` → `Effect_DispatchEvent` |
| Phase 3 emit sites | `duel_helpers.c`, `battle_damage_hooks.c`, `turn_effect_hooks.c`, `spell_effect_hooks.c` | Summon / destroy / battle-destroy / turn boundary / LP / card activate |
| Phase 3 OPT pilots | `d_burst.c`; Amazoness Call is now a skeleton ACTIVATE entry with `"opt": true` (`tools/effect_scripts_manifest.json`; its old C file was deleted in V4) | `EffectOpt_*` cleared on turn boundary |
| Phase 3+ LP / activate | `EFFECT_EVENT_ON_LP_GAIN`/`ON_LP_LOSS`/`ON_CARD_ACTIVATE` + negate latch | LP: `CheckLoserFlags` (`code_803F02C_hooks.c`) → `EffectEvent_EmitLpChange`, for every LP action (see [LP events](#lp-events)); activate → `EmitCardActivate` + `ConsumeActivationNegate` |
| Phase 3+ LP pilots | `aroma_lp_gain.c` (Bergamot / Cananga / Jasmine) | OPT via `EffectOpt_*` on LP gain |
| Phase 3+ draw | `EFFECT_EVENT_ON_DRAW` (`EffectEvent_EmitDraw`) and the TRAP_ON_OPP_DRAW / TRAP_ON_MY_DRAW guards | One event per draw action: `Duel_DrawCards` and `Duel_DrawCardsUntilHandSize` (`duel_helpers.c`), the Draw Phase draw (`duel_main_hooks.c`), Tethys (`tethys_goddess_of_light.c`); see [Draw events](#draw-events) |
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
| `trigger` | skeleton | One of the triggers below, or `RULE` for passive flags ([RULE flags](#rule-flags)) |
| `kind` | ACTIVATE, monster triggers | ACTIVATE needs `SPELL` or `TRAP` (a `TRAP` ACTIVATE is the manual Trap, `TRAP_MANUAL_ACTIVATE` in the [Triggers](#triggers) table). Monster triggers take `SPELL`, `TRAP`, `PERMANENT` or `TURN` (default `PERMANENT`). IGNITION and PERMANENT force their kind |
| `steps` | all | Ordered list of `{ "op": "SK_...", ... }` objects. The generator adds the rest (see below) |
| `opt` | any trigger | `true` adds `EFFECT_FLAG_OPT` to every row. ON_OPP_ACTIVATE always has it. IGNITION always has it unless `false` (only IGNITION may set `false`; Breaker does, because its counters are its limit) |
| `show_text` | any trigger | `false` skips the generated `SHOW_TEXT`. Default `true`, except PERMANENT |
| `stays_on_field` | ACTIVATE only | `true` skips the generated `SK_DESTROY_SELF` (continuous spell or trap). Required by `SK_BIND` and `SK_EQUIP`, which also need `kind: SPELL` ([Continuous skeleton spells](#continuous-skeleton-spells)) |
| `meta` | all | `NONE`, `DRAW`, `DESTROY`, `BURN`, `SEARCH` or `HEAL`. Feeds `Effect_GetCategory` for AI |
| `canActivate`, `afterSteps` | optional | Names of hand-written C functions. The generator only references them |
| `rules` | `RULE` only | List of passive flag names ([RULE flags](#rule-flags)) |
| `event_filter` | `TRAP_ON_CARD_SENT_TO_GY` only | A filter object (with `card_kind`) that the sent card must match. Stored as the script's `eventFilter` index |
| `from` | `ON_SENT_TO_GY` only | `FIELD`, `HAND` or `DECK` (a name or a list: any of them) where the card was sent from. Stored in the low three bits of `summonMode` (`EFFECT_EVENT_SENT_FROM_*`) |
| `cause` | `ON_SENT_TO_GY` only | `BATTLE` or `EFFECT` (a name or a list). Stored in bits `0x30` of `summonMode` (`EFFECT_EVENT_SENT_BY_*`). A send with no known cause matches no `cause` row |
| `fires_without_target` | gated monster and Standby triggers only | `true` skips the target gate: the row fires with no target, as before S4a ([Target gate](#target-gate)) |
| `optional` | `ON_*` and `GY_STANDBY` / `GY_END_PHASE` triggers only | `true` only (other values are refused). The controller may decline the row before it runs: [Optional rows](#optional-rows) |

In a trigger entry, any other key is rejected. Entries carry no `comment`: design notes (the approved text, why an effect was dropped, deviations) go in [`tools/effect_scripts_notes.json`](../tools/effect_scripts_notes.json) as `"<cardId>": [{"entry": "<trigger or code>", "note": "..."}]`. The generator refuses an entry with `comment`, and `tests/host/test_effect_scripts_notes.py` checks every note still matches a manifest entry. Each skeleton step may carry only its op's keys (table below).

### Optional rows

A trigger row with `"optional": true` fires on its own, but its controller may decline it (the "You can ..." effects). The generator sets `EFFECT_FLAG_OPTIONAL` on the row. It accepts the key on the rows that fire on their own (the `ON_*` events, `GY_STANDBY`, `GY_END_PHASE`), and on the `SET` copy of a draw trap (`TRAP_ON_OPP_DRAW` with `"copy": "SET"`: the player is asked whether to activate the Set Trap, as Appropriate's text says). It refuses it, with any value but `true`, on an activation, `IGNITION`, `PERMANENT`, a Trap window or a `RULE` entry, since the player already chooses those.

The check runs in `EffectRunPipeline` after the condition passes and before the cost (`RunPerCopyRow` asks once, before the first copy's cost). It is `EffectOptionalAccepts` in `src_custom/effect_system/effect.c`:

- The player's own row (fixed controller `DUEL_PLAYER`, text not hidden) gets the labeled prompt `Duel_PromptTwoOption` (`src_custom/duel_prompt.c`, `include/duel_prompt.h`): "Activate effect?", "Yes", "No". "No" is the second option and B also returns it. The prompt has no `#2` card name: a name wraps to two lines in the 4-line textbox and pushes the options off it, so the card's name is read from the duel's info bar instead.
- The AI, and the player while `gHideEffectText` is set (the AI batch simulation), use `EffectOptional_AiAccepts` (`src_custom/effect_system/effect_optional.c`). It declines only when a step would badly hurt its own controller: a `SK_MILL` on `SELF` whose count is at least the controller's remaining Deck size, or a plain `SK_CHANGE_LP` on `SELF` whose loss is at least its current LP. Every other row is accepted.

A decline returns `DUEL_ACTION_NO_TARGET`, not `DUEL_ACTION_BLOCKED`: `BLOCKED` plays the forbidden sound, and a decline is not a refusal. Nothing runs, and OPT is marked only on `DUEL_ACTION_OK`, so a declined row stays available for the next time its trigger fires. The trigger dispatch ignores the result, so the decline is silent.

The duel retry offer (`PromptDuelRetry`) uses the same prompt, with "Retry duel?" and "Yes" / "No".

### Triggers

| Trigger | Card kinds | When it fires | Guard (`effect_skeleton_triggers.c`) | Rows generated | OPT |
|---------|-----------|---------------|--------------------------------------|----------------|-----|
| `ACTIVATE` | Spell, Trap | Spell: the spell path, after the vanilla spell-table check (`spell_effect_hooks.c`). Trap: the trap's own handler (`trap_effects_hooks.c`) | `EffectCond_SkeletonGate` | 1 `ACTIVATE` | only with `opt` |
| `TRAP_MANUAL_ACTIVATE` | Trap only: manifest `trigger` `ACTIVATE` with `kind` `TRAP` | The player activates the Set Trap from their own backrow on their own turn, as a Set Spell. The player path (`code_8043EF4_hooks.c`, `HandlePlayerBackrowAction__Replacement`) refuses it when the trap is face-up or the gate has no target; `ActivateSpellEffect__Body` (`spell_effect_hooks.c`) runs it through `Effect_TryActivateManualTrap`, with the backrow zone as the context zone, so the controller and the face-up flip come from that zone. Never in a trap window: the response path (`trap_effects_hooks.c`) and the Spell path skip the row. The generator refuses a non-Trap card, or a Trap whose `spellEffect` is not 2 (`tools/card_data_manifest.json`) | `EffectCond_SkeletonGate`, through `Effect_QueryManualTrap` on the player path | 1 `ACTIVATE` with `EFFECT_FLAG_MANUAL_TRAP` (set on the row, read by `Effect_HasManualTrap`) | only with `opt`. AI support pending (TMA2) |
| `IGNITION` | Monster (kind forced ACTIVATED) | The monster's Effect command (`monster_effect_hooks.c`, gate at `CanActivateMonsterEffect`) | `EffectCond_SkeletonGate` | 1 `ACTIVATE` | always, unless the entry sets `"opt": false` (then no `EFFECT_FLAG_OPT`) |
| `PERMANENT` | Any card with a field row (kind forced PERMANENT) | Each permanent scan (`permanent_effect_hooks.c`) | `EffectCond_SkelPermanent`: owner must be face-up for effects on a field row, and not negated (Imperial Order for a Spell, World Suppression for a Field Spell) | 1 `ACTIVATE` | only with `opt` |
| `ON_SUMMON` | Monster (kind per manifest) | `EFFECT_EVENT_ON_SUMMON` (`duel_helpers.c`, `ai_tribute_hooks.c`, `code_8043EF4_hooks.c`). Emitted for every summon mode, with its mode in `ev.flags` ([Summon mode](#summon-mode-summon_mode)); `tributes` / `tributed_filter` read the tribute record ([Tribute summon record](#tribute-summon-record-tributes-tributed_filter)) | `EffectCond_SkelSelfSummoned`: owner is the summoned card and face-up for effects, then the `summon_mode` check (if any), then the tribute record check (`tributes` / `tributed_filter`, if any), then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_SUMMON` | only with `opt` |
| `ON_DESTROYED` | Monster, Spell, Trap (kind per manifest) | Owner destroyed by any destroy (`EFFECT_EVENT_ON_DESTROY`, `Duel_DestroyZone`) or in battle (`ON_BATTLE_DESTROY`) | `EffectCond_SkelSelfEvent`, then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 2 rows: `TRIGGER ON_DESTROY`, `TRIGGER ON_BATTLE_DESTROY` | only with `opt` |
| `ON_BATTLE_DESTROYED` | Monster, Spell, Trap | Owner destroyed in battle (`battle_damage_hooks.c`) | `EffectCond_SkelSelfEvent`, then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_BATTLE_DESTROY` | only with `opt` |
| `ON_SENT_TO_GY` | Monster, Spell, Trap (kind per manifest) | The owner was sent to the Graveyard: `EFFECT_EVENT_ON_SENT_TO_GY` (`EffectEvent_EmitSentToGraveyard` from `ClearZone`, or `EffectEvent_EmitSentToGraveyardId` for a Deck mill). Not a banish, a return to the Deck or hand, or a move ([Sent to the Graveyard](#sent-to-the-graveyard)) | `EffectCond_SkelSelfSentToGy`: the event names the owner, the optional `from` / `cause` bits (the row's `summonMode` byte) match `ev.flags`, `ctx->zone` is NULL (the controller is the owner), then the target gate | 1 `TRIGGER ON_SENT_TO_GY` | only with `opt`; a card may not also carry `ON_DESTROYED` or `ON_BATTLE_DESTROYED` (both fire on the same destruction) || `ON_STANDBY` | Any (kind per manifest) | Turn boundary (`EffectEvent_OnTurnBoundary`, from `TryActivatingTurnEffects`). Fires for the duelist whose turn starts | `EffectCond_SkelStandby`: a face-up-for-effects copy on that duelist's side, and not negated by Imperial Order (or, for a Field Spell, World Suppression). One run per copy (see [per-copy rows](#per-copy-turn-rows)), then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_TURN_STANDBY` with `EFFECT_FLAG_PER_COPY` | only with `opt` |
| `ON_END_PHASE` | Any (kind per manifest) | Same turn-boundary event. Fires for the duelist whose turn just ended. With `"turn": "BOTH"` (PG21, Spell or Trap kind): at every End Phase, for a face-up copy on either side | `EffectCond_SkelEndPhase`: as `ON_STANDBY`, on the other side. `"turn": "BOTH"` uses `EffectCond_SkelEndPhaseBoth` (a face-up copy in either backrow). One run per copy, then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_TURN_STANDBY` with `EFFECT_FLAG_PER_COPY` | only with `opt` |
| `GY_STANDBY` | Any (kind per manifest; a monster in practice) | Same turn-boundary event. Fires for the duelist whose turn starts, for each copy of the card in that duelist's Graveyard (bottom to top) | `EffectCond_SkelGyStandby`: the owner is in the Graveyard of the event's controller (the new turn player). The guard sets `ctx->gyFixed` / `gyIndex` and leaves `ctx->zone` NULL, then the target gate. See [Graveyard triggers](#graveyard-triggers) | 1 `TRIGGER ON_TURN_STANDBY` with `EFFECT_FLAG_PER_COPY` | no `opt` (the row is for every turn) |
| `GY_END_PHASE` | Any (kind per manifest) | Same turn-boundary event. Fires for the Graveyard copies of the duelist whose turn just ended | `EffectCond_SkelGyEndPhase`: as `GY_STANDBY`, on the other fixed duelist. One run per copy, then the target gate | 1 `TRIGGER ON_TURN_STANDBY` with `EFFECT_FLAG_PER_COPY` | no `opt` |
| `GY_IGNITION` | Monster (kind forced ACTIVATED) | A copy of the card in its owner's Graveyard, from the B-menu Graveyard viewer (`duel_gy_viewer.c`, A on the card, own Graveyard on your own turn). The AI does it in its Main Phase (`AI_Main`, `ai_main_hooks.c`) | `EffectCond_SkeletonGate`, with `ctx.gyFixed` / `gyIndex` set by `Effect_QueryGyIgnition` ([Graveyard ignition](#graveyard-ignition)) | 1 `ACTIVATE` with code `EFFECT_CODE_GY_IGNITION` (never the field menu's `EFFECT_CODE_ACTIVATE`) | always, unless `"opt": false` |
| `HAND_IGNITION` | Monster (kind forced ACTIVATED) | A copy of the card in its owner's hand, from the A press on the card in the player's hand (`code_8043EF4_hooks.c`, PLAYER_HAND, `HandIgnition_TryAt`, `hand_ignition.c`). The AI does it in its turn (`AI_Main`, `HandIgnition_AiTryOne`, `ai_main_hooks.c`) | `EffectCond_SkeletonGate`, with `ctx.zone` set to the hand card by `Effect_QueryHandIgnition` ([Hand ignition](#hand-ignition)) | 1 `ACTIVATE` with code `EFFECT_CODE_HAND_IGNITION` (never the field menu's `EFFECT_CODE_ACTIVATE`) | always, unless `"opt": false` |
| `ON_OPP_ACTIVATE` | Any (kind per manifest) | `EFFECT_EVENT_ON_CARD_ACTIVATE`, emitted only in `ActivateSpellEffect` (`spell_effect_hooks.c`) | `EffectCond_SkelOppActivate`: owner face-up for effects on the side that did not activate, then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_CARD_ACTIVATE` | always |
| `ON_ANY_SPELL` | Monster only | A Spell is activated by either duelist (`EFFECT_EVENT_ON_CARD_ACTIVATE`, `EFFECT_EVENT_ACTIVATE_SPELL`). Every face-up copy fires | `EffectCond_SkelAnySpell`: a face-up copy on either monster row (per copy), then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_CARD_ACTIVATE`, per copy | only with `opt` |
| `ON_BATTLE_DESTROYS` | Monster only | This card destroyed a monster by battle and survived (`EFFECT_EVENT_ON_BATTLE_DESTROYS`, the event's zone is this card). With `"battle_position": "DEFENSE"` (PG21, Andro Sphinx): only when the loser was in Defense Position | `EffectCond_SkelBattleDestroys`: the event names this card, and it is face-up, then (PG21) the loser's position when `battle_position` is set (`EFFECT_EVENT_BATTLE_LOSER_DEFENSE`, [Event position](#pg21-dice-timed-locks-and-the-turn-player)), then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_BATTLE_DESTROYS` | only with `opt` |
| `ON_BATTLE_DAMAGE` | Monster only | This card inflicted battle damage (`EFFECT_EVENT_ON_BATTLE_DAMAGE`, the event's zone is this card) | `EffectCond_SkelBattleDamage`: the event names this card, and it is face-up, then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_BATTLE_DAMAGE` | only with `opt` |
| `ON_BATTLED` | Monster only | After damage calculation, for each monster of a monster-against-monster battle that is still on the field (`EmitBattledEvents` in `battle_damage_hooks.c`, `EffectEvent_EmitBattled`, `EFFECT_EVENT_ON_BATTLED`). The other monster is the event card: `"target": "EVENT"` names it (its zone is NULL when the battle destroyed it). Row keys (PG23, [ON_BATTLED](#pg23-on_battled)) narrow it | `EffectCond_SkelBattled`: the surviving monster (the event's partner) is this card and face-up for effects, then the row's `self_attacked` / `self_defense` / `opp_not_destroyed` / `opp_atk_lt_self_def` bits against the event flags, then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_BATTLED` | only with `opt` |
| `ON_END_OF_BATTLE_PHASE` (PG28) | Monster only | The turn duelist's main and battle loop returns, i.e. its Battle Phase ends (`duel_main_hooks.c`, `EffectEvent_EmitEndOfBattlePhase`, `EFFECT_EVENT_ON_END_OF_BATTLE_PHASE`). Not in the AI simulation | `EffectCond_SkelEndOfBattlePhase`: the controller of the event has a remembered battle kill (`EffectBattlePhase_RememberedKill`), and this card is a face-up monster of that side, then the target gate (`SkelTargetGate`) | 1 `TRIGGER ON_END_OF_BATTLE_PHASE` | `optional: true` ("You can") |
| `ON_OPP_SUMMON` | Monster only | The opponent Normal or Special Summons a face-up monster (`EFFECT_EVENT_ON_SUMMON`, the summoner is the other duelist). The summoned monster is the `"target": "EVENT"` | `EffectCond_SkelOppSummon`: the summoned card is still in its zone and face-up, and a face-up copy of this card is on the other side (per copy), then the `summon_mode` check (if any), then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_SUMMON`, per copy | only with `opt` |
| `ON_MY_SUMMON` | Spell or Trap (kind SPELL or TRAP, `stays_on_field` required) | The controller of a face-up copy of the card summons a monster (`EFFECT_EVENT_ON_SUMMON`, the event's controller is the copy's side). `summon_mode` and `tributes_min` (the tribute record, [Tribute summon record](#tribute-summon-record-tributes-tributed_filter)) narrow it | `EffectCond_SkelMySummon`: the summoned monster is face-up for effects, then the `summon_mode` check, then `tributes_min` (the record holds at least that many units; 0 = any), then a face-up copy of this card in the summoner's backrow (per copy, `FaceUpZoneOnRow`), then the target gate (`SkelTargetGate`, [Target gate](#target-gate)). Imperial Order, World Suppression and the name lock refuse it, as for the other triggers | 1 `TRIGGER ON_SUMMON`, per copy (PG13: Precious Cards From Beyond; PG14: the default `SHOW_TEXT` runs. The popup waits for the player's A press before the draw, as for every trigger's SHOW_TEXT) | only with `opt` |
| `TRAP_ON_ATTACK` | Trap only | An opponent's monster declares an attack (the attack window, `TrapWindow_IsTriggered`) | `EffectCond_SkeletonGate`, as ACTIVATE (targets are checked). Only a row with `SK_NEGATE_ATTACK` opens the window (and cancels the attack); other rows run after the attack goes on ([Attack window](#attack-window)) | 1 `ACTIVATE` with `EFFECT_FLAG_WINDOW_ATTACK` (and `EFFECT_FLAG_NEGATES_ATTACK` when it negates) | only with `opt` |
| `TRAP_ON_OPP_TURN_START` | Trap only | The turn boundary (`EffectEvent_OnTurnBoundary`) starts the opponent's turn | `EffectCond_SkelTrapOppTurnStart`: a copy of the owner in its controller's backrow (see [Trap events](#trap-events)) | 1 `TRIGGER ON_TURN_STANDBY`, per copy | no |
| `TRAP_ON_MY_STANDBY` | Trap only, `stays_on_field` required | The turn boundary starts the trap's controller's turn | `EffectCond_SkelTrapMyStandby`: a face-up copy only | 1 `TRIGGER ON_TURN_STANDBY`, per copy | no |
| `TRAP_ON_OPP_SPELL` | Trap only | The opponent activates a Spell (`EFFECT_EVENT_ON_CARD_ACTIVATE`, `EFFECT_EVENT_ACTIVATE_SPELL`). `SK_NEGATE` is allowed | `EffectCond_SkelTrapOppSpell` | 1 `TRIGGER ON_CARD_ACTIVATE`, per copy | no |
| `TRAP_ON_TRAP` (PG31, Seven Tools of the Bandit) | Trap only | The opponent activates a Trap (`EFFECT_EVENT_ACTIVATE_TRAP`, the same ON_CARD_ACTIVATE event as a Spell, emitted by `ActivateSpellEffect`). `SK_NEGATE` is allowed. The activation path destroys the negated Trap | `EffectCond_SkelTrapOppTrap`, then the skeleton gate (the lp_min of the row is a gate: SK_REQUIRE) | 1 `TRIGGER ON_CARD_ACTIVATE`, per copy | no |
| `SPELL_IGNITION` (PG31, Wave-Motion Cannon) | Spell (kind SPELL, `stays_on_field`) | The second activation of a charged face-up Continuous Spell from its backrow (`ActivateSpellEffect`; the AI through the same path). Charged = `isLocked` and face-up, set by the placement ([Spell ignition](#pg31-jar-robber-seven-tools-of-the-bandit-exchange-of-the-spirit-and-wave-motion-cannon)) | `EffectCond_SkeletonGate` with ctx.zone the backrow copy | 1 `ACTIVATE` with code `EFFECT_CODE_SPELL_IGNITION` (0xFC) | no |
| `TRAP_ON_BATTLE_DAMAGE_DEALT` | Trap only | A monster of the trap's controller inflicts battle damage (`EFFECT_EVENT_ON_BATTLE_DAMAGE`) | `EffectCond_SkelTrapBattleDamageDealt` | 1 `TRIGGER ON_BATTLE_DAMAGE`, per copy | no |
| `TRAP_ON_DIRECT_DAMAGE_TAKEN` | Trap only | An opponent's monster inflicts battle damage on the trap's controller with no monster defending (the `DIRECT` flag). `target: ATTACKER` names that monster | `EffectCond_SkelTrapDirectDamageTaken` | 1 `TRIGGER ON_BATTLE_DAMAGE`, per copy | no |
| `TRAP_ON_DAMAGE_TAKEN` | Trap only | The trap's controller loses LP to effect damage (`ON_LP_LOSS`) or battle damage (`ON_BATTLE_DAMAGE`) | `EffectCond_SkelTrapDamageTaken` | 2 rows: `TRIGGER ON_LP_LOSS` and `TRIGGER ON_BATTLE_DAMAGE`, per copy | no |
| `TRAP_ON_ANY_SPELL` | Trap only | A Spell is activated by either duelist (`EFFECT_EVENT_ON_CARD_ACTIVATE`, `EFFECT_EVENT_ACTIVATE_SPELL`). The copy may be on either backrow | `EffectCond_SkelTrapAnySpell`: a copy in either backrow, then the skeleton gate | 1 `TRIGGER ON_CARD_ACTIVATE`, per copy | no |
| `TRAP_ON_CARD_SENT_TO_GY` | Trap only | A card was sent to the Graveyard (`EFFECT_EVENT_ON_SENT_TO_GY`; from `ClearZone`). Only a send from the field fires it (`EFFECT_EVENT_SENT_FROM_FIELD`, as the printed "from the field" says): a hand discard, a Deck mill, a banish or a return do not. The copy may be on either backrow; `event_filter` (a filter with `card_kind`) picks the cards | `EffectCond_SkelTrapCardSentToGy`: a copy in either backrow that is not the card sent (a trap does not react to its own leaving), the event filter, then the skeleton gate | 1 `TRIGGER ON_SENT_TO_GY`, per copy | no |
| `TRAP_ON_OPP_DRAW` | Trap only, `stays_on_field` and `copy` required (`SET` or `FACE_UP`) | The opponent of the trap's controller drew outside a Draw Phase (`EFFECT_EVENT_ON_DRAW` without `EFFECT_EVENT_DRAW_IN_DRAW_PHASE`; [Draw events](#draw-events)) | `EffectCond_SkelTrapOppDraw`: the copy is picked by `copy` (a Set copy for `SET`, a face-up copy for `FACE_UP`), refused at draw latch depth 2 or more and for the trap's own run, then the skeleton gate | 1 `TRIGGER ON_DRAW`, per copy, with `EFFECT_FLAG_SET_COPY_ONLY` or `EFFECT_FLAG_FACE_UP_COPY_ONLY` | no |
| `TRAP_ON_MY_DRAW` | Trap only, `stays_on_field` and `copy` required | The trap's controller drew, in any phase (`EFFECT_EVENT_ON_DRAW`; the Draw Phase draw included) | `EffectCond_SkelTrapMyDraw`: as `TRAP_ON_OPP_DRAW`, for the controller's draws | 1 `TRIGGER ON_DRAW`, per copy, with the copy flag | no |
| `ON_ATTACK_DECLARED` | Monster only | This card declares an attack, after the attack window (`EffectEvent_EmitAttackDeclared`, [Attack triggers](#attack-triggers)). The attacked monster is the `"target": "EVENT"`; a direct attack has none | `EffectCond_SkelAttackDeclared`: this card is the attack origin and face-up, `event_filter` matches the target (a direct attack never matches a filter), then the target gate (`SkelTargetGate`) | 1 `TRIGGER ON_ATTACK_DECLARED` | only with `opt` |
| `ON_ATTACKED` | Monster only | This card is attacked: once before the battle (`timing` BEFORE, the default) and once after damage (`timing` `AFTER_DAMAGE`, `EffectEvent_AttackResolved`). A monster target only | `EffectCond_SkelAttacked`: this card is the defender and face-up, the event's timing matches the row's flag (`EFFECT_FLAG_ATTACK_AFTER_DAMAGE`), then the target gate | 1 `TRIGGER ON_ATTACKED` | only with `opt` |
| `ON_LP_GAIN` | Monster or face-up Spell / Trap (`stays_on_field`) | The duelist named by `who` (SELF: the card's controller, OPP: the opponent) gained LP (`EFFECT_EVENT_ON_LP_GAIN`). Every LP gain of a LP action, vanilla ones too | `EffectCond_SkelLpGainSelf` / `...Opp` (`LpTriggerCond`): the event's gainer is the `who` side, a face-up copy of this card is on that side (per copy; a monster copy is refused while Skill Drain is up), refused at latch depth 2 or more and for the run's own card (`gLpEventSourceCard`, see [LP events](#lp-events)), then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_LP_GAIN`, per copy | never (no OPT) |
| `ON_EFFECT_DAMAGE` | Monster or face-up Spell / Trap (`stays_on_field`) | The duelist named by `who` lost LP to an effect (`EFFECT_EVENT_ON_LP_LOSS` with `EFFECT_EVENT_LP_EFFECT`, not battle damage). Includes a paid cost through `Duel_ChangeLp` | `EffectCond_SkelEffectDamageSelf` / `...Opp`: as ON_LP_GAIN, with the loser as the `who` side | 1 `TRIGGER ON_LP_LOSS`, per copy | never (no OPT) |
| `ON_FLIP` | Monster only | A Set (face-down) monster was turned face-up: the Effect command on a Set monster (`monster_effect_hooks.c`), a Set attacker when it declares an attack (human and AI, direct and monster attacks; after the negate window and before the pass-through window), or an attack / trap flow that turns a Set defender up (`EffectEvent_FlipFaceUp`, `EffectEvent_EmitFlipped`), or a `SK_CHANGE_POSITION` `FACE_UP_ATTACK` / `FACE_UP_DEFENSE` step (`FlipSetMonsterFaceUp`, `effect_skeleton_ops.c`). Once per flip. Not in the AI simulation | `EffectCond_SkelSelfFlipped`: the event names this card and it is face-up for effects, then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_FLIP` | only with `opt` |
| `ON_ADDED_TO_HAND_FROM_DECK` | Monster (kind per manifest) | The card was added to its owner's hand from the owner's Deck by a card effect (`EFFECT_EVENT_ON_ADDED_FROM_DECK`, [Deck-to-hand event](#deck-to-hand-event)). A row for the card in the hand, so no zone: the duelist is the event's fixed duelist | `EffectCond_SkelAddedFromDeck`: the event names the owner, the owner's name lock (`NameLock_IsLocked`, Sangan's lock) refuses it, then the target gate (`SkelTargetGate`, [Target gate](#target-gate)) | 1 `TRIGGER ON_ADDED_FROM_DECK` | `"optional": true` (the controller may decline it, [Optional rows](#optional-rows)) |
| `RULE` | Monster (zone flags, NO_TRAPS / NO_SPELLS); Spell or Trap (NO_TRAPS / NO_SPELLS, or a `grant`) | Never fires. The flags are read at the check sites in [RULE flags](#rule-flags) | None | One row in `sEffectRuleRows` (self flags); one in `sEffectGrantRows` (a grant) | n/a |

ACTIVATE, IGNITION and the `TRAP_*` trap event guards (see [Trap events](#trap-events)) run the target gate. So do the monster and Standby triggers listed above, through `SkelTargetGate` (see [Target gate](#target-gate)). PERMANENT and RULE never refuse for lack of targets: their steps return `NO_TARGET` and the effect does nothing.

#### Target gate

The gate is `EffectCond_SkeletonGate` (the ACTIVATE check, see [Activate gate](#activate-gate)). The monster and Standby guards (`ON_SUMMON`, `ON_STANDBY`, `ON_END_PHASE`, `ON_BATTLE_DESTROYS`, `ON_BATTLE_DAMAGE`, `ON_ANY_SPELL`, `ON_OPP_SUMMON`, `ON_OPP_ACTIVATE`, `ON_DESTROYED`, `ON_BATTLE_DESTROYED`, `ON_ATTACK_DECLARED`, `ON_ATTACKED`) run it on the context they have built: the same zone, controller and event that the steps then see. So a row fires only when its steps have a target. The gate counts only and is side-effect free, so it is safe in the AI simulation.

The ACTIVATE / IGNITION gate (`EffectCond_SkeletonGate`) reads an `SK_COIN` as two branches: the steps after it (the heads steps, then the tails steps). The steps outside both branches must each have a target. At least one branch must have its targets, every step of it in order (a branch with no steps, tails 0, has none). A branch with no target does nothing if the coin lands on it. With tails 0 this is the old rule: the heads step must have a target. A branch that passes also frees its monster zone for the steps after both branches, as a plain step would.

A row that must fire with no target keeps its behaviour from before the gate with `"fires_without_target": true` in its manifest entry. It sets `EFFECT_FLAG_FIRES_WITHOUT_TARGET`, and the guard then skips the gate. Its steps return `NO_TARGET`, as they did before. The generator accepts the key on the gated triggers only. The manifest rows with the key are the ones whose gate would refuse in a state the old code reached, so the old popup still shows:

| Card | Trigger | Why it needs the flag |
|------|---------|-----------------------|
| DOOM_VIRUS_DRAGON | ON_SUMMON | no opponent monster with 1500 ATK or more |
| REPTILIANNE_GARDNA | ON_DESTROYED | no Reptilianne monster in the Deck |
| GRAVEKEEPERS_CHIEF | ON_SUMMON | no Gravekeeper in the GY, or the monster row is full |
| YELLOW_GADGET, RED_GADGET | ON_SUMMON | no matching card in the Deck |
| KAISER_GLIDER | ON_DESTROYED | no monster on either field |
| DARK_MAGICIAN_OF_CHAOS | ON_SUMMON | no Spell in the GY |
| DARK_DUST_SPIRIT | ON_SUMMON | no other face-up monster |
| KING_TIGER_WANGHU | ON_OPP_SUMMON | the summoned monster has more than 1400 ATK |
| REAPER_ON_THE_NIGHTMARE | ON_BATTLE_DAMAGE | the opponent's hand is empty |
| CELESTIA_LIGHTSWORN_ANGEL | ON_SUMMON | no card on the opponent's field: the mill of 4 still runs, the two picks find no target |

The other gated entries pass the gate in every state: their steps are LP changes, negates, Spell Counters, or a cost the card always has (BURNING_LAND, MASK_OF_THE_ACCURSED, NIGHTMARE_WHEEL, GRANADORA, BREAKER_THE_MAGICAL_WARRIOR, STARDUST_DRAGON, HORUS_THE_BLACK_FLAME_DRAGON_LV8, SILENT_SWORDSMAN_LV7, ROYAL_MAGICAL_LIBRARY, SKILLED_DARK_MAGICIAN, SKILLED_WHITE_MAGICIAN).

`SK_REQUIRE` is accepted on the gated triggers too (`REQUIRE_TRIGGERS`). Theinen the Great Sphinx uses it for its 500 LP cost.

The gate of a later step sees the board as the earlier steps leave it in one case: `SK_SEND_SELF_TO_GY` of a monster in the controller's row frees its zone, and a later `SK_SPECIAL_SUMMON` into a full monster row then counts that zone (`EffectSkeleton_StepFreesMonsterZone`). Silent Swordsman LV3 needs this on a full field.

#### Trap events

The `TRAP_ON_*` triggers (all Trap cards; the generator refuses any other card colour) run a trap that sits in its controller's backrow when the event happens for that controller. The guards only count, so they are safe in the AI simulation.

- **Which copies fire.** A Set copy fires, and so does a face-up copy when the trap `stays_on_field`. `TRAP_ON_MY_STANDBY` fires only face-up copies. The draw triggers take a `copy` key instead: `SET` (only a Set copy) or `FACE_UP` (only a face-up copy), so one card can have an activation row and a reaction row (Appropriate; Needle Wall does the same with two triggers).
- **Resolve.** `EffectOp_RunScript` turns a backrow trap face-up before its steps. A `stays_on_field` trap then stays face-up (`Duel_ActivateContinuousZone`). Any other trap is flipped (`FlipCardFaceUp`) and goes to the graveyard through the generated `SK_DESTROY_SELF`.
- **Copies.** Each trap event row is `EFFECT_FLAG_PER_COPY`. A non-continuous copy leaves the field when it resolves, so its guard returns the first Set copy and the next run finds the next one. A continuous copy stays, so its guard counts by `copyIndex`.
- **Blocked traps.** A copy that `Duel_IsCardActivationBlocked` refuses (Royal Decree and the other trap locks) does not fire.
- **No target, no fire.** A trap event guard also runs the skeleton gate (`EffectCond_SkeletonGate`, the ACTIVATE check), so a trap whose steps have no legal target is not used up (Rope of Life with an empty Graveyard). A trap with no steps but the `SHOW_TEXT` / `END` pair (a flip-only entry) passes.
- **Any Spell.** `TRAP_ON_ANY_SPELL` fires for a Spell activated by either duelist. Its copy may be on either backrow (the active duelist's first, then the inactive's), and `copyIndex` counts across both.
- **Turn-start order.** These rows run from `EffectEvent_OnTurnBoundary` (`turn_effect_hooks.c`, about line 425). That is before the legacy turn-start traps, `ContinuousTraps_TryActivateOnOpponentTurnStart` (about line 472), so a registry trap fires first.
- **`target: "ATTACKER"`** is accepted on `TRAP_ON_ATTACK` (the attack window's origin) and on `TRAP_ON_DIRECT_DAMAGE_TAKEN` (the dealing monster in the event). The other trap events refuse it.

Battle events (emitted from `CheckGraveyardAndLoserFlags__Replacement`, `battle_damage_hooks.c`):

| Event | Emitted | Payload |
|-------|---------|---------|
| `EFFECT_EVENT_ON_BATTLE_DAMAGE` | Once per duelist that lost LP in the battle, after the destruction block. Not in the AI simulation. Not when the loss ends the duel | `controller` = the damaged duelist (fixed); `param` = the final loss; `cardId` / `zone` = the other side's monster (the dealer); `EFFECT_EVENT_BATTLE_DIRECT` when the damaged side had no monster |
| `EFFECT_EVENT_ON_BATTLE_DESTROYS` | When a battle destroyed one monster and the other survived, in the destroy block for the destroyed monster. Not when both were destroyed | `controller` = the winner's duelist (fixed); `cardId` / `zone` = the winner; `param` = the loser's card id and `flags` = the loser's fixed duelist (see [LAST CARD](#last-card)) |
| `EFFECT_EVENT_ON_SENT_TO_GY` | A card was sent to the Graveyard: `EffectEvent_EmitSentToGraveyard` (from `ClearZone`, before the zone is cleared) or `EffectEvent_EmitSentToGraveyardId` (a Deck mill). Not for a copy to or from a hand slot (`CopyCard`), nor for a zone cleared with `EffectEvent_ClearZoneNoSend` (a return, a banish, a move, a control change), nor in the AI simulation (`gHideEffectText` / `gAiSimInBatch`) | `controller` = the card's owner (fixed); `cardId` = the card; `zone` = the card's zone (it still holds the card) or NULL for a mill; `fixedRow` / `col` = its fixed zone (none for a mill). `flags`: `EFFECT_EVENT_SENT_FROM_FIELD` 0x01 / `_FROM_HAND` 0x02 (the player's hand: an opponent's hand is not a fixed zone, so its discards report nothing) / `_FROM_DECK` 0x04 (a mill), and `EFFECT_EVENT_SENT_BY_BATTLE` 0x10 / `_BY_EFFECT` 0x20 when the sender knows the cause |

`EFFECT_EVENT_ON_LP_GAIN` and `EFFECT_EVENT_ON_LP_LOSS` carry a fixed `controller`. See [LP events](#lp-events). The monster triggers ON_BATTLE_DESTROYS and ON_BATTLE_DAMAGE read the two battle events above (the event's zone is the monster; the guards count only).

#### Attack window

A `TRAP_ON_ATTACK` row with `SK_NEGATE_ATTACK` (`EFFECT_FLAG_NEGATES_ATTACK`) is the one that cancels an attack: `IsTrapTriggered` opens the window for it, and the attack is not made. The `SK_NEGATE_ATTACK` step (`EFFECT_SCRIPT_SK_NEGATE_ATTACK`, `effect_skeleton_ops.c`) locks the attacker: the attacker is locked for the rest of the turn (`isLocked` on its zone only, not the whole row as the legacy negate traps did). A negated attack uses up that monster's attack, so it cannot attack again that turn. A `TRAP_ON_ATTACK` row without it (Mirror Wall, Magician's Circle) does not open the window. The attack goes on, and `TrapWindow_RunAttackPassThrough` (`trap_effect_hooks.c`) runs those rows where the attack's pending action is set (the places that called `TryApplyMirrorWallToPendingAction` before). Such a row runs for a Set or a face-up copy alike, once per declared attack, and `RefreshPendingBattleActionStatsFromZones` re-syncs the battle stats after it. A Set trap that does not stay goes to the graveyard as usual.

Before S5b every fired attack trap cancelled the attack, so a non-negating row could not let the attack continue. Magician's Circle now does not cancel it, which is what its text says.

#### Attack triggers

`ON_ATTACK_DECLARED` and `ON_ATTACKED` are the monster triggers of an attack. They are emitted from the same places as the attack window, after it: the human direct and monster attacks (`sub_8044570__Replacement`, `TryAttackWithMonster__Replacement`) and the AI's (`AiAttackDirect`, `AiAttackMonster`). Those are the four flows; the trap pass-through in `draining_shield_hooks.c` and the Call of the Haunted resume do not emit.

- **Declared.** `EffectEvent_EmitAttackDeclared(defender)` runs after `TrapWindow_RunAttackPassThrough()`, once the attack has gone on. The event names the defender (`cardId`, `zone`, `fixedRow` / `col`, `controller` = its duelist); a direct attack names none. The attacker is the attack window's origin (`gTrapEffectData`), which every flow sets before the window. Then, for a monster target that still has its card, `ON_ATTACKED` is emitted before the battle.
- **Voided.** A trigger that destroyed the defender (Paladin of White Dragon's `SK_DESTROY` of the `EVENT`) leaves no battle: `VoidPendingBattleIfOpponentCardGone` clears the pending action (`sActionData.id = 0`), so the damage step does nothing. No damage is dealt.
- **After damage.** `EffectEvent_AttackResolved(defender)` runs after `CheckGraveyardAndLoserFlags()` in each flow. It emits `ON_ATTACKED` with `EFFECT_EVENT_ATTACK_AFTER_DAMAGE` for a monster target, then `EffectAtkScale_EndBattle()`. Each `ON_ATTACKED` row runs at its own timing: the guard compares the row's `EFFECT_FLAG_ATTACK_AFTER_DAMAGE` with the event flag.
- **Filter.** `event_filter` on `ON_ATTACK_DECLARED` matches the defender (`EffectFilter_MatchCard`). It takes `face_down_only` (not face-up for effects) and `defense_only` (`isDefending`), besides the usual keys. A row with a filter never fires on a direct attack.
- **EVENT target.** `"target": "EVENT"` on `ON_ATTACK_DECLARED` is the defender (the event zone; `eventDuelist` is its duelist). The step checks the zone still holds the defender.
- **ATK ZERO.** `SK_ATK_SCALE` `ATTACKER` `ZERO` records a change of minus the attacker's final ATK in its own battle-only record (`gEffectAtkBattleOnly`, `effect_atk_scale.c`). `EffectAtkScale_EndBattle` undoes every battle-only record after damage, in every flow, so the monster is back at its ATK afterwards. A trap leaving still undoes it, as for HALF.
- **AI simulation.** Nothing is emitted while `gHideEffectText` is set (the AI simulation), so the simulation sees no attack trigger. `SK_COIN` uses the game's RNG, as Fairy Box's coin already did.

#### Event payload for steps

`EffectRunCtx` carries the event that started a run: `eventZone` and `eventCardId` (the monster the event names) and `eventDuelist` (its duelist, turn-relative, or `0xFF` for none). Two step forms read it:

- **`"target": "EVENT"`** (ON_OPP_SUMMON and ON_ATTACK_DECLARED) makes `SK_DESTROY`, `SK_RETURN_TO_HAND`, `SK_BANISH` and `SK_STAGE` (PERM / TEMP) act on the monster the event names: the summoned monster, or the defender of the attack. The step may carry a `filter` (matched against that monster; `face_up_only` and the ATK range work as on any filter). Destroy sends the monster to the graveyard of `eventDuelist`. The step returns `NO_TARGET` once the zone no longer holds the card the event named, so a second copy of the trigger finds nothing. Only ON_OPP_SUMMON and ON_ATTACK_DECLARED accept `EVENT`; the other triggers refuse it (`generate_effect_scripts.py`, `EVENT_TRIGGERS`).
- **`"who": "EVENT_CONTROLLER"`** on `SK_CHANGE_LP` (ON_ANY_SPELL and TRAP_ON_ANY_SPELL only) changes the LP of the duelist who activated the Spell (`eventDuelist`). The event's controller is the activator, fixed when the event is emitted (`EffectEvent_EmitCardActivate`). `Duel_ChangeLp` passes a turn-relative duelist, and `EffectEvent_EmitLpChange` converts it.
- **`"who": "EVENT_OWNER"`** on `SK_CHANGE_LP` (TRAP_ON_CARD_SENT_TO_GY only) changes the LP of the owner of the card the event names (`EFFECT_WHO_EVENT_OWNER`, the same `eventDuelist` as `EVENT_CONTROLLER`).
- **`"amount": {"from": "EVENT", "sign": -1 | 1, "mul": 1..1000}`** on `SK_CHANGE_LP` (ON_LP_GAIN and ON_EFFECT_DAMAGE only) changes the LP by `sign * mul * eventParam`, the LP change of the event (its `param`, `|delta|`). `EffectRunCtx.eventParam` holds it (0 with no event: NO_TARGET). The op form is `EFFECT_LP_EVENT` (a1 = 4, s0 = sign * mul).
- **`"who"`** on the two LP triggers (`ON_LP_GAIN`, `ON_EFFECT_DAMAGE`, required there and refused elsewhere) names the duelist whose LP changed, relative to the card's controller: `SELF` for the controller, `OPP` for the opponent. The generator emits `EffectCond_SkelLpGainSelf` / `...Opp` (and the `EffectCond_SkelEffectDamage` pair).

#### LP events

Every LP change of an LP action is emitted from one place: `CheckLoserFlags` (`code_803F02C_hooks.c`, `EmitLpActionEvent`), for the actions 7 to 10 (`SetPlayerLifePointsToAdd` and `...ToSubtract`, the opponent's pair). A gain emits `EFFECT_EVENT_ON_LP_GAIN`. A loss emits `EFFECT_EVENT_ON_LP_LOSS` with `EFFECT_EVENT_LP_EFFECT` (effect damage, and a paid cost through `Duel_ChangeLp`, as before). `Duel_ChangeLp` no longer emits, so a change is emitted once. Battle damage has its own event (`ON_BATTLE_DAMAGE`, see the battle events above) and does not pass here. Nothing is emitted when the duel is over or in the AI simulation (`gAiSimInBatch`).

- **Amount.** The event's `param` is the action's requested amount. The action keeps only the post-action LP, so a loss that reaches 0 reports the requested amount (not the LP it had), and a gain past 65000 reports the requested amount too.
- **Vanilla gains.** Gains that vanilla code makes (Red Medicine, Dian Keto, and the rest of the `SetPlayerLifePointsToAdd` callers) now emit `ON_LP_GAIN`. Before, only `Duel_ChangeLp` gains did. The Aroma listener (`aroma_lp_gain.c`) therefore also sees these gains.
- **One emit per action.** The action id is cleared after the emit, so a later `CheckLoserFlags` with no new action (a stale id, for example after Slifer's `Duel_DestroyZone`) emits nothing.
- **Latch (per card, depth cap).** `EffectOp_RunScript` runs the steps of a trigger on an LP event with `gLpEventDepth` one higher and `gLpEventSourceCard` set to that card; both are saved and restored, so nested runs unwind (`ram-map.md`). The ON_LP_GAIN and ON_EFFECT_DAMAGE guards refuse at depth 2 or more, and when the trigger's own card is the source. So Dark Room of Nightmare answers Fire Princess's 500 (depth 1, source Fire Princess), never answers its own damage (the source is itself), and a two-card cycle stops at depth 2. The latch is set for any run on an ON_LP_GAIN / ON_LP_LOSS event, so an ATTACK_AND_RECEIVE trap run also counts toward the depth.
- **Popup order (layout 45).** Fire Princess's text shows before Red Medicine's activation text, because the legacy deferral (which waited for the gain's text to finish) is gone. The trigger runs inside the gain, so its text box comes first, and the LP bars still show the old values while it is up.

#### Draw events

`EFFECT_EVENT_ON_DRAW` is one event per draw action: a card that draws two cards emits once, with `param` = the cards that reached the hand. It is emitted after the cards are in the hand, with `controller` = the drawing duelist (fixed) and `flags` = `EFFECT_EVENT_DRAW_IN_DRAW_PHASE` for the Draw Phase normal draw (only the Draw Phase normal draw sets the bit; an effect's draw, including Tethys's draw made during the Draw Phase, does not).

- **Emit sites.** `Duel_DrawCards` and `Duel_DrawCardsUntilHandSize` (`duel_helpers.c`, one emit for the whole action; a draw refused by Protector of the Sanctuary, a deck-out and a full hand emit nothing: the count is the Deck's `cardsDrawn` change), the Draw Phase draw (`duel_main_hooks.c`, after `EndDrawPhaseNormalDraws`), and the Tethys direct draw (`tethys_goddess_of_light.c`). Not emitted in the AI simulation (`gAiSimInBatch`), as the LP events.
- **Not covered.** A vanilla caller of `TryDrawingCard` that is still live emits nothing: the opening hand (`InitBoard`) and the vanilla Skelengel flip draw (`EffectSkelengel`, `src/duel/monster_effects.c`). The old Solemn Wishes and Appropriate hooks ran on every `TryDrawingCard`, so these paths no longer reach the two cards.
- **Latch (per card, depth cap).** `EffectOp_RunScript` runs a trigger on an ON_DRAW event with `gDrawEventDepth` one higher and `gDrawEventSourceCard` set to that card (saved and restored, as the LP latch; `ram-map.md`). The TRAP_ON_OPP_DRAW and TRAP_ON_MY_DRAW guards refuse at depth 2 or more and for the trap's own card. So Appropriate's draw of two cards (its controller's draws) never re-runs Appropriate, and two Appropriates cannot draw each other forever.
- **Set copy then face-up copy.** A Set Appropriate's activation row (`copy` `SET`) turns the copy face-up when it runs. The reaction row (`copy` `FACE_UP`) must then not count that copy in the same event. The generator refuses a `SET` row before a `FACE_UP` row of the same trigger on one card (`check_draw_copies`), and the registry keeps manifest order within a card, so the reaction row runs first and sees only the copies that were face-up before the event.

#### Deck-to-hand event

`EFFECT_EVENT_ON_ADDED_FROM_DECK` (PG18) is emitted once per card by `Duel_AddDeckCardToHand` (`duel_helpers.c`), after the card is in the hand, with `controller` = the duelist whose Deck it came from (fixed) and `cardId` = the card. Every card-effect add goes through it (`SK_SEARCH`, the legacy searches). A normal draw does not: `Duel_DrawCards` takes a different path, and it is never emitted in the AI simulation. The trigger `ON_ADDED_TO_HAND_FROM_DECK` (a hand row, optional, see the triggers table) reads it.

#### LAST CARD

`EffectRunCtx.last` (an `EffectLastCard`, [`effect_skeleton.h`](../include/effect_skeleton.h)) holds the card that the run's latest step to destroy, discard, banish or return a card acted on (its first card; a tribute does not count). Its base ATK, DEF and Level are read from card data when it is recorded. A step that acts on no card leaves it as it was. An ON_BATTLE_DESTROYS run starts with the battle loser: `EffectEvent_EmitBattleDestroys` carries the loser's card id in `param` and its fixed duelist in `flags`. The target gate keeps no storage (`last` is NULL), and only `SK_CHANGE_LP` reads it.

The LAST CARD amount takes any `mul` from 1 to 1000. The generator writes `s0` = sign × mul and no multiplier flag, so new output never sets `EFFECT_LAST_MUL_100` (the flag is still read, for the old encoding of `mul` 100). `ChangeLpLastCard` (`effect_skeleton_ops.c`) multiplies `s0` by the stat first, then halves the product when `div` is 2, so the halving rounds toward zero as the sign-times-magnitude form does.

The ATTACKER amount (`EFFECT_LP_ATTACKER`, see [Skeleton ops](#skeleton-ops)) does not use LAST CARD. It reads the monster that declared the attack (`AttackerZone`, the TRAP_ON_ATTACK window origin) and that monster's current final ATK, when the step runs. `s0` is the sign.

#### Per-copy turn rows

`ON_STANDBY` and `ON_END_PHASE` rows carry `EFFECT_FLAG_PER_COPY` (the generator's `PER_COPY_TRIGGERS`). `RunPerCopyRow` in [`effect.c`](../src_custom/effect_system/effect.c) then runs the row once for each face-up copy on the side, in turn: copy 0 is the first face-up owner in the monster row, then the backrow, and `ctx.copyIndex` says which copy the guard is checking. The loop stops at the first copy whose guard fails, and it visits at most `EFFECT_PER_COPY_MAX` (10) zones. OPT, when the entry has it, is checked once before the loop and marked once after it, if any copy's operation ran. Two face-up copies of a Standby card therefore deal its effect twice, as the legacy Nightmare Wheel loop did.

When the registry handles an IGNITION, `ActivateMonsterEffectBody` (`monster_effect_hooks.c`, ~1477–1479) calls `MarkMonsterEffectUsed(zone)`. That function (`monster_effect_usage.c`) sets `effectUsedThisTurn` for once-per-turn usage and sets `isLocked` when `gCardLockAfterActivation_Hook[cardId]` is 1. A locked monster cannot attack that turn. The entry does not need a step for this; it comes from the card's lock hook.

#### Graveyard triggers

`GY_STANDBY` and `GY_END_PHASE` are the Standby and End Phase triggers for a card in a Graveyard. The event is the same turn boundary (`EFFECT_EVENT_ON_TURN_STANDBY`), but the owner is not on the field, so there is no zone to read:

- The guard (`GraveyardOwnerGuard`, `effect_skeleton_triggers.c`) counts the owner's copies in one fixed duelist's Graveyard with `GraveyardExpand_GetCount` / `GraveyardExpand_GetCardAt` (index 0 = bottom). The copy the run is for is the `copyIndex`-th one, so the loop in `RunPerCopyRow` ([Per-copy turn rows](#per-copy-turn-rows)) gives one run per Graveyard copy.
- `GY_STANDBY` looks in the event's controller's Graveyard (the new turn player). `GY_END_PHASE` looks in the other fixed duelist's (the player whose turn just ended).
- The guard sets `ctx->gyFixed` and `ctx->gyIndex`. `ResolveController` (`effect.c`) reads `gyFixed` first: with no zone, the controller is that fixed duelist. Without this, an End Phase run would take the event's controller, which is the other duelist. `EffectRunCtx` carries both fields (`gyFixed`, `gyIndex`, 0xFF when the run is not a Graveyard trigger).
- Imperial Order and World Suppression do not negate a Graveyard trigger (the owner is not on the field).
- A step may not take a card out of a Graveyard. The generator refuses `SK_BANISH`, `SK_ADD_FROM_GY`, and any `zone` or `from` of `GRAVEYARD` in a `GY_*` entry (`_check_graveyard_trigger_steps`). Taking a card out would shift the positions of the copies not yet checked. Adding a card (`SK_MILL`, `SK_DISCARD`) is allowed, since it lands above every position already found.
- The guard counts the Graveyard again for each copy, so the next copy sees what the previous copy's steps did. Only additions reach it (see above), so no copy's position moves.

Example (Darklord Marie, which heals 200 LP in her owner's Standby while she is in the Graveyard):

```json
{"cardId": "DARKLORD_MARIE", "trigger": "GY_STANDBY", "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 200}]}
```

The legacy Graveyard turn scan (`ScanTurnEffectGraveyard__Hook`, `turn_effect_hooks.c`) reads only the top card of each Graveyard, so a card under another card does not run there. A `GY_*` row runs for every copy in the Graveyard, not only the top card.

#### Graveyard ignition

`GY_IGNITION` is the activated effect of a card that works from its owner's Graveyard ("You can banish this card from your GY; ..."). It is kind ACTIVATED, like IGNITION, but its row has the code `EFFECT_CODE_GY_IGNITION` (type ACTIVATE). The field Effect menu and `Effect_TryActivate` / `Effect_QueryShouldActivate` read only `EFFECT_CODE_ACTIVATE` rows, and `Effect_HasCardKind` skips the GY rows, so a copy of the card on the field never runs or counts them.

- `Effect_QueryGyIgnition(cardId, fixed, gyIndex)` (`effect.c`) returns `EFFECT_SHOULD_*`: NO when the Graveyard does not hold the card at `gyIndex` (0 = bottom), otherwise the row's OPT and gate. `Effect_TryActivateGyIgnition` runs the row through the same pipeline (cost, steps, OPT mark) and returns `EFFECT_DISPATCH_HANDLED` only when the operation ran; `CANCELLED` for a cancelled pick; `LEGACY` when nothing ran. Both set `ctx.gyFixed` / `gyIndex`, so `ResolveController` takes the owner's side, as for the Graveyard triggers.
- `Effect_HasGyIgnition(cardId)` binary-searches `sEffectGyIgnitionRows` (generated by `render_gy_ignition_table` into `effect_registry.inc`: one `{ cardId }` per GY_IGNITION entry, sorted by cardId).
- `GyIgnition_TryAt(fixed, cardId)` (`gy_ignition.c`) is the viewer's entry. A card still in the legacy `sGyIgnitionTable` uses that table. Otherwise it scans the Graveyard copies bottom to top and runs the first copy whose query is YES. It returns TRUE only when an activation ran, and the viewer then closes; FALSE opens the card details.
- `GyIgnition_AiTryOne()` (`gy_ignition.c`) is the AI's entry: the turn duelist's own Graveyard, bottom to top, one activation per call. `AI_Main__Replacement` (`ai_main_hooks.c`) calls it at the top of each decision step, before the candidate simulation, then refreshes the board and `continue`s. It is not run inside the AI batch simulation (`gAiSimInBatch`), where Graveyard moves do nothing. Each activation removes a Graveyard card, so the loop ends.

**Cost.** `SK_BANISH_SELF_FROM_GY` (no keys) is the cost of a GY_IGNITION entry. It is the entry's first step and at most one (`_check_gy_ignition`, which also refuses it in any other entry). Its gate and run check that the owner is still at `run->gyFixed` / `run->gyIndex` and that Necrovalley and Gravekeeper's Inscription do not block the banish. The run calls `Duel_BanishGraveyardAtFixed`; under `gAiSimInBatch` it counts as done without moving. After this step the card is gone, so no later step may use `run->gyIndex`.

**The viewer's pick.** The viewer keeps the Graveyard list in `gDeckMenu` while the effect runs. None of the three converted cards opens a pick: the skeleton ops do not use `gDeckMenu` (the summon takes the first match, and the banish is `Duel_BanishGraveyardAtFixed`). The viewer is therefore not closed first. The viewer's flags (`gViewerAllowGyIgnition`, `gViewerFixedDuelist`) live in EWRAM (`asm/ram_map_ewram.s`): as `APPEND_DATA` statics they were ROM and every write was dropped, so A never activated anything.

**Generator rules.** `GY_IGNITION` takes no `stays_on_field` and no `fires_without_target` (both are refused for every trigger that does not take them). The rest of the entry follows the usual rules (the target gate runs over every step, OPT is marked once the operation runs).

Example (Mezuki; the cost, then a Zombie in the Graveyard is Special Summoned, the first match):

```json
{"cardId": "MEZUKI", "trigger": "GY_IGNITION", "steps": [{"op": "SK_BANISH_SELF_FROM_GY"}, {"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "count": 1, "filter": {"card_kind": "MONSTER", "type": "ZOMBIE", "except_self_name": true}}]}
```

`except_self_name` is needed: the gate runs before the cost, so a zone filter would count Mezuki itself and the cost would banish it for nothing. It also excludes other copies of Mezuki. The legacy target pick (the player chooses among Zombies, the AI takes the best ATK) is not kept: `SK_SPECIAL_SUMMON` has no pick, so the first match is taken (Mezuki's notes in `tools/effect_scripts_notes.json`).

#### Hand ignition

`HAND_IGNITION` is the activated effect of a monster that works from its owner's hand ("You can discard this card to the Graveyard; ..."). It is kind ACTIVATED, like GY_IGNITION, and its row has the code `EFFECT_CODE_HAND_IGNITION` (type ACTIVATE), so the field Effect menu and `Effect_HasCardKind` never read it.

- `Effect_QueryHandIgnition(cardId, handZone)` (`effect.c`) returns `EFFECT_SHOULD_*`: NO when `handZone` is not a copy of `cardId` in the active duelist's hand, otherwise the row's gate, with `ctx.zone` set to that hand card (`ResolveController` takes the zone; it is off the field, so the controller stays the active duelist). `Effect_TryActivateHandIgnition` runs the row through the same pipeline and returns `EFFECT_DISPATCH_HANDLED` only when the operation ran.
- `Effect_HasHandIgnition(cardId)` binary-searches `sEffectHandIgnitionRows` (generated by `render_hand_ignition_table` into `effect_registry.inc`).
- `HandIgnition_TryAt(handZone)` (`hand_ignition.c`) is the player's entry: `PLAYER_HAND` in `code_8043EF4_hooks.c` calls it on the A press of a hand card, after the chain of hand-card effects and before the summon branches. A gate that fails leaves the press to the normal hand path (a monster is then summoned, as before).
- `HandIgnition_AiTryOne()` (`hand_ignition.c`) is the AI's entry: the active duelist's hand in zone order, one activation per call. `AI_Main__Replacement` calls it after `GyIgnition_AiTryOne`, then refreshes the board and `continue`s. Not in the AI batch simulation (`gAiSimInBatch`). Each activation discards a hand card, so the loop ends.

**Cost.** `SK_DISCARD_SELF` (no keys) is the cost of a HAND_IGNITION entry: its first step, at most one (`_check_hand_ignition`). Its gate checks that the owner is in the controller's hand; the run sends it through the discard path and notes it as LAST CARD. After this step the card is gone.

**Generator rules.** HAND_IGNITION takes no `stays_on_field` and no `fires_without_target`. `opt` defaults to true, as IGNITION; `"opt": false` drops `EFFECT_FLAG_OPT` for a card whose text has no once-per-turn sentence.

Example (Warrior of Atlantis; the discard, then the first A Legendary Ocean in the Deck is added to the hand):

```json
{"cardId": "WARRIOR_OF_ATLANTIS", "trigger": "HAND_IGNITION", "opt": false, "steps": [{"op": "SK_DISCARD_SELF"}, {"op": "SK_SEARCH", "count": 1, "filter": {"card_id": "A_LEGENDARY_OCEAN"}}]}
```

### What the generator adds

| Added | When | Notes |
|-------|------|-------|
| `SHOW_TEXT` (first step) | Every trigger except PERMANENT, unless `show_text: false` | Calls `Duel_ShowEffectText(cardId)` and returns when the popup closes (the player's A press). The run goes on to the next step: a SHOW_TEXT step never ends the run. Writing `SHOW_TEXT` as the first step is rejected while it is on |
| `SK_DESTROY_SELF` (after your steps) | `ACTIVATE` entries without `stays_on_field` | Destroys the spell or trap that resolved (`run->source`). Writing it by hand is rejected |
| `END` (last) | Every entry | Writing `END` by hand is rejected |
| `EFFECT_FLAG_OPT` | `opt: true`, IGNITION, GY_IGNITION and HAND_IGNITION (unless `opt: false`), ON_OPP_ACTIVATE | Keyed per script entry, so a card's two entries have separate marks ([Two effects on one card](#two-effects-on-one-card)) |
| `EFFECT_CODE_GY_IGNITION` | GY_IGNITION rows (type ACTIVATE) | The code keeps the row out of the field menu ([Graveyard ignition](#graveyard-ignition)) |
| `EFFECT_CODE_HAND_IGNITION` | HAND_IGNITION rows (type ACTIVATE) | The code keeps the row out of the field menu and `Effect_HasCardKind` ([Hand ignition](#hand-ignition)) |
| `EFFECT_FLAG_PER_COPY` | ON_STANDBY, ON_END_PHASE, GY_STANDBY and GY_END_PHASE rows | Runs the row once per face-up copy (or, for the GY triggers, per Graveyard copy) ([Per-copy turn rows](#per-copy-turn-rows), [Graveyard triggers](#graveyard-triggers)) |
| `EFFECT_FLAG_STAYS_ON_FIELD` | ACTIVATE entry with `stays_on_field: true` | Read by `Effect_CardStaysOnField` ([Continuous skeleton spells](#continuous-skeleton-spells)) |
| `EffectCond_*` and `EffectOp_RunScript` | Every trigger row | The `condition` and `operation` symbols of the row |
| Filter table row | Each distinct `filter` | Deduplicated into `sEffectFilters[]` (`typeMask` holds the `types` bits). Index 0 matches any non-empty card |
| `sEffectRuleRows` row | `RULE` entry | One row per card: the card and its `EFFECT_RULE_*` mask. No step array, no `EffectScript` row, no registry row |

`SK_NEGATE` is accepted only in an `ON_OPP_ACTIVATE` or `TRAP_ON_OPP_SPELL` entry. `stays_on_field` is accepted with `ACTIVATE`, `TRAP_ON_ATTACK` and the `TRAP_ON_*` trap events (`TRAP_ON_MY_STANDBY` requires it).

### Two effects on one card

A card may carry **three** skeleton entries (`MAX_TRIGGER_ENTRIES_PER_CARD` in [`generate_effect_scripts.py`](../tools/generate_effect_scripts.py); PG30 raised it from two). Use the extra entries only when the card's text needs them, such as a restriction plus an effect (Tornado Wall, Morale Boost). A card with one effect keeps one entry. A `RULE` entry counts as one of the three.

Each entry has its own step array and its own registry row(s). The first entry's array is `s<CARD>Steps` and the second's is `s<CARD>_2Steps` (`steps_symbol` and `steps_symbols`). If a generated name would clash with another card's array, for example card `FOO_2` against the second entry of `FOO`, the generator stops and asks you to rename one card ID.

The generator's `check_card_entries` refuses these combinations. Each message starts with `scripts (<CARD>):`.

| Case | Message (fragment) |
|------|--------------------|
| Four trigger entries (a `RULE` entry counts) | `4 trigger entries; a card may have at most 3` |
| Two `IGNITION` or `ACTIVATE` entries | `two player-activated entries (IGNITION and IGNITION); the Effect menu would run both` |
| The same trigger twice | `two entries with trigger ON_SUMMON; each trigger may appear once per card` |
| `ON_DESTROYED` with `ON_BATTLE_DESTROYED` | `ON_DESTROYED already covers battle destruction; use one of them` |
| A plain entry and a trigger entry with the same `kind` | `both have kind SPELL; their kinds must differ` (after `a plain entry and a ACTIVATE entry`) |
| Two `RULE` entries | `two RULE entries; list all of the card's flags in one` |

Once-per-turn is per entry. `EffectOptKey` in [`effect.c`](../src_custom/effect_system/effect.c) keys a generated row by its script index, so an `opt` entry's mark does not block the card's other entry. Copies of the same card still share the marks of one entry. The marks are cleared at each turn boundary, as described in [Limitations](#limitations--bugs).

Worked example. A card with an Effect-menu draw and a passive flag. The shape is shown with `DARK_MAGICIAN` for illustration; it is not in the manifest:

```json
{
  "cardId": "DARK_MAGICIAN",
  "trigger": "IGNITION",
  "steps": [ { "op": "SK_DRAW", "who": "SELF", "count": 1 } ]
},
{
  "cardId": "DARK_MAGICIAN",
  "trigger": "RULE",
  "rules": ["CANNOT_BE_DESTROYED_BY_BATTLE"]
}
```

The generator makes one step array, `sDARK_MAGICIANSteps`, for the IGNITION. The RULE entry adds no array. The IGNITION gives one `EFFECT_KIND_ACTIVATED` row with `EFFECT_FLAG_OPT`, and `sEffectRuleRows` gets `{ DARK_MAGICIAN, EFFECT_RULE_CANNOT_BE_DESTROYED_BY_BATTLE }`. The host test `tests/host/test_effect_skeleton_two_effects.py` covers an IGNITION with a PERMANENT entry on one card.

### RULE flags

A `"trigger": "RULE"` entry gives a **monster** passive flags, or a Spell or Trap gives an activation lock (NO_TRAPS, NO_SPELLS) or a grant of zone flags to matching monsters ([Grants and global locks](#grants-and-global-locks)). It has no steps, no step array and no registry row. The generator writes one row per card into `sEffectRuleRows` in [`effect_registry.inc`](../src_custom/generated/effect_registry.inc), sorted by card value, with `EFFECT_RULE_ROW_COUNT`. The flags are the `EFFECT_RULE_*` bits declared in [`effect.h`](../include/effect.h).

Authoring format:

```json
{ "cardId": "SERVANT_OF_CATABOLISM", "trigger": "RULE", "rules": ["DIRECT_ATTACK"] }
```

The pilots are Gravekeeper's Spear Soldier (`PIERCING`) and Servant of Catabolism (`DIRECT_ATTACK`) in `tools/effect_scripts_manifest.json`. Sorcerer of Dark Magic (`NO_TRAPS_ON_YOUR_TURN`) is the third. Its flag is the Trap lock its card text describes.

A RULE entry may carry a `"while"` condition ([While conditions](#while-conditions)). The while applies to all its flags: while it does not hold, none of the entry's bits count, on any read site. A grant entry (`"grant"`) takes no while; its rows are unchanged.

The generator enforces:

- `rules` is a non-empty list of flag names with no repeats. An unknown name is refused: `unknown rule 'X'; use one of [...]`.
- Only `cardId`, `trigger`, `rules`, `grant` and `comment` are allowed. `steps`, `opt`, `show_text`, `stays_on_field`, `kind`, `meta`, `canActivate` and `afterSteps` are refused: `a RULE entry may not have 'steps'; it carries passive flags only`.
- Colors come from `tools/card_data_manifest.json`; a card missing from that file is refused. A monster takes the zone flags and NO_TRAPS / NO_SPELLS. A Spell or Trap takes NO_TRAPS / NO_SPELLS with no `grant`, or zone flags with a `grant` (`who` SELF / OPP / BOTH, `filter` with `card_kind` MONSTER). A `grant` on a monster is refused.
- One RULE entry per card. List all of the card's flags in its one `rules` array.
- `check_rule_enum` requires `include/effect.h` to declare `EFFECT_RULE_<name>` for each name and no others. A new flag therefore needs the header, the `RULE_FLAG_NAMES` tuple in the generator and its check site, in one change.

Flags, where each is checked, and what it does:

| Flag | Checked in (file, function) | What it does | Scope |
|------|-----------------------------|--------------|-------|
| `PIERCING` | `IsPiercingAttacker` in `src_custom/battle_effects/simple_piercers.c` (takes the attacker's zone), called from `ApplySimplePiercersBattleEffect` | The excess of ATK over DEF is battle damage to the opponent, and only when the defender goes to the Graveyard | Zone (`Effect_ZoneHasRule`): self, binding or grant
| `CANNOT_ATTACK` | `Duel_CanMonsterDeclareAttackWithCachedRestrictions` in `src_custom/duel_attack_restrictions.c` | Attack declaration is refused. The player's check (`Duel_CanMonsterDeclareAttack`) and the AI's attack check (`src_custom/ai_decision/ai_decision_core.c`) both reach it | Face-up |
| `EXTRA_ATTACK` | `TryUnlockUnk4MarkedExtraAttack` in `src_custom/card_passives/extra_attack_unk4.c` | After an attack, the monster is unlocked for one more attack. See the limitations below | Face-up; zone |
| `EXTRA_ATTACK_MONSTERS_ONLY` | `TryUnlockUnk4MarkedExtraAttack` in `src_custom/card_passives/extra_attack_unk4.c` | As `EXTRA_ATTACK`, but the unlock needs the opponent to control a monster (`OpponentControlsMonsterOf`). The second attack therefore has a monster to target, and no direct second attack is unlocked | Face-up; zone |
| `ATTACK_ONLY_IF_ALONE` | `Duel_CanMonsterDeclareAttackWithCachedRestrictions` in `src_custom/duel_attack_restrictions.c` (`ControllerHasOnlyThisMonsterAndEmptyHand`) | Attack declaration is refused unless the monster is the only card its controller has on the field (one monster, empty backrow) and that controller's hand is empty | Face-up; zone |
| `DIRECT_ATTACK` | `sub_8044570__Replacement` in `src_custom/code_8043EF4_hooks.c` (player) and `AiAttackDirect` in `src_custom/ai_attack_hooks.c` (AI) | A direct attack is offered even when the opponent has monsters. It is OR-ed with the empty-row test | Face-up. Two sites |
| `CANNOT_BE_DESTROYED_BY_BATTLE` | `CanMonsterBeDestroyedByBattle` (card-wide, used by the AI and the trap code) and `CanZoneBeDestroyedByBattle` (zone-aware, used by `Duel_ApplyBattleDestroyProtection`), both in `src_custom/duel_helpers.c` | The battle-destroy check returns FALSE, so `Duel_ApplyBattleDestroyProtection` clears the destroy flag | Zone in the battle; card-wide elsewhere |
| `CANNOT_CHANGE_POSITION` | `Duel_ZoneCannotChangeBattlePosition` in `src_custom/duel_helpers.c`, read in `MonsterActionMenu__Replacement` (`src_custom/monster_effect_hooks.c`) | The position-change command of the monster menu is refused | Face-up |
| `UNTARGETABLE_BY_SPELLS` | `Duel_SpellMayTargetMonsterZone` in `src_custom/duel_helpers.c` | The function returns FALSE, so a spell or trap that asks it cannot pick the monster | Face-up |
| `IMMUNE_TO_SPELLS` | `Duel_ZoneIsImmuneToSpellFrom(zone, owner)` in `src_custom/duel_helpers.c` (any owner), read by the legacy Spell checks (`ShouldBlockEffectOnZone`, `DecrementPermStage` / `DecrementTempStage` in `card_passive_hooks.c`, `Duel_SpellMayTargetMonsterZone`, the circles and Harpie's Hunting Ground), and by `EffectSkeleton_SpellSkipsZone` in `src_custom/effect_system/effect_skeleton_ops.c` (through `SlotMatches`, the delayed record too) | A Spell effect does not pick, count, stage or destroy the monster: a skeleton Spell's candidate lists skip it, and a legacy Spell's targeting check refuses it. A Trap or monster effect is not a Spell effect and is not stopped by this flag | Face-up; zone (`Effect_ZoneHasRule`) |
| `IMMUNE_TO_OPP_SPELLS` | `Duel_ZoneIsImmuneToSpellFrom(zone, owner)`, the same sites as `IMMUNE_TO_SPELLS` | As `IMMUNE_TO_SPELLS`, but only when the Spell's fixed owner is not the zone's controller. Legacy callers pass `Duel_SpellEffectOwnerFixed()` (the turn duelist, an approximation). The wrapper `Duel_ZoneIsImmuneToSpellEffects(zone)` passes no owner, so this flag never applies through it | Face-up; zone |
| `NO_TRAPS_ON_YOUR_TURN` | `Duel_IsAnyTrapActivationBlocked` and the Trap branch of `Duel_IsCardActivationBlocked` in `src_custom/duel_helpers.c`, both through `Effect_RowHasRule(ACTIVE_DUELIST_MONSTER_ROW, ...)` | While a face-up copy with the flag stands in the turn duelist's monster row, no Trap Card can be activated, by either duelist | Row: any of the five monster zones of that row (`Effect_RowHasRule`) |
| `NO_TRAPS` | `Effect_GlobalRuleLocks` in `src_custom/effect_system/effect.c`, called from `Duel_IsCardActivationBlocked` (Trap branch), `Duel_IsAnyTrapActivationBlocked`, the turn-start trap block in `duel_main_hooks.c`, `drop_off.c` and `wall_of_revealing_light.c` | While a face-up card with the flag stands on the field, no OTHER Trap Card can be activated, by either player. The card does not block itself | Global (any face-up card, either side) |
| `NO_SPELLS` | `Effect_GlobalRuleLocks` in `src_custom/effect_system/effect.c`, called from `Duel_IsCardActivationBlocked` (Spell and Ritual branch) | While a face-up card with the flag stands on the field, no Spell Card can be activated, by either player. Imperial Order is not involved (it negates Spell effects, not the lock) | Global (any face-up card, either side) |
| `NO_ATTACK_ON_SUMMON_TURN` | `Effect_GlobalRuleActive` (effect_global_rules.c), read by `Duel_RefreshAttackRestrictions` and the attack gates through `NoAttackOnSummonTurn_CanMonsterAttack` | While a face-up card with the flag stands, a monster cannot attack the turn it was Summoned (marks kept per fixed monster cell, set only while the flag is active) | Global (either side) |
| `OPP_NO_TRAPS_IN_BATTLE_PHASE` | `Effect_GlobalRuleAgainstDuelist` via `Duel_TrapsLockedInBattlePhaseFor` (duel_helpers.c), in `IsCardActivationBlockedById` and the trap windows | The opponent of the card's controller cannot activate Traps in the Battle Phase (the attack window counts as the Battle Phase) | Opponent of the controller |
| `OPP_DRAW_ONLY_IN_DRAW_PHASE` | `Effect_GlobalRuleAgainstDuelist` in `Duel_DrawCards` (duel_helpers.c) | The opponent of the card's controller draws only in a Draw Phase draw | Opponent of the controller |
| `NO_TRIBUTES` | `Effect_GlobalRuleActive` in `tribute_hooks.c`, `code_8043EF4_hooks.c`, `PayTributesFromMonsterRow`, `effect_skeleton_ops.c` (SK_TRIBUTE gate), Poseidra | No card can be Tributed while a face-up card with the flag stands. Legacy card-specific tribute costs are not covered yet | Global (either side) |
| `ONE_ATTACK_PER_BATTLE_PHASE` | `OneAttackPerTurn_CanAttack` / `OneAttackPerTurn_MarkUsed` (effect_global_rules.c) | Only one attack per turn while a face-up card with the flag stands (the attack-used flag `gOneAttackPerTurnUsed`) | Global (either side) |
| `NO_SPELL_LP_COST` | `Effect_GlobalRuleOfDuelist` (effect_global_rules.c), read by the legacy `IsSpellEconomicsActiveForActiveDuelist` and by the skeleton `cost` steps (`SpellLpCostWaived`, effect_skeleton_ops.c) | While a face-up card with the flag stands on its controller's own side, that duelist does not pay LP to activate Spell Cards (Spell Economics). Only the controller's cards count; an Imperial Order-negated Spell does not | Own side only (not the opponent) |
| `BATTLE_IMMUNE_VS_ATK_MIN` (PG12, self, param = ATK) | `ApplyBattleImmuneVsAtkMinProtection` in `src_custom/battle_damage_hooks.c` (`Effect_ZoneHasRule` on the battling zone, `Effect_CardRuleParam` for the ATK) | The monster is not destroyed by battle when the opposing battle monster's final ATK (its action-data ATK) is at least the param. Obnoxious Celtic Guardian: 1900 | Self |
| `BATTLE_IMMUNE_EQUAL_ATK` (PG12, global) | `Duel_ApplyBattleDestroyProtection` → `ApplyKishidoSpiritEqualAtkProtection` in `src_custom/duel_helpers.c`, through `Effect_GlobalRuleOfDuelist` | While a face-up card with the flag stands on a side, that side's monsters are not destroyed by a monster-vs-monster battle whose two ATKs are equal (action ids 1, 2, 3, 5). Kishido Spirit | Own side only |
| `DOUBLE_DIRECT_BATTLE_DAMAGE` (PG12, self) | `ApplyDoubleDirectBattleDamage` in `src_custom/battle_damage_hooks.c` (`Effect_ZoneHasRule` on the attacker's zone, direct attack ids 4 and 6) | The direct battle damage of the monster is applied a second time (the amount doubles). ON_BATTLE_DAMAGE and the LP loss see the doubled amount once. Piranha Army | Self |
| `BATTLE_DAMAGE_ZERO_FOR_TYPE` (PG12, global, param = TYPE_*) | `ApplyBattleDamageZeroForTypeProtection` in `src_custom/battle_damage_hooks.c`, through `Effect_GlobalRuleActive` and `Effect_GlobalRuleParamMatch` (the victim's `gCardInfo.type`) | Battle damage to the controller of a monster of the param type, from a battle involving it, is 0. The source may be a Field Spell: `Effect_GlobalRuleActive` and the param readers also read the active Field Spell through `ActiveFieldSpellRuleCard` (effect_global_rules.c). The Sanctuary in the Sky, TYPE_FAIRY | Both players |
| `BATTLE_DAMAGE_AS_EFFECT` (PG12, self) | `EffectEvent_EmitLpChange` with `EFFECT_EVENT_LP_EFFECT`, chosen in `EmitBattleDamageFor` in `src_custom/battle_damage_hooks.c` (`Effect_ZoneHasRule` on the dealer) | The battle damage the monster inflicts is effect damage: the LP loss is the same, but it goes out as ON_LP_LOSS with the effect flag (TRAP_ON_DAMAGE_TAKEN), and no ON_BATTLE_DAMAGE (no battle-damage trigger) fires. Gravekeeper's Vassal | Self |
| `SS_ONLY_ATTRIBUTE` (PG12, global, param = ATTRIBUTE_*) | `Effect_SpecialSummonBlockedByAttribute` (effect_global_rules.c), called from `Duel_CardCannotBeSpecialSummoned` and `Duel_BlocksExtraDeckSpecialSummon` in `src_custom/duel_helpers.c` (every Special Summon that asks them: `PlaceMonsterFromId` in SS mode, card-effect and Extra Deck summons) | No monster may be Special Summoned unless its attribute is the param (`Effect_GlobalRuleParamMismatch`). Barrier Statue of the Stormwinds: ATTRIBUTE_WIND | Both players |
| `ATTACK_COST_LP` (PG16, global, param = LP) | `TryPayAttackFieldCosts` (`TryPayAttackLpCost`) in `src_custom/effect_system/effect_cost_rules.c`, through `Effect_GlobalRuleParamSum` (the summed param of the sources); called from the player's attack (`code_8043EF4_hooks.c`), the AI attack (`ai_attack_hooks.c`) and the attacks resumed after a trap window (`draining_shield_hooks.c`, `call_of_the_haunted_hooks.c`) | To declare an attack, the attacker pays the summed param (500 per face-up copy). The attacker's LP must cover it, else the attack is refused. The payment does not show the effect text. Toll | Both players |
| `ATTACK_COST_MILL_OPP` (PG16, param = cards) | `TryPayAttackMillCost` in `effect_cost_rules.c`, through `Effect_GlobalRuleAgainstDuelist` (the attacker is the victim) and `Effect_GlobalRuleMaxParamAgainst` (the largest param, not summed); same call sites as `ATTACK_COST_LP`, and `AttackFieldCostsRequireCoTHResumeSkip` | To declare an attack, the attacker mills the param from the top of its Deck (the popup shows first). The attack is refused when the Deck has fewer cards. Gravekeeper's Servant: 1 | Opponent of the controller |
| `HAND_PLAY_COST_LP` (PG16, global, param = LP) | `TryPayHandPlayLpCost` and `ShouldPayHandPlayLpCostForHandToFieldCopy` in `effect_cost_rules.c`, through `Effect_GlobalRuleParamSum` and `Effect_GlobalRuleActive`; called from `ActivateSpellEffect__Body` (`spell_effect_hooks.c`, a Spell activated from the hand), the hand-to-field copy (`code_803F02C_hooks.c`) and `PlaceCursorCardOnField` (`code_8043EF4_hooks.c`, the cursor placement) | The active duelist pays the summed param (500 per face-up copy) for each card it places from its hand (Normal Summon, Set) or activates from its hand. The LP must cover it, else the play is refused. Chain Energy | Both players |
| `CANNOT_BE_ATTACKED` | `Duel_CanAttackMonsterZone` in `src_custom/duel_helpers.c`, read by the human target choice (`TryAttackWithMonster__Replacement`) and the AI's (`AiAttackMonster`, through `Duel_CanAttackMonsterZone`) | The monster is not a legal attack target. A direct attack is still allowed only when the opponent's monster row is empty (the vanilla rule), so an untargetable monster does not open one | Zone (`Effect_ZoneHasRule`): self, grant or binding |
| `MUST_BE_ATTACKED` | `Duel_GetMustBeAttackedTarget` in `src_custom/duel_helpers.c`, a forced target in `sForcedAttackRedirects` (read by `Duel_MonsterMayBeAttacked` and `Duel_ForcedAttackBlocksDirect`) | While a face-up monster with the flag stands on a duelist's field, that duelist's attacks must target it (only it is a legal target), and a direct attack is refused. The AI's decision layer drops the other attacks (`AiDecision_AttackTargetRefused`) | Zone: a binding (`SK_BIND`). Only the first such monster counts |

PG16 cost flags. `ATTACK_COST_LP` and `HAND_PLAY_COST_LP` take `"param": 500` (an LP amount, `int` 1..65535); the sources add up, so two face-up copies cost 1000 each time. `ATTACK_COST_MILL_OPP` takes `"param": 1` (cards milled from the attacker's Deck top); two copies mill the largest param once (the legacy count). The cost routines (`effect_cost_rules.c`) read these rows; they replaced the card scans that the legacy Toll, Gravekeeper's Servant and Chain Energy files held. The three Spell files keep only the activation (`EffectToll`, `EffectGravekeepersServant`, `EffectChainEnergy`). The rule readers skip an Imperial Order-negated Spell, as they do for every global flag.

PG12 params and the Field Spell source. A RULE row may carry `"param"` (the `param` column of `sEffectRuleRows`, a `u16`). Only the flags that read it take one (the PG12 three, and the PG16 cost flags below): `BATTLE_IMMUNE_VS_ATK_MIN` takes a number 1..65535 (an ATK); `BATTLE_DAMAGE_ZERO_FOR_TYPE` takes `"FAIRY"` (TYPE_FAIRY); `SS_ONLY_ATTRIBUTE` takes `"WIND"` (ATTRIBUTE_WIND). The generator refuses a `param` without such a flag, a missing param, a second param-taking flag on one card, and a param on a grant. `Effect_CardRuleParam(cardId)` reads it. The both-players readers can see the active Field Spell: `ActiveFieldSpellRuleCard` (effect_global_rules.c) maps the active custom Field Spell to its card (a `switch`; add a case when another Field Spell carries RULE flags). The PG12 self-only flags (`BATTLE_IMMUNE_VS_ATK_MIN`, `DOUBLE_DIRECT_BATTLE_DAMAGE`, `BATTLE_DAMAGE_AS_EFFECT`) take no grant and no bind.

The query functions, in [`effect.c`](../src_custom/effect_system/effect.c) (`EffectGrant_ZoneHasRule` is in [`effect_scripts.c`](../src_custom/effect_system/effect_scripts.c)):

| Function | Scope |
|----------|-------|
| `Effect_CardRules(cardId)` | The mask of a card, 0 if it has none. Binary search over `sEffectRuleRows` |
| `Effect_CardHasRule(cardId, rule)` | Card-wide. A face-down copy still counts. Does not see bindings. A RULE row with a `while` counts only while it holds, judged on the card's field zone (FALSE when the card is not on the field) |
| `Effect_ZoneHasRule(zone, rule)` | TRUE if an active binding gives the zone the rule ([Bound rules](#bound-rules)), or the zone's own face-up card has the rule (its RULE row counts only while its `while` holds, [While conditions](#while-conditions)), or a face-up grant covers it ([Grants and global locks](#grants-and-global-locks)). Otherwise FALSE for NULL, empty and face-down zones, and for zones that are not face-up for effects |
| `Effect_GlobalRuleLocks(rule, exceptCardId)` | TRUE if a face-up card other than `exceptCardId` on either side has the rule (`NO_TRAPS`, `NO_SPELLS`), and its `while` holds for that zone |
| `Effect_RowHasRule(turnRow, rule)` | TRUE if `Effect_ZoneHasRule` holds for any of the five monster zones of `gTurnZones[turnRow]` |

Every zone flag is read through `Effect_ZoneHasRule` (`NO_TRAPS_ON_YOUR_TURN` through `Effect_RowHasRule`), so a bound target or a grant reaches it. `CANNOT_BE_DESTROYED_BY_BATTLE` keeps its card-wide `CanMonsterBeDestroyedByBattle` for the AI and the trap code. A face-down monster has no zone flag unless it is a bound target. `PIERCING` reads the attacker's zone in the battle, and only the card-wide `Effect_CardHasRule` when no zone is known.

#### Bound rules

`SK_BIND` (see [Target binding](#target-binding)) gives its target the zone flags it names (`rules`: any zone flag, not NO_TRAPS or NO_SPELLS) in a binding, not on the card. Those bits count in `Effect_ZoneHasRule` only, so the attack check (`Duel_CanMonsterDeclareAttackWithCachedRestrictions`), the position check, the battle-destroy protection and the piercing check see them. `Effect_CardHasRule` does not, so the card-wide sites never do. A bound target that is face-down still has them.


#### Grants and global locks

A Spell or Trap row with `"grant": {"who": ..., "filter": {...}}` (the RULE entry's `rules` are the granted flags) gives those flags to the **face-up monsters** that the filter matches. `who` is relative to the controller of the granting card. The grant is in force while the granting card is face-up on the field, in either backrow, and is not negated (an Imperial Order negates a Spell grant; a Trap grant is not negated). The rows are generated into `sEffectGrantRows` (in `effect_scripts_table.inc`, after the filter table), and `EffectGrant_ZoneHasRule` walks only those rows, so the cost stays small. The grant card has no self row in `sEffectRuleRows`.

A `NO_TRAPS` or `NO_SPELLS` row on a card (any kind) is a global lock. While the card is face-up on the field, no other Trap (or Spell) can be activated by either player. The card does not block itself. The Spell check covers Spell and Ritual cards, as the old Spell Canceller did. Imperial Order does not change it.

`ATTACK_ONLY_IF_ALONE` (a monster flag) is checked at attack declaration: the monster may attack only when it is the only monster of its controller, that side's backrow is empty and the controller's hand is empty. `EXTRA_ATTACK_MONSTERS_ONLY` is an `EXTRA_ATTACK` whose second attack is unlocked only while the opponent controls a monster, so the second attack never goes direct.

Pilots: Gravity Bind (grant, CANNOT_ATTACK, Level 4+ both sides), Dragon's Rage (grant, PIERCING, Dragons you control), Royal Decree (NO_TRAPS), Spell Canceller (NO_SPELLS), Ultimate Obedient Fiend (ATTACK_ONLY_IF_ALONE), Tyrant Dragon (EXTRA_ATTACK_MONSTERS_ONLY), and Twin Swords of Flashing Light - Tryce (an ACTIVATE bind of EXTRA_ATTACK). Magician's Valkyria is a **monster** grant (CANNOT_BE_ATTACKED to its other face-up Spellcasters, `exclude_self`): a monster's RULE entry may carry a `grant` with zone flags only. The face-up copies of the granting card on either monster row are its sources; each copy skips itself when the filter has `exclude_self` (`MonsterGrantCovers`, `effect_scripts.c`). Gravity Bind's flip in response to a Level 4+ attack and Royal Decree's chain activation stay in C.

Limitations, as the code stands:

- **Self-only, except bound rules and grants.** A flag applies to the card that carries it, always, and has no condition (field, level, attribute, board). A grant has a filter and a source, and a binding a target. `NO_TRAPS_ON_YOUR_TURN` is conditional only through its face-up test. A rule that locks a chosen monster is a binding, not a flag: see [Target binding](#target-binding).
- **Only the listed sites read a flag.** A new path that does not call the query ignores the flag. `DIRECT_ATTACK` is read in two places, so both have to change if the rule changes.
- **`UNTARGETABLE_BY_SPELLS`** covers only the spells and traps that call `Duel_SpellMayTargetMonsterZone`: 53 effect files in `src_custom/spell_effects/` and `src_custom/trap_effects/`, and one check in `code_8043EF4_hooks.c`. Vanilla spell code and the AI's spell target choice (`src_custom/ai_spell_targets.c`, `src_custom/ai_decision/`) do not call it.
- **`IMMUNE_TO_SPELLS` / `IMMUNE_TO_OPP_SPELLS`** cover Spell effects only (a Spell card's rows, of any kind). Legacy Spell code knows the Spell's owner only through `Duel_SpellEffectOwnerFixed()`, which is the turn duelist: a Spell activated by the other duelist would be judged by the wrong side. A Spell's skeleton run passes its controller exactly. A legacy Spell's destroy of an immune monster returns DUEL_ACTION_BLOCKED at the top of `Duel_DestroyZone` (no ON_DESTROY / ON_LEAVE_FIELD). The destroy-all path (`Duel_DestroyAllMonstersMatching`: Dark Hole, Raigeki) reaches `ClearZoneAndSendMonToGraveyard`, where `ShouldBlockEffectOnZone` refuses it. `ClearZoneAndSendMonToGraveyard2` has no such guard (a pre-existing gap for every immune monster).
- **`CANNOT_CHANGE_POSITION`** is read only by the position command in `MonsterActionMenu__Replacement`. No AI code calls `Duel_ZoneCannotChangeBattlePosition`.
- **`CANNOT_BE_DESTROYED_BY_BATTLE`** is a battle check. Destruction by an effect (`Duel_DestroyZone`) does not read it. The Meteorain and Dragon's Rage traps also call the battle predicate.
- **Not negated.** Skill Drain (`TryActivateSkillDrainAndNegateCardId`) and Imperial Order act on activations, and no RULE check site calls either of them. A monster keeps its RULE flags under both.
- **`EXTRA_ATTACK` shares a bit with once-per-turn effects.** The unlock uses the card's `effectUsedThisTurn` bit as its mark. It is skipped when that bit is already set, so a once-per-turn effect used earlier in the same turn blocks the second attack. The unlock sets the bit too, so for a card whose usage is `EFFECT_USAGE_ONCE_PER_TURN` its effect reads as used for the rest of the turn (`CanUseMonsterEffect` and `MarkMonsterEffectUsed` in `src_custom/monster_effect_usage.c`). The bit is cleared for the duelist whose turn starts (`UnlockCardsInRow__Replacement` in `src_custom/code_803F02C_hooks.c`, called after `SwitchTurn` in `src/duel/duel_main.c`). The Dark Door blocks the unlock.

### Skeleton ops

`who` is `SELF`, `OPP` or `BOTH`, relative to the **controller** of the owning card (see "Controller" below). `BOTH` runs the controller first, then the opponent. A count applies to each duelist of `who`, not to the total.

| Op | JSON keys | Behaviour | Target order |
|----|-----------|-----------|--------------|
| `SK_DRAW` | `who`, `count` (an integer, or `"PRIOR"`, see below) or `to_hand_size` (exactly one) | Draw `count` for each duelist of `who`. `count` cannot be `ALL`. `"count": "PRIOR"` (PG13, after a card-acting step in the same entry; the generator refuses it first) draws the cards that latest card-acting step moved (PG20: with who `BOTH` each duelist draws the number of its own cards that step moved, see [PRIOR COUNT](#prior-count)) (`EffectPriorCount.count`, [PRIOR COUNT](#prior-count)); nothing moved, nothing drawn (`NO_TARGET`). `to_hand_size` (1..20): draw until the duelist's hand holds that many cards (none when it holds that many or more; a full hand stops it) | Per duelist |
| `SK_CHANGE_LP` | `who` (`SELF`, `OPP`, `BOTH`, `EVENT_CONTROLLER` in ON_ANY_SPELL / TRAP_ON_ANY_SPELL, or `EVENT_OWNER` in TRAP_ON_CARD_SENT_TO_GY), `amount` | Change LP by `amount` (non-zero, −32768..32767). `EVENT_CONTROLLER` is the event's duelist ([Event payload](#event-payload-for-steps)). `"amount": "HALF"` (who `SELF` only, a cost): lose half the current LP, rounded down (`EFFECT_LP_HALF`). `"amount": {"from": "LAST_CARD", "stat": "ATK" \| "DEF" \| "LEVEL", "sign": -1 \| 1, "div": 1 \| 2, "mul": 1..1000}` (`div` and `mul` default to 1): sign × stat × mul ÷ div of the run's [LAST CARD](#last-card). No last card, or a non-monster for ATK / DEF / LEVEL, gives 0 and the step returns `NO_TARGET`. Its gate always passes. `"amount": {"from": "ATTACKER", "stat": "ATK", "sign": -1 \| 1}` (TRAP_ON_ATTACK only, as `"target": "ATTACKER"`): sign × the attacker's current final ATK (`Duel_GetZoneFinalAtk`), read when the step runs; no attacker, or a zero ATK, gives 0 and `NO_TARGET`. Its gate always passes. `"cost": true` (PG9, a Spell Card's ACTIVATE entry only, who `SELF`, a negative amount or `HALF`) marks the activation cost of a Spell (see "Spell LP costs" below the SK_* table). PG31: `"amount": {"from": "THIS_COUNTER", "sign": -1 \| 1, "mul": 1..1000}` (SPELL_IGNITION only): sign × mul × the owning Spell's counter (its permStage); a zero counter is NO_TARGET | Per duelist |
| `SK_MILL` | `who`, `count` | Mill `count` from the top of the deck. `count` cannot be `ALL` | Per duelist |
| `SK_DISCARD` | `who`, `count`, `pick`, `picker`, `exact`, `all` (PG20), `filter` (with `all` only) | Discard `count` at random from hand. `"all": true` (PG20, Card Destruction and Royal Tribute; exclusive with `count`, `pick`, `picker` and `exact`): discards every hand card of `who` that matches `filter` (no filter: all), and notes each one for PRIOR COUNT per duelist. Nothing matching is `NO_TARGET`; the gate passes. `count` cannot be `ALL`. `"pick": true` (who `SELF`, count 1): the human chooses the card from the hand row (a cost; a cancel on an IGNITION aborts). `"pick": true` on who `OPP` (count 1) needs `"picker"`: `SELF` (the controller chooses a card of the opponent's hand, see [Opponent-hand picks](#pick-rules)) or `OPP` (the opponent chooses from its own hand). Otherwise the automatic choice in [Pick rules](#pick-rules) | Per duelist (pick: the controller, or the opponent with `picker` OPP; `all`: each duelist of `who`, in order) |
| `SK_TRIBUTE` | `filter`, `pick`, `count`, `note_last` (PG26: `true`, the monster is LAST CARD with its final ATK / DEF) | Send monsters the controller controls to its GY (a cost; not a destroy). `count` (1..5, default 1) monsters, one after another. Gods are skipped. `pick`: the cursor asks for each one; else each is the lowest final ATK match (ties: lowest column). The target gate needs at least `count` matching monsters: with fewer the activation is refused and nothing is sent. A cancelled or blocked pick stops the step, and the monsters already sent stay sent | n/a (one monster per count) |
| `SK_SEND_SELF_TO_GY` | none | Send the owning card (`run->source`) from the field to its controller's GY, with no ON_DESTROY (the send helper of `ClearZoneAndSendMonToGraveyard`). Gate: the owning card is on the field | n/a |
| `SK_REQUIRE` | `who` (`SELF` / `OPP`; needed by the keys marked †; `BOTH` only with `card_on_field` alone), `lp_min`, `lp_max`, `opp_lp_min`, `opp_hand_min` (the opponent's hand, no `who`), `hand_min`†, `hand_max`†, `gy_min`†, `card_on_field`† (a card constant), `cost` (PG9, with `lp_min` only: the LP minimum of the Spell cost right after it), `lp_behind_by` (PG26: N, the controller's LP is below the opponent's by at least N), `hand_no_opp_owned` (PG26: `true`, no card in the controller's hand is owned by the opponent), `both_gy_min` (PG31: N, the controller's and the opponent's Graveyards each hold N cards; a0 SELF, no `who`) | Gate only, nothing at resolve. `lp_min` / `lp_max` read the controller's LP, `opp_lp_min` the opponent's. The other keys count that duelist's hand, graveyard, or face-up copies on its field. `card_on_field` with `who` `BOTH` passes when a face-up copy is on either duelist's field (the controller's or the opponent's; `EFFECT_WHO_BOTH` in a0). `BOTH` with a count key (`hand_min`, `hand_max`, `gy_min`) is refused: a count is for one duelist. Each key is one C step; the gate AND-s them. Only in ACTIVATE, IGNITION, TRAP_ON_ATTACK, TRAP_ON_* entries and the gated monster and Standby triggers ([Target gate](#target-gate)) | n/a |
| `SK_DESTROY` | `who`, `zone` (`MONSTERS`, `SPELL_TRAP`, `FIELD`), `count`, `filter`, `pick` | Destroy up to `count` matching zones per duelist. Gods are skipped | Monsters by final ATK, highest first (lower column on ties). Then spell/trap by lowest column. `FIELD` lists monsters, then spell/trap |
| `SK_RETURN_TO_HAND` | `who`, `zone` (`MONSTERS` default, `SPELL_TRAP`), `count`, `filter`, `pick` | Return up to `count` matching cards of the zone to hand (a face-up or Set Spell or Trap goes to its owner's hand). Gods are skipped | Monsters: as the monster order above. Spell/Trap: lowest column. `count` is per duelist; with `pick` it is one card, so a `pick` step is one choice (Tornado Bird has two) |
| `SK_RETURN_TO_DECK` | `who`, `zone` (`HAND`, or `MONSTERS` for PG26: one monster to the top of its owner's Deck, with `pick` and `filter` (`owned_by_self`)), `count` or `"all": true` (exactly one), `filter`, `pick`, `picker` | `"all": true` (PG13, Reload) returns every card of `who`'s hand (no `filter`, no `pick`; a count ALL is refused). Its gate needs no card in hand, as the legacy card (an empty hand only shows its text), and an empty hand is `NO_TARGET` at resolve. The moved count is the PRIOR COUNT for a later `SK_DRAW` `"count": "PRIOR"`. Put up to `count` matching cards of who's hand on the top of that duelist's Deck, then shuffle the undrawn part (`PutCardOnTopOfDeck`; the Deck keeps its size). Gods are skipped. `"pick": true` (who `OPP`, count 1, no `filter`, `picker` `SELF` or `OPP` as `SK_DISCARD`) chooses the one card; see [Opponent-hand picks](#pick-rules). Without pick: automatic, no reveal | Automatic: the first matching card by column. Gate: a matching card in the hand (`all`: always) |
| `SK_BANISH` | `who`, `zone` (`MONSTERS`, `SPELL_TRAP`, `FIELD`, `GRAVEYARD`, or `HAND` (PG26, Card of Sanctity: no pick)), `count`, `filter`, `pick` | Banish up to `count` matching cards. Gods are skipped. `GRAVEYARD` is blocked by Necrovalley (stops the script) | Field: as `SK_DESTROY`. GY: newest entry first |
| `SK_SEARCH` | `count`, `filter`, `lock_name` (`true` only) | Add up to `count` matching cards from the controller's deck to hand | Deck from the top. Automatic, no menu. `lock_name` locks the added card's name for the controller until the turn ends (a1 `EFFECT_STEP_LOCK_NAME`, `effect_name_lock.c`). PG18: the lock is set before the card moves, so the card's own trigger on being added (Watapon) is refused; a search that fails puts the earlier lock back, and a search that adds nothing locks nothing |
| `SK_ADD_FROM_GY` | `count`, `filter`, `pick`, `exact` | Add up to `count` matching cards from the controller's GY to hand. Blocked by Necrovalley. Needs a free hand slot. `"pick": true` (PG18, Salvage; count 1..5): the player picks each card from the Graveyard menu; the AI takes the first matches. `"exact": true` (PG18): all-or-nothing, the gate needs `count` matches and `count` empty hand slots, and nothing moves unless all are chosen (the cards are chosen first, then moved from the top index down) | GY newest entry first. Automatic without `pick` |
| `SK_SPECIAL_SUMMON` | `from` (`HAND`, `DECK`, `GRAVEYARD`, or a list of 2 or 3 of them with no repeats, e.g. `["HAND", "DECK", "GRAVEYARD"]`), `from_who` (`SELF` default, `OPP`), `to_who` (`SELF` default, `OPP`), `position` (`ATTACK` default, `DEFENSE`, `FACE_DOWN_DEFENSE`), `count`, `filter`, `pick` (PG25: `from` `HAND` and count 1 only; the controller picks the hand card on the hand row, the AI takes the first match) | Special Summon up to `count` summonable monsters from `from_who`'s hand, Deck or GY to `to_who`'s monster row, in the given `position`: `ATTACK` is Attack Position, `DEFENSE` is face-up Defense Position, `FACE_DOWN_DEFENSE` is a Set (face-down Defense Position). All three are special summons: the same special-summon locks apply, and each is marked as special summoned. A face-down one fires no face-up summon triggers (the skeleton ON_SUMMON needs a face-up monster). Blocked by El Shaddoll Anoyatyllis (hand, GY) and Necrovalley / Gravekeeper's Inscription (GY). The gate checks the `from_who` pile and the `to_who` row's empty zones. A `from` list (multi-zone) tries the zones in the fixed order HAND, DECK, GRAVEYARD on each pass and takes the first zone with a matching card; a zone whose own gate blocks is skipped, and the step is BLOCKED only when every listed zone is blocked. The target gate counts a listed zone that is open and has a match. A single zone keeps its old gate exactly (no block check in the target gate). The player does not choose the zone. In C a1 is `EFFECT_ZONE_MULTI_FLAG` | the zone mask (`EFFECT_ZONE_MULTI_HAND` 0x01, `_DECK` 0x02, `_GRAVEYARD` 0x04), or the plain zone enum for a single zone (`include/effect_skeleton.h`). In C the step's `s0` is `from_who` in the low byte and the position in the high byte (`EFFECT_SUMMON_POS_SHIFT`, `include/effect_skeleton.h`); the generator packs it, so entries never write it by hand | Hand: lowest column. Deck: from the top. GY: newest first. Automatic, no menu: with several matches the first one is taken (see the pick-menu item in the checklist below) |
| `SK_SPECIAL_SUMMON` with `event_card` | `from` (`GRAVEYARD`), `from_who` (`OPP`), `to_who`, `position`, `event_card` (`true`) | Special Summon the monster the `ON_BATTLE_DESTROYS` event names (the battle loser, `run->eventParam`) from its owner's Graveyard, to `to_who`'s monster row in `position` (PG7: Ghost Knight of Jackal and Goyo Guardian, both `DEFENSE`). One summon, no count and no filter: the generator refuses `count`, `filter`, any other trigger, any other `from` or `from_who`, and `event_card` on another op. Timing: `ON_BATTLE_DESTROYS` is emitted in `battle_damage_hooks.c` after `ClearZoneAndSendMonToGraveyard2` of the loser, so the loser is already the newest Graveyard entry when the row runs. The gate takes it only when it is the TOP entry of the owner's Graveyard (`EventCardGraveyardIndex`, `effect_skeleton_ops.c`): a card that did not reach the Graveyard is not taken, and an older copy lower down is never taken. The count slot holds the marker `EFFECT_COUNT_EVENT_CARD` (0, `include/effect_skeleton.h`; a real count is 1..254 or ALL). Blocked by El Shaddoll Anoyatyllis, Necrovalley and Gravekeeper's Inscription as the other summons from the Graveyard. The summon is not a pick: the one card is taken | Only the top entry of the loser's Graveyard, and only when a monster zone is free in `to_who`'s row. A failed summon puts the card back on top |
| `SK_SPECIAL_SUMMON` with `remembered` (PG28) | `from` (`GRAVEYARD`), `from_who` (`OPP`), `remembered` (`true`), no `count` / `filter` / `pick` / `event_card`; `ON_END_OF_BATTLE_PHASE` only | Special Summons the card the controller's Vampire Baby remembered (`EFFECT_COUNT_REMEMBERED_KILL`, a2 `0xFD`), from the last matching entry of the other duelist's Graveyard. The memory is forgotten when the summon goes through | `SummonStepHasTarget` (the entry is in the Graveyard and a zone is free) |
| `SK_STAGE` | `who`, `mode` (`PERM`, `TEMP`, `SELF_PERM`, `SELF_TEMP`, `TURN`, `SELF_TURN`), `count`, `amount`, `filter`, `pick`, `include_face_down` | `PERM`/`TEMP`/`TURN`: change stages on up to `count` monsters per duelist. Face-up for effects only, unless `include_face_down: true` (then face-down monsters too; not with `pick`, and not on `SELF_*` modes). `SELF_*`: change stages on the owning card only (`who` and `count` are not used). `TURN` / `SELF_TURN` are stages that last until the End Phase ([Turn stages](#turn-stages-until-the-end-phase)). `amount` non-zero, or `"PER_PRIOR_COUNT"` (the stages are the cards the run's latest card-acting step moved, see [PRIOR COUNT](#prior-count); never the first step). Refreshes the stat overlays once after a change | Monsters by final ATK. With `pick`: [Pick rules](#pick-rules) |
| `SK_STAGE_PER_COUNT` | `who`, `zone` (`MONSTERS`, `SPELL_TRAP`, `FIELD`, `HAND`, `GRAVEYARD`), `amount`, `filter` | Give the owning card temp stages: `amount` × number of matching cards in `zone` (counted for `who`) | n/a (counting only) |
| `SK_CHANGE_LP_PER_COUNT` | `who` (`SELF` or `OPP`, whose LP changes), `count_who` (`SELF`, `OPP` or `BOTH`, whose cards are counted), `zone` (`MONSTERS`, `SPELL_TRAP`, `FIELD`, `HAND`, `GRAVEYARD`), `each` (non-zero, −32768..32767: LP per counted card, signed), `filter` | Change the LP of `who` by `each` × the number of cards in `zone` that match `filter`, counted over the duelists of `count_who` (`ChangeLpPerCount`, `effect_skeleton_ops.c`). Zero counted is `NO_TARGET`. Gate: the row fires only with at least one counted card (see [Activate gate](#activate-gate)) | Per duelist of `who` (one) |
| `SK_FUSION_SUMMON` | `from` (a non-empty list of `HAND`, `FIELD`, `GRAVEYARD`, no repeats), `materials` (`SEND` default, or `BANISH`), `filter` (on the Fusion result: `card_kind` `ANY` or `MONSTER`, and the non-zone keys; see [Fusion Summon](#fusion-summon)) | The activator Fusion Summons one Fusion Monster from the materials in `from`: the materials are sent to the GY (`SEND`, as Polymerization) or banished (`BANISH`, as Miracle Fusion), and the Spell is used up. Only in an `ACTIVATE` entry with `"kind": "SPELL"` and no `stays_on_field` (`ExecuteFusionRecipe`, `effect_skeleton_fusion.c`). Gate: a feasible recipe exists and the monster row has a free zone ([Activate gate](#activate-gate)) | The player picks the recipe in the Fusion pick list; the AI takes the highest-ATK one ([Fusion Summon](#fusion-summon)) |
| `SK_EQUIP` | `who` (`SELF` default, `OPP` or `BOTH`), `filter` (on the monster; `card_kind` `MONSTER` only), `pick` (default true), `amount` (0..5 stages, default 0; 1 stage = 500 ATK and 500 DEF), `rules` (zone flags of the [RULE flags](#rule-flags) table, as `SK_BIND`: non-empty, no repeats), `stat_row` (`true`: the stats come from the card's PERMANENT `SK_STAT_DELTA` `equipped` row; needs that row on the same card). At least one of `amount` above 0, `rules` or `stat_row` | Equips the picked face-up monster of `who` (not a god, and one that `Duel_SpellMayTargetMonsterZone` allows): the link and the stages, then the Spell turns face-up. Only as the one step of an ACTIVATE SPELL entry with `stays_on_field: true` ([Equip Spells](#equip-spells)). A cancelled or empty pick destroys the Spell | Cursor for the player, first match for the AI (as `SK_BIND`) |
| `SK_SKIP_DRAW_PHASE` | `who` (`SELF` or `OPP`, required; `BOTH` is refused), `count` (1..3, default 1) | Adds `count` to the Draw Phase skip counter of that duelist (`EffectSkipDraw_Add`, `effect_skip_draw.c`, `gEffectSkipDrawCount` in EWRAM). The next Draw Phases of that duelist are skipped one each (the Draw Phase hook consumes one per skipped phase, after Yata Garasu and before Yowie); a Draw Phase already passed is not affected. The counter is capped at 3. No target, no filter, no pick: the gate always passes. Not written during the AI batch simulation (`gAiSimInBatch`), so a simulated action leaves no skip behind | n/a |
| `SK_TAKE_CONTROL` | `who` (`OPP`, the only side; default `OPP`), `count` (`1` or `ALL`, default 1), `pick` (count 1 only), `filter` (on the monster), `until` (`PERMANENT` default, or `END_OF_TURN`), `direct_attack` (PG25, `true` with `until` `END_OF_TURN` only: the taken monster may attack the opponent directly this turn) | Takes control of the face-up monsters of `who` that the filter matches, into the controller's monster row (`Duel_TakeControlZone`, `duel_helpers.c`), in ATK order, up to `count`, and stops when that row is full. Gods and `IsImmuneToControlSwitch` monsters are no target (`SK_FLAG_CONTROL_SWITCHABLE`). `pick` (count 1): the cursor, else the first target. `END_OF_TURN`: each taken monster is recorded in a return slot and goes back to the side it came from at the End Phase ([Control change](#control-change)). Not in a `PERMANENT` entry (it would take on every scan) | Gate: a target exists, and the controller's monster row has a free zone (a zone an earlier `SK_SEND_SELF_TO_GY` freed counts), and for `END_OF_TURN` a free return slot. Pick: the cursor, else the automatic order |
| `SK_SWAP_CONTROL` | `mine` (`SELF`, the owning card, or `PICK`, a face-up monster of the controller the human picks; `PICK` needs `pick`, required), `pick` (the cursor picks the opponent's monster), `filter` (on that monster) | Swaps control of the controller's monster with one monster of the other duelist (`Duel_SwapControlZones`, then the same control-switch notifications as Creature Swap). Gods and `IsImmuneToControlSwitch` monsters are no target on either side (the printed Invader of the Throne and Creature Swap do not ask for face-up). Not in a `PERMANENT` entry | Gate: one switchable monster on each side (for `SELF`, the owning card stands in the controller's monster row). Pick: the cursor for each choice the human makes, else the automatic order |
| `SK_BANISH_SELF_FROM_GY` | none | Cost of a `GY_IGNITION` entry only (the first step, at most one): banish the owning card from its own Graveyard (`Duel_BanishGraveyardAtFixed`) at the position the guard found. Refused under Necrovalley or Gravekeeper's Inscription. Under the AI batch simulation it counts as done without moving | Gate: the owner is still at that Graveyard index and no banish is blocked. [Graveyard ignition](#graveyard-ignition) |
| `SK_DISCARD_SELF` | none | Cost of a `HAND_IGNITION` entry only (the first step, at most one): the owning card goes from the hand to the Graveyard through the discard path (`EFFECT_EVENT_SENT_BY_EFFECT`, `ClearZoneAndSendMonToGraveyard`), and is noted as LAST CARD. Refused in any other entry. Under the AI batch simulation it counts as done without moving | Gate: the owner is still in the controller's hand (`run->source`). [Hand ignition](#hand-ignition) |
| `SK_END_BATTLE_PHASE` | none | PG18 (Negate Attack): ends the Battle Phase of the turn duelist for the rest of the turn. No attack declaration by that duelist is allowed after it, for the player and the AI ([Battle Phase end and countdown](#battle-phase-end-and-countdown)). Gate always passes | n/a |
| `SK_WIN_COUNTDOWN` | `turns` (1..255) | PG18 (Final Countdown): records a countdown of `turns` for the controller, who wins when it ends (the other duelist loses). Only in an ACTIVATE SPELL entry. A full table (4 slots) refuses it with no zone ([Battle Phase end and countdown](#battle-phase-end-and-countdown)) | n/a |
| `SK_SET_FROM_HAND` | `filter` (on the hand card; required) | PG20 (Dust Tornado): the controller may Set one hand card matching `filter` face-down in the first empty Spell & Trap zone. Only in an `ACTIVATE` entry (Spell or manual Trap). The human picks the card on the hand row, and a cancel declines (`NO_TARGET`, the rest of the entry runs); the AI sets the first match by column. The zone check is `FirstEmptyZoneInRow`, so a full row (the Trap itself still in its zone while it resolves) offers no Set | Gate: none (optional). [Hand blocks](#pg20-hand-and-deck-blocks) |
| `SK_HAND_EXCHANGE` | none | PG20 (Exchange): both hands are revealed. The human takes one card of the AI's hand (the revealed-hand pick, no cancel); the AI takes its highest-ATK monster of the human's hand (`AiPickFromCandidates`, else the first card). Both move at once into the slots they leave; the card the human gets is face-down, the AI's is face-up (the legacy rule). No UI in an AI simulation | Gate: both hands hold a card. [Hand blocks](#pg20-hand-and-deck-blocks) |
| `SK_DECK_SELECT_OPP_PICK` | `count` (exactly 5) | PG20 (Painful Choice): the controller selects 5 undrawn Deck cards (the Deck menu; the AI takes its highest-ATK monsters, else the first cards); the opponent keeps one (the Deck menu for a human opponent; the AI keeps its lowest-ATK monster, else the first). The kept card goes to the controller's hand, the other four to its Graveyard. A cancelled menu takes the top cards. The menu code is the legacy Painful Choice's, moved to `effect_skeleton_deck_pick.c` | Gate: 5 undrawn Deck cards and a free hand slot. [Hand blocks](#pg20-hand-and-deck-blocks) |
| `SK_STAT_COPY` | `mode` (required: `SWAP_ORIGINAL_ATK_DEF`, `SWAP_ORIGINAL_ATK_PICKED`, `HALVE_AND_GIVE` or `TO_SELF`), `who` (`SWAP_ORIGINAL_ATK_DEF` only: `SELF`, `OPP` or `BOTH`, default `BOTH`; the other modes take no `who`), `filter` (the monsters the mode matches, or the first pick) | Copies or swaps the original ATK / DEF (the card data, `gCardData_NEW`) of monsters. `SWAP_ORIGINAL_ATK_DEF`: every face-up matching monster gets UNTIL_EOT changes that make its ATK its original DEF and its DEF its original ATK. `SWAP_ORIGINAL_ATK_PICKED`: pick one of your face-up monsters that matches `filter`, then one face-up opposing monster; their original ATKs switch (UNTIL_EOT). `HALVE_AND_GIVE`: pick two distinct face-up monsters (either side, `filter` on both); the first loses floor(current ATK / 2) and the second gains that amount (UNTIL_EOT). The first pick is the halved one (the activator orders the picks). `TO_SELF` (`ON_SUMMON` only): pick one face-up opposing monster; the source monster's ATK and DEF become its originals (LASTING: it stays until the monster leaves its cell). The picks are the human's cursor and the AI's automatic choice; a pick needs a candidate, which is the gate. Layout: `effect_skeleton.h` (SK_STAT_COPY). Source: `effect_skeleton_ops.c` (StatCopyOp). | A candidate for every pick of the mode (for `TO_SELF`, the source face-up on the field too) | The picked monsters, or the matched monsters of `who` |
| `SK_EXTRA_NORMAL_SUMMON` | none | PG13 (Double Summon): grants the controller one extra Normal Summon or Set this turn, through the same state as the legacy Double Summon (`EnableDoubleSummonForTurn`, `code_803F02C_hooks.c`; the summon-count unlock is in `LockMonsterCardsInRow`). Nothing is changed by the gate, which always passes. Appended after SK_STAT_COPY | n/a |
| `SK_STAT_DELTA` | `stat` (`ATK`, `DEF` or `BOTH`), `amount` (signed, non-zero, −5000..5000), `mode` (`SCAN`, `LASTING` or `UNTIL_EOT`; `UNTIL_EOT` is one-shot like `LASTING` but ends at the End Phase, `EffectStatDelta_ClearEot`, and is refused in a PERMANENT entry), `who` (`SELF`, `OPP` or `BOTH`, default `SELF`) and `filter` (the monsters changed), or `this_card` (`true`: the source monster only, no `who` or `filter`), and `per` (`{who, zone}` with optional `face_up_only`, SCAN only: multiply `amount` by that count), `per_level` (`true`, SCAN only, exclusive with `per` and `this_card`: multiply by each matched monster's own card-data Level), `equipped` (`true`, SCAN only, no `who` / `filter` / `this_card`: the monster the Equip link of the source names; a face-down target gets nothing) | Adds `amount` to the ATK and/or DEF of face-up monsters. `SCAN` (a PERMANENT entry only) is rebuilt by every permanent scan into `gEffectScanAtkDelta` / `gEffectScanDefDelta`, so it ends when the source stops scanning or leaves. `LASTING` (any other entry) is one-shot: ATK goes to `gEffectAtkScaleDelta` (`EffectAtkScale_AddDelta`), DEF to `gEffectLastingDefDelta`; both end when the monster leaves its cell (`ClearZone`). The stat overlays add them (`ApplyEffectStatDeltasToCardInfo`, `card_hooks.c`), floored at 0 and clamped. Layout: `effect_skeleton.h` (SK_STAT_DELTA). Source: `effect_skeleton_ops.c` (StatDeltaOp), `effect_stat_delta.c`. | SCAN: a SCAN step always passes. LASTING: a face-up monster of `who` matching `filter`, or the source face-up on the field with `this_card` | Monsters of `who`, in the order of the other monster steps (or the source) |
| `SK_DESTROY_AT_END_PHASE` | `who`, `filter` | Records the monsters of `who` that match `filter` for a destroy at the End Phase. Monster zones only; no `count`, `zone` or `pick`. Never refuses the activation | n/a (records) |
| `SK_ADD_COUNTER` | `count` (1..254, `ALL` refused), `max` (0..127, 0 = no cap), `stages` (0..127) | Adds `count` Spell Counters to the owning card, up to `max`. Gives `stages` perm stages per counter actually added. Monster zones only | n/a (owner only) |
| `SK_REMOVE_COUNTER` | `count` (1..254, `ALL` refused), `stages` (0..127) | Removes `count` Spell Counters from the owning card and takes back `stages` perm stages per counter removed. `NO_TARGET`, and nothing removed, if it holds fewer than `count` | Gate: refused in the Effect menu with fewer than `count` counters |
| `SK_BIND` | `target` (PG25: `LAST_CARD`, with `rules` and `until` `END_OF_TURN` only: binds the monster the run last Special Summoned, EffectLastCard.zone, `EFFECT_BIND_LAST_CARD`; the gate passes and the summon decides), `who`, `filter`, `pick`, `rules` (any zone flag of the [RULE flags](#rule-flags) table; non-empty, no repeats), `destroy_self_when_target_leaves`, `until` (`END_OF_TURN` only) | Binds one monster of `who` to the owning card. Only in an ACTIVATE SPELL entry with `stays_on_field: true`, or an entry whose binds all have `until: END_OF_TURN` (a `TRAP_ON_ATTACK` Trap, or, PG18, an ACTIVATE SPELL without `stays_on_field`: the binding then outlives the card, and it ends at the turn boundary, `EffectBind_OnTurnBoundary`). The bound monster is noted as LAST CARD when the bind is recorded (PG18, so a later `SK_CHANGE_LP` can use its original ATK) | Pick with the cursor, else the first match ([Target binding](#target-binding)) |
| `SK_CHANGE_POSITION` | `who`, `count` (N or `ALL`), `position` (`ATTACK`, `DEFENSE`, `TOGGLE`, `FACE_DOWN_DEFENSE`, `FACE_UP_ATTACK`, `FACE_UP_DEFENSE`), `filter`, `pick` | Changes the battle position of field monsters of `who` (gods skipped). `ATTACK` / `DEFENSE` / `TOGGLE` take face-up monsters (a monster already in the asked position is not a target, `TOGGLE` takes all); they set it face-up and notify the field (`Duel_SetMonsterBattlePosition`). `FACE_DOWN_DEFENSE` takes face-up monsters and sets each one face-down in Defense Position, as a Set (`isDefending` TRUE, `FlipCardFaceDown`, then `Duel_NotifyMonsterZoneChanged`; no event, the lock and the effect-used marks stay). `FACE_UP_ATTACK` and `FACE_UP_DEFENSE` take face-down monsters (a Set, not face-up for effects) and flip them face-up into that position: the ON_FLIP event (`EffectEvent_EmitFlipped`, `wasSet` read before the change), then Aroma Jar and the flip deck search (`TryAromaJarOnFaceUp`, `TryActivateFlipDeckSearchOnFaceUp`), then the field notify, the order of a battle flip of a Set defender (`code_8043EF4_hooks.c`). Nothing changed: `NO_TARGET`, no text. `pick` (count 1): the cursor, else the automatic choice (the opponent first). Allowed in `PERMANENT` entries only for `ATTACK` and `DEFENSE` (`TOGGLE`, `FACE_DOWN_DEFENSE`, `FACE_UP_ATTACK` and `FACE_UP_DEFENSE` change a monster every scan and are refused by the generator). The values are `a1` = `EFFECT_POS_*` (`include/effect_skeleton.h`): 0 to 2 as before, 3 to 5 for the three new ones. Book of Moon (`FACE_DOWN_DEFENSE`), Book of Taiyou (`FACE_UP_ATTACK`) and The Executor of the Underworld - Pluto (`FACE_DOWN_DEFENSE`, filter `color` EFFECT) use them | Opponent first, then by final ATK (pick: the cursor, else the first match) |
| `SK_TOKEN` | `who` (`SELF` / `OPP`), `count` (1..5), `token` (a card constant), `position` (`ATTACK` / `DEFENSE`) | Summons `count` copies of the token to `who`'s monster row (locked, as the older token summons were). Stops when the row runs out of zones. Gate: `who` has an empty zone. Not allowed in `PERMANENT` entries (it would summon on every scan) | n/a |
| `SK_DESTROY_SELF` | none | Destroy the resolved spell or trap (`run->source`). Added by the generator | n/a |
| `SK_NEGATE` | none | Request negation of the activation in progress (`EffectEvent_RequestActivationNegate`). `ON_OPP_ACTIVATE` and `TRAP_ON_OPP_SPELL` only | n/a |
| `SK_COIN` | `heads` (1..4, default 1): the number of steps after the toss that run on heads; `tails` (0..4, default 0): the number of steps after those that run on tails. Steps after both branches run either way | A coin toss (`RandRangeU8(0, 1)`, 50%). Heads runs the heads steps and skips the tails steps; tails skips the heads steps and runs the tails steps. The encoding is a0 = `tails`, a1 = `heads` - 1, so the default (heads 1, tails 0) is the old one-step coin. Handled by the script runner (`EffectScript_RunAsCancellable`, branch range `skipFrom`..`skipTo`), not by the skeleton ops. The generator refuses an `SK_COIN` without `heads + tails` steps after it, a `SK_COIN` or `SK_DESTROY_SELF` (or `END`) inside a branch, and keys other than `heads` / `tails`. A tails result still counts as a used activation, and the popup still shows | n/a |
| `SK_ATK_SCALE` | `who`, `count` (N or `ALL`), `filter`, `factor` (`DOUBLE`, `HALF` or `ADD_DEF`: the monster's final DEF is added to its ATK), `pick` (count 1: the cursor, else the first match), `destroy_at_end_phase` (`true`: the monsters the step changed are destroyed in the End Phase, by their exact cells, `EffectSkeleton_RecordDelayedDestroyZone`); or `target` `ATTACKER` with `factor` only (TRAP_ON_ATTACK, and the entry must have `stays_on_field`), where `factor` may also be `ZERO` (the attacker's ATK becomes 0 for this battle only, see [Attack triggers](#attack-triggers)) | Doubles (adds the monster's current final ATK) or halves (takes away half of it, rounded down) the ATK of face-up monsters of `who`. The change is kept in its own store (`effect_atk_scale.c`, not the Riryoku delta, which the End Phase clears) and lasts while the monster stays on its cell. ATTACKER: halves the attacker once per source trap while that trap stays; the trap leaving undoes it. Gate: a matching face-up monster (ATTACKER: an attacker that the trap has not scaled) | Monsters of who, in the order of the other monster steps |
| `SK_EXCAVATE_UNTIL` (PG25) | `filter` (required), `dest` (`HAND` or `SUMMON`), `who` (`SELF` only) | Excavates the top of the controller's Deck until a card matches the filter: every card above the match goes to the Graveyard (a mill, PRIOR COUNT). The match goes to the hand (`Duel_AddDeckCardToHand`) or is Special Summoned face-up in Attack Position (`dest` `SUMMON`, `Duel_SpecialSummonFromDeckFor`), and is noted as LAST CARD. No match: the whole Deck goes to the Graveyard and nothing is added (legacy Magical Merchant and Monster Gate). `ExcavateUntilOp`, `effect_skeleton_ops.c`; a1 = `EFFECT_EXCAVATE_HAND` 0 / `EFFECT_EXCAVATE_SUMMON` 1 | Gate: the Deck has a card, and HAND needs a free hand slot when a match exists, SUMMON a free monster zone (an earlier SK_TRIBUTE may free it). The match is the first from the top (the Deck order) |
| `SK_SET_LP` (PG26) | `who` (`SELF`, `OPP` or `BOTH`), `amount` (`0` only) | Sets the LP of each duelist of `who` to 0 (Self-Destruct Button). Both are changed even when the first change ends the Duel (`SetLpOp`, `effect_skeleton_ops.c`). Gate: none | Per duelist (the controller first for BOTH) |
| `SK_SWAP_DECK_GRAVEYARD` (PG31, Exchange of the Spirit) | `who` (`BOTH` only), ACTIVATE entry only | Each duelist's expanded Graveyard becomes its Deck (the Graveyard's order is kept), and its undrawn Deck cards (from `cardsDrawn`) become its Graveyard; `cardsDrawn` is 0, then the Deck is shuffled (`Duel_ShuffleDeckFromDrawn`). Cards already drawn do not move. No Graveyard expansion: `NO_TARGET`. Under the AI batch simulation it counts as done without moving. `effect_skeleton_deck_gy.c` | Gate always passes; per duelist (the player, then the opponent) |
| `SK_MARK_TARGET` (PG32, Mask of Dispel) | `who` (`BOTH`), `pick` true, `filter` (`card_kind` SPELL, `face_up_only`, `exclude_self`), ACTIVATE entry only | The controller picks one face-up Spell on either side (not this card) with the cursor (the AI: its first candidate, as the legacy). The mark is stored per backrow zone of this card (`effect_mark_target.c`: the marked cell + 1 and the card id). The gate needs such a Spell. |
| `SK_LOCK_ZONES` (PG32, Ground Collapse) | `count` 2, ACTIVATE entry only | Picks `count` empty Main Monster Zones (the player with the cursor, the AI the first two, as the legacy) and stores them per backrow zone of this card (`effect_zone_lock.c`). The Spell is flipped face-up if needed. The gate needs two empty Main Monster Zones. |
| `SK_DECLARE_LEVEL` (PG28) | `who` (`OPP` only) | The opponent declares a Level from 1 to 12, kept in the run (`EffectRunCtx.declared`). The human picks it with the Left / Right / A picker when it is the human and the text is shown; the AI, and a hidden text, take a random Level (`effect_skeleton_declare.c`). Needed before `SK_EXCAVATE_UNTIL` `dest` `SUMMON_UNLESS_DECLARED` | Gate always passes | n/a |
| `SK_NOTE_BATTLE_KILL` (PG28) | none (`ON_BATTLE_DESTROYS` only) | Remembers the battle loser (`run->eventParam`) for the winner's duelist (`EffectBattlePhase_RememberKill`, `gEffectBattleKillCardIds`). Cleared at every turn boundary and at duel start. Needs a target (the loser) | `eventParam` not `CARD_NONE` |
| `SK_DECK_TO_TOP` (PG29) | `filter` (`card_kind` SPELL or TRAP, with `spell_kind` FIELD for a Field Spell), `or_hand_if` (`{"card_on_field": NAME}`, one key) | ON_FLIP only. The controller picks one undrawn Deck card matching the filter (the Deck menu for the human, filtered and mandatory; the AI takes the first match from the top) and it goes to the top of its Deck, keeping the order of the other cards. With `or_hand_if` and the named card face-up in a backrow of either side: the human is asked "Add it to your hand instead?" (Yes adds it to the hand, `Duel_AddDeckCardToHand`); the AI and a hidden text take the hand. The Deck menu maps the choice by card id (the menu may sort). `effect_skeleton_deck_top.c` | `DeckToTopHasTarget`: a matching card, and a free hand slot when the hand option holds | n/a (a mandatory pick) |
| `SK_SWAP_ATK_DEF` (PG29) | `who` (`SELF`), `pick` (`true`), `filter`, `until` (`OPP_NEXT_TURN_END`) | ON_STANDBY only. The controller picks one of its monsters matching the filter (Warrior or Machine); its ATK and DEF are switched until the End Phase of the opponent. Stored per board cell in `gEffectAtkDefSwapUntil` (the fixed duelist whose End Phase ends it, `0xFF` = none, AI-backed); applied in the stat pipeline (`ApplyFieldZoneStatsToCardInfo` and `SetFinalStat`, after the stat deltas, as the legacy card did); cleared by `EffectAtkDefSwap_OnEndPhase` and when the monster leaves its cell (`EffectAtkDefSwap_OnZoneCleared`). `effect_atk_def_swap.c` | the monster filter has a candidate. The human picks with the cursor (`PickFieldAndActOne`, act `SK_ACT_SWAP_ATK_DEF`); the AI (and a hidden text) takes the first match of its own monster row in fixed-column order (`AutoSwapAtkDefZone`, the legacy rule) | n/a |

`"target": "ATTACKER"` (a key on the step, not a `who`) makes `SK_DESTROY`, `SK_RETURN_TO_HAND`, `SK_BANISH` and `SK_STAGE` act on the monster that declared the attack (`TRAP_ON_ATTACK`) or dealt the battle damage (`TRAP_ON_DIRECT_DAMAGE_TAKEN`). Those ops take no other zone key. `"target": "EVENT"` does the same for the monster the event names (ON_OPP_SUMMON; see [Event payload](#event-payload-for-steps)).

Spell LP costs (PG9): `"cost": true` on an `SK_CHANGE_LP` (who `SELF`, a negative integer amount or `"HALF"`) marks a Spell's activation LP cost. The generator refuses it on any other card or entry (only a Spell Card's `ACTIVATE` entry), on another op, and on an `SK_CHANGE_LP` with who `OPP` or a positive amount. It takes `a2` = `EFFECT_LP_COST_FLAG` (`include/effect_skeleton.h`). On an `SK_REQUIRE` the key goes on its `lp_min` condition (`"cost": true` with `lp_min`; any other condition in the same step is an ordinary gate), and the next step must be the cost `SK_CHANGE_LP`; the require is `EFFECT_REQ_LP_MIN_COST`. At run time, when the run's card is a Spell and its controller has `NO_SPELL_LP_COST` (own face-up Spell Economics, not negated), the cost step does nothing and reports OK (no LP change, no LP event), and the `lp_min` of its require is not checked. So the LP minimum and the payment are waived together; a Trap or a monster cost is always paid. Marked: Premature Burial, Autonomous Action Unit, Dark Magic Curtain (HALF), Toon World, Twister, Dark Magic Veil, Confiscation, Delinquent Duo. The legacy Spell LP costs (Final Countdown, Ultra Polymerization, Dimension Fusion, ...) read the same rule through `IsSpellEconomicsActiveForActiveDuelist`. The AI's kill check (`EffectOptional_AiAccepts`) still judges a marked cost by its amount.

Counting: `count` is an integer or `ALL` (`EFFECT_COUNT_ALL`). `ALL` is rejected by the generator for `SK_DRAW`, `SK_MILL`, `SK_DISCARD` and the two counter ops. `"exact": true` (on `SK_BANISH` and `SK_DISCARD`, with a numeric count and `who` `SELF`) makes a cost all-or-nothing: the gate and the step need at least `count` matching cards, else the step does nothing (`EFFECT_STEP_EXACT` in `s0`).

A step that finds nothing returns `NO_TARGET` (or `NO_ZONE` for a full zone). Only `BLOCKED` and a duel end stop the script (see Limitations). `SK_DESTROY_AT_END_PHASE` always returns OK when it records a monster, and `NO_TARGET` when it records none.

Every step that changes a stage (`SK_STAGE`, `SK_ADD_COUNTER`, `SK_REMOVE_COUNTER`) refreshes the stat overlays once after the change, through `Duel_RefreshMonsterStatOverlays`. It is not called once per monster.

### PG21: dice, timed locks and the turn player

- **`SK_ROLL_DIE`** (no keys): one roll of a six-sided die (1..6) into the run (`EffectRunCtx.die`, a pointer owned by the script runner; NULL in a count-only context). The popup "Die result: N" is the coin announcement (`effect_skeleton_dice.c`), hidden in an AI simulation. Its gate always passes. An entry that reads a die must roll first: a DIE amount with no earlier `SK_ROLL_DIE` in the same entry is refused.
- **DIE amount**: `"amount": {"from": "DIE", "mul": 1..100, "sign": -1 | 1}` (sign defaults to 1) on `SK_CHANGE_LP` (`a1` = `EFFECT_LP_DIE`, `s0` = sign x mul) and on `SK_STAT_DELTA` (`a2` = `EFFECT_STAT_DELTA_AMOUNT_DIE`, `s0` = sign x mul; one-shot modes only: `UNTIL_EOT` or `LASTING`; no `per`, `per_level` or `equipped`). The amount is sign x mul x the roll when the step runs; no roll gives `NO_TARGET`.
- **`SK_DICE_DUEL`** (no keys; Dice Jar): both duelists roll (active, then inactive), ties roll again; the loser (lower roll, turn-relative) takes the winner's roll x 500, or 6000 when the winner rolled a 6. Each roll is announced. The maths is the legacy `dice_jar.c` (removed).
- **`SK_TIMED_LOCK`** (`rules`: `NO_SPELLS` and/or `NO_TRAPS`, no repeats; `until`: `END_PHASE` only): ORs the rule bits into `gEffectTimedRuleLocks` (EWRAM, AI-backed; `effect_timed_locks.c`) for both duelists. `Effect_GlobalRuleLocks` (`effect.c`) reads it first, so every Spell and Trap activation check sees it (`IsCardActivationBlockedById`, `Duel_IsAnyTrapActivationBlocked`). Set only in an `ACTIVATE` or `IGNITION` entry. The lock is cleared at the turn boundary (`EffectEvent_OnTurnBoundary`, which is the End Phase of the turn it was set in) and at duel start (`InitBoard`).
- **`who` TURN_PLAYER and OPP_OF_TURN_PLAYER** (`EFFECT_WHO_TURN_PLAYER` = 5, `EFFECT_WHO_OPP_OF_TURN_PLAYER` = 6; `include/effect_skeleton.h`): the duelist whose turn just ended and its opponent. At the turn boundary the new turn player is `ACTIVE_DUELIST`, so TURN_PLAYER is `INACTIVE_DUELIST` and OPP_OF_TURN_PLAYER is `ACTIVE_DUELIST` (`WhoDuelistAt`, `IsTurnPlayerWho`). Only `SK_CHANGE_LP` and `SK_TRIBUTE` take them, in an `ON_END_PHASE` row with `"turn": "BOTH"`. `SK_TRIBUTE` with TURN_PLAYER asks the cursor only when that duelist is the human (`ShouldAskPlayer`); the AI takes its lowest final ATK monster. A tribute by a turn-player who notes the monster as LAST CARD (`TributeNotingLastCard`), so a later `"from": "LAST_CARD"` amount can use its base ATK (the printed ATK, which is the original ATK). Other tributes note nothing, as before.
- **`who` MARKED_CONTROLLER** (`EFFECT_WHO_MARKED_CONTROLLER` = 7; `include/effect_skeleton.h`), ON_STANDBY only: the controller of the Spell marked by this card's `SK_MARK_TARGET` (`EffectMarkTarget_ControllerOf`). Nothing is done when no Spell is marked.
- **`"turn": "BOTH"`** (`ON_END_PHASE` only, kind SPELL or TRAP): the row fires at each End Phase for a face-up copy on either side (`EffectCond_SkelEndPhaseBoth`). The copy's own card is an `ACTIVATE` row with `stays_on_field`.
- **`"battle_position": "DEFENSE"`** (`ON_BATTLE_DESTROYS` only): the row's `summonMode` carries `BATTLE_POSITION_ROW_BIT` (0x01). The emitter (`EmitBattleDestroysFor`, `battle_damage_hooks.c`) reads the loser's `isDefending` before the loser leaves the field and sets `EFFECT_EVENT_BATTLE_LOSER_DEFENSE` (0x02) in the event's flags (bit 0 stays the loser's duelist).
- **Andro Sphinx's burn** is `SK_CHANGE_LP` OPP from LAST CARD with `"div": 2` and `"sign": -1`. The ON_BATTLE_DESTROYS run starts with the battle loser as LAST CARD, so the amount is its printed ATK / 2 (the legacy value), not its ATK at destruction.

Generator checks: `check_pg21_dice_locks` (`tools/generate_effect_scripts.py`) renders five shapes and refuses 22 (the turn-player and `turn` rules, `battle_position`, DIE amount rules, `SK_TIMED_LOCK` rules, the no-key ops).

### Fusion Summon

`SK_FUSION_SUMMON` lets a Spell Fusion Summon one Fusion Monster. It reuses the C Fusion machinery (`fusion_duel.c`, `effect_skeleton_fusion.c`), so the recipes, the pick list and the material payment are the same as Polymerization's (`SEND`) and Miracle Fusion's (`BANISH`). It is the only way a manifest entry Fusion Summons.

- **Shape.** One step in an `ACTIVATE` entry with `"kind": "SPELL"`. Without `stays_on_field` the generator appends `SK_DESTROY_SELF`, and the Fusion execute has already sent the Spell to the GY, so that step finds the zone empty. The generator refuses any other trigger, `kind: TRAP`, and `stays_on_field`.
- **Keys.** `from` (required): a non-empty list of `HAND`, `FIELD` (the activator's monster row) and `GRAVEYARD` (the activator's GY), no repeats. `materials`: `SEND` (default: the materials go to the GY) or `BANISH` (they are banished). `filter` (optional): the standard filter object, matched against the **Fusion result**, not the materials. Only `card_kind` `ANY` or `MONSTER` (a Fusion result is a monster), `type` / `types`, `attribute`, `color`, `card_id`, `name_contains`, `level_*`, `atk_*` and `def_*`. Zone flags (`face_up_only`, `face_down_only`, `exclude_self`, `defense_only`, `special_summoned`, `highest_atk`, `atk_max_lp`) are refused. Any other key is refused.
- **Zones.** `HAND` may be combined with `BANISH`: `PayMiracleFusionMaterials` banishes any zone source with `Duel_BanishZone`, the hand included, so Cybernetic Fusion Support already banishes hand materials through it. Hand materials are accepted with both `SEND` and `BANISH`.
- **Materials.** The sources come from `FusionDuel_CollectSourcesFromZones` (hand, field, then GY, monsters only). It does not add Amazoness Secret Arts Extra Deck sources.
- **Extra Deck gate.** On the player's turn the recipes are cut to the active deck's Extra Deck when `enable_extra_deck` is on, by `FusionDuel_FilterIndicesByExtraDeck` (the same gate Polymerization uses). The AI turn is not gated, as in Polymerization's AI path.
- **Filter.** The recipes are built with `FusionDuel_BuildFeasibleRecipeIndices` (no filter), then kept when `EffectFilter_MatchCard` matches their result. Custom code has no writable RAM, so the filter is a second pass, not a callback with state.
- **Gate (activation).** `EffectSkeleton_FusionSummonHasTarget` passes when a recipe is feasible from the materials, matches the filter, and survives the Extra Deck gate on the player's turn, and the monster row has a free zone (the Fusion execute refuses a full row, so the activation is refused too). It reads state only and changes nothing, so the AI simulation can call it.
- **Pick.** Player turn: `FusionDuel_PlayerConfirmFusionPick` (cancel does nothing; the Spell is still used up by its auto `SK_DESTROY_SELF`). AI turn: `FusionDuel_AiPickBestRecipeIndexFromList` over the same list, the highest ATK, the first on a tie.
- **Pilot.** DRAGONS_MIRROR: `from` `["FIELD", "GRAVEYARD"]`, `materials` `BANISH`, `filter` `{"card_kind": "MONSTER", "type": "DRAGON"}`.
- **Recipe wildcards.** A `gFusionRecipes` material can be a wildcard (`include/fusion_recipes.h`, matched in `FusionRecipe_MaterialMatches`). Archetype families, matched by name on monsters: `FUSION_RECIPE_SHADDOLL` ("Shaddoll"), `FUSION_RECIPE_HERO` ("HERO"), `FUSION_RECIPE_ANCIENT_GEAR` ("Ancient Gear"), `FUSION_RECIPE_AMAZONESS` ("Amazoness"). By Attribute: `FUSION_RECIPE_ATTRIBUTE_WIND`, `_WATER`, `_EARTH`, `_SHADOW`, `_LIGHT`, `_FIRE`. Other families: `FUSION_RECIPE_ELEMENTAL_HERO`, `_MACHINE`, `_DRAGON`. Recipes and the full list are in [`fusion_recipes.c`](../src_custom/fusion_recipes.c).

### Equip Spells

`SK_EQUIP` makes a Spell that equips a monster from a manifest entry. The shared block is `effect_skeleton_equip.c`; the link and the rules live in `dynamic_equip.c`, so an equip made by `SK_EQUIP` lasts as the legacy equips do. Pilot: GLADIATOR_BEASTS_BATTLE_GLADIUS.

- **Shape.** The entry's only step, in an `ACTIVATE` entry with `"kind": "SPELL"` and `"stays_on_field": true` (the Spell stays face-up on the monster it equips). The generator refuses any other trigger, kind, the missing `stays_on_field`, or a second step.
- **Keys.** `who` (`SELF` default, `OPP`, `BOTH`): whose monster can be equipped. `filter` (optional, on the monster; `card_kind` must be `MONSTER`). `pick` (default `true`): the cursor for the player, the first match for the AI. `amount` (integer 0..5, default 0): stat stages, 1 stage = 500 ATK and 500 DEF. `rules` (optional): the zone RULE flags the equipped monster has (the `SK_BIND` names; `NO_TRAPS` and `NO_SPELLS` are refused). At least one of `amount` above 0 or `rules`. Any other key is refused.
- **Targets.** Face-up monsters that are not gods and that `Duel_SpellMayTargetMonsterZone` allows (the check the legacy Equip Spells made). The flags are `SK_EQUIP_FLAGS` in `effect_skeleton_ops.c`. Unlike `SK_BIND`, a face-down monster is not a target.
- **Gate (activation).** At least one such monster of `who` exists. It reads state only, so the AI simulation can call it.
- **Pick.** `PickOneField` with `SK_ACT_EQUIP`. A cancelled pick, or no candidate, destroys the Spell (as the no-binding path of `SK_BIND`).
- **Lifetime.** `EffectSkeleton_EquipTarget` registers the link (`RegisterDynamicEquip`), applies the stages (`ApplyDynamicEquipStages`), then turns the Spell face-up (`Duel_ActivateContinuousZone`). The link ends when the Spell or the monster leaves the field (`OnDynamicEquipZoneAboutToClear`, `DiscardDynamicEquipLink`), and the stages go with it.
- **Stages.** `CountStagesForSpell` returns the row's fixed `stages` for a skeleton equip, so `RecalculateDynamicEquip` and `GetDynamicEquipStageDelta` never remove them. The rows are `sEffectEquipRows` in `effect_registry.inc`, read by `Effect_EquipRowOfCard` (`effect.c`).
- **Stat row (PG10).** `stat_row: true` takes amount 0 and no rules: the Spell's stats are a PERMANENT `SK_STAT_DELTA` step with `equipped: true` on the same card (`check_equip_stat_rows` in the generator refuses either half without the other). The link is read by `DynamicEquip_TargetOfSpellZone` (`dynamic_equip.c`). Pilots: UNITED_WE_STAND, MAGE_POWER.
- **Rules.** `EffectEquip_ZoneHasRule` (`dynamic_equip.c`) gives the monster the row's rule bits while its link is active and its Spell is an active equip (not negated by Imperial Order). `Effect_ZoneHasRule` reads it after the binding reader.
- **Pilot.** GLADIATOR_BEASTS_BATTLE_GLADIUS: `filter` `{"card_kind": "MONSTER", "name_contains": "Gladiator Beast"}`, `amount` 1. The printed 300 ATK rounds to one 500-ATK stage (designer decision; see `tools/effect_scripts_notes.json`).

### Spell Counters

Spell Counters are a number kept for each **monster zone**, in EWRAM as `gEffectZoneCounters[2][5]` (index 0 = `PLAYER_MONSTER_ROW`, 1 = `OPPONENT_MONSTER_ROW`, then the fixed column). They are not a card field. Only the two counter ops and the `SK_REMOVE_COUNTER` gate read them. `effect_counters.c` only counts; `effect_skeleton_ops.c` pairs each counter with its perm stage (`AddCountersSelf`, `RemoveCountersSelf`).

- **Reset points.** A zone's counters go to 0 wherever a monster is placed: `InitMonsterZone` (`duel_helpers.c`, which the summon paths call) and the hand-to-field placement in `code_8043EF4_hooks.c` (~1691). `EffectCounters_ResetAll` runs at duel start (`InitBoard__Replacement`, `code_803F02C_hooks.c`).
- **Ops.** `SK_ADD_COUNTER` adds `count`, capped at `max` when `max` is not 0. It gives one perm stage per counter it actually added, so a cap can make it give fewer. `SK_REMOVE_COUNTER` removes `count` (or refuses, with none) and takes back `stages` per counter. Both act on the owning card only; they have no `who`, `filter` or `pick`.
- **Stages per counter.** Breaker the Magical Warrior uses one counter for one perm stage (`stages: 1`). `stages` defaults to 0, so a counter with no `stages` key changes no stage.
- **Limits.** Monster zones only. A spell or trap zone has no counter storage, so `SK_ADD_COUNTER` on a Spell/Trap does nothing (`NO_TARGET`). Counters belong to the cell, not the card: nothing moves them with a monster, and they stay in the cell until a monster is placed there. A monster that leaves its cell does not take its counters with it.
- **Not built.** Spell and trap zone counters. Royal Magical Library places its counters with `ON_ANY_SPELL` (the monster trigger that fires on a Spell by either duelist), so the `ON_SPELL_ACTIVATED` item of the TODO list is done for monsters. See the TODO list.

### Delayed destroy

`SK_DESTROY_AT_END_PHASE` (`effect_skeleton_delayed.c`) keys its storage by fixed monster row, as the bindings and counters do, instead of by controller. It records the monsters of one side, by card ID, in `gEffectDelayedDestroyIds[2][5]`, and destroys them at the End Phase.

- **Record.** `EffectSkeleton_RecordDelayedDestroy` stores each matching monster's card ID in its column. A second activation of the same card adds to the record: a slot is overwritten only by a later match in the same column. Nothing clears the earlier slots, so two activations accumulate.
- **Run.** `EffectSkeleton_RunDelayedDestroys` runs at the End Phase, in the end-of-turn calls of `TryActivatingTurnEffects__Replacement` (`turn_effect_hooks.c`) and `PlayerTurnMain__Replacement` (`code_803F02C_hooks.c`), next to the other end-of-turn destroys. It destroys each recorded zone that still holds the recorded card ID (player row first), then clears every slot.
- **Reset.** Every slot is cleared at duel start (`InitBoard__Replacement`) and after each run.
- **Same card, re-summoned.** The check is by card ID only. A monster with the recorded ID that stands in the recorded column at the End Phase is destroyed, even when it is a different copy summoned after the record. The spell that made the record does not matter: the record holds the card IDs, and the spell may already be gone. Triangle Power is the pilot.

### Control change

`SK_TAKE_CONTROL` and `SK_SWAP_CONTROL` (`effect_skeleton_ops.c`) move monsters between the duelists. The copies are made with `CopyCard`, so a monster keeps its id, stages, face and battle position (`isDefending`). `CopyCard` does not copy `effectUsedThisTurn` and `effectExhausted`; `Duel_TakeControlZone` carries them across and clears the source with `EffectEvent_ClearZoneNoSend`. A monster's bindings, turn stages and ATK scale end in `ClearZone`'s replacement, not in the take, and Spell Counters stay on the fixed cell.

- **Take.** `Duel_TakeControlZone(src, newTurnDuelist)` (`duel_helpers.c`) copies `src` into the first empty monster zone of that turn duelist, sets `isFaceUp` and clears `isLocked` and `willChangeSides`, then notifies the zone, the row and the control switch (`Duel_NotifyMonsterControlSwitched`, after the clear). It returns NULL when the row is full. Outside the AI batch it also refreshes the stat overlays.
- **Swap.** `Duel_SwapControlZones(a, b)` swaps the two copies and clears both `willChangeSides`. It does not announce the switch; `SwapControlOp` announces it, as Creature Swap does (Creature Swap's own static copy of this swap is gone; its C is otherwise unchanged).
- **Return (`END_OF_TURN`).** A taken monster is recorded in `gEffectControlReturnIds` / `Cells` / `Owners` (4 slots, EWRAM; `asm/ram_map_ewram.s`): the fixed cell it now holds (row in the low byte, column in the high byte), its card id, and the fixed duelist it came from. `EffectSkeleton_RunControlReturns` (`effect_skeleton_control.c`) runs at the turn boundary after the End Phase, in `TryActivatingTurnEffects__Replacement` (`turn_effect_hooks.c`), next to the delayed destroys. Each slot whose cell still holds its id goes back to that side (`Duel_TakeControlZone`); if that row is full, the monster goes to that duelist's graveyard (`ClearZoneAndSendMonToGraveyard`). A slot is cleared before its move, so a return never runs twice. The table is cleared at duel start (`InitBoard__Replacement`).
- **Slots run out.** Four slots are enough for one turn. A take with `END_OF_TURN` stops before the first monster it cannot record (its gate also needs a free slot), so no monster is taken for good by accident. Not recorded in the AI batch simulation (`gAiSimInBatch`); the simulation restores `gDuel`, and a slot would survive it.
- **Return target.** The return is to the side the monster was taken from, which for a monster taken earlier by a permanent take is the side it was on at that time, not its original Deck owner (the engine keeps no owner field).

### Turn stages (until the End Phase)

`SK_STAGE` with `"mode": "TURN"` (the monsters of `who`) or `"mode": "SELF_TURN"` (the owning card) gives a stage that lasts until the End Phase. Its amount is a `TEMP` stage, and the change is also recorded in a table, because the permanent scan clears every `tempStage` (`ResetTempStagesForAllCards`) and a one-shot `TEMP` would vanish at once.

- **Storage.** `gEffectTurnStageIds[2][5]` (`u16`, `CARD_NONE` = empty) and `gEffectTurnStageAmounts[2][5]` (`s8`), in EWRAM (`asm/ram_map_ewram.s`). Index 0 = `PLAYER_MONSTER_ROW`, 1 = `OPPONENT_MONSTER_ROW`, then the fixed column. An entry is the card the cell held when the stage was applied, and the signed number of stages. A second application to the same card adds to it; a different card in the cell starts a new entry; a net of zero clears it.
- **Apply.** `ApplyStages` (`effect_skeleton_ops.c`) records the change with `EffectTurnStages_Add` and changes `tempStage` at once, so the stat overlay shows the boost in the same step.
- **Re-apply.** `EffectTurnStages_Reapply` runs right after each `ResetTempStagesForAllCards` (or the AI-side `ResetTempStagesForFieldCards`) in `TryActivatingPermanentEffects__Replacement` and `TryActivatingPermanentEffectsPostBoardScan` (`permanent_effect_hooks.c`). It adds each entry back as a `TEMP` stage, but only if the cell still holds that card face-up (`EffectZone_IsFaceUpForEffects`). Any other entry is dropped.
- **Clear.** The table is cleared at every turn boundary (`EffectEvent_OnTurnBoundary`, which runs before the new turn's permanent scan), at duel start (`InitBoard__Replacement`), and for a cell whose monster leaves (`ClearZone__Replacement`). So a boost ends with the turn it was given in, and a monster that is sent away and summoned back does not keep it.
- **AI simulation.** The batch simulation restores `gDuel` after each candidate action, but not this table. So while `gAiSimInBatch` is set, nothing is recorded, cleared or dropped, and the re-apply only adds the entries it holds. A simulated boost is therefore lost at the simulated scan, which is an approximation the AI accepts. It never reaches the real game.
- **Stage size.** One stage is 500 ATK and DEF (`GetStageModifiedStat`, `stage * 500 + stat`). A "3000 until the End Phase" boost is `amount` 6, and "1000" is 2.
- **Targets.** `TURN` takes `who`, `count`, `filter`, `pick` and `include_face_down` as `TEMP` does, and is accepted on `target: ATTACKER` and `target: EVENT` steps too. `SELF_TURN` takes no `who` or `count`, and no `pick`, as `SELF_TEMP` does.
- **Not covered.** A card effect that resets one zone's `tempStage` (`ResetTempStage`) drops that boost until the next scan, which re-applies the entry.

#### Flag width (64 bits)

Every RULE mask is a `u64`: the `rules` fields of `EffectRuleRow`, `EffectGrantRow`, `EffectEquipRow` and `EffectBinding`, and the mask parameters of the `Effect_*Rule*` readers. Bits 0..30 stay enum members of `enum EffectRule` (`include/effect.h`), so their names and values are unchanged. Bit 31 and up are `#define EFFECT_RULE_X ((u64)1 << n)` below the enum: ISO C wants an enumerator to fit `int`, and a bit-31 enumerator is negative and sign-extends into the high word (checked with agbcc: `enum { B = 1 << 31 }` read as a `u64` gives `0xFFFFFFFF80000000`). agbcc would accept a 64-bit enumerator, but the define keeps the header standard C. The generator (`check_rule_enum`) checks it: each manifest RULE name must be one of the two forms, enum values must stay below bit 31, and define bits must be 31..63.

Why 64 bits and not a second word: agbcc compiles `unsigned long long` (checked with the project's CFLAGS). Constant masks fold, and only a variable 64-bit shift calls `__ashldi3` from libgcc. A second `rules2` word would have doubled every reader and every row for no gain.

`SK_BIND` and `SK_EQUIP` steps cannot hold the mask in `s0`, which is 32 bits. Their `s0` is an index into the generated `sEffectStepRuleMasks` (a `u64` table in `effect_scripts_table.inc`), and `EffectStep_RuleMask(step)` returns the mask. The generator's `FilterTable` owns that table, like `sEffectFilters`.

### Target binding

`SK_BIND` (`effect_bind.c`) binds one monster to a continuous spell (the binder). The binder is a Set spell until it resolves; `BindChosenZone` turns it face-up (`Duel_ActivateContinuousZone`) when the binding is recorded.

- **Storage.** `gEffectBindings[2][5]` in EWRAM: one slot per binder backrow column (index 0 = `PLAYER_BACKROW`, 1 = `OPPONENT_BACKROW`). A slot holds the binder's card ID, the target's card ID, the target's fixed monster cell, the rule bits and the flags (`EFFECT_BIND_DESTROY_SELF`). Nothing is stored on the target's zone.
- **Active rule.** A binding is active while (1) the binder's zone still holds the binder's card ID and is face-up for effects, (2) Imperial Order does not negate the binder, and (3) the target's fixed cell still holds the target's card ID. Condition (3) means a binding follows the coordinates of the target: a monster that moves to another cell loses it, and a different card in the cell does not get it.
- **Rule bits.** `EffectBind_ZoneHasRule` gives the target's zone the bits of every active binding, face-down or not. This is read through `Effect_ZoneHasRule` only ([Bound rules](#bound-rules)).
- **Leave handling.** `Effect_OnZoneLeave`, called from `ClearZone` (`code_803F02C_hooks.c`) before the zone is cleared. When the binder leaves, its slot is cleared. When the target leaves, every binding on it ends. A binder that has `destroy_self_when_target_leaves` (`EFFECT_BIND_DESTROY_SELF`) is destroyed with it, with `Duel_DestroyZone`. That destroy is skipped during the AI simulation.
- **Binder destroyed when the bind fails.** `BindOneTarget` destroys the binder when the pick finds no monster or the cursor is cancelled (`DestroyUnboundBinder`). A face-up binder therefore always has a live binding.
- **Targets.** `SK_BIND` may pick any monster of `who`, gods and face-down monsters included (the legacy Nightmare Wheel rule). Its gate counts the same set.

### PG23: ON_BATTLED

`ON_BATTLED` runs after damage calculation for each monster of a monster-against-monster battle (battle ids 1, 2 and 5) that is still on
the field, once per survivor. The event (`EffectEvent_EmitBattled`, `battle_damage_hooks.c`, after the ON_BATTLE_DAMAGE events and before
the duel can end) names the other monster as its event card (`cardId`, `zone`, `fixedRow` / `col`, `controller`, `param` = its battle
ATK) and the survivor as its partner (`partnerRow` / `partnerCol`, read by `EffectEvent_BattledPartnerZone`). Flags:
`EFFECT_EVENT_BATTLED_SELF_ATTACKED` (the survivor was the attacked monster), `..._SELF_DEFENSE` (in Defense Position at the battle),
`..._OPP_DESTROYED` (the battle destroyed the other one), `..._OPP_ATK_LT_SELF_DEF` (its battle ATK is below this monster's battle DEF).

Row keys, each true or left out (the summonMode bits `BATTLED_ROW_*` in `effect_skeleton_triggers.c`): `self_attacked`, `self_defense`,
`opp_not_destroyed`, `opp_atk_lt_self_def`. A row with none of them runs for every such battle.

Steps can name the event card: `"target": "EVENT"` on SK_DESTROY, SK_RETURN_TO_HAND, SK_BANISH and SK_BIND (`EventStep`). With the card gone from
the field, SK_BANISH takes it from the top of its owner's Graveyard (the send the battle just made). `"this_card": true` on SK_BANISH
banishes the owning monster (`EFFECT_STEP_THIS_CARD`, a0 bit 3).

- `SK_BIND` with `"target": "EVENT"`, `"rules"` and `"until": "OPP_NEXT_2_TURNS"`: the event card (the other monster) gets the rules for
  its controller's next two turns (`EffectBind_RecordMonsterLock`, `EFFECT_BIND_UNTIL_OPP_NEXT_2_TURNS`). It has no binder card, so it needs no
  `stays_on_field` and no kind. The count is kept per fixed duelist and column in `gEffectMonsterLocks` (asm/ram_map_ewram.s). A lock recorded
  in the controller's own turn counts three, otherwise two; each End Phase of the controller takes one off, so the controller's two next
  turns are locked and the third is free. The lock ends when the monster leaves its cell. `EffectBind_ZoneHasRule` reads it (CANNOT_ATTACK
  stops the attack), `EffectBind_HasMonsterTurnLock` tells the AI's attack priority that a lock exists.

### PG24: self-condition monsters

Five pre-GX monsters whose effect depends on their own state or the state of their side. Rows (tools/effect_scripts_manifest.json):

- **Stealth Bird.** `IGNITION` `SK_CHANGE_POSITION` with `"this_card": true`, `"position": "FACE_DOWN_DEFENSE"` (once per turn, the
  IGNITION default). `ON_FLIP` with `"flip_summon": true`: `SK_CHANGE_LP` `OPP` -1000. `flip_summon` stores `FLIP_SUMMON_ROW_BIT` (0x01) in the
  row's summonMode byte (ON_FLIP never used it). The Monster menu's manual flip emits `EffectEvent_EmitFlipSummon` (ev.flags
  `EFFECT_EVENT_FLIP_SUMMON`, monster_effect_hooks.c). Its IGNITION needs face-up, so the Monster menu's Effect command on a
  face-down copy is the Flip Summon for a monster with a flip_summon row (`Effect_HasFlipSummonRow`, case 4 of the Effect command); the
  flip is the whole action and no ACTIVATED row runs. A battle, trap or AI flip emits plain `EffectEvent_EmitFlipped` and does not match.
  Deviation from the brief's ON_SUMMON bit: the summonMode byte has no free bit (0x1F modes, 0xE0 sources), so the flip is an ON_FLIP key.
- **Arsenal Bug.** `PERMANENT` `SK_STAT_DELTA` `"stat": "BOTH"`, `"set_to": 1000`, `"mode": "SCAN"`, `"this_card": true`, with
  `"while": {"no_other_own_type": "INSECT"}`. `set_to` (a2 bit `EFFECT_STAT_DELTA_SET_TO` 0x80; SCAN and this_card only) stores the change
  1000 minus the card's printed ATK / DEF (`StatDeltaSetTo`, effect_skeleton_ops.c), so later SCAN, stage and LASTING changes still apply.
  `EFFECT_WHILE_NO_OTHER_OWN_TYPE` (param `TYPE_*`) holds when no other face-up monster of the owner's side has the type (`WhileNoOtherOwnType`,
  effect.c). A face-down monster's type is hidden, so it is not counted.
- **Berserk Gorilla.** `RULE` `["MUST_ATTACK"]` (`EFFECT_RULE_MUST_ATTACK`, `((u64)1 << 31)` in effect.h, a self-only flag) and `PERMANENT`
  `"while": {"self_position": "DEFENSE"}` with `SK_DESTROY` `"this_card": true` (ThisCardStep, destroy). The destroy runs in the next
  permanent scan. MUST_ATTACK is enforced at two sites: the player's **B-menu Turn End** (`BMenuMain`, both variants in
  duel_opponent_hand_scroll_hooks.c) plays the forbidden sound and closes the menu while `EffectBattlePhase_MustAttackPending()` (a face-up
  monster of the turn duelist that is in Attack Position, has not declared an attack this turn (`gMonstersDeclaredAttackThisTurn`) and can
  declare one now); and the **AI's end-turn decision** (`sub_800EF0C__Replacement`, ai_hooks.c) returns `AiForceMustAttackAction()` when
  the AI would end its turn with a pending monster (a direct attack, or an attack on the first opposing monster, face-down with the
  face-down action).
- **Yata-Garasu.** `ON_BATTLE_DAMAGE` `SK_SKIP_DRAW_PHASE` `"who": "OPP"` (the existing skip, effect_skip_draw.c). `ON_END_PHASE`
  `"while": {"self_summoned_or_flipped_this_turn": true}` with `SK_RETURN_TO_HAND` `"this_card": true`. The mark
  (`EFFECT_WHILE_SUMMONED_OR_FLIPPED_THIS_TURN`, `EffectMark_IsSummonedOrFlipped`, effect_global_rules.c) is a per-cell byte in
  `gSummonedOrFlippedMaskOpponentRow` / `...PlayerRow` (asm/ram_map_iwram.s), set by a face-up Summon (`EffectEvent_EmitSummon`) and by any
  flip to face-up (`EmitFlippedWithFlags`), moved with the monster (`NoAttackOnSummonTurn_TransferZoneMark`), cleared by the monster leaving its
  cell, and saved and restored around the AI simulation. It is cleared at the END of `EffectEvent_OnTurnBoundary`, after the End Phase rows
  have run (the boundary runs at the start of the next turn). The "cannot be Special Summoned" part stays in C:
  `Duel_CardCannotBeSpecialSummoned` (duel_helpers.c) lists YATA_GARASU. Not yet emulator-checked: a flip during the opponent's turn
  (ON_END_PHASE fires for the duelist whose turn ended, so the return timing for that case is unverified).
- **Spirit of the Pot of Greed.** `ON_ANY_SPELL` (monster kind PERMANENT, `"optional": true`, `"decider": "EVENT_CONTROLLER"`),
  `"event_filter": {"card_kind": "SPELL", "card_id": "POT_OF_GREED"}` (ON_ANY_SPELL now takes event_filter; `EventFilterMatchesRow`),
  `"while": {"self_position": "ATTACK"}`, `SK_DRAW` `"who": "EVENT_CONTROLLER"` `"count": 1` (the activator; `DrawFor(run->eventDuelist)`).
  `decider` sets `EFFECT_FLAG_OPTIONAL_EVENT_DECIDER` (1 << 11): `EffectOptionalAccepts` asks the event's controller (the activator's fixed
  duelist, `EffectEvent_EmitCardActivate`), not the row's controller. The activation event is emitted before the Pot resolves.
  The legacy `afterSteps` hook of Pot of Greed is removed.

Other keys and encodings added here: `this_card` now also on SK_DESTROY (PERMANENT), SK_RETURN_TO_HAND (ON_END_PHASE) and
SK_CHANGE_POSITION (IGNITION), with the trigger fixed per op (`THIS_CARD_OPS` in generate_effect_scripts.py; a1 = the position for
SK_CHANGE_POSITION). `while` keys `no_other_own_type` (a TYPE name) and `self_summoned_or_flipped_this_turn` (true). The
`EFFECT_FLAG_OPTIONAL_EVENT_DECIDER` flag is bit 11, `EFFECT_WHILE_*` kinds are appended after OPP_TURN (the enum order is kept).

### PG25: excavate, LAST CARD tributes and direct attack

- **Excavate** (`SK_EXCAVATE_UNTIL`, above): Magical Merchant (ON_FLIP, to hand) and Monster Gate (SPELL ACTIVATE, to the field).
- **LAST CARD for a tribute.** A tribute notes LAST CARD for the turn player (PG21) and, from PG25, for a tribute whose step carries the `EFFECT_TRIBUTE_NOTE_LAST` a1 bit. The generator sets that bit when the tribute's filter has `deck_level_rel` (Insect Imitation). Other tributes note nothing. The bit keeps the other cards' frames unchanged (a visible transient frame changed when every tribute noted, found on the Icarus Attack AI turn and reverted).
- **LAST CARD for a Special Summon.** The monster the step puts out is noted with its zone (`EffectLastCard.zone`, kept only while it holds the card id). `SK_BIND` `target` `LAST_CARD` binds that zone (Tribute Doll). The hand pick (`pick` on `from` `HAND`) takes its candidates with `SK_FLAG_SUMMONABLE`.
- **Level relations.** `level_rel_last` is a Special Summon from the Deck that reads LAST CARD; its gate has no LAST CARD yet, so `LevelRelSummonGateHolds` passes when some monster of the controller has a Deck match at its Level + N. The tribute's `deck_level_rel` check makes the candidate valid, so the pick and the AI's automatic tribute only offer a tribute that leads to a summon.
- **Normal Summonable.** `normal_summonable` is the color NORMAL / EFFECT and the placement lock `CardRequiresSpecialSummonOnly` (`code_8043EF4_hooks.c`, now not static). Cards on that list (Divine Serpent Geh, Dark Armed Dragon, ...) are not matches.
- **Direct attack of a taken monster.** `SK_TAKE_CONTROL` with `direct_attack` (END_OF_TURN only) sets `EFFECT_CONTROL_DIRECT_BIT` (0x80) in the monster's control-return slot owner byte (`gEffectControlReturnOwners`). `EffectSkeleton_TakenMonsterAttacksDirectly` finds the slot by card id and fixed cell, and reads it at the player's attack check (`code_8043EF4_hooks.c`) and the AI's (`ai_attack_hooks.c`). `willChangeSides` is not used: the vanilla `ReturnMonstersToOwner` (`src/duel/return_monster.c`) returns every `willChangeSides` monster at the turn boundary, so a second flag would return the monster twice. Only the skeleton End Phase return gives it back.
- **Legacy removed:** `activated_effects/magical_merchant.c`, `activated_effects/jowls_of_dark_demise.c`, `spell_effects/monster_gate.c`, `spell_effects/insect_imitation.c`, `spell_effects/tribute_doll.c`, `include/tribute_doll.h`. `include/jowls_of_dark_demise.h` keeps only `DUEL_CURSOR_JOWLS_OF_DARK_DEMISE_TARGET` (17) for Chaos Command Magician, whose cursor list still names it. `MONSTER_EFFECT_MAGICAL_MERCHANT` and `MONSTER_EFFECT_JOWLS_OF_DARK_DEMISE` are `MONSTER_EFFECT_UNUSED_*` slots.
- **Emulator:** layouts 172-176 (`PG25MagicalMerchant`, `PG25MonsterGate`, `PG25InsectImitation`, `PG25TributeDoll`, `PG25JowlsFlip`) in `src_custom/debug/debug_menu_screenshot_layouts.c`. Not yet proven on the emulator: a direct attack by the taken monster in the same turn (the AI attacks the Set Jowls on its turn first).

### PG26: three pre-GX conversions (two deferred)

- **Card of Sanctity**: `SK_BANISH` `zone` `HAND` (a1 `EFFECT_ZONE_HAND`; `BanishHandFor` records each card in `gRemovedFromPlay` for the duelist). Rows: `SK_BANISH` FIELD (`count` ALL, `exclude_self`), `SK_BANISH` HAND (ALL), `SK_DRAW` `to_hand_size` 2. The target gate of each banish is the "min. 1 from each" check.
- **Monster Recovery**: `SK_RETURN_TO_DECK` `zone` `MONSTERS` (a1 is always the zone now; HAND by default). The monster goes through `SK_ACT_RETURN_TO_DECK` (`ReturnFieldZoneToDeck`, `PutCardOnTopOfDeck`). The filter key `owned_by_self` (flags2 `EFFECT_FILTER2_OWNED_BY_SELF`) reads `EffectSkeleton_ZoneOwnedBySelf`: not `willChangeSides` and no `SK_TAKE_CONTROL` END_OF_TURN return slot for the cell. `SK_REQUIRE hand_no_opp_owned` (`EFFECT_REQ_HAND_NO_OPP_OWNED`) is the activation gate. The hand step is `"all": true`, and `SK_DRAW` `PRIOR` draws the hand count.
- **Mystik Wok**: `SK_TRIBUTE` `note_last` sets `EFFECT_TRIBUTE_NOTE_LAST`. `TributeNotingLastCard` stores the final ATK / DEF in `EffectLastCard.finalAtk` / `finalDef` before the send. `SK_CHANGE_LP` `amount` `{"from": "LAST_CARD", "stat": "CHOOSE_ATK_DEF", "sign": 1}` (`EFFECT_LAST_CHOOSE_ATK_DEF` = 3, no `div` or `mul`): `ChangeLpChosenAtkDef` asks the real player with `Duel_PromptTwoOption` (the text shows both values; ATK is the default) and the AI takes the higher.
- **Deferred (designer ruling, not converted)**: Self-Destruct Button and Ultimate Offering keep their legacy code (`trap_effects/self_destruct_button.c`, `trap_effects/ultimate_offering.c`, `include/self_destruct_button.h`). Self-Destruct needs a draw outcome (the engine has none: both LP 0 would award the player the win); Ultimate Offering needs a ruling on its windows (opponent Battle Phase, repeat use). The AI cannot use manual Traps yet, so the skeleton rows would be worse than the legacy.
- **Unused but tested blocks**: `SK_SET_LP` (`EFFECT_SCRIPT_SK_SET_LP`) and the `lp_behind_by` gate (`EFFECT_REQ_LP_BEHIND_BY`) have no card; the generator renders and rejects them (`check_pg26_five_cards`) and `tests/host/test_pg26_five_cards.py` checks the sources.
- **Legacy removed** (the three converted cards): `spell_effects/card_of_sanctity.c`, `spell_effects/monster_recovery.c`, `spell_effects/mystik_wok.c`, and the Makyura / spell-dispatch / hook references for them.
- **Emulator**: layouts 179-181 (`PG26CardOfSanctity`, `PG26MonsterRecovery`, `PG26MystikWok`) in `src_custom/debug/debug_menu_screenshot_layouts.c`.

### PG32: Ground Collapse, Kaiser Colosseum, Mask of Dispel and Coffin Seller

- **`SK_LOCK_ZONES`** (`EFFECT_SCRIPT_SK_LOCK_ZONES`, the last entry of the op enum, after `SK_MARK_TARGET`), `count` 2, ACTIVATE only: the table row above. Zone locks are stored per backrow zone in `gEffectZoneLockCells[2][5][2]` (`src_custom/effect_system/effect_zone_lock.c`, AI-backed). Query: `Effect_ZoneLocked(fixedRow, col)`, which is TRUE while a face-up GROUND_COLLAPSE backrow card of either side holds the cell. Query sites: the player's placement (`code_8043EF4_hooks.c`, `TryPlaceSelectedCardOnField_Local` and `PlaceCursorCardOnField`), the hand-to-field copy (`code_803F02C_hooks.c`), the summon helper (`duel_helpers.c`), the empty-zone picker (`board_placement.c`, `Board_PreferredEmptyFixedCol`) and the AI's summon priority (`ai_decision/ai_decision_core.c`, `ApplyVanillaPriorityFixes`, priority 0 into a locked cell). The lock is released when the Spell leaves its zone (`EffectZoneLock_OnZoneLeave` from `ClearZone`).
- **`SK_MARK_TARGET`** (`EFFECT_SCRIPT_SK_MARK_TARGET`, appended after `SK_SWAP_DECK_GRAVEYARD`): the table row above. Marks are stored per backrow zone in `gEffectMarkCell[2][5]` (cell + 1, 0 = none) and `gEffectMarkCardId[2][5]` (`src_custom/effect_system/effect_mark_target.c`, AI-backed). The Mask's own face-up flip is done in `ActOnChosenZone` (the BindChosenZone pattern). `AutoPickFieldAndAct` takes the own side first for this op.
- **`"while": {"marked_gone": true}`** (`EFFECT_WHILE_MARKED_GONE`, param 0 = TRUE, param 1 = FALSE; `effect.c`): TRUE while the marked card is not in its marked cell (`EffectMarkTarget_Gone`). The Mask's PERMANENT row uses it to destroy the Mask (`SK_DESTROY this_card`). The legacy destroyed it from `ClearZone`.
- **AI spell candidates (PG32 revision)**: `AiSpellZoneCanActivate` (`src_custom/ai_spell_targets.c`) refuses a face-up backrow Spell that has no `SPELL_IGNITION` row. A face-up Spell is already activated (a Set Spell is face-down until it activates), so re-offering it (Morale Boost, Kaiser Colosseum, Ground Collapse, Mask of Dispel) made the AI spend its turn on an activation that did nothing. Without the gate, the AI turn stalls (layout 234 script, turn never ends); with it, the AI turn ends (layouts 234, 235, 248-251).
- **`who MARKED_CONTROLLER`** (`EFFECT_WHO_MARKED_CONTROLLER` = 7): see the `who` bullet above. The Mask's ON_STANDBY row: `SK_CHANGE_LP` `who MARKED_CONTROLLER` `amount` -500.
- **RULE `OPP_MONSTER_CAP_BY_MINE`** (`#define EFFECT_RULE_OPP_MONSTER_CAP_BY_MINE ((u64)1 << 33)`, a global flag in `DEFINE_FLAGS` of the RULE generator): while the controller of the card with the rule controls at least 1 monster, the opponent cannot place or summon a monster that would make their count exceed the controller's count. `Effect_OppMonsterCapAllows(fixedMonsterRow)` (`effect_global_rules.c`, the reader; `MonsterCapControllerAt` finds the controller among the face-up backrow cards of each side whose rule counts (`GlobalRuleSourceCounts`, which includes the Imperial Order negation)). Enforcement sites: the player's placement (`PlaceCursorCardOnField`), the hand-to-field copy (`code_803F02C_hooks.c`) and the summon helper (`duel_helpers.c`). The cards already on the field are not destroyed.
- **Coffin Seller (`TRAP_ON_CARD_SENT_TO_GY`, `to_opp_gy`)**: a continuous Trap; `event_filter` `card_kind` MONSTER; `SK_CHANGE_LP` `who` OPP -300 per send event into the opponent's Graveyard (`EFFECT_EVENT_SENT_TO_OPP_GY_ROW`, the PG30 generic block). The legacy one-per-batch leave mask is removed. Makyura: COFFIN_SELLER is in `TrapNeedsMakyuraContinuousFlip` (`executor_makyura.c`), so Makyura flips a Set Coffin Seller in the backrow face-up as a continuous Trap (`ActivateMakyuraContinuousTrap`), not through the legacy `ActivateSpellEffect` dispatch. Makyura's trap play is armed only when it is sent to the Graveyard during the turn (`TryArmExecutorMakyuraOnGraveyardSendFixed`); layout 252 sends it with the first Dark Hole.
- **Rows** (`tools/effect_scripts_manifest.json`): Ground Collapse `ACTIVATE` stays_on_field `SK_LOCK_ZONES` count 2. Kaiser Colosseum `ACTIVATE` stays_on_field (no steps) and `RULE` `[OPP_MONSTER_CAP_BY_MINE]`. Mask of Dispel `ACTIVATE` stays_on_field `SK_MARK_TARGET` filter `{card_kind SPELL, face_up_only true, exclude_self true}`, `ON_STANDBY` `SK_CHANGE_LP` `MARKED_CONTROLLER` -500, `PERMANENT` `while {marked_gone true}` `SK_DESTROY this_card`. Coffin Seller `TRAP_ON_CARD_SENT_TO_GY` stays_on_field `to_opp_gy` `event_filter {card_kind MONSTER}` `SK_CHANGE_LP` `OPP` -300.
- **Storage**: `gEffectMarkCell` 10, `gEffectMarkCardId` 20, `gEffectZoneLockCells` 20 bytes, after `gEffectTimedGrantFilter` in `asm/ram_map_ewram.s`; the AI-sim backup is 0x588 (`gCoffinSellerTriggeredLeaveMask` and the two `gPendingCoffinSeller*` stores are removed).
- **Emulator**: layouts 226-253 in `src_custom/debug/debug_menu_screenshot_layouts.c` (the Coffin pairs are 226-233 and 229/230 Dark Hole, the Mask pairs 234-241, the Kaiser pairs 242-245, the Ground Collapse pair 246/247, the AI-side face-up checks 248-251, the Makyura pair 252/253).


### PG31: Jar Robber, Seven Tools of the Bandit, Exchange of the Spirit and Wave-Motion Cannon

- **TRAP_ON_OPP_SPELL `event_filter`** (Jar Robber): `event_filter` is allowed on TRAP_ON_OPP_SPELL (`EVENT_FILTER_TRIGGERS`); the guard `EffectCond_SkelTrapOppSpell` tests the activated card with `EffectFilter_MatchCardOwnedBy` before the copy check. The filter needs `card_kind` and may add `card_id`. Jar Robber: `{"card_kind": "SPELL", "card_id": "POT_OF_GREED"}`, steps SK_NEGATE and SK_DRAW (SELF 1). Opponent's Pot only, as the legacy (the Robber sat in the other duelist's backrow).
- **TRAP_ON_TRAP** (Seven Tools of the Bandit): an opponent's Trap activation (`EFFECT_EVENT_ACTIVATE_TRAP`; `ActivateSpellEffect` already emits ON_CARD_ACTIVATE for a Trap, after the trap-window check). Guard `EffectCond_SkelTrapOppTrap`; `SK_NEGATE` is allowed (`SK_NEGATE_TRIGGERS`). Steps: `SK_REQUIRE lp_min 1000`, `SK_CHANGE_LP SELF -1000`, `SK_NEGATE`. The negation is the existing one (`EffectEvent_ConsumeActivationNegate` in `ActivateSpellEffect` destroys the activated Trap), and `SK_DESTROY_SELF` takes the Seven Tools away. Coverage is the legacy's: Trap activations that go through `ActivateSpellEffect`. Not covered (as before): a Trap activated in the attack window (`AiTryActivateTrapOnAttack`, the player's attack-window Trap call `ActivateTrapEffect` directly).
- **once_per_duel** (Exchange of the Spirit): `"once_per_duel": true` on an ACTIVATE entry gives `EFFECT_FLAG_ONCE_PER_DUEL` (`1 << 12`). Storage: `gEffectOncePerDuelUsed`, one bit per fixed duelist (bit 0 the player, bit 1 the opponent), 1 byte, AI-backed (the legacy `gExchangeOfTheSpiritUsed` byte, renamed; the AI backup size is unchanged). `EffectPassesCondition` refuses a used bit; `EffectRunPipeline` sets it when the row returns OK. `EffectOncePerDuel_ResetDuelState` clears both bits at duel start (`InitBoard__Replacement`).
- **SK_REQUIRE both_gy_min N** (`EFFECT_REQ_BOTH_GY_MIN`, appended after `EFFECT_REQ_OWN_MONSTER`): both Graveyards hold at least N cards.
- **SK_SWAP_DECK_GRAVEYARD** (`EFFECT_SCRIPT_SK_SWAP_DECK_GRAVEYARD`, appended after `SK_TIMED_GRANT`): the op in the table above. Exchange of the Spirit: `SK_REQUIRE both_gy_min 15`, `SK_REQUIRE lp_min 1000`, `SK_CHANGE_LP SELF -1000`, `SK_SWAP_DECK_GRAVEYARD BOTH`. A manual Trap (`TRAP_MANUAL_ACTIVATE`, the controller's turn, as Dust Tornado). The legacy card was never wired to the trap dispatcher.
- **SPELL_IGNITION** (Wave-Motion Cannon): a trigger of kind SPELL with `stays_on_field`, code `EFFECT_CODE_SPELL_IGNITION` (0xFC), gate `EffectCond_SkeletonGate`, no OPT. "Charged" (`Effect_SpellIgnitionCharged`) is `isLocked` and face-up for effects. `ActivateSpellEffect` (`spell_effect_hooks.c`, before the ACTIVATE dispatch): a card with a SPELL_IGNITION row that is not charged is placed (`Duel_ActivateContinuousZone`, the legacy `PlaceWaveMotionCannon`), and its ACTIVATE row runs with no steps; a charged card runs `Effect_TryActivateSpellIgnition` and returns. `Effect_QueryShouldActivateAt` answers a charged zone from the ignition row. `Duel_ZoneIsNonSelectableActivatedBackrow` no longer excludes a SPELL_IGNITION card (its gate decides, so a card placed from the hand is still selectable).
- **Wave-Motion counter**: `ON_STANDBY` (kind SPELL, `show_text` false) with `SK_STAGE SELF_PERM amount 1`. `StageSelf` now also changes a charged SPELL_IGNITION Spell's own permStage (monsters only before PG31; a face-up copy that is not charged yet, placed from the hand, does not count, as the legacy; other Spell or Trap stages stay NO_TARGET). The counter is the zone's `permStage` (s8). The fire is `SK_CHANGE_LP OPP {"from": "THIS_COUNTER", "sign": -1, "mul": 1000}` (`EFFECT_LP_THIS_COUNTER`, a1 = 6) then `SK_SEND_SELF_TO_GY`. `wave_motion_cannon_ui.c` draws the counter digits from `permStage` (the one part of the legacy kept).
- **Zero counter is no target**: `SK_CHANGE_LP` with `THIS_COUNTER` and a zero permStage is `NO_TARGET` in the step-target check (`EffectSkeleton_StepHasTargetAfter`), so the SPELL_IGNITION gate refuses the activation for the player (A press: forbidden; the Cannon stays, layout 222) and for the AI (its candidate test is the same gate, `AiSpellZoneCanActivate`, ai_spell_targets.c, used by ai_hooks.c and ai_sim_fast.c). Before this rule the AI fired a just-placed Cannon for 0 and the AI turn then hung (its candidate was refused in the activation path, so it never ended the turn); the candidate rule fixed the hang.
- **AI** (layout 223): the AI places the Cannon on its first turn, does not fire it at 0, and fires it on its next Standby-counted Main Phase (cycle 2 of the probe: counter 1, 1000 to the player, the Cannon to the AI Graveyard). The legacy AI's choice was not measured on a legacy build.
- **Seven Tools, the player direction** (layout 225): the AI activates its Set Dust Tornado (manual Trap, through ActivateSpellEffect) at your Set Seven Tools; your Seven Tools pays 1000 (you: 7000), negates; the Dust Tornado goes to the AI Graveyard and the Seven Tools to yours (3 runs). The attack-window Trap route is not covered (as the legacy), and the Seven Tools prompt does not appear there.
- **Deviations**: the placement and the fire are Spell activations, so a Trap window can negate them (the legacy skipped the window for this card). Exchange of the Spirit, once per Duel for each duelist; the AI cannot activate manual Traps yet (TMA2), so it does not use Exchange of the Spirit.
- **Legacy removed**: `trap_effects/jar_robber.c`, `include/jar_robber.h`, `trap_effects/seven_tools_of_the_bandit.c`, `include/seven_tools_of_the_bandit.h`, `trap_effects/exchange_of_the_spirit.c`, `spell_effects/wave_motion_cannon.c`; the hook calls (`TryJarRobberPotOfGreedCounter`, the TRAP_JAR_ROBBER and TRAP_SEVEN_TOOLS cases, `EffectSevenToolsOfTheBandit` dispatch, `ExchangeOfTheSpirit_ResetDuelState`, `AgeWaveMotionCannonTurns`, the WMC entries of `SpellHandlesOwnTrapResponse` and `GetSpellType`); `gExchangeOfTheSpiritUsed` (renamed `gEffectOncePerDuelUsed`).
- **Layouts 215-225** (`src_custom/debug/debug_menu_screenshot_layouts.c`): 215 Jar Robber, 216 its control, 217 Seven Tools (the AI pays), 218 its control (Solemn Judgment), 219 Exchange of the Spirit (two copies), 220 its control (14 cards), 221 Wave-Motion Cannon (two Standbys), 222 its control (fired with no Standby), 223 the AI's Cannon, 224 a Cannon placed from the hand but not charged (no count until placed), 225 the player's Set Seven Tools answering the AI's Set Dust Tornado (the AI activates it through ActivateSpellEffect; the Seven Tools pays).

### PG30: Tornado Wall, Morale Boost and Charm of Shabti (three entries per card) (Coffin Seller deferred here, converted in PG32)

- **Entry limit (3).** The limit was in the generator only (`MAX_TRIGGER_ENTRIES_PER_CARD`). Nothing at runtime keys on the count: OPT marks (`EffectOptKey`), the optional prompts, the registry rows, the popups (`Duel_ShowEffectText` by card) and the AI backup all key by script entry or by card, not by a per-card slot count. `EFFECT_OPT_MAX_CARDS` (48) caps the OPT marks of a turn across all cards and is unchanged. The one-player-activated rule (at most one ACTIVATE / IGNITION / HAND_IGNITION per card) stays.
- **`"while": {"umi_on_field": true}`** (`EFFECT_WHILE_UMI_ON_FIELD`, param 0). `EffectUmi_OnField` (effect_global_rules.c) is the legacy FieldHasUmi test: `gDuel.field == FIELD_UMI`, or Legendary Ocean active, or Umi / A Legendary Ocean face-up in either backrow. `false` is the negation (param 1). The engine does not reset `gDuel.field` when the Umi card leaves (vanilla sets it on activation only), so "Umi leaves the field" means the field changes: layout 200 (a Forest activation). Layout 205 has no Umi at all.
- **RULE `NO_BATTLE_DAMAGE_TO_CONTROLLER`** (`#define EFFECT_RULE_NO_BATTLE_DAMAGE_TO_CONTROLLER ((u64)1 << 32)`, a global flag, so a Trap may carry it without a grant). `Effect_ControllerTakesNoBattleDamage(fixed)` reads the controller's own backrow and monster rows, and `battle_damage_hooks.c` asks it for both players where the legacy `TornadoWall_ShouldBlockBattleDamage` was called.
- **TRAP_ON_OPP_TURN_START `"copy": "SET"`** (the only new `copy` use): the row runs for a face-down copy only (`EFFECT_FLAG_SET_COPY_ONLY`, `TrapSetCopyOnRow`), so a face-up Wall does not run again at each turn start.
- **ON_ANY_EQUIP / ON_ANY_EQUIP_LEAVE** (a Spell row: kind SPELL, `stays_on_field`, per face-up copy on either backrow; `show_text` false). Events `EFFECT_EVENT_ON_EQUIP` and `EFFECT_EVENT_ON_EQUIP_LEAVE` (appended after `ON_END_OF_BATTLE_PHASE`). Emitted in `dynamic_equip.c`: `RegisterDynamicEquip` (every equip; the skeleton `SK_EQUIP` calls it) and the two removal sites (`DiscardDynamicEquipLink`, `OnDynamicEquipZoneAboutToClear`). The event's controller is the Spell's fixed controller. The guard takes Spell cards only (a Trap that equips does not count). `"who": "EVENT_CONTROLLER"` on `SK_CHANGE_LP` is accepted for these two triggers (as for ON_ANY_SPELL).
- **TRAP_ON_CARD_SENT_TO_GY `"to_opp_gy": true`** (TRAP_ON_CARD_SENT_TO_GY only): summonMode bit `EFFECT_EVENT_SENT_TO_OPP_GY_ROW` (0x40). The copy is searched on the backrow of the duelist the send's owner opposes (`OtherFixedDuelist(ev->controller)`), so a copy on the owner's side never ends the per-copy loop.
- **SK_TIMED_GRANT** `{rules: ["CANNOT_BE_DESTROYED_BY_BATTLE"], who: "SELF", until: "END_PHASE", filter}` (ACTIVATE, IGNITION or HAND_IGNITION; the filter must say `card_kind MONSTER`). s0 is the RULE mask, `filter` the monsters. State per fixed duelist in [`effect_timed_grants.c`](../src_custom/effect_system/effect_timed_grants.c) (`gEffectTimedGrantRules[2]`, `gEffectTimedGrantFilter[2]`, EWRAM, AI-backed: +0x12 bytes, so `AI_SIM_EFFECT_BACKUP_BYTES` is 0x556). `Effect_ZoneHasRule` reads it for a face-up monster (the battle destroy check sees it). Cleared with the timed locks at the turn boundary, the same boundary as the legacy `CharmOfShabti_ClearOnTurnBoundary`.
- **Charm of Shabti**: HAND_IGNITION, `"opt": false`, `"canActivate": "CanActivateCHARM_OF_SHABTI"` (the player's turn only, [`charm_of_shabti_gate.c`](../src_custom/activated_effects/charm_of_shabti_gate.c)). The AI never used the card in the legacy (its field path returned FALSE; the hand path ran for the player only), and the gate keeps it that way (layout 214).
- **Coffin Seller: DEFERRED (no skeleton row).** The PG30 row (TRAP_ON_CARD_SENT_TO_GY, `event_filter` MONSTER, `to_opp_gy`, `SK_CHANGE_LP` `who OPP` -300) damaged the controller when the controller's own monster went to its own Graveyard (emulator, layout 202). Reverted to the legacy: `trap_effects/coffin_seller.c` and `include/coffin_seller.h` (from HEAD), the ClearZone and battle-resolve hooks, `gPendingCoffinSellerDamageToPlayer` / `...ToOpponent` and `gCoffinSellerTriggeredLeaveMask` (AI-backed, 2 bytes). The generic `to_opp_gy` block (summonMode bit `EFFECT_EVENT_SENT_TO_OPP_GY_ROW`, `EffectCond_SkelTrapCardSentToGy`) stays built but has no card (`cards_converted: []` in `missing_blocks.json`). The cause is not proven yet: the `to_opp_gy` side filter is the first suspect, and the layout 202 peek is the check to rerun before a retry.
- **Morale Boost**: ACTIVATE (`stays_on_field`, no steps), ON_ANY_EQUIP (`who EVENT_CONTROLLER` +1000), ON_ANY_EQUIP_LEAVE (`who EVENT_CONTROLLER` -1000).
- **Tornado Wall**: TRAP_ON_OPP_TURN_START (`copy` SET, `stays_on_field`, `while` umi true) + RULE (NO_BATTLE_DAMAGE_TO_CONTROLLER, `while` umi true) + PERMANENT (`SK_DESTROY` this_card, `while` umi false).
- **Painful Choice pick (PG20 fix).** `PickDeckIndexExcluding` (effect_skeleton_deck_pick.c) mapped the Deck menu's `currentPos` onto Deck order, but the menu is shown sorted by card number. The fix reads the card id at `currentPos` before the menu is restored and takes the first undrawn Deck card with that id, as the PG29 picker does. Proof (layout 141, the PG20 board): with Curtain of the Dark (104) first on screen, the old build took Deck index 6 (card 167) and left Curtain in the Deck; the new build takes the highlighted card (Tomozaurus 105, Deck index 22, while card 167 stays).
- **Legacy removed:** `trap_effects/tornado_wall.c`, `include/tornado_wall.h`, `spell_effects/morale_boost.c`, `activated_effects/charm_of_shabti.c`, `include/charm_of_shabti.h`, the hook calls (`ContinuousTraps_TryActivateOnOpponentTurnStart`, `TornadoWall_CheckAfterFieldChange`, the Charm hand branch, the Charm battle checks, the Morale calls) and the RAM `gCharmProtectMask`. The AI backup loses the Charm byte and gains the 18 timed-grant bytes: 0x547 (1351) to 0x558 (1368). Coffin Seller's legacy stays (see above). Enum slots are kept.

Layouts 198-214 (`src_custom/debug/debug_menu_screenshot_layouts.c`): 198 Tornado Wall with Umi (no LP loss), 199 the control (3300 loss), 200 Umi leaves by a Forest activation (the Wall goes at the next scan), 201 and 206-207 Morale Boost equip set-ups, 202 and 203 Coffin Seller (mechanics layouts; they run the legacy trap now, and 202 is the defect case: the controller's own monster goes to its Graveyard), 204 Charm of Shabti, 205 Tornado Wall with no Umi, 208 an equip-only check, 209 the AI's equip, 210 Battle Gladius from hand (equip +1000), 211 the equip and a Dark Hole set-up, 212 the AI's Blue-Eyes kills the equipped Andal (battle damage 900 and the Morale -1000), 213 the Coffin Seller control (legacy, no Coffin Seller on the board), 214 the AI holding the Charm.

### PG29: An Owl of Luck, A Cat of Ill Omen, Magical Dimension and Weapon Change (Tornado Wall deferred)

- **SK_DECK_TO_TOP** (ON_FLIP, An Owl of Luck and A Cat of Ill Omen): the pick from the owner's Deck to its top, or to its hand with `or_hand_if` (Necrovalley). The filter key `spell_kind: "FIELD"` (flags2 `EFFECT_FILTER2_FIELD_SPELL`) is `FieldBarrier_IsFieldSpellCard`. The legacy `flip_deck_search.c` (shared by both) and its five flip call sites are gone; the ON_FLIP event covers the flips they hooked (defender flips, the player's attack flip, the trap flows) and, new, a Set attacker that flips by attacking (the printed FLIP).
- **SK_REQUIRE own_monster** `{filter}` (`EFFECT_REQ_OWN_MONSTER`, the filter index in the step): a monster the controller controls, face-up or face-down (the legacy gate read the card id only, so face-down Spellcasters counted).
- **SK_DESTROY optional_step** (`EFFECT_STEP_OPTIONAL` in s0): "then you can". The step needs a target to ask; the human answers Yes / No (`Duel_PromptTwoOption`, `EffectOptionalStep_Accepts`), the AI accepts. The skeleton gate does not need a target for the step (`EffectCond_SkeletonGate`), and the runner skips it when it is declined or has no target (`EffectScript_RunAsCancellable`).
- **SK_TRIBUTE cancel_ends_row** (`EFFECT_STEP_CANCEL_ENDS_ROW` in s0): a cancelled tribute pick on a Spell's ACTIVATE row skips the steps before the Spell's own Graveyard send. Only Magical Dimension uses it; Monster Gate, Tribute Doll and Insect Imitation keep their old cancel behaviour.
- **SK_SWAP_ATK_DEF** (ON_STANDBY, Weapon Change): see the ops table. The Spell's ACTIVATE row only places it (`stays_on_field`); the ON_STANDBY row is optional and needs LP 700 (`SK_REQUIRE lp_min`, then `SK_CHANGE_LP -700`).
- **Tornado Wall: deferred.** Its three clauses need three entries (the Umi-gated activation at the opponent's turn start, the RULE `NO_BATTLE_DAMAGE_TO_CONTROLLER` while Umi, and the destroy while Umi is not on the field), and a card may carry two (`MAX_TRIGGER_ENTRIES_PER_CARD`). Legacy kept. The Umi test to mirror is `FieldHasUmi` in `trap_effects/tornado_wall.c`.

Rows (`tools/effect_scripts_manifest.json`): An Owl of Luck `ON_FLIP` `SK_DECK_TO_TOP` filter `{card_kind SPELL, spell_kind FIELD}`, `or_hand_if {card_on_field NECROVALLEY}`; A Cat of Ill Omen `ON_FLIP` `SK_DECK_TO_TOP` filter `{card_kind TRAP}`, same `or_hand_if`; Magical Dimension `ACTIVATE` `SK_REQUIRE own_monster {type SPELLCASTER}`, `SK_TRIBUTE` pick `cancel_ends_row`, `SK_SPECIAL_SUMMON` HAND pick (Spellcaster), `SK_DESTROY` BOTH pick `optional_step`; Weapon Change `ACTIVATE` `stays_on_field` (no steps) and `ON_STANDBY` optional `SK_REQUIRE lp_min 700`, `SK_CHANGE_LP SELF -700`, `SK_SWAP_ATK_DEF` (Warrior or Machine, `until OPP_NEXT_TURN_END`).

Emulator proofs: layout 189 (Magical Dimension: Yes, the cancel, and the No answer to the optional destroy; layout 190 is the same board, registered but not used by the proofs), 191 (Owl, Deck menu, Dragon Ravine to the top), 192 (Owl with Necrovalley: Yes to hand, No to top), 193 (Cat), 194 (Cat with Necrovalley), 195 and 196 (Weapon Change: Yes with the swap through the AI turn, No), 197 (the AI's own Weapon Change at its Standby: 700 paid, the first Warrior or Machine by fixed column swapped).

### PG28: Drop Off, Reasoning and Vampire Baby (two deferred)

- **Drop Off** (Trap, `TRAP_ON_OPP_DRAW` with `"normal_draw": true`, `"copy": "SET"`, one-shot): the row guard `EffectCond_SkelTrapOppNormalDraw` accepts only the opponent's Draw Phase normal draw (the `ON_DRAW` event with `EFFECT_EVENT_DRAW_IN_DRAW_PHASE`, which names the drawn card). The draw code (`TryDrawingCard__Replacement`) notes the card while the window `gDrawPhaseNormalDrawActive` (`BeginDrawPhaseNormalDraws` / `EndDrawPhaseNormalDraws`) is open, and `EffectEvent_EmitDraw` reads the note (`gEffectDrawNoteFixed`, `gEffectDrawNoteHandSlot`, EWRAM, transient). Step: `SK_DISCARD` `who` `OPP` `event_card` `true` (a1 `EFFECT_DISCARD_EVENT_CARD` 0x20): discards that card from the hand while the zone still holds it.
- **Reasoning** (Spell, ACTIVATE): `SK_DECLARE_LEVEL` `who` `OPP` (the declared Level in `EffectRunCtx.declared`), then `SK_EXCAVATE_UNTIL` `filter` `{"card_kind": "MONSTER", "normal_summonable": true}` `dest` `SUMMON_UNLESS_DECLARED` (a2 `EFFECT_EXCAVATE_SUMMON_UNLESS_DECLARED` = 2). The match goes to the Graveyard with the milled cards when its Level equals the declared one, or when it cannot be Special Summoned (no free monster zone, or ArchlordKristya). The generator refuses the `dest` without an earlier `SK_DECLARE_LEVEL` (`_check_declared_before_excavate`).
- **Vampire Baby** (monster): two entries. `ON_BATTLE_DESTROYS` with `SK_NOTE_BATTLE_KILL` (mandatory, `show_text` false) remembers the loser per duelist (`gEffectBattleKillCardIds`, 2 bytes per fixed duelist, AI-backed). `ON_END_OF_BATTLE_PHASE` (`optional`) with `SK_SPECIAL_SUMMON` `remembered` summons it from the other duelist's Graveyard. The Battle Phase end is the emit in `duel_main_hooks.c` after `PlayerTurnMain()` / `AI_Main()` return (both players). The memory is cleared at every turn boundary (`EffectEvent_OnTurnBoundary`) and at duel start (`InitBoard__Replacement`).
- **Deferred (not converted)**: Harpie Lady #2 (`battle_effects/harpie_lady_2.c`, shared with Ancient Gear Beast) and Cold Wave (`spell_effects/cold_wave.c`). Harpie: the legacy negation acts only on a Graveyard permanent-effect scan (`permanent_effect_hooks.c`, rows 6 / 7), and no Flip monster in the card data has such a scan, so there is no proven target for the approved negation. Cold Wave: the legacy has no start-of-Main-Phase-1 gate (`ColdWave_CanActivateAtMainPhase1Start` is only used by its self-check) and the engine has no such state; the until-next-turn lock would also need Set-blocking rules.
- **Legacy removed**: `trap_effects/drop_off.c`, `include/drop_off.h`, `spell_effects/reasoning.c`, `battle_effects/vampire_baby.c`, `include/vampire_baby.h`, and their hook calls (`ResolveVampireBabyBattleEffect` / `MarkVampireBabyBattleDestruction` in the battle, draining shield, call of the haunted and summon hooks; `TryApplyDropOffOnDrawPhaseDraw`). Enum slots are kept; `CARD_EFFECT_TEXT_REASONING_POPUP_2` is gone because the approved text is one `popup_1` (the generated text id enum renumbers after it at build time).
- **Emulator**: layouts 182-188 (`PG28DropOff`, `PG28DropOffControl`, `PG28Reasoning`, `PG28ReasoningAiActs`, `PG28ReasoningAiActsDM`, `PG28VampireBaby`, `PG28VampireBabyControl`) in `src_custom/debug/debug_menu_screenshot_layouts.c`.

### Continuous skeleton spells

An ACTIVATE SPELL entry with `"stays_on_field": true` does not destroy itself after it resolves (no `SK_DESTROY_SELF`). It stays face-up, and three places treat it as activated and not as a fresh Set:

- **Activated backrow.** `Duel_ZoneIsNonSelectableActivatedBackrow` (`duel_activated_backrow.c`, ~92) returns TRUE when `Effect_CardStaysOnField` holds for the zone's card and it is face-up for effects, so the zone cannot be selected again. The Spell menu check in `code_8043EF4_hooks.c` (~1139) uses it.
- **Spell type.** `GetSpellType__Replacement` (`card_hooks.c`, ~483) returns `SPELL_TYPE_NORMAL` for the card, which keeps the Spell menu working while it stays face-up.
- **AI.** `SpellShouldRemainOnFieldAfterActivation` (`ai_spell_hooks.c`, ~72) returns TRUE for the card, so the AI does not clear its zone after activating it.

`SK_BIND` and `SK_EQUIP` need this form (`stays_on_field`, `kind: SPELL`); the generator refuses it otherwise. Nightmare Wheel and Gladius are the pilots.

### Battle Phase end and countdown

PG18 added two state slots, both AI-backed (`gAiSimEffectBackup`) and reset at duel start:

- **Battle Phase end** (`SK_END_BATTLE_PHASE`, `effect_battle_phase.c`): `gEffectBattlePhaseEnded` is set by the op and cleared at every turn switch (`duel_main_hooks.c`, next to the Gladiator Beast flag). `Duel_CanMonsterDeclareAttackWithCachedRestrictions` refuses every attack while it is set. Only the turn duelist attacks, so one flag is enough. The player's attack menu and the AI's checks both reach that function.
- **Countdown** (`SK_WIN_COUNTDOWN`, `effect_countdown.c`): `gEffectCountdownTurns[4]` (turns left, 0 = empty) and `gEffectCountdownOwners[4]` (fixed duelist). `EffectCountdown_Start` records a countdown in an empty slot. `EffectCountdown_TurnStart` runs in `TryActivatingTurnEffects__Replacement`, where the legacy card aged; it takes one off each slot and, at 0, `DeclareLoser` names the other duelist. With 20 turns the activation turn is the 1st, so the win comes at the start of the 21st turn. Nothing is counted while Imperial Order negates Spells. Checked in the emulator: the slot reads 20 on activation and goes down at each turn start (layouts 133, 135).

### Face-up for effects

`EffectZone_IsFaceUpForEffects` (`effect_zone_state.c`) is the face-up test for skeleton code. It is TRUE for a card with `isFaceUp` set, and also for a card in a **fixed monster zone** that is not a Set (`isDefending` is 0). The second case is needed because an attack-position summon keeps `isFaceUp` 0 until the End Phase flip, so `isFaceUp` alone is wrong for it. A Set (`isDefending` 1) and an empty or NULL zone are FALSE. A backrow card is never face-up by the second case.

Its callers:

- Skeleton ops: the face-up flag of `SlotMatches` (stage targets, `StageSelf`, and the `face_up_only` filter), and the binder check in `BindChosenZone`. The binding's own active check, `SlotIsActive` in `effect_bind.c`, uses it too.
- Trigger guards (`effect_skeleton_triggers.c`): `ON_SUMMON`, `ON_STANDBY`, `ON_END_PHASE`, `ON_OPP_ACTIVATE`, `PERMANENT`, and the copy loop `FaceUpZoneOnRow`. The trap events use their own copy finder (`TrapEventCopy`), which reads the turn rows too.
- `Effect_ZoneHasRule` (so `NO_TRAPS_ON_YOUR_TURN`, the zone rules and `EXTRA_ATTACK` see the same face-up test).
- `duel_activated_backrow.c` (the continuous-spell check above).

The legacy `effect_conditions.c` does not use it, so for an attack-position monster the skeleton test and a legacy `isFaceUp` test can disagree. This is why `ON_SUMMON` now fires for attack-position Normal Summons (Yellow Gadget, Gravekeeper's Chief, Doom Virus Dragon), which the old `isFaceUp` guard refused.

### While conditions

A scripts entry with a trigger (a RULE, an ACTIVATE or IGNITION, a PERMANENT or TURN row, or any trigger) may carry one `"while"` key. The row runs, or its flags count, only while the condition holds. An entry without `"while"` is unconditional (index 0).

```json
{"cardId": "DANCING_FAIRY", "trigger": "ON_STANDBY", "while": {"self_position": "DEFENSE"}, "steps": [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1000}]}
{"cardId": "AMPHIBIOUS_BUGROTH_MK_3", "trigger": "RULE", "rules": ["DIRECT_ATTACK"], "while": {"field": "UMI"}}
```

The key takes exactly one form:

| Key | Value | True when |
|-----|-------|-----------|
| `field` | a vanilla field name without `FIELD_` (e.g. `"UMI"`, from the enum in `include/constants/duel_fields.h`) | `gDuel.field == FIELD_<name>` |
| `self_position` | `"ATTACK"` or `"DEFENSE"` | the owner is a monster that is face-up for effects (`EffectZone_IsFaceUpForEffects`) and in that position (`isDefending`) |
| `opp_only_defense` | `true` | the opponent controls at least one card, their Spell & Trap zones are empty, and every monster they control is in Defense Position (a face-down monster counts when it is in Defense) |
| `opp_only_faceup_atk_min` | an integer `1` to `10000` | the opponent controls a monster, their Spell & Trap zones are empty, and every monster they control is face-up for effects with a final ATK (`Duel_GetZoneFinalAtk`) of at least N |
| `self_hand_and_backrow_empty` | `true` | the owner's controller has no card in hand and no card in their Spell & Trap zones |
| `opp_turn` | `true` | it is the opponent's turn (the owner's controller is not the turn player) |

A bool form takes `true` only. The generator refuses an unknown key, two keys, an empty object, a field name it cannot find, a position other than ATTACK or DEFENSE, an ATK out of range, `false`, and a `while` on a grant (`--check-skeleton-sample` runs these). It also refuses a `while` on an entry with no trigger.

How it runs:

- **Table.** The generator numbers the distinct conditions in one table, `sEffectWhileConds` in [`effect_registry.inc`](../src_custom/generated/effect_registry.inc) (index 0 is always true; the count is `EFFECT_WHILE_COND_COUNT`). The kinds are `enum` `EFFECT_WHILE_*` in `include/effect.h`. Both the RULE rows and the script rows index into it.
- **RULE rows.** `struct EffectRuleRow` has `whileCond` (the last field). `Effect_ZoneHasRule` and `Effect_GlobalRuleLocks` read a row's bits only while its condition holds for the zone. `Effect_CardHasRule` does the same on the card's field zone.
- **Script rows.** `struct EffectScript` has `whileCond` as its last field. `EffectPassesCondition` checks it after the row's condition, because a trigger guard sets `ctx->zone` (the owner, or the copy of a per-copy row). `RunPerCopyRow` checks it for each copy; a copy whose while fails is skipped and the loop goes on to the next copy.
- **Evaluation.** `Effect_WhileHolds(condIndex, ownerZone, ownerController)` in `effect.c` evaluates every kind. The owner side is the fixed side that holds `ownerZone` (a monster or Spell & Trap zone), read as `Effect_ZoneHasRule` reads a monster's side; a zone that is not on the field falls back to `ownerController`. `ownerController` is turn-relative (`ACTIVE_DUELIST` / `INACTIVE_DUELIST`), and `opp_turn` is the only kind that uses it directly.
- **Grants and the other readers.** Grant rows (`sEffectGrantRows`) are unchanged. A binding (`SK_BIND`) is not a while, and it is checked before any while.

Limits: `field` reads `gDuel.field` only, so a custom field (`FIELD_CUSTOM_*`) is not accepted. `self_position` reads the owner zone the row resolved, so a per-copy row checks the copy it runs for. `opp_only_faceup_atk_min` calls `Duel_GetZoneFinalAtk`, which sets the stat-pipeline globals and clears them again.

### Filter keys

Filters AND their keys together. Omitted keys do not restrict.

| Key | Meaning |
|-----|---------|
| `card_kind` | `ANY` (default), `MONSTER`, `SPELL`, `TRAP`, `SPELL_OR_TRAP` |
| `type` | `TYPE_*` name (for example `DRAGON`; `SEA_SERPENT` is in `card_enums.h`, which the card data uses too) |
| `types` | A non-empty list of type names, matched as an OR (for example `["FISH", "SEA_SERPENT", "AQUA"]`). Exclusive with `type` |
| `attribute` | `ATTRIBUTE_*` name from `card.h` (for example `LIGHT`) |
| `level_min`, `level_max` | Level range from card data |
| `atk_min`, `atk_max`, `def_min`, `def_max` | Base ATK / DEF from card data (not the final value on the field) |
| `card_id` | Exact card constant |
| `name_contains` | Printable ASCII substring, matched with `Duel_CardNameContains` |
| `face_up_only` | Zone must be face-up. Entries with no zone (deck, GY) never match |
| `exclude_self` | Not the owning card. Compares zone pointers, so it has no effect on deck or GY entries (use `except_self_name` there) |
| `atk_max_lp` | `true`: a field monster whose current (final) ATK is at or below the LP of its controller. Needs a zone, so a Deck or GY entry never matches |
| `color` | `RITUAL`, `FUSION`, `NORMAL` or `EFFECT`: the card data color (`*_CARD` in `card_enums.h`) |
| `special_summoned` | `true`: a field monster whose monster was Special Summoned ([Special Summon marks](#special-summon-marks)). Needs a zone |
| `highest_atk` | `true` (card_kind MONSTER, `SK_DESTROY` on zone `MONSTERS`, no `pick`, no `target`): only the monsters with the highest final ATK among all of `who` are destroyed, ties included ([Highest ATK](#highest-atk)) |
| `except_self_name` | `true`: not a card with the same card id as the effect's own card (`run->cardId`). It applies in every zone (hand, Deck, GY and field), so it is the name-based form of `exclude_self`. A filter that is matched with no run (a Fusion Summon filter) refuses it. Trigger event filters and grant filters pass their owning card (`EffectFilter_MatchCardOwnedBy`), so the key works there too (`EFFECT_FILTER_EXCEPT_SELF_NAME`, `include/effect_skeleton.h`) |
| `attack_only` | `true`: a face-up monster in a monster zone that is not in Defense Position (`isDefending`, `EFFECT_FILTER_ATTACK_ONLY`). Needs a zone: a hand, Deck or GY entry never matches. Refused together with `defense_only` |
| `exclude_token` | `true`: not a Token monster. The only Token card in the card data is `MOON_TOKEN` (`tools/card_data_manifest.json`, `color` NORMAL, as the Tokens are); every token summon in the code uses it, so the check is the card id `== MOON_TOKEN` (`EffectFilter_MatchCard`, flag `EFFECT_FILTER_EXCLUDE_TOKEN` 0x4000). Matches in every zone. PG13 (Man-Thro' Tro') |
| `normal_summonable` (PG25) | `true` (card_kind `MONSTER`): a monster that can be Normal Summoned or Set: the color NORMAL or EFFECT, and `CardRequiresSpecialSummonOnly` (code_8043EF4_hooks.c, the placement lock) does not name it. Flag `EFFECT_FILTER_NORMAL_SUMMONABLE` |
| `level_rel_last` (PG25) | An integer from -12 to 12 (card_kind `MONSTER`): the base Level is LAST CARD's base Level + N. With no LAST CARD it matches nothing (the Special Summon gate reads it through `LevelRelSummonGateHolds`). Only on SK_SPECIAL_SUMMON from `DECK`, right after an SK_TRIBUTE. flags2 `EFFECT_FILTER2_LEVEL_REL_LAST`, `levelRel` |
| `deck_level_rel` (PG25) | A sub-filter object that carries `level_rel_last` (`deck_level_rel` on SK_TRIBUTE only, not nested): the candidate is a tribute only when the controller's Deck holds a sub-filter match whose Level is the candidate's Level + N (the candidate is LAST CARD for that match, `DeckHoldsWithLast`). flags2 `EFFECT_FILTER2_DECK_LEVEL_REL`, `subFilter` |
| `mentions` | `"<card name>"`: the card's description (all pages joined) contains the name, case-sensitive. The named card itself is not in the set. An id-set key, see [Id sets](#id-sets) |
| `mentions_or_named` | As `mentions`, and the named card itself is in the set too ("Dark Magician or a card that mentions it") |
| `coin_toss` | `true`: the description contains "coin" in any case. `--check-skeleton-sample` prints the cards in the set |
| `any_of` | A list of 2 to 4 sub-filters: the card matches at least one of them. A sub-filter takes only the static card-data keys `card_kind`, `type`, `types`, `attribute`, `level_min`, `level_max`, `atk_min`, `atk_max`, `def_min`, `def_max`, `card_id`, `name_contains` and `color`; any other key is a SystemExit. An id-set key too |

#### PRIOR COUNT

PG20: `EffectPriorCount` also holds `countFor[2]` and `stepMovedFor[2]`, the same two counts per turn duelist (index ACTIVE_DUELIST / INACTIVE_DUELIST). Every card-acting op notes the duelist it moved the card from (`NotePriorMoved(run, duelist)`), and `"count": "PRIOR"` with who `BOTH` draws `countFor[duelist]` for each duelist; any other who keeps the total `count`. Card Destruction is the pilot (a discard of both hands, then a draw of each duelist's own count).

`EffectRunCtx.prior` (an `EffectPriorCount`, [`effect_skeleton.h`](../include/effect_skeleton.h)) holds how many cards the run's latest card-acting step moved: destroy, banish, discard, return, send to the GY, and tribute (a cost). Each card the op actually moves adds one to `stepMoved`, and `EffectSkeleton_RunStep` clears `stepMoved` at the start of every step and copies it to `count` after a card-acting step, so a step that moves none sets it to 0. A step that is not card-acting leaves `count` as it was. A gate context keeps no storage (`prior` NULL).

`SK_STAGE` with `"amount": "PER_PRIOR_COUNT"` stages each monster or the owning card that many times. The stored s0 is the sentinel `EFFECT_STAGE_PRIOR_COUNT` (0; the generator refuses an amount of 0). A zero count is `NO_TARGET`, and the run goes on. The generator refuses it as the first step of an entry, and on any op but `SK_STAGE`. Pilots: Bazoo the Soul-Eater (banish, then SELF_TURN stages) and White-Horned Dragon (banish, then SELF_PERM stages).

#### PG20 hand and Deck blocks

Five pre-GX conversions (Card Destruction, Royal Tribute, Dust Tornado, Exchange, Painful Choice) use the new ops above and the PRIOR per-duelist count. The hand picks reuse the skeleton pick UI (`EffectSkeleton_PlayerPickHandCard`, `EffectSkeleton_PlayerPickOppHand`, `SelectExchangeHandCard`), and the Deck menu code of Painful Choice is shared with its skeleton op (`effect_skeleton_deck_pick.c`). The AI heuristic is `AiPickFromCandidates` (`effect_skeleton_ops.c`). No op opens a UI in an AI simulation (`gHideEffectText`).

Necrovalley (Royal Tribute's gate) is a Field Spell in the Spell & Trap row of its controller, so `SK_REQUIRE` `card_on_field NECROVALLEY` with `who` `SELF` reads a face-up copy there (`CardOnFieldFor`). The face-up test refuses a face-down (Set) Necrovalley (layout 142); the legacy check `Duel_FindBackrowCard(..., FALSE)` accepted it.

Refused hand Spells: a Spell from hand is placed face-up in the backrow before its activation is checked (`HandlePlayerBackrowAction`, the registry gate of `Effect_QueryShouldActivate`). A refused activation (Royal Tribute without Necrovalley, layout 138; Salvage with one Graveyard match, layout 130) plays the forbidden sound and leaves the card face-up in the backrow, with no effect. This is the existing behaviour for every skeleton Spell with a gate; it is not new in PG20.

#### Highest ATK

`"highest_atk": true` on a filter of `SK_DESTROY` (zone `MONSTERS`) is read by `DestroyHighestAtk` (`effect_skeleton_ops.c`). It takes the highest final ATK over the monsters that match the rest of the filter across every duelist of `who`, reads it once before any destroy, and then destroys only the matches at that ATK, ties included. `count` applies per duelist. Pilot: Bottomless Shifting Sand (`TRAP_ON_MY_STANDBY`, `count` ALL, both sides).

#### Special Summon marks

`gEffectSpecialSummoned[2][5]` (EWRAM, `asm/ram_map_ewram.s`) keeps one flag per fixed monster cell: TRUE while the monster in it was Special Summoned. It is set in `InitMonsterZone` (`duel_helpers.c`) for every special mode, tokens included, and carried by the hand placement in `code_8043EF4_hooks.c` when the monster moves between cells. It is cleared in `ClearZone__Replacement` (`code_803F02C_hooks.c`) and in `InitBoard__Replacement`. `effect_special_summon.c` holds the accessors. A monster moved by a vanilla `CopyCard` (a control switch, a swap) does not carry it. Pilot: Jowgen the Spiritualist (`special_summoned`).

#### Sent to the Graveyard

`ON_SENT_TO_GY` (the card's own send) and `TRAP_ON_CARD_SENT_TO_GY` (any card's send, read by a trap) both use `EFFECT_EVENT_ON_SENT_TO_GY`. The event is emitted by:

- `EffectEvent_EmitSentToGraveyard(zone)`, from `ClearZone__Replacement` before the wipe. The GY push has already happened (`ClearZoneAndSendMonToGraveyard`), so the card is in the Graveyard when the trigger runs, and still in its zone.
- `EffectEvent_EmitSentToGraveyardId(cardId, duelist, flags)`, from `Duel_MillTopDeckCards` after each card is pushed (`EFFECT_EVENT_SENT_FROM_DECK | EFFECT_EVENT_SENT_BY_EFFECT`). There is no zone.

The cause is set by the sender, not guessed: `EffectEvent_SetSentToGyCause(EFFECT_EVENT_SENT_BY_BATTLE)` around the battle sends (`battle_damage_hooks.c`), and `..._BY_EFFECT` around `Duel_DestroyZone`, `SendZoneToGraveyard` (the tribute, SK_SEND_SELF_TO_GY and SK_DISCARD steps), and the player discards in `duel_helpers.c`. The pending byte is `gSentToGyPendingCause` (`asm/ram_map_ewram.s`); the emit reads it and clears it. Other GY sends (for example the card-specific `ClearZoneAndSendMonToGraveyard` callers) report no cause, and a row with a `cause` key does not match them.

A zone cleared for a non-send is marked with `EffectEvent_ClearZoneNoSend(zone)` (the same `gSuppressSentToGyEvent` flag `CopyCard` sets for a hand copy): a return to the Deck or hand, a banish (`Duel_BanishZone`), a move to another zone, a control change, and a summon from the hand. The call sites are `grep -rn EffectEvent_ClearZoneNoSend src_custom`.

A row's `from` and `cause` keys are stored in its `summonMode` byte (the low three bits and `0x30`), so the table has no new column. The guard checks each group the row names; a row with neither key fires for every send. The target gate runs after the guard, and `ctx->zone` is NULL, so the controller is the event's owner.

#### Summon mode (`summon_mode`)

`EFFECT_EVENT_ON_SUMMON` carries how the monster was summoned in `ev.flags` (`EffectEvent_EmitSummon`, `include/effect_events.h`): `EFFECT_SUMMON_NORMAL` 0x01 (a Normal Summon, Tribute Summons included), `EFFECT_SUMMON_TRIBUTE` 0x02 (with NORMAL), `EFFECT_SUMMON_SPECIAL` 0x04, `EFFECT_SUMMON_FUSION` 0x08 (with SPECIAL) and `EFFECT_SUMMON_SYNCHRO` 0x10 (with SPECIAL). `PlaceMonsterFromId` (`duel_helpers.c`) sets the bits from the summon mode and `DuelSummonOpts.summonKind` (`DUEL_SUMMON_KIND_FUSION` in `FusionDuel_SpecialSummonResultWithMaterials`, `DUEL_SUMMON_KIND_SYNCHRO` in `SynchroDuel_Execute`); a Special Summon never reads the pending Tribute count. The player's hand placement (`sub_80449D8`, `code_8043EF4_hooks.c`) and the AI summon (`EmitAiSummonOnSummon`, `ai_tribute_hooks.c`) set them too. A card moved between cells is SPECIAL.

A manifest entry of ON_SUMMON or ON_OPP_SUMMON takes `"summon_mode"`: `NORMAL`, `TRIBUTE`, `SPECIAL`, `FUSION` or `SYNCHRO`. The row fires only when the event's bits include that mode (`EffectCond_SkelSelfSummoned` and `EffectCond_SkelOppSummon`, after the face-up check). The generator stores the bit in `EffectScript.summonMode` (`include/effect_scripts.h`); a row without the key stores 0 and fires on any summon, as before. Any other trigger refuses the key. PG13 adds `"summon_from"` to ON_SUMMON (with summon_mode `SPECIAL`: one of `HAND`, `DECK`, `GRAVEYARD`), which matches a Special Summon from that zone. The source is `ev.flags` bits `EFFECT_SUMMON_FROM_HAND` 0x20, `_DECK` 0x40 and `_GRAVEYARD` 0x80 (`include/effect_events.h`), set from `DuelSummonOpts.summonFrom` by the helpers that place the monster (`Duel_SpecialSummonFromHand*` hand, `Duel_SpecialSummonFromDeck*` Deck, `Duel_SpecialSummonFromGrave` and Monster Reborn Graveyard, and the skeleton `SK_SPECIAL_SUMMON` zone it took). A Special Summon that does not name its source carries 0 and matches no `summon_from` row, so a legacy path that is not listed fails closed. In the row the source bits share the summonMode byte with the tribute count (0xC0), which is read only on a TRIBUTE row (`SummonFromMatches`, `SummonTributeInfoMatches`).

#### Tribute summon record (`tributes`, `tributed_filter`)

An ON_SUMMON row with `"summon_mode": "TRIBUTE"` may also take `"tributes"` (the exact tribute count, 1, 2 or 3) and `"tributed_filter"` (a card-data filter that one card paid as a tribute must match). The row fires only if the record of the current Tribute Summon agrees; for example Moister Creature's "3 tributes" is `"tributes": 3`, and Celestia's "Tributing a Lightsworn monster" is `"tributed_filter": {"name_contains": "Lightsworn"}`. Both keys are refused without `summon_mode` `TRIBUTE`, on any other trigger (ON_OPP_SUMMON included), for a count outside 1..3, and for a filter that is not a non-empty object of card-data keys (`card_kind`, `type`, `types`, `attribute`, `level_*`, `atk_*`, `def_*`, `card_id`, `name_contains`, `color`; no `face_up_only`, `exclude_self`, `mentions`, `coin_toss`, `any_of` or other zone, owner or id-set keys).

Encoding (no table column): `tributes` goes in the `summonMode` byte's `0xC0` bits (`count << 6`: TRIBUTE + 1 = 66, + 2 = 130, + 3 = 194). The mode bits stay in `0x1F`, and the runtime masks them (`EFFECT_SUMMON_MODE_MASK`). `tributed_filter` is stored in the row's `eventFilter` (an ON_SUMMON row has no `event_filter`), as a filter index into `sEffectFilters`. PG13 adds `"tributes_min"` on ON_MY_SUMMON (summon_mode `TRIBUTE`, 1..3, exclusive with `tributes`): the same 0xC0 bits hold the minimum, and the guard (`EffectCond_SkelMySummon`, `TributesMinMatches`) passes when the summoned monster itself requires at least that many tributes (`GetNumRequiredTributes`, which Double Coston can lower) and the tribute record holds at least that many units, plus the Double Coston dark bonus unit when it qualifies (the legacy Precious Cards rule, kept). The record counts units: Kaiser Sea Horse 2, Soul Exchange credit 1, any other tribute 1 (player: `AddTributeCredit`, `PayTributesFromMonsterRow`; AI: `RecordAiTributeSummonTributes`, one unit per card). The AI's one-tribute Double Coston dark summon records the whole pending count under the Double Coston card.

The record (`src_custom/summon_tribute.c`, RAM `gTributeSummonTributedIds[3]` and `gTributeSummonTributedCount`, `asm/ram_map_ewram.s`) holds the cards paid for the current Tribute Summon in payment order, and the units paid (the units `gNumTributes` counts: Kaiser Sea Horse 2, Soul Exchange credit 1, AI Double Coston 2). Fill sites: `AddTributeCredit` (`permanent_effects/kaiser_sea_horse.c`, the player's field tribute in `MonsterActionMenu__Replacement`); `ApplyMonsterTributeFromFixedRow` (`soul_exchange.c`, the Soul Exchange opponent tribute); `PayTributesFromMonsterRow` (`duel_helpers.c`, `Duel_NormalSummonFromHand`: the Tribute Summon from a script or duel helper); `RecordAiTributeSummonTributes` (`ai_tribute_hooks.c`, before the vanilla AI action clears its zones). Reset: `ResetNumTributes` (mirrors `gNumTributes`), the start of an AI or script Tribute Summon, duel start (`code_803F02C_hooks.c`), and `ClearPendingTributeSummonCardId`, which runs after the summon event. The record is AI-backed (`ai_sim_effect_backup.c`).

The check is `SummonTributeInfoMatches` (`effect_skeleton_triggers.c`), run by `EffectCond_SkelSelfSummoned` after the mode check and before the target gate. A card past the three id slots still adds its units, so the count stays exact and only its id is lost. Rows with neither key behave as before.

#### Id sets

A filter may carry one id-set key (`mentions`, `mentions_or_named`, `coin_toss` or `any_of`); a second one is a SystemExit, and so is a set that matches no card. The generator compiles the key, at build time, from `tools/card_data_manifest.json` (name, type, attribute, level, ATK, DEF, color, and the description pages joined with a space). Each set is a sorted list of card ids (by id value, then name), emitted into `src_custom/generated/effect_scripts_table.inc` as `static const u16 sEffectIdSet<n>[] APPEND_RODATA` with a table `sEffectIdSets` of `{ids, count}` (index 0 is none). The `APPEND_RODATA` placement is the one the other generated tables use: a plain `.rodata` const is discarded at link time.

The filter row keeps the set index in `EffectFilter.idSet` (`include/effect_skeleton.h`) and sets `EFFECT_FILTER_HAS_ID_SET` (`0x1000`). `EffectFilter_MatchCard` ANDs the membership test with the row's other keys: `EffectIdSet_Contains` (`effect_scripts.c`) is a binary search of the sorted ids. Duplicate sets (the same ids) share one array.

The text matching is by substring of the description, so `mentions "Dark Magician"` also takes the text of cards that name Dark Magician Girl, Dark Magician of Destruction or The Dark Magicians. Pre-GX cards with no description are not in any text set. A Ritual Spell (`type` 23, `TYPE_RITUAL`) counts as a Spell for `card_kind`.

`--check-skeleton-sample` prints the size of each set the manifest builds, and the cards of each `coin_toss` set. The check refuses two id-set keys in one filter, a bad `any_of` sub-key, an empty set, and `attack_only` with `defense_only`.


### Controller

`who` is relative to the **controller** of the owning card, resolved in `ResolveController` (`effect.c`):

- Spell ACTIVATE: the active duelist.
- Trap ACTIVATE: the inactive duelist (traps resolve on the opponent's turn).
- IGNITION: the active duelist (`ResolveController` sets this for ACTIVATED rows; the zone comes from the monster menu).
- Monster and continuous triggers: the duelist whose field row holds the owning card. A trigger guard sets the zone, and `ResolveController` takes the duelist from that zone's row.

`SK_SEARCH`, `SK_ADD_FROM_GY` and `SK_SPECIAL_SUMMON` have no `who`. They always act on the controller.

### Pick rules

`"pick": true` is accepted only on `SK_DESTROY`, `SK_RETURN_TO_HAND` (zone `MONSTERS` or `SPELL_TRAP`), `SK_BANISH` (zone `MONSTERS`, `SPELL_TRAP` or `FIELD`), `SK_STAGE` (`PERM` or `TEMP`), `SK_ATK_SCALE`, `SK_BIND`, `SK_DISCARD` (who `SELF`, or who `OPP` with `picker`), `SK_RETURN_TO_DECK` (who `OPP` with `picker`), `SK_TRIBUTE` and, PG18, `SK_ADD_FROM_GY` (count 1..5, the Graveyard menu). The generator requires `count: 1` on the first three, `SK_STAGE`, `SK_DISCARD` and `SK_RETURN_TO_DECK`; `SK_BIND` has no `count`. `"picker"` (`SK_DISCARD` and `SK_RETURN_TO_DECK` only) is accepted only with `"pick": true` on who `OPP`, with the value `SELF` or `OPP`; a who `SELF` pick takes no `picker`, and a who `OPP` pick must name one. `SK_RETURN_TO_DECK` with pick takes no `filter`. `SK_TRIBUTE` takes `count` (1..5, default 1) monsters with or without pick: a pick asks for each monster in turn.

- **Hand row (`SK_DISCARD`):** the human's hand is fixed row `PLAYER_HAND` (4). The cursor starts on the first hand card, and the candidates are the controller's hand cards, read through `ExpandedHand_GetPlayerHandZone`. `EffectSkeleton_PlayerPickHandCard` (`effect_skeleton_pick.c`) puts the cursor on that row itself, because `Duel_EnterPickZoneTargeting` scans only the four field rows. A cancel (B) returns `DUEL_ACTION_CANCELLED`.
- **Automatic discard (`SK_DISCARD`):** the first non-monster in hand by column. With only monsters, the monster of lowest base ATK (card data), the lowest column on a tie. The same automatic choice runs where the cursor does not open.
- **Opponent-hand picks (PG8):** `SK_DISCARD` and `SK_RETURN_TO_DECK` with `who` `OPP` and `pick`. The bit `EFFECT_STEP_PICKER_OPP` (0x40 in a1, `effect_skeleton.h`) marks `picker` `OPP`; a clear bit is `picker` `SELF`. The candidates are the cards of the opponent's hand (gods skipped for the Deck return). Who chooses:
  - `picker` `SELF`, human controller: the revealed opponent hand (`SelectExchangeHandCard`, the legacy Confiscation UI). No cancel: a card must be chosen. A discard then shows the result screen (`ShowExchangeOpponentHandResult`). `EffectSkeleton_PlayerPickOppHand` in `effect_skeleton_pick.c`.
  - `picker` `SELF`, AI controller: `AiPickFromCandidates` (`effect_skeleton_ops.c`), the highest base ATK monster of the opponent's hand, else the first card by column. No hand-value heuristic exists in the repo; the legacy AI was random.
  - `picker` `OPP`, human opponent: the player's own hand through the hand cursor (`EffectSkeleton_PlayerPickHandCard`). A cancel re-opens the pick: the discard is mandatory.
  - `picker` `OPP`, AI opponent: `AutoDiscardZone`, the automatic discard (first non-monster, else the lowest ATK monster).
  - The gate counts the opponent's hand (at least `count`), as the other pick gates do. A second step that finds an empty hand is `NO_TARGET` and does not stop the row.
- **Automatic tribute (`SK_TRIBUTE`):** each of `count` tributes is the controller's monster of lowest final ATK that matches the filter (ties: lowest column). Gods are skipped.
- **Costs and the cursor:** a cost pick follows the same cursor rule as the other picks. `ShouldAskPlayer` does not check the turn, so a Trap the human controls whose entry runs on the AI's turn (`TRAP_ON_OPP_TURN_START`) opens the cursor for its costs too.

- **When the cursor opens:** the effect's controller is the human player, on either turn (the turn does not matter), and the AI simulation is not running (`gHideEffectText` is off). Both must hold.
- **Who gets the automatic choice:** any effect the AI controls, on either turn, and the AI simulation. The automatic version takes **one** target, whatever `count` says (the generator requires `count: 1` on a pick step anyway). `AutoPickZone` (`effect_skeleton_ops.c`) looks at the two sides in turn and returns the first match:
  - Destroy, return, banish and bind: the **opponent's** side first, then the controller's. The opponent's side is first for harmful steps.
  - `SK_STAGE` with a positive `amount`: the **controller's** side first. A negative `amount` takes the opponent's side first.
  - Each side is in the automatic order of its zone kind (monsters by final ATK, then backrow by lowest column). `who` limits which sides are searched.
- **Candidates:** matching zones of `who`, in the same order, capped at `EFFECT_SKEL_PICK_MAX` (20). Destroy, return and banish skip gods; bind does not. Stage candidates must be face-up for effects ([Face-up for effects](#face-up-for-effects)).
- **BOTH with the cursor:** one cursor choice covers both sides. The duelist that owns the chosen zone performs the act. The cursor's candidates come from both sides (`CollectPickCandidates`).
- **Cancel, IGNITION:** a cancelled cursor pick on an IGNITION entry aborts the whole effect. `EffectScript_RunAsCancellable` stops at the step and returns `DUEL_ACTION_CANCELLED`, so later steps do not run. `EffectOp_RunScript` passes that up, `Effect_TryActivate` returns `EFFECT_DISPATCH_CANCELLED`, and `ActivateMonsterEffectBody` (`monster_effect_hooks.c`) returns without `MarkMonsterEffectUsed`. The monster gets no usage mark and no `lock_after_activation` lock, and an entry with `EFFECT_FLAG_OPT` gets no OPT mark (`EffectRunPipeline` marks OPT only on OK).
- **Cancel, ACTIVATE:** the step ends with `NO_TARGET` and the later steps still run. This is the open limitation below.

Pick state is kept in EWRAM through the RAM map. A nested pick saves and restores the outer chosen and cancelled values (`effect_skeleton_pick.c`).

`SK_BIND` uses the same cursor flow. A cancelled bind pick, or one with no candidates, destroys the binder ([Target binding](#target-binding)).

### Activate gate

ACTIVATE and IGNITION use `EffectCond_SkeletonGate`, and so do the gated monster and Standby triggers ([Target gate](#target-gate)). It runs `canActivate` first. Then it checks every step before `END`. Any targeting step with no target refuses the whole activation. The check counts targets only and never opens the cursor. The steps it counts are `SK_DESTROY`, `SK_RETURN_TO_HAND`, `SK_BANISH` (with its zone), `SK_SEARCH`, `SK_ADD_FROM_GY`, `SK_SPECIAL_SUMMON`, `SK_DISCARD` (a `pick` one needs the hand it picks from, the controller's or with `who` `OPP` the opponent's, to hold `count` cards), `SK_TRIBUTE` (`count` monsters of the controller), `SK_SEND_SELF_TO_GY` (the owning card on the field), `SK_REQUIRE` (each condition), `SK_BIND` (monsters of `who`, face-down and gods included) and `SK_REMOVE_COUNTER` (the owning card needs `count` counters), `SK_CHANGE_LP_PER_COUNT` (at least one card counted in `zone`), `SK_FUSION_SUMMON` (a feasible recipe, and a free monster zone; see [Fusion Summon](#fusion-summon)), `SK_TAKE_CONTROL` (a switchable monster of the other side, and a free monster zone on the controller's side, counting a zone an earlier step freed; `END_OF_TURN` also needs a free return slot), `SK_SWAP_CONTROL` (one switchable monster on each side). Every other step always passes, including `SK_STAGE` (all modes), `SK_ADD_COUNTER`, `SK_CHANGE_LP` and `SK_DESTROY_AT_END_PHASE`. `SK_SPECIAL_SUMMON` into a full monster row passes when an earlier step of the entry sent a monster of that row to the GY ([Target gate](#target-gate)). So a cost step is placed first in its entry, and an activation whose cost cannot be paid is refused before anything runs.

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
- [x] Skeleton triggers (ACTIVATE, IGNITION, PERMANENT, ON_SUMMON, ON_DESTROYED, ON_BATTLE_DESTROYED, ON_STANDBY, ON_END_PHASE, ON_OPP_ACTIVATE, TRAP_ON_ATTACK and the TRAP_ON_* trap events) and registry-driven menu gates
- [x] Human cursor pick for field ops (`"pick": true`)
- [x] Six pilot conversions: Blue-Eyes Alternative White Dragon, Doom Virus Dragon, Vision HERO Increase, Reptilianne Gardna, Stardust Dragon, Gravekeeper's Chief
- [x] Costs and conditions (S3): discard as a cost (`SK_DISCARD` pick), tribute (`SK_TRIBUTE`), send the owning card to the GY (`SK_SEND_SELF_TO_GY`), pay half LP (`SK_CHANGE_LP` HALF), and the gate-only `SK_REQUIRE`. Pilots: Raigeki Break, Solemn Judgment (Armed Dragon LV5 stays in C)
- [ ] Migrate remaining LynJump/custom effects onto `struct Effect` rows (escape hatch = custom op)
- [ ] Next ≥10: coin/draw/discard composites (Cup of Ace, Graceful Charity, Card Destruction) or OPT/battle surfaces
- [ ] Full TCG-style chain / Speed (still non-goal for early phases; activate latch is lightweight only)
- [ ] Extra Deck model (Xyz / Link / Synchro) — deferred engine surface
- [ ] Costs other than LP, discard, tribute and send-self (banish as a cost)
- [ ] Deck and GY pick menus (`SK_SEARCH`, `SK_ADD_FROM_GY`, `SK_SPECIAL_SUMMON` take the first match today)
- [x] RULE flags: passive monster flags (see [RULE flags](#rule-flags))
- [x] Two skeleton entries per card (see [Two effects on one card](#two-effects-on-one-card))
- [x] Target gate on the monster and Standby triggers, with `fires_without_target` for rows that fire with no target (see [Target gate](#target-gate))
- [x] `SK_STAGE` `TURN` / `SELF_TURN`: stages until the End Phase (see [Turn stages](#turn-stages-until-the-end-phase)). Pilots: Silent Swordsman LV3 and LV5, Theinen the Great Sphinx, Thousand Energy
- [x] `NO_TRAPS_ON_YOUR_TURN` RULE flag: the Trap lock of Sorcerer of Dark Magic (was `OPP_CANNOT_ACTIVATE_TRAPS`)
- [x] Spell Counters on monster zones (`SK_ADD_COUNTER` / `SK_REMOVE_COUNTER`; Breaker the Magical Warrior)
- [x] Delayed destroy at the End Phase, `SK_DESTROY_AT_END_PHASE` (Triangle Power)
- [x] Target-bound rules: lock a chosen monster while the binder is face-up, `SK_BIND` (Nightmare Wheel)
- [ ] `CANNOT_BE_DESTROYED_BY_EFFECT` RULE flag: needs a check in `Duel_DestroyZone` and `ShouldBlockEffectOnZone` (`card_passive_hooks.c`)
- [ ] Counters on spell and trap zones (a Spell Counter on a face-up Spell or Trap, for cards like Royal Magical Library). Today `SK_ADD_COUNTER` only works on monster zones
- [x] `ON_SPELL_ACTIVATED` trigger for counter cards like Royal Magical Library (place a counter each time a Spell Card is activated). `ON_OPP_ACTIVATE` fires only for the side that did not activate, so it cannot serve both sides. Done as `ON_ANY_SPELL` (Royal Magical Library, Skilled Dark and White Magician, Silent Magician LV4); the counters on Spell zones are still open (next item)
- [ ] Skill Drain for skeleton ops: Skill Drain is consulted only by the monster Effect command (`ActivateMonsterEffect__Replacement`, `monster_effect_hooks.c`), so skeleton triggers and steps are not negated by it
- [ ] Cancel for spells: a cancelled pick on an ACTIVATE (spell or trap) entry must abort the entry like an IGNITION does (see Limitations)
- [x] Conditions beyond target counts (`SK_REQUIRE`: LP, hand and graveyard counts, a face-up card on the field)
- [x] Until-the-End-Phase stages (`SK_STAGE` `TURN` / `SELF_TURN`)
- [ ] Delayed effects other than the End Phase destroy and the TURN stage
- [ ] Extra Deck summon action
- [ ] Trap-window templates (a trap ACTIVATE entry opens its own window)
- [ ] Cancelled picks and blocked steps must not count as an activation, for ACTIVATE entries (see Limitations)
- [x] S6b: attack-target rules `CANNOT_BE_ATTACKED` (a monster may grant it to its other Spellcasters) and `MUST_BE_ATTACKED` (a bound target; `SK_BIND` `until: END_OF_TURN` for a Trap); the attack triggers `ON_ATTACK_DECLARED` (with the `EVENT` target and `face_down_only` / `defense_only` filters) and `ON_ATTACKED` (`timing` AFTER_DAMAGE); `SK_COIN`; `SK_ATK_SCALE` `ZERO` (battle only). Pilots: Magician's Valkyria, Raregold Armor, Staunch Defender, Paladin of White Dragon, Marshmallon, Fairy Box (see [Attack triggers](#attack-triggers))

## Limitations & Bugs

- **Trap LP triggers count LP paid as a cost.** `TRAP_ON_DAMAGE_TAKEN` listens to `ON_LP_LOSS`, and cost payments such as Solemn Judgment's half-LP (`Duel_ChangeLp`) emit it too. Battle damage does not. A cost-payment exclusion is not built.
- **`TRAP_ON_DIRECT_DAMAGE_TAKEN` and `TRAP_ON_BATTLE_DAMAGE_DEALT` do not fire in the AI simulation.** `ON_BATTLE_DAMAGE` is skipped under `gHideEffectText`, as the old Robbin Goblin hook was.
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

- **The gate reads the board before the steps run.** For the gated monster and Standby triggers it reads the board at the event, as the ACTIVATE gate does. A step can use up a target that a later step needs; the gate does not model that, except that a monster sent to the GY by `SK_SEND_SELF_TO_GY` counts as a freed zone for a later `SK_SPECIAL_SUMMON` ([Target gate](#target-gate)).
- **Cancelled picks on ACTIVATE entries still count as an activation.** Only an IGNITION aborts on a cancelled pick ([Pick rules](#pick-rules)). For a spell or trap ACTIVATE entry, `EffectScript_RunAsCancellable` turns the cancelled step into `NO_TARGET`. The later steps run, `SK_DESTROY_SELF` still destroys the spell, and `EffectRunPipeline` marks OPT, because `EffectOp_RunScript` returns `DUEL_ACTION_OK` unless the duel ended. Only `BLOCKED` stops the loop, and that is still reported as OK. Not fixed for ACTIVATE (`effect_scripts.c` ~317–345, `effect.c` ~201–221 and ~236–258). This includes a cost pick (`SK_DISCARD` or `SK_TRIBUTE` with the cursor): the later steps still run. An abort is not made, because a backrow Trap is turned face-up before its steps (`EffectOp_RunScript`), so an abort would leave it face-up and not sent to the GY.
- **`SEARCH`, `ADD_FROM_GY` and `SPECIAL_SUMMON` pick the first match automatically.** Deck matches come from the top, GY matches newest first, hand matches from the lowest column. There is no deck or GY menu (`effect_skeleton_ops.c` `FindDeckIndex`, `FindGraveyardIndex`).
- **The activate gate reads the board before any step runs.** A later step's target can be used up by an earlier step, and the gate does not model that. Trigger guards never check targets (`effect_skeleton_triggers.c`).
- **`ON_OPP_ACTIVATE` only sees activations that pass through `ActivateSpellEffect`.** That is spells, plus the two traps that call it (Dust Tornado, Ring of Destruction). `EffectEvent_EmitCardActivate` is called only at `spell_effect_hooks.c:233`. Ordinary trap activations do not emit.
- **`ON_END_PHASE` and `ON_STANDBY` come from one event.** Both use `EFFECT_EVENT_ON_TURN_STANDBY`, emitted from `EffectEvent_OnTurnBoundary` after `WhoseTurn` has switched (`turn_effect_hooks.c:427`). END_PHASE checks the duelist whose turn just ended. STANDBY checks the duelist whose turn starts.
- **`ON_SUMMON` fires for every summon mode, and ignores face-down Sets.** `EFFECT_EVENT_ON_SUMMON` is emitted for Normal, Special and cursor placements alike, so a Special Summon also runs an `ON_SUMMON` entry. The manifest comment on Breaker says "Normal Summoned", which the code does not enforce. `EffectCond_SkelSelfSummoned` requires a face-up-for-effects zone, so a face-down Set does not fire it, and an attack-position Normal Summon does.
- **Trap ACTIVATE entries need the trap's vanilla window.** The row is reached from the trap's own handler (`trap_effects_hooks.c:217`). The trap window, its timing and its trigger still come from vanilla code.
- **`who: BOTH` with `pick` gives one choice across both sides with the cursor, and one target without it.** The cursor offers candidates from both duelists. Without the cursor (AI, AI simulation) the step takes one target, from the side the order in [Pick rules](#pick-rules) puts first. It does not take one from each side.
- **The AI does not read skeleton steps.** `AiMod_EffectSemantics` reads only `EffectMeta_GetCategory` (`ai_modifiers.c:596`). Skeleton rows have category `NONE` unless the entry sets `meta`.
- **The player spell gate runs before the spell's zone is set.** The gate in `code_8043EF4_hooks.c` (~1413) runs before `gSpellEffectData.row1/col1` are written (~1484–1486). At gate time `ResolveController` and `run->source` read the previous spell's data. `exclude_self` and other source-based checks are therefore unreliable for SPELL entries there. Found in T4.
- **`exclude_self` and `face_up_only` on deck and GY entries.** Both compare against the zone pointer, and deck or GY entries have no zone. `exclude_self` never excludes them (use `except_self_name`, which compares card ids, for a name-based exclusion there). `face_up_only` rejects them all (`EffectFilter_MatchCard`, `SlotMatches`).
- **Spells in the vanilla spell-effect table range never reach the registry.** `spell_effect_hooks.c` (~249–253) returns before `EffectDispatch_TryActivate` (~255) when `spellEffect` is between `SPELL_EFFECT_FOREST` and `SPELL_EFFECT_YAMI`. None of the six pilots is affected, because all are monsters.
- **OPT is keyed per script entry, cleared at every turn boundary, and holds 48 marks.** `EffectOptKey` (`effect.c`) keys a generated row by its script index, so each entry of a card has its own mark. Hand-written rows keep the card ID. Copies of a card still share their entry's mark. An IGNITION with `"opt": false` has no `EFFECT_FLAG_OPT`, so it never sets a mark and its only limit is what its steps need (Breaker: its counters). `EffectEvent_OnTurnBoundary` clears the table on every turn change, for both duelists. After 48 distinct keys in one turn, `EffectOpt_MarkUsed` silently drops new marks (`effect_events.c`, `EFFECT_OPT_MAX_CARDS` in `include/effect_events.h`).
- **RULE flags are fixed per card.** No flag has a condition or a target, and only the listed check sites read them. A target-bound rule is the exception: a binding, not a flag ([Target binding](#target-binding)). A grant (a Spell or Trap row with `grant`) is the other exception ([Grants and global locks](#grants-and-global-locks))..
- **Attack triggers and the target rules.** The AI's target choice is vanilla: it picks a monster and the attack code refuses an illegal one. `AiDecision_AttackTargetRefused` drops those actions from the candidates in `AiDecision_ApplyVanillaPriorityFixes`, which `AiDecision_PickAction` runs for both the vanilla and the smarter AI. `CANNOT_BE_ATTACKED` on every opposing monster makes the opponent's attacks impossible (a direct attack needs an empty row), as the printed text implies.
- **STAUNCH DEFENDER** binds from the next attack declaration. The attack in progress keeps its target. Its pick is a human cursor pick inside the attack window (`PickOneField`), which is not yet verified on a screenshot.
- **Attack triggers do not run on the trap pass-through of Draining Shield or the Call of the Haunted resume**, which are not declarations of their own.
- **Fairy Box's coin** shows the trap's popup on tails too (SHOW_TEXT runs before the coin). Its just-set rule (not on the turn it was Set) is gone with the legacy hook; the generic trap window decides.
- **Legacy monsters still use hand-written ID lists.** Registry rows bypass them, but monsters without a registry row still depend on the lists in `MonsterActionMenu__Replacement` (`monster_effect_hooks.c`, ~2337).

- **ATK scale is kept apart from Riryoku.** `SK_ATK_SCALE` writes its own store (`gEffectAtkScaleDelta`, `effect_atk_scale.c`) so that a doubled or halved monster keeps the change across the End Phase, as the printed text needs. The Riryoku store is still cleared at the End Phase (`ClearAllRiryokuAtkDeltas`), as before. The AI simulation does not restore either store.
- **Attack-trap halving is recorded per trap card id.** Two Mirror Walls on the field share one record per monster: the first to leave undoes the change of both (`EffectAtkScale_OnZoneCleared`).
- **Sent-to-GY is also reported for a card that leaves for the Deck or is banished from a field zone.** The legacy Skull Invitation hook reported those too (the printed text says Graveyard). Keeping the old detection was the brief's rule; a fix would need the destination at `ClearZone`.

