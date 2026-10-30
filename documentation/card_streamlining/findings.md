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
