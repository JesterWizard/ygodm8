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
