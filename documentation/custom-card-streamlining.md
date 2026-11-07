# Custom Card Streamlining (IDs 801+)

Every custom card past ID 800 that is in the default ROM build (the pre-GX keep list: 347 cards,
`CUSTOM_CARD_KEEP_LIST=1`), with what its effects do **in-game today** (read from the C code, not
the printed text) and a suggestion to cut it down to **one effect** (two where the card needs both) that the effect skeleton system
([`effect-data-system.md`](effect-data-system.md)) can build without per-card C.
The keep list rule and the per-card era calls are in [custom-card-keep-list.md](custom-card-keep-list.md).

---

## Index

- [Summary](#summary)
- [How to read an entry](#how-to-read-an-entry)
- [Engine-wide findings](#engine-wide-findings)
- [Cards](#cards)

## Summary

| Verdict | Cards |
|---|---:|
| Already one effect | 200 |
| Split | 77 |
| Needs an effect | 31 |
| One effect today — swap suggested | 24 |
| No effect | 12 |
| Two effects | 3 |
| **Total** | **347** |

Suggested one-effect versions that the v1 skeleton vocabulary can express as written: **81 / 347**.
Buildable today with implemented triggers and steps only: **64 / 347**.
Cards outside these counts need a vocabulary addition (named in each entry's *missing* line) or a bespoke escape hatch.

## Engine-wide findings

Found while reading the custom cards' code (206 in the first round, the 300 pre-GX additions in the second). **Confirmed** = checked in the code by the orchestrator;
**Likely** = consistent code reading by the research pass, not reproduced in-game. Nothing here was run
in an emulator.

### Fixed on this branch

| Finding | Effect | Fix |
|---|---|---|
| **Effect registry index lived in ROM** (confirmed) | `effect.c` built its card/event index at runtime into `APPEND_DATA` statics. `.append_data` is linked at `0x09800000` (ROM), so writes were dropped and every lookup read zeros. `Effect_TryActivate`, `Effect_QueryShouldActivate` and `Effect_DispatchEvent` never found anything: all 55 JSON scripts and all 32 hand-authored event rows were dead. Cards with no legacy fallback (Upstart Goblin) did nothing; Skyscraper's damage-step boost, Amazoness Village, Aroma Garden, Dark Magical Circle, Harpies' Hunting Ground and Ancient Gear Castle event effects never ran. | Index is now generated at build time as const data (`tools/generate_effect_scripts.py` → `effect_registry.inc`). |
| Card art not regenerated after a keep-list change (confirmed) | The art stamp did not depend on `tools/custom_card_keep_list.json`, so the pre-GX switch left `card_art_generated.inc` without art for the newly kept cards. | `Makefile` art stamp now depends on the keep list. |
| Voice generator rejected trimmed cards (confirmed) | `make` failed on `GRANADORA`; the committed voice table also held stale pre-trim card ids that pointed at unrelated cards (Marik / Strings / Serenity attack lines). | Removed-stub cards resolve to the never-matching `0xFFFF`. |
| Attack-position monsters failed the skeleton face-up test (confirmed) | An attack-position Normal Summon keeps `isFaceUp` 0 until the End Phase, so skeleton `ON_SUMMON` entries did nothing for it: Yellow Gadget, Gravekeeper's Chief and Doom Virus Dragon after an attack-position Normal Summon. | Skeleton face-up checks use `EffectZone_IsFaceUpForEffects` (fixed monster zone, not a Set). Commit 398a0a1. |
| Automatic pick without the cursor took one target per side (confirmed) | With `who: BOTH`, a destroy, return or stage step chosen by the AI (or on the opponent's turn) took one monster from each side, so one entry hit two cards. | A pick takes exactly one target: the opponent's side first for harmful steps, the controller's side first for a positive stage boost. Commit 398a0a1. |
| Cancelled IGNITION pick still ran the effect (confirmed) | Cancelling the cursor on an IGNITION let the later steps run, and the once-per-turn and usage marks were set. | A cancelled IGNITION pick aborts with `DUEL_ACTION_CANCELLED`, then `EFFECT_DISPATCH_CANCELLED`: no later steps, no marks, no lock. Commit 398a0a1. |
| Standby and End Phase effects ran once per card, not per face-up copy (confirmed) | The legacy Nightmare Wheel loop dealt its Standby damage once per face-up copy. A skeleton Standby row ran once, so a port would have lost that damage. | `EFFECT_FLAG_PER_COPY` rows run once per face-up copy (`RunPerCopyRow`, `effect.c`). Commit b329d62. |
| Old Nightmare Wheel AI never bound a target (confirmed) | `ai_spell_hooks.c` set the spell's target to the Wheel's own cell, which the target check refuses. The AI's Wheel never bound a monster, so its Standby damage (which needs a bound target) never ran either. | Nightmare Wheel is a skeleton entry; `SK_BIND`'s automatic pick chooses the target for the AI too. Commit b329d62. |

### Open — systemic

| Finding | Status | Where |
|---|---|---|
| **237 non-const `APPEND_DATA` variables in 141 files.** Same ROM problem as the registry: any that are written at runtime silently keep their initial value (e.g. Coffin Seller leave mask, Light Spiral re-entry guard, Exchange of the Spirit used flag, Harpies' Feather Storm init flag, Tour of Doom pending block, `sEffectEventsInited`). | Confirmed (placement); per-variable impact not audited | `grep -rn APPEND_DATA src_custom` (non-const) |
| **Special Summon flag overload (`zone->unk4`).** Every Special Summon sets `unk4 = 2`. `TryUnlockUnk4MarkedExtraAttack` unlocks a second attack for any attacker with `unk4 >= 2`, so a Special Summoned monster likely gets one extra attack. The same value makes `unk4 == 0` on-summon gates never fire for Special Summoned copies (Dark Magician of Destruction, Deep-Eyes, Dragon Spirit of White, El Shaddoll Construct, Reptilianne Hydra, Harpie Perfumer, Junk Warrior popup). `unk4` is also reused for Venom counters, Arcana coin state and a cannot-attack mark. | Likely, high impact | `duel_helpers.c` InitMonsterZone, `card_passives/extra_attack_unk4.c` |
| **Once-per-turn for monster effects.** The generator takes `effect_usage` from the manifest. When it is absent, a monster with no effect gets `EFFECT_USAGE_NONE` and any other card gets `EFFECT_USAGE_ONCE_PER_TURN` (`effect_usage_for_item` in `tools/add_card_art.py`; the generated table has 101 ONCE_PER_TURN entries). `CanUseMonsterEffect` never limits NONE cards. The other limit is `lock_after_activation` (`isLocked`, on by default in the generator), which also stops the monster attacking. `effectUsedThisTurn` is cleared on placement (`InitMonsterZone`) and for the starting duelist's rows at the start of that duelist's turn (`UnlockCardsInRow__Replacement`, `src_custom/code_803F02C_hooks.c` ~992, called after `SwitchTurn`), so `EFFECT_USAGE_ONCE_PER_TURN` is once per turn. | Confirmed (code) | `monster_effect_usage.c` |
| **Effect-menu ID whitelists.** Whether the *Effect* command works is decided by two hand-maintained ID lists and an if/else `CanActivate` chain in `MonsterActionMenu__Replacement` / `CanActivateMonsterEffect`. Face-up monsters not on the list cannot use their effect (only flip-activation from face-down works), and cards with `monsterEffect = 0` that are not listed never run their effect at all (Vision HERO Faris / Gravito / Increase, Blue-Eyes Solid Dragon, Brionac). Several `CanActivate*` gates are never called. | Confirmed | `monster_effect_hooks.c` ~1023, ~2201, ~2339 |
| **Fixed-side hard-codes.** Effects that either duelist can own test fixed rows (`OPPONENT_BACKROW`, `PLAYER_MONSTER_ROW`) instead of the controller's opponent, so they misbehave when the AI controls the card. Confirmed for Amazoness Archer (1200 damage hits the AI itself on its own turn); likely for D-HERO Celestial, D-HERO Blade Master, Zaborg, Caius, Mobius. | Mixed | per-card files |
| **Field spells that leave the field.** Activating The Sanctuary in the Sky or A Legendary Ocean sends the card to the GY (only Skyscraper and Divine Sanctuary stay), but the Agents, Celestial Knightlord Parshath, The Sacred Waters in the Sky and Tornado Wall test for the card in the backrow — so their *while Sanctuary/Umi is on the field* clauses only work while it sits there **set face-down**. | Confirmed | `field_spell_effect_hooks.c:192-200` |
| **Continuous traps go to the GY.** `Duel_ActivateContinuousTrapPreamble` flips the trap and then destroys it, so Eternal Soul and Amazoness Onslaught act once. | Likely | `duel_helpers.c` ~3454 |
| **One-shot temp-stage boosts vanish.** Effects that add a temp stage once (Deep-Eyes, Evil HERO Dark Gaia, Arcana Force I) are wiped by `ResetTempStagesForAllCards` on the next permanent scan. | Likely | `permanent_effect_hooks.c` ~1386 |
| **Missing Fusion recipes.** `gFusionRecipes` has no rows for El Shaddoll Construct, El Shaddoll Winda, Evil HERO Dark Gaia, Evil HERO Darkest Knight, Dark Magician of Destruction, so they cannot be Fusion Summoned and their post-fusion hooks never run. | Confirmed | `fusion_recipes.c` |
| **Skeleton ops ignore Skill Drain.** Skill Drain is consulted only when a monster's Effect command runs (`ActivateMonsterEffect__Replacement`, `monster_effect_hooks.c` ~2105). Skeleton trigger rows (Standby, End Phase, on summon, permanent) and skeleton steps never ask it. | Confirmed (grep) | `monster_effect_hooks.c` ~2105, `effect_skeleton_triggers.c` |
| **The dispatch stamp does not notice deleted spell effect files.** `SPELL_EFFECT_SOURCES` is a parse-time `$(wildcard)`, so a deleted `spell_effects/*.c` is no longer a prerequisite, and `spell_effect_dispatch_cases.inc` keeps its case until the generator runs again. | Confirmed (Makefile) | `Makefile` ~163, ~363 |

### Open — per card (no logic reachable in-game, first-round cards still kept)

The first round also listed cards that the pre-GX keep list has since trimmed; only the kept ones remain here.
Gravekeeper's Chief works through its skeleton entry (converted in the first round).

Solemn Judgment (trap body exists, never dispatched — `trapEffect = 0`); Scapegoat and Lekunga (their token is `MOON_TOKEN`, which the keep list trims, so they summon a removed-stub id);
Seal of Orichalcos (+500 applies to **both** sides — controller check commented out as a debug leftover,
`code_803F02C_hooks.c` ~938).

### Open — found in the pre-GX round (300 newly kept cards)

Found while reading the 300 cards added back by the pre-GX keep list. Same labels as above.

| Finding | Status | Where |
|---|---|---|
| **Effect-menu gate also blocks newly kept ignitions.** The player's *Effect* command refuses a face-up monster that is not on the hand-written list and has no registry row. Bespoke ignitions that only the AI can reach today: Bazoo the Soul-Eater, Silent Swordsman LV3 / LV5, White-Horned Dragon, Lekunga, Granmarg, Green Gadget (its ignition; the on-summon search works), Royal Magical Library, Skilled Dark / White Magician, Theinen, Thestalos (ignition), Tornado Bird. Gravekeeper's Guard, Spy, Cannonholder, The Creator and The Creator Incarnate were moved to skeleton entries on this branch, which fixes them. | Confirmed (gate code); per-card reach not run | `monster_effect_hooks.c` ~2198, ~2337 |
| **Unwired traps.** Effect bodies exist but nothing dispatches them (`trapEffect = 0`, TODO in `trap_effect_hooks.c`): Magical Hats, Raigeki Break, Battle Mania, Exchange of the Spirit, Magician's Circle, Attack Guidance Armor, Attack and Receive, Damage Polarizer, Dramatic Rescue, Rite of Spirit, Sixth Sense, Trap Dustshoot. A skeleton ACTIVATE entry cannot fix these alone: a trap still needs a vanilla trap window. | Confirmed (Magical Hats, Battle Mania); rest by research | `trap_effect_hooks.c` ~405-616 |
| **Continuous traps go to the GY (wider than above).** The preamble destroys the trap before the effect runs. One-shot effects still resolve once (Just Deserts, Gift of the Mystical Elf, Blasting the Ruins, Time Seal). Lasting effects are lost: Appropriate, Des Counterblow, Dragon's Rage, Doppelganger, Tornado Wall, Forgotten Temple of the Deep, Needle Wall. | Confirmed (code) | `duel_helpers.c` ~3471 |
| **Who-side inversions.** Man-Thro-Tro: on the AI's turn the AI takes its own 800 damage (`man_thro_tro.c:58`). Sasuke Samurai #2: `Duel_ChangeLp(WhoseTurn(), ...)` passes a fixed index to a turn-relative call, so on the AI's turn the human pays the 800 LP (`sasuke_samurai_2.c:43`). | Confirmed | per-card files |
| **Top-of-GY revivals.** Spirit Caller, Ghost Knight of Jackal, Book of Life and Autonomous Action Unit take the top card of the Graveyard instead of a chosen card. | Likely | per-card files, `expanded_graveyard.c` |
| **Hard-coded RAM address.** `gShieldAndSwordActive` is `*(u8 *)0x02022EBC` in three files instead of a RAM-map symbol. | Confirmed | `spell_effects/shield_and_sword.c:6`, `card_hooks.c:173`, `turn_effect_hooks.c:105` |
| **Paladin of White Dragon cannot be Ritual Summoned.** White Dragon Ritual was added back to the keep list to pair with it, but neither card has ritual-summon code. | Confirmed (grep) | none |
| **King Dragun has no Fusion recipe** and no effect code, so it cannot be summoned. | Confirmed (grep) | `fusion_recipes.c` |
| Smaller per-card mismatches worth a look: Skull Invitation also charges 300 LP for hand cards returned to the Deck; Mirage of Nightmare's once-per-turn flag is never cleared (draws once per duel); Morale Boost pays every Morale Boost's controller for any equip; Ground Collapse's zone lock has no caller; Theinen's +7 stage boost is wiped by the permanent scan it triggers; Robbin' Goblin lets the victim pick the discard on the human's turn. | Likely | see each card's research entry |


## How to read an entry

- **In-game now** — every distinct effect the code runs today, with its trigger. Summon procedures (Fusion
  materials, *cannot be Normal Summoned*) are listed separately and are not counted as effects.
- **Differs from print** — printed text the code does not do, or does differently.
- **Suggestion** — the one effect to keep, its new card text, and the skeleton it maps to
  (trigger → steps). *v1* means the current vocabulary can express it; otherwise *missing* says what is needed.
- **Two effects** — the designer chose to keep both; the skeleton allows at most two entries per card.
- **Dropped** — effects removed by the split; **Spin-off** — a dropped effect worth giving to another card.
- Numbers: the engine moves ATK/DEF in **stages of 500**, so odd values are rounded (noted per card).

## Cards

### 801 — Sorcerer of Dark Magic

`SORCERER_OF_DARK_MAGIC` · Effect Monster · **Already one effect**

- **Summon procedure:** Printed: cannot be Normal Summoned/Set; Special Summon from hand by Tributing 2 Level 6+ Spellcaster-Type monsters. NOT enforced in code: no custom procedure found, and the card is not in CardRequiresSpecialSummonOnly (code_8043EF4_hooks.c:396).
- **In-game now (1):**
  1. [Continuous (rule)] While this card is face-up in the turn player's own monster row, no Trap Card can be activated by either player. The trap activation is blocked outright (not negated), and nothing is destroyed. — *Face-up Sorcerer in gTurnZones[ACTIVE_DUELIST_MONSTER_ROW], i.e. only while its controller is the turn player. No cost.*
  - Note: Converted on this branch to skeleton entries (tools/effect_scripts_manifest.json): a RULE entry, NO_TRAPS_ON_YOUR_TURN: no Trap can be activated while this card is face-up in its controller's monster row during that duelist's turn; the bespoke code was removed.
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Printed 'either player's turn' is not what the code does: the lock is checked only against the turn player's monster row, so it works only during the Sorcerer controller's own turn.
  - Printed 'negate the activation, and if you do, destroy it' is not implemented: the code prevents the trap from being activated, so there is no negation and no destruction.
  - Special Summon restriction (Tribute 2 Level 6+ Spellcasters, cannot be Normal Summoned) is not enforced by any custom code found.
- **Suggestion:** The in-game Trap lock: while this card is face-up during its controller's turn, no Trap Card can be activated.
  - New text: “While this card is face-up, Trap Cards cannot be activated during your turn.”
  - Skeleton: **RULE** flags: `NO_TRAPS_ON_YOUR_TURN` — v1
  - Why: The designer keeps the in-game Trap lock (no negation or destruction). It is a passive restriction, so it is a RULE flag: NO_TRAPS_ON_YOUR_TURN, built on this branch.
  - Notes: Verdict is KEEP because current_effect_count is 1 and the designer kept the in-game lock. The lock is the RULE flag NO_TRAPS_ON_YOUR_TURN: while a face-up copy stands in the turn duelist's monster row, Duel_IsCardActivationBlocked and Duel_IsAnyTrapActivationBlocked refuse every Trap. Summon procedure (Tribute 2 Level 6+ Spellcasters, cannot be Normal Summoned/Set) is printed but not enforced in code; kept as a procedure, not an effect. Designer decision 2026-10-30: keep the in-game Trap lock.

### 802 — Deck Destruction Virus

`DECK_DESTRUCTION_VIRUS` · Trap (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Turn start] When the turn-effect scan reaches the Inactive Duelist Backrow (turnRow 0) at turn start, the face-down or face-up card is flipped face-up and the top 5 cards of INACTIVE_DUELIST's deck are sent to that duelist's graveyard. — *Card must be in gTurnZones[0] (inactive duelist backrow); no tribute, no ATK check, no LP cost.*
- **Differs from print:**
  - The Tribute 1 DARK 2000+ ATK activation cost is not implemented.
  - The look-at-hand/monsters/draws and destroy-1500-or-less-ATK-monsters effect and its 3-turn duration are not implemented.
  - Target player: the code mills INACTIVE_DUELIST's deck, but the card sits in the Inactive Duelist Backrow, so INACTIVE_DUELIST is the card's own controller. The popup says 'opponent's deck'. This looks like a self-mill; verify.
  - No once-only guard and no self-destroy: the card is flipped face-up but not removed, and MatchDeckDestructionVirusRow has no shouldActivate, so the mill appears to repeat on every turn-effect scan while the card stays in that row. Verify.
- **Suggestion:** Mill 5 cards from the opponent's Deck, once, when this Trap is activated.
  - New text: “When this card is activated: Send the top 5 cards of your opponent's Deck to the Graveyard.”
  - Skeleton: **ACTIVATE** → `MILL(who=OPP, count=5)` — v1
  - Why: The name and popup both point to the deck mill, which is the only part that runs in-game. ACTIVATE makes it one-shot; the current ON_STANDBY version repeats every turn with no once-only guard.
  - Notes: Research says the current mill targets INACTIVE_DUELIST, which is the card's own controller (self-mill?). For a Trap, the controller is the inactive duelist, so who OPP is the turn player; verify in-game. Printed Tribute 1 DARK 2000+ ATK cost and the 3-turn look/destroy-ATK-1500-or-less effect are not in v1 and are not part of the new text. Trap DESTROY_SELF is auto-added after the step.

### 803 — Magician's Valkyria

`MAGICIANS_VALKYRIA` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - No code references MAGICIANS_VALKYRIA. No attack-target restriction for face-up Spellcaster-Type monsters was found; Spellcaster checks in src_custom belong to other cards (for example trap_effects/dark_renewal.c and spell_effects/arcane_barrier.c).
- **Suggestion:** Added: the printed attack restriction, opponent's monsters cannot attack your face-up Spellcaster-Type monsters except this card.
  - New text: “Your opponent's monsters cannot attack your face-up Spellcaster-Type monsters, except this card.”
  - Skeleton: **RULE** flags: `(missing) ATTACK_TARGET_LOCK_SPELLCASTER_EXCEPT_SELF` — missing: A RULE flag restricting attack targets (opponent's monsters cannot select face-up SPELLCASTER-type monsters, except this card). The RULE trigger now exists (effect-data-system.md#rule-flags).
  - Why: The printed text is the card's only effect. Card has no code today (stats and popup text only).
  - Notes: Fallback if the designer wants it buildable now (not the printed effect): PERMANENT with SK_STAGE mode PERM, amount 1, who SELF, count ALL, filter type SPELLCASTER and face_up_only. The card exists only in card_ids.h, custom_card_keep_list.json and card_data_manifest.json.

### 804 — Blue-Eyes Shining Dragon

`BLUE_EYES_SHINING_DRAGON` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Automatic Special Summon from hand. When a Blue-Eyes Ultimate Dragon is on the controller's monster row and a Shining Dragon is in that duelist's hand, the BEUD is sent to the GY and the Shining is Special Summoned into its zone (locked). Runs with no player choice at every permanent-effect scan, active duelist checked first, for either side. The Shining card in hand is cleared (not sent to GY). Only one Shining may be on the field at a time.
- **In-game now (2):**
  1. [Continuous (stats)] Gains +500 ATK and +500 DEF for each Dragon-type card the controller has in its monster zones and in hand; the Shining itself counts while on the field. Recomputed on every permanent-effect scan (temp stages are reset first). — *Shining is in a monster zone (face-up). Counts Dragons in the controller's monster row and hand, not the GY.*
  2. [Continuous (rule)] Cannot be targeted by harmful card effects (either side) while on the monster row. The code blocks the effect outright; there is no Quick Effect prompt and no negate choice.
  - Note: Implemented as a skeleton entry (PERMANENT).
- **Differs from print:**
  - ATK bonus counts Dragons on the controller's field plus hand (the Shining itself included while on field), not Dragons in the GY, and the value is +500 per Dragon, not +300 (stage * 500 in src/card.c:634).
  - Targeting protection is automatic. There is no Quick Effect and no option to negate a targeting effect.
  - The same immunity list also blocks effect destruction routed through ClearZoneAndSendMonToGraveyard (card_passive_hooks.c:86-87). This is not in the printed text.
  - 'Cannot be Normal Summoned/Set' is not enforced in code that I could find. CardRequiresSpecialSummonOnly (code_8043EF4_hooks.c:394) and Duel_NormalSummonFromHand (duel_helpers.c:3136) do not list this card. A level-10 Shining could appear to be Normal Summonable from hand by tribute. Unverified.
- **Suggestion:** While face-up, gains 1 stage (500 ATK/DEF) for each Dragon monster in its controller's Graveyard.
  - New text: “While face-up, this card gains 1 stage (500 ATK and DEF) for each Dragon monster in your Graveyard.”
  - Skeleton: **PERMANENT** → `STAGE_PER_COUNT(stages_per_card=1, count_who=SELF, count_zone=GRAVEYARD, target=THIS_CARD, {card_kind=MONSTER, type=DRAGON})` — v1
  - Dropped: In-game targeting immunity (automatic block of card effects that target it, no negate choice); Printed Quick Effect: negate an effect that targets this card
  - Spin-off: A Blue-Eyes Trap could carry the Quick negate of a Spell/Trap effect that targets a Blue-Eyes monster (ON_OPP_ACTIVATE + NEGATE).
  - Why: The Dragon-count ATK gain is the card's signature stat and rewards Dragon archetype support, and STAGE_PER_COUNT already expresses it. The targeting block is a second effect that is not needed.
  - Notes: Printed text says +300 ATK per Dragon in your GY. 300 is not a stage multiple, so it is rounded to 1 stage (500), and STAGE moves DEF too (no ATK-only step in v1). In-game today it counts Dragons in field and hand at +500 each, so the zone changes. The Cannot-be-Normal-Summoned line and the forced auto-Special-Summon (sacrificing the opponent's BEUD if they hold the Shining) are a summon procedure, kept but complicated; they could be simplified to a plain tribute summon.

### 805 — Paladin Of White Dragon

`PALADIN_OF_WHITE_DRAGON` · Ritual Monster · **Needs an effect (none works today)**

- **Summon procedure:** Printed: Ritual Summon with White Dragon Ritual. No custom ritual row found; the ritual component table is vanilla ROM data (data/data5.s:373, gRitualComponents). White Dragon Ritual is kept with it (added back on this branch), but neither card has ritual-summon code, so the Ritual Summon is unavailable.
- **In-game now:** nothing (no reachable effect code).
  - Note: Its Ritual Spell (White Dragon Ritual) is kept with it, but neither card has ritual-summon code, so it cannot be summoned yet.
  - Note: Implemented as a skeleton entry (ON_ATTACK_DECLARED).
- **Differs from print:**
  - Attack-trigger 'destroy the attacked face-down Defense Position monster' is not implemented: no code references PALADIN_OF_WHITE_DRAGON.
  - Tribute-to-Special-Summon-Blue-Eyes-White-Dragon with the attack lock is not implemented.
  - White Dragon Ritual is kept with it (added back on this branch), but neither card has ritual-summon code, so the Ritual Summon is unavailable.
- **Suggestion:** Added: if this card attacks a face-down Defense Position monster, destroy that monster during the Damage Step.
  - New text: “If this card attacks a face-down Defense Position monster, destroy that monster during the Damage Step.”
  - Skeleton: **ON_ATTACK** → `DESTROY(who=OPP, zone=MONSTERS, count=1, target=(missing) ATTACKED_MONSTER, face-down, DEF position)` — missing: ON_ATTACK trigger (attack declaration naming a target) and an 'attacked monster' target for DESTROY with face-down and DEF-position filters. DESTROY has no attack-target mode.
  - Why: The attack effect is the Paladin's known effect and the card's signature; it is not a summon-based trigger, so the Blue-Eyes support effect is not chosen.
  - Notes: Simplest buildable alternative (designer call, not the printed effect): ON_DESTROYED with SPECIAL_SUMMON from DECK, filter card_id = Blue-Eyes White Dragon. The Tribute-to-summon and the 'BEWD cannot attack this turn' rider are not in v1. Build risk: summon procedure is Ritual Summon with White Dragon Ritual, and White Dragon Ritual is kept with it (added back on this branch), but neither card has ritual-summon code, so the Ritual Summon is unavailable.

### 806 — Card Of Sanctity

`CARD_OF_SANCTITY` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Sends this card to the graveyard, then sends every card in both players' hands to their graveyards, then each player draws until they hold 5 cards (active player first). — *None; the spell is destroyed first, so it is not in hand when hands are cleared.*
- **Differs from print:**
  - Banish is not implemented: hands go to the graveyard (Duel_DestroyAllHandCards, duel_helpers.c:1112).
  - Field cards are not banished; only the Card of Sanctity itself is destroyed.
  - Draw target is 5 cards per player, not 2 as in the printed description. The code matches popup 1 instead.
- **Suggestion:** Both players discard their hands, then each draws 5 cards (active player first), as the code and popup do.
  - New text: “When this card is activated: Both players discard their hands, then each draws 5 cards.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=BOTH, count=6)` → `DRAW(who=BOTH, count=5)` — v1
  - Why: The working in-game effect (hand reset and draw 5) matches the popup text and is kept over the printed banish-and-draw-2 text.
  - Notes: DISCARD count cannot be ALL, so count 6 (hand limit) is used; this relies on the engine capping at hand size (verify). The spell leaves the hand before the steps (research), and DESTROY_SELF runs after the steps. Printed 'banish' is not implemented in code either.

### 807 — Shield And Sword

`SHIELD_AND_SWORD` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Continuous (stats)] Sets a global flag that swaps ATK and DEF on every face-up monster on the field, both sides, in the card-info stat hooks. The flag is cleared when the next turn's turn-effect step runs. The spell itself is sent to the graveyard on resolution. — *None.*
- **Differs from print:**
  - Expiry is the next turn-effect step (effectively end of turn), not an explicit end-of-turn timer. Verify that no other turn boundary clears it earlier.
  - Whether battle damage reads the swapped values (as opposed to display only) was not traced; verify before relying on it.
- **Suggestion:** Swap the ATK and DEF of all face-up monsters on the field until the end of this turn.
  - New text: “Switch the original ATK and DEF of all face-up monsters on the field until the end of this turn.”
  - Skeleton: **ACTIVATE** → `(missing) SWAP_ATK_DEF(who=BOTH, zone=MONSTERS, count=ALL, {face_up_only})` — missing: An ATK/DEF swap step (no stat-swap action in v1) and an until-end-of-turn duration (not in v1).
  - Why: The swap is the card's whole identity and it works in-game today as a field flag.
  - Notes: Current expiry is the next turn-effect step, not an end-of-turn timer (verify). Research says whether battle damage uses swapped values was not traced. Research flags the gShieldAndSwordActive address hard-coded in three files (RAM-map violation risk), outside this task.

### 808 — Chain Energy

`CHAIN_ENERGY` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While face-up on the field, the turn player must pay 500 LP each time they place a card from hand onto the field (monster summon placement, or a Spell/Trap copied from hand to a field zone). If they cannot pay, the placement is refused. — *Costs 500 LP from ACTIVE_DUELIST (the turn player). Refused if LP < 500. Not applied if Imperial Order negates it.*
- **Differs from print:**
  - 'Each player' pays: the code charges only the turn player, and only for placements that go through the two hooks above.
  - Activating a Spell/Trap that is already face-up or set is not charged; only the hand-to-field copy and monster placement paths call TryPayChainEnergyCost.
  - Chain Energy is a Normal-type spell in the engine (spell_type NORMAL, card_hooks.c:483) so it can be re-activated while face-up; that is not a printed-text difference.
- **Suggestion:** Each player pays 500 LP to Normal Summon, Special Summon, Set or activate each card from their hand.
  - New text: “Each player must pay 500 LP to Normal Summon, Special Summon, Set or activate each card from their hand.”
  - Skeleton: **RULE** flags: `(missing) PAY_500_LP_TO_PLAY_FROM_HAND_BOTH_PLAYERS` — missing: A RULE-level LP cost on hand-to-field placement (summon, Set, copy-activation) for both players. No such flag or hook in v1, and the RULE trigger now exists (effect-data-system.md#rule-flags).
  - Why: The tax is the single continuous effect and the card's signature; it works in-game today for the turn player.
  - Notes: Research: only the turn player is charged, and only on summon placement and hand-copy paths. Face-up spells re-activated are not charged. Continuous Spell, so no DESTROY_SELF would apply to it.

### 809 — Spell Canceller

`SPELL_CANCELLER` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] While a face-up Spell Canceller is in either duelist's monster row, no Spell Card or Ritual Spell can be activated by either player (activation is blocked). — *Face-up Spell Canceller in INACTIVE_DUELIST_MONSTER_ROW or ACTIVE_DUELIST_MONSTER_ROW. No cost.*
  2. [Continuous (rule)] On each permanent-effect pass, the first Spell Canceller in a monster row flips face-up and destroys every Spell Card in the opposing duelist's Spell/Trap row (the other player's spells). Spells in the Canceller controller's own backrow are not destroyed. — *Only if at least one Spell Card is in the opposing backrow. Only the first Canceller in that row triggers.*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Printed 'negate all Spell effects on the field' is implemented only as destruction of opposing-side Spell cards; the controller's own Spell cards are kept.
  - ShouldActivateSpellCanceller does not check isFaceUp, so a face-down Canceller in a monster zone also fires its destroy effect and flips face-up (verify).
- **Suggestion:** While this card is face-up in a monster zone, no Spell Cards can be activated by either player (the activation lock).
  - New text: “While this card is face-up on the field, no Spell Cards can be activated by either player.”
  - Skeleton: **RULE** flags: `(missing) CANNOT_ACTIVATE_SPELLS_BOTH_PLAYERS` — missing: A RULE flag CANNOT_ACTIVATE_SPELLS (not in the v1 flag list). The RULE trigger now exists (effect-data-system.md#rule-flags).
  - Dropped: Destroy every Spell Card in the opposing Spell/Trap row on each permanent-effect pass (in-game effect 2; printed 'negate all Spell effects on the field').
  - Spin-off: A Monster with PERMANENT and SK_DESTROY who OPP, zone SPELL_TRAP, filter card_kind SPELL, count ALL. This is expressible now and covers the destroy part.
  - Why: The activation lock is the first printed sentence and the name's meaning, so it is the signature. The destroy part is the expressible half and is offered as a spin-off.
  - Notes: Research: ShouldActivateSpellCanceller does not check isFaceUp, so a face-down Canceller in a monster zone also fires the destroy (verify). Research: the in-game lock covers both monster rows.

### 810 — Exchange

`EXCHANGE` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Sends this card to the graveyard. If both hands have a card and the turn player has an empty hand slot: when the turn player is the human, they choose 1 card from the opponent's revealed hand and the opponent receives a random card from the human's hand in exchange. When the AI is the turn player, both cards are chosen at random. — *Both hands need at least 1 card; the turn player needs an empty hand slot. Cancelling the choice ends the exchange after the spell is already in the graveyard.*
- **Differs from print:**
  - The non-turn player never chooses: the card they give is always random (their hand is only revealed).
  - Printed 'each player' takes a chosen card is only true for the human turn player; the AI-turn branch makes both picks random.
- **Suggestion:** Both players reveal their hands and each adds 1 card from the other's hand to their hand.
  - New text: “Both players reveal their hands and each adds 1 card from the other's hand to their hand.”
  - Skeleton: **ACTIVATE** → `(missing) EXCHANGE_HAND_CARD(who=BOTH, count=1, pick=True)` — missing: A hand-to-hand transfer step (take a chosen card from the opponent's revealed hand) and a reveal flag. v1 has no hand-transfer op.
  - Why: Hand exchange is the card's only effect and works in-game today.
  - Notes: Research: when the AI is the turn player both picks are random; when the non-turn player is the human, that player never chooses. The new text follows the printed text; the picks are the designer's call.

### 811 — Copycat

`COPYCAT` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] From the monster Effect menu, once per turn: automatically picks the opponent's strongest monster by current final ATK (no target choice; God cards skipped) and copies that monster's final ATK and DEF onto Copycat. The copied stats stay until Copycat leaves the field. Copycat gains no effects. *(once per turn)* — *Copycat face-up on the field and not used this turn. No LP or other cost.*
- **Differs from print:**
  - Printed 'If this card is Summoned' is not implemented: there is no on-summon trigger; the effect is a menu action.
  - Printed 'target 1 face-up monster': no face-up check and no player choice; the code picks the highest current ATK.
  - Printed 'original ATK/DEF': the code copies the current final ATK/DEF (after stages and field modifiers), so buffed monsters pass their buffs on.
- **Suggestion:** Once per turn from the monster Effect menu: this card's ATK and DEF become equal to those of your opponent's strongest monster.
  - New text: “Once per turn: this card's ATK and DEF become equal to those of your opponent's strongest monster.”
  - Skeleton: **IGNITION** → `(missing) COPY_ATK_DEF(who=OPP, zone=MONSTERS, count=1, pick=False, {face_up_only})` — missing: A COPY_ATK_DEF step (copy another monster's stats onto this card, lasting while it stays on the field).
  - Why: The IGNITION version is the only one that works today; the printed on-Summon trigger would need the same missing copy step.
  - Notes: Printed timing is 'If this card is Summoned' (an ON_SUMMON trigger); the menu action is kept because it works now. Research: the code copies the current final ATK/DEF, not the original values as printed.

### 812 — Mage Power

`MAGE_POWER` · Equip Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (stats)] Equips to a monster zone target: the target gains +500 ATK and +500 DEF for each Spell/Trap card in your Spell/Trap row (face-down cards count, and Mage Power counts itself). The count is recalculated when the field changes, and the bonus is removed when Mage Power leaves. — *Target must be a monster zone (Duel_IsMonsterZoneTarget). Resolution goes through Duel_TryResolveSpellThroughTraps.*
- **Suggestion:** The equipped monster gains 500 ATK and 500 DEF for each Spell/Trap card you control.
  - New text: “The equipped monster gains 500 ATK and 500 DEF for each Spell/Trap you control.”
  - Skeleton: **PERMANENT** → `STAGE_PER_COUNT(who=SELF, zone=SPELL_TRAP, amount=1)` — missing: Equip to a monster (equip spells are not in v1). STAGE_PER_COUNT gives stages to the owning card (this Spell), not to the equipped monster.
  - Why: The stat bonus is the whole card and it works in-game today through dynamic equip.
  - Notes: 1 stage = 500, so the printed 500 needs no rounding. Research: face-down Spell/Traps and Mage Power itself are counted. Doc says STAGE_PER_COUNT gives temp stages; confirm it refreshes on field changes.

### 813 — Kaibaman

`KAIBAMAN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Sacrifices Kaibaman (sent to GY) and Summons a Dragon from your hand into the same zone. The player picks the Dragon from hand; the AI takes the highest-ATK Dragon. The Dragon is locked and is not marked as a Special Summon. *(once per turn)* — *Kaibaman is face-up on the monster row and the owner's hand contains at least one Dragon-type card. Costs nothing else. The hand Dragon is removed with ClearZone (not sent to GY).*
- **Differs from print:**
  - No 'If this card is Summoned' trigger exists. No targeting and no ATK/DEF copy are implemented. The in-game card description (gDescription_Kaibaman, wired at generated/card_data_hooks.c:15579) has the copy-ATK text, which does not match the behaviour.
  - The effect is a sacrifice-and-replace ignition from the Effect menu, not an on-summon effect.
  - Once-per-turn is enforced by the generic ONCE_PER_TURN usage table (generated/card_data_hooks.c:1029, index 0x323) and MarkMonsterEffectUsed at monster_effect_hooks.c:1492.
- **Suggestion:** Sacrifice itself to Special Summon 1 Dragon from your hand (ignition, once per turn).
  - New text: “You can send this card to the GY; Special Summon 1 Dragon from your hand.”
  - Skeleton: **IGNITION** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=False, {card_id=MAGICIANS_VALKYRIA, face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, pick=True, {card_kind=MONSTER, type=DRAGON})` — v1
  - Dropped: Printed only (not in-game): If this card is Summoned, target 1 face-up opponent monster and copy its original ATK/DEF
  - Why: The sacrifice-into-Dragon is the only working effect and it fits Kaibaman's Dragon support role. Copy-ATK would need a copy-stat step that v1 does not have.
  - Notes: Needs a Dragon in hand; the skeleton has no condition field, so the in-game check must be kept. The in-game description (gDescription_Kaibaman, generated/card_data_hooks.c:15579) still shows the copy text and needs replacing. Summoned Dragon gets no on-summon triggers today (unk4=0); a SPECIAL_SUMMON may trigger the Dragon's on-summon effect, so check. Summon goes into a free zone, not the same zone.

### 814 — Ultimate Offering

`ULTIMATE_OFFERING` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Turn start] A face-down Ultimate Offering flips face-up automatically at the start of its controller's turn (turn-effect sweep). A card set this turn is skipped (unk4 flag), and no player choice is involved. — *Trap is face-down in the controller's backrow and its just-set flag has aged to 0.*
  2. [Continuous (rule)] While face-up, after the controller's first monster placement of the turn (free), the controller may pay 500 LP to Normal Summon/Set one more monster from hand. Once per turn, after which the hand is locked again. *(once per turn)* — *Costs 500 LP (Duel_ChangeLp). Requires face-up Ultimate Offering on the active duelist's backrow, the extra-summon flag not yet used, and LP >= 500.*
  - Note: Not converted in the implementation pass: one-off mechanic: an extra Normal Summon or Set from a trap's repeat use, with the 500 LP charged on each later placement; current C behaviour kept (partly works: the LP is charged on the later placements, not only for the extra summon).
- **Differs from print:**
  - The 'opponent's Battle Phase' use is not implemented. The effect only checks the active duelist's backrow, so it cannot be used on the opponent's turn at all.
  - There is no phase check. The extra summon is available on any monster placement by the active duelist, using the normal summon flow.
  - Only the active duelist can use it, and only their own placement from hand counts. Card-effect Special Summons are not affected.
  - Executor Makyura can flip this trap face-up from the backrow (permanent_effects/executor_makyura.c:133 TrapNeedsMakyuraContinuousFlip).
- **Suggestion:** Pay 500 LP (once per turn): Normal Summon/Set 1 additional monster this turn.
  - New text: “Pay 500 LP (once per turn): You can Normal Summon or Set 1 additional monster this turn.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-500)` → `EXTRA_NORMAL_SUMMON(count=1)` — missing: No action for an extra Normal Summon/Set this turn (the LP cost is supported). Also needs the placement-time window, which v1 does not have.
  - Dropped: Automatic face-up flip at the start of its controller's turn (timing mechanism, not printed); Printed 'during your opponent's Battle Phase' timing (not implemented in-game either)
  - Why: The extra summon is the printed effect and the only one players use; the standby flip is a timing mechanism of the trap.
  - Notes: In-game the first normal summon of the turn is free and only later placements cost 500 LP. The new text makes the 500 LP apply to the extra summon only, which matches the printed cost. The printed opponent-Battle-Phase timing is dropped from the text.

### 815 — United We Stand

`UNITED_WE_STAND` · Equip Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (stats)] Equips to a monster zone target: the target gains +500 ATK and +500 DEF for each occupied monster zone in your monster row (face-down monsters count). Recalculated on field changes; removed when United We Stand leaves. — *Target must be a monster zone (Duel_IsMonsterZoneTarget). Resolution goes through Duel_TryResolveSpellThroughTraps.*
- **Differs from print:**
  - Printed 800 ATK/DEF per FACE-UP monster is not implemented: the code gives 500 per occupied monster zone (1 stage = 500, card_hooks.c:335).
  - Face-down monsters count in the code (CountDuelistMonsterRowCards checks only id != CARD_NONE) but the printed text says face-up only.
- **Suggestion:** The equipped monster gains 1 stage (500 ATK and DEF) for each face-up monster you control.
  - New text: “The equipped monster gains 1 stage (500 ATK and 500 DEF) for each face-up monster you control.”
  - Skeleton: **PERMANENT** → `STAGE_PER_COUNT(who=SELF, zone=MONSTERS, amount=1, {face_up_only})` — missing: Equip to a monster (equip spells are not in v1). STAGE_PER_COUNT gives stages to the owning card, not the equipped monster.
  - Why: The per-monster stat bonus is the card's effect; the popup and current code already use one stage per monster.
  - Notes: Rounding: printed 800 per monster is 1.6 stages. Rounded to 1 stage (500) to match the popup and current code; 2 stages (1000) is the nearest whole stage to 800. Research: current code counts face-down monsters too; the new text and filter follow the printed face-up wording, which is a behaviour change.

### 816 — Wave Motion Cannon

`WAVE_MOTION_CANNON` · Continuous Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Activation places the card face-up as a continuous card and locks it (charged), and resets its counter to 0. No damage on activation. — *Normal spell-menu activation (the code does not check the phase itself).*
  2. [Turn start] At the start of each of its controller's turns, the counter (permStage) goes up by 1. This runs in the turn-effect sweep, and the card only ages on its owner's turn. — *Card is face-up and charged (isLocked).*
  3. [Activate] Selecting the charged card again deals 1000 x counter damage to the opponent (LP can reach 0) and sends the card to its controller's GY. Damage is passed as the trapLp argument to the trap-response window. — *Card is face-up and charged. The counter is the number of owner turn starts since activation.*
  - Note: Not converted in the implementation pass: one-off mechanic: a turn counter on a Spell zone, a second activation from the field, and LP per counted Standby Phase; current C behaviour kept (works).
- **Differs from print:**
  - The 'During your Main Phase' condition is not checked in the card code. It relies on the spell menu.
  - The 'Standby Phase' count is actually the owner's turn start, which is the same count used by the sweep. Equivalent in practice, but not a literal Standby Phase.
  - A fire on the same turn as placement deals 0 damage (counter is 0) and still sends the card to the GY.
- **Suggestion:** Send this card to the GY to inflict 1000 damage to your opponent for each of your Standby Phases since activation.
  - New text: “Send this card to your GY: Inflict 1000 damage to your opponent for each of your Standby Phases since activation.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=SELF, zone=SPELL_TRAP, count=1, pick=False, {card_id=PALADIN_OF_WHITE_DRAGON, face_up_only})` → `CHANGE_LP(who=OPP, amount=-1000 x TURNS_SINCE_ACTIVATION (dynamic, NOT IN v1))` — missing: Per-card turn counter that persists across turns, and a dynamic damage amount (STAGE_PER_COUNT counts cards, not turns).
  - Dropped: ON_STANDBY counter tick (mechanism; folded into the damage as turns since activation); Charged/locked state after activation (placement mechanism only)
  - Why: The growing damage is the card's identity and is one printed effect (the send-to-GY is its cost). The counter is what v1 cannot do.
  - Notes: Research counts 3 in-game pieces; treated as one printed effect, so KEEP rather than SPLIT (judgement call). Fallback if the counter is not built: ACTIVATE, send to GY, inflict a fixed 1000 damage (fully expressible, but changes the card). The in-game 'Main Phase' check is only the spell menu. In-game damage is capped at 65535 and the counter is a u8.

### 817 — St Joan

`ST_JOAN` · Fusion Monster · **No effect (stat card)**

- **Summon procedure:** Printed: Fusion Summon, The Forgiving Maiden + Darklord Marie. No gFusionRecipes row for ST_JOAN (src_custom/fusion_recipes.c:10-50), so no recipe is offered to the fusion engine. 'The Forgiving Maiden' has no CARD constant in the repo (manifest text only).
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - Fusion Summon is not reachable through the recipe table as far as found; the card would need a gFusionRecipes row (and a constant for The Forgiving Maiden) to be summoned.
- **Suggestion:** None. Printed text says this Fusion Monster has no effect.
  - New text: “Fusion Monster. This card has no effect.”
  - Skeleton: — — v1
  - Why: The printed text says it has no effect; it is a plain Fusion beatstick.
  - Notes: Summon procedure (Fusion: The Forgiving Maiden + Darklord Marie) is kept as a procedure. No gFusionRecipes row exists, and 'The Forgiving Maiden' has no card constant, so the card cannot be Fusion Summoned in this build. This is a build problem, not an effect.

### 818 — Pyramid of Light

`PYRAMID_OF_LIGHT` · Continuous Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] On activation, destroys every God monster on both monster rows, then stays on the field as an activated continuous zone. — *None.*
  2. [Continuous (rule)] While face-up and activated, God monsters cannot be placed from hand (blocked at the hand-placement path), and any God monster on either field is destroyed on each permanent-effect pass. — *Pyramid face-up and zone isLocked (activated); not negated by Imperial Order.*
  - Note: Not converted in the implementation pass: one-off mechanic: the only card that destroys God monsters (SK_DESTROY skips them by design); current C behaviour kept (works).
- **Differs from print:**
  - Leave-field clause (destroy Andro Sphinx and Sphinx Teleia on your side and remove them from play) is not implemented; no Pyramid code references them.
  - God-summon block was checked only in the hand-placement path (code_8043EF4_hooks.c:1629); other summon paths were not traced.
- **Suggestion:** When this card is activated, destroy all God monsters on both fields.
  - New text: “When this card is activated: destroy all God monsters on both fields.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=BOTH, zone=MONSTERS, count=ALL, pick=False, {type=(missing) GOD})` — missing: SK_DESTROY skips Gods by design, so this step would never destroy one. Needs an include-Gods mode and a God type filter key (not in the filter list). Also the activated Continuous Spell must stay on the field (stays_on_field).
  - Dropped: God-summon block: God monsters cannot be placed from hand while this card is activated (in-game effect 2, continuous).; Leave-field clause: destroy Andro Sphinx and Sphinx Teleia on your side and remove them from play (not implemented in code).
  - Why: The one-shot destruction of God monsters is the card's main activation and the name's effect; the continuous God-summon block is the rider.
  - Notes: Continuous Spell: set stays_on_field so SK_DESTROY_SELF is not added. Research says the destroy is applied on activation and the God-summon block is checked only on the hand-placement path.

### 819 — Soul Exchange

`SOUL_EXCHANGE` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] The card is destroyed (sent to GY) on resolution. If at least one unlocked opponent monster exists, a one-shot 'opponent tribute' flag is set (no targeting). — *Needs an unlocked monster on the opponent's monster row. If none exists, the flag is not set.*
  2. [Other] While the flag is set, the player can select an unlocked opponent monster on the cursor and tribute it. That monster goes to the opponent's GY, grants one tribute credit toward the next Tribute Summon, and clears the flag. Own monsters cannot be tributed while the flag is set. — *Flag set and target unlocked. Only one opponent monster per activation.*
  - Note: Not converted in the implementation pass: one-off mechanic: a this-turn window to Tribute an opponent's monster; current C behaviour kept (partly works: ResetNumTributes clears the window early, so the this-turn scope is unreliable).
- **Differs from print:**
  - 'Target 1 monster' is not a targeting step. Any unlocked opponent monster can be chosen at tribute time, and it need not be the first one picked.
  - 'You must Tribute that target' is only enforced by blocking own tribute and by consuming the flag after the first opponent tribute.
  - 'You cannot conduct your Battle Phase' is not implemented. No battle-phase restriction tied to this card was found.
  - gSoulExchangeActive is cleared by ResetNumTributes (tribute_hooks.c:221-226), which many spell effects call. The window may end early or persist beyond 'this turn'. Unverified.
- **Suggestion:** Until end of turn, you may Tribute 1 monster your opponent controls instead of your own.
  - New text: “Target 1 monster your opponent controls. This turn, you may Tribute that monster instead of your own.”
  - Skeleton: **ACTIVATE** → `ALLOW_OPP_TRIBUTE(who=SELF, count=1, pick=True, duration=THIS_TURN, {card_kind=MONSTER, face_up_only})` — missing: Tribute substitution (use an opponent's monster as your tribute) and a this-turn scope. Costs other than LP (tribute as cost) are not in v1.
  - Dropped: Printed only (not in-game): You cannot conduct your Battle Phase the turn you activate this card
  - Why: The opponent-tribute swap is the signature and what the card is for. The Battle Phase clause is a second restriction that the code does not implement.
  - Notes: The 'must tribute that target' rule is only enforced by blocking own-tribute and consuming a one-shot flag. ResetNumTributes (tribute_hooks.c:221-226) clears the window early, so the this-turn scope is unreliable in-game today. The card itself goes to the GY on resolution (no effect).

### 820 — Mystical Space Typhoon

`MYSTICAL_SPACE_TYPHOON` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] The player picks one Spell or Trap (face-up or face-down) in either backrow with the cursor and destroys it; Mystical Space Typhoon itself is then sent to the GY. The cursor starts on the first valid target, scanning the opponent's backrow first. — *At least one other Spell or Trap must be on the field in either backrow (FieldHasMysticalSpaceTyphoonTarget). The card itself cannot be targeted. The effect can be chain-responded to through the trap window (Duel_TryResolveSpellThroughTraps).*
- **Differs from print:**
  - No differences from the printed text. Face-down cards are valid targets.
  - No MST-specific AI targeting found in src_custom ai files. The AI choice is the generic path, not traced.
- **Suggestion:** Destroy 1 Spell or Trap on the field (either side, face-up or face-down).
  - New text: “Select 1 Spell or Trap card on the field and destroy it.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=BOTH, zone=SPELL_TRAP, count=1, pick=True, {exclude_self})` — v1
  - Why: Single effect that already works in-game and matches the printed text exactly.
  - Notes: No change in behaviour needed. The step needs at least one other Spell/Trap on the field. The card itself leaves the field after resolution.

### 821 — Rare Metal Dragon

`RARE_METAL_DRAGON` · Effect Monster · **No effect (stat card)**

- **Summon procedure:** Special Summon only. The card cannot be Normal Summoned or Set. The block is in the placement path (code_8043EF4_hooks.c:430, 1095, 1634, via CardRequiresSpecialSummonOnly at code_8043EF4_hooks.c:394) and in the tribute-summon path (duel_helpers.c:3159 returns DUEL_ACTION_INVALID). No own summon procedure exists; it relies on other Special Summon effects.
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The card has no effect of its own in the printed text, and no effect logic was found in the code. The Normal Summon/Set block is a summon restriction, counted as summon_procedure, not as an effect.
  - Summon-restriction code is shared with other special-summon-only cards (code_8043EF4_hooks.c:394-420).
- **Suggestion:** None. The only printed text is a Special Summon restriction, which is a summon procedure.
  - New text: “This card cannot be Normal Summoned or Set. Special Summon only.”
  - Skeleton: — — v1
  - Why: Plain beatstick with no printed effect; adding an effect would be new design text, not a simplification of the printed card.
  - Notes: Keep the summon restriction (code_8043EF4_hooks.c:394-420, duel_helpers.c:3159), which is not counted as an effect. If the designer wants a signature effect, it needs new text.

### 822 — Double Summon

`DOUBLE_SUMMON` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Sends this card to the graveyard and grants one extra Normal Summon/Set this turn. The hand is unlocked again after the first summon (or immediately if the turn's normal summon was already used). — *None.*
- **Suggestion:** Grants one extra Normal Summon/Set this turn.
  - New text: “You can conduct 2 Normal Summons/Sets this turn, not just 1.”
  - Skeleton: **ACTIVATE** → `(missing) EXTRA_NORMAL_SUMMON(count=1)` — missing: An extra-Normal-Summon-this-turn action or counter. v1 has no extra-summon step and no turn-scoped counter.
  - Why: The extra summon is the whole card and works in-game today.
  - Notes: Research: extra-summon flags are reset in UnblockTurnSummoning (code_803F02C_hooks.c:733-742).

### 823 — Obnoxious Celtic Guardian

`OBNOXIOUS_CELTIC_GUARDIAN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] In battle resolution, if the opposing monster has 1900 or more ATK (the ATK in the battle action), this card is not destroyed by that battle. Works whether Celtic Guardian attacks or is attacked. — *Opponent ATK >= 1900 in the battle action at damage resolution. No cost.*
- **Suggestion:** Cannot be destroyed by battle with a monster that has 1900 or more ATK.
  - New text: “Cannot be destroyed by battle with a monster that has 1900 or more ATK.”
  - Skeleton: **RULE** flags: `CANNOT_BE_DESTROYED_BY_BATTLE (missing condition: only vs opposing ATK >= 1900)` — missing: The condition: battle immunity only against an opposing monster with ATK 1900 or more. The v1 flag CANNOT_BE_DESTROYED_BY_BATTLE is unconditional. The RULE trigger now exists (effect-data-system.md#rule-flags).
  - Why: The printed text is the effect and it works in-game today.
  - Notes: Do not use the plain CANNOT_BE_DESTROYED_BY_BATTLE flag as an approximation: it would make the card immune to every battle.

### 824 — Mask of Restrict

`MASK_OF_RESTRICT` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] While it is face-up, any tribute-requiring summon by either player is blocked (the monster cannot be Normal Summoned or Set using tributes). The code returns a block value (4) for any tribute summon while a face-up Mask of Restrict exists. — *Mask of Restrict is face-up in either backrow. Only applies when the summon requires at least one tribute after paying tributes from credits.*
  2. [Other] A face-down Mask of Restrict is flipped face-up when the AI attempts a tribute summon, and that AI attempt is blocked. The flip is the only code path for a face-down Mask of Restrict, except Executor Makyura. — *Mask of Restrict is face-down (a set zone). AI tribute summon action only.*
  - Note: Not converted in the implementation pass: one-off mechanic: a global tribute ban while face-up; current C behaviour kept (partly works: blocks tribute summons only, not effect tributes; a face-down Mask does not block the human).
- **Differs from print:**
  - 'Neither player can Tribute cards' is narrowed to tribute-requiring summons. Effect-driven tributes (Soul Exchange's opponent tribute, Chaos Form's tribute) are not blocked.
  - A face-down Mask of Restrict does not block the human player's tribute summon in code (only a face-up one does, code_8043EF4_hooks.c:1103). No human flip path for a face-down Mask was found, except through Executor Makyura.
- **Suggestion:** While face-up, neither player can Tribute cards.
  - New text: “Neither player can Tribute cards while this card is face-up.”
  - Skeleton: **PERMANENT** → `BLOCK_TRIBUTE(who=BOTH)` — missing: A field-wide tribute ban action (v1 rule flags only apply to the card's own monster). Must also cover effect tributes if the printed 'cannot Tribute cards' wording is kept.
  - Dropped: AI-only flip of a face-down Mask when a tribute summon is attempted (activation mechanism, not printed)
  - Why: The tribute ban is the entire printed effect and is the signature. The flip is only how the trap activates in-game.
  - Notes: In-game the block applies only to tribute-requiring summons, not effect tributes (Soul Exchange, Chaos Form). A face-down Mask does not block the human player in code (only Executor Makyura flips it).

### 825 — Fairy Box

`FAIRY_BOX` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Damage calculation] When a monster attacks the player who controls this card, if it is in that player's backrow, it is flipped face-up if face-down, then a 50% random roll (no player call) sets the attacker's ATK to 0 for this battle. — *Not on the turn it was Set (unk4 'just set' flag, cleared at turn start). Triggers on attack actions 1, 2, 4, 5 and 6 in the pending battle action. No LP cost on the coin toss.*
  2. [Turn start] At the start of its controller's turn (turn-effect scan, active duelist's backrow), if face-up: pays 500 LP if able; otherwise destroys this card. — *500 LP from the turn player. If LP is below 500, the card is destroyed instead.*
  - Note: Implemented as a skeleton entry (TRAP_ON_ATTACK).
- **Differs from print:**
  - Printed 'toss a coin and call it' is a flat RandRangeU8(0,1) roll with no call; the chance is 50% for both players.
  - The ATK reduction is applied to the pending attack's ATK, so it lasts for that battle only, as printed.
- **Suggestion:** When an opponent's monster attacks you, a 50% coin flip sets that attacker's ATK to 0 for this battle.
  - New text: “When an opponent's monster declares an attack: 50% chance its ATK becomes 0 for this battle.”
  - Skeleton: **ON_ATTACK** → `(missing) COIN_FLIP_SET_ATK_ZERO(who=OPP, count=1)` — missing: A random coin flip (no v1 support), an attack-declaration trigger (ON_DAMAGE_CALC was the closest in-game hook), and an ATK-set-to-0 modifier for the battle only.
  - Dropped: Standby upkeep: at your Standby Phase, pay 500 LP or destroy this card (in-game effect 2; expressible only as a conditional pay-or-destroy).
  - Why: The attack-time ATK reduction is the signature effect that makes the trap worth playing; the LP upkeep is an add-on.
  - Notes: Research: the coin is a flat RandRangeU8 roll for both players, with no call. The printed 'call it' is dropped from the new text to match the code. Not on the turn it was Set (research).

### 826 — Cost Down

`COST_DOWN` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Sends this card to the graveyard and, until the next turn starts, reduces the Level of each monster in the turn player's hand by 2 (minimum 1). The reduction affects the tribute requirement and the info-bar display. — *None.*
- **Differs from print:**
  - Printed 'Discard 1 card' cost is not implemented: EffectCostDown only sends this card to the graveyard (cost_down.c:89).
  - Printed 'even after they are Summoned' is not implemented: the reduction applies only while the monster is in a hand slot (IsCardInCostDownHandSlot, cost_down.c:17-31).
  - Reduction applies only to the turn player's hand (gCostDownTargetDuelist).
- **Suggestion:** Until the start of the next turn, reduce the Level of each monster in your hand by 2.
  - New text: “Until the start of your next turn, reduce the Levels of all monsters in your hand by 2.”
  - Skeleton: **ACTIVATE** → `(missing) REDUCE_LEVEL(who=SELF, zone=HAND, amount=-2, duration=(missing) UNTIL_NEXT_TURN, {card_kind=MONSTER})` — missing: A Level-change step for monsters in hand and an until-next-turn duration. v1 has no Level stat step and no delayed or until-turn duration.
  - Why: The Level reduction is the whole card and it works in-game today, for the turn player's hand.
  - Notes: Printed 'Discard 1 card' cost is not in code and is not part of the new text (costs other than LP are not in v1). Printed 'rest of this turn' and 'even after they are Summoned' are not implemented; the new text follows the code's duration. Level floor is 1 in code.

### 827 — Ancient Rules

`ANCIENT_RULES` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Sends this card to the graveyard, then Special Summons 1 Level 5+ Normal monster (COLOR_NORMAL) from the turn player's hand to a free monster zone. The human turn player chooses from the eligible list; on the AI's turn the highest-ATK eligible monster is summoned. — *Needs an eligible Normal monster in the turn player's hand and at least 1 empty monster zone.*
- **Suggestion:** Special Summon 1 Level 5 or higher Normal Monster from your hand.
  - New text: “When this card is activated: Special Summon 1 Level 5 or higher Normal Monster from your hand.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER, level_min=5, (missing) normal_monster_only})` — missing: A Normal-monster (non-Effect, COLOR_NORMAL) filter key; the v1 filter has no colour key. Also the human's pick menu is lost, since SK_SPECIAL_SUMMON takes the first match.
  - Why: The Normal-monster summon is the card's only effect and works in-game today.
  - Notes: Research: 'Normal Monster' is checked by COLOR_NORMAL, so effect monsters with Normal type are excluded. In-game the human turn player chooses; the v1 step is automatic (lowest hand column).

### 828 — Magic Jammer

`MAGIC_JAMMER` · Counter Trap · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] When the turn player activates a Spell Card, this trap is flipped up and the activation is negated: the spell's zone and this trap are both sent to the graveyard. — *Responds only to Spell-group origins (not Trap or Monster effects). No discard cost.*
- **Differs from print:**
  - Printed 'discard 1 card' cost is not implemented: EffectMagicJammer does not discard anything before negating.
- **Suggestion:** When your opponent activates a Spell Card: negate it and destroy it.
  - New text: “When your opponent activates a Spell Card: negate it and destroy it.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — v1
  - Why: The negate on a Spell activation is the card's signature and maps directly to ON_OPP_ACTIVATE with NEGATE; it works in-game today.
  - Notes: Printed discard-1-card cost is dropped (costs other than LP are not in v1, and the code does not discard today). Engine doc says ON_OPP_ACTIVATE is always once per turn (EFFECT_FLAG_OPT), but research shows no once-per-turn limit in-game; this is a behaviour change to verify. Research notes the Magic Jammer dispatch exists in both trap_effect_hooks.c and trap_effects_hooks.c.

### 829 — Seal of Orichalcos

`SEAL_OF_ORICHALCOS` · Field Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Activation sets the custom Seal of Orichalcos field (game field and gActiveCustomFieldSpellId / controller). No other activation effect runs.
  2. [Continuous (stats)] While the Seal field is active, every monster on the field gains +1 stage, which is +500 ATK and +500 DEF. The code applies this to BOTH players' monsters, not only the controller's. — *Seal field active (gActiveCustomFieldSpellId). Controller check is commented out.*
  - Note: Not converted in the implementation pass: missing building block FIELD_SPELL_HOST (a PERMANENT host row for the active custom field spell); current C behaviour kept (works).
- **Differs from print:**
  - The ATK boost applies to every monster on the field (both sides) rather than 'all monsters you control'. The guarded controller-only check is commented out (code_803F02C_hooks.c:943-951, marked 'ponytail' debug).
  - 'Once per turn, cannot be destroyed by card effects' is not implemented.
  - 'Lowest ATK monster cannot be targeted for attack' is not implemented.
  - 'If activated: destroy all Special Summoned monsters you control' is not implemented.
  - …and 2 more (see research data).
- **Suggestion:** All monsters you control gain +1 stage (500 ATK/DEF) while this Field Spell is active.
  - New text: “All monsters you control gain 500 ATK and 500 DEF.”
  - Skeleton: **PERMANENT** → `STAGE(who=SELF, stages=1, target=ALL, {card_kind=MONSTER})` — v1
  - Dropped: Once per turn, this card cannot be destroyed by card effects; While you control 2+ face-up Attack Position monsters, opponent cannot target your lowest-ATK monster for an attack; On activation: destroy all Special Summoned monsters you control; Cannot Special Summon monsters from the Extra Deck; Once per Duel activation limit
  - Spin-off: The lowest-ATK attack protection suits a future Field card, but needs an attack-target rule that v1 does not have.
  - Why: The permanent stage bonus is the printed core of the card and the one the code already applies. The other five clauses are restrictions and destruction effects that the code does not implement.
  - Notes: Printed text says +500 ATK only; STAGE also moves DEF (no ATK-only step in v1), so the new text states both. In-game the stage applies to both players' monsters (controller check commented out, code_803F02C_hooks.c:943-951); the STAGE step above is limited to the controller.

### 830 — Familiar Knight

`FAMILIAR_KNIGHT` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] After Familiar Knight is destroyed by battle and is the newest Graveyard card for its side, each duelist (turn player first) Special Summons 1 monster of Level 4 or lower from their hand into a free monster zone. The human player picks the card with the cursor; the AI picks the highest-ATK eligible card. — *Resolves after the battle, deferred until the battle finishes. Needs a free monster zone for that duelist and an eligible monster (Level <= 4) in hand. The player's picker has no cancel, so a summon cannot be declined when a target exists.*
- **Differs from print:**
  - Printed text says 'Level 4 monster'; the code (and the popup) allow Level 4 OR LOWER (familiar_knight.c:21).
  - The human picker (SelectHandCardMatchingPredicate) has no cancel path, so the player cannot decline the summon when an eligible card is in hand (exchange_hand_selection.c:359-388).
- **Suggestion:** When destroyed by battle, each player may Special Summon 1 Level 4 or lower monster from their hand.
  - New text: “When this card is destroyed by battle: each player can Special Summon 1 Level 4 or lower monster from hand.”
  - Skeleton: **ON_BATTLE_DESTROYED** → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER, level_max=4})` — missing: A both-players summon. SK_SPECIAL_SUMMON has no who and always acts for the controller, so the opponent's half cannot be expressed.
  - Why: The battle-destroyed summon is the card's only effect and it works in-game today for both sides.
  - Notes: Research: the printed 'Level 4' is in-game 'Level 4 or lower' (popup agrees); the new text uses or lower. Research: the player's picker has no cancel, so the summon cannot be declined when an eligible card exists.

### 831 — Riryoku

`RIRYOKU` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Pick a source monster, then a different recipient monster (either side). The source loses half its current ATK (ATK/2 rounded down) and the recipient gains that same amount, until the End Phase. The spell is then sent to the Graveyard. — *Needs at least 2 monsters on the field that are not Defense-Position set monsters (FieldHasRiryokuTarget counts >= 2). Source and recipient must differ. Negatable by the trap chain via Duel_TryResolveSpellThroughTraps. Nothing is paid.*
- **Differs from print:**
  - Both monsters may be on either side; the lost ATK is tracked as a per-board-cell delta (riryoku.c:27-83), so a monster leaving the field drops its delta (ClearZone__Replacement in code_803F02C_hooks.c:800).
  - No Riryoku-specific AI logic was found in ai_* hooks; I did not trace the vanilla AI spell picker, so AI use is unverified.
- **Suggestion:** Target 2 face-up monsters; halve the ATK of one and add that lost ATK to the other until the End Phase.
  - New text: “Target 2 face-up monsters: halve the ATK of 1 of them, and add the lost ATK to the other until the End Phase.”
  - Skeleton: **ACTIVATE** → `(missing) TRANSFER_HALF_ATK(who=BOTH, zone=MONSTERS, count=2, pick=True, duration=(missing) UNTIL_END_PHASE, {face_up_only})` — missing: An ATK halve-and-transfer step (v1 STAGE moves 500-point stages, not halves) and an until-End-Phase duration (not in v1).
  - Why: The ATK transfer is the whole card and it works in-game today.
  - Notes: Research: both monsters may be on either side; the lost ATK is tracked as a per-cell delta. Halving uses the final on-field ATK and rounds down; if the source has 0 ATK nothing moves but the spell is still destroyed.

### 832 — Spear Dragon

`SPEAR_DRAGON` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] Piercing: when this card attacks a Defense Position monster (battle action 2) and its battle ATK is greater than that monster's DEF, the defender is destroyed, and the difference (ATK minus DEF) is dealt to the opponent as damage. The mirrored case (opponent's Spear Dragon attacks a DEF monster, action 5) also applies. — *No cost. Only applies when the defender is actually destroyed (defender-GY flag). Damage is applied after the battle in the battle-damage hook.*
  2. [Other] After this card's battle, if it survives, it is set to Defense Position (isDefending and isFaceUp set to TRUE). — *Applied at the end of the battle; happens whenever Spear Dragon is in a monster battle and survives (see differences).*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Effect 2 is broader than the printed text: SwitchSpearDragonToDefensePosition (spear_dragon.c:102-116) only checks which side's card ID is Spear Dragon and that it survived. It does not check that Spear Dragon was the attacker, so a Spear Dragon that is attacked and survives is also switched to Defense Position.
  - Piercing is limited to battle actions 2 and 5 (attack into a Defense-Position defender). Attack-Position defenders get no piercing, which matches the text.
- **Suggestion:** Piercing: when this card attacks a Defense Position monster with lower DEF than its ATK, the difference is inflicted as battle damage.
  - New text: “This card has Piercing: when it attacks a Defense Position monster, the ATK minus DEF difference is inflicted as damage.”
  - Skeleton: **RULE** flags: `PIERCING` — v1
  - Dropped: Self-switch: if this card attacks and survives, it is changed to Defense Position at the end of the Damage Step (printed drawback, in-game effect 2).
  - Why: Piercing is the card's signature and maps exactly to the v1 RULE flag PIERCING (damage equals ATK minus DEF).
  - Notes: Dropping the drawback makes the card stronger; the designer should decide. Research: in-game effect 2 is broader than printed (it also switches when attacked and survives). RULE trigger now exists (effect-data-system.md#rule-flags), so expressible_in_v1 is true by vocabulary.

### 833 — Sage's Stone

`SAGES_STONE` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Destroys itself, then if a Dark Magician Girl is on your monster row and you have an empty monster zone, a Dark Magician is placed directly into that zone as a Special Summon. — *No cost. Gate: a Dark Magician Girl must be on the activator's monster row (RowHasCardMatch on gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]). Needs 1 empty monster zone. Negatable by the generic spell trap chain.*
- **Differs from print:**
  - The printed 'from your hand or Deck' is not modelled. The code calls Duel_SpecialSummonMonsterId (duel_helpers.c:3137), which goes to PlaceMonsterFromId (duel_helpers.c:475) and places a Dark Magician without removing one from hand or Deck. The Deck-removing helper is Duel_SpecialSummonFromDeck (duel_helpers.c:3100). So a copy stays in hand or Deck.
  - The face-up requirement is not checked: RowHasCardMatch matches by card ID only (I did not confirm the vanilla helper ignores face-down state).
- **Suggestion:** If you control a face-up Dark Magician Girl, Special Summon 1 Dark Magician from your Deck.
  - New text: “If you control a face-up Dark Magician Girl: Special Summon 1 Dark Magician from your Deck.”
  - Skeleton: **ACTIVATE** → `(missing) IF_CONTROL_FACE_UP({card_id=DARK_MAGICIAN_GIRL})` → `SPECIAL_SUMMON(from=DECK, count=1, {card_id=DARK_MAGICIAN})` — missing: A conditional gate ('if you control a face-up Dark Magician Girl'). v1 gates are target counts only.
  - Why: The Dark Magician summon is the card's effect and works in-game today, apart from the source zone.
  - Notes: Research: the current code places a Dark Magician without removing one from the hand or Deck (a copy stays). The new step uses from DECK. 'Or from hand' is dropped because v1 SPECIAL_SUMMON takes one zone. Card-id constant names are assumed (DARK_MAGICIAN, DARK_MAGICIAN_GIRL).

### 834 — Bowganian

`BOWGANIAN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At the start of its controller's turn, if Bowganian is face-up in its controller's monster row, the opponent takes 600 damage. — *Requires face-up status and that the card is in the active duelist's monster row (Duel_ShouldActivateTurnEffect, duel_helpers.c:3503-3521). No cost.*
- **Differs from print:**
  - None found. The 'once per turn' limit comes from the turn-start scan running once per turn, not from a used flag.
- **Suggestion:** During your Standby Phase, inflict 600 damage to your opponent.
  - New text: “During each of your Standby Phases: inflict 600 damage to your opponent.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=OPP, amount=-600)` — v1
  - Why: A one-to-one fit with ON_STANDBY and CHANGE_LP, and it works in-game today.
  - Notes: ON_STANDBY only fires while the card is face-up in its controller's row, matching the research.

### 835 — Dark Magic Curtain

`DARK_MAGIC_CURTAIN` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] The activator pays half their current LP (rounded down), then a Dark Magician is placed directly into an empty monster zone as a Special Summon. — *Cost: floor(LP/2) for the activating duelist, paid before the zone check, so LP is lost even if no monster zone is free. Negatable by the generic spell trap chain. The spell is destroyed first.*
- **Differs from print:**
  - 'You cannot Summon other monsters the turn you activate this card' is NOT implemented. dark_magic_curtain.c never sets gTurnDuelistBattleState[ACTIVE_DUELIST]->summoningBlocked (other cards do, e.g. spell_gear.c:195, tour_of_doom.c:32).
  - 'from your Deck' is not modelled: the Dark Magician is placed directly with Duel_SpecialSummonMonsterId, so no card is removed from the Deck (same as Sage's Stone; see duel_helpers.c:3100 vs 3137).
- **Suggestion:** Pay half your LP, then Special Summon 1 Dark Magician from your Deck.
  - New text: “Pay half your LP: Special Summon 1 Dark Magician from your Deck.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=(missing) -FLOOR_HALF_LP)` → `SPECIAL_SUMMON(from=DECK, count=1, {card_id=DARK_MAGICIAN})` — missing: A percentage LP cost: CHANGE_LP takes a fixed amount only.
  - Why: The half-LP cost plus the Dark Magician summon is the card's effect and works in-game today.
  - Notes: Research: the printed rider 'cannot Summon other monsters the turn you activate' is not implemented (summoningBlocked is not set) and is not in the new text. Card-id constant name is assumed (DARK_MAGICIAN).

### 836 — Cat's Ear Tribe

`CATS_EAR_TRIBE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Damage calculation] Any monster that battles Cat's Ear Tribe has its battle ATK replaced with 200 (adjusted by the field ATK modifier and +500 per ATK stage on that monster). This is applied when the attack is declared, before damage. — *No cost. Applies whenever a monster battles Cat's Ear Tribe, on either player's turn (no turn check). Only the opposing battler's ATK is changed.*
- **Differs from print:**
  - The description limits this to the opponent's turn ('during his/her turn'); the code has no turn check (cats_ear_tribe.c:78-99), so it also works when Cat's Ear Tribe is the attacker on its controller's own turn.
  - The popup says the ATK is 'set to 200'. The code computes 200 with the field stat modifier applied, plus stage*500 (cats_ear_tribe.c:57-75), so the value is not always exactly 200.
  - The change is to the battle ATK for that battle, not a permanent 'original ATK' change.
- **Suggestion:** A monster that battles this card has its ATK become 200 during the Damage Step.
  - New text: “A monster that battles this card has its ATK become 200 during the Damage Step.”
  - Skeleton: **ON_DAMAGE_CALC** → `(missing) SET_BATTLE_ATK(who=OPP, value=200, target=(missing) BATTLING_MONSTER)` — missing: A damage-step-only ATK set (v1 excludes damage-step modifiers) and a battle trigger (ON_DAMAGE_CALC is not in v1).
  - Why: The battle-ATK change is the whole card and it works in-game today.
  - Notes: Printed text limits this to the opponent's turn; the code has no turn check and also works on the controller's own turn. The new text follows the code (no turn limit); designer call. Code adds the field stat modifier and stages to 200, so the value is not always exactly 200.

### 837 — Cure Mermaid

`CURE_MERMAID` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At the start of its controller's turn, if Cure Mermaid is face-up in its controller's monster row, the controller gains 800 LP. — *Requires face-up status in the active duelist's monster row (Duel_ShouldActivateTurnEffect). No cost.*
- **Differs from print:**
  - None found.
- **Suggestion:** During your Standby Phase, while face-up in your monster row, gain 800 LP.
  - New text: “During each of your Standby Phases, while this card is face-up: gain 800 LP.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=SELF, amount=800)` — v1
  - Why: A one-to-one fit with ON_STANDBY and CHANGE_LP, and it works in-game today.

### 838 — Des Koala

`DES_KOALA` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On flip] When flipped face-up from the monster menu, the opponent takes 500 damage for each card in their hand. — *Needs at least 1 card in the opponent's hand (CanActivateDesKoala). Effect usage is ONCE (card data effect_usage 'once'), so it is exhausted after one use until the card is placed again.*
- **Differs from print:**
  - The description says 400 damage per card; the popup says 500 and the code uses 500 (des_koala.c:24). The code follows the popup.
  - Usage limit is 'once while on the field' (effectExhausted), not once per turn.
- **Suggestion:** When flipped face-up: the opponent takes 500 damage for each card in their hand.
  - New text: “FLIP: Inflict 500 damage to your opponent for each card in their hand.”
  - Skeleton: **ON_FLIP** → `CHANGE_LP(who=OPP, amount=(missing) -500 per card in OPP hand)` — missing: An ON_FLIP trigger (not implemented; not in the v1 trigger table) and a per-card CHANGE_LP amount (CHANGE_LP takes one fixed number).
  - Why: The flip damage is the whole card and it works in-game today.
  - Notes: Printed text says 400 per card; the popup and code say 500, so the new text uses 500 (designer call). Usage is once while on the field (card data effect_usage once), which the trigger vocabulary does not cover.

### 839 — Skill Drain

`SKILL_DRAIN` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Responds to activation] When a monster's ignition effect is activated, if a Skill Drain is in either backrow (face-up or face-down), the effect is negated. A face-down Skill Drain is flipped face-up and its controller pays 1000 LP. A face-up one negates for free. — *Pays 1000 LP only when flipping from face-down. The payer is the Skill Drain controller. There is no LP-sufficiency check before the payment.*
  2. [Continuous (rule)] While Skill Drain is face-up, the continuous and passive effects of face-up monsters on both monster rows do not apply (the permanent effect check returns FALSE for monster rows 1-2). Several individual monster cards also check IsSkillDrainActiveOnField themselves. — *Skill Drain face-up in either backrow.*
  - Note: Not converted in the implementation pass: one-off mechanic: a global monster-effect negation with an LP cost; current C behaviour kept (works; skeleton triggers and steps ignore it, and the LP cost has no gate).
- **Differs from print:**
  - Negation of triggered and on-summon effects is not general. Only ignition effects (ActivateMonsterEffect path) and passive effects (permanent check) are blocked in shared code. Other monsters must check IsSkillDrainActiveOnField one by one (16 callers found). Not every monster is covered.
  - 'Pay 1000 LP to activate' is paid only when flipping a face-down card. There is no check that the payer has 1000 LP, so the payment can take LP to 0 or below the floor. Unverified in Duel_ChangeLp.
  - Whether an ignition's cost is charged before the negation is not traced.
- **Suggestion:** While face-up, the effects of all face-up monsters on the field are negated.
  - New text: “Pay 1000 LP to activate. While face-up, negate the effects of all face-up monsters on the field.”
  - Skeleton: **PERMANENT** → `NEGATE_MONSTER_EFFECTS(who=BOTH, zone=MONSTERS, {face_up_only})` — missing: Continuous field-wide negation of monster effects (v1 NEGATE only works for one opponent activation under ON_OPP_ACTIVATE, and only for Spells/Traps). The 1000 LP activation cost is supported as a cost.
  - Dropped: Negate a single monster ignition when it is activated (flip-time mechanism; folded into the continuous negation)
  - Why: The field-wide negation of monster effects is the printed effect and what Skill Drain is known for. The per-activation negate is only how the trap flips in-game.
  - Notes: Not every monster checks it: shared code only covers ignitions and passive effects, and 16 monsters check IsSkillDrainActiveOnField by hand. The 1000 LP payment has no sufficiency check in-game (LP can drop below 0).

### 840 — Guardian Treasure

`GUARDIAN_TREASURE` · Continuous Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] The activator discards the first 4 occupied hand slots (the player does not choose which), then places Guardian Treasure face-up on the field as a continuous spell, then draws 2 cards. — *Gate: at least 4 cards in hand (CanActivateGuardianTreasure, guardian_treasure.c:67-70; enforced via spell_activation_gates.c:197 in the player's backrow action, code_8043EF4_hooks.c:1409). Draws stop at the six-card hand limit.*
  2. [Continuous (rule)] While face-up in the controller's Spell/Trap row, the controller's Draw Phase draws 2 cards instead of 1. — *Only the controller's own Draw Phase; blocked by Imperial Order negation (guardian_treasure.c:55).*
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - Printed text lets the player choose the 4 cards to discard. The code discards the first 4 occupied hand slots automatically (guardian_treasure.c:15-29).
  - Discarded cards go to the Graveyard via GraveyardExpand_PushTurn (guardian_treasure.c:22).
- **Suggestion:** When activated: discard 4 cards from your hand, then draw 2 cards.
  - New text: “When this card is activated: Discard 4 cards from your hand, then draw 2 cards.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=SELF, count=4)` → `DRAW(who=SELF, count=2)` — missing: A gate that needs 4 cards in hand (v1 gates count targets only; DISCARD is not a targeting step, so it never refuses). Printed player choice of the 4 cards is lost: DISCARD is random.
  - Dropped: Draw Phase: while face-up, draw 2 cards instead of 1 each turn (in-game effect 2, continuous).
  - Spin-off: A Continuous Spell with ON_STANDBY and DRAW 1 card (buildable now, with stays_on_field) as a weaker draw engine. The printed 'draw 2 in Draw Phase' needs a Draw Phase hook.
  - Why: The immediate discard-and-draw is the activation the card is named for and the flavour text describes; the ongoing draw is the rider.
  - Notes: Continuous Spell: set stays_on_field so SK_DESTROY_SELF is not added. Research: the discard takes the first 4 occupied hand slots automatically. Research: current gate is 4 cards in hand (activation refused otherwise).

### 841 — Jar of Greed

`JAR_OF_GREED` · Trap (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At the start of the opponent's turn, a face-down Jar of Greed in its controller's backrow flips face-up, is destroyed, and its controller draws 1 card. — *Does not fire while Royal Decree is on the field (duel_main_hooks.c:341 guard). Only face-down copies in the non-turn backrow trigger. No cost. The Executor Makyura manual path also calls this and the active duelist draws instead (executor_makyura.c:200-201).*
- **Differs from print:**
  - The dossier description (target a monster and return it to hand) does not match the implemented effect (draw 1). The code and popup both say draw 1 card.
  - Duel_DestroyZone runs before the draw (duel_helpers.c:3475). If destruction is prevented, the card stays face-up but the draw still happens.
- **Suggestion:** Draw 1 card when this trap is flipped at the start of the opponent's turn.
  - New text: “During your opponent's Standby Phase, if this card is face-down: Draw 1 card.”
  - Skeleton: **ON_STANDBY** → `DRAW(who=SELF, count=1)` — missing: Face-down trap firing at the start of the opponent's turn. ON_STANDBY only fires for the duelist whose turn starts and needs the owner face-up on that side (effect-data-system.md, ON_STANDBY row), but this trap's owner is the other duelist.
  - Why: The popup and the working code both say draw 1 card, so the draw is the one effect that works today.
  - Notes: Printed text conflicts: the dossier description says target 1 monster and return it to hand, the popup and code say draw 1. I chose draw 1. ON_STANDBY does not destroy the trap after use (SK_DESTROY_SELF is ACTIVATE-only), so the trap needs its own removal step.

### 842 — Mad Sword Beast

`MAD_SWORD_BEAST` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Piercing: when this card attacks a Defense Position monster (battle action 2) and its ATK exceeds the defender's DEF, the defender is destroyed, and the difference is dealt to the opponent as damage. The mirrored case (opponent's Mad Sword Beast, action 5) also applies. — *No cost. Damage applies only when the defender is destroyed (defender-GY flag).*
- **Differs from print:**
  - None found. Matches the printed text.
- **Suggestion:** Piercing battle damage when this card attacks a Defense Position monster.
  - New text: “If this card attacks a Defense Position monster, inflict piercing battle damage.”
  - Skeleton: **RULE** flags: `PIERCING` — v1
  - Why: This is the only effect and the PIERCING rule flag covers it directly.
  - Notes: The RULE trigger now exists (effect-data-system.md#rule-flags). Today it is bespoke C in src_custom/battle_effects/mad_sword_beast.c and matches the printed text.

### 843 — Ojama Trio

`OJAMA_TRIO` · Trap (subtype unknown) · **Split (3 → 1)**

- **In-game now (3):**
  1. [Turn start] At the start of the opponent's turn, a face-down Ojama Trio in its controller's backrow is destroyed and up to 3 Ojama tokens (ATK 0, DEF 1000, Beast, Normal color) are Special Summoned to the turn player's (opponent's) field in Defense Position. — *Only if the turn player has at least 1 empty monster zone; the summon stops at the first failure, so it is capped at 3 and by free zones. No cost.*
  2. [When destroyed] Each Ojama token sent from the field to the Graveyard (destruction) deals 300 damage to its controller. — *Applied in the zone-clear path before the card goes to the Graveyard.*
  3. [Continuous (rule)] Tokens are forced into Defense Position and locked each turn, and are not treated as unlocked monsters, which the description says prevents them being Tributed. — *Applied in the turn-row unlock step (code_803F02C_hooks.c:1016-1019). Lock state is checked by ZoneHasUnlockedMonsterCard (duel_util_hooks.c:242-249).*
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - Token Level 2 and LIGHT attribute from the description are not set in the code. ojama_trio.c:67-70 sets only ATK, DEF, type (Beast) and color (Normal); level and attribute are not overridden here.
  - 'Cannot be Tributed' is enforced only through the locked flag and ZoneHasUnlockedMonsterCard. I did not confirm that the player's Tribute picker uses that check.
- **Suggestion:** Special Summon 3 Ojama Tokens to the opponent's field in Defense Position.
  - New text: “During your opponent's Standby Phase, if this card is face-down: Special Summon 3 Ojama Tokens to their field in Defense Position.”
  - Skeleton: **ON_STANDBY** → `SPECIAL_SUMMON_TOKEN (NOT IN VOCABULARY)(who=OPP, count=3, token={'type': 'BEAST', 'attribute': 'LIGHT', 'level': 2, 'atk': 0, 'def': 1000, 'position': 'DEFENSE'})` — missing: Two gaps. (1) No token-creation step: SPECIAL_SUMMON only moves existing cards from HAND, DECK or GRAVEYARD and always acts on the controller, so it cannot put tokens on the opponent's field. (2) Face-down trap at the start of the opponent's turn (see Jar of Greed).
  - Dropped: Each Ojama token sent to the GY by destruction deals 300 damage to its controller.; Tokens cannot be Tributed (kept locked in Defense Position).
  - Spin-off: The 300-damage-on-token-destruction rider could go to a future Ojama card once a token-destroyed trigger exists.
  - Why: The token summon is the trap's main effect and the one its name is known for; the two riders depend on token-specific rules the skeleton cannot model.
  - Notes: Token Level 2 and LIGHT are not set in code (ojama_trio.c:67-70 sets ATK, DEF, Beast and Normal color only). The cannot-be-Tributed rule is enforced only through the lock flag; not confirmed in the Tribute picker. The trap must be removed after use; ON_STANDBY does not do that automatically.

### 844 — Luster Dragon

`LUSTER_DRAGON` · Normal Monster · **No effect (stat card)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - Normal Monster with no printed effect. Only card data exists (tools/card_data_manifest.json, ATK 1900 / DEF 1600 / Level 4 WIND Dragon). No effect logic was found in src_custom, include or tools effect manifests.
- **Suggestion:** No effect: vanilla Normal Monster.
  - New text: “No card effect.”
  - Skeleton: — — v1
  - Why: The printed text is flavour only, a plain beatstick with no effect logic anywhere in the repo.
  - Notes: Giving it an effect would be a design decision, not a streamlining step, so none is suggested. Research found only card data (ATK 1900 / DEF 1600, Level 4 WIND Dragon).

### 845 — Mystical Shine Ball

`MYSTICAL_SHINE_BALL` · Normal Monster · **No effect (stat card)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - Normal Monster with no printed effect. No effect logic of its own. It is only summoned by other cards: The Agent of Creation - Venus summons it from the Deck for 500 LP (activated_effects/the_agent_of_creation_venus.c:69-96), and The Agent of Destruction - Venus Special Summons it from the Graveyard or banished zone for 500 LP each (activated_effects/the_agent_of_destruction_venus.c:177-215).
- **Suggestion:** No effect: vanilla Normal Monster.
  - New text: “No card effect.”
  - Skeleton: — — v1
  - Why: The printed text is flavour only and the card has no effect of its own.
  - Notes: The Venus cards (the_agent_of_creation_venus.c, the_agent_of_destruction_venus.c) summon it; those effects belong to Venus, not to this card.

### 846 — Goblin Thief

`GOBLIN_THIEF` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] The opponent loses 500 LP and the activator gains 500 LP. If the opponent's LP reaches 0 the duel ends before the gain. — *No gate and no cost. Negatable by the trap chain via Duel_TryResolveStealLpThroughTraps.*
- **Differs from print:**
  - None found.
- **Suggestion:** The opponent loses 500 LP, then you gain 500 LP.
  - New text: “Inflict 500 damage to your opponent's Life Points and increase your Life Points by 500.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=OPP, amount=-500)` → `CHANGE_LP(who=SELF, amount=500)` — v1
  - Why: A single LP swing; both halves are plain CHANGE_LP steps.
  - Notes: The current build is an effect_scripts manifest entry with STEAL_LP_THROUGH_TRAPS, so an opposing trap can negate it. A plain ACTIVATE skeleton has no trap-chain hook, so that interaction is lost unless added. Order matters: the opponent loses first, so a lethal hit ends the duel before the gain.

### 847 — Hayabusa Knight

`HAYABUSA_KNIGHT` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Once per turn, after its first attack, Hayabusa Knight is unlocked so it can attack a second time that turn. *(once per turn)* — *Not granted while The Dark Door is on the field (hayabusa_knight.c:13). Limit tracked by effectUsedThisTurn, which is cleared when the card's row is unlocked (code_803F02C_hooks.c:1014).*
- **Differs from print:**
  - Printed text says 'twice during each battle phase'. The code grants one extra attack per turn (effectUsedThisTurn), which is the same as twice per turn in practice; there is no per-battle-phase flag.
- **Suggestion:** This card can attack twice during each Battle Phase.
  - New text: “This card can attack twice during each Battle Phase.”
  - Skeleton: **RULE** flags: `EXTRA_ATTACK` — v1
  - Why: A single extra-attack rule, which is what the EXTRA_ATTACK flag is for.
  - Notes: The RULE trigger now exists (effect-data-system.md#rule-flags). Today it is bespoke C (card_passives/hayabusa_knight.c) with a once-per-turn flag. The Dark Door blocks the second attack (see The Dark Door), so the two cards need an explicit precedence rule.

### 848 — Magic Cylinder

`MAGIC_CYLINDER` · Normal Trap · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] In response to an opponent's monster attack, the attacking monster's controller takes damage equal to the attacker's final ATK (stage bonuses included), then Magic Cylinder is sent to the GY. Attack negation is part of the trap-response flow, not this file. — *The attacking card must be a monster (not a God Card) and must not be immune to harmful targeting (IsImmuneToHarmfulTargetedEffectsOnField) or to trap effects. Chaos Max, Blue-Eyes Shining, and similar cards are immune.*
- **Differs from print:**
  - The attack negation is not performed in magic_cylinder.c. The body only does damage, a lock, and the trap's destruction. The negation depends on the trap-response flow (trap_effects_hooks.c), which I did not trace.
  - LockMonsterCardsInRow(ACTIVE_DUELIST_MONSTER_ROW) (magic_cylinder.c:12) locks every monster of the attacking player. The printed text does not say this, and the lock persists until that player's next turn-start unlock.
  - Damage is computed from the attacker's final ATK with stage bonuses (GetFinalStage and SetFinalStat). This matches the printed text.
- **Suggestion:** When an opponent's monster attacks: negate the attack and inflict damage to your opponent equal to that monster's ATK.
  - New text: “When an opponent's monster declares an attack: Negate the attack; inflict damage to your opponent equal to its ATK.”
  - Skeleton: **ON_OPP_ATTACK (NOT IN v1 VOCABULARY)** → `NEGATE_ATTACK(who=OPP)` → `CHANGE_LP(who=OPP, amount=-ATTACKER_ATK (dynamic, NOT IN v1))` — missing: An attack-declaration trigger, an attack-negation action, and a damage amount equal to the attacking monster's ATK.
  - Dropped: Lock of all of the attacking player's monsters until their next turn start (in-game only, not printed)
  - Why: Single printed effect that is the card's identity. Only the in-game lock is dropped because it is not printed.
  - Notes: Attack negation happens in the trap-response flow (trap_effect_hooks.c), not in magic_cylinder.c. Monsters with harmful-targeting immunity (Chaos Max, Shining) are excluded in-game, which the RULE flags on those cards would also do.

### 849 — Block Attack

`BLOCK_ATTACK` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Choose one opposing monster in Attack Position (not defending); it becomes face-up Defense Position. The spell is then sent to the Graveyard. — *Needs at least 1 non-defending opposing monster (FieldHasBlockAttackTarget); the target must be on the opponent's monster row. Negatable by the trap chain.*
- **Differs from print:**
  - None found. Attack-Position targeting uses isDefending == FALSE, which matches the text.
- **Suggestion:** Change 1 face-up Attack Position opponent monster to face-up Defense Position.
  - New text: “Target 1 face-up Attack Position monster your opponent controls; change it to face-up Defense Position.”
  - Skeleton: **ACTIVATE** → `CHANGE_POSITION (NOT IN VOCABULARY)(who=OPP, zone=MONSTERS, count=1, pick=True, to=DEFENSE, {face_up_only, position=ATTACK (NOT IN FILTER KEYS)})` — missing: No position-change step, and no position filter key (Attack Position only, and not a defending monster). Both would be new.
  - Why: Single effect, and the only one the card has.
  - Notes: Works today as bespoke C (spell_effects/block_attack.c). Trap-chain negation applies. The defending-monster check uses isDefending == FALSE (block_attack.c:118-128).

### 850 — Delinquent Duo

`DELINQUENT_DUO` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Pays 1000 LP for the activating duelist, then the inactive duelist loses cards from hand. If the player activated it, the player picks 1 card from the opponent's hand to discard and then 1 random card if any remain. If the AI activated it, both discards are random and come from the player's hand. — *Activator must have >= 1000 LP (checked on activation); the opponent must have at least 1 card in hand. The LP cost is skipped while Spell Economics is face-up for the activator. The LP is paid after the Duo leaves the spell zone and before the discards.*
- **Differs from print:**
  - Card description (and the data-file description) says the random discard happens first and the chosen discard second. The code and the popup do it the other way round, but only when the player activates: pick first, then random (delinquent_duo.c:31-42). When the AI activates, both discards are random (delinquent_duo.c:51-60).
  - Spell goes through Duel_TryResolveSpellThroughTrapsEx (duel_helpers.c:2811); a trap that responds blocks the body. The LP cost value is passed to that helper as the trap LP argument. How the LP is handled in the trap-response branch was not traced.
- **Suggestion:** Pay 1000 LP: the opponent discards 1 card of your choice, then 1 random card if they have any left.
  - New text: “Pay 1000 LP: Opponent discards 1 card of your choice, then 1 random card.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-1000)` → `DISCARD(who=OPP, count=1, pick=True)` → `DISCARD(who=OPP, count=1)` — missing: DISCARD has no pick option in v1 (only random). The LP cost and the random second discard are supported.
  - Why: The discard is the single printed effect; the LP payment is its cost.
  - Notes: Printed description has random first then chosen; the code does chosen first (when the player activates) and random first for the AI's random case. The new text keeps the code order. Activator must have 1000 LP.

### 851 — Draining Shield

`DRAINING_SHIELD` · Trap (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Other] When an opposing monster attacks, the trap's controller gains LP equal to the attacking monster's final ATK (stage and field modifiers included), the trap is destroyed, and the attack then resumes (it is not negated, see differences). — *Trap activates from the backrow in response to an attack declaration. The LP gain goes to the non-turn duelist (the trap's controller). No cost.*
- **Differs from print:**
  - Printed text says the attack is negated. The code does NOT negate it: EffectDrainingShield calls TryResumeInterruptedAttackAfterDrainingShield (trap_effects_hooks.c:252-253), which re-declares the same attack (draining_shield_hooks.c:149-250, including HandleAtkAndLifePointsAction at :212), so the battle still happens.
  - The only paths that resume the attack without the trap resolving are the blocked-trap branches (trap_effects_hooks.c:156-206).
- **Suggestion:** When an opponent's monster attacks, negate that attack and gain LP equal to its ATK.
  - New text: “When an opponent's monster declares an attack: Negate that attack, and if you do, gain LP equal to its ATK.”
  - Skeleton: **ON_OPP_ATTACK_DECLARED (NOT IN VOCABULARY)** → `NEGATE_ATTACK (NOT IN VOCABULARY)(target=ATTACKING_MONSTER)` → `CHANGE_LP(who=SELF, amount=ATTACKING_MONSTER_ATK (NOT IN VOCABULARY))` — missing: No attack-declaration trigger (ON_OPP_ACTIVATE sees only Spell activations). No attack negation (NEGATE works only on ON_OPP_ACTIVATE). CHANGE_LP amount is a fixed number, not the attacker's ATK.
  - Why: The LP gain depends on the negation in the printed text, so they are one effect; the LP gain is the part that works today.
  - Notes: The current code does NOT negate the attack: draining_shield_hooks.c re-declares the same attack and the battle still happens (research). The new text follows the printed text, so negation must be built, not copied. The trap is consumed on use and needs its own removal step.

### 852 — Meteor of Destruction

`METEOR_OF_DESTRUCTION` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Deals 1000 damage to the opponent (the non-turn duelist) and then sends the spell to the Graveyard. — *Gate: opponent's LP must be greater than 3000 at activation (CanActivateMeteorOfDestruction, meteor_of_destruction.c:12-18; gate table spell_activation_gates.c:210). Not re-checked at resolution. Negatable by the trap chain (BURN).*
- **Differs from print:**
  - None found. Matches the printed text.
- **Suggestion:** Deal 1000 damage to the opponent if their LP are higher than 3000.
  - New text: “If your opponent's Life Points are higher than 3000: Inflict 1000 damage to your opponent.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=OPP, amount=-1000)` — missing: Activation condition (opponent LP > 3000). The v1 vocabulary has no conditions; the working build uses a C canActivate gate (CanActivateMeteorOfDestruction, meteor_of_destruction.c:12-18).
  - Why: The damage is a plain CHANGE_LP, so the activation condition is the only blocker.
  - Notes: Current build is a manifest entry with BURN_THROUGH_TRAPS (negatable by a trap in the chain). The LP check is not re-checked at resolution.

### 853 — Toll

`TOLL` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While one or more face-up Toll cards are on the field (either side), the duelist declaring an attack must first pay 500 LP per face-up Toll; if they cannot pay, the attack is refused. Only the attacking duelist pays. — *Cost = 500 x number of face-up Tolls on both sides; paid from the active (attacking) duelist; blocked while Imperial Order negates Spells.*
- **Differs from print:**
  - Printed text says 500 LP. The code charges 500 per face-up Toll on the whole field, so with one Toll per side an attack costs 1000 LP.
- **Suggestion:** Each duelist who declares an attack pays 500 LP first.
  - New text: “Each player must pay 500 Life Points to declare an attack.”
  - Skeleton: **PERMANENT** → `CHANGE_LP(who=ATTACKER (NOT IN VOCABULARY), amount=-500, when=ON_ATTACK_DECLARATION (NOT IN VOCABULARY))` — missing: No attack-declaration hook with an LP cost. PERMANENT is for stat auras, and a cost that refuses the attack has no step. 'ATTACKER' is not a who value (vocabulary uses SELF, OPP, BOTH).
  - Why: A single standing attack tax, which is the card's whole purpose.
  - Notes: Current code charges 500 per face-up Toll on both sides, so two Tolls cost 1000 per attack (toll.c:41-90). The new text fixes that to the printed 500. Imperial Order blocks it while active. The same gate is used by the AI (ai_attack_hooks.c:136), Draining Shield and Call of the Haunted.

### 854 — Rain of Mercy

`RAIN_OF_MERCY` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Both duelists gain 1000 LP (active duelist first), then Rain of Mercy goes to the graveyard. If an opposing trap responds to the activation, the spell is negated instead and no LP is gained.
- **Suggestion:** Both duelists gain 1000 LP.
  - New text: “Increase the Life Points of both players by 1000 points.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=BOTH, amount=1000)` — v1
  - Why: A single two-sided LP gain, which BOTH expresses directly.
  - Notes: Current build is a HEAL manifest row with BOTH_PLAYERS_HEAL_THROUGH_TRAPS, so an opposing trap can negate it. Same trap-chain gap as Goblin Thief. BOTH runs the active duelist first, matching the current order.

### 855 — Solar Flare Dragon

`SOLAR_FLARE_DRAGON` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [End Phase] Through the turn-effect scan, if this monster is face-up on its controller's monster row, the opponent takes 500 LP damage. — *Face-up on the active duelist's monster row (solar_flare_dragon.c:11-17). No Pyro-type check.*
- **Differs from print:**
  - 'Cannot be attacked while you control another Pyro-Type monster' is not implemented. No Pyro check or attack-target restriction references SOLAR_FLARE_DRAGON anywhere in src_custom.
  - Timing is not confirmed. The effect runs through TryActivatingTurnEffects, the same path as the Standby-timed Pikeru and Curran, so I could not prove it fires at End Phase rather than Standby.
- **Suggestion:** During each of your End Phases, inflict 500 damage to your opponent.
  - New text: “During each of your End Phases: Inflict 500 damage to your opponent.”
  - Skeleton: **ON_END_PHASE** → `CHANGE_LP(who=OPP, amount=-500)` — v1
  - Dropped: While you control another Pyro-Type monster, this card cannot be attacked (not implemented; needs a Pyro-conditional attack restriction, and the UNTARGETABLE rule flag is unconditional).
  - Why: The End Phase damage is the implemented effect and the one the skeleton can express.
  - Notes: ON_END_PHASE fires from the turn-boundary event for the duelist whose turn just ended (effect-data-system.md). The research could not confirm the current timing in play, so verify the damage lands at End Phase and not Standby.

### 856 — Yata-Garasu

`YATA_GARASU` · Effect Monster · **Already one effect**

- **Summon procedure:** Printed: cannot be Special Summoned. No enforcement found: Duel_CardCannotBeSpecialSummoned (src_custom/duel_helpers.c:425-446) does not list card 815, and Duel_SpecialSummonFromGrave (duel_helpers.c:3052-3081) has no card-specific check.
- **In-game now (1):**
  1. [Other] When Yata-Garasu's attack deals battle damage (LP actually drops), the duelist who took the damage skips their next Draw Phase. This is applied in both directions: damage to the opponent makes the opponent skip, and damage to the player makes the player skip. — *Only when the attacker is Yata-Garasu and the damaged duelist's LP dropped (damage > 0). Skipped only once, at the damaged duelist's next Draw Phase. Not applied when gHideEffectText is set.*
- **Differs from print:**
  - Return to owner's hand during the End Phase of the turn it was Normal Summoned or flipped face-up: no code found. A grep for yata (case-insensitive) across src_custom, include and tools finds only the skip-draw code, the card tables and the description data.
  - Cannot be Special Summoned: not enforced in code (see summon_procedure). Call of the Haunted's revive path (Duel_SpecialSummonFromGrave) would not block it.
- **Suggestion:** When this card inflicts battle damage, the damaged duelist skips their next Draw Phase.
  - New text: “When this card inflicts battle damage to your opponent, they skip their next Draw Phase.”
  - Skeleton: **ON_BATTLE_DAMAGE (NOT IN v1 VOCABULARY)** → `SKIP_DRAW_PHASE(who=OPP, count=1)` — missing: A battle-damage trigger (v1 only has ON_BATTLE_DESTROYED) and a SKIP_DRAW_PHASE action (shared with Reckless Greed).
  - Dropped: Printed only (not in-game): return to owner's hand during the End Phase of the turn it was Normal Summoned or flipped (delayed effect, not in v1)
  - Why: The draw-skip is the one working effect and is what Yata-Garasu is known for. The End Phase return is a delayed effect v1 cannot express.
  - Notes: In-game the skip applies in both directions (the damaged duelist skips), but the printed text is opponent-only; the new text follows the printed text, so this is a behaviour change. Cannot-be-Special-Summoned is a restriction (not in code: Duel_CardCannotBeSpecialSummoned does not list 815), kept as a restriction, not counted.

### 857 — Upstart Goblin

`UPSTART_GOBLIN` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Sends the Goblin to the graveyard, the activator draws 1 card, then the opponent gains 1000 LP. If a trap responds, the trap window runs first and the spell is blocked for that window. — *No cost and no activation condition.*
  - Note: Implemented only as a JSON script. Before the registry fix in this branch the script never ran (no legacy fallback), so the card did nothing; it works now.
- **Differs from print:**
  - None found. Behaviour matches the printed text (draw first, then the opponent heals 1000).
- **Suggestion:** Draw 1 card, then your opponent gains 1000 LP.
  - New text: “Draw 1 card, then your opponent gains 1000 LP.”
  - Skeleton: **ACTIVATE** → `DRAW(who=SELF, count=1)` → `CHANGE_LP(who=OPP, amount=1000)` — v1
  - Why: Already a single effect that matches the printed text, and it is fully expressible.
  - Notes: Currently a JSON effect script (tools/effect_scripts_manifest.json:299-307). The skeleton version would replace that script. Spell is in SpellHandlesOwnTrapResponse (spell_effect_hooks.c:84).

### 858 — Negate Attack

`NEGATE_ATTACK` · Normal Trap · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] Responds to a monster's attack declaration: the attack is negated, every monster on the attacking side is locked (isLocked), and the trap is destroyed. — *Triggers only when the attacking card is a monster (trap_effect_hooks.c:290-294). Face-down trap in the defender's backrow; consumed on use.*
- **Differs from print:**
  - 'End the Battle Phase' is not implemented literally. The attack is negated and LockMonsterCardsInRow locks the attacking side's monsters, which stops further attacks from that side this turn. This is an approximation; unlock timing was not verified.
  - 'Target the attacking monster' is not implemented as a target choice. The trap resolves against whichever monster attack triggered it.
- **Suggestion:** Negate an opponent's attack and end the Battle Phase.
  - New text: “When an opponent's monster declares an attack: Negate the attack and end the Battle Phase.”
  - Skeleton: **ON_OPP_ATTACK_DECLARED (NOT IN VOCABULARY)** → `NEGATE_ATTACK (NOT IN VOCABULARY)(target=ATTACKING_MONSTER)` → `END_BATTLE_PHASE (NOT IN VOCABULARY)()` — missing: Attack-declaration trigger (ON_OPP_ACTIVATE sees only Spell activations), attack negation (NEGATE is ON_OPP_ACTIVATE only), and an END_BATTLE_PHASE step.
  - Why: Negating the attack is the core of the card; ending the Battle Phase is part of the same printed effect.
  - Notes: Current code negates the attack and locks the attacking side's monsters (LockMonsterCardsInRow) as an approximation of ending the Battle Phase; unlock timing is unverified. The trap is consumed on use and needs its own removal step.

### 859 — Reload

`RELOAD` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Puts every card in the caster's hand back into the Deck (Reload goes to the graveyard first), shuffles, then draws the same number. With an empty hand it only shows the text.
- **Differs from print:**
  - Edge case: returned hand cards are written to the slots just below the deck's cardsDrawn counter (reload.c:57-63). If the hand holds more cards than cardsDrawn (possible if cards reach the hand without a draw), the first undrawn deck slots are overwritten and those cards are lost. Not verified in play.
- **Suggestion:** Shuffle your hand into your Deck, then draw that many cards.
  - New text: “Add all cards in your hand to your Deck and shuffle it. Then draw the same number of cards that you added.”
  - Skeleton: **ACTIVATE** → `RETURN_HAND_TO_DECK (NOT IN VOCABULARY)(who=SELF, count=ALL, shuffle=True)` → `DRAW(who=SELF, count=SAME_AS_RETURNED (NOT IN VOCABULARY))` — missing: No hand-to-Deck step. DRAW takes a fixed number and rejects ALL, so the 'same number' draw needs a new count form.
  - Why: One effect with two steps, and it is the card's whole identity.
  - Notes: Current code (reload.c) sends Reload to the GY first, then writes hand cards into the Deck slots below cardsDrawn. If the hand holds more cards than cardsDrawn, the first undrawn slots are overwritten and cards are lost (research, not verified in play). A skeleton build must also make sure Reload is not still in hand when the step runs.

### 860 — Marauding Captain

`MARAUDING_CAPTAIN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] Once per Captain, its controller Special Summons 1 Level 4 or lower monster from hand to a free monster zone. The player picks from hand; the AI picks the highest-ATK eligible monster. — *Captain on either player's monster row; zone flag unk4 must be 0 (set to 1 after use); an eligible monster in hand; an empty monster zone.*
- **Differs from print:**
  - The Warrior-targeting restriction ('opponent cannot target Warrior monsters for attacks, except this one') is NOT implemented. No code references MARAUDING_CAPTAIN outside its own file and hook table.
  - The text says 'when Normal Summoned'. The code runs in the permanent-effect pass and does not check how the card was summoned. I did not confirm that zone->unk4 is reset when the card leaves the field.
- **Suggestion:** When this card is summoned, Special Summon 1 Level 4 or lower monster from your hand.
  - New text: “When this card is Normal Summoned: You can Special Summon 1 Level 4 or lower monster from your hand.”
  - Skeleton: **ON_SUMMON** → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER, level_max=4})` — v1
  - Dropped: Opponent cannot target Warrior monsters for attacks, except this card (not implemented; would need a Warrior-conditional attack restriction).
  - Why: The on-summon Special Summon fits ON_SUMMON and SPECIAL_SUMMON as they are built; the Warrior lock needs a conditional rule the skeleton does not have.
  - Notes: ON_SUMMON also fires for Special Summons, but the printed text says Normal Summoned. SPECIAL_SUMMON takes the first matching hand card automatically, so the player loses the hand pick the current code gives. The skeleton has no once-per-instance flag (current code uses zone unk4), so a re-summon would fire again.

### 861 — Secret Barrel

`SECRET_BARREL` · Normal Trap · **Already one effect**

- **In-game now (1):**
  1. [Turn start] Fires automatically at the start of the opponent's turn if it is face-down in its owner's backrow. The turn player takes 200 LP for each card in their monster zones, backrow zones and hand (face-up or face-down), then the trap is destroyed. — *Automatic, no choice. Each face-down copy fires. Counts all non-empty zones of the active duelist.*
- **Differs from print:**
  - The description's effect ('Target 1 monster on the field; return that target to the hand') is not implemented anywhere. Only the damage is coded (secret_barrel.c:26-39).
- **Suggestion:** The opponent takes 200 LP per card on their field and in their hand.
  - New text: “During your opponent's Standby Phase, if this card is face-down: They take 200 LP damage per card on their field and in their hand.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=OPP, amount=-200 x cards in MONSTERS, SPELL_TRAP and HAND of OPP (NOT IN VOCABULARY))` — missing: LP change per counted card (SK_STAGE_PER_COUNT only gives temp stages to the owning card). Plus the face-down trap at the start of the opponent's turn (see Jar of Greed).
  - Dropped: Target 1 monster on the field; return that target to the hand (description text; never implemented).
  - Spin-off: The return-to-hand target could be its own Normal Trap; RETURN_TO_HAND is in the vocabulary.
  - Why: The LP damage is the popup and the only part that works today, so it is the effect to keep.
  - Notes: The trap must be removed after it fires; ON_STANDBY does not do that automatically. Current code counts all non-empty turn-player zones, face-up or face-down (secret_barrel.c:26-39).

### 862 — Robbin' Goblin

`ROBBIN_GOBLIN` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Turn start] A face-down Robbin' Goblin turns face-up automatically at the start of the opponent's turn and stays on the field as a continuous trap. — *Automatic. Only face-down copies in the owner's backrow.*
  2. [Other] When a monster controlled by the Goblin's owner inflicts battle damage to the opponent (battle action ids 2/4 for the player, 5/6 for the opponent, with LP actually lost), the damaged duelist discards 1 card from hand. — *Goblin must be face-up in the owner's backrow. The damaged duelist must have at least one card in hand. Skipped while gHideEffectText is set (AI simulation).*
  - Note: Implemented as a skeleton entry (TRAP_ON_BATTLE_DAMAGE_DEALT).
- **Differs from print:**
  - The discard is random only when the damaged duelist's turn is not the human's turn. When the human is the turn player, Duel_DiscardFromHand (duel_helpers.c:1052-1058) opens a hand-pick prompt (SelectHandCardMatchingPredicate), so the card is chosen, not random.
  - Scope: the popup says direct battle damage, the description says any battle damage. The code fires on any LP-losing battle action with ids 2/4/5/6. Only 4/6 were confirmed as direct attacks (piranha_army.c:66,73); 2/5 meaning not verified.
- **Suggestion:** When a monster you control inflicts battle damage to your opponent, your opponent discards 1 random card.
  - New text: “When a monster you control inflicts battle damage to your opponent: Your opponent discards 1 random card.”
  - Skeleton: **ON_BATTLE_DAMAGE_DEALT (NOT IN VOCABULARY)** → `DISCARD(who=OPP, count=1)` — missing: No battle-damage trigger (ON_BATTLE_DESTROYED covers only the destroyed card). The face-down flip at the start of the opponent's turn also needs the trap turn-start gap closed (see Jar of Greed).
  - Why: The discard is the only effect once the opponent-turn flip is read as how the trap is set off, not as a second effect.
  - Notes: Research counted 2 effects (turn-start flip and discard). I treated the flip as activation timing; if the designer counts it, make this SPLIT with the flip dropped. The popup says direct battle damage, the description says any battle damage; code and new text use any battle damage. Human-turn discard is a hand pick in the code (duel_helpers.c:1052-1058); the skeleton DISCARD is random only.

### 863 — Robbin' Zombie

`ROBBIN_ZOMBIE` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Turn start] A face-down Robbin' Zombie turns face-up automatically at the start of the opponent's turn and stays on the field as a continuous trap. — *Automatic. Only face-down copies in the owner's backrow.*
  2. [Other] When a monster controlled by the Zombie's owner inflicts battle damage to the opponent (same battle-action test as Robbin' Goblin), the damaged duelist sends the top card of their Deck to the graveyard. — *Zombie must be face-up in the owner's backrow. Does nothing if the damaged duelist's deck is exhausted or while gHideEffectText is set.*
  - Note: Implemented as a skeleton entry (TRAP_ON_BATTLE_DAMAGE_DEALT).
- **Differs from print:**
  - The description's monster clauses are not implemented anywhere in src_custom: Pyramid of Light 500 LP Special Summon, no attack on the turn it is summoned, no Special Summon from the graveyard, and half-DEF damage when it destroys a Defense Position monster.
  - Scope: fires on any LP-losing battle damage (same ids as Robbin' Goblin), not only direct damage as the popup says.
- **Suggestion:** When a monster you control inflicts battle damage to your opponent, your opponent mills 1 card from the top of their Deck.
  - New text: “When a monster you control inflicts battle damage to your opponent: Your opponent sends the top card of their Deck to the GY.”
  - Skeleton: **ON_BATTLE_DAMAGE_DEALT (NOT IN VOCABULARY)** → `MILL(who=OPP, count=1)` — missing: No battle-damage trigger (see Robbin' Goblin). The face-down flip at the start of the opponent's turn needs the trap turn-start gap closed (see Jar of Greed).
  - Dropped: Description monster text, never implemented: Special Summon from Pyramid of Light for 500 LP, no attack the turn it is summoned, no Special Summon from the GY, and half-DEF damage to Defense Position monsters.
  - Why: The mill is the popup effect and the one that works today; the description is another card's monster text pasted onto a trap.
  - Notes: The description is monster text (Pyramid of Light summon, half-DEF damage) and was never built. The designer should confirm the popup is the card's real text. Battle-damage scope matches Robbin' Goblin (any battle damage in code, direct-only in the popup).

### 864 — Call of the Haunted

`CALL_OF_THE_HAUNTED` · Trap (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] In response to a monster-origin trap window (an opponent's monster action, such as an attack), if the trap owner's GY top card is a monster and the owner's monster row has a free zone, that top GY card is Special Summoned face-up in Attack Position under the owner. The Call is then destroyed (sent to the GY) at once. — *Trap window only opens if the origin is a monster (trap_effect_hooks.c:295-306). The revive target is the owner's most recently sent GY card, not a chosen target. Needs a free monster zone (FirstEmptyZoneInRow). The trap is consumed on resolution.*
- **Differs from print:**
  - No GY target selection: the revived monster is whatever is on top of the owner's GY (trap_effect_hooks.c:300-304 reads the GY slot; call_of_the_haunted.c:38 calls Duel_SpecialSummonFromGrave with CARD_NONE). The printed 'targeting 1 monster in your GY' is not implemented.
  - The leave-the-field link is not implemented. The Call is destroyed right after the summon (call_of_the_haunted.c:43-44), so there is no 'Call leaves field -> destroy monster' or 'monster destroyed -> destroy Call' link, and the monster has no restriction.
  - Extra behaviour not on the card: sRevivedMonsterTurnCol (call_of_the_haunted_hooks.c:140-156, 285-300, 413) makes an interrupted direct attack (or a sole-monster attack) retarget to the revived monster, and the interrupted attack is resumed (TryResumeInterruptedAttackAfterCallOfTheHaunted, call_of_the_haunted_hooks.c:330; embodiment_of_apophis_hooks.c:194).
  - Engine turn-start flip: at the start of the opponent's turn a face-down Call is flipped face-up and locked via Duel_ActivateContinuousZone (call_of_the_haunted.c:10-22; called from continuous_trap_turn_start.c:98 and, gated by Royal Decree, duel_main_hooks.c:346). Whether a face-up, locked Call can still open the monster-origin trap window was not verified.
- **Suggestion:** In response to a monster's action, Special Summon 1 monster from your GY in Attack Position, then destroy this card.
  - New text: “Activate in response to a monster's action: Special Summon 1 monster from your GY in Attack Position. Then destroy this card.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, pick=True, position=ATTACK (NOT IN v1 args), {card_kind=MONSTER})` → `DESTROY(who=SELF, zone=SPELL_TRAP, count=1, pick=False, {card_id=ST_JOAN, face_up_only})` — missing: A trap window that opens on an opponent monster's action (v1 ON_OPP_ACTIVATE is Spell/Trap only), and a Attack Position argument for SPECIAL_SUMMON. The GY pick itself is supported.
  - Dropped: Printed only (not in-game): leave-the-field link (this card leaves the field, destroy that monster; that monster is destroyed, destroy this card)
  - Why: Reviving from the GY is the signature and already works in-game. The new text lets the player choose the GY monster, which the printed text says and the code does not do.
  - Notes: In-game the revived monster is always the top card of the GY (no choice). Trap window in code only opens for monster origins (trap_effect_hooks.c:295-306). Interrupted-attack retarget hooks (call_of_the_haunted_hooks.c) are extra behaviour not on the card.

### 865 — Kaiser Glider

`KAISER_GLIDER` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] Battle with a monster of equal ATK does not destroy Kaiser Glider. When the two battle ATKs match, the Glider's battle-to-graveyard flag is cleared, in either direction. — *Compares the ATK values stored in the battle action (playerCardAtkOrLifePointsMod vs opponentCardAtkOrLifePointsMod) for battle action ids 1, 2, 3 and 5.*
  2. [When destroyed] When Kaiser Glider is sent from the field to its owner's graveyard, its controller may return 1 monster on the field to its owner's hand. The player picks with the cursor; the AI picks the highest-ATK opposing monster, falling back to any monster. — *Only if it came from the field (not from hand) and is the top card of that graveyard. Deferred until battle resolves if it was destroyed in battle. Needs a monster on the field whose owner has an empty hand slot.*
  - Note: Implemented as a skeleton entry (ON_DESTROYED).
- **Differs from print:**
  - 'Destroyed' is implemented as any send from the field to the graveyard (NoteGraveyardMonsterSend, graveyard_draw_on_destroy.c:38-46). Tribute or effect sends also trigger it.
- **Suggestion:** When this card is destroyed and sent to the GY, return 1 monster on the field to its owner's hand.
  - New text: “When this card is destroyed and sent to the GY: Target 1 monster on the field; return that target to the hand.”
  - Skeleton: **ON_DESTROYED** → `RETURN_TO_HAND(who=BOTH, count=1, pick=True, {card_kind=MONSTER})` — v1
  - Dropped: Cannot be destroyed by battle with a monster that has the same ATK (conditional; CANNOT_BE_DESTROYED_BY_BATTLE is unconditional, so it does not fit).
  - Spin-off: The equal-ATK battle immunity could go to a future monster once a conditional battle-immunity flag exists.
  - Why: The bounce is the effect that fits ON_DESTROYED and RETURN_TO_HAND, both already implemented.
  - Notes: Current code counts any send from the field to the GY as destroyed, including Tribute and effect sends (graveyard_draw_on_destroy.c:38-46), and the skeleton ON_DESTROYED fires the same way. The 'top card of the GY' condition is not modelled. 'May' becomes the pick cancel (NO_TARGET). With BOTH, the pick is one cursor choice across both sides.

### 866 — Piranha Army

`PIRANHA_ARMY` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] When Piranha Army attacks the opponent directly and that attack does damage, the same damage amount is applied a second time, so the direct hit deals double. The mirror case applies to the opponent's Piranha Army hitting the player. — *Only direct attacks (battle action id 4 for the player's Piranha, 6 for the opponent's) and only if the first hit actually dealt damage. If the second hit reduces LP to 0 the duelist loses.*
- **Suggestion:** Battle damage this card inflicts directly on the opponent's LP is doubled.
  - New text: “The Battle Damage this card inflicts by attacking your opponent's Life Points directly is doubled.”
  - Skeleton: **RULE** flags: `DOUBLE_DIRECT_DAMAGE (NOT IN VOCABULARY)` — missing: No damage-modifier rule flag. The vocabulary lists damage-step modifiers as not expressible, and this one changes battle damage.
  - Why: A single effect, and the doubling is the card's signature.
  - Notes: Current code applies the stored ATK a second time (battle_effects/piranha_army.c:33-63). Whether that stored value includes boosts was not verified. A lethal second hit ends the duel.

### 867 — Moister Creature

`MOISTER_CREATURE` · Effect Monster · **Already one effect**

- **Summon procedure:** Tribute Summon (Level 8): normally 2 tributes; may be summoned with 3 tributes. The recorded tribute count is used by the effect (summon_tribute.c:9-18). No Moister-specific summon code was found, so the 3-tribute option comes from the generic tribute logic.
- **In-game now (1):**
  1. [On summon] If Moister Creature is summoned with exactly 3 tributes, it is flipped face-up and all Spell and Trap cards in the opponent's backrow are destroyed (face-up or face-down). Once per card instance. — *Pending tribute count == 3 (moister_creature.c:63) and zone flag unk4 == 0. Works for either player's Moister.*
- **Suggestion:** If summoned with 3 Tributes, destroy all of the opponent's Spells and Traps.
  - New text: “If this card is summoned with 3 Tributes: Destroy all of your opponent's Spells and Traps.”
  - Skeleton: **ON_SUMMON** → `DESTROY(who=OPP, zone=SPELL_TRAP, count=ALL, pick=False)` — missing: The 3-Tribute condition. ON_SUMMON does not check how many Tributes were used, and the skeleton has no conditions. The count is only recorded by the summon (summon_tribute.c:9-18).
  - Why: The destruction is the single effect; the 2-or-3 Tribute choice is the summon procedure, which is not an effect.
  - Notes: Summon procedure: generic tribute logic with a recorded count, not Moister-specific code. It is simple, so no change is needed. The once-per-instance flag (zone unk4) has no skeleton equivalent. Destruction covers face-down cards too, matching the printed text.

### 868 — White Magician Pikeru

`WHITE_MAGICIAN_PIKERU` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Turn start] Through the turn-effect scan on its controller's turn, the controller gains 400 LP for each non-empty monster zone on their side, including this card. — *Face-up on the active duelist's monster row (Duel_ShouldActivateTurnEffect, duel_helpers.c:3503). Counts face-down monsters too.*
- **Differs from print:**
  - Timing is not confirmed (same path as Solar Flare). I could not prove it fires at Standby rather than End Phase.
- **Suggestion:** During your Standby Phase, gain 400 LP for each monster you control.
  - New text: “During your Standby Phase: Gain 400 LP for each monster you control.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP_PER_COUNT (NOT IN VOCABULARY)(who=SELF, amount_per_card=400, count_who=SELF, count_zone=MONSTERS)` — missing: LP change per counted card. SK_STAGE_PER_COUNT is the nearest step, but it only gives temp stages to the owning card.
  - Why: A single Standby gain, and the trigger matches the skeleton's own-turn ON_STANDBY guard.
  - Notes: The printed timing matches ON_STANDBY (owner face-up on the turn duelist's side). The research could not confirm timing in play. Face-down monsters count, as in the current code (duel_helpers.c:2164).

### 869 — Ebon Magician Curran

`EBON_MAGICIAN_CURRAN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Turn start] Through the turn-effect scan on its controller's turn, the opponent takes 300 LP for each non-empty monster zone on their side. — *Face-up on the active duelist's monster row (Duel_ShouldActivateTurnEffect). Counts face-down opposing monsters too.*
- **Differs from print:**
  - Timing is not confirmed (same path as Solar Flare and Pikeru).
- **Suggestion:** During your Standby Phase, inflict 300 damage to your opponent for each monster they control.
  - New text: “During your Standby Phase: Inflict 300 damage to your opponent for each monster they control.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP_PER_COUNT (NOT IN VOCABULARY)(who=OPP, amount_per_card=-300, count_who=OPP, count_zone=MONSTERS)` — missing: LP change per counted card (same gap as White Magician Pikeru).
  - Why: A single Standby damage effect, and the trigger matches the skeleton's own-turn ON_STANDBY guard.
  - Notes: Current code counts non-empty opponent monster zones, face-down included (duel_helpers.c:2164). Timing not confirmed in play, as with Pikeru.

### 870 — Weather Report

`WEATHER_REPORT` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] From the Effect menu on its controller's own turn, destroys every Swords of Revealing Light in the opponent's backrow, face-up or face-down. — *Weather Report must be on the active duelist's monster row (weather_report.c:34-40). At least one Swords of Revealing Light in the opponent's backrow (checked by card id only).*
- **Differs from print:**
  - Not a flip effect. It is a manual monster effect from the Effect menu (monster_effect_hooks.c:1018, 1471).
  - The second clause (Battle Phase twice when Swords is destroyed) is NOT implemented. No extra-battle-phase code references Weather Report.
  - Printed 'face-up' Swords: the code destroys face-down Swords too (weather_report.c:19-32 checks only the card id).
  - Cannot be activated during the opponent's turn, which the printed text allows.
- **Suggestion:** Destroy all of your opponent's face-up Swords of Revealing Light.
  - New text: “Monster Effect: Destroy all face-up Swords of Revealing Light your opponent controls.”
  - Skeleton: **IGNITION** → `DESTROY(who=OPP, zone=SPELL_TRAP, count=ALL, pick=False, {card_id=SWORDS_OF_REVEALING_LIGHT, face_up_only})` — v1
  - Dropped: Battle Phase twice this turn (or next turn if activated on the opponent's turn) after a Swords of Revealing Light is destroyed (not implemented; needs an extra-Battle-Phase step, not in the vocabulary).
  - Spin-off: An extra Battle Phase could go to a Swords-themed card once a Battle Phase step exists.
  - Why: The Effect-menu destruction is the clause that works today and fits IGNITION.
  - Notes: The printed FLIP trigger is not implemented (ON_FLIP missing), so the current manual Effect-menu command is kept as IGNITION. IGNITION is once per turn built in (always OPT), but the printed text has no limit and neither does the current code. The current code also destroys face-down Swords; the new filter follows the printed face-up wording.

### 871 — Warrior of Zera

`WARRIOR_OF_ZERA` · Normal Monster · **No effect (stat card)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - No effect of its own. Its only code role is as the cost for Special Summoning Mazera Deville from hand while Pandemonium is on the field: a face-up Warrior of Zera on the active monster row is sent to the graveyard (mazera_deville.c:28-40, 135-186).
- **Suggestion:** No effect: vanilla Normal Monster.
  - New text: “No card effect.”
  - Skeleton: — — v1
  - Why: The printed text is flavour only; the card has no effect of its own.
  - Notes: Mazera Deville (activated_effects/mazera_deville.c:28-186) sends a face-up Warrior of Zera to the GY as its Special Summon cost. That cost belongs to Mazera's file and is not this card's effect.

### 872 — Time Seal

`TIME_SEAL` · Normal Trap · **Already one effect**

- **In-game now (1):**
  1. [Turn start] Fires automatically at the start of the opponent's turn if face-down in its owner's backrow. The turn player's Draw Phase is skipped for that turn, and the trap is destroyed. — *Automatic. Only the first face-down Time Seal found is used.*
- **Suggestion:** Skip the opponent's Draw Phase of their next turn.
  - New text: “During your opponent's Standby Phase, if this card is face-down: Skip their Draw Phase.”
  - Skeleton: **ON_STANDBY** → `SKIP_DRAW_PHASE (NOT IN VOCABULARY)(who=OPP)` — missing: No skip-phase step (SKIP_DRAW_PHASE would be new). Plus the face-down trap at the start of the opponent's turn (see Jar of Greed).
  - Why: A single effect: the draw skip is the card's only effect and matches the popup.
  - Notes: Current code: the first face-down Time Seal sets a skip flag that the turn-start draw step consumes (duel_main_hooks.c:372-373). The trap is destroyed on use, which ON_STANDBY does not do by itself.

### 873 — Thousand Energy

`THOUSAND_ENERGY` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Gives every Level 2-or-lower monster on your monster row +2 permanent stages (1 stage is about 500 ATK per the aqua_jet.c comment) and marks those zones for destruction. Thousand Energy goes to the graveyard. — *Qualifies by Level only (<= 2). No Normal-type, face-up or Token filter.*
  2. [End Phase] At the End Phase, the marked monsters still in those zones are destroyed.
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - 'Normal Monsters (except Tokens)' is not enforced. Any monster with Level 2 or lower qualifies, including Effect monsters, Tokens and Level 0-1 monsters (thousand_energy.c:15-25).
  - '+1000 ATK and DEF' is coded as 2 permanent stages. The 500-per-stage conversion comes from the aqua_jet.c:9 comment; the DEF change was not verified.
- **Suggestion:** Give all face-up Level 2 monsters you control +1000 ATK and DEF until the End Phase.
  - New text: “Increase the original ATK and DEF of all face-up Level 2 Normal Monsters on your side by 1000 until the End Phase.”
  - Skeleton: **ACTIVATE** → `STAGE(who=SELF, mode=TEMP, count=ALL, amount=2, pick=False, {card_kind=MONSTER, level_max=2, face_up_only})` — missing: Duration 'until the End Phase': SK_STAGE has a TEMP mode, but the vocabulary lists no until-end-of-turn and the clear timing is unverified. Also no Normal-monster or non-token filter key.
  - Dropped: Destroy all Level 2 Normal Monsters on your side during the End Phase (a delayed destruction; the vocabulary has no delayed effects, and ON_END_PHASE needs the owner face-up on a field row).
  - Why: The +1000 is the card's main effect; the End Phase destruction is the drawback, which the skeleton cannot schedule.
  - Notes: Current code gives permanent stages (aqua_jet.c:9 comment: 1 stage = 500) and destroys the marked monsters at End Phase (thousand_energy.c:40). 1000 is exactly 2 stages, no rounding. Any monster of Level 2 or lower qualifies today, with no Normal filter. If the buff is kept as TEMP and clears at End Phase, the duration is the only remaining gap.

### 874 — The Dark Door

`THE_DARK_DOOR` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While a The Dark Door is in either player's backrow (Imperial Order not negating), the active duelist can make only one attack per turn. After an attack resolves, a flag blocks further attack declarations until the turn is set up again. — *The flag gTheDarkDoorTurnAttackUsed is set after the attack (code_8043EF4_hooks.c:1912, 2118) and reset at turn setup (code_803F02C_hooks.c:741). It also blocks AI attack choice (ai_decision_core.c:409).*
- **Differs from print:**
  - Printed 'each Battle Phase' is coded as one attack per turn (flag reset at turn setup). Same result in a normal one-Battle-Phase turn; differs only in a turn with a second Battle Phase (none found in code).
  - IsTheDarkDoorActiveOnField (the_dark_door.c:16-31) matches any Dark Door card id in either backrow without checking isFaceUp.
- **Suggestion:** Only 1 monster can attack during each Battle Phase.
  - New text: “Only 1 monster can attack during each Battle Phase.”
  - Skeleton: **PERMANENT** → `LIMIT_ATTACKS_PER_BATTLE_PHASE (NOT IN VOCABULARY)(who=BOTH, count=1)` — missing: A field-wide attack limit for both duelists. RULE flags apply only to the card that carries them, and no flag limits attacks per Battle Phase.
  - Why: A single effect: the attack limit is the whole card.
  - Notes: Current code uses a turn flag (gTheDarkDoorTurnAttackUsed, code_8043EF4_hooks.c:1912, 2118) and the AI respects it (ai_decision_core.c:409). IsTheDarkDoorActiveOnField matches any Dark Door card id in either backrow without checking face-up. The Dark Door blocks Hayabusa Knight's extra attack, so the two cards need a precedence rule.

### 875 — Swift Gaia The Fierce Knight

`SWIFT_GAIA_THE_FIERCE_KNIGHT` · Effect Monster · **No effect (stat card)**

- **Summon procedure:** Normal Summon without Tributes when it is the only card in the active duelist's hand (tribute_hooks.c:65-69; used in GetBaseRequiredTributes at tribute_hooks.c:111 and GetNumRequiredTributesForHandSlot at tribute_hooks.c:169).
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - None found. The zero-tribute check uses the same hand count as the printed text (CountActiveDuelistHandCards() == 1, tribute_hooks.c:52-69, which counts the card itself).
- **Suggestion:** None. The only printed text is a zero-Tribute Normal Summon, which is a summon procedure.
  - New text: “If this is the only card in your hand, you can Normal Summon it without Tributing.”
  - Skeleton: — — v1
  - Why: Plain Level 7 beatstick with no effect. The summon procedure is kept.
  - Notes: Procedure is implemented in tribute_hooks.c:52-69 (counts the card itself) and is already correct per research. No change needed.

### 876 — Self-Destruct Button

`SELF_DESTRUCT_BUTTON` · Normal Trap · **Already one effect**

- **In-game now (1):**
  1. [Turn start] Fires automatically at the start of the opponent's turn if face-down in its owner's backrow and the owner's LP is at least 7000 below the turn player's LP. The trap is destroyed, then the turn player's LP is reduced to 0, then the owner's LP is reduced to 0. — *Checked once before the loop: owner LP < turn-player LP and the difference >= 7000 (self_destruct_button.c:7-24; include/self_destruct_button.h:6). The owner has no choice; it fires whenever the condition holds.*
- **Suggestion:** If your LP are 7000 or more lower than your opponent's, both players' LP become 0.
  - New text: “Activate only if your LP are 7000 or more lower than your opponent's. Both players' LP become 0.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=OPP, amount=SET_TO_ZERO (NOT IN VOCABULARY))` → `CHANGE_LP(who=SELF, amount=SET_TO_ZERO (NOT IN VOCABULARY))` — missing: Activation condition (LP gap of 7000 or more). No set-to-zero LP amount (CHANGE_LP takes a delta). Plus the face-down trap at the start of the opponent's turn (see Jar of Greed).
  - Why: A single effect; the LP reset is the card's identity.
  - Notes: Current order: the turn player (OPP) goes to 0 first, then the owner (self_destruct_button.c:7-51). The condition is checked once before the loop. The trap is destroyed on use, which ON_STANDBY does not do by itself.

### 877 — Skull Invitation

`SKULL_INVITATION` · Continuous Trap · **Split (3 → 1)**

- **In-game now (3):**
  1. [Other] While face-up, every card cleared from a field zone makes that card's owner take 300 LP, once per card (two cards leaving = two 300 hits). Copies that go to or from a hand slot are exempt. — *Skull Invitation must be face-up on either side's backrow; skipped when gHideEffectText (AI simulation) or when a copy is hand-to-field or field-to-hand.*
  2. [Activate] Activated from the backrow (manual activation or Executor Makyura from hand) it becomes a face-up continuous zone and shows its text. — *Dispatched through the spell effect table; Executor Makyura may activate it from hand.*
  3. [Turn start] A face-down Skull Invitation in the trap owner's backrow flips face-up automatically at the start of the opponent's turn. — *Only face-down copies in the trap owner's backrow (gTurnZones[INACTIVE_DUELIST_BACKROW]); no player choice.*
  - Note: Implemented as a skeleton entry (TRAP_ON_CARD_SENT_TO_GY).
- **Differs from print:**
  - Printed text says 'leaves the field'; the code fires on any ClearZone of a zone that GetDuelistForZone maps to a duelist, and that mapping includes hand slots (duel fixed rows run up to PLAYER_HAND). So a hand card cleared to the GY or Deck (e.g. The Forceful Sentry's ReturnHandCardToDeck, spell_effects/the_forceful_sentry.c:48, or Mefist's random discard) appears to also cost 300 LP. Only copy paths are suppressed. Not verified in-game.
  - Damage is dealt per ClearZone call, so a mass send deals 300 per card.
- **Suggestion:** Each card that leaves a field zone (not to the hand) makes its owner take 300 LP damage.
  - New text: “Each time a card leaves the field and is not returned to the hand, its owner takes 300 damage.”
  - Skeleton: **ON_ANY_CARD_LEAVES_FIELD** → `CHANGE_LP(who=OWNER_OF_LEAVING_CARD, amount=-300)` — missing: No field-wide trigger in v1 (triggers only fire for the card itself). Needs a trigger that fires once per card cleared from a field zone (not to hand), and CHANGE_LP with who=OWNER_OF_LEAVING_CARD. The proposed trigger name is not implemented.
  - Dropped: ACTIVATE set-to-face-up path (generic continuous-trap mechanic, not printed text); ON_STANDBY auto-flip of a face-down copy (generic continuous-trap mechanic, not printed text)
  - Why: The leave-field damage is the printed text and the card's identity. The set and flip steps are the shared continuous-trap mechanic, not a card effect.
  - Notes: Research says the hook also fires for clears from hand to GY or Deck (for example The Forceful Sentry, Mefist's random discard), which the printed text ('leaves the field') does not cover. Not verified in-game. Designer should decide whether hand-cleared cards count.

### 878 — Nightmare Horse

`NIGHTMARE_HORSE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Nightmare Horse may attack the opponent's LP directly even when the opponent controls monsters. — *Only the attack-target check; no other condition.*
- **Suggestion:** Can attack the opponent's Life Points directly even when the opponent controls monsters.
  - New text: “This card can attack your opponent's Life Points directly, even if they control monsters.”
  - Skeleton: **RULE** flags: `DIRECT_ATTACK` — v1
  - Why: Only effect. A passive rule flag is exactly what the printed text describes.
  - Notes: The RULE trigger now exists (effect-data-system.md#rule-flags). Judged against the v1 vocabulary as instructed. The general direct-attack rule also allows attacks when the opponent has no monsters.

### 879 — Vampire Baby

`VAMPIRE_BABY` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] If Vampire Baby, still alive after the battle, destroys a monster by battle and that monster is in its owner's Graveyard slot, that monster is Special Summoned to Vampire Baby's controller's field (mandatory, no prompt) when a monster zone is free. — *Vampire Baby must not be in the GY from that battle; the destroyed card must be a monster and still the top card in the GY slot; needs a free monster zone on the controller's side.*
- **Differs from print:**
  - Printed: at the END of the Battle Phase, 'this turn', and optional ('You can'). Code: resolves right after that battle's post-battle cleanup (call sites code_8043EF4_hooks.c:1962/2171, code_8041C94_hooks.c:361, call_of_the_haunted_hooks.c:463, draining_shield_hooks.c:250). No End-of-Battle-Phase timing and no 'this turn' check; no prompt, so the summon is mandatory.
  - Summons any monster type from the GY slot (including Extra Deck-type monsters) with no extra restriction.
- **Suggestion:** If this card destroys a monster by battle and that monster is in the Graveyard, Special Summon it to your field.
  - New text: “If this card destroys a monster by battle and sends it to the Graveyard: Special Summon that monster to your field.”
  - Skeleton: **ON_DESTROYS_MONSTER_BY_BATTLE** → `SPECIAL_SUMMON(from=GRAVEYARD, target=DESTROYED_MONSTER, count=1)` — missing: No trigger for 'this card destroys a monster by battle' in v1 (ON_BATTLE_DESTROYED is the reverse case). SPECIAL_SUMMON must target the monster just destroyed, not the first match in the Graveyard.
  - Why: Only effect. The summon of the monster it just destroyed is the card's identity.
  - Notes: Printed text: at the End of the Battle Phase, optional ('You can'), 'this turn'. Code: runs right after the battle's cleanup, and is mandatory with no prompt. Code summons any monster type from the GY slot. The opponent's copy works the same way.

### 880 — The Forceful Sentry

`THE_FORCEFUL_SENTRY` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] The spell destroys itself, then returns one card from the opponent's hand to the top of that deck position and shuffles the deck. If the player activates it, the player picks the card; if the AI activates it, a random card from the player's hand is returned. — *Activation gate: opponent must have at least one card in hand (CanActivateTheForcefulSentry, spell_activation_gates.c:242). Returned card is shuffled into the undrawn part of the deck (ShuffleDeckRange, 200 random swaps).*
- **Differs from print:**
  - When the AI activates it the card is random, not chosen by the AI (ResolveForInactivePlayer, the_forceful_sentry.c:69-78).
  - The card is destroyed at the start of effect resolution (the_forceful_sentry.c:82), before the hand pick.
  - Whether the opponent's hand is shown to the player as a look-at step was not verified.
- **Suggestion:** Return 1 card from the opponent's hand to their Deck, then shuffle the Deck.
  - New text: “Look at your opponent's hand. Return 1 card from it to their Deck, then shuffle the Deck.”
  - Skeleton: **ACTIVATE** → `RETURN_HAND_TO_DECK(who=OPP, count=1, pick=True)` — missing: No hand-to-Deck action in v1. RETURN_TO_HAND goes to the hand. Needs RETURN_HAND_TO_DECK (who=OPP, pick, then shuffle). The proposed action name is not implemented.
  - Why: Only effect, and it is the card's whole identity.
  - Notes: card_kind is 'Spell (subtype unknown)' in the research (spellEffect=2 maps to SPELL_TYPE_INVALID). Designer should confirm the spell subtype. The AI picks a random card from the hand instead of choosing (research). Activation gate: the opponent needs at least 1 card in hand (CanActivateTheForcefulSentry).

### 881 — Terrorking Salmon

`TERRORKING_SALMON` · Normal Monster · **No effect (stat card)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - No source file, manifest row, sEffectsExtra row or hook references TERRORKING_SALMON (only generated tables and CARD_PROGRESS.md). Plain 2400/1000 Level 5 Water Fish with flavor text only.
- **Suggestion:** None. Plain Normal Monster with no card effect.
  - New text: “This Normal Monster has no card effect.”
  - Skeleton: — — v1
  - Why: Printed text is flavour only. It is a plain beatstick with no effect to build.
  - Notes: Research found no source file, manifest row, sEffectsExtra row or hook for this card. Its Normal Monster stats are unchanged.

### 882 — Sasuke Samurai

`SASUKE_SAMURAI` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Damage calculation] When Sasuke Samurai attacks a face-down monster, that monster is destroyed and sent to the GY instead of the normal ATK/DEF battle; no battle damage is computed for that attack. — *Battle action id 2 (player attacks a defending monster) or id 5 (opponent does); the defender must be face-up FALSE. Attacker must still be Sasuke Samurai.*
- **Differs from print:**
  - Code checks only that the defender is face-down (!isFaceUp). It does not check the Defense Position flag, so it relies on face-down monsters being defending.
  - Printed timing is 'start of the Damage Step'; the code replaces the monster battle action (RunMonsterBattleAction) instead of a damage-step trigger.
- **Suggestion:** When this card attacks a face-down Defense Position monster, destroy that monster instead of a normal battle.
  - New text: “If this card attacks a face-down Defense Position monster: Destroy that monster.”
  - Skeleton: **ON_ATTACK_DECLARED** → `DESTROY(who=OPP, target=ATTACKED_MONSTER, count=1)` — missing: No attack-declared trigger (or damage-step trigger) in v1. DESTROY needs a target of the attacked monster, plus a face-down and Defense Position check.
  - Why: Only effect. The attack-destroy is the card's identity.
  - Notes: Research: code checks only that the defender is face-down, not its Defense Position flag. Printed timing is the start of the Damage Step, but code replaces the battle action. Sasuke Samurai #2 and #3 share this file and are out of scope.

### 883 — Maryokutai

`MARYOKUTAI` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] When a Spell Card is activated while a face-up Maryokutai is on the non-turn side's monster row, Maryokutai and the activated Spell are destroyed and the activation is negated (its effect does not resolve). — *Maryokutai must be face-up in INACTIVE_DUELIST_MONSTER_ROW (turn-relative). Activated card must be in TYPE_GROUP_SPELL. Disabled while Skill Drain is on the field. No Tribute; the monster destroys itself.*
- **Differs from print:**
  - Printed: 'during your opponent's turn' and Tribute. Code: no turn check and no Tribute; it destroys the monster (Duel_DestroyZone) and the spell zone (controller ACTIVE_DUELIST).
  - Code checks only the turn-relative monster row, not the activator. Whether the Maryokutai controller's own spell activation on the opponent's turn can trigger it was not verified.
  - Printed says 'You can' (optional); code has no prompt, so it is automatic.
- **Suggestion:** When the opponent activates a Spell, negate it (destroying it) and destroy this card.
  - New text: “During your opponent's turn, when they activate a Spell Card: Negate it, destroy it, and destroy this card.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=False, {card_id=GUARDIAN_ANGEL_JOAN, face_up_only})` — v1
  - Why: Only effect. ON_OPP_ACTIVATE with NEGATE is implemented and sees Spell activations, which is what this card needs.
  - Notes: Printed 'Tribute this card' is treated as the self-destroy step, which is what the code does today (no Tribute happens). ON_OPP_ACTIVATE is once per turn in v1. This is harmless because the monster destroys itself on first use. Code has no turn check; the monster row check is turn-relative. Research says it is disabled while Skill Drain is on the field.

### 884 — Mermaid Knight

`MERMAID_KNIGHT` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While Umi is on the field, after Mermaid Knight attacks (any target, including direct), its attack lock is cleared so it can attack a second time that turn. *(once per turn)* — *gDuel.field must be FIELD_UMI; The Dark Door must not be active (not in printed text); effectUsedThisTurn must be FALSE, then it is set TRUE.*
- **Differs from print:**
  - The Dark Door (not in the printed text) disables the second attack.
  - Once per turn (effectUsedThisTurn, reset at turn start in code_803F02C_hooks.c:1014). Printed says per Battle Phase, which is equivalent here.
- **Suggestion:** While Umi is on the field, this card can attack twice in the same Battle Phase.
  - New text: “While Umi is face-up on the field, this card can attack twice during the same Battle Phase.”
  - Skeleton: **RULE** flags: `EXTRA_ATTACK` — missing: RULE flags are unconditional in v1. Needs the RULE trigger to apply only while the field spell Umi is active.
  - Why: Only effect. The extra attack is the card's identity and is a RULE flag once the Umi condition exists.
  - Notes: Research: The Dark Door (not in the printed text) blocks the second attack. The once-per-turn flag (effectUsedThisTurn) is shared with other extra-attack passives. The printed 'per Battle Phase' is equivalent in practice.

### 885 — Mefist The Infernal General

`MEFIST_THE_INFERNAL_GENERAL` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] When Mefist attacks a Defense Position monster (battle action 2 or 5) and destroys it with ATK greater than DEF, the defender's controller takes (ATK minus DEF) LP damage after the battle. — *No damage if ATK <= DEF; applied only when the defender goes to the GY (FLAG_GRAVEYARD_*).*
  2. [Other] If Mefist inflicts any battle damage on the opponent (including piercing or direct), the damaged player discards 1 random card from hand to the GY. Nothing happens if that hand is empty. — *Damage must be positive (LP drop vs initial LP); applied via ClearZoneAndSendMonToGraveyard.*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Piercing is applied only through battle action ids 2 and 5 (attacks on defending monsters). Not applied to direct attacks.
  - The discard is random and triggers for the damaged player whether it is the player or the AI, but only when the hand is not empty.
- **Suggestion:** If this card attacks a Defense Position monster, it inflicts piercing battle damage.
  - New text: “If this card attacks a Defense Position monster, inflict piercing battle damage.”
  - Skeleton: **RULE** flags: `PIERCING` — v1
  - Dropped: Battle-damage effect: if this card inflicts battle damage, the damaged player discards 1 random card. Needs a battle-damage trigger (not in v1); the random DISCARD step itself exists.
  - Spin-off: Random discard on battle damage, for a future Fiend once a battle-damage trigger exists.
  - Why: Piercing is a RULE flag, expressible in v1, and already works. The discard needs a battle-damage trigger that v1 lacks.
  - Notes: Research: the piercing LP loss is ATK minus DEF on the destroyed Defense Position monster, which is what PIERCING does. It applies only to attacks on defending monsters, not direct attacks. The RULE trigger now exists (effect-data-system.md#rule-flags).

### 886 — Guardian Angel Joan

`GUARDIAN_ANGEL_JOAN` · Effect Monster · **Already one effect**

- **Summon procedure:** Tribute Summon: normally 2 tributes (level 8). While Divine Sanctuary is the active field spell, Fairy-type monsters at level 7+ need 1 tribute (divine_sanctuary.c:33-50, wired at tribute_hooks.c:143 and 200).
- **In-game now (1):**
  1. [Battle destruction] When Guardian Angel Joan destroys a monster by battle and that monster goes to the GY, its controller gains LP equal to the destroyed monster's base ATK from card data (original ATK). — *Only when Joan is the one destroying (not when Joan is destroyed); a base ATK of 0 gains nothing; not during AI simulation (gHideEffectText).*
- **Differs from print:**
  - Uses base card-data ATK, not the current in-field ATK, which matches the printed 'original ATK'.
- **Suggestion:** When this card destroys a monster by battle and it goes to the Graveyard, gain LP equal to that monster's original ATK.
  - New text: “When this card destroys a monster by battle and sends it to the Graveyard: Gain LP equal to that monster's original ATK.”
  - Skeleton: **ON_DESTROYS_MONSTER_BY_BATTLE** → `CHANGE_LP(who=SELF, amount=ORIGINAL_ATK_OF_DESTROYED_MONSTER)` — missing: No trigger for 'this card destroys a monster by battle' in v1. CHANGE_LP amount must be the destroyed monster's original ATK (a dynamic value; v1 amounts are fixed).
  - Why: Only effect. The LP gain on a battle kill is the card's identity.
  - Notes: Summon procedure (keep, somewhat complicated): normal Tribute Summon of 2 tributes (Level 8). While Divine Sanctuary is the active field spell, Fairy-type monsters at Level 7+ need 1 tribute (divine_sanctuary.c:33-50, hooked at tribute_hooks.c:143 and 200). That is a shared tribute rule tied to another card, so it is not part of this card's effect. Code uses base card-data ATK, which matches the printed 'original ATK'.

### 887 — Peten The Dark Clown

`PETEN_THE_DARK_CLOWN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [When destroyed] When Peten is sent from the field to its owner's Graveyard and is the top card of that GY slot, it is removed from the GY and one Peten is Special Summoned to the owner's monster zone: from hand if one is there, otherwise from the Deck. Mandatory, no prompt. — *A free monster zone on that side; the send must come from the field (gGraveyardSendWasFromField); the trigger waits until battle resolution (CardDefersGraveyardEffectUntilBattleFinish).*
- **Differs from print:**
  - Printed: 'You can banish' (optional). Code: removes the card from the GY slot (GetGraveCardAndClearGrave); no banish call is visible, and there is no optional prompt.
  - Printed: 'sent to your Graveyard' (any way). Code only triggers when it was sent from the field, not from hand.
  - Hand is preferred over Deck. The Deck is used only when no Peten is in hand.
- **Suggestion:** When this card is sent from the field to the Graveyard, banish it from the Graveyard and Special Summon 1 Peten from your hand or Deck.
  - New text: “When this card is sent from the field to your Graveyard: Banish it, then Special Summon 1 Peten from your hand or Deck.”
  - Skeleton: **ON_DESTROYED** → `BANISH(who=SELF, zone=GRAVEYARD, count=1, pick=False, {card_id=GILASAURUS})` → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=GILASAURUS})` — missing: SPECIAL_SUMMON takes one zone per step. The printed 'from your hand or Deck' needs a 'hand, otherwise Deck' rule. A second DECK step would also summon a second Peten when the hand copy was used, and v1 has no 'only if the previous step did nothing' condition.
  - Why: Only effect. ON_DESTROYED is implemented, and the Graveyard-to-field summon is the card's identity.
  - Notes: Printed text is optional ('You can banish'). Code is mandatory, with no prompt, and removes the card from the GY slot directly with no banish call. Hand is preferred over Deck. Research: the code only triggers when the card is sent from the field, not from hand, and the trigger waits for battle to resolve. The new text states 'from the field' to match the code; the printed text is looser.

### 888 — Limiter Removal

`LIMITER_REMOVAL` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Sends the spell to the graveyard, then doubles the current ATK of every face-up Machine-type monster the activator controls at that moment (adds each monster's final ATK as an ATK delta). The affected monsters are marked for destruction. — *No cost. Only monsters on the activator's own monster row at activation time, and only if their final ATK is > 0. Monsters summoned later are not affected.*
  2. [End Phase] The Machine monsters marked by effect 1 are destroyed during the end-of-turn cleanup. — *Mask-based (gLimiterRemovalDestroyMask). Only the zones marked when the spell resolved are destroyed.*
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - None found. ATK doubling and end-of-turn destruction match the printed text. The doubling is done as an additive ATK delta (Riryoku mechanism), not as a dedicated 'until end of turn' flag.
- **Suggestion:** Double the ATK of all face-up Machine monsters you control; they are destroyed at the end of this turn.
  - New text: “Double the ATK of all face-up Machine monsters you control. They are destroyed at the end of this turn.”
  - Skeleton: **ACTIVATE** → `DOUBLE_ATK(who=SELF, count=ALL, {card_kind=MONSTER, type=MACHINE, face_up_only})` → `DESTROY(who=SELF, zone=MONSTERS, count=ALL, timing=END_OF_TURN (delayed, NOT IN v1), {card_kind=MONSTER, type=MACHINE})` — missing: A DOUBLE_ATK action (STAGE adds fixed 500s and cannot double), and a delayed end-of-turn destroy (delayed effects are not in v1).
  - Why: Doubling is the signature. The end-of-turn destruction is the printed drawback in the same sentence, so it is kept with the doubling as one effect.
  - Notes: Research counts 2 in-game effects (double, then end-phase destroy). Treated as one printed sentence, so KEEP rather than SPLIT (judgement call: dropping the drawback would make the card much stronger). Doubling is an additive ATK delta in-game (Riryoku mechanism). End-of-turn destruction is set in more than one place (turn_effect_hooks.c:486, code_803F02C_hooks.c:579/687).

### 889 — Just Deserts

`JUST_DESERTS` · Continuous Trap · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At the start of the opponent's turn, a face-down Just Deserts in the trap owner's backrow flips face-up and the turn player takes 500 LP damage per monster that player controls (no prompt; 0 monsters = no damage, but still flips). — *Only face-down copies in the trap owner's backrow; no cost.*
  - Note: The trap goes to the Graveyard on activation (continuous-trap preamble), but its damage still resolves once.
- **Suggestion:** Inflict 500 damage to the opponent for each monster they control.
  - New text: “Inflict 500 damage to your opponent's Life Points for each monster they control.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP_PER_COUNT(who=OPP, amount_per_count=-500, count_who=OPP, count_zone=FIELD, {card_kind=MONSTER})` — missing: CHANGE_LP_PER_COUNT is not implemented (the same idea as STAGE_PER_COUNT, but for LP). A fixed-amount CHANGE_LP would be expressible, but it changes the card.
  - Dropped: ON_STANDBY flip and damage at the opponent's turn start. Blocked: the research path calls Duel_ActivateContinuousTrapPreamble (just_deserts.c:27), which destroys the zone first. Per the brief's rule this does not work in-game.
  - Why: The printed damage is the effect. The research version never works in-game, so the trigger moves to ACTIVATE (a trap's normal window).
  - Notes: Preamble (duel_helpers.c:3471) runs Duel_DestroyZone on the card before the effect. After that it still applies the damage (the preamble returns early only if the duel ends), so the in-game result should be checked. Listed as Continuous Trap. ACTIVATE on a trap auto-adds DESTROY_SELF, so this becomes one-shot. For a face-up card, use ON_STANDBY and confirm the skeleton does not auto-destroy. Orchestrator correction: the continuous-trap preamble sends the trap to the GY first, but the LP effect still resolves once (duel_helpers.c Duel_ActivateContinuousTrapPreamble returns OK and the caller applies the effect), so the effect works as a one-shot. Verdict KEEP.

### 890 — Gilasaurus

`GILASAURUS` · Effect Monster · **Already one effect**

- **Summon procedure:** Special Summon from hand: place Gilasaurus from the active duelist's hand onto an empty monster zone (no cost; needs a free monster zone; permanent_effects/gilasaurus.c:43-57, code_8043EF4_hooks.c:572-575).
- **In-game now (1):**
  1. [On summon] After Gilasaurus is Special Summoned from hand, the opponent's GY slot card is Special Summoned to the opponent's field in face-up Defense Position if it is a monster and the opponent has a free monster zone. Automatic, no choice. — *Only after the hand summon succeeds; uses the opponent's graveyard slot (the top card), not any GY monster.*
- **Differs from print:**
  - Printed: 'your opponent can Special Summon 1 monster from their GY' (optional, opponent's choice). Code: automatic, for the opponent, only from the GY slot card.
- **Suggestion:** After this card is Special Summoned from your hand, the opponent may Special Summon 1 monster from their Graveyard.
  - New text: “If this card is Special Summoned from your hand: Your opponent can Special Summon 1 monster from their Graveyard.”
  - Skeleton: **ON_SUMMON** → `SPECIAL_SUMMON(who=OPP, from=GRAVEYARD, count=1, {card_kind=MONSTER})` — missing: SPECIAL_SUMMON has no who or position in v1. Needs who=OPP (summon to the opponent's field, face-up Defense Position).
  - Why: Only effect. The Graveyard summon is the effect, and the hand summon is its summon procedure, which is kept.
  - Notes: Summon procedure (keep, simple): Special Summon from hand to an empty monster zone with no cost (gilasaurus.c:43-57, code_8043EF4_hooks.c:572-575). Research: code uses the top card of the opponent's Graveyard slot only, with no choice, and is automatic. The step's first-match rule approximates this.

### 891 — Gravity Bind

`GRAVITY_BIND` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] A face-down Gravity Bind in the trap owner's backrow flips face-up in response to a level 4+ monster of the turn player declaring an attack. — *Triggered only by a monster whose level is 4 or higher (gCardInfo.level) declaring an attack; a face-up copy does not flip again.*
  2. [Continuous (rule)] While any face-up Gravity Bind is on either side's backrow, monsters of level 4 or higher cannot declare attacks (both players' monsters). — *Restriction flag DUEL_ATTACK_RESTRICT_GRAVITY_BIND is set when a face-up Gravity Bind is on the field.*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Printed and code match on the level 4+ attack ban (both sides). The attack being blocked after the flip is inferred from the restriction check, not seen in a game run.
- **Suggestion:** Level 4 or higher monsters cannot attack while this card is face-up.
  - New text: “Level 4 or higher monsters cannot attack while this trap is face-up.”
  - Skeleton: **RULE** flags: `CANNOT_ATTACK` — missing: RULE flags apply to THIS card only and are unconditional. Needs a RULE flag applied to other cards matching a filter (level_min 4, both sides) and only while this card is face-up.
  - Dropped: Flip in response to a Level 4 or higher monster declaring an attack. Needs an attack-declared trigger (not in v1), and it is the trap's flip mechanic, not printed text.
  - Why: The printed attack restriction is the card's effect. The response flip needs a trigger v1 lacks.
  - Notes: Research: the restriction is a duel-wide flag (DUEL_ATTACK_RESTRICT_GRAVITY_BIND) covering both players' monsters, and the printed text says the same. The flip is inferred from the restriction check, not seen in a game run.

### 892 — Gift Of The Mystical Elf

`GIFT_OF_THE_MYSTICAL_ELF` · Continuous Trap · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At the start of the opponent's turn, a face-down Gift of the Mystical Elf in the trap owner's backrow flips face-up and the trap owner gains 300 LP for each monster on the field (both sides); 0 monsters = no gain. — *Only face-down copies in the trap owner's backrow; no cost.*
  - Note: The trap goes to the Graveyard on activation (continuous-trap preamble), but its LP gain still resolves once.
- **Suggestion:** Gain 300 LP for each monster on the field.
  - New text: “Increase your Life Points by 300 for each monster on the field.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP_PER_COUNT(who=SELF, amount_per_count=300, count_who=BOTH, count_zone=FIELD, {card_kind=MONSTER})` — missing: CHANGE_LP_PER_COUNT is not implemented (see STAGE_PER_COUNT). A fixed-amount CHANGE_LP would be expressible, but it changes the card.
  - Dropped: ON_STANDBY flip and LP gain at the opponent's turn start. Blocked: the research path calls Duel_ActivateContinuousTrapPreamble (gift_of_the_mystical_elf.c:14), which destroys the zone first. Per the brief's rule this does not work in-game.
  - Why: The printed LP gain is the effect. The research version never works in-game, so the trigger moves to ACTIVATE, the simplest buildable trap window.
  - Notes: Same preamble concern as Just Deserts: the code still applies the LP gain after the destroy, so verify in-game. Research lists this as Continuous Trap; ACTIVATE on a trap auto-adds DESTROY_SELF, so it becomes one-shot. Research counts monsters on both sides, which matches the printed 'on the field'. Orchestrator correction: the continuous-trap preamble sends the trap to the GY first, but the LP effect still resolves once (duel_helpers.c Duel_ActivateContinuousTrapPreamble returns OK and the caller applies the effect), so the effect works as a one-shot. Verdict KEEP.

### 893 — Reckless Greed

`RECKLESS_GREED` · Trap (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At the start of the opponent's turn, a face-down Reckless Greed in its owner's backrow flips face-up and is destroyed (sent to GY) automatically. Its owner draws 2 cards and then skips their next 2 Draw Phases. — *Only a face-down copy in the owner's backrow. Fires automatically; the owner does not choose. The skip counter is decremented once per owner turn.*
- **Differs from print:**
  - Not a player-chosen response: it cannot respond to anything (trapEffect is 0 and there is no ActivateTrapEffect path). It always fires at the opponent's turn start.
  - Royal Decree gating may not hold: duel_main_hooks.c:341-354 skips the opponent-turn-start list (including Reckless Greed at line 351) while Royal Decree is face-up, but ContinuousTraps_TryActivateOnOpponentTurnStart (turn_effect_hooks.c:475 -> continuous_trap_turn_start.c:105) calls it ungated. Not run-verified.
- **Suggestion:** Draw 2 cards, then skip your next 2 Draw Phases.
  - New text: “Draw 2 cards, then skip your next 2 Draw Phases.”
  - Skeleton: **ACTIVATE** → `DRAW(who=SELF, count=2)` → `SKIP_DRAW_PHASE(who=SELF, count=2)` — missing: A SKIP_DRAW_PHASE action (shared with Yata-Garasu).
  - Why: Draw 2 plus the skip is the single printed effect and the one that works in-game.
  - Notes: In-game the trap auto-fires from face-down at the start of the opponent's turn with no player choice. The skeleton uses ACTIVATE to match the printed text; if the designer wants the auto-fire timing, a v1 trigger for opponent turn start is needed. Royal Decree gating does not hold on that path (turn_effect_hooks.c:475).

### 894 — Airknight Parshath

`AIRKNIGHT_PARSHATH` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] When Airknight attacks a Defense Position monster (battle action 2 or 5) and destroys it with ATK greater than DEF, the defender's controller takes (ATK minus DEF) LP damage after the battle. — *No damage if ATK <= DEF; applied only when the defender goes to the GY.*
  2. [Other] After Airknight deals battle damage to the opponent, its controller draws 1 card (only if the hand has an empty slot; the Duel's draw helper is used). — *Attacker is the one who dealt battle damage (player checked first). Not during AI simulation (gHideEffectText). If that duelist's summoning is blocked and it is the active duelist, the hand monster-card lock is applied.*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - If the hand is full the draw is skipped (no deferred draw).
- **Suggestion:** If this card attacks a Defense Position monster, it inflicts piercing battle damage.
  - New text: “If this card attacks a Defense Position monster, inflict piercing battle damage.”
  - Skeleton: **RULE** flags: `PIERCING` — v1
  - Dropped: Battle-damage effect: if this card inflicts battle damage to the opponent, its controller draws 1 card. Needs a battle-damage trigger (not in v1); the DRAW step itself exists.
  - Spin-off: Draw 1 on battle damage, for a future Winged Beast or draw card once a battle-damage trigger exists.
  - Why: Piercing is expressible now as a RULE flag and already works. The draw needs a battle-damage trigger that v1 lacks.
  - Notes: The draw may be the better signature for this card. If the designer adds a battle-damage trigger, swap the kept effect. Research: if the hand is full, the draw is skipped (no deferred draw). Not applied during AI simulation.

### 895 — Amphibious Bugroth MK-3

`AMPHIBIOUS_BUGROTH_MK_3` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While the Umi field spell is active, Amphibious Bugroth MK-3 may attack the opponent's LP directly. — *gDuel.field == FIELD_UMI.*
- **Suggestion:** While the Umi field spell is active, this card can attack the opponent's Life Points directly.
  - New text: “While Umi is face-up on the field, this card can attack your opponent's Life Points directly.”
  - Skeleton: **RULE** flags: `DIRECT_ATTACK` — missing: RULE flags are unconditional in v1. Needs the RULE trigger to apply only while the field spell Umi is active.
  - Why: Only effect. The direct attack is the card's identity and is a RULE flag once the Umi condition exists.
  - Notes: Research: the check is only that the field is Umi (gDuel.field == FIELD_UMI). The RULE trigger now exists (effect-data-system.md#rule-flags).

### 896 — Black Tyranno

`BLACK_TYRANNO` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Black Tyranno may attack the opponent's LP directly if every monster the opponent controls is Defending (Defense Position or face-down), with at least one monster present; the general rule also allows a direct attack when the opponent has no monsters. — *Checks the opponent's monster row (gTurnZones[1]) only; attack popup shown via TryShowBlackTyrannoDirectAttackText.*
- **Differs from print:**
  - Printed says 'the only cards your opponent controls'. Code ignores the opponent's spell/trap zones, so a face-up backrow card does not block the direct attack.
- **Suggestion:** If every monster the opponent controls is in Defense Position (or face-down), this card can attack directly.
  - New text: “If the only cards your opponent controls are Defense Position monsters, this card can attack directly.”
  - Skeleton: **RULE** flags: `DIRECT_ATTACK` — missing: RULE DIRECT_ATTACK is unconditional. Needs a condition: every card the opponent controls is a Defending monster (at least one present).
  - Why: Only effect. The direct attack is the card's identity, and it needs a condition v1 does not have.
  - Notes: Printed text says 'the only cards your opponent controls', so backrow counts. Research: the code ignores the opponent's spell and trap zones, and counts face-down monsters as defending. The new text follows the printed rule, which differs from the code. The general direct-attack rule still allows attacks when the opponent has no monsters.

### 897 — Blasting The Ruins

`BLASTING_THE_RUINS` · Continuous Trap · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At the start of the opponent's turn, if the trap owner's deck holds 10 or fewer cards (deck count minus GetCardsDrawn), a face-down Blasting The Ruins flips face-up and the turn player takes 3000 LP damage. — *Gate is the trap owner's deck size, not the GY size; no cost.*
  - Note: The trap goes to the Graveyard on activation (continuous-trap preamble), but its damage still resolves once.
- **Differs from print:**
  - Printed: 30+ cards in your Graveyard to activate. Code: no Graveyard check; the gate is deck size (10 or fewer), which matches the popup text 'You have 10 or fewer cards in your deck.'
- **Suggestion:** Inflict 3000 damage to the opponent's Life Points.
  - New text: “You can only activate this card if there are 30 or more cards in your Graveyard. Inflict 3000 damage to your opponent's LP.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=OPP, amount=-3000)` — missing: Activation condition (30 or more cards in your Graveyard). v1 has no conditions, so without it this is an unconditional 3000 damage.
  - Dropped: ON_STANDBY flip and 3000 damage at the opponent's turn start, with a deck-size gate. Blocked: the research path calls Duel_ActivateContinuousTrapPreamble (blasting_the_ruins.c:27), which destroys the zone first. Per the brief's rule this does not work in-game.
  - Why: The printed 3000 damage is the effect. The research version never works in-game, so the trigger moves to ACTIVATE.
  - Notes: Research gate is 'deck of 10 or fewer' (GetCardsDrawn), not the printed 30 or more cards in the Graveyard. The new text follows the printed text. Same preamble concern as Just Deserts: the code still applies the damage after the destroy, so verify in-game. Listed as Continuous Trap; ACTIVATE makes it one-shot. Orchestrator correction: the continuous-trap preamble sends the trap to the GY first, but the LP effect still resolves once (duel_helpers.c Duel_ActivateContinuousTrapPreamble returns OK and the caller applies the effect), so the effect works as a one-shot. Verdict KEEP.

### 898 — Curse Of Darkness

`CURSE_OF_DARKNESS` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] While any face-up Curse of Darkness is on either side's backrow, each Spell Card activation makes the turn player (ACTIVE_DUELIST) take 1000 LP damage, applied before the spell's own effect runs. — *Skipped when gHideEffectText is set or the duel is over; Maryokutai and other early-return counters skip it.*
  2. [Turn start] At the start of the opponent's turn, every face-down Curse of Darkness in the trap owner's backrow flips face-up (no damage on the flip itself). — *Only face-down copies in the trap owner's backrow.*
  - Note: Implemented as a skeleton entry (TRAP_ON_ANY_SPELL).
- **Differs from print:**
  - Printed: 'immediately after it resolves' and damage to 'the player that activated it'. Code: damage is applied at spell_effect_hooks.c:199, before the effect dispatch at lines 251-261, and goes to ACTIVE_DUELIST (turn player), which may differ from the activator (e.g. a quick Spell activated by the non-turn player). Not verified in-game.
- **Suggestion:** Each time a Spell Card is activated, the player who activated it takes 1000 damage after it resolves.
  - New text: “Each time a Spell Card is activated, the player who activated it takes 1000 damage immediately after it resolves.”
  - Skeleton: **ON_ANY_SPELL_ACTIVATE** → `CHANGE_LP(who=ACTIVATOR, amount=-1000)` — missing: ON_OPP_ACTIVATE in v1 is opponent-only and once per turn. Needs ON_ANY_SPELL_ACTIVATE (both players, no cap, fires after resolution) and CHANGE_LP with who=ACTIVATOR.
  - Dropped: ON_STANDBY auto-flip of a face-down copy (generic continuous-trap mechanic, not printed text)
  - Why: The damage on every Spell activation is the printed effect. The flip is the shared trap mechanic.
  - Notes: Research: damage goes to the turn player (ACTIVE_DUELIST) before the spell's effect runs (spell_effect_hooks.c:199). The printed text says the activator, after resolution, and the new text follows the printed text. Not verified in-game. Copies on either side count.

### 899 — Coffin Seller

`COFFIN_SELLER` · Continuous Trap · **Already one effect**

- **In-game now (1):**
  1. [Other] While a Coffin Seller is set or face-up in one side's backrow, each monster that leaves a monster zone on the OTHER side (any leave, not only to the GY) makes that monster's owner take 300 damage. The seller flips face-up and stays on the field, so it can trigger again. — *Triggers on every monster-zone clear (ClearZone) on the side without the seller. Each monster slot counts once per leave batch. Skipped if Imperial Order negates it or while effect text is hidden. The 300 damage is queued and applied after the leave resolves.*
- **Differs from print:**
  - Printed text says 'sent to your opponent's GY'. Code fires on any monster-zone clear (banish, return to hand, etc.), not only GY sends.
  - Code is symmetric: a Coffin Seller set on either side hurts the monster owner on the other side, which matches the printed wording only from the seller's controller's point of view.
- **Suggestion:** Each time a monster is sent to your opponent's Graveyard, inflict 300 damage to your opponent.
  - New text: “Each time a monster is sent to your opponent's Graveyard: Inflict 300 damage to your opponent.”
  - Skeleton: **ON_MONSTER_SENT_TO_OPP_GY** → `CHANGE_LP(who=OPP, amount=-300)` — missing: Field-wide trigger for a monster sent to a Graveyard, firing once per monster (not in v1). The proposed trigger name is not implemented.
  - Why: Only effect. The 300 per monster is the card's identity.
  - Notes: Research: the code fires on every monster-zone clear (banish and return to hand too), not only Graveyard sends. The new text uses the printed Graveyard-only wording, so the designer should confirm. Research marks card_kind 'Continuous Trap' as inferred.

### 900 — Card Destruction

`CARD_DESTRUCTION` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Counts both hands, sends the Card Destruction to the GY, sends every card in both hands to the GY, then the activator draws as many cards as the activator discarded and the opponent draws as many as they discarded. — *No cost and no activation condition. Draw counts are taken before the discards.*
- **Differs from print:**
  - None found. This matches the printed text.
- **Suggestion:** Both players discard their hands, then each draws as many cards as they discarded.
  - New text: “Both players discard their hands, then draw that many cards.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=BOTH, count=ALL)` → `DRAW(who=BOTH, count=SAME_AS_DISCARDED (dynamic, NOT IN v1))` — missing: DRAW count equal to the cards that the same player just discarded (dynamic per-player count). Hand counts are taken before the discard in-game.
  - Why: The single printed effect, and it already works in-game.
  - Notes: No trap-response wrapper in the file (card_destruction.c:6-22), so negation depends on the generic activation check (duel_helpers.c:3368).

### 901 — Dark Room Of Nightmare

`DARK_ROOM_OF_NIGHTMARE` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [LP change] While a Dark Room of Nightmare is on one side, each time the OTHER duelist loses LP to a card effect, that duelist loses 300 more LP. The extra 300 does not re-trigger itself. — *Fires on LP-loss actions routed through the card-effect damage setters (SetPlayer/OpponentLifePointsToSubtract, action ids 8/9) with damage > 0. Skipped if Imperial Order negates it. The Dark Room zone is flipped face-up when it triggers. If the effect text has not been shown yet, the 300 is deferred until it is.*
- **Differs from print:**
  - Only LP loss routed through the card-effect action (ids 8/9) triggers it. Battle damage goes through other paths and does not trigger it, as far as the code shows.
- **Suggestion:** Each time the opponent takes damage from a card effect, inflict 300 damage to them, except from this card.
  - New text: “Each time your opponent takes damage from a card effect, except Dark Room of Nightmare, inflict 300 damage to your opponent.”
  - Skeleton: **ON_OPP_TAKES_CARD_EFFECT_DAMAGE** → `CHANGE_LP(who=OPP, amount=-300)` — missing: Field-wide trigger for LP loss from card effects (not in v1), with an 'except this card' exclusion so the extra 300 does not re-trigger. The proposed trigger name is not implemented. CHANGE_LP with a fixed 300 is fine.
  - Why: Only effect.
  - Notes: Research: only LP loss routed through the card-effect damage setters (action ids 8 and 9) triggers it. Battle damage does not. The zone flips face-up when it triggers. If the effect text has not been shown yet, the 300 is deferred until it is.

### 902 — Dark Driceratops

`DARK_DRICERATOPS` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] When Dark Driceratops attacks and destroys a Defense Position monster, the opponent takes piercing damage equal to Dark Driceratops' ATK minus that monster's DEF. — *Only for the Driceratops' own attacks (action 2 as player, action 5 as opponent). Needs ATK > DEF and the defender sent to the GY by the attack. No damage otherwise.*
- **Differs from print:**
  - Treats 'Defense Position' as the defender action type (action id 2/5, 'defending monster'). Inferred from the handler names, not checked against the attack-position code path.
- **Suggestion:** If this card attacks a Defense Position monster, it inflicts piercing battle damage.
  - New text: “If this card attacks a Defense Position monster, inflict piercing battle damage.”
  - Skeleton: **RULE** flags: `PIERCING` — v1
  - Why: Only effect. PIERCING is a RULE flag and is expressible in v1.
  - Notes: Research: the piercing LP loss is ATK minus DEF, only on this card's own attacks. The RULE trigger now exists (effect-data-system.md#rule-flags).

### 903 — Graceful Charity

`GRACEFUL_CHARITY` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] The activator draws 3 cards, then discards 2 cards from hand. The player picks the discards with the cursor. When the AI activates it, the discards are random. Then the spell goes to the GY. — *No cost. If the hand runs out of cards during discards, fewer are discarded (Duel_DiscardFromHand returns early at 0 cards).*
- **Differs from print:**
  - None found. This matches the printed text. Only the player's choice differs from the AI's random choice, which is the normal design.
- **Suggestion:** Draw 3 cards, then discard 2 cards (the player chooses; random for the AI).
  - New text: “Draw 3 cards, then discard 2 cards.”
  - Skeleton: **ACTIVATE** → `DRAW(who=SELF, count=3)` → `DISCARD(who=SELF, count=2, pick=True)` — missing: DISCARD has no pick option in v1 (only random), the same gap as Delinquent Duo.
  - Why: Single printed effect that already works in-game and matches the printed text.
  - Notes: The AI's discards are random in-game (the normal design). Hand running out during discards is handled in-game (duel_helpers.c:1040-1070).

### 904 — Great Maju Garzett

`GREAT_MAJU_GARZETT` · Effect Monster · **Already one effect**

- **Summon procedure:** Tribute Summon (standard engine tribute count for Level 6; stats are set when it is summoned)
- **In-game now (1):**
  1. [On summon] When Tribute Summoned, its ATK and DEF are set to twice the total ATK and DEF of the monster(s) Tributed for it, using each tributed monster's final stat (with stages and equips). The stored values stay on the board cell until it leaves the field. — *Tributed stats are captured while the tribute is paid (player tribute select, AI tribute action, Monster Effect tribute path, Soul Exchange path). Summed across all captured tributes. With no captured tribute the stats are 0/0. Values saturate at 65535.*
- **Differs from print:**
  - Printed text doubles 'the monster Tributed' (one monster). The code sums every captured tribute, so a multi-tribute summon doubles the total.
  - Soul Exchange: tributes of the opponent's monsters are not captured (src_custom/soul_exchange.c:58-63 branch), so they add nothing.
  - AI tribute capture only handles the single-tribute AI actions (AI_ACTION_1_TRIBUTE_SUMMON / PERM_CARD_1 variant) in TryCaptureGreatMajuGarzettAiTribute.
- **Suggestion:** When Tribute Summoned, this card's ATK and DEF become twice the ATK and DEF of the monster Tributed for it.
  - New text: “When this card is Tribute Summoned: Its ATK and DEF become twice the ATK and DEF of the monster Tributed for it.”
  - Skeleton: **ON_SUMMON** → `SET_STATS_FROM_TRIBUTE(who=SELF, multiplier=2)` — missing: Setting ATK and DEF to twice the tributed monster's stats is a dynamic value. Needs a SET_STATS_FROM_TRIBUTE step and tribute capture. A STAGE count would not be exact (1 stage = 500).
  - Why: Only effect. The stat copy is the card's identity.
  - Notes: Summon procedure (keep): standard Level 6 Tribute Summon. Research: a multi-tribute summon doubles the total of all tributes (the printed text says one monster). Soul Exchange does not capture the opponent's tributes. AI tribute capture handles only single-tribute AI actions. Whether later stage changes still apply on top was not verified.

### 905 — Triangle Power

`TRIANGLE_POWER` · Normal Spell · **Two effects (designer call)**

- **In-game now (2):**
  1. [Activate] Spell destroys itself, then every monster with Level 1 on BOTH fields gains 4 stages (+2000 ATK and +2000 DEF). Face-up and face-down monsters both qualify. — *Checks the monster's base Level (SetCardInfo level == 1) for any monster card. No Normal-type or token filter, and no face-up check. Boosted monsters are recorded by slot for the End Phase.*
  2. [End Phase] During the End Phase, every monster boosted by Triangle Power is destroyed (both sides, the recorded slots). — *Runs from the end-of-turn pipeline. Clears the recorded masks after destroying.*
  - Note: Converted on this branch to skeleton entries (tools/effect_scripts_manifest.json): ACTIVATE: +4 perm stages to every Level 1 monster on the field, face-down ones too, then those monsters are destroyed at the End Phase (SK_DESTROY_AT_END_PHASE); the bespoke code was removed.
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - Description says only 'your side' and only Normal Monsters (not tokens) that are face-up. Code boosts AND destroys Level 1 monsters on BOTH sides, of any type, face-up or face-down.
- **Suggestion:** Both: the +4 stage boost to Level 1 monsters and its End Phase destruction drawback.
  - New text: “All Level 1 monsters gain 4 stages. They will be destroyed during the End Phase.”
  - Skeleton: **ACTIVATE** → `STAGE(who=BOTH, mode=PERM, count=ALL, amount=4, include_face_down=True, {card_kind=MONSTER, level_min=1, level_max=1})` → `DESTROY_AT_END_PHASE(who=BOTH, {card_kind=MONSTER, level_min=1, level_max=1})` — v1
  - Why: Both parts are built on this branch in one ACTIVATE entry: the boost (SK_STAGE with include_face_down) and the End Phase destruction (SK_DESTROY_AT_END_PHASE).
  - Notes: Without the drawback this would be a free +2000 ATK and DEF for every Level 1 monster on both sides. Scope conflict: the printed text says 'All Level 1 monsters'; the description and research say 'Level 1 Normal Monsters on your side'; the entry boosts both sides, any type, face-up or face-down (include_face_down). The new text follows the printed text. 4 stages is exact (no rounding). Designer decision 2026-10-30: keep the drawback.

### 906 — Twin Swords of Flashing Light - Tryce

`TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE` · Equip Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Equip spell: the target monster loses 1 stage (-500 ATK and -500 DEF, since the stage formula affects both stats). The -1 stage is restored when this equip link is discarded (spell or target leaves the field). — *Target must be a monster card (Duel_IsMonsterZoneTarget); the spell body has no side check. No hand card is discarded.*
  2. [Continuous (rule)] The equipped monster can attack a second time in the same turn. After its first attack its attack lock is cleared once per turn. No extra attack while The Dark Door is on the field. *(once per turn)* — *Checked after each attack; needs DynamicEquipTargetsMonsterWithSpell(attacker, TRYCE). Uses the shared effectUsedThisTurn flag on the monster.*
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - Printed cost 'Send 1 card from your hand to the Graveyard' is NOT implemented. Neither the spell body nor the dynamic-equip code discards a hand card.
  - Printed text says the monster loses 500 ATK. The code lowers ATK and DEF by 500 each (one stage).
- **Suggestion:** The equipped monster can make a second attack during each Battle Phase.
  - New text: “Equip to a monster. The equipped monster can make a second attack during each Battle Phase.”
  - Skeleton: **RULE** flags: `EXTRA_ATTACK` — missing: Equip Spells are not expressible in v1. Also needs a RULE flag applied only to the equipped monster (conditional on the equip).
  - Dropped: Equip stat drawback: the equipped monster loses 1 stage (-500 ATK and DEF) while equipped. Equip-linked stage change, not expressible in v1.; Printed hand cost 'Send 1 card from your hand to the Graveyard' (not implemented in the code, and non-LP costs are not in v1).
  - Why: The second attack is the card's signature. The stat loss is the secondary effect.
  - Notes: Research: the stat loss is restored when the equip ends. The extra attack is once per turn per monster and shares effectUsedThisTurn with Mermaid Knight. The Dark Door blocks the extra attack. Designer should decide whether the drawback stays, since without it the card is a pure upside.

### 907 — Thousand Knives

`THOUSAND_KNIVES` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Spell destroys itself. If a Dark Magician is among your monsters, it destroys every Spell, Trap and monster the opponent controls, except God Cards. — *Requires a card with the Dark Magician ID in the active duelist's monster row (face-up or face-down). No targeting.*
- **Differs from print:**
  - Description text says 'Target 1 monster'. The code has no target: it destroys all opponent Spells/Traps/monsters, which matches the popup.
  - Opponent's face-down cards are destroyed too (no face-up check).
- **Suggestion:** If you control Dark Magician, destroy all Spells, Traps and monsters your opponent controls, except God Cards.
  - New text: “If you control Dark Magician: Destroy all Spells, Traps and monsters your opponent controls, except God Cards.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=OPP, zone=MONSTERS, count=ALL, pick=False)` → `DESTROY(who=OPP, zone=SPELL_TRAP, count=ALL, pick=False)` — missing: Resolution condition 'you control a Dark Magician' (v1 has no conditions). The God Card exclusion is not expressible (no filter key for it).
  - Why: Only effect.
  - Notes: Research: the code has no targeting and destroys face-down cards too, which matches the popup. The card description says 'target 1 monster', which conflicts; the new text follows the popup and the code. The Dark Magician check counts face-up and face-down monsters.

### 908 — Soul Taker

`SOUL_TAKER` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Targets 1 monster the opponent controls, destroys it, the opponent gains 1000 LP, and then this spell is destroyed. — *Target is any monster card in the opponent's monster row (face-up or face-down). Resolves through Duel_TryResolveSpellThroughTraps, so trap responses can block it. The LP gain is applied even though the Duel_DestroyZone result is not checked.*
- **Differs from print:**
  - Description says 'face-up monster'. Code does not check face-up (IsValidTargetZone only checks it is a monster card).
- **Suggestion:** Destroy 1 monster your opponent controls, then your opponent gains 1000 LP.
  - New text: “Destroy 1 monster your opponent controls. Your opponent gains 1000 Life Points.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=True)` → `CHANGE_LP(who=OPP, amount=1000)` — v1
  - Why: Only effect. Both steps are implemented and it works in-game today.
  - Notes: Research: targets any opponent monster, face-down included, not only face-up as the description says. The new text follows the printed text. The LP gain is applied even if the destroy is blocked by a trap response, since the destroy result is not checked. Research mentions this as current behaviour.

### 909 — Solar Ray

`SOLAR_RAY` · Normal Trap · **Already one effect**

- **In-game now (1):**
  1. [Turn start] A set Solar Ray activates at the start of the opponent's turn (turn-effect/standby step): it is flipped, then destroyed, and the turn player takes 600 LP for each face-up LIGHT monster its controller has on the field. — *Needs at least 1 face-up LIGHT monster on the Solar Ray controller's side, otherwise it stays set. Only face-down Solar Rays in the controller's backrow activate. Counts at activation time.*
- **Differs from print:**
  - Activation happens on the opponent's turn start step, not on the opponent's damage or action. Matches the printed wording.
- **Suggestion:** Inflict 600 damage to the opponent's Life Points for each face-up LIGHT monster you control.
  - New text: “Inflict 600 damage to your opponent's Life Points for each face-up LIGHT monster you control.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP_PER_COUNT(who=OPP, amount_per_count=-600, count_who=SELF, count_zone=FIELD, {attribute=LIGHT, face_up_only})` — missing: CHANGE_LP_PER_COUNT is not implemented. ON_STANDBY in v1 is defined for face-up cards on your own turn; this card fires from a set copy at the opponent's turn start, as the engine does today.
  - Why: Only effect. The per-LIGHT damage is the card's identity, and it works today (no preamble involved).
  - Notes: Research: the trap stays set if the controller has no face-up LIGHT monster at that point. That is not in the printed text. 'Normal Trap' is inferred from the code (it is destroyed when it resolves). Timing comes from the standby list in TryActivatingTurnEffects; the second caller (duel_main_hooks.c:356) was not traced.

### 910 — Solemn Wishes

`SOLEMN_WISHES` · Continuous Trap · **Already one effect**

- **In-game now (1):**
  1. [Other] Each card you draw gains you 500 LP while a face-up Solemn Wishes is in your backrow. A drawn Solemn Wishes is placed face-up automatically, and any other draw flips one face-down Solemn Wishes face-up first. — *Checked once per card drawn. The first 5 cards drawn in the duel (gDuelDecks cardsDrawn <= 5) do not trigger, so the opening hand does not count. Only your own backrow Solemn Wishes counts.*
- **Differs from print:**
  - Code also excludes the first 5 cards drawn in the duel (cardsDrawn counter), which the printed text does not mention.
- **Suggestion:** Increase your Life Points by 500 each time you draw a card.
  - New text: “Increase your Life Points by 500 each time you draw a card.”
  - Skeleton: **ON_DRAW** → `CHANGE_LP(who=SELF, amount=500)` — missing: Field-wide draw trigger, firing once per card drawn by the trap owner (not in v1). The proposed trigger name is not implemented. CHANGE_LP with a fixed 500 is fine.
  - Why: Only effect. A fixed 500 per draw is the card's identity.
  - Notes: Research: the code skips the first 5 cards drawn in the duel (cardsDrawn <= 5), which the printed text does not say. The new text drops that quirk. A drawn Solemn Wishes flips face-up automatically, a mechanic that is not printed text. Card kind 'Continuous Trap' is inferred.

### 911 — Stealth Bird

`STEALTH_BIRD` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On flip] When Stealth Bird is flipped face-up (Flip Summon), it deals 1000 damage to the opponent of the player who flipped it. — *Fires from the monster-effect menu branch that flips a face-down monster up (the Monster Effect activation path). Not once per turn, because the once-per-turn position change is not implemented.*
- **Differs from print:**
  - Once per turn: change to face-down Defense Position. No code found (only the damage is implemented).
- **Suggestion:** Flip Summon: inflict 1000 damage to the opponent (the only working effect).
  - New text: “When this card is Flip Summoned: Inflict 1000 damage to your opponent.”
  - Skeleton: **ON_FLIP** → `CHANGE_LP(who=OPP, amount=-1000)` — missing: ON_FLIP trigger (Flip Summon) is not in the v1 trigger list and is marked not implemented. ON_SUMMON covers only Normal or Special Summon.
  - Dropped: Once per turn: change to face-down Defense Position (printed, not implemented in-game)
  - Why: Flip-summon damage is the only working effect and the card's identity, so it is kept.
  - Notes: Trigger inferred from the flip branch in monster_effect_hooks.c (research confidence medium). The face-up Stealth Bird is not on the menu allow-list.

### 912 — Needle Burrower

`NEEDLE_BURROWER` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] If this card destroys a monster by battle and survives that battle, the opponent takes 500 LP for each Level of the destroyed monster (base Level from card data). — *Works whether this card attacked or was attacked, as long as it is not also sent to the GY in that battle. A Level 0 monster gives no damage. Resolves after the battle (immediately if no battle animation runs).*
- **Differs from print:**
  - Uses the destroyed monster's base data Level (gCardData_NEW), not its current level after stages.
- **Suggestion:** When this card destroys a monster by battle, inflict 500 damage to the opponent per Level of that monster.
  - New text: “When this card destroys a monster by battle: Inflict 500 damage to your opponent for each Level of that monster.”
  - Skeleton: **ON_BATTLE_DESTROYS_MONSTER** → `CHANGE_LP(who=OPP, amount=-500 x Level of destroyed monster)` — missing: Trigger 'this card destroys a monster by battle' (ON_BATTLE_DESTROYED is the opposite: this card is destroyed). CHANGE_LP amount cannot read the destroyed monster's Level.
  - Why: Only working effect; the battle-kill damage is the card's identity.
  - Notes: In-game it requires this card to survive the battle (not also sent to the GY). The printed text does not say 'survives'. Uses base Level from card data, not the Level after stages. Same code as KA-2 Des Scissors (917).

### 913 — KA-2 Des Scissors

`KA_2_DES_SCISSORS` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] If this card destroys a monster by battle and survives that battle, the opponent takes 500 LP for each Level of the destroyed monster (base Level from card data). — *Shares the Needle Burrower handler (IsBattleDestroyBurner includes KA-2). Works whether it attacked or was attacked, as long as it is not also sent to the GY in that battle.*
- **Differs from print:**
  - Uses the destroyed monster's base data Level, not its current level after stages.
- **Suggestion:** When this card destroys a monster by battle, inflict 500 damage to the opponent per Level of that monster.
  - New text: “When this card destroys a monster by battle: Inflict 500 damage to your opponent for each Level of that monster.”
  - Skeleton: **ON_BATTLE_DESTROYS_MONSTER** → `CHANGE_LP(who=OPP, amount=-500 x Level of destroyed monster)` — missing: Trigger 'this card destroys a monster by battle' (ON_BATTLE_DESTROYED is the opposite: this card is destroyed). CHANGE_LP amount cannot read the destroyed monster's Level.
  - Why: Same effect as Needle Burrower (916); the printed text is identical.
  - Notes: Shares battle_effects/needle_burrower.c with 916. Same survive condition and base-Level rule as 916.

### 914 — Imperial Order

`IMPERIAL_ORDER` · Continuous Trap · **Split (3 → 1)**

- **In-game now (3):**
  1. [Responds to activation] When the opponent activates a Spell while a face-down Imperial Order is in the trap owner's backrow, the Imperial Order flips face-up (continuous) and the triggering Spell's activation is blocked. — *Only for Spell-type origins, and only if the origin is not protected from negation. Face-down only.*
  2. [Continuous (rule)] While face-up in either backrow, no Spell card can be activated by either player, and ongoing spell effects are stopped where they check it (for example, Final Countdown does not age or win). — *Checked via IsImperialOrderNegatingSpell (imperial_order.c:49-56), which requires a face-up Imperial Order on either side and a Spell-type card.*
  3. [Turn start] At the Standby Phase of the Imperial Order controller's own turn, the controller must pay 700 LP. If they cannot, the card is destroyed and a message is shown. — *Mandatory: 700 LP paid from the active duelist's LP (not optional). Requires the face-up Imperial Order to be in the active duelist's backrow.*
  - Note: Not converted in the implementation pass: one-off mechanic: a global Spell negation, read by many sites including the skeleton guards; current C behaviour kept (works).
- **Differs from print:**
  - Negation is broader than 'negate effects': activation of any Spell is blocked for both players while face-up (duel_helpers.c:3368-3398), not only the effects of Spells already on the field.
  - Once per turn is structural: the upkeep runs once per Standby Phase through the turn-effect table. There is no explicit once-per-turn flag, so once_per_turn is recorded as false.
- **Suggestion:** While face-up, Spell effects on the field are negated and no Spell card can be activated by either player.
  - New text: “While this card is face-up, Spell effects on the field are negated and no Spell can be activated.”
  - Skeleton: **PERMANENT** → `NEGATE_ALL_SPELL_EFFECTS(who=BOTH)` — missing: A field-wide Spell negation or activation lock (v1 NEGATE is one activation under ON_OPP_ACTIVATE, opponent-only in effect).
  - Dropped: Standby Phase upkeep: pay 700 LP or destroy this card (printed, mandatory); Flip-up when an opponent activates a Spell (activation mechanism, not printed)
  - Spin-off: The mandatory 700 LP Standby upkeep (pay or destroy) is a good drawback for another Continuous Trap; it needs a conditional destroy that v1 does not have.
  - Why: Negating Spell effects is the printed effect and the signature of the card; the Standby upkeep is a separate mandatory drawback.
  - Notes: In-game the lock blocks any Spell activation by either player while face-up, which is broader than 'negate Spell effects on the field'; the new text keeps the in-game lock. Upkeep row is in sTurnEffectOverrides (turn_effect_hooks.c:244). Spell Economics is off while it is face-up (spell_economics.c:15-16).

### 915 — Gren Maju Da Eiza

`GREN_MAJU_DA_EIZA` · Effect Monster · **Already one effect**

- **Summon procedure:** Printed: 5 Dragon monsters must be Fusion Summoned (NOT enforced by code; see not_implemented_or_differs)
- **In-game now (1):**
  1. [Continuous (stats)] Gains 1 temp stage (+500 ATK and +500 DEF) for every 3 cards its controller has drawn in the duel (integer division). Recalculated on each permanent-effect pass. — *Only while on a monster row. Uses gDuelDecks[controller].cardsDrawn / 3. Temp stages are reset for all cards at the start of each permanent-effect pass.*
- **Differs from print:**
  - Fusion-summon requirement (5 Dragons) is not enforced. The card is not in CardRequiresSpecialSummonOnly (src_custom/code_8043EF4_hooks.c:396), and no other rule was found.
  - Battle-destruction protection against DARK/EARTH/WATER/FIRE/WIND monsters is not implemented. CanMonsterBeDestroyedByBattle (src_custom/duel_helpers.c:1982) has no entry for this card.
  - The only implemented behaviour is the draw-count stat boost, which is not in the printed text.
- **Suggestion:** Gains 1 stage (+500 ATK and DEF) for every 3 cards its controller has drawn this duel.
  - New text: “Gains 1 stage (+500 ATK/DEF) for every 3 cards you have drawn this duel, rounded down.”
  - Skeleton: **PERMANENT** → `STAGE(who=SELF, target=THIS card, stages=+1 per 3 cards drawn this duel (rounded down))` — missing: Stage count from cards drawn this duel. STAGE_PER_COUNT only counts cards in FIELD, HAND or GRAVEYARD, and there is no divisor.
  - Dropped: Cannot be destroyed by battle by DARK, EARTH, WATER, FIRE or WIND monsters (printed, not implemented)
  - Why: The draw-count boost is the only working effect, so KEEP applies to it. The printed battle protection is not implemented.
  - Notes: Biggest call in this batch: the working effect is not printed. The printed signature (attribute-filtered battle immunity) needs a RULE with an attribute filter, which is not in v1. If the designer prefers the printed effect, this card becomes ADD_EFFECT. The printed Fusion requirement (5 Dragons) is a summon procedure and is not enforced; it is not an effect here. Card data is EFFECT_CARD, not Fusion. Designer decision 2026-10-30: keep the draw-count ATK boost.

### 916 — Royal Decree

`ROYAL_DECREE` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Responds to activation] When the opponent activates a Trap (or a Trap responds to an activation), a face-down Royal Decree in the relevant backrow flips face-up and the activation is blocked. — *Face-down only. The flip checks the trap owner's backrow (TryActivateRoyalDecreeOnTrapChain) or the responding player's backrow (TryActivateRoyalDecreeOnRespondingTrap).*
  2. [Continuous (rule)] While face-up in either backrow, no Trap card other than Royal Decree can be activated by either player. Mirror Wall and Wall of Revealing Light also check it for their own effects. — *IsRoyalDecreeNegatingTrap (royal_decree.c:16-24) is used by Duel_IsCardActivationBlocked for Trap-type cards (duel_helpers.c:3396).*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Printed description says 'Select 1 face-up Trap Card on the field and destroy it'. This is NOT implemented: EffectRoyalDecree (royal_decree.c:34-47) only flips the card and shows text. Nothing is destroyed or selected.
  - Turn-start gating: duel_main_hooks.c:341 skips the opponent-turn-start list while Royal Decree is face-up, but the ungated ContinuousTraps path (turn_effect_hooks.c:475) still reaches Call of the Haunted and Reckless Greed. Not run-verified.
  - Negation of trap effects that are already on the field is only where the individual card checks IsRoyalDecreeNegatingTrap (Mirror Wall, Wall of Revealing Light). Other continuous Trap effects are not checked generically.
- **Suggestion:** While face-up, no Trap card other than this card can be activated by either player.
  - New text: “While this card is face-up, no Trap other than this card can be activated by either player.”
  - Skeleton: **PERMANENT** → `NEGATE_ALL_TRAP_EFFECTS(who=BOTH)` — missing: A field-wide Trap activation lock (v1 rule flags only apply to the card's own monster).
  - Dropped: Printed description: select 1 face-up Trap on the field and destroy it (never implemented in-game; conflicts with the popup); Flip-to-negate a single trap activation (activation mechanism, folded into the continuous lock)
  - Spin-off: The printed 'destroy 1 face-up Trap on the field' is expressible (DESTROY, zone SPELL_TRAP, filter card_kind TRAP) and could be a new Trap card.
  - Why: The continuous Trap lock is the popup effect and the one players rely on. The destroy clause from the description is not built.
  - Notes: Turn-start gating: the opponent-turn-start path (turn_effect_hooks.c:475) is not gated by Royal Decree, so Call of the Haunted and Reckless Greed can still act. Only Mirror Wall and Wall of Revealing Light check the lock on their own.

### 917 — Reaper on the Nightmare

`REAPER_ON_THE_NIGHTMARE` · Fusion Monster · **Split (3 → 1)**

- **Summon procedure:** Fusion Summon: Spirit Reaper + Nightmare Horse (per printed text; recipe comes from card data, not verified in custom code)
- **In-game now (3):**
  1. [Continuous (rule)] Can attack the opponent's LP directly even when the opponent controls monsters. — *Checked in the attack-target validity check (code_8043EF4_hooks.c:1816).*
  2. [Continuous (rule)] Cannot be destroyed as a result of battle. — *CanMonsterBeDestroyedByBattle returns FALSE for this card.*
  3. [Other] When this card deals direct LP damage, the damaged duelist discards 1 random card from hand (sent to the GY). No discard if the damage is 0 or the hand is empty. — *Fires on direct attack damage (action ids 4/6 where this card is the attacker). Resolves after the battle, or immediately when no battle animation runs.*
  - Note: Implemented as a skeleton entry (ON_BATTLE_DAMAGE).
- **Differs from print:**
  - Destroy this card when targeted by the effect of a Spell, Trap or Effect Monster: NOT implemented. No code found outside the battle, passive and duel_helpers files.
- **Suggestion:** When this card's attack deals direct damage to the opponent's LP, the opponent discards 1 card at random.
  - New text: “When this card inflicts direct battle damage to your opponent: Your opponent discards 1 card at random.”
  - Skeleton: **ON_DIRECT_ATTACK_DAMAGE** → `DISCARD(who=OPP, count=1)` — missing: No v1 trigger for direct battle damage dealt by this card (ON_BATTLE_DESTROYED is the only battle trigger).
  - Dropped: Cannot be destroyed as a result of battle (works in-game; moved to Spirit Reaper, 948); Can attack the opponent's LP directly even if the opponent controls a monster (works in-game; DIRECT_ATTACK flag); Destroy this card when targeted by a Spell, Trap or Effect Monster effect (not implemented)
  - Spin-off: The direct-attack-over-monsters ability (DIRECT_ATTACK flag) could go to a new Reaper card. Battle immunity is already on Spirit Reaper (948).
  - Why: The random discard on direct damage is the card's distinctive printed effect and is not a plain rule flag. Battle immunity goes to Spirit Reaper so the two Reapers do not overlap.
  - Notes: The Fusion procedure (Spirit Reaper + Nightmare Horse, per printed text) is a summon procedure, not an effect. Recipe comes from card data and was not verified. Discard is the in-game random discard, and it fires only on direct damage.

### 918 — Negative Energy

`NEGATIVE_ENERGY` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Spell destroys itself, then 1 of your own monsters that is Level 3 or lower and has the DARK (ATTRIBUTE_SHADOW) or FIEND (ATTRIBUTE_FIEND) attribute gains 2 stages (+1000 ATK and +1000 DEF). — *Target must be in the active duelist's monster row. The Level check uses the base card data.*
  - Note: Note: the code checks attributes SHADOW or FIEND; in this engine those two stand for DARK, so it matches the printed "DARK monsters".
- **Suggestion:** Target 1 of your Level 3 or lower DARK or FIEND monsters: it gains 2 stages.
  - New text: “When this card is activated: Select 1 of your Level 3 or lower DARK or FIEND monsters. It gains 2 stages (+1000 ATK/DEF).”
  - Skeleton: **ACTIVATE** → `STAGE(who=SELF, stages=2, target=PICK_ONE (not in v1), {card_kind=MONSTER, attribute=DARK, level_max=3})` — missing: Filter ORs (DARK attribute or FIEND type): filter keys are AND-ed only. STAGE targets ALL matching or THIS card, not one picked monster.
  - Why: Single spell effect; the stat boost is the card's whole identity.
  - Notes: The Spell destroys itself after resolving (DESTROY_SELF is auto-added). In-game the target must be in the active duelist's monster row. Level uses base card data.

### 919 — Mataza the Zapper

`MATAZA_THE_ZAPPER` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] After its first attack in a turn, it can attack a second time (one extra attack per turn). No extra attack while The Dark Door is on the field. *(once per turn)* — *Checked after each attack via the Hayabusa/Mataza unlock. Uses the shared effectUsedThisTurn flag.*
  2. [Continuous (rule)] Its control cannot be switched: the control-switch effects (Creature Swap, Bottomless Shifting Sand, and the control-switch loop in duel_util_hooks) skip it. — *Immunity is by card ID only (IsImmuneToControlSwitch). Does not check face-up.*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Printed 'face-up' condition for control immunity is not checked; the code is an unconditional card-ID check.
- **Suggestion:** This card can make a second attack during each Battle Phase.
  - New text: “This card can make a second attack during each Battle Phase.”
  - Skeleton: **RULE** flags: `EXTRA_ATTACK` — v1
  - Dropped: Control of this face-up card cannot switch (control-switch immunity, works in-game by card ID)
  - Why: Extra attack is the printed effect and maps directly to the EXTRA_ATTACK rule flag. Control immunity is a second effect with no v1 equivalent.
  - Notes: RULE: the trigger now exists (effect-data-system.md#rule-flags); the IMPLEMENTED NOW note is out of date. Verify before building. In-game the extra attack uses the shared once-per-turn flag and is blocked while The Dark Door is on the field. EXTRA_ATTACK is assumed to mean one extra attack per turn.

### 920 — Double Coston

`DOUBLE_COSTON` · Effect Monster · **No effect (stat card)**

- **Summon procedure:** Counts as 2 Tributes for the Tribute Summon of a DARK monster that needs 2 or more Tributes. Tribute credit is +1 from the card itself, plus a +1 bonus recorded when the player's hand holds a qualifying DARK monster and applied only when a qualifying DARK monster is summoned (permanent_effects/kaiser_sea_horse.c:11-23, 42-48, 57-63; tribute_hooks.c:265-275; summon_tribute.c:79-91).
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The bonus check (HandHasDarkMonsterNeedingTwoTributes, kaiser_sea_horse.c:25-40) reads only the PLAYER's hand (fixed PLAYER_HAND row) even when the AI tributes Double Coston. So the AI's Double Coston only covers 2 Tributes if the player's hand has a qualifying DARK monster.
  - The printed 'treated as 2 Tributes' holds only when the bonus is recorded. Otherwise the card counts as 1 Tribute.
- **Suggestion:** None. The only printed text is a Tribute procedure (counts as 2 Tributes for a DARK monster), kept as a summon procedure.
  - New text: “This card can be treated as 2 Tributes for the Tribute Summon of a DARK monster.”
  - Skeleton: — — v1
  - Why: No printed effect; the Tribute procedure is the whole card.
  - Notes: The procedure is complicated: the second Tribute depends on a bonus recorded from the PLAYER's hand (kaiser_sea_horse.c:25-40), so the AI's Double Coston only counts as 2 if the player holds a qualifying DARK monster. That is a bug in the procedure, not an effect, and a simpler fixed 2-Tribute rule would need a new v1 flag.

### 921 — Precious Cards From Beyond

`PRECIOUS_CARDS_FROM_BEYOND` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Other] While face-up in its controller's backrow, when that duelist Tribute Summons a monster that needs 2 or more Tributes and pays at least 2, the controller draws 2 cards. — *Counts the paid tributes (Double Coston bonus included). Skipped if Imperial Order negates it. Works for either duelist's own Precious Cards (checked per side).*
- **Differs from print:**
  - The code also requires paid tributes >= 2 (not only the monster's requirement >= 2). Same result in normal play.
- **Suggestion:** When you Tribute Summon a monster using 2 or more Tributes: Draw 2 cards.
  - New text: “When you Tribute Summon a monster using 2 or more Tributes: Draw 2 cards.”
  - Skeleton: **ON_TRIBUTE_SUMMON** → `DRAW(who=SELF, count=2)` — missing: Trigger for any of your monsters' Tribute Summons with 2+ tributes. ON_SUMMON only sees THIS card, and PERMANENT cannot see events.
  - Why: Only effect; the tribute-summon draw is its identity.
  - Notes: Continuous Spell kind is inferred from the zone-based activation. In-game the check uses paid tributes (Double Coston bonus included), and it is skipped under Imperial Order.

### 922 — Tyrant Dragon

`TYRANT_DRAGON` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Printed: cannot be Special Summoned from the GY unless you Tribute 1 Dragon monster (NOT enforced by code)
- **In-game now (2):**
  1. [Continuous (rule)] After its first attack, if the opponent controls a monster, it can attack a second time (once per turn). No extra attack while The Dark Door is on the field. *(once per turn)* — *Checked after each attack. The opponent must control a monster at that moment.*
  2. [Continuous (rule)] Trap effects that would target it on the field do not apply to it. It is immune to trap effects (Blue-Eyes Tyrant Dragon, Elemental HERO Wildheart and Lyrilusc share this). — *The trap dispatcher's OriginMonsterCanBeHarmfullyTargeted returns FALSE, so the harmful trap effect does nothing.*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Negate the targeting Trap and destroy that Trap: NOT implemented. The code blocks the trap's effect on it, but no code destroys the Trap.
  - Cannot be Special Summoned from the GY unless you Tribute 1 Dragon: NOT enforced (not in CardRequiresSpecialSummonOnly, src_custom/code_8043EF4_hooks.c:396).
- **Suggestion:** After its first attack, if your opponent controls a monster, this card can attack a second time.
  - New text: “During your Battle Phase, if your opponent controls a monster after this card's first attack, it can attack a second time.”
  - Skeleton: **RULE** flags: `EXTRA_ATTACK` — missing: EXTRA_ATTACK has no condition. The printed 'opponent controls a monster after the first attack' needs a conditional rule, and v1 has no conditions.
  - Dropped: Negate Trap effects that target this card and destroy that Trap (printed, not implemented; in-game the code only blocks the trap); Trap immunity: Trap effects that target it do nothing (works in-game)
  - Spin-off: None needed for trap immunity: the research says Wildheart and Lyrilusc already share it in-game.
  - Why: The second attack is the printed effect that defines the card. Trap immunity is covered on other cards.
  - Notes: The GY Special Summon restriction (Tribute 1 Dragon) is a summon procedure and is not enforced; kept as a procedure, not changed here.

### 923 — Final Countdown

`FINAL_COUNTDOWN` · Continuous Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] The activator pays 2000 LP and the card is placed face-up and locked as a continuous spell. Its turn counter is reset to 0. — *Activator must have >= 2000 LP (checked on activation). The LP cost is skipped while Spell Economics is face-up for the activator.*
  2. [Turn start] At each turn boundary, the counter of each face-up, locked Final Countdown is incremented. When a counter reaches 20, the card's owner wins (the opponent is declared the loser). — *Counter is skipped while Imperial Order is negating Spells. Ticks on both duelists' turn boundaries, starting from the next boundary after activation.*
  - Note: Not converted in the implementation pass: one-off mechanic: a duel-win outcome after 20 turns, counted over both players' turns; current C behaviour kept (works).
- **Differs from print:**
  - None found in the win condition. Timing check from the code: the counter starts at 0 on activation and increments once per turn boundary. It reaches 20 at the start of the 21st turn, i.e., after 20 full turns, which matches the printed wording. Worth confirming in play.
- **Suggestion:** Pay 2000 LP. After 20 turns have passed (this turn counts as the 1st), you win the Duel.
  - New text: “Pay 2000 LP. After 20 turns have passed (this turn counts as the 1st), you win the Duel.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-2000)` → `WIN_AFTER_TURNS(count=20, who=SELF)` — missing: A persistent turn counter (counters are not in v1) and a WIN_DUEL outcome action. The LP cost is supported.
  - Why: The win condition is the signature, and the LP payment is its cost. The in-game ON_STANDBY tick is only how the counter runs, so it is folded into the one effect.
  - Notes: Research counts 2 in-game effects (activation, then countdown); treated as one printed effect (judgement call). The counter stops while Imperial Order is up. The counter reaches 20 at the start of the 21st turn, which matches the printed wording. Spell Economics removes the LP cost for its controller.

### 924 — Absorbing Kid from the Sky

`ABSORBING_KID_FROM_THE_SKY` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] If this card destroys a monster by battle and survives that battle, its controller gains 300 LP for each Level of the destroyed monster (base Level from card data). — *Works whether it attacked or was attacked, as long as it is not also sent to the GY in that battle. Resolves after the battle (or immediately when no battle animation runs).*
- **Differs from print:**
  - Uses the destroyed monster's base data Level, not its current level after stages.
- **Suggestion:** When this card destroys a monster by battle, gain 300 LP for each Level of that monster.
  - New text: “When this card destroys a monster by battle: Gain 300 LP for each Level of the destroyed monster.”
  - Skeleton: **ON_BATTLE_DESTROYS_MONSTER** → `CHANGE_LP(who=SELF, amount=+300 x Level of destroyed monster)` — missing: Trigger 'this card destroys a monster by battle' (ON_BATTLE_DESTROYED is the opposite: this card is destroyed). CHANGE_LP amount cannot read the destroyed monster's Level.
  - Why: Only effect; the battle-kill LP gain is its identity.
  - Notes: Same battle-kill timing and survive condition as Needle Burrower (916). Base Level from card data.

### 925 — Arsenal Bug

`ARSENAL_BUG` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (stats)] While no other Insect-Type monster is on its own monster row, ATK and DEF are each reduced by 1000 (two temp stages at 500 per stage), so it shows 1000/1000 instead of 2000/2000. Re-evaluated on every board scan. — *No other monster with TYPE_INSECT in the same monster row (own side only; any face-up or face-down monster counts).*
- **Differs from print:**
  - None found beyond the printed text. The Insect check has no face-up test, so face-down Insects also block the bonus.
- **Suggestion:** If you control no other Insect-Type monsters, this card's ATK and DEF become 1000.
  - New text: “If you control no other Insect-Type monsters, this card's ATK and DEF become 1000.”
  - Skeleton: **PERMANENT** → `STAGE(who=SELF, target=THIS card, stages=-2, condition=no other INSECT monster you control (not in v1))` — missing: STAGE has no condition field in v1, and the no-other-Insect check needs one.
  - Why: Only effect; the stat drop is its identity.
  - Notes: Base is 2000/2000, so -2 stages (-1000 each at 500 per stage) is exact. In-game the Insect check counts face-down monsters too. The printed text does not say this.

### 926 — Burning Land

`BURNING_LAND` · Field Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] On activation, destroys every other Field Spell on either side (including vanilla terrain Field Spells and Seal of Orichalcos), resets the field to Arena, and keeps Burning Land face-up as a continuous card. — *No cost or condition beyond activation. Destruction is by Duel_DestroyZone for each matching card.*
  2. [Turn start] At each turn-start standby, while Burning Land is face-up on the field, the turn player takes 500 LP damage. — *Not negated by Imperial Order or World Suppression (IsBurningLandActiveOnField). Burning Land must be face-up in a backrow zone.*
  - Note: Implemented as a skeleton entry (ON_STANDBY, ON_END_PHASE).
- **Differs from print:**
  - card_hooks.c:479-507 (GetSpellType__Replacement) classifies Burning Land as SPELL_TYPE_NORMAL, with a comment that it can be re-activated while face-up. The re-activation path was not traced, so the printed one-shot activation may not be the only way it runs.
- **Suggestion:** During each Standby Phase, the turn player takes 500 damage.
  - New text: “During each player's Standby Phase: The turn player takes 500 damage.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=SELF, amount=-500)` — missing: ON_STANDBY fires only on the controller's turn, but the printed text needs both players' Standby Phases. ON_STANDBY lists Monster and Continuous S/T only, not Field Spells.
  - Dropped: When activated: destroy any other Field Spells on the field and reset the field (works in-game; terrain change is not in v1)
  - Spin-off: A new Spell that destroys other Field Spells could carry the activation effect.
  - Why: The recurring damage is the card's signature and is kept. The activation is a one-shot field-wipe that needs a terrain change, which v1 cannot express.
  - Notes: In-game the standby damage fires on both players' turns (turn_effect_hooks.c:444). Field Spell kind is inferred. The re-activation path (card_hooks.c:479-507) was not traced, and dropping the activation should be checked against it.

### 927 — Battle Footballer

`BATTLE_FOOTBALLER` · Normal Monster · **No effect (stat card)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - No gameplay logic. The only references are self-check blocks: fusion_duel.c:1120 and 1147 (FusionDuel_SelfCheck) use it as a Chimeratech Overdragon source and assert that recipe is feasible; fusion_recipes.c:317 (FusionRecipes_SelfCheck) asserts it is NOT a fusion material; book_of_moon.c:167 and book_of_taiyou.c:164 use it only as a face-down/face-up test monster.
  - The two fusion self-checks disagree about whether it can be a fusion material. No recipe-table entry for it was found.
- **Suggestion:** No effect (vanilla Normal Monster).
  - New text: “No effect.”
  - Skeleton: — — v1
  - Why: Printed text has no effect, and in-game it is a vanilla monster.
  - Notes: Fusion self-checks disagree: fusion_duel.c:1120 and 1147 use it as a Chimeratech Overdragon source, while fusion_recipes.c:317 asserts it is NOT a fusion material. The designer should resolve this separately. extra.md's ADD_EFFECT rule covers cards whose effect is blocked, and this card never had one, so NO_EFFECT applies under brief rule 5.

### 928 — Dancing Fairy

`DANCING_FAIRY` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At your Standby Phase, if this card is face-up in Defense Position in your monster row, you gain 1000 LP. — *Face-up and isDefending on the active duelist's monster row (Duel_ShouldActivateTurnEffect with requireDefending=TRUE). Does not fire from the opponent's turn.*
- **Differs from print:**
  - None found.
- **Suggestion:** At your Standby Phase, if this card is face-up in Defense Position, gain 1000 LP.
  - New text: “As long as this card is face-up in Defense Position on your side: Gain 1000 LP during each of your Standby Phases.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=SELF, amount=1000)` — missing: Position condition (face-up Defense Position) on ON_STANDBY. v1 has no conditions.
  - Why: Only effect; the LP gain is its identity.
  - Notes: In-game it fires from the turn-start scan, which the code treats as the Standby Phase. Only fires on your turn. Attack-Position twin is Spirit of the Breeze (933).

### 929 — Spirit of the Breeze

`SPIRIT_OF_THE_BREEZE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At your Standby Phase, if this card is face-up in Attack Position in your monster row, you gain 1000 LP. — *Face-up and not defending (Duel_ShouldActivateTurnEffect with requireAttacking=TRUE) on the active duelist's monster row.*
- **Differs from print:**
  - None found.
- **Suggestion:** At your Standby Phase, if this card is face-up in Attack Position, gain 1000 LP.
  - New text: “As long as this card is face-up in Attack Position on your side: Gain 1000 LP during each of your Standby Phases.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=SELF, amount=1000)` — missing: Position condition (face-up Attack Position) on ON_STANDBY. v1 has no conditions.
  - Why: Only effect; the LP gain is its identity.
  - Notes: Same turn-start scan as Dancing Fairy (932). The popup says start of turn; the description says Standby Phase; the code follows scan timing.

### 930 — Drop Off

`DROP_OFF` · Normal Trap · **Already one effect**

- **In-game now (1):**
  1. [Other] When the turn player makes their Draw Phase normal draw, this face-down trap is flipped and destroyed, and the card they just drew is destroyed (sent to the GY). — *Trap must be face-down in the non-turn duelist's backrow; the draw must be the turn player's, during the Draw Phase normal-draw flag; Royal Decree must not be active; the drawn card must still be in hand.*
- **Differs from print:**
  - The printed 'discards' is implemented as Duel_DestroyZone on the drawn card, which sends it to the GY; there is no separate discard routine.
  - The trap is destroyed after it triggers (one-shot). The printed text does not say this.
- **Suggestion:** When your opponent makes their normal draw in their Draw Phase: they discard the card they just drew.
  - New text: “When your opponent makes their normal draw in their Draw Phase: Your opponent discards 1 card they just drew.”
  - Skeleton: **ON_OPP_DRAW_PHASE_DRAW** → `DISCARD(who=OPP, count=1, target=the card just drawn (not in v1))` — missing: Trap trigger on the opponent's Draw Phase normal draw. v1 Traps only get ACTIVATE and ON_OPP_ACTIVATE. DISCARD picks at random, not the card just drawn.
  - Why: Only effect; the trap-on-draw is its identity.
  - Notes: In-game the drawn card is destroyed into the GY (Duel_DestroyZone), not a discard routine, and the trap is one-shot. Card kind Normal Trap is inferred. Draws by card effects do not trigger it, which matches the printed normal-draw wording.

### 931 — Goblin King

`GOBLIN_KING` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (stats)] ATK and DEF are each set to 500 x the number of Fiend-Type monsters on the whole field (both sides), counting this card itself. Alone it is 500/500; with one other Fiend it is 1000/1000.
  2. [Continuous (rule)] Cannot be attacked while its controller has another Fiend-Type monster in the same monster row. — *Any other Fiend in the controller's monster row blocks attacks on this card; face-down Fiends count too (no face-up test).*
  - Note: Implemented as a skeleton entry (PERMANENT).
- **Differs from print:**
  - Stat formula differs from the description: the code counts this card itself and multiplies by 500. This matches the popup, not the description ('excluding this card x 1000').
  - Face-down Fiend monsters count toward both the stat and the attack block (no face-up check).
- **Suggestion:** ATK and DEF are each 500 x the number of Fiend-Type monsters on the field, including this card.
  - New text: “This card's ATK and DEF are each 500 x the number of Fiend-Type monsters on the field (this card included).”
  - Skeleton: **PERMANENT** → `STAGE_PER_COUNT(stages_per_match=1, count_who=BOTH, count_zone=FIELD, {card_kind=MONSTER, type=FIEND})` — v1
  - Dropped: This card cannot be attacked while you control another Fiend-Type monster (conditional rule, works in-game; face-down Fiends count)
  - Why: The Fiend-count stat scaling is the card's archetype role and maps onto STAGE_PER_COUNT.
  - Notes: Printed description says x1000 excluding this card. The popup and code say x500 including this card, so the popup/code version is kept to preserve the in-game number. STAGE_PER_COUNT adds stages to the card's base ATK, but the code sets ATK = 500 x count. Verify the base ATK in card data; the result is off by the base if it is not 0.

### 932 — Granadora

`GRANADORA` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] When placed on a monster zone, its controller gains 1000 LP and the card is flipped face-up. Guarded so it fires once per placement. — *Placement hook (TryActivateGranadoraOnMonsterPlacement) runs on every placement; guard is zone->unk4 != 1 (set to 1 after the heal); ClearZone resets unk4 to 0.*
  2. [When destroyed] If it is destroyed on the field and sent to the GY, its owner takes 2000 LP damage, and the card is then removed from the GY. — *Only when the card was sent from the field (gGraveyardSendWasFromField). Granadora must be the top card of the owner's GY on the scan.*
  - Note: Implemented as a skeleton entry (ON_DESTROYED).
- **Differs from print:**
  - Set vs Summon is not distinguished at placement: sub_80449D8 (code_8043EF4_hooks.c:1606) runs the Granadora hook for any placement, and ActivateGranadoraSummon calls FlipCardFaceUp. Per the code, a face-down Granadora placed by Set would be flipped up and gain 1000 LP. Not verified in-game.
  - There is no separate Flip Summon trigger; a Flip Summon heal would only happen if the card is placed again.
- **Suggestion:** When this card is destroyed and sent to the Graveyard, its owner takes 2000 damage.
  - New text: “When this card is destroyed and sent to the Graveyard: You take 2000 damage.”
  - Skeleton: **ON_DESTROYED** → `CHANGE_LP(who=SELF, amount=-2000)` — v1
  - Dropped: When Normal, Flip or Special Summoned: gain 1000 LP (works in-game on placement, Set included)
  - Spin-off: A new Monster card could carry the +1000 LP on Summon (ON_SUMMON, CHANGE_LP SELF +1000).
  - Why: The self-damage on destruction is the grenade identity and maps directly to ON_DESTROYED.
  - Notes: In-game the 2000 damage happens on the next permanent scan, then the card is popped from the GY. Research notes the placement heal also fires on Set (possible bug). The GY branch needs the card to be sent from the field, which ON_DESTROYED matches.

### 933 — Hyper Hammerhead

`HYPER_HAMMERHEAD` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] After a monster battle in which the battling opponent monster was not sent to the GY, that monster is returned to its owner's hand. Resolved in the battle-resolution hooks, or immediately when there is no battle animation. — *Battle action id 2 or 5 involving this card; the other monster was not destroyed; the owner's hand has an empty slot (checked when marked and again on resolve).*
- **Differs from print:**
  - Timing: the printed 'end of the Damage Step' is approximated by the battle-resolution hooks; if there is no battle animation, the return happens immediately (hyper_hammerhead.c:119-120).
- **Suggestion:** After a battle with this card, if the battling opponent monster is not destroyed: return it to its owner's hand.
  - New text: “At the end of the Damage Step, if an opponent's monster that battled this card is not destroyed: Return that monster to the hand.”
  - Skeleton: **ON_BATTLE_SURVIVED_OPP_MONSTER** → `RETURN_TO_HAND(who=OPP, zone=MONSTERS, count=1, pick=False, target=the battling monster (not in v1), {card_kind=MONSTER})` — missing: No v1 battle trigger for the case where the battling opponent monster survives. RETURN_TO_HAND can only pick by filter, not the battling monster.
  - Why: Only effect; the battle-return is its identity.
  - Notes: Timing is approximated in-game: the return happens in the battle-resolution hooks, and immediately when there is no battle animation (hyper_hammerhead.c:119-120). Trigger is OTHER in the research.

### 934 — Gyaku-Gire Panda

`GYAKU_GIRE_PANDA` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (stats)] ATK = 800 + 500 for each monster on the opponent's monster row, recomputed on each scan. DEF stays at 1600.
  2. [Continuous (rule)] Piercing: when it battles a monster and its ATK is higher than that monster's DEF and the monster is destroyed, the difference is dealt directly to the opponent's LP (or to the player's LP when the opponent attacks with it). — *Battle action id 2 (own attack) or 5 (opponent attack); attackerAtk > defender DEF; the defender must be flagged as sent to the GY.*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Piercing applies only when the defender is destroyed, and the code does not check that the defender is in Defense Position. It subtracts the defender's DEF field (gyaku_gire_panda.c:80-86 and 92-99). By the code, an Attack Position defender that is destroyed would also take the difference. Not verified in-game.
  - Piercing LP is subtracted directly from gDuelLifePoints, bypassing Duel_ChangeLp (no LP-change event).
- **Suggestion:** This card has piercing: if its ATK is higher than the DEF of a monster it battles, inflict the difference as battle damage.
  - New text: “This card has piercing: if its ATK is higher than the DEF of a monster it battles, inflict the difference as battle damage.”
  - Skeleton: **RULE** flags: `PIERCING` — v1
  - Dropped: ATK +500 for each monster on your opponent's side (works in-game; base ATK 800, DEF stays 1600)
  - Spin-off: A new Monster card could carry the per-opponent-monster ATK boost (STAGE_PER_COUNT, 1 stage per OPP monster).
  - Why: Piercing is the cut-through identity of 'Gyaku-Gire' and it is an expressible rule flag.
  - Notes: In-game piercing applies only when the defender is destroyed, and it also applies when the opponent attacks (the printed text covers only own attacks). LP is subtracted directly, with no LP-change event. The defender's position is not checked in-game. RULE status: verify (see 923 notes).

### 935 — Graceful Dice

`GRACEFUL_DICE` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Rolls 1d6. On a roll of 2-6, each monster you control with 1-500 ATK (after stage modifiers) has its ATK multiplied by the roll until end of turn; a roll of 1 changes nothing. DEF is unchanged. The Dice then goes to the GY. — *No cost. Monsters with 0 ATK or more than 500 ATK are skipped. The bonus is added with AddRiryokuAtkDelta and cleared in the end phase.*
- **Differs from print:**
  - The description's 'ATK/DEF gain = roll x 100' does not match the code, which multiplies ATK only by the roll, for monsters with 1-500 ATK. DEF is not changed.
- **Suggestion:** Roll a six-sided die; each monster you control with 500 or less ATK has its ATK multiplied by the roll until end of turn.
  - New text: “Roll a six-sided die. Each monster you control with 500 or less ATK has its ATK multiplied by the result until end of turn.”
  - Skeleton: **ACTIVATE** → `ROLL_D6_MULTIPLY_ATK (not in v1)(who=SELF, multiplier=d6 roll (1 = no change), {card_kind=MONSTER, atk_max=500})` — missing: Dice roll (not in v1). ATK multiply (STAGE is stage-based only). 'Until end of turn' (not in v1).
  - Dropped: Printed version: gain ATK/DEF equal to roll x 100 (not what the code does; the popup version is kept)
  - Why: Only working effect; the popup text matches the code.
  - Notes: Normal Spell kind is inferred. The Spell is destroyed after resolving (DESTROY_SELF auto-added). A roll of 1 changes nothing. Monsters with 0 ATK are skipped in-game.

### 936 — Berserk Gorilla

`BERSERK_GORILLA` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Cannot be placed or switched into Defense Position. If it ends up in Defense (placed, set or flipped), it is forced into face-up Attack Position instead. — *Applies on every placement (InitMonsterZone forces ATK mode); the menu switch is blocked with SFX_FORBIDDEN; the permanent scan re-checks each scan.*
- **Differs from print:**
  - The printed 'if in face-up Defense Position, destroy this card' is NOT implemented. The code switches it to Attack Position instead of destroying it.
  - The printed 'must attack if able' has no enforcement found: no must-attack flag is set for this card.
- **Suggestion:** This card cannot be placed in Defense Position; it is placed in Attack Position instead.
  - New text: “This card cannot be placed or switched to Defense Position. It is placed in Attack Position instead.”
  - Skeleton: **RULE** flags: `CANNOT_BE_IN_DEFENSE_POSITION (not in v1)` — missing: No Defense Position lock flag in the v1 rule flag list.
  - Dropped: If in face-up Defense Position, destroy this card (printed, not implemented); This card must attack if able (printed, not enforced)
  - Why: The position lock is the only working effect, so it is kept.
  - Notes: In-game the lock is enforced in InitMonsterZone, the menu switch is blocked, and the permanent scan re-checks it. RULE status: the trigger now exists (effect-data-system.md#rule-flags); verify the flag in game (the IMPLEMENTED NOW note is out of date).

### 937 — Chaos Greed

`CHAOS_GREED` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Sends itself to the GY, then the activating player draws 2 cards. — *CanActivateChaosGreed: activating player's GY is empty (or holds only Chaos Greed) and their own monster row and backrow hold no other cards. The 4-removed-from-play condition is not checked.*
- **Differs from print:**
  - Printed condition '4 or more of your cards removed from play' is NOT checked. Activation is gated only on empty GY and empty own monster/backrow rows.
  - Field emptiness checks only the activating player's monster and backrow rows; the opponent's cards are ignored.
- **Suggestion:** Draw 2 cards, if you can activate it.
  - New text: “Activate only if 4 or more of your cards are removed from play and your Graveyard is empty. Draw 2 cards.”
  - Skeleton: **ACTIVATE** → `DRAW(who=SELF, count=2)` — missing: Activation condition (4+ own cards removed from play, GY empty). v1 has no conditions, so without it the card is a plain Draw 2.
  - Why: Only effect; the draw is the card's effect.
  - Notes: In-game the gate checks only the activator's GY and own monster/backrow rows, not the removed-from-play count and not the opponent's cards. Runs as a JSON effect script (tools/effect_scripts_manifest.json:551): self-destroy first, then draw 2. DESTROY_SELF is auto-added for spells.

### 938 — Book of Moon

`BOOK_OF_MOON` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Targets 1 face-up monster on either side of the field (player picks with cursor), turns it face-down in Defense Position, then the Book itself is destroyed/sent to GY. — *No LP cost. Valid target = monster in a monster zone that passes Duel_SpellMayTargetMonsterZone (spell-target immunities such as Forbidden Dress or Amazoness Scouts block it) and is face-up, or is in attack position (isDefending == FALSE, even if the internal isFaceUp flag is 0). Face-down Defense Position monsters are not valid. If no valid target exists the activation is refused (SFX_FORBIDDEN). Resolution goes through Duel_TryResolveSpellThroughTraps, so a trap can respond first.*
- **Differs from print:**
  - AI target selection is not in src_custom: EffectBookOfMoon has no AI branch and reads gSpellEffectData row1/col1 set elsewhere. How the AI picks its target was not verified.
  - Attack-position monsters are accepted as targets even when their internal isFaceUp flag is 0 (comment in book_of_moon.c:25 says this is intentional for the end-of-turn flip representation).
- **Suggestion:** Change 1 face-up monster to face-down Defense Position; the Book goes to the GY.
  - New text: “Target 1 face-up monster on the field; change that target to face-down Defense Position.”
  - Skeleton: **ACTIVATE** → `NEW:CHANGE_POSITION(who=BOTH, zone=MONSTERS, count=1, pick=True, to=FACE_DOWN_DEFENSE, {face_up_only})` — missing: NEW:CHANGE_POSITION action (set a face-up monster to face-down Defense Position). Not in the v1 action list. Everything else (target, Book to GY) is v1.
  - Why: It is the only effect and the card's identity (a single-target position-change Spell). Keeping it costs one new action.
  - Notes: Target gates (Forbidden Dress, Amazoness Scouts) must still apply. Attack-position monsters are valid targets today; the designer should confirm that is intended. Normal vs Quick-Play is not in the data.

### 939 — Burning Algae

`BURNING_ALGAE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [When destroyed] When it is the top card of its owner's Graveyard, the owner's opponent gains 1000 LP, and the card is removed from the Graveyard. — *Must be the top GY card of either duelist. No 'sent from the field' check, so any way of reaching the GY qualifies. Resolves on the next permanent-effect scan.*
- **Differs from print:**
  - Timing: the effect fires on the next permanent-effect scan, not at the instant the card is sent to the GY.
- **Suggestion:** When this card is sent to the Graveyard, the opponent gains 1000 LP.
  - New text: “When this card is sent to the Graveyard: Your opponent gains 1000 LP.”
  - Skeleton: **ON_DESTROYED** → `CHANGE_LP(who=OPP, amount=1000)` — v1
  - Why: Only effect; it is the card's identity, and ON_DESTROYED already covers monsters.
  - Notes: Trigger gap: ON_DESTROYED covers destruction only. The printed 'sent to the Graveyard' also covers tribute, discard and mill, which the v1 trigger does not. Minor. In-game it fires on the next permanent-effect scan, and the card is then removed from the GY.

### 940 — Darklord Marie

`DARKLORD_MARIE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Turn start] While it is the top card of its owner's Graveyard, at the owner's Standby Phase, the owner gains 200 LP. — *Only the active duelist's GY top card is scanned (turnRow 6). No shouldActivate check. Fires once per turn because the turn-start scan runs once.*
- **Differs from print:**
  - 'Once per turn' has no flag. It relies on the single turn-start scan.
  - The card must be the TOP card of the Graveyard (the scanner reads only the graveyard slot). A Marie buried under another GY card does not heal.
- **Suggestion:** Once per turn, during your Standby Phase while this card is in the Graveyard: gain 200 LP.
  - New text: “Once per turn, during your Standby Phase, while this card is in your Graveyard: You gain 200 LP.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=SELF, amount=200)` — missing: ON_STANDBY fires only while the card is face-up on the field. This needs it to fire from the Graveyard (top card).
  - Why: Only effect; the GY heal is its identity.
  - Notes: In-game 'once per turn' comes from the single turn-start scan, and the card must be the top GY card (a buried Marie does not heal). Source: turn_effects/darklord_marie.c.

### 941 — Fenrir

`FENRIR` · Effect Monster · **Already one effect**

- **Summon procedure:** Cannot be Normal Summoned or Set (CardRequiresSpecialSummonOnly). Special Summon from hand only, when the TOP card of your Graveyard is a WATER monster and you have an empty monster zone; the cost is removing that one card from the GY, not 2 WATER monsters.
- **In-game now (1):**
  1. [Battle destruction] When it destroys an opponent's monster by battle, the opponent skips their next Draw Phase. — *Battle action id 2 or 5 with the destroyed-monster flag set for the opponent. The skip is a single pending slot, consumed in the draw phase.*
- **Differs from print:**
  - Summon cost differs from the printed text: the code checks only that the TOP GY card is a WATER monster, then pops one card from the GY. Printed text says remove 2 WATER monsters from the GY. The popped card is not banished; it is simply removed from the GY array (GraveyardExpand_PopFixed).
  - Summon restriction is by code list (code_8043EF4_hooks.c:398-401); it covers Normal Summon and Set.
- **Suggestion:** When this card destroys an opponent's monster by battle, the opponent skips their next Draw Phase.
  - New text: “When this card destroys an opponent's monster by battle: Your opponent skips their next Draw Phase.”
  - Skeleton: **ON_BATTLE_DESTROYS_MONSTER** → `SKIP_DRAW_PHASE (not in v1)(who=OPP, count=1)` — missing: Battle-kill trigger (same gap as 916) and a SKIP_DRAW_PHASE step (no v1 action).
  - Why: Only effect; the draw skip is its identity.
  - Notes: Summon procedure (not an effect): cannot be Normal Summoned or Set; Special Summon from hand only. Printed cost is removing 2 WATER monsters from the GY. The code checks only that the top GY card is a WATER monster and pops one card. This is complicated; simplifying the cost is a designer call and was not changed here. The skip is a single pending slot in-game.

### 942 — Magical Merchant

`MAGICAL_MERCHANT` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] From the Effect menu, excavates the top of your Deck: non-Spell/Trap cards go to the GY until the first Spell/Trap, which is added to your hand. If no Spell/Trap remains, the entire Deck goes to the GY. — *Monster must be in your own monster row; the Deck must not be exhausted; if a Spell/Trap remains in the Deck, the hand must have an empty slot. Usable once per card (EFFECT_USAGE_ONCE, effectExhausted), not once per turn.*
- **Differs from print:**
  - The printed FLIP trigger is not implemented: no flip-summon hook for this card was found. It is only activated from the Effect menu.
  - Printed text does not say what happens if no Spell/Trap is in the Deck. The code sends the whole Deck to the GY.
- **Suggestion:** FLIP: Excavate your Deck until a Spell/Trap is found, add it to your hand, and send the other excavated cards to the GY.
  - New text: “FLIP: Excavate cards from the top of your Deck until you find a Spell/Trap. Add it to your hand; send the others to the GY.”
  - Skeleton: **ON_FLIP** → `SEARCH(count=1, {card_kind=SPELL_OR_TRAP})` → `SEND_EXCAVATED_TO_GY (not in v1)(who=SELF, until=first Spell/Trap)` — missing: ON_FLIP trigger (not implemented). Excavate-until-match: SEARCH takes the first match but cannot send the cards above it to the GY, and MILL counts a fixed number.
  - Why: Only effect; the excavation is its identity.
  - Notes: In-game it is an IGNITION effect (Effect menu, usable once per card), not a flip trigger. If the designer accepts IGNITION, the trigger is available now; the excavate step is still missing. Printed text is silent when no Spell/Trap is left; in-game the whole Deck goes to the GY.

### 943 — Raregold Armor

`RAREGOLD_ARMOR` · Equip Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Equips to a target monster (no stat changes; 0 stages). The equip link is registered and the Armor stays on the field as a continuous card. — *Target must pass Duel_IsMonsterZoneTarget; the activation can be responded to through traps (Duel_TryResolveSpellThroughTraps). Negated by Imperial Order via IsActiveDynamicEquipSpellZone.*
  2. [Continuous (rule)] While the equipped monster is on the field and the Armor's controller is the defender, the opponent's attacks may only target the equipped monster, and direct attacks are blocked. — *Equip link active and the spell zone face-up and locked; the defender must be the spell's controller; the equipped monster must still be a monster.*
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - The effect accepts any monster-zone target (Duel_IsMonsterZoneTarget). Restriction to the Armor controller's own monsters was not found in the effect code; the targeting UI was not traced.
  - When the equipped monster leaves, the link is discarded and the spell zone is cleared (dynamic_equip.c:134-145, 573-578). Where the Armor goes (GY) was not verified.
- **Suggestion:** While you control the equipped monster, your opponent can only attack that monster.
  - New text: “While you control the equipped monster, your opponent can only attack that monster (no direct attacks).”
  - Skeleton: **RULE** flags: `ONLY_ATTACKABLE_WHILE_EQUIPPED (not in v1)` — missing: No v1 rule flag restricts the opponent's attack targets. Equip itself is also missing (Equip Spells are not in v1).
  - Dropped: Equip activation: attach to a monster you control (treated as the card's mechanism, see notes)
  - Why: The protection is the lasting effect of the Armor. The equip is the Equip Spell card type's mechanic, not a separate effect.
  - Notes: Designer call: the equip attach is structural, so it is treated as the card's mechanism and not as an effect. Without equip the protection cannot attach, so the designer should confirm this reading. In-game equip accepts any monster-zone target (own monster not checked), the link clears when the monster leaves, and where the Armor goes is unverified. Imperial Order negates the equip.

### 944 — Spirit Reaper

`SPIRIT_REAPER` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] Cannot be destroyed by battle.
  2. [Other] When this card's battle damage reduces an opponent's LP, the damaged player discards 1 random card from their hand. — *Battle action where the Reaper is the attacker (ids 1, 2, 4 for the player; 5, 6 for the opponent); the damaged duelist must have a card in hand. Detected by LP drop during the battle.*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - The printed 'after resolving a card effect that targets this face-up card, destroy this card' is NOT implemented. SPIRIT_REAPER appears in code only in the battle-immunity list, the battle-damage discard, and self-check code.
  - Battle-damage detection is any LP loss in the battle action, so it cannot tell a direct attack from other LP loss in the same action (for example, piercing).
- **Suggestion:** This card cannot be destroyed by battle.
  - New text: “This card cannot be destroyed by battle.”
  - Skeleton: **RULE** flags: `CANNOT_BE_DESTROYED_BY_BATTLE` — v1
  - Dropped: When its direct attack inflicts battle damage: the opponent discards 1 card at random (works in-game; kept on Reaper on the Nightmare, 921); After resolving a card effect that targets it while face-up, destroy this card (not implemented)
  - Spin-off: The direct-attack discard is already on Reaper on the Nightmare (921); no new card needed.
  - Why: Battle immunity is an expressible rule flag that works in-game, so it fits the one-effect rule. The discard is assigned to 921.
  - Notes: RULE status: the trigger now exists (effect-data-system.md#rule-flags); verify the flag in game (the IMPLEMENTED NOW note is out of date). In-game battle-damage detection is any LP loss in the battle action, so it cannot separate a direct attack from other LP loss. The targeted self-destroy is a grep-based conclusion (medium confidence).

### 945 — Thunder Crash

`THUNDER_CRASH` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Destroys every monster the activating player controls, then the opponent takes 300 LP damage for each monster destroyed; the spell goes to the GY. — *Can be negated by a trap response (the spell handles its own trap response, spell_effect_hooks.c:82). Destroyed count = monsters before minus monsters after on the activator's row.*
- **Differs from print:**
  - None found.
- **Suggestion:** Destroy all monsters you control; the opponent takes 300 damage for each monster destroyed.
  - New text: “Destroy all monsters you control. Inflict 300 damage to your opponent for each monster destroyed.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=SELF, zone=MONSTERS, count=ALL, pick=False, {card_kind=MONSTER})` → `CHANGE_LP(who=OPP, amount=-300 x monsters destroyed)` — missing: CHANGE_LP amount is fixed; v1 has no 'per destroyed monster' LP step.
  - Why: Only effect; the destroy-and-burn is its identity.
  - Notes: In-game the count is monsters before minus after on the activator's row, so a monster removed mid-resolution by another effect would be miscounted. A trap response can negate it. Script: tools/effect_scripts_manifest.json:587. Normal Spell kind is inferred.

### 946 — Torpedo Fish

`TORPEDO_FISH` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While the field is Umi (gDuel.field == FIELD_UMI), this monster cannot be selected by Spell effects that target monster zones; it is immune to targeting Spells. — *Only active when gDuel.field == FIELD_UMI and the monster is in a monster row (turn rows 1-2).*
- **Differs from print:**
  - Printed text says 'unaffected by any Spell Cards'. The code only feeds the immunity into Duel_ZoneIsImmuneToSpellEffects, which is used by Duel_SpellMayTargetMonsterZone (duel_helpers.c:3365). Non-targeting Spell effects (board-wide destruction, for example) were not traced and may still affect it.
  - Checks gDuel.field == FIELD_UMI, not for a face-up Umi card. Equivalent if only the Umi field spell sets that field value.
- **Suggestion:** Immune to Spell Cards while Umi is face-up on the field.
  - New text: “While Umi is face-up on the field, this card is unaffected by any Spell Cards.”
  - Skeleton: **RULE** — missing: Conditional RULE: v1 rule flags have no condition, so 'only while Umi is face-up' cannot be expressed. UNTARGETABLE is unconditional and blocks all targeting, not only Spell targeting. The RULE trigger itself now exists (effect-data-system.md#rule-flags).
  - Why: The only effect and the card's whole identity. It already works in-game through a bespoke passive.
  - Notes: The code only covers targeting Spells (Duel_SpellMayTargetMonsterZone). Non-targeting Spell effects were not traced, so the printed 'unaffected' may be broader than what the code does. The Umi check is gDuel.field == FIELD_UMI.

### 947 — Seven Tools of the Bandit

`SEVEN_TOOLS_OF_THE_BANDIT` · Counter Trap · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] When the opponent activates a Trap Card, negates the activation and destroys the activated trap; Seven Tools itself is destroyed as the trap's own zone. — *Triggers only when the activation origin is a Trap card (trigger switch sets trapCardId for TRAP_SEVEN_TOOLS_OF_THE_BANDIT only for TYPE_GROUP_TRAP origins). No LP cost is checked or paid.*
- **Differs from print:**
  - The 'Pay 1000 LP' cost is not implemented. Nothing in the trigger (trap_effect_hooks.c:254-260), the dispatch (trap_effects_hooks.c:228-233) or EffectSevenToolsOfTheBandit (seven_tools_of_the_bandit.c:24-35) touches Life Points, so the activation is free.
- **Suggestion:** Counter the opponent's Trap activation: pay 1000 LP, negate it and destroy it.
  - New text: “When a Trap Card is activated: Pay 1000 LP; negate the activation, and if you do, destroy it.”
  - Skeleton: **ON_OPP_ACTIVATE** → `CHANGE_LP(who=SELF, amount=-1000)` → `NEGATE()` — missing: ON_OPP_ACTIVATE only sees Spell activations; it needs a Trap-activation window. There is also no pay-or-skip gate: the CHANGE_LP step is charged unconditionally, and NEGATE should run only if the LP was paid.
  - Why: The only effect, and the counter-negate is the signature. The LP cost is printed and makes it a real counter rather than a free one.
  - Notes: The current code is free: no LP is checked or paid. Adding the 1000 LP cost is a behaviour change that the designer should confirm. The current trigger is opponent-only, while the printed text says 'a Trap Card is activated'; ON_OPP_ACTIVATE matches the current behaviour. Subtype 'Counter Trap' is inferred.

### 948 — Rivalry of Warlords

`RIVALRY_OF_WARLORDS` · Continuous Trap · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Each monster row may hold only one monster type: the type of its leftmost monster is kept, and every other monster on that row (face-up or face-down) is sent to the GY. Activates automatically when a face-down Rivalry sits on a row with 2+ types, and is re-checked after field changes. — *Face-down Rivalry in a backrow flips up automatically if either player's monster row has more than one type (no choice). Also activated normally via the spell/trap effect path.*
- **Differs from print:**
  - Printed text says 'face-up monsters'. MonsterZoneHasWrongTypeForSingleTypeLock (duel_helpers.c:2257-2278) has no isFaceUp check, so face-down monsters of the wrong type are also destroyed.
  - The kept type is the type of the leftmost monster on that row (lowest column), not a choice by the owner (duel_helpers.c:2272).
- **Suggestion:** Each player may control only one type of monster; all other face-up monsters they control go to the GY.
  - New text: “Each player can only control 1 Type of monster. Send all other face-up monsters they control to the GY.”
  - Skeleton: **PERMANENT** — missing: No filter for 'monsters NOT of the kept type' (filter keys have no type_not), and no per-row 'keep the leftmost type' rule. A continuous per-row type-lock action is needed, re-checked on each field refresh.
  - Why: The only effect. The one-type-per-row rule is the card's identity and already works in-game as a continuous trap that flips up by itself.
  - Notes: The printed text says face-up monsters; the current code also destroys face-down ones (no isFaceUp check at duel_helpers.c:2257-2278). The new text follows the printed text. The kept type is the leftmost monster's type, not an owner choice; the printed text does not say how the type is picked.

### 949 — Ring of Destruction

`RING_OF_DESTRUCTION` · Normal Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] Automatic trigger: after a monster is placed during the opponent's turn (WhoseTurn()==DUEL_OPPONENT), if a face-down Ring is on the field and some opponent monster has original ATK <= the opponent's LP, the Ring activates by itself and destroys the highest-ATK eligible monster. The Ring's controller then takes that ATK as damage and the opponent takes the same amount. — *Ring must be face-down; Royal Decree must not be active; target must not be immune to spell effects; the damage pair is applied only if the target was destroyed and both players survive.*
  2. [Activate] Manual activation during the opponent's turn: the owner picks the target with the cursor (starts on the highest-ATK eligible monster) and the Ring resolves the same way as the automatic path. — *Requires WhoseTurn()==DUEL_OPPONENT and an eligible target (CanActivateRingOfDestruction). Reached through the backrow action handler (code_8043EF4_hooks.c:1353-1367) and the Executor Makyura trap-from-zone path (executor_makyura.c:176-185).*
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - Automatic path chooses the highest-ATK eligible monster with no player choice; the printed text implies the owner targets. The owner only chooses when activating manually.
  - Automatic trigger fires on any monster placement during the opponent's turn, not on a specific summon event.
  - Manual activation's exact gate through HandlePlayerBackrowAction was not fully traced. The only checks confirmed are CanActivateRingOfDestruction and FieldHasRingOfDestructionTarget.
- **Suggestion:** Manual activation on the opponent's turn: destroy 1 face-up opponent monster with ATK <= their LP; both players take its original ATK as damage.
  - New text: “Opponent's turn: Destroy 1 face-up opponent monster with ATK <= their LP; you and they each take damage equal to its original ATK.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER, face_up_only})` → `CHANGE_LP(who=SELF, amount=-ORIG_ATK_OF_DESTROYED (not in v1))` → `CHANGE_LP(who=OPP, amount=-ORIG_ATK_OF_DESTROYED (not in v1))` — missing: (1) The 'ATK <= their LP' target condition: filters are static and cannot compare to LP. (2) Damage equal to the destroyed monster's original ATK: CHANGE_LP takes a fixed amount only. (3) 'Only during your opponent's turn' is an activation condition, which v1 does not have.
  - Dropped: Automatic activation: the Ring fires by itself when a monster is placed on the opponent's turn, choosing the highest-ATK eligible monster with no player choice. Not printed.
  - Why: The printed effect is the owner-targeted manual activation. The automatic path is a deviation from the printed text and would be a second effect.
  - Notes: Subtype 'Normal Trap' is inferred. The Ring leaves the field after resolving, so its once-per-turn limit comes from that. The manual path's gate was not fully traced (only CanActivateRingOfDestruction and FieldHasRingOfDestructionTarget were confirmed).

### 950 — Sasuke Samurai #2

`SASUKE_SAMURAI_2` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Pay 800 LP to block the opponent's Trap Cards until the End Phase: inactive-backrow traps cannot be activated, chain-triggered, or set off by attacks. *(once per turn)* — *Cost: 800 LP. CanActivate requires the turn player to have at least 800 LP. Once per turn enforced by the monster usage table (ONCE_PER_TURN), marked before the handler runs (monster_effect_hooks.c:1489).*
  - Note: Confirmed bug: Duel_ChangeLp(WhoseTurn(), ...) passes a fixed player index to a turn-relative call, so on the AI's turn the human pays the 800 LP (sasuke_samurai_2.c:43).
- **Differs from print:**
  - Printed description says Spell AND Trap Cards cannot be activated. The block flag (gSasukeSamurai2InactiveBackrowTrapBlock) is only checked in trap paths, and no spell path checks it, so Spells are not blocked. Only the opponent's (inactive backrow) Traps are blocked.
  - Probable sign error: ActivateSasukeSamurai2Effect calls Duel_ChangeLp(WhoseTurn(), -800, TRUE) (sasuke_samurai_2.c:43). WhoseTurn() returns DUEL_PLAYER(0)/DUEL_OPPONENT(1), but Duel_ChangeLp takes turn-relative duelists (ACTIVE=0, INACTIVE=1; see duel_helpers.c:608-616). On the AI's turn the 800 LP is taken from the player, not from the AI. The affordability check (lines 27-30) uses the AI's LP.
  - The Main Phase restriction is not checked in the handler; it depends on the monster effect menu.
- **Suggestion:** Once per turn in your Main Phase, pay 800 LP: Spell and Trap Cards cannot be activated until the End Phase.
  - New text: “Once per turn, during your Main Phase: Pay 800 LP. Until the End Phase, Spell and Trap Cards cannot be activated.”
  - Skeleton: **IGNITION** → `CHANGE_LP(who=SELF, amount=-800)` → `LOCK_ACTIVATIONS (not in v1)(who=BOTH, zone=SPELL_TRAP, until=END_PHASE)` — missing: A duration lock on Spell and Trap activations until the End Phase (v1 has no lock or 'until end of turn' step). Also no 'can afford 800 LP' check, and no Main Phase condition.
  - Why: The only effect. Its once-per-turn LP-for-lock is the card's identity, and IGNITION gives the once-per-turn limit for free.
  - Notes: Current code blocks only the opponent's inactive-backrow Traps, not Spells. The research reports a probable sign error: Duel_ChangeLp(WhoseTurn(), -800) takes LP from the wrong side on the AI's turn. The who SELF step avoids that. The Main Phase restriction is not checked in the handler.

### 951 — Sasuke Samurai #3

`SASUKE_SAMURAI_3` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] When Sasuke Samurai #3 inflicts non-zero battle damage on a player, that player draws cards until they have 7 cards in hand (no draw if they already have 7 or more). Works for attacks by either side. — *Battle damage must actually reduce LP (damage != 0). Resolved after the battle animation; resolves immediately only when no animation is running.*
- **Suggestion:** When this card inflicts battle damage, the opponent draws until they have 7 cards in hand.
  - New text: “When this card inflicts battle damage to your opponent's Life Points, your opponent draws cards until they have 7 cards in hand.”
  - Skeleton: **ON_BATTLE_DAMAGE (not in v1)** → `DRAW(who=OPP, count=UNTIL_HAND_SIZE_7 (not in v1))` — missing: A battle-damage trigger (v1 has only battle-destroyed triggers). A 'draw until hand size is 7' count (DRAW takes a number or ALL). Damage must be non-zero.
  - Why: The only effect. Its draw-until-7 is the printed signature, and it already works in-game.
  - Notes: The current code draws for the duelist who took the damage, on either side's attack (sasuke_samurai_3.c:99). The printed text says 'your opponent', i.e. the opponent of the card's controller, so the current behaviour is broader than the printed text. The new text follows the printed text. Draws use Duel_DrawCardsUntilHandSize(..., 7, TRUE).

### 952 — Servant of Catabolism

`SERVANT_OF_CATABOLISM` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Can declare a direct attack, whatever the opponent's monsters are. — *Any Servant of Catabolism passes the direct-attack gate. The other direct-attack blockers (forced attacks, Chimeratech Overdragon) still apply.*
  - Note: Converted on this branch to a skeleton RULE entry (tools/effect_scripts_manifest.json): DIRECT_ATTACK; the per-card list entry / bespoke file was removed.
  - Note: The AI can now attack directly with it too; before, only the player's attack path knew the rule.
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - CanServantOfCatabolismAttackDirectly is only called from the player's attack-targeting path (code_8043EF4_hooks.c:1810). No AI direct-attack path was found calling it, so the AI may not use this passive.
- **Suggestion:** This monster may attack the opponent's Life Points directly.
  - New text: “This monster may attack your opponent's Life Points directly.”
  - Skeleton: **RULE** flags: `DIRECT_ATTACK` — v1
  - Why: The only effect, and it is exactly a DIRECT_ATTACK rule flag, so it fits v1 as written.
  - Notes: The RULE entry exists (`DIRECT_ATTACK` in tools/effect_scripts_manifest.json). Before this branch the AI direct-attack path did not call the passive; it does now. Forced attacks and Chimeratech Overdragon still block it, and Gravekeeper's Servant and Toll costs still apply. Converted on this branch to a RULE entry.

### 953 — Man-Thro-Thro

`MAN_THRO_TRO` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Tribute one Normal-color monster you control (not a token, not Ojama Trio monster form) and inflict 800 damage to the opponent. The player selects the tribute with the cursor; the AI tributes its first valid monster. — *Cost: one Normal-color monster on your monster row (COLOR_NORMAL; Man-Thro-Thro itself is excluded because it is not Normal). Cannot be used if there is no valid tribute. No once-per-turn limit (usage MULTIPLE_PER_TURN).*
  - Note: Confirmed bug: on the AI's turn the 800 damage targets ACTIVE_DUELIST, which is the AI itself (man_thro_tro.c:58).
- **Differs from print:**
  - On the AI's turn the 800 damage goes to the AI itself. ApplyManThroTroDamage (man_thro_tro.c:58) uses 'WhoseTurn()==DUEL_PLAYER ? INACTIVE_DUELIST : ACTIVE_DUELIST'. On the AI's turn ACTIVE_DUELIST is the AI, so the AI damages itself. This is the same inverted expression documented for Amazoness Archer (documentation/custom-card-streamlining.md:708). The player-turn branch is correct.
- **Suggestion:** Tribute 1 Normal monster you control: inflict 800 damage to the opponent's LP.
  - New text: “By Tributing 1 Normal Monster (except a Token) on your side of the field, inflict 800 points of damage to your opponent's Life Points.”
  - Skeleton: **IGNITION** → `TRIBUTE_COST (not in v1)(who=SELF, zone=MONSTERS, count=1, {card_kind=MONSTER, exclude_self})` → `CHANGE_LP(who=OPP, amount=-800)` — missing: Tribute as a cost (costs other than LP are not in v1). The 'Normal-color, non-token' filter is also missing: attribute is not color, and there is no token filter.
  - Why: The only effect. Tribute-for-800 is the signature, and IGNITION gives it no once-per-turn limit, which matches the printed text.
  - Notes: The current code damages the AI itself on the AI's turn (man_thro_tro.c:58; the same inverted expression as Amazoness Archer). The who OPP step fixes that. The tribute is always taken from the player's monster row on the player's turn.

### 954 — Level Limit Area B

`LEVEL_LIMIT_AREA_B` · Continuous Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] While face-up, every face-up Level 4+ monster on both sides is forced into Defense Position. Monsters placed while it is active and are Level 4+ go to Defense Position too. — *Level from SetCardInfo (monsters only). Not active while Imperial Order negates Spells. Re-enforced after every field change and on monster placement.*
  2. [Continuous (rule)] Level 4+ monsters cannot declare attacks, and cannot be changed into Attack Position while this is face-up. — *Applies to both sides' Level 4+ monsters while the Spell is face-up and not negated.*
  - Note: Implemented as a skeleton entry (PERMANENT).
- **Differs from print:**
  - Printed text only says 'change to Defense Position'. The code also bans attacks by Level 4+ monsters (level_limit_area_b.c:50-51) and bars moving them into Attack Position (level_limit_area_b.c:31, monster_effect_hooks.c:2399, ai_attack_hooks.c:188). These extra restrictions are not in the printed text.
- **Suggestion:** Continuous Spell: all face-up Level 4 or higher monsters on both sides are changed to Defense Position.
  - New text: “Change all face-up Level 4 or higher monsters to Defense Position.”
  - Skeleton: **PERMANENT** → `CHANGE_POSITION (not in v1)(who=BOTH, zone=MONSTERS, target=SET_DEFENSE, count=ALL, {card_kind=MONSTER, level_min=4, face_up_only})` — missing: A position-change step (set to Defense Position). It must re-apply on every field change and on monster placement. level_min is in the filter keys, so the filter itself is fine.
  - Dropped: Level 4+ monsters cannot declare attacks, and cannot be changed to Attack Position. Not in the printed text; a second effect in the code.
  - Spin-off: Optional: a separate Continuous Spell or Trap that stops face-up Level 4+ monsters from attacking. That is the code's second effect and is a bigger lock than the printed one. Borderline; designer's call.
  - Why: The printed effect is the forced Defense Position change. The attack ban is extra and is the riskier of the two, so it is dropped.
  - Notes: The two effects are verified in the code (level_limit_area_b.c:31-51, 104-124; duel_attack_restrictions.c:46; ai_attack_hooks.c:188). Activating from the Spell zone sets the zone via Duel_ActivateContinuousZone.

### 955 — Spirit Ryu

`SPIRIT_RYU` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Damage calculation] In any monster-vs-monster battle, Spirit Ryu gets +1000 ATK for that battle (only ATK, only the pending battle action) when the opposing monster is NOT a Dragon. — *No discard cost. Monster-vs-monster battle types only (sActionData ids 1, 2, 5, 6). Opposing card must not be TYPE_DRAGON.*
- **Differs from print:**
  - No Dragon discard cost. The bonus is automatic, and the condition is inverted: it is granted when the opposing monster is NOT a Dragon and withheld against Dragons (spirit_ryu.c:56-63).
  - Only ATK is boosted (playerCardAtkOrLifePointsMod / opponentCardAtkOrLifePointsMod). DEF is not boosted, though the printed text says ATK/DEF.
  - Duration is the battle only (pending-action modifier), not 'until the end of the Battle Phase'.
  - No Battle Step or quick-effect timing check. The bonus also applies when Spirit Ryu is the defender.
- **Suggestion:** During the Battle Step, when this card battles: discard 1 Dragon; this card gains 1000 ATK/DEF until the end of the Battle Phase.
  - New text: “Battle Step, if this card battles: You can discard 1 Dragon monster; this card gains 1000 ATK/DEF until the end of the Battle Phase.”
  - Skeleton: **ON_BATTLE (not in v1)** → `DISCARD (cost, not in v1)(who=SELF, count=1, {card_kind=MONSTER, type=DRAGON})` → `STAGE(who=SELF, target=THIS, stages=2)` — missing: A Battle Step quick-effect trigger (no battle trigger in v1). Discard-a-Dragon as a cost: DISCARD is random and not a chosen cost. A 'until the end of the Battle Phase' duration: STAGE has no duration.
  - Why: The only effect. The printed discard-a-Dragon for +1000 is the signature. The in-game version is an inverted rider, so the printed version is kept.
  - Notes: STAGE 2 = +1000 ATK and DEF, exact (1 stage = 500 ATK/DEF), so no rounding. The current code gives +1000 ATK only, with no discard, and only when the opposing monster is NOT a Dragon (spirit_ryu.c:56-63), which is inverted from the printed intent. If the designer wants a version that works today, that is the one to use, but it is not the printed effect.

### 956 — Amazoness Tiger

`AMAZONESS_TIGER` · Effect Monster · **Split (3 → 1)**

- **In-game now (3):**
  1. [Continuous (stats)] ATK = 1100 + 400 x the number of Amazoness-named monsters on its side of the field (the Tiger counts itself, and face-down Amazonesses also count), so it is 1500 ATK alone. DEF stays 1500. Result is clamped by Duel_ClampStat.
  2. [Continuous (rule)] While a face-up Amazoness Tiger is on a side, the opposing player cannot attack any face-up Amazoness monster on that side other than the Tiger itself. — *Checks the Tiger on the same fixed monster row as the target; only face-up targets are protected.*
  3. [Continuous (rule)] Only one face-up Amazoness Tiger per side. When a Tiger is placed face-up, any other face-up Tiger on that side is destroyed (the newly placed one stays). On later field changes, the first face-up Tiger found (lowest column) stays and any other face-up Tiger on that side is destroyed. — *Uniqueness counts only face-up Tigers (IsTigerUniquenessActive). Destroyed cards go to their controller's GY. Shows effect text type 2 on the placement path.*
  - Note: Implemented as a skeleton entry (PERMANENT).
- **Differs from print:**
  - Popup says 'the duplicate will be destroyed'. Code destroys the EXISTING face-up Tiger on the side and keeps the newly placed one, so the duplicate that dies is the older one. Only the field-change path keeps the lowest-column Tiger.
  - Uniqueness is per side (you control), not global; a set (face-down) Tiger does not count for uniqueness but still counts for the ATK bonus of Amazonesses.
- **Suggestion:** Gains ATK for each Amazoness monster you control (1 stage per Amazoness, counting this card).
  - New text: “This card gains 500 ATK for each Amazoness monster you control.”
  - Skeleton: **PERMANENT** → `STAGE_PER_COUNT(stages_per_count=1, count_who=SELF, count_zone=FIELD, target=THIS card, {name_contains=Amazoness})` — v1
  - Dropped: Opponent cannot attack face-up Amazoness monsters except this card (CONTINUOUS_RULE). No v1 rule flag covers 'opponent cannot attack an archetype'.; 'You can only control 1': destroys the other face-up Tiger on your side (uniqueness). Not a v1 action; a control limit, not a skeleton effect.
  - Spin-off: Opponent-cannot-attack-Amazonesses lock: a future Amazoness support monster, once a rule flag for it exists.
  - Why: The ATK growth is the Tiger's body effect that already works in-game and is the only one expressible in v1 (PERMANENT + STAGE_PER_COUNT).
  - Notes: Rounding: printed 400 ATK per Amazoness rounds to 1 stage (500). Card data base ATK is 1100 (alone = 1500 today). With 500 per card including itself, a lone Tiger is 1600 unless base ATK is set to 1000 (1000 + 1 stage = 1500). Designer call; base ATK is a data change.

### 957 — Blast Held by a Tribute

`BLAST_HELD_BY_A_TRIBUTE` · Normal Trap · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] When a Tribute Summoned monster of the opponent declares an attack, destroys every face-up Attack Position monster the attacking side controls (God cards excluded, the attacker included). If at least one was destroyed, the attacking side takes 1000 damage. The trap then goes to the GY. — *Attacker must be a monster that was Tribute Summoned (marked on placement in gTributeSummonedMonsterMask*). The trap must be face-down in the defender's backrow.*
- **Suggestion:** When an opponent's Tribute Summoned monster declares an attack: destroy their face-up Attack Position monsters; if you do, they take 1000 damage.
  - New text: “When an opponent's Tribute Summoned monster attacks: Destroy their face-up Attack Position monsters; if you do, they take 1000 damage.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=OPP, zone=MONSTERS, count=ALL, pick=False, {card_kind=MONSTER, face_up_only})` → `CHANGE_LP(who=OPP, amount=-1000)` — missing: An attack-declaration trigger (v1 ACTIVATE is the normal trap window, with no attacker check). 'Tribute Summoned' attacker condition. 'Attack Position' filter (no position key). The damage is conditional on at least one destroyed. God-card exclusion has no filter key.
  - Why: The only effect. Its signature is the mass-destroy of attackers' monsters on a Tribute Summon attack, which already works in-game.
  - Notes: Subtype 'Normal Trap' is inferred. The damage goes to the attacking side (ACTIVE_DUELIST). The research did not confirm whether the destroyed attacker still deals damage, and the attack itself is not explicitly negated in this file.

### 958 — D.D. Warrior

`D_D_WARRIOR` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] After a monster-vs-monster battle involving D.D. Warrior (ATK vs ATK, or attack into a Defense Position monster), both D.D. Warrior and the other monster are banished, whatever the battle result. — *Both battlers must be monster cards and still be in the expected zones (ZoneMatchesBattleCard). Skipped if the duel is over.*
- **Differs from print:**
  - Banish is applied after the battle resolves (ResolveDDWarriorBattleEffect), which is the closest the code gets to 'after damage calculation'.
  - The activated_effects/d_d_warrior.c file is a stub: CanActivate always returns FALSE and ActivateD_D_WARRIOREffect only shows text, so there is no Effect-menu entry. The whole effect is the battle hook.
- **Suggestion:** After damage calculation, when this card battles a monster: banish that monster and this card.
  - New text: “After damage calculation, when this card battles a monster: Banish that monster, also banish this card.”
  - Skeleton: **AFTER_BATTLE (not in v1)** → `BANISH(who=OPP, zone=FIELD, target=BATTLE_OPPONENT (not in v1), count=1, pick=False)` → `BANISH(who=SELF, zone=FIELD, target=THIS, count=1)` — missing: An after-battle trigger that fires regardless of the battle result (ON_BATTLE_DESTROYED is for being destroyed). A 'battle target' reference: no filter can name the monster this card just battled.
  - Why: The only effect, and the banish-both is its signature. It already works in-game through the battle hook.
  - Notes: The activated_effects/d_d_warrior.c file is a stub (CanActivate is always FALSE, no Effect-menu entry), so the battle hook is the effect and the stub should not be built. Both monsters are banished, other first, then this card (Duel_BanishZone).

### 959 — Confiscation

`CONFISCATION` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] The activating player pays 1000 LP (skipped if Spell Economics is active), then the opponent's hand card is discarded to the opponent's GY. If the player activates it, the player picks the card from the opponent's hand. If the AI activates it, the discarded card is random from the player's hand. — *Activation needs at least 1 card in the opponent's hand and the activator at >= 1000 LP (or Spell Economics). The LP is paid during resolution, after Confiscation has already left the field. No once-per-turn limit.*
- **Differs from print:**
  - The 1000 is also passed as the trapLp argument of Duel_TryResolveSpellThroughTrapsEx (confiscation.c:75). What that LP does on a trap response was not traced; it is not the same as the resolution payment.
  - Hand selection for the player is via SelectExchangeHandCard; the printed 'look at' step is handled there (UI not traced).
- **Suggestion:** Pay 1000 LP; look at the opponent's hand, choose 1 card and discard it.
  - New text: “Pay 1000 LP. Look at your opponent's hand, select 1 card and discard it.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-1000)` → `DISCARD(who=OPP, count=1, pick=True)` — missing: DISCARD needs pick:true (the activator chooses the card in the opponent's hand). v1 DISCARD is random only. Fallback: a random DISCARD of 1 is expressible today.
  - Why: Single effect; the LP payment is an LP cost, which v1 allows.
  - Notes: Spell Economics currently skips the LP payment; if that card is kept, the rewrite must keep the same skip. Activation needs >= 1000 LP (or Spell Economics); the code checks LP at activation and pays on resolution.

### 960 — Breaker the Magical Warrior

`BREAKER_THE_MAGICAL_WARRIOR` · Effect Monster · **Two effects (designer call)**

- **In-game now (3):**
  1. [On summon] When placed on the field in a non-Defense position (any summon that puts it in a monster zone face-up or in Attack Position), it gets 1 Spell Counter if it has none. — *Only one counter (max 1). Skill Drain can negate the placement counter. Set (Defense) placement gets no counter.*
  2. [Continuous (stats)] Each Spell Counter (zone permStage) on it adds ATK through the generic stage rule. The code applies +500 ATK per counter, not the printed +300. — *Continuous while the counter is on the zone.*
  3. [Effect menu] Remove 1 Spell Counter from this card to destroy 1 Spell or Trap card in either backrow (player picks the target with the cursor; the AI picks its first valid target). — *Cost: remove the Spell Counter. Requires a counter on this card and a valid target in either backrow. Not once-per-turn: the counter is the limit (usage MULTIPLE_PER_TURN).*
  - Note: Converted on this branch to skeleton entries (tools/effect_scripts_manifest.json): ON_SUMMON places 1 Spell Counter (max 1, +1 perm stage); IGNITION (no once-per-turn limit): destroy 1 Spell/Trap (player picks), then remove 1 counter and its stage; the bespoke code was removed.
  - Note: Implemented as a skeleton entry (ON_SUMMON, IGNITION).
- **Differs from print:**
  - Counter is added on any non-Defense placement, including Special Summons, not only Normal Summons (duel_helpers.c:531 calls the hook for all monster placement; IsBreakerNormalSummonPlacement in breaker_the_magical_warrior.c [removed] only excludes Defense).
  - ATK bonus is +500 per counter, not +300. The generic stage multiplier (stage*500 in Duel_StageModifiedStat and GetStageModifiedStat_Hook) applies, and no Breaker-specific 300 value exists in src_custom.
  - Target set is OPPONENT_BACKROW and PLAYER_BACKROW only (breaker_the_magical_warrior.c [removed]). The field-spell zone is not a valid target.
- **Suggestion:** Spell Counter on summon (+1 stage) and remove it to destroy 1 Spell/Trap.
  - New text: “Remove 1 Spell Counter from this card and destroy 1 Spell/Trap Card on the field.”
  - Skeleton: **ON_SUMMON** → `ADD_COUNTER(count=1, max=1, stages=1)` ; **IGNITION** (no once-per-turn) → `DESTROY(who=BOTH, zone=SPELL_TRAP, count=1, pick=True)` → `REMOVE_COUNTER(count=1, stages=1)` — v1
  - Dropped: Printed +300 ATK per counter: the engine gives +1 perm stage (+500 ATK/DEF) per counter instead.
  - Why: Both effects are kept. The counter (placed on summon, one perm stage) is the cost of the destruction. Spell Counters are built on this branch (SK_ADD_COUNTER / SK_REMOVE_COUNTER).
  - Notes: The counter is placed by an ON_SUMMON entry, which fires for every summon mode (Special Summons too). The manifest comment says Normal Summon; the code does not enforce it. The destroy zone is SPELL_TRAP, the backrow only (no field-spell zone). The IGNITION has no once-per-turn limit (opt false, and no effect usage): its counters are its limit. Converted on this branch (designer decision 2026-10-30: add Spell Counters).

### 961 — Des Kangaroo

`DES_KANGAROO` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] When a monster attacks this face-up Defense Position Des Kangaroo and its ATK is lower than Des Kangaroo's DEF, the attacker is destroyed (sent to its owner's GY) after the battle resolves. This card is the defender in this case. — *Battle must be a Defense-Position attack (sActionData ids 2 or 5). The attacker must still be on the field and not in the GY already.*
- **Differs from print:**
  - Attacker is destroyed after the battle (ResolveDesKangarooBattleEffect), not inside the damage calculation. Consistent with 'damage calculation applied normally', but the timing is post-battle.
- **Suggestion:** When a monster with lower ATK than this card's DEF attacks it in Defense Position, destroy the attacking monster.
  - New text: “If a monster with lower ATK than this card's DEF attacks this card in Defense Position: destroy the attacking monster.”
  - Skeleton: **ON_ATTACKED_IN_DEFENSE (not in v1)** → `DESTROY(who=OPP, zone=MONSTERS, target=ATTACKER (not in v1), count=1, pick=False)` — missing: An 'attacked while in Defense Position' trigger. An 'attacker is the target' reference. An ATK-less-than-this-card's-DEF comparison (atk_max is a static number, not this card's DEF).
  - Why: The only effect, and the destroy-the-attacker is its signature. It already works in-game.
  - Notes: Current code runs post-battle (ResolveDesKangarooBattleEffect), not inside damage calculation, and only for battle actions 2 and 5 (Defense-Position attacks). The attacker goes to its owner's GY (Duel_DestroyZone), not banished.

### 962 — Drillago

`DRILLAGO` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Can attack the opponent directly when the opponent has no backrow cards, at least one monster, and every opponent monster is face-up with final ATK 1600 or more. — *Opponent backrow columns all empty; every opponent monster face-up with Duel_GetZoneFinalAtk >= 1600.*
- **Differs from print:**
  - The check only looks at the five backrow columns (drillago.c:17-21). The separate field-spell zone is not checked, so an opponent Field Spell may not block the direct attack.
- **Suggestion:** This monster can attack directly if the opponent controls only face-up monsters with 1600 or more ATK.
  - New text: “If the only cards your opponent controls are face-up monsters with 1600 or more ATK, this card can attack your opponent directly.”
  - Skeleton: **RULE** — missing: A conditional RULE: DIRECT_ATTACK is only granted when the opponent's whole board is face-up 1600+ ATK monsters. v1 rule flags have no condition, and the RULE trigger now exists (effect-data-system.md#rule-flags).
  - Why: The only effect and the card's whole identity. It already works in-game as a passive.
  - Notes: The check looks only at the five backrow columns (drillago.c:17-21), not the field-spell zone. Confidence is medium. The AI attack path (ai_attack_hooks.c:252) also offers the direct attack.

### 963 — Dark Snake Syndrome

`DARK_SNAKE_SYNDROME` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Turn start] On the controller's Standby Phase, both players take damage: 200 the first time, then doubled each later standby (200 << permStage, capped at 65535). The controller takes it first, then the opponent, then the counter is incremented. — *Zone must be face-up and controlled by the turn player; Imperial Order must not negate Spells; the duel must not be over.*
- **Differs from print:**
  - permStage is incremented after each standby and capped at 127 by IncrementPermStage (card_passive_hooks.c:148). The damage shift 200 << permStage is undefined in C for exponent >= 32. Damage is already capped at 65535 from the 10th standby, so the duel should end before this matters.
- **Suggestion:** Each of your Standby Phases, both players take damage, starting at 200 and doubling each later standby.
  - New text: “During each of your Standby Phases: Inflict damage to both players. This damage begins at 200 and doubles each later Standby Phase.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=SELF, amount=-200 x 2^(standbys so far) (not in v1))` → `CHANGE_LP(who=OPP, amount=-200 x 2^(standbys so far) (not in v1))` — missing: An escalating amount: CHANGE_LP takes a fixed number, and v1 has no per-card counter to double it (the code uses permStage).
  - Why: The only effect, and the escalating damage is its signature. It already works in-game through the standby hook.
  - Notes: Current code: controller takes damage first, then the opponent, then the counter is incremented; capped at 65535 (dark_snake_syndrome.c:30). The 200 << permStage shift is undefined in C from exponent 32 up; the duel should end by then. Activation resets permStage via the EffectScript manifest.

### 964 — Jar Robber

`JAR_ROBBER` · Trap (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] When Pot of Greed is activated, Jar Robber destroys Pot of Greed (this negates it) and destroys itself; its controller draws 1 card. — *Jar Robber must be face-down in the non-activating side's backrow; activation not blocked; the spell being resolved must be Pot of Greed.*
- **Differs from print:**
  - Negation is done by destroying the Pot of Greed zone (jar_robber.c:42-43), not by negating its effect in-place. The result matches the printed text for the player.
  - Not a chain trigger in IsTrapTriggered (TRAP_JAR_ROBBER returns FALSE at trap_effect_hooks.c:251-253); it only fires through the spell-resolution hook, so it cannot respond to other spells.
- **Suggestion:** When Pot of Greed is activated: negate it (destroy it), and draw 1 card.
  - New text: “When Pot of Greed is activated: Negate its effect, and draw 1 card from your Deck.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` → `DRAW(who=SELF, count=1)` — v1
  - Why: The only effect, and it is the card's identity: a Pot of Greed counter that also draws. It already works in-game.
  - Notes: This relies on ON_OPP_ACTIVATE accepting a card_id filter (POT_OF_GREED) on the activated card. The filter list allows card_id, but the trigger's use of it is not documented, so confirm it. Without it the card would fire on any Spell. Negation works by destroying the Pot of Greed zone, which matches the printed result. Subtype unknown (repo data has no subtype).

### 965 — Gravekeeper's Servant

`GRAVEKEEPERS_SERVANT` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Each attack declared by the turn player (the controller's opponent) costs 1 card milled from the top of their own deck. If their deck has no cards left to mill, the attack is blocked. — *Zone must be face-up in the controller's backrow and Imperial Order must not negate it. Applied to every attack declaration (direct attacks included); runs after Toll's attack cost.*
- **Differs from print:**
  - Code blocks the attack if the attacker's deck is empty (AttackerCanMillForGravekeepersServant, gravekeepers_servant.c:45-50). The printed text does not state this.
- **Suggestion:** The opponent must send 1 card from the top of their Deck to the GY to declare an attack.
  - New text: “Your opponent must send 1 card from the top of their Deck to the Graveyard to declare an attack.”
  - Skeleton: **PERMANENT** → `MILL(who=OPP, count=1)` — missing: A cost on attack declaration: v1 has no attack-declaration window and MILL is a step, not a cost. It must run on every attack, direct attacks included.
  - Why: The only effect, and the mill-to-attack cost is its signature. It already works in-game.
  - Notes: The current code also blocks the attack if the attacker's deck is empty (gravekeepers_servant.c:45-50), which the printed text does not say. Runs after Toll's attack cost. Continuous Spell, so it is activated as a continuous zone.

### 966 — Dice Jar

`DICE_JAR` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On flip] When flipped face-up, both players roll 1d6 (ties re-roll). The lower roller takes the winner's roll x 500, or 6000 if the winner rolled a 6. *(once per turn)* — *Triggered from the flip-up path (monster_effect_hooks.c:2344-2359) via ActivateMonsterEffect. Once per turn via the usage table (ONCE_PER_TURN, card_data_hooks.c:2135); CanActivate must allow it.*
- **Suggestion:** When flipped face-up: both players roll a die; the lower roll takes the higher roll x 500 damage (6000 if that roll was a 6). Ties reroll.
  - New text: “FLIP: Both players roll a six-sided die. The lower roll takes damage equal to the other roll x 500 (6000 if that roll was a 6). Ties reroll.”
  - Skeleton: **ON_FLIP (not in v1)** → `ROLL_DIE (not in v1)(who=BOTH, sides=6)` → `CHANGE_LP(who=BOTH, amount=-(winner_roll x 500) or -6000 (not in v1))` — missing: An ON_FLIP trigger (not implemented). A dice roll (random, not in v1). Re-roll on ties. The damage formula depends on the roll result.
  - Why: The only effect, and the flip-triggered dice damage is its signature. It works in-game through the flip-up path.
  - Notes: Works through the flip path (monster_effect_hooks.c:2344-2359 calls ActivateMonsterEffect). The Effect-menu path was not verified: canActivate has no DICE_JAR case. The flip is the printed mechanic, so this does not block the card. RandRangeU8(1, 6) is assumed inclusive; not traced. Once per turn via the usage table.

### 967 — Knight's Title

`KNIGHTS_TITLE` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Destroys this Spell, tributes one face-up (or Attack Position) Dark Magician, then Special Summons Dark Magician Knight from your hand if you have one, else from the Deck, else from the Graveyard (only if it is the top Graveyard card). — *Needs an empty monster zone, a face-up/Attack Position Dark Magician you control, and a Dark Magician Knight in hand, Deck or Graveyard (checked before resolution). Source is fixed by priority: hand, then Deck, then GY. The player picks the hand card; the Deck and GY copies are taken automatically.*
- **Differs from print:**
  - The player does not choose the source (hand, Deck or Graveyard). The priority is fixed as hand, then Deck, then Graveyard.
  - The Graveyard option only works if Dark Magician Knight is the top (most recently sent) Graveyard card: GraveHasDarkMagicianKnight (knights_title.c:45-48) compares gTurnDuelistBattleState->graveyard, which holds the top card (mechanics_tutorial.c:134-136).
- **Suggestion:** Tribute 1 Dark Magician to Special Summon 1 Dark Magician Knight from hand, Deck or GY.
  - New text: “Tribute 1 Dark Magician you control to Special Summon 1 Dark Magician Knight from your hand, Deck, or Graveyard.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER, card_id=DARK_MAGICIAN, face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER, name_contains=Dark Magician Knight})` — missing: Tribute as a cost (approximated with DESTROY here, which differs for destroy-triggered effects). SPECIAL_SUMMON takes one source zone, so the 'hand, else Deck, else Graveyard' fallback needs priority logic that v1 does not have.
  - Why: The only effect. The Dark Magician Knight summon is its signature, and it already works in-game.
  - Notes: The DESTROY step uses card_id DARK_MAGICIAN, which is a const name, not a numeric id; check the card_id format. The current code's source priority is hand, then Deck, then Graveyard (only if DMK is the top GY card). The DMK summon lock is cleared afterwards (KnightsTitle_ClearDarkMagicianKnightSpecialSummonLock); the new build must do the same. The current code auto-picks Deck and GY copies.

### 968 — Jowls of Dark Demise

`JOWLS_OF_DARK_DEMISE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Effect-menu activation, once per turn: take control of 1 opponent monster until the end of your turn. You pick the target with the cursor; the AI takes the highest-ATK opponent monster. The taken monster is flagged so it can attack the opponent's LP directly. *(once per turn)* — *Needs a free monster zone on your side and at least one monster on the opponent's side. No LP or other cost.*
- **Differs from print:**
  - Printed text says FLIP. No flip trigger exists; it is an Effect-menu activation and the code does not check face-up state, so it can be used face-down or face-up.
  - Target filter (IsValidJowlsTargetZone, jowls_of_dark_demise.c:23-35) only checks that the zone holds a monster. It does not exclude God cards or control-switch-immune monsters, and does not require face-up (Possessed Dark Soul and Invader do differ).
  - 'Until the end of the turn' is implemented by the shared willChangeSides return in ReturnMonstersToOwner (return_monster_hooks.c:33-43, called from duel_main.c:116 before SwitchTurn), so control returns at the end of the controller's own turn.
- **Suggestion:** FLIP: take control of 1 opponent monster until the end of this turn.
  - New text: “FLIP: Take control of 1 monster your opponent controls until the end of this turn.”
  - Skeleton: **ON_FLIP (not in v1)** → `TAKE_CONTROL (not in v1)(who=OPP, zone=MONSTERS, count=1, pick=True, until=END_OF_TURN, {card_kind=MONSTER})` — missing: A TAKE_CONTROL action (no control-change step in v1) with an 'until end of turn' return. An ON_FLIP trigger (not implemented).
  - Why: The only effect, and the temporary control steal is its signature.
  - Notes: The current code is an IGNITION (Effect-menu) activation, once per turn, not a flip trigger. It works in-game. The printed direct-attack clause ('the controlled monster can attack the LP directly') is a rider on the controlled monster and is not in the new text. The return at end of turn is handled by ReturnMonstersToOwner (return_monster_hooks.c:33-43).

### 969 — Kishido Spirit

`KISHIDO_SPIRIT` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While face-up in your Spell/Trap zone, in a monster-vs-monster battle where both monsters have the same non-zero ATK, your own monster is not destroyed. A Kishido protects only its own controller's monster. — *Kishido must be face-up in that player's backrow and not negated by Imperial Order. Applies to battle actions 1, 2, 3 and 5 only. Two zero-ATK monsters do not count as equal.*
- **Differs from print:**
  - Matches the printed text. The code comment (duel_helpers.c:2039) notes the GBA text protects only your-side monsters, not the TCG 'neither destroyed' rule.
  - Activating the card only places it as a continuous zone (EffectKishidoSpirit, kishido_spirit.c:30-36); no other activation effect.
- **Suggestion:** Monsters you control cannot be destroyed in battle if the monsters' ATK are equal.
  - New text: “Monsters you control cannot be destroyed in battle if the monsters' ATK are equal.”
  - Skeleton: **RULE** — missing: A conditional battle-destruction immunity: CANNOT_BE_DESTROYED_BY_BATTLE is unconditional, and this needs 'only when ATKs are equal'. The RULE trigger now exists (effect-data-system.md#rule-flags).
  - Why: The only effect, and the card's identity. It works in-game as a continuous Spell.
  - Notes: Matches the printed text. Protects only its own controller's monsters (the code comment at duel_helpers.c:2039 notes that the TCG 'neither destroyed' rule is not used). Two zero-ATK monsters do not count as equal. Applied through Duel_ApplyBattleDestroyProtection (duel_helpers.c:2052).

### 970 — Possessed Dark Soul

`POSSESSED_DARK_SOUL` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Effect-menu activation, once per turn: destroys this card and then takes control of face-up Level 3 or lower opponent monsters, one per free zone on your side. Control is permanent (no end-of-turn return). *(once per turn)* — *Needs at least one face-up opponent monster of Level 3 or lower (POSSESSED_DARK_SOUL_MAX_LEVEL = 3, include/possessed_dark_soul.h:3). The card's own zone is freed before the takeover, so it can fill its own slot.*
- **Differs from print:**
  - 'Tribute this card' is implemented as a destroy (Duel_DestroyZone, possessed_dark_soul.c:132), so it goes to the GY as a destroyed card, not as a Tribute. Verify this is intended.
  - Takeover stops when the controller's monster row is full (possessed_dark_soul.c:95-96), so 'all' is capped by free zones.
  - POSSESSED_DARK_SOUL also appears in an exclusion list inside MonsterActionMenu__Replacement case 4 (monster_effect_hooks.c:2198-2199). I did not trace what that block gates.
- **Suggestion:** Tribute this card: take control of all face-up Level 3 or lower opponent monsters.
  - New text: “You can Tribute this face-up card; take control of all face-up Level 3 or lower monsters your opponent currently controls.”
  - Skeleton: **IGNITION** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=False, {card_id=POSSESSED_DARK_SOUL})` → `TAKE_CONTROL (not in v1)(who=OPP, zone=MONSTERS, count=ALL, pick=False, {card_kind=MONSTER, face_up_only, level_max=3})` — missing: A TAKE_CONTROL action (permanent; no control-change step in v1). Tribute as a cost: the current code implements it as a DESTROY, and this card approximates it the same way.
  - Why: The only effect. The permanent takeover of Level 3 or lower monsters is the signature, and it already works in-game through the Effect menu.
  - Notes: Current code: once per turn; the takeover stops at the free zones on your side (possessed_dark_soul.c:95-96); the card is sent to the GY as destroyed, not as a Tribute. The research asked to verify this is intended. POSSESSED_DARK_SOUL is also in an exclusion list at monster_effect_hooks.c:2199, which gates the face-down position-change path; it does not block the effect.

### 971 — Royal Knight

`ROYAL_KNIGHT` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] When this card destroys a monster in battle and that monster goes to the Graveyard, its controller gains LP equal to the destroyed monster's original (card-data base) DEF. Works whether the Royal Knight attacked or was attacked. — *The Royal Knight must not be destroyed in the same battle. The destroyed monster must go to the GY. A monster with 0 base DEF gains nothing. The LP gain resolves after battle damage.*
- **Differs from print:**
  - Matches the printed text. The base DEF comes from gCardData_NEW[id].def (royal_knight.c:48), so field DEF changes are ignored, as 'original DEF' requires.
  - The gain goes through Duel_ChangeLp (royal_knight.c:74). Whether that LP action also triggers Fire Princess (action ids 7 and 10 only) was not traced.
- **Suggestion:** When this card destroys a monster by battle and it goes to the GY: gain LP equal to that monster's original DEF.
  - New text: “When this card destroys a monster by battle and sends it to the Graveyard, gain Life Points equal to the DEF of the destroyed monster.”
  - Skeleton: **ON_DESTROYS_BY_BATTLE (not in v1)** → `CHANGE_LP(who=SELF, amount=+ORIG_DEF_OF_DESTROYED (not in v1))` — missing: A 'this card destroys a monster by battle' trigger (listed as not expressible in v1). A CHANGE_LP amount equal to the destroyed monster's original DEF (CHANGE_LP takes a fixed amount).
  - Why: The only effect, and the LP gain on a battle kill is its signature. It already works in-game.
  - Notes: Uses the base DEF from gCardData_NEW[id].def (royal_knight.c:48), so field DEF changes are ignored, as 'original DEF' requires. The LP gain goes through Duel_ChangeLp (royal_knight.c:74). Whether that LP gain also triggers Fire Princess was not traced.

### 972 — The Thing in the Crater

`THE_THING_IN_THE_CRATER` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [When destroyed] When this card is sent from the field to the Graveyard, its owner may Special Summon 1 Pyro monster from hand to a free monster zone. The player picks from hand; the AI takes the highest-ATK Pyro. The card's GY slot is cleared as part of resolution. — *The card must be on top of its owner's GY, the send must come from the field (gGraveyardSendWasFromField), a free monster zone must exist on that side, and a Pyro must be in hand.*
- **Differs from print:**
  - Trigger is keyed on any send from the field (gGraveyardSendWasFromField), not strictly on destruction.
  - If the card is sent to the GY during battle, resolution is deferred until battle finish (graveyard_draw_on_destroy.c:58-67 and battle_damage_hooks.c:541-563, 634).
  - The optional 'can' is handled by the normal hand-selection UI for the player. Cancel handling was not traced.
- **Suggestion:** When this card is destroyed and sent from the field to the GY: Special Summon 1 Pyro monster from your hand.
  - New text: “When this card is destroyed and sent from the field to the Graveyard, you can Special Summon 1 Pyro-Type monster from your hand.”
  - Skeleton: **ON_DESTROYED** → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER, type=PYRO})` — v1
  - Why: The only effect, and the Pyro summon from hand on destruction is its signature. It fits v1 as written.
  - Notes: Two v1 gaps, both minor: (1) SPECIAL_SUMMON takes the first match, so the player cannot choose which Pyro; the current code gives a hand-selection UI. (2) The printed 'you can' is optional; v1 has no optional flag. The current code's cancel handling was not traced. If the send was during battle, resolution is deferred to the battle finish (graveyard_draw_on_destroy.c:58-67).

### 973 — Creature Swap

`CREATURE_SWAP` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Swaps control of one of your monsters with one of the opponent's monsters. The opponent's pick is automatic: their lowest-ATK eligible monster (PickOpponentWeakestMonster). You pick your own monster with the cursor on either turn. The swap is permanent and the spell is then destroyed. — *Both sides need an eligible monster (not a God card, not control-immune). The two chosen monsters must be different cards or zones.*
- **Differs from print:**
  - Printed text says the opponent chooses one of theirs. The code auto-picks the lowest-ATK opponent monster (creature_swap.c:110-120) with no choice.
  - The 'cannot change battle positions for the rest of this turn' clause is not implemented. SwapMonsterZones (creature_swap.c:91-100) only clears willChangeSides; no position lock is applied to the swapped monsters.
  - Roles on the AI's turn are reversed in the menu flow (the human still picks their own monster), so 'each player chooses' only partly holds.
- **Suggestion:** Each player chooses 1 monster they control; the two chosen monsters switch control.
  - New text: “Each player chooses 1 monster they control and switches control of those monsters with each other.”
  - Skeleton: **ACTIVATE** → `SWAP_CONTROL (not in v1)(who=BOTH, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER})` — missing: A SWAP_CONTROL action (no control-change step in v1). The opponent's pick is automatic (lowest ATK), and v1 'pick' means only the controller chooses. God-card and control-immune exclusions have no filter keys.
  - Dropped: 'Those monsters cannot change battle positions for the rest of this turn.' Printed clause, never implemented; a position lock on the same effect.
  - Why: The only effect, and the monster swap is its signature. It already works in-game.
  - Notes: The current code auto-picks the opponent's lowest-ATK monster (creature_swap.c:110-120). The swap is permanent and the spell is then destroyed. On the AI's turn the roles in the menu flow are reversed, and the AI's own pick was not traced beyond the shared path.

### 974 — Lesser Fiend

`LESSER_FIEND` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] When this card destroys a monster in a monster-vs-monster battle, that monster is banished instead of going to the Graveyard. This works both when the Lesser Fiend attacks and when it is the defender. — *Monster-vs-monster battle only (battle actions 1, 2 and 5). The Lesser Fiend must survive the battle. Banish resolves after battle damage.*
- **Differs from print:**
  - 'Always treated as an Archfiend' has no logic in the code: grep over src_custom finds no Archfiend override referencing LESSER_FIEND. It is printed text only, unless the card data already sets the type.
- **Suggestion:** When this card destroys a monster in battle, that monster is banished instead of going to the GY.
  - New text: “Banish any monster destroyed by battle with this card.”
  - Skeleton: **ON_DESTROYS_BY_BATTLE (not in v1)** → `BANISH(who=OPP, zone=GRAVEYARD, target=BATTLE_DESTROYED (not in v1), count=1, pick=False)` — missing: A 'this card destroys a monster by battle' trigger (not in v1). The printed effect is a replacement (banish instead of GY). A post-battle BANISH from the GY approximates it, and a target reference to the battle-destroyed monster is needed.
  - Why: The only effect, and the battle-kill banish is its signature. It already works in-game.
  - Notes: The 'always treated as an Archfiend' clause (printed) has no code: grep finds no Archfiend override. It is type data, not an effect, so it is not dropped as a second effect; the designer may want it in card data. Current code applies to battle actions 1, 2 and 5; Royal Knight and Ghost Knight use 1, 2, 4, 5 and 6 (reason not traced). Banish resolves after battle damage.

### 975 — Spirit of the Pot of Greed

`SPIRIT_OF_THE_POT_OF_GREED` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] After Pot of Greed resolves, the Pot's controller draws 1 extra card for each Spirit of the Pot of Greed on the field that is not in Defense Position (both sides' Spirits count). — *Triggered from the POT_OF_GREED entry's afterSteps in tools/effect_scripts_manifest.json:21. Skipped while Skill Drain is active (spirit_of_the_pot_of_greed.c:51-52). Draws are automatic, with no prompt.*
- **Differs from print:**
  - Code checks isDefending == FALSE, not isFaceUp, so any non-Defense Spirit counts (the comment at line 11 says attack-position summons stay isFaceUp=0). Printed text says face-up Attack Position.
  - The draw is mandatory: 'they can draw' becomes an automatic draw, one per Spirit, so two Spirits draw two cards.
- **Suggestion:** While face-up in Attack Position: when a player activates Pot of Greed, they draw 1 extra card.
  - New text: “While this card is in face-up Attack Position, if a player activates Pot of Greed, they can draw 1 more card.”
  - Skeleton: **ON_ANY_ACTIVATE (not in v1)** → `DRAW(who=ACTIVATOR (not in v1), count=1, {card_id=POT_OF_GREED})` — missing: A trigger on either side's activation of a specific Spell (ON_OPP_ACTIVATE is opponent-only). A 'the activator draws' target (who is SELF/OPP/BOTH only). A face-up Attack Position check (no position filter).
  - Why: The only effect, and the extra draw on Pot of Greed is its signature. It already works in-game.
  - Notes: Current code: triggered from the POT_OF_GREED manifest entry (tools/effect_scripts_manifest.json:21). Each non-Defense Spirit on either side adds a draw, so two Spirits draw two cards. It checks isDefending, not isFaceUp. The draw is automatic and mandatory, not 'can'. Skipped while Skill Drain is active.

### 976 — Zaborg the Thunder Monarch

`ZABORG_THE_THUNDER_MONARCH` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] When this card is Tribute Summoned, the controller targets 1 other monster on either side of the field and destroys it (sent to GY). The player picks the target with the cursor; the AI picks automatically. — *Only on Tribute Summon of this card (GetPendingTributeSummonCardId). Needs at least one other monster on the field. Once per summon: zone unk4 flag is set on use, and also when the player cancels the target prompt.*
- **Differs from print:**
  - AI-controlled Zaborg: PickAiZaborgTarget (zaborg_the_thunder_monarch.c:76) scans only OPPONENT_MONSTER_ROW. That fixed row is the AI's own side (OPPONENT = DUEL_OPPONENT, see code_803F02C.c sActionData use and Duel_FixedDuelistForMonsterRow), so the AI destroys its own highest-ATK monster, not the player's. Only if its own side is empty does FindFirst fall back to the player's row.
  - The origin-zone exclusion on the AI path passes the turn-relative ACTIVE_DUELIST_MONSTER_ROW (value 2) as a fixed row (zaborg_the_thunder_monarch.c:186, 192-193). On AI turns the Zaborg's own zone is therefore not excluded, so an AI Zaborg with the highest ATK on its side can destroy itself, and its once-use flag is written to the wrong zone (fixed row 2).
  - Printed text lets the controller pick any monster on the field; the cancel path still consumes the once-use flag, which the printed text does not say.
- **Suggestion:** On Tribute Summon: destroy 1 other monster on the field.
  - New text: “If this card is Tribute Summoned: Target 1 other monster on the field; destroy that target.”
  - Skeleton: **ON_SUMMON** → `DESTROY(who=BOTH, zone=MONSTERS, count=1, pick=True, {exclude_self})` — v1
  - Why: Single effect and fully expressible. Zaborg is Level 5 (card data), so its Normal Summon is always a Tribute Summon.
  - Notes: ON_SUMMON also fires on a Special Summon. If this card can be Special Summoned, the tribute-only condition needs a gate that v1 does not have. exclude_self follows current code; the printed text does not exclude itself. The AI row mix-up (destroys its own monster) is fixed by who=BOTH plus the AI picking from both sides; verify.

### 977 — Bottomless Shifting Sand

`BOTTOMLESS_SHIFTING_SAND` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Turn start] At the start of its controller's turn (right after the opponent's End Phase), destroys every face-up monster on the field tied for the highest final ATK, on both sides. God cards and control-immune monsters are excluded. — *The trap must be face-up on its controller's backrow (it is activated as continuous if set). It does not fire on the turn it was set, because the just-set flag is aged at the turn boundary.*
  2. [Turn start] In the same turn-start step, if its controller has 3 or fewer cards in hand, the trap destroys itself. — *Hand count is checked after the monster destruction (bottomless_shifting_sand.c:140).*
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START, TRAP_ON_MY_STANDBY).
- **Differs from print:**
  - Printed timing is 'end of your opponent's turn'. The code runs in the turn-start hook (turn_effect_hooks.c:474) on the controller's backrow, so it fires right after the opponent's End Phase. In practice this matches.
  - Description says 4 or less cards in hand; popup and code say 3 or less (bottomless_shifting_sand.c:10, 140).
  - Excludes God cards and control-immune monsters, which the printed text does not mention.
- **Suggestion:** At the end of the opponent's turn, destroy the face-up monster(s) with the highest ATK on the field.
  - New text: “At the end of your opponent's turn, destroy the face-up monster(s) with the highest ATK on the field.”
  - Skeleton: **ON_END_PHASE** → `DESTROY(who=BOTH, zone=MONSTERS, count=1, pick=False, {card_kind=MONSTER, face_up_only})` — missing: Ties: 'monster(s) with the highest ATK' can be several, but count 1 with pick false destroys only one. count ALL would destroy every face-up monster, not only the highest. The timing also needs verifying: ON_END_PHASE for a backrow trap on the opponent's End Phase is not confirmed.
  - Dropped: Destroy this card during your own Standby Phase if you have 4 or fewer cards in hand (printed as 4; the code uses 3). A drawback.
  - Why: The main effect is the highest-ATK destruction, and that is the signature. The hand-size self-destruct is a drawback, so it is dropped.
  - Notes: Current code runs on the controller's Standby Phase (turn_effect_hooks.c:474), right after the opponent's End Phase. If ON_END_PHASE does not fire for a trap at the opponent's End Phase, use ON_STANDBY, which matches the current behaviour. The current code excludes God cards and control-immune monsters, which the printed text does not mention. The printed 4 vs the coded 3 is a discrepancy.

### 978 — Fire Princess

`FIRE_PRINCESS` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [LP change] Whenever its controller gains LP (LP-gain action), inflicts 500 damage to the opponent (FIRE_PRINCESS_DAMAGE = 500). — *Fire Princess must be in its controller's monster row and face-up or not in Defense Position (fire_princess.c:35-41). Skipped while Skill Drain is active (fire_princess.c:168-169). Damage is deferred to the effect-text step if no text is pending (fire_princess.c:174-178).*
- **Differs from print:**
  - Printed 'each time' is per LP-gain event, not per Fire Princess. ControllerHasFaceUpFirePrincess returns a single boolean, so two Fire Princesses still deal 500 once per gain.
  - Only LP-gain action ids 7 (player) and 10 (opponent) reach the trigger. LP gains from other effects, such as Royal Knight's Duel_ChangeLp, were not traced to see whether they reach it.
- **Suggestion:** Each time the controller gains Life Points, inflict 500 damage to the opponent.
  - New text: “Each time you gain Life Points, inflict 500 damage to your opponent.”
  - Skeleton: **ON_LP_GAIN (not in v1)** → `CHANGE_LP(who=OPP, amount=-500)` — missing: An LP-gain trigger (ON_LP_GAIN is not in the v1 trigger list).
  - Why: The only effect, and the LP-gain punisher is its signature. It already works in-game.
  - Notes: 'Each time' is per LP-gain event, not per Fire Princess: two Fire Princesses still deal 500 once per gain (ControllerHasFaceUpFirePrincess returns a bool). Only LP-gain action ids 7 and 10 reach the trigger; LP gains from other effects (such as Royal Knight's Duel_ChangeLp) were not traced.

### 979 — Invader of the Throne

`INVADER_OF_THE_THRONE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Effect-menu activation, once per turn: swaps control of this card with one opponent monster. The swap is permanent. You pick the target by cursor; the AI takes the highest-ATK eligible opponent monster. *(once per turn)* — *Needs at least one opponent monster that is not a God card and not control-immune. Once per turn via effectUsedThisTurn (invader_of_the_throne.c:190). No cost.*
- **Differs from print:**
  - Printed 'FLIP' has no flip trigger. It is an Effect-menu activation with no face-up check.
  - Printed 'cannot be activated during the Battle Phase' is not enforced: there is no Battle Phase check in invader_of_the_throne.c or in CanActivateMonsterEffect (monster_effect_hooks.c:1018-1030). I did not find one elsewhere either.
  - The swap is permanent (SwapMonsterZones clears willChangeSides), so there is no return at end of turn.
- **Suggestion:** IGNITION (Effect menu, once per turn): swap control of this card with 1 opponent monster.
  - New text: “Once per turn: Switch control of this card with 1 monster your opponent controls.”
  - Skeleton: **IGNITION** → `SWAP_CONTROL (NOT IN V1)(who=OPP, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER, face_up_only})` — missing: No control-swap action in the v1 vocabulary (SWAP_CONTROL). The printed FLIP trigger is ON_FLIP, which is not implemented; the working route is the Effect-menu IGNITION.
  - Why: It is the card's only working effect (control swap), so it is kept as is. It needs one new action before it can be built.
  - Notes: The swap is permanent (no return at end of turn, research). The printed Battle Phase restriction is not enforced anywhere in code (research). The FLIP wording in the printed text is not a flip trigger in code.

### 980 — The Flute of Summoning Dragon

`THE_FLUTE_OF_SUMMONING_DRAGON` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Special Summons up to 2 Dragon-type monsters from your hand to free monster zones on your side, then destroys the Flute. You pick each Dragon from hand; the AI picks the highest-ATK Dragon. — *Lord of D. must be on your monster row to activate and is re-checked before each summon. Needs at least one Dragon in hand and one free zone. The summon count is the smallest of 2, Dragons in hand, and free zones.*
- **Differs from print:**
  - Matches the printed text.
  - If the resolve-time check fails, EffectTheFlute returns before destroying the Flute (the_flute_of_summoning_dragon.c:146-147), so the spell may stay on the field. Whether the activation path can reach this case was not traced.
- **Suggestion:** ACTIVATE: Special Summon up to 2 Dragon monsters from your hand; the Flute is then destroyed.
  - New text: “Special Summon up to 2 Dragon monsters from your hand. Lord of D. must be on the field to activate and to resolve this effect.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=HAND, count=2, {type=DRAGON})` → `DESTROY_SELF (auto-added for spells)()` — missing: Activation and resolve condition 'Lord of D. face-up on your field' (v1 has no conditions). SPECIAL_SUMMON from HAND is a first-match step, so the player may not get to pick which Dragons (hand menu not confirmed).
  - Why: A single summon effect is the card's whole purpose. The Lord of D. gate is the only piece v1 cannot express.
  - Notes: count 2 means up to 2 (smallest of 2, Dragons in hand, free zones). Research: if the resolve-time Lord of D. check fails, the Flute can stay on the field, because EffectTheFlute returns before the destroy (the_flute_of_summoning_dragon.c:146-147).

### 981 — Spirit Caller

`SPIRIT_CALLER` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Effect-menu activation, once per turn: Special Summons the top card of your own Graveyard to your side if it is a Normal-type monster of Level 3 or lower. You do not choose the card; only the most recent GY card is eligible. *(once per turn)* — *Needs a free monster zone on your side. The top GY card must be a Normal monster (color check, spirit_caller.c:29) with Level 3 or lower (SPIRIT_CALLER_MAX_LEVEL = 3, include/spirit_caller.h:4). Once per turn via effectUsedThisTurn.*
- **Differs from print:**
  - Printed text lets you choose any Level 3 or lower Normal monster in the GY. The code only checks and revives the top card: Duel_SpecialSummonFromGrave with CARD_NONE pops the top (duel_helpers.c:3090).
  - The expanded GY is on by default (configs/runtime.c:48), so Normal monsters deeper in the GY cannot be chosen.
  - 'FLIP' has no flip trigger; it is an Effect-menu activation with no face-up check.
- **Suggestion:** IGNITION (Effect menu, once per turn): Special Summon 1 Level 3 or lower Normal monster from your Graveyard to your side.
  - New text: “Once per turn: You can Special Summon 1 Level 3 or lower Normal Monster from your Graveyard to your side of the field.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_kind=MONSTER, type=NORMAL, level_max=3})` — v1
  - Why: Its only working effect; every piece (IGNITION, SPECIAL_SUMMON from GRAVEYARD, level filter) is in v1.
  - Notes: Confirm that the type key accepts NORMAL for the Normal frame (research: color check, spirit_caller.c:29). Research: in-game it only revives the top GY card (duel_helpers.c:3090). v1 SPECIAL_SUMMON takes the first match, so the printed choice of any eligible Normal monster becomes possible. 'FLIP' in the printed text is not a flip trigger in code.

### 982 — Vengeful Bog Spirit

`VENGEFUL_BOG_SPIRIT` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While face-up in a Spell/Trap zone, any monster placed by a Normal, Special or Flip Summon (either side) cannot attack during the turn it was summoned. — *Imperial Order negation is respected (vengeful_bog_spirit.c:66-67). The card must be active when the monster is placed (MarkZoneIfActive, vengeful_bog_spirit.c:139-140). Marks clear at turn boundaries.*
- **Differs from print:**
  - Matches the printed text, for both players' monsters.
  - A monster that was already on the field before the Bog Spirit was activated is not restricted, because marks are only set at placement time while the card is active.
- **Suggestion:** While face-up: monsters placed by a Normal, Special or Flip Summon (either side) cannot attack during that turn.
  - New text: “Monsters cannot attack the turn they are Summoned.”
  - Skeleton: **RULE** — missing: RULE flags apply only to THIS card (for example CANNOT_ATTACK on itself). v1 has no field-wide restriction and no 'summoned this turn' condition.
  - Why: It is the card's only effect and its whole identity. v1 cannot apply an attack restriction to other monsters.
  - Notes: Research: monsters already on the field when the Bog Spirit is activated are not restricted. Marks clear at turn boundaries (duel_main_hooks.c:436, code_803F02C_hooks.c:465).

### 983 — Wall of Revealing Light

`WALL_OF_REVEALING_LIGHT` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] Set trap activated when an opponent's monster declares an attack. Its controller pays half of their current LP (rounded down) and the trap becomes a face-up continuous trap. — *Cost is LP / 2 (integer division) paid from the trap controller's LP (wall_of_revealing_light.c:111 and 115). No amount choice exists in the code.*
  2. [Continuous (rule)] While face-up, monsters controlled by the opponent of this trap's controller cannot attack if their final ATK is less than or equal to the amount paid. — *Threshold is stored in gWallOfRevealingLightAttackThreshold and cleared only at duel init (code_803F02C_hooks.c:466 inside InitBoard__Replacement).*
  - Note: Not converted in the implementation pass: one-off mechanic: a per-activation ATK threshold lock paid with half LP; current C behaviour kept (works; half LP is fixed, no multiple-of-1000 choice).
- **Differs from print:**
  - Description says you may pay any multiple of 1000 LP. The code always pays exactly half of current LP (floor), with no choice. The popup ('pay half') matches the code, not the description.
  - The restriction is only on the Wall controller's opponent's monsters, which matches the text.
- **Suggestion:** Pay half your LP to activate; opponent's monsters with ATK at or below the amount paid cannot attack.
  - New text: “Pay half your LP to activate. Monsters your opponent controls with ATK less than or equal to the amount paid cannot attack.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-(current LP / 2, rounded down))` — missing: Threshold attack lock: 'opponent's monsters with ATK <= paid amount cannot attack' needs a per-activation variable threshold (RULE flags are fixed). The research trigger (attack declaration, OTHER) is not a v1 trigger; ACTIVATE is the nearest.
  - Why: The two research entries are the activation and the lock of one printed effect, so I merged them instead of dropping one. Paying half LP is a plain LP cost, which v1 allows.
  - Notes: Verdict is SPLIT because the research count is 2, but nothing is dropped. The printed 'any multiple of 1000' choice is not in code (always half, rounded down); new_text uses the code's half-LP cost, since a choice needs a menu. Research: whether the activation is optional was not traced.

### 984 — World Suppression

`WORLD_SUPPRESSION` · Counter Trap · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] In response to a Field Spell activation, destroys the activating Field Spell and this trap, reverts the field to Arena, and negates all Field Spells until the end of the turn. — *Trap must be on the field. Triggers only for field spells in the list (world_suppression.c:20-26): Burning Land, Seal of Orichalcos, and vanilla terrain Field Spells by spellEffect range.*
- **Differs from print:**
  - Printed text says negate the Field Spell. The code also destroys the activated Field Spell card (world_suppression.c:85) and this trap (line 82), and forces the field to Arena.
  - Only Burning Land, Seal of Orichalcos and vanilla terrain Field Spells are negated (world_suppression.c:20-26). Other custom field spells are not in that list.
- **Suggestion:** ON_OPP_ACTIVATE: negate a Field Spell activation and destroy it (the trap is destroyed after use).
  - New text: “Activate only when a Field Spell Card is activated. Negate that Field Spell Card.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — missing: ON_OPP_ACTIVATE sees any Spell activation, not only Field Spells, and there is no Field Spell subtype filter key; NEGATE has no filter. The in-game forced Arena terrain revert is a field-terrain change (not in v1) and is not in new_text.
  - Why: One negate effect is the card's point. The trigger and NEGATE are in v1; only the Field Spell restriction is missing.
  - Notes: Research: the Field Spell list is hard-coded (Burning Land, Seal of Orichalcos, vanilla terrain; world_suppression.c:20-26). Code also destroys the activated Field Spell, forces Arena and negates Field Spells until end of turn; none of that is in new_text. 'Counter Trap' kind is inferred by research, not confirmed.

### 985 — Ryu-Kishin Clown

`RYU_KISHIN_CLOWN` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] When this card is summoned, its controller selects 1 face-up or Attack Position monster on either side and toggles its battle position (ATK to DEF or DEF to ATK). The toggled monster is also set face-up. The AI prefers the highest-ATK opponent monster in Attack Position. — *Fires once per placement: the Clown's zone flag unk4 is set after use (ryu_kishin_clown.c:77-80). Skill Drain can negate it (ryu_kishin_clown.c:216-218).*
  2. [Effect menu] Effect-menu activation with the same battle-position toggle, once per turn. *(once per turn)* — *Requires the Clown to be face-up or in Attack Position, and its unk4 flag must not be set (ryu_kishin_clown.c:174-188). The Effect-menu route is therefore blocked after the summon trigger has used the flag until the Clown leaves the field.*
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - Printed text describes only the on-summon trigger. The Effect-menu activation (effect 2) is an extra route the printed text does not describe.
  - Toggling also sets the target face-up (ToggleMonsterBattlePosition, ryu_kishin_clown.c:72), so a face-down target is flipped up.
  - Targets include face-down monsters that are in Attack Position (IsFaceUpMonsterTarget, ryu_kishin_clown.c:18-28).
- **Suggestion:** ON_SUMMON: when this card is Summoned, change the battle position of 1 face-up monster on the field.
  - New text: “When this card is Summoned: Change the battle position of 1 face-up monster on the field.”
  - Skeleton: **ON_SUMMON** → `CHANGE_POSITION (NOT IN V1)(who=BOTH, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER, face_up_only})` — missing: CHANGE_POSITION action (no battle-position step in v1). ON_SUMMON fires only for Normal and Special Summons; the printed text also covers Flip Summon, which ON_SUMMON does not include.
  - Dropped: Effect 2: IGNITION battle-position toggle (once per turn, Effect menu). Not in the printed text; research says its use is blocked after the summon trigger uses the unk4 flag until the Clown leaves the field.
  - Why: The printed summon trigger is the card's identity. The Effect-menu route is an extra the text does not describe.
  - Notes: Research: the printed text says face-up monsters; code also accepts face-down monsters in Attack Position and flips the target face-up (ryu_kishin_clown.c:18-28, 72). new_text uses the printed wording. The unk4 flag is not reset by turn boundaries (research).

### 986 — Dark Dust Spirit

`DARK_DUST_SPIRIT` · Effect Monster · **Split (3 → 1)**

- **Summon procedure:** Cannot be Special Summoned (Duel_CardCannotBeSpecialSummoned, src_custom/duel_helpers.c:425-433; enforced at src_custom/duel_helpers.c:484).
- **In-game now (3):**
  1. [On summon] When Normal Summoned (or placed face-up or in Attack Position by a summon), destroys every other face-up monster on the field on both sides, excluding God cards. Then it is marked to return to hand at End Phase. — *Only when placed face-up or in Attack Position, not when set. Not triggered while the End Phase mark is pending. Skill Drain can negate it (dark_dust_spirit.c:146-148).*
  2. [On flip] Effect-menu activation while the card is face-down (its flip effect): it flips face-up, destroys all other face-up monsters, then is marked to return to hand at End Phase. *(once per turn)* — *Only while face-down (dark_dust_spirit.c:195). Once per turn via the generic CanUseMonsterEffect gate (monster_effect_hooks.c:1023).*
  3. [End Phase] During the End Phase of the turn it was Normal Summoned or flipped, returns it to its owner's hand if the owner's hand has a free slot. — *Requires the End Phase mark (unk4 == 1). If the hand is full, the return waits for a later End Phase with room.*
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - Destroy excludes God cards (IsGodCard, dark_dust_spirit.c:60-61). This is not in the printed text.
  - 'Flipped face-up' is implemented as the Effect-menu flip route (effect 2), not as a flip trigger.
- **Suggestion:** ON_SUMMON: when this card is Normal Summoned, destroy all other face-up monsters on the field.
  - New text: “Cannot be Special Summoned. When this card is Normal Summoned or flipped face-up: Destroy all other face-up monsters on the field.”
  - Skeleton: **ON_SUMMON** → `DESTROY(who=BOTH, zone=MONSTERS, count=ALL, pick=False, {card_kind=MONSTER, face_up_only, exclude_self})` — missing: Flip-up half needs an ON_FLIP trigger (not implemented); ON_SUMMON does not fire on flip. The 'Cannot be Special Summoned' procedure is kept as is (not an effect).
  - Dropped: Effect 2: Effect-menu flip route while face-down (ON_FLIP). Its destroy is folded into the kept effect's text; the separate route is dropped.; Effect 3: End Phase return to hand (ON_END_PHASE). Needs a 'summoned or flipped this turn' mark, which is a condition/delayed effect not in v1.
  - Why: The mass destroy is the card's effect. The return to hand is a drawback that needs a delayed condition v1 does not have.
  - Notes: Research: code excludes God cards from the destroy (dark_dust_spirit.c:60-61); the printed text does not. Once v1 is built, decide whether God cards stay protected, since v1 has no god filter key. Research: ON_SUMMON fires only when placed face-up or in Attack Position.

### 987 — Ghost Knight of Jackal

`GHOST_KNIGHT_OF_JACKAL` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] When this card destroys a monster in battle, after the battle its controller may Special Summon the top card of the destroyed monster's owner's Graveyard to their side, face-up in Defense Position, if a monster zone is free. — *Needs a free monster zone for the controller. The revive is deferred until battle resolution (ghost_knight_of_jackal.c:78).*
- **Differs from print:**
  - Printed text summons the destroyed monster. The code pops whatever is on top of the owner's GY (GetGraveCardAndClearGrave, ghost_knight_of_jackal.c:137) and does not check it is the destroyed card. If another card is on top, that card is revived instead.
  - Summon mode is SPECIAL_FACE_UP_DEF (ghost_knight_of_jackal.c:141-143), which matches the text.
- **Suggestion:** When this card destroys a monster by battle: its controller may Special Summon that monster to their side in face-up Defense Position.
  - New text: “When this card destroys an opponent's monster by battle: You can Special Summon that monster to your side in face-up Defense Position.”
  - Skeleton: **BATTLE_DESTROYS_MONSTER (NOT IN V1)** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, position=FACE_UP_DEFENSE (NOT IN V1), {card_id=THE_DESTROYED_MONSTER (NOT IN V1)})` — missing: Trigger 'this card destroys a monster by battle' (ON_BATTLE_DESTROYED is the reverse case). SPECIAL_SUMMON cannot name the destroyed card and has no position argument.
  - Why: The revive is the whole effect and the card's signature. It is not buildable in v1 because of the trigger and the target.
  - Notes: Research: the code pops whatever is on top of the owner's GY and does not check it is the destroyed card (ghost_knight_of_jackal.c:137). The revive waits until battle resolution (ghost_knight_of_jackal.c:78). Other files call this resolve too (call_of_the_haunted_hooks.c:464, draining_shield_hooks.c:251, code_8041C94_hooks.c:362), so a rebuild must keep those call sites.

### 988 — Kaiser Colosseum

`KAISER_COLOSSEUM` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While face-up (not negated by Imperial Order), the opponent cannot summon, set or move a monster onto their side if that would make their monster count exceed the controller's monster count. No cap applies while the controller has no monsters. — *Controller must have at least one monster on their side (kaiser_colosseum.c:68-69). Cards already on the field are not affected.*
- **Differs from print:**
  - Matches the printed text.
  - card_hooks.c:478-496 (GetSpellType override, line 490) classes Kaiser Colosseum as a NORMAL spell for the spell menu, so it can be selected again while face-up. This is a menu quirk; the effect body only re-places the continuous zone.
- **Suggestion:** While face-up: the opponent cannot Summon or Set a monster if their monster count would exceed the controller's monster count.
  - New text: “While you control a monster: Your opponent cannot Summon or Set a monster if that would make their monster count exceed yours.”
  - Skeleton: **RULE** — missing: A field-wide summon/set restriction that compares monster counts. RULE flags apply only to THIS card, and no step blocks summons.
  - Why: It is the card's single continuous rule and its identity.
  - Notes: Research: menu quirk, GetSpellType override (card_hooks.c:478-496, line 490) classes it as a Normal spell, so it can be selected again while face-up. Imperial Order negates it. Cards already on the field are not affected.

### 989 — Nightmare Wheel

`NIGHTMARE_WHEEL` · Continuous Spell · **Two effects (designer call)**

- **In-game now (4):**
  1. [Activate] Activated by choosing 1 monster the opponent controls; the cursor starts on the first opponent monster and only monster zones are accepted. The Wheel stays face-up with that monster's column stored as its target. — *Needs at least one opponent monster on the field (CanActivateNightmareWheel); Imperial Order negates the restriction. The resolve is not wrapped in the spell-through-traps path.*
  2. [Continuous (rule)] While the Wheel is face-up with a live target, that monster cannot declare an attack and cannot change battle position. — *Lasts while the Wheel is face-up and its target is still in place; Imperial Order negates.*
  3. [Other] When the targeted monster leaves its zone (any clear of that zone), the Wheel is destroyed and sent to its owner's graveyard. — *Triggered from ClearZone; only when the cleared zone is the Wheel's target column.*
  4. [Turn start] At the Standby Phase of the Wheel controller's turn, if the Wheel is still on the field with a live target, 500 damage is dealt to the opponent. — *Wheel must sit in the active duelist's Spell/Trap Zone; no Imperial Order negation. No flag limits it; it fires once per Wheel per standby.*
  - Note: Converted on this branch to skeleton entries (tools/effect_scripts_manifest.json): ACTIVATE (continuous): bind 1 opponent monster (player picks) so it cannot attack or change position, and destroy this card when it leaves; ON_STANDBY (once per face-up copy): 500 damage to the opponent; the bespoke code was removed.
  - Note: Implemented as a skeleton entry (ACTIVATE, ON_STANDBY).
- **Differs from print:**
  - Once per turn is not enforced by a flag. It holds only because the standby hook runs once per standby. Two Wheels in the same backrow would each deal 500 (loop at nightmare_wheel.c:297-312).
  - EffectNightmareWheel is not wrapped in Duel_TryResolveSpellThroughTraps (unlike Dust Tornado, Diffusion Wave-Motion, Big Bang Shot), so a trap response to the activation was not found in the code.
  - The AI target choice was not traced. The AI and the human both go through BeginNightmareWheelTargeting, which starts the cursor on the first valid opponent monster.
  - Executor Makyura lists NIGHTMARE_WHEEL in TrapHasImmediateSpellEffectHandler (permanent_effects/executor_makyura.c:114). Its path for copying the Wheel was not traced.
- **Suggestion:** Both effects: the target lock (the Wheel is destroyed when the target leaves) and the Standby damage.
  - New text: “Target 1 monster your opponent controls: it cannot attack or change its position. When it leaves the field, destroy this card. During your Standby Phase: inflict 500 damage to your opponent.”
  - Skeleton: **ACTIVATE** (stays on field) → `BIND(who=OPP, pick=True, rules=['CANNOT_ATTACK', 'CANNOT_CHANGE_POSITION'], destroy_self_when_target_leaves=True)` ; **ON_STANDBY** → `CHANGE_LP(who=OPP, amount=-500)` — v1
  - Why: Both effects are built on this branch as two entries: the bind (SK_BIND, with destroy_self_when_target_leaves) and the Standby damage (ON_STANDBY, SK_CHANGE_LP).
  - Notes: The continuous spell has stays_on_field, so no SK_DESTROY_SELF is added. The bind's destroy_self_when_target_leaves destroys it when the target leaves (Effect_OnZoneLeave). The Standby entry runs once per face-up copy. Research: once per turn is only implied by the standby hook (turn_effect_hooks.c:446). Research: the in-game damage hook is already ON_STANDBY-shaped. Designer decision 2026-10-30: the card needs both effects.

### 990 — Mirror Wall

`MIRROR_WALL` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (stats)] An opponent monster that attacks while Mirror Wall is face-up has its ATK halved (rounded down). The halving is marked per monster zone, applied in the battle, and reapplied to the stat display while the Wall stays face-up. The mark clears when the monster's zone is cleared or when the Wall leaves. — *The Wall must be in the defending (non-turn) duelist's backrow, face-up, and not just set (a Wall set this turn is ignored until the aging pass). Royal Decree negates it. Only monster attack actions (ids 1, 2, 4, 5, 6) apply.*
  2. [Turn start] At the Standby Phase of the Wall's controller, the controller pays 2000 LP if able. If the controller has less than 2000 LP, the Wall is destroyed and the halved marks are cleared. — *Only the active duelist's backrow is checked; the Wall must be face-up. Paying can take LP to 0.*
  - Note: Implemented as a skeleton entry (TRAP_ON_ATTACK).
- **Differs from print:**
  - Code-only detail (not in printed text): a Wall set during a turn is ignored until the aging pass in TryActivatingTurnEffects (turn_effect_hooks.c:439). A trap set this turn therefore does nothing until its next turn-start pass.
  - No other printed-vs-code difference found.
- **Suggestion:** While face-up: each opponent monster that attacks has its ATK halved for as long as this card remains on the field.
  - New text: “Each monster your opponent controls that attacks while this card is face-up has its ATK halved for as long as this card remains.”
  - Skeleton: **PERMANENT** — missing: ATK halving is multiplicative; STAGE is a fixed +/- 500 per stage. There is also no 'attacks while this card is face-up' trigger in v1.
  - Dropped: Effect 2: ON_STANDBY pay 2000 LP or destroy this card. Needs a pay-or-destroy choice (an LP cost plus a condition), not in v1.
  - Why: The halving is the printed signature. The Standby upkeep is a drawback and is dropped.
  - Notes: Halving is integer division by 2 (research). A Wall set this turn is ignored until its first turn-start pass (turn_effect_hooks.c:439, research). This is a continuous trap, so DESTROY_SELF must NOT be auto-added for it.

### 991 — Maju Garzett

`MAJU_GARZETT` · Effect Monster · **Already one effect**

- **Summon procedure:** Tribute Summon: 2 Tributes (Level 7). The tribute count helper (GetMonsterNumRequiredTributesForHandSlot) was not traced in detail.
- **In-game now (1):**
  1. [Continuous (stats)] After its Tribute Summon, Maju's ATK is set to the sum of the ATK values captured from the monsters Tributed for it. The value is stored per monster zone at summon time and is not recalculated later. — *Applies only when Maju is Tribute Summoned with pending tributes. Each tribute's ATK is captured as it is sent: by the player via the monster action menu, or by the AI tribute hook.*
- **Differs from print:**
  - Printed says 'original ATK' of the Tributed monsters. The code captures each tribute with SetFinalStat (field and stage modifiers, plus any continuous ATK changes applied during that call; permanent_effects/maju_garzett.c:111-113). A boosted tribute therefore adds more than its original ATK, and a weakened one adds less.
  - Captured sum is capped at 0xFFFF (maju_garzett.c:116).
- **Suggestion:** Tribute Summon with 2 Tributes; its ATK becomes the combined original ATK of those 2 Tributes.
  - New text: “Tribute Summon: 2 Tributes. This card's ATK becomes equal to the combined original ATK of the 2 monsters Tributed for its Summon.”
  - Skeleton: **PERMANENT** — missing: Setting ATK to a captured value (no SET_ATK step; STAGE is fixed-amount). The captured tribute ATK needs the bespoke tribute hooks.
  - Why: The ATK rule is the one effect; the Tribute Summon is a procedure kept as is.
  - Notes: Summon procedure: Tribute Summon with 2 Tributes (Level 7). Tribute capture is bespoke in two places: the player's monster action menu (monster_effect_hooks.c:2173) and the AI tribute hook (ai_tribute_hooks.c:179). This is the most complicated procedure in the batch. Research: captured with SetFinalStat, so boosted tributes add more than their original ATK, which differs from the printed text. Capped at 0xFFFF.

### 992 — Dust Tornado

`DUST_TORNADO` · Trap (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Choose 1 Spell or Trap your opponent controls (face-up or face-down; the cursor starts on the first one). That card is destroyed and sent to the opponent's graveyard, Dust Tornado is destroyed, then you may Set 1 Spell/Trap from your hand face-down into an empty backrow zone (B cancels). — *Needs an opponent Spell/Trap on the field. The Set step needs an empty backrow zone and a Spell/Trap in hand.*
- **Differs from print:**
  - None found. The Set step is optional in code, matching 'can'.
- **Suggestion:** ACTIVATE: destroy 1 Spell/Trap your opponent controls, then optionally Set 1 Spell/Trap from your hand.
  - New text: “Target 1 Spell/Trap your opponent controls; destroy it, then you can Set 1 Spell/Trap from your hand.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=OPP, zone=SPELL_TRAP, count=1, pick=True)` → `SET_FROM_HAND (NOT IN V1)(who=SELF, zone=SPELL_TRAP, count=1, optional=True)` — missing: SET_FROM_HAND step (optional set of a Spell/Trap from hand into an empty backrow zone). The DESTROY step alone is buildable.
  - Why: The destroy is the core effect. The optional Set is a second step kept in the text but not buildable yet.
  - Notes: If the designer accepts dropping the Set clause, the card becomes expressible with the DESTROY step alone. Research: subtype unknown (one-shot, probably Normal Trap, not confirmed). Executor Makyura can call the same targeting. Research: the Set step is optional in code, matching 'can'.

### 993 — Ectoplasmer

`ECTOPLASMER` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [End Phase] At each End Phase, the turn player must Tribute 1 face-up monster they control, and the opponent takes damage equal to half that monster's original ATK (rounded down; no damage if 0). On your own turn you pick the monster with the cursor and cannot cancel. The AI tributes its highest original-ATK face-up monster (first column on ties). — *Ectoplasmer must be face-up in either player's Spell/Trap Zone (IsEctoplasmerActiveOnField); Imperial Order negates it. If the turn player has no face-up monster, nothing happens.*
- **Differs from print:**
  - Once per turn is not enforced by a flag. It holds because the hook runs once per End Phase.
  - Two Ectoplasmers on the field still produce only one tribute per End Phase (IsEctoplasmerActiveOnField is a boolean; the first card found is used).
- **Suggestion:** ON_END_PHASE: at each End Phase the turn player must Tribute 1 face-up monster; the opponent takes damage equal to half its original ATK.
  - New text: “During each End Phase, the turn player must Tribute 1 face-up monster; the opponent takes damage equal to half its original ATK.”
  - Skeleton: **ON_END_PHASE** → `TRIBUTE (NOT IN V1)(who=TURN_PLAYER, zone=MONSTERS, count=1, pick=True, {face_up_only})` → `CHANGE_LP(who=OPP, amount=-(tributed monster original ATK / 2))` — missing: Forced Tribute as a step (a non-LP cost; v1 has none). CHANGE_LP takes a fixed amount, not half of the tributed monster's ATK.
  - Why: The single continuous End Phase effect is the signature. Both halves need new step types.
  - Notes: This is a continuous spell, so DESTROY_SELF must NOT be auto-added for it. Research: once per turn holds only because the hook runs once per End Phase; two Ectoplasmers still produce one tribute per End Phase. Damage goes to the non-turn duelist. The AI tributes its highest original-ATK face-up monster.

### 994 — Levia Dragon Daedalus

`LEVIA_DRAGON_DAEDALUS` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Once per turn, from the field on your turn, pay the cost (send 1 face-up Umi you control to the GY, or, if the field is Umi, revert the field to Arena instead), then destroy every other card on the field on both sides. Daedalus itself and God cards are spared. Afterwards the Exodia win check and permanent effects are re-run. *(once per turn)* — *Daedalus must be on the active duelist's monster row. You need a face-up Umi in your backrow or the Umi field. Once per turn is enforced by the effect usage table (EFFECT_USAGE_ONCE_PER_TURN) and effectUsedThisTurn.*
- **Differs from print:**
  - Printed cost is 'send 1 face-up Umi'. The code also accepts the Umi field alone as the cost, with no card sent (levia_dragon_daedalus.c:76-82, 103-106).
  - Printed 'destroy all other cards' does not match the code: God cards are skipped (levia_dragon_daedalus.c:130).
- **Suggestion:** IGNITION, once per turn: pay the cost (send 1 face-up Umi you control to the GY), then destroy every other card on the field.
  - New text: “Once per turn: You can send 1 face-up Umi you control to the GY; destroy all other cards on the field.”
  - Skeleton: **IGNITION** → `COST_SEND_TO_GY (NOT IN V1)(who=SELF, zone=SPELL_TRAP, count=1, {card_id=UMI, face_up_only})` → `DESTROY(who=BOTH, zone=MONSTERS, count=ALL, pick=False, {card_kind=MONSTER, exclude_self})` → `DESTROY(who=BOTH, zone=SPELL_TRAP, count=ALL, pick=False)` → `DESTROY(who=BOTH, zone=FIELD, count=1, pick=False)` — missing: The cost: send 1 face-up Umi to the GY is a non-LP cost, which v1 does not have. Also not expressible: the code's fallback that lets the Umi field alone pay (with Umi reverted to Arena), and the God-card exception.
  - Why: The mass destroy with a cost is the card's signature. The destroy steps are buildable; the cost is not.
  - Notes: Research: the code spares God cards (levia_dragon_daedalus.c:130), which the printed text does not; new_text does not mention them, so v1 would destroy God cards unless a god filter is added. Daedalus itself is excluded (exclude_self). Once per turn via effectUsedThisTurn (research).

### 995 — Theban Nightmare

`THEBAN_NIGHTMARE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (stats)] Base ATK is 1500. It gains +1500 ATK (3000 total) while its controller has no cards in hand and all five of its Spell/Trap Zones are empty. DEF stays at the card's base value. — *Checks the hand of the duelist who controls the monster (via Duel_TurnDuelistForFixedDuelist) and the five backrow zones on that side.*
- **Differs from print:**
  - None found.
- **Suggestion:** While its controller has no cards in hand and no cards in Spell & Trap Zones, this card gains 1500 ATK.
  - New text: “While you have no cards in your hand or Spell & Trap Zones, this card gains 1500 ATK.”
  - Skeleton: **PERMANENT** → `STAGE(who=SELF, stages=3, target=THIS)` — missing: The condition (no cards in hand and none in Spell & Trap Zones). PERMANENT has no condition support, so without it the 3 stages would always apply.
  - Why: A single stat effect. 1500 is exactly 3 stages, so there is no rounding.
  - Notes: Research: base ATK 1500, DEF unchanged; the hook checks the hand of the controlling duelist (theban_nightmare.c:21). No once-per-turn flag. Research found no printed-vs-code difference.

### 996 — Big Bang Shot

`BIG_BANG_SHOT` · Equip Spell · **Split (4 → 1)**

- **In-game now (4):**
  1. [Activate] Equips this card to 1 monster on the field (the cursor chooses any monster zone). The equip is recorded in one of three per-side slots. — *The target must be a monster zone (Duel_IsMonsterZoneTarget). The resolve goes through Duel_TryResolveSpellThroughTraps, so a trap can negate the activation.*
  2. [Continuous (stats)] The equipped monster gets +400 ATK (BIG_BANG_SHOT_ATK_BONUS) while its slot is recorded. — *Applied on the stat path for the target's zone; only when the slot's column matches.*
  3. [Continuous (rule)] Piercing: when the equipped monster attacks a Defense Position monster and its ATK is higher than that monster's DEF, the difference (ATK minus DEF) is dealt to the opponent. LP floors at 0. — *Code path runs for battle action id 2 (player attacker) and id 5 (opponent attacker). Treating those ids as the 'attack a Defense Position monster' case is an inference from the ATK-vs-DEF check.*
  4. [When destroyed] When this card leaves the field, the equipped monster is banished (leave-field trigger, not a destruction). — *Handled in the dynamic-equip leave hook; the spell zone must still be linked.*
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - The per-side slot table has 3 entries. A 4th Big Bang Shot overwrites slot 0 (big_bang_shot.c:76-78). The earlier monster's +400 bonus is then lost while its link stays active. The printed text has no limit.
  - When the equipped monster leaves the field, the link is discarded through dynamic_equip.c's target-zone path. Whether the Big Bang Shot card then stays face-up or is sent to the graveyard was not traced.
- **Suggestion:** Equip to 1 monster you control; the equipped monster gains 500 ATK (400 rounded to the nearest stage).
  - New text: “Equip only to 1 monster you control. The equipped monster gains 500 ATK.”
  - Skeleton: **PERMANENT** → `STAGE(who=SELF, stages=1, target=EQUIPPED_MONSTER (NOT IN V1), {face_up_only})` — missing: Equip (attaching this card to a monster) is not in v1; equip spells are on the not-expressible list. STAGE has no EQUIPPED_MONSTER target.
  - Dropped: Effect 3: piercing (CONTINUOUS_RULE) when the equipped monster attacks a Defense Position monster. Damage-step modifier, not in v1.; Effect 4: banish the equipped monster when this card leaves the field. Leave-field trigger, not in v1.
  - Why: The ATK bonus is the core stat effect and becomes a single STAGE once equip exists. Piercing and banish are riders.
  - Notes: Activation (equip) is the mechanism of the kept effect, not counted as a separate effect. Printed +400 is not a stage multiple; nearest stage is 1 (+500), a +100 change. Research: three slots only; a 4th Big Bang Shot overwrites slot 0 and the earlier bonus is lost while its link stays (big_bang_shot.c:76-78). Research: piercing is inferred from ATK vs DEF checks on battle action ids 2 and 5.

### 997 — Polymerization

`POLYMERIZATION` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Fusion Summon: the player picks one feasible fusion recipe, and its materials are paid from the hand/field pool (materials go to GY). The AI automatically picks the highest-ATK feasible recipe. — *Needs at least 2 eligible monsters in the material pool and at least one feasible recipe. Pool = hand + field, or hand + field + GY when Cybernetic Fusion Support is active (then materials are banished). When gRuntimeConfig.enable_extra_deck is on, the player path only offers recipes whose result is in the active deck's extra deck list; if none, popup 2 is shown and it fails. No LP cost.*
- **Differs from print:**
  - AI path (polymerization.c:88-110) does not apply the extra deck filter, so the AI can fuse a recipe the deck does not list.
  - Printed text says materials come from hand or field; with Cybernetic Fusion Support active the code also uses the GY and banishes the materials.
- **Suggestion:** Fusion Summon 1 Fusion Monster from the Extra Deck using hand or field monsters as materials.
  - New text: “Fusion Summon 1 Fusion Monster from your Extra Deck, using monsters from your hand or field as Fusion Materials.”
  - Skeleton: **ACTIVATE** → `NEW:FUSION_SUMMON(from=EXTRA_DECK, materials_from=['HAND', 'FIELD'], count=1, pick=True)` — missing: NEW:FUSION_SUMMON action. The Fusion recipe table (fusion_recipes.c) is a procedure and stays as data, but v1 SPECIAL_SUMMON has no EXTRA_DECK source and no material payment. This card's effect is the Fusion Summon itself, so the action is needed.
  - Why: Its only effect is the Fusion Summon, and Fusion is the set's core mechanic.
  - Notes: Current AI path ignores the extra-deck filter that the player path uses; the rewrite should use one path. Cybernetic Fusion Support (GY pool, banish) is another card's rider and is not part of this text.

### 998 — Mobius the Frost Monarch

`MOBIUS_THE_FROST_MONARCH` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] When Tribute Summoned, destroys up to 2 Spell/Trap cards from either side's backrow. The player targets the first with the cursor, then may pick a second; cancelling the second prompt stops early. The AI destroys two automatically. — *Only on Tribute Summon of this card. Targets must be spell/trap cards in OPPONENT_BACKROW or PLAYER_BACKROW (monsters and the field spell zone are not scanned). Once per summon: zone unk4 flag; set to 1 after the first destroy and to 2 when the second is done or no target remains; cancel also sets 1.*
- **Differs from print:**
  - AI target order: FindFirstMobiusTarget scans OPPONENT_BACKROW first (mobius_the_frost_monarch.c:53). That fixed row is the AI's own backrow when the AI controls Mobius, so the AI destroys its own spells/traps before the player's.
  - GetDuelistForFixedZone (mobius_the_frost_monarch.c:73-83) decides the GY owner from whose turn it is. On the AI's turn the owners are swapped (player row -> DUEL_OPPONENT, opponent row -> DUEL_PLAYER), so destroyed cards go to the wrong player's GY. On the player's turn it is correct.
- **Suggestion:** On Tribute Summon: destroy up to 2 Spell/Trap cards on the field.
  - New text: “If this card is Tribute Summoned: Target up to 2 Spell/Trap cards on the field; destroy those targets.”
  - Skeleton: **ON_SUMMON** → `DESTROY(who=BOTH, zone=SPELL_TRAP, count=2, pick=True)` — missing: 'Up to N' (optional count) on DESTROY. v1 count is fixed, so pick:true forces exactly 2 targets; the player cannot stop at 1.
  - Why: Single effect; the 'destroy Spell/Trap cards' identity is kept, and only the optional count is missing.
  - Notes: Mobius is Level 6 (tribute). Same ON_SUMMON Special Summon caveat as Zaborg. Research bugs (AI scans its own backrow first; GY owner swapped on AI turns) are fixed by the skeleton if built correctly. Whether the field spell zone counts as SPELL_TRAP is not known.

### 999 — Amazoness Archer

`AMAZONESS_ARCHER` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Ignition: tribute 2 monsters you control, then inflict 1200 damage to the opponent. The player picks the 2 monsters with the cursor; the AI tributes its first two monsters automatically. — *Cost: send 2 of your own monsters to the GY (the player path does not exclude the Archer itself from the pool). Needs at least 2 monsters on your side of the field. Multiple uses per turn allowed (EFFECT_USAGE_MULTIPLE_PER_TURN; CanUseMonsterEffect returns TRUE).*
- **Differs from print:**
  - On the AI's turn the damage goes to the AI itself: ApplyArcherDamage (amazoness_archer.c:59) uses 'u8 target = (WhoseTurn() == DUEL_PLAYER) ? INACTIVE_DUELIST : ACTIVE_DUELIST;'. Duel_ChangeLp takes turn-relative duelists (duel_helpers.c:608-616), so when the AI's turn activates its Archer, ACTIVE_DUELIST is the AI and it takes the 1200. Looks like an inverted expression; verify in-game.
  - Printed 'Tribute 2 monsters' is implemented with the Archer allowed to tribute itself (no self-exclusion in CountTributeTargets or the first pick).
- **Suggestion:** Ignition: tribute 2 monsters you control; inflict 1200 damage to your opponent.
  - New text: “You can Tribute 2 monsters you control; inflict 1200 damage to your opponent.”
  - Skeleton: **IGNITION** → `NEW:TRIBUTE_COST(who=SELF, zone=MONSTERS, count=2, pick=True)` → `CHANGE_LP(who=OPP, amount=-1200)` — missing: Tribute as a cost (NEW:TRIBUTE_COST). v1 lists non-LP costs as not expressible. The damage step itself is v1.
  - Why: Single effect; it is the Amazoness support damage source and the card's identity.
  - Notes: Current AI-turn code appears to send the 1200 to the AI itself (ApplyArcherDamage uses an inverted turn-relative expression). Not run in-game. The Archer may tribute itself as printed; the current code allows that. No once-per-turn limit is printed; the current code allows multiple uses per turn.

### 1000 — Harpie Lady 1

`HARPIE_LADY_1` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (stats)] All WIND monsters on the field (both sides) gain +300 ATK while a Harpie Lady 1 is face-up in a monster zone. Multiple copies do not stack. — *Only monsters get the bonus (type below spell). The Harpie Lady 1 must be in monster row 1 or 2 and pass the check IsCardFaceUp(hl1) \|\| hl1->isDefending == FALSE.*
  2. [Continuous (rule)] Name alias: the card counts as 'Harpie Lady' for the Harpie-name spell and trap effects. — *Implemented as id lists in each Harpie-name effect, not as a general name check.*
  - Note: Implemented as a skeleton entry (PERMANENT).
- **Differs from print:**
  - Name alias is per-file id lists; any Harpie-name card or effect missing from those lists would not match. Not audited beyond the listed files.
- **Suggestion:** While face-up in a monster zone: all WIND monsters on the field (both sides) gain 1 stage (500 ATK).
  - New text: “(Always treated as Harpie Lady.) All WIND monsters on the field gain 500 ATK.”
  - Skeleton: **PERMANENT** → `STAGE(who=BOTH, stages=1, target=ALL, {card_kind=MONSTER, attribute=WIND})` — v1
  - Why: Its single ATK aura is the effect. The name alias is a card property, not an effect, so it stays in the text.
  - Notes: Rounding: printed +300 is not a stage multiple, so it becomes 1 stage (+500). Research: copies do not stack in-game; confirm the v1 ALL-matching STAGE does not apply once per copy. Research counted 2 effects; the second was the Harpie name alias (per-file id lists), which I do not count as an effect.

### 1001 — Harpie Lady 2

`HARPIE_LADY_2` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Battle destruction] When this card destroys a monster by battle (either player's Harpie Lady 2), that monster's graveyard permanent effects are marked for negation; the next graveyard-zone permanent-effect scan for that monster is suppressed. — *Monster-vs-monster battle (action id 1, 2 or 5) where the Harpie Lady 2 is the destroyer; the battle-destroy flag must be set.*
  2. [Continuous (rule)] Name alias: the card counts as 'Harpie Lady' for the Harpie-name spell and trap effects. — *Implemented as id lists in each Harpie-name effect.*
  - Note: Not converted in the implementation pass: missing building block NEGATE_MONSTER_EFFECT (no negate-effects op, and ON_BATTLE_DESTROYS names the winner only); current C behaviour kept (status not recorded in the notes; C in src_custom/permanent_effect_hooks.c).
- **Differs from print:**
  - Printed says 'Flip monsters'. The code does not check for a Flip monster; it negates any monster destroyed by this Harpie Lady 2 in battle.
  - The only consumer is the graveyard permanent-effect scan (permanent_effect_hooks.c:1162, turnRow 6/7). Flip or field effects of the destroyed monster are not checked by this path, so 'negate Flip effects' is likely not what happens in practice.
  - The negation id stays set until consumed or cleared by HarpieLady2_ClearNegatedCard; that function's callers were not traced.
- **Suggestion:** ADD (printed text, simplified): when this card destroys a monster by battle, negate that monster's effects.
  - New text: “(Always treated as Harpie Lady.) When this card destroys a monster by battle, negate the effects of that monster.”
  - Skeleton: **BATTLE_DESTROYS_MONSTER (NOT IN V1)** → `NEGATE_MONSTER_EFFECTS (NOT IN V1)(who=BOTH, zone=MONSTERS, count=1, {card_kind=MONSTER})` — missing: Trigger 'this card destroys a monster by battle' (not in v1). A monster-effect negation step (NEGATE only sees Spell activations).
  - Why: The working code does not do the printed effect, so there is no working effect to keep. I took the printed text as the one effect. The name alias stays.
  - Notes: Research: the existing code only suppresses the graveyard permanent-effect scan for the destroyed monster (permanent_effect_hooks.c:1162); Flip or field effects are not checked, so 'negate Flip effects' is likely not what happens in-game. Research confidence medium. If you count that scan as working, change the verdict to KEEP. 'Flip monsters' is dropped from the text (no flip filter key). Research: the same path is shared with ANCIENT_GEAR_BEAST.

### 1002 — Harpie Lady 3

`HARPIE_LADY_3` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] In a monster-vs-monster battle involving this card, the opposing monster that battled it (in the column it occupied) gets an attack-lock counter of 2. While the counter is above 0, that monster cannot declare an attack. — *Battle action id 1, 2 or 5. The lock is stored per monster-zone column, not per card, so a different monster moving into that column inherits it.*
  2. [Continuous (rule)] Name alias: the card counts as 'Harpie Lady' for the Harpie-name spell and trap effects. — *Implemented as id lists in each Harpie-name effect.*
  - Note: Not converted in the implementation pass: one-off mechanic: an any-battle trigger with a timed attack lock over the opponent's next 2 turns; current C behaviour kept (partly works: the lock covers only the next turn and is stored per column).
- **Differs from print:**
  - Duration: printed 'next 2 turns' of the opponent. The counter is set to 2 during the battle turn and decremented on every turn change (duel_attack_restrictions.c:31-37). The first change leaves 1 (locked during the opponent's next turn) and the second leaves 0, so the lock appears to cover only the opponent's next turn.
  - HarpieLady3_RefreshAttackRestrictions (harpie_lady_3.c:82) has no callers. The real decrement is in duel_attack_restrictions.c.
- **Suggestion:** In a battle involving this card, the opposing monster that battled it cannot declare an attack during your opponent's next 2 turns.
  - New text: “(Always treated as Harpie Lady.) A monster that battles this card cannot attack during your opponent's next 2 turns.”
  - Skeleton: **BATTLED_BY_THIS_CARD (NOT IN V1)** → `ATTACK_LOCK (NOT IN V1)(who=OPP, zone=MONSTERS, count=1, duration=2 opponent turns)` — missing: No battle-involvement trigger in v1 (ON_BATTLE_DESTROYED is for this card being destroyed). No attack-lock step with a turn counter (counters are not in v1).
  - Why: The attack lock is the card's effect. It works in code but is not buildable in v1.
  - Notes: Research: the code counter covers only the opponent's next turn (set to 2, decremented on each turn change; duel_attack_restrictions.c:31-37), so the printed 'next 2 turns' is not matched. The lock is stored per monster column, not per card, so a different monster in that column inherits it. HarpieLady3_RefreshAttackRestrictions has no callers (research). Name alias unchanged.

### 1003 — Spell Economics

`SPELL_ECONOMICS` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While a face-up Spell Economics is in the active duelist's Spell/Trap Zone (and Imperial Order is not negating it), the LP cost is skipped for the spells whose code checks it: Confiscation, Twister, Toon World, Delinquent Duo, Dark Magic Veil, Dimension Fusion, Final Countdown, A Hero Lives, Cybernetic Fusion Support, Ultra Polymerization. — *Only spells whose code calls IsSpellEconomicsActiveForActiveDuelist are affected. Spells that charge their own LP elsewhere are not.*
- **Differs from print:**
  - Not a global waiver. Spells that pay LP inside their own body without calling IsSpellEconomicsActiveForActiveDuelist still pay: Premature Burial (800), Autonomous Action Unit (1500), Diffusion Wave-Motion (1000).
  - Any other LP-cost spell not on the list above is also still charged.
- **Suggestion:** While face-up in the active duelist's Spell/Trap Zone: you do not pay LP to activate Spell Cards.
  - New text: “You do not pay Life Points to activate Spell Cards.”
  - Skeleton: **RULE** — missing: A global LP-cost waiver for Spell activations. RULE flags are fixed per card and cannot waive costs.
  - Why: It is the card's single continuous rule and its identity.
  - Notes: Research: in code the waiver applies only to the 10 spells that call IsSpellEconomicsActiveForActiveDuelist. Premature Burial (800), Autonomous Action Unit (1500) and Diffusion Wave-Motion (1000) still charge LP, and so does any other LP-cost spell not on that list. new_text stays as printed.

### 1004 — The Sanctuary in the Sky

`THE_SANCTUARY_IN_THE_SKY` · Field Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Activating it switches the duel terrain to the custom Sanctuary field (CUSTOM_FIELD_SPELL_SANCTUARY_IN_THE_SKY, field FIELD_CUSTOM_SANCTUARY_IN_THE_SKY). The card itself is sent to the Graveyard during activation (it is not in the list of custom field spells that remain on the field), while the terrain stays active through gActiveCustomFieldSpellId. — *Card must be found in a field-spell zone (GetFieldSpellZone); spell resolves through TryActivateCustomFieldSpell.*
  2. [Continuous (rule)] While the Sanctuary terrain is active, in any monster-vs-monster battle the controller of a Fairy-type monster takes no battle damage: their LP is reset to the value from before the battle damage. This applies to both players, and the other side's battle damage is unchanged. — *Requires gActiveCustomFieldSpellId == CUSTOM_FIELD_SPELL_SANCTUARY_IN_THE_SKY and battle action id 1, 2, 5 or 6; Fairy check is gCardInfo.type == TYPE_FAIRY on each side's battling card.*
  - Note: Not converted in the implementation pass: one-off mechanic: a field-wide battle-damage rule on a custom field spell; current C behaviour kept (broken: the card goes to the GY on activation, while the backrow checks expect it on the field).
- **Differs from print:**
  - Printed text has only the battle-damage clause; the terrain switch in effect 1 is extra in-game behaviour from the custom field-spell system.
  - Card placement after activation: RunFieldSpellActivation clears the activating card to the GY because Sanctuary is not in CustomFieldSpellRemainsOnField. Several other cards test Duel_IsBackrowCardOnField(THE_SANCTUARY_IN_THE_SKY), e.g. Celestial Knightlord Parshath (its C file, then at lines 88 and 138, was deleted in V4), the_agent_of_mysteru_earth.c:40, the_agent_of_entropy_uranus.c:137, the_agent_of_judgment_saturn.c:44, protector_of_the_agents_moon.c:55, the_agent_of_life_neptune.c:28. By code reading those checks look false after a normal activation, so their 'Sanctuary on field' conditions may never be met. Worst case: zeradias_herald_of_heaven.c:14-27 destroys Zeradias whenever no face-up Sanctuary is in the backrow, so it would self-destroy under this reading. Verify in-game.
  - Sacred Waters re-places Sanctuary from the Deck into a backrow slot (the_sacred_waters_in_the_sky.c:406-418) and then runs the same activation path, so it also ends in the GY by code reading.
- **Suggestion:** Battle damage to the controller of a Fairy monster from a battle involving it becomes 0.
  - New text: “Battle damage to the controller of a Fairy monster from a battle involving it becomes 0.”
  - Skeleton: **RULE** flags: `NEW:NO_BATTLE_DAMAGE_IF_FAIRY_INVOLVED` — missing: NEW:NO_BATTLE_DAMAGE_IF_FAIRY_INVOLVED rule flag (not in v1). The Sanctuary terrain itself is not expressible (field-spell terrain changes).
  - Dropped: Terrain switch to the custom Sanctuary field on activation. Terrain changes are not a v1 effect. It is kept only as the field mechanism the battle clause needs, and is not counted as a card effect.
  - Why: The battle clause is the only effect the printed text states, and it is a rule, not a terrain change.
  - Notes: Current code sends Sanctuary to the GY on activation, while the battle clause needs it to stay active. Other cards test for Sanctuary in the backrow (Parshath, the Agents, Zeradias). Zeradias destroys itself when no face-up Sanctuary is in the backrow, so those checks look broken today. Sacred Waters re-places Sanctuary. The designer must decide where Sanctuary lives before rewriting.

### 1005 — Mirror Force

`MIRROR_FORCE` · Normal Trap · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] Responds to an attack declaration by a monster. Destroys every monster the attacking duelist controls whose isDefending flag is FALSE (Attack Position), including the attacker, then destroys Mirror Force itself from the backrow. — *Trap activation gate: the origin card of the attack must be a monster (GetTypeGroup == TYPE_GROUP_MONSTER). No check for face-up status, God Cards, or 'Defense Position' beyond the isDefending flag. Each destruction goes through Duel_DestroyZone, so vanilla/custom protections still apply.*
- **Differs from print:**
  - The loop does not skip God Cards. Duel_DestroyZone (duel_helpers.c:778) has no God Card check, so a God Card in Attack Position (e.g. Blue-Eyes Chaos Dragon, which IsGodCard reports as TRUE) would be destroyed by this trap.
  - Only the isDefending flag is checked, not isFaceUp.
  - Printed text says 'opponent's Attack Position monsters'; the code destroys the attacking duelist's monsters, which is the same side from the trap controller's view.
- **Suggestion:** When an opponent's monster declares an attack: destroy all their Attack Position monsters.
  - New text: “When an opponent's monster declares an attack: Destroy all your opponent's Attack Position monsters.”
  - Skeleton: **NEW:ON_ATTACK_DECLARED** → `DESTROY(who=OPP, zone=MONSTERS, count=ALL, {NEW:battle_position=ATTACK, NEW:exclude_god_cards})` — missing: NEW:ON_ATTACK_DECLARED trigger (a Trap responding to an attack declaration; v1 only has ON_OPP_ACTIVATE for Spell/Trap activations). Also needs a battle_position filter and a God Card exclusion. count ALL and DESTROY are v1.
  - Why: Single effect and the card's identity. Its trigger is the only gap.
  - Notes: Current code has no God Card check, so an Attack Position Blue-Eyes Chaos Dragon would be destroyed. The exclusion is a designer decision (the printed text does not say it). The attacker is destroyed too, as it is an Attack Position monster of the opponent.

### 1006 — Chaos Command Magician

`CHAOS_COMMAND_MAGICIAN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Responds to activation] While face-up, when a Monster Card's effect targets this card, that effect is negated (blocked on this zone) and a popup is shown. The Magician's own effects are excluded. — *The origin must be a monster card; spell and trap targeting is not negated. Applies to both players' monster effects; cursor-target selection and AI target confirmation both call it. No once-per-turn limit.*
- **Differs from print:**
  - None found beyond the monster-only limit printed as 'Monster Card'.
- **Suggestion:** While face-up: negate the effect of a Monster Card that targets this card.
  - New text: “While face-up: Negate the effect of a Monster Card that targets this card.”
  - Skeleton: **ON_TARGETED_BY_MONSTER_EFFECT (NOT IN V1)** → `NEGATE_TARGETING_MONSTER_EFFECT (NOT IN V1)(who=BOTH, zone=MONSTERS, count=1)` — missing: A trigger for 'a monster effect targets this card' (ON_OPP_ACTIVATE sees Spell activations only). NEGATE is only available with ON_OPP_ACTIVATE in v1.
  - Why: A single protective negation is the card's effect.
  - Notes: Research: Spell and Trap targeting is not negated (card_passives/chaos_command_magician.c:67-76). Monster-only; the Magician's own effects are excluded. No once-per-turn limit. The research trigger name ON_CARD_ACTIVATE is not a v1 trigger.

### 1007 — Book of Life

`BOOK_OF_LIFE` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Special Summons the top card of your own graveyard (the card placed there last, whatever its type) face-up in Attack Position. Then banishes 1 monster from the opponent's graveyard (you choose from a menu if there are several and it is your turn; the AI takes the first). Then Book of Life is destroyed. — *Gate: a free monster zone for you, any Zombie in your GY, any monster in the opponent's GY; Archlord Kristya lock blocks it. No LP cost. Trap negation goes through Duel_TryResolveSpellThroughTraps.*
- **Differs from print:**
  - Own-graveyard target is not chosen. The code summons the top card of your graveyard with CARD_NONE (book_of_life.c:186). The Zombie check is only a gate (GyHasMatchingCard), so a non-Zombie on top is summoned, and a non-monster top card is not guarded in Duel_SpecialSummonFromGrave.
  - The banish step runs even if the summon fails; only DUEL_ACTION_DUEL_OVER is checked (book_of_life.c:186-192).
- **Suggestion:** ACTIVATE: Special Summon 1 Zombie from your Graveyard, then banish 1 monster from your opponent's Graveyard.
  - New text: “Target 1 Zombie in your GY and 1 monster in your opponent's GY; Special Summon the first, and banish the second.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_kind=MONSTER, type=ZOMBIE})` → `BANISH(who=OPP, zone=GRAVEYARD, count=1, pick=True, {card_kind=MONSTER})` — v1
  - Why: One activation with two v1 steps that match the printed targets.
  - Notes: Research: in-game the summon takes the top card of your own GY (book_of_life.c:186), not a targeted Zombie; v1 SPECIAL_SUMMON takes the first Zombie, which matches the print. The gate needs a Zombie in your GY and a monster in the opponent's GY. Research: the banish still runs if the summon fails. The Archlord Kristya lock is an outside lock, not card text. Spell subtype unknown in repo.

### 1008 — Book of Taiyou

`BOOK_OF_TAIYOU` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Choose 1 face-down monster on either side of the field (opponent's row searched first; the cursor starts on the first one). It is turned face-up in Attack Position, then Book of Taiyou is destroyed. — *Needs at least one face-down monster in a monster zone. The resolve goes through the spell-through-traps path (trap negation possible).*
- **Differs from print:**
  - None found.
- **Suggestion:** ACTIVATE: flip 1 face-down monster on either side of the field face-up into Attack Position.
  - New text: “Flip 1 face-down monster on the field into face-up Attack Position.”
  - Skeleton: **ACTIVATE** → `FLIP_UP_ATTACK (NOT IN V1)(who=BOTH, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER, face_down_only})` — missing: A flip / battle-position step (no such action in v1), and a face-down-only filter (the only key is face_up_only).
  - Why: A single effect; only a flip step and a face-down filter are missing.
  - Notes: Research: the opponent's row is searched first, cursor starts on the first one; trap negation goes through Duel_TryResolveSpellThroughTraps. Research found no printed-vs-code difference. Spell subtype unknown in repo.

### 1009 — De-Fusion

`DE_FUSION` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Choose 1 face-up Fusion Monster (either side) that has a recipe in fusion_recipes.c. That monster is sent to the GY (not the Extra Deck), De-Fusion goes to the GY, and the activating duelist then Special Summons the recipe's concrete (named) materials face-up in Attack Position into its monster row, until the row is full. Materials are summoned without checking that they are in the GY. — *Target: monster with FUSION_CARD colour and a FusionRecipe, in a fixed monster row, zone allowed by Duel_SpellMayTargetMonsterZone. Active monster row needs free zones for all recipe materials (including generic slots); if the target sits in your own row its zone counts as free. Player: cursor state DUEL_CURSOR_DE_FUSION_TARGET, opening on the first valid target. AI: first valid target scanning opponent monster row first, then player row.*
- **Differs from print:**
  - Target goes to the Graveyard (ClearZoneAndSendMonToGraveyard -> GraveyardExpand_PushTurn, card_passive_hooks.c:86) instead of the Extra Deck as printed.
  - The 'if all materials are in your GY' condition is not checked. Materials are Special Summoned from nowhere; the summon does not require them to be in the GY.
  - Generic material slots of the recipe (e.g. 'any Elemental HERO') are skipped, so only concrete materials are summoned.
  - Summoning stops early when the monster row runs out of zones (SummonFusionMaterials break), with no error.
- **Suggestion:** Return 1 face-up Fusion Monster to the Extra Deck, then Special Summon its Fusion Materials from your GY.
  - New text: “Target 1 Fusion Monster on the field; return it to the Extra Deck, then Special Summon its Fusion Materials from your GY.”
  - Skeleton: **ACTIVATE** → `NEW:RETURN_TO_EXTRA_DECK(who=BOTH, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER, NEW:is_fusion_monster, face_up_only})` → `SPECIAL_SUMMON(from=GRAVEYARD, count=ALL, {NEW:materials_of_target})` — missing: NEW:RETURN_TO_EXTRA_DECK (v1 has RETURN_TO_HAND only). The 'if all materials are in your GY' condition (no 'if' gate). A filter that picks the target's recipe materials (NEW). The current build sends the target to the GY and summons materials without checking the GY.
  - Why: Single Spell effect; the Fusion-undo is its identity and it works in-game today (apart from the GY/Extra Deck difference).
  - Notes: Recipes are shared (fusion_recipes.c). The current path skips generic material slots and stops silently when the row is full. The printed text allows either side for the target; the current code also does.

### 1010 — Diffusion Wave-Motion

`DIFFUSION_WAVE_MOTION` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Pay 1000 LP and send this card to the GY. The chosen Level 7+ Spellcaster (cursor for you; highest-ATK eligible one for the AI) is turned face-up and attacks each opponent monster once in column order, flipping each opponent monster face-up first. Afterwards all your monsters are locked (isLocked). The attack loop stops if the attacker leaves the field. — *Opponent must control a monster; you need at least 1000 LP; target must be a Level 7+ Spellcaster in your monster row. Trap negation is checked with the LP cost parameter (Duel_TryResolveSpellThroughTrapsEx).*
- **Differs from print:**
  - The clause 'the effects of monsters destroyed by these attacks cannot activate and are negated' has no code. The only mention is the dispatcher in spell_effect_hooks.c:77.
  - Opponent monsters are flipped face-up before their attacks (Berserk Dragon style). The printed text does not say this.
  - 'Other monsters cannot attack' is done by setting isLocked on all your monsters, including the attacker. The exact effect of isLocked on attacks was not traced.
- **Suggestion:** ACTIVATE: pay 1000 LP; a Level 7+ Spellcaster you control attacks each opponent monster once this turn, and your other monsters cannot attack.
  - New text: “Pay 1000 LP. 1 Level 7+ Spellcaster you control must attack each opponent monster once this turn; your other monsters cannot attack.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-1000)` → `FORCE_ATTACK_ALL (NOT IN V1)(who=SELF, zone=MONSTERS, count=1, pick=True, {type=SPELLCASTER, level_min=7})` → `LOCK_OTHER_MONSTERS (NOT IN V1)(who=SELF, zone=MONSTERS)` — missing: Forced attack-all sequence (multi-attack that flips opponent monsters first), the 'your other monsters cannot attack' lock, and the 'opponent controls a monster' condition.
  - Why: One activation whose core is the forced attack. The LP cost is a plain LP cost. The text's negation clause has no code and is left out of new_text.
  - Notes: Research: the clause 'effects of monsters destroyed by these attacks are negated' has no code; the only mention is a dispatcher at spell_effect_hooks.c:77. Attack-all uses a Berserk Dragon-style loop (diffusion_wave_motion.c:131). Research: the lock is done with isLocked on all your monsters, including the attacker. Spell Economics does not waive this LP cost.

### 1011 — Autonomous Action Unit

`AUTONOMOUS_ACTION_UNIT` · Equip Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Pay 1500 LP, take the top card of the opponent's graveyard, and if it is a monster, Special Summon it to your field face-up in Attack Position and equip it to this card. — *Your monster zone needs a free slot; the opponent's graveyard top card must be a monster; you need 1500 LP; Archlord Kristya lock blocks it. LP is paid after the activation text, then the card is taken from the top of the graveyard.*
  2. [When destroyed] When this card leaves the field, the equipped monster is destroyed. — *Dynamic-equip leave hook, destroy branch for Autonomous Action Unit.*
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - Printed says 'target 1 monster in your opponent's Graveyard'. The code only uses the top card (last card placed there). Other monsters in the graveyard cannot be chosen.
  - Spell Economics does not waive this card's 1500 LP.
- **Suggestion:** ACTIVATE: pay 1500 LP; Special Summon 1 monster from your opponent's Graveyard to your side in face-up Attack Position, equipped to this card.
  - New text: “Pay 1500 LP. Special Summon 1 monster from your opponent's Graveyard to your side in face-up Attack Position; equip it to this card.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-1500)` → `SPECIAL_SUMMON(from=GRAVEYARD, who=OPP (NOT AN ARG IN V1), count=1, {card_kind=MONSTER})` → `EQUIP (NOT IN V1)(target=SUMMONED_MONSTER)` — missing: Equip (attach this card to a monster) is not in v1. SPECIAL_SUMMON has no 'from the opponent's GY' argument; in code only the top card of the opponent's GY is eligible (autonomous_action_unit.c:77).
  - Dropped: Effect 2: ON_DESTROY: when this card leaves the field, destroy the equipped monster. Leave-field trigger not in v1, and the equip it depends on is missing.
  - Why: The LP cost plus the summon is the signature. The destroy rider is dropped.
  - Notes: Research: the LP is paid before the summon, so it is gone even if the summon fails. Spell Economics does not waive the 1500 LP. Research: the code takes only the top card of the opponent's GY, while the printed text says any monster there.

### 1012 — A Legendary Ocean

`A_LEGENDARY_OCEAN` · Field Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Switches the duel terrain to FIELD_UMI through the custom field-spell system (CUSTOM_FIELD_SPELL_A_LEGENDARY_OCEAN). The card goes to the GY on activation; the Ocean state is kept in gActiveCustomFieldSpellId until another field spell replaces it. While active, vanilla Umi's own stat modifiers are switched off (only the WATER bonus applies). — *Same as other field spells: requires a field-spell zone holding the card.*
  2. [Continuous (stats)] WATER monsters on the field (both players) get +200 ATK and +200 DEF, applied per field zone. Cap at 0xFFFE; 0xFFFF (unknown) stats are left alone. — *Card colour must be NORMAL, EFFECT, FUSION or RITUAL (Synchro, Xyz and Link are not included); attribute must be ATTRIBUTE_WATER; no effect when runtime config disable_element_system is set.*
  3. [Continuous (stats)] WATER monsters (same colour set) have their Level reduced by 1 (not below 1) for tribute-requirement calculation, the info-bar level display, and Elemental HERO Necroshade's level. It is not a real level change for other checks. — *Only applies when the Ocean terrain is active and the monster is WATER.*
  - Note: Not converted in the implementation pass: missing building block FIELD_SPELL_HOST (no field row for a PERMANENT guard); current C behaviour kept (works).
- **Differs from print:**
  - 'This card's name is always treated as Umi': no name substitution was found in custom code.
  - The Level reduction is limited to the tribute-count calculation, the info-bar display and Necroshade. GetLegendaryOceanAdjustedLevel has no other callers, so Synchro/Xyz material level checks and Ritual level checks are unaffected.
  - Vanilla Umi's Thunder/Machine stat modifiers are disabled while Ocean is active (card_hooks.c:379). Printed text does not mention this; it is a behaviour difference from a normal Umi field.
  - Buff applies only to monsters in field zones; monsters in hand or deck get no stat change, as printed.
- **Suggestion:** All WATER monsters on the field gain 1 stage (500 ATK and DEF).
  - New text: “All WATER monsters on the field gain 500 ATK and DEF.”
  - Skeleton: **PERMANENT** → `STAGE(who=BOTH, stages=1, target=ALL, {attribute=WATER, card_kind=MONSTER})` — v1
  - Dropped: Terrain switch to the custom Umi field (activation mechanism, not a card effect). Vanilla Umi's stat modifiers are switched off while it is active; this is a side effect of the terrain.; WATER monsters lose 1 Level. There is no LEVEL action in v1, and the current code only changes tribute counts and displays.; 'This card's name is always treated as Umi.' No name-alias action; not implemented today.
  - Why: The WATER stat buff is the printed body effect and maps to a single STAGE step.
  - Notes: Rounding: printed +200 ATK/DEF is 0.4 stage. The suggestion rounds up to 1 stage (+500), which is 2.5 times the printed value. The designer must accept that or the engine needs finer steps. filter card_kind MONSTER includes Synchro, Xyz and Link, which the current code excludes; add a colour filter if that matters. Tornado Wall and Ocean Dragon Lord look for this card on the backrow and will need redesign if the card is a field spell.

### 1013 — Dark Magician of Chaos

`DARK_MAGICIAN_OF_CHAOS` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] Permanent-effect scan on either monster row: if the card's owner has a Spell in their GY and a free hand slot, the owner adds 1 Spell from the GY to hand. On the player's own turn for the player's own card, a deck-menu picker lets the player choose; otherwise the code auto-picks the last Spell in the GY (highest index). *(once per turn)* — *Requires zone->unk4 == 0 (set to 1 after activation). Requires a Spell in the owner's GY and a free hand zone. No End Phase or 'summoned this turn' gate.*
  2. [Battle destruction] When this card destroys a monster by battle (monster-vs-monster battle, action ids 1, 2 or 5), the opposing monster that was sent to the GY by that battle is marked and then banished after damage calculation (Duel_BanishZone). Player-side DMoC is checked first, then opponent-side DMoC. — *Destroyed monster's zone must still hold a monster when resolved; the battle must be a monster-vs-monster battle with the GY flag set for the opposing side.*
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - 'If this face-up card would leave the field, banish it instead' is not implemented; no replacement effect for this card was found.
  - End Phase and 'summoned this turn' timing is not implemented. The permanent-effect scan runs on any board scan (TryActivatingPermanentEffects), so the GY-recovery can fire at other times.
  - Once-per-turn flag (zone->unk4) is set after the picker returns even when the player cancels, so a cancel still uses up the turn's use.
  - Automatic: no yes/no confirmation is shown for the GY recovery; the player only picks the card when it is their own turn.
  - …and 1 more (see research data).
- **Suggestion:** During the End Phase, if this card was summoned this turn: add 1 Spell from your GY to your hand (once per turn).
  - New text: “During the End Phase, if this card was Summoned this turn: Add 1 Spell from your GY to your hand. Once per turn.”
  - Skeleton: **NEW:END_PHASE** → `ADD_FROM_GY(who=SELF, count=1, pick=True, {card_kind=SPELL})` flags: `NEW:GATE_SUMMONED_THIS_TURN`, `NEW:ONCE_PER_TURN_TRIGGER` — missing: NEW:END_PHASE trigger with a 'summoned this turn' gate and a once-per-turn limit for triggers (v1 once-per-turn is built into IGNITION only). Closest v1 approximation: ON_SUMMON + ADD_FROM_GY, which fires immediately instead of in the End Phase.
  - Dropped: When this card destroys a monster by battle, banish that monster after damage calculation. No 'when this card destroys' trigger in v1.; If this face-up card would leave the field, banish it instead. Replacement effect, not implemented today, not in v1.
  - Spin-off: Battle banish of the monster this card destroys: a future Dark Magician-style monster, once an ON_DESTROYS_BY_BATTLE trigger exists.
  - Why: Spell recovery is the card's archetype support (other cards rely on Spells in the GY) and the half that is closest to v1.
  - Notes: The current permanent-effect scan has no End Phase or summoned-this-turn check and fires on any board scan; the new text corrects that. Cancelling the card picker still uses up the once-per-turn in current code. The approximation (ON_SUMMON) is a timing change the designer must approve.

### 1014 — Chaos Emperor Dragon - Envoy of the End

`CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END` · Effect Monster · **Already one effect**

- **Summon procedure:** Special Summon from hand only, by banishing 1 LIGHT and 1 DARK monster from your GY, into an empty monster zone (activated_effects/chaos_emperor_dragon_envoy_of_the_end.c:117-170). Cannot be Normal Summoned/Set via CardRequiresSpecialSummonOnly (code_8043EF4_hooks.c:394-400, used at :430 and :1095). After the Special Summon the card is set face-up and BlockTurnSummoning is applied for the turn.
- **In-game now (1):**
  1. [Effect menu] Once per turn, from the Effect menu: pay 1000 LP, then send every card in both players' hands and every field card to the GY (except this card and God Cards on the field), then deal 300 damage to the non-turn duelist for each card sent, counting cards from both sides. *(once per turn)* — *Costs 1000 LP paid by the turn duelist (needs LP >= 1000). Card must be on the turn duelist's own monster row (ACTIVE row). CanUseMonsterEffect must allow it.*
- **Differs from print:**
  - Damage counts every card sent to any GY (both players' hands and fields); printed text counts only cards sent to the opponent's GY. The 300 is dealt to the non-turn duelist for the whole total.
  - The count is incremented before Duel_DestroyZone is called, so cards whose destruction is blocked by protections are still counted.
  - Chaos Emperor itself is excluded from the wipe (protectedZone), but printed text says 'as many cards... on the field' with no exception for itself.
  - God Card skip applies only to field cards; hand cards are always sent.
  - …and 1 more (see research data).
- **Suggestion:** Once per turn, pay 1000 LP: send all cards in both hands and on the field to the GY; 300 damage to the opponent per card sent to their GY.
  - New text: “Once per turn, pay 1000 LP: Send all cards in both hands and on the field to the GY. Deal 300 damage to your opponent per card they lost.”
  - Skeleton: **IGNITION** → `CHANGE_LP(who=SELF, amount=-1000)` → `DESTROY(who=BOTH, zone=FIELD, count=ALL, {exclude_self, NEW:exclude_god_cards})` → `DISCARD(who=BOTH, count=ALL)` → `CHANGE_LP(who=OPP, amount=NEW:-300_PER_CARD_SENT_TO_OPP_GY)` — missing: NEW:CHANGE_LP per count (300 per card sent to the opponent's GY). v1 CHANGE_LP has a fixed amount. Also a God Card exclusion filter (NEW) for the field wipe.
  - Dropped: 'You cannot activate other cards or effects during the turn you activate this card's effect.' Not implemented today and not expressible (no timed lock).
  - Why: Single once-per-turn ignition effect and the card's signature wipe-and-burn; the ignition form is built in.
  - Notes: The Special Summon procedure (from hand only, banish 1 LIGHT and 1 DARK from your GY into an empty zone) is complex and could be simplified to a single condition. Current code counts cards sent to both GYs for the damage; the printed text counts only the opponent's GY, which this text follows. The rewrite must check hand discards go to the GY.

### 1015 — Black Luster Soldier - Envoy of the Beginning

`BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Special Summon from hand only, by banishing 1 LIGHT and 1 DARK monster from your GY, into an empty monster zone (activated_effects/black_luster_soldier_envoy_of_the_beginning.c:121-174). Cannot be Normal Summoned/Set via CardRequiresSpecialSummonOnly (code_8043EF4_hooks.c:394-400). BlockTurnSummoning applied after the Special Summon.
- **In-game now (2):**
  1. [Effect menu] Once per turn, from the Effect menu: target 1 monster on either field (not God Cards; own monsters are allowed) and banish it. This card then cannot attack that turn. The player picks the target with the cursor; the AI picks the highest-ATK monster on either side (first found on a tie, scanning the opponent's row first). *(once per turn)* — *Card must be on the turn duelist's own monster row; CanUseMonsterEffect must allow it; at least one non-God monster must be on either field. The attack lock comes from MarkMonsterEffectUsed (lock_after_activation data flag, monster_effect_usage.c:49-50).*
  2. [Battle destruction] When this card, as the attacker, destroys an opponent's monster by battle, its attack lock is cleared so it can attack once more this turn. The grant only happens if the once-per-turn effect has not been used this turn, and granting it sets the used flag, so the banish effect is then unavailable that turn. Not granted while The Dark Door is on the field. — *Battle action id 2 with this card as the player's battler and the opponent's card in the GY, or action id 5 with this card as the opponent's battler and the player's card in the GY. Requires effectUsedThisTurn == FALSE and no The Dark Door on field.*
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - Cancelling the target prompt still uses the once-per-turn and locks the attack, because ActivateMonsterEffectBody marks the effect used (monster_effect_hooks.c:1492) before the target is chosen. Nothing is banished in that case.
  - The second-attack grant is blocked once the banish effect has been used this turn; printed text has no such condition.
  - The grant also consumes the once-per-turn use (it sets effectUsedThisTurn), so the banish effect cannot be used after a second-attack grant in the same turn.
- **Suggestion:** Once per turn: target 1 monster on the field and banish it; this card cannot attack this turn.
  - New text: “Once per turn: Target 1 monster on the field and banish it. This card cannot attack this turn.”
  - Skeleton: **IGNITION** → `BANISH(who=BOTH, zone=FIELD, count=1, pick=True, {card_kind=MONSTER, NEW:exclude_god_cards})` → `NEW:CANNOT_ATTACK_THIS_TURN(target=THIS card)` — missing: NEW:CANNOT_ATTACK_THIS_TURN (a timed attack lock set by the activation; v1 CANNOT_ATTACK is a passive rule flag). NEW God Card exclusion filter. Once-per-turn is built into IGNITION.
  - Dropped: Second attack after this card destroys an opponent's monster by battle. Needs an ON_DESTROYS_BY_BATTLE trigger, which v1 lacks; the current grant also uses up the once-per-turn banish.
  - Spin-off: Battle-destroy second attack: a future Black Luster Soldier-style monster, once a 'destroys by battle' trigger exists.
  - Why: The banish is the printed headline effect and the card's identity; the attack lock is its rider.
  - Notes: Current code uses up the once-per-turn and locks the attack even if the target prompt is cancelled. The banish target filter (IsBanishableMonsterZone) skips God Cards. The Dark Door check only applies to the dropped second attack.

### 1016 — Fusion Sage

`FUSION_SAGE` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Searches 1 Polymerization from your Deck to your hand (SEARCH_DECK_BY_ID), then Fusion Sage is destroyed (DESTROY_ACTIVATING_SPELL). — *Your hand has at least one empty slot and Polymerization is in your Deck (CanActivateFusionSage).*
- **Differs from print:**
  - The deck-pick UI for SEARCH_DECK_BY_ID was not traced, so who chooses the card (player menu or automatic) is unverified.
- **Suggestion:** ACTIVATE: add 1 Polymerization from your Deck to your hand.
  - New text: “Add 1 Polymerization from your Deck to your hand.”
  - Skeleton: **ACTIVATE** → `SEARCH(count=1, {card_id=POLYMERIZATION})` — v1
  - Why: A single search that is already built as a JSON script, which matches the v1 steps.
  - Notes: Implementation path is the effect_scripts_manifest (tools/effect_scripts_manifest.json:179), not bespoke C (research). card_id should be Polymerization's id (use its const at build time). The hand needs an empty slot (research: CanActivateFusionSage). Research: who picks the Deck card is unverified. DESTROY_SELF is auto-added for spells.

### 1017 — Premature Burial

`PREMATURE_BURIAL` · Equip Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Pay 800 LP, choose 1 monster in your graveyard, Special Summon it face-up in Attack Position and equip it to this card. You choose from a menu on your turn when the expanded graveyard is enabled; the AI takes the first eligible monster by index (the oldest one). — *You need at least 800 LP (PREMATURE_BURIAL_LP_COST); a free monster zone; a monster in your graveyard; Archlord Kristya lock blocks it. Without the expanded graveyard only the top card is eligible.*
  2. [When destroyed] When this card leaves the field, the equipped monster is destroyed. — *Dynamic-equip leave hook, destroy branch for Premature Burial.*
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - None beyond the AI pick rule (lowest index = oldest monster, not the top card).
- **Suggestion:** ACTIVATE: pay 800 LP; Special Summon 1 monster from your Graveyard face-up in Attack Position, equipped to this card.
  - New text: “Pay 800 LP. Special Summon 1 monster from your Graveyard in face-up Attack Position; equip it to this card.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-800)` → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, pick=True, {card_kind=MONSTER})` → `EQUIP (NOT IN V1)(target=SUMMONED_MONSTER)` — missing: Equip is not in v1. SPECIAL_SUMMON takes the first match with no GY menu, so the player's pick (menu when the expanded GY is on, research) is not guaranteed.
  - Dropped: Effect 2: ON_DESTROY: when this card leaves the field, destroy the equipped monster. Leave-field trigger not in v1, and the equip it depends on is missing.
  - Why: The LP-cost summon is the signature. The destroy rider is dropped.
  - Notes: Research: the expanded graveyard is on by default (configs/runtime.c:48); the AI takes the lowest-index eligible monster (the oldest), not the top card. Summon uses face-up Attack Position (duel_helpers.c:250-256).

### 1018 — The Tricky

`THE_TRICKY` · Effect Monster · **No effect (stat card)**

- **Summon procedure:** Special Summon from hand by discarding 1 other card. Needs a free monster zone and at least one other card in hand. The duelist picks the discard with the cursor (player) or the AI picks one, preferring a non-The Tricky card.
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - Hand Special Summon is a summon procedure, so there are no card effects (effect_count 0).
  - Once the summon starts (the activation text is shown first), the discard selector SelectTrickyDiscardZone has no B-cancel branch; the discard is committed.
- **Suggestion:** None. The hand Special Summon procedure (discard 1 other card) is kept as is.
  - New text: “You can Special Summon this card from your hand by discarding 1 card.”
  - Skeleton: — — v1
  - Why: The printed text is only the summon procedure, which the brief keeps but does not count as an effect. Nothing else to build.
  - Notes: The discard procedure is complicated enough to mention: SelectTrickyDiscardZone has no B-cancel, so once the summon starts the discard is committed (research). Summon code: the_tricky.c:125 (DiscardTrickyCost), :141 (CanSpecialSummonTheTrickyFromHand), :157 (TrySpecialSummonTheTrickyFromHand); hook code_8043EF4_hooks.c:687.

### 1019 — Tribute Doll

`TRIBUTE_DOLL` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Destroys 1 monster you control as the tribute (you pick with the cursor; AI picks the lowest-ATK one), then Special Summons 1 Level 7 Normal- or Effect-type monster from your hand (you pick; AI picks the highest-ATK one) and locks it so it cannot attack this turn. — *Needs a tributable monster you control, a matching Level 7 Normal/Effect monster in hand, and a free monster zone. Fusion/Synchro/Xyz/Ritual monsters are excluded by colour. The tributed monster is destroyed (sent to GY) before the summon.*
- **Differs from print:**
  - 'Can be Normal Summoned/Set' is not checked. Eligibility is only Level 7 and colour Normal or Effect (tribute_doll.c:45-58).
  - 'Cannot attack this turn' is done by setting the zone lock flag (lockMonster=TRUE, duel_helpers.c:408 sets isLocked). I did not trace the attack-declaration path to confirm that the lock blocks attacks.
- **Suggestion:** Tribute 1 monster you control, then Special Summon 1 Level 7 Normal or Effect Monster from your hand, which cannot attack this turn.
  - New text: “Tribute 1 monster you control; Special Summon 1 Level 7 Normal or Effect Monster from your hand. It cannot attack this turn.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER, face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, pick=True, {card_kind=MONSTER, level_min=7, level_max=7})` — missing: Tribute as a cost (the DESTROY step is an effect destroy, not a cost); 'cannot attack this turn' lock (no until-end-of-turn duration); a monster-colour filter (Normal/Effect only) since filter keys have no colour field.
  - Why: Only one printed effect and it is the card's whole identity; it already works in game.
  - Notes: Research: 'Can be Normal Summoned/Set' is not checked; eligibility is Level 7 and Normal/Effect colour only. Player picks both cards; AI picks lowest-ATK tribute and highest-ATK summon target.

### 1020 — Andro Sphinx

`ANDRO_SPHINX` · Effect Monster · **Already one effect**

- **Summon procedure:** Special Summon from hand by paying 500 LP while Pyramid of Light is face-up on the field (TrySpecialSummonAndroSphinxFromHand, activated_effects/andro_sphinx.c:139). Hand only; no Graveyard Special Summon path exists.
- **In-game now (1):**
  1. [Battle destruction] When Andro Sphinx destroys a Defense Position monster by battle, the opponent takes damage equal to half the destroyed monster's ATK (base ATK from card data). Works for either side's Andro. — *Andro must be the attacker; the target must be in Defense Position (sActionData id 2 or 5); the destroyed monster must go to the GY; damage only applies if it is above 0.*
- **Differs from print:**
  - 'Cannot attack the turn it is summoned' is NOT enforced. TrySpecialSummonAndroSphinxFromHand sets unk4 \|= 0x80 (andro_sphinx.c:166), but CannotAttackThisTurn_CanDeclareAttack only honours that mark for BLUE_EYES_ALTERNATIVE_ULTIMATE_DRAGON, VENOM_SNAKE and VENOM_BOA (battle_effects/cannot_attack_this_turn.c:9-14, 25-34), and Duel_CanMonsterDeclareAttackWithCachedRestrictions calls it at duel_attack_restrictions.c:83. So Andro can attack the turn it is summoned.
  - Burn uses the destroyed monster's base ATK from card data, not its current ATK.
  - CanActivateANDRO_SPHINX always returns FALSE, so there is no field ignition.
- **Suggestion:** When this card destroys a Defense Position monster by battle, inflict damage to the opponent equal to half that monster's ATK.
  - New text: “If this card destroys a Defense Position monster by battle, inflict damage to the opponent equal to half that monster's ATK.”
  - Skeleton: **ON_DESTROYS_BY_BATTLE** → `CHANGE_LP(who=OPP, amount=-HALF_OF_DESTROYED_MONSTER_ATK)` — missing: Trigger 'this card destroys a monster by battle' (the vocabulary lists it as not expressible); CHANGE_LP amount is half of the destroyed monster's ATK (variable, not a fixed number); Defense Position target filter (no battle-position key).
  - Dropped: Pay 500 LP to Special Summon from hand while Pyramid of Light is face-up (kept as a summon procedure, not counted as an effect); Cannot attack the turn it is summoned (restriction, not an effect)
  - Why: The battle-damage clause is the only effect; the summon payment is a procedure under the brief's rule 3.
  - Notes: Research: 'cannot attack the turn it is summoned' is not enforced in code for Andro (only Blue-Eyes Alternative Ultimate, Venom Snake, Venom Boa honour that mark), so Andro can attack the turn it is summoned. Pyramid of Light is a Field Spell (terrain not in v1). Burn uses base ATK from card data, not current ATK. Cannot be Special Summoned from GY is satisfied only by the absence of a GY path.

### 1021 — Appropriate

`APPROPRIATE` · Continuous Trap · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Turn start] The only in-game effect that actually runs: at the start of the turn of the Appropriate owner's opponent, a face-down Appropriate is flipped face-up and immediately sent to the Graveyard. The draw-2 effect never gets a chance to apply. — *Only a face-down Appropriate in the non-turn player's Spell/Trap row is affected (duel_helpers.c:3492-3499).*
  - Note: Not converted in the implementation pass: missing building block TRIG_ON_DRAW (there is no draw event); current C behaviour kept (status not recorded in the notes; C in src_custom/trap_effects/appropriate.c).
- **Differs from print:**
  - The draw-2 effect (TryApplyAppropriateOnDraw, trap_effects/appropriate.c:19-41; hooked at duel_util_hooks.c:360 and :387) is unreachable: it requires a face-up Appropriate (appropriate.c:34, Duel_FindBackrowCard(..., TRUE)), and the card is already destroyed at turn start.
  - 'Activate only when opponent draws outside Draw Phase' is not implemented. Activation happens at the opponent's turn start instead.
  - The draw code could only run if Duel_DestroyZone were blocked (then the trap would stay face-up). I did not observe that.
- **Suggestion:** When your opponent draws card(s) outside either Draw Phase: you draw 2 cards.
  - New text: “When your opponent draws card(s) outside either Draw Phase: draw 2 cards.”
  - Skeleton: **ON_OPP_DRAW_OUTSIDE_DRAW_PHASE** → `DRAW(who=SELF, count=2)` — missing: A trigger for the opponent drawing outside the Draw Phase (not in v1); a continuous trap that stays face-up after activation (Duel_ActivateContinuousTrapPreamble destroys the zone at duel_helpers.c:3475).
  - Dropped: The in-game turn-start flip-and-destroy (not a printed effect; it is the reason no working effect exists)
  - Why: Draw 2 on the opponent's out-of-phase draw is the signature; the only working in-game effect is the destruction, which is not printed.
  - Notes: Blocker: until the continuous-trap preamble stops destroying the zone, no persistent effect (this one, Des Counterblow, Dragon's Rage, Doppelganger, Fatal Abacus, Forced Requisition) can run. Research confidence is medium; not run in game.

### 1022 — Attack Guidance Armor

`ATTACK_GUIDANCE_ARMOR` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (TRAP_ON_ATTACK).
- **Differs from print:**
  - Body exists (attack_guidance_armor.c [removed], EffectATTACK_GUIDANCE_ARMOR: destroys the attacker and itself) but nothing calls it. trap_effect_hooks.c:408-409 is a TODO 'wire ... in trap dispatcher'.
  - Card data trapEffect is 0 (TRAP_NONE) in tools/card_data_manifest.json, and CheckTrapActivationConditions__Hook returns FALSE for TRAP_NONE (trap_effect_hooks.c:75-77), so IsTrapTriggered never offers this trap. In-game it cannot be triggered.
  - The redirect-attack option and the once-per-turn limit are not implemented.
- **Suggestion:** When a monster declares an attack: destroy that attacking monster (one option of the printed choice).
  - New text: “When a monster declares an attack: destroy that attacking monster.”
  - Skeleton: **ON_ATTACK_DECLARED** → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=False, {card_kind=MONSTER, face_up_only})` — missing: Attack-declared trigger (not in v1); a reference to 'the attacking monster' (DESTROY would otherwise pick any face-up opponent monster); once-per-turn limit for traps.
  - Dropped: Target 1 monster on either field (except the attacker) and change the attack target to it, then perform damage calculation (second option of the choose-one menu); Only 1 per turn (trap limit not in v1)
  - Spin-off: The redirect-attack option could become its own trap once an attack-target change step exists.
  - Why: Destroying the attacker is the simplest of the two printed options and is a single trigger plus one step.
  - Notes: The body (attack_guidance_armor.c [removed]) is unreachable: trapEffect is TRAP_NONE in the card data and trap_effect_hooks.c:408-409 is a TODO, so this card has no working effect today (extra rule: ADD_EFFECT).

### 1023 — Armed Dragon LV3

`ARMED_DRAGON_LV3` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At the start of your turn, if this face-up LV3 is in your monster row and Armed Dragon LV5 is in your hand or Deck, LV3 is sent to the GY automatically and LV5 is Special Summoned face-up (from hand first, otherwise from Deck). No choice is offered. — *Face-up LV3 on your monster row; LV5 in hand or Deck; a free monster zone for the summon.*
- **Differs from print:**
  - 'You can' is treated as mandatory: no prompt is shown.
  - Timing is whatever the turn-effect dispatcher uses at turn start (TryActivatingTurnEffects). I did not confirm it is the Standby Phase specifically.
- **Suggestion:** During your Standby Phase: send this card to the GY; Special Summon 1 Armed Dragon LV5 from your hand or Deck.
  - New text: “During your Standby Phase: You can send this card to the GY; Special Summon 1 Armed Dragon LV5 from your hand or Deck.”
  - Skeleton: **ON_STANDBY** → `SPECIAL_SUMMON(from=HAND, count=1, pick=False, {card_id=ARMED_DRAGON_LV5})` — missing: Sending this card itself to the GY (no v1 step for a monster sending itself; DESTROY_SELF is only auto-added for Spells and Traps); 'from your hand or your Deck' needs one zone per SPECIAL_SUMMON step, and the steps have no conditions, so a hand-first fallback is not expressible.
  - Why: The Standby trigger and the LV5 summon are the whole effect and the trigger is already implemented.
  - Notes: card_id 1024 is ARMED_DRAGON_LV5 (0x0400). Research: 'You can' is treated as mandatory in code (no prompt). The Standby timing is whatever the turn-effect dispatcher uses; implemented ON_STANDBY is the closest match, not confirmed.

### 1024 — Armed Dragon LV5

`ARMED_DRAGON_LV5` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Effect menu] Sends 1 monster from your hand to the GY (you pick; AI sends the highest-ATK one), then destroys the lowest-ATK face-up, non-God monster the opponent controls whose base ATK is less than or equal to the sent monster's base ATK. The target is auto-chosen, not picked by the player. — *Face-up LV5 on the monster row; at least one monster in hand; CanUseMonsterEffect passes (usage table entry for 0x400 is EFFECT_USAGE_NONE).*
  2. [End Phase] If this LV5 destroyed a monster by battle this turn (flag set by the battle hook), then in the End Phase it sends itself to the GY and Special Summons Armed Dragon LV7 from hand (else from Deck) with no prompt. — *LV5 still face-up on your monster row; LV7 in hand or Deck; a free monster zone; not blocked by Archlord Kristya.*
  - Note: Not converted in the implementation pass: one-off mechanic: send 1 monster from hand to the GY to destroy a monster with ATK at or below its ATK; current C behaviour kept (works; the target is chosen automatically).
- **Differs from print:**
  - Target selection differs: the code auto-selects the lowest-ATK eligible monster rather than letting the player target one (printed 'target 1 monster').
  - The End Phase 'You can' is mandatory in code.
  - ATK comparisons use base ATK from card data, not current ATK.
- **Suggestion:** Send 1 monster from your hand to the GY; destroy 1 face-up monster your opponent controls with ATK at most that sent monster's ATK.
  - New text: “Send 1 monster from your hand to the GY; destroy 1 monster your opponent controls with ATK less than or equal to that monster's ATK.”
  - Skeleton: **IGNITION** → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER, face_up_only, atk_max=ATK_OF_SENT_CARD})` — missing: The cost: sending 1 monster from hand to the GY is a card cost, not an LP cost; atk_max must be the sent monster's ATK (a variable, not a fixed value).
  - Dropped: End Phase: if this card destroyed a monster by battle this turn, send this card to the GY and Special Summon Armed Dragon LV7 from hand or Deck
  - Why: The ignition removal is the card's main effect and the LV5 signature; the End Phase upgrade is a second effect with a battle-destroy condition and a self-send.
  - Notes: Research: the target is auto-chosen in code although the printed text says 'target', so pick is set to true here. The LV5 to LV7 End Phase ladder is archetype support but stays a second effect of this card; if the designer wants it, it needs its own card or a second effect, which the one-effect rule forbids. Research: ATK comparisons use base ATK from card data.

### 1025 — Armed Dragon LV7

`ARMED_DRAGON_LV7` · Effect Monster · **Already one effect**

- **Summon procedure:** Printed: cannot be Normal Summoned/Set; must be Special Summoned by Armed Dragon LV5. Not enforced in code: ARMED_DRAGON_LV7 is absent from CardRequiresSpecialSummonOnly (code_8043EF4_hooks.c:396-422) and from Duel_CardCannotBeSpecialSummoned (duel_helpers.c:425-447), so it appears summonable by normal or any special summon.
- **In-game now (1):**
  1. [Effect menu] Sends 1 monster from your hand to the GY (you pick; AI sends the highest-ATK one), then destroys every face-up, non-God monster the opponent controls whose base ATK is less than or equal to that sent monster's base ATK. — *Face-up LV7 on your monster row; at least one monster in hand; CanUseMonsterEffect passes (usage table is EFFECT_USAGE_NONE, so no once-per-turn limit).*
- **Differs from print:**
  - Summon restriction (cannot be Normal Summoned/Set; must be Special Summoned by LV5) is not enforced (see summon_procedure).
  - Extra code-only End Phase effect (armed_dragon_lv7.c:249, TryApplyArmedDragonLv7EndPhase): after a battle destroy, it sends LV7 to the GY and summons ARMED_DRAGON_LV10. This is not in the printed text. It is dead in practice because ARMED_DRAGON_LV10 is a removed stub (include/constants/custom_card_removed_stubs.h:127, 0xE000+121) and is absent from tools/custom_card_keep_list.json, so CanSpecialSummonLv10 never finds it.
  - ATK comparison uses base ATK from card data, not current ATK.
- **Suggestion:** Send 1 monster from your hand to the GY; destroy all opponent monsters with ATK at most that sent monster's ATK.
  - New text: “Send 1 monster from your hand to the GY; destroy all monsters your opponent controls with ATK less than or equal to that monster's ATK.”
  - Skeleton: **IGNITION** → `DESTROY(who=OPP, zone=MONSTERS, count=ALL, pick=False, {card_kind=MONSTER, face_up_only, atk_max=ATK_OF_SENT_CARD})` — missing: The cost: sending 1 monster from hand to the GY is a card cost, not an LP cost; atk_max must be the sent monster's ATK (variable).
  - Dropped: Extra End Phase effect in code only (LV7 to LV10 path): not printed, and dead because ARMED_DRAGON_LV10 is a removed stub
  - Why: The single printed effect is the card's signature mass-destroy and it already works in game.
  - Notes: The summon restriction (cannot be Normal Summoned/Set; must be Special Summoned by LV5) is a summon procedure under the brief's rule 3. It is not enforced in code: ARMED_DRAGON_LV7 is absent from CardRequiresSpecialSummonOnly and Duel_CardCannotBeSpecialSummoned. Keep it as a procedure line and fix it separately. Research: ATK comparison uses base ATK, not current ATK.

### 1026 — Attack and Receive

`ATTACK_AND_RECEIVE` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (TRAP_ON_DAMAGE_TAKEN).
- **Differs from print:**
  - Body (attack_and_receive.c [removed], EffectATTACK_AND_RECEIVE) would deal 700 + 300 per copy in your GY to the turn player and destroy itself, but nothing calls it. trap_effect_hooks.c:406-407 is a TODO.
  - trapEffect is 0 (TRAP_NONE), so IsTrapTriggered never offers this trap (trap_effect_hooks.c:75-77). The 'when you take damage' trigger is not wired anywhere.
- **Suggestion:** Only when you take damage to your Life Points: inflict 700 damage to your opponent's LP.
  - New text: “Only when you take damage to your Life Points: inflict 700 damage to your opponent's Life Points.”
  - Skeleton: **ON_DAMAGE_TAKEN_TO_LP** → `CHANGE_LP(who=OPP, amount=-700)` — missing: A trigger for this card's controller taking damage to LP (not in v1).
  - Dropped: Plus 300 damage for each Attack and Receive card in your Graveyard (a variable amount; CHANGE_LP takes a fixed number)
  - Why: The 700 damage in response to taking LP damage is the signature; the Graveyard scaling is a rider with a variable amount.
  - Notes: Research: the body (attack_and_receive.c [removed]) would deal 700 plus 300 per copy to the turn player, but it is never called (trap_effect_hooks.c:406-407 is a TODO) and trapEffect is TRAP_NONE, so the card has no working effect today. The damage target is the turn player, which matches 'your opponent' only when the trap owner is the non-turn player.

### 1027 — Birdface

`BIRDFACE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Battle destruction] When Birdface is destroyed by battle, its controller adds 1 Harpie Lady from the Deck to hand (no prompt), if a hand slot is free and a Harpie Lady is in the Deck. — *Triggered via EFFECT_EVENT_ON_BATTLE_DESTROY, emitted before the card is sent to the GY (battle_damage_hooks.c:548 / :570). Requires a free hand slot and a Harpie Lady in the Deck.*
- **Differs from print:**
  - 'You can' is treated as mandatory.
  - CanActivateBIRDFACE returns FALSE, so there is no ignition; the battle-destroy trigger is the only effect.
- **Suggestion:** When destroyed by battle and sent to the GY: add 1 Harpie Lady from your Deck to your hand.
  - New text: “When this card is destroyed by battle and sent to the GY: Add 1 Harpie Lady from your Deck to your hand.”
  - Skeleton: **ON_BATTLE_DESTROYED** → `SEARCH(count=1, {card_id=HARPIE_LADY})` — v1
  - Why: Uses the implemented ON_BATTLE_DESTROYED trigger and the SEARCH step; the effect already works in game.
  - Notes: card_id 62 is HARPIE_LADY (0x003E). Filter by card_id, not name_contains 'Harpie Lady', which would also match Harpie Lady Sisters. Research: 'You can' is mandatory in code; SEARCH takes the first match with no deck menu; a full hand blocks it.

### 1028 — Burden of the Mighty

`BURDEN_OF_THE_MIGHTY` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Continuous (stats)] While this card is face-up in your Spell/Trap zone, each face-up monster your opponent controls loses 100 ATK per Level (base Level from card data), to a minimum of 0. — *Burden must be face-up in your backrow (Duel_FindBackrowCard(..., TRUE)). Applies to the opponent's monsters only.*
- **Differs from print:**
  - Level used is the base Level from card data (gCardData_NEW), not the current Level.
- **Suggestion:** While this card is face-up: each face-up monster your opponent controls loses 100 ATK per its Level.
  - New text: “While this card is face-up: each face-up monster your opponent controls loses 100 ATK x its Level.”
  - Skeleton: **PERMANENT** → `STAGE(who=OPP, stages=-1, target=ALL, {card_kind=MONSTER, face_up_only})` — missing: Per-Level scaling: STAGE applies a flat number of 500-point stages, but 100 x Level is not a multiple of 500 (a Level 4 monster would lose 400, which is 1 stage rounded to 500; a Level 2 monster would lose 200, which rounds to 0 stages). The skeleton step shown is a flat -1 stage placeholder.
  - Why: The single effect is a field-wide ATK reduction and it already works in game.
  - Notes: If the designer accepts a flat -500 ATK (1 stage) for every opponent face-up monster, this becomes expressible; that is a changed card, so ask first. Research: the code uses base Level from card data, not current Level.

### 1029 — Call of the Mummy

`CALL_OF_THE_MUMMY` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Once per turn, while you control no monsters, you can Special Summon 1 Zombie from your hand (you pick). The card can be re-used from the field. Activating the spell places it and resolves this immediately if the conditions are met. *(once per turn)* — *Control no monsters; a Zombie in hand; a free monster zone; card face-up on the field.*
- **Differs from print:**
  - The once-per-turn flag (zone->effectUsedThisTurn, call_of_the_mummy.c:68) is set after the summon call. Only DUEL_ACTION_DUEL_OVER is checked, so the flag is set even if no Zombie was summoned (for example, the player backs out).
- **Suggestion:** Once per turn, while you control no monsters: Special Summon 1 Zombie monster from your hand.
  - New text: “Once per turn, if you control no monsters: Special Summon 1 Zombie monster from your hand.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=HAND, count=1, pick=True, {card_kind=MONSTER, type=ZOMBIE})` — missing: The 'you control no monsters' condition, both to activate and to resolve (v1 steps and ignitions have no condition).
  - Why: The ignition summon is the single effect, and IGNITION already gives the once-per-turn limit.
  - Notes: Research: the once-per-turn flag is set after the summon call even if the player backs out. Once-per-turn is built into IGNITION, so the usage flag is not needed.

### 1030 — Cannonball Spear Shellfish

`CANNONBALL_SPEAR_SHELLFISH` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While Umi is the active field spell, this monster cannot be chosen as the target of Spell cards. — *gDuel.field == FIELD_UMI and the monster is in a monster row.*
- **Differs from print:**
  - Printed 'unaffected by any Spell Cards' is enforced only for spell targeting. I did not verify that non-targeting Spell effects (for example mass destruction) are blocked.
  - The permanent-effect row (permanent_effects/cannonball_spear_shellfish.c:6-13, wired at permanent_effect_hooks.c:530) is an empty stub that returns FALSE. The immunity comes only from the targeting helper.
- **Suggestion:** While Umi is face-up on the field, this card is unaffected by Spell Cards.
  - New text: “While Umi is face-up on the field, this card is unaffected by any Spell Cards.”
  - Skeleton: **RULE** — missing: A conditional rule (only while the Umi Field Spell is active): the UNTARGETABLE flag is unconditional; there is no flag for 'unaffected by Spell Cards' (non-targeting effects included); and the field-spell state is not in v1.
  - Why: The single passive effect is the card's identity and already applies to Spell targeting in game.
  - Notes: Research: the immunity lives only in the Spell-targeting helper (duel_helpers.c:3350-3365); the permanent-effect row (permanent_effects/cannonball_spear_shellfish.c) is an empty stub. Non-targeting Spell effects such as mass destruction were not verified. RULE trigger now exists (effect-data-system.md#rule-flags).

### 1031 — Cold Wave

`COLD_WAVE` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] On activation, both players are blocked from playing or setting Spell/Trap cards (Cold Wave lock). Cold Wave then destroys itself. The lock is cleared at the next turn boundary. — *No activation-timing check is enforced in production code: CanActivateCOLD_WAVE always returns TRUE, and the Main-Phase-1-start helper (cold_wave.c:20) is only called from SelfCheck.*
- **Differs from print:**
  - Duration differs. The lock is cleared at the next turn boundary, which is the start of the opponent's turn (turn_effect_hooks.c:427 runs in TryActivatingTurnEffects__Replacement at each turn start). It is not cleared at the activator's next Standby Phase, so the opponent's turn is not locked. ColdWave_ClearLockAtControllerStandby (cold_wave.c:44) is only called from SelfCheck.
  - Start-of-Main-Phase-1 timing is not enforced by production code.
- **Suggestion:** Until your next turn, neither player can play or Set any Spell or Trap Cards.
  - New text: “Until your next turn, you and your opponent cannot play or Set any Spell or Trap Cards.”
  - Skeleton: **ACTIVATE** — missing: A step for 'cannot play or Set Spell/Trap cards for both players' and a duration of 'until your next turn' (no until-next-turn duration in v1). The Main Phase 1 activation timing is not expressible either.
  - Why: The lock is the single effect and it works in game, although the duration differs.
  - Notes: Research: the lock clears at the next turn boundary, which is the opponent's turn start (turn_effect_hooks.c:427), not the activator's Standby Phase, so the opponent's turn is also locked in practice. Research says this is from reading the code, not a run; please verify. Main Phase 1 timing is not enforced in production code.

### 1032 — Continuous Destruction Punch

`CONTINUOUS_DESTRUCTION_PUNCH` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Damage calculation] When a monster attacks one of your face-up Defense Position monsters whose DEF is higher than the attacker's ATK, the attacker is destroyed after damage calculation. Damage still applies normally. — *Punch must be face-up in the defender's Spell/Trap zone; the attack must be into a Defense Position monster; defender DEF > attacker ATK. Skipped during AI simulation (gHideEffectText).*
- **Differs from print:**
  - None found for the battle effect. Activation placement is a manifest script (tools/effect_scripts_manifest.json, scripts[42]: ACTIVATE_CONTINUOUS_ZONE + SHOW_TEXT).
- **Suggestion:** If the DEF of your attacked Defense Position monster is higher than the attacking monster's ATK, destroy the attacking monster.
  - New text: “If the DEF of your attacked Defense Position monster is higher than the attacking monster's ATK, destroy the attacking monster.”
  - Skeleton: **ON_DAMAGE_CALC** → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=False, {card_kind=MONSTER, face_up_only})` — missing: A Damage Step / damage-calculation trigger (the vocabulary lists damage-step modifiers as not expressible); a reference to 'the attacking monster'; a DEF-versus-ATK comparison condition.
  - Why: The single battle effect is the card's identity and already works in game.
  - Notes: Activation placement is a JSON script (tools/effect_scripts_manifest.json, scripts[42]: ACTIVATE_CONTINUOUS_ZONE and SHOW_TEXT). The battle effect is bespoke C in src_custom/battle_effects/continuous_destruction_punch.c. Research: no defect found in the battle effect.

### 1033 — Damage Polarizer

`DAMAGE_POLARIZER` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_SPELL).
- **Differs from print:**
  - Body (damage_polarizer.c [removed], EffectDAMAGE_POLARIZER) only draws 1 card each and destroys itself. It does not negate anything, and nothing calls it (trap_effect_hooks.c:420-421 is a TODO).
  - trapEffect is 0 (TRAP_NONE), so IsTrapTriggered never offers this trap (trap_effect_hooks.c:75-77).
- **Suggestion:** When your opponent activates a Spell Card: negate that activation and destroy it; each player draws 1 card. (Simplified: the damage-only restriction is dropped.)
  - New text: “When your opponent activates a Spell Card: Negate that activation and destroy it. Each player draws 1 card.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` → `DRAW(who=BOTH, count=1)` — v1
  - Dropped: The printed restriction to effects that inflict damage (the skeleton has no activation-category filter); Negating monster or Trap activations (ON_OPP_ACTIVATE only sees Spell activations)
  - Why: Negate-and-draw is the signature; the damage restriction is the only part the skeleton cannot check, so it is simplified away.
  - Notes: Simplification: the printed card only negates damage-inflicting effects. If the designer wants that restriction, this becomes expressible_in_v1 false. The body (damage_polarizer.c [removed]) only draws and destroys and is never called (trap_effect_hooks.c:420-421 is a TODO), and trapEffect is TRAP_NONE, so the trap needs trap-dispatch wiring as well.

### 1034 — Dark Blade the Dragon Knight

`DARK_BLADE_THE_DRAGON_KNIGHT` · Fusion Monster · **Already one effect**

- **Summon procedure:** Fusion Summon: Dark Blade + Pitch-Dark Dragon (from the printed text). I did not find a fusion recipe in src_custom/fusion_recipes.c, so the recipe source is unverified.
- **In-game now (1):**
  1. [Other] Each time Dark Blade inflicts battle damage to the opponent, its controller banishes up to 3 monster cards from the opponent's Graveyard. The most recent monsters are taken first. No choice is offered. — *Dark Blade must be the attacker and the damage must actually reduce LP (checked from sActionData ids 1/2/4 for the player, 5/6 for the opponent). If GraveyardExpand is disabled, only the top GY card is banished, and only if it is a monster.*
- **Differs from print:**
  - The player does not select the cards. The code banishes from the top of the opponent's GY.
  - CanActivateDARK_BLADE_THE_DRAGON_KNIGHT returns FALSE, so there is no ignition.
- **Suggestion:** Each time this card inflicts battle damage to your opponent: banish up to 3 monster cards from your opponent's Graveyard.
  - New text: “Each time this card inflicts Battle Damage to your opponent, you can banish up to 3 Monster Cards from your opponent's GY.”
  - Skeleton: **ON_BATTLE_DAMAGE_INFLICTED** → `BANISH(who=OPP, zone=GRAVEYARD, count=3, pick=True, {card_kind=MONSTER})` — missing: A battle-damage trigger ('when this card inflicts battle damage to the opponent'); not in the v1 trigger list.
  - Why: The battle-damage banish is the single effect and it already works in game.
  - Notes: Fusion procedure (Dark Blade + Pitch-Dark Dragon, from the printed text) is a summon procedure under rule 3 and was not found in src_custom/fusion_recipes.c, so verify the recipe. Research: the code banishes from the top of the GY with no choice; pick is true here to match the printed 'select'. The usage table lists ONCE_PER_TURN but the battle path does not check it; the printed text has no once-per-turn clause.

### 1035 — Des Counterblow

`DES_COUNTERBLOW` · Continuous Trap · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Turn start] The only in-game effect that runs: at the start of the turn of the Des Counterblow owner's opponent, a face-down Des Counterblow is flipped face-up and immediately sent to the Graveyard. The direct-attack destruction never happens. — *Only a face-down Des Counterblow in the non-turn player's Spell/Trap row is affected.*
  - Note: Implemented as a skeleton entry (TRAP_ON_DIRECT_DAMAGE_TAKEN).
- **Differs from print:**
  - Direct-attack destruction (des_counterblow.c [removed], TryApplyDesCounterblowAfterDirectDamage, hooked at battle_damage_hooks.c:505 and :521) is unreachable. It requires a face-up Des Counterblow (des_counterblow.c:47), but the card is destroyed at turn start before any direct attack.
  - The turn-start destruction is not the printed behaviour.
- **Suggestion:** When a monster inflicts battle damage to your Life Points by attacking directly: destroy that monster.
  - New text: “When a monster inflicts Battle Damage to your Life Points by attacking directly: destroy that monster.”
  - Skeleton: **ON_DIRECT_ATTACK_DAMAGE** → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=False, {card_kind=MONSTER, face_up_only})` — missing: A direct-attack damage trigger (not in v1); a reference to 'that monster' (the direct attacker, not any face-up opponent monster); a continuous trap that stays face-up.
  - Dropped: In-game turn-start flip-and-destroy (not printed; the reason no working effect exists)
  - Why: Destroying the direct attacker is the signature and the printed text has only this one effect.
  - Notes: Blocker: Duel_ActivateContinuousTrapPreamble (duel_helpers.c:3471-3475) destroys the zone at turn start, so the direct-attack path (des_counterblow.c:40) is unreachable. Research confidence medium; a test run is advised before relying on this finding.

### 1036 — Different Dimension Capsule

`DIFFERENT_DIMENSION_CAPSULE` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Pick any 1 card from your Deck (you pick from the remaining cards; AI takes the top remaining card), remove it from play face-down, shuffle the Deck, and keep this card face-up in the field with the removed card remembered. — *Deck has at least one card; RemovedFromPlay enabled.*
  2. [Turn start] At each of your Standby Phases, the activated card's counter ticks. On the 2nd one after activation, this card is destroyed and the remembered card is added to your hand (if a hand slot is free). — *Only the owner's Standby ticks the counter (TryApplyDifferentDimensionCapsuleStandby iterates ACTIVE_DUELIST_BACKROW). Counter must reach 2.*
  - Note: Not converted in the implementation pass: one-off mechanic: a face-down banish from the Deck with a Deck menu, and the return is dropped; current C behaviour kept (works; the designer is to confirm that the card is lost for good).
- **Differs from print:**
  - If the hand is full, the banished card is not added and stays removed (AddBanishedCardToHand returns FALSE before RemoveBanishedMatching).
  - The AI takes the top remaining Deck card (deckIndexMap[0]) instead of choosing.
- **Suggestion:** Remove 1 card from your Deck from play face-down.
  - New text: “Remove 1 card from your Deck from play face-down.”
  - Skeleton: **ACTIVATE** → `BANISH(who=SELF, zone=DECK, count=1, pick=True)` — missing: BANISH from the Deck (the vocabulary's BANISH zone is FIELD or GRAVEYARD only) and remembering the removed card for a later return; the delayed return at the 2nd Standby Phase needs a counter and is not expressible.
  - Dropped: At your 2nd Standby Phase after activation: destroy this card and add the removed card to your hand (ON_STANDBY counter, delayed effect)
  - Spin-off: The delayed 'add the removed card to hand at your 2nd Standby' could move to a Normal Spell that SEARCHes 1 card from the Deck, once delayed effects exist.
  - Why: The removal is the first printed effect and the one that happens on activation; the return is a delayed effect the vocabulary cannot express.
  - Notes: Warning: with only the removal kept, the removed card is lost for good (the return is dropped), so the designer should confirm this before shipping. Research: the AI takes the top remaining Deck card; if the hand is full the removed card is not returned, which the dropped version makes permanent. The printed card is a Normal Spell, but the code keeps it on the field until the Standby.

### 1037 — Dimension Fusion

`DIMENSION_FUSION` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Pays 2000 LP (waived if Spell Economics is active). The turn player then Special Summons banished monsters into free monster zones (first eligible first, no choice), followed by the other player. Then this card is destroyed. — *LP >= 2000 unless Spell Economics; Archlord Kristya's lock not active; RemovedFromPlay enabled; at least one banished monster that can be Special Summoned and a free zone.*
- **Differs from print:**
  - Banished monsters are summoned in list order. The player does not choose them.
- **Suggestion:** Pay 2000 LP; both players Special Summon as many banished monsters as possible.
  - New text: “Pay 2000 LP. Both players Special Summon as many banished monsters as possible.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-2000)` → `SPECIAL_SUMMON(from=BANISHED, count=ALL, pick=False, {card_kind=MONSTER})` — missing: SPECIAL_SUMMON from the banished zone (the vocabulary has HAND, DECK and GRAVEYARD only); 'both players' (SPECIAL_SUMMON has no who argument, so the second summon for the other player is not expressible).
  - Why: The single activation is the card's signature and already works in game.
  - Notes: Research: the turn player summons first (no choice), then the other player; Spell Economics waives the 2000 LP; Archlord Kristya's lock blocks it. The LP cost is an LP cost, so it is allowed; the skeleton has no LP-check condition, so a player below 2000 LP is not blocked by it.

### 1038 — Divine Serpent Geh

`DIVINE_SERPENT_GEH` · Effect Monster · **Already one effect**

- **Summon procedure:** Cannot be Normal Summoned/Set (CardRequiresSpecialSummonOnly, code_8043EF4_hooks.c:396-402; gates at :432, :1097, :1646). Special Summoned from hand by paying half your current LP into an empty monster zone (TrySpecialSummonDivineSerpentGehFromHand, activated_effects/divine_serpent_geh.c:70). This is a manual hand action, not a 'monster destroyed' trigger.
- **In-game now (1):**
  1. [Continuous (rule)] While face-up, this card cannot be chosen as the target of Spell card effects. — *Face-up on the field.*
- **Differs from print:**
  - The printed 'monster destroyed' trigger to Special Summon from hand is not implemented. The code only allows a manual hand Special Summon at any time (summon_procedure above).
  - 'Cannot be targeted by card effects' is enforced only through the Spell targeting check and the harmful-targeted-effect check in card_passive_hooks.c.
  - Battle effects are not implemented: no code references the Damage Step negate, the ATK halving, or the once-per-battle ATK change to the highest original ATK.
  - CanActivateDIVINE_SERPENT_GEH returns FALSE, so there is no field ignition.
- **Suggestion:** If a monster you control is destroyed by an opponent's attack or card effect: pay half your LP and Special Summon this card from your hand.
  - New text: “If a monster you control is destroyed by an opponent's attack or effect: pay half your LP; Special Summon this card from hand.”
  - Skeleton: **ON_MONSTER_DESTROYED** → `SPECIAL_SUMMON(from=HAND, count=1, pick=False, {card_id=DIVINE_SERPENT_GEH})` — missing: A trigger for one of your monsters being destroyed by an opponent's attack or effect (ON_DESTROYED covers only this card); an LP cost of half your current LP (CHANGE_LP takes a fixed amount).
  - Dropped: Cannot be targeted by card effects (RULE UNTARGETABLE; partly works today through the Spell-target check). This is the only v1-buildable part.; Battle effects: negate the attacked monster's effects in the Damage Step, halve its ATK, and once per battle set ATK to the highest original ATK on the field (not implemented in code)
  - Spin-off: The UNTARGETABLE immunity and the battle effects could move to a separate Divine Serpent support card (existing or new).
  - Why: The on-destroy Special Summon is the signature and the one that makes Geh an archetype enabler; the immunity and the battle effects are riders.
  - Notes: Today the only working parts are the manual hand Special Summon (paying half LP into an empty zone; the summon_procedure, not a trigger) and the Spell-target immunity. The on-destroy trigger does not exist in code, so keeping it means it does not work in game yet. If the designer prefers a part that works now, the UNTARGETABLE rule flag is the only v1-buildable choice. Summon restriction ('Special Summoned by its own effect') is a procedure under rule 3.

### 1039 — Don Zaloog

`DON_ZALOOG` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] After Don Zaloog's own attack deals battle damage, the player who took that damage discards 1 random card from hand if they have any cards; if their hand is empty, the top 2 cards of their Deck are sent to the GY. Runs automatically, no choice is offered. — *Only when Don Zaloog is the attacking monster and that battle lowered the defending player's LP. Works in both directions (player's or opponent's Don Zaloog).*
- **Differs from print:**
  - Printed 'You can activate 1 of these effects' is not a choice in code: the discard runs whenever the damaged player has any card in hand; the top-2 mill runs only when the hand is empty (don_zaloog.c:100-105).
  - Battle damage only; effect damage does not trigger it (IsDonZaloogAttacking checks the attack action ids, don_zaloog.c:42-49).
- **Suggestion:** When this card inflicts battle damage to your opponent: the opponent discards 1 random card from their hand.
  - New text: “When this card inflicts battle damage to your opponent: they discard 1 random card from their hand.”
  - Skeleton: **ON_BATTLE_DAMAGE_INFLICTED** → `DISCARD(who=OPP, count=1)` — missing: A battle-damage trigger ('when this card inflicts battle damage'); not in the v1 trigger list (same missing trigger as Dark Blade).
  - Dropped: Send the top 2 cards of the opponent's Deck to the GY (the second option of the printed 'activate 1 of these effects' menu; the code uses it only when the hand is empty)
  - Why: The printed choose-one menu counts as two effects; the discard is the one that fires whenever the opponent has cards, so it is kept.
  - Notes: Research: the code runs the discard whenever the hand is non-empty and mills only when empty, so the printed menu is not a real choice in code. The DISCARD step is random, which matches the printed effect. The trigger is OTHER in code, and it works in both directions (player's or opponent's Don Zaloog).

### 1040 — Double Spell

`DOUBLE_SPELL` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Discards 1 Spell from your hand (you pick on your turn), then moves 1 Spell from the opponent's Graveyard into this card's own Spell/Trap zone and activates it as if you used it (you pick if more than one Spell is in their GY on your turn; the first one otherwise). Double Spell itself goes to the GY. If no Spell is left in the opponent's GY after the discard, Double Spell is just destroyed. — *Cost: discard 1 Spell from hand. Can only be activated if you have a Spell in hand and the opponent has a Spell in their GY (CanActivateDOUBLE_SPELL). Goes through Duel_TryResolveSpellThroughTraps, so spell-blocking traps can stop it.*
- **Differs from print:**
  - Target always goes into Double Spell's own Spell/Trap zone (PlaceAndActivateCopiedSpell, double_spell.c:214-236). There is no Field Spell or Equip Spell branch; whether a copied Field/Equip Spell lands in the correct zone was not verified.
  - AI-turn discard is a random hand pick (duel_helpers.c:1057-1063). If that random card is not a Spell, the discard returns NO_TARGET and the body returns early (double_spell.c:253) without copying anything.
- **Suggestion:** Discard 1 Spell card, then activate 1 Spell card from your opponent's Graveyard as if you used it.
  - New text: “Discard 1 Spell Card, then target 1 Spell Card in your opponent's Graveyard and activate its effect as if you used it.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=SELF, count=1)` — missing: Discard as a cost (costs other than LP are not expressible); a Spell-only filter on the discard (DISCARD takes a random card only); and the 'activate a Spell from the opponent's GY as if you used it' step (no copy action in v1, so the step is absent from the skeleton).
  - Why: The single activation is the card's identity and already works in game.
  - Notes: Research: the code moves the card from the opponent's GY into this card's own Spell/Trap zone rather than copying it, and the AI's random discard can hit a non-Spell, which ends the effect with no copy. A Field or Equip Spell landing in the correct zone was not verified.

### 1041 — Dragon's Rage

`DRAGON_S_RAGE` · Continuous Trap · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Turn start] At the start of the opponent's turn, a face-down Dragon's Rage is flipped face-up and immediately sent to the Graveyard (flavour text only). It never stays on the field, so its piercing effect never turns on. — *Only a face-down Dragon's Rage in the trap owner's Spell/Trap row when the other player's turn starts (ContinuousTraps_TryActivateOnOpponentTurnStart).*
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - Printed piercing damage is coded in ApplyDragonsRagePiercingBattleEffect (dragon_s_rage.c:91-130, called at battle_damage_hooks.c:444) but AttackerIsDragonWithRage (dragon_s_rage.c:49-61) needs a face-up Dragon's Rage in the backrow. That never exists (see effect 1), so piercing never applies.
  - Continuous text is not honoured: Duel_ActivateContinuousTrapPreamble (duel_helpers.c:3471-3481) flips the trap and then calls Duel_DestroyZone on the same zone, so it goes to the GY at once. Same pattern as the other continuous traps.
  - Trap-dispatch wiring is a TODO (trap_effect_hooks.c:426-427), so the turn-start path is the only activation route.
  - Piercing check uses the defender's DEF (dragon_s_rage.c:101, 119) for action ids 2 and 5; whether it excludes Attack Position defenders was not verified.
- **Suggestion:** While this card is face-up: Dragon-Type monsters you control inflict piercing battle damage when attacking Defense Position monsters.
  - New text: “While this card is face-up: Dragon-Type monsters you control inflict piercing Battle Damage when attacking Defense Position monsters.”
  - Skeleton: **PERMANENT** — missing: A rule that grants PIERCING to other monsters (filtered by type DRAGON). RULE flags apply only to the card that carries them, so a field-wide grant is not expressible in v1.
  - Dropped: In-game turn-start flip-and-destroy (not printed; the reason no working effect exists)
  - Why: The piercing grant is the signature effect and the printed text has only this one.
  - Notes: Blocker: the continuous-trap preamble destroys the zone at turn start (duel_helpers.c:3471-3475), so the trap never stays face-up. Research: the piercing check uses the defender's DEF for action ids 2 and 5; whether it excludes Attack Position defenders was not verified.

### 1042 — Doppelganger

`DOPPELGANGER` · Continuous Trap · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Turn start] At the start of the opponent's turn, a face-down Doppelganger is flipped face-up and immediately sent to the Graveyard (flavour text only). It never stays on the field to reflect damage. — *Only a face-down Doppelganger in the trap owner's Spell/Trap row when the other player's turn starts.*
  - Note: Not converted in the implementation pass: missing building block LP_FROM_EVENT_AMOUNT (TRAP_ON_DAMAGE_TAKEN exists but also counts LP costs, and the event amount is not used as the LP change); current C behaviour kept (status not recorded in the notes; C in src_custom/trap_effects/doppelganger.c).
- **Differs from print:**
  - Reflect effect is coded in TryApplyDoppelgangerAfterEffectDamage (doppelganger.c:18-35), called from code_803F02C_hooks.c:980 and :984 for LP-loss action ids 8 and 9. It needs a face-up Doppelganger in the damaged player's backrow, which never exists (see effect 1), so it never fires.
  - If it were reached, the code does not check the damage source is an opponent's monster effect. It relies on action ids 8/9 being the effect-damage path (not verified).
  - Trap-dispatch wiring is a TODO (trap_effect_hooks.c:424-425).
- **Suggestion:** When you take damage from the effect of a monster your opponent controls, inflict the same amount of damage to your opponent.
  - New text: “When you take damage from the effect of a monster your opponent controls, inflict the same amount of damage to your opponent.”
  - Skeleton: **ON_EFFECT_DAMAGE_TAKEN** → `CHANGE_LP(who=OPP, amount=-DAMAGE_JUST_TAKEN)` — missing: A trigger for taking effect damage from an opponent's monster (not in v1); the reflected amount is the damage just taken (variable, not a fixed amount); a continuous trap that stays face-up.
  - Dropped: In-game turn-start flip-and-destroy (not printed; the reason no working effect exists)
  - Why: Reflecting effect damage is the signature and the printed text has only this one effect.
  - Notes: Research: the reflect code (doppelganger.c:18-35, called from code_803F02C_hooks.c:980 and :984) never fires because the trap is destroyed at turn start. The code does not check that the damage source is an opponent's monster effect (not verified). Trap-dispatch wiring is a TODO (trap_effect_hooks.c:424-425).

### 1043 — Emergency Provisions

`EMERGENCY_PROVISIONS` · Spell (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - No logic found. Constant 0x0413 appears only in include/constants/card_ids.h, include/constants/card_effect_texts.h and generated text/trunk tables. No spell dispatch case (src_custom/generated/spell_effect_dispatch_cases.inc) and no activation gate (spell_activation_gates.c).
  - The printed effect (send any number of your other Spell/Traps to GY, gain 1000 LP each) is not implemented.
- **Suggestion:** Send 1 other Spell or Trap card you control to the GY; gain 1000 LP. (Simplified from 'any number', one card only.)
  - New text: “Send 1 other Spell or Trap Card you control to the GY; gain 1000 LP.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=SELF, zone=SPELL_TRAP, count=1, pick=True, {card_kind=SPELL_OR_TRAP, face_up_only, exclude_self})` → `CHANGE_LP(who=SELF, amount=1000)` — v1
  - Dropped: 'Any number' of cards (one card only); The send-to-GY as a cost (the DESTROY step is an effect destroy); 1000 LP per card sent (one card, so a flat 1000)
  - Why: The LP gain for sending your own Spell or Trap is the signature; the 'any number' selection is simplified to one card so the steps are buildable.
  - Notes: Deviation: the v1 steps are mandatory and have no condition, so the destroy is forced, and the 1000 LP is gained even if no other Spell or Trap is on the field. The printed 'any number' (including zero) cannot be expressed. Research: constant 0x0413 has no logic in code today, so this is a fresh effect.

### 1044 — Fatal Abacus

`FATAL_ABACUS` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (TRAP_ON_CARD_SENT_TO_GY).
- **Differs from print:**
  - No logic found. Constant 0x0414 appears only in card_ids.h, card_effect_texts.h and generated trunk/text tables; no trap or GY hook references it.
  - The printed effect (500 damage per monster sent from field to GY) is not implemented.
- **Suggestion:** Each time a monster is sent from the field to the GY: inflict 500 damage to that monster's owner's LP, once per monster.
  - New text: “Each time a monster is sent from the field to the Graveyard, inflict 500 damage to its owner's Life Points.”
  - Skeleton: **ON_MONSTER_SENT_TO_GY** → `CHANGE_LP(who=OWNER_OF_SENT_MONSTER, amount=-500)` — missing: A trigger for any monster (not only this card) going from the field to the GY (not in v1); a who value for the owner of the sent monster (who takes only SELF, OPP or BOTH); a continuous trap that stays face-up.
  - Why: The per-monster 500 damage is the printed effect and the only effect the card has.
  - Notes: Research: constant 0x0414 has no hook in code (manifest text only), so the card has no working effect today. Blocker: the continuous-trap preamble destroys the zone at turn start.

### 1045 — Forced Requisition

`FORCED_REQUISITION` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Not converted in the implementation pass: missing building block TRIG_ON_DISCARD (a discard event with a count); current C behaviour kept (broken: no C today).
- **Differs from print:**
  - No logic found. Constant 0x0415 appears only in card_ids.h, card_effect_texts.h and generated trunk/text tables; no hook references it.
  - Printed effect (mirror your discards onto the opponent) is not implemented.
- **Suggestion:** Each time you discard from your hand, your opponent must also discard the same number of cards from their hand.
  - New text: “Each time you discard from your hand, your opponent must also discard the same number of cards from their hand.”
  - Skeleton: **ON_SELF_DISCARD** → `DISCARD(who=OPP, count=SAME_AS_DISCARDED)` — missing: A trigger for your own discards from hand (not in v1); a variable count equal to the number you discarded (DISCARD takes a fixed number or ALL); a continuous trap that stays face-up.
  - Why: Mirroring your discards onto the opponent is the signature and the only printed effect.
  - Notes: Research: constant 0x0415 has no hook in code (manifest text only). The printed card is activated when you discard, so the trigger is a discard event. DISCARD is random only; the printed 'your opponent must discard' lets the opponent choose, so the random version is a deviation.

### 1046 — Fusion Gate

`FUSION_GATE` · Field Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Activating destroys every other Field Spell on either side (including vanilla terrain Field Spells), then Fusion Gate stays face-up and locked as the field. If a Fusion Summon is possible at that moment, the Fusion pick opens immediately. — *No precondition is checked before the card resolves; with no legal Fusion it simply stays on the field. Goes through Duel_TryResolveSpellThroughTraps.*
  2. [Effect menu] While Fusion Gate is face-up, re-activating it Fusion Summons 1 Fusion Monster from the Extra Deck by banishing its materials from hand and/or field. The player picks the recipe on their turn; the AI picks the best one. Needs an empty monster zone in your row. — *Needs an empty active monster zone and at least 2 hand/field material sources. A feasible recipe's result must be in the active deck's Extra Deck (ExtraDeckAllowsFeasible; the check is skipped when enable_extra_deck is off). Materials are banished (Duel_BanishZone). Chimeratech Overdragon uses its own material selection.*
  - Note: Not converted in the implementation pass: one-off mechanic: a Fusion procedure from a face-up field spell; current C behaviour kept (works; the turn-player limit is not enforced).
- **Differs from print:**
  - Printed text does not mention destroying other Field Spells on activation; the code does (fusion_gate.c:57-80).
  - 'Turn player' is not enforced in ResolveFusionGateIgnition (fusion_gate.c:208-257): on the opponent's turn the AI picks for itself. Whether the engine menu limits re-activation to the turn player's Main Phase was not traced.
  - FusionGate_TurnPlayerHasFaceUpGate (fusion_gate.c:259) has no callers.
  - Results come from the shared table src_custom/fusion_recipes.c. A Fusion Monster missing from that table (e.g. King Dragun) cannot be made through Fusion Gate.
- **Suggestion:** While this Field Spell is face-up: the turn player can Fusion Summon 1 Fusion Monster from the Extra Deck by banishing its materials from hand or field.
  - New text: “While face-up: the turn player can Fusion Summon 1 Fusion Monster from the Extra Deck by banishing its materials from hand or field.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=EXTRA_DECK, count=1, pick=True, {card_kind=MONSTER, type=FUSION})` — missing: Extra Deck as a summon source (SPECIAL_SUMMON takes HAND, DECK or GRAVEYARD); the material banish is a cost; the Field Spell terrain state (a continuous field zone) is not in v1.
  - Dropped: ACTIVATE: destroy every other Field Spell on either side (not printed; code only, fusion_gate.c:57-80)
  - Why: The Fusion Summon permission while face-up is the printed effect; the auto-destroy of other Field Spells is code-only and is dropped.
  - Notes: Under rule 3 this is essentially a summon procedure (Fusion Summon with a material banish) rather than an effect, so it may be better counted as a procedure line. Research: the 'turn player' limit is not enforced in ResolveFusionGateIgnition, and FusionGate_TurnPlayerHasFaceUpGate has no callers. Results come from src_custom/fusion_recipes.c, so a monster missing from that table (e.g. King Dragun) cannot be made.

### 1047 — Granmarg the Rock Monarch

`GRANMARG_THE_ROCK_MONARCH` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] When Granmarg is Tribute Summoned, destroys 1 face-down card on the field. The player picks the target with the cursor on their turn; the AI takes the first valid face-down zone in row order (opponent's Spell/Trap row first). The destroy goes through Duel_DestroyZone, so protections apply. — *Only while a Tribute Summon of Granmarg is pending (GetPendingTributeSummonCardId) and its zone flag unk4 is 0. Needs at least one face-down card in any zone of fixed rows 0-3 (FieldHasSetTarget).*
- **Differs from print:**
  - Valid targets are every face-down zone in fixed rows 0-3 (IsValidTarget, granmarg_the_rock_monarch.c:20-26), so face-down MONSTERS can be destroyed too. Printed 'Set card' most likely means Spell/Trap only (not verified).
  - Dead code: CanActivateGRANMARG_THE_ROCK_MONARCH (granmarg_the_rock_monarch.c:147) and ActivateGRANMARG_THE_ROCK_MONARCHEffect (:163) are never referenced, so no field ignition is offered. The file's comment describes a once-per-turn ignition (destroy a Set card) that does not exist in play.
- **Suggestion:** If this card is Tribute Summoned: target 1 Set card on the field and destroy it.
  - New text: “If this card is Tribute Summoned: Target 1 Set card on the field; destroy that target.”
  - Skeleton: **ON_SUMMON** → `DESTROY(who=BOTH, zone=SPELL_TRAP, count=1, pick=True)` — missing: A face-down (Set) filter (no key for it in v1; the filter above is empty and would also hit face-up cards); a 'only if Tribute Summoned' condition (ON_SUMMON also fires on Special Summon).
  - Why: The single tribute-summon destroy works in game, so it is kept as is.
  - Notes: Research: the in-game target is any face-down zone in fixed rows 0-3, so face-down monsters can be destroyed too; the printed 'Set card' most likely means Spell/Trap only (not verified). The dead ignition (CanActivateGRANMARG_THE_ROCK_MONARCH, granmarg_the_rock_monarch.c:147) is not in play and is dropped. The Tribute Summon trigger goes through permanent_effect_hooks.c:490-492.

### 1048 — Green Gadget

`GREEN_GADGET` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] When Green Gadget is summoned onto the field (Normal or Special Summon placement), searches the first Red Gadget in your Deck (from the top, below the drawn cards) into your hand. Does nothing if your hand is full or no Red Gadget is in the Deck. — *Triggered from the shared placement hook (on_summon_hooks.c:61, :74). Needs an empty hand slot and a RED_GADGET below cardsDrawn in the Deck.*
- **Differs from print:**
  - Ignition path is dead: CanActivateGREEN_GADGET always returns FALSE (green_gadget.c:49-56) and is never called. There is no effect-menu action.
  - Flip Summon and Set placement are not checked; whether they reach the placement hook was not traced.
- **Suggestion:** When this card is Normal or Special Summoned: add 1 Red Gadget from your Deck to your hand.
  - New text: “When this card is Normal or Special Summoned: You can add 1 Red Gadget from your Deck to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {card_id=RED_GADGET})` — v1
  - Why: The summon-search is the single working effect and it maps directly to the implemented ON_SUMMON trigger and SEARCH step.
  - Notes: card_id 1082 is RED_GADGET (0x043A). The ignition (CanActivateGREEN_GADGET always returns FALSE) is dead and not in the printed text's active part, so it is not counted. Research: 'You can' is mandatory in code; Flip Summon and Set placement were not traced.

### 1049 — Ground Collapse

`GROUND_COLLAPSE` · Continuous Spell · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Activate] On activation you pick 2 empty Main Monster Zones on either side (you pick on your turn; the AI takes the first two empty zones). The Spell stays face-up and locked, recording the two zones. The zone restriction itself is not enforced (see not_implemented). — *Needs 2 empty Main Monster Zones at activation (CanActivateGROUND_COLLAPSE). Cancelling during the pick sends the Spell to the GY. The second pick cannot repeat the first.*
  - Note: Not converted in the implementation pass: missing building block ZONE_LOCK (the zone-lock op is shared with Ojama King); current C behaviour kept (works).
- **Differs from print:**
  - Zone lock is NOT enforced: GroundCollapse_IsMainMonsterZoneLocked (ground_collapse.c:62-80) has zero callers in src/ and src_custom/, so summons and placements into the selected zones are not blocked. Its header (include/ground_collapse.h:8) says it must be wired into every placement, and that was not done. Printed 'Neither player can use the selected zones' therefore does not happen.
  - The selected zones are stored in the Spell's unk4/permStage fields (ground_collapse.c:90-91); other code reading those fields was not checked.
- **Suggestion:** On activation, select 2 Main Monster Zones; neither player can use them (zone lock).
  - New text: “Select 2 Main Monster Zones. Neither player can use the selected zones.”
  - Skeleton: **ACTIVATE** → `NOT_V1_LOCK_ZONES(who=BOTH, zone=MONSTERS, count=2, pick=True)` — missing: No zone-lock action in v1: must block summons and placements into the 2 selected zones for both players while this card is face-up. Today the zones are picked but the lock is never enforced.
  - Why: The zone lock is the printed effect and the reason the card exists. The current zone pick is UI only, so the card has no working effect to keep.
  - Notes: Research: GroundCollapse_IsMainMonsterZoneLocked (src_custom/spell_effects/ground_collapse.c:62-80) has zero callers. The pick UI (ground_collapse.c:57-177) could be reused for the selection step. The zones are stored in unk4/permStage, so the lock step needs its own storage.

### 1050 — Insect Imitation

`INSECT_IMITATION` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Sends Insect Imitation to the GY as a cost and tributes 1 monster you control (you pick on your turn; the AI tributes its lowest-ATK eligible monster). Then Special Summons 1 Insect-Type monster from your Deck, face-up in Attack Position, whose Level is exactly the tributed Level + 1 (you pick if several; the AI takes the first one found). — *Can only be activated if one of your monsters has an Insect of Level+1 in your Deck (CanActivateINSECT_IMITATION). Costs: this Spell and the tributed monster both go to the GY before the summon.*
- **Differs from print:**
  - If you cancel the Insect menu after the tribute, the Spell and the tributed monster are already gone and nothing is summoned (PickInsectDeckIndex returns 0xFF at insect_imitation.c:155; ResolveInsectImitationTribute returns at :213-214).
- **Suggestion:** Tribute 1 monster; Special Summon 1 Insect-Type monster from your Deck whose Level is 1 higher than the tributed monster's.
  - New text: “Tribute 1 monster. Special Summon 1 Insect-Type monster from your Deck whose Level is 1 higher than the Tributed monster's.”
  - Skeleton: **ACTIVATE** → `NOT_V1_TRIBUTE_COST(who=SELF, zone=MONSTERS, count=1, pick=True)` → `SPECIAL_SUMMON(from=DECK, count=1, {card_kind=MONSTER, type=INSECT, level_min=TRIBUTED_LEVEL+1, level_max=TRIBUTED_LEVEL+1})` — missing: Tribute as a cost (v1 costs are LP only). Level filter must be relative to the tributed monster; v1 filters take fixed numbers only. SPECIAL_SUMMON takes the first match, so the Insect choice is lost.
  - Why: Single printed effect that works today; the tribute-and-summon is the card.
  - Notes: Research: if the Insect menu is cancelled after the tribute, nothing is summoned (insect_imitation.c:155, :213-214). The new version should avoid paying the tribute before the target is confirmed.

### 1051 — Horus the Black Flame Dragon LV8

`HORUS_THE_BLACK_FLAME_DRAGON_LV8` · Effect Monster · **One effect today — swap suggested**

- **Summon procedure:** Printed: cannot be Normal Summoned/Set; only Special Summoned by Horus LV6. The code's only Special Summon route is the LV6 End Phase evolution (horus_end_phase.c). No code enforces the Normal Summon/Set ban or the 'no other Special Summon' rule.
- **In-game now (1):**
  1. [Continuous (rule)] While face-up on a monster zone, this card is unaffected by Spell effects. The printed LV8 text does not say this; the code copies LV6's immunity onto LV8. — *Only while the card is in a monster row (IsImmuneToSpellEffectsOnField, torpedo_fish.c:19-21).*
  - Note: Implemented as a skeleton entry (ON_OPP_ACTIVATE).
- **Differs from print:**
  - Printed Spell negation (negate a Spell activation on either turn and destroy it) is NOT implemented. horus_the_black_flame_dragon_lv8.c [removed] returns FALSE, its comment says it needs a chain hook, and that file is not referenced from the menu. Nothing negates Spells for this card.
  - The Cannot-Normal-Summon/Set ban and the 'only by LV6 / no other Special Summon' rules are not enforced anywhere (grep for HORUS_THE_BLACK_FLAME_DRAGON_LV8 finds only its own files and text tables).
  - Spell immunity is coded but not printed on LV8 (effect 1).
- **Suggestion:** While face-up, when a Spell Card is activated: you can negate it and destroy it.
  - New text: “When a Spell Card is activated: You can negate the activation, and if you do, destroy it.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — v1
  - Dropped: Spell immunity while face-up (coded on LV8 by copying LV6; not printed on LV8)
  - Why: The Spell negation is the only printed effect of LV8 and matches ON_OPP_ACTIVATE + NEGATE exactly. Today it is not wired, so the card has no working printed effect.
  - Notes: Summon restriction (cannot be Normal Summoned/Set, Special Summoned only by LV6) is a summon procedure, not an effect, and is not enforced today. ON_OPP_ACTIVATE only sees the opponent's Spells, but the printed text covers any player's Spell activation. ON_OPP_ACTIVATE is once per turn in v1; the printed text has no once-per-turn clause. If the designer prefers the working immunity instead, it is not a v1 RULE flag and would need a bespoke C path.

### 1052 — Horus the Black Flame Dragon LV4

`HORUS_THE_BLACK_FLAME_DRAGON_LV4` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [End Phase] If this Horus destroyed an opponent's monster by battle (a pending flag set at battle damage), and it is still face-up in the turn player's monster row, and a Horus LV6 is in hand or Deck and a monster zone is free: this card is removed from the field and LV6 is Special Summoned face-up in Attack Position, from hand first, otherwise from Deck. The pending flag clears only when this succeeds. — *Pending flag is set by ApplyHorusBattleDestroyPending (battle_damage_hooks.c:478) for the LV4 owner's side. The free-zone check happens before this card leaves, so a full monster row blocks it.*
- **Differs from print:**
  - 'Control of this card cannot switch' is NOT implemented. Only Mataza and Lyrilusc are immune to control switch (card_passives/mataza_the_zapper.c:5-7). The LV4 permanent hook is a no-op (permanent_effects/horus_the_black_flame_dragon_lv4.c:6-16).
  - Printed 'send this card to the Graveyard' is NOT what happens: horus_end_phase.c:142 calls ClearZone, the vanilla zone-clear (src/duel/code_803F02C.c:935), which removes the card without a GY entry.
  - 'This turn' is not enforced: sHorusPending (horus_end_phase.c:47) is only cleared when an evolution succeeds, so a flag set on the opponent's turn can evolve in your next End Phase.
  - Free-zone check is done before this card leaves (horus_end_phase.c:68-69 via :137), so with a full monster row no evolution happens even though this card would free a slot.
- **Suggestion:** End Phase: if this card destroyed a monster by battle this turn, send it to the GY and Special Summon 1 Horus LV6 from hand or Deck.
  - New text: “End Phase: If this card destroyed a monster by battle this turn, send it to the GY; Special Summon 1 Horus LV6 from hand or Deck.”
  - Skeleton: **ON_END_PHASE** → `NOT_V1_CONDITION(condition=this card destroyed a monster by battle this turn)` → `NOT_V1_SEND_SELF_TO_GY(who=SELF)` → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=HORUS_THE_BLACK_FLAME_DRAGON_LV6})` → `SPECIAL_SUMMON(from=DECK, count=1, {card_id=HORUS_THE_BLACK_FLAME_DRAGON_LV6})` — missing: (a) No condition support for 'destroyed a monster by battle this turn'. (b) Sending this card to the GY is a cost, which v1 does not have. (c) 'From hand, otherwise from Deck' is a fallback; two first-match SPECIAL_SUMMON steps could summon two LV6s.
  - Dropped: Control of this card cannot switch (static; not implemented today, only Mataza and Lyrilusc are immune)
  - Why: The evolution is the Horus chain's identity (LV4 to LV6 to LV8) and is the effect other cards rely on. The control lock is a static rider that was never built.
  - Notes: Current evolution differs from print: removal uses vanilla ClearZone (no GY, horus_end_phase.c:142), the pending flag is not limited to this turn (horus_end_phase.c:47), and the free-zone check runs before removal (:68-69). The same shared table (sHorusEvolve) serves LV6.

### 1053 — Horus the Black Flame Dragon LV6

`HORUS_THE_BLACK_FLAME_DRAGON_LV6` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] Unaffected by Spell effects while face-up on a monster zone; Spell effects that target or affect it are skipped. — *Only while in a monster row (IsImmuneToSpellEffectsOnField, torpedo_fish.c:19-21).*
  2. [End Phase] End Phase: if this LV6 destroyed an opponent's monster by battle (pending flag) and is still face-up in the turn player's monster row, and a Horus LV8 is in hand or Deck and a monster zone is free, this card is removed and LV8 is Special Summoned face-up in Attack Position, from hand first, otherwise from Deck. — *Same mechanics as LV4's evolution (pending flag from battle damage; free-zone check before removal).*
  - Note: Implemented as a skeleton entry (ON_BATTLE_DESTROYS).
- **Differs from print:**
  - Same deviations as LV4: this card is removed with the vanilla ClearZone (horus_end_phase.c:142), not sent to the GY; the pending flag is not limited to 'this turn'; and the free-zone check happens before removal.
  - The LV6 permanent hook (horus_the_black_flame_dragon_lv6.c [removed]) is empty; the evolution lives in horus_end_phase.c.
- **Suggestion:** End Phase: if this card destroyed a monster by battle this turn, send it to the GY and Special Summon 1 Horus LV8 from hand or Deck.
  - New text: “End Phase: If this card destroyed a monster by battle this turn, send it to the GY; Special Summon 1 Horus LV8 from hand or Deck.”
  - Skeleton: **ON_END_PHASE** → `NOT_V1_CONDITION(condition=this card destroyed a monster by battle this turn)` → `NOT_V1_SEND_SELF_TO_GY(who=SELF)` → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=HORUS_THE_BLACK_FLAME_DRAGON_LV8})` → `SPECIAL_SUMMON(from=DECK, count=1, {card_id=HORUS_THE_BLACK_FLAME_DRAGON_LV8})` — missing: Same as LV4: no condition support for 'destroyed a monster by battle this turn', no cost-to-GY, and no 'hand otherwise Deck' fallback for first-match summons.
  - Dropped: Unaffected by Spell effects while face-up (printed; works today via card_passives/torpedo_fish.c)
  - Spin-off: A new Spell-immune monster could carry 'unaffected by Spell effects' once a RULE flag for it exists (no such flag in v1).
  - Why: The evolution to LV8 is the effect of this card and the only route to LV8. Spell immunity is printed and works today, but it is a passive rider.
  - Notes: Same implementation deviations as LV4 (ClearZone instead of GY, pending flag not limited to this turn, free-zone check before removal). LV6 hook file (horus_the_black_flame_dragon_lv6.c) is empty; the evolution lives in horus_end_phase.c.

### 1054 — Jowgen the Spiritualist

`JOWGEN_THE_SPIRITUALIST` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - No logic found. Constant 0x041E appears only in card_ids.h, card_effect_texts.h and generated trunk/text tables; the monster has monsterEffect 0 and no activate or summon hook references it.
  - None of the printed effects (discard, destroy all Special Summoned monsters, Special Summon lock) are implemented.
- **Suggestion:** Discard 1 random card from your hand to the GY; destroy all Special Summoned monsters on the field.
  - New text: “You can discard 1 random card from your hand to the GY; destroy all Special Summoned monsters on the field.”
  - Skeleton: **IGNITION** → `DISCARD(who=SELF, count=1)` → `DESTROY(who=BOTH, zone=MONSTERS, count=ALL, {card_kind=MONSTER, NOT_V1_special_summoned})` — missing: No filter key for 'was Special Summoned' (filter keys have no summon-method field). The discard is printed as a cost, which v1 does not have.
  - Dropped: Neither player can Special Summon monsters (no player-level lock in v1)
  - Why: The mass destroy of Special Summoned monsters is the card's identity. The Special Summon lock needs a rule v1 does not have.
  - Notes: Research: no logic found; constant 0x041E appears only in tables, and the monster has monsterEffect 0. IGNITION is once per turn in v1; the printed text has no once-per-turn clause.

### 1055 — King Dragun

`KING_DRAGUN` · Fusion Monster · **Needs an effect (none works today)**

- **Summon procedure:** Fusion Summon, printed material: Lord of D. + Divine Dragon Ragnarok. No King Dragun recipe exists in src_custom/fusion_recipes.c, and no card-specific Fusion code was found, so the fusion path is not implemented.
- **In-game now:** nothing (no reachable effect code).
  - Note: No Fusion recipe and no effect code: it cannot be summoned. Not converted for that reason.
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - No logic found: constant 0x041F is referenced only in card_ids.h, card_effect_texts.h and generated trunk/text tables.
  - Printed 'opponent cannot target Dragon monsters with card effects' is not implemented.
  - Printed once-per-turn Special Summon of a Dragon from hand is not implemented.
  - Fusion recipe missing (summon_procedure).
- **Suggestion:** Once per turn: Special Summon 1 Dragon monster from your hand.
  - New text: “Once per turn: You can Special Summon 1 Dragon monster from your hand.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER, type=DRAGON})` — v1
  - Dropped: Opponent cannot target Dragon monsters with card effects (printed; no v1 flag for it)
  - Why: The active Dragon summon is buildable from v1 (IGNITION is once per turn built in, plus SPECIAL_SUMMON from hand) and gives Dragon support. Neither printed effect works today.
  - Notes: Fusion procedure (Lord of D. + Divine Dragon Ragnarok) has no recipe in src_custom/fusion_recipes.c, so the card cannot be Fusion Summoned yet. This is a summon procedure, not an effect, so it is kept as is.

### 1056 — Last Turn

`LAST_TURN` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Not converted in the implementation pass: one-off mechanic: a keep-one board and hand wipe on the opponent's turn; current C behaviour kept (broken: no C today, only the constant).
- **Differs from print:**
  - No logic found: constant 0x0420 is referenced only in card_ids.h, card_effect_texts.h and generated trunk/text tables; no trap dispatch or turn hook references it.
  - Everything printed (LP <= 1000 activation gate, mass GY send, forced opponent Special Summon and attack, win/draw check) is not implemented.
- **Suggestion:** Mass wipe: keep 1 selected monster you control; send all other cards on the field and in both hands to the GY.
  - New text: “Activate only during your opponent's turn: Select 1 monster you control; send all other cards on the field and in both hands to the GY.”
  - Skeleton: **ACTIVATE** → `NOT_V1_KEEP_ONE(who=SELF, zone=MONSTERS, count=1, pick=True)` → `DESTROY(who=BOTH, zone=FIELD, count=ALL, {exclude_self, NOT_V1_exclude_picked_monster})` → `DISCARD(who=BOTH, count=ALL)` — missing: No way to exclude the one chosen monster from a mass DESTROY. No activation timing or LP gate (LP 1000 or less, opponent's turn). The forced opponent Special Summon and attack, and the win/draw check at End Phase, have no v1 support.
  - Dropped: Forced opponent Special Summon of 1 monster from their Deck, which then attacks your selected monster; Win/draw check at the End Phase; LP 1000 or less activation gate
  - Why: The mass send-to-GY that keeps 1 monster is the core of the card. The forced summon and win check are the rest of the printed effect and cannot be built from v1.
  - Notes: Research: constant 0x0420 has no logic. Trap subtype (Normal or Continuous) is unknown in the research ('Trap (subtype unknown)'). DISCARD with ALL should be deterministic, while the v1 vocabulary describes DISCARD as random.

### 1057 — King Tiger Wanghu

`KING_TIGER_WANGHU` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (ON_OPP_SUMMON).
- **Differs from print:**
  - No logic found: constant 0x0421 is referenced only in card_ids.h, card_effect_texts.h and generated trunk/text tables; monsterEffect is 0 and no summon hook references it.
  - Printed effect (destroy monsters with 1400 or less ATK when they are summoned while this card is face-up) is not implemented.
- **Suggestion:** While face-up: when a monster with 1400 or less ATK is Normal or Special Summoned, destroy it.
  - New text: “When a monster with 1400 or less ATK is Normal or Special Summoned: Destroy it, if this card is face-up.”
  - Skeleton: **NOT_V1_ON_ANY_SUMMON** → `DESTROY(who=BOTH, zone=MONSTERS, count=1, {atk_max=1400, face_up_only, NOT_V1_is_the_summoned_monster})` — missing: No trigger for 'any monster (either side) is summoned'; ON_SUMMON only fires for this card. The DESTROY must target the summoned monster, not every monster at or under 1400 ATK.
  - Why: Destroying summoned low-ATK monsters is the card's effect. The printed plural (destroy all such monsters summoned at once) is simplified to one.
  - Notes: Research: monsterEffect is 0 and no summon hook references the constant 0x0421. The ATK threshold is 1400, which is not a stage multiple, so the filter uses the exact value.

### 1058 — Lekunga

`LEKUNGA` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - Coded ignition exists (lekunga.c:95-120, dispatched at monster_effect_hooks.c:2029-2030), but it is NOT reachable from the field. The face-up effect gate in MonsterActionMenu__Replacement (monster_effect_hooks.c:2198) only enters the effect path for cards in its explicit id list or with an ACTIVATED registry kind (never true: effect_scripts_manifest.json has only SPELL and TRAP kinds). LEKUNGA is in neither, so face-up Lekunga falls to FAILED (SFX_FORBIDDEN). Its CanActivateLEKUNGA (lekunga.c:75) is never called.
  - Token is the wrong card: LEKUNGA_TOKEN_ID is MOON_TOKEN (lekunga.c:13; include/constants/custom_card_removed_stubs.h:631). The card data for MOON_TOKEN is Moon Token, Fairy/LIGHT, Level 1, ATK 0 / DEF 0 (tools/card_data_manifest.json). Printed Lekunga Token is Plant/WATER/Level 2/ATK 700/DEF 700. Not implemented as printed.
  - Latent bug if it were reachable: BanishWaterFromGy (lekunga.c:50-73) banishes the WATER monsters it finds before it checks for 2. With only 1 WATER in the GY it banishes that one and returns FALSE, with no summon. The empty-zone check (lekunga.c:108-110) also runs after the cost is paid.
  - Once-per-turn is not enforced: the card's usage entry is EFFECT_USAGE_NONE (generated/card_data_hooks.c usage table, id 0x0422), so MarkMonsterEffectUsed does nothing.
- **Suggestion:** Banish 2 WATER monsters from your GY; Special Summon 1 Lekunga Token (Plant/WATER/Level 2/700 ATK/700 DEF).
  - New text: “You can banish 2 WATER monsters from your GY; Special Summon 1 Lekunga Token (Plant/WATER/Level 2/700 ATK/700 DEF) in Attack Position.”
  - Skeleton: **IGNITION** → `BANISH(who=SELF, zone=GRAVEYARD, count=2, pick=True, {card_kind=MONSTER, attribute=WATER})` → `NOT_V1_CREATE_TOKEN(token=LEKUNGA_TOKEN, stats={'type': 'PLANT', 'attribute': 'WATER', 'level': 2, 'atk': 700, 'def': 700})` — missing: No token creation in v1, and no Lekunga Token card data (LEKUNGA_TOKEN_ID currently points at MOON_TOKEN, which is Fairy/LIGHT/Level 1/0-0). Banishing as a cost is also not a v1 cost.
  - Why: The token summon is the printed effect and the signature of the card. Its ignition is not reachable today, so no working effect is lost.
  - Notes: Research: the ignition is unreachable (monster_effect_hooks.c:2198 gate) and has a latent bug (banish before the count check, lekunga.c:50-73). Fallback only if tokens are out of scope: BANISH 2 WATER then DRAW 1 is expressible, but it is not the signature.

### 1059 — Magical Dimension

`MAGICAL_DIMENSION` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Tributes 1 monster you control (you pick with the cursor; AI picks the lowest-ATK monster), then Special Summons 1 Spellcaster from your hand (you pick if several; AI picks the highest-ATK one), then optionally destroys 1 monster on either side of the field (you can cancel; AI destroys the highest-ATK opponent monster, or any monster if none). — *Needs a Spellcaster on your monster row, a monster you control to tribute, and a Spellcaster in your hand (the hand requirement is code-added). Cost: the tributed monster.*
- **Differs from print:**
  - Activation also requires a Spellcaster in hand (CanActivateMAGICAL_DIMENSION, magical_dimension.c:115-124); the printed text does not require it.
  - Cancelling the tribute-target choice destroys the card with no effect (CancelTributeTargeting, magical_dimension.c:291).
  - The optional destroy step is a cancellable cursor pick; cancelling it just leaves the rest of the effect done (CancelOptionalDestroy, magical_dimension.c:178).
- **Suggestion:** Tribute 1 monster you control, then Special Summon 1 Spellcaster from your hand.
  - New text: “If you control a Spellcaster monster: Tribute 1 monster you control, then Special Summon 1 Spellcaster monster from your hand.”
  - Skeleton: **ACTIVATE** → `NOT_V1_CONDITION(condition=you control a Spellcaster monster)` → `NOT_V1_TRIBUTE_COST(who=SELF, zone=MONSTERS, count=1, pick=True)` → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER, type=SPELLCASTER})` — missing: Tribute as a cost, and the 'if you control a Spellcaster' condition (v1 has no conditions).
  - Dropped: Optional: destroy 1 monster on the field after the summon
  - Spin-off: A Normal Spell 'Destroy 1 monster on the field' (DESTROY, pick) is fully expressible in v1 if the designer wants it.
  - Why: The tribute-and-summon is the signature. The destroy is a second, optional effect.
  - Notes: Current code also requires a Spellcaster in hand (magical_dimension.c:115-124), which is not printed. The new version should follow the print, not the current code.

### 1060 — Magical Hats

`MAGICAL_HATS` · Normal Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Confirmed: the effect body is never dispatched (TODO at trap_effect_hooks.c:431).
  - Note: Not converted in the implementation pass: one-off mechanic: Spell and Trap cards Special Summoned as 0 ATK monsters and destroyed at the end of the Battle Phase; current C behaviour kept (broken: dead code, nothing dispatches it).
- **Differs from print:**
  - No in-game path reaches the bespoke function: EffectMAGICAL_HATS (src_custom/trap_effects/magical_hats.c:18) is not in src_custom/generated/spell_effect_dispatch_cases.inc or any other dispatch, and has no caller in src/, src_custom/ or include/. trap_effect_hooks.c:430-431 still reads 'TODO: wire MAGICAL_HATS in trap dispatcher'. The card's trapEffect is 0 (TRAP_NONE), so IsTrapTriggered (trap_effect_hooks.c:354) never selects it. Expected in-game result: the trap does nothing (not verified by playing).
  - If the function were ever reached it would not let the player choose: it takes the first 2 Spell/Trap cards in the trap controller's deck order, and the first monster it finds in the trap controller's monster row (column 0 upward).
  - If reached, it would summon the 2 cards with their own card IDs, not as ATK 0/DEF 0 Normal Monsters, and flags them with unk4 = 1 ('destroy EoBP'); I found no end-of-Battle-Phase destruction code for that flag.
  - If reached, the chosen monster is set face-down in Defense (isFaceUp FALSE, isDefending TRUE). No 'shuffle' step exists.
- **Suggestion:** During the opponent's Battle Phase: Special Summon 2 Spell/Trap cards from your Deck as 0 ATK monsters; destroy them at the end of the Battle Phase.
  - New text: “Opponent's Battle Phase: Special Summon 2 Spell/Trap cards from your Deck as 0 ATK monsters; destroy them at the end of the Battle Phase.”
  - Skeleton: **ACTIVATE** → `NOT_V1_SUMMON_SPELL_TRAP_AS_MONSTER(from=DECK, count=2, stats={'atk': 0, 'def': 0}, {card_kind=SPELL_OR_TRAP})` → `NOT_V1_DESTROY_AT_END_OF_BATTLE_PHASE()` — missing: No action to summon Spell/Trap cards as monsters, no delayed destroy at the end of the Battle Phase, and no 'during the opponent's Battle Phase' timing.
  - Dropped: Choose 1 monster you control and Set it face-down (Defense) if face-up; Shuffle the cards on the field
  - Why: Hiding Spell/Trap cards as monsters is the card's gimmick. The Set and shuffle parts are extra steps of the same printed effect and are dropped.
  - Notes: Dead code: EffectMAGICAL_HATS (src_custom/trap_effects/magical_hats.c:18) has no dispatch; trap_effect_hooks.c:430-431 says TODO. Expected in-game result today is no effect.

### 1061 — Magical Scientist

`MAGICAL_SCIENTIST` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Pays 1000 LP to Special Summon 1 Fusion Monster of Level 1-6 from your Extra Deck (you pick if several; AI picks the highest ATK) into an empty monster zone, with the summoned monster flagged locked (opts.lockMonster). — *Cost: 1000 LP (needs at least 1000). Needs an empty monster zone for you, no Archlord Kristya Special Summon lock, and at least one eligible Fusion in the Extra Deck (Extra Deck mode; the fusion-recipe list is used only when Extra Deck mode is off). Card must be face-up on your field.*
- **Differs from print:**
  - The 'cannot attack your opponent's LP directly' restriction is NOT implemented. The code comment (magical_scientist.c:215) says it needs battle hooks, and none were found.
  - The 'returned to your Extra Deck at the end of the turn' step is NOT implemented. No End Phase hook for this card was found; the code only sets opts.lockMonster = TRUE (magical_scientist.c:256). What that lock does to the monster was not verified.
  - Once-per-turn is not enforced. The code calls CanUseMonsterEffect/MarkMonsterEffectUsed, but the generated usage table gives this card EFFECT_USAGE_NONE (src_custom/generated/card_data_hooks.c:2230, index 0x425), so it can be used every turn. The printed text has no OPT clause.
- **Suggestion:** Pay 1000 LP: Special Summon 1 Level 6 or lower Fusion Monster from your Extra Deck.
  - New text: “Pay 1000 LP to Special Summon 1 Level 6 or lower Fusion Monster from your Extra Deck in face-up Attack or Defense Position.”
  - Skeleton: **IGNITION** → `CHANGE_LP(who=SELF, amount=-1000)` → `SPECIAL_SUMMON(from=NOT_V1_EXTRA_DECK, count=1, pick=True, {card_kind=MONSTER, level_max=6, NOT_V1_fusion_only})` — missing: No EXTRA_DECK source for SPECIAL_SUMMON, and no Fusion-only filter (card_kind has MONSTER/SPELL/TRAP/SPELL_OR_TRAP only). LP cost itself is expressible.
  - Dropped: The Fusion Monster cannot attack your opponent's LP directly; The Fusion Monster is returned to the Extra Deck at the end of the turn
  - Why: Paying LP to summon a Fusion is the signature. The other two clauses are a battle restriction and a delayed effect, neither in v1.
  - Notes: IGNITION is once per turn in v1. The printed text has no once-per-turn clause and the current code does not enforce one (usage table EFFECT_USAGE_NONE, card_data_hooks.c:2230), so the new version would add a limit the print does not have. Please confirm.

### 1062 — Magical Stone Excavation

`MAGICAL_STONE_EXCAVATION` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Discards 2 cards from your hand (you pick; AI discards at random), then adds 1 Spell from your GY to your hand (you pick if several; AI takes the first Spell in GY order). The card itself goes to the GY. If the GY has no Spell after the discard, the card just goes to the GY. — *Needs at least 2 cards in hand (the card has already left the hand). Cost: discard 2 cards.*
- **Differs from print:**
  - If there is no free hand zone when the Spell would be added, the Spell stays in the GY (AddSpellFromGyToHand returns before removing it, magical_stone_excavation.c:179-193).
  - Discard choice is the activating side's: player picks via Duel_DiscardFromHand (duel_helpers.c:1040-1060) when you activate, random when the AI activates.
- **Suggestion:** Discard 2 cards, then add 1 Spell from your GY to your hand.
  - New text: “Discard 2 cards, then target 1 Spell in your GY; add it to your hand.”
  - Skeleton: **ACTIVATE** → `NOT_V1_DISCARD_COST(who=SELF, count=2, pick=True)` → `ADD_FROM_GY(count=1, {card_kind=SPELL})` — missing: Discard as a cost (v1 costs are LP only). The discard is chosen by the player in print, while v1 DISCARD is random. ADD_FROM_GY takes the first match, so the printed 'target 1' choice is lost.
  - Why: Single printed effect that works today; the discard-then-recover is the card.
  - Notes: Current code: if no hand zone is free when the Spell is added, the Spell stays in the GY (magical_stone_excavation.c:179-193).

### 1063 — Manju of the Ten Thousand Hands

`MANJU_OF_THE_TEN_THOUSAND_HANDS` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] When placed by a non-Special summon (Normal Summon, Tribute Summon, or a Normal Set if that path uses the same placement hook), it automatically adds the first Ritual Monster in the Deck (deck order) to hand, or the first Ritual Spell if none is found. No prompt and no player choice. — *Needs a free hand slot and a matching card in the Deck; no cost.*
  2. [Effect menu] Effect-menu activation runs the same Deck search (first Ritual Monster, else first Ritual Spell) and adds it to hand. On success the card is locked, which is the per-turn guard. *(once per turn)* — *Own Deck has a Ritual Monster or Ritual Spell and a free hand slot (checked in ActivateMANJU path; its CanActivate function is never called, so menu gating is not verified). No cost.*
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - Flip Summon trigger is not implemented: TryOnSummonPlacementHooks is only called from placement paths with Normal/Special modes, and no flip-summon path calls it (call sites duel_helpers.c:559, code_8043EF4_hooks.c:465 and 1755).
  - No choice: printed text lets you pick a Ritual Monster or Ritual Spell; code always takes the first Ritual Monster in Deck order, falling back to the first Ritual Spell.
  - Not optional: the summon trigger adds the card automatically with no 'You can' prompt.
  - Summon trigger does not set the once-per-turn guard (TryManjuOfTheTenThousandHandsOnNormalSummon never calls MarkMonsterEffectUsed), so it is not limited by the menu effect.
  - …and 1 more (see research data).
- **Suggestion:** ON_SUMMON: add 1 Ritual Monster from your Deck to your hand.
  - New text: “When this card is Normal Summoned: Add 1 Ritual Monster from your Deck to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {card_kind=MONSTER, card_color=RITUAL})` — missing: Filter for the Ritual card type (card_color RITUAL) is not in the v1 filter list. ON_SUMMON covers Normal/Special only, so the printed Flip Summon is not covered.
  - Dropped: Effect-menu (IGNITION) re-run of the same Ritual search: duplicate entry point, once per turn; Ritual Spell as the search target: choose-one option, the Ritual Monster option is kept
  - Why: Ritual support is the card's identity, and the summon search is the printed effect. The menu copy is a duplicate of the same search.
  - Notes: Printed text says 'You can' and 'Normal or Flip Summoned'; code makes it mandatory and never fires on Flip. The new text drops Flip and the 'You can' is not kept (mandatory search). Code takes the first Ritual Monster in Deck order with no prompt; a pick would give the player a choice.

### 1064 — Marshmallon

`MARSHMALLON` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] Cannot be destroyed by battle, whether it attacks or is attacked. Implemented by card ID in CanMonsterBeDestroyedByBattle, which returns FALSE for MARSHMALLON.
  2. [Damage calculation] When a player attacks a Marshmallon that is in Defense Position or face-down (battle action id 2 or 5), 1000 LP is taken by the Marshmallon's controller (the defender), applied after damage calculation. Attacks into an ATK-position Marshmallon (id 1) do nothing. — *Marshmallon must be the defending monster (isDefending TRUE, which covers Defense Position and face-down). No cost.*
  - Note: Implemented as a skeleton entry (ON_ATTACKED, RULE).
- **Differs from print:**
  - Wrong player takes damage: BurnOpponent (marshmallon.c:35-45) reduces DUEL_OPPONENT when the player attacks an opponent Marshmallon (id 2), and BurnPlayer (marshmallon.c:47-57) reduces DUEL_PLAYER when the opponent attacks a player Marshmallon (id 5). So the defending Marshmallon's controller takes the 1000; printed text says the attacking player.
  - Face-down requirement is not checked: isDefending is also TRUE for face-up Defense Position monsters, so a face-up Defense Position Marshmallon also triggers the burn.
  - Burn clamps LP to 0 and sets the loser flag when LP is at or below 1000 (marshmallon.c:37-42, 49-54).
- **Suggestion:** When this card is attacked (after damage calculation): the attacking player takes 1000 damage.
  - New text: “If this card is attacked: After damage calculation, the attacking player takes 1000 damage.”
  - Skeleton: **ON_ATTACKED** → `CHANGE_LP(who=OPP, amount=-1000)` — missing: ON_ATTACKED trigger (after damage calculation) is not in v1. The face-down condition has no field in v1, so the new text drops it.
  - Dropped: Cannot be destroyed by battle (printed; CANNOT_BE_DESTROYED_BY_BATTLE is expressible in v1; currently working)
  - Why: The 1000-damage punisher is the card's identity. The battle-indestructible rule is generic, so it is the clause to drop.
  - Notes: Fallback if the designer needs a v1-expressible card: keep the RULE flag CANNOT_BE_DESTROYED_BY_BATTLE instead. Current code damages the defender, not the attacker (marshmallon.c:35-57), which is a bug against the printed text. The face-down check is missing in code too (isDefending covers face-up Defense Position).

### 1065 — Mask of Dispel

`MASK_OF_DISPEL` · Continuous Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] On activation you pick 1 face-up Spell in a Spell/Trap zone (either side; not this card). AI picks the first valid one. The Mask is set face-up as a continuous Spell and remembers the target. — *Valid target: a face-up Spell in a backrow zone (IsValidMaskOfDispelTarget, mask_of_dispel.c:16-35). Cancelling the target choice destroys this card.*
  2. [Turn start] At the Standby Phase of the Mask controller's turn, the controller of the remembered Spell takes 500 damage (if the Mask is still active and the target is still a Spell). — *Mask must be face-up and locked (activated). Target must still be a Spell in a backrow zone.*
  3. [Other] When the remembered Spell leaves the field (any ClearZone), this Mask is destroyed and sent to the GY. — *Hooked from ClearZone (code_803F02C_hooks.c:794). Triggers only on the target leaving.*
  - Note: Not converted in the implementation pass: missing building block BIND_BACKROW_TARGET (SK_BIND binds monsters only, and needs a rule); current C behaviour kept (status not recorded in the notes; C in src_custom/spell_effects/mask_of_dispel.c).
- **Differs from print:**
  - Cancelling the target selection destroys the Mask with no effect (CancelMaskOfDispelTargeting, mask_of_dispel.c:164).
- **Suggestion:** Select 1 face-up Spell; its controller takes 500 damage during each of your Standby Phases.
  - New text: “Select 1 face-up Spell Card on the field. Its controller takes 500 damage during each of your Standby Phases.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=NOT_V1_CONTROLLER_OF_SELECTED_SPELL, amount=-500)` — missing: Targeting a face-up Spell on either side at activation, remembering it, and applying LP loss to that Spell's controller (who is dynamic). v1 has no stored target.
  - Dropped: Destroy this card when the selected Spell leaves the field
  - Why: The standby damage is the effect. The self-destroy when the target leaves is a rider that needs a leave-field link to another card.
  - Notes: Without the self-destroy clause, the Mask stays on the field after its target leaves. The current ON_STANDBY checks that the target is still a Spell (mask_of_dispel.c:125, turn_effect_hooks.c:447). Cancelling the target choice destroys the card today (mask_of_dispel.c:164).

### 1066 — Mask of the Accursed

`MASK_OF_THE_ACCURSED` · Equip Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Equips this Spell to 1 monster (the target chosen on activation) and registers it as a dynamic equip. — *Target must be a monster zone (Duel_IsMonsterZoneTarget).*
  2. [Continuous (rule)] The equipped monster cannot declare an attack while this Mask is face-up and not negated by Imperial Order. — *Checked per attack declaration against the Mask linked to that monster.*
  3. [Turn start] At the Standby Phase of the Mask controller's turn, the controller of the equipped monster takes 500 damage (only while the Mask is face-up, not negated, and still linked to a monster). — *Mask controller must be the turn player. Not Imperial Order-negated.*
  - Note: Implemented as a skeleton entry (ACTIVATE, ON_STANDBY).
- **Differs from print:**
  - Printed 'once per turn' is not a flag. The damage is applied once per standby of the Mask controller, which is naturally once per turn; no separate limit exists.
- **Suggestion:** During your Standby Phase: inflict 500 damage to the controller of the equipped monster.
  - New text: “During your Standby Phase: Inflict 500 damage to the controller of the equipped monster.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=NOT_V1_CONTROLLER_OF_EQUIPPED_MONSTER, amount=-500)` — missing: Equip Spells are not in v1, and the damage target (controller of the equipped monster) is dynamic.
  - Dropped: The equipped monster cannot attack (static restriction; v1 has CANNOT_ATTACK only for the card itself)
  - Why: The standby damage is the punisher the card is known for. The cannot-attack clause is the other printed effect and would need equip support to apply to the equipped monster.
  - Notes: If the designer prefers the restriction, it maps to a RULE CANNOT_ATTACK flag once equip exists. The printed 'once per turn' is implied by the once-per-Standby timing.

### 1067 — Mazera DeVille

`MAZERA_DEVILLE` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Cannot be Normal Summoned or Set (CardRequiresSpecialSummonOnly, code_8043EF4_hooks.c:413). Special Summoned from hand by Tributing 1 face-up Warrior of Zera you control, only while Pandemonium is face-up on the field (either side), with a free monster zone and no Archlord Kristya lock (CanSpecialSummonMazeraDevilleFromHand, mazera_deville.c:135; TrySpecialSummonMazeraDevilleFromHand, mazera_deville.c:157; hand click at code_8043EF4_hooks.c:897). Zera is sent to the GY.
- **In-game now (2):**
  1. [On summon] When Mazera is Special Summoned (any special-summon mode) while Pandemonium is on the field, the opponent of the summoning player discards 3 random cards (or their whole hand if fewer). — *Pandemonium is checked on either side, face-up or face-down (PandemoniumOnField, mazera_deville.c:23-25). Opponent must have at least 1 card in hand.*
  2. [Effect menu] (Not in the printed text.) Discards 1 random card from the opponent's hand, then mills the top 3 cards of your Deck. — *Mazera must be face-up on your field (CanActivateMAZERA_DEVILLE, mazera_deville.c:88). Opponent must have a card in hand. The code calls CanUseMonsterEffect, but see not_implemented.*
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - Printed 'if Pandemonium is on your side' is not checked: the code accepts Pandemonium on either side, and face-down copies count too (Duel_IsBackrowCardOnField with requireFaceUp FALSE; Duel_FindBackrowCardOnField searches both sides, duel_helpers.c:2460-2473).
  - The ignition effect (discard 1 + mill 3) is not in the printed text.
  - The ignition is documented as OPT (mazera_deville.c:99-100) and gated by CanUseMonsterEffect, but the generated usage table gives this card EFFECT_USAGE_NONE (src_custom/generated/card_data_hooks.c:2236, index 0x42B), so the once-per-turn limit is not enforced.
  - Monster Gate can Special Summon this card from the deck (it passes the Normal/Effect colour test); whether Duel_SpecialSummonMonsterId enforces the 'Special Summon only by tributing Zera' rule was not verified. Possible bypass.
- **Suggestion:** When this card is Special Summoned while Pandemonium is on your side of the field: your opponent discards 3 random cards.
  - New text: “If Pandemonium is on your side of the field when you Special Summon this card, your opponent discards 3 random cards.”
  - Skeleton: **ON_SUMMON** → `NOT_V1_CONDITION(condition=Pandemonium is on your side of the field)` → `DISCARD(who=OPP, count=3)` — missing: No condition support for 'Pandemonium is on your side'. Current code accepts Pandemonium on either side, and face-down copies count (duel_helpers.c:2460-2473).
  - Dropped: Ignition: discard 1 random card from the opponent's hand, then mill 3 from your Deck (not printed)
  - Why: The summon-trigger discard is the printed effect. The ignition is not on the card and should be removed.
  - Notes: The summon procedure (Special Summon only by tributing a face-up Zera while Pandemonium is out) is kept but is complicated. Research: Monster Gate may bypass it (monster_gate.c:35-42 colour test), which was not verified. OPT of the ignition is not enforced today.

### 1068 — Metamorphosis

`METAMORPHOSIS` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Tributes 1 monster you control (you pick; AI picks the lowest-ATK one), then Special Summons 1 Fusion Monster of the same Level from your Extra Deck (you pick if several; AI picks the highest ATK), removing it from the Extra Deck. The card goes to the GY before the summon. — *Needs a monster you control and at least one Fusion of that Level in the active deck's Extra Deck (Extra Deck mode must be on). Cost: the tributed monster.*
- **Differs from print:**
  - Cancelling the tribute choice destroys the card with no effect (CancelMetamorphosisTargeting, metamorphosis.c:224).
  - Unlike Magical Scientist, no Duel_BlocksExtraDeckSpecialSummon check is made before the summon (metamorphosis.c:219-220); whether that matters was not verified.
- **Suggestion:** Tribute 1 monster; Special Summon 1 Fusion Monster from your Extra Deck with the same Level as the tributed monster.
  - New text: “Tribute 1 monster. Special Summon 1 Fusion Monster from your Extra Deck with the same Level as the Tributed monster.”
  - Skeleton: **ACTIVATE** → `NOT_V1_TRIBUTE_COST(who=SELF, zone=MONSTERS, count=1, pick=True)` → `SPECIAL_SUMMON(from=NOT_V1_EXTRA_DECK, count=1, pick=True, {card_kind=MONSTER, NOT_V1_fusion_only, level_min=TRIBUTED_LEVEL, level_max=TRIBUTED_LEVEL})` — missing: Tribute as a cost; Extra Deck as a summon source; Fusion-only filter; Level must equal the tributed monster's Level (filters only take fixed numbers).
  - Why: Single printed effect that works today; tribute-then-Fusion is the card.
  - Notes: Cancelling the tribute destroys the card (metamorphosis.c:224). Not checked in research: Duel_BlocksExtraDeckSpecialSummon (Magical Scientist does check it, metamorphosis.c:219-220 does not).

### 1069 — Mirage of Nightmare

`MIRAGE_OF_NIGHTMARE` · Continuous Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Sets the card face-up as a continuous Spell and resets its saved draw count and used flag. — *None.*
  2. [Turn start] At the opponent's Standby Phase, the Mirage controller draws until they have 4 cards in hand, and saves how many they drew. *(once per turn)* — *Mirage must be face-up and locked. Does nothing if hand is already 4+. The 'used' flag (effectUsedThisTurn) is set only when at least 1 card was drawn.*
  3. [Turn start] At the Mirage controller's own Standby Phase, if a draw was saved, randomly discards that many cards (or the whole hand if fewer), then clears the saved count. — *Only runs when a saved draw count exists.*
  - Note: Implemented as a skeleton entry (ON_END_PHASE).
- **Differs from print:**
  - Probable bug: the once-per-turn flag (effectUsedThisTurn, set at mirage_of_nightmare.c:45, checked at :25) is cleared only when the card is re-activated (:101). I found no per-turn reset for it. As written, after the first successful opponent-Standby draw this Mirage does not draw again (until re-set). Printed text says once per turn, every turn.
- **Suggestion:** Once per turn, during the opponent's Standby Phase: draw cards until you have 4 cards in your hand.
  - New text: “Once per turn, during your opponent's Standby Phase: Draw cards until you have 4 cards in your hand.”
  - Skeleton: **NOT_V1_ON_OPP_STANDBY** → `DRAW(who=SELF, count=NOT_V1_UNTIL_HAND_SIZE_4)` — missing: ON_STANDBY only fires at the start of your own turn; the opponent's Standby needs a new trigger. Draw-until-hand-size is not a count value in v1.
  - Dropped: On your next Standby Phase: randomly discard the same number of cards you drew (or the whole hand)
  - Why: The draw to 4 on the opponent's Standby is the main effect. The delayed discard is a second, time-shifted effect that v1 cannot schedule.
  - Notes: Research: probable bug. effectUsedThisTurn is set on each draw (mirage_of_nightmare.c:45) and checked (:25), and I found no per-turn reset. The dropped discard needs a delayed-effect mechanism, so it is not a spin-off candidate.

### 1070 — Molten Zombie

`MOLTEN_ZOMBIE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] Whenever Molten Zombie is placed on the field by any summon (Normal, Special, from hand or deck, not only from the GY), its controller draws 1 card. Once per turn. *(once per turn)* — *Once-per-turn is an EffectOpt flag, cleared at every turn boundary (effect_events.c:341-345). Not gated on being summoned from the GY.*
- **Differs from print:**
  - DIFFERS: printed trigger is 'Special Summoned from the Graveyard'. The code triggers on any placement ('any placement stand-in', molten_zombie.c:28 and :42), so a card summoned from hand or deck also draws.
  - The effect menu has no entry: CanActivateMOLTEN_ZOMBIE always returns FALSE (molten_zombie.c:37-44).
- **Suggestion:** When this card is Special Summoned from the Graveyard: draw 1 card.
  - New text: “When this card is Special Summoned from the Graveyard: Draw 1 card.”
  - Skeleton: **ON_SUMMON** → `NOT_V1_CONDITION(condition=this card was Special Summoned from the Graveyard)` → `DRAW(who=SELF, count=1)` — missing: ON_SUMMON has no 'from the Graveyard' condition. Without it the effect fires on any summon, which is what the current code does.
  - Why: Single printed effect that works today; the draw is the card.
  - Notes: Differs from print today: the code draws on any placement (molten_zombie.c:28, :42; on_summon_hooks.c:86) and is once per turn (effect_events.c:341). The printed text has no once-per-turn clause. Fixing the GY condition is a behaviour change to make on purpose.

### 1071 — Monster Gate

`MONSTER_GATE` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Tributes 1 monster you control (you pick; AI picks the lowest-ATK one). Then excavates from the top of your Deck: each non-matching card goes to the GY until the first Normal- or Effect-colour monster, which is Special Summoned. If none is found, all excavated cards go to the GY and nothing is summoned. The card itself goes to the GY. — *Needs a monster you control to tribute and at least 1 undrawn card in the Deck. Blocked by Archlord Kristya's Special Summon lock. Cost: the tributed monster.*
- **Differs from print:**
  - 'Normal Summonable/Set' is approximated by card colour NORMAL or EFFECT (IsNormalSummonableMonster, monster_gate.c:35-42). Effect monsters that cannot be Normal Summoned (e.g. Mazera DeVille) and Tuners qualify, so they would be Special Summoned.
  - Cancelling the tribute choice destroys the card with no effect (CancelTributeTargeting, monster_gate.c:153).
  - Whether Duel_SpecialSummonMonsterId enforces the Mazera Special-Summon-only rule was not verified on this path.
- **Suggestion:** Tribute 1 monster; excavate from your Deck until a monster that can be Normal Summoned/Set; Special Summon it and send the rest to the GY.
  - New text: “Tribute 1 monster. Excavate from your Deck until a monster that can be Normal Summoned/Set; Special Summon it, send the rest to the GY.”
  - Skeleton: **ACTIVATE** → `NOT_V1_TRIBUTE_COST(who=SELF, zone=MONSTERS, count=1, pick=True)` → `NOT_V1_EXCAVATE_UNTIL(who=SELF, rest_to=GRAVEYARD, {card_kind=MONSTER, NOT_V1_normal_summonable})` → `SPECIAL_SUMMON(from=NOT_V1_EXCAVATED, count=1)` — missing: Tribute as a cost. Excavate-until-match (MILL only takes a fixed count). 'Normal Summonable/Set' filter (code approximates it with the NORMAL or EFFECT colour, monster_gate.c:35-42).
  - Why: Single printed effect that works today; the excavate-and-summon is the card.
  - Notes: The colour approximation lets Effect monsters that cannot be Normal Summoned (for example Mazera DeVille) and Tuners qualify. Cancelling the tribute destroys the card (monster_gate.c:153).

### 1072 — Monster Recovery

`MONSTER_RECOVERY` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] You pick 1 monster you control (AI picks the lowest ATK). If it is still on the field, it and every card in your hand are put on top of your Deck (the monster first, then the hand cards), the Deck is shuffled, and you draw as many cards as hand cards were returned (the monster is not counted). — *Cannot activate while any card in your hand is owned by the opponent (willChangeSides flag). Needs at least 1 monster you control that is owned by you and targetable.*
- **Suggestion:** Target 1 monster you own and control; if it is still on the field, shuffle it and your entire hand into the Deck, then draw that many cards.
  - New text: “If 1 monster you control is still on the field, shuffle it and your entire hand into the Deck, then draw that many cards.”
  - Skeleton: **ACTIVATE** → `NOT_V1_SHUFFLE_TO_DECK(who=SELF, zone=MONSTERS, count=1, pick=True)` → `NOT_V1_SHUFFLE_TO_DECK(who=SELF, zone=HAND, count=ALL)` → `DRAW(who=SELF, count=NOT_V1_SAME_AS_HAND_SHUFFLED)` — missing: Shuffle-into-Deck action (v1 has RETURN_TO_HAND only). Draw count equal to the number of cards the previous step shuffled. Owner check on the target and the 'cannot activate while an opponent-owned card is in hand' condition.
  - Why: Single printed effect that works today; the reset-and-draw is the card.
  - Notes: Research: the card works (monster_recovery.c:209). If the target has left the field, nothing else happens, which matches the print.

### 1073 — Morale Boost

`MORALE_BOOST` · Continuous Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Sets the card face-up as a continuous Spell (no target). — *None.*
  2. [Other] Whenever ANY Equip Spell is equipped (by either player), each face-up Morale Boost on the field gives +1000 LP to its own controller. — *Fires from the dynamic-equip link creation for any equip (dynamic_equip.c:263).*
  3. [Other] Whenever an Equip Spell leaves the field, each face-up Morale Boost on the field makes its own controller take 1000 damage. — *Fires from both dynamic-equip removal paths (dynamic_equip.c:139 and :559).*
  - Note: Not converted in the implementation pass: one-off mechanic: an equip event with the equip context, and LP to the Equip Spell's controller; current C behaviour kept (partly works: LP goes to each Morale Boost's controller, not to the equipper).
- **Differs from print:**
  - DIFFERS: printed text gives the LP to the controller of the Equip Spell. The code gives it to the controller of each Morale Boost, because the hook takes no equip information (MoraleBoost_OnEquipSpellEquipped(void), morale_boost.c:37). An opponent equipping an Equip Spell therefore gives YOU +1000 if you control a Morale Boost.
  - DIFFERS (same cause): the 1000 damage goes to the Morale Boost controller whenever any Equip Spell leaves the field, not to the controller of that Equip Spell.
  - Only Equip Spells that go through the dynamic-equip system fire these hooks.
- **Suggestion:** Each time a player equips an Equip Spell: its controller gains 1000 LP.
  - New text: “Each time a player equips an Equip Spell Card, increase the Life Points of the controller of that Equip Spell Card by 1000.”
  - Skeleton: **NOT_V1_ON_ANY_EQUIP** → `CHANGE_LP(who=NOT_V1_CONTROLLER_OF_THAT_EQUIP_SPELL, amount=1000)` — missing: No equip trigger in v1 (equip Spells are not supported), and the trigger carries no equip context.
  - Dropped: Each time an Equip Spell leaves the field, its controller takes 1000 damage
  - Why: The LP gain on equip is the card's named effect. The removal damage is a second effect of the same card.
  - Notes: Differs from print today: the LP goes to the controller of each Morale Boost, not the controller of the Equip Spell (morale_boost.c:37, no equip info). Dynamic-equip hooks fire only for Equip Spells that go through that system.

### 1074 — Mystik Wok

`MYSTIK_WOK` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Tributes 1 monster you control (you pick; AI picks the one with the highest ATK-or-DEF). You then choose ATK (A button) or DEF (B button) and gain that many LP, using the monster's final stats read before the tribute (AI takes the larger). The card goes to the GY. — *Needs at least 1 monster you control. Cost: the tributed monster.*
- **Differs from print:**
  - The ATK/DEF choice is made with buttons (A = ATK, B = DEF; PlayerChoosesAtk, mystik_wok.c:91-112). The printed text does not mention the input.
  - Cancelling the tribute choice destroys the card with no effect (CancelMystikWokTargeting, mystik_wok.c:151).
  - If the chosen stat is 0, no LP is gained (mystik_wok.c:143).
- **Suggestion:** Tribute 1 monster; gain LP equal to its ATK.
  - New text: “Tribute 1 monster. Gain Life Points equal to its ATK.”
  - Skeleton: **ACTIVATE** → `NOT_V1_TRIBUTE_COST(who=SELF, zone=MONSTERS, count=1, pick=True)` → `CHANGE_LP(who=SELF, amount=NOT_V1_TRIBUTED_ATK)` — missing: Tribute as a cost. LP amount equal to the tributed monster's ATK (CHANGE_LP takes a fixed amount).
  - Dropped: Gain LP equal to the monster's DEF instead (choose-one menu: only the best option is kept)
  - Why: The printed text is a choose-one menu, which counts as two effects; ATK is kept as the stat that most monsters' LP value comes from. The designer can swap it to DEF.
  - Notes: The ATK/DEF input (A and B buttons, mystik_wok.c:91-112) goes away with the DEF option. If the tributed stat is 0, no LP is gained (mystik_wok.c:143).

### 1075 — Necrovalley

`NECROVALLEY` · Field Spell · **Split (4 → 1)**

- **In-game now (4):**
  1. [Activate] On activation it destroys any other Field Spell on either board, reverts a terrain field to Arena, then sets itself face-up as a continuing Field Spell. The replacement is not in the printed text; it follows the usual one-Field-Spell rule.
  2. [Continuous (stats)] While it is face-up on the field, every Gravekeeper monster on the field (either side; name contains 'Gravekeeper') gets +500 ATK and +500 DEF in the stat calculation.
  3. [Continuous (rule)] Cards in the Graveyard cannot be banished. Duel_BanishGraveyardAtFixed returns CARD_NONE while Necrovalley is face-up.
  4. [Continuous (rule)] Special Summons from the Graveyard are blocked (Duel_SpecialSummonFromGrave returns DUEL_ACTION_BLOCKED). This is the only graveyard-move check, and it blocks rather than negates.
  - Note: Implemented as a skeleton entry (PERMANENT).
- **Differs from print:**
  - No negation of Type/Attribute changes in the Graveyard: no code exists for that clause.
  - The 'negate any card effect that would move a card in the Graveyard' clause is only partly covered. Only the Special Summon-from-GY helper and the banish helper check Necrovalley. Other graveyard removals call GraveyardExpand_RemoveAtFixed directly (for example spell_effects/o_oversoul.c:149, spell_effects/surface.c:164, spell_effects/ancient_gear_workshop.c:187), which do not check it.
  - Negate is implemented as block: the action returns BLOCKED with no response window, chain link or trigger.
  - Gravekeeper match is a substring test ('Gravekeeper' in the name), so any monster whose name contains that text gets the bonus.
- **Suggestion:** While face-up on the field, all Gravekeeper monsters on the field gain 500 ATK and DEF.
  - New text: “While this card is face-up on the field: All Gravekeeper monsters on the field gain 500 ATK and DEF.”
  - Skeleton: **PERMANENT** → `STAGE(who=BOTH, stages=1, target=ALL, {card_kind=MONSTER, name_contains=Gravekeeper, face_up_only})` — v1
  - Dropped: Cards in the Graveyard cannot be banished (CONTINUOUS_RULE, necrovalley.c:39-42; no GY rule in v1); Negate any card effect that moves a card in the Graveyard, including the Special Summon-from-GY block (partly coded as a block, not expressible); Negate any card effect that changes Types or Attributes in the Graveyard (never implemented); Field-spell replacement on activation (engine rule, not printed)
  - Spin-off: The 'cannot be banished from the GY' lock could go to a new Gravekeeper card; needs a GY-rule flag that is not in v1.
  - Why: The Gravekeeper stat boost is the printed headline and is a plain PERMANENT stage aura: +500 ATK and DEF is exactly one stage.
  - Notes: The printed text has no controller limit, so who is BOTH. Current code matches on the 'Gravekeeper' substring, which name_contains reproduces. One stage is +500 ATK and +500 DEF, the same as printed.

### 1076 — Needle Wall

`NEEDLE_WALL` · Continuous Trap · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Turn start] When the opponent's turn starts, a face-down Needle Wall in its controller's backrow is flipped, shows its text, and is sent to the GY. It then rolls a d6 (6 re-rolls, up to 8 rolls total): result 1-5 destroys the monster in the matching column of the turn player's (opponent's) Monster Zone (column = 5 - roll, so 1 is column 4 and 5 is column 0). Result 6 after 8 rolls does nothing. — *Needs the trap face-down in the controller's backrow at the start of the opponent's turn (TryActivateNEEDLE_WALLOnOpponentTurnStart). Not limited to once per turn by any flag; it is a one-shot because of the trap preamble.*
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START, TRAP_ON_MY_STANDBY).
- **Differs from print:**
  - DIFFERS: printed text says it works during YOUR Standby Phase. The code fires at the start of the OPPONENT's turn, and the card is sent to the GY right after the flip (Duel_ActivateContinuousTrapPreamble calls Duel_DestroyZone, duel_helpers.c:3471-3485). It therefore never stays on the field for a later standby.
  - Latent bug (not reachable in practice): TryApplyNeedleWallStandby (needle_wall.c:43) would roll for a face-up Needle Wall at its controller's standby, but NeedleWallRollDestroy picks the row from WhoseTurn() (needle_wall.c:12), i.e. the controller's OWN monster row. Because the card is always sent to the GY on flip, this path does not run.
  - Column mapping 'counting from your right' is coded as col = 5 - roll (needle_wall.c:22); whether that matches the right-to-left numbering was not verified.
- **Suggestion:** During your Standby Phase: destroy 1 face-up monster your opponent controls.
  - New text: “During your Standby Phase: Destroy 1 face-up monster your opponent controls.”
  - Skeleton: **ON_STANDBY** → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=False, {face_up_only})` — v1
  - Dropped: The d6 roll that picks the destroyed monster's column (dice are not in v1)
  - Why: Destroying a monster is the identity of the card. The current effect never runs as printed because the preamble sends the trap to the GY on flip, so there is no working effect to keep.
  - Notes: Research: Duel_ActivateContinuousTrapPreamble sends this card to the GY on flip (duel_helpers.c:3471-3485), so the new version must not use that preamble for a continuous trap that stays on the field. pick false takes the highest-ATK monster, which is not random as the print is. The current code fires on the opponent's turn (continuous_trap_turn_start.c:88), not the printed Standby.

### 1077 — Ojama King

`OJAMA_KING` · Fusion Monster · **One effect today — swap suggested**

- **Summon procedure:** Fusion Summon: Ojama Green + Ojama Yellow + Ojama Black (per the printed text). The recipe table was not located in the C source I read.
- **In-game now (1):**
  1. [Effect menu] Locks up to 3 of your opponent's empty Monster Zones. The code picks them automatically (the first 3 empty zones by column); you do not select them. Each locked zone gets isLocked = TRUE, and the King records a bitmask of them. — *Ojama King must be face-up on your field. Needs at least one empty opponent Monster Zone at activation. The code calls CanUseMonsterEffect, but see not_implemented.*
  - Note: Not converted in the implementation pass: missing building block ZONE_LOCK (up to 3 opponent Monster Zones locked, the same op as Ground Collapse); current C behaviour kept (status not recorded in the notes; C in src_custom/activated_effects/ojama_king.c).
- **Differs from print:**
  - No player selection: printed text says 'select up to 3'. The code locks the first up to 3 EMPTY opponent zones (ojama_king.c:58-66).
  - Locked zones are still accepted by the summon zone finder: FirstEmptyZoneInRow__Replacement (duel_util_hooks.c:429-441) ignores isLocked. The code's own comment says so (ojama_king.c:54-56). Some other validators do check isLocked (duel_util_hooks.c:245-250).
  - The bitmask written to king->unk4 (ojama_king.c:64) is not read anywhere I found, and no unlock happens when Ojama King leaves the field.
  - Once-per-turn is not enforced: the usage table gives this card EFFECT_USAGE_NONE (src_custom/generated/card_data_hooks.c:2246, index 0x435).
- **Suggestion:** Select up to 3 of your opponent's Monster Zones; the selected zones cannot be used.
  - New text: “Select up to 3 of your opponent's Monster Zones. The selected zones cannot be used.”
  - Skeleton: **ON_SUMMON** → `NOT_V1_LOCK_ZONES(who=OPP, zone=MONSTERS, count=3, pick=True)` — missing: No zone-lock action in v1, and no lock that persists while this card is face-up.
  - Why: The zone lock is the printed effect. The current lock is weak (see notes), so it is treated as not working and rebuilt.
  - Notes: Research: the code locks the first 3 empty opponent zones with no selection (ojama_king.c:58-66), and FirstEmptyZoneInRow ignores isLocked (duel_util_hooks.c:429-441), so the lock may not stop summons. Verify in game. The printed text has no timing: ON_SUMMON is my choice, the current code uses IGNITION (monster_effect_hooks.c:2093). The Fusion recipe table was not located in the research.

### 1078 — Painful Choice

`PAINFUL_CHOICE` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] The activating duelist picks 5 cards from the undrawn part of their Deck, one at a time (player via deck menu; AI takes the top-most each time). Each picked card is removed and the Deck is reshuffled. The other duelist then picks 1 of the 5 (see not_implemented). The chosen card goes to hand; the other 4 go to the GY. — *Needs at least 5 undrawn cards in your Deck and an empty hand slot. The card goes to the GY afterwards.*
- **Differs from print:**
  - When the player activates, the AI's 'opponent selects 1' is not a choice: OpponentPickAmongRevealed returns index 0 (painful_choice.c:217-218), so the AI always keeps the first card picked.
  - When the AI activates, the player gets a menu to pick 1 of the 5 (painful_choice.c:207-234).
  - The Deck is reshuffled after each pick (TakeDeckCardAtIndex calls Duel_ShuffleDeckFromDrawn, painful_choice.c:148). The printed text does not mention this.
  - If the hand is full when the chosen card is added, the card is silently lost (AddCardIdToHand returns, painful_choice.c:240-242).
- **Suggestion:** Select 5 cards from your Deck; your opponent picks 1 to add to your hand; the other 4 go to the GY.
  - New text: “Select 5 cards from your Deck. Your opponent picks 1 to add to your hand; discard the other 4 to the Graveyard.”
  - Skeleton: **ACTIVATE** → `NOT_V1_DECK_SELECT(who=SELF, count=5, pick=True)` → `NOT_V1_OPP_PICK_FROM_REVEALED(who=OPP, count=1)` → `NOT_V1_ADD_SELECTED_TO_HAND(who=SELF, count=1)` → `NOT_V1_SEND_REST_TO_GY(count=4)` — missing: A pick-N-from-Deck menu (v1 SEARCH takes the first match). The opponent's choice from the revealed set. The Deck reshuffle after each pick is not in print.
  - Why: Single printed effect; the 5-pick and opponent-pick are the card.
  - Notes: Research: when the AI activates, the opponent pick is always index 0 (painful_choice.c:217-218). If the hand is full, the card is lost (:240-242). The Deck is reshuffled after each pick (:148).

### 1079 — Pandemonium

`PANDEMONIUM` · Continuous Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] On activation, destroys every other Field-type Spell on the board (both sides, including the vanilla terrain Spells), resets the field to Arena, and sets Pandemonium face-up as a continuous Spell. — *None beyond activation.*
  2. [When destroyed] When an Archfiend-named monster (name contains 'Archfiend') with Level 2 or higher is destroyed by an effect and sent to the GY, its controller automatically adds to hand the first Archfiend-named card in their Deck with a lower Level than it (deck order; no prompt), then shuffles the Deck. — *Pandemonium must be face-up on the field (either side). The controller needs a free hand zone. Battle destruction does not trigger it (the battle path emits ON_BATTLE_DESTROY only, battle_damage_hooks.c:548 and :570).*
- **Differs from print:**
  - NOT IMPLEMENTED: the standby LP waiver for Archfiend monsters. Pandemonium_ShouldSkipArchfiendMaintenance (pandemonium.c:106) has no callers anywhere in the repo, and no standby LP-cost code for Archfiend monsters was found.
  - Printed 'Archfiend monster' is matched by NAME substring ('Archfiend' in the card name, pandemonium.c:113 and :124), not by Archfiend type. Non-monster cards with the word in their name also match the ON_DESTROY condition.
  - The search is automatic. The printed text says 'can add', but no optional prompt exists.
  - Tributed monsters also go through Duel_DestroyZone, so a tribute may count as 'destroyed'. Printed text says 'destroyed ... except by battle'.
  - …and 1 more (see research data).
- **Suggestion:** When your Archfiend monster is destroyed (not by battle): add 1 lower-Level Archfiend from your Deck to your hand.
  - New text: “When your Archfiend monster is destroyed (not by battle): add 1 lower-Level Archfiend from your Deck to your hand.”
  - Skeleton: **NOT_V1_ON_OTHER_CARD_DESTROYED** → `SEARCH(count=1, {card_kind=MONSTER, name_contains=Archfiend, NOT_V1_level_below_destroyed_card})` — missing: The trigger fires on another card being destroyed, but ON_DESTROYED is for this card only. The filter needs 'Level lower than the destroyed card' (v1 filters use fixed numbers).
  - Dropped: Standby LP waiver for Archfiend monsters (not implemented; Pandemonium_ShouldSkipArchfiendMaintenance has no callers); Destroying every other Field Spell on activation (not printed)
  - Spin-off: An Archfiend Standby LP waiver as its own card would need a standby LP-cost rule, which v1 does not have.
  - Why: The Archfiend search is the working effect that other cards (like Mazera DeVille) interact with. The LP waiver was never wired, and the field-spell wipe is not printed.
  - Notes: Research: the match is by name substring ('Archfiend' in the name, pandemonium.c:113, :124), not by type. Non-monster cards with the word in their name also match in the current code. Tributed monsters count as destroyed (Duel_DestroyZone), which the print does not say.

### 1080 — Protector of the Sanctuary

`PROTECTOR_OF_THE_SANCTUARY` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While this monster is face-up in your monster row, the opponent (on their own turn) cannot draw, except their normal Draw Phase draw. A blocked draw is silently skipped (Duel_DrawCards returns OK without drawing). — *Face-up Protector required (InactiveSideHasFaceUpProtector checks isFaceUp). A face-down Protector does not block.*
- **Differs from print:**
  - Only Duel_DrawCards is hooked (duel_helpers.c:698). Other draw routines (e.g. Duel_DrawCardsUntilHandSize, used by Mirage of Nightmare) were not checked for the same block.
  - No effect menu entry: CanActivatePROTECTOR_OF_THE_SANCTUARY always returns FALSE (protector_of_the_sanctuary.c:34-41).
- **Suggestion:** Your opponent cannot draw cards except during Draw Phases.
  - New text: “Your opponent cannot draw cards except during Draw Phases.”
  - Skeleton: **RULE** flags: `NOT_V1_OPP_CANNOT_DRAW_EXCEPT_DRAW_PHASE` — missing: No rule flag for 'opponent cannot draw' (the v1 flag list covers only this card's own destruction, targeting, attack and movement). Also The RULE trigger now exists (effect-data-system.md#rule-flags).
  - Why: Single printed effect that works today while face-up.
  - Notes: Research: only Duel_DrawCards is blocked (duel_helpers.c:698). Duel_DrawCardsUntilHandSize (used by Mirage of Nightmare) was not checked for the same block. Face-down copies do not block.

### 1081 — Raigeki Break

`RAIGEKI_BREAK` · Normal Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - No in-game path reaches the bespoke function: EffectRAIGEKI_BREAK (raigeki_break.c [removed]) is absent from src_custom/generated/spell_effect_dispatch_cases.inc and every other dispatch, and has no caller in src/, src_custom/ or include/. trap_effect_hooks.c:440-441 reads 'TODO: wire RAIGEKI_BREAK in trap dispatcher'. The card's trapEffect is 0 (TRAP_NONE), so IsTrapTriggered never selects it. Expected in-game result: no effect (not verified by playing).
  - If the function were reached: discard 1 card from the trap controller's hand (the player picks when the player is the turn duelist, raigeki_break.c:97, otherwise random, :99), then pick any card in fixed rows 0-3 (own trap included, not excluded, IsRaigekiBreakFieldTarget at :32), destroy it with the graveyard owner hard-coded to DUEL_PLAYER (raigeki_break.c:75), and destroy the trap (:79).
  - If reached, cancelling the target pick leaves the trap on the field after the discard (CancelRaigekiBreakTargeting, raigeki_break.c:43).
  - If reached, the discard choice is made by the opposing side when the AI controls the trap (the player picks from the AI's hand, raigeki_break.c:97), which looks inverted from the card's rules. Dead code, so low priority.
- **Suggestion:** Discard 1 card, then destroy 1 card on the field.
  - New text: “Discard 1 card, then target 1 card on the field; destroy it.”
  - Skeleton: **ACTIVATE** → `NOT_V1_DISCARD_COST(who=SELF, count=1, pick=True)` → `DESTROY(who=BOTH, zone=FIELD, count=1, pick=True)` — missing: Discard as a cost (v1 costs are LP only), and the player's own choice of discard (v1 DISCARD is random).
  - Why: Single printed effect; the destroy-one-card is the identity. The effect is dead code today (no dispatch), so there is no working effect to keep.
  - Notes: Research: EffectRAIGEKI_BREAK (raigeki_break.c [removed]) has no dispatch; trap_effect_hooks.c:440-441 says TODO. Card kind is Normal Trap.

### 1082 — Red Gadget

`RED_GADGET` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - No code implements Red Gadget's own effect. Its only reference, green_gadget.c:31-45 (DeckHasRedGadget), is the search performed by Green Gadget (TryGreenGadgetOnMonsterPlacement, green_gadget.c:63-96), not by Red Gadget.
  - The target of Red Gadget's effect, Yellow Gadget, is a removed stub (YELLOW_GADGET = 0xE000+497, custom_card_removed_stubs.h:503) absent from the keep list, so there is no card to add even if the effect were wired.
  - Green Gadget, which searches Red Gadget, is also a removed stub (GREEN_GADGET = 0xE000+373, custom_card_removed_stubs.h:379), so the code that adds Red Gadget never runs in the default build.
- **Suggestion:** When this card is Normal or Special Summoned: add 1 Yellow Gadget from your Deck to your hand.
  - New text: “When this card is Normal or Special Summoned: You can add 1 Yellow Gadget from your Deck to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {card_id=YELLOW_GADGET})` — v1
  - Why: The only printed effect is the Yellow Gadget search, which is the archetype link.
  - Notes: Blocked in the default build: YELLOW_GADGET is a removed stub (custom_card_removed_stubs.h:503) and not in the keep list, so the search has no target. The designer must restore Yellow Gadget (and add it to the keep list) or retarget the search. The only other Gadget path, Green Gadget's search, is a removed stub too (GREEN_GADGET, custom_card_removed_stubs.h:379).

### 1083 — Rope of Life

`ROPE_OF_LIFE` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - No logic found: source_refs is empty and no src_custom/src/include file references ROPE_OF_LIFE (0x043B, include/constants/card_ids.h:1087) beyond the generated text tables.
  - The whole printed effect is absent: the hand-discard cost, the battle-destroyed monster target, the Special Summon and the +800 ATK.
- **Suggestion:** Trap: Special Summon 1 monster from your Graveyard (simplified revival from the printed effect).
  - New text: “When this card is activated: Special Summon 1 monster from your Graveyard.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_kind=MONSTER})` — v1
  - Dropped: Trigger: monster destroyed by battle and sent to your GY; Cost: discard your entire hand (min. 1); Summoned monster gains 800 ATK
  - Why: Reviving a monster from the Graveyard is the card's one payoff, and ACTIVATE plus SPECIAL_SUMMON from GRAVEYARD is buildable today.
  - Notes: No working code (manifest only). A Trap fires on its normal trap window, so the battle-destroyed timing cannot be reproduced. SPECIAL_SUMMON takes the first match (no Graveyard menu).

### 1084 — Royal Magical Library

`ROYAL_MAGICAL_LIBRARY` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] Places 1 Spell Counter on this face-up monster each time any Spell finishes resolving (both players' Spells); cap 3. — *Only while this card is face-up in a monster zone; the counter is added when the spell-resolve depth returns to 0.*
  2. [Effect menu] Removes 3 Spell Counters from this card, then the activating player draws 1 card. — *Needs at least 3 counters (royal_magical_library.c:27); the 3 counters are removed in the activate body (royal_magical_library.c:42).*
  - Note: Implemented as a skeleton entry (ON_ANY_SPELL, IGNITION).
- **Differs from print:**
  - Player Effect-menu route fails for this ID: the activation list in monster_effect_hooks.c:2198-2325 does not contain it, so the else at :2393-2394 runs goto FAILED (SFX_FORBIDDEN). Per code reading only a direct AI call to ActivateMonsterEffect (ai.c:5692-5703) reaches the body. The ignition is effectively unreachable for the player, confidence medium.
  - CanActivateROYAL_MAGICAL_LIBRARY (royal_magical_library.c:11) is never called by any dispatcher; the only callers are declarations.
  - Once-per-turn is not enforced (EFFECT_USAGE_NONE for this ID, generated/card_data_hooks.c:2253); the 3-counter cost is the only limit.
- **Suggestion:** Remove 3 Spell Counters from this card: draw 1 card (the signature payoff of the counters).
  - New text: “Remove 3 Spell Counters from this card: Draw 1 card.”
  - Skeleton: **IGNITION** → `DRAW(who=SELF, count=1)` — missing: Spell Counter placement (no counter concept in v1; no trigger for 'each time a Spell resolves'); the 3-counter removal cost (costs other than LP).
  - Dropped: Each time a Spell Card resolves, place 1 Spell Counter on this card (max 3)
  - Why: The draw is the card's payoff, so it is the signature; counter placement is shared support also used by Skilled Dark/White Magician and Magical Marionette.
  - Notes: The draw ignition is blocked by the Effect-menu gate (monster_effect_hooks.c:2198-2394), so it does not work for the player today. Counter placement (spell_counter_on_resolve.c) does work. The counter cost is what gives the card its identity, so dropping it would change the card.

### 1085 — Scapegoat

`SCAPEGOAT` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Special Summons min(4, empty monster zones) face-up Defense Position tokens using MOON_TOKEN, locks each token, blocks Normal and Tribute Summons for the rest of the turn (Normal Set still allowed), locks monster cards in hand, then destroys Scapegoat. — *Needs Archlord Kristya not locking Special Summons and at least 1 empty monster zone; no cost. If those fail, the body returns before the Scapegoat is destroyed (it stays on the field).*
- **Differs from print:**
  - Wrong token ID: SCAPEGOAT_TOKEN_ID is MOON_TOKEN (scapegoat.c:11). MOON_TOKEN is 0xE000+766 (custom_card_removed_stubs.h:772), outside NUM_TOTAL_CARDS and absent from the keep list. PlaceMonsterFromId (duel_helpers.c:475) does no ID range check, so the expected result is no valid Sheep tokens and undefined card data (not run; inferred from code).
  - No Sheep Token exists: the printed Beast/EARTH/Level 1/0/0 tokens are not created. Even if MOON_TOKEN were valid, the manifest Moon Token is a Light Fairy Normal monster.
  - Tokens are created with lockMonster set (isLocked), but the printed 'cannot be Tributed for a Tribute Summon' is not shown to be enforced: no tribute validator checking isLocked was found in the Tribute path (not fully verified).
  - Only Normal and Tribute Summons are blocked (summoningBlocked is checked in Duel_NormalSummonFromHand, duel_helpers.c:3146). Special Summons from hand are still possible; the hand-special-summon helper temporarily unlocks and relocks the hand (duel_helpers.c:2990).
  - …and 1 more (see research data).
- **Suggestion:** Special Summon 4 Sheep Tokens in Defense Position; they cannot be Tributed; you cannot Summon other monsters this turn.
  - New text: “Special Summon 4 Sheep Tokens in Defense Position. They cannot be Tributed. You cannot Summon other monsters this turn.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=TOKEN, token=SHEEP_TOKEN, count=4, position=DEFENSE, flags=['CANNOT_TRIBUTE'])` → `SUMMON_LOCK(who=SELF, scope=TURN, monsters=OTHER)` — missing: Token creation (SPECIAL_SUMMON from TOKEN) and a Sheep token with Beast/EARTH/Level 1/0/0 do not exist. The CANNOT_TRIBUTE flag on tokens is not in v1. A turn-long summon lock has no duration argument.
  - Why: One effect: the 4 Sheep tokens. The summon lock and the tribute lock are riders on the same card, so they are kept in the text.
  - Notes: Not working today: SCAPEGOAT_TOKEN_ID is MOON_TOKEN (scapegoat.c:11), a removed stub that is not in the keep list. The tokens would not be Sheep tokens, so the designer needs a Sheep token in the keep list. Token count is min(empty zones, 4) today, printed says 4. Card subtype (Normal Spell) is unverified.

### 1086 — Share the Pain

`SHARE_THE_PAIN` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Sends 1 monster you control and 1 monster your opponent controls to the GY (Tribute with no further effect), then sends the Spell to the GY. The activating player picks your monster and the opponent's monster with the cursor. — *Needs a monster on each side (share_the_pain.c:84-87). The spell is destroyed after the tributes (share_the_pain.c:89-97, 113-124).*
- **Differs from print:**
  - The opponent does not choose: when the human activates, the activating player picks the opponent's monster (BeginOpponentTributePick, share_the_pain.c:168-173). The printed text says the opponent tributes.
  - When the AI activates, it picks the lowest-ATK monster on each side (AiPickOwnTribute/AiPickOpponentTribute, share_the_pain.c:132-158, 175-201, 219-234).
  - Tributes go through Duel_DestroyZone (share_the_pain.c:110), so destruction-prevention checks (duel_helpers.c:786-807) can stop them; a real Tribute is not stopped by those.
- **Suggestion:** When activated: destroy 1 monster you control and 1 monster your opponent controls (the tribute pair).
  - New text: “When this card is activated: Destroy 1 monster you control, and destroy 1 monster your opponent controls.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=True)` → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=False)` — v1
  - Why: The only effect; a two-step DESTROY activation fits the vocabulary.
  - Notes: Works today via share_the_pain.c. The activating player picks the opponent's monster with the cursor, and the AI picks the lowest-ATK monsters (share_the_pain.c:132-234). Tributes go through Duel_DestroyZone (share_the_pain.c:110).

### 1087 — Sixth Sense

`SIXTH_SENSE` · Normal Trap · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Activate] Rolls a 1-6 die with the game RNG. On a 2 or a 5 the trap owner draws that many cards; on any other roll the trap owner sends that many cards from the top of their Deck to the GY. Then the trap is destroyed. — *Intended as a trap response, but the trigger is unreachable (see not_implemented).*
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - Not reachable: trapEffect is 0 (TRAP_NONE), so CheckTrapActivationConditions__Hook returns FALSE (trap_effect_hooks.c:74, 346-349) and IsTrapTriggered (trap_effect_hooks.c:388) never queues it. There is no EFFECT_KIND_TRAP manifest row, and the 'TODO: wire SIXTH_SENSE' at trap_effect_hooks.c:442-443 is an empty placeholder.
  - The declared numbers are hard-coded to 2 and 5 (sixth_sense.c:37-38); the player never declares numbers.
  - The opponent does not roll; the game RNG (RandRangeU8, sixth_sense.c:42) is used, and the trap owner draws or mills.
- **Suggestion:** When activated: draw cards (the die roll is removed and the draw is simplified to a fixed amount).
  - New text: “When this card is activated: Draw 1 card.”
  - Skeleton: **ACTIVATE** → `DRAW(who=SELF, count=1)` — v1
  - Dropped: Opponent rolls a die against 2 declared numbers; Mill cards equal to the roll when no match
  - Why: The trap has no working effect today (it is never queued), and the draw is its main payoff.
  - Notes: Never queued: trapEffect is TRAP_NONE (trap_effect_hooks.c:74, 346-349); the TODO at :442-443 is an empty placeholder. Count 1 is a balance guess; the printed best case is 2 per match.

### 1088 — Skilled Dark Magician

`SKILLED_DARK_MAGICIAN` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] Places 1 Spell Counter on this face-up monster each time any Spell finishes resolving; cap 3. — *Only while face-up in a monster zone.*
  2. [Effect menu] Tributes this card (needs 3 Spell Counters) and Special Summons 1 Dark Magician, taking it from hand first, then Deck, then GY. — *Needs 3 counters (skilled_dark_magician.c:85) and a Dark Magician in hand, Deck or GY (HasDarkMagicianSource, :40-54); blocked by Archlord Kristya's lock (:88-89). Cost: 3 counters and the card itself.*
  - Note: Implemented as a skeleton entry (ON_ANY_SPELL, IGNITION).
- **Differs from print:**
  - Player Effect-menu route fails for this ID: the activation list in monster_effect_hooks.c:2198-2325 does not contain it, so the else at :2393-2394 runs goto FAILED (SFX_FORBIDDEN). Per code reading only a direct AI call to ActivateMonsterEffect (ai.c:5692-5703) reaches the body. The ignition is effectively unreachable for the player, confidence medium.
  - The Tribute is ClearZone(self) (skilled_dark_magician.c:107), which silently removes the card. It is not sent to the GY, and no GY or leave-field event fires (ClearZone, src/duel/code_803F02C.c:934-945). The printed Tribute sends it to the GY.
  - Dark Magician source order is hand, then Deck, then GY (SpecialSummonDarkMagician, :56-67) with no player choice.
- **Suggestion:** Tribute this card with 3 Spell Counters: Special Summon 1 Dark Magician (the signature summon).
  - New text: “Tribute this card with 3 Spell Counters: Special Summon 1 Dark Magician from your hand, Deck or Graveyard.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=DARK_MAGICIAN, card_kind=MONSTER})` — missing: Tribute of this card as a cost (costs other than LP); the 3 Spell Counter cost and placement (no counters in v1); SPECIAL_SUMMON takes one source zone, but the card lists hand, Deck and Graveyard.
  - Dropped: Each time a Spell Card resolves, place 1 Spell Counter on this card (max 3)
  - Why: Tribute-for-summon is the signature; counter placement is shared support with Skilled White Magician and Marionette, not a second payoff of this card.
  - Notes: The ignition is blocked by the Effect-menu gate (monster_effect_hooks.c:2198-2394). The Tribute uses ClearZone (skilled_dark_magician.c:107), so the card is removed without going to the GY, while the printed Tribute sends it there. Code source order is hand, Deck, Graveyard. card_id DARK_MAGICIAN is 0x0023 in card_ids.h:39.

### 1089 — Skilled White Magician

`SKILLED_WHITE_MAGICIAN` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] Places 1 Spell Counter on this face-up monster each time any Spell finishes resolving; cap 3. — *Only while face-up in a monster zone.*
  2. [Effect menu] Tributes this card (needs 3 Spell Counters) and Special Summons 1 Buster Blader, taking it from hand first, then Deck, then GY. — *Needs 3 counters (skilled_white_magician.c:85) and a Buster Blader in hand, Deck or GY (HasBusterBladerSource, :40-54); blocked by Archlord Kristya's lock (:88-89). Cost: 3 counters and the card itself.*
  - Note: Implemented as a skeleton entry (ON_ANY_SPELL, IGNITION).
- **Differs from print:**
  - Player Effect-menu route fails for this ID: the activation list in monster_effect_hooks.c:2198-2325 does not contain it, so the else at :2393-2394 runs goto FAILED (SFX_FORBIDDEN). Per code reading only a direct AI call to ActivateMonsterEffect (ai.c:5692-5703) reaches the body. The ignition is effectively unreachable for the player, confidence medium.
  - The Tribute is ClearZone(self) (skilled_white_magician.c:107), which removes the card without sending it to the GY (same as Skilled Dark Magician).
  - Buster Blader source order is hand, then Deck, then GY (SpecialSummonBusterBlader, :56-67) with no player choice.
- **Suggestion:** Tribute this card with 3 Spell Counters: Special Summon 1 Buster Blader (the signature summon).
  - New text: “Tribute this card with 3 Spell Counters: Special Summon 1 Buster Blader from your hand, Deck or Graveyard.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=BUSTER_BLADER, card_kind=MONSTER})` — missing: Tribute of this card as a cost (costs other than LP); the 3 Spell Counter cost and placement (no counters in v1); SPECIAL_SUMMON takes one source zone, but the card lists hand, Deck and Graveyard.
  - Dropped: Each time a Spell Card resolves, place 1 Spell Counter on this card (max 3)
  - Why: Tribute-for-summon is the signature; the counter placement is shared support with the other Skilled Magician and Marionette, not a second payoff.
  - Notes: Mirror of Skilled Dark Magician. The ignition is blocked by the Effect-menu gate (monster_effect_hooks.c:2198-2394). The Tribute uses ClearZone (skilled_white_magician.c:107). card_id BUSTER_BLADER is 0x0089 in card_ids.h:141.

### 1090 — Solemn Judgment

`SOLEMN_JUDGMENT` · Counter Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_SPELL).
- **Differs from print:**
  - The body exists but is never called: EffectSOLEMN_JUDGMENT (solemn_judgment.c [removed]) would pay half LP, destroy the origin card and destroy itself, but trap_effect_hooks.c:444-445 only has the comment 'TODO: wire SOLEMN_JUDGMENT in trap dispatcher'.
  - Not in any dispatch list: not in tools/generate_spell_effect_dispatch.py TRAP_SPELL_DISPATCH_STEMS, not in src_custom/generated/spell_effect_dispatch_cases.inc, not in src_custom/effect_system or tools/effect_scripts_manifest.json.
  - Trap window falls through to EffectTrapNone (empty body, src/duel/trap_effects.c:509-510) because the card's trapEffect value is 0 (TRAP_NONE). In-game, the trap does not negate, pay LP, or destroy anything.
  - Summon negation (the 'Summoned' clause) has no code path; only the TODO comment exists.
- **Suggestion:** When the opponent activates a Spell/Trap: pay half your LP; negate the activation and destroy that card.
  - New text: “When a Spell/Trap Card is activated: Pay half your LP; negate the activation and destroy that card.”
  - Skeleton: **ON_OPP_ACTIVATE** → `CHANGE_LP(who=SELF, amount=HALF_CURRENT_LP)` → `NEGATE()` — missing: CHANGE_LP takes a fixed amount, not half of current LP. Negating summons has no trigger in v1. ON_OPP_ACTIVATE is once per turn in the vocabulary, but Solemn Judgment is not limited. The 'if you do' gate between the payment and the negate has no condition step.
  - Dropped: Negate summons ('When a monster(s) would be Summoned'): no trigger in v1; the code has only a TODO (trap_effect_hooks.c:444-445)
  - Why: The activation negate is the part of Solemn Judgment that fits ON_OPP_ACTIVATE and NEGATE. Today the card does nothing, so the simplest working version is the activation half.
  - Notes: The card does nothing today: EffectSOLEMN_JUDGMENT (solemn_judgment.c [removed]) is never dispatched (trap_effect_hooks.c:444-445 TODO). 'Counter Trap' is inferred from the printed text. NEGATE already destroys the activated card, so no separate DESTROY step is needed.

### 1091 — Spell Absorption

`SPELL_ABSORPTION` · Spell (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - No logic found: source_refs is empty and SPELL_ABSORPTION (0x0443, include/constants/card_ids.h:1095) is not referenced in src_custom or src outside generated tables.
  - Nothing grants 500 LP per Spell activation, so the whole effect is absent.
- **Suggestion:** When activated: gain 500 LP (simplified; the 'each Spell' trigger is not in v1).
  - New text: “When this card is activated: Gain 500 LP.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=500)` — v1
  - Dropped: Repeats for every Spell activation, both players
  - Why: A single LP gain fits ACTIVATE plus CHANGE_LP; the per-Spell wording needs a trigger that v1 lacks.
  - Notes: No code (no source references SPELL_ABSORPTION). The dossier says the effect applies immediately after the Spell resolves. Keeping the per-Spell wording needs a new trigger first.

### 1092 — Sphinx Teleia

`SPHINX_TELEIA` · Effect Monster · **Needs an effect (none works today)**

- **Summon procedure:** Can be Special Summoned for 500 LP while Pyramid of Light is on the field (printed; no code found). Cannot be Special Summoned from the Graveyard (printed; not enforced, see not_implemented).
- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (ON_BATTLE_DESTROYS).
- **Differs from print:**
  - No logic found: source_refs is empty and SPHINX_TELEIA (0x0444) is not referenced in src_custom or src outside generated tables.
  - The 500 LP Pyramid of Light Special Summon is not implemented. pyramid_of_light.c and andro_sphinx.c do not mention Teleia.
  - No code blocks Special Summon from the GY for this ID (Duel_CardCannotBeSpecialSummoned, duel_helpers.c:425-441, does not list it).
  - No attack restriction for the summon turn and no battle-damage rider (half the DEF of the destroyed DEF monster) were found.
- **Suggestion:** If this card destroys a Defense Position monster by battle, inflict damage equal to half that monster's DEF.
  - New text: “If this card destroys a Defense Position monster by battle, inflict damage to your opponent equal to half that monster's DEF.”
  - Skeleton: **ON_DESTROYS_BY_BATTLE (not in v1)** → `CHANGE_LP(who=OPP, amount=-(half of destroyed monster's DEF) (not in v1))` — missing: Trigger 'when this card destroys a monster by battle' (not in v1); damage equal to half a variable DEF (CHANGE_LP takes a fixed amount).
  - Dropped: Cannot attack during the turn it is Normal or Special Summoned; Cannot be Special Summoned from the Graveyard (not enforced today)
  - Why: The DEF-based battle damage is the card's only effect and its identity, so it is kept even though it is not expressible.
  - Notes: The 500 LP Special Summon (Pyramid of Light) is a summon procedure, kept as a procedure, and has no code. The Graveyard ban is not in Duel_CardCannotBeSpecialSummoned (duel_helpers.c:425-441).

### 1093 — Staunch Defender

`STAUNCH_DEFENDER` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (TRAP_ON_ATTACK).
- **Differs from print:**
  - No logic found: source_refs is empty and STAUNCH_DEFENDER (0x0445) is not referenced in src_custom or src outside generated tables.
  - The forced-attack / only-target restriction is absent.
- **Suggestion:** When your opponent declares an attack: they may only attack 1 face-up monster you select, with all their face-up monsters, this turn.
  - New text: “When your opponent declares an attack: Select 1 face-up monster you control; this turn, they must attack only it.”
  - Skeleton: **ON_OPP_ATTACK_DECLARED (not in v1)** → `FORCE_ATTACK (not in v1)(who=OPP, zone=MONSTERS, count=ALL, target=SELF MONSTERS, face_up_only, pick true, {face_up_only})` — missing: Attack-declaration trigger for a Trap (not in v1); attack-target restriction and must-attack rule (no RULE flag for it).
  - Why: Forcing the attack onto one chosen monster is the card's whole purpose; no v1 trigger or rule covers it.
  - Notes: No code (manifest only). The text appears only in the generated description table.

### 1094 — Stray Lambs

`STRAY_LAMBS` · Spell (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - No logic found: source_refs is empty and STRAY_LAMBS (0x0446) is not referenced in src_custom or src outside generated tables.
  - No Lamb token ID exists in src_custom, so the 2 tokens are not created and the 'cannot Summon other monsters this turn' restriction is not applied.
- **Suggestion:** When activated: Special Summon 2 Lamb tokens (Beast/EARTH/Level 1/0 ATK/0 DEF) in Defense Position.
  - New text: “When this card is activated: Special Summon 2 Lamb Tokens (Beast, EARTH, Level 1, 0 ATK, 0 DEF) in Defense Position.”
  - Skeleton: **ACTIVATE** → `CREATE_TOKEN (not in v1)(count=2, token=LAMB (Beast/EARTH/L1/0/0), position=DEFENSE (not in v1))` — missing: Token creation (no token action in v1, and no Lamb token data exists); the Defense Position argument; the 'cannot Normal Summon other monsters this turn' restriction (no v1 rule).
  - Dropped: Cannot Summon other monsters the turn this card is activated (Set is still allowed)
  - Why: Summoning two tokens is the card's one effect, and the skeleton has no token support.
  - Notes: No code (manifest only); no Lamb token constant exists in src_custom.

### 1095 — Stronghold the Moving Fortress

`STRONGHOLD_THE_MOVING_FORTRESS` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **Summon procedure:** Special Summon this card in Defense Position as an Effect Monster (Machine/EARTH/Level 4/ATK 0/DEF 2000) (printed; no code found).
- **In-game now:** nothing (no reachable effect code).
  - Note: Not converted in the implementation pass: one-off mechanic: a trap-as-monster card kind, which must be settled first; current C behaviour kept (broken: no C today).
- **Differs from print:**
  - No logic found: source_refs is empty and STRONGHOLD_THE_MOVING_FORTRESS (0x0447) is not referenced in src_custom or src outside generated tables.
  - The Special Summon as a monster and the +3000 ATK while controlling Green, Red and Yellow Gadget are not implemented.
  - Green Gadget exists as its own card (src_custom/activated_effects/green_gadget.c), but no Yellow Gadget or Red Gadget ATK condition code exists for Stronghold.
- **Suggestion:** While you control Green Gadget, Red Gadget and Yellow Gadget, this card gains 3000 ATK.
  - New text: “While you control Green Gadget, Red Gadget and Yellow Gadget, this card gains 3000 ATK.”
  - Skeleton: **PERMANENT** → `STAGE(who=SELF, stages=6, target=THIS card, condition=controls GREEN_GADGET, RED_GADGET and YELLOW_GADGET (not in v1))` — missing: Conditional aura: v1 has no conditions, so three 'you control card X' checks are needed; the Red Gadget card_id is not confirmed. 3000 ATK is exactly 6 stages (no rounding).
  - Why: The Gadget-gated ATK is the signature and the reason the card exists in the Gadget line.
  - Notes: No code (manifest only). No code path makes a face-up Trap count as a Machine monster; the Special Summon as a Machine (DEF 2000) is a summon procedure, kept as a procedure. Green Gadget has code (activated_effects/green_gadget.c), but Red and Yellow Gadget have no ATK condition code.

### 1096 — The Creator

`THE_CREATOR` · Effect Monster · **One effect today — swap suggested**

- **Summon procedure:** Cannot be Special Summoned from the Graveyard (printed; not enforced in code, see not_implemented).
- **In-game now (1):**
  1. [Effect menu] Discards 1 card from hand, then Special Summons 1 monster from your GY. On your own turn with an expanded GY you pick the monster from a menu; otherwise the highest-ATK monster in the GY is taken (or the single legacy GY top). — *Needs a card in hand (the_creator.c:178), an empty monster zone (:181) and a monster in your GY (:185).*
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): IGNITION (once per turn): discard 1 random card, then Special Summon 1 monster from the Graveyard (newest first). Its old bespoke ignition was refused by the player Effect menu; the bespoke code was removed.
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - Player Effect-menu route fails for this ID: the activation list in monster_effect_hooks.c:2198-2325 does not contain it, so the else at :2393-2394 runs goto FAILED (SFX_FORBIDDEN). Per code reading only a direct AI call to ActivateMonsterEffect (ai.c:5692-5703) reaches the body. The ignition is effectively unreachable for the player, confidence medium.
  - Once-per-turn is not enforced: usage is EFFECT_USAGE_NONE for this ID (generated/card_data_hooks.c:2253). MarkMonsterEffectUsed (the_creator.c:218) sets no per-turn flag.
  - The 'cannot be Special Summoned from the Graveyard' rule is not enforced: THE_CREATOR is not listed in Duel_CardCannotBeSpecialSummoned (duel_helpers.c:425-441). The GY target list also includes The Creator itself (IsGyMonster, the_creator.c:29-32).
  - The discard is Duel_DiscardFromHand(ACTIVE_DUELIST, 1, NULL, TRUE) (the_creator.c:209); the card chosen is not verified.
- **Suggestion:** Once per turn: send 1 card from your hand to the Graveyard; if you do, Special Summon 1 monster from your Graveyard.
  - New text: “Once per turn: Send 1 card from your hand to the Graveyard; if you do, Special Summon 1 monster from your Graveyard.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_kind=MONSTER})` — missing: Hand-to-Graveyard cost (costs other than LP); 'cannot be Special Summoned from the Graveyard' (no v1 rule; not enforced today); target choice (SPECIAL_SUMMON takes the first match).
  - Why: Reviving a Graveyard monster by paying a hand card is the signature; IGNITION has once-per-turn built into v1.
  - Notes: The ignition is blocked by the Effect-menu gate (monster_effect_hooks.c:2198-2394), so it does not work for the player today, and the research says once-per-turn is not enforced (usage NONE). The Graveyard target list includes The Creator itself (the_creator.c:29-32). card_id: THE_CREATOR is 0x0448 in card_ids.h:1100 (= 1096), but the input id is 1356. The numbers disagree, so this filter uses the constant name.

### 1097 — The Creator Incarnate

`THE_CREATOR_INCARNATE` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Effect menu] Removes this card from the field (not to the GY), then Special Summons 1 The Creator from your hand. — *Needs The Creator in hand (HandHasTheCreator, the_creator_incarnate.c:11-22) and a free monster zone counting this card's own zone (:35-39). Archlord Kristya lock blocks it (:35).*
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): IGNITION (once per turn): destroy this card, then Special Summon 1 "The Creator" from the hand. Its old bespoke ignition was refused by the player Effect menu; the bespoke code was removed.
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - Player Effect-menu route fails for this ID: the activation list in monster_effect_hooks.c:2198-2325 does not contain it, so the else at :2393-2394 runs goto FAILED (SFX_FORBIDDEN). Per code reading only a direct AI call to ActivateMonsterEffect (ai.c:5692-5703) reaches the body. The ignition is effectively unreachable for the player, confidence medium.
  - The Tribute is ClearZone(self) (the_creator_incarnate.c:52), which removes the card without sending it to the GY and without leave-field events (ClearZone, src/duel/code_803F02C.c:934-945).
  - Once-per-turn is not enforced (EFFECT_USAGE_NONE for this ID).
- **Suggestion:** Tribute this card: Special Summon 1 The Creator from your hand.
  - New text: “Tribute this card: Special Summon 1 The Creator from your hand.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=THE_CREATOR})` — missing: Self-Tribute as a cost (costs other than LP); the printed Tribute sends this card to the GY, while the code removes it silently.
  - Why: Its only effect is the hand-to-field swap with The Creator, so that is the signature.
  - Notes: The ignition is blocked by the Effect-menu gate (monster_effect_hooks.c:2198-2394), so it has no working effect today. ClearZone removes the card without going to the GY (the_creator_incarnate.c:52). Once-per-turn is not enforced. card_id THE_CREATOR: see the id note on The Creator (the numeric ids disagree).

### 1098 — The Shallow Grave

`THE_SHALLOW_GRAVE` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Each duelist Special Summons 1 monster from their own GY face-down in Defense Position (the turn player first, then the other), then the spell goes to the GY. — *Needs both duelists to have an empty monster zone and a monster in their GY (CanActivate, the_shallow_grave.c:62-79); blocked by Archlord Kristya (:74). Activation is refused with SFX_FORBIDDEN otherwise (:242-245).*
- **Differs from print:**
  - Only the activating player can choose, and only on their own turn (PickGyIndexForTurnDuelist, the_shallow_grave.c:191-205; PlayerPickMonsterGyIndex :109-143). The non-activating duelist's target is always the first monster in their GY (FindFirstMonsterGyIndex, :37-60), even when that duelist is the human player.
  - If one of the two summons fails, the function returns before the spell is sent to the GY (the_shallow_grave.c:226-235), so the spell can stay on the field.
- **Suggestion:** When activated: each duelist Special Summons 1 monster from their Graveyard face-down in Defense Position.
  - New text: “When this card is activated: Each player Special Summons 1 monster from their Graveyard, face-down in Defense Position.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_kind=MONSTER})` — missing: SPECIAL_SUMMON has no who argument (the opponent's Graveyard) and no position argument (face-down DEF); the player's Graveyard pick has no pick flag.
  - Why: Works in-game today; the double revival is the whole effect.
  - Notes: The step above only covers the activating side. A second step for the opponent needs a who argument on SPECIAL_SUMMON. If one summon fails, the spell can stay on the field (the_shallow_grave.c:226-235).

### 1099 — Theinen the Great Sphinx

`THEINEN_THE_GREAT_SPHINX` · Effect Monster · **One effect today — swap suggested**

- **Summon procedure:** Cannot be Normal Summoned or Set; can only be Special Summoned by paying 500 LP when Andro Sphinx and Sphinx Teleia on your side are destroyed at the same time (printed; no restriction found in code).
- **In-game now (1):**
  1. [Effect menu] Pays 500 LP to add 7 ATK stages to this card (500 ATK per stage, so +3500 ATK) until the stat reset. — *Needs at least 500 LP (theinen_the_great_sphinx.c:25, :57). Once-per-turn is only a code comment (:39-40), not enforced.*
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - Trigger differs: the printed trigger is 'when Special Summoned' (ON_SUMMON). The code has only a manual Effect-menu ignition; no Special Summon hook exists for this ID.
  - Amount differs: the code adds THEINEN_ATK_STAGES=7 (theinen_the_great_sphinx.c:13, :66), and a stage is 500 ATK (GetStageModifiedStat, src/card.c:632-643). That is +3500 ATK, not the printed +3000. The comments say '~3000'.
  - The boost is wiped in the same call: after tempStage is set, the activate body calls TryActivatingPermanentEffects() (theinen_the_great_sphinx.c:75-76). The replacement runs ResetTempStagesForAllCards() on the non-AI path (permanent_effect_hooks.c:1384), which zeroes tempStage on every board and hand card (src/duel/code_803F02C.c:925-931). Expected result: no lasting ATK gain. Not runtime-verified.
  - The printed 'until the End Phase' duration is not modelled. The reset happens on the next permanent-effect scan, not at End Phase.
  - …and 2 more (see research data).
- **Suggestion:** When Special Summoned: pay 500 LP; this card gains 3000 ATK until the End Phase.
  - New text: “When this card is Special Summoned: Pay 500 LP; this card gains 3000 ATK until the End Phase.”
  - Skeleton: **ON_SUMMON** → `CHANGE_LP(who=SELF, amount=-500)` → `STAGE(who=SELF, stages=6, target=THIS card)` — missing: The 'until the End Phase' duration (STAGE has no until-end-of-turn in v1; without it the stages persist until the engine resets them, not at End Phase). The Andro Sphinx/Teleia summon restriction is a summon procedure, not an effect.
  - Dropped: Summon restriction (Special Summon only by the Andro Sphinx and Sphinx Teleia condition)
  - Why: The on-summon ATK boost for 500 LP is the printed effect; the current ignition gives no lasting ATK and is blocked by the menu gate, so it does not work today.
  - Notes: Current code uses 7 stages (+3500), theinen_the_great_sphinx.c:13, which does not match the printed +3000. The boost is also wiped in the same call by TryActivatingPermanentEffects and ResetTempStagesForAllCards (permanent_effect_hooks.c:1384). 3000 = exactly 6 stages at 500 each. Not runtime-verified.

### 1100 — Thestalos the Firestorm Monarch

`THESTALOS_THE_FIRESTORM_MONARCH` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] When Tribute Summoned, discards 1 random card from the opponent's hand; if it was a monster, the opponent takes its base Level x 100 damage. — *Only for the pending Tribute Summon of this card (GetPendingTributeSummonCardId) with its unk4 flag still 0 (thestalos_the_firestorm_monarch.c:62-81). The flag is set to 1 after use (:91), so it fires once per summon. Opponent needs at least 1 card in hand (:80).*
  2. [Effect menu] Not printed. From the Effect menu: discards 1 random card from the opponent's hand and burns for the monster's Level x 100, same as the Tribute trigger. — *Needs at least 1 card in the opponent's hand (thestalos_the_firestorm_monarch.c:115). Its comment calls the once-per-turn gate a 'thin stand-in' (:110-111), but nothing enforces it.*
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - Effect 2 (the ignition) is not on the printed card. The player's Effect-menu route fails for this ID (monster_effect_hooks.c:2198-2394), so only an AI direct call can run it (ai.c:5692-5703).
  - The ignition's once-per-turn is not enforced: usage is EFFECT_USAGE_NONE (generated/card_data_hooks.c:2269), and MarkMonsterEffectUsed (thestalos_the_firestorm_monarch.c:128) sets no use flag.
  - The burn reads the opponent's GY top (ReadOpponentGraveyardTop, :15-26) and assumes the random discard landed there. It does not check the discarded card directly.
- **Suggestion:** When Tribute Summoned: discard 1 random card from the opponent's hand; if it was a monster, damage equal to its Level x 100.
  - New text: “If this card is Tribute Summoned: Discard 1 random card from your opponent's hand; if it was a monster, inflict its Level x 100 damage.”
  - Skeleton: **ON_SUMMON (Tribute Summon only; not in v1)** → `DISCARD(who=OPP, count=1)` → `CHANGE_LP(who=OPP, amount=-(Level x 100 of the discarded monster) (not in v1))` — missing: Tribute-Summon-only trigger (ON_SUMMON fires for any summon); the 'if it was a monster' condition; damage equal to the discarded card's Level (CHANGE_LP takes a fixed amount).
  - Dropped: IGNITION that discards and burns (not printed; reachable only through the AI direct call today)
  - Why: The Tribute trigger is the printed effect and works through a permanent hook, so it is the one kept.
  - Notes: The Tribute trigger is dispatched in permanent_effect_hooks.c:485 and is not blocked by the menu gate. The ignition is not on the printed card, and its menu route is gated (monster_effect_hooks.c:2198-2394). Not runtime-verified.

### 1101 — Tornado Wall

`TORNADO_WALL` · Continuous Trap · **Split (3 → 1)**

- **In-game now (3):**
  1. [Turn start] At the start of the opponent's turn, a face-down Tornado Wall flips face-up and locks if Umi (or A Legendary Ocean) is on the field. Without Umi it stays face-down and plays the forbidden sound. — *Needs Umi or A Legendary Ocean on the field (FieldHasUmi, tornado_wall.c:8-17). The trigger is the turn-start continuous-trap hook for face-down cards in the non-moving duelist's backrow (duel_helpers.c:3492-3499).*
  2. [Continuous (rule)] While this card is face-up and Umi is on the field, its controller takes no battle damage from attacks: the damage is reverted to the pre-battle LP. — *Needs a face-up Tornado Wall in the damaged duelist's backrow plus FieldHasUmi.*
  3. [Other] Destroys any face-up Tornado Wall in either backrow when no Umi (or A Legendary Ocean) is on the field, checked after a field change. — *Skipped during AI simulation (effect_events.c:113-116 returns early when gHideEffectText is set).*
  - Note: Not converted in the implementation pass: one-off mechanic: player-wide prevention of battle damage from attacking monsters, with a terrain condition; current C behaviour kept (probably broken: Duel_ActivateContinuousTrapPreamble destroys the zone on activation; not runtime-verified).
- **Differs from print:**
  - Probable bug: ActivateTORNADO_WALLZone calls Duel_ActivateContinuousTrapPreamble (tornado_wall.c:27). That helper flips the zone face-up and then calls Duel_DestroyZone on the same zone (duel_helpers.c:3471-3484), which sends it to the GY at once. If so, effects 2 and 3 never apply. The same helper is used by Humid Winds, Soul Levy, Amazoness Hall, Gladiator Naumachia and Amazoness Hot Spring. Not runtime-verified; this is the top item to check.
  - A Legendary Ocean also counts as Umi (tornado_wall.c:10-16), while the printed text says only Umi.
  - The 'TODO: wire TORNADO_WALL' placeholder at trap_effect_hooks.c:448-449 is empty. The card is driven by the turn-start hook, not the trap dispatcher.
- **Suggestion:** While Umi is face-up on the field, you take no battle damage from attacking monsters.
  - New text: “While Umi is face-up on the field, you take no battle damage from attacking monsters.”
  - Skeleton: **RULE** flags: `NO_BATTLE_DAMAGE_WHILE_UMI (new flag, not in v1)` — missing: No battle-damage prevention flag in v1; the 'while Umi is on the field' condition (no conditions in v1); the 'activate only while Umi is on the field' restriction; the 'destroy when Umi leaves' rider.
  - Dropped: Turn-start flip-up when Umi is on the field; Destroy this card when Umi leaves the field
  - Why: Battle-damage prevention is the printed effect and the reason to run it with Umi.
  - Notes: Probable bug (research, not runtime-verified): ActivateTORNADO_WALLZone calls Duel_ActivateContinuousTrapPreamble (tornado_wall.c:27), which destroys the zone on activation (duel_helpers.c:3471-3484). If that is right, none of the 3 effects work. The same helper is used by Humid Winds, Soul Levy, Amazoness Hall, Gladiator Naumachia and Amazoness Hot Spring, so those need checking too. Code also counts A Legendary Ocean as Umi (tornado_wall.c:10-16); the printed card does not.

### 1102 — Toon World

`TOON_WORLD` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Pays 1000 LP (charged at resolution, unless Spell Economics applies) and then stays face-up and locked on the field as a continuous card. No other effect is coded. — *The activator needs at least 1000 LP (toon_world.c:10-19). Spell Economics skips the charge (toon_world.c:12, :28).*
- **Differs from print:**
  - No differences from the printed text: the dossier text is only the activation cost, and the code implements only that. Card kind 'Continuous Spell' is inferred from Duel_ActivateContinuousZone (duel_helpers.c:2112-2119).
  - The 1000 LP is charged in the resolve body (toon_world.c:29). The 1000 passed to Duel_TryResolveSpellThroughTrapsEx (toon_world.c:39) only reaches ActivateTrapEffect when a trap responds; the charge is not made there.
- **Suggestion:** When activated: pay 1000 LP (the activation cost, which is the card's only effect in the dossier).
  - New text: “When this card is activated: Pay 1000 LP.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-1000)` — v1
  - Why: The single effect is an LP payment, which v1 supports as a cost.
  - Notes: The dossier printed text is only the activation cost. I could not confirm the full printed card text from the batch. If the real card has a continuous effect that the dossier omitted, this entry needs review. The charge happens at resolution (toon_world.c:29).

### 1103 — Tornado Bird

`TORNADO_BIRD` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Effect menu] Returns up to 2 Spell/Trap cards on the field to their owners' hands. Targets are picked automatically: opponent's backrow first, then yours, left to right, face-up or face-down. — *Needs at least 1 Spell/Trap on either backrow (CanActivate, tornado_bird.c:71-99). No once-per-turn in code (usage NONE for this ID).*
  - Note: Not converted: its printed effect returns Spell/Trap Cards, and the skeleton RETURN_TO_HAND step only handles monsters.
  - Note: Implemented as a skeleton entry (ON_FLIP).
- **Differs from print:**
  - Trigger differs: the printed trigger is FLIP (ON_FLIP). The code only has a manual Effect-menu ignition. The flip route goes through the same menu gate (monster_effect_hooks.c:2198-2394), which fails for this ID.
  - No player choice: the bounced cards are the first two Spell/Trap zones in fixed order (ActivateTORNADO_BIRDEffect, tornado_bird.c:113-124), so the opponent's backrow is hit first.
  - Face-down Spell/Trap cards are also bounced, because IsSpellTrapZone only checks the zone's card ID (tornado_bird.c:60-69).
  - If the owner's hand is full, that card is neither bounced nor counted toward the 2 (BounceSpellTrapToHand, tornado_bird.c:50-51).
  - …and 1 more (see research data).
- **Suggestion:** FLIP: Return 2 Spell or Trap Cards on the field to their owners' hands.
  - New text: “FLIP: Return 2 Spell or Trap Cards on the field to their owners' hands.”
  - Skeleton: **ON_FLIP (not in v1)** → `RETURN_TO_HAND(who=BOTH, zone=SPELL_TRAP, count=2, pick=True, {card_kind=SPELL_OR_TRAP})` — missing: FLIP trigger (not in v1, and not implemented). Fallback: the same RETURN_TO_HAND step under IGNITION is buildable (once per turn built in) if the designer accepts the trigger change.
  - Why: Bouncing 2 Spell/Traps is the card's one effect; the flip timing is the printed trigger.
  - Notes: The Effect-menu route is gated (monster_effect_hooks.c:2198-2394), so the effect has no working route today. The current code takes the first two zones automatically, including face-down cards (tornado_bird.c:113-124), with no player choice.

### 1104 — Trap Dustshoot

`TRAP_DUSTSHOOT` · Normal Trap · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Activate] If the activating player has 4 or more cards in hand, the first Monster Card in their hand (by hand slot) goes back into their Deck, which is then shuffled. The trap is destroyed either way. — *Activating player needs 4+ cards in hand (trap_dustshoot.c:42-46); otherwise only the trap is destroyed.*
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - Not reachable: trapEffect is 0 (TRAP_NONE), so CheckTrapActivationConditions__Hook returns FALSE (trap_effect_hooks.c:74, 346-349). There is no EFFECT_KIND_TRAP manifest row, and 'TODO: wire TRAP_DUSTSHOOT' (trap_effect_hooks.c:450-451) is an empty placeholder.
  - No selection: the printed 'select 1 Monster Card' is replaced by the first Monster Card in hand by slot order (trap_dustshoot.c:48-54).
  - The card is shuffled into the Deck (ReturnCardToDeck, trap_dustshoot.c:19-31, then Duel_ShuffleDeckFromDrawn), not placed on top as printed.
- **Suggestion:** When activated (only if your opponent has 4+ cards in hand): return 1 Monster Card from their hand to its owner's Deck.
  - New text: “Activate only if your opponent has 4 or more cards in hand. Return 1 Monster Card from their hand to their Deck.”
  - Skeleton: **ACTIVATE** → `RETURN_TO_DECK (not in v1)(who=OPP, zone=HAND, count=1, pick=True, {card_kind=MONSTER})` — missing: Hand-to-Deck action (RETURN_TO_HAND covers only field zones); HAND as an OPP zone; the 4+ cards activation condition (no conditions in v1).
  - Why: Bouncing a monster out of the opponent's hand is the signature; no v1 action covers it.
  - Notes: Not reachable: the trap dispatch is missing (trap_effect_hooks.c:74, 346-349; TODO at :450-451). Fallback if the designer wants a hand-disruption trap: DISCARD who OPP count 1 is buildable.

### 1105 — Ultimate Obedient Fiend

`ULTIMATE_OBEDIENT_FIEND` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - No logic. The attack restriction (can only attack if it is your only card on your side and you have no cards in hand) is not implemented: ultimate_obedient_fiend.c [removed] returns FALSE with the comment 'Printed remainder omitted by this ruleset'.
  - The negation of the effects of Effect Monsters it destroys is not implemented. The only dispatch is src_custom/monster_effect_hooks.c:2499-2500, which calls the stub ActivateULTIMATE_OBEDIENT_FIENDEffect (ultimate_obedient_fiend.c:16-19), which only shows the effect text.
- **Suggestion:** This card can only attack if it is the only card you control on your side of the field and you have no cards in your hand.
  - New text: “This card can only attack if it is the only card you control on your side of the field and you have no cards in your hand.”
  - Skeleton: **RULE** flags: `CANNOT_ATTACK (conditional; not in v1)` — missing: Conditional attack restriction (CANNOT_ATTACK is unconditional, and the RULE trigger now exists (effect-data-system.md#rule-flags)).
  - Dropped: Negate the effects of Effect Monsters it destroys (needs a 'destroys by battle' trigger, not in v1)
  - Why: The attack restriction is the card's identity; the negation needs a trigger v1 lacks.
  - Notes: The stub returns FALSE with the comment 'Printed remainder omitted by this ruleset' (ultimate_obedient_fiend.c:7-14). The omission may be deliberate, so confirm with the designer before building the attack restriction.

### 1106 — Watapon

`WATAPON` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Not converted in the implementation pass: one-off mechanic: a hand-zone trigger when the card is added to the hand by a search; current C behaviour kept (broken: no C today).
- **Differs from print:**
  - No logic found. No src_custom source file references WATAPON or 'watapon' (grep -rni). The printed 'added from Deck to hand by a card effect: you can Special Summon this card' is not implemented.
- **Suggestion:** If this card is added from your Deck to your hand by a card effect: you can Special Summon this card.
  - New text: “If this card is added from your Deck to your hand by a card effect: You can Special Summon this card.”
  - Skeleton: **ON_ADDED_FROM_DECK (not in v1)** → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=WATAPON})` — missing: A 'added from Deck to hand' trigger (v1 has none; SEARCH exists but fires no trigger).
  - Why: The self Special Summon is the printed effect; the trigger is the gap in v1.
  - Notes: No code (grep finds no source reference). card_id WATAPON is 0x0452 in card_ids.h:1110, while the input id is 1388.

### 1107 — White Dragon Ritual

`WHITE_DRAGON_RITUAL` · Ritual Spell · **No effect (stat card)**

- **Summon procedure:** Ritual Spell for Paladin of White Dragon (Tribute monsters whose total Levels are 4 or more).
- **In-game now:** nothing (no reachable effect code).
  - Note: Kept on this branch to pair with Paladin of White Dragon; no ritual-summon code exists for the pair.
- **Differs from print:**
  - Added back to the keep list in this round to pair with Paladin of White Dragon; ritual wiring reported by T7.
- **Suggestion:** Ritual Spell only (summon procedure for Paladin of White Dragon).
  - New text: “This card is used to Ritual Summon "Paladin of White Dragon".”
  - Skeleton: — — v1
  - Why: A Ritual Spell is a summon procedure, not an effect.

### 1108 — Wild Nature's Release

`WILD_NATURES_RELEASE` · Spell (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - No logic found. No src_custom source file references WILD_NATURES_RELEASE or 'wild nature' (grep -rni). The targeted ATK-equals-DEF boost and End Phase destruction are not implemented.
- **Suggestion:** Target 1 face-up Beast or Beast-Warrior you control: it gains ATK equal to its DEF; destroy it during the End Phase.
  - New text: “Target 1 face-up Beast or Beast-Warrior you control: It gains ATK equal to its DEF; destroy it during the End Phase.”
  - Skeleton: **ACTIVATE** → `STAGE(who=SELF, stages=(DEF-based; not in v1), target=ALL (should be 1 picked; not in v1), {card_kind=MONSTER, type=BEAST, face_up_only})` → `DESTROY(who=SELF, zone=MONSTERS, count=1, timing=END_PHASE (delayed; not in v1), {card_kind=MONSTER})` — missing: ATK equal to current DEF (STAGE uses fixed stages); targeting one monster (STAGE targets ALL or THIS only); the delayed End Phase destruction (no delayed effects in v1); Beast-Warrior (the type filter takes one value).
  - Why: The DEF-to-ATK boost with the End Phase destruction is the printed effect and the archetype hook for Beasts.
  - Notes: No code (grep finds nothing). The input says Spell with subtype unknown.

### 1109 — Yellow Gadget

`YELLOW_GADGET` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): ON_SUMMON: add 1 "Green Gadget" from the Deck to the hand. It had no effect code before; the bespoke code was removed.
  - Note: Its ON_SUMMON now also fires on attack-position Normal Summons (face-up-for-effects fix, 398a0a1).
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - No logic found. The Normal/Special Summon trigger that adds 1 Green Gadget from Deck to hand is not implemented; no source file references YELLOW_GADGET or 'green gadget'.
- **Suggestion:** When this card is Normal or Special Summoned: add 1 Green Gadget from your Deck to your hand.
  - New text: “When this card is Normal or Special Summoned: Add 1 Green Gadget from your Deck to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {card_id=GREEN_GADGET})` — v1
  - Why: A summon-triggered search is buildable directly and feeds the Gadget line.
  - Notes: No code today. card_id GREEN_GADGET is 0x0418 in card_ids.h:1052. SEARCH takes the first match (no Deck menu). Green Gadget itself has code (activated_effects/green_gadget.c).

### 1110 — Dark Magic Attack

`DARK_MAGIC_ATTACK` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] If you control Dark Magician (exact card id) when it resolves, destroy every Spell and Trap your opponent controls, face-up or face-down, sending them to their GY. Then Dark Magic Attack itself is destroyed. — *Needs a Dark Magician (card id DARK_MAGICIAN) in your monster row at activation (dark_magic_attack.c:10-13). No cost. No once-per-turn limit.*
  - Note: Has both a JSON script and a legacy body. Before the registry fix the legacy body ran; now the script runs (same behaviour).
- **Differs from print:**
  - The destroy step (Duel_DestroyAllInTurnRow, duel_helpers.c:920-940) calls ClearZoneAndSendMonToGraveyard directly and skips Duel_DestroyZone's protection checks (duel_helpers.c ~790-810), so any Spell/Trap that those checks would protect is destroyed anyway.
  - EffectDARK_MAGIC_ATTACK does not wrap the resolution in Duel_TryResolveSpellThroughTraps (unlike Aroma Blend and Dark Magic Inheritance). Trap responses are therefore not handled here. Whether the generic spell path handles them was not verified.
- **Suggestion:** If you control Dark Magician: destroy all Spells and Traps your opponent controls.
  - New text: “If you control Dark Magician: Destroy all Spells and Traps your opponent controls.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=OPP, zone=SPELL_TRAP, count=ALL, pick=False)` — missing: Precondition 'you control DARK_MAGICIAN (exact card ID)' has no condition step in v1.
  - Why: The only printed effect is a plain destroy-all on the opponent's backrow. The Dark Magician check is the only gap.
  - Notes: Works today through a JSON script (tools/effect_scripts_manifest.json:563) and dark_magic_attack.c. The destroy step bypasses Duel_DestroyZone's protection checks (duel_helpers.c:920-940), and trap responses are not wrapped. The Dark Magician match is an exact card ID (duel_util.c:312-318).

### 1111 — Triangle Ecstasy Spark

`TRIANGLE_ECSTASY_SPARK` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Every Harpie Lady Sisters on the field (both sides) has ATK 2700 until the next turn boundary (start of the next turn). The boost is recorded per board cell at resolution, not per card, so a Sister that later enters one of those cells also reads 2700. — *Normal Spell resolved through Duel_TryResolveSpellThroughTraps (can be negated by a trap chain). The spell destroys itself on resolution.*
  2. [Continuous (rule)] Until the next turn boundary, when the non-turn duelist's trap resolves its effect is skipped (forbidden sound, no effect). The activation itself is not blocked. — *Flag set when the spell resolves; cleared at the turn boundary.*
  - Note: Implemented as a skeleton entry (ACTIVATE).
- **Differs from print:**
  - Printed 'your opponent cannot activate any Trap Cards' is not enforced. Duel_IsCardActivationBlocked (src_custom/duel_helpers.c:3385-3425) has no check for this flag, so the opponent can still activate a trap; only its effect is skipped on resolution (trap_effects_hooks.c:173).
  - The ATK rule is per board cell, not per card (triangle_ecstasy_spark.c:30-51, 53-65). Sisters that arrive in a marked cell during the turn also get 2700, which the printed 'currently on the field' wording does not.
- **Suggestion:** All Harpie Lady Sisters on the field gain ATK (to 2700 printed) for this turn.
  - New text: “When this card is activated: All Harpie Lady Sisters on the field gain 1 stage of ATK (500) until the End Phase.”
  - Skeleton: **ACTIVATE** → `STAGE(who=BOTH, stages=1, target=ALL, duration=UNTIL END PHASE (not in v1), {card_kind=MONSTER, name_contains=Harpie Lady Sisters})` — missing: 'Until the end of this turn' duration (v1 has no until-end-of-turn); the absolute 2700 ATK (from base 1950, +750 = 1.5 stages); the 'opponent cannot activate any Trap' lock (no activation-block rule in v1).
  - Dropped: Opponent's Trap effects are skipped this turn (CONTINUOUS_RULE, the trap-lock rider)
  - Spin-off: A Spell that stops your opponent from activating Trap Cards this turn (needs an activation-block rule, not in v1).
  - Why: The Sisters ATK boost is the archetype-support effect and works in-game today, so it is kept over the trap rider.
  - Notes: Works today (triangle_ecstasy_spark.c:30-51, 53-65), and the 2700 applies per board cell, so Sisters that arrive later also get it (not 'currently on the field'). The trap lock is not enforced (Duel_IsCardActivationBlocked, duel_helpers.c:3385-3425). Rounding: 1 stage gives 2450 and 2 stages give 2950, both 250 off 2700; 1 stage is suggested. The base ATK 1950 is from memory and was not checked in the repo.

### 1112 — Barrier Statue of the Stormwinds

`BARRIER_STATUE_OF_THE_STORMWINDS` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While a face-up Barrier Statue of the Stormwinds is on the field (either side), no monster can be Special Summoned unless it is a WIND monster. Applies to both players. — *Checked in PlaceMonsterFromId for every Special Summon mode (not Normal Summon). No cost.*
- **Suggestion:** While this card is face-up, no monsters can be Special Summoned except WIND monsters.
  - New text: “While this card is face-up on the field, only WIND monsters can be Special Summoned.”
  - Skeleton: **RULE** flags: `SPECIAL_SUMMON_ONLY_ATTRIBUTE_WIND (new flag, not in v1)` — missing: A RULE flag for a Special Summon restriction by attribute (none in the v1 flag list). The RULE trigger now exists (effect-data-system.md#rule-flags).
  - Why: The passive lock is the whole effect, and it works in-game today.
  - Notes: Works today: card_passives/barrier_statue_wind_lock.c:7-34, checked in PlaceMonsterFromId (duel_helpers.c:494-496). BarrierStatueWindLock_SelfCheck is not called from anywhere. The Silent Magician LV4 interaction is inferred from call order only.

### 1113 — Battle Mania

`BATTLE_MANIA` · Normal Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Confirmed: the effect body is never dispatched (TODO at trap_effect_hooks.c:554).
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - Not reachable in game. EffectBATTLE_MANIA (battle_mania.c [removed]) is never called: ActivateTrapEffectVanillaBody's switch (src_custom/trap_effects_hooks.c:83-146) has no case for it, Effect_TryActivate finds no registry row and returns EFFECT_DISPATCH_LEGACY (effect.c:357-359), and src_custom/trap_effect_hooks.c:553-554 is only a 'TODO: wire BATTLE_MANIA in trap dispatcher' comment.
  - Intended code, if it were wired: flips every monster of the turn player's row face-up (including face-down ones, which goes beyond the printed 'face-up monsters'), sets them to Attack Position, sets the cannot-change-position bit (unk4 \|= 1), and destroys the trap. It does not check for the opponent's Standby Phase. No separate must-attack enforcement was found.
- **Suggestion:** Activate only in the opponent's Standby Phase: their face-up monsters go to Attack Position and must attack this turn.
  - New text: “Activate only during your opponent's Standby Phase: Their face-up monsters change to Attack Position and must attack this turn.”
  - Skeleton: **ACTIVATE** → `CHANGE_POSITION (not in v1)(who=OPP, zone=MONSTERS, count=ALL, position=ATTACK, {face_up_only})` → `FORCE_ATTACK (not in v1)(who=OPP, zone=MONSTERS, count=ALL)` — missing: A position-change action and a must-attack rule (neither in v1); the 'cannot change battle positions this turn' rule; the 'opponent's Standby Phase only' activation condition for a Trap.
  - Why: Forcing the opponent's monsters to attack is the main effect; the position change is part of it.
  - Notes: Not reachable in game: EffectBATTLE_MANIA exists (battle_mania.c:9-29) but is not wired (trap_effects_hooks.c:83-146, effect.c:357-359, trap_effect_hooks.c:553-554). The intended code also flips face-down monsters, which goes beyond the printed text. Whether the card goes to the GY on activation was not verified.

### 1114 — Exchange of the Spirit

`EXCHANGE_OF_THE_SPIRIT` · Normal Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Not converted in the implementation pass: one-off mechanic: a Deck and Graveyard swap; current C behaviour kept (broken: not reachable, nothing dispatches it).
- **Differs from print:**
  - Not reachable in game. EffectEXCHANGE_OF_THE_SPIRIT (src_custom/trap_effects/exchange_of_the_spirit.c:69-89) is not dispatched: trap_effect_hooks.c:559-560 is only a TODO, there is no case in trap_effects_hooks.c:83-146, and there is no CCTO row.
  - Intended code, if wired: needs both GYs at 15+ cards (GraveyardExpand count; falls back to 0/1 when expanded GY is off), charges 1000 LP to the trap owner, swaps each Deck and GY, and uses a static flag (sExchangeOfTheSpiritUsed) for the one-per-duel limit. SwapDeckAndGraveyard (exchange_of_the_spirit.c:23-67) returns without swapping when GraveyardExpand is disabled, while the LP and the one-per-duel flag are still spent.
- **Suggestion:** If both Graveyards have 15+ cards: pay 1000 LP; each player swaps their Graveyard with their Deck, then shuffles.
  - New text: “If both Graveyards have 15 or more cards: Pay 1000 LP; each player swaps their Graveyard with their Deck, then shuffles.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-1000)` → `SWAP_DECK_GRAVEYARD (not in v1)(who=BOTH, condition=both Graveyards have 15+ cards (not in v1))` — missing: Swap-Deck-and-Graveyard action (not in v1); the 15+ Graveyard condition (no conditions in v1); the once-per-Duel limit (no v1 flag).
  - Why: The Deck/Graveyard swap is the signature, and the LP cost alone would not express the card.
  - Notes: Not reachable in game: not dispatched (trap_effect_hooks.c:559-560 is a TODO, and there is no CCTO row). The intended code spends the once-per-Duel flag and the LP even when GraveyardExpand is off (SwapDeckAndGraveyard, exchange_of_the_spirit.c:23-67).

### 1115 — Flame Ruler

`FLAME_RULER` · Effect Monster · **No effect (stat card)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - No logic. The 'treated as 2 Tributes for the Tribute Summon of a FIRE monster' rule is not implemented. src_custom/activated_effects/flame_ruler.c:7-19 is a stub (CanActivate returns FALSE with 'Printed remainder omitted by this ruleset'; Activate only shows text). No tribute-count code references this card; mini_card_hooks.c:230-262 counts required tributes from the monster, not from this card.
- **Suggestion:** No effect. The only printed text is a Tribute-substitute summon rule (kept as a procedure).
  - New text: “No effect. Counts as 2 Tributes for the Tribute Summon of a FIRE monster.”
  - Skeleton: — — v1
  - Why: The card is a material/beatstick whose only printed text is a summon procedure, so there is no effect to build.
  - Notes: The Tribute-as-2 rule is a summon procedure (brief rule 3), kept as text and not implemented: the stub is flame_ruler.c:7-19, and no tribute-count code references it (mini_card_hooks.c:230-262). NO_EFFECT is a judgment call; if the designer wants the Tribute rule implemented, that is a summon-procedure task, not a v1 effect.

### 1116 — Magician's Circle

`MAGICIANS_CIRCLE` · Normal Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Implemented as a skeleton entry (TRAP_ON_ATTACK).
- **Differs from print:**
  - Not reachable in game. EffectMAGICIANS_CIRCLE (magicians_circle.c [removed]) is not dispatched: trap_effect_hooks.c:571-572 is only a TODO comment, and it is not in the trap switch or a CCTO row.
  - Intended code, if wired: each duelist Special Summons 1 Spellcaster with 2000 or less ATK from their Deck in Attack Position (skipped while Archlord Kristya's lock is active), then destroys the trap. The file does not check that the trigger is an attack declaration by a Spellcaster, so the trigger condition would have to come from the not-yet-written dispatch.
- **Suggestion:** When a Spellcaster monster declares an attack: each player Special Summons 1 Spellcaster with 2000 or less ATK from their Deck.
  - New text: “When a Spellcaster monster declares an attack: Each player Special Summons 1 Spellcaster with 2000 or less ATK from their Deck.”
  - Skeleton: **ON_ATTACK_DECLARED_BY_TYPE (not in v1)** → `SPECIAL_SUMMON(from=DECK, count=1, {card_kind=MONSTER, type=SPELLCASTER, atk_max=2000})` — missing: An attack-declaration trigger filtered by Spellcaster (ON_OPP_ACTIVATE is Spell-only); SPECIAL_SUMMON has no who argument, so the step covers only the activating side; the Attack Position argument.
  - Why: The Spellcaster summon-on-attack is the signature; the attack trigger is the gap.
  - Notes: Not reachable: EffectMAGICIANS_CIRCLE (magicians_circle.c:47-71) is not dispatched (trap_effect_hooks.c:571-572 is a TODO). The code does not check that the trigger is a Spellcaster attack.

### 1117 — Mirage Dragon

`MIRAGE_DRAGON` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] During the Battle Phase, while a face-up Mirage Dragon is on the field, Trap Cards cannot be activated. The activation block has no owner test, so it applies to both players, including the Mirage Dragon's own controller. — *Only during the Battle Phase (GladiatorBeast_InBattlePhase). Checks the face-up Mirage Dragon in either monster row.*
- **Differs from print:**
  - Printed text is one-sided ('your opponent cannot activate'). Duel_IsCardActivationBlocked (duel_helpers.c:3419-3420) ORs MirageDragon_BlocksInactiveTrapInBattlePhase and MirageDragon_BlocksActiveTrapInBattlePhase with no side argument, and the player's backrow activation gate uses it (code_8043EF4_hooks.c:1170). So the controller's own traps are also blocked.
  - The chain-trigger check in src_custom/trap_effect_hooks.c:67 calls MirageDragon_BlocksActiveTrapInBattlePhase (mirage_dragon.c:31-37), which tests the non-turn duelist's row. In the responder loop (trap_effect_hooks.c:388, over the INACTIVE backrow) this blocks the Mirage controller's own trap triggers. This looks inverted compared with trap_effects_hooks.c:175, which uses the BlocksInactive variant.
- **Suggestion:** While a face-up Mirage Dragon is on the field, Trap Cards cannot be activated during the Battle Phase.
  - New text: “While this card is face-up on the field, your opponent cannot activate Trap Cards during the Battle Phase.”
  - Skeleton: **RULE** — missing: No RULE flag for 'opponent cannot activate Trap Cards', and no phase condition in v1. Needs a new flag (e.g. OPP_CANNOT_ACTIVATE_TRAPS_IN_BATTLE_PHASE) plus the RULE trigger, which now exists (effect-data-system.md#rule-flags).
  - Why: It is the only effect, and the Battle Phase Trap lock is what the card is known for.
  - Notes: Current code is two-sided: duel_helpers.c:3419-3420 ORs both checks with no owner test, so the controller's own Traps are also blocked, and trap_effect_hooks.c:67 looks inverted. The rebuild must make the lock opponent-only, as printed.

### 1118 — Silent Magician LV4

`SILENT_MAGICIAN_LV4` · Effect Monster · **Split (4 → 1)**

- **In-game now (4):**
  1. [Continuous (stats)] ATK is 1000 + 500 per Spell Counter on this card. — *Face-up on the field. The per-counter bonus is applied through the zone stat table (duel_helpers.c:1811).*
  2. [Other] Each time a Spell effect finishes resolving (either duelist), place 1 Spell Counter on each face-up Silent Magician LV4 on the field, up to 126 in code (printed max 5). — *Fires from Duel_EndSpellEffectResolve when the outermost spell resolution ends (depth 0). Not limited to the opponent's card draws.*
  3. [Turn start] In your Standby Phase, if this face-up card has exactly 5 Spell Counters and Silent Magician LV8 is in your hand or Deck with an empty monster zone, the card is sent to the GY and LV8 is Special Summoned from hand, else from Deck. This happens automatically with no choice. — *Only the turn player's own LV4 (ACTIVE_DUELIST_MONSTER_ROW). Exact equality with 5 is checked.*
  4. [Effect menu] From the Effect menu, at any Spell Counter count: send this card to the GY and Special Summon LV8 from hand (else Deck), provided LV8 is in hand or Deck and a monster zone is empty. — *Cost: send self to GY (ClearZone). No counter requirement is checked. Once-per-turn is not enforced (see notes).*
  - Note: Implemented as a skeleton entry (ON_ANY_SPELL, ON_STANDBY).
- **Differs from print:**
  - Counters come from ANY Spell resolution (both duelists), not from the opponent's card draws as printed (duel_helpers.c:3318-3325).
  - The counter cap is 126 in code (silent_magician_lv4.c:70), not 5. Because the Standby check is exact equality with 5 (silent_magician_lv4.c:107), a 6th counter before the Standby Phase cancels the evolve.
  - The Effect-menu ignition (effect 4) exists in code at any counter count. The printed effect allows only the Standby Phase after the 5th counter.
  - Standby evolve is automatic with no prompt, while the printed text says 'you can'.
- **Suggestion:** Standby Phase evolve: with 5 Spell Counters on this card, send it to the GY and Special Summon Silent Magician LV8.
  - New text: “Standby Phase with 5 Spell Counters on this card: You can send it to the GY; Special Summon 1 Silent Magician LV8 from your hand or Deck.”
  - Skeleton: **ON_STANDBY** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=False, {card_id=SILENT_MAGICIAN_LV4, face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=SILENT_MAGICIAN_LV8})` — missing: Spell Counter state and the exact-5 check (no counters in v1). The 'from hand or Deck' fallback needs a conditional step; a second SPECIAL_SUMMON from DECK would summon twice. The 'you can' prompt needs an optional flag, since ON_STANDBY is automatic.
  - Dropped: ATK +500 per Spell Counter (CONTINUOUS_STAT; needs counters); Spell Counter placement on each opponent draw (OTHER; code counts any Spell resolution, both duelists); Effect-menu ignition that evolves at any counter count (IGNITION; a second route that ignores the counter rule)
  - Why: LV8 can only be reached through this evolve, so it is the archetype's signature and the effect other cards rely on.
  - Notes: Counter cap is 126 in code (silent_magician_lv4.c:70), not 5, and the Standby check is exact equality with 5 (silent_magician_lv4.c:107). Evolve is automatic in code but optional in print. Works today through the Standby trigger (turn_effect_hooks.c:471).

### 1119 — Silent Magician LV8

`SILENT_MAGICIAN_LV8` · Effect Monster · **Already one effect**

- **Summon procedure:** Printed: cannot be Normal Summoned/Set; must be Special Summoned by Silent Magician LV4 and no other way. Not enforced in code: no restriction for this card in Duel_CardCannotBeSpecialSummoned (duel_helpers.c:425-445) or in any normal-summon path found. It is only summoned by the LV4 code paths.
- **In-game now (1):**
  1. [Continuous (rule)] Unaffected by Spell effects while face-up: it cannot be destroyed by a Spell effect and cannot be targeted by a Spell effect. The check is not restricted to the opponent's Spells. — *Destruction check: SilentMagicianLv8_PreventsDestroy (silent_magician_lv8.c:7-16, used at duel_helpers.c:800). Targeting check: Duel_ZoneIsImmuneToSpellEffects via IsImmuneToSpellEffectsOnField (torpedo_fish.c:11-25, duel_helpers.c:3350-3368).*
- **Differs from print:**
  - Summon restriction not enforced: the card can be Normal Summoned/Set and can be Special Summoned by other means (see summon_procedure). Not traced exhaustively.
  - The immunity is not owner-based. Spells from its own controller are also blocked (silent_magician_lv8.c:12-15 checks only the spell group; torpedo_fish.c:23-25 has no owner test).
- **Suggestion:** While face-up on the field, this card is unaffected by the opponent's Spell effects (no destroy or targeting by them).
  - New text: “While face-up on the field, this card is unaffected by your opponent's Spell effects.”
  - Skeleton: **RULE** flags: `UNTARGETABLE`, `CANNOT_BE_DESTROYED_BY_EFFECT` — v1
  - Why: It is the only effect, and it is the reason the card is a real endpoint of the LV4 evolve.
  - Notes: The two rule flags are broader than the print: they stop all effects and also the controller's own effects, not only the opponent's Spells. The RULE trigger now exists (effect-data-system.md#rule-flags). The summon restriction (cannot be Normal Summoned or Set) is a procedure, not an effect, and is not enforced in code (see summon_procedure in the research). Kept out of new_text.

### 1120 — Warrior of Atlantis

`WARRIOR_OF_ATLANTIS` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] From your hand (hand-select menu, not the Effect menu): discard this card to the GY and add 1 A Legendary Ocean from your Deck to your hand. — *Cost: discard (Duel_DestroyZone to GY). Requires an A Legendary Ocean in your Deck. No phase or zone-count check was found in the hand path; this was not traced further.*
- **Suggestion:** Discard this card from your hand: add 1 A Legendary Ocean from your Deck to your hand.
  - New text: “You can discard this card from your hand; add 1 A Legendary Ocean from your Deck to your hand.”
  - Skeleton: **HAND_ACTIVATE** → `SEARCH(count=1, {card_kind=SPELL, name_contains=A Legendary Ocean})` — missing: HAND_ACTIVATE is not a v1 trigger (the v1 list only covers field activations). The discard of this card as the cost is not expressible (v1 costs are LP only).
  - Why: The hand search for A Legendary Ocean is the Atlantis support effect, and it is the card's only effect.
  - Notes: Works today through the hand-select path (code_8043EF4_hooks.c:622-626, warrior_of_atlantis.c:22-56). No phase or zone check was traced. Search is a first match, not a menu, once rebuilt.

### 1121 — Weapon Change

`WEAPON_CHANGE` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Turn start] Once in each of your Standby Phases: pay 700 LP, then target 1 Warrior or Machine monster you control. Its current ATK and DEF are swapped until the end of your opponent's next turn (cleared at the end of the opponent's End Phase). *(once per turn)* — *Face-up Weapon Change in your own Spell/Trap row. The 700 LP is paid from the turn player before the target is chosen. The target must be a Warrior or Machine on the turn player's side and must not be immune to Spell effects. The player picks the target; the AI picks the first valid one. Cancelling after paying does not refund the LP.*
- **Differs from print:**
  - Cancelling the target prompt after the 700 LP is paid wastes the LP (weapon_change.c:147-151 has no refund; the LP is charged at weapon_change.c:195 before the pick).
  - The swap is keyed to the board cell, not the card (weapon_change.c:100-106, 124-135), so a different monster that enters the same cell before the clear also gets the swap.
  - The card can also be activated from the field spell menu when zone->isLocked is set, which runs the same ignition outside the Standby Phase (weapon_change.c:247-257). The once-per-turn flag is only reset in Standby, so this path is gated by it but is not printed.
- **Suggestion:** Each Standby Phase: pay 700 LP, then swap the ATK and DEF of 1 Warrior or Machine you control until the end of your opponent's next turn.
  - New text: “Standby Phase: Pay 700 LP; switch the ATK and DEF of 1 Warrior or Machine you control until the end of your opponent's next turn.”
  - Skeleton: **ON_STANDBY** → `CHANGE_LP(who=SELF, amount=-700)` → `SWAP_ATK_DEF(who=SELF, zone=MONSTERS, count=1, pick=True, duration=UNTIL_OPP_NEXT_END_PHASE, {type=WARRIOR, face_up_only})` — missing: No ATK/DEF swap step (STAGE only adds stages). No 'until the end of the opponent's next turn' duration. The Warrior OR Machine filter needs two type values; filter type takes one. Paying LP before the pick means cancelling wastes the LP (no refund).
  - Why: The Standby LP-for-swap is the card's signature and the only effect it has.
  - Notes: Swap is keyed to the board cell, not the card (weapon_change.c:100-106, 124-135), so a different monster that enters the cell before the clear also gets the swap. Also reachable from the field spell menu when zone->isLocked (weapon_change.c:247-257). Works today.

### 1122 — A Cat of Ill Omen

`A_CAT_OF_ILL_OMEN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On flip] On flip-up: the first Trap found in the turn player's Deck (searched from the top) is moved to the top of that Deck; if Necrovalley is face-up, it is added to hand instead. — *Requires a Trap in the Deck. If Necrovalley is on the field, also requires an empty hand slot. Uses the turn player's Deck and hand (FixedDuelistForActive). The per-card Effect usage check runs, but see notes.*
- **Differs from print:**
  - The Trap is chosen automatically (first Trap in Deck order, a_cat_of_ill_omen.c:22-38 and 98), not chosen by the player as printed ('Choose 1 Trap').
  - The Necrovalley option is automatic whenever Necrovalley is face-up (a_cat_of_ill_omen.c:102-110). The printed 'you can add' makes it optional.
  - The trigger is not limited to a flip summon. The same flip hook runs on battle flip (ai_attack_hooks.c:174, 348), Draining Shield (draining_shield_hooks.c:198) and Call of the Haunted revival (call_of_the_haunted_hooks.c:374, 398), so a Cat revived face-up by Call of the Haunted also searches.
  - It uses the turn player's Deck and hand (a_cat_of_ill_omen.c:9-15, 75, 89). If the Cat is flipped on the opponent's turn (for example, a face-down Cat flipped by an attack), the search hits the turn player's Deck, not the Cat controller's.
- **Suggestion:** On flip: put 1 Trap from your Deck on top of your Deck.
  - New text: “FLIP: Choose 1 Trap in your Deck and place it on top of your Deck.”
  - Skeleton: **ON_FLIP** → `MOVE_TO_DECK_TOP(who=SELF, zone=DECK, count=1, pick=True, {card_kind=TRAP})` — missing: ON_FLIP is not a v1 trigger (the flip hook is bespoke). MOVE_TO_DECK_TOP is not a v1 step. The player pick from the Deck needs a menu, which v1 steps do not have.
  - Why: The flip-triggered Trap recycling is the only effect and the card's identity.
  - Notes: The Necrovalley add-to-hand alternative is a choose-one option, so it is left out of new_text (rule 4). The automatic pick is the first Trap in Deck order (a_cat_of_ill_omen.c:22-38). The shared flip hook also fires on battle flip, Draining Shield and Call of the Haunted (ai_attack_hooks.c:174, draining_shield_hooks.c:198, call_of_the_haunted_hooks.c:374), and searches the turn player's Deck, not the controller's. The rebuild should use the controller's Deck.

### 1123 — Amazoness Fighting Spirit

`AMAZONESS_FIGHTING_SPIRIT` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Damage calculation] When an Amazoness monster attacks (yours or the opponent's) a monster with higher ATK, the attacking Amazoness gets +1000 ATK for damage calculation only. — *Needs a face-up Amazoness Fighting Spirit in the attacker's own Spell/Trap row, an Amazoness attacker (Duel_IsAmazonessCard), and a defender that exists (direct attacks do nothing) with ATK greater than the attacker's.*
- **Suggestion:** When an Amazoness monster attacks a monster with higher ATK, it gains 1000 ATK during damage calculation only.
  - New text: “If an Amazoness monster attacks a monster with higher ATK, it gains 1000 ATK during damage calculation only.”
  - Skeleton: **ON_DAMAGE_CALC** → `STAGE(who=BOTH, stages=2, target=THIS card, {name_contains=Amazoness, face_up_only})` — missing: ON_DAMAGE_CALC is not a v1 trigger, and damage-step-only modifiers are not in v1. STAGE is permanent in v1, so it cannot end at the damage step.
  - Why: It is the only effect, and the Amazoness damage-step boost is the archetype's support.
  - Notes: 1000 ATK is exactly 2 stages, so there is no rounding. Works today (battle_effects/amazoness_fighting_spirit.c:8-84, via effect.c:54). Placement is the manifest scripts row.

### 1124 — Amazoness Spellcaster

`AMAZONESS_SPELLCASTER` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Choose 1 Amazoness you control and 1 face-up monster your opponent controls; their printed ATKs are swapped until the end of this turn. — *Needs an Amazoness on your side and a face-up opponent monster. You pick the Amazoness first, then the opponent monster (AI picks the first valid one of each). The spell is destroyed after resolving, including when it fails or is cancelled.*
- **Differs from print:**
  - The swap is applied as ATK deltas on top of current stats (amazoness_spellcaster.c:126-136 via AddRiryokuAtkDelta), so other stat modifiers still apply. It matches the printed swap in the common case but is not a literal copy of 'original ATK'.
  - Cancelling either target prompt destroys the Spell with no swap (CancelSpellcasterTargeting, amazoness_spellcaster.c:142-146). The card is not refunded.
- **Suggestion:** Swap the ATK of 1 Amazoness you control and 1 face-up monster your opponent controls, until the end of this turn.
  - New text: “Target 1 Amazoness you control and 1 face-up monster your opponent controls; switch their ATK until the end of this turn.”
  - Skeleton: **ACTIVATE** → `SWAP_ATK(who=BOTH, zone=MONSTERS, count=1, pick=True, duration=UNTIL_END_OF_TURN, {name_contains=Amazoness, face_up_only})` — missing: No ATK-swap step (STAGE only adds stages). The two-target pick (one of your Amazoness plus one opponent monster) is not a v1 shape. No 'until the end of this turn' duration.
  - Why: The ATK swap is the Spellcaster's signature and its only effect.
  - Notes: Current swap applies ATK deltas on top of current ATK (amazoness_spellcaster.c:126-136), so other modifiers still apply. Cancelling either target prompt destroys the Spell with no swap (amazoness_spellcaster.c:142-146). Works today.

### 1125 — An Owl of Luck

`AN_OWL_OF_LUCK` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On flip] On flip-up: the first Field Spell found in the turn player's Deck (searched from the top) is moved to the top of that Deck; if Necrovalley is face-up, it is added to hand instead. — *Requires a matching Spell in the Deck. If Necrovalley is on the field, also requires an empty hand slot. Uses the turn player's Deck and hand.*
- **Differs from print:**
  - The card is chosen automatically (first match in Deck order), not selected by the player as printed ('Select 1 Field Spell Card').
  - The filter is GetSpellType()==SPELL_TYPE_INVALID (an_owl_of_luck.c:22). That is the vanilla 'not Normal and not Equip' class, which is broader than Field Spells and may include Continuous Spells. Which cards map there was not traced through the gE0CFF4 table.
  - The Necrovalley option is automatic when Necrovalley is face-up (an_owl_of_luck.c:105-110), while the printed text makes it optional.
  - Same flip hook as A Cat of Ill Omen: it also runs on battle flip, Draining Shield and Call of the Haunted revival, and uses the turn player's Deck.
- **Suggestion:** On flip: put 1 Field Spell from your Deck on top of your Deck.
  - New text: “FLIP: Choose 1 Field Spell in your Deck and place it on top of your Deck.”
  - Skeleton: **ON_FLIP** → `MOVE_TO_DECK_TOP(who=SELF, zone=DECK, count=1, pick=True, {card_kind=SPELL})` — missing: ON_FLIP is not a v1 trigger. MOVE_TO_DECK_TOP is not a v1 step. There is no Field Spell subtype filter key; the current filter (SPELL_TYPE_INVALID) is broader and may include Continuous Spells.
  - Why: The flip-triggered Field Spell recycling is the only effect and the card's identity.
  - Notes: The Necrovalley add-to-hand alternative is a choose-one option and is left out of new_text. Same flip hook as A Cat of Ill Omen, with the same battle-flip, Draining Shield and Call of the Haunted paths and the turn player's Deck (an_owl_of_luck.c:17-41, flip_deck_search.c:13-46).

### 1126 — Charm of Shabti

`CHARM_OF_SHABTI` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] From your hand (hand-select menu, not the Effect menu): discard this card; until the next turn boundary (start of the next turn), Gravekeeper monsters you control cannot be destroyed by battle. — *Cost: discard (Duel_DestroyZone to GY). The hand path checks only the turn player's hand (CanActivateCHARM_OF_SHABTIFromHand). Protection is stored per activating duelist (sCharmProtectMask) and cleared at the turn boundary.*
- **Differs from print:**
  - The printed 'during either player's turn' is not evidently supported: the hand path reads only ACTIVE_DUELIST's hand, and the hand menu is the player's own. Activation on the opponent's turn was not confirmed.
- **Suggestion:** During either player's turn, discard this card: Gravekeeper monsters you control cannot be destroyed by battle until the End Phase.
  - New text: “During either player's turn, you can discard this card; until the End Phase, Gravekeeper monsters you control cannot be destroyed by battle.”
  - Skeleton: **HAND_ACTIVATE** → `GRANT_RULE(who=SELF, zone=MONSTERS, rule=CANNOT_BE_DESTROYED_BY_BATTLE, duration=UNTIL_END_PHASE, {name_contains=Gravekeeper})` — missing: HAND_ACTIVATE is not a v1 trigger. The discard of this card as the cost is not expressible (v1 costs are LP only). GRANT_RULE to other monsters until the End Phase is not a v1 step (RULE flags only apply to the card itself).
  - Why: The Gravekeeper battle protection is the only effect and the card's archetype support.
  - Notes: Protection is stored per activating duelist and cleared at the next turn boundary (charm_of_shabti.c:55-85, battle_damage_hooks.c:344-345), which matches the End Phase on your own turn. The hand path reads only the turn player's hand, so use on the opponent's turn is unconfirmed. Works today on the turn player's own turn.

### 1127 — Bazoo the Soul-Eater

`BAZOO_THE_SOUL_EATER` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Effect menu] Banishes up to 3 monsters from the activating duelist's Graveyard (scanning from the top, default expanded-graveyard mode) and this card gains +300 ATK per monster banished, stored as a count that is added to its base 1600 ATK and cleared at End Phase. — *Needs at least 1 monster in your Graveyard; no LP or other cost.*
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - Once per turn is not enforced: the effect-usage table has EFFECT_USAGE_NONE for this card (src_custom/generated/card_data_hooks.c:1168 table, card_data_manifest has no effect_usage and monsterEffect=0), so CanUseMonsterEffect always returns TRUE (src_custom/monster_effect_usage.c:16-31) and MarkMonsterEffectUsed does nothing (monster_effect_usage.c:33-51). Repeat activations are possible while GY monsters remain.
  - ATK-boost clear timing: the clear runs from the end-phase block of TryActivatingTurnEffects__Replacement (src_custom/turn_effect_hooks.c:645), not explicitly at the end of the opponent's turn. The exact turn on which the boost ends was not fully traced.
  - Player Effect-menu gate (src_custom/monster_effect_hooks.c:2198-2394) fails for this card (monsterEffect=0, no effect-registry ACTIVATED row, not on the menu allow-list), so a human player's Effect menu appears unable to use it. Only the AI helper (src/duel/ai.c:5692 sub_800E8B4, dispatched from ai.c:13634) calls ActivateMonsterEffect directly. Verify in game.
  - Non-expanded graveyard mode banishes only the top card (1 max). Default config has expand_graveyard=TRUE (configs/runtime.c:48), so the printed 3-card banish applies by default.
- **Suggestion:** Once per turn: banish up to 3 monsters from your Graveyard; this card gains ATK per monster banished, until the end of your opponent's turn.
  - New text: “Once per turn: Banish up to 3 monsters from your GY; this card gains 1 stage (500 ATK) per monster banished until your opponent's turn ends.”
  - Skeleton: **IGNITION** → `BANISH(who=SELF, zone=GRAVEYARD, count=3, pick=True, {card_kind=MONSTER})` → `STAGE(who=SELF, stages=PER_BANISHED, target=THIS card, duration=UNTIL_OPP_TURN_END, {card_id=BAZOO_THE_SOUL_EATER})` — missing: STAGE cannot take 'one stage per card banished by the previous step' (no count from a prior step). No 'until the end of the opponent's turn' duration (STAGE is permanent in v1).
  - Why: The Graveyard banish for ATK is the signature and the only effect; the ignition's built-in once-per-turn gate fixes the missing usage limit.
  - Notes: No working effect today: the Player Effect-menu gate fails for this card (monsterEffect=0, not on the allow-list, monster_effect_hooks.c:2198-2394), so only the AI reaches it. Rounding: 300 ATK per monster becomes 1 stage (500) per monster, +200 per monster over the printed value; if exact, the designer must accept a stat outside the stage grid. Once-per-turn is built into IGNITION, so it is not a separate rule.

### 1128 — Dramatic Rescue

`DRAMATIC_RESCUE` · Trap (subtype unknown) · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Activate] [NOT REACHABLE IN GAME] Code body would return the targeted Amazoness monster to its owner's hand, Special Summon 1 other monster from the hand (trap controller's side), then destroy this trap. Nothing calls the body, so in game this trap does nothing. — *Intended trigger (a card activation that targets an Amazoness) is not implemented; no check exists.*
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - Not wired to any dispatcher: src_custom/trap_effect_hooks.c:600 'TODO: wire DRAMATIC_RESCUE in trap dispatcher'; trapEffect=0 (card_data_hooks.c), so the switch in CheckTrapActivationConditions__Hook (trap_effect_hooks.c:74-77) hits TRAP_NONE and returns FALSE; no case in src_custom/generated/spell_effect_dispatch_cases.inc; only the definition references EffectDRAMATIC_RESCUE (also present in ygodm8.map, not called).
  - The 'activated card targets an Amazoness' trigger condition is not implemented anywhere.
  - Player and AI pick differ: the player's hand pick (dramatic_rescue.c:52) does not exclude the returned monster, while the AI pick (dramatic_rescue.c:58-59) excludes it.
  - Special Summon is skipped when Archlord Kristya locks summons or the monster row is full (dramatic_rescue.c:49-50).
- **Suggestion:** Return 1 face-up Amazoness monster you control to your hand, then Special Summon 1 monster from your hand.
  - New text: “Return 1 face-up Amazoness monster you control to your hand; then Special Summon 1 monster from your hand.”
  - Skeleton: **ACTIVATE** → `RETURN_TO_HAND(who=SELF, zone=MONSTERS, count=1, pick=True, {name_contains=Amazoness, face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER})` — v1
  - Dropped: Activation condition 'when a card is activated that targets an Amazoness' (a chain-response condition; not in v1, and never implemented)
  - Why: The bounce-and-summon is the card's only effect; the simplified Trap is buildable with ACTIVATE on the normal trap window.
  - Notes: No working effect today: Trap is not wired (trap_effect_hooks.c:600 TODO, trapEffect=0), so it does nothing in game. The rebuild is a free-standing Trap, not a response. The first-match summon can pick the monster just returned to hand, since v1 has no 'other than' filter for that. Archlord Kristya lock is handled by the engine.

### 1129 — Forgotten Temple of the Deep

`FORGOTTEN_TEMPLE_OF_THE_DEEP` · Continuous Trap · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Turn start] When the opponent's turn starts while this trap is set face-down, it is flipped up and then sent to the Graveyard by the continuous-trap preamble; it banishes the first Level 1-4 Fish, Sea Serpent or Aqua monster its controller controls (left-to-right scan, face-up or face-down), with no player choice. — *Trap must still be face-down in the backrow at turn start; target must be the trap controller's own monster; no LP or other cost.*
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - Name change to Umi is not implemented; no code path reads this (only field-art code mentions Umi).
  - The End Phase Special Summon of banished monsters is not implemented: the banish is not tracked and nothing is summoned back.
  - The printed Once-per-turn ignition from the field is replaced by an automatic activation at the start of the opponent's turn, with no player choice of target.
  - Duel_ActivateContinuousTrapPreamble (duel_helpers.c:3473-3475) calls Duel_DestroyZone on the card right after flipping it, so the card is sent to the GY on activation and does not stay on the field as printed. The same preamble is used by about 41 continuous-trap files, so this looks like a shared pattern; verify it is intended.
  - …and 1 more (see research data).
- **Suggestion:** Banish 1 Level 4 or lower Fish, Sea Serpent or Aqua monster you control.
  - New text: “Activate: Banish 1 Level 4 or lower Fish, Sea Serpent or Aqua monster you control.”
  - Skeleton: **ACTIVATE** → `BANISH(who=SELF, zone=MONSTERS, count=1, pick=True, {card_kind=MONSTER, level_max=4, type=FISH})` — missing: The filter takes one type; Fish, Sea Serpent and Aqua need three values (FISH is a placeholder). The continuous-trap presence is not expressible: ACTIVATE is a one-shot that auto-adds DESTROY_SELF. The End Phase return of the banished monster is a delayed effect, not in v1.
  - Dropped: Name change to Umi (no code reads it); End Phase Special Summon of the banished monsters (delayed effect; the banish is not tracked, so nothing is summoned back); Continuous-trap presence and once-per-turn ignition from the field (as printed)
  - Why: The Fish, Sea Serpent and Aqua banish is the card's core effect; the End Phase return is delayed and not buildable.
  - Notes: No working effect today: Duel_ActivateContinuousTrapPreamble (duel_helpers.c:3473-3475) destroys the card right after flipping it, shared by about 41 continuous-trap files. Verify whether that is intended before this card is rebuilt. Current target scan ignores face-up status (forgotten_temple_of_the_deep.c:10-22). Card kind 'Continuous Trap' is inferred from code.

### 1130 — Gravekeeper's Cannonholder

`GRAVEKEEPERS_CANNONHOLDER` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Effect menu] Destroys (sends to the GY) 1 other Gravekeeper monster you control, chosen with the cursor (AI takes the first valid one), then inflicts 700 damage to the opponent. — *Needs another Gravekeeper monster in your own monster row (name contains 'Gravekeeper'; face-down is allowed); the 'Tribute' is a destroy performed during resolution, not a cost paid before activation.*
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): IGNITION (once per turn): destroy 1 other "Gravekeeper's" monster you control (player picks), then 700 damage to the opponent. Its old bespoke ignition was refused by the player Effect menu; the bespoke code was removed.
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - The 700 damage is applied even when the destroy is blocked: ResolveTarget (gravekeepers_cannonholder.c:59-62) returns only on DUEL_ACTION_DUEL_OVER, so a protected target (DUEL_ACTION_BLOCKED) still leads to the damage.
  - It is not a real Tribute: the chosen monster is destroyed in the resolve step rather than paid as a cost, and no Tribute-related checks run.
  - Player Effect-menu gate (src_custom/monster_effect_hooks.c:2198-2394) fails for this card (monsterEffect=0, no ACTIVATED registry row, not on the allow-list), so a human player's Effect menu appears unable to use it. Only the AI helper (src/duel/ai.c:5692) reaches it. Verify in game.
- **Suggestion:** Tribute 1 other Gravekeeper monster you control; inflict 700 damage to your opponent.
  - New text: “You can Tribute 1 other Gravekeeper's monster you control; inflict 700 damage to your opponent.”
  - Skeleton: **IGNITION** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=True, {name_contains=Gravekeeper, exclude_self})` → `CHANGE_LP(who=OPP, amount=-700)` — missing: Tribute as a cost is not expressible (v1 costs are LP only). As steps, the damage has no 'if you do' condition, so it would still happen if the Tribute is blocked, which is also the current bug.
  - Why: Tribute-for-700 damage is the only effect and the card's identity.
  - Notes: No working effect today: the Player Effect-menu gate fails (monsterEffect=0, no registry row, not on the allow-list), so a human cannot use it; only the AI reaches it (ai.c:5692). Current code deals damage even when the destroy is blocked (gravekeepers_cannonholder.c:59-62). Printed text has no once-per-turn limit.

### 1131 — Gravekeeper's Chief

`GRAVEKEEPERS_CHIEF` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Effect menu] Written behaviour (currently unreachable in-game, see not_implemented): from the field, Special Summon 1 Gravekeeper monster from your GY face-up in Attack Position. With the expanded GY on you pick from a menu (AI: highest ATK); with it off only the top GY card is considered. — *Free monster zone; Archlord Kristya not locking Special Summons; a Gravekeeper monster in GY that is not Special-Summon blocked; in the non-expanded path Necrovalley on the field blocks the summon (duel_helpers.c:3063-3064).*
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): ON_SUMMON: Special Summon 1 monster whose name contains "Gravekeeper" from your Graveyard (most recent first); its old bespoke code was removed.
  - Note: Its ON_SUMMON now also fires on attack-position Normal Summons (face-up-for-effects fix, 398a0a1).
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - The printed Tribute Summon trigger does not exist. The only route to the code is the Effect option, and that route fails for this card: monster_effect_hooks.c:2216 admits face-up monsters only from a fixed list, which does not include GRAVEKEEPERS_CHIEF (grep-verified), and any other face-up monster takes 'else goto FAILED' (monster_effect_hooks.c:2395-2396). As far as static reading shows, the Chief has no working effect in-game.
  - 'Only 1 face-up Gravekeeper's Chief' is not enforced anywhere.
  - 'Your GY is unaffected by Necrovalley' is only partly implemented: the expanded-GY path (Duel_SpecialSummonMonsterId) is not blocked, but the non-expanded path (Duel_SpecialSummonFromGrave, duel_helpers.c:3063-3064) is blocked.
  - If the Effect option did work, it has no once-per-turn limit (usage NONE, CanUseMonsterEffect returns TRUE).
- **Suggestion:** When this card is Tribute Summoned: Special Summon 1 Gravekeeper's monster from your GY.
  - New text: “When this card is Tribute Summoned: Special Summon 1 Gravekeeper's monster from your GY.”
  - Skeleton: **ON_SUMMON** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_kind=MONSTER, name_contains=Gravekeeper})` — v1
  - Dropped: Effect-menu IGNITION: Special Summon 1 Gravekeeper from GY (in code but unreachable in-game; same effect as the printed one, via the wrong route); Passive riders (not effects): only 1 face-up Chief may be controlled; GY unaffected by Necrovalley (no v1 flag)
  - Why: The printed Tribute Summon trigger is the card's only effect, and it does not work today. The GY recursion is the Chief's identity.
  - Notes: ON_SUMMON also fires on Special Summons. The one-effect version is equivalent only if the Chief can be summoned by Tribute alone (its summon procedure is the engine default; not verified). SPECIAL_SUMMON has no pick argument; the printed 'target' needs one if the player should choose. Research: Necrovalley blocks this summon on the non-expanded GY path. Highest-priority in-game check: whether a face-up Chief has an Effect option at all (static reading says no).

### 1132 — Gravekeeper's Curse

`GRAVEKEEPERS_CURSE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] When this card is placed on the field by a summon, inflicts 500 damage to the opponent of its controller. *(once per turn)* — *Only on monster placement from summon routines (TryOnSummonPlacementHooks). Skipped while effect text is hidden (gHideEffectText). Limited to once per turn per card ID through an EffectOpt flag that is set only after the damage succeeds.*
- **Differs from print:**
  - The once-per-turn limit is not in the printed text: the EffectOpt flag is keyed by card ID, not by card instance, so a second Curse summoned the same turn deals no damage; the flag resets at each turn boundary (effect_events.c:341-345, called from turn_effect_hooks.c:427).
  - No damage while effect text is hidden (gravekeepers_curse.c:19 returns early on gHideEffectText).
- **Suggestion:** If this card is Summoned: inflict 500 damage to your opponent.
  - New text: “If this card is Summoned: Inflict 500 damage to your opponent.”
  - Skeleton: **ON_SUMMON** → `CHANGE_LP(who=OPP, amount=-500)` — v1
  - Why: The Summon damage is the only effect, and it is directly buildable.
  - Notes: Works today (on_summon_hooks.c:61, gravekeepers_curse.c:13). Current code adds a once-per-turn limit by card ID (effect_events.c:341-345) and deals no damage while text is hidden; neither is in the print, and the v1 ON_SUMMON step has no such limit, which matches the print.

### 1133 — Gravekeeper's Guard

`GRAVEKEEPERS_GUARD` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Effect menu] Returns 1 monster the opponent controls (any face-up or face-down monster, chosen with the cursor; AI takes the first one) to its owner's hand. — *Needs at least one opponent monster; no cost.*
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): IGNITION (once per turn): return 1 opponent monster to the hand (player picks). Its old bespoke ignition was refused by the player Effect menu; the bespoke code was removed.
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - The printed FLIP trigger is not implemented: no flip hook exists for this card. The code is an Effect-menu ignition, so the effect is not automatic on flip.
  - Player Effect-menu gate (src_custom/monster_effect_hooks.c:2198-2394) fails for this card (monsterEffect=0, no registry row, not on the allow-list), so a human player's Effect menu appears unable to use it, and a face-down Guard cannot be flipped that way either. Only the AI helper (src/duel/ai.c:5692) reaches it. Verify in game.
  - gravekeepers_guard.c:85 says 'Printed remainder omitted by this ruleset', but the printed text is only the FLIP clause; the comment does not describe a missing part of this clause.
- **Suggestion:** FLIP: return 1 monster your opponent controls to its owner's hand.
  - New text: “FLIP: Target 1 monster your opponent controls; return that target to the hand.”
  - Skeleton: **ON_FLIP** → `RETURN_TO_HAND(who=OPP, zone=MONSTERS, count=1, pick=True)` — missing: ON_FLIP is not a v1 trigger, and no flip hook exists for this card (the research's only path is an Effect-menu ignition). Buildable alternative: IGNITION, which changes the printed FLIP to a once-per-turn activation.
  - Why: The return of 1 opponent monster is the only effect and matches the printed FLIP.
  - Notes: No working effect today: the Player Effect-menu gate fails (monsterEffect=0, not on the allow-list), so the ignition is unreachable for a human, and a face-down Guard cannot be flipped that way either. Only the AI reaches it (ai.c:5692).

### 1134 — Gravekeeper's Spear Soldier

`GRAVEKEEPERS_SPEAR_SOLDIER` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Piercing: when this card attacks and the defending monster is destroyed (sent to the GY), the excess of this card's ATK over the defender's DEF is also inflicted to the defending player as battle damage. — *Only when the attacked monster goes to the GY (flag check in ApplySimplePiercersBattleEffect) and ATK > DEF; no cost.*
  - Note: Converted on this branch to a skeleton RULE entry (tools/effect_scripts_manifest.json): PIERCING; the per-card list entry / bespoke file was removed.
  - Note: Implemented as a skeleton entry (RULE).
- **Differs from print:**
  - The per-card activated-effect file is a stub (gravekeepers_spear_soldier.c:6-18 returns FALSE; the Activate body shows text only). The only real behaviour is the shared piercer list.
  - Piercing applies only through the GY flag (simple_piercers.c:126), so an attack on a Defense monster that is not destroyed does not pierce. This is usually equivalent, but it differs from the printed wording where the defender is protected.
- **Suggestion:** Piercing: when this card attacks and destroys a monster, the excess of its ATK over the defender's DEF is also inflicted as battle damage.
  - New text: “If this card attacks a Defense Position monster, inflict piercing Battle Damage to your opponent.”
  - Skeleton: **RULE** flags: `PIERCING` — v1
  - Why: Piercing is the only effect and is already a rule-flag shape in v1.
  - Notes: PIERCING is unconditional in v1, while the print is limited to Defense Position monsters. Current code applies piercing only when the defender is destroyed (simple_piercers.c:126), which is the usual result. The RULE entry exists (`PIERCING` in tools/effect_scripts_manifest.json). Converted on this branch to a RULE entry.

### 1135 — Gravekeeper's Spy

`GRAVEKEEPERS_SPY` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Effect menu] Special Summons 1 Gravekeeper monster with 1500 or less base ATK from your Deck (first match in deck order from the top of the remaining cards), face-up in Defense Position. — *Needs a free monster zone in your row, Archlord Kristya not locking summons, and a matching deck card that is not blocked from Special Summon; no cost.*
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): IGNITION (once per turn): Special Summon 1 "Gravekeeper's" monster with 1500 or less ATK from the Deck. Its old bespoke ignition was refused by the player Effect menu; the bespoke code was removed.
  - Note: Implemented as a skeleton entry (IGNITION).
- **Differs from print:**
  - The printed FLIP trigger is not implemented: this is an Effect-menu ignition with no flip hook.
  - Search is automatic: the first matching card in the deck is taken (no player choice), and the ATK check uses the base card ATK (gravekeepers_spy.c:28).
  - Summon position is Defense (opts.mode = DUEL_SUMMON_SPECIAL_FACE_UP_DEF, spy.c:83); the printed text does not specify a position.
  - Player Effect-menu gate (src_custom/monster_effect_hooks.c:2198-2394) fails for this card, so a human player's Effect menu appears unable to use it. Only the AI helper (src/duel/ai.c:5692) reaches it. Verify in game.
- **Suggestion:** FLIP: Special Summon 1 Gravekeeper monster with 1500 or less ATK from your Deck.
  - New text: “FLIP: Special Summon 1 Gravekeeper monster with 1500 or less ATK from your Deck.”
  - Skeleton: **ON_FLIP** → `SPECIAL_SUMMON(from=DECK, count=1, {card_kind=MONSTER, name_contains=Gravekeeper, atk_max=1500})` — missing: ON_FLIP is not a v1 trigger, and no flip hook exists for this card (the research's only path is an Effect-menu ignition).
  - Why: The Gravekeeper summon from the Deck is the only effect and matches the printed FLIP.
  - Notes: No working effect today: the Player Effect-menu gate fails (monsterEffect=0, not on the allow-list), so a human cannot use it; only the AI reaches it. Search is a first match with no menu. The summon position is Defense (gravekeepers_spy.c:83), which the print does not specify. The ATK check uses base ATK (gravekeepers_spy.c:28).

### 1136 — Gravekeeper's Vassal

`GRAVEKEEPERS_VASSAL` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Not converted in the implementation pass: one-off mechanic: battle damage treated as effect damage, and no damage class reads it; current C behaviour kept (broken: the C is a stub that returns FALSE).
- **Differs from print:**
  - No logic: CanActivateGRAVEKEEPERS_VASSAL returns FALSE (gravekeepers_vassal.c:7-14) and the Activate body only shows text (gravekeepers_vassal.c:16-19). The code comment says 'The damage-class conversion is not represented by the current damage model.'
  - No other file or hook references GRAVEKEEPERS_VASSAL (grep across src_custom, include, src). The printed battle-damage-as-effect-damage clause is not implemented.
- **Suggestion:** Battle damage this card inflicts is treated as effect damage instead.
  - New text: “Any battle damage this card inflicts to your opponent is treated as effect damage instead.”
  - Skeleton: **RULE** — missing: No v1 rule flag for battle damage counting as effect damage, and the damage model has no battle/effect class (per the research; gravekeepers_vassal.c:7-19 is a stub). Needs a new flag plus the RULE trigger.
  - Why: It is the only printed effect, so it is the one to add; the clause is niche and has no working behaviour today.
  - Notes: No working effect today: CanActivateGRAVEKEEPERS_VASSAL returns FALSE and there is no hook anywhere. NO_EFFECT is the alternative if the designer treats this as a beatstick clause with no meaningful effect (rule 5).

### 1137 — Inferno Fire Blast

`INFERNO_FIRE_BLAST` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Choose 1 Red-Eyes Black Dragon in your Monster Zone (face-up, or face-down in attack position); inflict damage to the opponent equal to its base card ATK (2400), lock that monster (isLocked), then send this spell to the GY. — *Needs a valid Red-Eyes B. Dragon in your monster row not blocked by spell immunity; no LP cost. The AI takes the first valid target.*
- **Differs from print:**
  - The 'cannot attack this turn' part relies on the generic isLocked flag (inferno_fire_blast.c:90); I did not trace that the battle code refuses attacks by a locked monster, so this part is unverified.
  - Damage uses the card-data base ATK (GetOriginalAtk), which matches the printed 'original ATK'.
- **Suggestion:** Inflict 2400 damage (the Red-Eyes B. Dragon's original ATK) to your opponent; that Dragon cannot attack this turn.
  - New text: “Target 1 Red-Eyes B. Dragon you control; inflict 2400 damage to your opponent. It cannot attack this turn.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=OPP, amount=-2400)` → `LOCK_ATTACK(who=SELF, zone=MONSTERS, count=1, pick=True, duration=THIS_TURN, {name_contains=Red-Eyes B. Dragon, face_up_only})` — missing: No activation condition in v1 ('you control a Red-Eyes B. Dragon'). The attack lock is on another card and needs an until-end-of-turn duration; CANNOT_ATTACK only applies to the card itself. The 2400 is a fixed number, which is exact because it is the card's original ATK.
  - Why: The 2400 burn is the signature and the only effect; it is the card's design.
  - Notes: Works today (spell_effects/inferno_fire_blast.c, dispatch at spell_effect_dispatch_cases.inc:482). The attack lock relies on the generic isLocked flag and was not traced in the battle code (inferno_fire_blast.c:90). Confirm the Dragon's name string matches name_contains before use.

### 1138 — Gravekeeper's Watcher

`GRAVEKEEPERS_WATCHER` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Other] From your hand, selecting this card on the hand menu sends it to the Graveyard and shows its text. It does not negate or destroy any opponent activation. — *Only via the hand-card selection path (code_8043EF4_hooks.c:722-724, handler at code_8043EF4_hooks.c:511); the card must be in an active-duelist hand slot.*
  - Note: Not converted in the implementation pass: missing building block TRIG_FROM_HAND (ON_OPP_ACTIVATE needs the owner face-up on the field); current C behaviour kept (status not recorded in the notes; C in src_custom/activated_effects/gravekeepers_watcher.c).
- **Differs from print:**
  - No negation of the opponent's Spell/Trap or monster-effect activation: no ON_CARD_ACTIVATE hook exists (gravekeepers_watcher.c:47 comment: 'negate activation + destroy activated card not wired').
  - No response window on the opponent's turn: the only path is the active duelist's own hand selection.
  - The printed destroy of the negated card never happens.
  - Reachability on the opponent's turn was not confirmed; the hand menu handler may only run on the player's own turn.
- **Suggestion:** When your opponent activates a Spell: you can send this card from your hand to the Graveyard; negate that Spell and destroy it.
  - New text: “When your opponent activates a Spell: You can send this card from your hand to the GY; negate that Spell and destroy it.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — missing: Sending this card from the hand as a cost is not expressible (v1 costs are LP only). ON_OPP_ACTIVATE is defined for field cards and does not say it works from the hand. It sees Spell activations only, so the printed Trap and monster-effect cases are cut.
  - Why: Negating the opponent's Spell is the printed effect that matters; the current card does nothing, so this is an ADD.
  - Notes: No working effect today: the hand path only sends the card to the GY and shows its text (code_8043EF4_hooks.c:722, gravekeepers_watcher.c:35); there is no ON_CARD_ACTIVATE hook, and the negation is marked not wired (gravekeepers_watcher.c:47). Reachability on the opponent's turn was not confirmed.

### 1139 — Reasoning

`REASONING` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] The opponent declares a Level 1-12 (when you activate, the AI picks a random Level; when the AI activates, you pick with Left/Right and A, default 4). You excavate from the top of your Deck until a Normal or Effect monster is found: if its Level matches, everything excavated goes to the GY; otherwise that monster is Special Summoned and the other excavated cards go to the GY. — *Needs at least one card left in the activating duelist's Deck; no LP cost.*
- **Differs from print:**
  - Eligible monsters are any COLOR_NORMAL or COLOR_EFFECT monster (reasoning.c:31-38). The printed 'can be Normal Summoned/Set' is not checked, so Effect monsters that cannot be Normal Summoned are included.
  - If the matched-level monster cannot be summoned (no free zone or Archlord Kristya lock), it is sent to the GY and no summon happens (reasoning.c:141-144).
  - Non-monster excavated cards go to the GY through GraveyardExpand_PushTurn (reasoning.c:129); the deck pointer simply advances.
- **Suggestion:** Opponent declares a Level; excavate until a monster is found; if its Level matches, send all to the GY, otherwise Special Summon it.
  - New text: “Opponent declares a Level (1-12). Excavate until a monster is found: if its Level matches, send all to the GY; else Special Summon it.”
  - Skeleton: **ACTIVATE** → `EXCAVATE(who=SELF, zone=DECK, count=1, {card_kind=MONSTER})` → `SPECIAL_SUMMON(from=DECK, count=1, {card_kind=MONSTER})` — missing: No EXCAVATE step. The opponent's Level declaration (1-12) is a choice by the other duelist, which v1 has no shape for. The outcome depends on comparing the Level, which needs a condition.
  - Why: The excavate-and-summon-or-send is the only effect and the card's identity.
  - Notes: Works today (reasoning.c:174, high confidence). Eligible monsters are any Normal or Effect monster (reasoning.c:31-38), so the 'can be Normal Summoned/Set' print is not checked. When you activate, the AI picks a random Level; when the AI activates, you pick with Left/Right and A (default 4).

### 1140 — Rite of Spirit

`RITE_OF_SPIRIT` · Trap (subtype unknown) · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Activate] [NOT REACHABLE IN GAME] Code body would Special Summon the first Gravekeeper monster found in the trap controller's Graveyard (face-up), or just destroy the trap if no monster zone is free, then destroy this trap. — *Body requires a free monster zone and no Archlord Kristya lock; the trap is not wired so no activation check runs.*
  - Note: Implemented as a skeleton entry (TRAP_ON_OPP_TURN_START).
- **Differs from print:**
  - Not wired: src_custom/trap_effect_hooks.c:616 'TODO: wire RITE_OF_SPIRIT in trap dispatcher'; trapEffect=0 so CheckTrapActivationConditions__Hook returns FALSE for it (trap_effect_hooks.c:74-77); no case in spell_effect_dispatch_cases.inc; EffectRITE_OF_SPIRIT has no caller. In game the card does nothing.
  - Necrovalley immunity is not implemented: the body has no check for it.
  - Target choice is replaced by 'first Gravekeeper found' (rite_of_spirit.c:52-54 and expanded scan at 45-51): no player choice.
- **Suggestion:** Activate: Special Summon 1 Gravekeeper monster from your Graveyard.
  - New text: “Special Summon 1 Gravekeeper monster from your Graveyard.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_kind=MONSTER, name_contains=Gravekeeper})` — v1
  - Dropped: Immunity to Necrovalley (the body has no check; not a v1 condition)
  - Why: The GY Gravekeeper revival is the only effect and is buildable as an ACTIVATE Trap.
  - Notes: No working effect today: the trap is not wired (trap_effect_hooks.c:616 TODO; no dispatch case; EffectRITE_OF_SPIRIT has no caller). The target is a first match, not a pick. Trap subtype is unknown in the dossier; assumed a Normal Trap window.

### 1141 — Royal Tribute

`ROYAL_TRIBUTE` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] If you control Necrovalley, every monster in both players' hands is sent to the Graveyard (your hand first, then the opponent's), then this spell is destroyed. — *Needs Necrovalley in your Spell/Trap row (face-down counts; check uses requireFaceUp=FALSE); no LP cost.*
- **Differs from print:**
  - The Necrovalley check (royal_tribute.c:24) searches the Spell/Trap row through Duel_FindBackrowCard. If Necrovalley sits in a separate Field Spell zone, this would fail. Other Necrovalley checks in the repo use the same backrow form (e.g. card_passives/blue_eyes_chaos_max_dragon.c:40), so this matches the repo's convention but was not verified in game.
- **Suggestion:** If you control Necrovalley, both players discard every monster in their hands.
  - New text: “If you control Necrovalley: Both players discard any monsters in their hands.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=BOTH, count=ALL, {card_kind=MONSTER})` — missing: No activation condition in v1 ('you control Necrovalley'). DISCARD takes no filter and is random; the step needs a monster-only filter and an 'all' count.
  - Why: The monster discard is the only effect and the card's identity.
  - Notes: Works today (royal_tribute.c:75). The Necrovalley check searches the Spell/Trap row (Duel_FindBackrowCard, royal_tribute.c:24), matching the repo convention; it may not see a separate Field Spell zone, which was not verified in game.

### 1142 — Salvage

`SALVAGE` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Adds 2 different WATER monsters with 1500 or less ATK from your Graveyard to your hand (you pick both from a deck-menu list; the AI takes the first two in GY order), then destroys this spell. — *Needs the expanded graveyard enabled (default on), at least 2 empty hand slots, and at least 2 eligible Graveyard monsters; no LP cost.*
- **Differs from print:**
  - Hard-requires the expanded graveyard: CanActivateSalvage returns FALSE when GraveyardExpand_IsEnabled() is off (salvage.c:103-104). Default is TRUE (configs/runtime.c:48), so this only matters if the setting is changed.
  - The 'Target' is a deck-menu pick, not a targeting interaction; the two picks must be different cards (salvage.c:214, 'excludeGyIndex').
- **Suggestion:** Add 2 different WATER monsters with 1500 or less ATK from your Graveyard to your hand.
  - New text: “Add 2 WATER monsters with 1500 or less ATK from your Graveyard to your hand.”
  - Skeleton: **ACTIVATE** → `ADD_FROM_GY(count=2, {card_kind=MONSTER, attribute=WATER, atk_max=1500})` — v1
  - Why: The two-monster Graveyard recovery is the only effect and fits ADD_FROM_GY with count 2.
  - Notes: Works today (salvage.c:240). Behaviour change: today the player picks both from a menu, while ADD_FROM_GY takes the first two matches (no menu). Requires the expanded graveyard, which is on by default (CanActivateSalvage, salvage.c:103-104). The two first matches are distinct cards, so the 'different' rule holds.

### 1143 — Silent Swordsman LV3

`SILENT_SWORDSMAN_LV3` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Effect menu] Sends this card from the field to the Graveyard and Special Summons 1 Silent Swordsman LV5 from your hand (or else from your Deck). — *Needs a free monster zone in your row, Archlord Kristya not locking summons, and LV5 in hand or Deck; no LP cost. No Standby Phase check and no 'not the turn it was summoned' check.*
  2. [Continuous (rule)] While on the monster row, this card cannot be targeted by the opponent's harmful targeted effects (a target immunity shared with Blue-Eyes Chaos MAX Dragon); this is immunity, not a Spell-only negation.
  - Note: Implemented as a skeleton entry (ON_STANDBY).
- **Differs from print:**
  - The printed 'negate your opponent's Spell effects that target this card' is not implemented as a negation; the target immunity (effect 2) is broader (all harmful targeted effects, not only Spells) and does not negate anything.
  - No Standby Phase timing: the ignition can be used any time it appears in the Effect menu (silent_swordsman_lv3.c:70-73 comment says the standby/summon-turn gate needs hooks).
  - The 'cannot activate the turn it was Summoned or flipped' restriction is not enforced.
  - Player Effect-menu gate (src_custom/monster_effect_hooks.c:2198-2394) fails for this card, so a human player's Effect menu appears unable to use the ignition. Only the AI helper (src/duel/ai.c:5692) reaches it. Verify in game.
- **Suggestion:** Standby Phase: send this card to the GY; Special Summon 1 Silent Swordsman LV5 from your hand or Deck.
  - New text: “Standby Phase: You can send this face-up card to the GY; Special Summon 1 Silent Swordsman LV5 from your hand or Deck.”
  - Skeleton: **ON_STANDBY** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=False, {card_id=SILENT_SWORDSMAN_LV3, face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=SILENT_SWORDSMAN_LV5})` — missing: The 'from hand or Deck' fallback needs a conditional step (a second DECK step would summon twice). The 'you can' prompt needs an optional flag, since ON_STANDBY is automatic.
  - Dropped: Negate the opponent's Spell effects that target this card (printed; not implemented as a negation in code); Target immunity from the opponent's harmful targeted effects (CONTINUOUS_RULE; shared with Chaos MAX; it is immunity, not a negation)
  - Why: The LV5 summon is the archetype's evolve chain, which LV5 and LV7 rely on, so it is the signature.
  - Notes: The summon route is gate-blocked (monster_effect_hooks.c:2198-2394): a human cannot use the Effect-menu ignition today, so the signature does not work in game yet. The target immunity does work today and is the alternative keep if the designer wants a working effect now. The Standby trigger makes the 'not the turn it was summoned or flipped' restriction automatic.

### 1144 — Silent Swordsman LV5

`SILENT_SWORDSMAN_LV5` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] While in a monster zone, this card is unaffected by Spell effects (all Spell effects, not only the opponent's).
  2. [Effect menu] Sends this card from the field to the Graveyard and Special Summons 1 Silent Swordsman LV7 from your hand (or else your Deck). — *Needs a free monster zone in your row, Archlord Kristya not locking summons, and LV7 in hand or Deck; no LP cost. No direct-attack or Standby condition is checked.*
  - Note: Implemented as a skeleton entry (ON_STANDBY).
- **Differs from print:**
  - The printed Standby Phase trigger after a direct attack is not implemented. The ignition in code has no battle-damage or Standby check (silent_swordsman_lv5.c:59-75), so it can be used at any time.
  - The Spell immunity covers all Spell effects, not only the opponent's (torpedo_fish.c:23 list).
  - Player Effect-menu gate (src_custom/monster_effect_hooks.c:2198-2394) fails for the ignition, so a human player's Effect menu appears unable to use it. Only the AI helper (src/duel/ai.c:5692) reaches it. Verify in game.
- **Suggestion:** Standby Phase: send this card to the GY; Special Summon 1 Silent Swordsman LV7 from your hand or Deck.
  - New text: “Standby Phase: You can send this face-up card to the GY; Special Summon 1 Silent Swordsman LV7 from your hand or Deck.”
  - Skeleton: **ON_STANDBY** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=False, {card_id=SILENT_SWORDSMAN_LV5, face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=SILENT_SWORDSMAN_LV7})` — missing: The 'from hand or Deck' fallback needs a conditional step. The printed condition 'after this card inflicts battle damage by direct attack' is not a v1 condition, so the trigger is simplified to any Standby Phase.
  - Dropped: Unaffected by the opponent's Spell effects (CONTINUOUS_RULE; the code grants immunity to all Spells via torpedo_fish.c:23); Direct-attack battle-damage condition on the Standby trigger (not in v1)
  - Why: The LV7 summon is the evolve chain's next step, so it is the signature; LV7 relies on it.
  - Notes: The ignition is gate-blocked (monster_effect_hooks.c:2198-2394), so the signature does not work for a human player today. The current ignition has no direct-attack or Standby check, so the new Standby trigger is a change from the code. Silent Magician LV8 keeps the same Spell immunity, so it is not lost from the family.

### 1145 — Silent Swordsman LV7

`SILENT_SWORDSMAN_LV7` · Effect Monster · **One effect today — swap suggested**

- **Summon procedure:** Cannot be Normal Summoned/Set; must be Special Summoned by Silent Swordsman LV5 (the LV5 ignition performs the Special Summon). No general summon-restriction hook was found that enforces the Normal Summon/Set ban or the 'cannot be Special Summoned by other ways' clause.
- **In-game now (1):**
  1. [Continuous (rule)] While in a monster zone, this card is unaffected by Spell effects. This is not printed on LV7; it comes from the shared Torpedo Fish list.
  - Note: Implemented as a skeleton entry (ON_OPP_ACTIVATE).
- **Differs from print:**
  - 'Negate all Spell effects on the field' is not implemented: silent_swordsman_lv7.c:6-13 returns FALSE from CanActivate and the Activate body only shows text.
  - The Normal Summon/Set ban and the 'cannot be Special Summoned by other ways' clause are not enforced by any restriction hook found; the only summon path is the LV5 ignition.
  - The Spell immunity (effect 1) is granted although the printed text does not include it.
- **Suggestion:** When your opponent activates a Spell: negate it and destroy it (once per turn).
  - New text: “When your opponent activates a Spell: Negate it and destroy it.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — v1
  - Dropped: Spell immunity (CONTINUOUS_RULE from torpedo_fish.c:24; not printed on LV7)
  - Why: The printed effect is a Spell negation; the card's working effect is an unprinted immunity, so the printed negation is added.
  - Notes: The printed effect is a continuous negation of all Spell effects on the field; v1 ON_OPP_ACTIVATE is per activation and sees only the opponent's Spells, so the simplified version is a change. Not built in code (silent_swordsman_lv7.c:6-13 returns FALSE). Summon procedure (Normal Summon/Set ban; LV5-only summon) is not counted as an effect and is not enforced in code.

### 1146 — Twister

`TWISTER` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Pays 500 LP (waived while Spell Economics is active), then you pick 1 face-up Spell or Trap in either player's Spell/Trap row (not Twister itself) and destroy it (sent to its owner's GY); the AI picks the first valid one. — *Activation needs the activating duelist to have at least 500 LP (or Spell Economics) and at least one valid target in the Spell/Trap rows; cost is charged during resolution.*
- **Differs from print:**
  - The 500 LP cost is charged during resolution (twister.c:159-162), and the cost is kept if target selection is cancelled (CancelTwisterTargeting, twister.c:102-107). Matches 'pay, then target' but worth knowing.
  - Only the two Spell/Trap rows are scanned (twister.c:50), so the target scope is limited to face-up cards in those rows.
- **Suggestion:** Pay 500 LP, then destroy 1 face-up Spell or Trap on the field (not Twister itself).
  - New text: “Pay 500 LP, then target 1 face-up Spell/Trap on the field; destroy that target.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-500)` → `DESTROY(who=BOTH, zone=SPELL_TRAP, count=1, pick=True, {face_up_only, exclude_self})` — v1
  - Why: Pay-500-LP-then-destroy is the only effect and fits v1 as an LP cost plus a picked DESTROY.
  - Notes: Works today (twister.c:176). The Spell Economics waiver of the LP cost is an outside condition and is not printed, so it is not in new_text. Cancelling the target after paying keeps the LP (CancelTwisterTargeting, twister.c:102-107), which matches the print.

### 1147 — White-Horned Dragon

`WHITE_HORNED_DRAGON` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] When placed on the field by a summon, banishes up to 5 Spell cards from the opponent's Graveyard (scanning from the top, no player choice) and gives this card +1 temporary ATK stage per card banished. — *Needs at least 1 Spell in the opponent's Graveyard; no cost.*
  2. [Effect menu] Same banish-and-stage effect from the Effect menu: banishes up to 5 Spell cards from the opponent's Graveyard and gives this card +1 temporary ATK stage per card banished. — *Needs at least 1 Spell in the opponent's Graveyard; the usage gate is always TRUE (no once-per-turn enforced).*
  - Note: Implemented as a skeleton entry (ON_SUMMON).
- **Differs from print:**
  - The printed +300 ATK per banished card is not implemented: the code adds +1 temporary ATK stage per card (white_horned_dragon.c:101-102 and 128-129). The ATK value of one stage was not verified; the code comment says '~500 ATK each, not exact +300'.
  - No targeting: the code banishes automatically from the top of the opponent's Graveyard instead of letting the player choose up to 5 targets.
  - The ignition (effect 2) is not printed on the card. It is reachable through the Effect menu, which the player gate appears to block (src_custom/monster_effect_hooks.c:2198-2394); only the AI helper (src/duel/ai.c:5692) reaches it. Verify in game.
  - The code comment at white_horned_dragon.c:79 says 'OPT', but the usage gate is EFFECT_USAGE_NONE, so no once-per-turn limit is enforced.
- **Suggestion:** When Normal or Special Summoned: banish up to 5 Spell cards from the opponent's Graveyard; this card gains ATK per card banished.
  - New text: “When this card is Normal or Special Summoned: Banish up to 5 Spells from your opponent's GY; gain 1 stage (500 ATK) per card.”
  - Skeleton: **ON_SUMMON** → `BANISH(who=OPP, zone=GRAVEYARD, count=5, pick=False, {card_kind=SPELL})` → `STAGE(who=SELF, stages=PER_BANISHED, target=THIS card, {card_id=WHITE_HORNED_DRAGON})` — missing: STAGE cannot take 'one stage per card banished by the previous step' (STAGE_PER_COUNT counts the whole Graveyard, not the banished cards, and runs before the banish, so the up-to-5 cap is lost).
  - Dropped: Effect-menu ignition duplicate of the same banish-and-stage (IGNITION; not printed; gate-blocked)
  - Why: The on-summon banish-and-grow is the printed effect and the only one the card should keep.
  - Notes: Printed +300 ATK per card becomes 1 stage (500) per card; this overshoots by 200 per card. The code gives temporary stages (white_horned_dragon.c:101-102, 128-129), while the print is permanent. ON_SUMMON works today (white_horned_dragon.c:109). The ignition is reachable only through the AI helper (ai.c:5692) because of the Effect-menu gate.

