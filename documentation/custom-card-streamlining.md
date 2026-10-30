# Custom Card Streamlining (IDs 801+)

Every custom card past ID 800 that is in the default ROM build (the 206-card keep list,
`CUSTOM_CARD_KEEP_LIST=1`), with what its effects do **in-game today** (read from the C code, not
the printed text) and a suggestion to cut it down to **one effect** that the effect skeleton system
([`effect-data-system.md`](effect-data-system.md)) can build without per-card C.

---

## Index

- [Summary](#summary)
- [How to read an entry](#how-to-read-an-entry)
- [Engine-wide findings](#engine-wide-findings)
- [Cards](#cards)

## Summary

| Verdict | Cards |
|---|---:|
| Split | 88 |
| Already one effect | 85 |
| Needs an effect | 21 |
| No effect | 6 |
| One effect today — swap suggested | 6 |
| **Total** | **206** |

Suggested one-effect versions that the v1 skeleton vocabulary can express as written: **54 / 206**.
The rest need a vocabulary addition (named in each entry's *missing* line) or a bespoke escape hatch.

## Engine-wide findings

Found while reading the 206 cards' code. **Confirmed** = checked in the code by the orchestrator;
**Likely** = consistent code reading by the research pass, not reproduced in-game. Nothing here was run
in an emulator.

### Fixed on this branch

| Finding | Effect | Fix |
|---|---|---|
| **Effect registry index lived in ROM** (confirmed) | `effect.c` built its card/event index at runtime into `APPEND_DATA` statics. `.append_data` is linked at `0x09800000` (ROM), so writes were dropped and every lookup read zeros. `Effect_TryActivate`, `Effect_QueryShouldActivate` and `Effect_DispatchEvent` never found anything: all 55 JSON scripts and all 32 hand-authored event rows were dead. Cards with no legacy fallback (Upstart Goblin) did nothing; Skyscraper's damage-step boost, Amazoness Village, Aroma Garden, Dark Magical Circle, Harpies' Hunting Ground and Ancient Gear Castle event effects never ran. | Index is now generated at build time as const data (`tools/generate_effect_scripts.py` → `effect_registry.inc`). |
| Voice generator rejected trimmed cards (confirmed) | `make` failed on `GRANADORA`; the committed voice table also held stale pre-trim card ids that pointed at unrelated cards (Marik / Strings / Serenity attack lines). | Removed-stub cards resolve to the never-matching `0xFFFF`. |

### Open — systemic

| Finding | Status | Where |
|---|---|---|
| **237 non-const `APPEND_DATA` variables in 141 files.** Same ROM problem as the registry: any that are written at runtime silently keep their initial value (e.g. Coffin Seller leave mask, Light Spiral re-entry guard, Exchange of the Spirit used flag, Harpies' Feather Storm init flag, Tour of Doom pending block, `sEffectEventsInited`). | Confirmed (placement); per-variable impact not audited | `grep -rn APPEND_DATA src_custom` (non-const) |
| **Special Summon flag overload (`zone->unk4`).** Every Special Summon sets `unk4 = 2`. `TryUnlockUnk4MarkedExtraAttack` unlocks a second attack for any attacker with `unk4 >= 2`, so a Special Summoned monster likely gets one extra attack. The same value makes `unk4 == 0` on-summon gates never fire for Special Summoned copies (Dark Magician of Destruction, Deep-Eyes, Dragon Spirit of White, El Shaddoll Construct, Reptilianne Hydra, Harpie Perfumer, Junk Warrior popup). `unk4` is also reused for Venom counters, Arcana coin state and a cannot-attack mark. | Likely, high impact | `duel_helpers.c` InitMonsterZone, `card_passives/extra_attack_unk4.c` |
| **Once-per-turn for monster effects.** Custom monsters default to `EFFECT_USAGE_NONE`, so `CanUseMonsterEffect` never limits them; the only limit is `lock_after_activation` (`isLocked`), which also stops the monster attacking. `effectUsedThisTurn` is never cleared at a turn boundary, so `EFFECT_USAGE_ONCE_PER_TURN` acts as once per placement. | Confirmed (code) | `monster_effect_usage.c` |
| **Effect-menu ID whitelists.** Whether the *Effect* command works is decided by two hand-maintained ID lists and an if/else `CanActivate` chain in `MonsterActionMenu__Replacement` / `CanActivateMonsterEffect`. Face-up monsters not on the list cannot use their effect (only flip-activation from face-down works), and cards with `monsterEffect = 0` that are not listed never run their effect at all (Vision HERO Faris / Gravito / Increase, Blue-Eyes Solid Dragon, Brionac). Several `CanActivate*` gates are never called. | Confirmed | `monster_effect_hooks.c` ~1023, ~2201, ~2339 |
| **Fixed-side hard-codes.** Effects that either duelist can own test fixed rows (`OPPONENT_BACKROW`, `PLAYER_MONSTER_ROW`) instead of the controller's opponent, so they misbehave when the AI controls the card. Confirmed for Amazoness Archer (1200 damage hits the AI itself on its own turn); likely for D-HERO Celestial, D-HERO Blade Master, Zaborg, Caius, Mobius. | Mixed | per-card files |
| **Field spells that leave the field.** Activating The Sanctuary in the Sky or A Legendary Ocean sends the card to the GY (only Skyscraper and Divine Sanctuary stay), but the Agents, Celestial Knightlord Parshath, The Sacred Waters in the Sky and Tornado Wall test for the card in the backrow — so their *while Sanctuary/Umi is on the field* clauses only work while it sits there **set face-down**. | Confirmed | `field_spell_effect_hooks.c:192-200` |
| **Continuous traps go to the GY.** `Duel_ActivateContinuousTrapPreamble` flips the trap and then destroys it, so Eternal Soul and Amazoness Onslaught act once. | Likely | `duel_helpers.c` ~3454 |
| **One-shot temp-stage boosts vanish.** Effects that add a temp stage once (Deep-Eyes, Evil HERO Dark Gaia, Arcana Force I) are wiped by `ResetTempStagesForAllCards` on the next permanent scan. | Likely | `permanent_effect_hooks.c` ~1386 |
| **Missing Fusion recipes.** `gFusionRecipes` has no rows for El Shaddoll Construct, El Shaddoll Winda, Evil HERO Dark Gaia, Evil HERO Darkest Knight, Dark Magician of Destruction, so they cannot be Fusion Summoned and their post-fusion hooks never run. | Confirmed | `fusion_recipes.c` |

### Open — per card (no logic reachable in-game)

Update on this branch: the six pilot cards now work through skeleton entries in `tools/effect_scripts_manifest.json` (no per-card C): Blue-Eyes Alternative White Dragon, Doom Virus Dragon, Vision HERO Increase, Reptilianne Gardna, Stardust Dragon and Gravekeeper's Chief. Items marked *now working* are no longer unreachable.

Imperial Tombs of Necrovalley, Infinite Impermanence, Solemn Judgment, Venom Burn, Lightsworn Aegis,
Lightsworn Judgment (trap bodies exist, never dispatched — `trapEffect = 0`); Maxx "C", Stardust Dragon *(now working: skeleton entry)*,
Reptilianne Gardna *(now working: skeleton entry)*, Gravekeeper's Spiritualist (stubs); Super Polymerization (no body); Lightsworn Barrier
(called with a NULL defender, returns immediately); Judgment Dragon, Doom Virus Dragon *(now working: skeleton entry)* (no own effect before);
Scapegoat (token id is a removed card); Red-Eyes Black Dragon Sword, Rocket Hermos Cannon, Reaper Scythe,
Red Gadget (their partner cards are trimmed by the keep list); Gladiator Beast Attorix (name copy writes a
card id into a 1-bit field); Seal of Orichalcos (+500 applies to **both** sides — controller check commented
out as a debug leftover, `code_803F02C_hooks.c` ~938).


## How to read an entry

- **In-game now** — every distinct effect the code runs today, with its trigger. Summon procedures (Fusion
  materials, *cannot be Normal Summoned*) are listed separately and are not counted as effects.
- **Differs from print** — printed text the code does not do, or does differently.
- **Suggestion** — the one effect to keep, its new card text, and the skeleton it maps to
  (trigger → steps). *v1* means the current vocabulary can express it; otherwise *missing* says what is needed.
- **Dropped** — effects removed by the split; **Spin-off** — a dropped effect worth giving to another card.
- Numbers: the engine moves ATK/DEF in **stages of 500**, so odd values are rounded (noted per card).

## Cards

### 801 — Blue-Eyes Shining Dragon

`BLUE_EYES_SHINING_DRAGON` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Automatic Special Summon from hand. When a Blue-Eyes Ultimate Dragon is on the controller's monster row and a Shining Dragon is in that duelist's hand, the BEUD is sent to the GY and the Shining is Special Summoned into its zone (locked). Runs with no player choice at every permanent-effect scan, active duelist checked first, for either side. The Shining card in hand is cleared (not sent to GY). Only one Shining may be on the field at a time.
- **In-game now (2):**
  1. [Continuous (stats)] Gains +500 ATK and +500 DEF for each Dragon-type card the controller has in its monster zones and in hand; the Shining itself counts while on the field. Recomputed on every permanent-effect scan (temp stages are reset first). — *Shining is in a monster zone (face-up). Counts Dragons in the controller's monster row and hand, not the GY.*
  2. [Continuous (rule)] Cannot be targeted by harmful card effects (either side) while on the monster row. The code blocks the effect outright; there is no Quick Effect prompt and no negate choice.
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

### 802 — Blue-Eyes Chaos Max Dragon

`BLUE_EYES_CHAOS_MAX_DRAGON` · Ritual Monster · **Split (2 → 1)**

- **Summon procedure:** Ritual Summoned only through Chaos Form (spell_effects/chaos_form.c). The Ritual monster is in hand and its name contains 'Chaos' or 'Black Luster Soldier' (Chaos Max qualifies). Tributes must sum to exactly its Level 10 from the controller's field monsters, its hand monsters (other than the ritual card), and banished GY substitutes Blue-Eyes White Dragon or Dark Magician. Without GraveyardExpand only the top GY card is used. If no monster zone is empty, at least one field monster must be tributed. The card is then Special Summoned from hand.
- **In-game now (2):**
  1. [Continuous (rule)] Cannot be targeted by harmful card effects, and cannot be destroyed by effects routed through ClearZoneAndSendMonToGraveyard. Both are blocked for any source, not only the opponent's. — *Card is on a monster row (rows 1-2).*
  2. [Continuous (rule)] When this card's attack destroys a monster by battle, it deals 2 x (this card's ATK - the destroyed monster's DEF) as direct damage to the opponent. Applied as a battle-damage piercing rule. — *Only if the destroyed defender's GY flag is set. The code reads the defender's DEF stat and does not check that the defender was in Defense Position.*
- **Differs from print:**
  - 'Must be Ritual Summoned' has no Normal Summon/Set block in the code I read. No RITUAL_CARD check blocks normal summons, and CardRequiresSpecialSummonOnly does not list this card. Unverified gap.
  - Double piercing is applied whenever the defender is destroyed in battle, regardless of its position. The printed text says only a Defense Position monster. The code uses the defender's DEF even for an Attack Position defender.
  - The opponent-only wording is broader in code: the block applies to any source, including the controller's own effects and Duel_DestroyZone tributes (Chaos Form's tribute path calls Duel_DestroyZone, so a protected monster may stay on the field while the summon still goes through). Not tested.
  - Targeting immunity (cannot be targeted) is applied only while on a monster row (rows 1-2).
- **Suggestion:** Cannot be targeted by card effects, and cannot be destroyed by card effects (as a rule, while on the monster row).
  - New text: “Cannot be targeted by card effects. Cannot be destroyed by card effects.”
  - Skeleton: **RULE** flags: `UNTARGETABLE`, `CANNOT_BE_DESTROYED_BY_EFFECT` — v1
  - Dropped: Printed: inflict double piercing battle damage when attacking a Defense Position monster
  - Spin-off: Double piercing could move to a Chaos or Black Luster Soldier attacker once v1 has a DOUBLE_PIERCING flag (PIERCING alone is single damage).
  - Why: The protection is expressible with two existing RULE flags, already works in-game, and Magic Cylinder already checks this immunity. Double piercing would need a new flag.
  - Notes: The flags apply to any source, which matches the in-game behaviour but is broader than the printed opponent-only wording; v1 has no opponent-only flag. Chaos Form ritual procedure (Level 10 tribute sum, banished GY substitutes Blue-Eyes White Dragon or Dark Magician) is complicated and could be simplified.

### 803 — Kaibaman

`KAIBAMAN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Sacrifices Kaibaman (sent to GY) and Summons a Dragon from your hand into the same zone. The player picks the Dragon from hand; the AI takes the highest-ATK Dragon. The Dragon is locked and is not marked as a Special Summon. *(once per turn)* — *Kaibaman is face-up on the monster row and the owner's hand contains at least one Dragon-type card. Costs nothing else. The hand Dragon is removed with ClearZone (not sent to GY).*
- **Differs from print:**
  - No 'If this card is Summoned' trigger exists. No targeting and no ATK/DEF copy are implemented. The in-game card description (gDescription_Kaibaman, wired at generated/card_data_hooks.c:15579) has the copy-ATK text, which does not match the behaviour.
  - The effect is a sacrifice-and-replace ignition from the Effect menu, not an on-summon effect.
  - Once-per-turn is enforced by the generic ONCE_PER_TURN usage table (generated/card_data_hooks.c:1029, index 0x323) and MarkMonsterEffectUsed at monster_effect_hooks.c:1492.
- **Suggestion:** Sacrifice itself to Special Summon 1 Dragon from your hand (ignition, once per turn).
  - New text: “You can send this card to the GY; Special Summon 1 Dragon from your hand.”
  - Skeleton: **IGNITION** → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=False, {card_id=803, face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, pick=True, {card_kind=MONSTER, type=DRAGON})` — v1
  - Dropped: Printed only (not in-game): If this card is Summoned, target 1 face-up opponent monster and copy its original ATK/DEF
  - Why: The sacrifice-into-Dragon is the only working effect and it fits Kaibaman's Dragon support role. Copy-ATK would need a copy-stat step that v1 does not have.
  - Notes: Needs a Dragon in hand; the skeleton has no condition field, so the in-game check must be kept. The in-game description (gDescription_Kaibaman, generated/card_data_hooks.c:15579) still shows the copy text and needs replacing. Summoned Dragon gets no on-summon triggers today (unk4=0); a SPECIAL_SUMMON may trigger the Dragon's on-summon effect, so check. Summon goes into a free zone, not the same zone.

### 804 — Ultimate Offering

`ULTIMATE_OFFERING` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Turn start] A face-down Ultimate Offering flips face-up automatically at the start of its controller's turn (turn-effect sweep). A card set this turn is skipped (unk4 flag), and no player choice is involved. — *Trap is face-down in the controller's backrow and its just-set flag has aged to 0.*
  2. [Continuous (rule)] While face-up, after the controller's first monster placement of the turn (free), the controller may pay 500 LP to Normal Summon/Set one more monster from hand. Once per turn, after which the hand is locked again. *(once per turn)* — *Costs 500 LP (Duel_ChangeLp). Requires face-up Ultimate Offering on the active duelist's backrow, the extra-summon flag not yet used, and LP >= 500.*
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

### 805 — Wave Motion Cannon

`WAVE_MOTION_CANNON` · Continuous Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Activation places the card face-up as a continuous card and locks it (charged), and resets its counter to 0. No damage on activation. — *Normal spell-menu activation (the code does not check the phase itself).*
  2. [Turn start] At the start of each of its controller's turns, the counter (permStage) goes up by 1. This runs in the turn-effect sweep, and the card only ages on its owner's turn. — *Card is face-up and charged (isLocked).*
  3. [Activate] Selecting the charged card again deals 1000 x counter damage to the opponent (LP can reach 0) and sends the card to its controller's GY. Damage is passed as the trapLp argument to the trap-response window. — *Card is face-up and charged. The counter is the number of owner turn starts since activation.*
- **Differs from print:**
  - The 'During your Main Phase' condition is not checked in the card code. It relies on the spell menu.
  - The 'Standby Phase' count is actually the owner's turn start, which is the same count used by the sweep. Equivalent in practice, but not a literal Standby Phase.
  - A fire on the same turn as placement deals 0 damage (counter is 0) and still sends the card to the GY.
- **Suggestion:** Send this card to the GY to inflict 1000 damage to your opponent for each of your Standby Phases since activation.
  - New text: “Send this card to your GY: Inflict 1000 damage to your opponent for each of your Standby Phases since activation.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=SELF, zone=SPELL_TRAP, count=1, pick=False, {card_id=805, face_up_only})` → `CHANGE_LP(who=OPP, amount=-1000 x TURNS_SINCE_ACTIVATION (dynamic, NOT IN v1))` — missing: Per-card turn counter that persists across turns, and a dynamic damage amount (STAGE_PER_COUNT counts cards, not turns).
  - Dropped: ON_STANDBY counter tick (mechanism; folded into the damage as turns since activation); Charged/locked state after activation (placement mechanism only)
  - Why: The growing damage is the card's identity and is one printed effect (the send-to-GY is its cost). The counter is what v1 cannot do.
  - Notes: Research counts 3 in-game pieces; treated as one printed effect, so KEEP rather than SPLIT (judgement call). Fallback if the counter is not built: ACTIVATE, send to GY, inflict a fixed 1000 damage (fully expressible, but changes the card). The in-game 'Main Phase' check is only the spell menu. In-game damage is capped at 65535 and the counter is a u8.

### 806 — Soul Exchange

`SOUL_EXCHANGE` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] The card is destroyed (sent to GY) on resolution. If at least one unlocked opponent monster exists, a one-shot 'opponent tribute' flag is set (no targeting). — *Needs an unlocked monster on the opponent's monster row. If none exists, the flag is not set.*
  2. [Other] While the flag is set, the player can select an unlocked opponent monster on the cursor and tribute it. That monster goes to the opponent's GY, grants one tribute credit toward the next Tribute Summon, and clears the flag. Own monsters cannot be tributed while the flag is set. — *Flag set and target unlocked. Only one opponent monster per activation.*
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

### 807 — Mystical Space Typhoon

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

### 808 — Rare Metal Dragon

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

### 809 — Mask of Restrict

`MASK_OF_RESTRICT` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] While it is face-up, any tribute-requiring summon by either player is blocked (the monster cannot be Normal Summoned or Set using tributes). The code returns a block value (4) for any tribute summon while a face-up Mask of Restrict exists. — *Mask of Restrict is face-up in either backrow. Only applies when the summon requires at least one tribute after paying tributes from credits.*
  2. [Other] A face-down Mask of Restrict is flipped face-up when the AI attempts a tribute summon, and that AI attempt is blocked. The flip is the only code path for a face-down Mask of Restrict, except Executor Makyura. — *Mask of Restrict is face-down (a set zone). AI tribute summon action only.*
- **Differs from print:**
  - 'Neither player can Tribute cards' is narrowed to tribute-requiring summons. Effect-driven tributes (Soul Exchange's opponent tribute, Chaos Form's tribute) are not blocked.
  - A face-down Mask of Restrict does not block the human player's tribute summon in code (only a face-up one does, code_8043EF4_hooks.c:1103). No human flip path for a face-down Mask was found, except through Executor Makyura.
- **Suggestion:** While face-up, neither player can Tribute cards.
  - New text: “Neither player can Tribute cards while this card is face-up.”
  - Skeleton: **PERMANENT** → `BLOCK_TRIBUTE(who=BOTH)` — missing: A field-wide tribute ban action (v1 rule flags only apply to the card's own monster). Must also cover effect tributes if the printed 'cannot Tribute cards' wording is kept.
  - Dropped: AI-only flip of a face-down Mask when a tribute summon is attempted (activation mechanism, not printed)
  - Why: The tribute ban is the entire printed effect and is the signature. The flip is only how the trap activates in-game.
  - Notes: In-game the block applies only to tribute-requiring summons, not effect tributes (Soul Exchange, Chaos Form). A face-down Mask does not block the human player in code (only Executor Makyura flips it).

### 810 — Blue-Eyes Alternative White Dragon

`BLUE_EYES_ALTERNATIVE_WHITE_DRAGON` · Effect Monster · **Needs an effect (none works today)**

- **Summon procedure:** Special Summoned from hand by revealing Blue-Eyes White Dragon in hand. Player selects the Alternative White Dragon in hand while a Blue-Eyes White Dragon is also in hand and a monster zone is empty. The BEWD is flipped face-up (revealed) and stays in hand; the Alternative card is then Special Summoned (code_8043EF4_hooks.c:565-567 calls TrySpecialSummonBlueEyesAlternativeWhiteDragonFromHand).
- **In-game now:** nothing (no reachable effect code).
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): IGNITION, once per turn: destroy 1 face-up monster your opponent controls (the player picks it with the cursor on their own turn); using it locks the monster for the turn (lock_after_activation), so it cannot attack; its old bespoke code was removed.
- **Differs from print:**
  - The 'Once per turn: target 1 monster your opponent controls; destroy it' effect is not wired to this card. Its implementation is in activated_effects/blue_eyes_alternative_ultimate_dragon.c:126-204, but that code is keyed to BLUE_EYES_ALTERNATIVE_ULTIMATE_DRAGON (0xE000+284), which is a removed-card stub (include/constants/custom_card_removed_stubs.h:290). This card has monsterEffect 0, so no destroy happens in game.
  - 'Once per turn' on the special summon is not enforced (no EffectOpt or usage flag in the summon function).
  - The name change to Blue-Eyes White Dragon on field and GY was not found in the code I read.
  - 'Cannot be Normal Summoned/Set' is not located as a block (same gap as 801 and 802).
- **Suggestion:** Once per turn: destroy 1 face-up monster your opponent controls (printed effect, not wired in-game today).
  - New text: “Once per turn: Destroy 1 face-up monster your opponent controls.”
  - Skeleton: **IGNITION** → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=True, {face_up_only})` — v1
  - Dropped: Printed: this card cannot attack the turn this effect is activated (turn-scoped restriction, not in v1); Printed: name becomes Blue-Eyes White Dragon on the field and in the GY (name copy, not in v1)
  - Why: The destroy is the printed effect; IGNITION gives the once-per-turn limit for free. The existing destroy code (activated_effects/blue_eyes_alternative_ultimate_dragon.c) is keyed to a removed-card stub and is not reachable.
  - Notes: Summon procedure (reveal Blue-Eyes White Dragon from hand, once per turn) is complicated and is not enforced in-game; could be simplified to a plain reveal-and-Special-Summon. The printed 'cannot attack' clause could return as a per-turn rule if the designer wants it.

### 811 — Seal of Orichalcos

`SEAL_OF_ORICHALCOS` · Field Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Activation sets the custom Seal of Orichalcos field (game field and gActiveCustomFieldSpellId / controller). No other activation effect runs.
  2. [Continuous (stats)] While the Seal field is active, every monster on the field gains +1 stage, which is +500 ATK and +500 DEF. The code applies this to BOTH players' monsters, not only the controller's. — *Seal field active (gActiveCustomFieldSpellId). Controller check is commented out.*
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

### 812 — Skill Drain

`SKILL_DRAIN` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Responds to activation] When a monster's ignition effect is activated, if a Skill Drain is in either backrow (face-up or face-down), the effect is negated. A face-down Skill Drain is flipped face-up and its controller pays 1000 LP. A face-up one negates for free. — *Pays 1000 LP only when flipping from face-down. The payer is the Skill Drain controller. There is no LP-sufficiency check before the payment.*
  2. [Continuous (rule)] While Skill Drain is face-up, the continuous and passive effects of face-up monsters on both monster rows do not apply (the permanent effect check returns FALSE for monster rows 1-2). Several individual monster cards also check IsSkillDrainActiveOnField themselves. — *Skill Drain face-up in either backrow.*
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

### 813 — Magic Cylinder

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

### 814 — Delinquent Duo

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

### 815 — Yata-Garasu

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

### 816 — Upstart Goblin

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

### 817 — Call of the Haunted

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
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, pick=True, position=ATTACK (NOT IN v1 args), {card_kind=MONSTER})` → `DESTROY(who=SELF, zone=SPELL_TRAP, count=1, pick=False, {card_id=817, face_up_only})` — missing: A trap window that opens on an opponent monster's action (v1 ON_OPP_ACTIVATE is Spell/Trap only), and a Attack Position argument for SPECIAL_SUMMON. The GY pick itself is supported.
  - Dropped: Printed only (not in-game): leave-the-field link (this card leaves the field, destroy that monster; that monster is destroyed, destroy this card)
  - Why: Reviving from the GY is the signature and already works in-game. The new text lets the player choose the GY monster, which the printed text says and the code does not do.
  - Notes: In-game the revived monster is always the top card of the GY (no choice). Trap window in code only opens for monster origins (trap_effect_hooks.c:295-306). Interrupted-attack retarget hooks (call_of_the_haunted_hooks.c) are extra behaviour not on the card.

### 818 — Swift Gaia The Fierce Knight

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

### 819 — Limiter Removal

`LIMITER_REMOVAL` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Sends the spell to the graveyard, then doubles the current ATK of every face-up Machine-type monster the activator controls at that moment (adds each monster's final ATK as an ATK delta). The affected monsters are marked for destruction. — *No cost. Only monsters on the activator's own monster row at activation time, and only if their final ATK is > 0. Monsters summoned later are not affected.*
  2. [End Phase] The Machine monsters marked by effect 1 are destroyed during the end-of-turn cleanup. — *Mask-based (gLimiterRemovalDestroyMask). Only the zones marked when the spell resolved are destroyed.*
- **Differs from print:**
  - None found. ATK doubling and end-of-turn destruction match the printed text. The doubling is done as an additive ATK delta (Riryoku mechanism), not as a dedicated 'until end of turn' flag.
- **Suggestion:** Double the ATK of all face-up Machine monsters you control; they are destroyed at the end of this turn.
  - New text: “Double the ATK of all face-up Machine monsters you control. They are destroyed at the end of this turn.”
  - Skeleton: **ACTIVATE** → `DOUBLE_ATK(who=SELF, count=ALL, {card_kind=MONSTER, type=MACHINE, face_up_only})` → `DESTROY(who=SELF, zone=MONSTERS, count=ALL, timing=END_OF_TURN (delayed, NOT IN v1), {card_kind=MONSTER, type=MACHINE})` — missing: A DOUBLE_ATK action (STAGE adds fixed 500s and cannot double), and a delayed end-of-turn destroy (delayed effects are not in v1).
  - Why: Doubling is the signature. The end-of-turn destruction is the printed drawback in the same sentence, so it is kept with the doubling as one effect.
  - Notes: Research counts 2 in-game effects (double, then end-phase destroy). Treated as one printed sentence, so KEEP rather than SPLIT (judgement call: dropping the drawback would make the card much stronger). Doubling is an additive ATK delta in-game (Riryoku mechanism). End-of-turn destruction is set in more than one place (turn_effect_hooks.c:486, code_803F02C_hooks.c:579/687).

### 820 — Reckless Greed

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

### 821 — Card Destruction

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

### 822 — Graceful Charity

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

### 823 — Imperial Order

`IMPERIAL_ORDER` · Continuous Trap · **Split (3 → 1)**

- **In-game now (3):**
  1. [Responds to activation] When the opponent activates a Spell while a face-down Imperial Order is in the trap owner's backrow, the Imperial Order flips face-up (continuous) and the triggering Spell's activation is blocked. — *Only for Spell-type origins, and only if the origin is not protected from negation. Face-down only.*
  2. [Continuous (rule)] While face-up in either backrow, no Spell card can be activated by either player, and ongoing spell effects are stopped where they check it (for example, Final Countdown does not age or win). — *Checked via IsImperialOrderNegatingSpell (imperial_order.c:49-56), which requires a face-up Imperial Order on either side and a Spell-type card.*
  3. [Turn start] At the Standby Phase of the Imperial Order controller's own turn, the controller must pay 700 LP. If they cannot, the card is destroyed and a message is shown. — *Mandatory: 700 LP paid from the active duelist's LP (not optional). Requires the face-up Imperial Order to be in the active duelist's backrow.*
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

### 824 — Royal Decree

`ROYAL_DECREE` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Responds to activation] When the opponent activates a Trap (or a Trap responds to an activation), a face-down Royal Decree in the relevant backrow flips face-up and the activation is blocked. — *Face-down only. The flip checks the trap owner's backrow (TryActivateRoyalDecreeOnTrapChain) or the responding player's backrow (TryActivateRoyalDecreeOnRespondingTrap).*
  2. [Continuous (rule)] While face-up in either backrow, no Trap card other than Royal Decree can be activated by either player. Mirror Wall and Wall of Revealing Light also check it for their own effects. — *IsRoyalDecreeNegatingTrap (royal_decree.c:16-24) is used by Duel_IsCardActivationBlocked for Trap-type cards (duel_helpers.c:3396).*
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

### 825 — Double Coston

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

### 826 — Final Countdown

`FINAL_COUNTDOWN` · Continuous Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] The activator pays 2000 LP and the card is placed face-up and locked as a continuous spell. Its turn counter is reset to 0. — *Activator must have >= 2000 LP (checked on activation). The LP cost is skipped while Spell Economics is face-up for the activator.*
  2. [Turn start] At each turn boundary, the counter of each face-up, locked Final Countdown is incremented. When a counter reaches 20, the card's owner wins (the opponent is declared the loser). — *Counter is skipped while Imperial Order is negating Spells. Ticks on both duelists' turn boundaries, starting from the next boundary after activation.*
- **Differs from print:**
  - None found in the win condition. Timing check from the code: the counter starts at 0 on activation and increments once per turn boundary. It reaches 20 at the start of the 21st turn, i.e., after 20 full turns, which matches the printed wording. Worth confirming in play.
- **Suggestion:** Pay 2000 LP. After 20 turns have passed (this turn counts as the 1st), you win the Duel.
  - New text: “Pay 2000 LP. After 20 turns have passed (this turn counts as the 1st), you win the Duel.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-2000)` → `WIN_AFTER_TURNS(count=20, who=SELF)` — missing: A persistent turn counter (counters are not in v1) and a WIN_DUEL outcome action. The LP cost is supported.
  - Why: The win condition is the signature, and the LP payment is its cost. The in-game ON_STANDBY tick is only how the counter runs, so it is folded into the one effect.
  - Notes: Research counts 2 in-game effects (activation, then countdown); treated as one printed effect (judgement call). The counter stops while Imperial Order is up. The counter reaches 20 at the start of the 21st turn, which matches the printed wording. Spell Economics removes the LP cost for its controller.

### 827 — Book of Moon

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

### 828 — Amazoness Tiger

`AMAZONESS_TIGER` · Effect Monster · **Split (3 → 1)**

- **In-game now (3):**
  1. [Continuous (stats)] ATK = 1100 + 400 x the number of Amazoness-named monsters on its side of the field (the Tiger counts itself, and face-down Amazonesses also count), so it is 1500 ATK alone. DEF stays 1500. Result is clamped by Duel_ClampStat.
  2. [Continuous (rule)] While a face-up Amazoness Tiger is on a side, the opposing player cannot attack any face-up Amazoness monster on that side other than the Tiger itself. — *Checks the Tiger on the same fixed monster row as the target; only face-up targets are protected.*
  3. [Continuous (rule)] Only one face-up Amazoness Tiger per side. When a Tiger is placed face-up, any other face-up Tiger on that side is destroyed (the newly placed one stays). On later field changes, the first face-up Tiger found (lowest column) stays and any other face-up Tiger on that side is destroyed. — *Uniqueness counts only face-up Tigers (IsTigerUniquenessActive). Destroyed cards go to their controller's GY. Shows effect text type 2 on the placement path.*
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

### 829 — Confiscation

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

### 830 — Zaborg the Thunder Monarch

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

### 831 — Polymerization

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

### 832 — Cyber Dragon

`CYBER_DRAGON` · Effect Monster · **No effect (stat card)**

- **Summon procedure:** Printed: may be Special Summoned from hand if only the opponent controls a monster. Implemented as a tribute waiver: if the turn player controls no monsters and the opponent controls at least one, Cyber Dragon (Level 5, normally 1 tribute) is summoned with 0 tributes (tribute_hooks.c:72-87, used in GetBaseRequiredTributes and GetNumRequiredTributesForHandSlot).
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - Special Summon from hand is not implemented. The condition only removes the tribute requirement for a normal summon from hand (tribute_hooks.c:114 and 172). No CYBER_DRAGON special-summon path was found by grep.
  - Other cards refer to Cyber Dragon as their own effects (not this card's effects): Attack Reflector Unit destroys a Cyber Dragon by exact ID (trap_effects/attack_reflector_unit.c:22); Photon Generator Unit matches Cyber Dragon by name substring (spell_effects/photon_generator_unit.c:26-34); Overdragon material check (fusion_duel.c:335); Twin/End Dragon fusion recipes (exact ID).
- **Suggestion:** None. Plain Level 5 monster; its printed Special Summon condition is a summon procedure.
  - New text: “No effect.”
  - Skeleton: — — v1
  - Why: The only printed text is a Special Summon condition, which is a procedure (rule 3), not an effect. With no effect it is a beatstick.
  - Notes: Current code implements a Normal Summon tribute waiver, not the printed Special Summon from hand. The designer should decide whether to implement the procedure as printed. Cyber Dragon is also matched by exact ID (Twin/End recipes, Attack Reflector) and by name substring (Photon Generator); those checks are not this card's effect but the rewrite must keep them.

### 833 — Cyber Twin Dragon

`CYBER_TWIN_DRAGON` · Fusion Monster · **Already one effect**

- **Summon procedure:** Fusion Summon: Cyber Dragon + Cyber Dragon (fusion_recipes.c:50). Material matching is an exact card ID, so Proto-Cyber Dragon is not accepted.
- **In-game now (1):**
  1. [Continuous (rule)] Gets one extra attack per turn. After its first attack, the attack lock is cleared once, so it can attack a second time that turn. The Dark Door on the field blocks it. *(once per turn)* — *Unlock fires only if The Dark Door is not on the field and effectUsedThisTurn is FALSE; it then sets effectUsedThisTurn and clears isLocked.*
- **Differs from print:**
  - effectUsedThisTurn is a shared per-card flag; other effects on the same card may also set or read it (not checked).
  - The second attack is the only extra attack per turn the code grants; the exact per-turn reset of effectUsedThisTurn was not traced.
- **Suggestion:** Can make a second attack in each Battle Phase.
  - New text: “This card can make a second attack during each Battle Phase.”
  - Skeleton: **RULE** flags: `EXTRA_ATTACK` — v1
  - Why: Single effect that maps directly to the EXTRA_ATTACK rule flag.
  - Notes: Current build does not grant the second attack while The Dark Door is on the field. EXTRA_ATTACK has no Dark Door check, so the designer must decide whether that interaction stays. Fusion recipe (Cyber Dragon x2) is a procedure.

### 834 — Cyber End Dragon

`CYBER_END_DRAGON` · Fusion Monster · **Already one effect**

- **Summon procedure:** Fusion Summon: Cyber Dragon + Cyber Dragon + Cyber Dragon (fusion_recipes.c:51, three exact-ID material slots).
- **In-game now (1):**
  1. [Continuous (rule)] Piercing: when this card attacks (as player or as AI) and destroys the defending monster, the defender's controller takes ATK minus the destroyed monster's DEF as damage, if ATK is greater than DEF. — *Only applies if the battle flags show the defender was sent to the graveyard (FLAG_GRAVEYARD_OPPONENT or FLAG_GRAVEYARD_PLAYER) and ATK > DEF. Battle action ids 2 and 5 only. Not once per turn.*
- **Differs from print:**
  - Printed text limits piercing to attacks on Defense Position monsters. The code does not check the defender's battle position, so it also applies when attacking an attack-position monster that is destroyed. Whether vanilla damage is then double-counted was not verified.
  - Printed material text says 'Cyber Dragon A' (sic); code uses three Cyber Dragon IDs.
- **Suggestion:** Piercing battle damage.
  - New text: “If this card attacks a Defense Position monster, inflict piercing battle damage.”
  - Skeleton: **RULE** flags: `PIERCING` — v1
  - Why: Single effect; maps to the PIERCING rule flag.
  - Notes: Printed text limits piercing to Defense Position defenders. The current code applies it to any destroyed defender. Confirm how the PIERCING flag treats attack-position defenders. Fusion recipe (Cyber Dragon x3, three exact IDs) is a procedure. Printed material text says 'Cyber Dragon A' (typo).

### 835 — Caius the Shadow Monarch

`CAIUS_THE_SHADOW_MONARCH` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] When Tribute Summoned, the controller targets 1 other monster on either side of the field and destroys it (sent to GY, not banished). If the target is a DARK (ATTRIBUTE_SHADOW) monster, the opponent of Caius's controller takes 1000 damage. — *Only on Tribute Summon of this card. Needs a valid monster target other than itself. Once per summon (zone unk4 flag, also set when the player cancels). Player picks with cursor; AI automatically picks the highest-ATK monster on OPPONENT_MONSTER_ROW.*
- **Differs from print:**
  - Printed 'banish' is implemented as Duel_DestroyZone, so the target goes to the GY, not the banished zone.
  - Printed 'target 1 card' is limited to monster zones (IsValidCaiusTargetZone); spells and traps cannot be targeted.
  - Description pages (stale card text): '2 Tuners + Red Dragon Archfiend' summon, +500 ATK per Tuner in GY, cannot be destroyed by opponent's card effects, banish-to-negate an attacking monster, and End Phase Special Summon. grep for CAIUS_THE_SHADOW_MONARCH finds only the tribute effect and cursor hooks; no synchro recipe exists for it. None are implemented.
  - AI-controlled Caius has the same row mix-up as Zaborg: target scan is OPPONENT_MONSTER_ROW (the AI's own side) and the origin exclusion uses the turn-relative row. An AI Caius with the highest ATK on its side can target and destroy itself, then deal 1000 damage to the player if DARK.
- **Suggestion:** On Tribute Summon: remove 1 other monster on the field from play; if it was DARK, inflict 1000 damage.
  - New text: “If Tribute Summoned: Banish 1 other monster on the field. If it was DARK, inflict 1000 damage to your opponent.”
  - Skeleton: **ON_SUMMON** → `BANISH(who=BOTH, zone=FIELD, count=1, pick=True, {card_kind=MONSTER, exclude_self})` → `CHANGE_LP(who=OPP, amount=-1000, if=TARGET_ATTRIBUTE:DARK)` — missing: The 'if' gate on the damage step (the banished target is DARK). v1 steps have no conditions. Fallback: drop the 1000 DARK rider and this becomes expressible.
  - Why: The tribute-summon removal is the card's identity; the DARK damage is a rider on the same trigger, so it stays in this one effect.
  - Notes: Printed text says 'banish'; current build sends the target to the GY (Duel_DestroyZone). The suggestion uses v1 BANISH to match the printed text. That is a behaviour change, so the designer should confirm. Current AI pick scans its own row and can destroy its own Caius. Description-page effects (Synchro, Tuner ATK, End Phase summon) are not implemented and are not included.

### 836 — Mobius the Frost Monarch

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

### 837 — Proto-Cyber Dragon

`PROTO_CYBER_DRAGON` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While face-up on the field, Proto-Cyber Dragon counts as Cyber Dragon only for Chimeratech Overdragon's material check (it may be used as the Cyber Dragon material). In the GY or hand it does not count there. — *Requires source->zone != NULL (on the field).*
- **Differs from print:**
  - No general name change: zone->id stays PROTO_CYBER_DRAGON. Exact-ID checks (Cyber Twin/End Dragon recipes, Attack Reflector Unit's zone->id == CYBER_DRAGON) do not treat it as Cyber Dragon.
  - Name-substring checks do match it everywhere: Duel_CardNameContains('Cyber Dragon') matches 'Proto-Cyber Dragon' (manifest name at tools/card_data_manifest.json:17844), so Photon Generator Unit's Cyber Dragon check accepts it in hand, deck and GY, the opposite of the on-field-only rule.
- **Suggestion:** While face-up on the field, this card counts as Cyber Dragon.
  - New text: “While this card is face-up on the field, its name is treated as Cyber Dragon.”
  - Skeleton: **RULE** flags: `NEW:ALIAS_NAME_CYBER_DRAGON_ON_FIELD` — missing: NEW:ALIAS_NAME rule flag (name is Cyber Dragon while face-up on the field). Name copy is listed as not expressible in v1.
  - Why: Only effect, and it is the card's identity (usable as a Cyber Dragon).
  - Notes: Current behaviour is inconsistent. Exact-ID checks (Twin/End recipes, Attack Reflector) reject it, while name-substring checks (Photon Generator) accept it in hand, deck and GY, which contradicts the on-field-only rule. The alias flag would fix both if it is built; the rewrite must choose one rule.

### 838 — Amazoness Archer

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

### 839 — Elemental HERO Wildheart

`ELEMENTAL_HERO_WILDHEART` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] Unaffected by a subset of Trap cards: the traps that call the harmful-target gate (OriginMonsterCanBeHarmfullyTargeted) cannot activate against it while it is on the field. The gated list includes Widespread Ruin, House of Adhesive Tape, Eatgaboon, Bear Trap, Invisible Wire, Acid Trap Hole, Infinite Dismissal, Torrential Tribute, Amazon Archers and Magic Cylinder. — *Applies only when Wildheart is on a monster row of the field (IsImmuneToTrapEffectsOnField checks the turn row). Shares the same function as Tyrant Dragon, Blue-Eyes Tyrant Dragon and Lyrilusc.*
- **Differs from print:**
  - Only a subset of Traps is blocked. Traps that do not call OriginMonsterCanBeHarmfullyTargeted still activate against it, for example Mirror Force (trap_effect_hooks.c:333), Negate Attack (290), Draining Shield (285), Call of the Haunted (295), Blast Held by a Tribute (328), and A Hero Emerges (monster-origin check only). The printed text says all Trap effects.
  - Fusion roles (not this card's effect): material for Wildedge (with Bladedge), Wild Wingman (with Avian), Necroid Shaman (with Necroshade) (fusion_recipes.c:29, 30, 42).
- **Suggestion:** Unaffected by Trap effects.
  - New text: “This card is unaffected by Trap effects.”
  - Skeleton: **RULE** flags: `NEW:IMMUNE_TO_TRAP_EFFECTS` — missing: NEW:IMMUNE_TO_TRAP_EFFECTS rule flag. v1 has no trap immunity. The current code is a subset: Mirror Force, Negate Attack, Draining Shield, Call of the Haunted and Blast Held by a Tribute are not blocked today, so the printed text is not met now.
  - Why: Single effect; the immunity is one flag once the engine has it.
  - Notes: The current gating function (IsImmuneToTrapEffectsOnField) is shared with Tyrant Dragon, Blue-Eyes Tyrant Dragon and Lyrilusc, so the rewrite must not break them. Fusion roles (Wildedge, Wild Wingman, Necroid Shaman) are procedures.

### 840 — The Sanctuary in the Sky

`THE_SANCTUARY_IN_THE_SKY` · Field Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Activating it switches the duel terrain to the custom Sanctuary field (CUSTOM_FIELD_SPELL_SANCTUARY_IN_THE_SKY, field FIELD_CUSTOM_SANCTUARY_IN_THE_SKY). The card itself is sent to the Graveyard during activation (it is not in the list of custom field spells that remain on the field), while the terrain stays active through gActiveCustomFieldSpellId. — *Card must be found in a field-spell zone (GetFieldSpellZone); spell resolves through TryActivateCustomFieldSpell.*
  2. [Continuous (rule)] While the Sanctuary terrain is active, in any monster-vs-monster battle the controller of a Fairy-type monster takes no battle damage: their LP is reset to the value from before the battle damage. This applies to both players, and the other side's battle damage is unchanged. — *Requires gActiveCustomFieldSpellId == CUSTOM_FIELD_SPELL_SANCTUARY_IN_THE_SKY and battle action id 1, 2, 5 or 6; Fairy check is gCardInfo.type == TYPE_FAIRY on each side's battling card.*
- **Differs from print:**
  - Printed text has only the battle-damage clause; the terrain switch in effect 1 is extra in-game behaviour from the custom field-spell system.
  - Card placement after activation: RunFieldSpellActivation clears the activating card to the GY because Sanctuary is not in CustomFieldSpellRemainsOnField. Several other cards test Duel_IsBackrowCardOnField(THE_SANCTUARY_IN_THE_SKY), e.g. celestial_knightlord_parshath.c:88 and :138, the_agent_of_mysteru_earth.c:40, the_agent_of_entropy_uranus.c:137, the_agent_of_judgment_saturn.c:44, protector_of_the_agents_moon.c:55, the_agent_of_life_neptune.c:28. By code reading those checks look false after a normal activation, so their 'Sanctuary on field' conditions may never be met. Worst case: zeradias_herald_of_heaven.c:14-27 destroys Zeradias whenever no face-up Sanctuary is in the backrow, so it would self-destroy under this reading. Verify in-game.
  - Sacred Waters re-places Sanctuary from the Deck into a backrow slot (the_sacred_waters_in_the_sky.c:406-418) and then runs the same activation path, so it also ends in the GY by code reading.
- **Suggestion:** Battle damage to the controller of a Fairy monster from a battle involving it becomes 0.
  - New text: “Battle damage to the controller of a Fairy monster from a battle involving it becomes 0.”
  - Skeleton: **RULE** flags: `NEW:NO_BATTLE_DAMAGE_IF_FAIRY_INVOLVED` — missing: NEW:NO_BATTLE_DAMAGE_IF_FAIRY_INVOLVED rule flag (not in v1). The Sanctuary terrain itself is not expressible (field-spell terrain changes).
  - Dropped: Terrain switch to the custom Sanctuary field on activation. Terrain changes are not a v1 effect. It is kept only as the field mechanism the battle clause needs, and is not counted as a card effect.
  - Why: The battle clause is the only effect the printed text states, and it is a rule, not a terrain change.
  - Notes: Current code sends Sanctuary to the GY on activation, while the battle clause needs it to stay active. Other cards test for Sanctuary in the backrow (Parshath, the Agents, Zeradias). Zeradias destroys itself when no face-up Sanctuary is in the backrow, so those checks look broken today. Sacred Waters re-places Sanctuary. The designer must decide where Sanctuary lives before rewriting.

### 841 — Mirror Force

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

### 842 — Blue-Eyes Chaos Dragon

`BLUE_EYES_CHAOS_DRAGON` · Ritual Monster · **Split (2 → 1)**

- **Summon procedure:** Ritual Summon with Chaos Form (src_custom/spell_effects/chaos_form.c:33-43 IsChaosFormRitual: RITUAL_CARD monster whose name contains 'Chaos' or 'Black Luster Soldier'). The 'Must be Ritual Summoned' restriction is not enforced by any custom code found; assumed vanilla ritual-color rule.
- **In-game now (2):**
  1. [Other] Turn effect scanned on the owner's turn: while this card is face-up in the active duelist's monster row and any opponent monster is face-down or in Defense Position, every opponent monster is set to Attack Position (face-down ones are flipped face-up). Runs automatically with no choice and no once-per-turn limit; it stops once all opponent monsters are in Attack Position. — *Card must be face-up in ACTIVE_DUELIST_MONSTER_ROW (MatchActiveDuelistMonsterRow). Does not check how the card was summoned (no Blue-Eyes White Dragon check).*
  2. [Continuous (rule)] Counts as a God Card (IsGodCard returns TRUE for this id). The only protection this gives is that vanilla effects with God Card skip-lists ignore it, e.g. Dark Hole, Crush Card, Warrior Elimination and Heavy Storm; it is not a targeting or destruction immunity.
- **Differs from print:**
  - 'Your opponent cannot target this card with card effects' is not implemented. No BEC-specific targeting check exists, and Duel_DestroyZone (duel_helpers.c:778) has no check for it.
  - 'Cannot be destroyed by your opponent's card effects' is not implemented. Duel_DestroyZone would destroy it (e.g. Mirror Force, trap_effects/mirror_force.c, has no God Card skip).
  - Battle clause is not implemented at all: no ATK/DEF = 0 for repositioned monsters, no piercing damage vs Defense Position monsters, and no Blue-Eyes White Dragon ritual check anywhere in custom code.
  - Printed text says 'when it declares an attack' and 'as many as possible'; the code instead forces all opponent monsters to Attack Position as a turn effect, with no player choice.
  - …and 1 more (see research data).
- **Suggestion:** Cannot be targeted by, or destroyed by, the opponent's card effects.
  - New text: “This card cannot be targeted by or destroyed by your opponent's card effects.”
  - Skeleton: **RULE** flags: `UNTARGETABLE`, `CANNOT_BE_DESTROYED_BY_EFFECT` — v1
  - Dropped: Forced battle positions: while this card is face-up on your turn, every opponent monster is set to Attack Position (turn effect). It works today, but v1 has no CHANGE_POSITION action.; God Card status (engine flag). Replaced by the immunity flags above; the rewrite does not need it.
  - Spin-off: Printed battle clause (change battle positions, piercing vs Defense Position) for a future Blue-Eyes-linked card, once CHANGE_POSITION exists.
  - Why: The immunity is the printed effect that v1 can express today. The working turn effect needs a new action.
  - Notes: Ritual Summon with Chaos Form is a procedure; the 'must be Ritual Summoned' restriction is not enforced in custom code. The printed battle clause is not implemented. The immunity flags may also block your own effects, while the printed text says opponent only; verify the flag scope. Without God Card status, Dark Hole and Heavy Storm will only be blocked if the immunity covers effects.

### 843 — De-Fusion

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

### 844 — A Legendary Ocean

`A_LEGENDARY_OCEAN` · Field Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Switches the duel terrain to FIELD_UMI through the custom field-spell system (CUSTOM_FIELD_SPELL_A_LEGENDARY_OCEAN). The card goes to the GY on activation; the Ocean state is kept in gActiveCustomFieldSpellId until another field spell replaces it. While active, vanilla Umi's own stat modifiers are switched off (only the WATER bonus applies). — *Same as other field spells: requires a field-spell zone holding the card.*
  2. [Continuous (stats)] WATER monsters on the field (both players) get +200 ATK and +200 DEF, applied per field zone. Cap at 0xFFFE; 0xFFFF (unknown) stats are left alone. — *Card colour must be NORMAL, EFFECT, FUSION or RITUAL (Synchro, Xyz and Link are not included); attribute must be ATTRIBUTE_WATER; no effect when runtime config disable_element_system is set.*
  3. [Continuous (stats)] WATER monsters (same colour set) have their Level reduced by 1 (not below 1) for tribute-requirement calculation, the info-bar level display, and Elemental HERO Necroshade's level. It is not a real level change for other checks. — *Only applies when the Ocean terrain is active and the monster is WATER.*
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

### 845 — Dark Magician of Chaos

`DARK_MAGICIAN_OF_CHAOS` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Other] Permanent-effect scan on either monster row: if the card's owner has a Spell in their GY and a free hand slot, the owner adds 1 Spell from the GY to hand. On the player's own turn for the player's own card, a deck-menu picker lets the player choose; otherwise the code auto-picks the last Spell in the GY (highest index). *(once per turn)* — *Requires zone->unk4 == 0 (set to 1 after activation). Requires a Spell in the owner's GY and a free hand zone. No End Phase or 'summoned this turn' gate.*
  2. [Battle destruction] When this card destroys a monster by battle (monster-vs-monster battle, action ids 1, 2 or 5), the opposing monster that was sent to the GY by that battle is marked and then banished after damage calculation (Duel_BanishZone). Player-side DMoC is checked first, then opponent-side DMoC. — *Destroyed monster's zone must still hold a monster when resolved; the battle must be a monster-vs-monster battle with the GY flag set for the opposing side.*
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

### 846 — Elemental HERO Phoenix Enforcer

`ELEMENTAL_HERO_PHOENIX_ENFORCER` · Fusion Monster · **Already one effect**

- **Summon procedure:** Fusion Summon: Elemental HERO Avian + Elemental HERO Burstinatrix (src_custom/fusion_recipes.c:21). 'Cannot be Special Summoned by other ways' is not in Duel_CardCannotBeSpecialSummoned (duel_helpers.c:425-440); presumably the vanilla Fusion-colour rule, not verified.
- **In-game now (1):**
  1. [Continuous (rule)] Cannot be destroyed by battle, on either side. CanMonsterBeDestroyedByBattle returns FALSE for this id, so the battle-destruction flag is cleared for it in both battle checks. It can still be destroyed by card effects.
- **Differs from print:**
  - 'Cannot be Special Summoned by other ways' is not coded in custom code (see summon_procedure).
  - Battle immunity is not limited to the monster's own battle only; the check applies in any battle where it is the destroyed monster, as printed.
- **Suggestion:** This card cannot be destroyed by battle.
  - New text: “This card cannot be destroyed by battle.”
  - Skeleton: **RULE** flags: `CANNOT_BE_DESTROYED_BY_BATTLE` — v1
  - Why: Single effect; maps directly to the CANNOT_BE_DESTROYED_BY_BATTLE flag.
  - Notes: Fusion recipe (Avian + Burstinatrix) is a procedure. 'Cannot be Special Summoned by other ways' is not enforced in custom code; presumed to be the vanilla Fusion rule (not verified).

### 847 — Elemental HERO Flame Wingman

`ELEMENTAL_HERO_FLAME_WINGMAN` · Fusion Monster · **Already one effect**

- **Summon procedure:** Fusion Summon: Elemental HERO Avian + Elemental HERO Burstinatrix (src_custom/fusion_recipes.c:22). 'Cannot be Special Summoned by other ways' not coded in custom code; presumably vanilla Fusion-colour rule, not verified.
- **In-game now (1):**
  1. [Battle destruction] When this card destroys an opposing monster by battle and that monster goes to the GY, the opponent takes damage equal to the destroyed monster's printed (base) ATK from card data (gCardData_NEW[].atk). The damage is queued and then applied after the battle through Duel_ChangeLp. — *Monster-vs-monster battle (action ids 1, 2, 4, 5, 6); the battling monster must be Flame Wingman or Shining Flare Wingman; only the opposing monster may go to the GY (if this card also goes to the GY, no damage). Not applied during AI simulation (gHideEffectText).*
- **Differs from print:**
  - Mutual destruction: if Flame Wingman also goes to the GY in the same battle, no damage is dealt (requires !FLAG_GRAVEYARD_PLAYER). Printed text has no such exception.
  - Damage uses the base ATK in card data, not the ATK the monster had at battle or in the GY.
  - Fusion-only summon restriction is not coded in custom code (see summon_procedure).
- **Suggestion:** When this card destroys a monster by battle and it goes to the GY: inflict damage equal to that monster's ATK.
  - New text: “When this card destroys a monster by battle and it goes to the GY: Inflict damage to your opponent equal to that monster's ATK.”
  - Skeleton: **NEW:ON_DESTROYS_BY_BATTLE** → `CHANGE_LP(who=OPP, amount=NEW:DESTROYED_MONSTER_ATK)` — missing: NEW:ON_DESTROYS_BY_BATTLE trigger (v1 ON_BATTLE_DESTROYED is 'this card was destroyed by battle' only). CHANGE_LP amount taken from the destroyed monster's ATK (not in v1).
  - Why: Single effect and the card's identity. Shining Flare Wingman has the same burn, so it is the shared battle effect.
  - Notes: Current code uses the destroyed monster's base card ATK, not its ATK in the GY. Mutual destruction gives no damage in current code (not printed); decide. Damage is queued after the battle and hidden in AI simulation. Fusion recipe (Avian + Burstinatrix) is a procedure.

### 848 — Elemental HERO Shining Flare Wingman

`ELEMENTAL_HERO_SHINING_FLARE_WINGMAN` · Fusion Monster · **Split (2 → 1)**

- **Summon procedure:** Fusion Summon: Elemental HERO Flame Wingman + Elemental HERO Sparkman (src_custom/fusion_recipes.c:25-26). 'Cannot be Special Summoned by other ways' not coded in custom code; presumably vanilla Fusion-colour rule, not verified.
- **In-game now (2):**
  1. [Continuous (stats)] ATK = 2500 + 300 x number of Elemental HERO cards (name contains 'Elemental HERO') in its controller's Graveyard. DEF stays at the card-data value (2100). Recalculated through the dynamic zone-stat table. — *Counts only the controller's own GY (GetDuelistForZone); Expanded Graveyard is used when enabled.*
  2. [Battle destruction] Same battle effect as Flame Wingman: when it destroys an opposing monster by battle and that monster goes to the GY, the opponent takes damage equal to the destroyed monster's base card ATK. Mutual destruction gives no damage. — *Monster-vs-monster battle (action ids 1, 2, 4, 5, 6); not during AI simulation.*
- **Differs from print:**
  - Damage uses base card ATK, not the monster's ATK in the GY or at battle time (printed says 'ATK of the destroyed monster in the Graveyard').
  - Mutual destruction: no damage if this card also goes to the GY in the same battle.
  - Fusion-only summon restriction is not coded in custom code.
- **Suggestion:** Gains ATK for each Elemental HERO card in your GY (1 stage per card, rounded from 300).
  - New text: “This card gains 500 ATK for each Elemental HERO card in your Graveyard.”
  - Skeleton: **PERMANENT** → `STAGE_PER_COUNT(stages_per_count=1, count_who=SELF, count_zone=GRAVEYARD, target=THIS card, {name_contains=Elemental HERO})` — v1
  - Dropped: Battle burn: when it destroys a monster by battle and it goes to the GY, inflict that monster's ATK. Needs ON_DESTROYS_BY_BATTLE, which is not in v1. Flame Wingman keeps this effect.
  - Spin-off: None needed: Elemental HERO Flame Wingman (847) already carries the battle burn as its only effect.
  - Why: The GY-based ATK growth is the card's identity and the only effect expressible today; it is PERMANENT plus STAGE_PER_COUNT.
  - Notes: Rounding: printed 300 ATK per HERO is 0.6 stage. The suggestion rounds up to 1 stage (500), so 4 HEROs give +2000 instead of +1200. Base 2500 ATK and 2100 DEF are unchanged. The current count uses the controller's own GY only, which this text keeps.

### 849 — Miracle Fusion

`MIRACLE_FUSION` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Fusion Summons 1 Elemental HERO Fusion Monster, using only Elemental HERO monsters from your Graveyard as materials (field monsters are not offered). The materials are banished and the result is summoned. The player picks the recipe from a list of feasible ones; the AI picks the best feasible recipe. Miracle Fusion goes to the GY after resolution. — *At least 2 Elemental HERO monsters in your GY, at least one feasible Elemental HERO recipe, and a free monster zone in your row (otherwise DUEL_ACTION_NO_ZONE). Recipe filter: RecipeIsElementalHeroFusion (name contains 'Elemental HERO').*
- **Differs from print:**
  - Field materials are not usable, although printed text says 'from your field or your GY'. FusionDuel_CollectGraveyardElementalHeroSources (fusion_duel.c:176) collects GY monsters only.
  - Because only GY sources are collected, the field-zone branch of PayMiracleFusionMaterials (fusion_duel.c:841-866) is never used by this card.
  - Extra Deck source of the result is assumed from the printed text (result is summoned via FusionDuel_SpecialSummonResultWithMaterials, fusion_duel.c:868); not traced.
- **Suggestion:** Fusion Summon 1 Elemental HERO Fusion Monster from the Extra Deck, banishing Elemental HERO monsters from your GY.
  - New text: “Fusion Summon 1 Elemental HERO Fusion Monster from your Extra Deck, by banishing Elemental HERO monsters from your GY.”
  - Skeleton: **ACTIVATE** → `NEW:FUSION_SUMMON(from=EXTRA_DECK, materials_from=['GRAVEYARD'], material_filter={'name_contains': 'Elemental HERO'}, materials_end=BANISH, count=1, pick=True)` — missing: NEW:FUSION_SUMMON action (same as Polymerization), with banish of GY materials. v1 has BANISH zone GRAVEYARD, but no Fusion lookup.
  - Dropped: Field materials ('from your field or your GY'). Not implemented today (only GY sources are collected), so the new text drops it. Restore only if the designer wants it.
  - Why: Its only effect is the Elemental HERO Fusion Summon, and the GY-only form is what works in-game.
  - Notes: Elemental HERO Sunrise searches this card from the Deck; that is Sunrise's effect, not this card's. The recipe filter (name contains 'Elemental HERO') is the same one Polymerization-style lookups need.

### 850 — Chaos Emperor Dragon - Envoy of the End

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

### 851 — Black Luster Soldier - Envoy of the Beginning

`BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Special Summon from hand only, by banishing 1 LIGHT and 1 DARK monster from your GY, into an empty monster zone (activated_effects/black_luster_soldier_envoy_of_the_beginning.c:121-174). Cannot be Normal Summoned/Set via CardRequiresSpecialSummonOnly (code_8043EF4_hooks.c:394-400). BlockTurnSummoning applied after the Special Summon.
- **In-game now (2):**
  1. [Effect menu] Once per turn, from the Effect menu: target 1 monster on either field (not God Cards; own monsters are allowed) and banish it. This card then cannot attack that turn. The player picks the target with the cursor; the AI picks the highest-ATK monster on either side (first found on a tie, scanning the opponent's row first). *(once per turn)* — *Card must be on the turn duelist's own monster row; CanUseMonsterEffect must allow it; at least one non-God monster must be on either field. The attack lock comes from MarkMonsterEffectUsed (lock_after_activation data flag, monster_effect_usage.c:49-50).*
  2. [Battle destruction] When this card, as the attacker, destroys an opponent's monster by battle, its attack lock is cleared so it can attack once more this turn. The grant only happens if the once-per-turn effect has not been used this turn, and granting it sets the used flag, so the banish effect is then unavailable that turn. Not granted while The Dark Door is on the field. — *Battle action id 2 with this card as the player's battler and the opponent's card in the GY, or action id 5 with this card as the opponent's battler and the player's card in the GY. Requires effectUsedThisTurn == FALSE and no The Dark Door on field.*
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

### 852 — Elemental HERO Neos

`ELEMENTAL_HERO_NEOS` · Normal Monster · **No effect (stat card)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - Neos has no effect of its own: the card is NORMAL_CARD colour with monsterEffect 0, and no per-card handler for id 852 was found. Its Contact Fusion role is implemented by spells and traps that name Neos as a material: miracle_contact.c:17-30 (recipe list for Air, Aqua, Dark, Flare, Glow, Grand, Marine, Storm, Magma, Nebula and Chaos Neos), contact_gate.c:72-77, instant_contact.c:243-252, instant_neo_space.c:44-50 and :169, neo_space.c:81-102, en_engage_neo_space.c:325-329, en_shuffle.c:70 and :427, favourite_contact.c:26 and :44, next.c:23, generation_next.c:523, a_hero_lives.c:244.
  - contact_fusion_end_phase.c:59 returns Neos-named Fusion monsters (not Neos itself, excluded at :20) to the Extra Deck during the End Phase, unless Neo Space or Instant Neo Space keeps them on the field (ShouldKeepOnField, :33-40). This affects other cards, not Neos.
  - ELEMENTAL_HERO_NEOS_ALIUS on a monster row is reported as Neos (elemental_hero_neos_alius.c:89-98, card-info overrides at :139-163). A non-awakened Alius shows as NORMAL_CARD with no effect, so it is not this card's effect.
- **Suggestion:** None. Plain Normal monster; the printed text is flavour only.
  - New text: “No effect.”
  - Skeleton: — — v1
  - Why: The printed text has no effect (flavour only), so there is nothing to add without inventing one. Rule 5 gives NO_EFFECT for a plain material.
  - Notes: Its Contact Fusion role is a material role used by other cards' spells and traps, not an effect of Neos. Awakened Elemental HERO Neos Alius is shown as Neos on the field, and is handled by its own file. If the designer wants Neos to carry an effect, that is a new design, not a streamlining of this card.

### 853 — Fusion Recovery

`FUSION_RECOVERY` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Adds 1 Polymerization and 1 monster from your GY that is a Fusion Material for any recipe to your hand (player picks with the deck menu when there is more than one choice; AI takes the first match), then this card is destroyed. — *Expanded Graveyard must be enabled; at least 2 empty hand slots; a Polymerization and a recipe-material monster must both be in your GY. No LP or card cost. Can be negated by traps (Duel_TryResolveSpellThroughTraps).*
- **Differs from print:**
  - Material check is FusionRecipe_CardIsFusionMaterial (fusion_recipes.c:153): any monster that is a material in any recipe qualifies, not only a monster actually used as material for a Fusion Summon.
  - Card cannot activate unless the Expanded Graveyard runtime config is on (GraveyardExpand_IsEnabled, expanded_graveyard.c:59).
- **Suggestion:** Add 1 Polymerization and 1 monster that was used as Fusion Material from your GY to your hand.
  - New text: “When this card is activated: add 1 Polymerization and 1 monster in your GY that was used as Fusion Material to your hand.”
  - Skeleton: **ACTIVATE** → `ADD_FROM_GY(count=1, {card_kind=SPELL, card_id=POLYMERIZATION})` → `ADD_FROM_GY(count=1, {card_kind=MONSTER, fusion_material})` — missing: Filter field fusion_material (monster that is a material in any Fusion recipe). ADD_FROM_GY has no pick arg for the player's choice. card_id POLYMERIZATION is a placeholder to resolve from card data.
  - Why: One ACTIVATE effect and the card's identity; it already works in game, so it is kept and only the two filter gaps are listed.
  - Notes: Expanded Graveyard option must be on for the card to activate today (research); decide whether that gate stays. Subtype 'Normal Spell' is inferred, not from dossier data.

### 854 — Skyscraper

`SKYSCRAPER` · Field Spell · **Already one effect**

- **In-game now (1):**
  1. [Damage calculation] While this Field Spell is on the field and its controller is the turn player, an Elemental HERO that attacks an Attack Position monster with higher ATK than its own gets +1000 ATK for damage calculation only (result clamped by Duel_ClampStat). — *Field Spell must be controlled by the attacking duelist and it must be that duelist's turn; attacker name must contain 'Elemental HERO'; defender must be a real monster in an Attack Position zone (isDefending FALSE) with ATK > attacker ATK. Direct attacks get nothing. No cost.*
  - Note: Its damage-step +1000 ATK boost is applied only through the effect registry (EffectOp_DamageCalcAtkBoosts). Before the registry fix in this branch that path never ran, so the boost did not apply in-game; it runs now.
- **Differs from print:**
  - Printed text has no position restriction, but the code skips any defender with isDefending set (Defense Position or face-down Set), so attacks into Defense Position monsters get no boost (skyscraper.c:105-106).
  - Opponent-turn attacks on Attack Position monsters are not boosted: the vanilla setter uses action id 1 for both sides (code_803F02C.c:497/501), but skyscraper.c:79 treats id 1 as a player attack, and the turn check at skyscraper.c:57 then fails on the opponent's turn. Opponent attacks on Defense Position monsters (id 5) are also skipped by the isDefending check.
  - Net effect: the boost only fires for the Field Spell controller's own Elemental HERO attacking an Attack Position monster with higher ATK on its own turn.
- **Suggestion:** An Elemental HERO you control that attacks a monster with higher ATK gains 1000 ATK during damage calculation only.
  - New text: “If an Elemental HERO you control attacks a monster with higher ATK, it gains 1000 ATK during damage calculation only.”
  - Skeleton: **ON_DAMAGE_CALC** → `STAGE(who=SELF, stages=2, target=ATTACKER, duration=DAMAGE_CALC_ONLY, {card_kind=MONSTER, name_contains=Elemental HERO})` — missing: ON_DAMAGE_CALC trigger (not in v1). STAGE needs target ATTACKER and duration DAMAGE_CALC_ONLY (damage-step-only modifiers are not in v1). Condition: defender is an Attack Position monster with higher ATK.
  - Why: Field Spell identity and archetype support (research: Captain Gold references it). Kept even though v1 cannot express damage-step modifiers.
  - Notes: 1000 ATK is exactly 2 stages, no rounding. Research: the in-game version only fires on the Field Spell controller's own turn and never against Defense Position monsters; the new text should state the intended rule. Fallback if damage-step modifiers are not built: a PERMANENT STAGE +1 on Elemental HERO you control (expressible, but a different card).

### 855 — H - Heated Heart

`H_HEATED_HEART` · Equip Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Target 1 of your monsters; this Spell stays face-up on the field and is registered as a dynamic equip to that monster. — *Target must be one of your monsters (active duelist's monster row) that is face-up, or not in Defense Position; Duel_SpellMayTargetMonsterZone must pass. Can be negated by traps. No cost.*
  2. [Continuous (stats)] The equipped monster gets +500 ATK for as long as this Spell stays face-up on the field. — *Applied through the stat path (ApplyFieldZoneStatsToCardInfo and SetFinalStat replacement), so it also feeds battle ATK. No cost.*
  3. [Continuous (rule)] When the equipped monster attacks a Defense Position (or face-down Set) monster, it inflicts piercing battle damage equal to its ATK minus the defender's DEF to the defender's controller. — *Battle action id 2 (player attacks a defending monster) or id 5 (opponent attacks a defending monster); attacker ATK must exceed defender DEF; damage is applied after the battle.*
- **Differs from print:**
  - 'Until the end of this turn' is not implemented: the dynamic-equip link is never expired at turn boundaries. It ends only when the Spell leaves the field (dynamic_equip.c:532 OnDynamicEquipZoneAboutToClear, DiscardDynamicEquipLink). ResetDynamicEquips runs only from InitBoard (code_803F02C_hooks.c:468). H-Heated Heart is excluded from the stage-recalc paths (dynamic_equip.c:330, 412).
  - Target validity also accepts a face-down monster that is not in Defense Position (IsFaceUpMonsterTarget, h_heated_heart.c:31), not only face-up monsters.
  - Piercing is only applied through action ids 2 and 5 (attacks on defending monsters). Printed text matches this, but no piercing applies to direct attacks.
- **Suggestion:** Target 1 face-up monster you control: until the End Phase it gains 500 ATK and has piercing battle damage against Defense Position monsters.
  - New text: “Target 1 face-up monster you control: until the End Phase, it gains 500 ATK and has piercing damage vs Defense Position monsters.”
  - Skeleton: **ACTIVATE** → `STAGE(who=SELF, stages=1, target=PICKED, pick=True, duration=END_OF_TURN, {card_kind=MONSTER, face_up_only})` flags: `PIERCING (temporary, END_OF_TURN)` — missing: STAGE with a player-picked target and an END_OF_TURN duration (not in vocab). PIERCING as a temporary grant (RULE flags are passive only).
  - Dropped: Standing equip link: +500 ATK and piercing stay on the monster while this card stays face-up (research: never expires); Continuous piercing RULE tied to the equip link
  - Why: The printed text is a one-shot until-End-Phase boost, so the one kept effect is that; the in-game equip persistence does not match the print.
  - Notes: 500 ATK is exactly 1 stage. Printed targets only face-up monsters; the code also accepts face-down non-DEF monsters, which the new text drops. Equip-spell subtype was inferred from code (research), not from dossier data.

### 856 — E - Emergency Call

`E_EMERGENCY_CALL` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] This Spell is destroyed, then you (player picks from a deck-menu list; AI takes the first match) add 1 Elemental HERO monster from your Deck to your hand; the Deck is shuffled. — *Hand must have room (an empty slot, or E-Emergency Call itself in hand); at least one 'Elemental HERO' monster must be in the Deck above the drawn-card pointer. No LP or card cost. Can be negated by traps.*
- **Differs from print:**
  - Searchable set is any monster whose name contains 'Elemental HERO' (Duel_IsElementalHeroCard, duel_helpers.c:1446), matching the printed archetype.
- **Suggestion:** Add 1 Elemental HERO monster from your Deck to your hand.
  - New text: “When this card is activated: add 1 Elemental HERO monster from your Deck to your hand.”
  - Skeleton: **ACTIVATE** → `SEARCH(count=1, {card_kind=MONSTER, name_contains=Elemental HERO})` — v1
  - Why: Single printed effect that the vocabulary covers directly with name_contains; the HERO search is the archetype's core.
  - Notes: SEARCH has no pick arg in the vocabulary; the player choosing from the Deck is implied (research: deck menu, AI takes the first match). Confirm SEARCH supports a player pick. Subtype 'Normal Spell' is inferred.

### 857 — Elemental HERO Ice Edge

`ELEMENTAL_HERO_ICE_EDGE` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Effect menu] Discard 1 card from your hand; this monster may attack your opponent directly for the rest of this turn (once per turn). *(once per turn)* — *Monster must be on the field and CanUseMonsterEffect must pass (effectUsedThisTurn flag; EFFECT_USAGE_ONCE_PER_TURN from gCardEffectUsage_Hook); at least 1 card in hand. Cost: discard 1 card (Duel_DiscardFromHand). No Main Phase 1 check in CanActivate.*
  2. [Other] After this monster deals direct battle damage (player attack id 4 or opponent attack id 6), destroy 1 face-down Spell/Trap in the defending player's Spell & Trap zone. Player picks with the cursor; AI destroys the first valid target. — *Ice Edge must still be on the field in the attacking monster's zone; the direct hit must deal damage > 0; a valid target is a face-down Spell or Trap in the opponent's backrow. No cost.*
- **Differs from print:**
  - Main Phase 1 is printed but CanActivateElementalHeroIceEdge (elemental_hero_ice_edge.c:26) does not check the phase; the once-per-turn limit is enforced, the phase limit is not seen in code.
  - Two code comments say 'Printed remainder omitted by this ruleset' (battle_effects/elemental_hero_ice_edge.c:202 and :236). The code does destroy a Set S/T, so the omitted part is unclear.
  - CancelDestroyTargeting (battle_effects/elemental_hero_ice_edge.c:116) is empty, so cancelling the player's destroy pick may not back out; not verified in the pick-zone UI.
  - Direct-attack grant is cleared when the owner's monster row is unlocked (code_803F02C_hooks.c:1002 via UnlockCardsInRow); exact turn-boundary timing not traced.
- **Suggestion:** When this card inflicts direct battle damage to your opponent: destroy 1 face-down Spell or Trap they control.
  - New text: “If this card inflicts direct battle damage to your opponent, you can destroy 1 face-down Spell or Trap they control.”
  - Skeleton: **ON_DIRECT_BATTLE_DAMAGE** → `DESTROY(who=OPP, zone=SPELL_TRAP, count=1, pick=True, {face_down_only})` — missing: ON_DIRECT_BATTLE_DAMAGE trigger (v1 has no battle-damage trigger). Filter field face_down_only (not in vocab).
  - Dropped: Once per turn, Main Phase 1, discard 1 card: this card can attack your opponent directly this turn (IGNITION with a discard cost; discard costs and temporary direct-attack grants are not in v1)
  - Spin-off: Direct-attack enabler (discard 1, can attack directly this turn) could go on another HERO once discard costs and temporary grants exist.
  - Why: The battle-damage trigger is the card's identity; the discard-cost direct-attack enabler is not expressible and is dropped.
  - Notes: Research: Main Phase 1 timing is not enforced in code; two code comments say the printed remainder was omitted. Cancelling the destroy pick may not back out (research, unverified in UI).

### 858 — Elemental HERO Blazeman

`ELEMENTAL_HERO_BLAZEMAN` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] When placed face-up (Normal or Special Summon), automatically adds 1 Polymerization from your Deck to your hand if one exists and the hand has room. No prompt. — *Monster placed face-up or in Attack Position (Set does not count); the monster's effectUsedThisTurn flag must be clear; a free hand slot; Polymerization in the Deck. No cost.*
  2. [Effect menu] Discard 1 Elemental HERO from your hand (player picks; AI discards the highest-ATK one). Until end of turn, this card's Attribute and ATK/DEF become the discarded card's card-data values. *(once per turn)* — *Monster face-up or in Attack Position; monster-effect usage once per turn (table: EFFECT_USAGE_ONCE_PER_TURN); at least 1 Elemental HERO in hand. Cost: discard 1 Elemental HERO from hand (DiscardHandHeroForCopy, elemental_hero_blazeman.c:102). The discarded card may be Blazeman itself.*
- **Differs from print:**
  - Printed text says the discarded monster is sent from your Deck to the GY (except Blazeman). The code discards from the HAND (elemental_hero_blazeman.c:108-111 and 116-117) and can pick Blazeman itself. The dossier popup says 'Discard 1 Elemental HERO', so the printed description and the popup disagree; the code follows the popup.
  - 'You cannot Special Summon monsters this turn except Fusion Monsters' is NOT implemented. ActivateElementalHeroBlazemanEffect (elemental_hero_blazeman.c:264-290) sets no summon lock, and no Blazeman-specific lock is found in duel_helpers.c or the summon gates.
  - The on-summon Polymerization add is automatic (no 'can' choice prompt); the on-summon path is skipped if effectUsedThisTurn is already set (elemental_hero_blazeman.c:208).
  - Main Phase restriction is not checked in CanActivateElementalHeroBlazeman (elemental_hero_blazeman.c:241-262).
- **Suggestion:** If this card is Normal or Special Summoned: add 1 Polymerization from your Deck to your hand.
  - New text: “If this card is Normal or Special Summoned, you can add 1 Polymerization from your Deck to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {card_kind=SPELL, card_id=POLYMERIZATION})` — v1
  - Dropped: Main Phase, once per turn: discard 1 Elemental HERO from your hand; this card copies that monster's ATK, DEF and Attribute until the End Phase (IGNITION with a discard cost; stat copy is not in v1); Printed clause 'cannot Special Summon (except Fusion) this turn' (not implemented in code)
  - Spin-off: Discard-a-HERO-to-copy-stats could go on a new HERO monster once discard costs and stat copy exist.
  - Why: The summon-triggered Polymerization search feeds the Polymerization engine (Fusion Recovery targets Polymerization) and is the one effect v1 can express.
  - Notes: Research: code discards from hand while the printed text says from Deck; moot once dropped. The printed 'you can' is optional; the engine adds it automatically and the vocabulary has no optional flag. Polymerization is a placeholder card_id to resolve.

### 859 — Elemental HERO Stratos

`ELEMENTAL_HERO_STRATOS` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] Option A (tried first when possible): add 1 monster whose name contains 'HERO' from your Deck to your hand (player picks; AI takes the first match). — *Stratos face-up or in Attack Position; a free hand slot; at least one 'HERO' monster in the Deck. No cost.*
  2. [On summon] Option B (used when option A is unavailable or the deck pick is cancelled): destroy up to N Spells/Traps on the field (either side's Spell & Trap zone), where N = number of other HERO monsters you control. Player picks each target with the cursor and can stop with B; AI destroys the first valid target found (opponent's backrow first). — *Stratos face-up or in Attack Position; at least 1 other face-up/Attack Position HERO monster (CountOtherHeroMonsters, stratosZone); at least 1 Spell/Trap on the field. No cost.*
- **Differs from print:**
  - There is no explicit A/B choice UI. When option A is possible the code always runs it first, and option B runs only if the deck pick is cancelled with B (elemental_hero_stratos.c:465-473). The player cannot pick destroy directly while a HERO monster is searchable.
  - 'HERO monster' is matched by name substring 'HERO' (Duel_CardNameContains, elemental_hero_stratos.c:46-55), so any HERO-named monster counts, not only Elemental HERO.
- **Suggestion:** When this card is Normal or Special Summoned: add 1 HERO monster from your Deck to your hand.
  - New text: “When this card is Normal or Special Summoned, you can add 1 HERO monster from your Deck to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {card_kind=MONSTER, name_contains=HERO})` — v1
  - Dropped: Choose-one option B: destroy up to N Spells/Traps on the field, N = number of other HERO monsters you control
  - Spin-off: Destroy up to N Spells/Traps (N = other HERO monsters you control) could go on another HERO monster; needs a count-from-field step.
  - Why: Search is the always-available half of the printed choice and the option the engine already runs first.
  - Notes: 'HERO' substring also matches Destiny HERO, which fits the printed 'HERO monster'. Research: there is no real A/B menu; option A runs first. Same SEARCH pick question as 856.

### 860 — Chimeratech Overdragon

`CHIMERATECH_OVERDRAGON` · Fusion Monster · **Split (4 → 1)**

- **Summon procedure:** Fusion Summon only: Cyber Dragon (a Proto-Cyber Dragon counts only while on the field) plus at least 1 other Machine monster; 2 to FUSION_MAX_MATERIALS (10) materials total. Player may add more Machines in the pick; the AI takes what it can (fusion_recipes.c:48, fusion_duel.c:331-364, 566-570, 508-557).
- **In-game now (4):**
  1. [On summon] On Fusion Summon, records the material count (minimum 2), then sends every other monster and Spell/Trap you control to the GY (hand cards are kept). — *Triggered from FusionDuel_SpecialSummonResultWithMaterials after a successful Fusion Summon (fusion_duel.c:920-921). No cost.*
  2. [Continuous (stats)] Its ATK and DEF each equal materials x 800 (minimum 1600, capped at 65535) while on the field. — *Applied through the dynamic zone stats table (duel_helpers.c:1788). No cost.*
  3. [Continuous (rule)] Can attack a number of times per turn equal to its material count: after each attack it is unlocked again until the count is used. — *Counter reset on Fusion Summon and once per owner turn (ClearChimeratechOverdragonAttacksUsed, code_803F02C_hooks.c:1001). No attack unlock while The Dark Door is on the field (chimeratech_overdragon.c:199).*
  4. [Continuous (rule)] Cannot attack your opponent directly (implied by the printed 'attack your opponent's monsters'). — *Checked in the direct-attack permission test and AI attack selection.*
- **Differs from print:**
  - 'Must be Fusion Summoned' is not separately enforced in the code I read; it is only reachable through the fusion recipe table (fusion_recipes.c:48). Not verified against other special summon paths.
  - 'Send all other cards you control to the GY' covers the monster row and the Spell/Trap row (fusion-only, hand skipped). The field-spell zone does not appear to be handled (chimeratech_overdragon.c:127-154); not verified.
  - Cannot attack directly and no multi-attack while The Dark Door is active are not printed text. Both are present in code.
- **Suggestion:** When this card is Fusion Summoned: send all other cards you control to the GY.
  - New text: “If this card is Fusion Summoned, send all other cards you control to the GY.”
  - Skeleton: **ON_SUMMON** → `DESTROY(who=SELF, zone=FIELD, count=ALL, {exclude_self})` — v1
  - Dropped: Original ATK/DEF = materials x 800 (stat formula, not a v1 effect; 800 is 1.6 stages, so not expressible exactly); Can attack once per Fusion Material used (count-based extra attacks are not in v1); Cannot attack directly (printed restriction; no v1 flag)
  - Why: The send-everything drawback defines the card's Fusion cost and is expressible with DESTROY on FIELD with exclude_self; the stat formula is not an effect.
  - Notes: Stat line: base ATK/DEF still needs a value. Card data has ATK 0 today (research), so either set a fixed printed ATK/DEF or add a stat rule; designer decision. Printed 'send' is implemented as destroy, which fires 'destroyed' effects. Fusion procedure (Cyber Dragon + Machine) stays a summon procedure. Must-be-Fusion-Summoned is not separately enforced (research).

### 861 — Cybernetic Fusion Support

`CYBERNETIC_FUSION_SUPPORT` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Pay half your LP (rounded down; free if Spell Economics is active or the half is 0), then this card is destroyed and a per-turn flag is set for the next fusion. — *Cost: LP / 2 paid via Duel_ChangeLp. The card goes to the GY after the cost. The 1-per-turn limit is NOT enforced in code (see differs).*
  2. [Other] While the flag is set, the next Polymerization-type fusion may use hand, field and GY monsters as materials, and those materials are banished instead of sent to the GY. The flag is cleared after that fusion succeeds or at the owner's turn boundary. — *Only the Polymerization family path (FusionDuel_ExecutePolymerization, fusion_duel.c:1002-1016) reads the flag. Materials come from FusionDuel_CollectHandFieldAndGraveyardSources (fusion_duel.c:151).*
- **Differs from print:**
  - 'You can only activate 1 per turn' is not enforced: EFFECT_USAGE is NONE in the usage table and EffectCyberneticFusionSupport (cybernetic_fusion_support.c:38-50) never checks the flag, so a second activation pays LP again.
  - 'Machine Fusion Monster' is not checked: the Polymerization flow uses a NULL recipe filter (polymerization.c:112), so any fusion the Polymerization family can make qualifies.
  - Only the Polymerization family is affected (FusionDuel_CollectFusionSpellSources / ExecutePolymerization). Miracle/Overload/Power Bond paths are not changed by the flag.
- **Suggestion:** This turn, your next Polymerization-type Fusion Summon may use monsters from your hand, field and GY as materials, which are banished.
  - New text: “This turn, your next Polymerization-type Fusion Summon may use monsters from your hand, field and GY, and banish them.”
  - Skeleton: **ACTIVATE** → `FUSION_MATERIAL_RULE (not in vocab)(sources=['HAND', 'FIELD', 'GRAVEYARD'], material_action=BANISH, applies_to=next Polymerization-type Fusion this turn)` — missing: Delayed 'until the next Fusion this turn' flag (delayed effects are not in v1). A Fusion material-source rule with BANISH (not in vocab). Filter for Polymerization-type fusions.
  - Dropped: Pay half your LP as the activation cost (half-LP amount is not a v1 CHANGE_LP amount; it is the card's only downside)
  - Why: The material-permission rider is the card's effect; the LP payment is a cost, so the designer must decide whether it stays.
  - Notes: Designer decision: keeping the LP cost needs a 'half of your LP' amount; dropping it makes the card free. Research: the once-per-turn limit is not enforced, and the flag only affects the Polymerization path, not Miracle/Overload/Power Bond. 'Machine Fusion' is not checked in code.

### 862 — Overload Fusion

`OVERLOAD_FUSION` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Fusion Summon 1 DARK (SHADOW) Machine Fusion Monster from your Extra Deck, banishing its materials from your field or GY. The player picks the recipe from a feasible list; AI picks the highest-ATK feasible recipe. — *Needs at least 2 field/GY monster sources and at least one feasible DARK Machine recipe (RecipeIsDarkMachineFusion). No LP or card cost.*
- **Differs from print:**
  - None found beyond the subtype assumption. Materials are field and GY only, and banishment is used (PayMiracleFusionMaterials), matching the printed text.
- **Suggestion:** Fusion Summon 1 DARK Machine Fusion Monster from your Extra Deck, banishing its materials from your field or GY.
  - New text: “Fusion Summon 1 DARK Machine Fusion Monster from your Extra Deck, by banishing its materials from your field or GY.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=EXTRA_DECK, count=1, pick=True, materials={'from': ['FIELD', 'GRAVEYARD'], 'action': 'BANISH'}, {card_kind=MONSTER, attribute=DARK, type=MACHINE, extra_deck_type=FUSION})` — missing: SPECIAL_SUMMON from EXTRA_DECK (vocab has HAND/DECK/GRAVEYARD only). Fusion recipe matching with banished materials (the Fusion procedure stays in C). extra_deck_type filter field.
  - Why: The single Fusion Summon is the whole card; the procedure is kept in C and this spell calls it from one ACTIVATE step.
  - Notes: Per rule 3, keep the Fusion procedure. Research: the AI picks the highest-ATK feasible DARK Machine recipe. Subtype 'Normal Spell' is inferred. Same EXTRA_DECK gap as 863 and 877.

### 863 — Power Bond

`POWER_BOND` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Fusion Summon 1 Machine Fusion Monster using hand and field monsters as materials (sent to GY); it gains ATK equal to its printed original ATK, so its ATK doubles. The player picks the recipe; AI picks the highest-ATK feasible Machine recipe. — *Needs at least 2 hand/field monster sources and a feasible Machine recipe. No LP or card cost. The ATK bonus is stored per board cell and cleared when the monster leaves the zone (code_803F02C_hooks.c:801).*
  2. [End Phase] The total ATK gained by all Power Bond summons this turn is dealt as damage to the Power Bond user at the turn boundary, after the end phase of the turn it was activated. — *Runs from TryActivatingTurnEffects at the next turn's start (turn_effect_hooks.c:414, 497). Burn value is reset to 0 after it is applied. Damage goes to INACTIVE_DUELIST at that moment (the Power Bond user).*
- **Differs from print:**
  - Timing: printed damage is at 'the End Phase of the turn this card is activated'. The code applies it at the start of the next turn (turn_effect_hooks.c:414-497, comment 'engine End Phase timing'). Confirm before relying on exact order.
  - A Machine monster with original ATK 0 (for example Chimeratech Overdragon, card-data ATK 0) gets no ATK bonus and adds no burn (power_bond.c:92-96), even though it is summoned.
- **Suggestion:** Fusion Summon 1 Machine Fusion Monster using monsters from your hand or field; it gains ATK equal to its original ATK.
  - New text: “Fusion Summon 1 Machine Fusion Monster using monsters from your hand or field; it gains ATK equal to its original ATK.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=EXTRA_DECK, count=1, pick=True, materials={'from': ['HAND', 'FIELD'], 'action': 'GRAVEYARD'}, {card_kind=MONSTER, type=MACHINE, extra_deck_type=FUSION})` → `STAGE(who=SELF, stages=ORIGINAL_ATK_DIV_500 (not in vocab), target=THIS card, {card_id=SUMMONED_MONSTER})` — missing: SPECIAL_SUMMON from EXTRA_DECK (not in vocab). STAGE amount derived from the monster's original ATK (vocab uses fixed stage counts). 'The summoned monster' as a target.
  - Dropped: End Phase: take damage equal to the ATK gained (delayed damage drawback; not in v1)
  - Why: The ATK doubling is the card's power; the burn is a delayed drawback v1 cannot express.
  - Notes: Designer decision: dropping the burn makes Power Bond stronger. Rounding: original ATK / 500 is a whole number of stages only for multiples of 500 (2800 = 5.6 stages), so a new stage amount is needed. Research: Chimeratech Overdragon (card-data ATK 0) gains nothing. Research timing: the burn lands at the next turn start, not the End Phase.

### 864 — Divine Sanctuary

`DIVINE_SANCTUARY` · Field Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (stats)] Every non-Fairy monster on the field, on both sides, has 500 ATK removed (floor 0) while this Field Spell is active. — *Fairy test: card type TYPE_FAIRY and color NORMAL, EFFECT, FUSION or RITUAL (Synchro/Xyz/Link monsters count as non-Fairy). Applied in ApplyFieldZoneStatsToCardInfo (card_hooks.c:686), which the battle refresh path also uses (card_hooks.c:733).*
  2. [Continuous (rule)] Fairy monsters can be Normal Summoned with fewer tributes: level 4 or lower and levels 5-6 need 0, and levels 7 and up need 1. — *Only while Divine Sanctuary is the active Field Spell; applied to the tribute count in tribute_hooks.c:143 and :200.*
- **Differs from print:**
  - Battle-damage clause (from the full description) is NOT implemented: no code path makes battle damage to the controller of a Fairy monster 0 (grep finds DIVINE_SANCTUARY only in the stat/tribute/field hooks). The dossier popup omits this clause.
  - Tribute override is by level band, not 'one less': it returns 1 for every level 7 and up (divine_sanctuary.c:47-48), while the base table gives 3 at level 9+ (tribute_hooks.c:41-50). So level 9+ Fairies need 1 tribute, which is two less.
  - Synchro, Xyz and Link Fairy-type monsters are treated as non-Fairy (IsFairyMonster color check, divine_sanctuary.c:30-32), so they lose 500 ATK.
- **Suggestion:** While this Field Spell is face-up, non-Fairy monsters on the field, on both sides, lose 500 ATK.
  - New text: “While this card is face-up, all non-Fairy monsters on the field lose 500 ATK.”
  - Skeleton: **PERMANENT** → `STAGE(who=BOTH, stages=-1, target=ALL, {card_kind=MONSTER, not_type=FAIRY})` — missing: Negated type filter (not_type FAIRY) is not in the vocabulary. Confirm the ATK floor at 0 (research: floored in code).
  - Dropped: Fairy tribute reduction: Fairy monsters Normal Summon with fewer tributes (tribute-as-cost is not in v1); Battle damage to the controller of a Fairy becomes 0 (not implemented in code today)
  - Spin-off: Fairy tribute discount could be a RULE on Fairy-type cards once a TRIBUTE_REDUCTION rule flag exists.
  - Why: The -500 ATK aura is the field's main effect and fits the PERMANENT STAGE pattern; the Fairy tribute rule depends on tribute costs that v1 lacks.
  - Notes: Stage -1 is exactly -500, no rounding. Research: the tribute override is by level band (level 9+ needs 1 tribute where print says one less); moot once dropped. Research: Synchro/Xyz/Link Fairy-type monsters are treated as non-Fairy and lose ATK; confirm this is intended.

### 865 — Yubel

`YUBEL` · Effect Monster · **Split (4 → 1)**

- **In-game now (4):**
  1. [Continuous (rule)] Cannot be destroyed by battle. — *Checked in CanMonsterBeDestroyedByBattle (duel_helpers.c:1982-1994).*
  2. [Continuous (rule)] The Yubel family's controller takes no battle damage from any battle involving a Yubel card (battle damage is restored to the start-of-battle LP). — *Runs in the battle damage stage for monster battle actions 1, 2, 4, 5, 6 (battle_effects/yubel.c:61, 99-124); hooked at battle_damage_hooks.c:276.*
  3. [End Phase] In your End Phase, you must destroy 1 other monster you control (you pick with the cursor; AI picks the first one). If you control no other monster, Yubel destroys itself and no Terror Incarnate summon follows. *(once per turn)* — *Only Yubel face-up or in Attack Position in the active duelist's monster row. The tribute cannot be cancelled (B plays the forbidden sound, code_8043EF4_hooks.c:2394). Runs once per turn (gYubelEndPhaseResolvedThisTurn).*
  4. [When destroyed] When Yubel is sent to the GY by anything other than its own End Phase self-destruct, its owner may Special Summon Yubel - Terror Incarnate from hand, then Deck, then GY (first found). Summoned face-up in Attack Position. — *Yubel must be the top card of its owner's GY at check time (GraveyardTopMatches, permanent_effects/yubel.c:158-164); the monster row must have an empty zone; Terror Incarnate is removed from wherever it was found. The Yubel GY card is removed when the effect resolves.*
- **Differs from print:**
  - Attack-reflect clause ('before damage calc, when this face-up Attack Position card is attacked: inflict damage equal to the attacker's ATK') appears unreachable. ApplyYubelAttackedReflect (battle_effects/yubel.c:126-163) only handles action ids 2 and 5, and it requires the defender to be non-defending. But the vanilla setter uses id 2 or 5 only when the defender IS defending (code_803F02C.c:495, 503). Attacks into an Attack Position Yubel use id 1, which this code ignores. gYubelAttackedReflectPending is only set in that unreachable branch, so the clause does not fire. Printed clause is not implemented in practice.
  - End Phase text says 'Tribute 1 other monster or destroy this card'. The code always forces the tribute when another own monster exists (no option to destroy Yubel instead). The tribute is implemented as a destroy that sends the target to the GY, not a Tribute Summon.
  - Terror Incarnate summon fires only on GY sends (NoteGraveyardMonsterSend, graveyard_draw_on_destroy.c:37). Banish or return to hand does not trigger it. Summon is delayed until battle end (graveyard_draw_on_destroy.c:61-66).
- **Suggestion:** If this card is destroyed by anything other than its own effect: Special Summon Yubel - Terror Incarnate from your hand, Deck or GY.
  - New text: “If this card is destroyed, you can Special Summon Yubel - Terror Incarnate from your hand, Deck or GY.”
  - Skeleton: **ON_DESTROYED** → `SPECIAL_SUMMON(from=['HAND', 'DECK', 'GRAVEYARD'], count=1, {card_id=YUBEL_TERROR_INCARNATE})` — missing: SPECIAL_SUMMON 'from' as an ordered list (hand, then Deck, then GY); v1 takes one zone. GY-top check (this card must be the top GY card, per research). Optional 'you can' flag.
  - Dropped: Cannot be destroyed by battle (CONTINUOUS_RULE); Takes no battle damage from battles involving it (CONTINUOUS_RULE); End Phase: Tribute 1 other monster or destroy this card (forced; tribute-as-cost is not in v1); Printed attack-reflect clause (unreachable in code today, research)
  - Why: Terror Incarnate is the archetype payoff: Terror and Ultimate are only reached through this destruction-summon chain, so this is the effect other cards rely on.
  - Notes: Designer note: Terror and Ultimate both keep battle immunity in research; if the designer streamlines those too, no Yubel card would be battle-immune. Research: Terror is summoned only by GY sends; banish or return does not summon. Once the End Phase tribute is dropped, the 'except its own effect' clause is moot.

### 866 — Yubel - Terror Incarnate

`YUBEL_TERROR_INCARNATE` · Effect Monster · **Split (5 → 1)**

- **Summon procedure:** Cannot be Normal Summoned or Set (CardRequiresSpecialSummonOnly, src_custom/code_8043EF4_hooks.c:394). Special Summoned only by the base Yubel leave-field evolution (src_custom/permanent_effects/yubel.c:91 TrySpecialSummonEvolution, :234); all other Special Summons are blocked by Duel_CardCannotBeSpecialSummoned (src_custom/duel_helpers.c:425-440) unless gYubelOwnEffectSummon is set. Base Yubel is outside this batch.
- **In-game now (5):**
  1. [Continuous (rule)] Cannot be destroyed by battle (any battle, either side).
  2. [Continuous (rule)] Takes no battle damage from any battle this card is in: after battle damage is computed, the Yubel-family card's controller has their LP restored to the value before the battle. — *Applies whenever a Yubel-family card of that duelist is in the battle.*
  3. [Damage calculation] When this face-up Attack Position card is attacked, the attacking monster's controller takes damage equal to that monster's ATK at that moment. — *Terror must be face-up and in Attack Position (not defending); attacker must be a real monster; skipped while gHideEffectText (AI sim).*
  4. [End Phase] During its controller's End Phase, destroys every other monster on the field (both sides) except God Cards; each goes to its owner's Graveyard. Terror itself survives. *(once per turn)* — *Terror must be face-up or in Attack Position and on the turn player's side. Mandatory, no prompt. Resolves once per turn (gYubelEndPhaseResolvedThisTurn).*
  5. [When destroyed] When this face-up card is sent from the field to the Graveyard, its controller automatically Special Summons Yubel - The Ultimate Nightmare (face-up ATK) from hand first, then Deck, then Graveyard, if a monster zone is free and the Ultimate is available. — *Terror must be the top card of its owner's legacy Graveyard slot (GraveyardTopMatches). Mandatory and automatic, no prompt. Terror is removed from the GY first, then the Ultimate is summoned.*
- **Differs from print:**
  - Attacked-reflect burn is applied in the battle-damage resolution (CheckGraveyardAndLoserFlags, battle_damage_hooks.c:269-276), after battle damage is computed. The printed text says before damage calculation. Timing differs; verify in game.
  - End Phase destruction skips God Cards (turn_effects/yubel.c:293). The printed text has no God Card exception.
  - End Phase destruction also requires the Terror to be face-up or in Attack Position (turn_effects/yubel.c:114-119). The printed text has no such condition.
  - Leave-field evolution fires only for field-to-Graveyard sends that go through NoteGraveyardMonsterSend (card_passive_hooks.c:105). Banish, return to hand, and return to Deck (Archlord deck-top path returns early) do not evolve it. Printed says leaves the field.
  - …and 3 more (see research data).
- **Suggestion:** If this card is sent from the field to the GY: Special Summon Yubel - The Ultimate Nightmare from your hand, Deck or GY.
  - New text: “If this card is sent from the field to the GY: Special Summon Yubel - The Ultimate Nightmare from your hand, Deck or GY.”
  - Skeleton: **ON_DESTROYED** → `SPECIAL_SUMMON(from=['HAND', 'DECK', 'GRAVEYARD'], count=1, {card_id=YUBEL_THE_ULTIMATE_NIGHTMARE})` — missing: SPECIAL_SUMMON 'from' as an ordered list (not in vocab). GY-top check (research). ON_DESTROYED only covers GY sends; printed 'leaves the field' also covers banish and return.
  - Dropped: Cannot be destroyed by battle (CONTINUOUS_RULE); Takes no battle damage from battles involving it (CONTINUOUS_RULE); Attacked by an opposing monster: that monster's controller takes damage equal to its ATK (reflect; ON_DAMAGE_CALC not in v1); During your End Phase: destroy all other monsters on the field (ON_END_PHASE not in v1)
  - Spin-off: The End Phase wipe (destroy all other monsters) is a strong effect; it could be a spin-off on a new Yubel-style boss once an END_PHASE trigger exists.
  - Why: The leave-field summon is the only route to Ultimate, so other cards rely on it. The wipe is the more visible effect, but the chain is what the archetype needs.
  - Notes: Alternative if the designer prefers the wipe: keep the End Phase DESTROY (who BOTH, zone MONSTERS, count ALL, exclude_self) but then Ultimate has no route. Research: the printed 'leaves the field' covers more zones than the code does.

### 867 — Yubel - The Ultimate Nightmare

`YUBEL_THE_ULTIMATE_NIGHTMARE` · Effect Monster · **Split (3 → 1)**

- **Summon procedure:** Cannot be Normal Summoned or Set (CardRequiresSpecialSummonOnly, src_custom/code_8043EF4_hooks.c:394). Special Summoned only by Terror's leave-field evolution (src_custom/permanent_effects/yubel.c:209-252; the gYubelOwnEffectSummon exemption at src_custom/duel_helpers.c:430). Other Special Summons are blocked by Duel_CardCannotBeSpecialSummoned (duel_helpers.c:425-440).
- **In-game now (3):**
  1. [Continuous (rule)] Cannot be destroyed by battle.
  2. [Continuous (rule)] Takes no battle damage from any battle this card is in (same restore-LP mechanism as Terror). — *Applies whenever a Yubel-family card of that duelist is in the battle.*
  3. [Battle destruction] When this face-up Attack Position card battles an opposing monster (as attacker or as the attacked card), the opposing monster's controller takes damage equal to that monster's ATK, and that monster is destroyed (goes to its owner's Graveyard). — *Ultimate must be face-up, in Attack Position, and the other zone must hold a card. The destroy skips God Cards (IsGodCard). Destruction is deferred via gPendingYubelUltimateDestroy and resolved at the end of the battle sequence (code_8041C94_hooks.c:381).*
- **Differs from print:**
  - Destruction skips God Cards (battle_effects/yubel.c:266). The printed text has no God Card exception.
  - Damage and destruction are applied after battle damage in the damage-resolution path, with destruction deferred when gUnk2023EA0.unk18 is nonzero (battle_effects/yubel.c:223-224). Printed says at the end of the Damage Step; the approximate timing matches but was not verified in game.
  - The Yubel-family damage-prevention check (battle_effects/yubel.c:99-124) is shared with base Yubel and Terror; no Ultimate-specific difference found.
- **Suggestion:** At the end of the Damage Step, if this card battled an opponent's monster: inflict its ATK as damage to your opponent, and destroy it.
  - New text: “End of the Damage Step, if this card battles an opponent's monster: inflict its ATK as damage to your opponent, and destroy it.”
  - Skeleton: **ON_BATTLE (not in v1)** → `CHANGE_LP(who=OPP, amount=-ATK_OF_BATTLED_MONSTER (not in vocab))` → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=False, {is_battle_partner})` — missing: ON_BATTLE trigger ('when this card battles', not in v1). CHANGE_LP amount equal to the battled monster's ATK. Filter for the battled monster.
  - Dropped: Cannot be destroyed by battle (CONTINUOUS_RULE); Takes no battle damage from battles involving it (CONTINUOUS_RULE)
  - Why: The battle damage-and-destroy is the Ultimate's only printed effect and its identity; it is not expressible until a 'when this card battles' trigger exists.
  - Notes: Designer decision: dropping battle immunity lets the Ultimate be destroyed in battle, which weakens its battle effect. If rule flags are not counted as effects, keep CANNOT_BE_DESTROYED_BY_BATTLE on the card. Research: the God Card exception is not printed. Research: code destroys after battle damage.

### 868 — Trade-In

`TRADE_IN` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Discard 1 Level 8 monster from your hand (you pick; the AI picks the first match), then draw 2 cards, then Trade-In is destroyed (sent to the Graveyard). — *Requires at least one Level 8 monster in your hand (CanActivateTradeIn trade_in.c:35-38, also in src_custom/generated/spell_activation_gates.c:245). The discard is the cost and is paid in the resolve body. Resolves through the normal trap-response chain (Duel_TryResolveSpellThroughTraps). Draw is skipped if the duel ends.*
- **Differs from print:**
  - Matches the printed text in code. No other effect was found.
  - AI discard is the first Level 8 monster in hand, not a chosen one (trade_in.c:47-50).
- **Suggestion:** Discard 1 Level 8 monster from your hand, then draw 2 cards.
  - New text: “When this card is activated: discard 1 Level 8 monster from your hand, then draw 2 cards.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=SELF, count=1, pick=True, {card_kind=MONSTER, level_min=8, level_max=8})` → `DRAW(who=SELF, count=2)` — missing: DISCARD is random-only in v1 (needs a filter and a player pick).
  - Why: Single printed effect that works today; the discard-then-draw is the whole card.
  - Notes: Research: the in-game AI discards the first Level 8 monster, not a chosen one. Exact Level 8 via level_min and level_max. Subtype (Normal Spell) is inferred.

### 869 — Cyber Barrier Dragon

`CYBER_BARRIER_DRAGON` · Effect Monster · **Already one effect**

- **Summon procedure:** Printed: cannot be Normal Summoned or Set; cannot be Special Summoned except with Attack Reflector Unit. NOT enforced in code: CYBER_BARRIER_DRAGON is absent from CardRequiresSpecialSummonOnly (src_custom/code_8043EF4_hooks.c:394-423) and from Duel_CardCannotBeSpecialSummoned (src_custom/duel_helpers.c:425-440). The only summon route coded is Attack Reflector Unit (src_custom/trap_effects/attack_reflector_unit.c:33-35), which is not reachable (see notes).
- **In-game now (1):**
  1. [Responds to activation] While face-up in Attack Position on your side, the next attack declared by the opponent is negated (once per turn for each Barrier Dragon, tracked per column). *(once per turn)* — *Barrier must be on the non-turn duelist's monster row, face-up, not defending, and its column bit unused this turn. Fires from the attack-declaration paths via TryNegateDeclaredAttackWithCyberBarrierDragon. Shows popup with the attacker's card id. Also locks every monster on the attacking side (see not_implemented).*
- **Differs from print:**
  - Summon restriction is not enforced: Normal Summon and Set are allowed, and Special Summon from any source is allowed (see summon_procedure).
  - Negation also calls LockMonsterCardsInRow(ACTIVE_DUELIST_MONSTER_ROW) (battle_effects/cyber_barrier_dragon.c:46), which sets isLocked on every monster of the attacking duelist for the rest of the turn. The printed text does not lock anything. Locked monsters cannot be selected to attack (src/duel/code_8043EF4.c:225 area, selection check; not fully traced).
  - Attack Reflector Unit, the only Special Summon route the card names, is unwired: its effect is never dispatched (no EffectATTACK_REFLECTOR_UNIT call site in src_custom; trap_effect_hooks.c:410-411 has a TODO), and the card data has trapEffect 0 so IsTrapTriggered never selects it (tools/card_data_manifest.json:20866-20880).
- **Suggestion:** Once per turn, while this card is face-up in Attack Position, your opponent's next attack is negated.
  - New text: “Once per turn, while this card is face-up in Attack Position, negate your opponent's next attack.”
  - Skeleton: **ON_OPP_ATTACK (not in v1)** → `NEGATE(target=DECLARED_ATTACK)` — missing: ON_OPP_ATTACK trigger (not in v1). NEGATE only works on activations in v1; it needs an attack-declaration target.
  - Dropped: Unprinted: locks every monster of the attacking side for the rest of the turn (LockMonsterCardsInRow, research)
  - Why: The negation is the card's only printed effect and its identity; the unprinted lock is removed.
  - Notes: Summon restriction: printed says only via Attack Reflector Unit, which is unwired (research), so the card can Normal Summon today. Recommend restricting it to 'cannot be Normal Summoned or Set'; designer decision. Once-per-turn is per column in code (research), effectively per card.

### 870 — Cyber Laser Dragon

`CYBER_LASER_DRAGON` · Effect Monster · **Already one effect**

- **Summon procedure:** Printed: cannot be Normal Summoned or Set; Special Summon only with Photon Generator Unit (tribute 2 Cyber Dragons, then Special Summon from hand, Deck, or GY). Photon path: src_custom/spell_effects/photon_generator_unit.c:143-171 (SpecialSummonCyberLaserDragon), :173-179 (CanActivate), :191-236 (FinishPhotonGeneratorUnit). NOT enforced: CYBER_LASER_DRAGON is absent from CardRequiresSpecialSummonOnly (code_8043EF4_hooks.c:394-423) and Duel_CardCannotBeSpecialSummoned (duel_helpers.c:425-440).
- **In-game now (1):**
  1. [Effect menu] Once per turn, from the Effect menu, destroy 1 face-up opponent card whose card-data ATK or DEF is at least 2400 (this card's base ATK). The player picks the target with the cursor; the AI picks the first valid zone in scan order. *(once per turn)* — *Activation is blocked if no valid target exists or if the effect was already used this turn (CanUseMonsterEffect, ONCE_PER_TURN per card_data_hooks.c:1900). No cost. Destroyed cards go to their owner's Graveyard.*
- **Differs from print:**
  - Targets can be face-up opponent Spells/Traps in the opponent's backrow, not only monsters. OpponentControlsRow includes OPPONENT_BACKROW (cyber_laser_dragon.c:17-23), FindFirstTarget scans row 0 (OPPONENT_BACKROW) first (cyber_laser_dragon.c:53), and every Spell/Trap card-data entry has ATK 65535 (all 81 entries checked in src_custom/generated/card_data_generated.inc), so IsValidTarget (cyber_laser_dragon.c:44-45) accepts them. Printed text says monster.
  - The ATK/DEF comparison uses card-data base stats (gCardData_NEW), not the current field ATK/DEF of either card (cyber_laser_dragon.c:44-45, 162-163).
  - No Normal Summon/Set restriction and no Special Summon restriction are enforced (see summon_procedure).
  - No God Card exclusion in this file (DestroyTarget, cyber_laser_dragon.c:70-78). Not verified whether Duel_DestroyZone handles God Cards.
  - …and 1 more (see research data).
- **Suggestion:** Once per turn: destroy 1 monster your opponent controls whose ATK or DEF is equal to or higher than this card's ATK.
  - New text: “Once per turn: destroy 1 monster your opponent controls with ATK or DEF equal to or higher than this card's ATK.”
  - Skeleton: **IGNITION** → `DESTROY(who=OPP, zone=MONSTERS, count=1, pick=True, {atk_or_def_min=2400})` — missing: OR-combined ATK/DEF threshold (vocab filter fields are AND-ed; atk_or_def_min is not in vocab). Threshold must track this card's current ATK, not a constant 2400.
  - Why: Single IGNITION destroy and the card's identity; the Spell/Trap targeting bug is fixed by limiting the zone to MONSTERS.
  - Notes: Printed 'monster' has no face-up condition, so none is set. 2400 is the base ATK. Research: the AI picks the first valid zone, not the highest-ATK monster. Summon restriction (Photon Generator Unit) is kept as the procedure; Normal Summon and Set are not blocked in code today.

### 871 — Destiny HERO - Blade Master

`DESTINY_HERO_BLADE_MASTER` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] Hand effect: discard this card to give every face-up Destiny HERO monster in the controller's monster row +2 temp stages (code comment: about +1000 ATK, not the printed +800) until the End Phase. — *Cost: discard this card from hand (Duel_DestroyZone to the Graveyard). Requires the battle-phase flag (set when any attack is declared, or Stop Defense is used, and cleared at the turn switch) and at least one face-up Destiny HERO monster in the controller's row. Controller is the non-turn duelist when the flag is set. Triggered from hand placement (code_8043EF4_hooks.c:635-636).*
- **Differs from print:**
  - Printed 'during your opponent's Battle Phase' is not enforced. The flag is set by any attack declaration this turn (and by Stop Defense), so the card can be activated after an attack during its owner's own turn.
  - When that flag is set on the owner's own turn, the controller resolves to the non-turn duelist (destiny_hero_blade_master.c:35-40), so the hand-slot check (line 103) reads the opponent's hand and the field check (line 109) reads the opponent's row. The discard (line 125) can then hit the opponent's hand card. Likely bug; verify.
  - Buff is +2 temp stages, which the code comment equates to about +1000 ATK. The printed amount is +800 ATK. The exact stage-to-ATK value comes from the vanilla stage table and was not measured.
  - The field monster-effect gate CanActivateDESTINY_HERO_BLADE_MASTER always returns FALSE (destiny_hero_blade_master.c:81-88) and is never called. CanActivateMonsterEffect has no case for this card and falls to default TRUE (monster_effect_hooks.c:1464-1466), so a face-up Blade Master may show an Effect that only displays popup text (monster_effect_hooks.c:1918-1919). Verify in game.
- **Suggestion:** During your opponent's Battle Phase, discard this card: your face-up Destiny HERO monsters gain 1000 ATK until the End Phase.
  - New text: “During your opponent's Battle Phase, discard this card: your face-up Destiny HERO monsters gain 1000 ATK until the End Phase.”
  - Skeleton: **HAND_IGNITION (not in v1)** → `STAGE(who=SELF, stages=2, target=ALL, duration=END_OF_TURN, {card_kind=MONSTER, name_contains=Destiny HERO, face_up_only})` — missing: Hand-activated trigger with discard-as-cost (not in v1). The opponent's Battle Phase window. STAGE duration END_OF_TURN (temporary stages).
  - Why: The battle-phase pump is the card's only effect and its archetype role; the discard cost is not in v1, so it is not expressible yet.
  - Notes: 800 ATK rounded to 2 stages = 1000 ATK (800 is 200 from 1000 and 300 from 500), so +200 over print. Research: when the battle flag is set on the owner's own turn, the controller resolves to the opponent (likely bug); the new trigger must be defined per turn player. Research: the field gate is never called.

### 872 — Destiny HERO - Captain Tenacious

`DESTINY_HERO_CAPTAIN_TENACIOUS` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Turn start] In your Standby Phase, if one of your Destiny HERO monsters was battle-destroyed (since the last time this was used) and Captain Tenacious is face-up on your field, Special Summon the first eligible Destiny HERO monster from your Graveyard (face-up ATK mode from default opts). — *Pending flag for the turn player is set by an ON_BATTLE_DESTROY event for a Destiny HERO monster (destiny_hero_captain_tenacious_standby.c:102-111). Captain must be face-up on the turn player's monster row. Needs a free monster zone and no Archlord lock. Target is the first Destiny HERO in GY that is not blocked by Duel_CardCannotBeSpecialSummoned. The pending bit is cleared only on a successful summon.*
  2. [Effect menu] Not printed. From the Effect menu, once per turn: Special Summon the first eligible Destiny HERO monster from your Graveyard (face-up ATK mode). *(once per turn)* — *CanUseMonsterEffect (once per turn; OPT is consumed only if the summon succeeds). Needs a free monster zone, no Archlord lock, and a Destiny HERO in the GY that is not blocked by Duel_CardCannotBeSpecialSummoned. No cost.*
- **Differs from print:**
  - The standby summon does not check that the target is the monster that was battle-destroyed, or that Captain was controlled at the time it was destroyed. It summons the first eligible Destiny HERO in the GY (standby.c:49-70, :152-160).
  - No 'since your last Standby Phase' window: the pending bit persists until a summon succeeds, so a Destiny HERO destroyed on an earlier turn can still be summoned later if Captain is on the field (standby.c:136-163).
  - Standby effect is not tracked as once per turn; it runs once per turn-start pass, returning after one summon.
  - Effect 2 (Graveyard summon from the Effect menu) is not printed. Its CanActivate function (destiny_hero_captain_tenacious.c:81-104) is never called; the menu gate defaults to TRUE (monster_effect_hooks.c:1464-1466), so the effect may be offered with no valid target (no OPT is consumed in that case).
- **Suggestion:** During your Standby Phase: Special Summon 1 Destiny HERO monster from your Graveyard.
  - New text: “During your Standby Phase, you can Special Summon 1 Destiny HERO monster from your Graveyard.”
  - Skeleton: **ON_STANDBY** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, pick=True, {card_kind=MONSTER, name_contains=Destiny HERO})` — v1
  - Dropped: Unprinted Effect-menu IGNITION: Special Summon a Destiny HERO from your GY, once per turn (its gate is never called, research); Battle-destroyed-since-last-Standby condition on the target (printed; needs a filter the vocabulary lacks; dropped to make the effect expressible)
  - Why: The Standby GY revival is the printed effect and the reason the card exists; the unprinted duplicate and the battle-destroyed clause are removed.
  - Notes: Research: the pending flag persists across turns, so a HERO destroyed on an earlier turn can still be summoned. The engine already ignores the target's history, so the simplified text is closer to in-game behaviour. If the clause must stay, add a filter field such as destroyed_by_battle_since_last_standby and set expressible_in_v1 to false.

### 873 — Destiny HERO - Celestial

`DESTINY_HERO_CELESTIAL` · Effect Monster · **Split (3 → 1)**

- **In-game now (3):**
  1. [Other] When Celestial declares an attack, the first face-up Spell found in the opponent's Spell/Trap zone is destroyed automatically (no choice), and the opponent takes 500 damage. — *Attacker must be Celestial. Target must be a face-up, non-God Spell in the opposing backrow. Mandatory, no cost, no once-per-turn check. Skipped while gHideEffectText.*
  2. [Effect menu] Not printed. From the Effect menu, once per turn: you pick a face-up opponent Spell (the AI picks the first), it is destroyed, and the opponent takes 500 damage. *(once per turn)* — *CanUseMonsterEffect (once per turn; marked after the 500 damage resolves). Requires a face-up Spell in OPPONENT_BACKROW (hard-coded). No cost.*
  3. [From GY] From your Graveyard, during your own turn: if your hand is empty, banish this card and 1 other Destiny HERO monster from your Graveyard, then draw 2 cards. Once per turn. *(once per turn)* — *Expanded Graveyard option must be on (duel_gy_viewer.c:240-247). Viewer only allows ignition on your own GY during your turn. Hand must have 0 cards. Requires another Destiny HERO monster in the GY. Once per turn via EffectOpt (cleared at the turn boundary, effect_events.c:309-345).*
- **Differs from print:**
  - Attack trigger picks the first face-up Spell in scan order automatically; the printed text says you can target (player choice). It is not gated by once per turn in code.
  - Effect 2 (field Effect-menu destroy) is not printed and duplicates the attack trigger with a once-per-turn gate. Its target row is hard-coded to OPPONENT_BACKROW (destiny_hero_celestial.c:109-110). If the opponent controls Celestial, that ignition targets the opponent's own Spell and damages the player; verify.
  - The field Effect-menu gate (CanActivateDESTINY_HERO_CELESTIAL, destiny_hero_celestial.c:234-252) is never called; the menu default TRUE applies, so the effect may be offered with no face-up opposing Spell.
  - Graveyard effect is missing the printed exception 'except the turn this card was sent to the GY' (destiny_hero_celestial.c:54-71 has no such check).
  - …and 1 more (see research data).
- **Suggestion:** When this card declares an attack: you can destroy 1 face-up Spell your opponent controls; if you do, they take 500 damage.
  - New text: “When this card declares an attack: you can destroy 1 face-up Spell your opponent controls; if you do, they take 500 damage.”
  - Skeleton: **ON_DECLARE_ATTACK (not in v1)** → `DESTROY(who=OPP, zone=SPELL_TRAP, count=1, pick=True, {card_kind=SPELL, face_up_only})` → `CHANGE_LP(who=OPP, amount=-500)` — missing: ON_DECLARE_ATTACK trigger (not in v1). 'If you do' conditional between the two steps (the LP loss only if the destroy happened).
  - Dropped: Effect-menu IGNITION copy (unprinted, once per turn; its target row is hard-coded to the opponent's backrow, so it hits the wrong side if the opponent controls Celestial); GY effect: while your hand is empty, banish this card and 1 other Destiny HERO from your GY: draw 2 (GY_IGNITION; banish cost and hand-empty filter are not in v1)
  - Spin-off: GY banish-then-draw-2 (hand empty) could go on a new Destiny HERO monster as its one effect once GY triggers and banish costs exist.
  - Why: The attack trigger is the printed main effect and the one that fires with the card's attack; it is simpler to build than the GY cost version.
  - Notes: Research: the attack trigger has no once-per-turn gate in code and the printed once-per-turn wording is ambiguous; the new text keeps it ungated. Research: damage is charged to the Spell's controller, which is the opponent of the attacker.

### 874 — Destiny HERO - Dangerous

`DESTINY_HERO_DANGEROUS` · Fusion Monster · **Already one effect**

- **Summon procedure:** Fusion Monster (printed: 1 Destiny HERO monster + 1 DARK Effect Monster). The recipe entry for 0x036A was not located in src_custom (generic recipe table outside this batch); not verified.
- **In-game now (1):**
  1. [Effect menu] Once per turn, from the Effect menu: discard 1 random card from your hand, then send the first Destiny HERO monster in your Deck to the GY; if that happens, each face-up Destiny HERO monster you control gains +2 temp stages until the End Phase. *(once per turn)* — *CanUseMonsterEffect (once per turn; marked only after the Deck send succeeds). Cost: one random card from hand, paid before the deck check. The Effect-menu gate CanActivateDESTINY_HERO_DANGEROUS is never called (default TRUE), so the discard can happen even when no Destiny HERO is in the Deck.*
- **Differs from print:**
  - Discard is random (Duel_DiscardRandomFromHand, destiny_hero_dangerous.c:117). Printed says you can discard 1 card (player choice).
  - Only the Deck is searched for the Destiny HERO to send. The printed 'from your hand or Deck' option is not implemented (destiny_hero_dangerous.c:42-55).
  - Buff is a flat +2 temp stages on each face-up Destiny HERO on your row (destiny_hero_dangerous.c:73-86). Printed is +200 ATK per Destiny HERO monster in your GY; the code does not count the GY at all.
  - Discard happens before the Deck check; if no Destiny HERO is in the Deck, the discard is paid and nothing else happens, and the once-per-turn flag is not set (destiny_hero_dangerous.c:117-124).
  - …and 2 more (see research data).
- **Suggestion:** Once per turn: send 1 Destiny HERO monster from your Deck to the GY; your Destiny HERO monsters gain ATK per Destiny HERO in your GY.
  - New text: “Once per turn: send 1 Destiny HERO from your Deck to the GY; your Destiny HERO monsters gain 500 ATK per Destiny HERO in your GY.”
  - Skeleton: **IGNITION** → `SEND_FROM_DECK_TO_GY (not in vocab)(count=1, pick=True, {card_kind=MONSTER, name_contains=Destiny HERO})` → `STAGE_PER_COUNT(stages_per_count=1, count_who=SELF, count_zone=GRAVEYARD, target=ALL (not in vocab), target_filter={'face_up_only': True, 'name_contains': 'Destiny HERO'}, {card_kind=MONSTER, name_contains=Destiny HERO})` — missing: SEND_FROM_DECK_TO_GY action (no send-from-Deck action in v1). STAGE_PER_COUNT has no target: ALL (the buffed monsters are your Destiny HERO monsters, not the counted cards).
  - Dropped: Discard 1 random card as a cost (random cost; not in v1)
  - Why: The HERO-count buff is the card's identity; the Deck send is its enabler; the discard cost is removed because costs other than LP are not in v1.
  - Notes: Rounding: printed 200 ATK per card is 0.4 stage, which rounds to 0; 500 per card (1 stage) is the nearest usable value and is 2.5x the print. Designer decision. Research: the once-per-turn flag is set only after the Deck send succeeds; keep that ordering. Fusion recipe (1 Destiny HERO + 1 DARK Effect Monster) is not verified in code; keep as a summon procedure.

### 875 — Destiny HERO - Dasher

`DESTINY_HERO_DASHER` · Effect Monster · **Split (3 → 1)**

- **In-game now (3):**
  1. [Effect menu] Once per turn, from the Effect menu: tribute (send to GY) 1 other monster you control (you pick; the AI picks the lowest final ATK); this card gains +2 temp stages until the End Phase (code comment: about +1000 ATK). *(once per turn)* — *CanUseMonsterEffect (once per turn). Needs another monster on your monster row. Cost is the tributed monster.*
  2. [Other] If Dasher was in a battle this turn, it is set to face-up Defense Position when the battle-phase flag clears (turn switch). The code marks it whether Dasher attacked or was attacked. — *Mandatory, no cost. Fires at the battle-phase flag clear (duel_main_hooks.c:437 in the turn loop), not at a Battle Phase end hook.*
  3. [Other] One time only: while in your Graveyard, when you normally draw a monster during your Draw Phase, you Special Summon that drawn monster from hand (face-up ATK mode from default opts). — *Dasher must be in your Graveyard; needs a free monster zone and no Archlord lock; the draw must be the Draw Phase normal draw. Automatic, no reveal step. One-time use is tracked by static sDasherDrawSsUsed, which the code never clears.*
- **Differs from print:**
  - Effect 2 applies when Dasher is the defender too (destiny_hero_dasher.c:209-212). Printed says if this card attacks.
  - Defense change happens at the battle-flag clear in the turn loop (duel_main_hooks.c:437; GladiatorBeast_ClearBattlePhaseActive), not at a dedicated end-of-Battle-Phase hook. Practical effect is that Dasher can stay in Attack Position for the rest of the turn. Verify in game.
  - Effect 3's one-time flag (sDasherDrawSsUsed, destiny_hero_dasher.c:46, :239, :270) is never reset in src_custom, so it may be once per session rather than once per duel. Not verified whether APPEND_DATA is cleared at duel start.
  - Effect 3 skips the printed reveal step (no reveal is coded).
  - …and 1 more (see research data).
- **Suggestion:** While this card is in your Graveyard: when you draw a monster during your Draw Phase, you can Special Summon it. Once per duel.
  - New text: “While this card is in your Graveyard: when you draw a monster in your Draw Phase, you can Special Summon it. Once per duel.”
  - Skeleton: **ON_DRAW_PHASE_DRAW (not in v1; GY-only)** → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER, just_drawn})` — missing: Draw-Phase draw trigger (not in v1). GY-only condition. 'Just drawn card' filter field (not in vocab). Once-per-duel limit (vocab has no once-per-duel flag).
  - Dropped: Once per turn, tribute 1 other monster: +2 stages (about +1000 ATK) until the End Phase (IGNITION with a tribute cost); After battling, change to Defense Position at the battle-phase end (turn-flag hook, not a v1 trigger)
  - Spin-off: Tribute-for-ATK (once per turn, +1000 ATK until End Phase) could go on a Destiny HERO once tribute costs exist.
  - Why: The GY revival is the Dasher identity and the archetype's graveyard engine; the other effects need tribute costs and battle-phase hooks that v1 lacks.
  - Notes: Research: the once-per-duel flag is a static that is never reset, so it may last the whole session rather than the duel. The printed 'reveal' is not coded. 'Must be in the GY to activate' is ambiguous across the three effects; the new text makes the GY condition explicit for the one kept.

### 876 — Doom Virus Dragon

`DOOM_VIRUS_DRAGON` · Fusion Monster · **Needs an effect (none works today)**

- **Summon procedure:** Special Summoned by The Fang of Critias using Crush Card Virus (CRUSH_CARD): from hand, or from a face-up or face-down Crush Card on your field. The Fang sends the trap to the GY, removes this card from the Extra Deck (if Extra Deck is enabled), destroys the Fang, and Special Summons this card face-up (ATK mode). Once per turn via EffectOpt on the Fang. Files: src_custom/spell_effects/the_fang_of_critias.c:29-33 (pairs), :130-142 (CanActivate), :224-263 (field path), :274-311 (hand path). Not enforced: 'must be Special Summoned with The Fang' (not in Duel_CardCannotBeSpecialSummoned).
- **In-game now:** nothing (no reachable effect code).
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): ON_SUMMON: destroy every monster your opponent controls with base ATK 1500 or more; its old bespoke code was removed.
- **Differs from print:**
  - The on-summon effect has no implementation. grep for DOOM_VIRUS_DRAGON finds only the_fang_of_critias.c:30 and :373 (pair table and self-check). No on-summon hook (on_summon_hooks.c), no effect-scripts entry, and no Doom-specific code exists.
  - The effect_scripts_manifest entry for CRUSH_CARD (tools/effect_scripts_manifest.json:345-355, DESTROY_MONSTERS_FINAL_ATK_GTE 1500 on the opponent's monster row) is the Crush Card Virus itself, not Doom Virus Dragon's effect. It does not implement the look-at-hand or three-turn draw restriction.
  - The 'must be Special Summoned with The Fang' restriction is not enforced (Duel_CardCannotBeSpecialSummoned, duel_helpers.c:425-440, does not list this card).
- **Suggestion:** If this card is Special Summoned: destroy all monsters your opponent controls with 1500 or more ATK.
  - New text: “If this card is Special Summoned: destroy all monsters your opponent controls with 1500 or more ATK.”
  - Skeleton: **ON_SUMMON** → `DESTROY(who=OPP, zone=MONSTERS, count=ALL, {atk_min=1500})` — v1
  - Dropped: Look at the opponent's hand and monsters, and the cards they draw until the end of their 3rd turn (information and draw restriction; not in v1)
  - Why: The on-summon payoff is a single ON_SUMMON plus a DESTROY ALL step, which the vocabulary covers.
  - Notes: Research: effect count 0 today; no on-summon hook exists. Printed 'all monsters they control' has no face-up condition, so none is set. Procedure: summoned only by The Fang of Critias with Crush Card Virus (C route, keep as procedure; complicated, three fusion-style summons share one once-per-turn). The 'must be summoned with The Fang' restriction is not enforced. Crush Card Virus already destroys opponent monsters with 1500+ ATK (research), so this duplicates it; designer should differentiate.

### 877 — Instant Fusion

`INSTANT_FUSION` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Pay 1000 LP; you pick a Level 1-5 Fusion Monster from your Extra Deck (the AI picks the highest ATK); it is Special Summoned face-up, cannot attack, and is destroyed in the End Phase. Instant Fusion goes to the Graveyard. Once per turn. *(once per turn)* — *Cost: 1000 LP, paid after the activation check but before target selection (instant_fusion.c:243). Activation needs a free monster zone, no Archlord lock, the once-per-turn flag clear, and at least one eligible Fusion in the Extra Deck (or in fusion recipes when the Extra Deck is off). The target is removed from the Extra Deck before the summon. Once-per-turn flag is set only after a successful summon.*
- **Differs from print:**
  - No 'treated as a Fusion Summon' flag was seen; the summon uses Duel_SpecialSummonMonsterId with face-up ATK mode (instant_fusion.c:270-275). Not verified.
  - No LP check before paying 1000 LP (instant_fusion.c:240-243). With less than 1000 LP the payment will go through the normal LP subtract path (clamp behaviour not verified).
  - If you cancel the target picker after paying (instant_fusion.c:250-256), the LP stays paid, the card is not destroyed, and the once-per-turn flag is not set.
  - The Extra Deck card is removed (instant_fusion.c:258-259) and Instant Fusion is destroyed (:262) before the summon at :275. If the summon fails, nothing returns the Fusion to the Extra Deck.
  - …and 1 more (see research data).
- **Suggestion:** Pay 1000 LP; Special Summon 1 Level 5 or lower Fusion Monster from your Extra Deck. It cannot attack, and is destroyed in the End Phase.
  - New text: “Pay 1000 LP; Special Summon 1 Level 5 or lower Fusion Monster from your Extra Deck. It cannot attack, and is destroyed in the End Phase.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-1000)` → `SPECIAL_SUMMON(from=EXTRA_DECK, count=1, pick=True, {card_kind=MONSTER, level_max=5, extra_deck_type=FUSION})` flags: `CANNOT_ATTACK (on the summoned monster, this turn only)` — missing: SPECIAL_SUMMON from EXTRA_DECK (same gap as 862). Delayed End Phase DESTROY of the summoned monster (not in v1). Temporary CANNOT_ATTACK (rule flags are passive). LP check: must have at least 1000 LP before paying.
  - Why: The single ACTIVATE matches the printed text; the Extra Deck summon step is shared with Overload Fusion, so one new 'from' value covers both.
  - Notes: Research: no LP check before paying 1000 (clamp not verified); the once-per-turn flag is set only after a successful summon; if the target picker is cancelled after paying, LP is lost. Real-game Quick-Play status is not in the data; treated as a normal spell per research. 'Treated as a Fusion Summon' flag not verified.

### 878 — Judgment Dragon

`JUDGMENT_DRAGON` · Effect Monster · **Needs an effect (none works today)**

- **Summon procedure:** Printed: cannot be Normal Summoned or Set; Special Summoned from your hand by having 4 or more Lightsworn monsters with different names in your GY. NOT implemented: no code references this card's summon condition. CardRequiresSpecialSummonOnly (code_8043EF4_hooks.c:394-423) and Duel_CardCannotBeSpecialSummoned (duel_helpers.c:425-440) do not list it.
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - No logic found for the card's own effects. The only code that references JUDGMENT_DRAGON is spell_effects/twlight_twin_dragons.c (lines 48-243), which is the Twilight Twin Dragons spell: it adds Judgment Dragon from your GY to hand and mills 4 from your Deck. That is a different card's effect.
  - Pay 1000 LP and destroy all other cards: no implementation found.
  - Once per turn End Phase: send the top 4 cards of your Deck to the GY: no implementation found. TryApplyJudgmentEndPhase (activated_effects/judgment_end_phase.c) is for JUDGMENT_THE_DRAGON_OF_HEAVEN, a different card.
  - Summon condition (4+ Lightsworn with different names in GY) is not implemented, and Normal Summon/Set is not blocked.
- **Suggestion:** Pay 1000 LP: destroy all other cards on the field.
  - New text: “Pay 1000 LP: destroy all other cards on the field.”
  - Skeleton: **IGNITION** → `CHANGE_LP(who=SELF, amount=-1000)` → `DESTROY(who=BOTH, zone=FIELD, count=ALL, {exclude_self})` — v1
  - Dropped: Once per turn, End Phase: send the top 4 cards of your Deck to the GY (ON_END_PHASE not in v1)
  - Why: The LP-for-wipe effect is the card's identity and uses only v1 steps (LP cost, DESTROY on FIELD).
  - Notes: The summon condition (Special Summon from hand with 4+ Lightsworn of different names in your GY) is a summon procedure and is kept, but it is not implemented in code, so the card can currently be Normal Summoned; it needs a C-side gate. Research: the only code touching this card id is Twilight Twin Dragons (a different card). The 1000 LP check needs the same at-least-1000 rule as 877.

### 879 — Manju of the Ten Thousand Hands

`MANJU_OF_THE_TEN_THOUSAND_HANDS` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] When placed by a non-Special summon (Normal Summon, Tribute Summon, or a Normal Set if that path uses the same placement hook), it automatically adds the first Ritual Monster in the Deck (deck order) to hand, or the first Ritual Spell if none is found. No prompt and no player choice. — *Needs a free hand slot and a matching card in the Deck; no cost.*
  2. [Effect menu] Effect-menu activation runs the same Deck search (first Ritual Monster, else first Ritual Spell) and adds it to hand. On success the card is locked, which is the per-turn guard. *(once per turn)* — *Own Deck has a Ritual Monster or Ritual Spell and a free hand slot (checked in ActivateMANJU path; its CanActivate function is never called, so menu gating is not verified). No cost.*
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

### 880 — Marshmallon

`MARSHMALLON` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] Cannot be destroyed by battle, whether it attacks or is attacked. Implemented by card ID in CanMonsterBeDestroyedByBattle, which returns FALSE for MARSHMALLON.
  2. [Damage calculation] When a player attacks a Marshmallon that is in Defense Position or face-down (battle action id 2 or 5), 1000 LP is taken by the Marshmallon's controller (the defender), applied after damage calculation. Attacks into an ATK-position Marshmallon (id 1) do nothing. — *Marshmallon must be the defending monster (isDefending TRUE, which covers Defense Position and face-down). No cost.*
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

### 881 — Necrovalley

`NECROVALLEY` · Field Spell · **Split (4 → 1)**

- **In-game now (4):**
  1. [Activate] On activation it destroys any other Field Spell on either board, reverts a terrain field to Arena, then sets itself face-up as a continuing Field Spell. The replacement is not in the printed text; it follows the usual one-Field-Spell rule.
  2. [Continuous (stats)] While it is face-up on the field, every Gravekeeper monster on the field (either side; name contains 'Gravekeeper') gets +500 ATK and +500 DEF in the stat calculation.
  3. [Continuous (rule)] Cards in the Graveyard cannot be banished. Duel_BanishGraveyardAtFixed returns CARD_NONE while Necrovalley is face-up.
  4. [Continuous (rule)] Special Summons from the Graveyard are blocked (Duel_SpecialSummonFromGrave returns DUEL_ACTION_BLOCKED). This is the only graveyard-move check, and it blocks rather than negates.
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

### 882 — Nibiru, the Primal Being

`NIBIRU_THE_PRIMAL_BEING` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] From hand, using the hand-placement action on Nibiru, if 5 or more face-up monsters are on the field (both sides), it destroys (to GY) every face-up monster on the field, then Special Summons Nibiru from hand to the active player's monster zone. No token is created. — *Needs 5 or more face-up monsters on the field (both sides; counts all, not just opponent summons); Archlord Kristya must not lock Special Summons; a free monster zone after the tributes. Cost: every face-up monster on the field is tributed.*
- **Differs from print:**
  - No Primal Being Token is Special Summoned, and no ATK/DEF is copied from the tributed monsters (no token code exists in src_custom).
  - The trigger condition is wrong: it counts all face-up monsters on the field, not 'your opponent Normal or Special Summoned 5 or more this turn'.
  - No Quick Effect or opponent-turn activation: the only entry point is the player's hand-placement action (code_8043EF4_hooks.c:1015). The Effect-menu entry always returns FALSE (CanActivateNIBIRU_THE_PRIMAL_BEING at nibiru_the_primal_being.c:85-92, comment 'Printed remainder omitted by this ruleset').
  - Once per turn is not enforced: the hand path never sets usage or lock flags, so two copies in hand could both be summoned in one turn if the field allows.
  - …and 1 more (see research data).
- **Suggestion:** Quick Effect: tribute all your face-up monsters, then Special Summon this card and a Primal Being token.
  - New text: “Quick Effect: If your opponent Summoned 5+ monsters this turn, Tribute your face-up monsters, then Special Summon this card and a token.”
  - Skeleton: **QUICK_EFFECT** → `TRIBUTE(who=SELF, zone=MONSTERS, count=ALL, {face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=NIBIRU_THE_PRIMAL_BEING})` → `SPECIAL_SUMMON(from=TOKEN, who=OPP, count=1, {name_contains=Primal Being})` — missing: QUICK_EFFECT trigger usable on the opponent's turn (v1 has only ACTIVATE, IGNITION, ON_* and PERMANENT). Precondition 'opponent Summoned 5+ monsters this turn' has no condition step. TRIBUTE as a cost is not in v1. SPECIAL_SUMMON from TOKEN, and token ATK/DEF copied from the tributed monsters, are not in v1.
  - Why: The only printed effect. The mass-tribute Special Summon is its identity, and the token is a plain part of the same effect.
  - Notes: Current code is a hand-placement that destroys every face-up monster and Special Summons Nibiru, with no token, no opponent-summon condition, no quick timing and no once-per-turn guard (nibiru_the_primal_being.c:30-141). The Primal Being token has no constant in include/constants and no code in src_custom; the designer must add it. Simplification: the token has fixed stats instead of copied ATK/DEF.

### 883 — Photon Generator Unit

`PHOTON_GENERATOR_UNIT` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] You choose 2 Cyber Dragons you control (AI takes the two lowest-ATK) and they are destroyed (sent to GY, not Tribute Summoned). Then 1 Cyber Laser Dragon is Special Summoned: from hand first (player picks the card; AI takes the first in hand), otherwise from Deck, otherwise from the GY. The Photon Generator Unit is sent to the GY. — *Activation requires 2 Cyber Dragons (CYBER_DRAGON or name containing 'Cyber Dragon') in your monster row and a Cyber Laser Dragon in hand, Deck or GY (CanActivatePHOTON_GENERATOR_UNIT). Cost: the 2 chosen Cyber Dragons are destroyed. Cancelling the target selection destroys the Photon with no effect.*
- **Differs from print:**
  - Cancelling either target pick (CancelPhotonTargeting, photon_generator_unit.c:238-242) destroys the Photon Generator Unit without summoning or tributing anything. The printed text has no such cost.
  - The two tributes are destroyed with Duel_DestroyZone (sent to GY), not Tribute Summoned. This matters only for cards that check Tribute.
  - Only the hand source has a player choice. Deck and GY sources are taken automatically (in that order) with no prompt.
- **Suggestion:** Tribute 2 Cyber Dragons you control; Special Summon 1 Cyber Laser Dragon from your hand, Deck, or Graveyard.
  - New text: “Tribute 2 Cyber Dragons you control. Special Summon 1 Cyber Laser Dragon from your hand, Deck, or Graveyard.”
  - Skeleton: **ACTIVATE** → `TRIBUTE(who=SELF, zone=MONSTERS, count=2, pick=True, {name_contains=Cyber Dragon, face_up_only})` → `SPECIAL_SUMMON(from=HAND, count=1, pick=True, {card_id=CYBER_LASER_DRAGON})` — missing: TRIBUTE as a cost is not in v1 (only LP costs are). SPECIAL_SUMMON takes one zone (HAND, DECK or GRAVEYARD), and the printed card names all three.
  - Why: A single printed effect whose cost and summon are its identity.
  - Notes: Current code destroys the two Dragons instead of Tributing them (photon_generator_unit.c:191-236). Cancelling either target pick destroys the Photon with no effect (photon_generator_unit.c:238-242), which the printed text does not allow. Only the hand choice is player-picked; Deck and GY are auto-picked. The name match is a substring.

### 884 — Reaper Scythe - Dreadscythe

`REAPER_SCYTHE_DREADSCYTHE` · Equip Spell · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Continuous (stats)] Guardian Dreadscythe's effect (guardian_dreadscythe.c) moves Reaper Scythe from the Deck to a face-up spell row and equips it to Dreadscythe with one stage per monster in both GYs (each stage is +500 ATK and +500 DEF). The count is a snapshot taken at equip time, not recalculated. — *Dreadscythe's effect needs Reaper Scythe in the Deck and an empty Spell/Trap zone, and is once per turn through the usage flag. The host ID GUARDIAN_DREADSCYTHE is a removed stub, so this path cannot run in the default build.*
- **Differs from print:**
  - Unreachable in the default build: GUARDIAN_DREADSCYTHE is 0xE000+375 (include/constants/custom_card_removed_stubs.h:381), outside NUM_TOTAL_CARDS and absent from tools/custom_card_keep_list.json, so no board card can carry that ID and the equip is never reached. The Dreadscythe-hand Special Summon (TrySpecialSummonGuardianDreadscytheFromHand) is dead too.
  - Bonus is not 'for each monster in the Graveyards' continuously: the stage count is fixed when the equip is made.
  - Each stage is +500 to both ATK and DEF (stage math in GetStageModifiedStat_Hook applies to both), but printed text says ATK only.
  - Stages are capped at 126 (ReaperScytheStagesFromGyCount).
- **Suggestion:** Dreadscythe monsters you control gain 500 ATK and DEF per monster in both Graveyards (continuous).
  - New text: “Each face-up monster named 'Dreadscythe' you control gains 500 ATK and DEF for each monster in both Graveyards.”
  - Skeleton: **PERMANENT** → `STAGE_PER_COUNT(who=SELF, target=ALL, stages_per_card=1, count_who=BOTH, count_zone=GRAVEYARD, count_filter={'card_kind': 'MONSTER'}, {name_contains=Dreadscythe, face_up_only})` — missing: EQUIP (equip spells are not in v1) and the 'equip only to' restriction. STAGE_PER_COUNT targets THIS card only, so it cannot give a stage to ALL matching or a picked monster.
  - Dropped: Equip mechanic and 'Equip only to Guardian Dreadscythe' restriction; ATK-only wording (a stage adds both ATK and DEF; the printed text says ATK); Snapshot of the Graveyard count taken at equip time (new text is continuous)
  - Why: The per-Graveyard-monster boost is the card's only effect. Equip is not expressible, so it becomes a continuous stat aura keyed on the Dreadscythe name.
  - Notes: ADD_EFFECT because the only coded effect is unreachable: GUARDIAN_DREADSCYTHE is a removed stub (custom_card_removed_stubs.h:381) and absent from the keep list. The partner monster's printed text is not in the batch, so the partner is inferred. The designer must restore a partner monster, or accept name-based targeting.

### 885 — Red-Eyes Black Dragon Sword

`RED_EYES_BLACK_DRAGON_SWORD` · Fusion Monster · **Needs an effect (none works today)**

- **Summon procedure:** Fusion Summon from the Extra Deck via The Claw of Hermos, using 1 Dragon monster (discarded from hand, or destroyed from your field). Implemented in src_custom/spell_effects/the_claw_of_hermos.c, but THE_CLAW_OF_HERMOS is a removed stub in the default build, so this route is unreachable.
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The Special Summon equip effect has no code. Nothing targets a monster, equips the card, or adds 1000 ATK and 500 ATK/DEF per Dragon. the_claw_of_hermos.c only lists this card as a Claw target (sHermosFusions, line 32).
  - Summon route is dead in the default build: THE_CLAW_OF_HERMOS is 0xE000+464 (custom_card_removed_stubs.h:470) and absent from the keep list. The card is not in gFusionRecipes (src_custom/fusion_recipes.c), so no other Fusion route was found.
  - Printed 'Must be Special Summoned with The Claw' is enforced only by the Claw routine, not by a summon restriction on the card itself.
- **Suggestion:** When this card is Special Summoned: it gains 1000 ATK, plus 500 ATK/DEF per Dragon on the field and in both Graveyards.
  - New text: “When this card is Special Summoned: It gains 1000 ATK, and 500 ATK/DEF for each Dragon on the field and in both GYs.”
  - Skeleton: **ON_SUMMON** → `STAGE(who=SELF, stages=2, target=THIS)` → `STAGE_PER_COUNT(who=SELF, stages_per_card=1, count_who=BOTH, count_zone=FIELD, count_filter={'type': 'DRAGON'})` → `STAGE_PER_COUNT(who=SELF, stages_per_card=1, count_who=BOTH, count_zone=GRAVEYARD, count_filter={'type': 'DRAGON'})` — v1
  - Dropped: Equip to 1 other face-up monster (equip not in v1); the boost moves to this card; Targeting of 1 other monster
  - Why: A single Special Summon trigger that boosts itself is expressible with ON_SUMMON, STAGE and two STAGE_PER_COUNT steps, and keeps the Dragon-count payoff.
  - Notes: Summon procedure (Fusion via The Claw of Hermos) is kept but unreachable: THE_CLAW_OF_HERMOS is a removed stub (custom_card_removed_stubs.h:470). Assumed: count_who BOTH (both sides' Dragons) and a Dragon 'type' filter. 1000 ATK is 2 stages, so DEF also rises by 1000 (stage rounding). The Dragon count is on both sides, which the vocab example does not show.

### 886 — Red Gadget

`RED_GADGET` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - No code implements Red Gadget's own effect. Its only reference, green_gadget.c:31-45 (DeckHasRedGadget), is the search performed by Green Gadget (TryGreenGadgetOnMonsterPlacement, green_gadget.c:63-96), not by Red Gadget.
  - The target of Red Gadget's effect, Yellow Gadget, is a removed stub (YELLOW_GADGET = 0xE000+497, custom_card_removed_stubs.h:503) absent from the keep list, so there is no card to add even if the effect were wired.
  - Green Gadget, which searches Red Gadget, is also a removed stub (GREEN_GADGET = 0xE000+373, custom_card_removed_stubs.h:379), so the code that adds Red Gadget never runs in the default build.
- **Suggestion:** When this card is Normal or Special Summoned: add 1 Yellow Gadget from your Deck to your hand.
  - New text: “When this card is Normal or Special Summoned: You can add 1 Yellow Gadget from your Deck to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {card_id=YELLOW_GADGET})` — v1
  - Why: The only printed effect is the Yellow Gadget search, which is the archetype link.
  - Notes: Blocked in the default build: YELLOW_GADGET is a removed stub (custom_card_removed_stubs.h:503) and not in the keep list, so the search has no target. The designer must restore Yellow Gadget (and add it to the keep list) or retarget the search. The only other Gadget path, Green Gadget's search, is a removed stub too (GREEN_GADGET, custom_card_removed_stubs.h:379).

### 887 — Rocket Hermos Cannon

`ROCKET_HERMOS_CANNON` · Fusion Monster · **Needs an effect (none works today)**

- **Summon procedure:** Fusion Summon from the Extra Deck via The Claw of Hermos, using 1 Warrior monster (discarded from hand, or destroyed from your field). Implemented in src_custom/spell_effects/the_claw_of_hermos.c, but THE_CLAW_OF_HERMOS is a removed stub in the default build, so this route is unreachable.
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The Special Summon equip has no code: nothing targets a monster, equips the card, grants a second attack, or grants piercing. the_claw_of_hermos.c only lists this card as a Claw target (sHermosFusions, line 31).
  - Summon route is dead in the default build: THE_CLAW_OF_HERMOS is a removed stub (custom_card_removed_stubs.h:470) absent from the keep list; the card is not in gFusionRecipes.
  - Second attack and piercing are not registered anywhere for this card (no CONTINUOUS_RULE code found).
- **Suggestion:** It can make a second attack during each Battle Phase (EXTRA_ATTACK rule).
  - New text: “Must be Special Summoned with The Claw of Hermos, using a Warrior. It can attack twice during each Battle Phase.”
  - Skeleton: **RULE** flags: `EXTRA_ATTACK` — v1
  - Dropped: Equip to 1 other face-up monster on Special Summon (not in v1; no code); Piercing damage when attacking a Defense Position monster (PIERCING is unconditional in v1, so it is not kept)
  - Spin-off: PIERCING as a RULE flag could go to a new Warrior monster, but it is unconditional in v1.
  - Why: EXTRA_ATTACK is a single passive RULE flag with no target or equip, so it is the one clause that works in the v1 vocabulary.
  - Notes: The summon route is dead in the default build (THE_CLAW_OF_HERMOS stub, custom_card_removed_stubs.h:470; not in gFusionRecipes). The Claw procedure is complicated; the designer could replace it with a normal Fusion recipe in src_custom/fusion_recipes.c. Second attack and piercing have no code today.

### 888 — Scapegoat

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

### 889 — Solemn Judgment

`SOLEMN_JUDGMENT` · Counter Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The body exists but is never called: EffectSOLEMN_JUDGMENT (trap_effects/solemn_judgment.c:9-35) would pay half LP, destroy the origin card and destroy itself, but trap_effect_hooks.c:444-445 only has the comment 'TODO: wire SOLEMN_JUDGMENT in trap dispatcher'.
  - Not in any dispatch list: not in tools/generate_spell_effect_dispatch.py TRAP_SPELL_DISPATCH_STEMS, not in src_custom/generated/spell_effect_dispatch_cases.inc, not in src_custom/effect_system or tools/effect_scripts_manifest.json.
  - Trap window falls through to EffectTrapNone (empty body, src/duel/trap_effects.c:509-510) because the card's trapEffect value is 0 (TRAP_NONE). In-game, the trap does not negate, pay LP, or destroy anything.
  - Summon negation (the 'Summoned' clause) has no code path; only the TODO comment exists.
- **Suggestion:** When the opponent activates a Spell/Trap: pay half your LP; negate the activation and destroy that card.
  - New text: “When a Spell/Trap Card is activated: Pay half your LP; negate the activation and destroy that card.”
  - Skeleton: **ON_OPP_ACTIVATE** → `CHANGE_LP(who=SELF, amount=HALF_CURRENT_LP)` → `NEGATE()` — missing: CHANGE_LP takes a fixed amount, not half of current LP. Negating summons has no trigger in v1. ON_OPP_ACTIVATE is once per turn in the vocabulary, but Solemn Judgment is not limited. The 'if you do' gate between the payment and the negate has no condition step.
  - Dropped: Negate summons ('When a monster(s) would be Summoned'): no trigger in v1; the code has only a TODO (trap_effect_hooks.c:444-445)
  - Why: The activation negate is the part of Solemn Judgment that fits ON_OPP_ACTIVATE and NEGATE. Today the card does nothing, so the simplest working version is the activation half.
  - Notes: The card does nothing today: EffectSOLEMN_JUDGMENT (trap_effects/solemn_judgment.c) is never dispatched (trap_effect_hooks.c:444-445 TODO). 'Counter Trap' is inferred from the printed text. NEGATE already destroys the activated card, so no separate DESTROY step is needed.

### 890 — Super Polymerization

`SUPER_POLYMERIZATION` · Normal Spell · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - No spell body: there is no EffectSUPER_POLYMERIZATION in src/, src_custom/ or include/. spell_effects/polymerization.c has EffectPolymerization and EffectULTRA_POLYMERIZATION only.
  - The only Super Polymerization code is Evil HERO Infernal Rider setting it from the Deck (activated_effects/evil_hero_infernal_rider.c:118-133, 135-226, 276-290). That card is a removed stub (EVIL_HERO_INFERNAL_RIDER is not in the keep list), so even that path cannot run in the default build.
  - Discard, Fusion Summon from either field, and the 'no response' rule are all unimplemented.
- **Suggestion:** Discard 1 card; Fusion Summon 1 Fusion Monster from your Extra Deck, using monsters from either field.
  - New text: “Discard 1 card; Fusion Summon 1 Fusion Monster from your Extra Deck using monsters from either field.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=SELF, count=1, pick=True)` → `FUSION_SUMMON(from=EXTRA_DECK, materials=BOTH_FIELDS, count=1, pick=True)` — missing: FUSION_SUMMON from the Extra Deck is not a v1 action (SPECIAL_SUMMON takes HAND, DECK or GRAVEYARD only). DISCARD as a cost chosen by the player is not in v1 (v1 DISCARD is random). Materials from either field are not in v1.
  - Dropped: 'Neither player can activate cards or effects in response' (no response window in v1)
  - Why: The Fusion Summon is the card's identity; the discard is a printed cost and is kept in the text.
  - Notes: No body today (no EffectSUPER_POLYMERIZATION). The Polymerization body (src_custom/spell_effects/polymerization.c, EffectPolymerization) may be reusable for the Fusion part; not verified. The only other Super Polymerization path is in a removed stub (Evil HERO Infernal Rider).

### 891 — Vision HERO Adoration

`VISION_HERO_ADORATION` · Fusion Monster · **Already one effect**

- **Summon procedure:** Fusion Summon using 2 HERO monsters (printed). No gFusionRecipes entry exists (src_custom/fusion_recipes.c) and no Extra Deck route was found; only debug_menu_deck.c references the card.
- **In-game now (1):**
  1. [Effect menu] From the field (Effect menu), once per turn: you pick 1 other face-up HERO monster you control; then you pick 1 face-up opponent monster (AI takes the highest-ATK). The opponent monster gets a temporary stat stage of -ceil(hero ATK / 500), each stage -500 ATK and -500 DEF, until End Phase. *(once per turn)* — *Needs at least 1 face-up HERO you control (name contains 'HERO', not this card) and at least 1 face-up opponent monster; no cost. On success the card is locked (lock_after_activation), which is the once-per-turn guard.*
- **Differs from print:**
  - Amount is wrong: the printed loss equals the hero's ATK exactly. Code uses stages of 500, so the loss is rounded up to a multiple of 500 and applies to DEF too (e.g., hero ATK 2800 gives -3000 ATK and -3000 DEF; ATK 2400 gives -2500 each). ApplyAdorationReduction at vision_hero_adoration.c:96-109; the stage is 500 per step at card_hooks.c:329-343.
  - Not cumulative: the reduction is assigned (oppZone->tempStage = stages), so a second activation on the same target overwrites the first.
  - Summon route missing: no Fusion recipe, so the '2 HERO monsters' Fusion Summon is not implemented.
  - Menu gating unverified: CanActivateVISION_HERO_ADORATION (vision_hero_adoration.c:228) is never called from CanActivateMonsterEffect (only Vision HERO Increase is in that chain), so the Effect-menu gate is the generic default. Targets are only checked after the pick starts.
  - …and 1 more (see research data).
- **Suggestion:** Once per turn: target 1 face-up opponent monster; it loses 1000 ATK and DEF until the End Phase (needs another HERO you control).
  - New text: “Once per turn, if you control another HERO: Target 1 face-up opponent monster; it loses 1000 ATK/DEF until End Phase.”
  - Skeleton: **IGNITION** → `STAGE(who=OPP, stages=-2, target=PICKED, {card_kind=MONSTER, face_up_only})` — missing: STAGE with a single picked target (v1 STAGE only does ALL matching or THIS card). Precondition 'you control another face-up HERO' has no condition step. Duration 'until End Phase' has no argument (assumed temporary).
  - Why: The only printed effect is a once-per-turn stat drop. A fixed 2-stage drop fits the stage system, and the HERO-ATK amount is not expressible in v1.
  - Notes: Amount: printed is the targeted HERO's ATK; code rounds to 500 stages and reduces DEF too (vision_hero_adoration.c:96-109). The new text fixes it at 1000, a design call. Code assigns the stage, so a second use overwrites the first and is not cumulative. The printed 2-HERO Fusion procedure has no recipe in fusion_recipes.c.

### 892 — Vision HERO Faris

`VISION_HERO_FARIS` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Other] From your hand, discard 1 other HERO monster and Special Summon Vision HERO Faris to a free monster zone. The discarded HERO is the first HERO found in hand slot order (no player choice). — *Cost: discard 1 other HERO monster from hand (name contains 'HERO'). Needs a free monster zone and no Archlord Kristya SS lock. Started by placing Faris from hand onto a monster zone.*
- **Differs from print:**
  - On Normal/Special Summon: placing 1 Vision HERO from Deck in the S&T Zone as a Continuous Trap is NOT implemented. The only Faris effect body (ActivateVISION_HERO_FARISEffect, vision_hero_faris.c:163-189) is an OPT 'add 1 Vision HERO from Deck to hand' ability, and it can never start (see notes). No on-summon hook for Faris exists.
  - The Extra Deck Special Summon restriction is NOT implemented anywhere.
  - Once-per-turn is not enforced on the hand Special Summon path (TrySpecialSummonVisionHeroFarisFromHand has no EffectOpt check).
  - The printed discard is a player choice; the code auto-picks the first other HERO in hand.
- **Suggestion:** When this card is Normal or Special Summoned: place 1 other Vision HERO from your Deck face-up in your Spell & Trap Zone as a Continuous Trap.
  - New text: “When this card is Normal or Special Summoned: Place 1 other Vision HERO from your Deck in your S&T Zone as a face-up Continuous Trap.”
  - Skeleton: **ON_SUMMON** → `PLACE_FACE_UP_TRAP(from=DECK, count=1, pick=True, {name_contains=Vision HERO, exclude_self})` — missing: PLACE from the Deck into the S&T Zone as a Continuous Trap is not a v1 action.
  - Dropped: Extra Deck restriction: no Special Summon of non-HERO monsters from the Extra Deck this turn (rider, not in v1)
  - Why: Placing an archetype card on summon is the printed signature. The hand Special Summon (discard 1 other HERO) is a summon procedure, so it is kept but not counted as an effect.
  - Notes: Working today only as the hand Special Summon, which the code auto-picks the discard for (vision_hero_faris.c:191, 210; code_8043EF4_hooks.c:935). The discard cost and the hand Special Summon once-per-turn check are not in v1. The on-summon placement has no code, and the Effect-menu path is unreachable (monster_effect_hooks.c:2339).

### 893 — Vision HERO Gravito

`VISION_HERO_GRAVITO` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - On Normal/Special Summon: add 1 banished HERO to hand is NOT implemented as printed. vision_hero_gravito.c:100-153 is an OPT Effect-menu 'add 1 banished HERO to hand' ability (its comment calls it an on-summon stand-in), and it can never start (see notes).
  - Tribute this card, then Special Summon 2 Vision HERO monsters from your Spell & Trap Zone: NOT implemented (vision_hero_gravito.c:113-114 comment says it needs an equip-zone API).
  - Once-per-turn is not reachable because no effect runs.
- **Suggestion:** When this card is Normal or Special Summoned: add 1 banished HERO monster to your hand.
  - New text: “When this card is Normal or Special Summoned: Add 1 banished HERO monster to your hand.”
  - Skeleton: **ON_SUMMON** → `ADD_FROM_BANISHED(count=1, pick=True, {card_kind=MONSTER, name_contains=HERO})` — missing: ADD to hand from the BANISHED zone (v1 has ADD_FROM_GY only).
  - Dropped: Tribute this card to Special Summon 2 Vision HERO monsters from your S&T Zone (needs an S&T-to-field move that is not in v1; the code comment says the same)
  - Why: The on-summon recovery of a banished HERO is one trigger with one step. The tribute-and-revive line needs a move the vocabulary does not have.
  - Notes: No working effect today: the Effect-menu gate fails (monster_effect_hooks.c:2339) and the on-summon hook does not exist. The printed 'once per turn per effect' is not enforced in the code.

### 894 — Vision HERO Increase

`VISION_HERO_INCREASE` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): IGNITION, once per turn: Special Summon 1 monster of Level 4 or lower whose name contains "Vision HERO" from your Deck (first match); its old bespoke code was removed.
- **Differs from print:**
  - Battle/effect damage while in GY -> place in S&T Zone as Continuous Trap: NOT implemented (no damage hook references VISION_HERO_INCREASE).
  - Tribute 1 HERO, then Special Summon this card from the S&T Zone: NOT implemented.
  - The code's Effect-menu ability (vision_hero_increase.c:59-115) Special Summons 1 Vision HERO of Level 1-4 from the Deck with no 'Special Summoned from S&T' condition. It can never start (see notes).
- **Suggestion:** Once per turn: Special Summon 1 Level 4 or lower Vision HERO monster from your Deck.
  - New text: “Once per turn: Special Summon 1 Level 4 or lower Vision HERO monster from your Deck.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=DECK, count=1, pick=True, {card_kind=MONSTER, name_contains=Vision HERO, level_max=4})` — v1
  - Dropped: Battle or effect damage while in the GY: place this card in your S&T Zone as a Continuous Trap (no damage hook; not in v1); Tribute 1 HERO to Special Summon this card from the S&T Zone (no action for it in v1)
  - Why: The Deck Special Summon is the only payoff in the printed text that the v1 vocabulary can express, as IGNITION with a level filter.
  - Notes: IGNITION needs this card face-up on the field. The printed route to the field (GY to S&T, then tribute Special Summon) is not expressible, so the effect is only reachable if the card gets to the field some other way. The code's version (vision_hero_increase.c:59-115) is unreachable (monster_effect_hooks.c:2339).

### 895 — Aroma Blend

`AROMA_BLEND` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Discard 1 card from hand (you choose any card), then put 1 Humid, Dried or Blessed Winds from your hand or Deck face-up into an empty Spell & Trap Zone. You pick it from a menu when there are several. Deck search reshuffles the Deck. Aroma Blend is then sent to the GY. — *Activation needs: at least 1 card in hand, an empty S&T Zone, and a Winds card in the Deck, or a Winds card in hand plus at least 2 cards in hand. Cost: discard 1 card. If the discard removes the last usable Winds, the spell resolves with no placement.*
- **Differs from print:**
  - GY ability (banish from GY to Fusion Summon a Plant Fusion Monster from the Extra Deck, with materials from hand/field, plus GY Plant materials when your LP are higher) is NOT implemented. AROMA_BLEND appears only in aroma_blend.c and the spell dispatch table, and nothing in src_custom handles it from the GY.
  - The once-per-turn limit for the GY ability is therefore not enforced (there is no GY ability).
- **Suggestion:** Discard 1 card; place 1 Humid, Dried, or Blessed Winds from your hand or Deck face-up in your Spell & Trap Zone.
  - New text: “Discard 1 card; place 1 Humid, Dried, or Blessed Winds from your hand or Deck face-up in your Spell & Trap Zone.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=SELF, count=1, pick=True)` → `PLACE_FACE_UP_SPELL_TRAP(from=['HAND', 'DECK'], count=1, pick=True, {name_contains=Winds})` — missing: PLACE from HAND or DECK into the S&T Zone is not a v1 action. DISCARD as a chosen cost is not in v1 (v1 DISCARD is random). Precondition: an empty S&T Zone and a Winds card available has no condition step.
  - Dropped: GY ability: banish this card from the GY to Fusion Summon 1 Plant Fusion Monster from the Extra Deck (never coded; needs a Fusion engine)
  - Spin-off: The GY-banish Plant Fusion line could go to a new Plant Fusion monster, but it needs a Fusion-from-GY engine.
  - Why: The Winds placement is the one working effect, so it is the one kept.
  - Notes: The GY ability was never coded. Current code shows a discard-any-card menu, then a Winds pick, then the spell is sent to the GY (aroma_blend.c:89-293). The Normal Spell subtype is inferred from the self-destroy in code.

### 896 — Aroma Garden

`AROMA_GARDEN` · Continuous Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] When activated, or re-activated from the field, if you control an Aroma monster: gain 500 LP, and every monster you control at that moment gets +1 temp stage (+500 ATK and +500 DEF, using the codebase's 500-per-stage convention). The boost ends after the End Phase of your opponent's next turn. *(once per turn)* — *Needs a face-up Aroma monster (name contains 'Aroma', monster type) under your control. No cost. Once per turn via the zone's effectUsedThisTurn flag.*
  2. [When destroyed] When an Aroma monster you control is destroyed by battle or card effect, gain 1000 LP while Aroma Garden is face-up in your Spell & Trap Zone. Registered for both ON_DESTROY and ON_BATTLE_DESTROY. — *Destroyed card is a monster named 'Aroma' of the same controller, and Aroma Garden is face-up on that controller's backrow. No cost. Not once per turn.*
  - Note: The LP gain when destroyed is a registry row. Before the registry fix in this branch it never ran; it runs now.
- **Differs from print:**
  - The +500 ATK/DEF is a snapshot. It applies only to monsters on the field when the card resolves, tracked by column (aroma_garden.c:68-101). Monsters summoned later in the window do not get it.
  - The Aroma monster destroyed trigger does not check that the destroyed monster was face-up (Cond_AromaGardenOnDestroy, aroma_garden.c:167-182).
  - Once-per-turn depends on the zone flag effectUsedThisTurn. I found no per-turn clear for S&T zones (the flag is cleared only in InitMonsterZone, src_custom/duel_helpers.c:377), so the limit may last while the card stays on the field. Unverified.
- **Suggestion:** Once per turn, if you control an Aroma monster: gain 500 LP; all your monsters gain 500 ATK and DEF until the end of your opponent's next turn.
  - New text: “Once per turn, if you control an Aroma monster: Gain 500 LP; your monsters gain 500 ATK/DEF until your opponent's next turn ends.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=500)` → `STAGE(who=SELF, stages=1, target=ALL, {card_kind=MONSTER, face_up_only})` — missing: Precondition 'you control a face-up Aroma monster' has no condition step. ACTIVATE has no built-in once-per-turn (only IGNITION does). STAGE has no duration argument for 'until the end of your opponent's next turn'.
  - Dropped: Gain 1000 LP when a face-up Aroma monster you control is destroyed by battle or card effect (ON_DESTROY, working today)
  - Spin-off: Aroma Gardening could carry the 'gain 1000 LP when an Aroma you control is destroyed' line; it has no working LP clause.
  - Why: The LP-and-stat activation is the headline effect, and it shares the LP theme with Aroma Jar and Aroma Gardening.
  - Notes: The stat boost is a snapshot: it reaches only monsters on the field when the card resolves (aroma_garden.c:68-101). The boost clears after two End Phases (aroma_garden.c:153-165). The once-per-turn lock sits on the zone flag and may last while the card stays on the field (unverified).

### 897 — Aroma Gardening

`AROMA_GARDENING` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Other] When an opponent's monster declares an attack while your LP are lower than theirs, you may Special Summon 1 Aroma monster from your Deck to your field in face-up Attack Position. You pick it from a menu (the AI takes the first match). Once per turn. *(once per turn)* — *Aroma Gardening face-up in your S&T Zone; your LP < opponent LP; no Archlord Kristya SS lock; a free monster zone; an Aroma monster in your Deck. No cost. Marks EffectOpt AROMA_GARDENING before the Special Summon.*
- **Differs from print:**
  - The summon trigger (gain 1000 LP when you Normal or Special Summon an Aroma monster) is NOT in game. Cond_AromaGardeningOnSummon (aroma_gardening.c:175-190) and Op_AromaGardeningOnSummon (aroma_gardening.c:192-202) are defined, but no file registers them in effect.c and nothing calls them.
  - The 'except during the Damage Step' clause has no code (moot while the summon trigger is missing).
  - The Special Summon is made face-up in Attack Position (DUEL_SUMMON_SPECIAL_FACE_UP_ATK); the printed text does not state a position.
- **Suggestion:** Once per turn: when an opponent's monster declares an attack while your LP are lower than theirs, Special Summon 1 Aroma monster from your Deck.
  - New text: “Once per turn, if your LP are lower and an opponent's monster attacks: Special Summon 1 Aroma monster from your Deck.”
  - Skeleton: **ON_OPP_ATTACK_DECLARE** → `SPECIAL_SUMMON(from=DECK, count=1, pick=True, {card_kind=MONSTER, name_contains=Aroma})` — missing: Trigger 'opponent's monster declares an attack' is not in v1 (Continuous S/T has only ON_STANDBY and PERMANENT). Precondition 'your LP < opponent LP' has no condition step. Once per turn for a Continuous Spell has no built-in (only IGNITION does).
  - Dropped: Gain 1000 LP when you Normal or Special Summon an Aroma monster (not implemented: the summon functions exist but are never registered)
  - Why: The defensive Special Summon is the only working clause, so it is the signature kept.
  - Notes: Working today through the attack-declare hooks (code_8043EF4_hooks.c:1877, ai_attack_hooks.c:248). The printed 'except during the Damage Step' has no code, which is moot while the summon LP is missing. The summon is face-up Attack Position in code; the printed text does not state a position.

### 898 — Aroma Jar

`AROMA_JAR` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Continuous (rule)] Once flipped face-up, Aroma Jar cannot be destroyed by battle while it stays face-up. Card-effect destruction is not blocked. — *Face-up and flagged as flipped (zone->unk4 == AROMA_JAR_FLIPPED, set by TryAromaJarOnFaceUp). Only the battle-destruction paths check this flag.*
  2. [End Phase] At each End Phase (both players'), the controller of each face-up flipped Aroma Jar gains 500 LP per Jar. — *Jar face-up and flipped. No cost.*
- **Differs from print:**
  - The flip flag is set only on the paths that call TryAromaJarOnFaceUp: code_8043EF4_hooks.c:2101, monster_effect_hooks.c:2349, ai_attack_hooks.c:173 and 347, draining_shield_hooks.c:197, call_of_the_haunted_hooks.c:373 and 397. A normal face-up summon sets no flag, so neither effect applies. Other ways to turn it face-up were not traced.
  - The Effect command for Aroma Jar (CanActivateAROMA_JAR, aroma_jar.c:58-65) always returns FALSE, and ActivateAROMA_JAREffect only shows text. This matches the printed text, which has no ignition.
- **Suggestion:** If this card was flipped face-up: during each player's End Phase, gain 500 LP.
  - New text: “If this card was flipped face-up: During each player's End Phase, gain 500 LP.”
  - Skeleton: **ON_END_PHASE** → `CHANGE_LP(who=SELF, amount=500)` — missing: ON_END_PHASE trigger (each player's End Phase) is not in v1. The 'flipped face-up' condition is a state flag with no field in v1.
  - Dropped: Cannot be destroyed by battle while face-up (the flip-only condition is not expressible; CANNOT_BE_DESTROYED_BY_BATTLE alone is unconditional)
  - Why: The per-End-Phase LP ties into the Aroma LP theme (Aroma Garden, Aroma Gardening). The battle protection is a second effect with a flip-only condition.
  - Notes: The flip flag is set only on some paths (code_8043EF4_hooks.c:2101, monster_effect_hooks.c:2349, ai_attack_hooks.c:173 and 347, and others). A normal face-up Summon gets neither effect, which matches the printed 'if flipped'. The Effect command is always FALSE (aroma_jar.c:58-65), which matches the printed text.

### 899 — Blue-Eyes Jet Dragon

`BLUE_EYES_JET_DRAGON` · Effect Monster · **Split (4 → 1)**

- **In-game now (4):**
  1. [Continuous (rule)] While Jet is face-up and Blue-Eyes White Dragon is on your field or in your GY, Jet itself cannot be destroyed by battle or by any destruction (either player's effects included). — *Jet face-up on the field; Blue-Eyes White Dragon in your monster row or your GY (expanded GY list when enabled). No cost.*
  2. [When destroyed] When Blue-Eyes White Dragon (or Blue-Eyes Alternative White Dragon while a BEWD is on the field or GY) is destroyed by battle or card effect, you may Special Summon Jet from your hand to a free monster zone. Once per turn, per duel-turn via EffectOpt. *(once per turn)* — *Jet in your hand; a free monster zone; no Archlord Kristya SS lock; a BEWD on your field or GY. No cost.*
  3. [Other] While BEWD is on your field or GY, you can Special Summon Jet from your hand by placing it on a monster zone. No destruction is needed, and there is no once-per-turn check. — *Jet in hand; BEWD on your field or GY; no Archlord Kristya SS lock; a free monster zone. No cost.*
  4. [Effect menu] From the Effect menu, return 1 card on the field to its owner's hand. The target can be any monster or Spell/Trap on either side (own cards too), except God cards and Jet itself. The controller picks it with the cursor; the AI picks the opponent's first. — *BEWD on your field or GY; the target's owner has a free hand slot. No cost.*
- **Differs from print:**
  - Printed 'other cards you control cannot be destroyed by your opponent's card effects' is implemented as 'Jet itself cannot be destroyed by anyone' (JetDragonProtected checks zone->id == BLUE_EYES_JET_DRAGON, blue_eyes_protect.c:38-45).
  - Printed SS from the GY or hand after any card(s) on the field is destroyed: the code reacts only to a BEWD (or Alt BEWD) being destroyed, and it only Special Summons from hand (no GY SS).
  - The hand Special Summon by placement (effect 3) needs no destruction and has no once-per-turn check. It is not in the printed text.
  - The bounce is not triggered at the Damage Step when Jet battles. It is an Effect-menu ignition. Targets are not limited to the opponent's cards (both sides are valid), and there is no once-per-turn check. MarkMonsterEffectUsed sets only the lock flag (usage table is NONE; lock table is 1 for all ids). Whether that lock blocks a second use was not verified.
  - …and 1 more (see research data).
- **Suggestion:** Once per turn: return 1 card your opponent controls to its owner's hand.
  - New text: “Once per turn: Return 1 card your opponent controls to its owner's hand.”
  - Skeleton: **IGNITION** → `RETURN_TO_HAND(who=OPP, zone=FIELD, count=1, pick=True)` — v1
  - Dropped: Other cards you control cannot be destroyed by opponent's card effects (not in v1; code gives Jet itself protection from all destruction); Special Summon Jet from hand when a BEWD is destroyed, moved to BEWD's own effect (spin-off); Special Summon Jet from hand by placement while BEWD is on the field or GY (not printed; no once-per-turn check); Battle timing: bounce at the start of the Damage Step if this card battles (needs a battle trigger; simplified to IGNITION)
  - Spin-off: The hand Special Summon when a Blue-Eyes White Dragon is destroyed could sit on BEWD's own ON_DESTROYED trigger (ON_DESTROYED, SPECIAL_SUMMON from HAND).
  - Why: The bounce is the card's identity. IGNITION is the one v1 trigger that gives a once-per-turn targeted bounce, which the card works from the Effect menu today.
  - Notes: Simplification: the printed 'if this card battles' requirement is dropped (designer call). Current effect 4 is reachable from the Effect menu (monster_effect_hooks.c:2589). Today it allows own cards as targets, but the printed text says the opponent's, so the new text follows the printed text.

### 900 — Blue-Eyes Solid Dragon

`BLUE_EYES_SOLID_DRAGON` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While face-up, Blue-Eyes Solid Dragon cannot be destroyed by battle or by any destruction. This protection is not in the printed text. — *Solid Dragon face-up on the field. No cost.*
- **Differs from print:**
  - The on-summon negate (target 1 face-up opponent monster and negate its effects) is NOT in game. The Effect-menu body (blue_eyes_solid_dragon.c:41-59 sets the negated mark unk4 \|= 0x80 on the target; activation at :98-114) can never start, because the Effect command is gated (see notes).
  - The Quick Effect (shuffle from the field, Special Summon a BEWD from Deck) is NOT implemented. No hook responds to opponent activations for this card.
  - The protection (effect 1) is not printed. Its condition is only 'face-up', with no once-per-turn or battle-only limit.
- **Suggestion:** When your opponent activates a card: you can shuffle this card into the Deck; Special Summon 1 Blue-Eyes White Dragon from your Deck.
  - New text: “When your opponent activates a card: You can shuffle this card into the Deck; Special Summon 1 Blue-Eyes White Dragon from your Deck.”
  - Skeleton: **ON_OPP_ACTIVATE** → `SHUFFLE_INTO_DECK(who=SELF, zone=MONSTERS, count=1, cost=True)` → `SPECIAL_SUMMON(from=DECK, count=1, pick=False, {card_id=BLUE_EYES_WHITE_DRAGON})` — missing: Self-shuffle as a cost (costs other than LP are not in v1). SHUFFLE_INTO_DECK is not a v1 action.
  - Dropped: On Normal/Special Summon: negate the effects of 1 face-up opponent monster (printed; no code; NEGATE in v1 only answers ON_OPP_ACTIVATE); Cannot be destroyed by battle or any destruction while face-up (not printed; works today: blue_eyes_protect.c:58)
  - Why: The quick-effect recovery of a Blue-Eyes White Dragon is the Blue-Eyes support line. It fits ON_OPP_ACTIVATE and a Deck Special Summon, and only the self-shuffle cost is a gap.
  - Notes: Printed effects do not work today. Only the unprinted protection works, so it is dropped as not printed. The Effect body is unreachable (monster_effect_hooks.c:2339). ON_OPP_ACTIVATE is once per turn in the vocabulary, which matches the printed 'once per turn per effect'. The on-summon negate has no code.

### 901 — Brionac, Dragon of the Ice Barrier

`BRIONAC_DRAGON_OF_THE_ICE_BARRIER` · Synchro Monster · **Needs an effect (none works today)**

- **Summon procedure:** Synchro Summon: 1 Tuner + 1+ non-Tuner monsters, handled by the generic synchro engine (src_custom/synchro_duel.c). No Brionac-specific code.
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The discard + bounce effect never runs in game. It is an Effect-menu ability (activated_effects/brionac_dragon_of_the_ice_barrier.c:204-242), and the Effect command is gated (monster_effect_hooks.c:2339): Brionac is not whitelisted (monsterEffect 0) and is not in the zone list. The effect is therefore unreachable.
  - If the effect could run: 'any number' is not a choice. The count is forced to the maximum, min(cards in hand, opponent's monster and S&T cards) (ComputeDiscardCount, lines 48-58).
  - If the effect could run: cancelling the target pick after the discard has been paid returns the discarded cards' cost without refund and does not mark the effect used (CancelTargeting, lines 148-152).
  - Once-per-turn is not enforced anywhere (CanUseMonsterEffect sees usage NONE).
- **Suggestion:** Once per turn: discard 1 card; return 1 card your opponent controls to its owner's hand.
  - New text: “Once per turn: Discard 1 card; return 1 card your opponent controls to its owner's hand.”
  - Skeleton: **IGNITION** → `DISCARD(who=SELF, count=1, pick=True)` → `RETURN_TO_HAND(who=OPP, zone=FIELD, count=1, pick=True)` — missing: DISCARD as a chosen cost is not in v1 (v1 DISCARD is random).
  - Why: The one printed effect, a discard-for-bounce, is the card's identity. The Synchro procedure is generic and is kept as a procedure.
  - Notes: Unreachable today: Brionac is not whitelisted (monster_effect_hooks.c:2339), so the Effect command plays the forbidden sound. 'Any number' of cards is simplified to 1 (a designer call). The once-per-turn limit is built into IGNITION in v1. The Synchro summon uses the generic engine (synchro_duel.c).

### 902 — Cyber Slash Harpie Lady

`CYBER_SLASH_HARPIE_LADY` · Synchro Monster · **Already one effect**

- **Summon procedure:** Synchro Summon: 1 Tuner + 1+ non-Tuner monsters, handled by the generic synchro engine (src_custom/synchro_duel.c). The printed 'treat 1 Harpie you control as a Tuner' clause has NO code.
- **In-game now (1):**
  1. [Responds to activation] Quick effect, once per turn: when a Spell or Trap is activated, you can return 1 monster your opponent controls, or 1 Harpie monster you control, to its owner's hand. The code also allows the opponent's Spell/Trap cards as targets. Either player's face-up Cyber Slash can respond; the non-activator's copy is checked first. *(once per turn)* — *Cyber Slash Harpie Lady face-up on your monster row (face-down defense position excluded); a valid target exists; the target's owner has a free hand slot. No cost. EffectOpt marked per card id, so the limit is shared by copies. Resolves after the activated card's effect body has run, not before it.*
- **Differs from print:**
  - Printed 'treat 1 Harpie you control as a Tuner' for the Synchro Summon: NOT implemented. synchro_duel.c uses only the per-card Tuner flag (Card_IsTuner, synchro_duel.c:25-29).
  - Printed 'name becomes Harpie Lady on the field or in the GY': only a name-alias helper exists (HarpiePerfumer_TreatsNameAsHarpieLady, permanent_effects/harpie_perfumer.c:28-47), used by Elegant Egotist, Hysteric Party and the Cyber Shield condition (spell_effects_util_hooks.c:33). No general name override was found.
  - Printed targets: 1 monster your opponent controls or 1 Harpie you control. The code also accepts the opponent's Spell/Trap cards (IsValidTargetFor, cyber_slash_harpie_lady.c:104-124).
  - Printed trigger: any Spell/Trap activation, or any effect. The code triggers only on Spell/Trap activation (ACTIVATE_SPELL / ACTIVATE_TRAP flags, cyber_slash_harpie_lady.c:274), not on monster effects.
  - …and 4 more (see research data).
- **Suggestion:** Once per turn, when a Spell/Trap is activated: return 1 monster your opponent controls to its owner's hand (Quick Effect).
  - New text: “Once per turn, when a Spell/Trap Card is activated: Return 1 monster your opponent controls to its owner's hand.”
  - Skeleton: **ON_SPELL_TRAP_ACTIVATE** → `RETURN_TO_HAND(who=OPP, zone=MONSTERS, count=1, pick=True)` — missing: Trigger on ANY player's Spell/Trap activation (ON_OPP_ACTIVATE is opponent-only). Timing: the return must happen before the activated card resolves, and v1 has no response window.
  - Dropped: Name becomes Harpie Lady on the field or in the GY (name override not in v1; only a helper exists); Return 1 Harpie you control as an alternative target (choose-one; the opponent monster option is kept)
  - Why: The Spell/Trap-triggered bounce is the one working effect, and it is the Harpie support line's signature. The synchro Tuner clause is a procedure and is noted, not counted.
  - Notes: Works today as an ON_CARD_ACTIVATE quick effect that resolves after the activated card (spell_effect_hooks.c:267-275; trap_effects_hooks.c:336). The code also allows opponent Spell/Trap cards as targets, which the printed text does not. Not implemented: 'treat 1 Harpie as a Tuner' (synchro_duel.c uses only the per-card Tuner flag). The Effect command returns FALSE (cyber_slash_harpie_lady.c:330-334).

### 903 — Dark Magic Attack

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

### 904 — Dark Magic Inheritance

`DARK_MAGIC_INHERITANCE` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Once per turn: banish 2 Spells from your GY (you pick each one; the spell itself goes to the GY first, so it can be picked), then add 1 Dark Magician-support Spell/Trap from your Deck to your hand. Dark Magic Inheritance is destroyed during resolution. *(once per turn)* — *Needs at least 2 Spells in your GY before activation (the expanded GY is on by default, configs/runtime.c:48). Needs a free hand slot (or Dark Magic Inheritance in hand) and a support S&T in your Deck. Cost: banish 2 Spells from GY. Once per turn via EffectOpt, which is set on resolution.*
- **Differs from print:**
  - The support check is by name substring ('Dark Magician' or 'Dark Magic') or a hard-coded ID list (dark_magic_inheritance.c:17-33, 86-98), not by card text. It can include cards whose text does not mention Dark Magician, and it can miss cards that do mention it but are not on the list.
  - Cancelling the second GY pick returns before any banish, so the once-per-turn use and the destroyed card are spent for nothing (BanishTwoSpellsFromGraveyard, lines 245-268). Cancelling the Deck pick (PickSupportDeckIndex returns 0xFF) happens after the banish, so nothing is added. The printed 'add' is mandatory; the code lets you cancel.
  - Cancelling the first GY pick also returns before any banish, with the same cost as above.
- **Suggestion:** Once per turn: banish 2 Spells from your GY; add 1 Spell/Trap from your Deck that mentions Dark Magician or Dark Magician Girl to your hand.
  - New text: “Once per turn: Banish 2 Spells from your GY; add 1 Spell/Trap from your Deck that mentions Dark Magician or Dark Magician Girl.”
  - Skeleton: **ACTIVATE** → `BANISH(who=SELF, zone=GRAVEYARD, count=2, pick=True, {card_kind=SPELL})` → `SEARCH(count=1, {card_kind=SPELL_OR_TRAP, text_contains=Dark Magician})` — missing: Text-search filter (the card's text mentions Dark Magician or Dark Magician Girl). v1 has only name_contains. Multi-kind filter (Spell or Trap). ACTIVATE has no built-in once-per-turn (only IGNITION does). Banish from the GY as a cost is not in v1.
  - Why: The one printed effect is the Dark Magician support search, which is the card's identity.
  - Notes: Code bugs: cancelling the second GY pick or the first GY pick returns before any banish, so the once-per-turn use is spent for nothing (dark_magic_inheritance.c:245-268). Cancelling the Deck pick happens after the banish, so the printed mandatory add can be cancelled. The support check is a name substring or a hard-coded ID list (dark_magic_inheritance.c:17-33, 86-98), not the card text. The card destroys itself before the banish, so it can banish itself.

### 905 — Dark Magic Veil

`DARK_MAGIC_VEIL` · Normal Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Pays 1000 LP (no LP cost if Spell Economics is active) and Special Summons 1 DARK Spellcaster from your hand or Graveyard to your monster zone, then the card is sent to the GY. If both hand and GY have a candidate, the player picks the source (A = hand, B = GY); the AI prefers the hand. Hand candidates are chosen by the player from a hand list; GY candidates from a deck-menu list when more than one. AI takes the highest-ATK candidate. — *Monster zone free for the active duelist; not blocked by Archlord Kristya SS lock; LP must be strictly greater than 1000 (LP 1000 cannot pay) unless Spell Economics; at least one card with ATTRIBUTE_SHADOW and TYPE_SPELLCASTER in hand or GY.*
- **Differs from print:**
  - Card subtype (Normal Spell) is inferred: the code sends the card to the GY after resolution (dark_magic_veil.c:364) and the data does not record a subtype.
  - Dark Spellcaster test is ATTRIBUTE_SHADOW plus TYPE_SPELLCASTER (dark_magic_veil.c:36-44), which matches the printed DARK Spellcaster.
- **Suggestion:** Pay 1000 LP to Special Summon 1 DARK Spellcaster from your hand or Graveyard.
  - New text: “Pay 1000 LP; Special Summon 1 DARK Spellcaster from your hand or Graveyard.”
  - Skeleton: **ACTIVATE** → `CHANGE_LP(who=SELF, amount=-1000)` → `SPECIAL_SUMMON(from=HAND_OR_GRAVEYARD, count=1, pick=True, {card_kind=MONSTER, attribute=DARK, type=SPELLCASTER})` — missing: SPECIAL_SUMMON takes one 'from' zone; the printed hand-or-Graveyard source needs a two-zone value (HAND_OR_GRAVEYARD). Nothing else is missing.
  - Why: It is the card's only effect and its identity: an LP-cost revive of a DARK Spellcaster. It already works in-game.
  - Notes: The LP cost is a 'pay LP' step, which v1 allows. Code currently requires LP above 1000, so LP 1000 cannot pay; the designer should state the threshold. Normal Spell subtype is inferred by research.

### 906 — Dark Magical Circle

`DARK_MAGICAL_CIRCLE` · Continuous Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Looks at the top 3 cards of your Deck. If one is Dark Magician (monster) or a Spell/Trap that mentions Dark Magician and your hand has an empty slot, you add one to hand (player picks from a deck-menu list if there are several; AI takes the topmost candidate). The other cards go back on top in their original order. The card stays face-up on the field as a continuous spell. — *Hand needs an empty slot; if no eligible card or no room, all 3 are returned to the top unchanged.*
  2. [On summon] When the Dark Magician card itself is Normal or Special Summoned to the field of the player who controls a face-up Dark Magical Circle, that player may target 1 card the opponent controls (monster zone or Spell/Trap zone; spell-immune monsters excluded) and banish it. The player picks with the cursor; the AI takes the first valid zone scanning fixed rows 0-3 and columns 0-4 (not the highest-ATK card). *(once per turn)* — *Circle must be face-up on the summoner's backrow (Duel_FindBackrowCard ... TRUE); summoned card ID must be exactly DARK_MAGICIAN; a valid target must exist.*
  - Note: The banish when Dark Magician is summoned is a registry row (ON_SUMMON). Before the registry fix in this branch it never ran; it runs now.
- **Differs from print:**
  - Printed 'place the remaining cards on top in any order' is not offered: the code always restores the original order (dark_magical_circle.c:304-308).
  - Printed '(except during the Damage Step)' is not checked by the summon trigger.
  - The summon trigger only matches card ID DARK_MAGICIAN (dark_magical_circle.c:191). Dark Magician of Destruction, whose name text contains 'Dark Magician', does not trigger it because there is no name-change code.
  - 'Mentions Dark Magician' for the look-at-3 search is an approximation: a hard-coded ID list (dark_magical_circle.c:19-41) plus a name substring match on 'Dark Magician'.
  - …and 1 more (see research data).
- **Suggestion:** When Dark Magician is Normal or Special Summoned to your field: banish 1 card your opponent controls.
  - New text: “When Dark Magician is Normal or Special Summoned to your field: Banish 1 card your opponent controls. Once per turn.”
  - Skeleton: **ON_OTHER_CARD_SUMMON** → `BANISH(who=OPP, zone=FIELD, count=1, pick=True)` — missing: Trigger on another named card being summoned (ON_SUMMON only watches THIS card). Once-per-turn on a non-IGNITION trigger. Also needs a summon-trigger filter for card ID DARK_MAGICIAN.
  - Dropped: Activation: look at the top 3 cards of your Deck, add 1 Dark Magician or Dark Magician-mentioning Spell/Trap to hand, rest back on top (top-3 look and reorder are not in v1; a plain SEARCH is the simplified form)
  - Spin-off: A new Dark Magician Spell carries SEARCH (name_contains 'Dark Magician', from Deck to hand).
  - Why: The banish reaction to Dark Magician's summon is the effect the Circle is known for and it punishes the opponent. The look-at-3 search is the weaker half.
  - Notes: Research: the summon trigger only matches ID DARK_MAGICIAN, so Dark Magician of Destruction does not trigger it. The 'except during the Damage Step' check is not coded and would need a timing condition. Target pick: the AI takes the first valid zone, not the highest ATK.

### 907 — Dark Magician of Destruction

`DARK_MAGICIAN_OF_DESTRUCTION` · Fusion Monster · **Already one effect**

- **Summon procedure:** Printed: Dark Magician + 1 LIGHT or DARK monster; Fusion Summon, or Special Summon from Extra Deck during a turn a Spell Card or effect is activated (once per turn). Code: no gFusionRecipes row for ID 907 (src_custom/fusion_recipes.c:6-54) and no other summon code found for this ID, so not implemented.
- **In-game now (1):**
  1. [On summon] While face-up on the field (checked on each permanent-effect scan), if its controller has an empty hand slot and a Dark Magician or Dark Magician-mentioning card in the Deck, the first such card from the top of the Deck is added to hand automatically (no prompt, no opt-out). The effect is then marked used for this time on the field. — *Zone unk4 must be 0 (checked at dark_magician_of_destruction.c:102); empty hand slot; eligible card in Deck (top to end).*
- **Differs from print:**
  - Name becomes Dark Magician on the field and in the GY: no code (no name override for ID 907 anywhere outside debug; card_name_overrides.c covers other DM cards only).
  - Summon restriction (must be Fusion Summoned or Special Summoned during a Spell turn, once per turn): no recipe and no restriction code.
  - The 'if Special Summoned' condition is effectively inverted: the gate zone->unk4 != 0 returns FALSE, but Special Summons set unk4 = 2 (duel_helpers.c:410-413). So a Special Summoned copy never triggers; only a Normal Summoned copy (unk4 = 0) does. Verify in game.
  - Search is automatic and picks the first match from the top of the Deck, not a player choice; the printed 'You can' is not offered.
  - …and 1 more (see research data).
- **Suggestion:** If this card is Special Summoned: add 1 Dark Magician or a card that mentions it from your Deck to your hand.
  - New text: “If this card is Special Summoned: add 1 Dark Magician or a card that mentions Dark Magician from your Deck to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {name_contains=Dark Magician})` — missing: ON_SUMMON has no 'if Special Summoned' gate (it fires on Normal and Special alike). Either add a summon-type gate or drop the gate from the text.
  - Dropped: Name becomes Dark Magician on the field and in the GY (static name override; not in v1; research did not count it as an effect)
  - Why: The Deck search is the card's only effect and the Dark Magician support engine it is built around. It is one step in v1.
  - Notes: Fusion procedure: no gFusionRecipes row exists for ID 907, and the Extra-Deck-during-a-Spell-turn summon is not coded. Simplify to a plain Fusion recipe (Dark Magician + LIGHT or DARK monster). Research: the 'if Special Summoned' test is inverted in code (Special Summons set the mark that blocks it), so Special Summoned copies never search today. 'Mentions Dark Magician' is a name-substring match, not card text. The printed 'You can' becomes mandatory in v1.

### 908 — Deep-Eyes White Dragon

`DEEP_EYES_WHITE_DRAGON` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] While face-up on the field (checked on each permanent-effect scan) and a Dragon-Type monster is in its controller's GY, this card's ATK is raised to that Dragon's base ATK. The first Dragon in GY order is used (not the highest). The boost is applied as temp stages of 500 ATK each, rounded up. The effect is mandatory (no prompt) and is used up for this time on the field. — *Zone unk4 must be 0; a Dragon-Type monster in the controller's GY; base ATK from gCardData_NEW.*
- **Differs from print:**
  - Blue-Eyes trigger (Special Summon from hand, 600 damage per different-name Dragon in GY): not implemented. The source only has a 'Printed remainder omitted' comment (deep_eyes_white_dragon.c:98, 121).
  - 'If destroyed by a card effect on the field: destroy all opponent monsters': not implemented (no code path).
  - Printed 'If Normal or Special Summoned' is not checked. Special Summoned copies never trigger because unk4 = 2 after a Special Summon (duel_helpers.c:410-413).
  - Stat boost is a temp stage (IncrementTempStage). ResetTempStagesForAllCards runs at the start of every permanent-effect scan (permanent_effect_hooks.c:1386), while the effect is gated off after first use (unk4 = 1). The ATK boost therefore probably disappears at the next scan. Verify in game.
  - …and 1 more (see research data).
- **Suggestion:** When a face-up Blue-Eyes you control is destroyed: Special Summon this card from your hand and inflict 600 damage to your opponent.
  - New text: “When a face-up Blue-Eyes you control is destroyed: Special Summon this card from your hand and inflict 600 damage to your opponent.”
  - Skeleton: **ON_OTHER_CARD_DESTROYED** → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=DEEP_EYES_WHITE_DRAGON})` → `CHANGE_LP(who=OPP, amount=-600)` — missing: Trigger on another card (a Blue-Eyes) being destroyed, firing while this card is in hand. Condition 'you have a Dragon in your GY' is not in v1. Damage that scales with different-name Dragons in GY is not in v1 (fixed 600 used here, a design choice).
  - Dropped: Target 1 Dragon in your GY; this card's ATK becomes that monster's ATK (works in-game today via temp stages, but it is unreliable and not the signature); If destroyed by a card effect while on the field: destroy all monsters your opponent controls (not implemented; moved to spin-off)
  - Spin-off: Destroy all monsters your opponent controls (DESTROY who OPP, zone MONSTERS, count ALL) on a Dragon or Blue-Eyes monster, triggered when it is destroyed by a card effect.
  - Why: The Blue-Eyes trigger is the card's identity and the reason Blue-Eyes decks run it. It is not implemented today, so the ATK copy stays out to keep one effect.
  - Notes: The printed 600 is per different-name Dragon in GY; the fixed 600 is a simplification the designer must approve. Research: Special Summoned copies never trigger the ATK copy (unk4 gate), and the ATK boost probably clears at the next scan. Printed 'Normal or Special Summoned' is not checked by the current code.

### 909 — Dragon Spirit of White

`DRAGON_SPIRIT_OF_WHITE` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] While face-up on the field (checked on each permanent-effect scan), if the opponent controls a face-up or face-down Spell/Trap, the player may target 1 of them and banish it. The player picks with the cursor; cancelling still uses up the effect. The AI picks the first valid card in row order. — *Zone unk4 must be 0. At least one non-monster card in the opponent's backrow (EffectCond_SpellTrapOnBackrow, effect_conditions.c:17-29).*
- **Differs from print:**
  - Quick Effect (Tribute this card, Special Summon Blue-Eyes White Dragon from hand while the opponent controls a monster): not implemented. No code references this card outside the permanent-effect file and the table.
  - 'Always treated as a Blue-Eyes card' and 'treated as a Normal Monster in hand/GY': no code (no name or type override for ID 909).
  - Printed 'When Normal or Special Summoned' has no summon gate in code. Special Summoned copies never trigger (unk4 = 2 after Special Summon, duel_helpers.c:410-413).
  - CancelTargeting sets unk4 = 1, so backing out of the target prompt uses up the effect (dragon_spirit_of_white.c:41).
- **Suggestion:** When this card is Normal or Special Summoned: banish 1 Spell/Trap your opponent controls.
  - New text: “When this card is Normal or Special Summoned: Banish 1 Spell/Trap your opponent controls.”
  - Skeleton: **ON_SUMMON** → `BANISH(who=OPP, zone=SPELL_TRAP, count=1, pick=True)` — missing: BANISH zone list has FIELD and GRAVEYARD only; a SPELL_TRAP zone value is needed (DESTROY already accepts SPELL_TRAP, so this is a one-word addition).
  - Dropped: Quick Effect: Tribute this card; Special Summon 1 Blue-Eyes White Dragon from your hand while your opponent controls a monster (no working code; tribute cost is not in v1); Always treated as a Blue-Eyes card, and a Normal Monster in hand and GY (name and type riders; not in v1)
  - Spin-off: Tribute-cost Quick Effect (Special Summon Blue-Eyes White Dragon from hand) on a new Blue-Eyes monster; needs tribute-cost support.
  - Why: The banish on summon is the one in-game effect that is expressible in v1 with ON_SUMMON, and it fixes the Special Summon gap the research found.
  - Notes: Research: Special Summoned copies never trigger today (unk4 gate, duel_helpers.c:410-413). ON_SUMMON fires for both, so the new design fixes that. Cancelling the target still uses up the effect in code; v1 has no cancel path.

### 910 — El Shaddoll Construct

`EL_SHADDOLL_CONSTRUCT` · Fusion Monster · **Split (3 → 1)**

- **Summon procedure:** Printed: 1 Shaddoll monster + 1 LIGHT monster, must be Fusion Summoned. Code: Shaddoll Fusion, El Shaddoll Fusion and Nephe-Shaddoll Fusion filter gFusionRecipes for Shaddoll-named FUSION_CARD results (shaddoll_fusion.c:27, el_shaddoll_fusion.c:26, nephe_shaddoll_fusion.c:72), but gFusionRecipes (fusion_recipes.c:6-54) has no row whose result is EL_SHADDOLL_CONSTRUCT, so these spells find no feasible recipe for it.
- **In-game now (3):**
  1. [On summon] While face-up on the field (permanent-effect scan), if its controller's Deck contains a card whose name includes 'Shaddoll', the topmost such card is sent to the GY automatically. This effect is used up for this time on the field. — *Zone unk4 must be 0; a Shaddoll card in the Deck (name match).*
  2. [When destroyed] When this card is sent from the field to the GY while it is the top card of the GY, the controller adds the first Shaddoll Spell/Trap found in the GY to hand (automatic, no choice), if the hand has an empty slot. — *This card is the top card of its owner's GY; sent from the field (gGraveyardSendWasFromField); not during a deferred battle draw.*
  3. [Battle destruction] At the start of the Damage Step, if this card battles a monster whose zone is marked as Special Summoned (unk4 == 2), that monster is sent to the GY (destroyed). Battle types 1, 2, 3 and 5 are covered. Skipped during AI simulation. — *Battling monster must be on the field with unk4 == 2.*
- **Differs from print:**
  - Summon procedure: no recipe row, so the Shaddoll fusion spells cannot produce this card as the code stands.
  - Effect 1 is gated on unk4 == 0, but Special Summons set unk4 = 2 (duel_helpers.c:410-413). A Special Summoned copy (the only way a Fusion Monster enters) never mills. Verify in game.
  - Mill and GY recovery pick the first match in list order, not a player choice.
- **Suggestion:** When this card is sent from the field to your Graveyard: add 1 Shaddoll Spell/Trap from your Graveyard to your hand.
  - New text: “When this card is sent from the field to your Graveyard: Add 1 Shaddoll Spell/Trap from your Graveyard to your hand.”
  - Skeleton: **ON_DESTROYED** → `ADD_FROM_GY(count=1, pick=True, {name_contains=Shaddoll, card_kind=SPELL_OR_TRAP})` — missing: card_kind takes one value; Shaddoll Spell/Trap needs SPELL_OR_TRAP (without it the filter also picks Shaddoll monsters). One-word addition.
  - Dropped: If Special Summoned: send 1 Shaddoll card from Deck to GY (ON_SUMMON gate is broken in code; MILL has no filter in v1; a good spin-off); At the start of the Damage Step, destroy a Special Summoned monster this card battles (damage-step effect; not in v1)
  - Spin-off: A new Shaddoll monster: when Special Summoned, send 1 Shaddoll card from Deck to GY (needs a filtered MILL).
  - Why: The Graveyard recovery of a Shaddoll Spell/Trap is the card-advantage effect that already works in-game and maps to ON_DESTROYED plus ADD_FROM_GY.
  - Notes: Fusion procedure: no gFusionRecipes row has this card as its result, so the Shaddoll fusion spells cannot make it. Simplify with a plain recipe (1 Shaddoll + 1 LIGHT monster) to make the procedure work. Research: the GY recovery picks the first match in list order, not a player choice. Printed 'sent to GY' includes non-destroy cases; ON_DESTROYED covers destroy only.

### 911 — El Shaddoll Winda

`EL_SHADDOLL_WINDA` · Fusion Monster · **Split (3 → 1)**

- **Summon procedure:** Printed: 1 Shaddoll monster + 1 DARK monster; must be Fusion Summoned. Code: no gFusionRecipes row for ID 911, so the Shaddoll fusion spells cannot produce it. The only code that places it is Shaddoll Schism (trap_effects/shaddoll_schism.c:29-76), which Special Summons it to the inactive duelist's monster zone from Deck (else hand) after banishing a Shaddoll monster from GY.
- **In-game now (3):**
  1. [Continuous (rule)] While face-up on the field, this card cannot be destroyed by card effects (any source). The check sits in Duel_DestroyZone (the effect-destruction path) and does not look at who controls the effect, so the owner's own effects are also blocked. — *A face-up Winda on either side of the field.*
  2. [Continuous (rule)] While face-up on the field, each duelist can Special Summon only once per turn. A per-duelist bit is set on each Special Summon made while Winda is face-up and blocks further Special Summons by that duelist until the turn boundary. Normal Summons are not restricted. — *Face-up Winda on the field; the bit is set only by Special Summons that complete while Winda is face-up.*
  3. [When destroyed] When this card is sent from the field to the GY while it is the top card of its owner's GY, the controller adds the first Shaddoll Spell/Trap found in the GY to hand (automatic, no choice), if the hand has an empty slot. — *This card is the top card of its owner's GY; sent from the field; hand has an empty slot.*
- **Differs from print:**
  - 'Opponent's card effects' is not enforced: the destroy guard does not check the source, so the owner's own card effects are also blocked.
  - Summon restriction (Fusion Summon only): no recipe row. The only code path is Shaddoll Schism, which Special Summons it directly.
  - The Special Summon lock treats the Special Summon that brings Winda out as counted only if it completes after Winda is placed (duel_helpers.c:567 runs after placement). Not verified.
  - Winda's GY recovery picks the first match in GY order, not a player choice.
- **Suggestion:** This card cannot be destroyed by card effects.
  - New text: “This card cannot be destroyed by card effects.”
  - Skeleton: **RULE** flags: `CANNOT_BE_DESTROYED_BY_EFFECT` — v1
  - Dropped: Each player can only Special Summon monster(s) once per turn while this card is face-up (a per-duelist lock; no v1 rule flag); If sent to the GY while on top of the GY: add 1 Shaddoll Spell/Trap from your GY to hand (also on El Shaddoll Construct, which is kept)
  - Spin-off: Each player can Special Summon only once per turn while this card is face-up; for a new Shaddoll monster (needs a new per-duelist RULE flag).
  - Why: Destruction protection is Winda's defining effect and the only one that maps directly to an existing RULE flag, so it is the one to keep.
  - Notes: Scope: CANNOT_BE_DESTROYED_BY_EFFECT blocks every card effect, including the owner's; the printed text says 'opponent's'. The new text follows the flag, so the designer must accept the broader scope or ask for a source check. Battle destruction is not blocked, as printed. Fusion procedure: no gFusionRecipes row exists for ID 911; only Shaddoll Schism places it. Add a plain recipe (Shaddoll + DARK monster).

### 912 — Eternal Soul

`ETERNAL_SOUL` · Continuous Trap · **Split (2 → 1)**

- **In-game now (2):**
  1. [Turn start] At the start of the opponent's turn, if this trap is face-down in its controller's backrow, it activates: the controller Special Summons 1 Dark Magician from hand, or from GY if none is in hand. Requires a free monster zone and no Archlord Kristya SS lock. — *Face-down Eternal Soul in the inactive (trap owner's) backrow at turn start; monster zone free; not Archlord-locked.*
  2. [Turn start] Same turn-start activation, fallback branch: if the Dark Magician summon above did not happen, the controller adds the first Dark Magic Attack or Thousand Knives found in the Deck to hand (if the hand has room). Deck order, no choice. — *Runs only when neither the hand nor GY Dark Magician summon succeeded, or the monster zone is full or Archlord-locked; hand slot free.*
- **Differs from print:**
  - Protection of Dark Magicians from opponent's card effects: not implemented. The trap's zone->unk4 = 1 mark (eternal_soul.c:75) is not read by any immunity check, and Duel_ZoneIsImmuneToSpellEffects (duel_helpers.c:3333-3346) has no Dark Magician entry.
  - 'If this face-up card leaves the field: destroy all monsters you control': not implemented.
  - The trap is sent to the GY during activation. Duel_ActivateContinuousTrapPreamble (duel_helpers.c:3454-3459) calls Duel_ActivateContinuousZone (flip up) and then Duel_DestroyZone on the same zone (line 3458). As written, the card does not remain on the field. This matches the 'one-shot' behaviour of the turn-start path but contradicts the printed continuous text. Verify in game.
  - Trap dispatcher wiring is a TODO comment (trap_effect_hooks.c:470-471); the turn-start route (turn_effect_hooks.c:475) is the path actually used.
  - …and 1 more (see research data).
- **Suggestion:** Once per turn: Special Summon 1 Dark Magician from your hand or Graveyard.
  - New text: “Once per turn, activate this card: Special Summon 1 Dark Magician from your hand or Graveyard.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=HAND_OR_GRAVEYARD, count=1, pick=True, {card_kind=MONSTER, name_contains=Dark Magician})` — missing: SPECIAL_SUMMON two-zone source (HAND_OR_GRAVEYARD), as on Dark Magic Veil. ACTIVATE has no built-in once-per-turn (only IGNITION does). The continuous trap must stay on the field after activation, which the current code does not do.
  - Dropped: Dark Magicians you control are unaffected by your opponent's card effects (archetype-wide immunity; no v1 flag); If this face-up card leaves the field: destroy all monsters you control (leave-field trigger; not implemented); Fallback branch or choice: add 1 Dark Magic Attack or Thousand Knives from Deck to hand (second half of a choose-one menu)
  - Spin-off: SEARCH (name_contains 'Dark Magic Attack' or 'Thousand Knives', from Deck to hand) on a new Dark Magician Spell or Trap.
  - Why: The once-per-turn Dark Magician revive is the card's support effect and the first option of its choose-one menu. The immunity is the signature but has no v1 flag.
  - Notes: Research: Duel_ActivateContinuousTrapPreamble sends the trap to the GY during activation (duel_helpers.c:3454-3459), so the printed continuous text does not hold today. Trap-dispatch wiring is a TODO; the turn-start route is what runs. The per-turn limit in code comes from the card leaving the field, not an EffectOpt flag.

### 913 — Evil HERO Adusted Gold

`EVIL_HERO_ADUSTED_GOLD` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Activated from hand: discard this card to search 1 Dark Fusion from Deck to hand (or Supreme King's Castle if no Dark Fusion; otherwise the first Spell/Trap in Deck whose name contains 'Dark Fusion'). The searched card is added after the discard. This is a hand-only effect; the field activation path is dead (see notes). — *Card in hand; at least one empty hand slot; a valid search target exists in the Deck (Duel_FindDeckCardIndex or name match).*
- **Differs from print:**
  - 'Once per turn' is not enforced on the hand path (no EffectOpt or usage check in CanActivateEvilHeroAdustedGoldFromHand). The 'Printed remainder omitted' comment is at evil_hero_adusted_gold.c:63 (and :85 for the hand path).
  - 'Cannot attack unless you control a Fusion Monster': not implemented. ID 913 appears only in the activated-effect file, the hand dispatch and the table declarations (grep).
  - Search target includes Supreme King's Castle, which is not a Dark Fusion card by printed text; the 'lists Dark Fusion' test is a name-substring approximation.
  - The field ignition CanActivateEVIL_HERO_ADUSTED_GOLD (evil_hero_adusted_gold.c:58-63) always returns FALSE, so the card has no field effect; the activation text function is only displayed.
- **Suggestion:** Discard this card: add 1 Dark Fusion, or a card that lists Dark Fusion, from your Deck to your hand.
  - New text: “Discard this card: add 1 Dark Fusion or a card that lists Dark Fusion from your Deck to your hand. Once per turn.”
  - Skeleton: **IGNITION_FROM_HAND** → `SEARCH(count=1, {name_contains=Dark Fusion, exclude_self})` — missing: Discard-this-card is a cost (only LP costs are in v1). Hand-activated trigger is not in v1. 'Lists Dark Fusion' is a name match here, not card text.
  - Dropped: Cannot attack unless you control a Fusion Monster (printed; never implemented; CANNOT_ATTACK is unconditional in v1)
  - Why: The Dark Fusion search is the only effect the card has in-game, and it is the Evil HERO support it exists for.
  - Notes: Printed text has two clauses, so verdict is SPLIT even though research counted 1 implemented effect. Research: once per turn is not enforced on the hand path. Search target includes Supreme King's Castle in code, which is not a Dark Fusion card by printed text; leave it out of the new design.

### 914 — Evil HERO Dark Gaia

`EVIL_HERO_DARK_GAIA` · Fusion Monster · **Split (2 → 1)**

- **Summon procedure:** Printed: 1 Fiend + 1 Rock-Type monster; must be Special Summoned with Dark Fusion and cannot be Special Summoned by other ways. Code: no gFusionRecipes row for ID 914 (src_custom/fusion_recipes.c:6-54), so Dark Fusion (spell_effects/dark_fusion.c) cannot produce it. The 'cannot be SS by other ways' rule is not enforced (no entry in Duel_CardCannotBeSpecialSummoned, duel_helpers.c:425-446).
- **In-game now (2):**
  1. [Continuous (stats)] Its ATK is the sum of the base ATK of the Fusion Materials, stamped at the moment of a recipe fusion summon (fusion_duel.c:974-997). With no stamp it shows its base data ATK (0). Unreachable at present because no recipe exists. — *Only after a fusion summon through a recipe; the stamp is per-zone (permanent_effects/evil_hero_dark_gaia.c:30-44).*
  2. [Damage calculation] After a battle in which Dark Gaia attacks a Defense Position monster (or an opponent's Dark Gaia attacks one of your Defense Position monsters) and that monster survives, only that monster is flipped face-up in Attack Position and its ATK is reduced by ceil((ATK/2)/500) temp stages of 500. Nothing happens if the defender was sent to the GY. Flip effects are not run by the code path, and no other monster is affected. — *Dark Gaia is involved in a battle with a Defense Position monster; the defender survives (no GY flag).*
- **Differs from print:**
  - Printed 'change ALL Defense Position monsters your opponent controls to Attack Position' on declaration: the code handles only the single monster in the battle, after damage (evil_hero_dark_gaia.c:121-138).
  - The ATK halving is not in the printed text. It is applied as a temp stage, which ResetTempStagesForAllCards clears on each permanent-effect scan (permanent_effect_hooks.c:1386), so it probably does not persist. Verify in game.
  - The printed 'Dark Fusion only' summon restriction is not enforced; the card is not in any recipe, so no summon path reaches it.
  - fusion_duel.c:866-895 would call FlipCardFaceDown on a fusion result unless it is in the exclusion list; Dark Gaia is not in that list, unlike Darkest Knight. Unreachable at present.
  - …and 1 more (see research data).
- **Suggestion:** When this card declares an attack: change all Defense Position monsters your opponent controls to face-up Attack Position.
  - New text: “When this card declares an attack: Change all Defense Position monsters your opponent controls to face-up Attack Position.”
  - Skeleton: **ON_ATTACK_DECLARED** → `CHANGE_POSITION(who=OPP, zone=MONSTERS, count=ALL, {position=DEFENSE})` — missing: Trigger on this card declaring an attack (not in v1). CHANGE_POSITION action (not in v1). 'position' filter field (not in v1). Flip effects must not run, so the action needs a no-flip option.
  - Dropped: Original ATK equals the combined original ATK of the Fusion Materials (material-stamped stat; no v1 equivalent); After battle with a Defense Position monster, halve its ATK (not in the printed text; in-game only, and it is a temp stage that is cleared each scan)
  - Why: The attack-declared position change is the card's identity and the effect that makes it a Dark Fusion attacker. The material-based ATK cannot be expressed in v1.
  - Notes: Fusion procedure: no gFusionRecipes row for ID 914, so Dark Fusion cannot produce it. Simplify to a plain recipe (1 Fiend + 1 Rock monster) and drop the 'cannot be Special Summoned by other ways' rule from the text, since it is not enforced today. The printed 'all' Defense Position monsters is kept; the code only flips the one battled monster.

### 915 — Evil HERO Darkest Knight

`EVIL_HERO_DARKEST_KNIGHT` · Fusion Monster · **Split (4 → 1)**

- **Summon procedure:** Printed: 1 Fiend + 1 Warrior monster; must be Special Summoned with Dark Fusion. Code: no gFusionRecipes row for ID 915 (fusion_recipes.c:6-54), so the post-fusion hook at fusion_duel.c:929-930 is unreachable at present.
- **In-game now (4):**
  1. [When destroyed] When this card leaves the field (leave-field, destroy and battle-destroy events), its controller automatically Special Summons the first Fiend or Warrior found in their GY to their monster zone in ATTACK position. Shares the once-per-turn flag with effect 4. Not prompted. *(once per turn)* — *Not during gHideEffectText (AI simulation); EffectOpt not used this turn; Archlord Kristya SS lock not active; a free monster zone; a Fiend or Warrior in the GY that is not on the Cannot-SS list.*
  2. [Continuous (stats)] While this card is face-up on the field, every monster controlled by the opposing side loses ATK equal to its stored Stage count times 500. The stage count is ceil(sum of material base ATK / 500), minimum 1 (500 ATK). Applied through the stat hooks for each opponent monster. Only set after a recipe fusion summon, so unreachable at present. — *Face-up Darkest Knight; the stat is stamped at fusion summon.*
  3. [Continuous (rule)] Second attack: the zone is marked unk4 = 2 at fusion summon, and the generic extra-attack unlock then allows one more attack per turn (the unlock is gated by effectUsedThisTurn). The printed 'during each Battle Phase' is not reproduced. Unreachable at present except through the generic Special Summon mark (see notes). *(once per turn)* — *Post-attack call of TryUnlockUnk4MarkedExtraAttack; zone unk4 >= 2.*
  4. [Effect menu] Not in printed text: from the field Effect menu, once per turn, Special Summons the first Fiend or Warrior from your GY (in ATTACK position). Shares the once-per-turn flag with effect 1 and marks the monster effect used (usage table ONCE, so once per time on the field). *(once per turn)* — *Face-up Darkest Knight in the monster zone; CanUseMonsterEffect; EffectOpt not used; free monster zone; Archlord lock not active; a Fiend or Warrior in GY.*
- **Differs from print:**
  - Leave-field summon goes to ATTACK position (DUEL_SUMMON_SPECIAL_FACE_UP_ATK via Duel_DefaultSpecialSummonOpts, duel_helpers.c:250-259); printed says Defense Position.
  - No 'Special Summoned' or 'by an opponent's card' condition: any leave-field event triggers it (controller of the leaving card, ON_LEAVE_FIELD/ON_DESTROY/ON_BATTLE_DESTROY subscriptions at darkest_knight.c:134-136).
  - Effect 4 (ignition to Special Summon a Fiend or Warrior from GY) does not appear in the printed text.
  - The 'second attack during each Battle Phase' is reduced to one extra attack per turn (effectUsedThisTurn gate in extra_attack_unk4.c:8-17).
  - …and 2 more (see research data).
- **Suggestion:** While this card is face-up on the field, all monsters your opponent controls lose 1000 ATK.
  - New text: “While this card is face-up on the field, all monsters your opponent controls lose 1000 ATK.”
  - Skeleton: **PERMANENT** → `STAGE(who=OPP, stages=-2, target=ALL, {card_kind=MONSTER})` — missing: STAGE moves ATK and DEF together; the printed drain is ATK only (an ATK-only option is needed). Also a design change: the printed drain equals the materials' total ATK, which has no v1 equivalent, so a fixed amount (1000 here) is used.
  - Dropped: Can make a second attack during each Battle Phase (RULE EXTRA_ATTACK in v1 gives one extra attack; in-game it is only once per turn; moved to spin-off); If this face-up Special Summoned card leaves the field by an opponent's card: target 1 Fiend or Warrior in your GY and Special Summon it in Defense Position (leave-field trigger and DEF position not in v1); Ignition: Special Summon a Fiend or Warrior from your GY (not in the printed text; in-game only)
  - Spin-off: Second attack (RULE EXTRA_ATTACK) on a new Evil HERO Fusion Monster.
  - Why: The ATK drain is the card's main printed effect. A fixed 1000 keeps it while using a stage count, at the cost of making the amount a design choice.
  - Notes: Research: the drain is unreachable today because no recipe row produces this card. Stage rounding: 1000 ATK is exactly 2 stages, so no rounding is needed. The printed amount is material-based and the code over-drains by rounding up to 500 steps. Fusion procedure: no recipe row; the 'Special Summoned with Dark Fusion' restriction is a procedure, not an effect.

### 916 — Evil HERO Dead-End Prison

`EVIL_HERO_DEAD_END_PRISON` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Effect menu] Hand effect: if you control a Fusion Monster (any card with FUSION_CARD color) and have an empty monster zone, this card is Special Summoned from hand to your monster zone face-up in ATTACK position. No once-per-turn limit is enforced on this path. — *This card in hand; a Fusion Monster in your monster row; free monster zone; Archlord Kristya SS lock not active.*
  2. [Effect menu] From the field Effect menu, once per turn: sends the first card whose name contains 'HERO' (monster) from your Deck to your GY. The Deck is then shuffled. Limited to once per turn by the EffectOpt flag and once per time on the field by the usage table value (ONCE). *(once per turn)* — *Face-up card in the monster zone; EffectOpt not used this turn; CanUseMonsterEffect (usage ONCE: effectExhausted must be FALSE); a HERO monster in the Deck.*
- **Differs from print:**
  - Hand Special Summon 'once per turn this way' is not enforced (no EffectOpt or usage check on TrySpecialSummonEvilHeroDeadEndPrisonFromHand).
  - 'Fusion Monster that must be Special Summoned with Dark Fusion' is treated as any FUSION_CARD color monster (evil_hero_dead_end_prison.c:26-32, 35-47).
  - Fusion material substitute (use this card as one named material for a HERO fusion this turn): not implemented; no reference to ID 916 in fusion_duel.c or the recipe code.
  - Field effect is limited to once per time on the field (usage table value 1 = EFFECT_USAGE_ONCE, cleared on placement) in addition to once per turn, which is stricter than the printed once-per-turn. Verify with the usage table entry (card_data_hooks.c, index 0x0394).
  - …and 2 more (see research data).
- **Suggestion:** Once per turn: send 1 HERO monster from your Deck to your Graveyard.
  - New text: “Summon from hand if you control a Dark Fusion monster. Once per turn: Send 1 HERO monster from your Deck to your GY.”
  - Skeleton: **IGNITION** → `MILL(who=SELF, count=1, {card_kind=MONSTER, name_contains=HERO})` — missing: MILL has no filter, so it cannot pick a HERO from the Deck (one new filter on MILL). The hand Special Summon is a summon procedure; it needs a 'you control a Fusion Monster' condition, which is not in v1.
  - Dropped: Fusion material substitute: use this card as one named HERO material this turn (rule effect; not implemented)
  - Why: The Deck-to-GY HERO send is the one field effect the code runs today. The hand Special Summon is kept in new_text as a summon procedure, per the brief, and is not counted as the effect.
  - Notes: Judgment call: I treated the hand Special Summon as a summon procedure (not an effect), so the one effect is the mill. If the designer counts the hand Special Summon as the effect, the signature changes and it needs a hand-activated trigger (not in v1). Research: the field effect is once per time on the field (stricter than printed) and shuffles the Deck afterwards (not printed); drop the shuffle.

### 917 — Evil HERO Infernal Gainer

`EVIL_HERO_INFERNAL_GAINER` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] From the field Effect menu: this card is banished from the field, and a Fiend you control (in the same monster row, not itself) is marked with unk4 = 2 so it gets one extra attack in the turn. The AI picks the highest-ATK Fiend in the row. — *This card face-up in its monster zone; CanUseMonsterEffect (usage table ONCE); at least one other Fiend in the same monster row.*
- **Differs from print:**
  - Second attack is one extra attack in the turn (extra_attack_unk4.c:8-17 gate on effectUsedThisTurn), not a second attack in each Battle Phase while face-up.
  - Standby-phase return (once per turn, during the second Standby Phase after banishment, Special Summon in ATTACK position): not implemented. No code references this card beyond the effect file and dispatch.
  - Target restriction to the same monster row (gMonEffect.row) is enforced, which matches 'Fiend you control' only for your own row.
  - Main Phase 1 timing is not checked in this file. It relies on the general monster Effect menu. Not verified.
  - …and 1 more (see research data).
- **Suggestion:** During your Main Phase 1: banish this card from your field; 1 Fiend you control can attack twice this turn.
  - New text: “During your Main Phase 1: Banish this card from your field; 1 Fiend you control can attack twice this turn.”
  - Skeleton: **IGNITION** → `BANISH(who=SELF, zone=FIELD, count=1, {card_id=EVIL_HERO_INFERNAL_GAINER})` → `GRANT_EXTRA_ATTACK(who=SELF, zone=MONSTERS, count=1, pick=True, {type=FIEND, face_up_only})` — missing: Banishing this card is a self-cost (only LP costs are in v1). GRANT_EXTRA_ATTACK gives a rule flag to another card (RULE flags are for THIS card only). Main Phase 1 timing is not in v1.
  - Dropped: Standby Phase return: once per turn, in your second Standby Phase after this card was banished, Special Summon it in Attack Position (delayed; not implemented in-game)
  - Why: The one-Fiend extra attack is the only effect the card has in-game and its identity as a sacrifice enabler.
  - Notes: Printed text has two clauses, so verdict is SPLIT; research counted 1 implemented effect. Wording: 'it can make a second attack each Battle Phase while face-up' is ambiguous now that this card is banished, so the new text says 'this turn'. Code compresses it to one extra attack per turn via the unk4 gate, which also fires on any Special Summon mark.

### 918 — Goyo Guardian

`GOYO_GUARDIAN` · Synchro Monster · **Already one effect**

- **Summon procedure:** Synchro: 1 EARTH Tuner + 1 or more non-Tuner monsters (card color SYNCHRO_CARD; requirement check is generic Synchro code, not inspected)
- **In-game now (1):**
  1. [Battle destruction] When Goyo Guardian destroys an opponent's monster by battle and that monster goes to the GY, the destroyed monster is Special Summoned from its owner's GY to your field in Defense Position. This is automatic (no prompt). — *Goyo must survive the battle (if both are destroyed, nothing happens); destroyed card must be a monster; your monster zone must have an empty slot; the owner's GY must hold a card.*
- **Differs from print:**
  - 'You can' is not a choice: the Special Summon happens automatically with no prompt (goyo_guardian.c:112-130).
  - The summoned card is the top (most recently added) card of the destroyed monster's owner's GY (GetGraveCardAndClearGrave -> expanded GY pop, expanded_graveyard.c:177-204); it is not checked to be the destroyed monster if several cards hit the GY in one resolution.
  - Summoned monsters are placed by Duel_SpecialSummonMonsterId with DEF mode, matching the printed Defense Position.
- **Suggestion:** When this card destroys an opponent's monster by battle: Special Summon that monster from its owner's GY in Defense Position.
  - New text: “When this card destroys an opponent's monster by battle: Special Summon that monster from its owner's GY in Defense Position.”
  - Skeleton: **ON_DESTROYS_BY_BATTLE** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_kind=MONSTER, name_contains=THAT_DESTROYED_MONSTER})` — missing: Trigger 'this card destroys a monster by battle' (the vocab lists it as not expressible). 'That monster' needs a back-reference to the destroyed card (a card_id from the event). SPECIAL_SUMMON has no position argument (Defense Position needed).
  - Why: It is the card's only effect and its identity: it recycles the monster it destroys. Printed 'You can' is treated as mandatory, as the code already does.
  - Notes: Research: the current code summons the top card of the owner's GY, not the destroyed monster, if several cards hit the GY in one resolution. The new design must reference the destroyed card. Synchro material rule is data-driven and was not inspected.

### 919 — Harpie Channeler

`HARPIE_CHANNELER` · Effect Monster · **Split (3 → 1)**

- **In-game now (3):**
  1. [Effect menu] Discard 1 Harpie card from your hand (you pick it), then Special Summon the first other Harpie monster found in your Deck (deck order, no choice) face-up in Defense Position. *(once per turn)* — *Cost: discard 1 card from hand whose name contains 'Harpie'. Requires a Harpie monster (not Channeler, not Special-Summon-blocked) in Deck, an empty monster zone, and no Archlord Kristya SS lock.*
  2. [Continuous (stats)] This card's Level is 7 while you control another face-up Dragon-Type monster (attack-position monsters count even if not flipped). — *Checked on each stat read; controller must have a Dragon-Type monster in the monster row other than this card.*
  3. [Continuous (rule)] Name is treated as Harpie Lady on the field and in the GY (name-check only). — *On field or in GY.*
- **Differs from print:**
  - Deck target is auto-picked (first Harpie monster in deck order); the player cannot choose which Harpie is summoned, although the printed text reads like a choice.
  - The once-per-turn gate uses zone flag effectUsedThisTurn (set via MarkMonsterEffectUsed). The only clear found is InitMonsterZone on placement; no turn-boundary clear was found in src_custom, so the limit may last until the card leaves and re-enters the field.
  - The name change is only honored by HarpiePerfumer_TreatsNameAsHarpieLady (switch includes HARPIE_CHANNELER) and by ID lists in Hunting Ground / Feather Rest; HarpieChanneler_TreatsNameAsHarpieLady (harpie_channeler.c:74) has no callers.
  - Discard filter is any card whose name contains 'Harpie' (includes non-monster Harpie cards), matching the printed 'Harpie card'.
- **Suggestion:** Discard 1 Harpie card: Special Summon 1 other Harpie monster from your Deck in Defense Position. Once per turn.
  - New text: “Discard 1 Harpie card; Special Summon 1 other Harpie monster from your Deck in Defense Position. Once per turn.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=DECK, count=1, pick=True, {card_kind=MONSTER, name_contains=Harpie, exclude_self})` — missing: Discarding a Harpie card from hand is a cost (only LP costs are in v1). SPECIAL_SUMMON has no position argument (Defense Position needed).
  - Dropped: While you control a Dragon-Type monster, this card's Level becomes 7 (Level change is not in v1); This card's name becomes Harpie Lady on the field and in the GY (name override; not in v1)
  - Why: The Harpie summon is the card's engine and the one effect the archetype relies on. IGNITION already gives the once-per-turn the research found missing.
  - Notes: Research: the once-per-turn flag may last until the card leaves the field, since no turn-boundary clear was found. Deck pick is automatic in code; the printed text reads as a choice, so pick is set to true. The 'Harpie name' rider is also counted as an effect by research, so it is dropped here.

### 920 — Harpie Conductor

`HARPIE_CONDUCTOR` · Link Monster · **Split (3 → 1)**

- **Summon procedure:** Link: 2 WIND monsters (card color LINK_CARD; requirement check is generic Link code, not inspected)
- **In-game now (3):**
  1. [Continuous (rule)] Replacement protection: when a Harpie monster you control would be destroyed by battle or by a card effect, you destroy 1 Spell/Trap you control instead and the monster survives. Applied automatically (no prompt). *(once per turn)* — *Conductor must be face-up (or not defending) on your field. The Spell/Trap destroyed is the first Spell/Trap/Ritual found in your Spell/Trap Zone (column order, no choice).*
  2. [Other] When another face-up Harpie monster you control is returned to hand (outside the Damage Step as printed; not detected in code), the opponent's first face-up or attack-position monster (opponent row, column order) is returned to its owner's hand. *(once per turn)* — *Conductor must be face-up on your field; opponent must have an empty hand slot and a valid monster target.*
  3. [Continuous (rule)] Name is treated as Harpie Lady on the field and in the GY (name-check only). — *On field or in GY.*
- **Differs from print:**
  - Damage Step exclusion is not implemented (ponytail comment at harpie_conductor.c:210).
  - Target is not restricted to Special Summoned monsters: IsLikelySpecialSummonedOpp (harpie_conductor.c:49) accepts any face-up or attack-position opponent monster.
  - Opponent target is auto-picked (first column) with no choice.
  - A fallback hook (OnOtherHarpieLeaveWhileConductor, harpie_conductor.c:215) triggers on ON_LEAVE_FIELD of any other Harpie monster, so a destroyed or sent-to-GY Harpie can also trigger the bounce, not only a return to hand.
  - …and 2 more (see research data).
- **Suggestion:** If a Harpie monster you control would be destroyed by battle or card effect, you can destroy 1 Spell/Trap you control instead.
  - New text: “If a Harpie monster you control would be destroyed by battle or card effect, you can destroy 1 Spell/Trap you control instead.”
  - Skeleton: **ON_WOULD_BE_DESTROYED** → `DESTROY(who=SELF, zone=SPELL_TRAP, count=1, pick=True)` — missing: Replacement trigger ('would be destroyed', where the protected monster survives). The protected group is 'Harpie' (name_contains), which is a filter, not a flag.
  - Dropped: If another face-up Harpie you control returns to your hand: target 1 Special Summoned opponent monster and return it to hand (needs a 'another card returned' trigger; moved to spin-off); This card's name becomes Harpie Lady (name override; not in v1)
  - Spin-off: When another face-up Harpie you control returns to hand: return 1 Special Summoned opponent monster to hand (RETURN_TO_HAND), on a new Harpie monster.
  - Why: The replacement protection is the Conductor's defining effect and the one that makes Harpie Spell/Traps useful. The bounce needs a trigger v1 lacks.
  - Notes: Research: the destroyed Spell/Trap is the first in column order (no choice). Damage Step exclusion is not coded. The protection's once-per-turn flag is one global flag, not per Conductor. Conductor is a Harpie by name, so it can protect itself only if the name rider is kept; the designer should confirm whether self-protection is wanted.

### 921 — Harpie Dancer

`HARPIE_DANCER` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Effect menu] Target 1 WIND monster in your monster row (may be Harpie Dancer itself; you pick with the cursor, the AI picks the first one), return it to hand, then you may Normal Summon 1 WIND monster from hand. — *Requires at least one WIND monster in your monster row. The Normal Summon step uses Duel_NormalSummonFromHand with a WIND filter.*
  2. [Continuous (rule)] Name is treated as Harpie Lady on the field and in the GY (name-check only). — *On field or in GY.*
- **Differs from print:**
  - Once-per-turn is NOT enforced. The effect-usage table gives this card EFFECT_USAGE_NONE (src_custom/generated/card_data_hooks.c gCardEffectUsage_Hook[921]), so CanUseMonsterEffect always passes, and no EffectOpt or zone flag is set. If the Dancer targets a different WIND monster, it stays on the field and can be activated again in the same turn. If it targets itself, it returns to hand and cannot repeat.
  - The Normal Summon clears summoningBlocked for this step (harpie_dancer.c:78) and restores it only on failure. Whether this bypasses the one-Normal-Summon-per-turn limit was not verified.
  - Whether the Normal Summon can be declined was not verified (depends on Duel_NormalSummonFromHand UI).
- **Suggestion:** Target 1 WIND monster you control: return it to hand, then you can Normal Summon 1 WIND monster from your hand. Once per turn.
  - New text: “Once per turn: Return 1 WIND monster you control to your hand, then you may Normal Summon 1 WIND monster from your hand.”
  - Skeleton: **IGNITION** → `RETURN_TO_HAND(who=SELF, zone=MONSTERS, count=1, pick=True, {attribute=WIND, face_up_only})` → `NORMAL_SUMMON(who=SELF, from=HAND, count=1, pick=True, {card_kind=MONSTER, attribute=WIND})` — missing: NORMAL_SUMMON action (v1 has only SPECIAL_SUMMON). The optional 'you may' on the summon is not in v1.
  - Dropped: This card's name becomes Harpie Lady on the field and in the GY (name override; not in v1)
  - Why: The return-and-resummon engine is the Dancer's only real effect. IGNITION gives the once-per-turn that research found is not enforced today.
  - Notes: Research: the usage table gives this card no once-per-turn limit, so the in-game version can repeat when it targets another WIND monster. Whether the Normal Summon step bypasses the one-Normal-Summon limit was not verified. If the Dancer targets itself, it returns to hand and cannot repeat.

### 922 — Harpie Harpist

`HARPIE_HARPIST` · Effect Monster · **Split (3 → 1)**

- **In-game now (3):**
  1. [On summon] When Normal Summoned (not Special Summoned), returns 1 other Winged Beast you control (first in your monster row) and 1 face-up opponent monster (first in their row) to their owners' hands. Applied automatically. *(once per turn)* — *Requires a Normal Summon of this card; an empty hand slot on each side; a valid other Winged Beast and a face-up opponent monster.*
  2. [End Phase] During the End Phase, if this card was sent to the GY this turn and a Harpie Harpist is still in your GY, adds the first Level 4 Winged Beast with ATK 1500 or less from your Deck to hand (deck order, no choice). *(once per turn)* — *Tracked by an ON_DESTROY event for this card (flag cleared at each End Phase); requires an empty hand slot and a matching Deck card.*
  3. [Continuous (rule)] Name is treated as Harpie Lady on the field and in the GY (name-check only). — *On field or in GY.*
- **Differs from print:**
  - Both targets are auto-picked (first in column order); the player cannot choose. The Normal Summon trigger is mandatory whenever possible, while the printed text says 'you can'.
  - The 'sent this turn' check uses ON_DESTROY events recorded since the last End Phase (both players), so the printed 'this turn' is approximated. The check then accepts any Harpist in the GY, not necessarily the one sent this turn.
  - Deck search is first match in deck order with no choice.
  - The bounce uses Duel_ReturnMonsterZoneToOwnerHand, so returning a face-up Harpie can trigger Harpie Conductor's bounce.
- **Suggestion:** When this card is Normal Summoned: return 1 other Winged Beast you control and 1 face-up opponent monster to their owners' hands.
  - New text: “When this card is Normal Summoned: Return 1 other Winged Beast you control and 1 face-up opponent monster to their owners' hands.”
  - Skeleton: **ON_SUMMON** → `RETURN_TO_HAND(who=SELF, zone=MONSTERS, count=1, pick=True, {type=WINGED_BEAST, exclude_self, face_up_only})` → `RETURN_TO_HAND(who=OPP, zone=MONSTERS, count=1, pick=True, {face_up_only})` — missing: ON_SUMMON has no 'Normal Summoned only' gate (it fires on Normal and Special alike). Either add a summon-type gate or drop the word 'Normal' from the text.
  - Dropped: End Phase: if this card is in the GY because it was sent there this turn, add 1 Level 4 Winged Beast with 1500 or less ATK from your Deck to hand (ON_END_PHASE trigger is not in v1; moved to spin-off); This card's name becomes Harpie Lady on the field and in the GY (name override; not in v1)
  - Spin-off: End Phase recovery: add 1 Level 4 Winged Beast with 1500 or less ATK from Deck to hand, on a new Winged Beast (needs an ON_END_PHASE trigger).
  - Why: The Normal Summon bounce is the tempo effect and the one the card is built for. Two RETURN_TO_HAND steps fit v1 once the summon gate is handled.
  - Notes: Research: both targets are auto-picked in code and the Normal Summon bounce is mandatory whenever possible; printed 'you can' is optional, which v1 has no flag for. Harpist's bounce can trigger Harpie Conductor's bounce, a combo to keep in mind. Both targets are chosen by column order, not by the player.

### 923 — Harpie Lady Elegance

`HARPIE_LADY_ELEGANCE` · Trap (subtype unknown) · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Moves 1 Harpie Lady Sisters from your Monster Zone to the top of your Deck (not shuffled), then Special Summons up to 3 Harpie monsters with different IDs: first Harpie in hand, first Harpie in Deck, first Harpie in GY (Harpie Lady Sisters excluded), in face-up mode. The trap then destroys itself. — *No condition gates activation (the Sisters move happens even if no Sisters is present). If Archlord Kristya's SS lock is active, the trap only destroys itself.*
  2. [Continuous (rule)] For the rest of the turn, the trap's controller cannot Special Summon monsters other than WIND monsters. — *Lock is set for the trap's controller and cleared at the turn boundary.*
  3. [When destroyed] When this trap is destroyed, adds the first Harpie monster in your Deck to hand (deck order, no choice). *(once per turn)* — *Once per turn (EffectOpt flag set on success); requires an empty hand slot and a Harpie monster in Deck. The destruction cause is NOT checked.*
- **Differs from print:**
  - The trap's own end-of-resolution self-destroy (harpie_lady_elegance.c:137) emits ON_DESTROY (duel_helpers.c:810), so the destroyed-trigger likely fires right after the trap resolves. The printed 'destroyed by a Harpie card's effect or your opponent's card effect' condition is not checked.
  - The Sisters are placed on top of the Deck with no shuffle (cards[cardsDrawn] write, harpie_lady_elegance.c:64-66), while the printed text says 'shuffle into the Deck'.
  - Special Summon of up to 3 is not gated on a Sisters being present, and Harpie Lady Sisters is excluded from the three summons (not in printed text).
  - Summon picks are automatic (first match per zone), with no choice. Deck picks do not check Duel_CardCannotBeSpecialSummoned.
  - …and 2 more (see research data).
- **Suggestion:** Shuffle 1 Harpie Lady Sisters you control into your Deck, then Special Summon 3 Harpies with different names: 1 each from hand, Deck and GY.
  - New text: “Shuffle 1 Harpie Lady Sisters you control into your Deck, then Special Summon 3 Harpies with different names: 1 each from hand, Deck, GY.”
  - Skeleton: **ACTIVATE** → `SHUFFLE_INTO_DECK(who=SELF, zone=MONSTERS, count=1, pick=True, {card_id=HARPIE_LADY_SISTERS})` → `SPECIAL_SUMMON(from=HAND, count=1, pick=True, {card_kind=MONSTER, name_contains=Harpie})` → `SPECIAL_SUMMON(from=DECK, count=1, pick=True, {card_kind=MONSTER, name_contains=Harpie})` → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, pick=True, {card_kind=MONSTER, name_contains=Harpie})` — missing: SHUFFLE_INTO_DECK action (not in v1). 'Different names' among the three summons is a constraint v1 cannot express. Card ID list for Harpie Lady Sisters is exact, which is fine.
  - Dropped: For the rest of this turn, you cannot Special Summon monsters except WIND monsters (rest-of-turn lock; not in v1)
  - Spin-off: When this card is destroyed: add 1 Harpie monster from your Deck to hand (ON_DESTROYED plus SEARCH) on a new Harpie Spell/Trap.
  - Why: The three-Harpie Special Summon is the card's core and the reason Harpie decks run it. The lock and the destroy-recovery are riders, and the recovery is moved to a spin-off.
  - Notes: Research: the Sisters move puts the card on top of the Deck, not shuffled. The destroy-recovery is likely to fire immediately after the trap resolves because the trap destroys itself (ON_DESTROY emitted at harpie_lady_elegance.c:137). Trap-window path is not wired (TODO at trap_effect_hooks.c:472). Printed Special Summon count is not gated on Sisters being present; that was not in the research note's list of fixes.

### 924 — Harpie Oracle

`HARPIE_ORACLE` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Special Summon from hand if you control a Level 5 or higher Harpie monster (optional; once per turn via EffectOpt)
- **In-game now (2):**
  1. [On summon] If this card is Normal or Special Summoned (any placement), then during this turn's End Phase, if it is still face-up on your field, adds the first Spell/Trap in your GY that lists Harpie Lady Sisters (hard-coded ID list) to your hand. *(once per turn)* — *Once per turn per duelist (bit flag cleared at turn boundary); requires an empty hand slot and a matching card in GY.*
  2. [Continuous (rule)] Name is treated as Harpie Lady on the field and in the GY (name-check only). — *On field or in GY.*
- **Differs from print:**
  - The End Phase add requires Harpie Oracle to still be face-up on your field (MonsterIsFaceUp, harpie_perfumer.c:316); the printed text has no such condition.
  - Hand Special Summon (summon procedure) checks Level using base card data (gCardData_NEW level, harpie_oracle.c:37-38), not the current level, and does not require the Harpie to be face-up. A Channeler raised to Level 7 by a Dragon does not count.
  - Spell/Trap pick is the first match in GY order, with no choice. The list is hard-coded IDs (harpie_perfumer.c:17-26), not read from card text.
  - The hand Special Summon is optional and once per turn via EffectOpt; the summon procedure is not a separate effect.
- **Suggestion:** If this card is Normal or Special Summoned: during this turn's End Phase, add 1 Spell/Trap from your Graveyard that lists Harpie Lady Sisters to your hand.
  - New text: “If this card is Normal or Special Summoned: in this turn's End Phase, add 1 Spell/Trap listing Harpie Lady Sisters from GY to hand.”
  - Skeleton: **ON_SUMMON_THEN_END_PHASE** → `ADD_FROM_GY(count=1, pick=True, {card_id=LIST_OF_SISTERS_LISTING_SPELL_TRAPS})` — missing: Delayed End Phase trigger (listed as not expressible). 'Lists Harpie Lady Sisters in its text' is a hard-coded ID list in code, not a filter v1 has. If the designer accepts an immediate add on summon, it becomes ON_SUMMON plus ADD_FROM_GY with the same ID list.
  - Dropped: This card's name becomes Harpie Lady on the field and in the GY (name override; not in v1)
  - Why: The Graveyard recovery of a Sisters-listing Spell/Trap is the one real effect. The hand Special Summon is a summon procedure, kept but not counted as the effect.
  - Notes: Procedure kept: Special Summon from hand if you control a Level 5 or higher Harpie. Code checks base level, so a Channeler raised to Level 7 by a Dragon does not count. Research: the in-game End Phase add also needs the card still face-up, which the printed text does not say.

### 925 — Harpie Perfumer

`HARPIE_PERFUMER` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] If this card was Normal Summoned, adds the first Spell/Trap in your Deck that lists Harpie Lady Sisters (hard-coded ID list, deck order, no choice) to hand. If you control a face-up Level 5+ Harpie, also adds a second such card with a different ID. — *Driven by the permanent-effect scan, not directly by the summon. Gated by zone flag unk4 == 0 (set to 2 when Special Summoned, 1 after use); requires an empty hand slot.*
  2. [Continuous (rule)] Name is treated as Harpie Lady on the field and in the GY (name-check only). — *On field or in GY.*
- **Differs from print:**
  - A Special Summoned Perfumer never triggers: InitMonsterZone sets zone->unk4 = 2 for standard Special Summons (duel_helpers.c:413), and ShouldActivate returns FALSE when unk4 != 0 (harpie_perfumer.c:176). The printed 'Normal or Special Summoned' is therefore not met for Special Summons.
  - Once-per-turn is not enforced per turn: activation sets zone->unk4 = 1 (harpie_perfumer.c:210), and no turn-boundary clear of unk4 was found. After one use it does not fire again while on the field.
  - Deck pick is first match in deck order, with no choice.
  - Second-card check uses the face-up Level 5+ state at activation (SetCardInfo, so dynamic levels count).
- **Suggestion:** If this card is Normal or Special Summoned: add 1 Spell/Trap from your Deck that lists Harpie Lady Sisters to your hand.
  - New text: “If this card is Normal or Special Summoned: add 1 Spell/Trap from your Deck that lists Harpie Lady Sisters to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {card_id=LIST_OF_SISTERS_LISTING_SPELL_TRAPS, card_kind=SPELL_OR_TRAP})` — missing: 'Lists Harpie Lady Sisters in its text' is a hard-coded ID list, not a v1 filter. SPELL_OR_TRAP card_kind value is needed. ON_SUMMON has no built-in once-per-turn.
  - Dropped: If you controlled a face-up Level 5 or higher Harpie when you activated: add a second such card with a different name (level-condition sub-clause; not in v1); This card's name becomes Harpie Lady on the field and in the GY (name override; not in v1)
  - Why: The Deck search on summon is the Perfumer's engine and matches its printed trigger. The second search is a sub-clause and is not worth a spin-off.
  - Notes: Research: a Special Summoned Perfumer never triggers (unk4 gate) and the once-per-turn limit is not enforced (activation sets the mark, nothing clears it). ON_SUMMON fixes the Special Summon gap in the new design; the once-per-turn still needs a flag. Deck pick is first match in deck order, not a choice.

### 926 — Harpie Queen

`HARPIE_QUEEN` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Effect menu] From hand only: send this card from your hand to the GY, then add 1 Harpies' Hunting Ground from your Deck to your hand. — *Activated from hand (SixCardHand zone); requires a Harpies' Hunting Ground in Deck. No once-per-turn limit (none printed). No field effect.*
  2. [Continuous (rule)] Name is treated as Harpie Lady on the field and in the GY (name-check only). — *On field or in GY.*
- **Differs from print:**
  - 'Discard' is implemented as Duel_DestroyZone on the hand slot (harpie_queen.c:48), which emits ON_DESTROY/ON_LEAVE_FIELD events. It is not a plain discard.
  - harpie_queen.c:13 comment says 'Printed remainder omitted by this ruleset', but the manifest text has no further clause, so no gap was found.
- **Suggestion:** You can discard this card from your hand: add 1 Harpies' Hunting Ground from your Deck to your hand.
  - New text: “You can discard this card from your hand: add 1 Harpies' Hunting Ground from your Deck to your hand.”
  - Skeleton: **IGNITION_FROM_HAND** → `SEARCH(count=1, {card_id=HARPIES_HUNTING_GROUND})` — missing: Discarding this card from hand is a cost (only LP costs are in v1). Hand-activated trigger is not in v1.
  - Dropped: This card's name becomes Harpie Lady on the field and in the GY (name override; not in v1)
  - Why: The discard-to-fetch Hunting Ground is the Queen's only real effect. It is the one card in the set that fetches the archetype's Field Spell.
  - Notes: Research: the discard is done by destroying the hand slot, which emits ON_DESTROY and leave-field events, not a plain discard. No once-per-turn limit is printed or coded. Research: the card has no field effect by design.

### 927 — Harpie's Feather Rest

`HARPIES_FEATHER_REST` · Normal Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Shuffles 3 Harpie Lady / Sisters cards from your GY into your Deck, then draws 1 card (2 if you controlled a face-up Level 5+ Harpie). You pick the 3 cards from a Deck-menu list (AI takes the 3 most recent). The spell is then destroyed. *(once per turn)* — *Requires 3 matching cards in your GY and the expanded graveyard feature enabled; once per turn (EffectOpt, marked after the draw).*
  2. [Continuous (rule)] After this card resolves, for the rest of the turn no monster except a WIND monster can be Special Summoned by either player. — *Starts only after a successful draw (EffectOpt marked); cleared at the turn boundary.*
- **Differs from print:**
  - The Special Summon restriction is global: it blocks non-WIND Special Summons by both duelists, not only the activating player (no duelist check in HarpiesFeatherRest_CanSpecialSummonCard).
  - Requires GraveyardExpand_IsEnabled() (default TRUE in configs/runtime.c:48); if disabled the card cannot activate (harpies_feather_rest.c:106).
  - The card-pick menu is sequential (3 picks); cancelling any pick returns with no effect and no once-per-turn mark. Whether the spell is still sent to the GY in that case was not verified.
  - The eligible set is an ID list (IsHarpieLadyOrSisters, harpies_feather_rest.c:31-39) that includes Cyber Harpie and name-as Harpie monsters.
- **Suggestion:** Once per turn: shuffle 3 Harpie Lady or Harpie Lady Sisters cards from your Graveyard into your Deck, then draw 1 card.
  - New text: “Once per turn: Shuffle 3 Harpie Lady or Harpie Lady Sisters cards from your Graveyard into your Deck, then draw 1 card.”
  - Skeleton: **ACTIVATE** → `SHUFFLE_INTO_DECK(who=SELF, zone=GRAVEYARD, count=3, pick=True, {name_contains=Harpie Lady})` → `DRAW(who=SELF, count=1)` — missing: SHUFFLE_INTO_DECK action (not in v1). ACTIVATE has no built-in once-per-turn (only IGNITION does).
  - Dropped: Draw 2 instead if you controlled a face-up Level 5 or higher Harpie (level condition; not in v1); For the rest of this turn, you cannot Special Summon monsters except WIND monsters (rest-of-turn lock; not in v1; Harpie Lady Elegance has the same lock and is dropped there too)
  - Why: Recovering three Harpie Lady cards from the Graveyard for a draw is the card's engine. The lock is a rider that overlaps with Elegance.
  - Notes: Research: name_contains 'Harpie Lady' also matches Cyber Slash Harpie Lady, and the current ID list includes Cyber Harpie, which the name match would miss. The three picks are sequential menus in code. The lock is global, not just the activating player's.

### 928 — Harpie's Feather Storm

`HARPIES_FEATHER_STORM` · Trap (subtype unknown) · **Split (3 → 1)**

- **In-game now (3):**
  1. [Responds to activation] If you controlled a WIND Winged Beast when activated, the card stays face-up and blocks your opponent's monster effects from being activated until the end of the turn (prevented, not negated). Otherwise the card is destroyed on resolution. — *Activation condition: WIND Winged Beast in your monster row at resolution. The block applies to the opponent of the Storm's controller only.*
  2. [Activate] You can activate this card from hand if you control a Harpie monster (name contains 'Harpie') and have an empty Spell/Trap Zone slot; it is then resolved as in effect 1. — *Hand activation: Harpie monster on your field; empty backrow slot.*
  3. [When destroyed] If this card in your Spell/Trap Zone is destroyed by an opponent's card effect, adds the first Harpie's Feather Duster from your Deck (or else your GY) to hand. *(once per turn)* — *Once per turn (EffectOpt set on success); requires an empty hand slot. The 'opponent's card effect' check is approximated (see differs).*
- **Differs from print:**
  - Negation is a block, not a negate: monster effects of the opponent are prevented from activating (monster_effect_hooks.c:1038 returns FALSE before activation). Spells and traps are not affected.
  - The effect lasts until the next turn boundary, when the card is destroyed (ClearAtTurnBoundary, harpies_feather_storm.c:165-183). The printed text does not say the card is destroyed.
  - The 'destroyed by an opponent's card effect' check (DestroyedByOpponentCardEffect, :101-110) only requires a spell or monster effect to be resolving and the destruction to happen on a non-controller turn. It does not verify who caused the destruction, and it may also fire when the Storm destroys itself during a trap-window activation (unverified).
  - Feather Duster search prefers the Deck, then the GY (matches the printed text).
- **Suggestion:** If you control a WIND Winged Beast: until the end of this turn, negate all monster effects your opponent activates.
  - New text: “If you control a WIND Winged Beast: until the end of this turn, negate all monster effects your opponent activates.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE({card_kind=MONSTER})` — missing: Condition 'you control a WIND Winged Beast' (not in v1). Duration 'until the end of this turn': NEGATE works per activation, not for a turn. v1 NEGATE also destroys the activated card, which the printed text does not do.
  - Dropped: Activate from hand if you control a Harpie monster (hand activation; not in v1); If destroyed by an opponent's card effect while in your Spell/Trap Zone: add 1 Harpie's Feather Duster from Deck or GY to hand (moved to spin-off)
  - Spin-off: When this card is destroyed by an opponent's card effect: add 1 Harpie's Feather Duster from your Deck or GY to hand, on a new Harpie Spell/Trap.
  - Why: Negating opponent monster effects is the card's core. It maps to ON_OPP_ACTIVATE plus NEGATE, but the turn-long duration and WIND condition need more than v1 has.
  - Notes: Research: the in-game effect is a block, not a negate (monster_effect_hooks.c:1038), lasts until the next turn boundary, and destroys the card there. The printed text says neither. Decide whether v1 NEGATE should destroy the activation on a Trap that stays face-up.

### 929 — Harpies' Hunting Ground

`HARPIES_HUNTING_GROUND` · Field Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Continuous (stats)] While a face-up Harpies' Hunting Ground is on the field (either side), all Winged Beast-type monsters get +200 ATK and +200 DEF. — *Requires a face-up Hunting Ground on the field (any player's); the bonus is applied to any monster with the Winged Beast type.*
  2. [Activate] On activation, destroys every other Field Spell on the field (both sides) and then stays on the field as a continuing card. This is not in the printed text; it is the standard field-spell replacement. — *None beyond the normal activation.*
  3. [On summon] When a Harpie Lady or Harpie Lady Sisters (ID list) is Normal or Special Summoned, the summoning player picks 1 Spell/Trap on the field (either side) and destroys it. The AI picks the first valid target. — *Hunting Ground must be face-up on the field and at least one valid target must exist. No once-per-turn limit.*
  - Note: The destroy when a Harpie is summoned is a registry row (ON_SUMMON). Before the registry fix in this branch it never ran; it runs now.
- **Differs from print:**
  - The target pick can be cancelled (Duel_ClearPickZone is the cancel callback), so no destruction happens. The printed text is not optional.
  - The trigger list is a hard-coded ID list (harpies_hunting_ground.c:16-25), not a name check. It includes Harpie Lady 1-3, Cyber Slash variants and name-as Harpie monsters, but no Harpie Lady name-as match beyond those IDs.
  - The destroy target can be any Spell/Trap, including face-down cards and this Hunting Ground itself (only spell-immune zones are excluded).
  - The field-spell replacement on activation (effect 2) is not in the printed text.
- **Suggestion:** If a Harpie Lady or Harpie Lady Sisters is Normal or Special Summoned: the summoning player destroys 1 Spell/Trap on the field.
  - New text: “If a Harpie Lady or Harpie Lady Sisters is Normal or Special Summoned: the summoning player destroys 1 Spell/Trap on the field.”
  - Skeleton: **ON_OTHER_CARD_SUMMON** → `DESTROY(who=SUMMONER, zone=SPELL_TRAP, count=1, pick=True)` — missing: Trigger on another card (Harpie Lady ID list) being summoned, not this card. who = SUMMONER (the player who summoned, which can be the opponent) is not in v1. SPELL_TRAP zone is the DESTROY zone value and is already in the vocab.
  - Dropped: Winged Beast monsters gain 200 ATK and 200 DEF (aura; 200 is less than half a 500 stage and would round to 0 or 1 stages, so it cannot be expressed faithfully); On activation, destroy every other Field Spell on the field (field-replacement; not printed)
  - Why: Destroying a Spell/Trap on each Harpie Lady summon is the card's signature and the most powerful effect. It is the one to keep.
  - Notes: Research: the target pick can be cancelled in code, so nothing is destroyed; the printed effect is not optional. The trigger uses a hard-coded ID list, not a name check. The summoning player picks in code with the AI choosing the first valid target. Winged Beast aura could return as a spin-off only if the designer accepts a 500 stage (a big change).

### 930 — Harpie's Pet Phantasmal Dragon

`HARPIES_PET_PHANTASMAL_DRAGON` · Xyz Monster · **Split (4 → 1)**

- **Summon procedure:** Xyz: 3 Level 4 WIND monsters (card color XYZ_CARD; requirement check is generic Xyz code, not inspected)
- **In-game now (4):**
  1. [Continuous (rule)] While it has Xyz Material and is face-up or in attack position, this card can attack your opponent directly. — *Requires at least one Xyz Material attached to this card.*
  2. [Continuous (rule)] While you control this card with Xyz Material (face-up or in attack position), your opponent cannot attack your Harpie monsters. — *Checked against the defending duelist's Phantasmal with material.*
  3. [Continuous (rule)] While you control this card with Xyz Material, your opponent cannot target your Harpie monsters with spell effects during the opponent's own turn. — *Blocked only when the turn player is the opponent of this card's controller.*
  4. [End Phase] During your End Phase, detaches 1 Xyz Material from the first face-up Phantasmal you control that has material (the material goes to the GY). Mandatory. — *Only on your End Phase (turn duelist's); requires material on the Phantasmal.*
- **Differs from print:**
  - Target protection applies only during the opponent's own turn: IsTargetImmune returns FALSE when the controller is the turn player (harpies_pet_phantasmal_dragon.c:105-109), so the opponent's quick effects during your turn are not blocked. The printed text has no turn limit.
  - Target protection is wired into the spell-target filter (Duel_SpellMayTargetMonsterZone). Monster-effect targeting was not confirmed.
  - Only one Phantasmal detaches per End Phase (the function returns after the first match), even if you control two.
  - The Harpie name check is a substring match on 'Harpie' (Cyber Slash Harpy Lady does not match).
- **Suggestion:** While this card has Xyz Material: your opponent cannot target your Harpie monsters with effects or for attacks.
  - New text: “While this card has Xyz Material: your opponent cannot target your Harpie monsters with effects or attacks.”
  - Skeleton: **RULE** flags: `UNTARGETABLE_FOR_FILTER (new: applies to your Harpie monsters, opponent-facing, only while this card has Xyz Material)` — missing: RULE flags apply to THIS card only; a group protection for your Harpie monsters (filter name_contains 'Harpie') is not in v1. The 'while it has Xyz Material' condition is also not in v1.
  - Dropped: This card can attack your opponent directly while it has Xyz Material (DIRECT_ATTACK is a v1 flag; moved to spin-off); During each of your End Phases, detach 1 Xyz Material (mandatory self-cost; ON_END_PHASE is not in v1)
  - Spin-off: RULE DIRECT_ATTACK (while it has Xyz Material) on a new Harpie Xyz monster.
  - Why: The Harpie protection is the reason this card is built the way it is. Direct attack is the expressible alternative if the designer wants an all-RULE card.
  - Notes: Research: the protection only applies during the opponent's own turn (IsTargetImmune turn check), but the printed text has no turn limit. Only the spell-target filter is confirmed; monster-effect targeting is not. Research: only one Phantasmal detaches per End Phase. The Harpie name check is a substring match, so Cyber Slash Harpy Lady does not match because of the spelling.

### 931 — Junk Warrior

`JUNK_WARRIOR` · Synchro Monster · **Already one effect**

- **Summon procedure:** Synchro: Junk Synchron + 1 or more non-Tuner monsters (generic Synchro path; no custom recipe code found for this card)
- **In-game now (1):**
  1. [Continuous (stats)] While it is on your monster row, Junk Warrior's ATK is raised by the total ATK of your other monsters that are Level 1 or 2 (Level 0 monsters are skipped). It is recalculated on every stat calc, so it tracks the field. It applies however the card was summoned. — *None beyond being on a fixed monster zone of its controller.*
- **Differs from print:**
  - Printed 'If this card is Synchro Summoned' is not checked. The ATK gain applies whenever Junk Warrior is on the field, and it is a live recalculation, not a one-time ATK gain as printed.
  - The popup/activation (ActivateJUNK_WARRIOR, junk_warrior.c:70-84) is gated by zone->unk4 == 0. A Synchro Summon sets unk4 = 2 (synchro_duel.c:294-296 -> Duel_SpecialSummonMonsterId -> PlaceMonsterFromId -> InitMonsterZone, duel_helpers.c:411-413), so the 'gains ATK' popup should never display after a Synchro Summon. It only sets a flag and shows text; it has no ATK effect of its own.
  - Level 0 monsters are excluded (junk_warrior.c:21). Printed text says Level 2 or lower.
  - The summed monsters are not face-up checked; Duel_GetZoneFinalAtk (duel_helpers.c:2121) has no face-up test. Whether face-down Level 1-2 monsters contribute is not verified.
  - …and 1 more (see research data).
- **Suggestion:** Continuous ATK gain equal to the total ATK of your other Level 2 or lower monsters.
  - New text: “While face-up on your field, this card gains ATK equal to the total ATK of your other Level 2 or lower monsters.”
  - Skeleton: **PERMANENT** → `STAGE_PER_COUNT(count_who=SELF, count_zone=FIELD, target=THIS card, stages_mode=NEW: total matching ATK / 500 instead of 1 per card, {level_max=2, exclude_self, face_up_only})` — missing: STAGE_PER_COUNT counts matching cards, but the gain is the SUM of their ATK (rounded to 500-point stages). Needs an ATK-sum mode.
  - Dropped: Printed one-time gain 'If this card is Synchro Summoned' (the game applies the gain as a live aura whenever it is on the field, so the condition is not checked)
  - Why: The ATK gain is the only effect and the card's identity. The game already runs it as a live aura, so the new text keeps that behaviour.
  - Notes: Printed text is a one-time gain on Synchro Summon; the game is live (research). Designer should pick one. Total ATK is not a multiple of 500, so a STAGE-based version would round down. Level 0 monsters are skipped in game but the new text does not say so.

### 932 — Magician of Dark Illusion

`MAGICIAN_OF_DARK_ILLUSION` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] Automatic on the permanent-effect scan: if this card's zone has not yet used its effect and your monster row has a free slot, it Special Summons 1 Dark Magician from your GY (face-up ATK) and then marks the zone used, so it does not repeat while the card stays on the field. The 'you activate a Spell/Trap' condition is not checked. — *Free monster zone for the owner; a Dark Magician in the owner's GY (GraveyardHasDarkMagician, any position in the expanded GY); zone->unk4 == 0.*
- **Differs from print:**
  - Hand Special Summon (opponent's turn, when they activate a Spell/Trap or effect) has no code. Grep for MAGICIAN_OF_DARK_ILLUSION finds only the permanent-effect files.
  - The name change to Dark Magician has no code. No name alias exists for this card in Duel_ZoneEffectCardId (duel_helpers.c:1473-1506).
  - No activation trigger is checked. The effect fires on any permanent scan whenever its conditions hold, not when a Spell/Trap or effect is activated.
  - Once-per-turn is not enforced (EFFECT_USAGE_NONE for id 932). The once-while-face-up limit is approximated by zone unk4, which is set to 1 on use and only reset when the zone is re-initialised.
  - …and 2 more (see research data).
- **Suggestion:** Once per turn: Special Summon 1 Dark Magician from your GY.
  - New text: “Once per turn: Special Summon 1 Dark Magician from your GY.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, pick=True, {card_id=DARK_MAGICIAN})` — v1
  - Dropped: Hand Special Summon when the opponent activates a Spell/Trap or effect (printed; no code in game; needs a HAND trigger the vocabulary lacks); Name becomes Dark Magician while on the field (printed; no name-alias rule in v1); Activation-timed GY revive ('if you activate a Spell/Trap or effect while face-up'); the game fires on any permanent scan, and the new version is an Effect-menu IGNITION
  - Why: The GY Dark Magician revive is the only effect the game runs, and it fits the card's Dark Magician support role. IGNITION expresses it cleanly.
  - Notes: Timing changes from automatic to Effect-menu IGNITION, so this is a gameplay change. The hand Special Summon may be the more signature effect of the two; it is not expressible in v1 (needs a HAND trigger). Research reports a top-of-GY bug with expanded GY on the current code.

### 933 — Magician's Rod

`MAGICIANS_ROD` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [On summon] When this card is Normal Summoned and you have a free hand slot, it adds the first Spell/Trap in your Deck (deck order, from the undrawn portion) that mentions Dark Magician to your hand. No choice is offered; the first match is taken. Once it has fired it does not repeat while the card stays on the field. — *Normal Summon of this card (GetPendingTributeSummonCardId() == MAGICIANS_ROD, checked before the pending ID is cleared, code_8043EF4_hooks.c:466-478); a free hand slot; a matching Spell/Trap in Deck; zone->unk4 == 0.*
- **Differs from print:**
  - The GY effect (during opponent's turn, Tribute 1 Spellcaster to add this card from the GY to hand) has no code.
  - Card selection is automatic (first match in deck order), not a player choice.
  - Once per turn is not enforced. The once-per-field-presence limit comes from zone unk4.
  - The mention check is a whitelist of 21 card IDs (magicians_rod.c:9-31) plus any card whose name contains 'Dark Magician'.
  - …and 1 more (see research data).
- **Suggestion:** Normal Summon: add 1 Spell/Trap that mentions Dark Magician from your Deck to your hand.
  - New text: “When this card is Normal Summoned: Add 1 Spell/Trap from your Deck that mentions Dark Magician to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {card_kind=NEW: SPELL or TRAP, text_mentions=NEW: Dark Magician})` — missing: (1) Text-mention filter: vocabulary filters match names only (name_contains). (2) Spell-or-Trap union in card_kind. (3) ON_SUMMON fires on any summon; the printed effect is Normal Summon only.
  - Dropped: GY effect: during the opponent's turn, Tribute 1 Spellcaster to add this card from the GY to hand (not in game; the tribute cost is not expressible)
  - Why: The only effect the game runs, and it is the Dark Magician support search the card is built around.
  - Notes: In game the match is a 21-card whitelist plus any name containing Dark Magician, and the first match in deck order is taken with no choice (research). A text-mention filter would let the whitelist go.

### 934 — Magicians' Souls

`MAGICIANS_SOULS` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Effect menu] From the Effect menu on the field, sends up to 2 Spell/Trap cards to the GY (your hand first, then your Spell/Trap Zone, in column order), then draws that many cards. The choice is automatic: 2 if at least 2 are available, otherwise 1. — *Card on your monster row; at least 1 Spell/Trap in your hand or backrow (magicians_souls.c:131-149). No other cost.*
  2. [Other] Hand effect: when this card is in your hand, it sends the first Level 6+ Spellcaster from your Deck (deck order) to the GY, shuffles the Deck, and then Special Summons this card from hand (face-up ATK). This is the 'Special Summon this card' option only. — *Free monster zone; a Level 6+ Spellcaster in Deck; not locked by Archlord Kristya (magicians_souls.c:189-206).*
- **Differs from print:**
  - The second hand option (send this card to the GY, then Special Summon 1 Dark Magician or Dark Magician Girl from the GY) has no code. The hand path always does the Special Summon option, so there is no choice between the two options.
  - Once per turn is not enforced for either effect. Card id 934 has EFFECT_USAGE_NONE, so MarkMonsterEffectUsed does nothing (monster_effect_usage.c:33-45). The field effect can be used every turn while Spell/Traps remain.
  - The hand effect has no once-per-turn check.
  - Player does not choose which Spell/Trap is sent or which Level 6+ Spellcaster is milled; the first match is used in each case.
  - …and 1 more (see research data).
- **Suggestion:** Field effect: send up to 2 Spells/Traps from your hand or field to the GY, then draw that many cards.
  - New text: “Send up to 2 Spells/Traps from your hand or field to the GY; draw that many cards.”
  - Skeleton: **IGNITION** → `DESTROY(who=SELF, zone=NEW: HAND_OR_SPELL_TRAP (send to GY, not destroy), count=2, pick=True)` → `DRAW(who=SELF, count=NEW: equal to number sent)` — missing: (1) Send-to-GY action (DESTROY is field-only and counts as a destroy). (2) Hand as a source zone. (3) DRAW count equal to the number actually sent. (4) 'Up to N' selection.
  - Dropped: Hand effect A: send 1 Level 6+ Spellcaster from your Deck to the GY, then Special Summon this card (in game; the send is a non-LP cost and the trigger is HAND); Hand effect B: send this card to the GY, then Special Summon 1 Dark Magician or Dark Magician Girl from the GY (printed; not in game)
  - Spin-off: Hand Special Summon (send a Level 6+ Spellcaster to summon this card) could be a Dark Magician support effect once a HAND trigger and a send cost exist.
  - Why: The field draw is the only option that works in game without a non-LP cost. The hand Special Summon is the most distinctive part of the card but needs two features that v1 lacks.
  - Notes: Open designer call: if the hand Special Summon is the signature, it becomes the kept effect and stays not expressible. The game does not enforce once per turn (EFFECT_USAGE_NONE); IGNITION enforces it.

### 935 — Master of Chaos

`MASTER_OF_CHAOS` · Fusion Monster · **Split (2 → 1)**

- **Summon procedure:** Fusion: Dark Magician + 1 Chaos or Black Luster Soldier Ritual Monster (generic fusion data; no custom recipe code found for this card)
- **In-game now (2):**
  1. [Effect menu] Effect-menu option A, preferred when possible: if you have a free monster zone and a LIGHT or DARK monster in your GY, it Special Summons the first eligible one in GY order, face-up. No choice is offered. — *Free monster zone; not locked by Archlord Kristya; at least one LIGHT or DARK monster in your GY.*
  2. [Effect menu] Effect-menu option B, used only when option A is not possible: if you control a LIGHT monster and a different DARK monster (non-God), and the opponent controls a monster, it sends the first LIGHT and the first DARK monster in column order to the GY (this card can be the DARK one), then banishes all non-God monsters your opponent controls. — *A LIGHT and a DARK monster on your monster row; at least one opponent monster.*
- **Differs from print:**
  - The Fusion Summon trigger ('If this card is Fusion Summoned') has no code. Option A is a menu ignition, not an on-summon trigger.
  - The 'destroyed by battle or card effect: add 1 Spell from GY to hand' effect has no code.
  - The player cannot choose between options A and B. Option A is taken whenever a LIGHT or DARK monster is in the GY.
  - Tribute choice is automatic (first LIGHT and first DARK in column order). This card can be tributed as its own DARK monster.
  - …and 2 more (see research data).
- **Suggestion:** Tribute 1 LIGHT and 1 DARK monster you control: banish all monsters your opponent controls.
  - New text: “Tribute 1 LIGHT and 1 DARK monster you control: Banish all monsters your opponent controls.”
  - Skeleton: **IGNITION** → `NEW:TRIBUTE(who=SELF, zone=MONSTERS, count=1, pick=True, {attribute=LIGHT, card_kind=MONSTER})` → `NEW:TRIBUTE(who=SELF, zone=MONSTERS, count=1, pick=True, {attribute=DARK, card_kind=MONSTER})` → `BANISH(who=OPP, zone=FIELD, count=ALL, pick=False, {card_kind=MONSTER, face_up_only})` — missing: (1) Tribute as a cost (non-LP). (2) Activation check that a LIGHT and a DARK monster are on your row. (3) The card can tribute itself as its own DARK monster, which needs a self-reference rule.
  - Dropped: Fusion Summon trigger: target 1 LIGHT or DARK monster in your GY and Special Summon it (in game as effect A, which the game prefers whenever possible); Destroyed by battle or card effect: add 1 Spell from your GY to your hand (printed; not in game)
  - Spin-off: Effect A (Special Summon 1 LIGHT or DARK monster from your GY) fits another LIGHT or DARK monster; needs an OR attribute filter, which v1 lacks.
  - Why: The banish-all effect is the card's identity and the reason it is a Fusion monster. Effect A is a simpler GY revive that can be a spin-off.
  - Notes: In game effect A is taken whenever a LIGHT or DARK monster is in the GY, so the banish option is only reached otherwise. The new text removes that path, so the designer should confirm. An LP-cost version would be expressible; that is a design change. The game's banish excludes God cards (research) and the new text does not say so.

### 936 — Red Dragon Archfiend

`RED_DRAGON_ARCHFIEND` · Synchro Monster · **Split (2 → 1)**

- **Summon procedure:** Synchro: 1 Tuner + 1 or more non-Tuner monsters (generic Synchro path)
- **In-game now (2):**
  1. [Damage calculation] When Red Dragon Archfiend attacks a Defense Position monster (either player's copy), after the battle hook it sends every Defense Position monster on the defending side's monster row to the GY, including the attacked one if it is still there. — *Archfiend is the attacker (action id 2 for the player, id 5 for the opponent); the target zone has isDefending set; the pending check passes (gUnk2023EA0.unk18 == 0).*
  2. [End Phase] In the End Phase of the turn player whose monster row has a face-up Red Dragon Archfiend, it destroys every other non-God monster on that row that did not declare an attack this turn. The Archfiend itself is spared, and the destruction uses Duel_DestroyZone (protection-aware). — *Face-up Red Dragon Archfiend on the turn player's monster row, checked at End Phase.*
- **Differs from print:**
  - The battle destruction in effect 1 uses ClearZoneAndSendMonToGraveyard2 (red_dragon_archfiend.c:107), a direct GY send that bypasses the Duel_DestroyZone protection gate. Printed 'destroy' is therefore not protection-aware here.
  - Face-up is checked only once, when the End Phase effect looks for the Archfiend (FindFaceUpRedDragonArchfiend). It is not re-checked during resolution.
  - The End Phase effect fires once per End Phase for each side's Archfiend, and only affects the turn player's row.
- **Suggestion:** When this card attacks a Defense Position monster: after damage calculation, destroy all Defense Position monsters your opponent controls.
  - New text: “After damage calculation, if this card attacks a Defense Position monster: Destroy all Defense Position monsters your opponent controls.”
  - Skeleton: **NEW:ON_ATTACK_AFTER_DAMAGE_CALC** → `DESTROY(who=OPP, zone=MONSTERS, count=ALL, pick=False, {NEW:position=DEFENSE})` — missing: (1) After-damage-calculation trigger for this card's own attack (no battle trigger in the vocabulary). (2) Defense Position filter. The game's version is not protection-aware, so the new version should use DESTROY.
  - Dropped: End Phase drawback: destroy all other monsters you control that did not declare an attack this turn (in game)
  - Why: The attack-on-Defense-Position wipe is the card's signature and the stronger of its two effects.
  - Notes: Dropping the End Phase drawback makes the card stronger than the current game version; designer to confirm. The attack trigger needs a new battle-timing trigger in the vocabulary.

### 937 — Reptilianne Gardna

`REPTILIANNE_GARDNA` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): ON_DESTROYED: add 1 monster whose name contains "Reptilianne" from your Deck to your hand (first match); its old bespoke code was removed.
- **Differs from print:**
  - No logic found. ShouldActivateREPTILIANNE_GARDNA always returns FALSE and ActivateREPTILIANNE_GARDNA is empty (src_custom/permanent_effects/reptilianne_gardna.c:6-14). The on-destroy add-to-hand effect is not implemented.
- **Suggestion:** When destroyed: add 1 Reptilianne monster from your Deck to your hand.
  - New text: “When this card you control is destroyed: Add 1 Reptilianne monster from your Deck to your hand.”
  - Skeleton: **ON_DESTROYED** → `SEARCH(count=1, {card_kind=MONSTER, name_contains=Reptilianne})` — v1
  - Why: Its only printed effect, and it fits the vocabulary directly (destroyed trigger plus a deck search for the archetype).
  - Notes: The current file is a stub that returns FALSE, so this is new behaviour, not a streamlining of working code. ON_DESTROYED covers destruction only; the printed 'sent to the Graveyard' wording is narrower in the trigger sense.

### 938 — Reptilianne Gorgon

`REPTILIANNE_GORGON` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Damage calculation] When Reptilianne Gorgon attacks a monster (either player's copy), after the battle hook the target monster's ATK is cut to 0 by setting its temp stage to -ceil(base ATK / 500). Each stage is -500 ATK clamped at 0, so the target ends at 0. If Gorgon is the defender, nothing happens. — *Gorgon is the attacker (action id 2 for the player, 5 for the opponent); the target is a monster, not a direct attack; gHideEffectText is FALSE.*
- **Differs from print:**
  - 'Cannot change its battle position' has no code.
  - The stage is computed from the card's base ATK (gCardData_NEW[id].atk, reptilianne_gorgon.c:50), not the current ATK. A target whose current ATK is above base (for example from an equip or field buff) can keep ATK above 0 after the stage. Example: base 1000, current 1500 gives stage -2, so the result is 500.
  - The stage overwrites any existing tempStage on that zone (reptilianne_gorgon.c:51) rather than adding to it.
  - How long the temp stage persists is not traced. The reset in permanent_effect_hooks.c:1110 runs only for AI simulation.
- **Suggestion:** When this card attacks a monster: after damage calculation, that monster's ATK becomes 0.
  - New text: “If this card attacks a monster: after damage calculation, that monster's ATK becomes 0.”
  - Skeleton: **NEW:ON_ATTACK_AFTER_DAMAGE_CALC** → `NEW:SET_ATK_ZERO(who=OPP, target=NEW: the attacked monster)` — missing: (1) After-damage-calculation attack trigger. (2) 'Set ATK to 0' action; STAGE only adds fixed steps and the game's stage count is dynamic. (3) Target = the attacked monster (STAGE target is ALL or THIS card).
  - Dropped: Rider: the attacked monster cannot change its battle position (printed; not in game)
  - Why: The ATK-to-0 effect is the card's identity and the only effect the game runs.
  - Notes: Game stage count uses base ATK, so a buffed target can keep ATK above 0 (research). A set-to-0 action fixes this. The position lock is dropped here; a rule flag could restore it later.

### 939 — Reptilianne Hydra

`REPTILIANNE_HYDRA` · Synchro Monster · **Already one effect**

- **Summon procedure:** Synchro: 1 Reptilianne Tuner + 1 or more non-Tuner monsters (generic Synchro path; the Tuner restriction was not traced)
- **In-game now (1):**
  1. [On summon] As coded, on the permanent-effect scan: if this card's zone has unk4 == 0 and the opponent controls at least one face-up non-God monster with final ATK 0, it destroys all of them (sent straight to the GY), then draws 1 card per monster counted before the destruction. It sets unk4 = 1 so it does not repeat while on the field. — *Opponent has a face-up monster with final ATK 0; zone->unk4 == 0 (a Synchro Summon sets unk4 = 2, see not_implemented_or_differs).*
- **Differs from print:**
  - Likely broken on Synchro Summon: after a Synchro Summon zone unk4 is 2 (InitMonsterZone with markSpecialSummon TRUE, duel_helpers.c:411-413). ShouldActivate then returns FALSE, so the effect never fires from the Synchro Summon itself. It can only fire if the zone has unk4 == 0 and an opposing 0-ATK monster exists at a later permanent scan.
  - The code is not a summon-time trigger. It fires on any permanent scan while unk4 == 0, not only on the Synchro Summon event.
  - The destruction uses Duel_DestroyAllMonstersMatching (duel_helpers.c:854-886), which calls ClearZoneAndSendMonToGraveyard directly and so bypasses Duel_DestroyZone protections.
  - The draw count is the pre-destruction count, so it does not drop if a monster is not actually destroyed.
- **Suggestion:** When Synchro Summoned: destroy all face-up 0 ATK monsters your opponent controls, then draw 1 card for each.
  - New text: “When this card is Synchro Summoned: Destroy all face-up 0 ATK monsters your opponent controls; draw 1 card for each.”
  - Skeleton: **ON_SUMMON** → `DESTROY(who=OPP, zone=MONSTERS, count=ALL, pick=False, {card_kind=MONSTER, face_up_only})` → `DRAW(who=SELF, count=NEW: equal to number destroyed)` — missing: (1) DRAW count equal to the number destroyed (dynamic). (2) ON_SUMMON fires on any summon; the printed effect is Synchro Summon only.
  - Why: The only in-game effect, and the printed Synchro Summon trigger is the card's identity.
  - Notes: The current code is broken on Synchro Summon: the zone flag is set to 2 by the summon, so the effect never fires from it (research). Re-test after the rewrite. Tuner restriction for the Synchro summon was not traced.

### 940 — Return of the Dragon Lords

`RETURN_OF_THE_DRAGON_LORDS` · Spell (subtype unknown) · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Spell: Special Summons 1 Level 7 or 8 Dragon from your GY (face-up ATK). If several are eligible, the player picks one from a deck-menu; otherwise the first in GY order is used. Then this card is destroyed and goes to the GY. — *Free monster zone for the activator; not locked by Archlord Kristya; a Level 7 or 8 Dragon in the activator's GY.*
  2. [Other] GY protection (replacement): when a Dragon you control is about to be destroyed through Duel_DestroyZone, if this card is in your GY, it is banished from the GY instead and the destruction is blocked. It is automatic (no prompt) and applies to Dragons of any Level. — *Target is a Dragon on a fixed monster zone; this card is in the owner's GY.*
- **Differs from print:**
  - The protection is automatic. Printed 'you can banish' is not a choice.
  - The protection gate (duel_helpers.c:792) is checked for every Duel_DestroyZone call. The code does not check the cause, so it is not confirmed that battle destruction is covered; the battle path was not traced.
  - When several Level 7/8 Dragons are eligible, the player picks from a deck-menu. The AI takes the first in GY order.
  - The spell's own destruction on resolution does not protect itself, because the gate only checks Dragon monsters.
- **Suggestion:** Spell: Special Summon 1 Level 7 or 8 Dragon from your GY.
  - New text: “Target 1 Level 7 or 8 Dragon in your GY; Special Summon it.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, pick=True, {card_kind=MONSTER, type=DRAGON, level_min=7, level_max=8})` — v1
  - Dropped: Continuous GY protection: Dragons you control that would be destroyed by battle or card effect can be prevented by banishing this card from the GY (in game; needs a replacement-effect rule)
  - Spin-off: The GY banish-to-protect rider for Dragons could go on a Dragon monster once replacement effects exist.
  - Why: The Special Summon is the card's stated purpose and is the one effect v1 can express. The protection needs a replacement-effect rule.
  - Notes: Spell subtype is unconfirmed (dossier value 2, see research). The game picks from a menu when several Level 7 or 8 Dragons are in the GY, and takes the first otherwise.

### 941 — Secrets of Dark Magic

`SECRETS_OF_DARK_MAGIC` · Spell (subtype unknown) · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Fusion mode: Fusion Summons 1 Fusion Monster from the Extra Deck using hand and field monsters, where one material is Dark Magician or Dark Magician Girl. Only three recipes are coded: Amulet Dragon (DM + a Dragon); The Dark Magicians (DM + any Spellcaster); The Dark Magicians (DMG + any Spellcaster). The player picks from a menu when several are feasible; the AI picks the feasible result with the highest ATK. — *Free monster zone; not locked by Archlord Kristya; at least 2 sources in hand and field; a coded recipe that is feasible and whose result is in the active deck's Extra Deck.*
  2. [Activate] Ritual mode: pick a Ritual Monster from your hand (player chooses; AI takes the first). Tribute monsters from hand or field (not the Ritual Monster) whose total Levels meet or exceed its Level and that include at least 1 Dark Magician or DMG; the lowest-level-sum combination is chosen automatically. Then this card is destroyed, the tributes are destroyed, and the Ritual Monster is Special Summoned from hand face-up. — *A Ritual Monster in hand; a qualifying tribute set; if the monster zone is full, at least one field monster must be tributed.*
- **Differs from print:**
  - Recipe table is incomplete, as the file comment says (secrets_of_dark_magic.c:30-33). Only 3 recipes are coded, not the full Dark Magician Fusion pool.
  - Tributes are chosen automatically; the player cannot pick which monsters to tribute.
  - Ritual tribute destruction ignores BLOCKED results (secrets_of_dark_magic.c:524, only DUEL_OVER is checked). A tribute protected by another effect (for example a Dragon while Return of the Dragon Lords is in the GY) stays on the field, but the Ritual Monster is still Special Summoned.
  - Ritual Monster is Special Summoned from hand with default special summon options (Duel_DefaultSpecialSummonOpts), not a formal Ritual Summon.
  - …and 1 more (see research data).
- **Suggestion:** Fusion Summon 1 Fusion Monster from your Extra Deck using monsters from your hand or field, including Dark Magician or Dark Magician Girl.
  - New text: “Fusion Summon 1 Fusion Monster from your Extra Deck, using your hand/field monsters, including Dark Magician or Dark Magician Girl.”
  - Skeleton: **ACTIVATE** → `NEW:FUSION_SUMMON(from=EXTRA_DECK, materials={'from': ['HAND', 'FIELD'], 'must_include': ['DARK_MAGICIAN', 'DARK_MAGICIAN_GIRL']}, count=1, pick=True, {card_kind=MONSTER, color=FUSION})` — missing: (1) Fusion summoning procedure (out of v1 by vocabulary rule). (2) Material list with a 'must include' rule. (3) Recipe source: the game codes only 3 recipes, so a full Fusion recipe lookup is needed.
  - Dropped: Ritual mode: Ritual Summon 1 Ritual Monster from your hand by tributing monsters (including Dark Magician or Dark Magician Girl) with total Levels equal to or above its Level (in game)
  - Spin-off: The Ritual mode could be its own Ritual Spell once a RITUAL_SUMMON action with a tribute cost exists.
  - Why: The Fusion mode is the card's main identity and matches the Dark Magician Fusion theme. It is not expressible in v1 for the same reason as any Fusion effect.
  - Notes: Choose-one menu: only the Fusion mode is kept. The game's recipe table is incomplete (research). The game's Ritual mode ignores BLOCKED tributes, so it is not safe to keep as is.

### 942 — Shaddoll Beast

`SHADDOLL_BEAST` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] From the Effect menu on the field, draws 1 card. There is no cost and no discard. — *Card on your monster row (CanActivateSHADDOLL_BEAST); CanUseMonsterEffect (always TRUE for this card id).*
- **Differs from print:**
  - FLIP: draw 2 then discard 1 has no code. There is no flip hook for this card, only the menu entry.
  - 'Sent to the GY by a card effect: draw 1' has no leave or GY trigger.
  - Once per turn is not enforced. Card id 942 has EFFECT_USAGE_NONE, so the draw ignition can be used every turn with no limit.
  - The implemented draw is a menu ignition for 1 card, which is not any of the printed effects.
- **Suggestion:** Flip: draw 2 cards, then discard 1 card.
  - New text: “Flip: You can draw 2 cards, then discard 1 card.”
  - Skeleton: **IGNITION** → `DRAW(who=SELF, count=2)` → `DISCARD(who=SELF, count=1)` — missing: DISCARD is random only in v1; the printed discard is the player's choice.
  - Dropped: GY-sent effect: draw 1 card (printed; not in game)
  - Why: The flip draw-and-discard is the card's printed signature. IGNITION is the vocabulary's flip-activate trigger, so it fits.
  - Notes: This changes the in-game effect: the game draws 1 with no discard. If the designer wants the current behaviour, use DRAW 1 and drop DISCARD. The game does not enforce once per turn (EFFECT_USAGE_NONE); IGNITION enforces it.

### 943 — Shaddoll Dragon

`SHADDOLL_DRAGON` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [When destroyed] When this card leaves the field (the leave event is emitted on destruction, and per the code comment also on battle destruction), once per turn for the card id, it destroys the first Spell/Trap in the opponent's Spell/Trap Zone (column order, no choice). If the opponent has no Spell/Trap, it returns the first non-God opponent monster to their hand instead. *(once per turn)* — *The opponent of this card's controller has a Spell/Trap (destroy) or a non-God monster or Spell/Trap (bounce); the EffectOpt flag for SHADDOLL_DRAGON is not set this turn.*
  2. [Effect menu] From the Effect menu: if the opponent has a non-God monster or Spell/Trap and an empty hand slot, it returns the first such card (monster row first, then backrow, column order) to their hand with no targeting. Otherwise, if the opponent has a Spell/Trap, the player picks one with the cursor (AI takes the first) and destroys it. — *Card on your monster row; opponent has a valid target.*
- **Differs from print:**
  - No FLIP trigger exists. Both effects are Effect-menu ignitions. The code comment calls the menu bounce a 'FLIP stand-in'.
  - Target selection is automatic in the common case (first card in row/column order), not a player choice. The cursor pick happens only when the opponent's hand is full and a Spell/Trap exists.
  - The leave trigger does not check how the card left the field. The printed 'sent to the GY by a card effect' is not enforced.
  - The menu ignition does not check the once-per-turn EffectOpt flag that effect 1 uses, and card-level once-per-turn is not enforced (EFFECT_USAGE_NONE). The two effects are not limited to one per turn between them.
  - …and 2 more (see research data).
- **Suggestion:** Flip: return 1 card your opponent controls to its owner's hand.
  - New text: “Flip: Target 1 card your opponent controls; return it to the hand.”
  - Skeleton: **IGNITION** → `RETURN_TO_HAND(who=OPP, zone=FIELD, count=1, pick=True)` — v1
  - Dropped: Sent to the GY by a card effect: target 1 Spell/Trap on the field and destroy it (in game as a leave-field trigger, once per turn); Effect-menu ignition: return the first opponent card, or destroy an opponent Spell/Trap if the hand is full (in game as effect 2)
  - Spin-off: The leave-field destroy of an opponent Spell/Trap could be a GY trigger on a Shaddoll monster: ON_DESTROYED plus DESTROY SPELL_TRAP OPP.
  - Why: The flip bounce is the card's printed signature and uses only vocabulary (IGNITION flip-activate plus RETURN_TO_HAND).
  - Notes: The game's bounce takes the first card without targeting, and excludes God cards. The new text is a player-chosen target, as printed.

### 944 — Shaddoll Fusion

`SHADDOLL_FUSION` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Fusion Summons 1 Shaddoll Fusion Monster from your Extra Deck. Materials come from your hand and field by default; you pick the recipe and materials (AI picks the best recipe). Chosen materials go to the GY, the Fusion is summoned, and Shaddoll Fusion goes to the GY. *(once per turn)* — *Needs at least 2 usable materials and an empty monster zone. The recipe result must have 'Shaddoll' in its name and be in your Extra Deck when enable_extra_deck is on. Deck materials are used only if the opponent controls a Fusion/Synchro/Xyz/Link-colored monster; when used, they go to the GY and the Deck is reshuffled.*
- **Differs from print:**
  - 'Special Summoned from the Extra Deck' is approximated: the code checks whether the opponent controls any monster whose color is Fusion/Synchro/Xyz/Link (shaddoll_fusion.c:50-62). It does not track how that monster was summoned.
  - The once-per-turn flag (EffectOpt) is set only after a successful summon (shaddoll_fusion.c:202), so a failed or cancelled attempt does not use up the turn.
  - With runtime enable_extra_deck OFF, the Extra Deck check is skipped entirely (shaddoll_fusion.c:113-114), so a Shaddoll Fusion result need not be in the Extra Deck.
- **Suggestion:** Fusion Summon 1 Shaddoll Fusion Monster from your Extra Deck using monsters from your hand or field.
  - New text: “Fusion Summon 1 Shaddoll Fusion Monster from your Extra Deck, using monsters from your hand or field as material.”
  - Skeleton: **ACTIVATE** → `NEW:FUSION_SUMMON(from=EXTRA_DECK, materials={'from': ['HAND', 'FIELD']}, count=1, pick=True, {card_kind=MONSTER, name_contains=Shaddoll})` — missing: Fusion summoning procedure (out of v1 by vocabulary rule). Once-per-turn is a card-level limit that ACTIVATE does not carry.
  - Dropped: Deck materials when the opponent controls a monster Special Summoned from the Extra Deck (printed rider; the game approximates it by monster colour)
  - Why: The Fusion Summon is the card's only effect. Dropping the Deck-material rider keeps the text to one clean effect.
  - Notes: The game's Extra Deck check is skipped when enable_extra_deck is off (research). Once per turn is set only after a successful summon. Designer may prefer to keep the Deck-material rider, which needs a new condition.

### 945 — Shaddoll Hedgehog

`SHADDOLL_HEDGEHOG` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] From the monster's Effect menu, adds 1 Shaddoll Spell/Trap from your Deck to your hand. If no Shaddoll Spell/Trap is in the Deck, it adds 1 Shaddoll monster (not Hedgehog) instead. The effect text shows first, then nothing happens if there is no target. — *Needs an empty hand slot and a matching card in the Deck. No cost. The Deck search is not shuffled.*
- **Differs from print:**
  - FLIP trigger is not implemented. No flip hook exists; the search only runs when the player picks the Effect menu (shaddoll_hedgehog.c:112-113 comment says flip hooks were deferred).
  - GY-sent trigger is not implemented. Hedgehog has no leave-field or destroy subscription.
  - Once per turn is NOT enforced. The code comment at shaddoll_hedgehog.c:112-113 says it is enforced 'via usage', but the usage table gives id 945 EFFECT_USAGE_NONE (manifest default when monsterEffect is 0 and no effect_usage is set: tools/add_card_art.py:1424-1438). Nothing else sets a flag, so the search can be repeated in one turn while a target and hand slot exist.
  - The printed FLIP (S/T) and GY-sent (monster) effects are merged into one menu effect: S/T is preferred, monster is the fallback (shaddoll_hedgehog.c:44-69).
  - …and 1 more (see research data).
- **Suggestion:** Flip: add 1 Shaddoll Spell/Trap from your Deck to your hand.
  - New text: “Flip: Add 1 Shaddoll Spell/Trap from your Deck to your hand.”
  - Skeleton: **IGNITION** → `SEARCH(count=1, {card_kind=NEW: SPELL or TRAP, name_contains=Shaddoll})` — missing: Spell-or-Trap union in card_kind (v1 filter takes one kind).
  - Dropped: Sent to the GY by a card effect: add 1 Shaddoll monster from your Deck, except Hedgehog (printed; not in game); Fallback: add 1 Shaddoll monster when no Shaddoll Spell/Trap is in the Deck (in game; the printed text does not have it)
  - Why: The flip Spell/Trap search is the printed effect that gets the card's value; the monster fallback and GY trigger are riders.
  - Notes: The game does not enforce once per turn (the usage flag is missing); IGNITION enforces it. Designer may want to keep the monster fallback; it is one more step if the vocabulary can branch.

### 946 — Shaddoll Squamata

`SHADDOLL_SQUAMATA` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Effect menu] From the Effect menu, destroys 1 opponent monster (not God cards). You pick the target with the cursor; AI picks the first valid one. If the opponent has no valid monster, it sends 1 Shaddoll card (not Squamata) from your Deck to the GY instead. — *Needs a face-up source, and either a valid opponent target or a Shaddoll card in the Deck. No cost.*
  2. [When destroyed] When this card leaves the field (destroyed by any means, including battle destruction), it sends 1 Shaddoll card (not Squamata) from your Deck to the GY. If none is in the Deck, it destroys the first opponent monster (not God) instead. Once per turn. *(once per turn)* — *Fires on any leave-field event, not only card effects. Uses the EffectOpt key for SHADDOLL_SQUAMATA, which is consumed only when the trigger succeeds.*
- **Differs from print:**
  - FLIP destroy is not implemented as a flip. The destroy is the Effect-menu ignition above. No flip hook exists.
  - Printed target is any monster on the field. Code targets only opponent monsters that are not God cards (shaddoll_squamata.c:164-176).
  - Printed GY effect is only 'send 1 Shaddoll from Deck to GY'. The code adds a fallback that destroys the first opponent non-God monster when the Deck has no Shaddoll (shaddoll_squamata.c:141-142). The fallback is not printed.
  - Printed GY effect requires 'sent to the GY by a card effect'. The code fires on any leave-field event, including battle destruction (shaddoll_squamata.c:160-161).
  - …and 1 more (see research data).
- **Suggestion:** Flip: destroy 1 monster on the field.
  - New text: “Flip: You can target 1 monster on the field; destroy it.”
  - Skeleton: **IGNITION** → `DESTROY(who=BOTH, zone=MONSTERS, count=1, pick=True)` — v1
  - Dropped: Sent to the GY by a card effect: send 1 Shaddoll card (not Squamata) from your Deck to the GY (printed; in game it has a fallback that destroys an opponent monster)
  - Why: The flip destroy is the card's signature and is fully expressible.
  - Notes: In game the destroy targets only opponent non-God monsters, and the leave-field trigger fires on any leave, including battle. The new text matches the print (any monster). IGNITION enforces once per turn, which the game does not.

### 947 — Silver's Cry

`SILVERS_CRY` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Special Summons 1 Dragon-type Normal Monster from your GY. If more than one is eligible you pick it from a menu (AI takes the first). Silver's Cry is then sent to the GY. *(once per turn)* — *Needs an empty monster zone and no Archlord Kristya Special Summon lock. The once-per-turn flag is set when resolution starts.*
- **Differs from print:**
  - The once-per-turn flag is set (silvers_cry.c:173) before the GY pick. If the player cancels the pick, the turn is still used up and nothing is summoned (PlayerPickGyIndex returns -1; silvers_cry.c:187-188).
  - If the summon fails on the legacy (non-expanded) GY path, Silver's Cry is still sent to the GY (silvers_cry.c:175-179).
  - With expanded GY off, only the top card of the GY is eligible (silvers_cry.c:69-70, 145-150). Printed text says any Dragon Normal Monster in your GY.
- **Suggestion:** Spell: Special Summon 1 Dragon Normal Monster from your GY.
  - New text: “Target 1 Dragon Normal Monster in your GY; Special Summon that target. You can only activate 1 Silver's Cry per turn.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, pick=True, {card_kind=MONSTER, type=DRAGON, color=NEW: NORMAL})` — missing: Normal-monster filter (v1 has no monster-kind or colour filter; without it the summon would also take Dragon effect monsters). Once-per-turn is card-level and ACTIVATE does not carry it.
  - Why: The only effect, and it is what the card does by name and text.
  - Notes: In game the once-per-turn flag is used up even if the player cancels the pick (research). With expanded GY off only the top card is eligible.

### 948 — Soul Servant

`SOUL_SERVANT` · Spell (subtype unknown) · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Puts 1 Dark Magician-related card on top of your Deck, taken from your hand, Deck, or GY. You pick the source with the A/B buttons when more than one applies; AI prefers Deck, then GY, then hand. Soul Servant is then sent to the GY. — *Needs at least one eligible card in hand, Deck (undrawn part) or GY. Eligible = Dark Magician, Dark Magician Girl, a fixed list of 21 DM-support cards, or any card whose name contains 'Dark Magician' (excluding Soul Servant). No cost.*
  2. [From GY] From the GY viewer on your own turn, banish this card from your GY to draw cards equal to the number of different-named Palladium monsters, Dark Magician, and Dark Magician Girl (names containing 'Dark Magician' or 'Palladium' also count) that are face-up on the field or in either GY. — *Only from the GY viewer when viewing your own GY on your turn (duel_gy_viewer.c:240-252). Needs at least 1 counted card, otherwise nothing happens. The banish is the cost.*
- **Differs from print:**
  - The GY effect's once-per-turn limit is NOT enforced. ActivateSoulServantGy (soul_servant.c:570-590) sets no flag, so several Soul Servants in the GY can each be banished in one turn.
  - 'Specifically lists Dark Magician/Dark Magician Girl in its text' is replaced by a hard-coded list of 21 card IDs plus name matching (soul_servant.c:30-52, 84-87). Card text is never read.
  - The draw count counts field monsters only when face-up (soul_servant.c:517). GY cards count from both GYs.
  - Name matching is substring-based ('Dark Magician' and 'Palladium'), which is broader than the printed wording.
  - …and 1 more (see research data).
- **Suggestion:** Spell: place 1 Dark Magician-related card from your hand, Deck or GY on top of your Deck.
  - New text: “Place 1 Dark Magician-related card from your hand, Deck or GY on top of your Deck.”
  - Skeleton: **ACTIVATE** → `NEW:PLACE_ON_DECK_TOP(who=SELF, source_zones=['HAND', 'DECK', 'GRAVEYARD'], count=1, pick=True, {card_kind=MONSTER, name_contains=Dark Magician})` — missing: (1) PLACE_ON_DECK_TOP action (not in vocabulary). (2) Multi-zone source (SEARCH reads the Deck only). (3) Text-mention filter (the game uses a 21-card whitelist plus name matches).
  - Dropped: GY ignition: banish this card from your GY to draw cards equal to the number of different-named Palladium, Dark Magician and Dark Magician Girl cards face-up on the field or in either GY (in game; not expressible)
  - Spin-off: The GY banish-to-draw (per different-named Palladium or Dark Magician card) fits a Dark Magician monster or a Palladium card; it needs a GY trigger and a count-based draw.
  - Why: The Spell effect is the ACTIVATE effect and the one a Spell card is expected to carry. The GY draw is the stronger part but needs a GY trigger and a count-based draw.
  - Notes: Signature choice is uncertain: the GY draw is arguably the card's identity. The game's name match is a substring match, broader than the print. The GY effect's once-per-turn limit is not enforced in game.

### 949 — Stardust Dragon

`STARDUST_DRAGON` · Synchro Monster · **Needs an effect (none works today)**

- **Summon procedure:** Synchro Summon: 1 Tuner + 1 or more non-Tuner monsters. Taken from card data; no Stardust-specific summon code found.
- **In-game now:** nothing (no reachable effect code).
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): ON_OPP_ACTIVATE, once per turn: negate the opponent's activation, then destroy itself; its old bespoke code was removed.
- **Differs from print:**
  - Quick Effect (negate a destroy-activation, Tribute this card, destroy it) is NOT implemented. CanActivateSTARDUST_DRAGON always returns FALSE (activated_effects/stardust_dragon.c:7-15) and nothing else in the repo refers to the card in a chain or response hook.
  - End Phase Special Summon from the GY is NOT implemented. The file comment (stardust_dragon.c:12-13) says it needs chain and End Phase hooks outside the file; none exist for this card.
  - The only other reference is a playtest seeding hook (duel_util_hooks.c:328-335). When Extra Deck is enabled and Junk Synchron is one of the three configured opening-hand cards, it adds Stardust Dragon to the Extra Deck. That is not a card effect.
  - If the Effect menu lists the card, selecting it only shows the effect text (stardust_dragon.c:17-20 via monster_effect_hooks.c:2825).
- **Suggestion:** Quick: negate an opponent's destroy activation, then destroy this card.
  - New text: “When the opponent activates a card that would destroy cards on the field: Negate it, then destroy this card.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` → `DESTROY(who=SELF, zone=MONSTERS, count=1, pick=False, {card_id=STARDUST_DRAGON, face_up_only})` — missing: (1) ON_OPP_ACTIVATE covers Spell/Trap activations only; the printed trigger is any card or effect that would destroy. (2) 'Would destroy' condition check. (3) The printed Tribute cost is replaced here by a destroy step (a design simplification).
  - Dropped: End Phase: Special Summon this card from the GY if a destroy effect was activated and not negated this turn (printed; not in game; needs an End Phase trigger); Tribute this card as the cost of the negation (replaced by the destroy step)
  - Spin-off: The End Phase GY revive could be a later rider on a Synchro or Dragon monster once End Phase triggers exist.
  - Why: The negate-and-destroy quick effect is the card's identity, and the only effect the vocabulary can approximate (NEGATE with ON_OPP_ACTIVATE).
  - Notes: Stardust Dragon has no working effect in game (research: stub file). ON_OPP_ACTIVATE is once per turn by vocabulary rule; the printed card has no once-per-turn limit, so the designer should confirm.

### 950 — The Melody of Awakening Dragon

`THE_MELODY_OF_AWAKENING_DRAGON` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Discards 1 card from your hand (any card), then adds up to 2 Dragon-type monsters with ATK 3000 or more and DEF 2500 or less from your Deck to your hand. If more than one candidate exists you pick each one from a menu (AI takes the first). The Deck is reshuffled after each add, and the spell is sent to the GY afterwards. — *Needs at least 1 card in hand and at least 1 matching Dragon in the Deck when activated. Each add needs an empty hand slot, so the search stops when the hand is full.*
- **Differs from print:**
  - ATK and DEF are checked from the card's base data (SetCardInfo on the card ID; the_melody_of_awakening_dragon.c:43-44), not from in-duel stats. A Dragon whose ATK/DEF is changed on the field is judged by its base values.
- **Suggestion:** Discard 1 card; add up to 2 Dragon monsters with 3000+ ATK and 2500- DEF from your Deck to your hand.
  - New text: “Discard 1 card; add up to 2 Dragon monsters with 3000 or more ATK and 2500 or less DEF from your Deck to your hand.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=SELF, count=1)` → `SEARCH(count=2, {card_kind=MONSTER, type=DRAGON, atk_min=3000, NEW:def_max=2500})` — missing: (1) def_max filter (v1 has atk_min but no DEF filter). (2) DISCARD is random only; the printed discard is the player's choice. (3) 'Up to N' selection on SEARCH.
  - Why: The only effect the game runs, and it matches the printed text.
  - Notes: The game checks base ATK and DEF from card data, not in-duel stats (research). Keep that intent in the rules text if the designer wants it.

### 951 — The White Stone of Ancients

`THE_WHITE_STONE_OF_ANCIENTS` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [End Phase] A turn-start trigger, not a real End Phase trigger: if this card was sent to the GY by you during the opponent's immediately preceding turn, you Special Summon 1 Blue-Eyes monster from your Deck (face-up, ATK position) when your next turn starts. *(once per turn)* — *Needs an empty monster zone and a Blue-Eyes monster (name contains 'Blue-Eyes') in the Deck. The flag bit is cleared when it fires, so it is at most once per turn.*
  2. [From GY] From the GY viewer on your own turn, banish this card from your GY, then add 1 Blue-Eyes monster from your GY to your hand (you pick if several; AI picks the highest ATK). *(once per turn)* — *Needs expanded graveyard enabled, another Blue-Eyes monster in your GY, and an empty hand slot. Banishing this card is the cost. Once per turn via EffectOpt.*
- **Differs from print:**
  - Timing differs from the print. The code is a turn-start check, not an End Phase trigger. TryActivatingTurnEffects runs at each turn's main-phase start (code_803F02C.c:1312 PlayerTurnMain). AgeSentFlags (turn_effect_hooks.c:428) moves the 'sent this turn' bits to 'previous turn' before the check, so the summon fires only if the owner's card went to the GY during the opponent's immediately preceding turn.
  - As a result, a White Stone sent to the GY during your own turn appears never to trigger the End Phase summon. This is inferred from the flag logic and was not run.
  - The GY effect is unavailable when expanded graveyard is off (the_white_stone_of_ancients.c:312-313).
  - The Deck search matches any monster whose name contains 'Blue-Eyes' (the_white_stone_of_ancients.c:40-46), not only Blue-Eyes monsters in the printed sense.
- **Suggestion:** When destroyed: Special Summon 1 Blue-Eyes monster from your Deck.
  - New text: “When this card is destroyed: Special Summon 1 Blue-Eyes monster from your Deck.”
  - Skeleton: **ON_DESTROYED** → `SPECIAL_SUMMON(from=DECK, count=1, pick=True, {card_kind=MONSTER, name_contains=Blue-Eyes})` — v1
  - Dropped: GY effect: banish this card from your GY, then add 1 Blue-Eyes monster from your GY to your hand (in game as a GY ignition; once per turn); Printed timing (End Phase, if sent to the GY this turn, including discards) is replaced by a destroyed trigger
  - Spin-off: The GY banish-to-hand for a Blue-Eyes monster could be a rider on another Blue-Eyes card once GY ignitions exist.
  - Why: The Special Summon from Deck is the card's main identity, and ON_DESTROYED is the closest vocabulary trigger.
  - Notes: The game fires this at the next turn start, not the End Phase, and research suggests a card sent on your own turn may never fire it. ON_DESTROYED covers battle and effect destruction but not discard or tribute; that gap is a designer call. The 'Blue-Eyes' name match is broader than the print.

### 952 — The White Stone of Legend

`THE_WHITE_STONE_OF_LEGEND` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [When destroyed] When this card is in your GY, it is removed from the GY and Blue-Eyes White Dragon (exact card) is added from your Deck to your hand. — *This card must be the top card of your GY (legacy graveyard slot). Needs an empty hand slot and a Blue-Eyes White Dragon in your Deck. Not run while gDeferGraveyardDrawBattleResolve is set.*
- **Differs from print:**
  - Trigger requires the card to be the top card of the GY (the_white_stone_of_legend.c:33-34). A White Stone that is sent to the GY under another card does not trigger.
  - The card is removed from the GY via GetGraveCardAndClearGrave (the_white_stone_of_legend.c:56, expanded_graveyard.c:287-290). Its destination after removal was not traced.
  - Trigger runs from the permanent-effect scan (permanent_effect_hooks.c:795-799), not directly at the moment it is sent to the GY.
- **Suggestion:** When destroyed: add Blue-Eyes White Dragon from your Deck to your hand.
  - New text: “When this card is destroyed: Add 1 Blue-Eyes White Dragon from your Deck to your hand.”
  - Skeleton: **ON_DESTROYED** → `SEARCH(count=1, {card_id=BLUE_EYES_WHITE_DRAGON})` — v1
  - Why: The only in-game effect, and it matches the printed search of the exact card.
  - Notes: The game requires this card to be the top card of the GY (research), which the print does not say, so the new text drops it. The printed trigger is 'sent to the GY'; ON_DESTROYED covers destruction only, so discards do not trigger it.

### 953 — Venom Boa

`VENOM_BOA` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] From the Effect menu, places 2 Venom Counters on 1 opponent monster (you pick with the cursor; AI picks the first valid one). This card then cannot attack for the rest of the turn. — *Needs at least one opponent monster on the field. No cost. The attack ban is a mark set on this card and cleared at the End Phase.*
- **Differs from print:**
  - Once per turn is NOT enforced. Usage is EFFECT_USAGE_NONE for id 953 (manifest default, tools/add_card_art.py:1424-1438) and no flag is set, so the effect can be activated again in the same turn, adding 2 more counters each time.
  - Venom Counters are stored in the monster's unk4 byte (+2 per activation, venom_boa.c:49), with no cap. The same byte holds the cannot-attack mark (0x80, include/cannot_attack_this_turn.h:6) and Arcana coin state.
  - The counters have no in-game effect of their own. Only Venom Burn reads them, and Venom Burn is not wired (see its entry).
- **Suggestion:** Once per turn: place 2 Venom Counters on 1 opponent monster; this card cannot attack this turn.
  - New text: “Once per turn: Place 2 Venom Counters on 1 monster your opponent controls. This card cannot attack this turn.”
  - Skeleton: **IGNITION** → `NEW:PLACE_COUNTERS(who=OPP, zone=MONSTERS, counter_type=VENOM, amount=2, count=1, pick=True)` → `NEW:CANNOT_ATTACK_THIS_TURN(target=THIS card)` — missing: (1) Counter state on a monster (no counter action or storage in v1). (2) Turn-limited 'cannot attack' (RULE CANNOT_ATTACK is permanent for the card).
  - Why: The counter placement is the card's only effect and its identity, and IGNITION fixes the missing once-per-turn limit.
  - Notes: Venom Counters have no effect in the current game: Venom Burn is not wired, so this card does nothing useful now (research). Counters are stored in unk4, which collides with the cannot-attack bit and the Arcana coin state. A counter state is needed in v1.

### 954 — Venom Burn

`VENOM_BURN` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The effect body EffectVENOM_BURN (src_custom/trap_effects/venom_burn.c:11-46) is never referenced. trap_effect_hooks.c:504-505 says 'TODO: wire VENOM_BURN in trap dispatcher', and no generated table names it. As far as the code shows, the card has no in-game effect.
  - Trap activation gate CheckTrapActivationConditions__Hook (trap_effect_hooks.c:70-74 switches on trapEffect) has no case for trapEffect 0, which this card uses, and its default returns FALSE. The fallback for trapEffect 0 was not traced.
  - Intended behaviour if wired (not in-game): the target is the FIRST monster in fixed-row scan order with unk4 > 0 (venom_burn.c:21-33), not a player choice. It removes the counters and deals 700 x counters LP damage to ACTIVE_DUELIST (venom_burn.c:35-40), then destroys the trap (venom_burn.c:42).
  - If wired, unk4 > 0 would also match Special-Summoned monsters (include/duel.h:38 notes unk4 = 2 on some special summons) and monsters carrying the cannot-attack bit (0x80, so about 128 counters). Damage would then be wrong.
- **Suggestion:** Remove all Venom Counters from 1 monster; inflict 700 damage to your opponent for each counter removed.
  - New text: “Select 1 monster with Venom Counters. Remove them all; inflict 700 damage to your opponent for each one removed.”
  - Skeleton: **ACTIVATE** → `NEW:REMOVE_COUNTERS(who=BOTH, zone=MONSTERS, counter_type=VENOM, count=1, pick=True)` → `CHANGE_LP(who=OPP, amount=NEW: -700 x counters removed)` — missing: (1) Counter state and removal (see Venom Boa). (2) CHANGE_LP amount that scales with a counted value (amount is fixed in v1).
  - Why: The printed trap is its only effect. The game has no working version (research), so this is a new effect, not a streamlining of code.
  - Notes: Not reachable in game: no trap dispatch and the trapEffect 0 gate returns FALSE (research). Designer option if counters are dropped: replace with a flat-damage trap, which is expressible as CHANGE_LP OPP -700 (a design change).

### 955 — Arcana Force 0 - The Fool

`ARCANA_FORCE_0_THE_FOOL` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] When summoned (normal, special, or placed by a summon helper), flips a coin and stores the result on the card. A popup shows Heads or Tails. — *Only while no coin result is stored yet (coin state is neither Heads nor Tails).*
  2. [Continuous (rule)] While the stored coin result is Heads, this card cannot be destroyed by battle. — *Applies only when the stored coin result is Heads (unk4 == 1). Tails gives no battle protection.*
- **Differs from print:**
  - Heads: 'Negate your card effects that target this card, and destroy them' is NOT implemented. The code comment says 'Printed remainder omitted by this ruleset' (arcana_force_0_the_fool.c:50).
  - Tails: 'Negate your opponent's card effects that target this card, and destroy them' is NOT implemented.
  - 'Cannot be changed to Defense Position' is NOT implemented (no code found for this card).
  - Printed 'cannot be destroyed by battle' is always on. The code gives that protection only on Heads (arcana_force_0_the_fool.c:16-17), so Tails has no battle protection.
  - …and 1 more (see research data).
- **Suggestion:** When Summoned: toss a coin; Heads negates your effects that target this card and destroys them, Tails negates the opponent's.
  - New text: “When this card is Summoned: Toss a coin. Heads: Negate your effects that target this card. Tails: Negate the opponent's.”
  - Skeleton: **ON_SUMMON** → `NEW:COIN_FLIP(outcomes={'HEADS': 'NEW:NEGATE_TARGETING_OWN_EFFECTS and destroy them', 'TAILS': 'NEW:NEGATE_TARGETING_OPP_EFFECTS and destroy them'})` — missing: (1) Coin flip (not in v1). (2) Negation of targeted card effects: NEGATE only works with ON_OPP_ACTIVATE and does not check targets. (3) Own-effect negation (ON_OPP_ACTIVATE is opponent-only).
  - Dropped: Heads: the card cannot be destroyed by battle (in game, Heads only; a RULE flag would make it unconditional, as printed); 'Cannot be changed to Defense Position' (printed; no code in game)
  - Spin-off: Heads-only battle protection could be a plain RULE flag (CANNOT_BE_DESTROYED_BY_BATTLE) on another Arcana Force monster.
  - Why: The coin-based effect is the Arcana Force identity and is what the printed text centres on. It is not expressible in v1, so this is a designer call.
  - Notes: One-line swap alternative: keep only the battle protection as a RULE flag (expressible, and it matches the printed wording). The game's counter byte collides with Venom Boa counters, so a Heads Fool can turn Tails (research). The coin outcomes could be counted as two effects; the designer should decide whether a coin with two results is one effect.

### 956 — Arcana Force EX - The Dark Ruler

`ARCANA_FORCE_EX_THE_DARK_RULER` · Effect Monster · **Split (3 → 1)**

- **Summon procedure:** Printed: cannot be Normal Summoned/Set; Special Summoned from hand by sending 3 monsters you control to the GY. NOT implemented: no summon restriction code found.
- **In-game now (3):**
  1. [On summon] When summoned (normal, special, or placed by a summon helper), flips a coin and stores the result on the card. — *Only while no coin result is stored yet.*
  2. [Continuous (rule)] On Heads, this card may attack a second time in the Battle Phase (the attack lock is lifted once per turn when it declares an attack). If that second attack was used, this card is set face-up in Defense Position at the turn boundary (End Phase). *(once per turn)* — *Only when the stored coin result is Heads. Skipped while The Dark Door is on the field.*
  3. [On summon] On Tails, all other non-God cards on the field (both sides, monster and Spell/Trap rows) are destroyed immediately when this card is summoned. This card itself survives, then win conditions are checked. — *Only when the stored coin result is Tails. Runs during the summon, not when this card is destroyed.*
- **Differs from print:**
  - Summon restriction is NOT implemented: no code stops Normal Summon/Set, and no code requires Special Summon by sending 3 monsters to the GY. The manifest carries popup text only.
  - Tails differs from the print. The printed effect is 'If this card is destroyed, destroy all cards on the field'. The code destroys all other cards at summon when the coin lands Tails (arcana_force_ex_the_dark_ruler.c:136), and the destroy-on-death trigger is not implemented.
  - Heads: the defense change happens at the turn boundary (turn_effect_hooks.c:512), not at the end of the Battle Phase. It applies only if the second attack was actually unlocked this turn (arcana_force_ex_the_dark_ruler.c:91-94).
  - 'Its battle position cannot be changed until the end of your next turn' is NOT found in code.
- **Suggestion:** If this card is destroyed: destroy all cards on the field.
  - New text: “If this card is destroyed: Destroy all cards on the field.”
  - Skeleton: **ON_DESTROYED** → `DESTROY(who=BOTH, zone=FIELD, count=ALL, pick=False)` — v1
  - Dropped: Coin flip gate for all three effects (not in v1); Heads: second attack in each Battle Phase, then change to Defense Position at the end of that Battle Phase (in game; RULE EXTRA_ATTACK exists but only the coin can gate it); Summon restriction: cannot be Normal Summoned or Set; Special Summoned by sending 3 monsters you control to the GY (printed; summon procedure, not implemented); In game, Tails destroys all cards on summon rather than on destruction (the new text follows the print)
  - Spin-off: Heads second attack (RULE EXTRA_ATTACK) could go on another Arcana Force monster once a coin mechanic exists.
  - Why: The Tails board wipe is the printed destruction effect and is fully expressible with a destroyed trigger and a DESTROY ALL on FIELD. The second attack needs the coin.
  - Notes: Designer must confirm: without the coin the wipe is unconditional, which is much stronger than the coin version. Signature choice is uncertain (Tails wipe chosen over Heads second attack). Rule 3: the summon procedure is complicated; simplifying it to 'cannot be Normal Summoned or Set' is an option.

### 957 — Arcana Force I - The Magician

`ARCANA_FORCE_I_THE_MAGICIAN` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] Coin flip when this card is Summoned (Normal or Special). Heads: this card gets +1 temporary ATK stage immediately. It does not double ATK and does not wait for a Spell Card activation. The stage is cleared at the next permanent-effect scan. — *Only while the zone's coin slot is unset (ArcanaForce_CoinPending). Result is a 50/50 RandRangeU8 roll.*
  2. [On summon] Coin flip, Tails outcome: the opponent of this card's controller gains 500 LP at once, at Summon time (not on Spell activation). — *Same coin flip as effect 1 (Tails result).*
- **Differs from print:**
  - The printed trigger 'when a Spell Card is activated' is not coded for this card. Both coin outcomes resolve at Summon time.
  - Heads does not double ATK. It adds one temp stage (repo convention is about +500 ATK per stage, per comments such as src_custom/spell_effects/lightsworn_sabre.c:8; not verified in ROM). ResetTempStagesForAllCards() runs at the start of TryActivatingPermanentEffects__Replacement (src_custom/permanent_effect_hooks.c:1386, also 1325 and 1362) and nothing re-applies the stage, so the boost is lost at the next permanent-effect scan, not at the End Phase.
  - Tails gives 500 LP once. The printed repeat on each Spell activation is missing.
- **Suggestion:** Heads half: when a Spell Card is activated, this card's ATK is doubled (as a 2-stage boost) until the End Phase.
  - New text: “When a Spell Card is activated: This card gains 2 stages (+1000 ATK) until the End Phase.”
  - Skeleton: **NOT_IN_V1:ON_ANY_SPELL_ACTIVATED** → `STAGE(who=SELF, stages=2, target=THIS card, until=MISSING:END_PHASE)` — missing: Trigger for ANY player's Spell Card activation (ON_OPP_ACTIVATE is opponent-only and needs NEGATE); STAGE has no until-End-Phase duration (delayed/temporary effect). Base ATK 1100 doubled is +1100; 2 stages gives +1000 (rounding -100).
  - Dropped: Coin flip on Summon (coin flips are not expressible in v1); Tails half: opponent gains 500 LP when a Spell Card is activated
  - Spin-off: The Tails half (opponent gains 500 LP when a Spell Card is activated) fits a future Arcana Force card; it needs the same any-player Spell activation trigger.
  - Why: The ATK pump is the card's named power and the stronger half; the coin flip is the mechanic that cannot be built, so it is removed rather than kept.
  - Notes: Research: the Summon coin flip currently gives +1 temporary stage (not a double, and not tied to a Spell activation). Stage value is rounded from the 1100 base ATK (research did not verify ROM stage size).

### 958 — Gladiator Beast Alexander

`GLADIATOR_BEAST_ALEXANDER` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Cannot be Special Summoned except by the effect of Gladiator Beast Dimacari. NOT enforced: no restriction for this card was found in any summon path.
- **In-game now (2):**
  1. [Continuous (rule)] Unaffected by Spell Card effects that target it while it is face-up on either monster row. Applies however it was summoned.
  2. [Effect menu] Effect menu, usable after this card has battled this turn: shuffle it into the Deck (it lands on top, then the Deck is shuffled) and Special Summon the first other Gladiator Beast found in the Deck (no choice). Printed end-of-Battle-Phase timing is not enforced. — *CanUseMonsterEffect; Archlord Kristya lock not active; an empty monster zone; another Gladiator Beast in the Deck; this card carries the battled mark (set on attack declare, flag cleared only at turn switch).*
- **Differs from print:**
  - The summon restriction (only by Gladiator Beast Dimacari) is not implemented. Duel_CardCannotBeSpecialSummoned (src_custom/duel_helpers.c:425-446) does not list this card, and FindOtherGladiatorBeastInDeck (gladiator_beast_battled.c:106-121) has no restriction, so other Gladiator Beast tag-outs can pull it from the Deck.
  - Spell immunity is unconditional. The printed 'if this card was Special Summoned' condition is not checked.
  - The tag-out is an Effect-menu ignition usable any time after a battle that turn (the battle flag persists into Main Phase 2). It is not an automatic trigger at the End of the Battle Phase.
  - The tag-in target is the first Gladiator Beast in Deck order; the player does not choose it.
- **Suggestion:** Battle-phase tag-out: after this card battled, shuffle it into the Deck and Special Summon 1 other Gladiator Beast from your Deck.
  - New text: “At the end of the Battle Phase, if this card battled: Shuffle it into the Deck, then Special Summon 1 other Gladiator Beast from your Deck.”
  - Skeleton: **IGNITION** → `MISSING:RETURN_TO_DECK(who=SELF, target=THIS card)` → `SPECIAL_SUMMON(from=DECK, count=1, pick=True, {name_contains=Gladiator Beast, exclude_self})` — missing: RETURN_TO_DECK (self-shuffle) action; IGNITION gate 'this card battled this turn'; end-of-Battle-Phase timing.
  - Dropped: Unaffected by Spell Card effects while face-up (no RULE flag for this in v1)
  - Spin-off: Spell immunity rider fits a future Gladiator Beast as a RULE card; the torpedo_fish passive already implements it in-game.
  - Why: The tag-out is the Gladiator Beast archetype engine that Attorix and Augustus also use, so it is kept as the signature over the spell-immunity rider.
  - Notes: Printed 'cannot be Special Summoned except by Dimacari' is not enforced; it is a restriction, not an effect, so it has no slot here. In-game the tag-out is an Effect-menu ignition with no timing gate, and the tag-in is first-found.

### 959 — Gladiator Beast Attorix

`GLADIATOR_BEAST_ATTORIX` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Effect menu: send the first other Gladiator Beast found in your Deck to the GY (Deck only, no Extra Deck, no player choice). The sent ID is recorded as this card's copied effect identity. — *Another Gladiator Beast in the Deck. No check that this card was Special Summoned by a Gladiator Beast effect. CanUseMonsterEffect is not enforced in the menu path (see notes).*
- **Differs from print:**
  - Battle tag-out (shuffle self, Special Summon 1 other Gladiator Beast from Deck) is unreachable. Activate takes the send branch whenever another Gladiator Beast is in the Deck (gladiator_beast_attorix.c:156-169). The tag-out branch then needs CanTagOut() (lines 87-96), which itself requires another Gladiator Beast in the Deck, so it can never run.
  - Name copy is effectively broken. DuelCard.unkTwo is a 1-bit bitfield (include/duel.h:41), but Attorix assigns (u8)(sentId & 0xFF) to it (gladiator_beast_attorix.c:162). Only the low bit survives: an odd sentId copies card 1 (Blue-Eyes White Dragon), an even one copies nothing. The vanilla code uses unkTwo as a flag (src/duel/monster_effects.c, code_803F02C.c:940).
  - Level copy is not implemented. Only the effect identity is set (Duel_ZoneEffectCardId, src_custom/duel_helpers.c:1473-1490).
  - Extra Deck source and the 'Special Summoned by a Gladiator Beast effect' condition are not implemented.
  - …and 1 more (see research data).
- **Suggestion:** Battle-phase tag-out: after this card battled, shuffle it into the Deck and Special Summon 1 other Gladiator Beast from your Deck (not Attorix).
  - New text: “At the end of the Battle Phase, if this card battled: Shuffle it into the Deck, then Special Summon 1 other Gladiator Beast from your Deck.”
  - Skeleton: **IGNITION** → `MISSING:RETURN_TO_DECK(who=SELF, target=THIS card)` → `SPECIAL_SUMMON(from=DECK, count=1, pick=True, {name_contains=Gladiator Beast, exclude_self})` — missing: RETURN_TO_DECK (self-shuffle) action; IGNITION gate 'this card battled this turn'; end-of-Battle-Phase timing.
  - Dropped: Send 1 Gladiator Beast from Deck or Extra Deck to the GY and copy its Level and name (copy effects are not expressible; the in-game name copy is broken)
  - Spin-off: Level/name copy after sending a Gladiator Beast to the GY is a distinct mechanic; only worth its own card if v2 adds a copy rule.
  - Why: The tag-out matches the archetype engine used across the set; the send-and-copy effect needs a copy rule v1 does not have.
  - Notes: Research: in-game the send branch always wins, so the tag-out is unreachable today. exclude_self is needed because the card is shuffled into the Deck before the summon and would otherwise be picked again.

### 960 — Gladiator Beast Augustus

`GLADIATOR_BEAST_AUGUSTUS` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Effect menu: Special Summon the first Gladiator Beast found in your hand in Defense Position (no choice). The summoned monster is not shuffled back at the End Phase. — *Intended: empty monster zone, Archlord Kristya lock not active, another Gladiator Beast in hand. Not gated on being Special Summoned by a Gladiator Beast effect.*
- **Differs from print:**
  - End Phase shuffle of the hand-summoned monster is not implemented. No end-phase code references this card.
  - The battle-phase-end tag-out (shuffle self, Special Summon 1 Gladiator Beast from Deck) is not implemented. CanActivate handles only the hand summon, and no tag-out caller exists for this card.
  - The 'Special Summoned by a Gladiator Beast effect' condition is not checked.
  - Once per turn is not enforced (usage table NONE). MarkMonsterEffectUsed does nothing for this ID.
- **Suggestion:** Battle-phase tag-out: after this card attacked or was attacked, shuffle it into the Deck and Special Summon 1 other Gladiator Beast from your Deck (not Augustus).
  - New text: “End of Battle Phase, if this card attacked or was attacked: Shuffle it into the Deck, then Special Summon 1 other Gladiator Beast from your Deck.”
  - Skeleton: **IGNITION** → `MISSING:RETURN_TO_DECK(who=SELF, target=THIS card)` → `SPECIAL_SUMMON(from=DECK, count=1, pick=True, {name_contains=Gladiator Beast, exclude_self})` — missing: RETURN_TO_DECK (self-shuffle) action; IGNITION gate 'this card attacked or was attacked this turn'; end-of-Battle-Phase timing.
  - Dropped: Special Summon 1 Gladiator Beast from hand in Defense Position when summoned by a Gladiator Beast effect (its End Phase shuffle back is not expressible)
  - Spin-off: Hand Special Summon of a Gladiator Beast in Defense Position (no End Phase shuffle) fits a future Gladiator Beast; the SPECIAL_SUMMON from HAND step already exists in v1.
  - Why: The tag-out is the same archetype engine as Alexander and Attorix, so Augustus carries it too; the hand summon with a delayed return needs delayed effects.
  - Notes: Research: the in-game effect is the hand summon (not shuffled back at End Phase); the printed tag-out has no caller in code today.

### 961 — Gladiator Beast's Battle Halberd

`GLADIATOR_BEAST_BATTLE_HALBERD` · Equip Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Equip to 1 of your Gladiator Beast monsters on the field. The player picks the target with the cursor; the AI takes the first valid zone. No stat change is applied. — *Target must be a Gladiator Beast monster on the active duelist's monster row and pass Duel_SpellMayTargetMonsterZone (targeting immunity). Activation needs at least one valid target.*
- **Differs from print:**
  - The attack trigger (destroy 1 Spell or Trap at the end of the Damage Step) is not implemented anywhere. Halberd appears only in the dynamic-equip type table (src_custom/spell_effects/dynamic_equip.c:464) and the spell-type table (src_custom/card_hooks.c:516).
  - The return-to-hand recycle is not hooked up. GladiatorBeastBattleHalberd_RecyclesWhenTargetReturnsToDeck (gladiator_beast_battle_halberd.c:60-63) exists but has no callers.
- **Suggestion:** Attack trigger: when the equipped monster attacks, destroy 1 Spell or Trap Card on the field (equip to a Gladiator Beast kept as the attach rule).
  - New text: “Equip only to a Gladiator Beast. When the equipped monster attacks: Destroy 1 Spell or Trap Card on the field.”
  - Skeleton: **NOT_IN_V1:ON_EQUIPPED_MONSTER_ATTACKS** → `MISSING:EQUIP(count=1, pick=True, {name_contains=Gladiator Beast, card_kind=MONSTER})` → `DESTROY(who=BOTH, zone=SPELL_TRAP, count=1, pick=True)` — missing: Equip spells: no equip action or attached-card state in v1. Attack trigger (equipped monster attacks) and its 'end of the Damage Step' timing.
  - Dropped: Return-to-hand recycle when the equipped monster is returned to the Deck (rider; not wired in-game)
  - Why: The attack-triggered Spell/Trap removal is the only state-changing effect; the equip link is the card type and is kept as the attach rule.
  - Notes: Printed 'destroy 1 Spell or Trap Card' names no side, so it is BOTH. If equip is cut from v1, the nearest expressible version is ACTIVATE: DESTROY who BOTH zone SPELL_TRAP count 1 pick true (loses the equipped-monster link).

### 962 — Gladiator Beast Bestiari

`GLADIATOR_BEAST_BESTIARI` · Effect Monster · **Split (3 → 1)**

- **In-game now (3):**
  1. [On summon] When a Gladiator Beast tag-summon puts this card on the field, it automatically destroys the FIRST Spell or Trap found in the opponent's Spell/Trap row (column order, no targeting choice). — *Fires only through GladiatorBeast_MarkTagSummonedZone (tag-summon path). Opponent Spell/Trap row must have a card.*
  2. [Effect menu] Effect menu, while the opponent has any Spell or Trap: destroy 1 of them that the player picks with the cursor (AI picks the first). Not in the printed text. — *CanUseMonsterEffect (usage NONE, so no once-per-turn gate). Opponent back row must contain a Spell or Trap.*
  3. [Effect menu] Effect menu, only when the opponent has no Spell/Trap: shuffle this card into the Deck and Special Summon the first other Gladiator Beast found in the Deck (no choice). Requires a battle this turn. — *GladiatorBeast_CanActivateTagOutEffect (battled mark plus battle flag), empty monster zone, Kristya lock not active, another Gladiator Beast in the Deck.*
- **Differs from print:**
  - Printed: target 1 Spell/Trap on the field (either side). Code: only the opponent's Spell/Trap row, and automatic first-found instead of a player target (for the summon trigger).
  - The printed end-of-Battle-Phase tag-out is only an Effect-menu ignition usable after a battle. It is unreachable while the opponent has any Spell/Trap, because the ignition takes the destroy branch first (gladiator_beast_bestiari.c:217-228).
  - The destroy ignition (effect 2) is not in the printed text.
  - Once per turn is not enforced for any of the three effects (usage NONE).
- **Suggestion:** When Special Summoned by the effect of a Gladiator Beast: destroy 1 Spell or Trap Card on the field (either side).
  - New text: “If this card is Special Summoned by the effect of a Gladiator Beast: Destroy 1 Spell or Trap Card on the field.”
  - Skeleton: **ON_SUMMON** → `DESTROY(who=BOTH, zone=SPELL_TRAP, count=1, pick=True)` — missing: ON_SUMMON fires on any Normal or Special Summon; it needs a gate 'Special Summoned by the effect of a Gladiator Beast' (summon-source condition).
  - Dropped: Effect-menu destroy of an opponent's Spell/Trap (not printed); Battle-phase tag-out (shared with Alexander, Attorix and Augustus)
  - Why: The tag-in destroy is expressible with ON_SUMMON and DESTROY and is the printed design; the tag-out is already covered by the shared Gladiator Beast engine.
  - Notes: Research: in-game the tag-in destroy only hits the opponent's row and auto-picks the first card; this suggestion uses pick true on both sides. The printed tag-out is unreachable while the opponent has a Spell/Trap because the destroy ignition wins.

### 963 — Gladiator Beast Claudius

`GLADIATOR_BEAST_CLAUDIUS` · Fusion Monster · **Already one effect**

- **Summon procedure:** 5 Gladiator Beast monsters must be Special Summoned from the Extra Deck by shuffling the above cards from field and/or GY into the Deck/Extra Deck. NOT implemented: no recipe in src_custom/fusion_recipes.c and no card-specific code was found.
- **In-game now (1):**
  1. [Effect menu] Effect menu: Special Summon the first Gladiator Beast in your Deck that is not blocked by Duel_CardCannotBeSpecialSummoned. Only the 'Yours' half of the printed effect exists. — *CanActivate: CanUseMonsterEffect (usage NONE, so no once-per-turn gate), Kristya lock not active, an empty monster zone, and a Gladiator Beast in the Deck.*
- **Differs from print:**
  - The summon procedure (5 Gladiator Beast monsters shuffled from field/GY, Special Summon from Extra Deck) is not implemented. The Fusion recipe table (gFusionRecipes) has no entry for this card.
  - 'Next Battle Phase twice' after a summon this way is not implemented. No extra-battle-phase logic was found.
  - The Opponent's branch (Special Summon a Level 11 or lower Gladiator Beast from the Extra Deck, ignoring its conditions, in response to an opponent monster effect) is not implemented. The trigger is a menu ignition, not a response to opponent activation, and the 'except during the Damage Step' rule is not handled.
  - Once per turn is not enforced (usage NONE).
- **Suggestion:** Yours half: once per turn, Special Summon 1 Gladiator Beast from your Deck (works in-game today as a menu ignition).
  - New text: “Once per turn: Special Summon 1 Gladiator Beast from your Deck.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=DECK, count=1, pick=True, {name_contains=Gladiator Beast, exclude_self})` — v1
  - Dropped: Summon procedure: 5 Gladiator Beast monsters shuffled from field/GY into the Deck/Extra Deck (not implemented; complicated); Next Battle Phase twice after a summon this way (no extra-battle logic); Opponent half: when the opponent activates a monster effect, Special Summon a Level 11 or lower Gladiator Beast from the Extra Deck, ignoring its conditions (needs an EXTRA_DECK source and monster-effect activation trigger)
  - Spin-off: The opponent-response half (Level 11 or lower Gladiator Beast from the Extra Deck, in response to an opponent's monster effect) fits a future Gladiator Beast with an Extra Deck summon source.
  - Why: The tag-in works in-game today and maps to IGNITION plus SPECIAL_SUMMON from DECK; the response half needs an Extra Deck source that v1 lacks.
  - Notes: The trigger changes from 'opponent activates a monster effect' to a Monster IGNITION, so the printed timing is lost. Rule 3: the 5-monster shuffle procedure is complicated; consider replacing it with a plain Extra Deck recipe (for example 3 Gladiator Beasts) so it can use the existing recipe table.

### 964 — Lightsworn Aegis

`LIGHTSWORN_AEGIS` · Normal Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - NOT WIRED. src_custom/trap_effect_hooks.c:527-528 is only a TODO comment. EffectLIGHTSWORN_AEGIS (src_custom/trap_effects/lightsworn_aegis.c:35-62) has no caller anywhere in src or src_custom, and the card's trapEffect is 0 (TRAP_NONE, checked at trap_effect_hooks.c:74-75). No dispatch path was found, so expect no in-game effect. The symbol is still linked into ygodm8.map.
  - Even if wired, the code does not negate. It sets zone->effectExhausted on each target (lightsworn_aegis.c:54), which only blocks EFFECT_USAGE_ONCE cards, so opponent effects keep working.
  - Target scope (opponent face-up monsters and back-row, up to the Lightsworn count on the trap controller's monster row, lightsworn_aegis.c:19-33) matches the printed side, but it is unused.
  - The Deck-to-GY Set trigger is not implemented.
  - …and 1 more (see research data).
- **Suggestion:** Simplified counter: when the opponent activates a Spell or Trap Card, negate it and destroy it.
  - New text: “When your opponent activates a Spell or Trap Card: Negate it and destroy it.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — v1
  - Dropped: Negate the effects of up to N face-up opponent cards until the End Phase (multi-target; duration not expressible); Deck-to-GY Set trigger (no Deck-to-GY trigger in v1)
  - Why: Lightsworn's trap identity is a negation, and ON_OPP_ACTIVATE with NEGATE is the only negation in v1, so this is the closest expressible version of the printed text.
  - Notes: The unconditional counter is much stronger than the printed negate-effects text (no Lightsworn-count gate, no once-per-turn). Consider adding a gate such as 'you control a Lightsworn monster', which needs a new condition. Card kind Normal Trap is from research (medium confidence).

### 965 — Lightsworn Barrier

`LIGHTSWORN_BARRIER` · Continuous Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The attack hook is dead. The only call is code_8043EF4_hooks.c:1878-1879, which passes NULL as the defender. LightswornBarrier_OnAttackDeclare returns when defender == NULL (src_custom/trap_effects/lightsworn_barrier.c:29-30), so the mill never runs.
  - The activation path TryActivateLIGHTSWORN_BARRIEROnOpponentTurnStart (lightsworn_barrier.c:18-21) has no caller. trap_effect_hooks.c:529-530 is a TODO, and no EffectLIGHTSWORN_BARRIER function exists.
  - If it were reached, the hook would mill 2 from the defender's controller's Deck and call LockMonsterCardsInRow(ACTIVE_DUELIST_MONSTER_ROW) (lightsworn_barrier.c:45-47). That locks the attacking side's monsters. It does not negate the attack.
  - Attack negation as printed is not implemented.
- **Suggestion:** When a Lightsworn monster you control is targeted for an attack: send the top 2 cards of your Deck to the GY, then negate the attack.
  - New text: “When a Lightsworn monster you control is targeted for an attack: Send the top 2 cards of your Deck to the GY; negate the attack.”
  - Skeleton: **NOT_IN_V1:ON_ATTACK_TARGETS_LIGHTSWORN** → `MILL(who=SELF, count=2)` → `MISSING:NEGATE_ATTACK(target=ATTACKING monster)` — missing: Attack-declared trigger (ON_OPP_ACTIVATE covers only Spell/Trap activations); NEGATE_ATTACK action; target filter 'Lightsworn monster you control' on the attacked monster.
  - Why: Attack negation is the printed signature and is not expressible yet, so it is flagged rather than swapped for a different effect.
  - Notes: Research: the attack hook is dead code (it receives a NULL defender), and the activation path has no caller. Fallback if attack negation is out of scope: ON_OPP_ACTIVATE + NEGATE, which is a different card design.

### 966 — Lightsworn Dragonling

`LIGHTSWORN_DRAGONLING` · Effect Monster · **Split (4 → 1)**

- **In-game now (4):**
  1. [Other] From hand (selecting the card in hand), Special Summon this card if a Lightsworn monster is in your GY. No once-per-turn limit in code, matching the printed text. — *Hand card must be this card; any Lightsworn in your GY; Kristya lock not active; an empty monster zone.*
  2. [On summon] When this card is Special Summoned (Special Summon modes only, not Normal Summon), the first Lightsworn card in the Deck other than this card is sent to the GY automatically (Deck order, no player choice). *(once per turn)* — *Shared once-per-turn bucket (EffectOpt key LIGHTSWORN_DRAGONLING). Any Dragonling effect already used this turn blocks it.*
  3. [When destroyed] When this card is destroyed (Duel_DestroyZone) or destroyed in battle, add 1 LIGHT Dragon with exactly 3000 ATK / 2600 DEF from the Deck to hand. If none is in the Deck, Blue-Eyes White Dragon is added if present (its real stats are 3000/2500). *(once per turn)* — *Shared once-per-turn bucket (EffectOpt). Requires an empty hand slot.*
  4. [Effect menu] Effect menu (not in the printed text): send the first other Lightsworn card from your Deck to the GY. *(once per turn)* — *Intended: EffectOpt not used, a Lightsworn in the Deck. In practice the menu path does not check EffectOpt (see not_implemented_or_differs).*
- **Differs from print:**
  - The Effect-menu gate does not check the card's own CanActivate. CanActivateLIGHTSWORN_DRAGONLING (lightsworn_dragonling.c:261-283) is not in the CanActivateMonsterEffect chain (src_custom/monster_effect_hooks.c:1023-1466), so the menu offers the ignition through the default TRUE at monster_effect_hooks.c:1464-1466.
  - ActivateLIGHTSWORN_DRAGONLINGEffect (lightsworn_dragonling.c:285-308) does not check EffectOpt_IsUsed, and the usage table is NONE, so the once-per-turn gate is not enforced for effect 4. Each use marks the bucket, which then blocks effects 2 and 3 for the rest of the turn.
  - Effects 2 and 3 share one once-per-turn bucket. The printed text limits each effect separately.
  - Effect 2 picks the first Lightsworn in Deck order with no player choice (printed: you choose).
  - …and 3 more (see research data).
- **Suggestion:** When this card is destroyed and sent to the GY: add 1 LIGHT Dragon with 3000 ATK / 2600 DEF from your Deck to your hand.
  - New text: “When this card is destroyed and sent to the GY: Add 1 LIGHT Dragon with 3000 ATK / 2600 DEF from your Deck to your hand.”
  - Skeleton: **ON_DESTROYED** → `SEARCH(count=1, {card_kind=MONSTER, type=DRAGON, attribute=LIGHT, atk_min=3000, atk_max=3000})` — v1
  - Dropped: Hand Special Summon when a Lightsworn monster is in your GY (no from-hand trigger in v1); Special Summon trigger: send 1 Lightsworn card from the Deck to the GY; Effect-menu send ignition (not printed)
  - Spin-off: Hand Special Summon when a Lightsworn monster is in your GY fits a future Lightsworn monster once v1 has a from-hand trigger.
  - Why: The Dragon search is expressible with ON_DESTROYED and SEARCH and already works in-game; the hand Special Summon needs a hand trigger that v1 lacks.
  - Notes: ON_DESTROYED covers destruction only, so 'sent to the GY' by other means is approximated. DEF 2600 is not a filter field. Judgment Dragon (JUDGMENT_DRAGON in tools/card_data_manifest.json, 3000/2600 LIGHT Dragon) is the card this search is meant to find. The in-game Blue-Eyes White Dragon fallback is dropped.

### 967 — Lightsworn Judgment

`LIGHTSWORN_JUDGEMENT` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - NOT WIRED. src_custom/trap_effect_hooks.c:531-532 is only a TODO comment, and trapEffect is 0. EffectLIGHTSWORN_JUDGEMENT (src_custom/trap_effects/lightsworn_judgement.c:30-44) has no caller, so no in-game effect was found.
  - The intended activation (if wired) places the card on top of the INACTIVE duelist's Deck via PlaceCardOnDeckTop (lightsworn_judgement.c:17-28, 38-41) and clears the trap zone. It does not go to the GY.
  - The Judgment Dragon search (on Deck-to-GY by a Lightsworn effect) is not implemented. No search logic was found.
- **Suggestion:** Simplified: when this card is activated, add 1 Judgment Dragon from your Deck to your hand.
  - New text: “When this card is activated: Add 1 Judgment Dragon from your Deck to your hand.”
  - Skeleton: **ACTIVATE** → `SEARCH(count=1, {card_id=JUDGMENT_DRAGON})` — v1
  - Dropped: Place this card on top of the Deck (printed; in-game the routine is not wired and would target the wrong Deck); Search only when sent from the Deck to the GY by a Lightsworn effect (no Deck-to-GY trigger in v1)
  - Why: A Trap that searches its archetype's Dragon is expressible with ACTIVATE and SEARCH; the Lightsworn-sent-from-Deck condition is not.
  - Notes: Card kind is unconfirmed in research ('Trap, subtype unknown'). The search is unconditional, so it is stronger than the printed condition. Judgment Dragon is a Main Deck monster (Special Summon from hand, 3000/2600), so the search has a target.

### 968 — Lightsworn Sabre

`LIGHTSWORN_SABRE` · Equip Spell · **Already one effect**

- **In-game now (1):**
  1. [Activate] Equip to 1 of your Lightsworn monsters on the field (player picks with the cursor; AI takes the first valid zone). The equipped monster gets about +700 ATK: +1 permanent stage (about +500 by repo convention) plus a flat +200 applied in the card-info read. — *Target must be a Lightsworn monster on the active duelist's monster row and pass Duel_SpellMayTargetMonsterZone. Activation needs at least one valid target.*
- **Differs from print:**
  - The Deck-to-GY trigger (target 1 Lightsworn monster and re-equip this card) is not implemented. No code handles this card's GY-from-Deck event.
  - The ATK split (one stage plus 200 flat) is an approximation. The stage-to-ATK value (about 500) comes from repo comments and was not verified in ROM.
- **Suggestion:** Equip to a Lightsworn monster you control: the equipped monster gains 1 stage (500 ATK; printed 700).
  - New text: “Equip only to a Lightsworn monster. The equipped monster gains +500 ATK (1 stage).”
  - Skeleton: **ACTIVATE** → `MISSING:EQUIP(count=1, pick=True, {name_contains=Lightsworn, card_kind=MONSTER})` → `STAGE(who=SELF, stages=1, target=MISSING:EQUIPPED_MONSTER)` — missing: Equip spells: no equip action, and STAGE has no 'equipped monster' target.
  - Dropped: Deck-to-GY trigger: target 1 Lightsworn monster you control and re-equip this card to it (not wired in-game)
  - Why: The equip boost is the card's working effect; the re-equip rider is weaker and not wired.
  - Notes: Rounding: 700 ATK is 1.4 stages, rounded to 1 stage (500), which is 200 ATK short of printed. A flat +200 is not in v1. If equip is cut, the nearest expressible version is a PERMANENT Spell giving all your Lightsworn monsters 1 stage, which changes the card's identity.

### 969 — Lightsworn Sanctuary

`LIGHTSWORN_SANCTUARY` · Continuous Spell · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Re-select this face-up card on the field to: send 1 Lightsworn monster from your hand to the GY, then add 1 other Lightsworn from your GY to hand (player picks from a menu when there are several; AI takes the first). *(once per turn)* — *Face-up, not used this turn (zone->effectUsedThisTurn), a Lightsworn in hand, and at least 1 other Lightsworn already in the GY before the send. The once-per-turn flag is set only when the add succeeds.*
- **Differs from print:**
  - Shine Counters are not implemented. Nothing places a counter when cards go from Deck to GY, and no code tracks counters on this card (no Shine references anywhere in src, src_custom, or include).
  - The destroy-protection replacement (remove 2 Shine Counters per Lightsworn card instead of destroying it) is not implemented.
- **Suggestion:** Once per turn: send 1 Lightsworn monster from your hand to the GY, then add 1 other Lightsworn monster from your GY to your hand.
  - New text: “Once per turn: Send 1 Lightsworn monster from your hand to the GY; add 1 other Lightsworn monster from your GY to your hand.”
  - Skeleton: **NOT_IN_V1:FIELD_IGNITION_SPELL** → `MISSING:SEND_FROM_HAND_TO_GY(who=SELF, count=1, pick=True, {name_contains=Lightsworn, card_kind=MONSTER})` → `ADD_FROM_GY(count=1, pick=True, {name_contains=Lightsworn, card_kind=MONSTER})` — missing: Field activation for Spell Cards (IGNITION is monster-only); a picked hand-to-GY send (DISCARD is random only); exclusion of the card just sent from the ADD_FROM_GY pick.
  - Dropped: Shine Counter placement when cards go from the Deck to the GY (counters not in v1); Destroy replacement: remove 2 Shine Counters per card instead of destroying a Lightsworn card (counters)
  - Why: The recursion is the card's only working effect and the archetype's signature; the counter mechanics are not in v1 and are not suggested as spin-offs.
  - Notes: Research: the once-per-turn gate works in-game via effectUsedThisTurn. If the hand cost is cut, the cost-free version (ADD_FROM_GY only, once per turn) is one expressible step once the field activation exists, but it is much stronger.

### 970 — Neo-Spacian Air Hummingbird

`NEO_SPACIAN_AIR_HUMMINGBIRD` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Gain 500 LP for each card in the opponent's hand (counted at activation). No cost. — *No cost. CanActivate (requires >=1 opponent hand card) is not consulted by CanActivateMonsterEffect; with 0 opponent cards the gain is 0 and nothing happens except the effect text.*
- **Differs from print:**
  - Printed 'Once per turn' is not enforced: gCardEffectUsage_Hook is EFFECT_USAGE_NONE for id 970 (src_custom/generated/card_data_hooks.c:2000), so MarkMonsterEffectUsed() (monster_effect_usage.c:33) is a no-op and the file has no effectUsedThisTurn/EffectOpt guard.
  - CanActivateNEO_SPACIAN_AIR_HUMMINGBIRD has no branch in CanActivateMonsterEffect (monster_effect_hooks.c:1023-1475).
  - Reachability (unverified in game): the player's face-up Effect command (MonsterActionMenu__Replacement case 4, monster_effect_hooks.c:2188-2388) only admits face-up ids listed at monster_effect_hooks.c:2201-2330, and this id is not listed. The only caller reaching ActivateMonsterEffect for it that I found is the AI (src/duel/ai.c:5700-5703).
- **Suggestion:** Once per turn: gain 500 LP for each card in your opponent's hand.
  - New text: “Once per turn: You gain 500 LP for each card in your opponent's hand.”
  - Skeleton: **IGNITION** → `MISSING:CHANGE_LP_PER_COUNT(who=SELF, per_count=500, count_who=OPP, count_zone=HAND)` — missing: CHANGE_LP per matching card (v1 CHANGE_LP takes a fixed amount only).
  - Why: The only effect; IGNITION gives the printed once-per-turn limit that the current code does not enforce.
  - Notes: Research: the once-per-turn limit is not enforced today (usage NONE), and the menu path may not reach this card (not on the face-up Effect whitelist), so it may be AI-only in practice.

### 971 — Neo-Spacian Aqua Dolphin

`NEO_SPACIAN_AQUA_DOLPHIN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Discard 1 card, then pick 1 monster from the opponent's hand (you pick on your turn; the AI takes the first monster in hand order). If your highest current ATK (own monster row, any position, final ATK incl. buffs) is >= that card's base ATK, it is destroyed from the opponent's hand and the opponent takes 500; otherwise you take 500. — *Cost: discard 1 card from your hand (discard is paid before the monster check). Intended gate of >=1 opponent monster in hand is in CanActivate (neo_spacian_aqua_dolphin.c:68-86), which is not consulted.*
- **Differs from print:**
  - Printed 'Once per turn' is not enforced: usage table EFFECT_USAGE_NONE for id 971 (src_custom/generated/card_data_hooks.c:2001); MarkMonsterEffectUsed() at line 131 does nothing.
  - If the opponent has no monster in hand, the discard is already paid and the effect ends with no damage (neo_spacian_aqua_dolphin.c:109-111), because the body does not re-check before the discard.
  - On the AI's activation the chosen card is the first monster in hand index order, not the highest-ATK monster (neo_spacian_aqua_dolphin.c:60-65).
  - Reachability (unverified in game): not in the face-up Effect whitelist (monster_effect_hooks.c:2201-2330); see Air Hummingbird note.
- **Suggestion:** Once per turn: discard 1 card, choose 1 monster in your opponent's hand, and destroy it if your highest ATK is at least its ATK (opponent takes 500); otherwise you take 500.
  - New text: “Once per turn: Discard 1 card. Pick 1 monster in opp's hand. If your highest ATK >= its ATK, destroy it (they take 500); else you take 500.”
  - Skeleton: **IGNITION** → `MISSING:COST_DISCARD(who=SELF, count=1, pick=True)` → `MISSING:DESTROY_FROM_OPP_HAND(who=OPP, zone=HAND, count=1, pick=True, condition=own highest ATK >= its ATK, {card_kind=MONSTER})` → `CHANGE_LP(who=OPP, amount=-500, condition=destroyed)` → `CHANGE_LP(who=SELF, amount=-500, condition=not destroyed)` — missing: Discard as a cost (v1 DISCARD is random only); DESTROY from the opponent's hand (DESTROY zones exclude HAND); ATK comparison against own highest ATK; the if/else branch.
  - Why: The only effect, and it is the card's identity (hand disruption with an ATK check).
  - Notes: Research: the discard is paid before the monster check, so an empty opponent hand wastes it. Once per turn is not enforced today (usage NONE); IGNITION fixes that. Simplification option: drop the discard cost, since costs are not in v1.

### 972 — Neo-Spacian Flare Scarab

`NEO_SPACIAN_FLARE_SCARAB` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (stats)] ATK = 500 + 400 for each non-monster card in the opponent's Spell/Trap row (face-down cards count). DEF stays 500. Only while on the field; flat stage bonuses (equip/Hourglass) are added on top.
- **Differs from print:**
  - No significant difference found. Counting is by occupied zone in the opponent's backrow; face-down cards are counted, matching the printed text.
  - ATK is clamped to 0xFFFE by Duel_ClampStat (duel_helpers.c:1287).
- **Suggestion:** Gains ATK for each Spell or Trap Card your opponent controls (printed 400 each; 1 stage = 500 each).
  - New text: “This card gains 1 stage (+500 ATK) for each Spell or Trap Card your opponent controls.”
  - Skeleton: **PERMANENT** → `STAGE_PER_COUNT(who=SELF, target=THIS card, stages_per_count=1, count_who=OPP, count_zone=MISSING:SPELL_TRAP (v1 has FIELD, HAND, GRAVEYARD))` — missing: count_zone SPELL_TRAP. FIELD would also count monsters, so it is not a substitute.
  - Why: The ATK aura is the whole effect and becomes one STAGE_PER_COUNT step once the Spell/Trap zone count exists.
  - Notes: Rounding: 400 ATK per card is rounded up to 1 stage (500), so each card is worth 100 ATK more than printed. Research base ATK is 500 with DEF fixed at 500. Face-down cards count, as printed.

### 973 — Neo-Spacian Glow Moss

`NEO_SPACIAN_GLOW_MOSS` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Damage calculation] When this card attacks or is attacked, the opponent of its controller draws 1 card (shown). Monster: the turn player's remaining monsters are locked from attacking (approximates ending the Battle Phase). Spell: this card gains a direct-attack option. Trap: this card is set to Defense Position (flipped face-up first if face-down). — *No cost. Fires on battle action ids 1, 2, 4, 5, 6 (IsMossBattleAction, neo_spacian_glow_moss.c:35-38), hooked from battle_damage_hooks.c:620; skipped when effect text is hidden.*
- **Differs from print:**
  - 'End the Battle Phase' is approximated by LockMonsterCardsInRow(ACTIVE_DUELIST_MONSTER_ROW) (neo_spacian_glow_moss.c:95-97): the turn player's monsters cannot attack; the Battle Phase itself is not ended.
  - Trap branch also flips the card face-up if it was face-down (neo_spacian_glow_moss.c:85-91); the printed text does not say this.
  - Spell branch sets a flag (zone->unkTwo) that enables a direct-attack option (code_8043EF4_hooks.c:1816, ai_attack_hooks.c:222); the flag's duration was not traced.
  - No once-per-turn limit exists; it triggers on every battle involvement.
- **Suggestion:** When this card attacks or is attacked: the opponent draws 1 card and reveals it, and the card's type sets the result (Monster: end the Battle Phase; Spell: direct attack; Trap: Defense Position).
  - New text: “If this card attacks or is attacked: Opponent draws 1 and reveals it. Monster: End the Battle Phase. Spell: Direct attack. Trap: Defense Position.”
  - Skeleton: **NOT_IN_V1:ON_BATTLE_INVOLVED** → `DRAW(who=OPP, count=1)` → `MISSING:BRANCH_ON_DRAWN_TYPE(monster=END_BATTLE_PHASE, spell=ALLOW_DIRECT_ATTACK, trap=SET_DEFENSE_POSITION)` — missing: Battle-involvement trigger (attacks or is attacked); branch on the revealed card type; 'End the Battle Phase' action; direct-attack option; set to Defense Position.
  - Why: One trigger with three type-based outcomes counts as one effect; the branch is the card's identity.
  - Notes: Research: 'End the Battle Phase' is approximated by locking the turn player's monsters from attacking. The Trap branch also flips the card face-up. No once-per-turn limit. If the branch is too costly, the designer could keep only the Monster outcome.

### 974 — Ancient Gear

`ANCIENT_GEAR` · Effect Monster · **No effect (stat card)**

- **Summon procedure:** Special Summon from hand in face-up Attack Position if you control an Ancient Gear monster (name contains 'Ancient Gear', own monster row, needs a free monster zone, blocked by Archlord Kristya lock). Hand-menu hook: code_8043EF4_hooks.c:650-652.
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - No field effect: CanActivateANCIENT_GEAR returns FALSE and ActivateANCIENT_GEAREffect only shows the effect text (src_custom/activated_effects/ancient_gear.c:33-45).
  - Hand summon implemented in src_custom/activated_effects/ancient_gear.c:47-79 (CanSpecialSummonAncientGearFromHand / TrySpecialSummonAncientGearFromHand, Duel_DefaultSpecialSummonOpts mode DUEL_SUMMON_SPECIAL_FACE_UP_ATK).
- **Suggestion:** None. The only printed ability is the hand Special Summon, which is a summon procedure and is kept as-is.
  - New text: “No effect. Summon procedure only: may be Special Summoned from your hand if you control an Ancient Gear monster.”
  - Skeleton: — — v1
  - Why: A plain Ancient Gear beatstick whose only ability is a summon procedure, so no effect slot is needed.
  - Notes: Procedure is implemented in src_custom/activated_effects/ancient_gear.c (hand summon when you control an Ancient Gear monster, free monster zone, not blocked by Kristya). Verdict NO_EFFECT is on the rule that procedures are not effects; if the designer wants a counted effect, it would be ADD_EFFECT.

### 975 — Ancient Gear Advance

`ANCIENT_GEAR_ADVANCE` · Continuous Spell · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Placed face-up as a Continuous Spell, then search: add 1 Ancient Gear Spell/Trap (not Advance) from the Deck to hand. On your turn a menu lets you pick; the AI takes the first match in deck order. — *No cost. If the hand is full no card is added.*
  2. [Effect menu] Tribute 1 monster you control (you pick on your turn; AI tributes its lowest-ATK monster), then draw 1 card. For the rest of the turn: the next Normal Summon of Ancient Gear Golem (or a Level 5+ monster whose name contains 'Ancient Gear Golem') needs no Tribute (consumed by the first such summon), and you cannot Set cards this turn. *(once per turn)* — *Cost: Tribute 1 monster you control (sent to GY). Needs a monster on your field. Gated by zone->effectUsedThisTurn and face-up state.*
- **Differs from print:**
  - 'You can only activate 1 Ancient Gear Advance per turn' is not enforced in EffectANCIENT_GEAR_ADVANCE or ANCIENT_GEAR_ADVANCE_ResolveBody (ancient_gear_advance.c:350-370).
  - The tribute-free Normal Summon is consumed by the first qualifying summon (ancient_gear_advance.c:88-95); the printed text says the effect applies for the rest of the turn.
  - 'Level 5 or higher monsters that mention it' is approximated as level >= 5 AND name contains 'Ancient Gear Golem' (ancient_gear_advance.c:56-69). Ancient Gear Golem itself is always allowed.
  - Once-per-turn for the ignition uses zone->effectUsedThisTurn; its per-turn reset was not traced.
- **Suggestion:** When activated: add 1 Ancient Gear Spell or Trap Card (not Advance) from your Deck to your hand.
  - New text: “When this card is activated: Add 1 Ancient Gear Spell or Trap Card from your Deck to your hand, except Ancient Gear Advance.”
  - Skeleton: **ACTIVATE** → `SEARCH(count=1, pick=True, {name_contains=Ancient Gear, card_kind=MISSING:SPELL_OR_TRAP, exclude_name=MISSING:Ancient Gear Advance})` — missing: Card-kind OR filter (Spell or Trap); exclude-by-name for Advance itself (filter 'Ancient Gear' also matches Advance's own name).
  - Dropped: Once per turn: Tribute 1 monster and draw 1; the next Ancient Gear Golem Normal Summon needs no Tribute this turn (Tribute cost not in v1)
  - Spin-off: Tribute 1 monster to draw 1 and waive the Tribute for the next Ancient Gear Golem this turn; fits a future Ancient Gear card that takes a from-field Tribute cost.
  - Why: The search is the activation effect and maps to ACTIVATE plus SEARCH; the Tribute-draw needs a Tribute cost that v1 lacks.
  - Notes: Research: the one-Advance-per-turn limit is not enforced in-game. Advance is on the field when it activates, so the name match only matters if a second copy is in the Deck.

### 976 — Ancient Gear Beast

`ANCIENT_GEAR_BEAST` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Cannot be Special Summoned (printed). NOT enforced: no summon-restriction code references ANCIENT_GEAR_BEAST.
- **In-game now (2):**
  1. [Continuous (rule)] While this card attacks, the opponent gets no Trap activation window for that attack (the trap-response check is skipped). No Spell activation block is implemented.
  2. [Battle destruction] When this card destroys an opponent's monster by battle (monster vs monster), that monster's next Graveyard-zone effect trigger is negated, one time. The record is a single global slot. — *Battle action ids 1, 2, 5; the destroyed card must be on the opponent's side of the GY (FLAG_GRAVEYARD_OPPONENT).*
- **Differs from print:**
  - 'Cannot be Special Summoned' is not enforced anywhere (ANCIENT_GEAR_BEAST appears only in the attack lock, the negation hook, and the dispatch table).
  - Attack lock only skips the trap-response window; the printed 'no Spell/Trap until end of Damage Step' is not implemented for Spells.
  - Negation is one-shot and single-slot (permanent_effect_hooks.c:1165-1166), blocking only the matching card's next trigger when the turnRow is 6 or 7 (presumed GY rows, not verified). It does not negate the monster's effects in general.
  - No field effect: CanActivateANCIENT_GEAR_BEAST returns FALSE (activated_effects/ancient_gear_beast.c:7-20).
- **Suggestion:** While this card attacks, your opponent cannot activate Spell or Trap Cards until the end of the Damage Step.
  - New text: “While this card attacks, your opponent cannot activate Spell or Trap Cards until the end of the Damage Step.”
  - Skeleton: **RULE** flags: `MISSING:OPP_NO_SPELL_TRAP_WHILE_ATTACKING` — missing: New RULE flag: v1 has no 'opponent cannot activate Spell/Trap while this card attacks' flag. The end-of-Damage-Step timing is phase-limited.
  - Dropped: Negate the effects of an opponent's monster destroyed by battle with this card (including in the GY): needs a 'this card destroys a monster by battle' trigger, which is not in v1
  - Spin-off: Negate a monster's effects after this card destroys it by battle; fits a future Ancient Gear card once v2 has a destroys-by-battle trigger.
  - Why: The attack lock is the card's live rule and maps to a RULE flag; the battle-destroy negation needs a trigger v1 lacks.
  - Notes: 'Cannot be Special Summoned' is printed but not enforced. It is a restriction, not an effect, so it has no slot here. Research: the in-game attack lock blocks only the Trap window, not Spells.

### 977 — Ancient Gear Cannon

`ANCIENT_GEAR_CANNON` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Effect menu] Send this card from the field to the GY (as the Tribute), inflict 500 damage to the opponent, then lock Trap activation for BOTH players for the rest of the turn (the lock is not phase-limited). — *Cost: this card is destroyed from the field. No other cost. Ignition gate is CanUseMonsterEffect (usage NONE, always TRUE).*
- **Differs from print:**
  - Trap lock has no Battle Phase check: AncientGearCannon_BlocksOppTrap() just returns the flag (ancient_gear_cannon.c:21-24), so traps are blocked for the rest of the turn, not only the Battle Phase.
  - Not printed: when this card attacks it also skips the attacker's trap-response window (card_passives/ancient_gear_attack_lock.c:17).
  - Reachability (unverified in game): not in the face-up Effect whitelist (monster_effect_hooks.c:2201-2330); see Air Hummingbird note.
- **Suggestion:** You can Tribute this card: inflict 500 damage to your opponent; if you do, neither player can activate Trap Cards this Battle Phase.
  - New text: “You can Tribute this card: Inflict 500 damage to your opponent. If you do, neither player can activate Trap Cards this Battle Phase.”
  - Skeleton: **IGNITION** → `MISSING:COST_TRIBUTE_SELF()` → `CHANGE_LP(who=OPP, amount=-500)` → `MISSING:LOCK_TRAPS_BOTH(duration=MISSING:BATTLE_PHASE)` — missing: Tribute-self as a cost (non-LP costs are not in v1); a trap lock for both players (no action in v1); a Battle-Phase-only duration.
  - Why: The only effect: 500 damage plus a trap lock is the printed design, and the card's IGNITION form already fits a monster on the field.
  - Notes: Research: in-game the trap lock lasts the whole turn, not just the Battle Phase, and an attack also skips the attacker's trap window (not printed). IGNITION's built-in once-per-turn limit is harmless because the card leaves the field.

### 978 — Ancient Gear Castle

`ANCIENT_GEAR_CASTLE` · Continuous Spell · **Split (4 → 1)**

- **In-game now (4):**
  1. [Activate] Placed face-up as a Continuous Spell with 0 counters (data-driven ACTIVATE_CONTINUOUS_ZONE a0=1, a1=0).
  2. [Continuous (stats)] Each Ancient Gear monster (name contains 'Ancient Gear') controlled by the same side as a face-up Castle gets +300 ATK. The boost only applies to the Castle controller's own monsters.
  3. [On summon] Each monster summon event on a side that controls a face-up Castle adds 1 counter to that Castle (max 255). Any summon event counts, including Special Summons.
  4. [Continuous (rule)] When an Ancient Gear monster needs Tributes (level 5+, after Geartown reduction), a face-up Castle whose counters >= the required number replaces ALL required Tributes (required becomes 0). On the Normal Summon the Castle is destroyed; counters are not spent. — *Required counts by level: <=4 none, 5-6 one, 7-8 two, 9+ three (tribute_hooks.c:41-50, ancient_gear_castle.c:83-88).*
  - Note: The on-summon counter and its scripted activation are registry rows. Before the registry fix in this branch they never ran; they run now.
- **Differs from print:**
  - The ATK boost is limited to the Castle controller's own monsters (ancient_gear_castle.c:44-48). The printed 'All Ancient Gear monsters' is ambiguous about the opponent.
  - Counters are placed on any summon event (Special Summons included, and Set not confirmed). The printed text says Normal Summon/Set only.
  - Substitution happens in the tribute-requirement function for both Normal and other summon modes; the Castle is destroyed only in the Normal Summon placement (code_8043EF4_hooks.c:471) and the AI hook (ai_tribute_hooks.c:170). A Set that uses the substitute would not destroy the Castle (not verified in game).
  - Set-side (Normal Set) summon event emission was not confirmed; the count for Set is therefore uncertain.
- **Suggestion:** While this card is face-up, all Ancient Gear monsters you control gain 1 stage (500 ATK; printed 300).
  - New text: “While this card is face-up, all Ancient Gear monsters you control gain 1 stage (+500 ATK).”
  - Skeleton: **PERMANENT** → `STAGE(who=SELF, stages=1, target=ALL, {card_kind=MONSTER, name_contains=Ancient Gear, face_up_only})` — v1
  - Dropped: Place 1 counter each time a monster is Normal Summoned or Set; Tribute substitution: Tribute this card instead of the Tributes for an Ancient Gear Level 5+ monster when counters are enough (the Castle is destroyed)
  - Spin-off: Tribute substitution by counters fits a future Ancient Gear card that has a counter mechanic (counters are not in v1).
  - Why: The ATK aura is a PERMANENT STAGE step that v1 can express today; the counters and tribute replacement need features v1 lacks.
  - Notes: Rounding: 300 ATK becomes 1 stage (500), 200 ATK over printed. Research: the in-game aura buffs only the Castle controller's monsters, which matches 'you control'; the printed 'All' is ambiguous. card_kind MONSTER keeps the Castle (a Spell) out of its own filter.

### 979 — Cyber Dragon Infinity

`CYBER_DRAGON_INFINITY` · Xyz Monster · **Split (2 → 1)**

- **Summon procedure:** Xyz Summon with 3 Level 6 LIGHT Machine monsters (printed). NOT wired: manifest has no xyz_materials for this card (generated gCardXyzMaterialCount_Hook[0x3D3]=0, card_data_hooks.c:4031), so the generic Xyz candidate builder skips it (xyz_duel.c:262-268). The Cyber Dragon Nova material-transfer alt summon has no code.
- **In-game now (2):**
  1. [Continuous (stats)] ATK = 2100 + 200 per material, where materials = this card's tempStage counter (+1 per absorbed monster, max 127). Generic stage code also adds +500 per tempStage point, so the observed gain is likely about +700 per material (verify in game). tempStage resets at every turn start, so materials do not persist.
  2. [Effect menu] Once per turn: pick 1 face-up-or-not Attack Position monster on either field (not this card, not God cards; player picks, AI picks first) and remove it from the field (ClearZone, no GY). This card gains 1 material (tempStage +1). *(once per turn)* — *No cost. Gate: EffectOpt_IsUsed/EffectOpt_MarkUsed for id 979 (cyber_dragon_infinity.c:133, 149, 70); needs a valid target.*
- **Differs from print:**
  - Quick-effect negate (detach 1 material, negate the activation, destroy the source) is not implemented: no code for it in src_custom.
  - Cyber Dragon Nova alt Xyz Summon with material transfer is not implemented.
  - The 'face-up Attack Position' target check is ineffective: IsFaceUpAtkMonster returns TRUE for both face-up and face-down monsters that are not in Defense Position (cyber_dragon_infinity.c:33-37). Face-down ATK-position monsters qualify.
  - Materials are not persistent Xyz materials: they live in tempStage, which ResetTempStagesForAllCards clears at each turn start (src/duel/turn_effect.c:369 via TryActivatingTurnEffects), so the ATK bonus is lost each turn.
  - …and 1 more (see research data).
- **Suggestion:** Quick effect, once per turn: when a card or effect is activated, negate it and destroy that card.
  - New text: “Once per turn, when a card or effect is activated: Negate it and destroy it.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — missing: Detach 1 Xyz material as a cost (materials are not persistent; tempStage resets each turn). ON_OPP_ACTIVATE covers only the opponent's Spell/Trap activations, not any player's card or monster effect. Xyz summon procedure not wired (manifest has no xyz_materials for this card).
  - Dropped: ATK aura: 2100 plus 200 per material; Once per turn: target 1 Attack Position monster and remove it from the field as a material (absorb); Cyber Dragon Nova alternate Xyz Summon by material transfer (kept only as a procedure note)
  - Spin-off: The once-per-turn field absorb (remove 1 Attack Position monster and gain 1 material) could fit Cyber Dragon Nova if it needs an effect; not checked in this batch.
  - Why: The quick negate-and-destroy is the named Quick Effect and the nearest v1 pattern is ON_OPP_ACTIVATE with NEGATE, though the material cost is lost.
  - Notes: The designer should decide whether the free counter (once per turn, no cost) is acceptable or whether a non-LP cost replaces the material. Research flags the ATK double count and the tempStage reset as unverified. The Xyz procedure is kept as a procedure.

### 980 — Evolzar Dolkka

`EVOLZAR_DOLKKA` · Xyz Monster · **Needs an effect (none works today)**

- **Summon procedure:** Xyz Summon with 2 Level 4 Dinosaur-Type monsters (printed). No xyz_materials in the manifest; generated count is 0 (card_data_hooks.c:4032), so the generic Xyz builder skips it (xyz_duel.c:262-268).
- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The quick-effect negate-and-destroy is not implemented: CanActivateEVOLZAR_DOLKKA always returns FALSE and ActivateEVOLZAR_DOLKKAEffect only shows the effect text (src_custom/activated_effects/evolzar_dolkka.c:7-20).
  - No chain or Xyz-material hook for this card exists in src_custom (case-insensitive grep finds only the stub, its dispatch at monster_effect_hooks.c:3361-3363, and the prototypes).
- **Suggestion:** Simplified quick effect: when a monster effect is activated, negate it and destroy that monster.
  - New text: “When a monster effect is activated: Negate it, and if you do, destroy that monster.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — missing: ON_OPP_ACTIVATE covers the opponent's Spell/Trap activations only; this needs monster-effect activations from either player. The detach-material cost is not expressible.
  - Dropped: Detach 1 Xyz material as the cost (materials are not representable in v1)
  - Why: The quick negate-and-destroy is the printed effect; the simplified version keeps it and drops the material cost.
  - Notes: The Xyz procedure (2 Level 4 Dinosaur-Type monsters) is printed and kept as a procedure, but it is not wired: the manifest has no xyz_materials (generated count 0). The stub activated_effects/evolzar_dolkka.c has no logic.

### 981 — Honest

`HONEST` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [Effect menu] Return this face-up monster from the field to its owner's hand (no cost). — *Requires the card to be face-up and at least one free hand zone (honest.c:84-104). CanUseMonsterEffect is always TRUE (usage NONE). No Main Phase check found in code.*
  2. [Other] From hand (a hand-menu action, not a Damage Step window): if you control a LIGHT monster and the opponent controls a monster, send this card from hand to GY. The first LIGHT monster in your monster row (column order) gets +500 ATK per 500 (rounded up) of the strongest opposing monster's ATK; the boost is stored in tempStage and cleared at the next turn start. — *Cost: send this card from hand to GY. Needs >= 1 face-up or non-Defense LIGHT monster you control and >= 1 opposing monster with ATK > 0.*
- **Differs from print:**
  - Timing: printed is a Damage Step Quick Effect when a LIGHT monster battles; the code is a hand-menu action available at any hand-menu moment.
  - Target: the first LIGHT monster in your row (column order), not necessarily the one battling (honest.c:15-36).
  - Amount: stages = ceil(ATK / 500), each stage is +500 ATK (honest.c:65-82; card_hooks.c:329-345). E.g. opponent ATK 2400 gives +2500, not +2400.
  - Opponent ATK is the strongest opposing monster (final ATK, face-down Defense excluded), not the monster it is battling.
  - …and 2 more (see research data).
- **Suggestion:** Damage Step Quick Effect from hand: send this card to the GY; a LIGHT monster you control that battles gains ATK equal to the battling opponent monster's ATK this turn.
  - New text: “Quick Effect, Damage Step (from hand): Send this card to the GY; your battling LIGHT monster gains ATK equal to its opponent's this turn.”
  - Skeleton: **NOT_IN_V1:HAND_QUICK_DAMAGE_STEP** → `MISSING:COST_SEND_SELF_FROM_HAND_TO_GY()` → `STAGE(who=SELF, target=MISSING:BATTLING_MONSTER, stages=MISSING:CEIL(opponent_battling_ATK / 500), {attribute=LIGHT, card_kind=MONSTER})` — missing: Hand Quick Effect trigger in the Damage Step; hand-to-GY cost; STAGE with an amount derived from the opponent's ATK; target = the battling monster; the this-turn duration.
  - Dropped: Main Phase: return this face-up card from the field to hand (a bounce that does not fit the battle-based identity)
  - Why: The ATK copy from hand is the card's combat identity; the bounce is a separate reset and is dropped.
  - Notes: Research: in-game the boost goes to the first LIGHT monster in column order, not the battling monster, and uses ceil(ATK/500) stages (2400 ATK gives 2500 boost, not 2400). The Main Phase bounce is free and unchecked in-game.

### 982 — Junk Synchron

`JUNK_SYNCHRON` · Effect Monster · **Split (2 → 1)**

- **Summon procedure:** Tuner (Level 3) usable as Synchro material via the generic Synchro path (gCardIsTuner_Hook for id 0x3D6 = 1; synchro_duel.c:411-429 is a SelfCheck asserting this).
- **In-game now (2):**
  1. [On summon] When this card is Normal Summoned through a helper summon path (see differs), Special Summon the last (most recent) Level 1-2 monster in your GY in Defense Position with effects negated. No target choice: the code picks automatically. — *Needs a free monster zone, a non-special summon mode, and no Archlord Kristya lock. Level 1-2 only.*
  2. [Effect menu] Face-up on the field: Special Summon the same kind of GY monster (last Level 1-2 entry, Defense Position, negated). This ignition is NOT in the printed text. — *No cost. Needs a free monster zone and a Level 1-2 monster in your GY; no Archlord Kristya lock.*
- **Differs from print:**
  - The Normal Summon trigger only runs from TryJunkSynchronOnNormalSummon (junk_synchron_summon.c:57), which is called only from PlaceMonsterFromId (duel_helpers.c:555; helper-based summons such as Duel_NormalSummonFromHand). The in-game manual hand Normal Summon hook (code_8043EF4_hooks.c:1594 onward) has its own hook list and does not call it. So the printed trigger may not fire for a manual Normal Summon. Verify in game.
  - Target choice is removed: the code takes the last Lv1-2 GY entry automatically (top GY card when GY expansion is off).
  - Effect 2 (field ignition) is not printed. Its code comment claims a once-per-turn gate, but the usage table is EFFECT_USAGE_NONE for id 982 and MarkMonsterEffectUsed is a no-op, so it is not limited.
  - 'Effects negated' is implemented by setting zone->unk4 \|= 0x80 (junk_synchron_summon.c:43-55). Other cards read this bit; the readers for ordinary monster effects were not all traced.
- **Suggestion:** When this card is Normal Summoned: Special Summon 1 Level 2 or lower monster from your GY in Defense Position, its effects negated.
  - New text: “When this card is Normal Summoned: Target 1 Level 2 or lower monster in your GY; Special Summon it in Defense Position, its effects negated.”
  - Skeleton: **ON_SUMMON** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, pick=True, position=MISSING:DEFENSE, effects=MISSING:NEGATE_SUMMONED, {card_kind=MONSTER, level_max=2})` — missing: ON_SUMMON fires on Special Summons too, so it needs a Normal-Summon-only gate; SPECIAL_SUMMON needs a Defense Position option; 'effects negated' on the summoned monster is not an action.
  - Dropped: Field ignition: Special Summon a Level 1-2 monster from your GY in Defense Position with effects negated (not printed; also has no once-per-turn limit in-game)
  - Why: The printed Normal Summon recursion is the card's identity; the field ignition is unprinted and unlimited.
  - Notes: Research: the Normal Summon trigger may not fire on a manual hand Normal Summon (only helper summon paths call it), so verify in-game. The Tuner (Level 3) status is a card attribute, not an effect, and is kept. Target choice is automatic in-game.

### 983 — Amazoness Augusta

`AMAZONESS_AUGUSTA` · Fusion Monster · **Split (3 → 1)**

- **Summon procedure:** Fusion Summon: 1 Amazoness Fusion Monster + 1 Amazoness monster (recipe as printed; the recipe table was not located in src_custom, generic Fusion path is src_custom/fusion_duel.c)
- **In-game now (3):**
  1. [Continuous (rule)] While Augusta is face-up, your other face-up Amazoness monsters cannot be destroyed (any Duel_DestroyZone destruction) and cannot be targeted by spell effects or harmful targeted effects. The check has no source test, so it also blocks your own spells and effects. — *Augusta face-up on the field; protected card must be face-up, on Augusta's side, and not Augusta itself.*
  2. [On summon] When Augusta is Fusion Summoned, Special Summons 1 Amazoness monster from your Deck, Face-Up Attack. The first match in Deck order is taken with no player choice and no 'you can' prompt. — *Not if Archlord Kristya blocks Special Summons or no monster zone is free; needs a non-Augusta Amazoness monster in Deck that is not Special-Summon blocked.*
  3. [Continuous (rule)] If Augusta was Fusion Summoned with Amazoness Queen or Amazoness Empress as material, it gets a second attack: it is unlocked after its first attack, once per turn. *(once per turn)* — *Queen or Empress among the Fusion materials (checked against the material list).*
- **Differs from print:**
  - Protection and targeting block are source-blind (AmazonessAugusta_PreventsDestroy and IsTargetImmune have no controller check), so they also stop your own spells and effects; printed text limits it to the opponent's card effects.
  - The Fusion Summon Special Summon is automatic: no 'you can' prompt, and no player choice of which Amazoness monster (first match in Deck order).
  - Once-per-turn for the Fusion Summon trigger is not enforced by a flag (CanUseMonsterEffect returns TRUE for this card, usage NONE). A second Fusion Summon of Augusta in the same turn would Special Summon again.
  - The Effect-option path for Augusta is not on the face-up Effect list (monster_effect_hooks.c:2216 outer list), but its CanActivate returns FALSE anyway, so nothing is lost.
  - …and 1 more (see research data).
- **Suggestion:** While Augusta is face-up, your other Amazoness monsters cannot be destroyed by or targeted by opponent's card effects.
  - New text: “While this card is face-up, other Amazoness monsters you control cannot be destroyed or targeted by your opponent's card effects.”
  - Skeleton: **PERMANENT** → `GRANT_RULE_FLAG(who=SELF, zone=MONSTERS, flag=CANNOT_BE_DESTROYED_BY_EFFECT, {card_kind=MONSTER, name_contains=Amazoness, face_up_only, exclude_self})` → `GRANT_RULE_FLAG(who=SELF, zone=MONSTERS, flag=UNTARGETABLE, {card_kind=MONSTER, name_contains=Amazoness, face_up_only, exclude_self})` — missing: A PERMANENT aura that grants a RULE flag to other matching monsters (GRANT_RULE_FLAG). v1 RULE flags apply only to the card itself. Also needs an 'opponent's effects only' source condition, since v1 has none.
  - Dropped: Fusion Summon effect: Special Summon 1 Amazoness monster from your Deck (automatic, first match, no choice); Second attack when Fusion Summoned with Amazoness Queen or Empress as material (once per turn)
  - Spin-off: New Amazoness monster carrying the Deck Special Summon on summon (ON_SUMMON + SPECIAL_SUMMON from DECK, expressible in v1).
  - Why: Protection of the other Amazoness cards is the printed headline and the part no other Amazoness covers: Queen gives battle protection only, and Empress's card-effect protection is missing. The Fusion search and second attack are secondary riders.
  - Notes: Protection is source-blind today (it also stops your own spells and effects). The printed text limits it to opponent's effects. Fusion recipe (Amazoness Fusion Monster + Amazoness monster) was not found in a code table; it is taken from the printed text. The Fusion procedure stays a summon procedure, not an effect.

### 984 — Amazoness Empress

`AMAZONESS_EMPRESS` · Fusion Monster · **Split (3 → 1)**

- **Summon procedure:** Fusion Summon: Amazoness Queen + 1 Amazoness monster (recipe as printed; not located as a code table)
- **In-game now (3):**
  1. [Continuous (rule)] While Empress is face-up, your other face-up Amazoness monsters (not Augusta) cannot be destroyed by battle. Card-effect destruction is not protected. — *Empress face-up on the field.*
  2. [When destroyed] When Empress is destroyed (by battle or effect) or otherwise leaves the field, the code Special Summons Amazoness Queen: first from your hand, then from your Deck, then from your GY. It is automatic (no prompt) and one Queen per handler call. — *Empress controller has a free monster zone and is not Archlord Kristya-locked; a Queen must be in hand, Deck, or GY.*
  3. [Continuous (rule)] If an Amazoness monster you control attacks a Defense Position monster and destroys it, the attacker's ATK minus the defender's DEF is dealt to the opponent as piercing damage. Works for either player's Empress. — *Empress face-up on the attacking side; piercing is only computed when the defender was sent to the GY in that battle.*
- **Differs from print:**
  - Card-effect destruction protection is missing: only battle protection exists (Queen's PreventsBattleDestroy, amazoness_queen.c:40); Empress is not in the Destroy guard at duel_helpers.c:804.
  - Augusta is excluded from Empress's battle protection (amazoness_queen.c:55-57), though printed 'other Amazoness cards' includes Augusta.
  - The Queen summon is not limited to 'destroyed by battle or opponent's card effect while owner controls it': it fires for any destruction routed through Duel_DestroyZone (duel_helpers.c:810-811) or battle (battle_damage_hooks.c:548-549, 570-571), including your own effects.
  - Likely double trigger: the handler is subscribed to ON_DESTROY, ON_LEAVE_FIELD and ON_BATTLE_DESTROY (amazoness_empress.c:246-248), and each destruction emits two of those events with no dedupe, so two Queens can be Special Summoned from one Empress destruction if two are available. Not runtime-verified.
  - …and 2 more (see research data).
- **Suggestion:** When this card is destroyed, Special Summon 1 Amazoness Queen from your hand, Deck, or GY.
  - New text: “When this card is destroyed: Special Summon 1 Amazoness Queen from your hand, Deck, or GY.”
  - Skeleton: **ON_DESTROYED** → `SPECIAL_SUMMON(from=HAND, count=1, {card_id=986})` → `SPECIAL_SUMMON(from=DECK, count=1, {card_id=986})` → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_id=986})` — v1
  - Dropped: Other Amazoness cards you control cannot be destroyed by battle or card effects (aura; battle part is already on Queen, card-effect part is on Augusta); Piercing damage when an Amazoness monster attacks a Defense Position monster (conditional piercing, needs damage-calc hooks)
  - Spin-off: New Amazoness monster with the piercing-into-Defense rider (needs a conditional PIERCING flag in v1).
  - Why: The Queen revive is one trigger with one clear result, and it is the Empress's link to the Queen. The protection aura duplicates Queen (battle) and Augusta (card effects).
  - Notes: The three SPECIAL_SUMMON steps are a fallback chain (hand, then Deck, then GY). The vocabulary does not define 'stop after the first success', so the engine needs that rule or two Queens could be summoned. Printed 'you can' is not modelled. ON_DESTROYED covers destruction only; the printed 'leaves the field by opponent's effect' is not covered. Research: the current code subscribes to ON_DESTROY, ON_LEAVE_FIELD and ON_BATTLE_DESTROY with no dedupe, so the rewrite must subscribe once.

### 985 — Amazoness Princess

`AMAZONESS_PRINCESS` · Effect Monster · **Split (4 → 1)**

- **In-game now (4):**
  1. [Continuous (rule)] Effect-identity remap: Duel_ZoneEffectCardId reports Princess as AMAZONESS_QUEEN. Only code that reads effect identity sees it as Queen; card-ID checks (e.g. Empress's Queen search) still see Princess.
  2. [On summon] When Princess is Normal or Special Summoned (any placement), add 1 Amazoness Spell/Trap from your Deck to your hand. First match in Deck order, no choice, no once-per-turn gate in code. — *Your hand has a free slot; Deck has a card whose name contains 'Amazoness' and is a Spell or Trap.*
  3. [Effect menu] From the field (Effect option), add 1 Amazoness Spell/Trap from your Deck to your hand, the same search as the summon effect. There is no once-per-turn limit (CanUseMonsterEffect returns TRUE for this card). — *Princess is on your field; hand has a free slot; Amazoness Spell/Trap in Deck.*
  4. [Other] When Princess declares an attack, you may send 1 other card to the GY as a cost (a hand card when a monster zone is free, otherwise another field monster, or any field card if the hand is empty), then Special Summon 1 Amazoness monster (not Princess) from your Deck in face-up Defense Position. — *Attack declared by Princess; Deck has a non-Princess Amazoness monster that can be Special Summoned; a sendable card exists; Archlord Kristya does not block Special Summons.*
- **Differs from print:**
  - Once-per-turn for the on-summon search (popup_3) is not enforced: TryAmazonessPrincessOnMonsterPlacement has no flag, and the Effect-option search has no limit (usage NONE, MarkMonsterEffectUsed is a no-op). The search can repeat every summon and every Effect-option use.
  - The Effect-option search is code-only (not printed) and works any time the Princess is on the field.
  - The name change is only an effect-identity remap (duel_helpers.c:1494). It returns TRUE for any zone holding Princess and does not check the zone, while printed text says field or GY only.
  - The attack-declare trigger has no once-per-turn gate (none is printed either). Hand vs field cost choice and any player prompt are inside Duel_DiscardFromHand and Duel_DestroyZone, which were not inspected.
  - …and 1 more (see research data).
- **Suggestion:** When this card is Normal or Special Summoned: add 1 Amazoness Spell or Trap from your Deck to your hand.
  - New text: “Once per turn, when this card is Normal or Special Summoned: add 1 Amazoness Spell or Trap from your Deck to your hand.”
  - Skeleton: **ON_SUMMON** → `SEARCH(count=1, {name_contains=Amazoness, card_kind=SPELL|TRAP})` — missing: Filter card_kind takes one value, so 'Spell or Trap' needs an OR (a card_kind list). ON_SUMMON also has no once-per-turn limit (only IGNITION has one built in), so the printed 'once per turn' needs a flag.
  - Dropped: Attack-declare trigger: send 1 other card from hand or field to the GY as a cost, then Special Summon 1 non-Princess Amazoness monster from your Deck in Defense Position; Name becomes Amazoness Queen while on the field or in the GY (rule, not an effect; no v1 flag; Empress's Queen search checks card ID, so it is unaffected); Field IGNITION from the Effect menu: the same search again (not printed, no limit)
  - Spin-off: New Amazoness monster with the attack-declare Deck Special Summon (needs an 'on declared attack' trigger and a cost in v1).
  - Why: The search is the Princess's card advantage and feeds the Amazoness Spell/Trap support (Call, Village, Onslaught). The attack trigger needs a cost and a trigger that v1 does not have.
  - Notes: Research: the current on-summon search is automatic (first match in Deck order), and its printed once-per-turn limit is not enforced. If the OR filter is not added, the simplest v1 fallback is 'add 1 Amazoness card' (any type), which changes the printed text.

### 986 — Amazoness Queen

`AMAZONESS_QUEEN` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Continuous (rule)] While Queen is face-up, every Amazoness monster you control (including Queen itself) cannot be destroyed by battle. — *Queen face-up on the field; protected monster is on the same side as Queen.*
- **Differs from print:**
  - Matches printed text (battle protection only). The Queen's Effect-option CanActivate returns FALSE (amazoness_queen.c:62-69), so there is no active effect.
  - The same function also protects Empress and Augusta by battle (amazoness_queen.c:51-52), which is consistent with 'Amazoness monsters you control'.
- **Suggestion:** Amazoness monsters you control cannot be destroyed by battle (including this card).
  - New text: “Amazoness monsters you control cannot be destroyed by battle.”
  - Skeleton: **PERMANENT** → `GRANT_RULE_FLAG(who=SELF, zone=MONSTERS, flag=CANNOT_BE_DESTROYED_BY_BATTLE, {card_kind=MONSTER, name_contains=Amazoness, face_up_only})` — missing: GRANT_RULE_FLAG: an aura that gives a RULE flag to other matching monsters. v1 RULE flags apply only to the card itself. Fallback if the aura is not built: RULE CANNOT_BE_DESTROYED_BY_BATTLE on Queen alone (expressible, but narrower than the printed text).
  - Why: Single printed effect and the card's identity. Empress and Augusta both rely on Queen-style battle protection, so the same grant action serves all three.
  - Notes: Queen is the Special Summon target of the Empress (card ID 986), so keep the card ID stable. The aura includes Queen herself.

### 987 — Amazoness Call

`AMAZONESS_CALL` · Spell (subtype unknown) · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Take 1 Amazoness card (monster, Spell or Trap, not Call) from your Deck and either add it to your hand or send it to the GY. If several match on your turn a deck menu lets you pick; the AI takes the first match and adds to hand when it can. The Call itself goes to the GY after resolving. *(once per turn)* — *Deck has a matching card; if your hand has no room the card goes to the GY; shares the once-per-turn flag with effect 2.*
  2. [From GY] Banish this card from your GY, then target 1 face-up Amazoness monster you control: it can attack all opponent monsters once each this turn, and your other monsters cannot attack. You pick the target with the cursor; the AI picks the highest-ATK Amazoness monster. *(once per turn)* — *Expanded graveyard option must be on (gRuntimeConfig.expand_graveyard); activated from the GY viewer on your own GY during your own turn; shares the once-per-turn flag with effect 1; needs an Amazoness monster on your field; blocked while Necrovalley is on the field (duel_helpers.c:3267).*
  - Note: Its multi-attack state is also cleared by a registry row at turn start; before the registry fix only the legacy clear ran.
- **Differs from print:**
  - 'During your Main Phase' is not checked. The only gate is the GY viewer's own-turn check (duel_gy_viewer.c:240-249), so Battle Phase use is not blocked by this code.
  - The GY effect only exists when the expanded graveyard runtime option is on (gy_ignition.c GyIgnition_TryAt returns FALSE otherwise).
  - The multi-attack state is cleared on turn Standby (effect.c ON_TURN_STANDBY row calling Op_ClearAmazonessCallMultiAttack), not at End Phase, so 'this turn' is only approximately enforced.
  - Effect 1 offers an add-or-GY choice only when the hand has room (PlayerChoosesAddToHand, amazoness_call.c:104). The AI always chooses add when it can.
  - …and 1 more (see research data).
- **Suggestion:** When this card resolves: add 1 Amazoness card from your Deck to your hand.
  - New text: “Add 1 Amazoness card (except Amazoness Call) from your Deck to your hand. Once per turn.”
  - Skeleton: **ACTIVATE** → `SEARCH(count=1, {name_contains=Amazoness})` — v1
  - Dropped: Add-or-send-to-GY choice (the 'send to GY' half, and the menu that comes with it); GY ignition: banish this card from your GY; target 1 Amazoness monster, it can attack all opponent monsters once each, and your other monsters cannot attack
  - Spin-off: New Amazoness monster with 'can attack all monsters your opponent controls once each' (needs a new ATTACK_ALL rule flag in v1).
  - Why: The search is the card's core effect and fits a single SEARCH step. The GY banish-and-attack-all needs a cost and two new rules.
  - Notes: SEARCH has no pick argument, so the player's Deck choice (research: deck menu on your turn; AI takes the first match) is not in the vocabulary; as written it is automatic. 'Except Call' has no card-ID exclusion filter; it matters only if a second Call is in the Deck. Printed 'once per turn' is not built in to ACTIVATE, so it needs a flag.

### 988 — Amazoness Onslaught

`AMAZONESS_ONSLAUGHT` · Trap (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Turn start] At the start of the opponent's turn (the Onslaught owner is the non-turn player), a face-down Onslaught in the owner's Spell & Trap Zone activates automatically: it is sent to the GY, and the first Amazoness monster in the owner's hand is Special Summoned to the owner's field with one permanent ATK stage (+500 ATK via Duel_StageModifiedStat). — *Onslaught is face-down in the owner's S/T Zone; the trap is destroyed even when no summon follows (the preamble runs first); the summon needs a free monster zone, no Archlord Kristya lock, and an Amazoness monster in hand.*
- **Differs from print:**
  - Timing differs: the code acts at the start of the opponent's turn, not during the Battle Phase.
  - Printed '+500 ATK until end of this turn' is a permanent ATK stage (IncrementPermStage, card_passive_hooks.c:147-150). ResetTempStagesForAllCards (turn_effect_hooks.c:646-647) resets only temporary stages.
  - Once-per-turn is not coded; it is effectively a one-shot because the trap is destroyed on activation (duel_helpers.c:3454-3466 calls Duel_DestroyZone on the trap).
  - The banish after damage calculation (popup_2) is not implemented; no hook exists.
  - …and 2 more (see research data).
- **Suggestion:** Once per turn, during your Battle Phase: Special Summon 1 Amazoness monster from your hand; it gains 500 ATK.
  - New text: “Once per turn, during your Battle Phase: Special Summon 1 Amazoness monster from your hand. It gains 500 ATK this turn.”
  - Skeleton: **ACTIVATE** → `SPECIAL_SUMMON(from=HAND, count=1, {card_kind=MONSTER, name_contains=Amazoness})` → `STAGE(who=SELF, stages=1, target=SUMMONED_CARD, {card_kind=MONSTER, name_contains=Amazoness})` — missing: (1) Activation window: a Trap used in the owner's Battle Phase (v1 Traps resolve on their normal trap window only). (2) STAGE target = the monster just summoned (v1 allows ALL matching or THIS card only). (3) 'Until end of turn' stage duration (v1 STAGE has none). (4) Once-per-turn for an ACTIVATE trap (not built in).
  - Dropped: Battle Phase banish after damage calculation: banish the opponent monster that battled your Amazoness (no hook; damage-step timing); Destroyed and sent to GY: Special Summon 1 Amazoness from your GY (not implemented; trap dispatcher is a TODO); Current in-game timing: auto-activates at the start of the opponent's turn (not printed; kept only as the same summon, re-timed)
  - Spin-off: New Amazoness Trap or monster with the after-battle banish (needs a battle-damage trigger in v1).
  - Why: The Battle Phase summon with the stat boost is the printed headline. The in-game version does the same summon at the wrong time, so the fix is re-timing and the effect stays.
  - Notes: Research: the trap is destroyed by its own preamble after flipping (duel_helpers.c:3454-3466), which looks unintended. Card kind (Normal vs Continuous Trap) is not in the data. +500 ATK is exactly 1 stage, so no rounding here.

### 989 — Amazoness Village

`AMAZONESS_VILLAGE` · Field Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] On activation, destroys every other Field Spell on the board (both sides) and sets Amazoness Village as the active field. This field-replacement step is not in the printed text. — *Spell is activated normally (through Duel_TryResolveSpellThroughTraps).*
  2. [Continuous (stats)] While Village is on the field, every Amazoness monster on the field gets +200 ATK, on both sides. — *Village is on the field (Duel_FindBackrowCardOnField).*
  3. [When destroyed] Once per turn, when an Amazoness monster on the Village controller's side is destroyed by battle or card effect and sent to the GY, Special Summons 1 Amazoness monster from your Deck (Face-Up Attack) whose Level is at most the destroyed monster's Level. *(once per turn)* — *Village is face-up in the same duelist's S/T Zone; a matching monster is in Deck; if your monster zones are full, the destroyed monster's own zone must be yours.*
  - Note: The Special Summon on Amazoness destruction is a registry row (ON_DESTROY / ON_BATTLE_DESTROY). Before the registry fix in this branch it never ran; it runs now.
- **Differs from print:**
  - The on-destroy summon only works for an Amazoness monster on the same side as the Village (Cond checks Duel_FindBackrowCard for the destroyed monster's controller, amazoness_village.c:165). Printed text does not name a side, so an opponent's Amazoness destroyed while you control the Village does not trigger.
  - The field-spell replacement in effect 1 is a rule not in the printed text.
  - The Level comparison uses the Level from card data (gCardData_NEW), not the Level in the GY.
- **Suggestion:** While this card is on the field, all Amazoness monsters on the field gain 500 ATK (both sides).
  - New text: “All Amazoness monsters on the field gain 500 ATK.”
  - Skeleton: **PERMANENT** → `STAGE(who=BOTH, stages=1, target=ALL, {card_kind=MONSTER, name_contains=Amazoness, face_up_only})` — v1
  - Dropped: Once per turn, when an Amazoness monster is destroyed by battle or card effect and sent to the GY: Special Summon 1 Amazoness monster from your Deck with Level at or below that monster's Level; Replacement on activation: destroys other Field Spells on both sides (not printed)
  - Spin-off: New Amazoness monster with the Deck Special Summon on destruction (needs a 'Level of the destroyed monster' filter in v1).
  - Why: The field's printed headline is the stat aura, and it fits a PERMANENT field STAGE. The on-destroy summon needs the destroyed monster's Level as a dynamic filter, which v1 does not have.
  - Notes: Stat rounding: printed +200 ATK is 0.4 stage. 0 stages does nothing, and 1 stage is +500 (2.5 times the printed value). I chose 1 stage and wrote 500 in new_text; a finer stage size would be needed to keep +200. Field-terrain replacement is dropped. PERMANENT on a Field is taken from the vocabulary's card-kind list.

### 990 — Ash Blossom & Joyous Spring

`ASH_BLOSSOM_AND_JOYOUS_SPRING` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Other] Activated by the player from hand as a manual action (not a chain response): the card discards itself to the GY and the popup shows, with no negation and no other effect. — *Cost: discard this card from your hand. Only reachable through the player's hand cursor path (code_8043EF4_hooks.c:840-841); no chain window, no check of an activating effect.*
- **Differs from print:**
  - The core negate is not implemented: the source comment says 'chain negate for add/SS/mill from Deck not wired' (ash_blossom_and_joyous_spring.c:50-51).
  - The three printed targets (add from Deck, Special Summon from Deck, send from Deck to GY) are never checked.
  - No once-per-turn check exists in CanActivate or TryActivate.
  - Net in-game result: the card can be discarded from hand for no benefit.
  - …and 1 more (see research data).
- **Suggestion:** Quick Effect: when an opponent's activation adds, Special Summons, or mills a card from the Deck, you can discard this card to negate it.
  - New text: “Quick Effect: discard this card; negate an opponent's activation that adds, Special Summons, or mills from the Deck. Once per turn.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — missing: (1) Cost: discard this card from hand (costs other than LP are not in v1). (2) ON_OPP_ACTIVATE covers Spell/Trap activations only, not monster effects. (3) No effect-type filter for 'adds / Special Summons / mills from the Deck'.
  - Why: The Quick Effect negate is the card's identity. Today the hand discard does nothing, so this is the one effect to build.
  - Notes: Research: the current hand discard is a no-op (no negate hook, no chain window). The three printed targets are merged into one negate. For a v1 fallback, drop the discard cost and accept Spell/Trap-only triggers.

### 991 — Forbidden Chalice

`FORBIDDEN_CHALICE` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Target 1 face-up monster: it gains 400 ATK until the end of this turn (removed at End Phase or when it leaves the field), and its Effect-option (ignition) activations are blocked until the next turn boundary. You pick the target with the cursor; the AI picks the first valid monster, opponent's side first, left to right. — *Needs a face-up monster that passes Duel_SpellMayTargetMonsterZone (for example not Augusta-protected).*
- **Differs from print:**
  - 'Effects are negated' is partial: the only check is the Effect-option gate (monster_effect_hooks.c:1035). Triggered effects and passive effects of the target are not stopped by this code path.
  - The negation flag is indexed by board cell (forbidden_chalice.c:13-28) and is cleared only at the turn boundary (effect_events.c:357). It is not cleared when the monster leaves its cell (ClearZone clears only the ATK delta, code_803F02C_hooks.c:800), so a different monster entering that cell during the same turn would be treated as negated.
  - AI target choice is first-valid in scan order, not highest ATK (forbidden_chalice.c:126-143).
  - The +400 ATK is a temporary delta cleared at End Phase (turn_effect_hooks.c:649), which matches 'until the end of this turn'.
- **Suggestion:** Target 1 face-up monster: until the end of this turn it gains ATK, and its effects are negated.
  - New text: “Target 1 face-up monster: until the end of this turn, it gains 500 ATK, but its effects are negated.”
  - Skeleton: **ACTIVATE** → `STAGE(who=BOTH, zone=MONSTERS, count=1, pick=True, stages=1, {face_up_only})` → `NEGATE_TARGET_EFFECTS(duration=UNTIL_NEXT_TURN)` — missing: (1) STAGE can target only ALL matching or THIS card; it cannot target one chosen monster (pick). (2) No temporary stage duration (until End Phase). (3) No action that negates one monster's effects (NEGATE applies only to an activation). Current code blocks Effect-menu activations only.
  - Why: One targeted effect with two results on the same monster. The effect-negation is the Chalice's identity, so the whole effect is kept, and the ATK half is stage-rounded.
  - Notes: +400 ATK is 0.8 stage, rounded to 1 stage (+500); written as 500 in new_text. Research: the AI picks the first valid target, not the highest ATK. Card kind (Normal vs Quick-Play) is not in the data. Design option: keep only the negation and drop the ATK half.

### 992 — Forbidden Lance

`FORBIDDEN_LANCE` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Target 1 face-up monster: it loses 800 ATK until the end of this turn (removed at End Phase or when it leaves the field), and spell effects cannot affect it until the next turn boundary. You pick the target with the cursor; the AI picks the highest final-ATK valid monster. — *Needs a face-up monster that passes Duel_SpellMayTargetMonsterZone.*
- **Differs from print:**
  - Immunity covers only spell-effect resolution (Duel_IsSpellEffectResolving, card_passive_hooks.c:66-72) and spell targeting (duel_helpers.c:3348). Trap effects are not confirmed to be blocked.
  - The immunity flag is indexed by board cell and cleared only at the turn boundary (effect_events.c:359), not when the monster leaves its cell.
  - The -800 ATK is a temporary delta removed at End Phase (turn_effect_hooks.c:649), matching the printed duration.
  - AI picks highest final ATK (forbidden_lance.c:132-149).
- **Suggestion:** Target 1 face-up monster: until the end of this turn it loses ATK, and it is unaffected by the effects of other Spells/Traps.
  - New text: “Target 1 face-up monster: until the end of this turn it loses 1000 ATK, and it is unaffected by other Spells/Traps' effects.”
  - Skeleton: **ACTIVATE** → `STAGE(who=BOTH, zone=MONSTERS, count=1, pick=True, stages=-2, {face_up_only})` → `GRANT_SPELL_IMMUNITY(target=CHOSEN, duration=UNTIL_NEXT_TURN)` — missing: (1) STAGE cannot target one chosen monster (v1: ALL or THIS only). (2) No temporary stage duration. (3) No 'unaffected by Spell/Trap effects' grant for a chosen monster (RULE flags are self-only). Trap effects are not checked by current code either.
  - Why: One targeted effect, with the ATK loss as the printed main result and the immunity as its second result. Kept as one effect.
  - Notes: -800 ATK is -1.6 stages, rounded to -2 stages (-1000) and written as 1000 in new_text. Research: immunity is checked only for spell resolution and spell targeting, not trap effects. The AI picks the highest final-ATK target.

### 993 — Gravekeeper's Chief

`GRAVEKEEPERS_CHIEF` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Effect menu] Written behaviour (currently unreachable in-game, see not_implemented): from the field, Special Summon 1 Gravekeeper monster from your GY face-up in Attack Position. With the expanded GY on you pick from a menu (AI: highest ATK); with it off only the top GY card is considered. — *Free monster zone; Archlord Kristya not locking Special Summons; a Gravekeeper monster in GY that is not Special-Summon blocked; in the non-expanded path Necrovalley on the field blocks the summon (duel_helpers.c:3063-3064).*
  - Note: Converted on this branch to a skeleton entry (tools/effect_scripts_manifest.json): ON_SUMMON: Special Summon 1 monster whose name contains "Gravekeeper" from your Graveyard (most recent first); its old bespoke code was removed.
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

### 994 — Gravekeeper's Commandant

`GRAVEKEEPERS_COMMANDANT` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [Other] From your hand (player action): discard this card to the GY, then add 1 Necrovalley from your Deck to your hand. — *Necrovalley must be in your Deck (checked in CanActivateFromHand); no once-per-turn limit in code (none printed).*
- **Differs from print:**
  - Matches printed text. The card leaves the hand (Duel_DestroyZone) before the Necrovalley add, so there is always hand room for the add.
  - The field Effect option has no effect (CanActivateGRAVEKEEPERS_COMMANDANT returns FALSE, gravekeepers_commandant.c:8-15); the printed text has no field effect either.
- **Suggestion:** You can discard this card to the Graveyard; add 1 Necrovalley from your Deck to your hand.
  - New text: “You can discard this card to the Graveyard; add 1 Necrovalley from your Deck to your hand.”
  - Skeleton: **HAND_ACTIVATE** → `SEARCH(count=1, {name_contains=Necrovalley})` — missing: (1) HAND_ACTIVATE trigger: no v1 trigger for a monster activated from hand (v1 monster triggers need the card on the field). (2) Cost: send this card from hand to the GY (costs other than LP are not in v1).
  - Why: Its single effect works today and is the Gravekeeper's route to Necrovalley, which the set relies on.
  - Notes: No once-per-turn limit in code (none printed). The Necrovalley match is by name substring; the card ID is not recorded here. Research: the add's return value is ignored, and the Necrovalley add happens after the card leaves the hand, so hand room is always there.

### 995 — Gravekeeper's Headman

`GRAVEKEEPERS_HEADMAN` · Effect Monster · **Split (2 → 1)**

- **In-game now (2):**
  1. [On summon] When Headman is Summoned (any placement), Special Summons 1 Level 4 Gravekeeper monster from your GY in Face-Up Attack Position. The first match in GY order is taken with no choice. *(once per turn)* — *Once-per-turn flag (shared with the Effect option) unused; Archlord Kristya does not block Special Summons; a free monster zone on the summoner's side; in the non-expanded GY path Necrovalley on the field blocks the summon (duel_helpers.c:3063).*
  2. [Effect menu] Written behaviour (currently unreachable in-game, see not_implemented): from the field, Special Summons the same Level 4 Gravekeeper from your GY, sharing the once-per-turn flag with effect 1. *(once per turn)* — *Shares EffectOpt with effect 1; CanActivate (gravekeepers_headman.c:135) is never consulted by the dispatch, and the Effect option fails before the dispatch (monster_effect_hooks.c:2395-2396).*
- **Differs from print:**
  - Printed 'Attack Position or face-down Defense Position': only Face-Up Attack is coded (Duel_DefaultSpecialSummonOpts sets FACE_UP_ATK, duel_helpers.c:250-258). No Defense option.
  - Printed 'unaffected by Necrovalley' is only partly true: the expanded-GY path is not blocked, but the non-expanded path (Duel_SpecialSummonFromGrave) is blocked by Necrovalley (duel_helpers.c:3063).
  - Effect 2 (Effect option) is not reachable: the Effect option is not on the face-up list (monster_effect_hooks.c:2216 outer list, grep-verified) and fails at monster_effect_hooks.c:2395-2396. If it were reachable, ActivateGRAVEKEEPERS_HEADMANEffect itself does not re-check the once-per-turn flag.
  - The on-summon trigger is automatic (no 'you can' prompt).
- **Suggestion:** When this card is Summoned: Special Summon 1 Level 4 Gravekeeper's monster from your GY in Attack Position.
  - New text: “When this card is Summoned: Special Summon 1 Level 4 Gravekeeper's monster from your GY in Attack Position. Once per turn.”
  - Skeleton: **ON_SUMMON** → `SPECIAL_SUMMON(from=GRAVEYARD, count=1, {card_kind=MONSTER, name_contains=Gravekeeper, level_min=4, level_max=4})` — v1
  - Dropped: Effect-menu IGNITION: Special Summon the same Level 4 Gravekeeper from GY (in code but unreachable in-game; not printed)
  - Why: The one printed effect, and it works today. It is clean on-summon recursion for the Gravekeeper GY support.
  - Notes: Printed 'Attack Position or face-down Defense Position': v1 has no position choice, so Attack only (matches the current code). Once per turn is not built in to ON_SUMMON, so it needs a flag. Necrovalley blocks this on the non-expanded GY path, although printed text says Necrovalley does not affect it.

### 996 — Gravekeeper's Oracle

`GRAVEKEEPERS_ORACLE` · Effect Monster · **One effect today — swap suggested**

- **Summon procedure:** Tribute Summon only (not Set): tribute 3 monsters or 1 Gravekeeper's monster (printed). No custom summon procedure found in src_custom; the tribute count is not implemented here, so the engine default tribute rule applies (not verified in-game).
- **In-game now (1):**
  1. [Effect menu] Effect-menu ignition that is not on the printed card: destroys up to 2 cards the opponent controls, taken automatically (not chosen by the player) from the opponent's monster row first, then the Spell/Trap row, left to right. God cards are skipped. — *Oracle must be face-up on your field; no cost; at least 1 opponent card (non-god) must be on the field. Only available via the Effect menu; no phase check in code.*
- **Differs from print:**
  - Tribute Summon trigger is not implemented: no ON_SUMMON code for this card (only references are monster_effect_hooks.c:1214, :2301, :2339, :3812).
  - The ATK gain (total tributed Levels x 100) is not implemented.
  - 'Destroy all Set monsters your opponent controls' is not implemented; the code instead destroys up to 2 cards of any type.
  - 'All monsters your opponent controls lose 2000 ATK/DEF' is not implemented.
  - …and 3 more (see research data).
- **Suggestion:** When this card is Tribute Summoned: all monsters your opponent controls lose 2000 ATK and DEF.
  - New text: “When this card is Tribute Summoned: all monsters your opponent controls lose 2000 ATK and DEF.”
  - Skeleton: **ON_SUMMON** → `STAGE(who=OPP, stages=-4, target=ALL, {card_kind=MONSTER})` — v1
  - Dropped: Effect-menu IGNITION (not printed; the one working effect today): destroy up to 2 cards the opponent controls, with no choice; Tribute ATK gain (total Levels of tributed monsters x 100; dynamic, not in v1); Destroy all Set monsters your opponent controls (needs a face-down filter, not in v1)
  - Spin-off: New Gravekeeper monster: destroy all face-down monsters the opponent controls (needs a face_down_only filter in v1).
  - Why: Of the Oracle's Tribute Summon effects, the -2000 ATK/DEF is the only one v1 can express exactly (-4 stages). It replaces the working but unprinted destroy-2 ignition, which is why this is ADD_EFFECT.
  - Notes: The Tribute procedure (3 monsters or 1 Gravekeeper) is a summon procedure and is not in src_custom (engine default, unverified). ON_SUMMON fires on any summon, so this matches only if Tribute is the only route. Research: the Effect-menu destroy works today, and removing it changes in-game use. Once per turn not enforced.

### 997 — Gravekeeper's Recruiter

`GRAVEKEEPERS_RECRUITER` · Effect Monster · **Already one effect**

- **In-game now (1):**
  1. [When destroyed] When this card is destroyed (also battle-destroyed) while you control it, its controller adds to hand the first Gravekeeper-named monster with base DEF 1500 or less found in their Deck, in deck order. No choice is made; the search is skipped if the hand is full or no target exists. — *No cost. Target must be a monster whose name contains 'Gravekeeper' and whose base DEF (gCardData_NEW def) is 1500 or less. Requires an empty hand slot.*
- **Differs from print:**
  - The Gravekeeper monster is not chosen by the player: the first match in Deck order from the top of the undrawn cards is taken (gravekeepers_recruiter.c:29-44).
  - The effect fires on EFFECT_EVENT_ON_DESTROY (emitted by Duel_DestroyZone, duel_helpers.c:810) and on EFFECT_EVENT_ON_BATTLE_DESTROY (battle_damage_hooks.c:548, :570). Sends to the GY that bypass Duel_DestroyZone (for example, discard or cost sends) were not checked and may not trigger it.
- **Suggestion:** If this card you control is sent to your GY: add 1 Gravekeeper's monster with 1500 or less DEF from your Deck to your hand.
  - New text: “If this card you control is sent to your GY: add 1 Gravekeeper's monster with 1500 or less DEF from your Deck to your hand.”
  - Skeleton: **ON_DESTROYED** → `SEARCH(count=1, {card_kind=MONSTER, name_contains=Gravekeeper, def_max=1500})` — missing: The filter has no DEF field (only atk_min/atk_max and level), so 'DEF 1500 or less' needs def_max. ON_DESTROYED fires on destruction only, not on every send to the GY the printed text covers.
  - Why: Its one effect works today, and it is the Gravekeeper search support the set relies on.
  - Notes: SEARCH picks the first match in Deck order with no choice; printed text has the player choosing. Research: sends that bypass Duel_DestroyZone (discard, cost) may not trigger it.

### 998 — Gravekeeper's Spiritualist

`GRAVEKEEPERS_SPIRITUALIST` · Effect Monster · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The Necrovalley-gated Fusion Summon has no logic. CanActivateGRAVEKEEPERS_SPIRITUALIST always returns FALSE (gravekeepers_spiritualist.c:7-15), and ActivateGRAVEKEEPERS_SPIRITUALISTEffect only shows effect text (gravekeepers_spiritualist.c:17-20).
  - The card cannot be activated from the field at all: monsterEffect is NONE and the card is not in the exception list at monster_effect_hooks.c:2339, so the Effect menu takes the FAILED path (forbidden SFX).
  - The once-per-turn restriction is not implemented.
- **Suggestion:** Main Phase, if Necrovalley is on the field: Fusion Summon 1 Spellcaster Fusion Monster, using this card and monsters from hand or field as material. Once per turn.
  - New text: “During your Main Phase, if Necrovalley is on the field: Fusion Summon 1 Spellcaster Fusion Monster using this card as material. Once per turn.”
  - Skeleton: **IGNITION** → `SPECIAL_SUMMON(from=EXTRA_DECK, count=1, materials=THIS_CARD + MONSTERS from HAND or FIELD, {card_kind=MONSTER, type=SPELLCASTER, fusion_only})` — missing: (1) SPECIAL_SUMMON from EXTRA_DECK with a Fusion material selection: v1 keeps Fusion as a summon procedure, not an effect. (2) Field condition 'Main Phase and Necrovalley face-up on the field' (v1 has no condition field). (3) Fusion-kind filter (v1 has no monster-kind field).
  - Why: The Necrovalley-gated Fusion Summon is the card's identity, and it is not a plain material, so it stays as an effect even though v1 cannot express it.
  - Notes: Rule 3 check: this is an effect that performs a Fusion Summon, not a summon procedure, so it is kept and flagged. Research: the card cannot be activated from the field today (no Effect-menu entry; the source comment says the Fusion API lives outside the file). Simplification option if v1 cannot Fusion Summon by effect: 'During your Main Phase, if Necrovalley is on the field: Special Summon 1 Gravekeeper from your Deck'. That is not the printed signature.

### 999 — Gravekeeper's Trap

`GRAVEKEEPERS_TRAP` · Continuous Trap · **Already one effect**

- **In-game now (1):**
  1. [Turn start] A face-down copy on your side fires once at the start of the opponent's turn: it flips up and is sent to your GY, you discard 1 card from hand, then add the first Gravekeeper- or EARTH Fairy-type monster from your Deck to your hand. The trap is gone after that. — *Cost: discard 1 card (if your hand is empty, nothing is added). The search needs an empty hand slot after the discard. Only fires while the trap is face-down in your Spell/Trap row. Fires at opponent-turn start, not in the Main Phase.*
- **Differs from print:**
  - Printed timing is 'During the Main Phase'; the code runs at turn start from TryActivatingTurnEffects (turn_effect_hooks.c:415, :475).
  - The trap is a continuous trap in print, but the code sends it to the GY on activation (Duel_ActivateContinuousTrapPreamble, duel_helpers.c:3454-3459), so it is one-shot. The per-effect once-per-turn wording is therefore not modelled.
  - GY lock is not implemented. The code sets zone->unk4 = 1 with the comment 'GY lock mark' (gravekeepers_trap.c:83-84), and I found no reader that blocks GY effects or GY Special Summons.
  - Draw Phase effect (declare a card name and send it from the opponent's draw) has no code.
  - …and 2 more (see research data).
- **Suggestion:** Once per turn, Main Phase: discard 1 card; add 1 Gravekeeper's or EARTH Fairy monster from your Deck to your hand.
  - New text: “Once per turn, Main Phase: discard 1 card; add 1 Gravekeeper's or EARTH Fairy monster from your Deck to your hand.”
  - Skeleton: **ACTIVATE** → `DISCARD(who=SELF, count=1)` → `SEARCH(count=1, or_filter={'card_kind': 'MONSTER', 'attribute': 'EARTH', 'type': 'FAIRY'}, {card_kind=MONSTER, name_contains=Gravekeeper})` — missing: (1) Discard as a cost (costs other than LP are not in v1; DISCARD is random today). (2) OR filter: Gravekeeper name OR EARTH Fairy type. (3) Main Phase activation for a Continuous Trap (v1 Traps resolve on their trap window only). (4) Once-per-turn per effect (not built in).
  - Dropped: Draw Phase effect: declare a card name at the opponent's Draw Phase; if they draw it, send it to the GY (no code; needs a name-declare action); GY lock: while in the GY, the opponent cannot activate GY effects or Special Summon from the GY (not implemented)
  - Spin-off: New Trap: declare a card name in the opponent's Draw Phase and send it to the GY if drawn (needs a name-declare action in v1).
  - Why: The discard-and-search is the printed core and the one thing the code does, so it is the one effect. The GY lock and name call need new actions.
  - Notes: Research: the current copy fires once at the opponent's turn start (mis-timed) and sends itself to the GY on activation; the printed version is Main Phase, once per turn each. Discard is random on the opponent's turn (Duel_DiscardFromHand). Card subtype (Continuous Trap) is inferred, not in the data.

### 1000 — Imperial Tombs of Necrovalley

`IMPERIAL_TOMBS_OF_NECROVALLEY` · Continuous Trap · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - The effect function EffectIMPERIAL_TOMBS_OF_NECROVALLEY (trap_effects/imperial_tombs_of_necrovalley.c:35-50) is never called. It has no spell/trap dispatch case, and this stem is not in TRAP_SPELL_DISPATCH_STEMS (tools/generate_spell_effect_dispatch.py:39-49). trap_effect_hooks.c:607-608 is a TODO.
  - The response trigger never fires: IsTrapTriggered (trap_effect_hooks.c:353) goes through CheckTrapActivationConditions__Hook (trap_effect_hooks.c:64), which switches on gCardInfo.trapEffect. That value is 0 (TRAP_NONE) for this card, so it returns FALSE (trap_effect_hooks.c:74-77).
  - The printed negate-and-destroy of Spell, Trap and monster effects does not happen in-game.
  - The 'Gravekeeper's monster and Necrovalley on field' condition only exists in the unreachable function (FieldHasGravekeepers, FieldHasNecrovalley).
  - …and 1 more (see research data).
- **Suggestion:** While a Gravekeeper's monster and Necrovalley are on the field: when a Spell, Trap or monster effect is activated, negate it and destroy it. Once per turn.
  - New text: “With a Gravekeeper's monster and Necrovalley on the field: when a Spell, Trap or monster effect activates, negate and destroy it. Once per turn.”
  - Skeleton: **ON_OPP_ACTIVATE** → `NEGATE()` — missing: (1) Field condition (a Gravekeeper's monster and a face-up Necrovalley on the field): v1 has no condition field. (2) ON_OPP_ACTIVATE covers opponent Spell/Trap activations only; the printed text covers any player's Spell, Trap or monster effect.
  - Why: The printed negate is the card's identity. Nothing works today, so this is the single effect to build.
  - Notes: Research: the effect function is never dispatched (trap_effect_hooks.c:607-608 is a TODO) and the response trigger never fires, because trapEffect is 0. Manual activation does nothing.

### 1001 — Infinite Impermanence

`INFINITE_IMPERMANENCE` · Trap (subtype unknown) · **Needs an effect (none works today)**

- **In-game now:** nothing (no reachable effect code).
- **Differs from print:**
  - EffectINFINITE_IMPERMANENCE (trap_effects/infinite_impermanence.c:9-32) is never dispatched: there is no case in src_custom/generated/spell_effect_dispatch_cases.inc, the stem is not in TRAP_SPELL_DISPATCH_STEMS, and trap_effect_hooks.c:609-610 is a TODO.
  - The response trigger never fires: trapEffect is 0 (TRAP_NONE), so CheckTrapActivationConditions__Hook returns FALSE (trap_effect_hooks.c:74-77).
  - Manual activation falls to the default branch and calls gSpellEffects[2] (EmptyFunc_804D14C), so nothing happens.
  - If the function were reached it would negate the first face-up monster in the turn player's monster row (column order, no choice) by setting target->unk4 \|= 0x80 (infinite_impermanence.c:17-27), then destroy itself. The 'until end of turn' expiry, the 'was Set before activation' check, the Spell/Trap column-negation clause, and hand activation are all missing.
  - …and 1 more (see research data).
- **Suggestion:** Target 1 face-up monster your opponent controls: negate its effects until the end of this turn.
  - New text: “Target 1 face-up monster your opponent controls: negate its effects until the end of this turn.”
  - Skeleton: **ACTIVATE** → `NEGATE_TARGET_EFFECTS(who=OPP, zone=MONSTERS, count=1, pick=True, duration=UNTIL_END_OF_TURN, {face_up_only})` — missing: (1) No action that negates a chosen monster's effects (NEGATE only applies to an activation in the chain). (2) No 'until end of turn' duration.
  - Dropped: Spell/Trap column clause: if this card was Set before activation and is still on the field, other Spell/Trap effects in its column are negated for the turn; Hand activation when you control no cards
  - Why: The monster negate is the printed main effect and matches what the research says the code intended. The Set and column clauses are conditional riders.
  - Notes: Subtype (Normal Trap) is inferred from the wording, not stored. Research: the intended code negates the first face-up monster in the turn player's row with no choice, and misses the end-of-turn expiry. Dispatch is unreachable (trap_effect_hooks.c:609-610 TODO).

### 1002 — Hidden Temples of Necrovalley

`HIDDEN_TEMPLES_OF_NECROVALLEY` · Continuous Spell · **Split (3 → 1)**

- **In-game now (3):**
  1. [Activate] Can only be activated while a monster whose name contains 'Gravekeeper' is on either side's monster row and a face-up Necrovalley is in a Spell/Trap zone. Otherwise the forbidden SFX plays. When it resolves it is flipped face-up and stays on the field as a continuous card. — *No cost. Gravekeeper check is name-based and does not require face-up (a face-down Gravekeeper monster counts). Necrovalley check requires face-up (Duel_IsBackrowCardOnField(NECROVALLEY, TRUE)). Can be chain-negated by opponent traps (Duel_TryResolveSpellThroughTraps).*
  2. [Continuous (rule)] While face-up, neither player can Special Summon monsters unless the monster's name contains 'Gravekeeper'. This applies to both sides, including the card's controller. — *null (continuous while on the field).*
  3. [Other] Destroyed by its controller as soon as the field no longer has both a Gravekeeper-named monster and a face-up Necrovalley. The check runs on every field-change event. — *Automatic (no choice, no cost). Checked from EffectEvent_OnFieldChangeHandler.*
- **Differs from print:**
  - Gravekeeper check is a name substring match ('Gravekeeper'), not a card-type or archetype field. Any card whose name contains that text counts.
  - A face-down Gravekeeper monster satisfies the activation condition and the self-destroy check (no isFaceUp test in FieldHasGravekeeperMonster, hidden_temples_of_necrovalley.c:19-32).
  - The Special Summon block is applied through Duel_CardCannotBeSpecialSummoned, so it depends on that helper being used for every Special Summon path (not verified for all paths).
- **Suggestion:** Neither player can Special Summon monsters except Gravekeeper's monsters.
  - New text: “Activate only if a Gravekeeper's monster and Necrovalley are on the field. Neither player can Special Summon except Gravekeeper's monsters.”
  - Skeleton: **PERMANENT** → `CANNOT_SPECIAL_SUMMON(who=BOTH, except={'name_contains': 'Gravekeeper'}, {card_kind=MONSTER})` — missing: (1) Field-wide Special Summon restriction: v1 PERMANENT is for stat auras only. (2) The 'except' clause: v1 filters cannot be negated. (3) The activation condition (a Gravekeeper's monster and a face-up Necrovalley on the field) has no condition field.
  - Dropped: Self-destroy when the Gravekeeper monster or Necrovalley leaves the field (rider; needs a field-change trigger); Activation step as a separate effect (merged into the one lock; the activation condition is kept in new_text)
  - Why: The Special Summon lock is the card's headline. The self-destroy rider and the activation are supporting pieces.
  - Notes: The Gravekeeper check is a name substring, and a face-down Gravekeeper counts (research). The Special Summon block works only if Duel_CardCannotBeSpecialSummoned is on every Special Summon path (research: not verified). Card subtype (Continuous Spell) is inferred.

### 1003 — Lightning Storm

`LIGHTNING_STORM` · Spell (subtype unknown) · **Split (2 → 1)**

- **In-game now (2):**
  1. [Activate] Destroys all Attack Position monsters your opponent controls. Only available if you control no face-up cards (excluding this spell). Once per turn, shared with option 2. *(once per turn)* — *No cost. Requires you to control no face-up monsters or face-up Spell/Trap cards other than this spell. Attack Position monsters (isDefending FALSE) count as face-up for the control check. Once per turn through EffectOpt (set only after a successful resolve, lightning_storm.c:219).*
  2. [Activate] Destroys all Spells and Traps your opponent controls, face-up or face-down. Only available if you control no face-up cards (excluding this spell). Once per turn, shared with option 1. *(once per turn)* — *No cost. Same control condition as option 1. Once per turn through EffectOpt.*
- **Differs from print:**
  - Mode choice is a player choice only on the player's own turn when both options have targets (A = monsters, B = Spells/Traps; lightning_storm.c:130-160). In all other cases the code picks automatically: monsters if any exist, otherwise Spells/Traps (lightning_storm.c:162-169).
  - With no targets at all, the mode defaults to monsters and destroys nothing (lightning_storm.c:168-169).
  - The 'no face-up cards' check counts an Attack Position monster as face-up even though it has isFaceUp = 0 (lightning_storm.c:34-47), and a face-down Set monster does not block activation.
- **Suggestion:** If you control no face-up cards, once per turn: destroy all Attack Position monsters your opponent controls.
  - New text: “If you control no face-up cards, once per turn: destroy all Attack Position monsters your opponent controls.”
  - Skeleton: **ACTIVATE** → `DESTROY(who=OPP, zone=MONSTERS, count=ALL, pick=False, {position=ATTACK})` — missing: (1) Filter for Attack Position (v1 filter has face_up_only only). (2) Activation condition 'you control no face-up cards' (no condition field). (3) Once per turn (ACTIVATE has no built-in limit).
  - Dropped: Mode 2: destroy all Spells and Traps your opponent controls (the other half of a choose-one menu)
  - Spin-off: New Spell: destroy all Spells and Traps your opponent controls (expressible now as DESTROY who OPP zone SPELL_TRAP count ALL).
  - Why: Choose-one menu: I kept the monster-destruction mode as the bigger removal and the card's main line. The Spell/Trap mode is a clean spin-off.
  - Notes: Research: the mode is a player choice only on your own turn when both options have targets; otherwise it is automatic. Research: an Attack Position monster counts as face-up for the no-face-up check. Which mode to keep is a design call; the Spell/Trap mode is the one that is expressible today.

### 1004 — Pot of Avarice

`POT_OF_AVARICE` · Spell (subtype unknown) · **Already one effect**

- **In-game now (1):**
  1. [Activate] Shuffles the 5 most recently added monsters from your GY into your Deck (automatic, not chosen by the player), then draws 2 cards. The spell is sent to the GY afterwards. — *Requires at least 5 monsters in your GY and the expanded graveyard to be enabled (CanActivatePotOfAvarice returns FALSE otherwise). No cost. Can be chain-negated by traps (Duel_TryResolveSpellThroughTraps, pot_of_avarice.c:136).*
- **Differs from print:**
  - 'Target 5 monsters' is not a player selection. The code takes the 5 highest-index monsters in your GY, which are the most recently appended (pot_of_avarice.c:70-84; GraveyardExpand_PushFixed appends at expanded_graveyard.c:141-168).
  - Non-monster cards in the GY are skipped when picking the 5 (pot_of_avarice.c:20-26, :76-78).
  - The 5 monsters are returned into the undrawn part of the Deck and the Deck is shuffled (pot_of_avarice.c:56-67, :105). They are not placed on top.
- **Suggestion:** Shuffle 5 monsters from your GY into your Deck, then draw 2 cards.
  - New text: “Target 5 monsters in your GY; shuffle them into your Deck, then draw 2 cards.”
  - Skeleton: **ACTIVATE** → `SHUFFLE_INTO_DECK(who=SELF, zone=GRAVEYARD, count=5, pick=True, {card_kind=MONSTER})` → `DRAW(who=SELF, count=2)` — missing: (1) No action that returns GY cards to the Deck (SHUFFLE_INTO_DECK is not in v1). (2) Gating on the expanded graveyard option (research: CanActivate requires it and 5+ monsters in GY).
  - Why: One effect, and it already works. It is the card's draw engine and matches the printed text except for the automatic pick.
  - Notes: Research: the code auto-picks the 5 most recent monsters (pick=true is the printed choice). Returned cards go into the undrawn Deck, not on top, and the Deck is shuffled.

### 1006 — Maxx C

`MAXX_C` · Effect Monster · **One effect today — swap suggested**

- **In-game now (1):**
  1. [Other] Selecting this card in your hand sends it from hand to the GY. Nothing else happens; the draw that the printed text describes is not implemented. — *Cost: the card itself, sent from hand to GY. Only the card in the active duelist's hand is checked (maxx_c.c:29-37). No once-per-turn check.*
- **Differs from print:**
  - The draw-1-each-time-opponent-Special-Summons effect is not implemented. No Special Summon hook references MAXX_C; the only references are maxx_c.c, code_8043EF4_hooks.c:675 and monster_effect_hooks.c:3920.
  - Once per turn is not enforced (TryActivateMAXX_CFromHand has no usage check, maxx_c.c:39-59; the code comment says 'hook + simple turn flag when one exists').
  - Field activation is not possible: CanActivateMAXX_C always returns FALSE (maxx_c.c:15-22), and the card is not in the field exception list (monster_effect_hooks.c:2339).
- **Suggestion:** Send this card from your hand to the GY: this turn, each time your opponent Special Summons monster(s), draw 1 card. Once per turn.
  - New text: “Send this card from your hand to the GY: this turn, draw 1 card each time your opponent Special Summons. Once per turn.”
  - Skeleton: **ON_OPP_SUMMON** → `DRAW(who=SELF, count=1)` — missing: (1) ON_OPP_SUMMON trigger: v1 triggers cover this card's own summons only. (2) Hand activation with a send-self-to-GY cost (HAND_ACTIVATE is not in v1). (3) 'This turn' duration (v1 excludes delayed effects).
  - Why: The draw on the opponent's Special Summon is the printed effect. The current stub discards the card for nothing, so the draw is the effect to build.
  - Notes: Research: no Special Summon hook references MAXX_C; field activation is blocked (CanActivate always FALSE). The 'during either player's turn' window is not checked in code. The stub's discard path is the only working behaviour and it gives the player nothing.

### 1007 — Toadally Awesome

`TOADALLY_AWESOME` · Xyz Monster · **Split (2 → 1)**

- **Summon procedure:** Xyz Summon using 2 Level 2 Aqua-Type monsters (printed). No custom procedure found in src_custom; relies on the engine's Xyz rules (not verified here).
- **In-game now (2):**
  1. [Effect menu] Effect-menu ignition: Special Summons 1 Frog monster from your Deck (first match in Deck order; Frog the Jam excluded). Costs nothing and does not detach Xyz Material. Used only if a Frog can be Special Summoned; otherwise effect 2 is used. — *Needs an empty monster zone and no Archlord Kristya Special Summon lock. No cost. No phase check in code (CanActivateTOADALLY_AWESOME, toadally_awesome.c:201-221).*
  2. [Effect menu] When no Frog can be Special Summoned, you pay a cost (send 1 Aqua monster from hand, or a face-up Aqua you control other than this card, to the GY), then destroy 1 card your opponent controls. You choose the target with the cursor; the CPU picks the first valid target in row order. — *Cost: 1 Aqua monster from hand (hand preferred) or face-up field, not this card. Cost is paid before the destroy and is not refunded if the target is blocked. Requires at least 1 opponent non-god card on the monster row or Spell/Trap row. No once-per-turn check in code.*
- **Differs from print:**
  - Standby Phase timing and the 'detach 1 Xyz Material' cost are not implemented; effect 1 can be used at any phase (toadally_awesome.c:201-221). Xyz material handling is not referenced in this file.
  - Effect 2 (send Aqua, destroy 1 opponent card) is not printed. It is a code-only replacement for the printed counter effect.
  - The printed counter (during either player's turn, respond to an opponent's Spell/Trap or monster effect: send Aqua, negate, destroy, may Set) is not implemented: no negation hook exists for this card.
  - 'If this card is sent to the GY: add 1 WATER monster from your GY to hand' is not implemented: no code outside toadally_awesome.c references it.
  - …and 2 more (see research data).
- **Suggestion:** Standby Phase, once per turn: detach 1 Xyz Material and Special Summon 1 Frog from your Deck.
  - New text: “Once per turn, Standby Phase: detach 1 Xyz Material; Special Summon 1 Frog from your Deck.”
  - Skeleton: **ON_STANDBY** → `SPECIAL_SUMMON(from=DECK, count=1, cost=DETACH_1_XYZ_MATERIAL, {card_kind=MONSTER, name_contains=Frog})` — missing: (1) Cost: detach 1 Xyz Material (costs other than LP are not in v1). (2) Once per turn is not built in to ON_STANDBY (only IGNITION has one). (3) Frog the Jam exclusion (in code) needs a card-ID exclusion filter.
  - Dropped: Effect-menu IGNITION (not printed, works today): when no Frog is available, send 1 Aqua as a cost, then destroy 1 card the opponent controls; Counter: when the opponent activates a Spell/Trap or monster effect, send 1 Aqua to the GY, negate it, destroy it, and you may Set it (not implemented); If sent to the GY: add 1 WATER monster from your GY to hand (not implemented)
  - Spin-off: New Aqua with the negate-and-destroy counter (needs a monster-effect activation trigger and a cost in v1).
  - Why: The Frog Special Summon on Standby is the printed core and the Frog archetype support. The counter and GY add are not implemented and need new triggers and costs.
  - Notes: Xyz Summon (2 Level 2 Aqua) is a summon procedure, kept as is. Research: the current Frog effect works at any phase, with no detach cost and no once-per-turn check. Printed Standby timing and the detach are missing today.

