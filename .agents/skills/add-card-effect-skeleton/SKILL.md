---
name: add-card-effect-skeleton
description: "Use when adding or reworking a custom card effect in this repo. Default choice: write one skeleton entry (a manifest script entry with a trigger and ordered SK_ steps) instead of a per-card C file. Covers the trigger choice, the entry format, the checks, the legacy wiring to remove when converting, and when to fall back to C."
---

# Add Card Effect Skeleton

Use this skill first for any new or reworked card effect. A skeleton entry needs no per-card C, no LynJump and no dispatch edit. The generator emits the step table and the registry rows from `tools/effect_scripts_manifest.json`.

Full reference: [documentation/effect-data-system.md](../../../documentation/effect-data-system.md#skeleton-effects) (triggers, ops, filter keys, pick rules, gates, limitations).

## When To Use

- The card is a new effect, or an existing one is dead, stubbed or partial.
- The text is one trigger plus ordered steps: draw, LP, mill, discard, destroy, return to hand, banish, search, add from GY, special summon, stage (perm / temp), or negate on an opponent's activation.
- The card is a monster, spell or trap whose effect fits a trigger in the table below.
- The card has a passive flag (cannot attack, piercing, direct attack, and so on). Use a `RULE` entry; see step 2.

A card has one effect. It may have a second entry only when it needs both, e.g. a restriction plus an effect (see [Two effects on one card](../../../documentation/effect-data-system.md#two-effects-on-one-card)). The generator allows at most two entries per card.

If the text does not fit, see "When NOT To Use".

## Steps

1. **Pick the trigger.** Use the trigger table in `effect-data-system.md`. It sets the card kinds, when the effect fires, the guard and the OPT behaviour. Only ACTIVATE and IGNITION refuse on missing targets. An IGNITION that resolves also goes through `MarkMonsterEffectUsed` (`monster_effect_usage.c`): once-per-turn usage and `lock_after_activation` (the monster is locked for the turn) apply after it runs.
2. **Write one entry** in the `"scripts"` array of `tools/effect_scripts_manifest.json`. The pilot entries at the end of that array are working examples. Use only the keys the trigger accepts (`trigger`, `kind`, `steps`, `opt`, `show_text`, `stays_on_field`, `meta`, `canActivate`, `afterSteps`, `comment`). Do not write `SHOW_TEXT`, `SK_DESTROY_SELF` or `END` yourself; the generator adds them.
   - **Passive flag:** write a `RULE` entry with no steps. The flags are `PIERCING`, `CANNOT_ATTACK`, `EXTRA_ATTACK`, `DIRECT_ATTACK`, `CANNOT_BE_DESTROYED_BY_BATTLE`, `CANNOT_CHANGE_POSITION` and `UNTARGETABLE_BY_SPELLS`. Monsters only. Example (Servant of Catabolism):

     ```json
     { "cardId": "SERVANT_OF_CATABOLISM", "trigger": "RULE", "rules": ["DIRECT_ATTACK"] }
     ```

     The flag table and its limits are in [RULE flags](../../../documentation/effect-data-system.md#rule-flags).
   - **Two effects:** a second entry for the same card is allowed only as described above. Give its steps their own array (the generator names them `s<CARD>Steps` and `s<CARD>_2Steps`). Two IGNITION or ACTIVATE entries, or two entries with the same trigger, are refused.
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
- **Spell trap-response list:** the card's entry in `SpellHandlesOwnTrapResponse` (`src_custom/spell_effect_hooks.c`), if present.
- **Bespoke files:** the card's file under `src_custom/activated_effects/`, `permanent_effects/`, `spell_effects/` or `trap_effects/`, and its prototypes and includes.
- **Passive lists:** the card's ID in `sPiercerIds` (`src_custom/battle_effects/simple_piercers.c`), and any per-card direct-attack check such as `CanNightmareHorseAttackDirectly` (`code_8043EF4_hooks.c`) or `CanMucusYolkAttackDirectly` (`ai_attack_hooks.c`). A RULE entry replaces them. Remove the card's `card_passives/` file too.
- **Card text:** remove any printed clause the entry does not do. Do not keep text the code no longer runs.

Check each place with `grep -rn "<CARD_CONST>" src_custom include`.

## When NOT To Use

Fall back to a hand-written effect when the card needs a step the vocabulary lacks. Examples in the current code:

- coin flips, dice, counters, equip spells, field-spell terrain changes
- Fusion, Ritual, Synchro or Xyz procedures (these stay summon procedures, not effects)
- damage-step-only modifiers, copying names or effects, choose-one menus
- costs other than LP, delayed or until-end-of-turn effects
- a RULE flag outside the seven listed in step 2, or one that needs a condition or a target (for example a lock on a chosen monster)
- a condition beyond "the targets exist"

**Escape hatch:** keep the card in the same manifest but write hand-authored functions. An `"effects"` row names a `condition`, `cost`, `target` and `operation` in C (`Cond_*`, `Op_*`, `EffectOp_*`). A script entry can name `canActivate` and `afterSteps` functions. Either way there is still no LynJump per card. The C functions go in the card's hook file under `src_custom/*_effects/`.

## Validation

- `make` must pass (`validate-before-reply`).
- `make test-host` must pass. The baseline failures are the ones already recorded before your change.
- `python3 tools/generate_effect_scripts.py --check-skeleton-sample` must pass when you touch the generator or the trigger table.
- After a deliberate change to a generated golden, run `make update-goldens` only if the brief says so, and commit `tests/goldens/`.
