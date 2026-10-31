# Custom Card Keep List (Pre-GX, GX, 5D's, ZEXAL and Arc-V Eras)

Curated subset of the **1,287-card custom trunk** (IDs 801+). The keep list follows one rule: a custom card stays if its era is `PRE_GX` (first TCG print before **The Lost Millennium**, 2005-06-01), its `series_era` is `GX` (first print from The Lost Millennium up to The Duelist Genesis, 2008-09-02), or its `series_era` is `FIVE_DS` (first English TCG print from The Duelist Genesis, 2008-09-02, up to before the first Xyz products, mid-2011), or its `series_era` is `ZEXAL` (first English TCG print from the first Xyz products, mid-2011, up to before Duelist Alliance, 2014-08), or its `series_era` is `ARC_V` (first English TCG print from Duelist Alliance, 2014-08, up to before the Link era, mid-2017). The GX era went back into the build on 2026-10-31, the 5D's era (`FIVE_DS`) went back on 2026-10-31 by designer decision, the ZEXAL era went back on 2026-10-31 by designer decision, and the Arc-V era went back on 2026-10-31 by designer request. Everything else stays in the manifest but is trimmed from the build's trunk, shop and card tables.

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

Design goal: one classification file, one keep rule, one command to rebuild. Cards in the PRE_GX, GX, 5D's, ZEXAL and Arc-V eras stay in, including ones with no effect code yet. Those cards are kept on purpose, so the old "excluded (unwired)" group no longer exists.

Machine-readable list: [`tools/custom_card_keep_list.json`](../tools/custom_card_keep_list.json). Classification: [`documentation/card_streamlining/era_classification.json`](card_streamlining/era_classification.json).

---

## Plan

### Summary

