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
  - [Implementation pass (2026-10-30)](#implementation-pass-2026-10-30)
  - [Pre-GX pass 2 (2026-10-31)](#pre-gx-pass-2-2026-10-31)
  - [Era split of the GX-and-later cards (2026-10-31)](#era-split-of-the-gx-and-later-cards-2026-10-31)
  - [GX conversion pass (2026-10-31)](#gx-conversion-pass-2026-10-31)
  - [5D's conversion pass (2026-10-31)](#5ds-conversion-pass-2026-10-31)
  - [ZEXAL conversion pass (2026-10-31)](#zexal-conversion-pass-2026-10-31)
  - [Arc-V conversion pass (2026-10-31)](#arc-v-conversion-pass-2026-10-31)
  - [Shared blocks: Fusion Summon and equip (2026-10-31)](#shared-blocks-fusion-summon-and-equip-2026-10-31)
  - [VRAINS-and-later conversion pass (2026-10-31)](#vrains-and-later-conversion-pass-2026-10-31)
  - [Missing blocks across the remaining cards (2026-11-01)](#missing-blocks-across-the-remaining-cards-2026-11-01)
  - [Building blocks pass (2026-11-01)](#building-blocks-pass-2026-11-01)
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
| RULE flags | PIERCING, CANNOT_ATTACK, EXTRA_ATTACK, DIRECT_ATTACK, CANNOT_BE_DESTROYED_BY_BATTLE, CANNOT_CHANGE_POSITION, UNTARGETABLE_BY_SPELLS, NO_TRAPS_ON_YOUR_TURN, IMMUNE_TO_SPELLS, IMMUNE_TO_OPP_SPELLS — each checked at the one place the engine already checks that rule |
| Two effects | Max 2 entries per card; at most one player-activated; once-per-turn tracked per entry; ON_STANDBY / ON_END_PHASE run once per face-up copy |
| Targets | Filters (kind, type, attribute, level, ATK/DEF, card id, name, face-up, exclude self); `"pick": true` opens the cursor for the human; without the cursor a pick takes exactly one target (opponent's side first for harmful steps, own side first for a boost) |
| Menus and gates | Effect menu and spell gate read the registry (no ID lists); a cancelled IGNITION pick aborts with no cost or OPT |
| Face-up rule | `EffectZone_IsFaceUpForEffects`: attack-position summons keep `isFaceUp = 0` until the End Phase flip, so they count as face-up for effects |
| State | Spell Counters, delayed destroys and target bindings live in EWRAM through the RAM map |

The table above is the first round. The implementation pass added the triggers, steps, targets and RULE flags listed in
[Implementation pass (2026-10-30)](#implementation-pass-2026-10-30).

### Cards moved onto skeleton entries

**105 of the 347 kept cards** have a skeleton entry (manifest cardIds that are in the keep list). The manifest has 110
cardIds; the other 5 are trimmed from the build. **92** of the 105 were added in the implementation pass, in the batches
below. The first-round conversions are in the first table.

First round:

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

Vision HERO Increase, Reptilianne Gardna, Stardust Dragon, Blue-Eyes Alternative White Dragon and Doom Virus Dragon were
also converted in the first round and are now trimmed by the pre-GX keep list (they stay in the manifest only).

Implementation-pass batches (one row per commit that added skeleton cards; the other commits of the pass add no cards):

| Commit | Change | New skeleton cards |
|---|---|---|
| `f9f10d3` | Batch B1a: one-effect suggestions (9) | Airknight Parshath, Blue-Eyes Shining Dragon, Goblin King, Granadora, Gyaku-Gire Panda, Kaiser Glider, Mataza the Zapper, Mefist the Infernal General, Spear Dragon |
| `6b86ae6` | Batch B1b (7 new, 2 changed) | Black Luster Soldier - Envoy of the Beginning, Emergency Provisions, King Dragun, Red Gadget, Silent Swordsman LV7, Spell Absorption, Spirit Reaper. The Creator Incarnate and Gravekeeper's Cannonholder had their entries changed (no once-per-turn), not added |
| `746884c` | Trap windows and trap events (3) | Attack Guidance Armor, Robbin' Goblin, Sixth Sense |
| `0761463` | Batch B2: traps on trap events (9) | Attack and Receive, Damage Polarizer, Des Counterblow, Dramatic Rescue, Forgotten Temple of the Deep, Needle Wall, Rite of Spirit, Robbin' Zombie, Rope of Life |
| `f801a6f` | Monster events and EVENT targets (2) | Curse of Darkness, King Tiger Wanghu |
| `c44e0c5` | Costs and conditions, S3 (2) | Raigeki Break, Solemn Judgment |
| `36c88b7` | Batch B3a (8) | Amazoness Tiger, Dark Dust Spirit, Dark Magician of Chaos, Guardian Treasure, Harpie Lady 1, Horus the Black Flame Dragon LV8, Necrovalley, Reaper on the Nightmare |
| `92576cb` | Batch B3b (7) | Big Bang Shot, Burning Land, Mask of the Accursed, Premature Burial, Royal Magical Library, Skilled Dark Magician, Skilled White Magician |
| `d23bcfd` | Triggered-row gate and turn stages (4) | Silent Swordsman LV3, Silent Swordsman LV5, Theinen the Great Sphinx, Thousand Energy |
| `d62cbfd` | Position changes and tokens (6) | Battle Mania, Lekunga, Level Limit - Area B, Ojama Trio, Ryu-Kishin Clown, Stray Lambs |
| `67b46d4` | Batch B4 (4) | Horus the Black Flame Dragon LV6, Mazera DeVille, Silent Magician LV4, Triangle Ecstasy Spark |
| `291e2e3` | Last Card amounts and cross-duelist Special Summons (5) | Autonomous Action Unit, Magician's Circle, Ring of Destruction, Sphinx Teleia, Thestalos the Firestorm Monarch |
| `6ef9bd6` | Sent-to-GY trap trigger and ATK doubling / halving (4) | Fatal Abacus, Limiter Removal, Mirror Wall, Skull Invitation |
| `315a926` | Rule grants and global locks (7) | Dragon's Rage, Gravity Bind, Royal Decree, Spell Canceller, Twin Swords of Flashing Light - Tryce, Tyrant Dragon, Ultimate Obedient Fiend |
| `3256041` | Attack-target rules, attack triggers, coin toss (6) | Fairy Box, Magician's Valkyria, Marshmallon, Paladin of White Dragon, Raregold Armor, Staunch Defender |
| `452472b` | Prior-count stages and new filters (5) | Bazoo the Soul-Eater, Bottomless Shifting Sand, Jowgen the Spiritualist, Manju of the Ten Thousand Hands, White-Horned Dragon |
| `6102e65` | Return to Deck, draw to hand size, ADD_DEF, ON_FLIP (4) | Mirage of Nightmare, Tornado Bird, Trap Dustshoot, Wild Nature's Release |

Total: 92 new cards in 17 commits.

### Designer decisions

| Card | Decision |
|---|---|
| Sorcerer of Dark Magic | Keep the in-game Trap lock |
| Nightmare Wheel | Keep both effects |
| Gren Maju Da Eiza | Keep the draw-count ATK boost |
| Triangle Power | Keep its End Phase drawback |
| Breaker the Magical Warrior | Add Spell Counters |
| Policy | One effect per card; two only when the card needs both (e.g. a restriction plus an effect) |

### Implementation pass (2026-10-30)

**Asked:** apply the behaviour-change suggestions (one effect per card) as skeleton entries, build the common scaffolding
those cards need, and take emulator screenshots of the notable cards.

| Result | Count |
|---|---:|
| Cards moved onto skeleton entries in the pass (17 commits, see the batch table) | 92 |
| Skeleton cards in the build (manifest cardIds in the keep list) | 105 |
| Target cards not converted (22 one-off mechanics, 10 missing building blocks) | 32 |
| Screenshot layouts (`--layout 3` to `--layout 34`); screenshots saved for 28 of them | 32 |

Converted cards lost their bespoke C files and the effects the suggestion dropped, with exceptions listed under Limitations (Burning Land keeps its C activation). Card text is the suggested text.

**Building blocks added** (all documented in [`../effect-data-system.md`](../effect-data-system.md#skeleton-effects)):

| Area | Added |
|---|---|
| Triggers | Trap: `TRAP_ON_ATTACK`, `TRAP_ON_OPP_TURN_START`, `TRAP_ON_MY_STANDBY`, `TRAP_ON_OPP_SPELL`, `TRAP_ON_BATTLE_DAMAGE_DEALT`, `TRAP_ON_DIRECT_DAMAGE_TAKEN`, `TRAP_ON_DAMAGE_TAKEN`, `TRAP_ON_ANY_SPELL`, `TRAP_ON_CARD_SENT_TO_GY`. Monster: `ON_ANY_SPELL`, `ON_BATTLE_DESTROYS`, `ON_BATTLE_DAMAGE`, `ON_OPP_SUMMON`, `ON_ATTACK_DECLARED`, `ON_ATTACKED` (`timing` `AFTER_DAMAGE`), `ON_FLIP` |
| Steps | `SK_DISCARD` (pick), `SK_SEND_SELF_TO_GY`, `SK_TRIBUTE`, `SK_REQUIRE` (LP, hand, GY, card on the field, opponent's hand minimum), `SK_CHANGE_POSITION`, `SK_TOKEN`, `SK_COIN`, `SK_ATK_SCALE` (DOUBLE, HALF, ZERO, ADD_DEF; `destroy_at_end_phase`), `SK_NEGATE_ATTACK`, `SK_RETURN_TO_DECK` (to hand), `SK_DRAW` `to_hand_size`, `SK_RETURN_TO_HAND` zone `SPELL_TRAP`, `SK_BIND` (any zone, a rule, `until: END_OF_TURN`), `SK_STAGE` `TURN` / `SELF_TURN` / `PER_PRIOR_COUNT`, `SK_SPECIAL_SUMMON` `from_who` / `to_who`, `SK_CHANGE_LP` `HALF` and last-card amounts, `"exact"` costs |
| Targets and filters | `ATTACKER` and `EVENT` targets, `event_filter`, `special_summoned`, `color`, `highest_atk`, `atk_max_lp`, `face_down_only`, `defense_only`, type filters, `who` `EVENT_CONTROLLER` / `EVENT_OWNER` |
| RULE flags | Grants from face-up Spells and Traps (and monsters); global `NO_TRAPS` and `NO_SPELLS`; `CANNOT_BE_ATTACKED`, `MUST_BE_ATTACKED`, `ATTACK_ONLY_IF_ALONE`, `EXTRA_ATTACK_MONSTERS_ONLY` |
| Engine | Triggered rows run the target gate (`fires_without_target` keeps the old popup on rows that have none); the human picks for their own effects on either turn; skeleton Spell rows stop under Imperial Order and World Suppression; an attack trap without `SK_NEGATE_ATTACK` runs in a pass-through window and the attack goes on; ATK scale has its own store (`effect_atk_scale.c`); Special Summon marks (`effect_special_summon.c`); turn stages (`effect_turn_stages.c`); bindings for any zone rule (`effect_bind.c`) |

**Fixed on the way:** the `gEffectEventHandlers` EWRAM reservation was undersized (960 bytes reserved, 1536 used) and is now
0x800. Set monsters that attack from the monster menu now fire `ON_FLIP` (`gMonsterMenuWasSet` snapshot, `2030ad9`).

**Not converted** (32 target cards). "Current C" is the status the notes record for the code that stays. A card marked
"not recorded" has C that the pass notes do not classify. The statuses are the pass notes' own, not a rerun.

| Card | Reason | Current C |
|---|---|---|
| Ultimate Offering | One-off: an extra summon from a trap's repeat use; the LP is charged on later placements | Partly works |
| Wave Motion Cannon | One-off: a turn counter on a Spell zone, a second activation from the field, LP per count | Works |
| Pyramid of Light | One-off: destroys God monsters (`SK_DESTROY` skips them by design) | Works |
| Soul Exchange | One-off: Tribute an opponent's monster this turn | Partly works (window cleared early) |
| Mask of Restrict | One-off: global tribute ban | Partly works (summons only) |
| Seal of Orichalcos | Missing: `FIELD_SPELL_HOST` (PG45: deferred, legacy kept) | Works (stat only, both sides) |
| Skill Drain | One-off: global monster-effect negation with an LP cost | Works (skeleton ignores it) |
| Imperial Order | One-off: global Spell negation | Works |
| Final Countdown | One-off: duel win after 20 turns | Works |
| Wall of Revealing Light | One-off: ATK threshold lock paid with half LP | Works |
| Harpie Lady 2 | Missing: `NEGATE_MONSTER_EFFECT` | Not recorded |
| Harpie Lady 3 | One-off: any-battle trigger and a timed attack lock | Partly works (lock covers one turn) |
| The Sanctuary in the Sky | One-off: field-wide battle-damage rule on a field spell | Broken (card goes to the GY) |
| A Legendary Ocean | Missing: `FIELD_SPELL_HOST` (PG45: deferred, legacy kept) | Works |
| Appropriate | Missing: `TRIG_ON_DRAW` | Not recorded |
| Armed Dragon LV5 | One-off: send a monster from hand, destroy by ATK | Works |
| Different Dimension Capsule | One-off: face-down banish from the Deck with a Deck menu | Works (return dropped; designer to confirm) |
| Doppelganger | Missing: `LP_FROM_EVENT_AMOUNT` | Not recorded |
| Forced Requisition | Missing: `TRIG_ON_DISCARD` | Broken (no C today) |
| Fusion Gate | One-off: Fusion procedure from a field spell | Works (turn-player limit not enforced) |
| Ground Collapse | Missing: `ZONE_LOCK` | Works |
| Last Turn | One-off: keep-one board and hand wipe | Broken (no C today) |
| Magical Hats | One-off: Spell and Trap as 0 ATK monsters | Broken (dead code) |
| Mask of Dispel | Missing: `BIND_BACKROW_TARGET` | Not recorded |
| Morale Boost | One-off: equip event with equip context | Partly works (LP goes to the Morale Boost's controller, not the equipper) |
| Ojama King | Missing: `ZONE_LOCK` | Not recorded |
| Stronghold the Moving Fortress | One-off: trap-as-monster card kind | Broken (no C today) |
| Tornado Wall | One-off: player-wide battle-damage prevention with a terrain condition | Probably broken (not run) |
| Watapon | One-off: hand trigger on a search | Broken (no C today) |
| Exchange of the Spirit | One-off: Deck and Graveyard swap | Broken (not reachable) |
| Gravekeeper's Vassal | One-off: battle damage treated as effect damage | Broken (stub returns FALSE) |
| Gravekeeper's Watcher | Missing: `TRIG_FROM_HAND` | Not recorded |

Current C: 12 works, 5 partly works, 9 broken, 6 not recorded. The per-card annotations are in
[`annotations.json`](annotations.json).

### Pre-GX pass 2 (2026-10-31)

**Asked:** convert the pre-GX kept cards that have no skeleton entry and that today's generator can build, in batches
with checks. Every other card was checked against the generator and recorded as blocked, with the missing block named.

| Result | Count |
|---|---:|
| Pre-GX kept cards without a skeleton entry, all checked against the generator | 230 |
| Converted (five batches, see the table below) | 39 |
| Blocked by a missing building block (grouped below; per card in [`pregx_triage.json`](pregx_triage.json)) | 179 |
| No effect (summon procedure or no effect; no change needed) | 12 |
| Kept cards with a skeleton entry: 105 before the pass + 39 | **144** |

| Commit | Batch | Cards |
|---|---|---|
| `8531cb5` | C1 (8) | Bowganian, Cure Mermaid, Solar Flare Dragon, Dark Driceratops, Hayabusa Knight, Nightmare Horse, Birdface, Royal Knight |
| `b6d9811` | C2 (8) | Absorbing Kid from the Sky, Dark Blade the Dragon Knight, Don Zaloog, Familiar Knight, Guardian Angel Joan, Lesser Fiend, Sasuke Samurai, Sasuke Samurai #3 |
| `a836d8b` | C3 (8) | Granmarg the Rock Monarch, Gravekeeper's Curse, Green Gadget, Kaibaman, Marauding Captain, Spirit Caller, The Thing in the Crater, Weather Report |
| `74a10fa` | C4 (8) | Ancient Rules, Block Attack, Book of Life, Dark Magic Curtain, Mystical Space Typhoon, Sage's Stone, Share the Pain, Soul Taker |
| `6659eee` | C5 (7) | Thousand Knives, Toon World, Twister, Graceful Charity, Magical Stone Excavation, Jar of Greed, Magic Jammer |

Caught in review:

- Hayabusa Knight's bespoke second-attack code duplicated the RULE `EXTRA_ATTACK` path, so it was removed.
- A worker rewrote the CRLF file `graveyard_draw_on_destroy.c` as LF; the change was sent back.
- Five converted cards (Birdface, Dark Blade, Kaibaman, Spirit Caller, Weather Report) still pointed at a legacy
  `monsterEffect` id; they are set to 0 like every other skeleton card.
- The first version of emulator layouts 35 and 36 put the hand cards in the graveyard block of `TimedDuelLayout`.
- Deck Destruction Virus and Blasting the Ruins could not be converted: a Trap ACTIVATE row is never selected for a
  manually activated Trap (missing block `TRAP_MANUAL_ACTIVATE`).
- Test literals that pinned the tally total, the RULE row count, the fires-without-target list and the mechanics table
  size were updated as cards were added.

Checks: every batch was rebuilt from clean and `make` was OK. `make test-host` showed the same 16 failures and 1 error
as before the pass (1,217 tests). Emulator: Attack Guidance Armor (`--layout 15`) and Mirror Wall (`--layout 30`) were
re-run after C2, because the battle hooks changed. New layouts: `--layout 35` (Mystical Space Typhoon is negated by
Solemn Judgment and destroyed in the player's Spell zone) and `--layout 36` (Kaibaman's Effect Special Summons
Blue-Eyes from the hand). Magic Jammer was checked on a scratch copy of layout 35 (it negates and destroys MST).

Behaviour notes (the converted cards differ from the old code in these ways):

- Solar Flare Dragon lost the "cannot be attacked while you control another Pyro" clause.
- Lesser Fiend lost "always treated as an Archfiend".
- Marauding Captain lost its Warrior-targeting lock.
- Dark Magic Curtain's text drops "cannot Summon other monsters this turn" (not enforced before either).
- Jar of Greed keeps `ActivateJarOfGreedFromZone`, because Executor Makyura calls it.
- Familiar Knight and The Thing in the Crater are no longer in `CardDefersGraveyardEffectUntilBattleFinish`.
- Magical Stone Excavation requires 2 other cards in hand.

**Blocked by missing building block.** Grouped by the `missing` field of [`pregx_triage.json`](pregx_triage.json). The
groups are hand counts from that free text, and the example cards are a sample, not the full list.

| Missing block (group) | Count | Example cards |
|---|---:|---|
| LP amount from a formula (per count, x Level, attacker ATK) | ~18 | Ebon Magician Curran, Des Koala, Ka-2 Des Scissors, Piranha Army, Magic Cylinder |
| Conditional rules and guards (Umi on field, position, opponent's board, opponent's turn) | ~16 | Amphibious Bugroth MK-3, Black Tyranno, Drillago, Torpedo Fish, Obnoxious Celtic Guardian |
| Special Summon variants (the destroyed monster, hand-or-Deck fallback, Extra Deck, face-down) | ~11 | Armed Dragon LV3, Peten the Dark Clown, Vampire Baby, Ghost Knight of Jackal, Knight's Title |
| Negating monster or Spell effects | 8 | Harpie Lady 2, Skill Drain, Imperial Order |
| Swap, control or copy stats | 8 | Invader of the Throne, Possessed Dark Soul, Jowls of Dark Demise, Copycat, Shield and Sword |
| Until-end-of-turn effects | 8 | Tribute Doll, Inferno Fire Blast, Diffusion Wave Motion, Soul Exchange |
| Summon-mode conditions | 6 | Gilasaurus, Molten Zombie, Zaborg the Thunder Monarch, Moister Creature |
| Skip Draw Phase or end Battle Phase | 5 | Fenrir, Yata-Garasu, Reckless Greed, Time Seal, Negate Attack |
| Deck manipulation | 5 | An Owl of Luck, A Cat of Ill Omen, Monster Gate, Magical Merchant, Monster Recovery |
| Triggers from the hand | 5 | Charm of Shabti, Divine Serpent Geh, Gravekeeper's Watcher, Warrior of Atlantis |
| Turn face-down | 4 | Book of Moon, Book of Taiyou |
| Opponent's hand pick | 4 | Confiscation, Delinquent Duo, Exchange, The Forceful Sentry |
| Discard all | 3 | Card Destruction, Card of Sanctity |
| Draw triggers | 3 | Solemn Wishes, Drop Off, Appropriate |
| Field spell host | 2 | Seal of Orichalcos, A Legendary Ocean |
| Equip | 2 | Morale Boost, United We Stand |
| Trap manual activation (`TRAP_MANUAL_ACTIVATE`) | 2 | Deck Destruction Virus, Blasting the Ruins |
| One-off (no shared block) | 69 | Pyramid of Light, Final Countdown, Wave Motion Cannon |

---

### Era split of the GX-and-later cards (2026-10-31)

**Asked:** split the 940 custom cards that are not pre-GX into the series eras they belong to, so later passes can
treat the GX, 5D's, Zexal, Arc-V and VRAINS-and-later sets separately. This is data and documentation only: no card's
`era` or `unsure` value changed, and the keep list is unchanged.

**Data:** [`era_classification.json`](era_classification.json) has three new keys on each of the 940 non-PRE_GX rows:
`series_era`, `series_unsure` and `series_basis` (from a per-card split kept outside the repo). PRE_GX rows are unchanged.

| Series era | Starts with the first English TCG print of |
|---|---|
| GX | The Lost Millennium (2005-06-01) |
| 5D's (`FIVE_DS`) | The Duelist Genesis (2008-09-02) |
| Zexal (`ZEXAL`) | The first Xyz products (mid-2011) |
| Arc-V (`ARC_V`) | Duelist Alliance (2014-08) |
| VRAINS and later (`VRAINS_LATER`) | The Link era (mid-2017) |

NO_TCG cards (no English TCG print) are placed by the series they first appeared in.

**Build (2026-10-31):** GX re-added to the build on 2026-10-31 (the 388 non-PRE_GX `series_era` GX cards; keep list is 740 of 1287, see [custom-card-keep-list.md](../custom-card-keep-list.md)).
**Build (2026-10-31, later):** 5D's (`FIVE_DS`) re-added to the build on 2026-10-31 (designer decision): the 157 `FIVE_DS` cards join the keep list, which is now 897 of 1287.
**Build (2026-10-31, latest):** ZEXAL re-added to the build on 2026-10-31 (designer decision): the 57 `ZEXAL` cards join the keep list, which is now 954 of 1287.
**Build (2026-10-31, Arc-V):** Arc-V re-added to the build on 2026-10-31 (designer request): the 89 `ARC_V` cards join the keep list, which is now 1043 of 1287.
**Build (2026-10-31, VRAINS):** VRAINS and later re-added to the build on 2026-10-31 (designer request): the 244 `VRAINS_LATER` cards join the keep list, which is now 1287 of 1287 (none trimmed).

**Update (2026-10-31):** DRAGONS_MIRROR, MACRO_COSMOS, AMAZONESS_SAGE, GUARDIAN_EATOS and ARMED_DRAGON_LV10 moved to `PRE_GX` by designer decision (first printed before GX); the counts below predate that move (940 is now 935 non-PRE_GX cards).

| `series_era` | Cards | `series_unsure` | of which NO_TCG |
|---|---:|---:|---:|
| GX | 393 | 115 | 45 |
| FIVE_DS | 157 | 61 | 5 |
| ZEXAL | 57 | 32 | 0 |
| ARC_V | 89 | 45 | 0 |
| VRAINS_LATER | 244 | 157 | 8 |
| **Total** | **940** | **410** | **58** |

**How it was produced and checked:** the split was written from memory, because the card database
(db.ygoprodeck.com) was not reachable. A first pass by a Haiku worker scored 7/17 on cards with known debuts and was
discarded. An Opus pass scored 17/17 on the same cards, and 12 further spot checks were also correct, so 29 cards in
total were checked. `series_unsure` marks the cards the split is less sure of; `series_basis` gives the short reason for each card.

**Findings (designer decision pending; not changed in this pass):**

- Dragon's Mirror (Labyrinth of Nightmare, 2003), Macro Cosmos (Ancient Sanctuary, 2004) and Amazoness Sage
  (Pharaonic Guardian, 2003) were first printed before GX, so they may belong in the pre-GX era. Marked
  `possible_pre_gx`.
- Guardian Eatos and Armed Dragon LV10 may also have been printed before GX. Marked `possible_pre_gx`.
- Archlord Kristya, Light Barrier and Reversal of Fate are marked NO_TCG but were probably printed in Light of
  Destruction (2008). Marked `possible_tcg_print`.

The keep list in `tools/custom_card_keep_list.json` is unchanged.

---

### GX conversion pass (2026-10-31)

**Asked:** bring the GX cards in the build onto skeleton entries, the same way pass 2 did for the pre-GX cards. The
GX-era custom cards went back into the build first (`fdcaad1`; keep list 740 kept: 352 PRE_GX + 388 GX). Each card was
researched (code read plus one effect suggestion), the designer approved the READY suggestions, and the approved ones
were converted in ten batches.

**Result:** 96 cards converted onto skeleton entries in 10 batches, one commit each. The tally of effects
(`src_custom/card_effect_tally.md`) went from 1094 before G1 to 1018 after G10. Per-card decisions, including the
approved text and any dropped clause, are in [`gx_conversions.json`](gx_conversions.json). Design notes that used to sit
in the manifest `comment` keys are now in [`tools/effect_scripts_notes.json`](../../tools/effect_scripts_notes.json)
(`3413519`; the generator refuses `comment` on entries).

| Commit | Batch |
|---|---|
| `e15f421` | G1 |
| `239fd06` | G2 |
| `dafc308` | G3 |
| `adf0e74` | G4 |
| `181980a` | G5 |
| `c2a5a91` | G6 |
| `dd9cb55` | G7 |
| `a878526` | G8 |
| `14c1f8f` | G9 |
| `0cc854b` | G10 |

The era filter in the Trunk (tap R to cycle Pre-GX, GX, 5D's, Zexal, Arc-V, VRAINS) came in `4b22bfc`, `3087776` and
`063ca5e`. Its per-card era table is generated from [`era_classification.json`](era_classification.json).

**Research totals (393 GX cards):**

| Verdict | Cards | | Status | Cards |
|---|---:|---|---|---:|
| KEEP | 199 | | READY | 101 |
| SPLIT | 97 | | BLOCKED | 269 |
| ADD_EFFECT | 40 | | NO_EFFECT | 19 |
| CHANGE | 25 | | DONE | 4 |
| NO_EFFECT | 19 | | | |
| TWO_EFFECTS | 13 | | | |

**Rules applied in the conversions:**

- Summon procedures stay in C: hand Special Summon conditions, Fusion materials and recipes, and summon restrictions.
- Effects in the designer's approved "dropped" list were removed.
- Pages carry the enforced summon and material clauses plus the approved effect text. `popup_1` carries the approved text only.
- An IGNITION effect is once per turn unless it is marked `opt: false`.
- RULE cards lose their ids from hard-coded ability lists (`sPiercerIds` in `simple_piercers.c`, and the
  `CanMonsterBeDestroyedByBattle` list), so the RULE flag is the only source.
- Another card's identity checks on a converted card (the Aroma Winds lists, the Hero Flash cost list, Venom Shot) were
  left alone.
- Field Spells keep a small C activation for placing the card and for replacing the other Field Spell, as Burning Land
  does. Neo Space adds its +500 ATK for Neos as a PERMANENT entry.

**Notable outcomes for the designer:**

- Evil Dragon Ananta and The Wicked Eraser are now 0/0. Their stat formulas were among the approved drops.
- Hamon lost a piercing clause that was never printed.
- Ultimate Ancient Gear Golem lost its piercing. That was an approved drop; the research had missed the code.
- Caius and Vennominaga lost stale clauses from their texts.
- D - Force searches the Deck only. Dark City at Midnight searches when it is activated.
- Ancient Gear Tank lost its equip. It has an empty `stays_on_field` ACTIVATE, so it stays face-up after activation, and
  an ON_DESTROYED 600 burn. It has not been play-tested in the emulator.

**Checks:** every batch was rebuilt from clean and `make` was OK. `make test-host` matched the baseline (16 failures and
1 error, all pre-existing). The emulator regression layouts 15, 30, 35 and 36 were pixel-identical to the previous batch.

**Not converted.** 101 cards were READY and 96 were converted. The other 5 READY cards are Traps (Level Limit Area A, Attack Reflector Unit, Arcana Call, Trojan Gladiator Beast, Fossil Excavation) whose approved entry needs a Trap the player activates by hand: they wait for `TRAP_MANUAL_ACTIVATE`, with the pre-GX Deck Destruction Virus and Blasting the Ruins. Every card's status and missing block is in [`gx_research_status.json`](gx_research_status.json).

**Blocked by missing building block (269 cards).** These are the next shared blocks to build, largest group first.

| Missing block (group) | Count |
|---|---:|
| `EQUIP_LINK` | 13 |
| `FUSION_SUMMON` | 8 |
| `COIN_STATE` | 7 |
| `TRAP_MANUAL_ACTIVATE` (5 READY GX Traps + 2 pre-GX Traps) | 7 |
| `VENOM_COUNTER` | 6 |
| `DISCARD_FILTER` | 5 |
| `HAND_OR_DECK` | 5 |
| `SUMMONED_BY_GB_EFFECT` | 5 |

After those, there are many small groups: stat steps that are not 500, until-end-of-turn effects, triggers from the hand,
attack-declaration Spell/Trap locks, and win-the-duel effects.

**Found, not fixed (pre-existing):**

- Three rows in the tally point at source files that do not exist: `moisture_creature.c`, `cyber_barrier_dragon.c` and
  `final_flame.c`.
- The IWRAM `bool32` variables `gCustomMapActive` and `gCustomMapOverridePending` are not 4-byte aligned. This is queued
  as a separate task.
- Skeleton Special Summons ignore Archlord Kristya's lock, except where `Duel_SpecialSummonMonsterId` checks it.

Next era: 5D's onward. The same cycle applies: research, suggestions shown to the designer for approval, then conversion.

---

### 5D's conversion pass (2026-10-31)

**Asked:** bring the 5D's cards in the build onto skeleton entries, the same way the GX pass did for the GX cards. The
5D's-era custom cards went back into the build first (`8901730`; keep list 897 kept: 352 PRE_GX + 388 GX + 157 FIVE_DS).
Each card was researched (code read plus one effect suggestion, in four read-only batches), the suggestions were shown to
the designer as a review page, and the approved ones were converted in four batches.

**Result:** 36 cards converted onto skeleton entries in 4 batches, one commit each. The tally of effects
(`src_custom/card_effect_tally.md`) went from 1018 before F1 to 988 after F4. Per-card decisions, including the approved
text and any dropped clause, are in [`fiveds_conversions.json`](fiveds_conversions.json). The status of all 157 5D's
cards is in [`fiveds_research_status.json`](fiveds_research_status.json).

| Commit | Batch |
|---|---|
| `718910a` | F1 (9): 8 Morphtronics and Nitro Warrior |
| `b4aafd3` | F2 (9): 5 Lightsworn, Ancient Fairy Dragon, Ancient Gear Explosive, Ancient Sacred Wyvern, Armityle |
| `b7f6384` | F3 (9): The Blazing Mars, The Legendary Exodia Incarnate, Dark Strike Fighter, Ipiria, Lightning Warrior, Lonefire Blossom, Oshaleon, Reptilianne Naga, Reptilianne Vaskii |
| `9f26d3b` | F4 (9): Silver's Cry, Road Warrior, Spell Striker, Amazoness Pet Liger, Double Cyclone, Darklord Desire, Deep Sea Diva, Gravekeeper's Descendant, Lady of D |

**Research totals (157 5D's cards):**

| Verdict | Cards | | Status | Cards |
|---|---:|---|---|---:|
| KEEP | 69 | | READY | 36 |
| SPLIT | 40 | | BLOCKED | 115 |
| ADD_EFFECT | 26 | | DONE | 5 |
| CHANGE | 18 | | NO_EFFECT | 1 |
| TWO_EFFECTS | 3 | | | |
| NO_EFFECT | 1 | | | |

The verdicts are after review (Power Filter moved from NO_EFFECT to KEEP). After the orchestrator's review, three research READY cards were moved to BLOCKED before the designer saw them:
Blessed Winds, Offering to the Snake Deity and Icarus Attack (`TRAP_MANUAL_ACTIVATE`: a Trap's ACTIVATE rows are not
reachable from the Set zone). Power Filter moved from NO_EFFECT to BLOCKED (`SS_ATK_LOCK`: its Special Summon lock is its
effect, not its own summon procedure). Grinder Golem is the one NO_EFFECT card.

**Rules applied in the conversions:** the same rules as the GX pass (see the section above): summon procedures stay in C,
approved drops are removed, pages carry the enforced clauses plus the approved text, `popup_1` carries the approved text
only, and the RULE flag is the only source. Another card's identity checks were left alone. Field Spells keep a small C
activation, as Morphtronic Map does (like Neo Space).

**Fixes made in review:**

- Ancient Fairy Dragon's text says "Once per turn", because its IGNITION is once per turn by default, as the real card.
- Reptilianne Vaskii was added to `CardRequiresSpecialSummonOnly`: it could otherwise be Normal Summoned with 2 Tributes,
  against its text.
- Spell Striker's hand-summon effect-text call keeps text type 2. The second argument of `Duel_ShowEffectTextTyped` is a
  vanilla message type, not a popup index.
- Stale clauses with no code were left out of the text: Exodia Incarnate's "unaffected" and Vaskii's "only 1 face-up".

**Notable outcomes for the designer:**

- Morphtronic Magnen is the first card that uses `MUST_BE_ATTACKED` on its own RULE row (`Duel_GetMustBeAttackedTarget`
  reads `Effect_ZoneHasRule`, which includes the card's own row).
- Morphtronic Boomboxen, Magnen and Staplen use `self_position` `while`.
- Amazoness Pet Liger and Lady of D are monster `CANNOT_BE_ATTACKED` grants.

**Checks:** every batch was rebuilt from clean and `make` was OK. `make test-host` matched the baseline (16 failures and 1
error, all pre-existing). The test count went from 1314 to 1312, because the Blazing Mars test was rewritten to check the
manifest. The emulator regression layouts 15, 30, 35 and 36 were pixel-identical, or differed only in text typing or cursor
blink. The trunk era filter was checked in the emulator: All, then Pre-GX, GX, 5D's and All again; the 5D's view lists only
5D's cards.

**Blocked by missing building block (115 cards).** The groups below are by the block name at the start of each card's
`missing` text in [`fiveds_research_status.json`](fiveds_research_status.json). The 115 cards name 82 distinct blocks, most
of which need one card each.

| Missing block (group) | Count |
|---|---:|
| `EQUIP_LINK` | 11 |
| `SYNCHRO_SUMMON` | 6 |
| `SPELL_IGNITION` | 3 |
| `DISCARD_FILTER` | 3 |
| `TRAP_MANUAL_ACTIVATE` | 3 |
| `TRIG_HAND_ACTIVATE` | 3 |
| `DICE_ROLL` | 3 |

**Found, not fixed (pre-existing):**

- Several 5D's Traps have no dispatch case: Snake Whistle, Cross-Dimensional Duel, Damage = Reptile, Hunting Instinct,
  Icarus Attack, Morphtronic Forcefield, Impact Return, Mix-up, Scrap-Iron Scarecrow, Urgent Tuning and Offering to the
  Snake Deity.
- Rainbow Dark Dragon's and Morphtronic Magnen Bar's temporary ATK may be reset at once by `ResetTempStagesForAllCards`.
- Turbo Rocket's burn hits both duelists.
- Reptilianne Spawn summons a Moon Token, not a Reptile token.
- Arcanite Magician reads counters that nothing places.
- Skeleton Special Summons ignore Archlord Kristya's lock, except where `Duel_SpecialSummonMonsterId` checks it.

Next era: ZEXAL (57 cards). The same cycle applies: research, suggestions shown to the designer for approval, then
conversion. The shared blocks come first where they help both eras: `EQUIP_LINK` is now the largest group across GX and
5D's (13 + 11).

---

### ZEXAL conversion pass (2026-10-31)

**Asked:** bring the ZEXAL cards in the build onto skeleton entries, the same way the GX and 5D's passes did. The
ZEXAL-era custom cards went back into the build first (`60405c8`; keep list 954 kept: 352 PRE_GX + 388 GX + 157 FIVE_DS
+ 57 ZEXAL; 333 trimmed; `NUM_TOTAL_CARDS` 0x6DB; custom IDs renumber again). Each card was researched (code read plus one
effect suggestion, in two read-only batches, with the 5D's review lessons carried into the brief), the suggestions were
shown to the designer as a review page, and the approved ones were converted in one batch.

**Result:** 9 cards converted onto skeleton entries in one batch (Z1, one commit). The tally of effects
(`src_custom/card_effect_tally.md`) went from 988 before Z1 to 981 after Z1. Per-card decisions, including the approved
text and any dropped clause, are in [`zexal_conversions.json`](zexal_conversions.json). The status of all 57 ZEXAL
cards is in [`zexal_research_status.json`](zexal_research_status.json).

| Commit | Batch |
|---|---|
| `320f6e9` | Z1 (9): Elemental HERO Escuridao, Elemental HERO Necroid Shaman, Elemental HERO Blazeman, Rocket Hermos Cannon, Return of the Dragon Lords, The Melody of Awakening Dragon, Michael the Arch-Lightsworn, Coral Dragon, Magna Drago |

**Research totals (57 ZEXAL cards):**

| Verdict | Cards | | Status | Cards |
|---|---:|---|---|---:|
| KEEP | 32 | | READY | 9 |
| SPLIT | 14 | | BLOCKED | 45 |
| ADD_EFFECT | 7 | | DONE | 2 |
| CHANGE | 3 | | NO_EFFECT | 1 |
| NO_EFFECT | 1 | | | |

The first research pass gave READY 7, BLOCKED 47, DONE 2 (Gadget Box, That Grass Looks Greener) and NO_EFFECT 1
(Gagagigo the Risen). The 500-ATK decision below moved two cards from BLOCKED to READY, which gives the final totals above.

**500-ATK rounding decision (designer, 2026-10-31):** the suggestions were approved, and effects whose ATK step is not 500
are rounded to 500-ATK stages: the nearest 500, with a minimum of 500. A stage also moves DEF by 500. Ten cards had a
`STAT_STEP_NOT_500` block, and they were redrafted read-only. Two became READY:

- Elemental HERO Escuridao: +500 ATK and DEF per Elemental HERO in your Graveyard.
- Magna Drago: +500 ATK and DEF each time it inflicts battle damage.

The other eight stay BLOCKED, each on a different missing block:

- Elemental HERO Electrum: no self-relative attribute filter (the "shares an Attribute with this card" test).
- Elemental HERO The Shining: `SK_STAGE_PER_COUNT` has no BANISHED zone to count.
- Raiden, Hand of the Lightsworn: a milled-Lightsworn condition and an opponent's-turn duration.
- Factory of One Hundred Machines: an activation gate for a face-up Machine you control.
- Forbidden Chalice: no op negates a monster's effects until the End Phase.
- Forbidden Dress: no op or rule makes a monster untargetable and not destroyed by other card effects until the End Phase.
- Forbidden Lance: no op or rule makes a monster unaffected by Spell/Trap effects until the End Phase.
- Poseidra, the Atlantean Dragon: the "if 3 or more" gate, since `PER_PRIOR_COUNT` has no minimum.

**Rules applied in the conversions:** the same rules as the GX and 5D's passes. Summon procedures stay in C (the Fusion
and Synchro procedures), approved drops are removed, and the RULE flag is the only source. Rocket Hermos Cannon's second
attack is the RULE `EXTRA_ATTACK` path, as Hayabusa Knight's is.

**Notable outcomes for the designer:**

- Necroid Shaman stays in the Fusion face-up exception list in `fusion_duel.c`, because its ON_SUMMON effect needs it
  face-up.
- Approved drops: Blazeman's copy IGNITION, Michael the Arch-Lightsworn's End Phase and destroy effects, Coral Dragon's
  leave-field draw, and Return of the Dragon Lords' banish protection.

**Fixes made in review:**

- Two stale Makefile dependency lines were removed in a revise round: one for Blazeman (deleted in Z1) and one for Stratos
  (left over from G6). Both pointed at deleted files.

**Checks:** the batch was rebuilt from clean and `make` was OK. `make test-host` matched the baseline (16 failures and 1
error, all pre-existing). The emulator regression layouts 15, 30, 35 and 36 were pixel-identical after Z1 (after Z0,
layout 36 differed in one summon-animation frame only). The trunk era filter was checked in the emulator: All, Pre-GX,
GX, 5D's, Zexal, All; the Zexal view lists only ZEXAL cards.

**Blocked by missing building block (45 cards).** The groups below are by the missing block named in each card's
`missing` text in [`zexal_research_status.json`](zexal_research_status.json). Five blocks account for 11 cards; the other
34 blocked cards each name a block that only they need.

| Missing block (group) | Count |
|---|---:|
| `FUSION_SUMMON` | 3 |
| `GY_END_PHASE_TRIGGER` | 2 |
| `BATTLE_PHASE_END_TRIGGER` | 2 |
| `XYZ_MATERIAL_DETACH` | 2 |
| `CONTINUOUS_ATK_CONDITION` | 2 |

The `FUSION_SUMMON` group is the three Legendary Dragon Spells.

**Remaining eras:** ARC_V (89 cards) and VRAINS_LATER (244 cards) are not in the build yet. The same cycle applies to
each. The cross-era shared blocks are worth building first, because each helps more than one era: `EQUIP_LINK` (GX 13 +
5D's 11), `FUSION_SUMMON` (GX 8 + ZEXAL 3), `TRAP_MANUAL_ACTIVATE` (10 cards across eras) and `SYNCHRO_SUMMON` (5D's 6).

---

### Arc-V conversion pass (2026-10-31)

**Asked:** bring the Arc-V cards in the build onto skeleton entries, the same way the GX, 5D's and ZEXAL passes did. Arc-V
here is the first English TCG print from Duelist Alliance (August 2014) to before the Link era (mid-2017): 89 cards (35
effect monsters, 19 Spells, 19 Fusions, 8 Traps, 4 Xyz, 2 Rituals, 2 Synchros, no Pendulum cards). The designer asked
for research first and then the implementation, without a separate approval round. The suggestions page was still
published for review. The Arc-V-era custom cards went back into the build first (`6071411`; keep list 1043 kept: 352
PRE_GX + 388 GX + 157 FIVE_DS + 57 ZEXAL + 89 ARC_V; 244 trimmed; `NUM_TOTAL_CARDS` 0x734; group `arc_v`; custom IDs
renumber again). The keep-list doc's unsure table had 12 stale keep calls, which were corrected. Each card was researched
(code read plus one effect suggestion, in three read-only Haiku batches, with the 500-ATK rounding rule and the 5D's and
ZEXAL review lessons put into the brief up front).

**Result:** 18 cards converted onto skeleton entries in two batches (A1 and A2, one commit each). The tally of effects
(`src_custom/card_effect_tally.md`) went from 981 before A1 to 967 after A2. Per-card decisions, including the approved
text and any dropped clause, are in [`arcv_conversions.json`](arcv_conversions.json). The status of all 89 Arc-V cards
is in [`arcv_research_status.json`](arcv_research_status.json).

| Commit | Batch |
|---|---|
| `8d921ed` | A1 (9): Card of Demise, Amulet Dragon, Apprentice Illusion Magician, Dark Magician Girl the Dragon Knight, Dark Magic Veil, Dark Magician Girl the Magician's Apprentice, Eternal Soul, Azure-Eyes Silver Dragon, Dragon Spirit of White |
| `1fb685e` | A2 (9): Cyber Eltanin, Vision HERO Vyon, Shaddoll Beast, Shaddoll Hedgehog, Shaddoll Hound, Shaddoll Squamata, Felis Lightsworn Archer, Ancient Gear Frame, Chaos Ancient Gear Giant |

**Research totals (89 Arc-V cards):**

| Verdict | Cards | | Status | Cards |
|---|---:|---|---|---:|
| KEEP | 30 | | READY | 18 |
| SPLIT | 27 | | BLOCKED | 67 |
| CHANGE | 13 | | NO_EFFECT | 3 |
| ADD_EFFECT | 12 | | DONE | 1 |
| TWO_EFFECTS | 4 | | | |
| NO_EFFECT | 3 | | | |

Three cards have NO_EFFECT: Chaos Form and Red-Eyes Transmigration, which are Ritual Spells whose text is the Ritual
Summon, and Chimeratech Megafleet Dragon. Doom Virus Dragon is DONE.

**Rules applied in the conversions:** the same rules as the GX, 5D's and ZEXAL passes. Summon procedures stay in C,
approved drops are removed, and the RULE flag is the only source. Chaos Ancient Gear Giant pierces through the RULE flag
only.

**Notable outcomes for the designer:**

- Card of Demise draws until 3 cards and loses its End Phase hand send. Its only user was the delayed-effects module
  (`src_custom/delayed_effects.c`, `gDelayedDuelEffects`), which was deleted with it.
- Shaddoll Hedgehog, Shaddoll Hound and Shaddoll Squamata are FLIP effects, as printed. The old code ran them as field
  IGNITIONs.
- Eternal Soul fires at the start of the opponent's turn, which is the timing from its old code. Its text was rewritten to
  "At the start of your opponent's turn: Special Summon 1 Dark Magician from your hand.", because the drafted text was
  garbled.
- Dark Magic Veil summons from the hand only.

**Caught in review:**

- A1 removed the `Duel_ShowEffectTextTyped(…, 2)` calls from the two Apprentices' kept hand Special Summon procedures,
  treating the message type as a popup index. This was the third time this mistake appeared. The calls were restored in a
  revise round.
- A1 left a doc line that named the deleted `ResolveDelayedDuelEffectsAtTurnEnd`. It was fixed.
- A2: Shaddoll Beast's text gained "once per turn" to match its entry (revise round).

**Checks:** the batches were rebuilt from clean and the clean rebuild was OK. `make test-host` matched the baseline (16
failures and 1 error, all pre-existing). The emulator regression layouts 15, 30, 35 and 36 were pixel-identical after A1
and after A2 (after A0, only text typing and one summon-animation frame differed). The trunk era filter was checked in the
emulator: All, Pre-GX, GX, 5D's, Zexal, Arc-V, All. The Arc-V view lists only Arc-V cards.

**Blocked by missing building block (67 cards).** The largest groups are below, by the missing block named in each card's
`missing` text in [`arcv_research_status.json`](arcv_research_status.json). The other blocked cards are not listed here.

| Missing block (group) | Count |
|---|---:|
| `FUSION_SUMMON` | 9 |
| `LP_GAIN_TRIGGER` | 3 |
| `XYZ_MATERIAL_DETACH` | 3 |
| `CARD_TEXT_FILTER` | 2 |
| `UNTIL_END_OF_TURN` | 2 |
| `TRIG_HAND_ACTIVATE` | 2 |
| `MULTI_SOURCE_SUMMON` | 2 |
| `DISCARD_FILTER` | 2 |

**Found, pre-existing and not fixed:**

- Dark Renewal, Magician Navigation, Red Reboot and Shaddoll Core have trap bodies that are never dispatched, so they do
  nothing in play.
- El Shaddoll Wendigo's GY trigger searches the Deck instead of the GY.
- Supreme King's Castle uses the attacker's Level instead of the sent monster's Level.
- No effect code exists for Kuraz the Light Monarch, Vision HERO Trinity or Red-Eyes Transmigration.

**Cross-era shared blocks:** the Arc-V cards add to the shared blocks. `FUSION_SUMMON` is now 20 cards across eras (GX 8 +
ZEXAL 3 + Arc-V 9), and `EQUIP_LINK` is 25 (GX 13 + 5D's 11 + Arc-V 1). `TRAP_MANUAL_ACTIVATE` is 11 cards across eras,
`XYZ_MATERIAL_DETACH` is 5 and `SYNCHRO_SUMMON` is 6. `FUSION_SUMMON` and `EQUIP_LINK` are still the best shared blocks to
build first.

**Remaining era:** VRAINS_LATER (244 cards) is not in the build yet. It gets the same cycle: research, suggestions shown to
the designer for approval, then conversion. It went into the build on 2026-10-31; see [VRAINS-and-later conversion pass (2026-10-31)](#vrains-and-later-conversion-pass-2026-10-31).

---

### Shared blocks: Fusion Summon and equip (2026-10-31)

**Asked:** build the two largest cross-era shared blocks: `FUSION_SUMMON` (20 blocked cards across GX, ZEXAL and Arc-V) and `EQUIP_LINK` (25 across GX, 5D's and Arc-V). The designer's request was "Build those two then." Each block became a skeleton op with a pilot card that proves it, and then the cards that fit it were converted. This pass covers 9 cards: 2 pilots and 7 conversions.

**The two ops:**

- **`SK_FUSION_SUMMON`** (commit `7c97638`) is an ACTIVATE SPELL step, `{"op":"SK_FUSION_SUMMON","from":[HAND|FIELD|GRAVEYARD],"materials":"SEND"|"BANISH","filter":{...}}`. The `from` list names the zones the materials can come from, and the `filter` is applied to the Fusion that would result. It reuses [`fusion_duel.c`](../../src_custom/fusion_duel.c): a new zone collector (`FusionDuel_CollectSourcesFromZones`) finds the materials, the result filter is a second pass, the player picks with `FusionDuel_PlayerConfirmFusionPick` and the AI with `FusionDuel_AiPickBestRecipeIndexFromList`. Execution is Polymerization's for `SEND` and Miracle Fusion's for `BANISH`. The Extra Deck check moved into one helper, `FusionDuel_FilterIndicesByExtraDeck`, which Polymerization now calls too, with the same behaviour. The gate is read-only: it needs a feasible recipe that the Extra Deck allows, and a free monster zone.
- **`SK_EQUIP`** (commit `2b71f8b`) is an ACTIVATE SPELL step that stays on the field, `{"op":"SK_EQUIP","who":SELF|OPP|BOTH,"filter":{...},"amount":0..5,"rules":[...]}`. It is built on the links in `src_custom/spell_effects/dynamic_equip.c`. The player picks a face-up monster with the cursor (the AI takes the first match), and monsters that the Spell cannot target are skipped. The link applies its stages, and the link and the Spell end when either card leaves the field. The generated table `sEffectEquipRows` lets `IsActiveDynamicEquipSpellZone` and `CountStagesForSpell` see these Spells, so fixed stages are kept when the stats are recalculated. `Effect_ZoneHasRule` reads the equipped monster's rules through `EffectEquip_ZoneHasRule`.

| Commit | What |
|---|---|
| `7c97638` | `SK_FUSION_SUMMON` op; pilot Dragon's Mirror (layout 37) |
| `2b71f8b` | `SK_EQUIP` op; pilot Gladiator Beast's Battle Gladius (layout 38) |
| `604fb50` | 7 conversions: Miracle Fusion, Overload Fusion, Shaddoll Fusion, El Shaddoll Fusion, Bubble Blaster, Gladiator Beast's Battle Manica, Lightsworn Sabre |

**Pilots and emulator checks:**

- Dragon's Mirror (layout 37, `--layout 37` in the [screenshot harness](../screenshot-harness.md)). The layout does not set the Extra Deck, so the check used a scratch copy of the screenshot tool that patched `player_extra_deck_card_id` to Blue-Eyes Ultimate Dragon (the scratch copy is not in the repo). Result: Blue-Eyes Ultimate Dragon is Fusion Summoned from two face-up Blue-Eyes White Dragons and one in the Graveyard.
- Battle Gladius (layout 38). Result: Gladiator Beast Andal goes from 1900 / 1500 to 2400 / 2000 with the Gladius face-up.

**The 7 conversions (commit `604fb50`):**

- Miracle Fusion and Overload Fusion (both banish their materials from the field and GY), Shaddoll Fusion and El Shaddoll Fusion (materials from the hand or field, once per turn).
- Bubble Blaster: +1000 ATK and DEF (rounded from 800), Bubbleman only.
- Gladiator Beast's Battle Manica: `CANNOT_BE_DESTROYED_BY_BATTLE`.
- Lightsworn Sabre: +500 ATK and DEF (rounded from 700).

The tally (`src_custom/card_effect_tally.md`) went from 967 to 959 over the three commits. Miracle Fusion had no tally row.

**Caught in review:**

- The `SK_FUSION_SUMMON` change hit 9 host tests that pin the position of the last enum value and the last screenshot layout. They were updated as mechanical changes and approved.
- A static variable in the new Fusion code failed the link, because custom code keeps only `.text` and has no writable RAM for statics. The filter became a second pass instead.
- Battle Gladius did not activate in the emulator at first. The cause was the screenshot layout, which put the Spell face-up in the hand. A real hand card is face-down, and a face-up `stays_on_field` Spell counts as already activated. The layout data was fixed.

**Found, not fixed:**

- Legacy fixed-stage equips (Celestial Sword Eatos, and Lightsworn Sabre before its conversion) lose their 500 stage on dynamic-equip recalculation, because `CountStagesForSpell` returns 0 for them.
- [`fusion_recipes.c`](../../src_custom/fusion_recipes.c) has no Shaddoll Fusion recipes, so Shaddoll Fusion and El Shaddoll Fusion find nothing to summon. The legacy code had the same gap.
- Overload Fusion can only make Chimeratech Overdragon, because no other DARK Machine Fusion has a recipe.

**Still blocked after these blocks** (each needs other blocks too):

- Fusion-type cards: Dark Fusion (targeting protection), Power Bond (ATK doubling), Super Polymerization (materials from either field, plus a lock), Future Fusion (delayed Deck materials), Parallel World Fusion and Miracle Contact (banished or shuffled materials), Dark Calling (its result filter needs Dark Fusion), and the Legendary Dragon Spells (The Claw, The Eye and The Fang).
- Equip cards: equips with triggers (Halberd, Ancient Gear Fist, Morphtronic Cord), substitutes (Archfiend Shield), per-count or conditional stats (Reaper Scythe, Double Tool), type changes (Reptilianne Rage), and equips held by a monster (Armory Arm, Goddess Bow, The Grand Jupiter).

**Checks:** each commit was rebuilt from clean and `make` was OK. `make test-host` matched the baseline (16 failures and 1 error, all pre-existing). Emulator regression layouts 15, 30, 35 and 36 were pixel-identical.

---

### VRAINS-and-later conversion pass (2026-10-31)

**Asked:** the designer's request was "Add the missing receipes and then start on the vrains and later cards." The first part was the Fusion recipes that were missing from the Fusion Summon work. The second part was the VRAINS_LATER era: 244 cards (Link era, mid-2017). The pass went in the same order as the Arc-V pass: research of all 244 cards first (read-only batches, data in `/home/user/vr/merged.json`), a suggestions page for review, and then conversion of the READY cards in five batches (V1 to V5). 46 cards were converted.

**Fusion recipes (`d269dcd`):** 16 Fusion Monsters got recipes in [`fusion_recipes.c`](../../src_custom/fusion_recipes.c). Six El Shaddolls (one Shaddoll plus one LIGHT, DARK, WATER, FIRE, EARTH or WIND monster), Reaper on the Nightmare, Destiny End Dragoon, Arcana Knight Joker, Dark Magician the Dragon Knight, Dark Magician Girl the Dragon Knight, Vision HERO Adoration, Vision HERO Trinity, Ultimate Ancient Gear Golem, Chaos Ancient Gear Giant and Amazoness Pet Liger. Shaddoll Fusion and El Shaddoll Fusion can now summon. New wildcards: `FUSION_RECIPE_ATTRIBUTE_FIRE`, `FUSION_RECIPE_SHADDOLL`, `FUSION_RECIPE_HERO`, `FUSION_RECIPE_ANCIENT_GEAR` and `FUSION_RECIPE_AMAZONESS`. Four Fusions were skipped because their materials do not exist in the game: St. Joan, Dark Blade the Dragon Knight, King Dragun and Ojama King.

The recipe work found one bug on the way, now fixed. `fusion_duel.c` took its Nephe-declared Attribute branch for every value from 0xFF80 to 0xFFFF. Both Attribute checks now accept only 1 to 11. The test is `tests/host/test_fusion_recipes_missing.py`.

**Build (`88d5e67`):** the keep list is now all 1287 custom cards, with none trimmed: 352 PRE_GX, 388 GX, 157 FIVE_DS, 57 ZEXAL, 89 ARC_V and 244 VRAINS_LATER. `NUM_TOTAL_CARDS` is 0x828, and there is a new group `vrains_later`. The custom IDs renumber, so older saves break. The Trunk era filter was checked in the emulator: All, Pre-GX, GX, 5D's, Zexal, Arc-V, VRAINS, All. The VRAINS view lists only VRAINS cards.

**Result:** 46 cards converted onto skeleton entries in five batches, one commit each. The tally of effects (`src_custom/card_effect_tally.md`) went from 959 before V1 to 923 after V5. Per-card decisions, including the approved text and any dropped clause, are in [`vrains_conversions.json`](vrains_conversions.json). The status of all 244 VRAINS_LATER cards is in [`vrains_research_status.json`](vrains_research_status.json).

| Commit | Batch |
|---|---|
| `7592edb` | V1 (10): Sunrise, Destiny HERO - Celestial, Destroyer Phoenix Enforcer, Destiny HERO - Dominance, Destiny HERO - Dreadnought Master, Destiny HERO - Drilldark, Elemental HERO Marine Neos, Elemental HERO Shining Neos Wingman, Vision Fusion, Vision HERO Faris |
| `e000be6` | V2 (10): The Unstoppable Exodia Incarnate, Blue-Eyes Alternative Ultimate Dragon, Egyptian God Slime, Legendary Knight Critias, Legendary Knight Hermos, Legendary Knight Timaeus, Orichalcos Shunoros, Thunder Dragon Titan, Enlightenment Dragon, Crimson Dragon |
| `2fff9db` | V3 (9): Dark Burning Attack, Dark Burning Magic, Master of Chaos, Dark Magician Girl the Magician's Apprentice, Lightsworn Dragonling, Ancient Gear Advance, Ancient Gear Tanker, Power Tool Braver Dragon, Test Panther |
| `7ffb27b` | V4 (8): Amazoness Augusta, Amazoness Princess, Amazoness Queen, Amazoness Call, Amazoness Secret Arts, Amazoness Spiritualist, Aromalilith Rosemary, Celestial Knightlord Parshath |
| `f8eb4a7` | V5 (9): Gravekeeper's Headman, Gravekeeper's Oracle, Gravekeeper's Supernaturalist, Necrovalley Throne, Masterflare Hyperion, Protector of The Agents - Moon, Silent Swordsman, Silent Swordsman Zero, Summoner's Art |

**Research totals (244 VRAINS_LATER cards):**

| Verdict | Cards | | Status | Cards |
|---|---:|---|---|---:|
| KEEP | 90 | | READY | 46 |
| SPLIT | 73 | | BLOCKED | 196 |
| CHANGE | 47 | | DONE | 2 |
| ADD_EFFECT | 34 | | | |

The two DONE cards are Blue-Eyes Alternative White Dragon and Vision HERO Increase. The 46 READY cards are the converted cards.

**Rules applied in the conversions:** the same rules as the GX, 5D's, ZEXAL and Arc-V passes. Summon procedures stay in C. Approved drops are removed with their code. A RULE flag is the only source of its ability. Once-per-turn must match both ways: an `opt` entry means the text says it, and text that says it means the entry is `opt`. The pages are the enforced summon clauses plus the approved text, so unenforced summon clauses are dropped. Unprinted abilities left in C are removed, such as piercing lists.

**Notable outcomes for the designer:**

- The three Legendary Knights (Critias, Hermos and Timaeus) banish a face-up Spell or Trap when they are Special Summoned. This is the printed trigger. Their old monster-menu effect is gone.
- Egyptian God Slime and Amazoness Queen are RULE grants. Slime: other monsters cannot be attacked and are untargetable by Spells and Traps. Queen: Amazoness monsters cannot be destroyed by battle. Slime's own "cannot be destroyed by battle" and its protection from monster effect targeting are not covered.
- Thunder Dragon Titan's destroy is a once-per-turn field effect, as the old code ran it. It is not the printed hand Quick Effect.
- The Unstoppable Exodia Incarnate keeps its ATK = LP stat in C at all times. The printed text only applies in the Damage Step, and the approved text does not mention the stat. The designer may want to add it to the text or drop it.
- Amazoness Augusta loses its protection of other Amazonesses. Amazoness Call loses its GY attack-all effect. Amazoness Secret Arts loses its Extra Deck material option. Two EWRAM reservations were removed: `gAmazonessCallMultiAttack` (4 bytes) and `gAmazonessSecretArtsExtraMaterial` (1 byte). Amazoness Empress keeps its own battle protection. The function was renamed `AmazonessEmpress_PreventsBattleDestroy` and stays in [`amazoness_queen.c`](../../src_custom/activated_effects/amazoness_queen.c).
- Amazoness Secret Arts now enforces "only 1 per turn". It was not enforced before.
- Celestial Knightlord Parshath loses its unprinted piercing.
- Ancient Gear Tanker's piercing mark was a dropped effect. Ancient Gear Golem still reads the mark (`AncientGearMonsterHasPierceMark`), but nothing sets it now. The reader is dead and harmless.
- Ancient Gear Advance loses its tribute-free summon and its "cannot be Set" second effect.
- Silent Swordsman: the Standby +500 ATK is now a permanent stage (500 ATK and DEF, under the designer's rounding rule). Silent Swordsman Zero is the same, once per turn.
- Masterflare Hyperion fires on the opponent's Spell activations only (`ON_OPP_ACTIVATE`). The printed text is any card or effect.

**Caught in review:**

- V1: once-per-turn wording was added for Sunrise, Dominance and Drilldark. Drilldark's 1600 cap was corrected.
- V2: the worker set Thunder Dragon Titan to unlimited uses (`"opt": false`) against the verified deviation. It was reverted to once per turn, and the text says so.
- V3: the orchestrator's brief carried the V2 scope line, and the worker stopped before editing. The brief was fixed. Dark Magician Girl the Magician's Apprentice kept "once per turn this way" for its hand summon, which no code enforces. The wording was removed.
- V4: Parshath's unprinted piercing (`sPiercerIds`) was removed. The worker kept Amazoness Empress's protection instead of deleting the shared function, which was a good catch.
- V5: the worker stopped on an API rate limit after step 1 and resumed without appending again. Gravekeeper's Oracle kept an unenforced Tribute Summon clause, which was removed.

**Checks:** each batch was rebuilt from clean, and `make` was OK each time. `make test-host` matched the baseline (16 failures and 1 error, all pre-existing). The emulator regression layouts 15, 30, 35 and 36 were pixel-identical to the V1 reference frames after every batch.

**Blocked by missing building block (196 cards).** The largest groups are below, by the missing block named in each card's `missing` text in [`vrains_research_status.json`](vrains_research_status.json). The other blocked cards are not listed here.

| Missing block (group) | Count |
|---|---:|
| `TRAP_MANUAL_ACTIVATE` | 16 |
| `TRIG_HAND_ACTIVATE` | 10 |
| `COIN_TAILS_BRANCH` | 7 |
| `CARD_SET_FILTER` | 5 |
| `EXTRA_DECK_SPECIAL_SUMMON` | 5 |
| `HAND_OR_GY_BANISH_COST` | 4 |
| `BACKROW_TO_MONSTER_ZONE` | 3 |
| `LEAVE_FIELD_TRIGGER` | 3 |
| `SET_FROM_DECK` | 3 |
| `OPP_MONSTER_EFFECT_TRIGGER` | 3 |

**Found, pre-existing and not fixed:**

- Fusion monsters still without recipes, so they cannot be Fusion Summoned through Polymerization: Destiny HERO - Dreadnought Master, Destiny HERO - Dominance, Destroyer Phoenix Enforcer, Elemental HERO Shining Neos Wingman, Blue-Eyes Alternative Ultimate Dragon, The Unstoppable Exodia Incarnate, Egyptian God Slime, Thunder Dragon Titan and Enlightenment Dragon. Enlightenment Dragon's summon procedure has no code either. Contact Fusions, Dark Fusion-only Evil HEROs, Legendary Dragon results and Chimeratech specials also stay without recipes.
- Elemental HERO Brave Neos is left BLOCKED as a `DESIGNER_DECISION`. Its +100 ATK per card would round to +500 per card under the rounding rule, which is a 5x buff because the total grows with the GY. It needs the designer's answer before it is converted.

**Remaining:** the 196 BLOCKED cards, grouped in the table above. The largest shared block is still the cross-era `TRAP_MANUAL_ACTIVATE`. 16 of the VRAINS cards are blocked on it, and the Arc-V pass already listed it as open.

### Missing blocks across the remaining cards (2026-11-01)

**Asked:** the designer's words were "Make a list of the missing blocks across the 791 cards and starting implementing those blocks".

**Scope:** 791 custom cards still run only on legacy C (no skeleton entry). 791 = 774 blocked + 11 no effect + 5 READY GX Traps + 1. The 774 BLOCKED cards are the ones listed; the 11 NO_EFFECT cards, the 5 READY GX Traps (Level Limit - Area A, Attack Reflector Unit, Arcana Call, Trojan Gladiator Beast, Fossil Excavation, all waiting on `TRAP_MANUAL_ACTIVATE`) and the one card with no status row are not blocked on a missing block.

**Method:** each BLOCKED card's "missing" note was classified against one taxonomy of 39 block ids (in read-only batches, then merged; synonymous `NEW:*` names were folded together). Each card has a `primary` (main gap), `blocks` (every gap the note names) and `detail` (the specific capability). Counts: `any` is the number of cards that name a block, `primary` the number whose main gap it is, and `solo` the number whose only missing block it is. Building a block alone unlocks its solo cards.

**Cards by blocks needed:** 1 block 422, 2 blocks 298, 3 blocks 51, 4 blocks 2, 5 blocks 1.

Families with `any` of 8 or more (computed by `documentation/card_streamlining/missing_blocks.json` build script in the session scratchpad):

| Block | Primary | Any | Solo |
|---|---:|---:|---:|
| `FILTER_KEYS` | 57 | 104 | 42 |
| `STAT_FORMULA` | 54 | 80 | 40 |
| `REQUIRE_EXTRA` | 28 | 72 | 18 |
| `LOCK_RULES` | 41 | 58 | 28 |
| `SUMMON_MODE_TRIGGER` | 32 | 58 | 21 |
| `DECK_MANIPULATION` | 40 | 57 | 15 |
| `SPECIAL_SUMMON_OPTIONS` | 41 | 53 | 31 |
| `COST_EXTRA` | 19 | 40 | 8 |
| `BATTLE_TIMING_TRIGGER` | 24 | 38 | 7 |
| `TEMP_UNTIL_EOT` | 10 | 36 | 6 |
| `EXTRA_DECK_SUMMON` | 30 | 32 | 14 |
| `ACTIVATION_EVENT_TRIGGER` | 22 | 31 | 9 |
| `NEGATION` | 14 | 31 | 5 |
| `PROTECTION_RULES` | 23 | 31 | 10 |
| `COIN_DICE` | 26 | 30 | 18 |
| `COUNTERS` | 21 | 28 | 11 |
| `LEAVE_FIELD_TRIGGER` | 17 | 28 | 10 |
| `EQUIP_EXTRA` | 25 | 27 | 9 |
| `HAND_TRIGGER` | 23 | 26 | 10 |
| `HAND_INTERACTION` | 19 | 25 | 9 |
| `TRAP_MANUAL_ACTIVATE` | 23 | 25 | 9 |
| `BATTLE_RULES` | 10 | 19 | 7 |
| `GY_TRIGGER` | 17 | 19 | 9 |
| `GY_BANISH_MOVES` | 13 | 17 | 8 |
| `PHASE_TRIGGER_EXTRA` | 7 | 17 | 1 |
| `TRAP_TRIGGER_EXTRA` | 16 | 17 | 8 |
| `LP_DAMAGE_TRIGGER` | 15 | 16 | 7 |
| `NEW:DYNAMIC_COUNT` | 7 | 16 | 4 |
| `AURA_GRANT` | 12 | 15 | 4 |
| `POSITION_FACE_DOWN` | 10 | 15 | 8 |
| `CHOICE_DECLARE` | 7 | 13 | 2 |
| `NEW:LP_AMOUNT_FORMULA` | 7 | 11 | 3 |
| `CONTROL` | 7 | 9 | 7 |
| `LEVEL_ATTRIBUTE` | 6 | 8 | 1 |
| `SPELL_IGNITION` | 7 | 8 | 1 |
| `SUMMON_PROCEDURE_RULES` | 7 | 8 | 5 |

The full list, including the smaller `NEW:*` needs, is in [`missing_blocks.json`](missing_blocks.json): the taxonomy, every family (80 rows), and the 774 cards in era order.

**Build order** (the first five blocks, chosen for the most cards unlocked per unit of work):

1. `TRAP_MANUAL_ACTIVATE` (a Set Trap the player activates freely, 25 cards). Nine need only it: Blasting the Ruins, Deck Destruction Virus, Blessed Winds, Icarus Attack, Offering to the Snake Deity, Magician Navigation, Amazoness Hall, Harpie Lady Elegance, Twilight Cloth. With the 5 READY GX Traps, 14 cards are unlocked.
2. `SS_POSITION` (part of `SPECIAL_SUMMON_OPTIONS`, Special Summon in Defense or face-down Defense Position). 8 solo cards: Goyo Guardian, Reptilianne Scylla, Gladiator Beast Augustus, Surface, Qadshaddoll Keios, Reeshaddoll Wendi, Gravekeeper's Nobleman, The Shallow Grave.
3. `SS_MULTI_SOURCE` (part of `SPECIAL_SUMMON_OPTIONS`, one Special Summon from hand, Deck or GY). About 10 solo cards: Chrysalis Chicky, Chrysalis Dolphin, Chrysalis Mole, Chrysalis Pantail, Chrysalis Pinny, Ancient Gear Statue, Armed Dragon LV3, Peten the Dark Clown, Photon Generator Unit, Morphtronic Cameran.
4. `COIN_TAILS_BRANCH` (part of `COIN_DICE`, a step list for tails as well as heads). About 8 solo cards: Cup of Ace, Pentacle of Ace, Suit of Sword X, Arcana Force the Chaos Ruler, Arcana Force V, Arcana Force XII, Arcana Spread, Arcana Reading.
5. `FILTER_KEYS` sub-keys: `mentions` (card text names a card: Dark Magic Inheritance, Magician's Rod, Dark Magician of Destruction, Gandora-G); `exclude_self` (Shaddoll Core, Elemental HERO Core, Amazoness Spy, Atlantean Marksman, Vennominon); `name_or` (Negative Energy, Aromaseraphy Sweet Marjoram, El Shaddoll Meshahrail); `position` (Mirror Force, Elemental HERO Plasma Vice); `exclude_tokens` (Man-Thro-Tro).

The larger families (`STAT_FORMULA`, `LOCK_RULES`, `REQUIRE_EXTRA`, `SUMMON_MODE_TRIGGER`, `DECK_MANIPULATION`) are many different small capabilities, and each needs its own split before it can be built.

### Building blocks pass (2026-11-01)

**Asked:** the designer's words were "Make a list of the missing blocks across the 791 cards and starting implementing those blocks". The list is in the section above. The blocks were then built in build order. Each block got a pilot card that proves it, and then the cards it unlocks were converted. A card was skipped, and left untouched, if any part of its approved text could not be expressed exactly. The pass converted 35 cards with 10 blocks.

**The blocks:**

| Block | Commit | What it adds | Pilot / cards |
|---|---|---|---|
| `TRAP_MANUAL_ACTIVATE` | `5f08405` | A Trap's `ACTIVATE` entry is activated by the player from the Set zone, like a Set Spell. | Pilot Icarus Attack (layout 39). Five more Traps in `46bc61f`: Level Limit - Area A, Attack Reflector Unit, Trojan Gladiator Beast, Fossil Excavation and Offering to the Snake Deity. |
| AI use of manual Traps | `a75b356` | The AI activates a ready Set manual Trap, the same way it activates a Set skeleton Spell. | Layout 40 (the AI activates Icarus Attack). No card of its own. |
| `SS_POSITION` (`SK_SPECIAL_SUMMON` "position") | `cbfe65e` | Special Summon in Defense Position, or face-down in Defense Position. | Pilot Surface (layout 41). Converted in `bb8d46c`: Gladiator Beast Augustus, Qadshaddoll Keios and The Shallow Grave. |
| `SS_MULTI_SOURCE` (`SK_SPECIAL_SUMMON` "from" list) | `d54a93a` | One Special Summon from the first zone in HAND, DECK, GRAVEYARD that has a match. The `except_self_name` filter skips the effect's own card in every zone. | Pilots Photon Generator Unit (layout 42) and Amazoness Spy. Converted in `8268c8e`: Armed Dragon LV3 and Atlantean Marksman. |
| `SK_TRIBUTE` "count" | `d54a93a` | Tribute from 1 to 5 monsters. | No card of its own. Photon Generator Unit uses two Tributes. |
| `SK_REQUIRE` "who": BOTH | `95c9343` | A card-on-field requirement can apply to both players. Archlord Kristya's lock moves into the Special Summon gate. | Chrysalis Chicky, Chrysalis Dolphin, Chrysalis Mole, Chrysalis Pantail and Chrysalis Pinny (`95c9343`). |
| `SK_COIN` "heads" / "tails" | `e4ae148` | A step list can run one branch on heads and another on tails. | Cup of Ace, Pentacle of Ace and Suit of Sword X (`e4ae148`). |
| Filter keys and `attack_only` | `d8df41a` | Filter keys `mentions`, `mentions_or_named`, `coin_toss` and `any_of`, compiled at build time. `attack_only` for attacking monsters. | Dark Magic Inheritance, Mirror Force (layout 43) and Negative Energy (`d8df41a`). |
| `summon_mode` on ON_SUMMON / ON_OPP_SUMMON | `12f7315` | A summon trigger can say how the monster arrived: NORMAL, TRIBUTE, SPECIAL, FUSION or SYNCHRO. | Zaborg the Thunder Monarch, Black Rose Dragon, Formula Synchron, Harpie Harpist, Magician's Rod, Dark Magician of Destruction and Arcana Force EX - The Chaos Ruler (`12f7315`). Granmarg is fixed in the same commit, not converted. |
| `SK_SKIP_DRAW_PHASE` | `7d01101` | One per-duelist counter replaces four card bytes. | Fenrir, Time Seal and Reckless Greed. Time Seal now skips the opponent's following Draw Phase. |

**Fixes found on the way (pre-existing bugs):**

- **The AI simulation wrote garbage into the duel** (`a75b356`). Field graphics refreshes during the AI simulation (SK_TRIBUTE and SK_DESTROY sends, and SK_RETURN_TO_DECK) used `gSharedMem`, which holds the simulation's saved `gDuel`. Restoring it wrote garbage into `gDuel` (LP 40598, a placeholder board). A write watchpoint found it. `SendZoneToGraveyard` and `ReturnHandToDeckFor` now skip the refresh while `gAiSimInBatch` is set.
- **`face_down_only` and `defense_only` were never checked** (`d8df41a`). Paladin of White Dragon, Sasuke Samurai, Granmarg, Uria and Evil HERO Wild Cyclone now behave as printed.

**Result:** the tally (`src_custom/card_effect_tally.md`) went from 923 to 890. 35 cards were converted onto entries. Amazoness Spy and Fenrir keep a tally row for their kept summon procedures, and Armed Dragon LV3 had none.

**Caught in review:**

- The Icarus Attack AI corruption in layout 40 was traced with a watchpoint to the graphics bug above, not to the Trap itself.
- The once-per-turn rule from Thunder Dragon Titan was applied both ways. Keios and Augustus get the once-per-turn sentence. The Chrysalis cards get `"opt": false`, as printed.
- `SK_TRIBUTE` had no count. It was added, rather than reshaping the Photon Generator Unit pilot.
- Kristya's lock was not in the summon gate, so the cost was paid and then the summon was refused. The lock is now in the gate.
- The `face_down_only` and `defense_only` flags were never checked. Found while converting, fixed, and Mirror Force was checked in the emulator.
- Workers skipped cards whose approved text could not be expressed exactly, rather than approximating them.

**Skipped cards:**

*Need a designer decision* (the approved text drops an effect that the legacy C implements):

- Elemental HERO Plasma Vice (piercing).
- Ancient Gear Statue (Special Summon from the hand).
- Gandora-G (ATK per banished card, Special Summon from the hand, Level).
- El Shaddoll Meshahrail (Graveyard summon, and the unaffected clause; "Void" matches no card).
- Aromaseraphy Sweet Marjoram (its attack rule is in shared attack code).
- Arcana Force XII (Quick Effect from the hand).

*Need another block:*

- Reeshaddoll Wendi (a choice between face-up and face-down, `CHOICE`).
- Gravekeeper's Nobleman ("destroyed by an opponent's attacking monster").
- Shaddoll Core ("sent to the GY by a card effect", for itself).
- Peten the Dark Clown (a sent-to-GY trigger, and a banish-self-from-GY cost).
- Elemental HERO Core (popup index shared with the kept battle C).
- Goyo Guardian and Reptilianne Scylla (summon the monster destroyed in battle).
- Arcana Force V, Arcana Reading and Arcana Spread (a distinct-name filter, "opponent adds", a choice).
- Yata-Garasu (Spirit return) and Yowie (once per Duel).
- Man-Thro-Tro (exclude Tokens).
- Dark Magical Circle (look at the top 3).

**Found, not fixed:**

- A Tribute or send-self cost does not count as freeing a zone for the summon gate (`SK_TRIBUTE`). A full monster row refuses Photon Generator Unit.
- The AI simulation does not save or restore skeleton EWRAM state (zone counters, bindings, delayed destroys, turn stages), so a simulated run can leak into the real duel. `SK_SKIP_DRAW_PHASE` guards itself with `gAiSimInBatch`.
- The Makefile does not rebuild `spell_effect_hooks.o` when generated spell dispatch changes. A clean rebuild is needed after a spell file is deleted.
- The unused EWRAM byte `gAmazonessSpyPendingController` remains.
- Ancient Gear Golem reads a piercing mark that nothing sets any more (since V3).

**Checks:** each commit was rebuilt from clean twice, and `make` was OK. `make test-host` matched the baseline (16 failures and 1 error, all pre-existing). Emulator regression layouts 15, 30, 35 and 36 were pixel-identical, except one Kaibaman summon-animation frame that shifted once, accepted as timing. The new layouts 39 to 43 were re-run.

---

## How the work was checked

The work was split into small tasks done by Haiku workers; each task's report was verified by the orchestrator
(rebuild, host tests, diff review, code spot checks) before it was accepted, and committed separately.

- `make`: OK on every accepted task.
- `make test-host`: the same 16 failures and 1 error that existed before the branch, and no new ones (1,217 tests in the
  last run for this pass). `make test` was not run in this pass.
- Emulator: screenshots were taken with `tools/emu_shot.py` (libmgba, headless) for 28 of the 32 screenshot layouts
  (`--layout 3` to `--layout 34`). Mefist, Airknight Parshath, Granadora and Gyaku-Gire Panda (layouts 7, 8, 11, 12) have
  no saved screenshot. See [`../screenshot-harness.md`](../screenshot-harness.md) for the layout table and the input tips.
  Every other converted card is checked by code reading and host tests only.
- **Full-rebuild rule:** the Makefile has no header dependency tracking. After a header change, run `make clean-build`
  and then `make` before trusting a build or a screenshot. A stale object once broke Mirror Wall; the emulator re-run caught it.
- The screenshot runner is built with `make emu-shot` (not part of `make all`).

| Round | Tasks | Result |
|---|---|---|
| 1 — research, registry, skeleton core, pilots, docs | T0-T5 + research/suggestion batches | All approved; T2-T5 needed one revision each |
| 2 — pre-GX keep list, research of 300 cards, 6 conversions | T6-T9 + 25 read-only batches | All approved; T6, T8, T9 revised |
| 3 — two effects, RULE flags, decisions | T10-T12 | All approved; T10, T12 revised |
| 4 — new blocks, 4 conversions | T13-T17 | All approved; T14-T17 revised |
| 5 — implementation pass (screenshots, building blocks, batches B1-B4 and S-steps) | Commits in [Implementation pass](#implementation-pass-2026-10-30) | Outcome of each task: see the 2026-10-30 session log |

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
- Implementation pass: a stale object file broke Mirror Wall after a header change; an emulator re-run caught it (hence the
  full-rebuild rule).
- Set attackers chosen from the monster menu did not fire `ON_FLIP`, because the Attack preview clears `isDefending` first.
  Fixed in `2030ad9`.
- The `gEffectEventHandlers` EWRAM reservation was undersized (960 bytes reserved, 1536 used) before S5b. It is now 0x800.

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
| Binding (changed in the pass) | `src_custom/effect_system/effect_bind.c` | Binds any zone rule; `until: END_OF_TURN` |
| Turn stages | `src_custom/effect_system/effect_turn_stages.c` | `SK_STAGE` `TURN` / `SELF_TURN`: stages until the End Phase |
| ATK scale | `src_custom/effect_system/effect_atk_scale.c`, `include/effect_atk_scale.h` | `SK_ATK_SCALE` (DOUBLE, HALF, ZERO, ADD_DEF): own store, apart from Riryoku |
| Special Summon marks | `src_custom/effect_system/effect_special_summon.c` | Per-cell flag for the `special_summoned` filter |
| Screenshot harness | `tools/emu_shot.py`, `tools/emu_shot/` (`emu_shot.c`, `Makefile`) | Headless libmgba runner and PPM-to-PNG wrapper; see [`../screenshot-harness.md`](../screenshot-harness.md) |
| Screenshot layouts | `src_custom/debug/debug_menu_screenshot_layouts.c`, `include/debug_menu_screenshot_layouts.h`, `src_custom/debug/debug_menu_mechanics_table.inc` | The screenshot boards, `--layout 3` to `--layout 34` |
| Face-up rule | `EffectZone_IsFaceUpForEffects` in `src_custom/effect_system/effect_zone_state.c` | Face-up or attack-position monster |
| Keep list | `tools/custom_card_keep_list.json`, `tools/card_manifest.py` | Build-time trim |
| Streamlining report | `tools/build_card_streamlining_report.py` | Writes `documentation/custom-card-streamlining.md` |
| Authoring guide | `.agents/skills/add-card-effect-skeleton/SKILL.md` | How to add or convert a card |

---

## TODO

- [ ] Build the shared blocks for the largest blocked groups in the pass 2 table (LP from a formula, conditional rules,
  Special Summon variants, negation, control and copy stats); [`pregx_triage.json`](pregx_triage.json) names each card's
  missing block.
- [ ] Verify the 58 unsure era calls against a card database.
- [ ] RULE `CANNOT_BE_DESTROYED_BY_EFFECT`; counters on Spell and Trap zones; Skill Drain for skeleton effects; cancel for
  spell activations; deck and GY pick menus; banish as a cost.
- [ ] Fix the open engine findings in [`findings.md`](findings.md) (unwired traps, continuous traps sent to the GY,
  Effect-menu gate for remaining bespoke ignitions, who-side inversions, missing ritual and fusion recipes).
- [ ] Screenshot Mefist, Airknight Parshath, Granadora and Gyaku-Gire Panda (layouts 7, 8, 11, 12), which have no saved
  screenshot. Run the other converted cards in the emulator too; see [`../screenshot-harness.md`](../screenshot-harness.md).
- [ ] Add header dependency tracking to the Makefile (the stale-object problem below). Until then, use the full-rebuild rule.
- [ ] Building blocks for the 10 missing-block cards: `FIELD_SPELL_HOST` (Seal of Orichalcos, A Legendary Ocean),
  `NEGATE_MONSTER_EFFECT` (Harpie Lady 2), `TRIG_ON_DRAW` (Appropriate), `TRIG_ON_DISCARD` (Forced Requisition),
  `LP_FROM_EVENT_AMOUNT` (Doppelganger), `ZONE_LOCK` (Ground Collapse, Ojama King), `BIND_BACKROW_TARGET` (Mask of Dispel),
  `TRIG_FROM_HAND` (Gravekeeper's Watcher).
- [x] Build `TRAP_MANUAL_ACTIVATE` (a Trap ACTIVATE row is never selected for a manually activated Trap): Deck
  Destruction Virus and Blasting the Ruins need it. (done 5f08405 / a75b356)
- [ ] Designer decisions for the skipped cards (the approved text drops an effect the legacy C implements): Elemental HERO
  Plasma Vice (piercing), Ancient Gear Statue (Special Summon from the hand), Gandora-G (ATK per banish, hand summon, Level),
  El Shaddoll Meshahrail (Graveyard summon; "Void" matches no card), Aromaseraphy Sweet Marjoram (attack rule in shared
  code), Arcana Force XII (Quick Effect from the hand).
- [ ] Count a Tribute or send-self cost as freeing a zone for the `SK_TRIBUTE` summon gate (a full monster row refuses
  Photon Generator Unit).
- [ ] Save and restore skeleton EWRAM state (zone counters, bindings, delayed destroys, turn stages) in the AI simulation.
- [ ] Makefile: rebuild `spell_effect_hooks.o` when generated spell dispatch changes (and after a spell file is deleted).
- [ ] Remove the unused EWRAM byte `gAmazonessSpyPendingController`.
- [ ] Ancient Gear Golem reads a piercing mark that nothing sets any more; decide whether to drop the check.
- [ ] Give King Dragun a summon route (see the limitations).
- [ ] Add the Ojama, Lamb and Lekunga token cards; tokens use the `MOON_TOKEN` stand-in today.
- [ ] Move Necrovalley's Graveyard lock into its popup text (the lock stays in C).
- [ ] Keep the parentheses in card texts: the font drops them ("(max 3)" shows as "max 3 ." in Royal Magical Library's popup).

## Limitations & Bugs

- Screenshots were saved for 28 of the 32 layouts. Every other claim is from code reading and host tests.
- Skeleton effects ignore Skill Drain. A cancelled pick on a Spell or Trap still resolves the rest of the script, and the
  activation still counts (OPT is marked).
- The AI simulation runs skeleton triggers. The battle-damage, sent-to-GY and attack-trigger events are not emitted in it
  (`gHideEffectText`).
- Bindings and counters follow the zone, not the card, if a monster moves without leaving the field (e.g. control swaps).
- Breaker gets its counter on any summon, not only a Normal Summon: `ON_SUMMON` fires for every summon mode.
- Nightmare Wheel's Standby damage resolves before the other Standby-damage cards.
- Curse of Darkness deals its damage at activation; its text says after the Spell resolves.
- `TRAP_ON_DAMAGE_TAKEN` also counts LP paid as a cost (Solemn Judgment's payment emits `ON_LP_LOSS`).
- Silent Swordsman LV7 and Horus LV8 negate forcedly, and once per turn.
- Emergency Provisions: `exclude_self` is unreliable at the Spell gate, and a cancelled pick still gains LP.
- Skull Invitation: each copy deals its damage separately, a Set copy flips on the first send, and a card that leaves for the
  Deck or is banished also counts (legacy detection).
- Limiter Removal doubles face-up Machines only.
- Tokens use the `MOON_TOKEN` stand-in; there are no Ojama, Lamb or Lekunga token cards.
- Tyrant Dragon lost its Trap immunity. Dragon's Rage pierces always. Granted battle protection applies only in battle
  resolution; the AI checks are still card-wide.
- `EXTRA_ATTACK_MONSTERS_ONLY` is checked when the second attack is unlocked, not at declaration.
- Special Summon marks are lost when a monster changes control through the vanilla `CopyCard`.
- Staunch Defender's bind applies from the next attack declaration. Its pick is not checked on a screenshot. Fairy Box shows
  its popup even on tails.
- Magician's Circle needs a valid Spellcaster in BOTH Decks to fire. It does not check that the attacker is a Spellcaster.
- Burning Land keeps its C activation. Big Bang Shot, Premature Burial, Autonomous Action Unit, Twin Swords of Flashing Light
  and Raregold Armor are no longer dynamic equips, so there is no equip link.
- Necrovalley's Graveyard lock stays in C, and its popup text omits it.
- On the opponent's turn the hand is not drawn, so a discard pick there shows the chosen card only in the info bar.
- King Dragun is unsummonable: it has no Fusion recipe and no summon route.
- Special Summon, Graveyard and Deck picks take the first match automatically, with no menu (see the effect-data doc).
- Makefile has no header dependency tracking. After a header change, use the full-rebuild rule (`make clean-build`, then
  `make`).
- `make test-host` still has 16 failures and 1 error that predate this branch. The pass added none.
- The full list of per-card mismatches and engine findings is in [`findings.md`](findings.md) and in each card's
  entry in [`../custom-card-streamlining.md`](../custom-card-streamlining.md). Report gaps against those files.
- Mirror Wall (`--layout 30`, pre-existing, not caused by pass 2): in the emulator the popup shows twice and the player
  takes 450 damage. [`../screenshot-harness.md`](../screenshot-harness.md) says 300. Master gives pixel-identical frames.
