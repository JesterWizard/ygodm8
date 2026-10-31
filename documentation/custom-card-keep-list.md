# Custom Card Keep List (Pre-GX Era)

Curated subset of the **1,287-card custom trunk** (IDs 801+). The keep list now follows one rule: a custom card stays only if its first TCG print predates **The Lost Millennium** (released 2005-06-01), the first set with Elemental HEROs. Everything else stays in the manifest but is trimmed from the build's trunk, shop and card tables.

---

## Index

- [Introduction](#introduction)
- [Plan](#plan)
  - [Summary](#summary)
  - [Policy](#policy)
  - [Changing the list](#changing-the-list)
  - [Unsure entries](#unsure-entries)
- [Kept list by type](#kept-list-by-type)
- [Code Locations](#code-locations)
- [TODO](#todo)
- [Limitations & Bugs](#limitations--bugs)

---

## Introduction

The custom trunk has 1,287 cards in `tools/card_data_manifest.json` (manifest index 801 onward). The earlier hand-picked list (207 cards, 2026-09-04) had no reproducible rule behind it. This list replaces it with a mechanical rule based on release era, so the answer to "is this card in the build?" is always one lookup in `documentation/card_streamlining/era_classification.json`.

Design goal: one classification file, one keep rule, one command to rebuild. Cards that predate the GX era stay in, including ones with no effect code yet. Those cards are now kept on purpose, so the old "excluded (unwired)" group no longer exists.

Machine-readable list: [`tools/custom_card_keep_list.json`](../tools/custom_card_keep_list.json). Classification: [`documentation/card_streamlining/era_classification.json`](card_streamlining/era_classification.json).

---

## Plan

### Summary

| Metric | Count |
|--------|------:|
| Custom trunk total | 1287 |
| **Keep** (`era` = `PRE_GX`) | 352 |
| **Trimmed** (`GX_OR_LATER` or `NO_TCG`) | 935 |
| Unsure entries (default call applied, see below) | 57 |

Build result with the keep list on (default): `NUM_TOTAL_CARDS` = `0x0481` (1153 = IDs `0x0000`–`0x0320` + 352 kept custom cards at `0x0321`–`0x0480`), `NUM_CUSTOM_TRUNK_CARDS` = 352.

### Policy

1. **Keep** — the card's earliest TCG (English) print is before 2005-06-01. Any product counts: booster, starter or structure deck, tin, promo, video-game promo, tournament pack, movie pack.
2. **Trim** — first print on or after 2005-06-01 (The Lost Millennium and later), or never printed as a real card (`NO_TCG`: anime-only, manga-only, video-game-only, or invented for this ROM hack).
3. **No hand exceptions.** Archetype caps, the unwired-exclusion list and the Morphtronic cut from the 2026-09-04 trim are gone. An unwired pre-GX card is kept.
4. **Earliest print wins.** A card printed early and reprinted later counts as pre-GX.

The `policy` string in the JSON repeats rule 1. `exclude_consts` is empty.

### Changing the list

1. Edit `era` (and, if needed, `unsure`) for the card in `documentation/card_streamlining/era_classification.json`. Valid `era` values: `PRE_GX`, `GX_OR_LATER`, `NO_TCG`. Only `PRE_GX` is kept.
2. Regenerate `tools/custom_card_keep_list.json`: set `keep_consts` to every `PRE_GX` entry in manifest order, then update `groups.pre_gx`, `counts` and `generated`. There is no generator script yet (see [TODO](#todo)), so this step is manual.
3. Run `make`. The Makefile reruns `python3 tools/add_card_art.py --card-ids` (`CARD_IDS_STAMP`), which writes `include/constants/card_ids.h` and `custom_card_removed_stubs.h`. It then runs `--art-only` and `--skip-art`, which rewrite the card tables. Do not hand-edit those generated files.

To build the full manifest instead (about 2,088 cards): `make CUSTOM_CARD_KEEP_LIST=0`.

### Unsure entries

These 57 cards were classified from memory of TCG release history and carry `"unsure": true`. The `era` value in the file is the default call, and it is what the keep list uses today. Change the `era` value in `era_classification.json` to overrule it.

| Index | Const | Name | Default call |
|------:|-------|------|--------------|
| 805 | `PALADIN_OF_WHITE_DRAGON` | Paladin Of White Dragon | keep (`PRE_GX`) |
| 806 | `CARD_OF_DEMISE` | Card Of Demise | trim (`GX_OR_LATER`) |
| 830 | `ANCIENT_RULES` | Ancient Rules | keep (`PRE_GX`) |
| 832 | `SEAL_OF_ORICHALCOS` | Seal of Orichalcos | keep (`PRE_GX`) |
| 843 | `GUARDIAN_TREASURE` | Guardian Treasure | keep (`PRE_GX`) |
| 979 | `SPIRIT_OF_THE_POT_OF_GREED` | Spirit of the Pot of Greed | keep (`PRE_GX`) |
| 1017 | `HARPIE_LADY_1` | Harpie Lady 1 | keep (`PRE_GX`) |
| 1018 | `HARPIE_LADY_2` | Harpie Lady 2 | keep (`PRE_GX`) |
| 1019 | `HARPIE_LADY_3` | Harpie Lady 3 | keep (`PRE_GX`) |
| 1020 | `SPELL_ECONOMICS` | Spell Economics | keep (`PRE_GX`) |
| 1024 | `LEVEL_LIMIT_AREA_A` | Level Limit - Area A | trim (`GX_OR_LATER`) |
| 1027 | `BLOWBACK_DRAGON` | Blowback Dragon | trim (`GX_OR_LATER`) |
| 1028 | `CHAOS_COMMAND_MAGICIAN` | Chaos Command Magician | keep (`PRE_GX`) |
| 1033 | `AUTONOMOUS_ACTION_UNIT` | Autonomous Action Unit | keep (`PRE_GX`) |
| 1119 | `THE_TRICKY` | The Tricky | keep (`PRE_GX`) |
| 1140 | `ATTACK_GUIDANCE_ARMOR` | Attack Guidance Armor | keep (`PRE_GX`) |
| 1158 | `BURDEN_OF_THE_MIGHTY` | Burden of the Mighty | keep (`PRE_GX`) |
| 1160 | `CANNONBALL_SPEAR_SHELLFISH` | Cannonball Spear Shellfish | keep (`PRE_GX`) |
| 1161 | `CELESTIAL_SWORD_EATOS` | Celestial Sword - Eatos | trim (`GX_OR_LATER`) |
| 1169 | `CONTINUOUS_DESTRUCTION_PUNCH` | Continuous Destruction Punch | keep (`PRE_GX`) |
| 1180 | `DARK_BLADE_THE_DRAGON_KNIGHT` | Dark Blade the Dragon Knight | keep (`PRE_GX`) |
| 1225 | `DIVINE_SERPENT_GEH` | Divine Serpent Geh | keep (`PRE_GX`) |
| 1232 | `DOPPELGANGER` | Doppelganger | keep (`PRE_GX`) |
| 1244 | `FUSION_GATE` | Fusion Gate | keep (`PRE_GX`) |
| 1249 | `GRANMARG_THE_ROCK_MONARCH` | Granmarg the Rock Monarch | keep (`PRE_GX`) |
| 1250 | `GREEN_GADGET` | Green Gadget | keep (`PRE_GX`) |
| 1252 | `GUARDIAN_DREADSCYTHE` | Guardian Dreadscythe | trim (`GX_OR_LATER`) |
| 1266 | `KING_OF_THE_SWAMP` | King of the Swamp | trim (`GX_OR_LATER`) |
| 1269 | `LAST_TURN` | Last Turn | keep (`PRE_GX`) |
| 1271 | `LEGENDARY_FLAME_LORD` | Legendary Flame Lord | trim (`GX_OR_LATER`) |
| 1276 | `LEKUNGA` | Lekunga | keep (`PRE_GX`) |
| 1292 | `MAZERA_DEVILLE` | Mazera DeVille | keep (`PRE_GX`) |
| 1294 | `METEORAIN` | Meteorain | trim (`GX_OR_LATER`) |
| 1300 | `MORALE_BOOST` | Morale Boost | keep (`PRE_GX`) |
| 1326 | `RED_GADGET` | Red Gadget | keep (`PRE_GX`) |
| 1356 | `THE_CREATOR` | The Creator | keep (`PRE_GX`) |
| 1357 | `THE_CREATOR_INCARNATE` | The Creator Incarnate | keep (`PRE_GX`) |
| 1364 | `THESTALOS_THE_FIRESTORM_MONARCH` | Thestalos the Firestorm Monarch | keep (`PRE_GX`) |
| 1372 | `TRAP_DUSTSHOOT` | Trap Dustshoot | keep (`PRE_GX`) |
| 1389 | `WHITE_DRAGON_RITUAL` | White Dragon Ritual | keep (`PRE_GX`), paired with Paladin Of White Dragon (its Ritual Spell) |
| 1392 | `YELLOW_GADGET` | Yellow Gadget | keep (`PRE_GX`) |
| 1587 | `TRIANGLE_ECSTASY_SPARK` | Triangle Ecstasy Spark | keep (`PRE_GX`) |
| 1811 | `BIG_EVOLUTION_PILL` | Big Evolution Pill | trim (`GX_OR_LATER`) |
| 1839 | `FLAME_RULER` | Flame Ruler | keep (`PRE_GX`) |
| 1862 | `MAGICAL_MARIONETTE` | Magical Marionette | trim (`GX_OR_LATER`) |
| 1929 | `WARRIOR_OF_ATLANTIS` | Warrior of Atlantis | keep (`PRE_GX`) |
| 1934 | `A_CAT_OF_ILL_OMEN` | A Cat of Ill Omen | keep (`PRE_GX`) |
| 1946 | `AMAZONESS_FIGHTING_SPIRIT` | Amazoness Fighting Spirit | keep (`PRE_GX`) |
| 1954 | `AMAZONESS_SPELLCASTER` | Amazoness Spellcaster | keep (`PRE_GX`) |
| 1963 | `AN_OWL_OF_LUCK` | An Owl of Luck | keep (`PRE_GX`) |
| 1978 | `DRAMATIC_RESCUE` | Dramatic Rescue | keep (`PRE_GX`) |
| 1979 | `FORGOTTEN_TEMPLE_OF_THE_DEEP` | Forgotten Temple of the Deep | keep (`PRE_GX`) |
| 1987 | `FOG_KING` | Fog King | trim (`GX_OR_LATER`) |
| 2004 | `GRAVEKEEPERS_PRIESTESS` | Gravekeeper's Priestess | trim (`GX_OR_LATER`) |
| 2019 | `INFERNO_FIRE_BLAST` | Inferno Fire Blast | keep (`PRE_GX`) |
| 2054 | `RITE_OF_SPIRIT` | Rite of Spirit | keep (`PRE_GX`) |
| 2057 | `SALVAGE` | Salvage | keep (`PRE_GX`) |

---

## Kept list by type

Type comes from the manifest `color` field: `SPELL_CARD` is Spell, `TRAP_CARD` is Trap, every other color is Monster. Entries are in manifest order, which is also ID order. Each ID is the value in `include/constants/card_ids.h`.

### Monster (170)

- `0x0321` `SORCERER_OF_DARK_MAGIC` — Sorcerer of Dark Magic
- `0x0323` `MAGICIANS_VALKYRIA` — Magician's Valkyria
- `0x0324` `BLUE_EYES_SHINING_DRAGON` — Blue-Eyes Shining Dragon
- `0x0325` `PALADIN_OF_WHITE_DRAGON` — Paladin Of White Dragon
- `0x0329` `SPELL_CANCELLER` — Spell Canceller
- `0x032B` `COPYCAT` — Copycat
- `0x032D` `KAIBAMAN` — Kaibaman
- `0x0331` `ST_JOAN` — St Joan
- `0x0335` `RARE_METAL_DRAGON` — Rare Metal Dragon
- `0x0337` `OBNOXIOUS_CELTIC_GUARDIAN` — Obnoxious Celtic Guardian
- `0x033E` `FAMILIAR_KNIGHT` — Familiar Knight
- `0x0340` `SPEAR_DRAGON` — Spear Dragon
- `0x0342` `BOWGANIAN` — Bowganian
- `0x0344` `CATS_EAR_TRIBE` — Cat's Ear Tribe
- `0x0345` `CURE_MERMAID` — Cure Mermaid
- `0x0346` `DES_KOALA` — Des Koala
- `0x034A` `MAD_SWORD_BEAST` — Mad Sword Beast
- `0x034C` `LUSTER_DRAGON` — Luster Dragon
- `0x034D` `MYSTICAL_SHINE_BALL` — Mystical Shine Ball
- `0x034F` `HAYABUSA_KNIGHT` — Hayabusa Knight
- `0x0357` `SOLAR_FLARE_DRAGON` — Solar Flare Dragon
- `0x0358` `YATA_GARASU` — Yata-Garasu
- `0x035C` `MARAUDING_CAPTAIN` — Marauding Captain
- `0x0361` `KAISER_GLIDER` — Kaiser Glider
- `0x0362` `PIRANHA_ARMY` — Piranha Army
- `0x0363` `MOISTER_CREATURE` — Moister Creature
- `0x0364` `WHITE_MAGICIAN_PIKERU` — White Magician Pikeru
- `0x0365` `EBON_MAGICIAN_CURRAN` — Ebon Magician Curran
- `0x0366` `WEATHER_REPORT` — Weather Report
- `0x0367` `WARRIOR_OF_ZERA` — Warrior of Zera
- `0x036B` `SWIFT_GAIA_THE_FIERCE_KNIGHT` — Swift Gaia The Fierce Knight
- `0x036E` `NIGHTMARE_HORSE` — Nightmare Horse
- `0x036F` `VAMPIRE_BABY` — Vampire Baby
- `0x0371` `TERRORKING_SALMON` — Terrorking Salmon
- `0x0372` `SASUKE_SAMURAI` — Sasuke Samurai
- `0x0373` `MARYOKUTAI` — Maryokutai
- `0x0374` `MERMAID_KNIGHT` — Mermaid Knight
- `0x0375` `MEFIST_THE_INFERNAL_GENERAL` — Mefist The Infernal General
- `0x0376` `GUARDIAN_ANGEL_JOAN` — Guardian Angel Joan
- `0x0377` `PETEN_THE_DARK_CLOWN` — Peten The Dark Clown
- `0x037A` `GILASAURUS` — Gilasaurus
- `0x037E` `AIRKNIGHT_PARSHATH` — Airknight Parshath
- `0x037F` `AMPHIBIOUS_BUGROTH_MK_3` — Amphibious Bugroth MK-3
- `0x0380` `BLACK_TYRANNO` — Black Tyranno
- `0x0386` `DARK_DRICERATOPS` — Dark Driceratops
- `0x0388` `GREAT_MAJU_GARZETT` — Great Maju Garzett
- `0x038F` `STEALTH_BIRD` — Stealth Bird
- `0x0390` `NEEDLE_BURROWER` — Needle Burrower
- `0x0391` `KA_2_DES_SCISSORS` — KA-2 Des Scissors
- `0x0393` `GREN_MAJU_DA_EIZA` — Gren Maju Da Eiza
- `0x0395` `REAPER_ON_THE_NIGHTMARE` — Reaper on the Nightmare
- `0x0397` `MATAZA_THE_ZAPPER` — Mataza the Zapper
- `0x0398` `DOUBLE_COSTON` — Double Coston
- `0x039A` `TYRANT_DRAGON` — Tyrant Dragon
- `0x039C` `ABSORBING_KID_FROM_THE_SKY` — Absorbing Kid from the Sky
- `0x039D` `ARSENAL_BUG` — Arsenal Bug
- `0x039F` `BATTLE_FOOTBALLER` — Battle Footballer
- `0x03A0` `DANCING_FAIRY` — Dancing Fairy
- `0x03A1` `SPIRIT_OF_THE_BREEZE` — Spirit of the Breeze
- `0x03A3` `GOBLIN_KING` — Goblin King
- `0x03A4` `GRANADORA` — Granadora
- `0x03A5` `HYPER_HAMMERHEAD` — Hyper Hammerhead
- `0x03A6` `GYAKU_GIRE_PANDA` — Gyaku-Gire Panda
- `0x03A8` `BERSERK_GORILLA` — Berserk Gorilla
- `0x03AB` `BURNING_ALGAE` — Burning Algae
- `0x03AC` `DARKLORD_MARIE` — Darklord Marie
- `0x03AD` `FENRIR` — Fenrir
- `0x03AE` `MAGICAL_MERCHANT` — Magical Merchant
- `0x03B0` `SPIRIT_REAPER` — Spirit Reaper
- `0x03B2` `TORPEDO_FISH` — Torpedo Fish
- `0x03B6` `SASUKE_SAMURAI_2` — Sasuke Samurai #2
- `0x03B7` `SASUKE_SAMURAI_3` — Sasuke Samurai #3
- `0x03B8` `SERVANT_OF_CATABOLISM` — Servant of Catabolism
- `0x03B9` `MAN_THRO_TRO` — Man-Thro-Thro
- `0x03BB` `SPIRIT_RYU` — Spirit Ryu
- `0x03BC` `AMAZONESS_TIGER` — Amazoness Tiger
- `0x03BE` `D_D_WARRIOR` — D.D. Warrior
- `0x03C0` `BREAKER_THE_MAGICAL_WARRIOR` — Breaker the Magical Warrior
- `0x03C1` `DES_KANGAROO` — Des Kangaroo
- `0x03C2` `DRILLAGO` — Drillago
- `0x03C6` `DICE_JAR` — Dice Jar
- `0x03C8` `JOWLS_OF_DARK_DEMISE` — Jowls of Dark Demise
- `0x03CA` `POSSESSED_DARK_SOUL` — Possessed Dark Soul
- `0x03CB` `ROYAL_KNIGHT` — Royal Knight
- `0x03CC` `THE_THING_IN_THE_CRATER` — The Thing in the Crater
- `0x03CE` `LESSER_FIEND` — Lesser Fiend
- `0x03CF` `SPIRIT_OF_THE_POT_OF_GREED` — Spirit of the Pot of Greed
- `0x03D0` `ZABORG_THE_THUNDER_MONARCH` — Zaborg the Thunder Monarch
- `0x03D2` `FIRE_PRINCESS` — Fire Princess
- `0x03D3` `INVADER_OF_THE_THRONE` — Invader of the Throne
- `0x03D5` `SPIRIT_CALLER` — Spirit Caller
- `0x03D9` `RYU_KISHIN_CLOWN` — Ryu-Kishin Clown
- `0x03DA` `DARK_DUST_SPIRIT` — Dark Dust Spirit
- `0x03DB` `GHOST_KNIGHT_OF_JACKAL` — Ghost Knight of Jackal
- `0x03DF` `MAJU_GARZETT` — Maju Garzett
- `0x03E2` `LEVIA_DRAGON_DAEDALUS` — Levia Dragon Daedalus
- `0x03E3` `THEBAN_NIGHTMARE` — Theban Nightmare
- `0x03E6` `MOBIUS_THE_FROST_MONARCH` — Mobius the Frost Monarch
- `0x03E7` `AMAZONESS_ARCHER` — Amazoness Archer
- `0x03E8` `HARPIE_LADY_1` — Harpie Lady 1
- `0x03E9` `HARPIE_LADY_2` — Harpie Lady 2
- `0x03EA` `HARPIE_LADY_3` — Harpie Lady 3
- `0x03EE` `CHAOS_COMMAND_MAGICIAN` — Chaos Command Magician
- `0x03F5` `DARK_MAGICIAN_OF_CHAOS` — Dark Magician of Chaos
- `0x03F6` `CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END` — Chaos Emperor Dragon - Envoy of the End
- `0x03F7` `BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING` — Black Luster Soldier - Envoy of the Beginning
- `0x03FA` `THE_TRICKY` — The Tricky
- `0x03FC` `ANDRO_SPHINX` — Andro Sphinx
- `0x03FF` `ARMED_DRAGON_LV3` — Armed Dragon LV3
- `0x0400` `ARMED_DRAGON_LV5` — Armed Dragon LV5
- `0x0401` `ARMED_DRAGON_LV7` — Armed Dragon LV7
- `0x0402` `ARMED_DRAGON_LV10` — Armed Dragon LV10
- `0x0404` `BIRDFACE` — Birdface
- `0x0407` `CANNONBALL_SPEAR_SHELLFISH` — Cannonball Spear Shellfish
- `0x040B` `DARK_BLADE_THE_DRAGON_KNIGHT` — Dark Blade the Dragon Knight
- `0x040F` `DIVINE_SERPENT_GEH` — Divine Serpent Geh
- `0x0410` `DON_ZALOOG` — Don Zaloog
- `0x0418` `GRANMARG_THE_ROCK_MONARCH` — Granmarg the Rock Monarch
- `0x0419` `GREEN_GADGET` — Green Gadget
- `0x041C` `GUARDIAN_EATOS` — Guardian Eatos
- `0x041D` `HORUS_THE_BLACK_FLAME_DRAGON_LV8` — Horus the Black Flame Dragon LV8
- `0x041E` `HORUS_THE_BLACK_FLAME_DRAGON_LV4` — Horus the Black Flame Dragon LV4
- `0x041F` `HORUS_THE_BLACK_FLAME_DRAGON_LV6` — Horus the Black Flame Dragon LV6
- `0x0420` `JOWGEN_THE_SPIRITUALIST` — Jowgen the Spiritualist
- `0x0421` `KING_DRAGUN` — King Dragun
- `0x0423` `KING_TIGER_WANGHU` — King Tiger Wanghu
- `0x0424` `LEKUNGA` — Lekunga
- `0x0427` `MAGICAL_SCIENTIST` — Magical Scientist
- `0x0429` `MANJU_OF_THE_TEN_THOUSAND_HANDS` — Manju of the Ten Thousand Hands
- `0x042A` `MARSHMALLON` — Marshmallon
- `0x042D` `MAZERA_DEVILLE` — Mazera DeVille
- `0x0430` `MOLTEN_ZOMBIE` — Molten Zombie
- `0x0437` `OJAMA_KING` — Ojama King
- `0x043A` `PROTECTOR_OF_THE_SANCTUARY` — Protector of the Sanctuary
- `0x043C` `RED_GADGET` — Red Gadget
- `0x043E` `ROYAL_MAGICAL_LIBRARY` — Royal Magical Library
- `0x0442` `SKILLED_DARK_MAGICIAN` — Skilled Dark Magician
- `0x0443` `SKILLED_WHITE_MAGICIAN` — Skilled White Magician
- `0x0446` `SPHINX_TELEIA` — Sphinx Teleia
- `0x044A` `THE_CREATOR` — The Creator
- `0x044B` `THE_CREATOR_INCARNATE` — The Creator Incarnate
- `0x044D` `THEINEN_THE_GREAT_SPHINX` — Theinen the Great Sphinx
- `0x044E` `THESTALOS_THE_FIRESTORM_MONARCH` — Thestalos the Firestorm Monarch
- `0x0451` `TORNADO_BIRD` — Tornado Bird
- `0x0453` `ULTIMATE_OBEDIENT_FIEND` — Ultimate Obedient Fiend
- `0x0454` `WATAPON` — Watapon
- `0x0457` `YELLOW_GADGET` — Yellow Gadget
- `0x045A` `BARRIER_STATUE_OF_THE_STORMWINDS` — Barrier Statue of the Stormwinds
- `0x045D` `FLAME_RULER` — Flame Ruler
- `0x0461` `MIRAGE_DRAGON` — Mirage Dragon
- `0x0462` `SILENT_MAGICIAN_LV4` — Silent Magician LV4
- `0x0463` `SILENT_MAGICIAN_LV8` — Silent Magician LV8
- `0x0464` `WARRIOR_OF_ATLANTIS` — Warrior of Atlantis
- `0x0466` `A_CAT_OF_ILL_OMEN` — A Cat of Ill Omen
- `0x0467` `AMAZONESS_SAGE` — Amazoness Sage
- `0x046A` `AN_OWL_OF_LUCK` — An Owl of Luck
- `0x046B` `CHARM_OF_SHABTI` — Charm of Shabti
- `0x046C` `BAZOO_THE_SOUL_EATER` — Bazoo the Soul-Eater
- `0x046F` `GRAVEKEEPERS_CANNONHOLDER` — Gravekeeper's Cannonholder
- `0x0470` `GRAVEKEEPERS_CHIEF` — Gravekeeper's Chief
- `0x0471` `GRAVEKEEPERS_CURSE` — Gravekeeper's Curse
- `0x0472` `GRAVEKEEPERS_GUARD` — Gravekeeper's Guard
- `0x0473` `GRAVEKEEPERS_SPEAR_SOLDIER` — Gravekeeper's Spear Soldier
- `0x0474` `GRAVEKEEPERS_SPY` — Gravekeeper's Spy
- `0x0475` `GRAVEKEEPERS_VASSAL` — Gravekeeper's Vassal
- `0x0477` `GRAVEKEEPERS_WATCHER` — Gravekeeper's Watcher
- `0x047C` `SILENT_SWORDSMAN_LV3` — Silent Swordsman LV3
- `0x047D` `SILENT_SWORDSMAN_LV5` — Silent Swordsman LV5
- `0x047E` `SILENT_SWORDSMAN_LV7` — Silent Swordsman LV7
- `0x0480` `WHITE_HORNED_DRAGON` — White-Horned Dragon

### Spell (114)

- `0x0326` `CARD_OF_SANCTITY` — Card Of Sanctity
- `0x0327` `SHIELD_AND_SWORD` — Shield And Sword
- `0x0328` `CHAIN_ENERGY` — Chain Energy
- `0x032A` `EXCHANGE` — Exchange
- `0x032C` `MAGE_POWER` — Mage Power
- `0x032F` `UNITED_WE_STAND` — United We Stand
- `0x0330` `WAVE_MOTION_CANNON` — Wave Motion Cannon
- `0x0332` `PYRAMID_OF_LIGHT` — Pyramid of Light
- `0x0333` `SOUL_EXCHANGE` — Soul Exchange
- `0x0334` `MYSTICAL_SPACE_TYPHOON` — Mystical Space Typhoon
- `0x0336` `DOUBLE_SUMMON` — Double Summon
- `0x033A` `COST_DOWN` — Cost Down
- `0x033B` `ANCIENT_RULES` — Ancient Rules
- `0x033D` `SEAL_OF_ORICHALCOS` — Seal of Orichalcos
- `0x033F` `RIRYOKU` — Riryoku
- `0x0341` `SAGES_STONE` — Sage's Stone
- `0x0343` `DARK_MAGIC_CURTAIN` — Dark Magic Curtain
- `0x0348` `GUARDIAN_TREASURE` — Guardian Treasure
- `0x034E` `GOBLIN_THIEF` — Goblin Thief
- `0x0351` `BLOCK_ATTACK` — Block Attack
- `0x0352` `DELINQUENT_DUO` — Delinquent Duo
- `0x0354` `METEOR_OF_DESTRUCTION` — Meteor of Destruction
- `0x0355` `TOLL` — Toll
- `0x0356` `RAIN_OF_MERCY` — Rain of Mercy
- `0x0359` `UPSTART_GOBLIN` — Upstart Goblin
- `0x035B` `RELOAD` — Reload
- `0x0369` `THOUSAND_ENERGY` — Thousand Energy
- `0x036A` `THE_DARK_DOOR` — The Dark Door
- `0x0370` `THE_FORCEFUL_SENTRY` — The Forceful Sentry
- `0x0378` `LIMITER_REMOVAL` — Limiter Removal
- `0x0384` `CARD_DESTRUCTION` — Card Destruction
- `0x0385` `DARK_ROOM_OF_NIGHTMARE` — Dark Room Of Nightmare
- `0x0387` `GRACEFUL_CHARITY` — Graceful Charity
- `0x0389` `TRIANGLE_POWER` — Triangle Power
- `0x038A` `TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE` — Twin Swords of Flashing Light - Tryce
- `0x038B` `THOUSAND_KNIVES` — Thousand Knives
- `0x038C` `SOUL_TAKER` — Soul Taker
- `0x0396` `NEGATIVE_ENERGY` — Negative Energy
- `0x0399` `PRECIOUS_CARDS_FROM_BEYOND` — Precious Cards From Beyond
- `0x039B` `FINAL_COUNTDOWN` — Final Countdown
- `0x039E` `BURNING_LAND` — Burning Land
- `0x03A7` `GRACEFUL_DICE` — Graceful Dice
- `0x03A9` `CHAOS_GREED` — Chaos Greed
- `0x03AA` `BOOK_OF_MOON` — Book of Moon
- `0x03AF` `RAREGOLD_ARMOR` — Raregold Armor
- `0x03B1` `THUNDER_CRASH` — Thunder Crash
- `0x03BA` `LEVEL_LIMIT_AREA_B` — Level Limit Area B
- `0x03BF` `CONFISCATION` — Confiscation
- `0x03C3` `DARK_SNAKE_SYNDROME` — Dark Snake Syndrome
- `0x03C5` `GRAVEKEEPERS_SERVANT` — Gravekeeper's Servant
- `0x03C7` `KNIGHTS_TITLE` — Knight's Title
- `0x03C9` `KISHIDO_SPIRIT` — Kishido Spirit
- `0x03CD` `CREATURE_SWAP` — Creature Swap
- `0x03D4` `THE_FLUTE_OF_SUMMONING_DRAGON` — The Flute of Summoning Dragon
- `0x03D6` `VENGEFUL_BOG_SPIRIT` — Vengeful Bog Spirit
- `0x03DC` `KAISER_COLOSSEUM` — Kaiser Colosseum
- `0x03DD` `NIGHTMARE_WHEEL` — Nightmare Wheel
- `0x03E1` `ECTOPLASMER` — Ectoplasmer
- `0x03E4` `BIG_BANG_SHOT` — Big Bang Shot
- `0x03E5` `POLYMERIZATION` — Polymerization
- `0x03EB` `SPELL_ECONOMICS` — Spell Economics
- `0x03EC` `THE_SANCTUARY_IN_THE_SKY` — The Sanctuary in the Sky
- `0x03EF` `BOOK_OF_LIFE` — Book of Life
- `0x03F0` `BOOK_OF_TAIYOU` — Book of Taiyou
- `0x03F1` `DE_FUSION` — De-Fusion
- `0x03F2` `DIFFUSION_WAVE_MOTION` — Diffusion Wave-Motion
- `0x03F3` `AUTONOMOUS_ACTION_UNIT` — Autonomous Action Unit
- `0x03F4` `A_LEGENDARY_OCEAN` — A Legendary Ocean
- `0x03F8` `FUSION_SAGE` — Fusion Sage
- `0x03F9` `PREMATURE_BURIAL` — Premature Burial
- `0x03FB` `TRIBUTE_DOLL` — Tribute Doll
- `0x0405` `BURDEN_OF_THE_MIGHTY` — Burden of the Mighty
- `0x0406` `CALL_OF_THE_MUMMY` — Call of the Mummy
- `0x0408` `COLD_WAVE` — Cold Wave
- `0x0409` `CONTINUOUS_DESTRUCTION_PUNCH` — Continuous Destruction Punch
- `0x040D` `DIFFERENT_DIMENSION_CAPSULE` — Different Dimension Capsule
- `0x040E` `DIMENSION_FUSION` — Dimension Fusion
- `0x0411` `DOUBLE_SPELL` — Double Spell
- `0x0414` `EMERGENCY_PROVISIONS` — Emergency Provisions
- `0x0417` `FUSION_GATE` — Fusion Gate
- `0x041A` `GROUND_COLLAPSE` — Ground Collapse
- `0x041B` `INSECT_IMITATION` — Insect Imitation
- `0x0425` `MAGICAL_DIMENSION` — Magical Dimension
- `0x0428` `MAGICAL_STONE_EXCAVATION` — Magical Stone Excavation
- `0x042B` `MASK_OF_DISPEL` — Mask of Dispel
- `0x042C` `MASK_OF_THE_ACCURSED` — Mask of the Accursed
- `0x042E` `METAMORPHOSIS` — Metamorphosis
- `0x042F` `MIRAGE_OF_NIGHTMARE` — Mirage of Nightmare
- `0x0431` `MONSTER_GATE` — Monster Gate
- `0x0432` `MONSTER_RECOVERY` — Monster Recovery
- `0x0433` `MORALE_BOOST` — Morale Boost
- `0x0434` `MYSTIK_WOK` — Mystik Wok
- `0x0435` `NECROVALLEY` — Necrovalley
- `0x0438` `PAINFUL_CHOICE` — Painful Choice
- `0x0439` `PANDEMONIUM` — Pandemonium
- `0x043F` `SCAPEGOAT` — Scapegoat
- `0x0440` `SHARE_THE_PAIN` — Share the Pain
- `0x0445` `SPELL_ABSORPTION` — Spell Absorption
- `0x0448` `STRAY_LAMBS` — Stray Lambs
- `0x044C` `THE_SHALLOW_GRAVE` — The Shallow Grave
- `0x0450` `TOON_WORLD` — Toon World
- `0x0455` `WHITE_DRAGON_RITUAL` — White Dragon Ritual
- `0x0456` `WILD_NATURES_RELEASE` — Wild Nature's Release
- `0x0458` `DARK_MAGIC_ATTACK` — Dark Magic Attack
- `0x0459` `TRIANGLE_ECSTASY_SPARK` — Triangle Ecstasy Spark
- `0x045E` `DRAGONS_MIRROR` — Dragon's Mirror
- `0x0465` `WEAPON_CHANGE` — Weapon Change
- `0x0468` `AMAZONESS_FIGHTING_SPIRIT` — Amazoness Fighting Spirit
- `0x0469` `AMAZONESS_SPELLCASTER` — Amazoness Spellcaster
- `0x0476` `INFERNO_FIRE_BLAST` — Inferno Fire Blast
- `0x0478` `REASONING` — Reasoning
- `0x047A` `ROYAL_TRIBUTE` — Royal Tribute
- `0x047B` `SALVAGE` — Salvage
- `0x047F` `TWISTER` — Twister

### Trap (68)

- `0x0322` `DECK_DESTRUCTION_VIRUS` — Deck Destruction Virus
- `0x032E` `ULTIMATE_OFFERING` — Ultimate Offering
- `0x0338` `MASK_OF_RESTRICT` — Mask of Restrict
- `0x0339` `FAIRY_BOX` — Fairy Box
- `0x033C` `MAGIC_JAMMER` — Magic Jammer
- `0x0347` `SKILL_DRAIN` — Skill Drain
- `0x0349` `JAR_OF_GREED` — Jar of Greed
- `0x034B` `OJAMA_TRIO` — Ojama Trio
- `0x0350` `MAGIC_CYLINDER` — Magic Cylinder
- `0x0353` `DRAINING_SHIELD` — Draining Shield
- `0x035A` `NEGATE_ATTACK` — Negate Attack
- `0x035D` `SECRET_BARREL` — Secret Barrel
- `0x035E` `ROBBIN_GOBLIN` — Robbin' Goblin
- `0x035F` `ROBBIN_ZOMBIE` — Robbin' Zombie
- `0x0360` `CALL_OF_THE_HAUNTED` — Call of the Haunted
- `0x0368` `TIME_SEAL` — Time Seal
- `0x036C` `SELF_DESTRUCT_BUTTON` — Self-Destruct Button
- `0x036D` `SKULL_INVITATION` — Skull Invitation
- `0x0379` `JUST_DESERTS` — Just Deserts
- `0x037B` `GRAVITY_BIND` — Gravity Bind
- `0x037C` `GIFT_OF_THE_MYSTICAL_ELF` — Gift Of The Mystical Elf
- `0x037D` `RECKLESS_GREED` — Reckless Greed
- `0x0381` `BLASTING_THE_RUINS` — Blasting The Ruins
- `0x0382` `CURSE_OF_DARKNESS` — Curse Of Darkness
- `0x0383` `COFFIN_SELLER` — Coffin Seller
- `0x038D` `SOLAR_RAY` — Solar Ray
- `0x038E` `SOLEMN_WISHES` — Solemn Wishes
- `0x0392` `IMPERIAL_ORDER` — Imperial Order
- `0x0394` `ROYAL_DECREE` — Royal Decree
- `0x03A2` `DROP_OFF` — Drop Off
- `0x03B3` `SEVEN_TOOLS_OF_THE_BANDIT` — Seven Tools of the Bandit
- `0x03B4` `RIVALRY_OF_WARLORDS` — Rivalry of Warlords
- `0x03B5` `RING_OF_DESTRUCTION` — Ring of Destruction
- `0x03BD` `BLAST_HELD_BY_A_TRIBUTE` — Blast Held by a Tribute
- `0x03C4` `JAR_ROBBER` — Jar Robber
- `0x03D1` `BOTTOMLESS_SHIFTING_SAND` — Bottomless Shifting Sand
- `0x03D7` `WALL_OF_REVEALING_LIGHT` — Wall of Revealing Light
- `0x03D8` `WORLD_SUPPRESSION` — World Suppression
- `0x03DE` `MIRROR_WALL` — Mirror Wall
- `0x03E0` `DUST_TORNADO` — Dust Tornado
- `0x03ED` `MIRROR_FORCE` — Mirror Force
- `0x03FD` `APPROPRIATE` — Appropriate
- `0x03FE` `ATTACK_GUIDANCE_ARMOR` — Attack Guidance Armor
- `0x0403` `ATTACK_AND_RECEIVE` — Attack and Receive
- `0x040A` `DAMAGE_POLARIZER` — Damage Polarizer
- `0x040C` `DES_COUNTERBLOW` — Des Counterblow
- `0x0412` `DRAGON_S_RAGE` — Dragon's Rage
- `0x0413` `DOPPELGANGER` — Doppelganger
- `0x0415` `FATAL_ABACUS` — Fatal Abacus
- `0x0416` `FORCED_REQUISITION` — Forced Requisition
- `0x0422` `LAST_TURN` — Last Turn
- `0x0426` `MAGICAL_HATS` — Magical Hats
- `0x0436` `NEEDLE_WALL` — Needle Wall
- `0x043B` `RAIGEKI_BREAK` — Raigeki Break
- `0x043D` `ROPE_OF_LIFE` — Rope of Life
- `0x0441` `SIXTH_SENSE` — Sixth Sense
- `0x0444` `SOLEMN_JUDGMENT` — Solemn Judgment
- `0x0447` `STAUNCH_DEFENDER` — Staunch Defender
- `0x0449` `STRONGHOLD_THE_MOVING_FORTRESS` — Stronghold the Moving Fortress
- `0x044F` `TORNADO_WALL` — Tornado Wall
- `0x0452` `TRAP_DUSTSHOOT` — Trap Dustshoot
- `0x045B` `BATTLE_MANIA` — Battle Mania
- `0x045C` `EXCHANGE_OF_THE_SPIRIT` — Exchange of the Spirit
- `0x045F` `MACRO_COSMOS` — Macro Cosmos
- `0x0460` `MAGICIANS_CIRCLE` — Magician's Circle
- `0x046D` `DRAMATIC_RESCUE` — Dramatic Rescue
- `0x046E` `FORGOTTEN_TEMPLE_OF_THE_DEEP` — Forgotten Temple of the Deep
- `0x0479` `RITE_OF_SPIRIT` — Rite of Spirit

---

## Code Locations

| Feature | Location | Description |
|--------|----------|-------------|
| Keep rule (data) | `documentation/card_streamlining/era_classification.json` | One entry per custom card: `index`, `const`, `name`, `era`, `unsure`. |
| Keep list (data) | `tools/custom_card_keep_list.json` | `keep_consts` drives the build. `groups` and `counts` are informational. |
| Keep list switch | `keep_list_enabled` in `tools/card_manifest.py` | Reads `YGO_CUSTOM_CARD_KEEP_LIST` (set from `CUSTOM_CARD_KEEP_LIST` in the Makefile). |
| Manifest filter | `filter_manifest_to_keep_list` in `tools/card_manifest.py` | Keeps vanilla cards plus `keep_consts`. Raises if a keep const is missing from the manifest. |
| Removed-card stubs | `render_removed_card_stub_header` and `removed_custom_card_consts` in `tools/card_manifest.py` | Writes `include/constants/custom_card_removed_stubs.h`: `#define NAME (0xE000 + N)` for each trimmed card. |
| Card ID output | `write_card_id_outputs` and `--card-ids` in `tools/add_card_art.py` | Writes `include/constants/card_ids.h` and the removed-stub header. |
| Build trigger | `CARD_IDS_STAMP` in `Makefile` | Reruns `add_card_art.py --card-ids` when the manifest, generator or keep JSON changes. |
| Voice clips | `load_removed_card_stubs` in `tools/generate_voices.py` | Maps each trimmed card to the `0xFFFF` no-card sentinel. An attack-card voice clip that names one is accepted, prints one note, and never triggers. |
| Effect-source excludes | `write_custom_card_keep_excludes_mk` in `tools/card_manifest.py` | Writes `CUSTOM_CARD_KEEP_EXCLUDE_SRCS`. Not called anywhere yet (see Limitations). |

---

## TODO

- [ ] Add a generator that builds `tools/custom_card_keep_list.json` from `era_classification.json`, so the regenerate step is one command.
- [ ] Review the 57 unsure entries against a card database before the next release of the list.
- [ ] Wire the kept pre-GX cards that have no effect code. A rough check by file name finds 32 kept cards with neither a dedicated `src_custom` effect file nor an `effect_scripts_manifest.json` entry. Shared hooks may cover some of them, so the count is approximate.
- [ ] Decide whether trimmed cards' effect files should drop out of the build. `write_custom_card_keep_excludes_mk` exists but nothing calls it.

---

## Limitations & Bugs

- **Save renumbering.** Custom card IDs are assigned in manifest order over the kept cards only, so each kept card now gets ID `0x0321 + position`. Saves made with the old 207-card build (`NUM_TOTAL_CARDS` `0x03F0`) point trunk cards at different cards. Those saves need a conversion or a fresh start.
- **Classification is from memory.** `era_classification.json` records `index`, `const`, `name`, `era` and `unsure` only. It has no set code or confidence field, so the source of each call is not recorded in the repo.
- **Trimmed effect code still compiles.** Effect files for trimmed cards stay in `src_custom/` and are built. Shared hooks reference the stub IDs in `custom_card_removed_stubs.h`, which keeps them compiling.
- **Debug menu names trimmed cards.** `src_custom/debug/debug_menu_deck.c` references 491 trimmed cards, plus a few more in `src_custom/debug/debug_menu_mechanics_layouts.c`, `src_custom/debug/debug_menu_mechanics_table.inc` and `src_custom/debug/debug_menu_timed_duel_layouts.c`. Those names resolve to `0xE000 +` stub IDs above `NUM_TOTAL_CARDS`.
- **Host test.** `tests/host/test_effect_skeleton_pilots.py::test_pilot_filters_name_only_kept_cards` fails because the Vision HERO Increase pilot filters on `Vision HERO`, and no kept card has that name.
- **`groups` is informational.** `groups.pre_gx` mirrors `keep_consts`. No tool reads it.