| Metric | Count |
|--------|------:|
| Custom trunk total | 1287 |
| **Keep** (`era` = `PRE_GX`, 352; or `series_era` = `GX`, 388; or `series_era` = `FIVE_DS`, 157; or `series_era` = `ZEXAL`, 57; or `series_era` = `ARC_V`, 89) | 1043 |
| **Trimmed** (`GX_OR_LATER` with another `series_era`, or `NO_TCG` outside the GX, 5D's, ZEXAL and Arc-V eras) | 244 |
| Unsure entries (default call applied, see below) | 57 |

Build result with the keep list on (default): `NUM_TOTAL_CARDS` = `0x0734` (1844 = IDs `0x0000`–`0x0320` + 1043 kept custom cards at `0x0321`–`0x0733`), `NUM_CUSTOM_CARDS` = `0x0413` (1043).

### Policy

1. **Keep** — the card's earliest TCG (English) print is before 2005-06-01. Any product counts: booster, starter or structure deck, tin, promo, video-game promo, tournament pack, movie pack.
2. **Keep (GX era)** — the card is not `PRE_GX` but its `series_era` is `GX`: first print from 2005-06-01 up to The Duelist Genesis (2008-09-02). `NO_TCG` cards are placed by the series they first appeared in, so a GX `NO_TCG` card is kept too.
3. **Keep (5D's era)** — the card is not `PRE_GX` but its `series_era` is `FIVE_DS`: first English TCG print from The Duelist Genesis (2008-09-02) up to before the first Xyz products (mid-2011). `NO_TCG` cards are placed by the series they first appeared in, so a 5D's `NO_TCG` card is kept too.
4. **Keep (ZEXAL era)** — the card is not `PRE_GX` but its `series_era` is `ZEXAL`: first English TCG print from the first Xyz products (mid-2011) up to before Duelist Alliance (2014-08). `NO_TCG` cards are placed by the series they first appeared in, so a ZEXAL `NO_TCG` card is kept too. (Designer decision, 2026-10-31.)
5. **Keep (Arc-V era)** — the card is not `PRE_GX` but its `series_era` is `ARC_V`: first English TCG print from Duelist Alliance (2014-08) up to before the Link era (mid-2017). `NO_TCG` cards are placed by the series they first appeared in, so an Arc-V `NO_TCG` card is kept too. (Designer request, 2026-10-31.)
6. **Trim** — every other card: first print on or after the Link era (mid-2017, VRAINS and later), or never printed as a real card outside the GX, 5D's, ZEXAL and Arc-V eras.
7. **No hand exceptions.** Archetype caps, the unwired-exclusion list and the Morphtronic cut from the 2026-09-04 trim are gone. An unwired pre-GX card is kept.
8. **Earliest print wins.** A card printed early and reprinted later counts as pre-GX.

The `policy` string in the JSON repeats rules 1 to 5. `exclude_consts` is empty.

### Changing the list

1. Edit `era` (and, if needed, `unsure`) for the card in `documentation/card_streamlining/era_classification.json`. Valid `era` values: `PRE_GX`, `GX_OR_LATER`, `NO_TCG`. `PRE_GX` is kept, and so is a non-`PRE_GX` card whose `series_era` is `GX`, `FIVE_DS`, `ZEXAL` or `ARC_V`.
2. Regenerate `tools/custom_card_keep_list.json`: set `keep_consts` to every kept entry (`PRE_GX`, plus `GX`, `FIVE_DS`, `ZEXAL` and `ARC_V` series) in manifest order, then update `groups.pre_gx`, `groups.gx`, `groups.five_ds`, `groups.zexal`, `groups.arc_v`, `counts` and `generated`. There is no generator script yet (see [TODO](#todo)), so this step is manual.
3. Run `make`. The Makefile reruns `python3 tools/add_card_art.py --card-ids` (`CARD_IDS_STAMP`), which writes `include/constants/card_ids.h` and `custom_card_removed_stubs.h`. It then runs `--art-only` and `--skip-art`, which rewrite the card tables. Do not hand-edit those generated files.

To build the full manifest instead (about 2,088 cards): `make CUSTOM_CARD_KEEP_LIST=0`.

### Unsure entries

These 57 cards were classified from memory of TCG release history and carry `"unsure": true`. The `era` value in the file is the default call, and it is what the keep list uses today. Change the `era` value in `era_classification.json` to overrule it.

| Index | Const | Name | Default call |
|------:|-------|------|--------------|
| 805 | `PALADIN_OF_WHITE_DRAGON` | Paladin Of White Dragon | keep (`PRE_GX`) |
| 806 | `CARD_OF_DEMISE` | Card Of Demise | keep (`GX_OR_LATER`, `ARC_V`) |
| 830 | `ANCIENT_RULES` | Ancient Rules | keep (`PRE_GX`) |
| 832 | `SEAL_OF_ORICHALCOS` | Seal of Orichalcos | keep (`PRE_GX`) |
| 843 | `GUARDIAN_TREASURE` | Guardian Treasure | keep (`PRE_GX`) |
| 979 | `SPIRIT_OF_THE_POT_OF_GREED` | Spirit of the Pot of Greed | keep (`PRE_GX`) |
| 1017 | `HARPIE_LADY_1` | Harpie Lady 1 | keep (`PRE_GX`) |
| 1018 | `HARPIE_LADY_2` | Harpie Lady 2 | keep (`PRE_GX`) |
| 1019 | `HARPIE_LADY_3` | Harpie Lady 3 | keep (`PRE_GX`) |
| 1020 | `SPELL_ECONOMICS` | Spell Economics | keep (`PRE_GX`) |
| 1024 | `LEVEL_LIMIT_AREA_A` | Level Limit - Area A | keep (`GX_OR_LATER`, `GX`) |
| 1027 | `BLOWBACK_DRAGON` | Blowback Dragon | keep (`GX_OR_LATER`, `GX`) |
| 1028 | `CHAOS_COMMAND_MAGICIAN` | Chaos Command Magician | keep (`PRE_GX`) |
| 1033 | `AUTONOMOUS_ACTION_UNIT` | Autonomous Action Unit | keep (`PRE_GX`) |
| 1119 | `THE_TRICKY` | The Tricky | keep (`PRE_GX`) |
| 1140 | `ATTACK_GUIDANCE_ARMOR` | Attack Guidance Armor | keep (`PRE_GX`) |
| 1158 | `BURDEN_OF_THE_MIGHTY` | Burden of the Mighty | keep (`PRE_GX`) |
| 1160 | `CANNONBALL_SPEAR_SHELLFISH` | Cannonball Spear Shellfish | keep (`PRE_GX`) |
| 1161 | `CELESTIAL_SWORD_EATOS` | Celestial Sword - Eatos | keep (`GX_OR_LATER`, `GX`) |
| 1169 | `CONTINUOUS_DESTRUCTION_PUNCH` | Continuous Destruction Punch | keep (`PRE_GX`) |
| 1180 | `DARK_BLADE_THE_DRAGON_KNIGHT` | Dark Blade the Dragon Knight | keep (`PRE_GX`) |
| 1225 | `DIVINE_SERPENT_GEH` | Divine Serpent Geh | keep (`PRE_GX`) |
| 1232 | `DOPPELGANGER` | Doppelganger | keep (`PRE_GX`) |
| 1244 | `FUSION_GATE` | Fusion Gate | keep (`PRE_GX`) |
| 1249 | `GRANMARG_THE_ROCK_MONARCH` | Granmarg the Rock Monarch | keep (`PRE_GX`) |
| 1250 | `GREEN_GADGET` | Green Gadget | keep (`PRE_GX`) |
| 1252 | `GUARDIAN_DREADSCYTHE` | Guardian Dreadscythe | trim (`GX_OR_LATER`, `VRAINS_LATER`) |
| 1266 | `KING_OF_THE_SWAMP` | King of the Swamp | keep (`GX_OR_LATER`, `GX`) |
| 1269 | `LAST_TURN` | Last Turn | keep (`PRE_GX`) |
| 1271 | `LEGENDARY_FLAME_LORD` | Legendary Flame Lord | keep (`GX_OR_LATER`, `GX`) |
| 1276 | `LEKUNGA` | Lekunga | keep (`PRE_GX`) |
| 1292 | `MAZERA_DEVILLE` | Mazera DeVille | keep (`PRE_GX`) |
| 1294 | `METEORAIN` | Meteorain | keep (`GX_OR_LATER`, `GX`) |
| 1300 | `MORALE_BOOST` | Morale Boost | keep (`PRE_GX`) |
| 1326 | `RED_GADGET` | Red Gadget | keep (`PRE_GX`) |
| 1356 | `THE_CREATOR` | The Creator | keep (`PRE_GX`) |
| 1357 | `THE_CREATOR_INCARNATE` | The Creator Incarnate | keep (`PRE_GX`) |
| 1364 | `THESTALOS_THE_FIRESTORM_MONARCH` | Thestalos the Firestorm Monarch | keep (`PRE_GX`) |
| 1372 | `TRAP_DUSTSHOOT` | Trap Dustshoot | keep (`PRE_GX`) |
| 1389 | `WHITE_DRAGON_RITUAL` | White Dragon Ritual | keep (`PRE_GX`), paired with Paladin Of White Dragon (its Ritual Spell) |
| 1392 | `YELLOW_GADGET` | Yellow Gadget | keep (`PRE_GX`) |
| 1587 | `TRIANGLE_ECSTASY_SPARK` | Triangle Ecstasy Spark | keep (`PRE_GX`) |
| 1811 | `BIG_EVOLUTION_PILL` | Big Evolution Pill | keep (`GX_OR_LATER`, `GX`) |
| 1839 | `FLAME_RULER` | Flame Ruler | keep (`PRE_GX`) |
| 1862 | `MAGICAL_MARIONETTE` | Magical Marionette | keep (`GX_OR_LATER`, `GX`) |
| 1929 | `WARRIOR_OF_ATLANTIS` | Warrior of Atlantis | keep (`PRE_GX`) |
| 1934 | `A_CAT_OF_ILL_OMEN` | A Cat of Ill Omen | keep (`PRE_GX`) |
| 1946 | `AMAZONESS_FIGHTING_SPIRIT` | Amazoness Fighting Spirit | keep (`PRE_GX`) |
| 1954 | `AMAZONESS_SPELLCASTER` | Amazoness Spellcaster | keep (`PRE_GX`) |
| 1963 | `AN_OWL_OF_LUCK` | An Owl of Luck | keep (`PRE_GX`) |
| 1978 | `DRAMATIC_RESCUE` | Dramatic Rescue | keep (`PRE_GX`) |
| 1979 | `FORGOTTEN_TEMPLE_OF_THE_DEEP` | Forgotten Temple of the Deep | keep (`PRE_GX`) |
| 1987 | `FOG_KING` | Fog King | keep (`GX_OR_LATER`, `GX`) |
| 2004 | `GRAVEKEEPERS_PRIESTESS` | Gravekeeper's Priestess | keep (`GX_OR_LATER`, `FIVE_DS`) |
| 2019 | `INFERNO_FIRE_BLAST` | Inferno Fire Blast | keep (`PRE_GX`) |
| 2054 | `RITE_OF_SPIRIT` | Rite of Spirit | keep (`PRE_GX`) |
| 2057 | `SALVAGE` | Salvage | keep (`PRE_GX`) |

---

## Kept list by type

Type comes from the manifest `color` field: `SPELL_CARD` is Spell, `TRAP_CARD` is Trap, every other color is Monster. Entries are in manifest order, which is also ID order. Each ID is the value in `include/constants/card_ids.h`.

### Monster (626)

- `0x0321` `SORCERER_OF_DARK_MAGIC` — Sorcerer of Dark Magic
- `0x0323` `MAGICIANS_VALKYRIA` — Magician's Valkyria
- `0x0324` `BLUE_EYES_SHINING_DRAGON` — Blue-Eyes Shining Dragon
- `0x0325` `PALADIN_OF_WHITE_DRAGON` — Paladin Of White Dragon
- `0x0329` `BLUE_EYES_CHAOS_MAX_DRAGON` — Blue-Eyes Chaos Max Dragon
- `0x032B` `SPELL_CANCELLER` — Spell Canceller
- `0x032D` `COPYCAT` — Copycat
- `0x032F` `KAIBAMAN` — Kaibaman
- `0x0333` `ST_JOAN` — St Joan
- `0x0337` `RARE_METAL_DRAGON` — Rare Metal Dragon
- `0x0339` `OBNOXIOUS_CELTIC_GUARDIAN` — Obnoxious Celtic Guardian
- `0x0340` `FAMILIAR_KNIGHT` — Familiar Knight
- `0x0342` `SPEAR_DRAGON` — Spear Dragon
- `0x0344` `BOWGANIAN` — Bowganian
- `0x0346` `CATS_EAR_TRIBE` — Cat's Ear Tribe
- `0x0347` `CURE_MERMAID` — Cure Mermaid
- `0x0348` `DES_KOALA` — Des Koala
- `0x034C` `MAD_SWORD_BEAST` — Mad Sword Beast
- `0x034E` `LUSTER_DRAGON` — Luster Dragon
- `0x034F` `MYSTICAL_SHINE_BALL` — Mystical Shine Ball
- `0x0351` `HAYABUSA_KNIGHT` — Hayabusa Knight
- `0x0359` `SOLAR_FLARE_DRAGON` — Solar Flare Dragon
- `0x035A` `YATA_GARASU` — Yata-Garasu
- `0x035E` `MARAUDING_CAPTAIN` — Marauding Captain
- `0x0363` `KAISER_GLIDER` — Kaiser Glider
- `0x0364` `PIRANHA_ARMY` — Piranha Army
- `0x0365` `MOISTER_CREATURE` — Moister Creature
- `0x0366` `WHITE_MAGICIAN_PIKERU` — White Magician Pikeru
- `0x0367` `EBON_MAGICIAN_CURRAN` — Ebon Magician Curran
- `0x0368` `WEATHER_REPORT` — Weather Report
- `0x0369` `WARRIOR_OF_ZERA` — Warrior of Zera
- `0x036D` `SWIFT_GAIA_THE_FIERCE_KNIGHT` — Swift Gaia The Fierce Knight
- `0x0370` `NIGHTMARE_HORSE` — Nightmare Horse
- `0x0371` `VAMPIRE_BABY` — Vampire Baby
- `0x0373` `TERRORKING_SALMON` — Terrorking Salmon
- `0x0374` `SASUKE_SAMURAI` — Sasuke Samurai
- `0x0375` `MARYOKUTAI` — Maryokutai
- `0x0376` `MERMAID_KNIGHT` — Mermaid Knight
- `0x0377` `MEFIST_THE_INFERNAL_GENERAL` — Mefist The Infernal General
- `0x0378` `GUARDIAN_ANGEL_JOAN` — Guardian Angel Joan
- `0x0379` `PETEN_THE_DARK_CLOWN` — Peten The Dark Clown
- `0x037C` `GILASAURUS` — Gilasaurus
- `0x0380` `AIRKNIGHT_PARSHATH` — Airknight Parshath
- `0x0381` `AMPHIBIOUS_BUGROTH_MK_3` — Amphibious Bugroth MK-3
- `0x0382` `BLACK_TYRANNO` — Black Tyranno
- `0x0383` `THE_AGENT_OF_CREATION_VENUS` — The Agent Of Creation - Venus
- `0x0389` `DARK_DRICERATOPS` — Dark Driceratops
- `0x038B` `GREAT_MAJU_GARZETT` — Great Maju Garzett
- `0x0392` `STEALTH_BIRD` — Stealth Bird
- `0x0393` `NEEDLE_BURROWER` — Needle Burrower
- `0x0394` `KA_2_DES_SCISSORS` — KA-2 Des Scissors
- `0x0396` `GREN_MAJU_DA_EIZA` — Gren Maju Da Eiza
- `0x0398` `REAPER_ON_THE_NIGHTMARE` — Reaper on the Nightmare
- `0x039A` `MATAZA_THE_ZAPPER` — Mataza the Zapper
- `0x039B` `DOUBLE_COSTON` — Double Coston
- `0x039D` `TYRANT_DRAGON` — Tyrant Dragon
- `0x039F` `ABSORBING_KID_FROM_THE_SKY` — Absorbing Kid from the Sky
- `0x03A0` `ARSENAL_BUG` — Arsenal Bug
- `0x03A2` `BATTLE_FOOTBALLER` — Battle Footballer
- `0x03A3` `DANCING_FAIRY` — Dancing Fairy
- `0x03A4` `SPIRIT_OF_THE_BREEZE` — Spirit of the Breeze
- `0x03A6` `GOBLIN_KING` — Goblin King
- `0x03A7` `GRANADORA` — Granadora
- `0x03A8` `HYPER_HAMMERHEAD` — Hyper Hammerhead
- `0x03A9` `GYAKU_GIRE_PANDA` — Gyaku-Gire Panda
- `0x03AB` `BERSERK_GORILLA` — Berserk Gorilla
- `0x03AE` `BURNING_ALGAE` — Burning Algae
- `0x03AF` `DARKLORD_MARIE` — Darklord Marie
- `0x03B0` `FENRIR` — Fenrir
- `0x03B1` `MAGICAL_MERCHANT` — Magical Merchant
- `0x03B3` `SPIRIT_REAPER` — Spirit Reaper
- `0x03B5` `TORPEDO_FISH` — Torpedo Fish
- `0x03B9` `SASUKE_SAMURAI_2` — Sasuke Samurai #2
- `0x03BA` `SASUKE_SAMURAI_3` — Sasuke Samurai #3
- `0x03BB` `SERVANT_OF_CATABOLISM` — Servant of Catabolism
- `0x03BC` `MAN_THRO_TRO` — Man-Thro-Thro
- `0x03BE` `SPIRIT_RYU` — Spirit Ryu
- `0x03BF` `AMAZONESS_TIGER` — Amazoness Tiger
- `0x03C1` `D_D_WARRIOR` — D.D. Warrior
- `0x03C3` `BREAKER_THE_MAGICAL_WARRIOR` — Breaker the Magical Warrior
- `0x03C4` `DES_KANGAROO` — Des Kangaroo
- `0x03C5` `DRILLAGO` — Drillago
- `0x03C9` `DICE_JAR` — Dice Jar
- `0x03CB` `JOWLS_OF_DARK_DEMISE` — Jowls of Dark Demise
- `0x03CD` `POSSESSED_DARK_SOUL` — Possessed Dark Soul
- `0x03CE` `ROYAL_KNIGHT` — Royal Knight
- `0x03CF` `THE_THING_IN_THE_CRATER` — The Thing in the Crater
- `0x03D1` `LESSER_FIEND` — Lesser Fiend
- `0x03D2` `SPIRIT_OF_THE_POT_OF_GREED` — Spirit of the Pot of Greed
- `0x03D3` `ZABORG_THE_THUNDER_MONARCH` — Zaborg the Thunder Monarch
- `0x03D5` `FIRE_PRINCESS` — Fire Princess
- `0x03D6` `INVADER_OF_THE_THRONE` — Invader of the Throne
- `0x03D8` `SPIRIT_CALLER` — Spirit Caller
- `0x03DC` `RYU_KISHIN_CLOWN` — Ryu-Kishin Clown
- `0x03DD` `DARK_DUST_SPIRIT` — Dark Dust Spirit
- `0x03DE` `GHOST_KNIGHT_OF_JACKAL` — Ghost Knight of Jackal
- `0x03E2` `MAJU_GARZETT` — Maju Garzett
- `0x03E5` `LEVIA_DRAGON_DAEDALUS` — Levia Dragon Daedalus
- `0x03E6` `THEBAN_NIGHTMARE` — Theban Nightmare
- `0x03E9` `CYBER_DRAGON` — Cyber Dragon
- `0x03EA` `CYBER_TWIN_DRAGON` — Cyber Twin Dragon
- `0x03EB` `CYBER_END_DRAGON` — Cyber End Dragon
- `0x03EC` `CAIUS_THE_SHADOW_MONARCH` — Caius the Shadow Monarch
- `0x03ED` `MOBIUS_THE_FROST_MONARCH` — Mobius the Frost Monarch
- `0x03EE` `PROTO_CYBER_DRAGON` — Proto-Cyber Dragon
- `0x03EF` `AMAZONESS_ARCHER` — Amazoness Archer
- `0x03F0` `ELEMENTAL_HERO_AVIAN` — Elemental HERO Avian
- `0x03F1` `ELEMENTAL_HERO_BURSTINATRIX` — Elemental HERO Burstinatrix
- `0x03F2` `ELEMENTAL_HERO_SPARKMAN` — Elemental HERO Sparkman
- `0x03F3` `ELEMENTAL_HERO_BUBBLEMAN` — Elemental HERO Bubbleman
- `0x03F4` `ELEMENTAL_HERO_WILDHEART` — Elemental HERO Wildheart
- `0x03F5` `ELEMENTAL_HERO_BLADEDGE` — Elemental HERO Bladedge
- `0x03F6` `ELEMENTAL_HERO_CLAYMAN` — Elemental HERO Clayman
- `0x03F7` `ELEMENTAL_HERO_MUDBALLMAN` — Elemental HERO Mudballman
- `0x03F8` `HARPIE_LADY_1` — Harpie Lady 1
- `0x03F9` `HARPIE_LADY_2` — Harpie Lady 2
- `0x03FA` `HARPIE_LADY_3` — Harpie Lady 3
- `0x03FF` `BLUE_EYES_CHAOS_DRAGON` — Blue-Eyes Chaos Dragon
- `0x0400` `BLOWBACK_DRAGON` — Blowback Dragon
- `0x0401` `CHAOS_COMMAND_MAGICIAN` — Chaos Command Magician
- `0x0407` `ELEMENTAL_HERO_RAMPART_BLASTER` — Elemental HERO Rampart Blaster
- `0x0409` `DARK_MAGICIAN_OF_CHAOS` — Dark Magician of Chaos
- `0x040B` `ELEMENTAL_HERO_STEAM_HEALER` — Elemental HERO Steam Healer
- `0x040C` `ELEMENTAL_HERO_PHOENIX_ENFORCER` — Elemental HERO Phoenix Enforcer
- `0x040D` `ELEMENTAL_HERO_SHINING_PHOENIX_ENFORCER` — Elemental HERO Shining Phoenix Enforcer
- `0x040E` `ELEMENTAL_HERO_FLAME_WINGMAN` — Elemental HERO Flame Wingman
- `0x040F` `ELEMENTAL_HERO_SHINING_FLARE_WINGMAN` — Elemental HERO Shining Flare Wingman
- `0x0410` `ELEMENTAL_HERO_TEMPEST` — Elemental HERO Tempest
- `0x0411` `ELEMENTAL_HERO_WILDEDGE` — Elemental HERO Wildedge
- `0x0412` `ELEMENTAL_HERO_THUNDER_GIANT` — Elemental HERO Thunder Giant
- `0x0413` `ELEMENTAL_HERO_MARINER` — Elemental HERO Mariner
- `0x0414` `ELEMENTAL_HERO_ELECTRUM` — Elemental HERO Electrum
- `0x0415` `ELEMENTAL_HERO_NECROSHADE` — Elemental HERO Necroshade
- `0x0417` `THE_AGENT_OF_FORCE_MARS` — The Agent of Force - Mars
- `0x0418` `CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END` — Chaos Emperor Dragon - Envoy of the End
- `0x0419` `BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING` — Black Luster Soldier - Envoy of the Beginning
- `0x041A` `ELEMENTAL_HERO_NEOS` — Elemental HERO Neos
- `0x041B` `ELEMENTAL_HERO_WOODSMAN` — Elemental HERO Woodsman
- `0x041C` `ELEMENTAL_HERO_OCEAN` — Elemental HERO Ocean
- `0x041D` `ELEMENTAL_HERO_HEAT` — Elemental HERO Heat
- `0x041E` `ELEMENTAL_HERO_LADY_HEAT` — Elemental HERO Lady Heat
- `0x041F` `ELEMENTAL_HERO_NEOS_ALIUS` — Elemental HERO Neos Alius
- `0x0420` `ELEMENTAL_HERO_GREAT_TORNADO` — Elemental HERO Great Tornado
- `0x0421` `ELEMENTAL_HERO_TERRA_FIRMA` — Elemental HERO Terra Firma
- `0x0422` `ELEMENTAL_HERO_KNOSPE` — Elemental HERO Knospe
- `0x0423` `ELEMENTAL_HERO_POISON_ROSE` — Elemental HERO Poison Rose
- `0x0424` `ELEMENTAL_HERO_ABSOLUTE_ZERO` — Elemental HERO Absolute Zero
- `0x0425` `ELEMENTAL_HERO_WILD_WINGMAN` — Elemental HERO Wild Wingman
- `0x0426` `ELEMENTAL_HERO_VOLTIC` — Elemental HERO Voltic
- `0x0427` `ELEMENTAL_HERO_FLASH` — Elemental HERO Flash
- `0x0428` `ELEMENTAL_HERO_GAIA` — Elemental HERO Gaia
- `0x0429` `ELEMENTAL_HERO_ESCURIDAO` — Elemental HERO Escuridao
- `0x042A` `ELEMENTAL_HERO_THE_SHINING` — Elemental HERO The Shining
- `0x042B` `ELEMENTAL_HERO_INFERNO` — Elemental HERO Inferno
- `0x042C` `ELEMENTAL_HERO_NECROID_SHAMAN` — Elemental HERO Necroid Shaman
- `0x042D` `ELEMENTAL_HERO_PLASMA_VICE` — Elemental HERO Plasma Vice
- `0x0435` `ELEMENTAL_HERO_CAPTAIN_GOLD` — Elemental HERO Captain Gold
- `0x0436` `ELEMENTAL_HERO_ICE_EDGE` — Elemental HERO Ice Edge
- `0x0437` `ELEMENTAL_HERO_BLAZEMAN` — Elemental HERO Blazeman
- `0x0438` `ELEMENTAL_HERO_STRATOS` — Elemental HERO Stratos
- `0x0439` `CHIMERATECH_OVERDRAGON` — Chimeratech Overdragon
- `0x043E` `LYRILUSC_INDEPENDENT_NIGHTINGALE` — Lyrilusc - Independent Nightingale
- `0x043F` `THE_TYRANT_NEPTUNE` — The Tyrant Neptune
- `0x0440` `THE_SPLENDID_VENUS` — The Splendid Venus
- `0x0441` `THE_BIG_SATURN` — The Big Saturn
- `0x0442` `THE_TRIPPER_MERCURY` — The Tripper Mercury
- `0x0443` `THE_GRAND_JUPITER` — The Grand Jupiter
- `0x0444` `THE_DESPAIR_URANUS` — The Despair Uranus
- `0x0445` `THE_BLAZING_MARS` — The Blazing Mars
- `0x0446` `THE_SUPPRESSION_PLUTO` — The Suppression Pluto
- `0x0447` `THE_SUPREMACY_SUN` — The Supremacy Sun
- `0x0448` `MIGHTY_ANGEL_VIRCH` — Mighty Angel Virch
- `0x0449` `TINY_ANGEL` — Tiny Angel
- `0x044A` `ZERIEL` — Zeriel
- `0x044B` `SHATIEL` — Shatiel
- `0x044C` `SERAPHIM_BLASTER` — Seraphim Blaster
- `0x044D` `IOFIEL` — Iofiel
- `0x044E` `ARCHLORD_KRISTYA` — Archlord Kristya
- `0x044F` `TETHYS_GODDESS_OF_LIGHT` — Tethys, Goddess of Light
- `0x0450` `ATHENA` — Athena
- `0x0455` `HECATRICE` — Hecatrice
- `0x0457` `YUBEL` — Yubel
- `0x0458` `YUBEL_TERROR_INCARNATE` — Yubel - Terror Incarnate
- `0x0459` `YUBEL_THE_ULTIMATE_NIGHTMARE` — Yubel - The Ultimate Nightmare
- `0x045A` `THE_TRICKY` — The Tricky
- `0x045B` `THE_WICKED_DREADROOT` — The Wicked Dreadroot
- `0x045C` `THE_WICKED_ERASER` — The Wicked Eraser
- `0x045D` `THE_WICKED_AVATAR` — The Wicked Avatar
- `0x0460` `CYBER_BARRIER_DRAGON` — Cyber Barrier Dragon
- `0x0461` `CYBER_LASER_DRAGON` — Cyber Laser Dragon
- `0x0462` `DARK_END_DRAGON` — Dark End Dragon
- `0x0463` `LIGHT_END_DRAGON` — Light End Dragon
- `0x0464` `DARK_ARMED_DRAGON` — Dark Armed Dragon
- `0x0469` `AMULET_DRAGON` — Amulet Dragon
- `0x046A` `ANDRO_SPHINX` — Andro Sphinx
- `0x046D` `APPRENTICE_ILLUSION_MAGICIAN` — Apprentice Illusion Magician
- `0x0472` `ARMAGEDDON_KNIGHT` — Armageddon Knight
- `0x0473` `ARMED_DRAGON_LV3` — Armed Dragon LV3
- `0x0474` `ARMED_DRAGON_LV5` — Armed Dragon LV5
- `0x0475` `ARMED_DRAGON_LV7` — Armed Dragon LV7
- `0x0476` `ARMED_DRAGON_LV10` — Armed Dragon LV10
- `0x0479` `HAMON_LORD_OF_STRIKING_THUNDER` — Hamon, Lord of Striking Thunder
- `0x047A` `URIA_LORD_OF_SEARING_FLAMES` — Uria, Lord of Searing Flames
- `0x047B` `RAVIEL_LORD_OF_PHANTASMS` — Raviel, Lord of Phantasms
- `0x047D` `BIRDFACE` — Birdface
- `0x0481` `CANNONBALL_SPEAR_SHELLFISH` — Cannonball Spear Shellfish
- `0x0485` `CHIMERATECH_FORTRESS_DRAGON` — Chimeratech Fortress Dragon
- `0x0486` `CHIMERATECH_MEGAFLEET_DRAGON` — Chimeratech Megafleet Dragon
- `0x0487` `CHIMERATECH_RAMPAGE_DRAGON` — Chimeratech Rampage Dragon
- `0x048B` `CYBER_ELTANIN` — Cyber Eltanin
- `0x048C` `CYBER_KIRIN` — Cyber Kirin
- `0x048D` `CYBER_PHOENIX` — Cyber Phoenix
- `0x048E` `CYBER_VALLEY` — Cyber Valley
- `0x0495` `DARK_BLADE_THE_DRAGON_KNIGHT` — Dark Blade the Dragon Knight
- `0x0496` `DARK_GREPHER` — Dark Grepher
- `0x0497` `DARK_MAGICIAN_GIRL_THE_DRAGON_KNIGHT` — Dark Magician Girl the Dragon Knight
- `0x0498` `DARKLORD_NURSE_REFICULE` — Darklord Nurse Reficule
- `0x0499` `DARKNESS_NEOSPHERE` — Darkness Neosphere
- `0x049B` `DARK_MAGICIAN_THE_DRAGON_KNIGHT` — Dark Magician the Dragon Knight
- `0x049C` `DECOY_DRAGON` — Decoy Dragon
- `0x049E` `DESPAIR_FROM_THE_DARK` — Despair from the Dark
- `0x04A0` `DESTINY_END_DRAGOON` — Destiny End Dragoon
- `0x04A1` `DESTINY_HERO_CAPTAIN_TENACIOUS` — Destiny HERO - Captain Tenacious
- `0x04A2` `DESTINY_HERO_DASHER` — Destiny HERO - Dasher
- `0x04A3` `DESTINY_HERO_DEFENDER` — Destiny HERO - Defender
- `0x04A4` `DESTINY_HERO_DIAMOND_DUDE` — Destiny HERO - Diamond Dude
- `0x04A5` `DESTINY_HERO_DISK_COMMANDER` — Destiny HERO - Disk Commander
- `0x04A6` `DESTINY_HERO_DOGMA` — Destiny HERO - Dogma
- `0x04A7` `DESTINY_HERO_DOOM_LORD` — Destiny HERO - Doom Lord
- `0x04A8` `DESTINY_HERO_DOUBLE_DUDE` — Destiny HERO - Double Dude
- `0x04A9` `DESTINY_HERO_DRAWHAND` — Destiny HERO - Drawhand
- `0x04AA` `DESTINY_HERO_DREAD_SERVANT` — Destiny HERO - Dread Servant
- `0x04AB` `DESTINY_HERO_DREADMASTER` — Destiny HERO - Dreadmaster
- `0x04AC` `DESTINY_HERO_DREAMER` — Destiny HERO - Dreamer
- `0x04AD` `DESTINY_HERO_DYNATAG` — Destiny HERO - Dynatag
- `0x04AE` `DESTINY_HERO_FEAR_MONGER` — Destiny HERO - Fear Monger
- `0x04AF` `DESTINY_HERO_MALICIOUS` — Destiny HERO - Malicious
- `0x04B0` `DESTINY_HERO_PLASMA` — Destiny HERO - Plasma
- `0x04B3` `DIVINE_SERPENT_GEH` — Divine Serpent Geh
- `0x04B4` `DON_ZALOOG` — Don Zaloog
- `0x04B8` `DOOM_VIRUS_DRAGON` — Doom Virus Dragon
- `0x04BB` `EXODIUS_THE_ULTIMATE_FORBIDDEN_LORD` — Exodius the Ultimate Forbidden Lord
- `0x04BD` `FELGRAND_DRAGON` — Felgrand Dragon
- `0x04C4` `GODDESS_BOW` — Goddess Bow
- `0x04C5` `GORZ_THE_EMISSARY_OF_DARKNESS` — Gorz the Emissary of Darkness
- `0x04C6` `GRANMARG_THE_ROCK_MONARCH` — Granmarg the Rock Monarch
- `0x04C7` `GREEN_GADGET` — Green Gadget
- `0x04CC` `GUARDIAN_EATOS` — Guardian Eatos
- `0x04CD` `HERALD_OF_CREATION` — Herald of Creation
- `0x04CE` `HOLACTIE_THE_CREATOR_OF_LIGHT` — Holactie the Creator of Light
- `0x04CF` `HORUS_THE_BLACK_FLAME_DRAGON_LV8` — Horus the Black Flame Dragon LV8
- `0x04D0` `HORUS_THE_BLACK_FLAME_DRAGON_LV4` — Horus the Black Flame Dragon LV4
- `0x04D1` `HORUS_THE_BLACK_FLAME_DRAGON_LV6` — Horus the Black Flame Dragon LV6
- `0x04D2` `JOWGEN_THE_SPIRITUALIST` — Jowgen the Spiritualist
- `0x04D3` `JUDGMENT_DRAGON` — Judgment Dragon
- `0x04D4` `KING_DRAGUN` — King Dragun
- `0x04D5` `KING_OF_THE_SWAMP` — King of the Swamp
- `0x04D6` `KURAZ_THE_LIGHT_MONARCH` — Kuraz the Light Monarch
- `0x04D7` `KURIBANDIT` — Kuribandit
- `0x04D9` `LEGENDARY_FLAME_LORD` — Legendary Flame Lord
- `0x04DA` `KING_TIGER_WANGHU` — King Tiger Wanghu
- `0x04DB` `LEKUNGA` — Lekunga
- `0x04DC` `LIGHT_AND_DARKNESS_DRAGON` — Light and Darkness Dragon
- `0x04DD` `MA_AT` — Ma'at
- `0x04E0` `MAGICAL_PLANT_MANDRAGOLA` — Magical Plant Mandragola
- `0x04E1` `MAGICAL_SCIENTIST` — Magical Scientist
- `0x04E3` `MAJESTIC_MECH_GORYU` — Majestic Mech - Goryu
- `0x04E4` `MANJU_OF_THE_TEN_THOUSAND_HANDS` — Manju of the Ten Thousand Hands
- `0x04E5` `MARSHMALLON` — Marshmallon
- `0x04E9` `MAZERA_DEVILLE` — Mazera DeVille
- `0x04ED` `MOLTEN_ZOMBIE` — Molten Zombie
- `0x04F1` `MUCUS_YOLK` — Mucus Yolk
- `0x04F5` `NEOS_WISEMAN` — Neos Wiseman
- `0x04F7` `OJAMA_KING` — Ojama King
- `0x04FE` `PROTECTOR_OF_THE_SANCTUARY` — Protector of the Sanctuary
- `0x04FF` `QUINTET_MAGICIAN` — Quintet Magician
- `0x0503` `RED_EYES_DARKNESS_METAL_DRAGON` — Red-Eyes Darkness Metal Dragon
- `0x0505` `RED_GADGET` — Red Gadget
- `0x0508` `ROCKET_HERMOS_CANNON` — Rocket Hermos Cannon
- `0x050A` `ROYAL_MAGICAL_LIBRARY` — Royal Magical Library
- `0x0510` `SKILLED_DARK_MAGICIAN` — Skilled Dark Magician
- `0x0511` `SKILLED_WHITE_MAGICIAN` — Skilled White Magician
- `0x0516` `SPHINX_TELEIA` — Sphinx Teleia
- `0x051B` `SUMMONER_MONK` — Summoner Monk
- `0x051C` `SUMMONER_OF_ILLUSIONS` — Summoner of Illusions
- `0x0520` `THE_AGENT_OF_JUDGMENT_SATURN` — The Agent of Judgment - Saturn
- `0x0521` `THE_AGENT_OF_WISDOM_MERCURY` — The Agent of Wisdom - Mercury
- `0x0523` `THE_CREATOR` — The Creator
- `0x0524` `THE_CREATOR_INCARNATE` — The Creator Incarnate
- `0x0528` `THE_LEGENDARY_EXODIA_INCARNATE` — The Legendary Exodia Incarnate
- `0x052A` `THEINEN_THE_GREAT_SPHINX` — Theinen the Great Sphinx
- `0x052B` `THESTALOS_THE_FIRESTORM_MONARCH` — Thestalos the Firestorm Monarch
- `0x052E` `TORNADO_BIRD` — Tornado Bird
- `0x0530` `ULTIMATE_CONDUCTOR_TYRANNO` — Ultimate Conductor Tyranno
- `0x0531` `ULTIMATE_OBEDIENT_FIEND` — Ultimate Obedient Fiend
- `0x0532` `VISION_HERO_ADORATION` — Vision HERO Adoration
- `0x0533` `VISION_HERO_TRINITY` — Vision HERO Trinity
- `0x0534` `VISION_HERO_VYON` — Vision HERO Vyon
- `0x0535` `WATAPON` — Watapon
- `0x0538` `WOUGHTWEILER` — Wroughtweiler
- `0x0539` `YELLOW_GADGET` — Yellow Gadget
- `0x053C` `ARCANITE_MAGICIAN` — Arcanite Magician
- `0x053D` `ARMORY_ARM` — Armory Arm
- `0x0540` `AROMA_JAR` — Aroma Jar
- `0x0541` `AROMAGE_BERGAMOT` — Aromage Bergamot
- `0x0542` `AROMAGE_CANANGA` — Aromage Cananga
- `0x0543` `AROMAGE_JASMINE` — Aromage Jasmine
- `0x0544` `AROMAGE_MARJORAM` — Aromage Marjoram
- `0x0545` `AROMAGE_ROSEMARY` — Aromage Rosemary
- `0x0547` `AZURE_EYES_SILVER_DRAGON` — Azure-Eyes Silver Dragon
- `0x0548` `BLACK_ROSE_DRAGON` — Black Rose Dragon
- `0x054B` `BRIONAC_DRAGON_OF_THE_ICE_BARRIER` — Brionac, Dragon of the Ice Barrier
- `0x054D` `COLOSSAL_FIGHTER` — Colossal Fighter
- `0x0557` `DARK_MAGICIAN_GIRL_THE_MAGICIAN_S_APPRENTICE` — Dark Magician Girl the Magician's Apprentice
- `0x0559` `DARK_STRIKE_FIGHTER` — Dark Strike Fighter
- `0x055D` `DEEP_EYES_WHITE_DRAGON` — Deep-Eyes White Dragon
- `0x055E` `DRAGON_SPIRIT_OF_WHITE` — Dragon Spirit of White
- `0x055F` `EBON_ILLUSION_MAGICIAN` — Ebon Illusion Magician
- `0x0560` `EL_SHADDOLL_ANOYATYLLIS` — El Shaddoll Anoyatyllis
- `0x0561` `EL_SHADDOLL_CONSTRUCT` — El Shaddoll Construct
- `0x0563` `EL_SHADDOLL_GRYSTA` — El Shaddoll Grysta
- `0x0564` `EL_SHADDOLL_SHEKHINAGA` — El Shaddoll Shekhinaga
- `0x0565` `EL_SHADDOLL_WENDIGO` — El Shaddoll Wendigo
- `0x0566` `EL_SHADDOLL_WINDA` — El Shaddoll Winda
- `0x0568` `EVIL_DRAGON_ANANTA` — Evil Dragon Ananta
- `0x0569` `EVIL_HERO_DARK_GAIA` — Evil HERO Dark Gaia
- `0x056A` `EVIL_HERO_INFERNAL_GAINER` — Evil HERO Infernal Gainer
- `0x056B` `EVIL_HERO_INFERNAL_PRODIGY` — Evil HERO Infernal Prodigy
- `0x056C` `EVIL_HERO_INFERNAL_SNIPER` — Evil HERO Infernal Sniper
- `0x056D` `EVIL_HERO_INFERNO_WING` — Evil HERO Inferno Wing
- `0x056E` `EVIL_HERO_LIGHTNING_GOLEM` — Evil HERO Lightning Golem
- `0x056F` `EVIL_HERO_MALICIOUS_EDGE` — Evil HERO Malicious Edge
- `0x0570` `EVIL_HERO_MALICIOUS_FIEND` — Evil HERO Malicious Fiend
- `0x0571` `EVIL_HERO_WILD_CYCLONE` — Evil HERO Wild Cyclone
- `0x0572` `GOYO_GUARDIAN` — Goyo Guardian
- `0x0573` `GRINDER_GOLEM` — Grinder Golem
- `0x0574` `HARPIE_CHANNELER` — Harpie Channeler
- `0x0575` `HARPIE_DANCER` — Harpie Dancer
- `0x0576` `HARPIE_HARPIST` — Harpie Harpist
- `0x0577` `HARPIE_QUEEN` — Harpie Queen
- `0x0579` `HARPIES_PET_PHANTASMAL_DRAGON` — Harpie's Pet Phantasmal Dragon
- `0x057A` `HERALD_OF_PERFECTION` — Herald of Perfection
- `0x057B` `HERALD_OF_ULTIMATENESS` — Herald of Ultimateness
- `0x057C` `HERO_KID` — Hero Kid
- `0x0580` `IPIRIA` — Ipiria
- `0x0581` `JUNK_WARRIOR` — Junk Warrior
- `0x0582` `LIGHT_SERPENT` — Lightserpent
- `0x0583` `LIGHTNING_WARRIOR` — Lightning Warrior
- `0x0584` `LONEFIRE_BLOSSOM` — Lonefire Blossom
- `0x0586` `MAGICIAN_OF_DARK_ILLUSION` — Magician of Dark Illusion
- `0x0587` `MAGICIANS_ROBE` — Magician's Robe
- `0x0588` `MAGICIANS_ROD` — Magician's Rod
- `0x058E` `OSHALEON` — Oshaleon
- `0x058F` `POWER_TOOL_DRAGON` — Power Tool Dragon
- `0x0590` `RED_DRAGON_ARCHFIEND` — Red Dragon Archfiend
- `0x0593` `REPTILIANNE_GARDNA` — Reptilianne Gardna
- `0x0594` `REPTILIANNE_GORGON` — Reptilianne Gorgon
- `0x0595` `REPTILIANNE_HYDRA` — Reptilianne Hydra
- `0x0596` `REPTILIANNE_MEDUSA` — Reptilianne Medusa
- `0x0597` `REPTILIANNE_NAGA` — Reptilianne Naga
- `0x0599` `REPTILIANNE_SCYLLA` — Reptilianne Scylla
- `0x059A` `REPTILIANNE_SERVANT` — Reptilianne Servant
- `0x059C` `REPTILIANNE_VASKII` — Reptilianne Vaskii
- `0x059D` `REPTILIANNE_VIPER` — Reptilianne Viper
- `0x059F` `SHADDOLL_BEAST` — Shaddoll Beast
- `0x05A1` `SHADDOLL_DRAGON` — Shaddoll Dragon
- `0x05A2` `SHADDOLL_FALCO` — Shaddoll Falco
- `0x05A4` `SHADDOLL_HEDGEHOG` — Shaddoll Hedgehog
- `0x05A5` `SHADDOLL_HOUND` — Shaddoll Hound
- `0x05A7` `SHADDOLL_SQUAMATA` — Shaddoll Squamata
- `0x05AB` `STARDUST_DRAGON` — Stardust Dragon
- `0x05AE` `THE_DARK_MAGICIANS` — The Dark Magicians
- `0x05B0` `THE_WHITE_STONE_OF_ANCIENTS` — The White Stone of Ancients
- `0x05B1` `THE_WHITE_STONE_OF_LEGEND` — The White Stone of Legend
- `0x05B2` `TOHUSHADDOLL_GRYSTA` — Tohushaddoll Grysta
- `0x05B4` `VENNOMINAGA_THE_DEITY_OF_POISONOUS_SNAKES` — Vennominaga the Deity of Poisonous Snakes
- `0x05B5` `VENNOMINON_THE_KING_OF_POISONOUS_SNAKES` — Vennominon the King of Poisonous Snakes
- `0x05B6` `VENOM_BOA` — Venom Boa
- `0x05B8` `VENOM_COBRA` — Venom Cobra
- `0x05B9` `VENOM_SERPENT` — Venom Serpent
- `0x05BB` `VENOM_SNAKE` — Venom Snake
- `0x05BE` `YAMORIMORI` — Yamorimori
- `0x05BF` `YOWIE` — Yowie
- `0x05C3` `ARCANA_FORCE_0_THE_FOOL` — Arcana Force 0 - The Fool
- `0x05C4` `ARCANA_FORCE_EX_THE_DARK_RULER` — Arcana Force EX - The Dark Ruler
- `0x05C5` `ARCANA_FORCE_EX_THE_LIGHT_RULER` — Arcana Force EX - The Light Ruler
- `0x05C6` `ARCANA_FORCE_I_THE_MAGICIAN` — Arcana Force I - The Magician
- `0x05C7` `ARCANA_FORCE_III_THE_EMPRESS` — Arcana Force III - The Empress
- `0x05C8` `ARCANA_FORCE_IV_THE_EMPEROR` — Arcana Force IV - The Emperor
- `0x05C9` `ARCANA_FORCE_VI_THE_LOVERS` — Arcana Force VI - The Lovers
- `0x05CA` `ARCANA_FORCE_VII_THE_CHARIOT` — Arcana Force VII - The Chariot
- `0x05CB` `ARCANA_FORCE_XIV_TEMPERANCE` — Arcana Force XIV - Temperance
- `0x05CC` `ARCANA_FORCE_XVIII_THE_MOON` — Arcana Force XVIII - The Moon
- `0x05CD` `ARCANA_FORCE_XXI_THE_WORLD` — Arcana Force XXI - The World
- `0x05CE` `AURKUS_LIGHTSWORN_DRUID` — Aurkus, Lightsworn Druid
- `0x05CF` `CELESTIA_LIGHTSWORN_ANGEL` — Celestia, Lightsworn Angel
- `0x05D1` `CHRYSALIS_CHICKY` — Chrysalis Chicky
- `0x05D2` `CHRYSALIS_DOLPHIN` — Chrysalis Dolphin
- `0x05D3` `CHRYSALIS_MOLE` — Chrysalis Mole
- `0x05D4` `CHRYSALIS_PANTAIL` — Chrysalis Pantail
- `0x05D5` `CHRYSALIS_PINNY` — Chrysalis Pinny
- `0x05DB` `CROSS_KEEPER` — Cross Keeper
- `0x05DC` `EHREN_LIGHTSWORN_MONK` — Ehren, Lightsworn Monk
- `0x05DD` `ELEMENTAL_HERO_AIR_NEOS` — Elemental HERO Air Neos
- `0x05DE` `ELEMENTAL_HERO_AQUA_NEOS` — Elemental HERO Aqua Neos
- `0x05DF` `ELEMENTAL_HERO_CHAOS_NEOS` — Elemental HERO Chaos Neos
- `0x05E0` `ELEMENTAL_HERO_DARK_NEOS` — Elemental HERO Dark Neos
- `0x05E1` `ELEMENTAL_HERO_FLARE_NEOS` — Elemental HERO Flare Neos
- `0x05E2` `ELEMENTAL_HERO_GLOW_NEOS` — Elemental HERO Glow Neos
- `0x05E3` `ELEMENTAL_HERO_GRAND_NEOS` — Elemental HERO Grand Neos
- `0x05E4` `ELEMENTAL_HERO_MAGMA_NEOS` — Elemental HERO Magma Neos
- `0x05E5` `ELEMENTAL_HERO_NEBULA_NEOS` — Elemental HERO Nebula Neos
- `0x05E6` `ELEMENTAL_HERO_STORM_NEOS` — Elemental HERO Storm Neos
- `0x05E7` `FELIS_LIGHTSWORN_ARCHER` — Felis, Lightsworn Archer
- `0x05E8` `GARONITH_LIGHTSWORN_DRAGON` — Gragonith, Lightsworn Dragon
- `0x05E9` `GAROTH_LIGHTSWORN_WARRIOR` — Garoth, Lightsworn Warrior
- `0x05EA` `GLADIATOR_BEAST_ALEXANDER` — Gladiator Beast Alexander
- `0x05EB` `GLADIATOR_BEAST_ANDABATA` — Gladiator Beast Andabata
- `0x05EC` `GLADIATOR_BEAST_ANDAL` — Gladiator Beast Andal
- `0x05ED` `GLADIATOR_BEAST_ATTORIX` — Gladiator Beast Attorix
- `0x05EE` `GLADIATOR_BEAST_AUGUSTUS` — Gladiator Beast Augustus
- `0x05F0` `GLADIATOR_BEAST_BESTIARI` — Gladiator Beast Bestiari
- `0x05F1` `GLADIATOR_BEAST_DARIUS` — Gladiator Beast Darius
- `0x05F2` `GLADIATOR_BEAST_DIMACARI` — Gladiator Beast Dimacari
- `0x05F3` `GLADIATOR_BEAST_EQUESTE` — Gladiator Beast Equeste
- `0x05F4` `GLADIATOR_BEAST_ESSEDARII` — Gladiator Beast Essedarii
- `0x05F5` `GLADIATOR_BEAST_GAIODIAZ` — Gladiator Beast Gaiodiaz
- `0x05F6` `GLADIATOR_BEAST_GYZARUS` — Gladiator Beast Gyzarus
- `0x05F7` `GLADIATOR_BEAST_HERAKLINOS` — Gladiator Beast Heraklinos
- `0x05F8` `GLADIATOR_BEAST_HOPLOMUS` — Gladiator Beast Hoplomus
- `0x05F9` `GLADIATOR_BEAST_LAQUARI` — Gladiator Beast Laquari
- `0x05FA` `GLADIATOR_BEAST_MURMILLO` — Gladiator Beast Murmillo
- `0x05FB` `GLADIATOR_BEAST_NEROKIUS` — Gladiator Beast Nerokius
- `0x05FC` `GLADIATOR_BEAST_NOXIOUS` — Gladiator Beast Noxious
- `0x05FD` `GLADIATOR_BEAST_OCTAVIUS` — Gladiator Beast Octavius
- `0x05FE` `GLADIATOR_BEAST_RETIARI` — Gladiator Beast Retiari
- `0x05FF` `GLADIATOR_BEAST_SAGITTARII` — Gladiator Beast Sagittarii
- `0x0600` `GLADIATOR_BEAST_SAMNITE` — Gladiator Beast Samnite
- `0x0601` `GLADIATOR_BEAST_SECUTOR` — Gladiator Beast Secutor
- `0x0602` `GLADIATOR_BEAST_SPARTACUS` — Gladiator Beast Spartacus
- `0x0603` `GLADIATOR_BEAST_TORAX` — Gladiator Beast Torax
- `0x0604` `GLADIATOR_BEAST_TYGERIUS` — Gladiator Beast Tygerius
- `0x060B` `JAIN_LIGHTSWORN_PALADIN` — Jain, Lightsworn Paladin
- `0x060C` `JENIS_LIGHTSWORN_MENDER` — Jenis, Lightsworn Mender
- `0x060D` `KNIGHT_OF_PENTACLES` — Knight of Pentacles
- `0x0615` `LUMINA_LIGHTSWORN_SUMMONER` — Lumina, Lightsworn Summoner
- `0x0616` `LYLA_LIGHTSWORN_SORCERESS` — Lyla, Lightsworn Sorceress
- `0x0617` `MICHAEL_THE_ARCH_LIGHTSWORN` — Michael, the Arch-Lightsworn
- `0x0618` `MINERVA_LIGHTSWORN_MAIDEN` — Minerva, Lightsworn Maiden
- `0x0619` `MINERVA_THE_EXHALTED_LIGHTSWORN` — Minerva, the Exalted Lightsworn
- `0x061B` `MOON_TOKEN` — Moon Token
- `0x061D` `NEO_SPACE_CONNECTOR` — Neo Space Connector
- `0x061E` `NEO_SPACIAN_AIR_HUMMINGBIRD` — Neo-Spacian Air Hummingbird
- `0x061F` `NEO_SPACIAN_AQUA_DOLPHIN` — Neo-Spacian Aqua Dolphin
- `0x0620` `NEO_SPACIAN_DARK_PANTHER` — Neo-Spacian Dark Panther
- `0x0621` `NEO_SPACIAN_FLARE_SCARAB` — Neo-Spacian Flare Scarab
- `0x0622` `NEO_SPACIAN_GLOW_MOSS` — Neo-Spacian Glow Moss
- `0x0623` `NEO_SPACIAN_GRAND_MOLE` — Neo-Spacian Grand Mole
- `0x0627` `RAIDEN_HAND_OF_THE_LIGHTSWORN` — Raiden, Hand of the Lightsworn
- `0x0629` `RESCUE_CAT` — Rescue Cat
- `0x062A` `RESCUE_RABBIT` — Rescue Rabbit
- `0x062C` `RINYAN_LIGHTSWORN_ROGUE` — Rinyan, Lightsworn Rogue
- `0x062D` `RYKO_LIGHTSWORN_HUNTER` — Ryko, Lightsworn Hunter
- `0x062E` `SHIRE_LIGHTSWORN_SPIRIT` — Shire, Lightsworn Spirit
- `0x0636` `WULF_LIGHTSWORN_BEAST` — Wulf, Lightsworn Beast
- `0x0638` `ANCIENT_FAIRY_DRAGON` — Ancient Fairy Dragon
- `0x0639` `ANCIENT_GEAR` — Ancient Gear
- `0x063A` `ANCIENT_GEAR_BEAST` — Ancient Gear Beast
- `0x063B` `ANCIENT_GEAR_CANNON` — Ancient Gear Cannon
- `0x063E` `ANCIENT_GEAR_ENGINEER` — Ancient Gear Engineer
- `0x0642` `ANCIENT_GEAR_FRAME` — Ancient Gear Frame
- `0x0644` `ANCIENT_GEAR_GADJILTRON_CHIMERA` — Ancient Gear Gadjiltron Chimera
- `0x0645` `ANCIENT_GEAR_GADJILTRON_DRAGON` — Ancient Gear Gadjiltron Dragon
- `0x0646` `ANCIENT_GEAR_GOLEM` — Ancient Gear Golem
- `0x0647` `ANCIENT_GEAR_GOLEM_ULTIMATE_POUND` — Ancient Gear Golem - Ultimate Pound
- `0x0648` `ANCIENT_GEAR_KNIGHT` — Ancient Gear Knight
- `0x0649` `ANCIENT_GEAR_SOLDIER` — Ancient Gear Soldier
- `0x064A` `ANCIENT_GEAR_STATUE` — Ancient Gear Statue
- `0x064E` `ANCIENT_SACRED_WYVERN` — Ancient Sacred Wyvern
- `0x064F` `ARCANA_KNIGHT_JOKER` — Arcana Knight Joker
- `0x0651` `ARMITYLE_THE_CHAOS_PHANTASM` — Armityle the Chaos Phantasm
- `0x0652` `BABYCERASAURUS` — Babycerasaurus
- `0x0653` `BARRIER_STATUE_OF_THE_STORMWINDS` — Barrier Statue of the Stormwinds
- `0x0656` `BLACK_WINGED_DRAGON` — Black-Winged Dragon
- `0x0657` `BEAST_MACHINE_KING_BARBAROS_UR` — Beast Machine King Barbaros Ür
- `0x065A` `CHAOS_ANCIENT_GEAR_GIANT` — Chaos Ancient Gear Giant
- `0x065B` `CORAL_DRAGON` — Coral Dragon
- `0x065C` `CRIMSON_BLADER` — Crimson Blader
- `0x065E` `CYBER_DRAGON_INFINITY` — Cyber Dragon Infinity
- `0x065F` `DARK_HORUS` — Dark Horus
- `0x0660` `DARKBLAZE_DRAGON` — Darkblaze Dragon
- `0x0661` `BOOT_UP_SOLDIER_DREAD_DYNAMO` — Boot-Up Soldier - Dread Dynamo
- `0x0662` `CASTEL_THE_SKY_BLASTER_MUSKETEER` — Castel, the Skyblaster Musketeer
- `0x0666` `DEMISE_KING_OF_ARMAGEDDON` — Demise, King of Armageddon
- `0x0669` `EVOLZAR_DOLKKA` — Evolzar Dolkka
- `0x066D` `FLAME_RULER` — Flame Ruler
- `0x066E` `FORMULA_SYNCHRON` — Formula Synchron
- `0x0674` `GREAT_POSEIDON_BEETLE` — Great Poseidon Beetle
- `0x0675` `GREEN_BABOON_DEFENDER_OF_THE_FOREST` — Green Baboon, Defender of the Forest
- `0x0676` `GUNGNIR_DRAGON_OF_THE_ICE_BARRIER` — Gungnir, Dragon of the Ice Barrier
- `0x0677` `HERALD_OF_THE_ARC_LIGHT` — Herald of the Arc Light
- `0x0678` `HERALD_OF_ULIMATENESS` — Herald of Ultimateness
- `0x0679` `HONEST` — Honest
- `0x067D` `JUNK_SYNCHRON` — Junk Synchron
- `0x067F` `LEVIAIR_THE_SEA_DRAGON` — Leviair the Sea Dragon
- `0x0680` `LIFE_STREAM_DRAGON` — Life Stream Dragon
- `0x0683` `MAGICAL_MARIONETTE` — Magical Marionette
- `0x0685` `MAGNA_DRAGO` — Magna Drago
- `0x0686` `MIRAGE_DRAGON` — Mirage Dragon
- `0x0687` `MONTAGE_DRAGON` — Montage Dragon
- `0x068A` `MORPHTRONIC_BOARDEN` — Morphtronic Boarden
- `0x068B` `MORPHTRONIC_BOOMBOXEN` — Morphtronic Boomboxen
- `0x068C` `MORPHTRONIC_CAMERAN` — Morphtronic Cameran
- `0x068D` `MORPHTRONIC_CELFON` — Morphtronic Celfon
- `0x068E` `MORPHTRONIC_CLOCKEN` — Morphtronic Clocken
- `0x0691` `MORPHTRONIC_DATATRON` — Morphtronic Datatron
- `0x0692` `MORPHTRONIC_EARFON` — Morphtronic Earfon
- `0x0696` `MORPHTRONIC_LANTRON` — Morphtronic Lantron
- `0x0697` `MORPHTRONIC_MAGNEN` — Morphtronic Magnen
- `0x0698` `MORPHTRONIC_MAGNEN_BAR` — Morphtronic Magnen Bar
- `0x069B` `MORPHTRONIC_RADION` — Morphtronic Radion
- `0x069C` `MORPHTRONIC_REMOTEN` — Morphtronic Remoten
- `0x069F` `MORPHTRONIC_SCANNEN` — Morphtronic Scannen
- `0x06A0` `MORPHTRONIC_SCOPEN` — Morphtronic Scopen
- `0x06A1` `MORPHTRONIC_SLINGEN` — Morphtronic Slingen
- `0x06A3` `MORPHTRONIC_SMARTFON` — Morphtronic Smartfon
- `0x06A4` `MORPHTRONIC_STAPLEN` — Morphtronic Staplen
- `0x06A5` `MORPHTRONIC_TELEFON` — Morphtronic Telefon
- `0x06A6` `MORPHTRONIC_VACUUMEN` — Morphtronic Vacuumen
- `0x06A7` `MORPHTRONIC_VIDEON` — Morphtronic Videon
- `0x06A8` `NATURIA_BEAST` — Naturia Beast
- `0x06A9` `NITRO_WARRIOR` — Nitro Warrior
- `0x06AC` `RAINBOW_DARK_DRAGON` — Rainbow Dark Dragon
- `0x06AD` `ROAD_WARRIOR` — Road Warrior
- `0x06AF` `SILENT_MAGICIAN_LV4` — Silent Magician LV4
- `0x06B0` `SILENT_MAGICIAN_LV8` — Silent Magician LV8
- `0x06B4` `SPELL_STRIKER` — Spell Striker
- `0x06B5` `T_G_HYPER_LIBRARIAN` — T.G. Hyper Librarian
- `0x06B6` `TATSUNOKO` — Tatsunoko
- `0x06B7` `TRISHULA_DRAGON_OF_THE_ICE_BARRIER` — Trishula, Dragon of the Ice Barrier
- `0x06B8` `TUNINGWARE` — Tuningware
- `0x06B9` `TURBO_BOOSTER` — Turbo Booster
- `0x06BA` `TURBO_CANNON` — Turbo Cannon
- `0x06BB` `TURBO_ROCKET` — Turbo Rocket
- `0x06BC` `TURBO_SYNCHRON` — Turbo Synchron
- `0x06BD` `TYRANNO_INFINITY` — Tyranno Infinity
- `0x06BE` `ULTIMATE_ANCIENT_GEAR_GOLEM` — Ultimate Ancient Gear Golem
- `0x06BF` `ULTIMATE_TYRANNO` — Ultimate Tyranno
- `0x06C2` `WARRIOR_OF_ATLANTIS` — Warrior of Atlantis
- `0x06C6` `X_SABER_AIRBELLUM` — X-Saber Airbellum
- `0x06C7` `A_CAT_OF_ILL_OMEN` — A Cat of Ill Omen
- `0x06C8` `AMAZONESS_BABY_TIGER` — Amazoness Baby Tiger
- `0x06C9` `AMAZONESS_PET_LIGER` — Amazoness Pet Liger
- `0x06CA` `AMAZONESS_SAGE` — Amazoness Sage
- `0x06CB` `AMAZONESS_SCOUTS` — Amazoness Scouts
- `0x06D0` `AMAZONESS_TRAINEE` — Amazoness Trainee
- `0x06D1` `AN_OWL_OF_LUCK` — An Owl of Luck
- `0x06D2` `ATLANTEAN_ATTACK_SQUAD` — Atlantean Attack Squad
- `0x06D3` `ATLANTEAN_DRAGOONS` — Atlantean Dragoons
- `0x06D4` `ATLANTEAN_HEAVY_INFANTRY` — Atlantean Heavy Infantry
- `0x06D5` `ATLANTEAN_MARKSMAN` — Atlantean Marksman
- `0x06D6` `BEAST_KING_BARBAROS` — Beast King Barbaros
- `0x06D7` `CHAINSAW_INSECT` — Chainsaw Insect
- `0x06D8` `CHARM_OF_SHABTI` — Charm of Shabti
- `0x06D9` `BAZOO_THE_SOUL_EATER` — Bazoo the Soul-Eater
- `0x06DA` `ASH_BLOSSOM_AND_JOYOUS_SPRING` — Ash Blossom & Joyous Spring
- `0x06E1` `CLEAR_VICE_DRAGON` — Clear Vice Dragon
- `0x06E2` `CYBERNETIC_MAGICIAN` — Cybernetic Magician
- `0x06E3` `DARKLORD_DESIRE` — Darklord Desire
- `0x06E4` `DEEP_SEA_DIVA` — Deep Sea Diva
- `0x06E5` `DIVINER_OF_THE_HERALD` — Diviner of the Herald
- `0x06E6` `ELDER_ENTITY_NORDEN` — Elder Entity Norden
- `0x06E7` `ENRAGED_BATTLE_OX` — Enraged Battle Ox
- `0x06E8` `FOG_KING` — Fog King
- `0x06E9` `GAGAGIGO_THE_RISEN` — Gagagigo the Risen
- `0x06EA` `GOLDEN_HOMUNCULUS` — Golden Homunculus
- `0x06EB` `FUSILIER_DRAGON_THE_DUAL_MODE_BEAST` — Fusilier Dragon, the Dual-Mode Beast
- `0x06EC` `GAMECIAL_THE_SEA_TURTLE_KAIJU` — Gameciel, the Sea Turtle Kaiju
- `0x06ED` `GRAVEKEEPERS_CANNONHOLDER` — Gravekeeper's Cannonholder
- `0x06EE` `GRAVEKEEPERS_CHIEF` — Gravekeeper's Chief
- `0x06EF` `GRAVEKEEPERS_COMMANDANT` — Gravekeeper's Commandant
- `0x06F0` `GRAVEKEEPERS_CURSE` — Gravekeeper's Curse
- `0x06F1` `GRAVEKEEPERS_DESCENDANT` — Gravekeeper's Descendant
- `0x06F2` `GRAVEKEEPERS_GUARD` — Gravekeeper's Guard
- `0x06F4` `GRAVEKEEPERS_PRIESTESS` — Gravekeeper's Priestess
- `0x06F5` `GRAVEKEEPERS_RECRUITER` — Gravekeeper's Recruiter
- `0x06F6` `GRAVEKEEPERS_SHAMAN` — Gravekeeper's Shaman
- `0x06F7` `GRAVEKEEPERS_SPEAR_SOLDIER` — Gravekeeper's Spear Soldier
- `0x06F8` `GRAVEKEEPERS_SPY` — Gravekeeper's Spy
- `0x06FB` `GRAVEKEEPERS_VASSAL` — Gravekeeper's Vassal
- `0x0701` `HELIOS_DUO_MEGISTUS` — Helios Duo Megistus
- `0x0702` `HELIOS_THE_PRIMORDIAL_SUN` — Helios - The Primordial Sun
- `0x0703` `HELIOS_TRICE_MEGISTUS` — Helios Trice Megistus
- `0x0704` `LADY_OF_D` — Lady of D.
- `0x0705` `LEVEL_EATER` — Level Eater
- `0x0706` `LIGHTRAY_DAEDALUS` — Lightray Daedalus
- `0x0707` `LIGHTRAY_GEARFRIED` — Lightray Gearfried
- `0x0708` `GRAVEKEEPERS_VISIONARY` — Gravekeeper's Visionary
- `0x0709` `GRAVEKEEPERS_WATCHER` — Gravekeeper's Watcher
- `0x070A` `MASTER_HYPERION` — Master Hyperion
- `0x070B` `MEZUKI` — Mezuki
- `0x070C` `NECROFACE` — Necroface
- `0x0712` `NUMBER_39_UTOPIA` — Number 39: Utopia
- `0x0713` `OCEAN_DRAGON_LORD_NEO_DAEDALUS` — Ocean Dragon Lord - Neo-Daedalus
- `0x0714` `POSEIDRA_THE_ATLANTEAN_DRAGON` — Poseidra, the Atlantean Dragon
- `0x0715` `MAXX_C` — Maxx C
- `0x071E` `SILENT_SWORDSMAN_LV3` — Silent Swordsman LV3
- `0x071F` `SILENT_SWORDSMAN_LV5` — Silent Swordsman LV5
- `0x0720` `SILENT_SWORDSMAN_LV7` — Silent Swordsman LV7
- `0x0721` `SOUL_ABSORBING_BONE_TOWER` — Soul-Absorbing Bone Tower
- `0x0722` `SPINED_GILLMAN` — Spined Gillman
- `0x0723` `SUBSTITOAD` — Substitoad
- `0x0724` `THE_AGENT_OF_DESTRUCTION_VENUS` — The Agent of Destruction - Venus
- `0x0725` `THE_AGENT_OF_ENTROPY_URANUS` — The Agent of Entropy - Uranus
- `0x0726` `THE_AGENT_OF_MIRACLES_JUPITER` — The Agent of Miracles - Jupiter
- `0x0729` `THE_CALCULATOR` — The Calculator
- `0x072A` `THUNDER_END_DRAGON` — Thunder End Dragon
- `0x072B` `TOADALLY_AWESOME` — Toadally Awesome
- `0x072C` `TREEBORN_FROG` — Treeborn Frog
- `0x072D` `TROOP_DRAGON` — Troop Dragon
- `0x072E` `TUALATIN` — Tualatin
- `0x072F` `VICTORIA` — Victoria
- `0x0730` `WARM_WORM` — Warm Worm
- `0x0731` `WHITE_HORNED_DRAGON` — White-Horned Dragon
- `0x0732` `ZERADIAS_HERALD_OF_HEAVEN` — Zeradias, Herald of Heaven
- `0x0733` `THE_AGENT_OF_MYSTERU_EARTH` — The Agent of Mystery - Earth

### Spell (286)

- `0x0326` `CARD_OF_DEMISE` — Card Of Demise
- `0x0327` `CARD_OF_SANCTITY` — Card Of Sanctity
- `0x0328` `SHIELD_AND_SWORD` — Shield And Sword
- `0x032A` `CHAIN_ENERGY` — Chain Energy
- `0x032C` `EXCHANGE` — Exchange
- `0x032E` `MAGE_POWER` — Mage Power
- `0x0331` `UNITED_WE_STAND` — United We Stand
- `0x0332` `WAVE_MOTION_CANNON` — Wave Motion Cannon
- `0x0334` `PYRAMID_OF_LIGHT` — Pyramid of Light
- `0x0335` `SOUL_EXCHANGE` — Soul Exchange
- `0x0336` `MYSTICAL_SPACE_TYPHOON` — Mystical Space Typhoon
- `0x0338` `DOUBLE_SUMMON` — Double Summon
- `0x033C` `COST_DOWN` — Cost Down
- `0x033D` `ANCIENT_RULES` — Ancient Rules
- `0x033F` `SEAL_OF_ORICHALCOS` — Seal of Orichalcos
- `0x0341` `RIRYOKU` — Riryoku
- `0x0343` `SAGES_STONE` — Sage's Stone
- `0x0345` `DARK_MAGIC_CURTAIN` — Dark Magic Curtain
- `0x034A` `GUARDIAN_TREASURE` — Guardian Treasure
- `0x0350` `GOBLIN_THIEF` — Goblin Thief
- `0x0353` `BLOCK_ATTACK` — Block Attack
- `0x0354` `DELINQUENT_DUO` — Delinquent Duo
- `0x0356` `METEOR_OF_DESTRUCTION` — Meteor of Destruction
- `0x0357` `TOLL` — Toll
- `0x0358` `RAIN_OF_MERCY` — Rain of Mercy
- `0x035B` `UPSTART_GOBLIN` — Upstart Goblin
- `0x035D` `RELOAD` — Reload
- `0x036B` `THOUSAND_ENERGY` — Thousand Energy
- `0x036C` `THE_DARK_DOOR` — The Dark Door
- `0x0372` `THE_FORCEFUL_SENTRY` — The Forceful Sentry
- `0x037A` `LIMITER_REMOVAL` — Limiter Removal
- `0x0387` `CARD_DESTRUCTION` — Card Destruction
- `0x0388` `DARK_ROOM_OF_NIGHTMARE` — Dark Room Of Nightmare
- `0x038A` `GRACEFUL_CHARITY` — Graceful Charity
- `0x038C` `TRIANGLE_POWER` — Triangle Power
- `0x038D` `TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE` — Twin Swords of Flashing Light - Tryce
- `0x038E` `THOUSAND_KNIVES` — Thousand Knives
- `0x038F` `SOUL_TAKER` — Soul Taker
- `0x0399` `NEGATIVE_ENERGY` — Negative Energy
- `0x039C` `PRECIOUS_CARDS_FROM_BEYOND` — Precious Cards From Beyond
- `0x039E` `FINAL_COUNTDOWN` — Final Countdown
- `0x03A1` `BURNING_LAND` — Burning Land
- `0x03AA` `GRACEFUL_DICE` — Graceful Dice
- `0x03AC` `CHAOS_GREED` — Chaos Greed
- `0x03AD` `BOOK_OF_MOON` — Book of Moon
- `0x03B2` `RAREGOLD_ARMOR` — Raregold Armor
- `0x03B4` `THUNDER_CRASH` — Thunder Crash
- `0x03BD` `LEVEL_LIMIT_AREA_B` — Level Limit Area B
- `0x03C2` `CONFISCATION` — Confiscation
- `0x03C6` `DARK_SNAKE_SYNDROME` — Dark Snake Syndrome
- `0x03C8` `GRAVEKEEPERS_SERVANT` — Gravekeeper's Servant
- `0x03CA` `KNIGHTS_TITLE` — Knight's Title
- `0x03CC` `KISHIDO_SPIRIT` — Kishido Spirit
- `0x03D0` `CREATURE_SWAP` — Creature Swap
- `0x03D7` `THE_FLUTE_OF_SUMMONING_DRAGON` — The Flute of Summoning Dragon
- `0x03D9` `VENGEFUL_BOG_SPIRIT` — Vengeful Bog Spirit
- `0x03DF` `KAISER_COLOSSEUM` — Kaiser Colosseum
- `0x03E0` `NIGHTMARE_WHEEL` — Nightmare Wheel
- `0x03E4` `ECTOPLASMER` — Ectoplasmer
- `0x03E7` `BIG_BANG_SHOT` — Big Bang Shot
- `0x03E8` `POLYMERIZATION` — Polymerization
- `0x03FB` `SPELL_ECONOMICS` — Spell Economics
- `0x03FC` `THE_SANCTUARY_IN_THE_SKY` — The Sanctuary in the Sky
- `0x0402` `BOOK_OF_LIFE` — Book of Life
- `0x0403` `BOOK_OF_TAIYOU` — Book of Taiyou
- `0x0404` `DE_FUSION` — De-Fusion
- `0x0405` `DIFFUSION_WAVE_MOTION` — Diffusion Wave-Motion
- `0x0406` `AUTONOMOUS_ACTION_UNIT` — Autonomous Action Unit
- `0x0408` `A_LEGENDARY_OCEAN` — A Legendary Ocean
- `0x040A` `DEDICATION_THROUGH_LIGHT_AND_DARKNESS` — Dedication through Light and Darkness
- `0x0416` `MIRACLE_FUSION` — Miracle Fusion
- `0x042E` `FUSION_RECOVERY` — Fusion Recovery
- `0x042F` `SKYSCRAPER` — Skyscraper
- `0x0430` `H_HEATED_HEART` — H - Heated Heart
- `0x0431` `E_EMERGENCY_CALL` — E - Emergency Call
- `0x0432` `R_RIGHTEOUS_JUSTICE` — R - Righteous Justice
- `0x0433` `O_OVERSOUL` — O - Oversoul
- `0x0434` `FUTURE_FUSION` — Future Fusion
- `0x043A` `CYBERNETIC_FUSION_SUPPORT` — Cybernetic Fusion Support
- `0x043B` `OVERLOAD_FUSION` — Overload Fusion
- `0x043C` `POWER_BOND` — Power Bond
- `0x043D` `FUSION_SAGE` — Fusion Sage
- `0x0451` `VALHALLA_HALL_OF_THE_FALLEN` — Valhalla, Hall of the Fallen
- `0x0453` `DIVINE_SANCTUARY` — Divine Sanctuary
- `0x0454` `COURT_OF_JUSTICE` — Court of Justice
- `0x0456` `PREMATURE_BURIAL` — Premature Burial
- `0x045E` `TRIBUTE_DOLL` — Tribute Doll
- `0x045F` `TRADE_IN` — Trade-In
- `0x0466` `A_HERO_LIVES` — A Hero Lives
- `0x0467` `A_WINGBEAT_OF_GIANT_DRAGON` — A Wingbeat of Giant Dragon
- `0x0468` `ALLURE_OF_DARKNESS` — Allure of Darkness
- `0x0471` `BACKUP_SQUAD` — Backup Squad
- `0x047C` `BERSERKER_SOUL` — Berserker Soul
- `0x047E` `BUBBLE_BLASTER` — Bubble Blaster
- `0x047F` `BURDEN_OF_THE_MIGHTY` — Burden of the Mighty
- `0x0480` `CALL_OF_THE_MUMMY` — Call of the Mummy
- `0x0482` `CELESTIAL_SWORD_EATOS` — Celestial Sword - Eatos
- `0x0483` `CHAOS_FORM` — Chaos Form
- `0x0484` `CHICKEN_GAME` — Chicken Game
- `0x0488` `CLOCK_TOWER_PRISON` — Clock Tower Prison
- `0x0489` `COLD_WAVE` — Cold Wave
- `0x048A` `CONTINUOUS_DESTRUCTION_PUNCH` — Continuous Destruction Punch
- `0x048F` `CYBERNETIC_ZONE` — Cybernetic Zone
- `0x0493` `D_BURST` — D - Burst
- `0x0494` `D_FORCE` — D - Force
- `0x049A` `DARK_CITY_AT_MIDNIGHT` — Dark City at Midnight
- `0x049F` `DESTINY_DRAW` — Destiny Draw
- `0x04B1` `DIFFERENT_DIMENSION_CAPSULE` — Different Dimension Capsule
- `0x04B2` `DIMENSION_FUSION` — Dimension Fusion
- `0x04B5` `DOUBLE_SPELL` — Double Spell
- `0x04B7` `DOCTOR_D` — Doctor D
- `0x04BA` `EMERGENCY_PROVISIONS` — Emergency Provisions
- `0x04BE` `FIRES_OF_DOOMSDAY` — Fires of Doomsday
- `0x04C0` `DRAIN_TIME` — Drain Time
- `0x04C1` `FIELDS_SANCTUARY` — Fields Sanctuary
- `0x04C2` `FUSION_GATE` — Fusion Gate
- `0x04C8` `GROUND_COLLAPSE` — Ground Collapse
- `0x04C9` `HERO_FLASH` — Hero Flash!!
- `0x04CA` `INSECT_IMITATION` — Insect Imitation
- `0x04CB` `INSTANT_FUSION` — Instant Fusion
- `0x04DE` `MAGICAL_DIMENSION` — Magical Dimension
- `0x04E2` `MAGICAL_STONE_EXCAVATION` — Magical Stone Excavation
- `0x04E6` `MASK_OF_DISPEL` — Mask of Dispel
- `0x04E7` `MASK_OF_THE_ACCURSED` — Mask of the Accursed
- `0x04E8` `MAUSOLEUM_OF_THE_EMPEROR` — Mausoleum of the Emperor
- `0x04EA` `METAMORPHOSIS` — Metamorphosis
- `0x04EC` `MIRAGE_OF_NIGHTMARE` — Mirage of Nightmare
- `0x04EE` `MONSTER_GATE` — Monster Gate
- `0x04EF` `MONSTER_RECOVERY` — Monster Recovery
- `0x04F0` `MORALE_BOOST` — Morale Boost
- `0x04F2` `MYSTIK_WOK` — Mystik Wok
- `0x04F3` `NECROVALLEY` — Necrovalley
- `0x04F8` `OVER_DESTINY` — Over Destiny
- `0x04F9` `PAINFUL_CHOICE` — Painful Choice
- `0x04FA` `PANDEMONIUM` — Pandemonium
- `0x04FB` `PARALLEL_WORLD_FUSION` — Parallel World Fusion
- `0x04FC` `PHOTON_GENERATOR_UNIT` — Photon Generator Unit
- `0x04FD` `POISON_OF_THE_OLD_MAN` — Poison of the Old Man
- `0x0502` `REAPER_SCYTHE_DREADSCYTHE` — Reaper Scythe - Dreadscythe
- `0x0504` `RED_EYES_TRANSMIGRATION` — Red-Eyes Transmigration
- `0x050B` `SCAPEGOAT` — Scapegoat
- `0x050C` `SECOND_COIN_TOSS` — Second Coin Toss
- `0x050D` `SECRET_VILLAGE_OF_THE_SPELLCASTERS` — Secret Village of the Spellcasters
- `0x050E` `SHARE_THE_PAIN` — Share the Pain
- `0x0513` `SPARK_BLASTER` — Spark Blaster
- `0x0514` `SKYSCRAPER_2_HERO_CITY` — Skyscraper 2 - Hero City
- `0x0515` `SPELL_ABSORPTION` — Spell Absorption
- `0x0519` `STRAY_LAMBS` — Stray Lambs
- `0x051D` `SUPER_POLYMERIZATION` — Super Polymerization
- `0x051E` `TERRAFORMING` — Terraforming
- `0x051F` `THE_A_FORCES` — The A. Forces
- `0x0522` `THE_CLAW_OF_HERMOS` — The Claw of Hermos
- `0x0525` `THE_EYE_OF_TIMAEUS` — The Eye of Timaeus
- `0x0526` `THE_FANG_OF_CRITIAS` — The Fang of Critias
- `0x0527` `THE_LAW_OF_THE_NORMAL` — The Law of the Normal
- `0x0529` `THE_SHALLOW_GRAVE` — The Shallow Grave
- `0x052D` `TOON_WORLD` — Toon World
- `0x0536` `WHITE_DRAGON_RITUAL` — White Dragon Ritual
- `0x0537` `WILD_NATURES_RELEASE` — Wild Nature's Release
- `0x053A` `ALLURING_MIRROR_SPLIT` — Alluring Mirror Split
- `0x053E` `AROMA_GARDEN` — Aroma Garden
- `0x053F` `AROMA_GARDENING` — Aroma Gardening
- `0x0546` `ATTACK_PHEROMONES` — Attack Pheromones
- `0x054A` `BOND_BETWEEN_TEACHER_AND_STUDENT` — Bond Between Teacher and Student
- `0x054E` `CUP_OF_ACE` — Cup of Ace
- `0x0550` `DARK_CALLING` — Dark Calling
- `0x0551` `DARK_CONTACT` — Dark Contact
- `0x0552` `DARK_FUSION` — Dark Fusion
- `0x0553` `DARK_MAGIC_ATTACK` — Dark Magic Attack
- `0x0554` `DARK_MAGIC_INHERITANCE` — Dark Magic Inheritance
- `0x0555` `DARK_MAGIC_VEIL` — Dark Magic Veil
- `0x0556` `DARK_MAGICAL_CIRCLE` — Dark Magical Circle
- `0x055B` `DRAGON_RAVINE` — Dragon Ravine
- `0x055C` `DRAGON_SHRINE` — Dragon Shrine
- `0x0562` `EL_SHADDOLL_FUSION` — El Shaddoll Fusion
- `0x0578` `HARPIES_HUNTING_GROUND` — Harpies' Hunting Ground
- `0x057F` `HYSTERIC_SIGN` — Hysteric Sign
- `0x0589` `MOLTING_ESCAPE` — Molting Escape
- `0x058A` `MYSTIC_MINE` — Mystic Mine
- `0x058B` `NEPHE_SHADDOLL_FUSION` — Nephe Shaddoll Fusion
- `0x058C` `NEUTRON_BLAST` — Neutron Blast
- `0x0592` `REPTILANNE_RAGE` — Reptilianne Rage
- `0x0598` `REPTILIANNE_POISON` — Reptilianne Poison
- `0x059B` `REPTILIANNE_SPAWN` — Reptilianne Spawn
- `0x059E` `RETURN_OF_THE_DRAGON_LORDS` — Return of the Dragon Lords
- `0x05A3` `SHADDOLL_FUSION` — Shaddoll Fusion
- `0x05A8` `SILVERS_CRY` — Silver's Cry
- `0x05A9` `SNAKE_RAIN` — Snake Rain
- `0x05AC` `SUPREME_KINGS_CASTLE` — Supreme King's Castle
- `0x05AD` `THAT_GRASS_LOOKS_GREENER` — That Grass Looks Greener
- `0x05AF` `THE_MELODY_OF_AWAKENING_DRAGON` — The Melody of Awakening Dragon
- `0x05B3` `TRIANGLE_ECSTASY_SPARK` — Triangle Ecstasy Spark
- `0x05BA` `VENOM_SHOT` — Venom Shot
- `0x05BC` `VENOM_SWAMP` — Venom Swamp
- `0x05BD` `VIPERS_REBIRTH` — Viper's Rebirth
- `0x05C0` `ACE_OF_SWORD` — Ace of Sword
- `0x05D0` `CHARGE_OF_THE_LIGHT_BRIGADE` — Charge of the Light Brigade
- `0x05D6` `COCOON_PARTY` — Cocoon Party
- `0x05D7` `COCOON_REBIRTH` — Cocoon Rebirth
- `0x05D8` `COLOSSEUM_CAGE_OF_THE_GLADIATOR_BEASTS` — Colosseum - Cage of the Gladiator Beasts
- `0x05D9` `CONTACT` — Contact
- `0x05DA` `CONVERT_CONTACT` — Convert Contact
- `0x05EF` `GLADIATOR_BEAST_BATTLE_HALBERD` — Gladiator Beast's Battle Halberd
- `0x0606` `GLADIATOR_BEASTS_BATTLE_ARCHFIEND_SHIELD` — Gladiator Beast's Battle Archfiend Shield
- `0x0607` `GLADIATOR_BEASTS_BATTLE_GLADIUS` — Gladiator Beast's Battle Gladius
- `0x0608` `GLADIATOR_BEASTS_BATTLE_MANICA` — Gladiator Beast's Battle Manica
- `0x060A` `INSTANT_NEO_SPACE` — Instant Neo Space
- `0x060E` `LIGHT_BARRIER` — Light Barrier
- `0x060F` `LIGHT_FORCE` — Light Force
- `0x0613` `LIGHTSWORN_SABRE` — Lightsworn Sabre
- `0x0614` `LIGHTSWORN_SANCTUARY` — Lightsworn Sanctuary
- `0x061A` `MIRACLE_CONTACT` — Miracle Contact
- `0x061C` `NEO_SPACE` — Neo Space
- `0x0624` `NEX` — NEX
- `0x0626` `PENTACLE_OF_ACE` — Pentacle of Ace
- `0x0628` `REALM_OF_LIGHT` — Realm of Light
- `0x062F` `SOLAR_RECHARGE` — Solar Recharge
- `0x0630` `SUIT_OF_SWORD_X` — Suit of Sword X
- `0x0634` `TWLIGHT_TWIN_DRAGONS` — Twilight Twin Dragons
- `0x063C` `ANCIENT_GEAR_CASTLE` — Ancient Gear Castle
- `0x063D` `ANCIENT_GEAR_DRILL` — Ancient Gear Drill
- `0x063F` `ANCIENT_GEAR_EXPLOSIVE` — Ancient Gear Explosive
- `0x0640` `ANCIENT_GEAR_FACTORY` — Ancient Gear Factory
- `0x0641` `ANCIENT_GEAR_FIST` — Ancient Gear Fist
- `0x0643` `ANCIENT_GEAR_FUSION` — Ancient Gear Fusion
- `0x064B` `ANCIENT_GEAR_TANK` — Ancient Gear Tank
- `0x064C` `ANCIENT_GEAR_WORKSHOP` — Ancient Gear Workshop
- `0x064D` `ANCIENT_LEAF` — Ancient Leaf
- `0x0650` `ARCANE_BARRIER` — Arcane Barrier
- `0x0655` `BIG_EVOLUTION_PILL` — Big Evolution Pill
- `0x0658` `CHAIN_STRIKE` — Chain Strike
- `0x0659` `CHAIN_SUMMONING` — Chain Summoning
- `0x0664` `DARK_MAGICIAN_CIRCLE` — Dark Magical Circle
- `0x0665` `DE_SYNCHRO` — De-Synchro
- `0x0667` `DOUBLE_TOOL_C_AND_D` — Double Tool C&D
- `0x0668` `END_OF_THE_WORLD` — End of the World
- `0x066B` `FACTORY_OF_ONE_HUNDRED_MACHINES` — Factory of 100 Machines
- `0x066C` `FIELD_BARRIER` — Field Barrier
- `0x0670` `GADGET_BOX` — Gadget Box
- `0x0671` `GEARTOWN` — Geartown
- `0x0672` `GLADIATOR_PROVING_GROUND` — Gladiator Proving Ground
- `0x0673` `GRAND_CONVERGENCE` — Grand Convergence
- `0x067A` `DRAGONS_MIRROR` — Dragon's Mirror
- `0x067E` `LEVEL_TUNING` — Level Tuning
- `0x0688` `MORPHTRONIC_ACCELERATOR` — Morphtronic Accelerator
- `0x068F` `MORPHTRONIC_CONVERTER` — Morphtronic Converter
- `0x0690` `MORPHTRONIC_CORD` — Morphtronic Cord
- `0x0693` `MORPHTRONIC_ENGINE` — Morphtronic Engine
- `0x0699` `MORPHTRONIC_MAP` — Morphtronic Map
- `0x069D` `MORPHTRONIC_REPAIR_UNIT` — Morphtronic Repair Unit
- `0x069E` `MORPHTRONIC_RUSTY_ENGINE` — Morphtronic Rusty Engine
- `0x06AA` `POWER_FILTER` — Power Filter
- `0x06AB` `PSEUDO_SPACE` — Pseudo Space
- `0x06B1` `SPELL_CHRONICLE` — Spell Chronicle
- `0x06B2` `SPELL_GEAR` — Spell Gear
- `0x06B3` `OVERFLOWING_TREASURE` — Overflowing Treasure
- `0x06C0` `UNSTABLE_EVOLUTION` — Unstable Evolution
- `0x06C3` `WATERHAZARD` — Water Hazard
- `0x06C4` `WEAPON_CHANGE` — Weapon Change
- `0x06C5` `WETLANDS` — Wetlands
- `0x06CC` `AMAZONESS_FIGHTING_SPIRIT` — Amazoness Fighting Spirit
- `0x06CD` `AMAZONESS_SPELLCASTER` — Amazoness Spellcaster
- `0x06CE` `ANTE` — Ante
- `0x06CF` `AQUA_JET` — Aqua Jet
- `0x06DB` `DOUBLE_CYCLONE` — Double Cyclone
- `0x06DC` `FORBIDDEN_CHALICE` — Forbidden Chalice
- `0x06DD` `FORBIDDEN_DRESS` — Forbidden Dress
- `0x06DE` `FORBIDDEN_LANCE` — Forbidden Lance
- `0x06F3` `GRAVEKEEPERS_INSCRIPTION` — Gravekeeper's Inscription
- `0x06F9` `GRAVEKEEPERS_STELE` — Gravekeeper's Stele
- `0x06FD` `INFECTED_MAIL` — Infected Mail
- `0x06FE` `INFERNO_FIRE_BLAST` — Inferno Fire Blast
- `0x06FF` `INFERNO_TEMPEST` — Inferno Tempest
- `0x0700` `LEMURIA_THE_FORGOTTEN_CITY` — Lemuria, the Forgotten City
- `0x070D` `MORAY_OF_GREED` — Moray of Greed
- `0x070E` `OIL` — Oil
- `0x070F` `ONE_DAY_OF_PEACE` — One Day of Peace
- `0x0710` `POT_OF_AVARICE` — Pot of Avarice
- `0x0711` `REASONING` — Reasoning
- `0x0716` `OBLITERATE_BLAZE` — Obliterate!!! Blaze
- `0x071A` `ROYAL_TRIBUTE` — Royal Tribute
- `0x071B` `SALVAGE` — Salvage
- `0x071C` `SHARD_OF_GREED` — Shard of Greed
- `0x071D` `SURFACE` — Surface
- `0x0727` `THE_SACRED_WATERS_IN_THE_SKY` — The Sacred Waters in the Sky
- `0x0728` `TWISTER` — Twister

### Trap (131)

- `0x0322` `DECK_DESTRUCTION_VIRUS` — Deck Destruction Virus
- `0x0330` `ULTIMATE_OFFERING` — Ultimate Offering
- `0x033A` `MASK_OF_RESTRICT` — Mask of Restrict
- `0x033B` `FAIRY_BOX` — Fairy Box
- `0x033E` `MAGIC_JAMMER` — Magic Jammer
- `0x0349` `SKILL_DRAIN` — Skill Drain
- `0x034B` `JAR_OF_GREED` — Jar of Greed
- `0x034D` `OJAMA_TRIO` — Ojama Trio
- `0x0352` `MAGIC_CYLINDER` — Magic Cylinder
- `0x0355` `DRAINING_SHIELD` — Draining Shield
- `0x035C` `NEGATE_ATTACK` — Negate Attack
- `0x035F` `SECRET_BARREL` — Secret Barrel
- `0x0360` `ROBBIN_GOBLIN` — Robbin' Goblin
- `0x0361` `ROBBIN_ZOMBIE` — Robbin' Zombie
- `0x0362` `CALL_OF_THE_HAUNTED` — Call of the Haunted
- `0x036A` `TIME_SEAL` — Time Seal
- `0x036E` `SELF_DESTRUCT_BUTTON` — Self-Destruct Button
- `0x036F` `SKULL_INVITATION` — Skull Invitation
- `0x037B` `JUST_DESERTS` — Just Deserts
- `0x037D` `GRAVITY_BIND` — Gravity Bind
- `0x037E` `GIFT_OF_THE_MYSTICAL_ELF` — Gift Of The Mystical Elf
- `0x037F` `RECKLESS_GREED` — Reckless Greed
- `0x0384` `BLASTING_THE_RUINS` — Blasting The Ruins
- `0x0385` `CURSE_OF_DARKNESS` — Curse Of Darkness
- `0x0386` `COFFIN_SELLER` — Coffin Seller
- `0x0390` `SOLAR_RAY` — Solar Ray
- `0x0391` `SOLEMN_WISHES` — Solemn Wishes
- `0x0395` `IMPERIAL_ORDER` — Imperial Order
- `0x0397` `ROYAL_DECREE` — Royal Decree
- `0x03A5` `DROP_OFF` — Drop Off
- `0x03B6` `SEVEN_TOOLS_OF_THE_BANDIT` — Seven Tools of the Bandit
- `0x03B7` `RIVALRY_OF_WARLORDS` — Rivalry of Warlords
- `0x03B8` `RING_OF_DESTRUCTION` — Ring of Destruction
- `0x03C0` `BLAST_HELD_BY_A_TRIBUTE` — Blast Held by a Tribute
- `0x03C7` `JAR_ROBBER` — Jar Robber
- `0x03D4` `BOTTOMLESS_SHIFTING_SAND` — Bottomless Shifting Sand
- `0x03DA` `WALL_OF_REVEALING_LIGHT` — Wall of Revealing Light
- `0x03DB` `WORLD_SUPPRESSION` — World Suppression
- `0x03E1` `MIRROR_WALL` — Mirror Wall
- `0x03E3` `DUST_TORNADO` — Dust Tornado
- `0x03FD` `MIRROR_FORCE` — Mirror Force
- `0x03FE` `LEVEL_LIMIT_AREA_A` — Level Limit - Area A
- `0x0452` `ANGELS_TEAR` — Angel's Tear
- `0x0465` `A_HERO_EMERGES` — A Hero Emerges
- `0x046B` `ANTI_SPELL_FRAGRANCE` — Anti-Spell Fragrance
- `0x046C` `APPROPRIATE` — Appropriate
- `0x046E` `APPARATION` — Apparition
- `0x046F` `ATTACK_GUIDANCE_ARMOR` — Attack Guidance Armor
- `0x0470` `ATTACK_REFLECTOR_UNIT` — Attack Reflector Unit
- `0x0477` `ATTACK_AND_RECEIVE` — Attack and Receive
- `0x0478` `BACKFIRE` — Backfire
- `0x0490` `D_TACTICS` — D - Tactics
- `0x0491` `D_TIME` — D - Time
- `0x0492` `DAMAGE_POLARIZER` — Damage Polarizer
- `0x049D` `DES_COUNTERBLOW` — Des Counterblow
- `0x04B6` `DRAGON_S_RAGE` — Dragon's Rage
- `0x04B9` `DOPPELGANGER` — Doppelganger
- `0x04BC` `FATAL_ABACUS` — Fatal Abacus
- `0x04BF` `FORCED_REQUISITION` — Forced Requisition
- `0x04C3` `GIFT_CARD` — Gift Card
- `0x04D8` `LAST_TURN` — Last Turn
- `0x04DF` `MAGICAL_HATS` — Magical Hats
- `0x04EB` `METEORAIN` — Meteorain
- `0x04F4` `NEEDLE_WALL` — Needle Wall
- `0x04F6` `NUMINOUS_HEALER` — Numinous Healer
- `0x0500` `RAIGEKI_BREAK` — Raigeki Break
- `0x0501` `PROPHECY` — Prophecy
- `0x0506` `RELAY_SOUL` — Relay Soul
- `0x0507` `REVERSE_OF_REVERSE` — Reverse of Reverse
- `0x0509` `ROPE_OF_LIFE` — Rope of Life
- `0x050F` `SIXTH_SENSE` — Sixth Sense
- `0x0512` `SOLEMN_JUDGMENT` — Solemn Judgment
- `0x0517` `STATUE_OF_THE_WICKED` — Statue of the Wicked
- `0x0518` `STAUNCH_DEFENDER` — Staunch Defender
- `0x051A` `STRONGHOLD_THE_MOVING_FORTRESS` — Stronghold the Moving Fortress
- `0x052C` `TORNADO_WALL` — Tornado Wall
- `0x052F` `TRAP_DUSTSHOOT` — Trap Dustshoot
- `0x053B` `AMBUSH_FANGS` — Ambush Fangs
- `0x0549` `BLESSED_WINDS` — Blessed Winds
- `0x054C` `CHAIN_MATERIAL` — Chain Material
- `0x054F` `DAMAGE_REPTILE` — Damage = Reptile
- `0x0558` `DARK_RENEWAL` — Dark Renewal
- `0x055A` `DRIED_WINDS` — Dried Winds
- `0x0567` `ETERNAL_SOUL` — Eternal Soul
- `0x057D` `HUMID_WINDS` — Humid Winds
- `0x057E` `HYSTERIC_PARTY` — Hysteric Party
- `0x0585` `MAGICIAN_NAVIGATION` — Magician Navigation
- `0x058D` `OFFERING_TO_THE_SNAKE_DEITY` — Offering to the Snake Deity
- `0x0591` `RED_REBOOT` — Red Reboot
- `0x05A0` `SHADDOLL_CORE` — Shaddoll Core
- `0x05A6` `SHADDOLL_SCHISM` — Shaddoll Schism
- `0x05AA` `SNAKE_WHISTLE` — Snake Whistle
- `0x05B7` `VENOM_BURN` — Venom Burn
- `0x05C1` `ACE_OF_WAND` — Ace of Wand
- `0x05C2` `ARCANA_CALL` — Arcana Call
- `0x0605` `GLADIATOR_BEAST_WAR_CHARIOT` — Gladiator Beast War Chariot
- `0x0609` `GLORIOUS_ILLUSION` — Glorious Illusion
- `0x0610` `LIGHT_OF_DESTRUCTION` — Light of Destruction
- `0x0611` `LIGHT_SPIRAL` — Light Spiral
- `0x0612` `LIGHTSWORN_BARRIER` — Lightsworn Barrier
- `0x0625` `NEXT` — NEXT
- `0x062B` `REVERSAL_OF_FATE` — Reversal of Fate
- `0x0631` `THUMBS_DOWN` — Thumbs Down
- `0x0632` `TOUR_OF_DOOM` — Tour of Doom
- `0x0633` `TROJAN_GLADIATOR_BEAST` — Trojan Gladiator Beast
- `0x0635` `VANQUISHING_LIGHT` — Vanquishing Light
- `0x0637` `ALL_OUT_ATTACKS` — All-Out Attacks
- `0x0654` `BATTLE_MANIA` — Battle Mania
- `0x065D` `CROSS_DIMENSONAL_DUEL` — Cross-Dimensional Duel
- `0x0663` `DAMAGE_EQUALS_REPTILE` — Damage = Reptile
- `0x066A` `EXCHANGE_OF_THE_SPIRIT` — Exchange of the Spirit
- `0x066F` `FOSSIL_EXCAVATION` — Fossil Excavation
- `0x067B` `HUNTING_INSTINCT` — Hunting Instinct
- `0x067C` `ICARUS_ATTACK` — Icarus Attack
- `0x0681` `MACRO_COSMOS` — Macro Cosmos
- `0x0682` `MAGICAL_ARM_SHIELD` — Magical Arm Shield
- `0x0684` `MAGICIANS_CIRCLE` — Magician's Circle
- `0x0689` `MORPHTRONIC_BIND` — Morphtronic Bind
- `0x0694` `MORPHTRONIC_FORCEFIELD` — Morphtronic Forcefield
- `0x0695` `MORPHTRONIC_IMPACT_RETURN` — Morphtronic Impact Return
- `0x069A` `MORPHTRONIC_MONITRON` — Morphtronic Monitron
- `0x06A2` `MORPHTRONIC_MIXUP` — Morphtronic Mix-up
- `0x06AE` `SCRAP_IRON_SCARECROW` — Scrap-Iron Scarecrow
- `0x06C1` `URGENT_TUNING` — Urgent Tuning
- `0x06DF` `DRAMATIC_RESCUE` — Dramatic Rescue
- `0x06E0` `FORGOTTEN_TEMPLE_OF_THE_DEEP` — Forgotten Temple of the Deep
- `0x06FA` `GRAVEKEEPERS_TRAP` — Gravekeeper's Trap
- `0x06FC` `HALF_COUNTER` — Half Counter
- `0x0717` `QUEENS_PAWN` — Queen's Pawn
- `0x0718` `RITE_OF_SPIRIT` — Rite of Spirit
- `0x0719` `SOUL_LEVY` — Soul Levy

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
