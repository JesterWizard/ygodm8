# Card Streamlining and the Skeleton Effect System

Report for the work on branch `claude/amazing-allen-xw5k0t` (2026-10-30): the custom card set was cut to the pre-GX era,
every kept card was researched and given a one-effect suggestion, and card effects can now be built from manifest data
("skeleton entries") instead of per-card C.

---

## Index

- [Introduction](#introduction)
- [Plan](#plan)
  - [Pre-GX keep list](#pre-gx-keep-list)
  - [Research and suggestions](#research-and-suggestions)
  - [Skeleton effect system](#skeleton-effect-system)
  - [Cards moved onto skeleton entries](#cards-moved-onto-skeleton-entries)
  - [Designer decisions](#designer-decisions)
- [How the work was checked](#how-the-work-was-checked)
- [Code Locations](#code-locations)
- [TODO](#todo)
- [Limitations & Bugs](#limitations--bugs)

---

## Introduction

The custom trunk had 1,287 cards (IDs 801+), most with a bespoke C file per effect, many with several effects, and a
large share whose code never ran in-game. The goals were:

1. Keep only cards from before the GX era.
2. Document what each kept card **actually does in-game** (read from the code, not the printed text).
3. Suggest one effect per card (two where the card needs both, by designer decision).
4. Finish the data-driven effect system so new and reworked cards need no per-card C.

The per-card results are in [`../custom-card-streamlining.md`](../custom-card-streamlining.md) (generated) and in the
data files next to this README. The skeleton system is documented in
[`../effect-data-system.md#skeleton-effects`](../effect-data-system.md#skeleton-effects).

---

## Plan

### Pre-GX keep list

| Item | Value |
|---|---|
| Rule | Keep a custom card if its first TCG print predates The Lost Millennium (2005-06-01) |
| Kept | **347** custom cards (Monster 167, Spell 113, Trap 67) |
| Trimmed | 940 (stay in the manifest, removed from the build) |
| Per-card calls | [`era_classification.json`](era_classification.json) (`era`, `unsure`) |
| List and how to change it | [`../custom-card-keep-list.md`](../custom-card-keep-list.md), `tools/custom_card_keep_list.json` |

- 300 cards came back from the old trimmed list; 161 previously kept cards from the GX era or later were trimmed.
- White Dragon Ritual was added to pair with the kept Paladin of White Dragon.
- 58 era calls are marked `unsure` (45 kept, 13 trimmed). They were made from memory because `db.ygoprodeck.com` is
  blocked by the session's network policy; allowing that host would let the calls be verified.
  - Kept: Paladin Of White Dragon, Ancient Rules, Seal of Orichalcos, Guardian Treasure, Spirit of the Pot of Greed,
    Harpie Lady 1/2/3, Spell Economics, Chaos Command Magician, Autonomous Action Unit, The Tricky, Attack Guidance
    Armor, Burden of the Mighty, Cannonball Spear Shellfish, Continuous Destruction Punch, Dark Blade the Dragon Knight,
    Divine Serpent Geh, Doppelganger, Fusion Gate, Granmarg the Rock Monarch, Green Gadget, Last Turn, Lekunga, Mazera
    DeVille, Morale Boost, Red Gadget, The Creator, The Creator Incarnate, Thestalos the Firestorm Monarch, Trap
    Dustshoot, White Dragon Ritual, Yellow Gadget, Triangle Ecstasy Spark, Flame Ruler, Warrior of Atlantis, A Cat of
    Ill Omen, Amazoness Fighting Spirit, Amazoness Spellcaster, An Owl of Luck, Dramatic Rescue, Forgotten Temple of the
    Deep, Inferno Fire Blast, Rite of Spirit, Salvage.
  - Trimmed: Card Of Demise, Level Limit - Area A, Blowback Dragon, Celestial Sword - Eatos, Guardian Dreadscythe,
    Guardian Eatos, King of the Swamp, Legendary Flame Lord, Meteorain, Big Evolution Pill, Magical Marionette, Fog
    King, Gravekeeper's Priestess.
- **Save data:** custom card IDs renumber whenever the keep list changes, so saves from an earlier build point at
  different cards.

### Research and suggestions

Every kept card has a research entry (what the code does, what differs from the print) and a suggestion.

| Verdict | Cards |
|---|---:|
| Already one effect | 200 |
| Split (several effects today, cut to one) | 77 |
| Needs an effect (none works today) | 31 |
| One effect today, a different one suggested | 24 |
| No effect (stat card / summon procedure only) | 12 |
| Two effects (designer call) | 3 |
| **Total** | **347** |

- Suggestions the skeleton vocabulary can express: **81 / 347**. Buildable today with implemented triggers and steps:
  **64 / 347**.
- Data: [`research.json`](research.json), [`suggestions.json`](suggestions.json), [`annotations.json`](annotations.json),
  [`findings.md`](findings.md). Report: `python3 tools/build_card_streamlining_report.py` writes
  [`../custom-card-streamlining.md`](../custom-card-streamlining.md).
- Working cards were **not** changed to their suggestions; that waits for designer approval card by card.

### Skeleton effect system

A card effect is one manifest entry in `tools/effect_scripts_manifest.json` `"scripts"` with a `"trigger"` and steps;
`tools/generate_effect_scripts.py` compiles it into const tables. A card may have up to two entries.

| Layer | What was built |
|---|---|
| Registry | Generated at build time (sorted rows, per-event index, kind mask). The old runtime index lived in ROM (`APPEND_DATA`), so every lookup read zeros and no data-driven effect ever ran. |
| Triggers | ACTIVATE, IGNITION, PERMANENT, ON_SUMMON, ON_DESTROYED, ON_BATTLE_DESTROYED, ON_STANDBY, ON_END_PHASE, ON_OPP_ACTIVATE, RULE |
| Steps | DRAW, CHANGE_LP, MILL, DISCARD, DESTROY, RETURN_TO_HAND, BANISH, SEARCH, ADD_FROM_GY, SPECIAL_SUMMON, STAGE (incl. `include_face_down`), STAGE_PER_COUNT, NEGATE, DESTROY_AT_END_PHASE, ADD_COUNTER, REMOVE_COUNTER, BIND |
| RULE flags | PIERCING, CANNOT_ATTACK, EXTRA_ATTACK, DIRECT_ATTACK, CANNOT_BE_DESTROYED_BY_BATTLE, CANNOT_CHANGE_POSITION, UNTARGETABLE_BY_SPELLS, NO_TRAPS_ON_YOUR_TURN — each checked at the one place the engine already checks that rule |
| Two effects | Max 2 entries per card; at most one player-activated; once-per-turn tracked per entry; ON_STANDBY / ON_END_PHASE run once per face-up copy |
| Targets | Filters (kind, type, attribute, level, ATK/DEF, card id, name, face-up, exclude self); `"pick": true` opens the cursor for the human; without the cursor a pick takes exactly one target (opponent's side first for harmful steps, own side first for a boost) |
| Menus and gates | Effect menu and spell gate read the registry (no ID lists); a cancelled IGNITION pick aborts with no cost or OPT |
| Face-up rule | `EffectZone_IsFaceUpForEffects`: attack-position summons keep `isFaceUp = 0` until the End Phase flip, so they count as face-up for effects |
| State | Spell Counters, delayed destroys and target bindings live in EWRAM through the RAM map |

### Cards moved onto skeleton entries

| Card | Entries | Before |
|---|---|---|
| Blue-Eyes Alternative White Dragon | IGNITION destroy 1 face-up opponent monster | No working effect |
| Doom Virus Dragon | ON_SUMMON destroy opponent monsters with 1500+ ATK | No working effect |
| Gravekeeper's Chief | ON_SUMMON Special Summon 1 "Gravekeeper's" from the GY | No working effect |
| Yellow Gadget | ON_SUMMON add Green Gadget | No effect code |
| Gravekeeper's Guard, Spy, Cannonholder; The Creator; The Creator Incarnate | IGNITION entries | Bespoke code the player's Effect menu refused |
| Gravekeeper's Spear Soldier | RULE PIERCING | Per-card list entry |
| Servant of Catabolism | RULE DIRECT_ATTACK | Player-only check (now the AI gets it too) |
| Sorcerer of Dark Magic | RULE NO_TRAPS_ON_YOUR_TURN | Bespoke Trap lock |
| Triangle Power | STAGE +4 (face-down included) and DESTROY_AT_END_PHASE | Bespoke spell |
| Breaker the Magical Warrior | ON_SUMMON add 1 Spell Counter (+1 stage); IGNITION destroy 1 Spell/Trap then remove the counter | Bespoke counter-as-stage code |
| Nightmare Wheel | ACTIVATE (stays on field) BIND the target (cannot attack / change position; Wheel destroyed when it leaves); ON_STANDBY 500 damage | Bespoke continuous spell |

Vision HERO Increase, Reptilianne Gardna and Stardust Dragon were also converted in the first round and are now
trimmed by the pre-GX keep list.

### Designer decisions

| Card | Decision |
|---|---|
| Sorcerer of Dark Magic | Keep the in-game Trap lock |
| Nightmare Wheel | Keep both effects |
| Gren Maju Da Eiza | Keep the draw-count ATK boost |
| Triangle Power | Keep its End Phase drawback |
| Breaker the Magical Warrior | Add Spell Counters |
| Policy | One effect per card; two only when the card needs both (e.g. a restriction plus an effect) |

---

## How the work was checked

The work was split into small tasks done by Haiku workers; each task's report was verified by the orchestrator
(rebuild, host tests, diff review, code spot checks) before it was accepted, and committed separately.

- `make`: OK on every accepted task.
- `make test-host`: the same 16 failures and 1 error that existed before the branch, and no new ones (632 tests).
  `make test` stops at the same step.
- Nothing was run in an emulator: in-game behaviour is from code reading and host tests.

| Round | Tasks | Result |
|---|---|---|
| 1 — research, registry, skeleton core, pilots, docs | T0-T5 + research/suggestion batches | All approved; T2-T5 needed one revision each |
| 2 — pre-GX keep list, research of 300 cards, 6 conversions | T6-T9 + 25 read-only batches | All approved; T6, T8, T9 revised |
| 3 — two effects, RULE flags, decisions | T10-T12 | All approved; T10, T12 revised |
| 4 — new blocks, 4 conversions | T13-T17 | All approved; T14-T17 revised |

Caught in review (selection):

- A test hard-coded the number of registry entries; the card-art build step did not re-run when the keep list changed
  (two pushes shipped without art for the newly kept cards). Both fixed.
- Attack-position Normal Summons kept `isFaceUp = 0`, so ON_SUMMON never fired for them (Yellow Gadget, Gravekeeper's
  Chief, Doom Virus Dragon). Fixed in the framework.
- The AI's pick took one target from each side (Breaker would have destroyed its own card); a cancelled pick still
  paid the cost. Both fixed in the framework.
- Two Nightmare Wheels dealt 500 total instead of 500 each; fixed with per-copy turn rows.
- An earlier finding was wrong: `effectUsedThisTurn` *is* cleared at the start of the owner's turn. Corrected.
- Research batches occasionally misread the code (e.g. Negative Energy's attribute check); claims were spot-checked
  and corrected before they entered the data.

---

## Code Locations

| Feature | Location | Description |
|--------|----------|-------------|
| Skeleton manifest | `tools/effect_scripts_manifest.json` | One entry per effect (`"scripts"`), hand-written rows (`"effects"`) |
| Generator | `tools/generate_effect_scripts.py` | Validates entries, writes `src_custom/generated/effect_registry.inc` and `effect_scripts_table.inc` |
| Registry and RULE queries | `src_custom/effect_system/effect.c` | `Effect_TryActivate`, `Effect_DispatchEvent`, `Effect_ZoneHasRule`, `Effect_RowHasRule` |
| Step ops | `src_custom/effect_system/effect_skeleton_ops.c` | All `SK_*` ops, gates, auto pick |
| Triggers | `src_custom/effect_system/effect_skeleton_triggers.c` | Trigger guards, per-copy owner lookup |
| Cursor pick | `src_custom/effect_system/effect_skeleton_pick.c` | Human target pick |
| Counters / delayed destroy / binding | `src_custom/effect_system/effect_counters.c`, `effect_skeleton_delayed.c`, `effect_bind.c` | EWRAM-backed state |
| Face-up rule | `EffectZone_IsFaceUpForEffects` in `src_custom/effect_system/effect_zone_state.c` | Face-up or attack-position monster |
| Keep list | `tools/custom_card_keep_list.json`, `tools/card_manifest.py` | Build-time trim |
| Streamlining report | `tools/build_card_streamlining_report.py` | Writes `documentation/custom-card-streamlining.md` |
| Authoring guide | `.agents/skills/add-card-effect-skeleton/SKILL.md` | How to add or convert a card |

---

## TODO

- [ ] Designer review of the 347 suggestions; convert approved cards (start with the 64 buildable today).
- [ ] Verify the 58 unsure era calls against a card database.
- [ ] Breaker-style counter cards that gain counters from Spell activations (Royal Magical Library, Skilled
  Magicians, Silent Magician LV4) need an ON_SPELL_ACTIVATED trigger.
- [ ] RULE CANNOT_BE_DESTROYED_BY_EFFECT; counters on Spell/Trap zones; Skill Drain for skeleton effects; cancel for
  spell activations; deck/GY pick menus; costs other than LP and counters.
- [ ] Fix the open engine findings in [`findings.md`](findings.md) (unwired traps, continuous traps sent to the GY,
  Effect-menu gate for remaining bespoke ignitions, who-side inversions, missing ritual/fusion recipes).
- [ ] Run the converted cards in an emulator.

---

## Limitations & Bugs

- In-game behaviour was not run; every claim is from code reading and host tests.
- Skeleton effects ignore Skill Drain; a cancelled pick on a Spell/Trap still resolves the rest of the script.
- Bindings and counters follow the zone, not the card, if a monster moves without leaving the field (e.g. control swaps).
- Breaker gets its counter on any summon, not only a Normal Summon; Nightmare Wheel's Standby damage now resolves before
  the other Standby-damage cards.
- `make test-host` still has 16 failures and 1 error that predate this branch.
- The full list of per-card mismatches and engine findings is in [`findings.md`](findings.md) and in each card's
  entry in [`../custom-card-streamlining.md`](../custom-card-streamlining.md). Report gaps against those files.
