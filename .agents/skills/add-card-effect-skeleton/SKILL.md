---
name: add-card-effect-skeleton
description: "Use when adding or reworking a custom card effect in this repo. Default choice: write one skeleton entry (a manifest script entry with a trigger and ordered SK_ steps) instead of a per-card C file. Covers the trigger choice, the entry format, the checks, the legacy wiring to remove when converting, and when to fall back to C."
---

# Add Card Effect Skeleton

Use this skill first for any new or reworked card effect. A skeleton entry needs no per-card C, no LynJump and no dispatch edit. The generator emits the step table and the registry rows from `tools/effect_scripts_manifest.json`.

Full reference: [documentation/effect-data-system.md](../../../documentation/effect-data-system.md#skeleton-effects) (triggers, ops, filter keys, pick rules, gates, limitations).

## When To Use

- The card is a new effect, or an existing one is dead, stubbed or partial.
- The text is one trigger plus ordered steps: draw, LP, mill, discard, destroy, return to hand, banish, search, add from GY, special summon, stage (perm / temp, face-down monsters too with `include_face_down`), or negate on an opponent's activation.
- The text adds one of the built blocks: Spell Counters on a monster (`SK_ADD_COUNTER` / `SK_REMOVE_COUNTER`), a destroy at the End Phase of what the card boosted (`SK_DESTROY_AT_END_PHASE`), or a monster bound to a continuous spell that cannot attack or change its position (`SK_BIND`). Their keys are in [Skeleton ops](../../../documentation/effect-data-system.md#skeleton-ops).
- The card is a monster, spell or trap whose effect fits a trigger in the table below.
- The card has a passive flag (cannot attack, piercing, direct attack, cannot activate Traps, and so on). Use a `RULE` entry; see step 2.

A card has one effect. It may have a second entry only when it needs both, e.g. a restriction plus an effect (see [Two effects on one card](../../../documentation/effect-data-system.md#two-effects-on-one-card)). The generator allows at most two entries per card.

If the text does not fit, see "When NOT To Use".

## Steps

1. **Pick the trigger.** Use the trigger table in `effect-data-system.md`. It sets the card kinds, when the effect fires, the guard and the OPT behaviour. Only ACTIVATE and IGNITION refuse on missing targets. An IGNITION that resolves also goes through `MarkMonsterEffectUsed` (`monster_effect_usage.c`): once-per-turn usage and `lock_after_activation` (the monster is locked for the turn) apply after it runs.
2. **Write one entry** in the `"scripts"` array of `tools/effect_scripts_manifest.json`. The pilot entries at the end of that array are working examples. Use only the keys the trigger accepts (`trigger`, `kind`, `steps`, `opt`, `show_text`, `stays_on_field`, `fires_without_target`, `meta`, `canActivate`, `afterSteps`). Put any design note in `tools/effect_scripts_notes.json` under the cardId, not on the entry (the generator refuses `comment`). Do not write `SHOW_TEXT`, `SK_DESTROY_SELF` or `END` yourself; the generator adds them.
   - **Passive flag:** write a `RULE` entry with no steps. The monster flags are `PIERCING`, `CANNOT_ATTACK`, `EXTRA_ATTACK`, `DIRECT_ATTACK`, `CANNOT_BE_DESTROYED_BY_BATTLE`, `CANNOT_CHANGE_POSITION`, `UNTARGETABLE_BY_SPELLS`, `NO_TRAPS_ON_YOUR_TURN` (Sorcerer of Dark Magic's Trap lock), `ATTACK_ONLY_IF_ALONE` and `EXTRA_ATTACK_MONSTERS_ONLY`. `NO_TRAPS` and `NO_SPELLS` are activation locks for any card kind. A Spell or Trap with `"grant": {"who", "filter"}` gives its monster flags to the matching face-up monsters (Gravity Bind, Dragon's Rage). Example (Servant of Catabolism):

     ```json
     { "cardId": "SERVANT_OF_CATABOLISM", "trigger": "RULE", "rules": ["DIRECT_ATTACK"] }
     ```

     The flag table and its limits are in [RULE flags](../../../documentation/effect-data-system.md#rule-flags).
   - **While condition:** any entry with a trigger (RULE included) may add one `"while"` key (`field`, `self_position`, `opp_only_defense`, `opp_only_faceup_atk_min`, `self_hand_and_backrow_empty` or `opp_turn`); the row or the RULE flags count only while it holds ([While conditions](../../../documentation/effect-data-system.md#while-conditions)).
   - **Two effects:** a second entry for the same card is allowed only as described above. Give its steps their own array (the generator names them `s<CARD>Steps` and `s<CARD>_2Steps`). Two IGNITION or ACTIVATE entries, or two entries with the same trigger, are refused.
   - **Once per turn:** an IGNITION is once per turn unless it says `"opt": false` (Breaker's counter is its only limit). ON_STANDBY and ON_END_PHASE rows run once per face-up copy on their own; do not write a loop for copies.
   - **Bind:** `SK_BIND` needs an ACTIVATE entry with `"kind": "SPELL"` and `"stays_on_field": true`. The generator refuses it otherwise. Its `rules` take any monster zone flag (not `NO_TRAPS` or `NO_SPELLS`).
   - **Gated triggers:** ON_SUMMON, ON_STANDBY, ON_END_PHASE, ON_BATTLE_DESTROYS, ON_BATTLE_DAMAGE, ON_ANY_SPELL, ON_OPP_SUMMON, ON_OPP_ACTIVATE, ON_DESTROYED and ON_BATTLE_DESTROYED run the target gate, so a row fires only when its steps have a target. Add `"fires_without_target": true` only when the row must fire with no target (the list is in [Target gate](../../../documentation/effect-data-system.md#target-gate)).
- **Turn stages:** `SK_STAGE` mode `TURN` (monsters of `who`) or `SELF_TURN` (the owning card) lasts until the End Phase ([Turn stages](../../../documentation/effect-data-system.md#turn-stages-until-the-end-phase)).
- **Counters and delayed destroy:** `SK_ADD_COUNTER` / `SK_REMOVE_COUNTER` act on the owning monster only (`count`, `max`, `stages`). `SK_DESTROY_AT_END_PHASE` takes `who` and `filter` and nothing else. Keys and limits are in [Skeleton ops](../../../documentation/effect-data-system.md#skeleton-ops).
   - **Fusion Summon by a Spell:** `SK_FUSION_SUMMON` (ACTIVATE SPELL, no `stays_on_field`): `from` (a list of `HAND`, `FIELD`, `GRAVEYARD`), `materials` (`SEND` default or `BANISH`), `filter` on the Fusion result. The player's Extra Deck gates the recipes, as Polymerization's. Keys are in [Skeleton ops](../../../documentation/effect-data-system.md#skeleton-ops) and [Fusion Summon](../../../documentation/effect-data-system.md#fusion-summon).
   - **Equip Spell:** `SK_EQUIP` (ACTIVATE SPELL with `stays_on_field: true`, the entry's only step): `who` (`SELF` default, `OPP`, `BOTH`), `filter` (a monster), `pick`, `amount` (0..5 stages, 1 = 500 ATK and DEF), `rules` (zone flags, as `SK_BIND`); at least one of `amount` or `rules`. Keys and lifetime are in [Equip Spells](../../../documentation/effect-data-system.md#equip-spells).
   - **LP from a formula:** `SK_CHANGE_LP_PER_COUNT` (LP per counted card: `who`, `count_who`, `zone`, `each`) and the `SK_CHANGE_LP` amounts `{"from": "LAST_CARD", ..., "mul": 1..1000}` (any multiplier) and `{"from": "ATTACKER", "stat": "ATK", "sign"}` (TRAP_ON_ATTACK only). Keys are in [Skeleton ops](../../../documentation/effect-data-system.md#skeleton-ops).
   - **Face-up checks:** a skeleton guard or filter that asks "is this face-up?" must use `EffectZone_IsFaceUpForEffects` (`effect_zone_state.c`), not `isFaceUp`. An attack-position summon keeps `isFaceUp` 0 until the End Phase. The legacy `effect_conditions.c` does not use the helper.
3. **Check the filter names.**
   - `card_id` must be a constant in `include/constants/card_ids.h`. The generator rejects unknown names.
   - `name_contains` is a printable-ASCII substring of the card name, matched at runtime with `Duel_CardNameContains`. Check it against the real names of the cards it should match. Do not guess.
4. **Regenerate.** `make` regenerates `src_custom/generated/effect_scripts_table.inc` and `effect_registry.inc` when the manifest changes. To run the generator alone: `python3 tools/generate_effect_scripts.py`. To check the skeleton samples without writing files: `python3 tools/generate_effect_scripts.py --check-skeleton-sample`.
5. **Build.** Run `make` (full ROM build). Fix any failure before going on.
6. **Test.** Run `make test-host`. Add or extend a test in `tests/host/test_effect_skeleton_pilots.py` for the new entry when it has a non-obvious target order or gate.
7. **Remove legacy wiring** if you are converting an existing card (checklist below).
8. **Update the card text.** Edit the printed text for the card in `tools/card_data_manifest.json` (`description.pages` and `effect_texts`). Make it describe only what the entry does. `make` regenerates the description and activation-text includes from that file.
9. **Tally.** Update `src_custom/card_effect_tally.md` for any hook-side file you removed or added.

## Legacy Checklist (when converting)

Remove each of these that the card had. Leaving one behind can run the old code next to the registry row.

- **Dispatch cases:** the card's case in `src_custom/spell_effect_hooks.c` or the generated `src_custom/generated/spell_effect_dispatch_cases.inc`, and the matching trap case in `src_custom/trap_effects_hooks.c`.
- **Permanent override rows:** the card's entry in `sPermanentEffectOverrides[]` (`src_custom/permanent_effect_hooks.c`).
- **Monster branches:** the card's `CanActivate*` and `Activate*` branches in `src_custom/monster_effect_hooks.c` (`CanActivateMonsterEffect` and `ActivateMonsterEffectBody`).
- **ID allow-lists:** the card's ID in the hand-written lists in `MonsterActionMenu__Replacement` and `CanActivateMonsterEffect`. A registry row does not need them.
- **Event subscriptions:** any `EffectEvent_Subscribe` call for the card's trigger (for example in a `*_EnsureInit` function). The registry row now handles the event, so a leftover subscription can run the effect a second time.
- **Cursor states:** the card's `DUEL_CURSOR_<CARD>_TARGET` define (`include/<card>.h`), its `case` labels in `code_8043EF4_hooks.c` (the A-button and B-button handlers), and its Begin / Try / Cancel functions. A skeleton pick runs on `DUEL_CURSOR_PICK_ZONE` through `effect_skeleton_pick.c`, so none of these is needed.
- **Activated-backrow list:** the card's `IsActivated<Card>Zone` check in `duel_activated_backrow.c`. A `stays_on_field` ACTIVATE entry is covered by `Effect_CardStaysOnField` (through `Duel_ZoneIsNonSelectableActivatedBackrow`), so the card needs no entry there.
- **GetSpellType lists:** the card's ID in the `NORMAL` list of `GetSpellType__Replacement` (`card_hooks.c`). `stays_on_field` returns NORMAL on its own. Other spells on the list still need it.
- **AI remain-on-field list:** the card's ID in `SpellShouldRemainOnFieldAfterActivation` (`ai_spell_hooks.c`). `stays_on_field` covers it.
- **Spell dispatch generator stems:** the card's `spell_effects/` or `trap_effects/` file, and any stem of it in the lists at the top of `tools/generate_spell_effect_dispatch.py`. After you delete a spell effect file, run `make` and check that `src_custom/generated/spell_effect_dispatch_cases.inc` no longer has its case. The dispatch stamp does not notice a deleted file (`SPELL_EFFECT_SOURCES` is a parse-time wildcard), so if the case is still there, run `python3 tools/generate_spell_effect_dispatch.py` and check the diff.
- **Spell trap-response list:** the card's entry in `SpellHandlesOwnTrapResponse` (`src_custom/spell_effect_hooks.c`), if present.
- **Bespoke files:** the card's file under `src_custom/activated_effects/`, `permanent_effects/`, `spell_effects/` or `trap_effects/`, and its prototypes and includes.
- **Passive lists:** the card's ID in `sPiercerIds` (`src_custom/battle_effects/simple_piercers.c`), and any per-card direct-attack check such as `CanNightmareHorseAttackDirectly` (`code_8043EF4_hooks.c`) or `CanMucusYolkAttackDirectly` (`ai_attack_hooks.c`). A RULE entry replaces them. Remove the card's `card_passives/` file too.
- **Card text:** remove any printed clause the entry does not do. Do not keep text the code no longer runs.

Check each place with `grep -rn "<CARD_CONST>" src_custom include`.

## When NOT To Use

Fall back to a hand-written effect when the card needs a step the vocabulary lacks. Examples in the current code:

- coin flips, dice, equip spells, field-spell terrain changes
- counters on a spell or trap zone (Spell Counters work on monster zones only), or a counter placed by an "each time a Spell is activated" trigger
- Fusion, Ritual, Synchro or Xyz procedures (these stay summon procedures, not effects)
- damage-step-only modifiers, copying names or effects, choose-one menus
- costs other than discard (`SK_DISCARD` pick), tribute (`SK_TRIBUTE`), send-self-to-GY (`SK_SEND_SELF_TO_GY`) and half LP, until-end-of-turn effects, and delayed effects other than the End Phase destroy
- a RULE flag outside the list in step 2, or one that needs a condition other than the ones the flags already have. A lock on a chosen monster is `SK_BIND`, not a flag, and only its two rules are wired
- a condition beyond "the targets exist"

**Escape hatch:** keep the card in the same manifest but write hand-authored functions. An `"effects"` row names a `condition`, `cost`, `target` and `operation` in C (`Cond_*`, `Op_*`, `EffectOp_*`). A script entry can name `canActivate` and `afterSteps` functions. Either way there is still no LynJump per card. The C functions go in the card's hook file under `src_custom/*_effects/`.

## Validation

- `make` must pass (`validate-before-reply`).
- `make test-host` must pass. The baseline failures are the ones already recorded before your change.
- `python3 tools/generate_effect_scripts.py --check-skeleton-sample` must pass when you touch the generator or the trigger table.
- After a deliberate change to a generated golden, run `make update-goldens` only if the brief says so, and commit `tests/goldens/`.
