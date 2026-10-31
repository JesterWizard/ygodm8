# Custom Card Keep List (Pre-GX, GX and 5D's Eras)

Curated subset of the **1,287-card custom trunk** (IDs 801+). The keep list follows one rule: a custom card stays if its era is `PRE_GX` (first TCG print before **The Lost Millennium**, 2005-06-01), its `series_era` is `GX` (first print from The Lost Millennium up to The Duelist Genesis, 2008-09-02), or its `series_era` is `FIVE_DS` (first English TCG print from The Duelist Genesis, 2008-09-02, up to before the first Xyz products, mid-2011). The GX era went back into the build on 2026-10-31, and the 5D's era (`FIVE_DS`) went back on 2026-10-31 by designer decision. Everything else stays in the manifest but is trimmed from the build's trunk, shop and card tables.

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

Design goal: one classification file, one keep rule, one command to rebuild. Cards in the PRE_GX, GX and 5D's eras stay in, including ones with no effect code yet. Those cards are kept on purpose, so the old "excluded (unwired)" group no longer exists.

Machine-readable list: [`tools/custom_card_keep_list.json`](../tools/custom_card_keep_list.json). Classification: [`documentation/card_streamlining/era_classification.json`](card_streamlining/era_classification.json).

---

## Plan

### Summary

| Metric | Count |
|--------|------:|
| Custom trunk total | 1287 |
| **Keep** (`era` = `PRE_GX`, 352; or `series_era` = `GX`, 388; or `series_era` = `FIVE_DS`, 157) | 897 |
| **Trimmed** (`GX_OR_LATER` with another `series_era`, or `NO_TCG` outside the GX and 5D's eras) | 390 |
| Unsure entries (default call applied, see below) | 57 |

Build result with the keep list on (default): `NUM_TOTAL_CARDS` = `0x06A2` (1698 = IDs `0x0000`–`0x0320` + 897 kept custom cards at `0x0321`–`0x06A1`), `NUM_CUSTOM_CARDS` = 897.

### Policy

1. **Keep** — the card's earliest TCG (English) print is before 2005-06-01. Any product counts: booster, starter or structure deck, tin, promo, video-game promo, tournament pack, movie pack.
2. **Keep (GX era)** — the card is not `PRE_GX` but its `series_era` is `GX`: first print from 2005-06-01 up to The Duelist Genesis (2008-09-02). `NO_TCG` cards are placed by the series they first appeared in, so a GX `NO_TCG` card is kept too.
3. **Keep (5D's era)** — the card is not `PRE_GX` but its `series_era` is `FIVE_DS`: first English TCG print from The Duelist Genesis (2008-09-02) up to before the first Xyz products (mid-2011). `NO_TCG` cards are placed by the series they first appeared in, so a 5D's `NO_TCG` card is kept too.
4. **Trim** — every other card: first print on or after the first Xyz products (Zexal, Arc-V, VRAINS and later), or never printed as a real card outside the GX and 5D's eras.
5. **No hand exceptions.** Archetype caps, the unwired-exclusion list and the Morphtronic cut from the 2026-09-04 trim are gone. An unwired pre-GX card is kept.
6. **Earliest print wins.** A card printed early and reprinted later counts as pre-GX.

The `policy` string in the JSON repeats rules 1, 2 and 3. `exclude_consts` is empty.

### Changing the list

1. Edit `era` (and, if needed, `unsure`) for the card in `documentation/card_streamlining/era_classification.json`. Valid `era` values: `PRE_GX`, `GX_OR_LATER`, `NO_TCG`. `PRE_GX` is kept, and so is a non-`PRE_GX` card whose `series_era` is `GX` or `FIVE_DS`.
2. Regenerate `tools/custom_card_keep_list.json`: set `keep_consts` to every kept entry (`PRE_GX`, plus `GX` and `FIVE_DS` series) in manifest order, then update `groups.pre_gx`, `groups.gx`, `groups.five_ds`, `counts` and `generated`. There is no generator script yet (see [TODO](#todo)), so this step is manual.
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

### Monster (524)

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
- `0x0381` `THE_AGENT_OF_CREATION_VENUS` — The Agent Of Creation - Venus
- `0x0387` `DARK_DRICERATOPS` — Dark Driceratops
- `0x0389` `GREAT_MAJU_GARZETT` — Great Maju Garzett
- `0x0390` `STEALTH_BIRD` — Stealth Bird
- `0x0391` `NEEDLE_BURROWER` — Needle Burrower
- `0x0392` `KA_2_DES_SCISSORS` — KA-2 Des Scissors
- `0x0394` `GREN_MAJU_DA_EIZA` — Gren Maju Da Eiza
- `0x0396` `REAPER_ON_THE_NIGHTMARE` — Reaper on the Nightmare
- `0x0398` `MATAZA_THE_ZAPPER` — Mataza the Zapper
- `0x0399` `DOUBLE_COSTON` — Double Coston
- `0x039B` `TYRANT_DRAGON` — Tyrant Dragon
- `0x039D` `ABSORBING_KID_FROM_THE_SKY` — Absorbing Kid from the Sky
- `0x039E` `ARSENAL_BUG` — Arsenal Bug
- `0x03A0` `BATTLE_FOOTBALLER` — Battle Footballer
- `0x03A1` `DANCING_FAIRY` — Dancing Fairy
- `0x03A2` `SPIRIT_OF_THE_BREEZE` — Spirit of the Breeze
- `0x03A4` `GOBLIN_KING` — Goblin King
- `0x03A5` `GRANADORA` — Granadora
- `0x03A6` `HYPER_HAMMERHEAD` — Hyper Hammerhead
- `0x03A7` `GYAKU_GIRE_PANDA` — Gyaku-Gire Panda
- `0x03A9` `BERSERK_GORILLA` — Berserk Gorilla
- `0x03AC` `BURNING_ALGAE` — Burning Algae
- `0x03AD` `DARKLORD_MARIE` — Darklord Marie
- `0x03AE` `FENRIR` — Fenrir
- `0x03AF` `MAGICAL_MERCHANT` — Magical Merchant
- `0x03B1` `SPIRIT_REAPER` — Spirit Reaper
- `0x03B3` `TORPEDO_FISH` — Torpedo Fish
- `0x03B7` `SASUKE_SAMURAI_2` — Sasuke Samurai #2
- `0x03B8` `SASUKE_SAMURAI_3` — Sasuke Samurai #3
- `0x03B9` `SERVANT_OF_CATABOLISM` — Servant of Catabolism
- `0x03BA` `MAN_THRO_TRO` — Man-Thro-Thro
- `0x03BC` `SPIRIT_RYU` — Spirit Ryu
- `0x03BD` `AMAZONESS_TIGER` — Amazoness Tiger
- `0x03BF` `D_D_WARRIOR` — D.D. Warrior
- `0x03C1` `BREAKER_THE_MAGICAL_WARRIOR` — Breaker the Magical Warrior
- `0x03C2` `DES_KANGAROO` — Des Kangaroo
- `0x03C3` `DRILLAGO` — Drillago
- `0x03C7` `DICE_JAR` — Dice Jar
- `0x03C9` `JOWLS_OF_DARK_DEMISE` — Jowls of Dark Demise
- `0x03CB` `POSSESSED_DARK_SOUL` — Possessed Dark Soul
- `0x03CC` `ROYAL_KNIGHT` — Royal Knight
- `0x03CD` `THE_THING_IN_THE_CRATER` — The Thing in the Crater
- `0x03CF` `LESSER_FIEND` — Lesser Fiend
- `0x03D0` `SPIRIT_OF_THE_POT_OF_GREED` — Spirit of the Pot of Greed
- `0x03D1` `ZABORG_THE_THUNDER_MONARCH` — Zaborg the Thunder Monarch
- `0x03D3` `FIRE_PRINCESS` — Fire Princess
- `0x03D4` `INVADER_OF_THE_THRONE` — Invader of the Throne
- `0x03D6` `SPIRIT_CALLER` — Spirit Caller
- `0x03DA` `RYU_KISHIN_CLOWN` — Ryu-Kishin Clown
- `0x03DB` `DARK_DUST_SPIRIT` — Dark Dust Spirit
- `0x03DC` `GHOST_KNIGHT_OF_JACKAL` — Ghost Knight of Jackal
- `0x03E0` `MAJU_GARZETT` — Maju Garzett
- `0x03E3` `LEVIA_DRAGON_DAEDALUS` — Levia Dragon Daedalus
- `0x03E4` `THEBAN_NIGHTMARE` — Theban Nightmare
- `0x03E7` `CYBER_DRAGON` — Cyber Dragon
- `0x03E8` `CYBER_TWIN_DRAGON` — Cyber Twin Dragon
- `0x03E9` `CYBER_END_DRAGON` — Cyber End Dragon
- `0x03EA` `CAIUS_THE_SHADOW_MONARCH` — Caius the Shadow Monarch
- `0x03EB` `MOBIUS_THE_FROST_MONARCH` — Mobius the Frost Monarch
- `0x03EC` `PROTO_CYBER_DRAGON` — Proto-Cyber Dragon
- `0x03ED` `AMAZONESS_ARCHER` — Amazoness Archer
- `0x03EE` `ELEMENTAL_HERO_AVIAN` — Elemental HERO Avian
- `0x03EF` `ELEMENTAL_HERO_BURSTINATRIX` — Elemental HERO Burstinatrix
- `0x03F0` `ELEMENTAL_HERO_SPARKMAN` — Elemental HERO Sparkman
- `0x03F1` `ELEMENTAL_HERO_BUBBLEMAN` — Elemental HERO Bubbleman
- `0x03F2` `ELEMENTAL_HERO_WILDHEART` — Elemental HERO Wildheart
- `0x03F3` `ELEMENTAL_HERO_BLADEDGE` — Elemental HERO Bladedge
- `0x03F4` `ELEMENTAL_HERO_CLAYMAN` — Elemental HERO Clayman
- `0x03F5` `ELEMENTAL_HERO_MUDBALLMAN` — Elemental HERO Mudballman
- `0x03F6` `HARPIE_LADY_1` — Harpie Lady 1
- `0x03F7` `HARPIE_LADY_2` — Harpie Lady 2
- `0x03F8` `HARPIE_LADY_3` — Harpie Lady 3
- `0x03FD` `BLOWBACK_DRAGON` — Blowback Dragon
- `0x03FE` `CHAOS_COMMAND_MAGICIAN` — Chaos Command Magician
- `0x0404` `ELEMENTAL_HERO_RAMPART_BLASTER` — Elemental HERO Rampart Blaster
- `0x0406` `DARK_MAGICIAN_OF_CHAOS` — Dark Magician of Chaos
- `0x0408` `ELEMENTAL_HERO_STEAM_HEALER` — Elemental HERO Steam Healer
- `0x0409` `ELEMENTAL_HERO_PHOENIX_ENFORCER` — Elemental HERO Phoenix Enforcer
- `0x040A` `ELEMENTAL_HERO_SHINING_PHOENIX_ENFORCER` — Elemental HERO Shining Phoenix Enforcer
- `0x040B` `ELEMENTAL_HERO_FLAME_WINGMAN` — Elemental HERO Flame Wingman
- `0x040C` `ELEMENTAL_HERO_SHINING_FLARE_WINGMAN` — Elemental HERO Shining Flare Wingman
- `0x040D` `ELEMENTAL_HERO_TEMPEST` — Elemental HERO Tempest
- `0x040E` `ELEMENTAL_HERO_WILDEDGE` — Elemental HERO Wildedge
- `0x040F` `ELEMENTAL_HERO_THUNDER_GIANT` — Elemental HERO Thunder Giant
- `0x0410` `ELEMENTAL_HERO_MARINER` — Elemental HERO Mariner
- `0x0411` `ELEMENTAL_HERO_NECROSHADE` — Elemental HERO Necroshade
- `0x0413` `THE_AGENT_OF_FORCE_MARS` — The Agent of Force - Mars
- `0x0414` `CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END` — Chaos Emperor Dragon - Envoy of the End
- `0x0415` `BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING` — Black Luster Soldier - Envoy of the Beginning
- `0x0416` `ELEMENTAL_HERO_NEOS` — Elemental HERO Neos
- `0x0417` `ELEMENTAL_HERO_WOODSMAN` — Elemental HERO Woodsman
- `0x0418` `ELEMENTAL_HERO_OCEAN` — Elemental HERO Ocean
- `0x0419` `ELEMENTAL_HERO_HEAT` — Elemental HERO Heat
- `0x041A` `ELEMENTAL_HERO_LADY_HEAT` — Elemental HERO Lady Heat
- `0x041B` `ELEMENTAL_HERO_NEOS_ALIUS` — Elemental HERO Neos Alius
- `0x041C` `ELEMENTAL_HERO_GREAT_TORNADO` — Elemental HERO Great Tornado
- `0x041D` `ELEMENTAL_HERO_TERRA_FIRMA` — Elemental HERO Terra Firma
- `0x041E` `ELEMENTAL_HERO_KNOSPE` — Elemental HERO Knospe
- `0x041F` `ELEMENTAL_HERO_POISON_ROSE` — Elemental HERO Poison Rose
- `0x0420` `ELEMENTAL_HERO_ABSOLUTE_ZERO` — Elemental HERO Absolute Zero
- `0x0421` `ELEMENTAL_HERO_WILD_WINGMAN` — Elemental HERO Wild Wingman
- `0x0422` `ELEMENTAL_HERO_VOLTIC` — Elemental HERO Voltic
- `0x0423` `ELEMENTAL_HERO_FLASH` — Elemental HERO Flash
- `0x042B` `ELEMENTAL_HERO_CAPTAIN_GOLD` — Elemental HERO Captain Gold
- `0x042C` `ELEMENTAL_HERO_ICE_EDGE` — Elemental HERO Ice Edge
- `0x042D` `ELEMENTAL_HERO_STRATOS` — Elemental HERO Stratos
- `0x042E` `CHIMERATECH_OVERDRAGON` — Chimeratech Overdragon
- `0x0433` `THE_TYRANT_NEPTUNE` — The Tyrant Neptune
- `0x0434` `THE_SPLENDID_VENUS` — The Splendid Venus
- `0x0435` `THE_BIG_SATURN` — The Big Saturn
- `0x0436` `THE_TRIPPER_MERCURY` — The Tripper Mercury
- `0x0437` `THE_GRAND_JUPITER` — The Grand Jupiter
- `0x0438` `THE_DESPAIR_URANUS` — The Despair Uranus
- `0x0439` `THE_BLAZING_MARS` — The Blazing Mars
- `0x043A` `THE_SUPPRESSION_PLUTO` — The Suppression Pluto
- `0x043B` `THE_SUPREMACY_SUN` — The Supremacy Sun
- `0x043C` `MIGHTY_ANGEL_VIRCH` — Mighty Angel Virch
- `0x043D` `TINY_ANGEL` — Tiny Angel
- `0x043E` `ZERIEL` — Zeriel
- `0x043F` `SHATIEL` — Shatiel
- `0x0440` `SERAPHIM_BLASTER` — Seraphim Blaster
- `0x0441` `IOFIEL` — Iofiel
- `0x0442` `ARCHLORD_KRISTYA` — Archlord Kristya
- `0x0443` `TETHYS_GODDESS_OF_LIGHT` — Tethys, Goddess of Light
- `0x0444` `ATHENA` — Athena
- `0x0449` `HECATRICE` — Hecatrice
- `0x044B` `YUBEL` — Yubel
- `0x044C` `YUBEL_TERROR_INCARNATE` — Yubel - Terror Incarnate
- `0x044D` `YUBEL_THE_ULTIMATE_NIGHTMARE` — Yubel - The Ultimate Nightmare
- `0x044E` `THE_TRICKY` — The Tricky
- `0x044F` `THE_WICKED_DREADROOT` — The Wicked Dreadroot
- `0x0450` `THE_WICKED_ERASER` — The Wicked Eraser
- `0x0451` `THE_WICKED_AVATAR` — The Wicked Avatar
- `0x0454` `CYBER_BARRIER_DRAGON` — Cyber Barrier Dragon
- `0x0455` `CYBER_LASER_DRAGON` — Cyber Laser Dragon
- `0x0456` `DARK_END_DRAGON` — Dark End Dragon
- `0x0457` `LIGHT_END_DRAGON` — Light End Dragon
- `0x0458` `DARK_ARMED_DRAGON` — Dark Armed Dragon
- `0x045C` `ANDRO_SPHINX` — Andro Sphinx
- `0x0462` `ARMAGEDDON_KNIGHT` — Armageddon Knight
- `0x0463` `ARMED_DRAGON_LV3` — Armed Dragon LV3
- `0x0464` `ARMED_DRAGON_LV5` — Armed Dragon LV5
- `0x0465` `ARMED_DRAGON_LV7` — Armed Dragon LV7
- `0x0466` `ARMED_DRAGON_LV10` — Armed Dragon LV10
- `0x0469` `HAMON_LORD_OF_STRIKING_THUNDER` — Hamon, Lord of Striking Thunder
- `0x046A` `URIA_LORD_OF_SEARING_FLAMES` — Uria, Lord of Searing Flames
- `0x046B` `RAVIEL_LORD_OF_PHANTASMS` — Raviel, Lord of Phantasms
- `0x046D` `BIRDFACE` — Birdface
- `0x0471` `CANNONBALL_SPEAR_SHELLFISH` — Cannonball Spear Shellfish
- `0x0474` `CHIMERATECH_FORTRESS_DRAGON` — Chimeratech Fortress Dragon
- `0x0478` `CYBER_KIRIN` — Cyber Kirin
- `0x0479` `CYBER_PHOENIX` — Cyber Phoenix
- `0x047A` `CYBER_VALLEY` — Cyber Valley
- `0x0481` `DARK_BLADE_THE_DRAGON_KNIGHT` — Dark Blade the Dragon Knight
- `0x0482` `DARK_GREPHER` — Dark Grepher
- `0x0483` `DARKLORD_NURSE_REFICULE` — Darklord Nurse Reficule
- `0x0484` `DARKNESS_NEOSPHERE` — Darkness Neosphere
- `0x0486` `DECOY_DRAGON` — Decoy Dragon
- `0x0488` `DESPAIR_FROM_THE_DARK` — Despair from the Dark
- `0x048A` `DESTINY_END_DRAGOON` — Destiny End Dragoon
- `0x048B` `DESTINY_HERO_CAPTAIN_TENACIOUS` — Destiny HERO - Captain Tenacious
- `0x048C` `DESTINY_HERO_DASHER` — Destiny HERO - Dasher
- `0x048D` `DESTINY_HERO_DEFENDER` — Destiny HERO - Defender
- `0x048E` `DESTINY_HERO_DIAMOND_DUDE` — Destiny HERO - Diamond Dude
- `0x048F` `DESTINY_HERO_DISK_COMMANDER` — Destiny HERO - Disk Commander
- `0x0490` `DESTINY_HERO_DOGMA` — Destiny HERO - Dogma
- `0x0491` `DESTINY_HERO_DOOM_LORD` — Destiny HERO - Doom Lord
- `0x0492` `DESTINY_HERO_DOUBLE_DUDE` — Destiny HERO - Double Dude
- `0x0493` `DESTINY_HERO_DRAWHAND` — Destiny HERO - Drawhand
- `0x0494` `DESTINY_HERO_DREAD_SERVANT` — Destiny HERO - Dread Servant
- `0x0495` `DESTINY_HERO_DREADMASTER` — Destiny HERO - Dreadmaster
- `0x0496` `DESTINY_HERO_DREAMER` — Destiny HERO - Dreamer
- `0x0497` `DESTINY_HERO_DYNATAG` — Destiny HERO - Dynatag
- `0x0498` `DESTINY_HERO_FEAR_MONGER` — Destiny HERO - Fear Monger
- `0x0499` `DESTINY_HERO_MALICIOUS` — Destiny HERO - Malicious
- `0x049A` `DESTINY_HERO_PLASMA` — Destiny HERO - Plasma
- `0x049D` `DIVINE_SERPENT_GEH` — Divine Serpent Geh
- `0x049E` `DON_ZALOOG` — Don Zaloog
- `0x04A4` `EXODIUS_THE_ULTIMATE_FORBIDDEN_LORD` — Exodius the Ultimate Forbidden Lord
- `0x04A6` `FELGRAND_DRAGON` — Felgrand Dragon
- `0x04AD` `GODDESS_BOW` — Goddess Bow
- `0x04AE` `GORZ_THE_EMISSARY_OF_DARKNESS` — Gorz the Emissary of Darkness
- `0x04AF` `GRANMARG_THE_ROCK_MONARCH` — Granmarg the Rock Monarch
- `0x04B0` `GREEN_GADGET` — Green Gadget
- `0x04B5` `GUARDIAN_EATOS` — Guardian Eatos
- `0x04B6` `HERALD_OF_CREATION` — Herald of Creation
- `0x04B7` `HOLACTIE_THE_CREATOR_OF_LIGHT` — Holactie the Creator of Light
- `0x04B8` `HORUS_THE_BLACK_FLAME_DRAGON_LV8` — Horus the Black Flame Dragon LV8
- `0x04B9` `HORUS_THE_BLACK_FLAME_DRAGON_LV4` — Horus the Black Flame Dragon LV4
- `0x04BA` `HORUS_THE_BLACK_FLAME_DRAGON_LV6` — Horus the Black Flame Dragon LV6
- `0x04BB` `JOWGEN_THE_SPIRITUALIST` — Jowgen the Spiritualist
- `0x04BC` `JUDGMENT_DRAGON` — Judgment Dragon
- `0x04BD` `KING_DRAGUN` — King Dragun
- `0x04BE` `KING_OF_THE_SWAMP` — King of the Swamp
- `0x04C0` `LEGENDARY_FLAME_LORD` — Legendary Flame Lord
- `0x04C1` `KING_TIGER_WANGHU` — King Tiger Wanghu
- `0x04C2` `LEKUNGA` — Lekunga
- `0x04C3` `LIGHT_AND_DARKNESS_DRAGON` — Light and Darkness Dragon
- `0x04C6` `MAGICAL_PLANT_MANDRAGOLA` — Magical Plant Mandragola
- `0x04C7` `MAGICAL_SCIENTIST` — Magical Scientist
- `0x04C9` `MAJESTIC_MECH_GORYU` — Majestic Mech - Goryu
- `0x04CA` `MANJU_OF_THE_TEN_THOUSAND_HANDS` — Manju of the Ten Thousand Hands
- `0x04CB` `MARSHMALLON` — Marshmallon
- `0x04CF` `MAZERA_DEVILLE` — Mazera DeVille
- `0x04D3` `MOLTEN_ZOMBIE` — Molten Zombie
- `0x04D7` `MUCUS_YOLK` — Mucus Yolk
- `0x04DB` `NEOS_WISEMAN` — Neos Wiseman
- `0x04DD` `OJAMA_KING` — Ojama King
- `0x04E3` `PROTECTOR_OF_THE_SANCTUARY` — Protector of the Sanctuary
- `0x04E7` `RED_EYES_DARKNESS_METAL_DRAGON` — Red-Eyes Darkness Metal Dragon
- `0x04E8` `RED_GADGET` — Red Gadget
- `0x04EC` `ROYAL_MAGICAL_LIBRARY` — Royal Magical Library
- `0x04F2` `SKILLED_DARK_MAGICIAN` — Skilled Dark Magician
- `0x04F3` `SKILLED_WHITE_MAGICIAN` — Skilled White Magician
- `0x04F8` `SPHINX_TELEIA` — Sphinx Teleia
- `0x04FD` `SUMMONER_MONK` — Summoner Monk
- `0x04FE` `SUMMONER_OF_ILLUSIONS` — Summoner of Illusions
- `0x0502` `THE_AGENT_OF_JUDGMENT_SATURN` — The Agent of Judgment - Saturn
- `0x0503` `THE_AGENT_OF_WISDOM_MERCURY` — The Agent of Wisdom - Mercury
- `0x0504` `THE_CREATOR` — The Creator
- `0x0505` `THE_CREATOR_INCARNATE` — The Creator Incarnate
- `0x0507` `THE_LEGENDARY_EXODIA_INCARNATE` — The Legendary Exodia Incarnate
- `0x0509` `THEINEN_THE_GREAT_SPHINX` — Theinen the Great Sphinx
- `0x050A` `THESTALOS_THE_FIRESTORM_MONARCH` — Thestalos the Firestorm Monarch
- `0x050D` `TORNADO_BIRD` — Tornado Bird
- `0x050F` `ULTIMATE_OBEDIENT_FIEND` — Ultimate Obedient Fiend
- `0x0510` `WATAPON` — Watapon
- `0x0513` `WOUGHTWEILER` — Wroughtweiler
- `0x0514` `YELLOW_GADGET` — Yellow Gadget
- `0x0516` `ARCANITE_MAGICIAN` — Arcanite Magician
- `0x0517` `ARMORY_ARM` — Armory Arm
- `0x0519` `BLACK_ROSE_DRAGON` — Black Rose Dragon
- `0x051B` `BRIONAC_DRAGON_OF_THE_ICE_BARRIER` — Brionac, Dragon of the Ice Barrier
- `0x051D` `COLOSSAL_FIGHTER` — Colossal Fighter
- `0x0523` `DARK_STRIKE_FIGHTER` — Dark Strike Fighter
- `0x0526` `EVIL_DRAGON_ANANTA` — Evil Dragon Ananta
- `0x0527` `EVIL_HERO_DARK_GAIA` — Evil HERO Dark Gaia
- `0x0528` `EVIL_HERO_INFERNAL_GAINER` — Evil HERO Infernal Gainer
- `0x0529` `EVIL_HERO_INFERNAL_PRODIGY` — Evil HERO Infernal Prodigy
- `0x052A` `EVIL_HERO_INFERNAL_SNIPER` — Evil HERO Infernal Sniper
- `0x052B` `EVIL_HERO_INFERNO_WING` — Evil HERO Inferno Wing
- `0x052C` `EVIL_HERO_LIGHTNING_GOLEM` — Evil HERO Lightning Golem
- `0x052D` `EVIL_HERO_MALICIOUS_EDGE` — Evil HERO Malicious Edge
- `0x052E` `EVIL_HERO_MALICIOUS_FIEND` — Evil HERO Malicious Fiend
- `0x052F` `EVIL_HERO_WILD_CYCLONE` — Evil HERO Wild Cyclone
- `0x0530` `GOYO_GUARDIAN` — Goyo Guardian
- `0x0531` `GRINDER_GOLEM` — Grinder Golem
- `0x0532` `HARPIE_QUEEN` — Harpie Queen
- `0x0534` `HERALD_OF_PERFECTION` — Herald of Perfection
- `0x0535` `HERO_KID` — Hero Kid
- `0x0537` `IPIRIA` — Ipiria
- `0x0538` `JUNK_WARRIOR` — Junk Warrior
- `0x0539` `LIGHT_SERPENT` — Lightserpent
- `0x053A` `LIGHTNING_WARRIOR` — Lightning Warrior
- `0x053B` `LONEFIRE_BLOSSOM` — Lonefire Blossom
- `0x053F` `OSHALEON` — Oshaleon
- `0x0540` `POWER_TOOL_DRAGON` — Power Tool Dragon
- `0x0541` `RED_DRAGON_ARCHFIEND` — Red Dragon Archfiend
- `0x0543` `REPTILIANNE_GARDNA` — Reptilianne Gardna
- `0x0544` `REPTILIANNE_GORGON` — Reptilianne Gorgon
- `0x0545` `REPTILIANNE_HYDRA` — Reptilianne Hydra
- `0x0546` `REPTILIANNE_MEDUSA` — Reptilianne Medusa
- `0x0547` `REPTILIANNE_NAGA` — Reptilianne Naga
- `0x0549` `REPTILIANNE_SCYLLA` — Reptilianne Scylla
- `0x054A` `REPTILIANNE_SERVANT` — Reptilianne Servant
- `0x054C` `REPTILIANNE_VASKII` — Reptilianne Vaskii
- `0x054D` `REPTILIANNE_VIPER` — Reptilianne Viper
- `0x0551` `STARDUST_DRAGON` — Stardust Dragon
- `0x0553` `VENNOMINAGA_THE_DEITY_OF_POISONOUS_SNAKES` — Vennominaga the Deity of Poisonous Snakes
- `0x0554` `VENNOMINON_THE_KING_OF_POISONOUS_SNAKES` — Vennominon the King of Poisonous Snakes
- `0x0555` `VENOM_BOA` — Venom Boa
- `0x0557` `VENOM_COBRA` — Venom Cobra
- `0x0558` `VENOM_SERPENT` — Venom Serpent
- `0x055A` `VENOM_SNAKE` — Venom Snake
- `0x055D` `YOWIE` — Yowie
- `0x0561` `ARCANA_FORCE_0_THE_FOOL` — Arcana Force 0 - The Fool
- `0x0562` `ARCANA_FORCE_EX_THE_DARK_RULER` — Arcana Force EX - The Dark Ruler
- `0x0563` `ARCANA_FORCE_EX_THE_LIGHT_RULER` — Arcana Force EX - The Light Ruler
- `0x0564` `ARCANA_FORCE_I_THE_MAGICIAN` — Arcana Force I - The Magician
- `0x0565` `ARCANA_FORCE_III_THE_EMPRESS` — Arcana Force III - The Empress
- `0x0566` `ARCANA_FORCE_IV_THE_EMPEROR` — Arcana Force IV - The Emperor
- `0x0567` `ARCANA_FORCE_VI_THE_LOVERS` — Arcana Force VI - The Lovers
- `0x0568` `ARCANA_FORCE_VII_THE_CHARIOT` — Arcana Force VII - The Chariot
- `0x0569` `ARCANA_FORCE_XIV_TEMPERANCE` — Arcana Force XIV - Temperance
- `0x056A` `ARCANA_FORCE_XVIII_THE_MOON` — Arcana Force XVIII - The Moon
- `0x056B` `ARCANA_FORCE_XXI_THE_WORLD` — Arcana Force XXI - The World
- `0x056C` `AURKUS_LIGHTSWORN_DRUID` — Aurkus, Lightsworn Druid
- `0x056D` `CELESTIA_LIGHTSWORN_ANGEL` — Celestia, Lightsworn Angel
- `0x056F` `CHRYSALIS_CHICKY` — Chrysalis Chicky
- `0x0570` `CHRYSALIS_DOLPHIN` — Chrysalis Dolphin
- `0x0571` `CHRYSALIS_MOLE` — Chrysalis Mole
- `0x0572` `CHRYSALIS_PANTAIL` — Chrysalis Pantail
- `0x0573` `CHRYSALIS_PINNY` — Chrysalis Pinny
- `0x0579` `CROSS_KEEPER` — Cross Keeper
- `0x057A` `EHREN_LIGHTSWORN_MONK` — Ehren, Lightsworn Monk
- `0x057B` `ELEMENTAL_HERO_AIR_NEOS` — Elemental HERO Air Neos
- `0x057C` `ELEMENTAL_HERO_AQUA_NEOS` — Elemental HERO Aqua Neos
- `0x057D` `ELEMENTAL_HERO_CHAOS_NEOS` — Elemental HERO Chaos Neos
- `0x057E` `ELEMENTAL_HERO_DARK_NEOS` — Elemental HERO Dark Neos
- `0x057F` `ELEMENTAL_HERO_FLARE_NEOS` — Elemental HERO Flare Neos
- `0x0580` `ELEMENTAL_HERO_GLOW_NEOS` — Elemental HERO Glow Neos
- `0x0581` `ELEMENTAL_HERO_GRAND_NEOS` — Elemental HERO Grand Neos
- `0x0582` `ELEMENTAL_HERO_MAGMA_NEOS` — Elemental HERO Magma Neos
- `0x0583` `ELEMENTAL_HERO_NEBULA_NEOS` — Elemental HERO Nebula Neos
- `0x0584` `ELEMENTAL_HERO_STORM_NEOS` — Elemental HERO Storm Neos
- `0x0585` `GARONITH_LIGHTSWORN_DRAGON` — Gragonith, Lightsworn Dragon
- `0x0586` `GAROTH_LIGHTSWORN_WARRIOR` — Garoth, Lightsworn Warrior
- `0x0587` `GLADIATOR_BEAST_ALEXANDER` — Gladiator Beast Alexander
- `0x0588` `GLADIATOR_BEAST_ANDAL` — Gladiator Beast Andal
- `0x0589` `GLADIATOR_BEAST_AUGUSTUS` — Gladiator Beast Augustus
- `0x058B` `GLADIATOR_BEAST_BESTIARI` — Gladiator Beast Bestiari
- `0x058C` `GLADIATOR_BEAST_DARIUS` — Gladiator Beast Darius
- `0x058D` `GLADIATOR_BEAST_DIMACARI` — Gladiator Beast Dimacari
- `0x058E` `GLADIATOR_BEAST_EQUESTE` — Gladiator Beast Equeste
- `0x058F` `GLADIATOR_BEAST_ESSEDARII` — Gladiator Beast Essedarii
- `0x0590` `GLADIATOR_BEAST_GAIODIAZ` — Gladiator Beast Gaiodiaz
- `0x0591` `GLADIATOR_BEAST_GYZARUS` — Gladiator Beast Gyzarus
- `0x0592` `GLADIATOR_BEAST_HERAKLINOS` — Gladiator Beast Heraklinos
- `0x0593` `GLADIATOR_BEAST_HOPLOMUS` — Gladiator Beast Hoplomus
- `0x0594` `GLADIATOR_BEAST_LAQUARI` — Gladiator Beast Laquari
- `0x0595` `GLADIATOR_BEAST_MURMILLO` — Gladiator Beast Murmillo
- `0x0596` `GLADIATOR_BEAST_NEROKIUS` — Gladiator Beast Nerokius
- `0x0597` `GLADIATOR_BEAST_OCTAVIUS` — Gladiator Beast Octavius
- `0x0598` `GLADIATOR_BEAST_RETIARI` — Gladiator Beast Retiari
- `0x0599` `GLADIATOR_BEAST_SAGITTARII` — Gladiator Beast Sagittarii
- `0x059A` `GLADIATOR_BEAST_SAMNITE` — Gladiator Beast Samnite
- `0x059B` `GLADIATOR_BEAST_SECUTOR` — Gladiator Beast Secutor
- `0x059C` `GLADIATOR_BEAST_SPARTACUS` — Gladiator Beast Spartacus
- `0x059D` `GLADIATOR_BEAST_TORAX` — Gladiator Beast Torax
- `0x059E` `GLADIATOR_BEAST_TYGERIUS` — Gladiator Beast Tygerius
- `0x05A5` `JAIN_LIGHTSWORN_PALADIN` — Jain, Lightsworn Paladin
- `0x05A6` `JENIS_LIGHTSWORN_MENDER` — Jenis, Lightsworn Mender
- `0x05A7` `KNIGHT_OF_PENTACLES` — Knight of Pentacles
- `0x05AE` `LUMINA_LIGHTSWORN_SUMMONER` — Lumina, Lightsworn Summoner
- `0x05AF` `LYLA_LIGHTSWORN_SORCERESS` — Lyla, Lightsworn Sorceress
- `0x05B1` `MOON_TOKEN` — Moon Token
- `0x05B3` `NEO_SPACE_CONNECTOR` — Neo Space Connector
- `0x05B4` `NEO_SPACIAN_AIR_HUMMINGBIRD` — Neo-Spacian Air Hummingbird
- `0x05B5` `NEO_SPACIAN_AQUA_DOLPHIN` — Neo-Spacian Aqua Dolphin
- `0x05B6` `NEO_SPACIAN_DARK_PANTHER` — Neo-Spacian Dark Panther
- `0x05B7` `NEO_SPACIAN_FLARE_SCARAB` — Neo-Spacian Flare Scarab
- `0x05B8` `NEO_SPACIAN_GLOW_MOSS` — Neo-Spacian Glow Moss
- `0x05B9` `NEO_SPACIAN_GRAND_MOLE` — Neo-Spacian Grand Mole
- `0x05BE` `RESCUE_CAT` — Rescue Cat
- `0x05BF` `RESCUE_RABBIT` — Rescue Rabbit
- `0x05C1` `RYKO_LIGHTSWORN_HUNTER` — Ryko, Lightsworn Hunter
- `0x05C2` `SHIRE_LIGHTSWORN_SPIRIT` — Shire, Lightsworn Spirit
- `0x05CA` `WULF_LIGHTSWORN_BEAST` — Wulf, Lightsworn Beast
- `0x05CC` `ANCIENT_FAIRY_DRAGON` — Ancient Fairy Dragon
- `0x05CD` `ANCIENT_GEAR` — Ancient Gear
- `0x05CE` `ANCIENT_GEAR_BEAST` — Ancient Gear Beast
- `0x05CF` `ANCIENT_GEAR_CANNON` — Ancient Gear Cannon
- `0x05D2` `ANCIENT_GEAR_ENGINEER` — Ancient Gear Engineer
- `0x05D6` `ANCIENT_GEAR_GADJILTRON_CHIMERA` — Ancient Gear Gadjiltron Chimera
- `0x05D7` `ANCIENT_GEAR_GADJILTRON_DRAGON` — Ancient Gear Gadjiltron Dragon
- `0x05D8` `ANCIENT_GEAR_GOLEM` — Ancient Gear Golem
- `0x05D9` `ANCIENT_GEAR_KNIGHT` — Ancient Gear Knight
- `0x05DA` `ANCIENT_GEAR_SOLDIER` — Ancient Gear Soldier
- `0x05DE` `ANCIENT_SACRED_WYVERN` — Ancient Sacred Wyvern
- `0x05DF` `ARCANA_KNIGHT_JOKER` — Arcana Knight Joker
- `0x05E1` `ARMITYLE_THE_CHAOS_PHANTASM` — Armityle the Chaos Phantasm
- `0x05E2` `BABYCERASAURUS` — Babycerasaurus
- `0x05E3` `BARRIER_STATUE_OF_THE_STORMWINDS` — Barrier Statue of the Stormwinds
- `0x05E6` `BEAST_MACHINE_KING_BARBAROS_UR` — Beast Machine King Barbaros Ür
- `0x05EA` `DARK_HORUS` — Dark Horus
- `0x05EB` `DARKBLAZE_DRAGON` — Darkblaze Dragon
- `0x05EE` `DEMISE_KING_OF_ARMAGEDDON` — Demise, King of Armageddon
- `0x05F3` `FLAME_RULER` — Flame Ruler
- `0x05F4` `FORMULA_SYNCHRON` — Formula Synchron
- `0x05F9` `GREEN_BABOON_DEFENDER_OF_THE_FOREST` — Green Baboon, Defender of the Forest
- `0x05FA` `GUNGNIR_DRAGON_OF_THE_ICE_BARRIER` — Gungnir, Dragon of the Ice Barrier
- `0x05FB` `HERALD_OF_ULIMATENESS` — Herald of Ultimateness
- `0x05FC` `HONEST` — Honest
- `0x0600` `JUNK_SYNCHRON` — Junk Synchron
- `0x0602` `LIFE_STREAM_DRAGON` — Life Stream Dragon
- `0x0605` `MAGICAL_MARIONETTE` — Magical Marionette
- `0x0607` `MIRAGE_DRAGON` — Mirage Dragon
- `0x0608` `MONTAGE_DRAGON` — Montage Dragon
- `0x060B` `MORPHTRONIC_BOARDEN` — Morphtronic Boarden
- `0x060C` `MORPHTRONIC_BOOMBOXEN` — Morphtronic Boomboxen
- `0x060D` `MORPHTRONIC_CAMERAN` — Morphtronic Cameran
- `0x060E` `MORPHTRONIC_CELFON` — Morphtronic Celfon
- `0x060F` `MORPHTRONIC_CLOCKEN` — Morphtronic Clocken
- `0x0612` `MORPHTRONIC_DATATRON` — Morphtronic Datatron
- `0x0613` `MORPHTRONIC_EARFON` — Morphtronic Earfon
- `0x0617` `MORPHTRONIC_LANTRON` — Morphtronic Lantron
- `0x0618` `MORPHTRONIC_MAGNEN` — Morphtronic Magnen
- `0x0619` `MORPHTRONIC_MAGNEN_BAR` — Morphtronic Magnen Bar
- `0x061C` `MORPHTRONIC_RADION` — Morphtronic Radion
- `0x061D` `MORPHTRONIC_REMOTEN` — Morphtronic Remoten
- `0x0620` `MORPHTRONIC_SCANNEN` — Morphtronic Scannen
- `0x0621` `MORPHTRONIC_SCOPEN` — Morphtronic Scopen
- `0x0622` `MORPHTRONIC_SLINGEN` — Morphtronic Slingen
- `0x0624` `MORPHTRONIC_SMARTFON` — Morphtronic Smartfon
- `0x0625` `MORPHTRONIC_STAPLEN` — Morphtronic Staplen
- `0x0626` `MORPHTRONIC_TELEFON` — Morphtronic Telefon
- `0x0627` `MORPHTRONIC_VACUUMEN` — Morphtronic Vacuumen
- `0x0628` `MORPHTRONIC_VIDEON` — Morphtronic Videon
- `0x0629` `NATURIA_BEAST` — Naturia Beast
- `0x062A` `NITRO_WARRIOR` — Nitro Warrior
- `0x062D` `RAINBOW_DARK_DRAGON` — Rainbow Dark Dragon
- `0x062E` `ROAD_WARRIOR` — Road Warrior
- `0x0630` `SILENT_MAGICIAN_LV4` — Silent Magician LV4
- `0x0631` `SILENT_MAGICIAN_LV8` — Silent Magician LV8
- `0x0635` `SPELL_STRIKER` — Spell Striker
- `0x0636` `T_G_HYPER_LIBRARIAN` — T.G. Hyper Librarian
- `0x0637` `TRISHULA_DRAGON_OF_THE_ICE_BARRIER` — Trishula, Dragon of the Ice Barrier
- `0x0638` `TUNINGWARE` — Tuningware
- `0x0639` `TURBO_BOOSTER` — Turbo Booster
- `0x063A` `TURBO_CANNON` — Turbo Cannon
- `0x063B` `TURBO_ROCKET` — Turbo Rocket
- `0x063C` `TURBO_SYNCHRON` — Turbo Synchron
- `0x063D` `TYRANNO_INFINITY` — Tyranno Infinity
- `0x063E` `ULTIMATE_ANCIENT_GEAR_GOLEM` — Ultimate Ancient Gear Golem
- `0x063F` `ULTIMATE_TYRANNO` — Ultimate Tyranno
- `0x0642` `WARRIOR_OF_ATLANTIS` — Warrior of Atlantis
- `0x0646` `X_SABER_AIRBELLUM` — X-Saber Airbellum
- `0x0647` `A_CAT_OF_ILL_OMEN` — A Cat of Ill Omen
- `0x0648` `AMAZONESS_BABY_TIGER` — Amazoness Baby Tiger
- `0x0649` `AMAZONESS_PET_LIGER` — Amazoness Pet Liger
- `0x064A` `AMAZONESS_SAGE` — Amazoness Sage
- `0x064B` `AMAZONESS_SCOUTS` — Amazoness Scouts
- `0x0650` `AMAZONESS_TRAINEE` — Amazoness Trainee
- `0x0651` `AN_OWL_OF_LUCK` — An Owl of Luck
- `0x0652` `BEAST_KING_BARBAROS` — Beast King Barbaros
- `0x0653` `CHAINSAW_INSECT` — Chainsaw Insect
- `0x0654` `CHARM_OF_SHABTI` — Charm of Shabti
- `0x0655` `BAZOO_THE_SOUL_EATER` — Bazoo the Soul-Eater
- `0x0659` `CLEAR_VICE_DRAGON` — Clear Vice Dragon
- `0x065A` `CYBERNETIC_MAGICIAN` — Cybernetic Magician
- `0x065B` `DARKLORD_DESIRE` — Darklord Desire
- `0x065C` `DEEP_SEA_DIVA` — Deep Sea Diva
- `0x065D` `ENRAGED_BATTLE_OX` — Enraged Battle Ox
- `0x065E` `FOG_KING` — Fog King
- `0x065F` `GOLDEN_HOMUNCULUS` — Golden Homunculus
- `0x0660` `FUSILIER_DRAGON_THE_DUAL_MODE_BEAST` — Fusilier Dragon, the Dual-Mode Beast
- `0x0661` `GRAVEKEEPERS_CANNONHOLDER` — Gravekeeper's Cannonholder
- `0x0662` `GRAVEKEEPERS_CHIEF` — Gravekeeper's Chief
- `0x0663` `GRAVEKEEPERS_COMMANDANT` — Gravekeeper's Commandant
- `0x0664` `GRAVEKEEPERS_CURSE` — Gravekeeper's Curse
- `0x0665` `GRAVEKEEPERS_DESCENDANT` — Gravekeeper's Descendant
- `0x0666` `GRAVEKEEPERS_GUARD` — Gravekeeper's Guard
- `0x0668` `GRAVEKEEPERS_PRIESTESS` — Gravekeeper's Priestess
- `0x0669` `GRAVEKEEPERS_RECRUITER` — Gravekeeper's Recruiter
- `0x066A` `GRAVEKEEPERS_SHAMAN` — Gravekeeper's Shaman
- `0x066B` `GRAVEKEEPERS_SPEAR_SOLDIER` — Gravekeeper's Spear Soldier
- `0x066C` `GRAVEKEEPERS_SPY` — Gravekeeper's Spy
- `0x066F` `GRAVEKEEPERS_VASSAL` — Gravekeeper's Vassal
- `0x0675` `HELIOS_DUO_MEGISTUS` — Helios Duo Megistus
- `0x0676` `HELIOS_THE_PRIMORDIAL_SUN` — Helios - The Primordial Sun
- `0x0677` `HELIOS_TRICE_MEGISTUS` — Helios Trice Megistus
- `0x0678` `LADY_OF_D` — Lady of D.
- `0x0679` `LEVEL_EATER` — Level Eater
- `0x067A` `LIGHTRAY_DAEDALUS` — Lightray Daedalus
- `0x067B` `LIGHTRAY_GEARFRIED` — Lightray Gearfried
- `0x067C` `GRAVEKEEPERS_VISIONARY` — Gravekeeper's Visionary
- `0x067D` `GRAVEKEEPERS_WATCHER` — Gravekeeper's Watcher
- `0x067E` `MASTER_HYPERION` — Master Hyperion
- `0x067F` `MEZUKI` — Mezuki
- `0x0680` `NECROFACE` — Necroface
- `0x0685` `OCEAN_DRAGON_LORD_NEO_DAEDALUS` — Ocean Dragon Lord - Neo-Daedalus
- `0x0686` `MAXX_C` — Maxx C
- `0x068E` `SILENT_SWORDSMAN_LV3` — Silent Swordsman LV3
- `0x068F` `SILENT_SWORDSMAN_LV5` — Silent Swordsman LV5
- `0x0690` `SILENT_SWORDSMAN_LV7` — Silent Swordsman LV7
- `0x0691` `SOUL_ABSORBING_BONE_TOWER` — Soul-Absorbing Bone Tower
- `0x0692` `SPINED_GILLMAN` — Spined Gillman
- `0x0693` `SUBSTITOAD` — Substitoad
- `0x0694` `THE_AGENT_OF_DESTRUCTION_VENUS` — The Agent of Destruction - Venus
- `0x0695` `THE_AGENT_OF_ENTROPY_URANUS` — The Agent of Entropy - Uranus
- `0x0696` `THE_AGENT_OF_MIRACLES_JUPITER` — The Agent of Miracles - Jupiter
- `0x0699` `THE_CALCULATOR` — The Calculator
- `0x069A` `TREEBORN_FROG` — Treeborn Frog
- `0x069B` `TROOP_DRAGON` — Troop Dragon
- `0x069C` `TUALATIN` — Tualatin
- `0x069D` `VICTORIA` — Victoria
- `0x069E` `WARM_WORM` — Warm Worm
- `0x069F` `WHITE_HORNED_DRAGON` — White-Horned Dragon
- `0x06A0` `ZERADIAS_HERALD_OF_HEAVEN` — Zeradias, Herald of Heaven
- `0x06A1` `THE_AGENT_OF_MYSTERU_EARTH` — The Agent of Mystery - Earth

### Spell (251)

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
- `0x0385` `CARD_DESTRUCTION` — Card Destruction
- `0x0386` `DARK_ROOM_OF_NIGHTMARE` — Dark Room Of Nightmare
- `0x0388` `GRACEFUL_CHARITY` — Graceful Charity
- `0x038A` `TRIANGLE_POWER` — Triangle Power
- `0x038B` `TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE` — Twin Swords of Flashing Light - Tryce
- `0x038C` `THOUSAND_KNIVES` — Thousand Knives
- `0x038D` `SOUL_TAKER` — Soul Taker
- `0x0397` `NEGATIVE_ENERGY` — Negative Energy
- `0x039A` `PRECIOUS_CARDS_FROM_BEYOND` — Precious Cards From Beyond
- `0x039C` `FINAL_COUNTDOWN` — Final Countdown
- `0x039F` `BURNING_LAND` — Burning Land
- `0x03A8` `GRACEFUL_DICE` — Graceful Dice
- `0x03AA` `CHAOS_GREED` — Chaos Greed
- `0x03AB` `BOOK_OF_MOON` — Book of Moon
- `0x03B0` `RAREGOLD_ARMOR` — Raregold Armor
- `0x03B2` `THUNDER_CRASH` — Thunder Crash
- `0x03BB` `LEVEL_LIMIT_AREA_B` — Level Limit Area B
- `0x03C0` `CONFISCATION` — Confiscation
- `0x03C4` `DARK_SNAKE_SYNDROME` — Dark Snake Syndrome
- `0x03C6` `GRAVEKEEPERS_SERVANT` — Gravekeeper's Servant
- `0x03C8` `KNIGHTS_TITLE` — Knight's Title
- `0x03CA` `KISHIDO_SPIRIT` — Kishido Spirit
- `0x03CE` `CREATURE_SWAP` — Creature Swap
- `0x03D5` `THE_FLUTE_OF_SUMMONING_DRAGON` — The Flute of Summoning Dragon
- `0x03D7` `VENGEFUL_BOG_SPIRIT` — Vengeful Bog Spirit
- `0x03DD` `KAISER_COLOSSEUM` — Kaiser Colosseum
- `0x03DE` `NIGHTMARE_WHEEL` — Nightmare Wheel
- `0x03E2` `ECTOPLASMER` — Ectoplasmer
- `0x03E5` `BIG_BANG_SHOT` — Big Bang Shot
- `0x03E6` `POLYMERIZATION` — Polymerization
- `0x03F9` `SPELL_ECONOMICS` — Spell Economics
- `0x03FA` `THE_SANCTUARY_IN_THE_SKY` — The Sanctuary in the Sky
- `0x03FF` `BOOK_OF_LIFE` — Book of Life
- `0x0400` `BOOK_OF_TAIYOU` — Book of Taiyou
- `0x0401` `DE_FUSION` — De-Fusion
- `0x0402` `DIFFUSION_WAVE_MOTION` — Diffusion Wave-Motion
- `0x0403` `AUTONOMOUS_ACTION_UNIT` — Autonomous Action Unit
- `0x0405` `A_LEGENDARY_OCEAN` — A Legendary Ocean
- `0x0407` `DEDICATION_THROUGH_LIGHT_AND_DARKNESS` — Dedication through Light and Darkness
- `0x0412` `MIRACLE_FUSION` — Miracle Fusion
- `0x0424` `FUSION_RECOVERY` — Fusion Recovery
- `0x0425` `SKYSCRAPER` — Skyscraper
- `0x0426` `H_HEATED_HEART` — H - Heated Heart
- `0x0427` `E_EMERGENCY_CALL` — E - Emergency Call
- `0x0428` `R_RIGHTEOUS_JUSTICE` — R - Righteous Justice
- `0x0429` `O_OVERSOUL` — O - Oversoul
- `0x042A` `FUTURE_FUSION` — Future Fusion
- `0x042F` `CYBERNETIC_FUSION_SUPPORT` — Cybernetic Fusion Support
- `0x0430` `OVERLOAD_FUSION` — Overload Fusion
- `0x0431` `POWER_BOND` — Power Bond
- `0x0432` `FUSION_SAGE` — Fusion Sage
- `0x0445` `VALHALLA_HALL_OF_THE_FALLEN` — Valhalla, Hall of the Fallen
- `0x0447` `DIVINE_SANCTUARY` — Divine Sanctuary
- `0x0448` `COURT_OF_JUSTICE` — Court of Justice
- `0x044A` `PREMATURE_BURIAL` — Premature Burial
- `0x0452` `TRIBUTE_DOLL` — Tribute Doll
- `0x0453` `TRADE_IN` — Trade-In
- `0x045A` `A_WINGBEAT_OF_GIANT_DRAGON` — A Wingbeat of Giant Dragon
- `0x045B` `ALLURE_OF_DARKNESS` — Allure of Darkness
- `0x0461` `BACKUP_SQUAD` — Backup Squad
- `0x046C` `BERSERKER_SOUL` — Berserker Soul
- `0x046E` `BUBBLE_BLASTER` — Bubble Blaster
- `0x046F` `BURDEN_OF_THE_MIGHTY` — Burden of the Mighty
- `0x0470` `CALL_OF_THE_MUMMY` — Call of the Mummy
- `0x0472` `CELESTIAL_SWORD_EATOS` — Celestial Sword - Eatos
- `0x0473` `CHICKEN_GAME` — Chicken Game
- `0x0475` `CLOCK_TOWER_PRISON` — Clock Tower Prison
- `0x0476` `COLD_WAVE` — Cold Wave
- `0x0477` `CONTINUOUS_DESTRUCTION_PUNCH` — Continuous Destruction Punch
- `0x047B` `CYBERNETIC_ZONE` — Cybernetic Zone
- `0x047F` `D_BURST` — D - Burst
- `0x0480` `D_FORCE` — D - Force
- `0x0485` `DARK_CITY_AT_MIDNIGHT` — Dark City at Midnight
- `0x0489` `DESTINY_DRAW` — Destiny Draw
- `0x049B` `DIFFERENT_DIMENSION_CAPSULE` — Different Dimension Capsule
- `0x049C` `DIMENSION_FUSION` — Dimension Fusion
- `0x049F` `DOUBLE_SPELL` — Double Spell
- `0x04A1` `DOCTOR_D` — Doctor D
- `0x04A3` `EMERGENCY_PROVISIONS` — Emergency Provisions
- `0x04A7` `FIRES_OF_DOOMSDAY` — Fires of Doomsday
- `0x04A9` `DRAIN_TIME` — Drain Time
- `0x04AA` `FIELDS_SANCTUARY` — Fields Sanctuary
- `0x04AB` `FUSION_GATE` — Fusion Gate
- `0x04B1` `GROUND_COLLAPSE` — Ground Collapse
- `0x04B2` `HERO_FLASH` — Hero Flash!!
- `0x04B3` `INSECT_IMITATION` — Insect Imitation
- `0x04B4` `INSTANT_FUSION` — Instant Fusion
- `0x04C4` `MAGICAL_DIMENSION` — Magical Dimension
- `0x04C8` `MAGICAL_STONE_EXCAVATION` — Magical Stone Excavation
- `0x04CC` `MASK_OF_DISPEL` — Mask of Dispel
- `0x04CD` `MASK_OF_THE_ACCURSED` — Mask of the Accursed
- `0x04CE` `MAUSOLEUM_OF_THE_EMPEROR` — Mausoleum of the Emperor
- `0x04D0` `METAMORPHOSIS` — Metamorphosis
- `0x04D2` `MIRAGE_OF_NIGHTMARE` — Mirage of Nightmare
- `0x04D4` `MONSTER_GATE` — Monster Gate
- `0x04D5` `MONSTER_RECOVERY` — Monster Recovery
- `0x04D6` `MORALE_BOOST` — Morale Boost
- `0x04D8` `MYSTIK_WOK` — Mystik Wok
- `0x04D9` `NECROVALLEY` — Necrovalley
- `0x04DE` `OVER_DESTINY` — Over Destiny
- `0x04DF` `PAINFUL_CHOICE` — Painful Choice
- `0x04E0` `PANDEMONIUM` — Pandemonium
- `0x04E1` `PHOTON_GENERATOR_UNIT` — Photon Generator Unit
- `0x04E2` `POISON_OF_THE_OLD_MAN` — Poison of the Old Man
- `0x04E6` `REAPER_SCYTHE_DREADSCYTHE` — Reaper Scythe - Dreadscythe
- `0x04ED` `SCAPEGOAT` — Scapegoat
- `0x04EE` `SECOND_COIN_TOSS` — Second Coin Toss
- `0x04EF` `SECRET_VILLAGE_OF_THE_SPELLCASTERS` — Secret Village of the Spellcasters
- `0x04F0` `SHARE_THE_PAIN` — Share the Pain
- `0x04F5` `SPARK_BLASTER` — Spark Blaster
- `0x04F6` `SKYSCRAPER_2_HERO_CITY` — Skyscraper 2 - Hero City
- `0x04F7` `SPELL_ABSORPTION` — Spell Absorption
- `0x04FB` `STRAY_LAMBS` — Stray Lambs
- `0x04FF` `SUPER_POLYMERIZATION` — Super Polymerization
- `0x0500` `TERRAFORMING` — Terraforming
- `0x0501` `THE_A_FORCES` — The A. Forces
- `0x0506` `THE_LAW_OF_THE_NORMAL` — The Law of the Normal
- `0x0508` `THE_SHALLOW_GRAVE` — The Shallow Grave
- `0x050C` `TOON_WORLD` — Toon World
- `0x0511` `WHITE_DRAGON_RITUAL` — White Dragon Ritual
- `0x0512` `WILD_NATURES_RELEASE` — Wild Nature's Release
- `0x0515` `ALLURING_MIRROR_SPLIT` — Alluring Mirror Split
- `0x0518` `ATTACK_PHEROMONES` — Attack Pheromones
- `0x051E` `CUP_OF_ACE` — Cup of Ace
- `0x0520` `DARK_CONTACT` — Dark Contact
- `0x0521` `DARK_FUSION` — Dark Fusion
- `0x0522` `DARK_MAGIC_ATTACK` — Dark Magic Attack
- `0x0525` `DRAGON_RAVINE` — Dragon Ravine
- `0x0533` `HARPIES_HUNTING_GROUND` — Harpies' Hunting Ground
- `0x053C` `MOLTING_ESCAPE` — Molting Escape
- `0x053D` `MYSTIC_MINE` — Mystic Mine
- `0x0542` `REPTILANNE_RAGE` — Reptilianne Rage
- `0x0548` `REPTILIANNE_POISON` — Reptilianne Poison
- `0x054B` `REPTILIANNE_SPAWN` — Reptilianne Spawn
- `0x054E` `SILVERS_CRY` — Silver's Cry
- `0x054F` `SNAKE_RAIN` — Snake Rain
- `0x0552` `TRIANGLE_ECSTASY_SPARK` — Triangle Ecstasy Spark
- `0x0559` `VENOM_SHOT` — Venom Shot
- `0x055B` `VENOM_SWAMP` — Venom Swamp
- `0x055C` `VIPERS_REBIRTH` — Viper's Rebirth
- `0x055E` `ACE_OF_SWORD` — Ace of Sword
- `0x056E` `CHARGE_OF_THE_LIGHT_BRIGADE` — Charge of the Light Brigade
- `0x0574` `COCOON_PARTY` — Cocoon Party
- `0x0575` `COCOON_REBIRTH` — Cocoon Rebirth
- `0x0576` `COLOSSEUM_CAGE_OF_THE_GLADIATOR_BEASTS` — Colosseum - Cage of the Gladiator Beasts
- `0x0577` `CONTACT` — Contact
- `0x0578` `CONVERT_CONTACT` — Convert Contact
- `0x058A` `GLADIATOR_BEAST_BATTLE_HALBERD` — Gladiator Beast's Battle Halberd
- `0x05A0` `GLADIATOR_BEASTS_BATTLE_ARCHFIEND_SHIELD` — Gladiator Beast's Battle Archfiend Shield
- `0x05A1` `GLADIATOR_BEASTS_BATTLE_GLADIUS` — Gladiator Beast's Battle Gladius
- `0x05A2` `GLADIATOR_BEASTS_BATTLE_MANICA` — Gladiator Beast's Battle Manica
- `0x05A4` `INSTANT_NEO_SPACE` — Instant Neo Space
- `0x05A8` `LIGHT_BARRIER` — Light Barrier
- `0x05A9` `LIGHT_FORCE` — Light Force
- `0x05AD` `LIGHTSWORN_SABRE` — Lightsworn Sabre
- `0x05B0` `MIRACLE_CONTACT` — Miracle Contact
- `0x05B2` `NEO_SPACE` — Neo Space
- `0x05BA` `NEX` — NEX
- `0x05BC` `PENTACLE_OF_ACE` — Pentacle of Ace
- `0x05BD` `REALM_OF_LIGHT` — Realm of Light
- `0x05C3` `SOLAR_RECHARGE` — Solar Recharge
- `0x05C4` `SUIT_OF_SWORD_X` — Suit of Sword X
- `0x05C8` `TWLIGHT_TWIN_DRAGONS` — Twilight Twin Dragons
- `0x05D0` `ANCIENT_GEAR_CASTLE` — Ancient Gear Castle
- `0x05D1` `ANCIENT_GEAR_DRILL` — Ancient Gear Drill
- `0x05D3` `ANCIENT_GEAR_EXPLOSIVE` — Ancient Gear Explosive
- `0x05D4` `ANCIENT_GEAR_FACTORY` — Ancient Gear Factory
- `0x05D5` `ANCIENT_GEAR_FIST` — Ancient Gear Fist
- `0x05DB` `ANCIENT_GEAR_TANK` — Ancient Gear Tank
- `0x05DC` `ANCIENT_GEAR_WORKSHOP` — Ancient Gear Workshop
- `0x05DD` `ANCIENT_LEAF` — Ancient Leaf
- `0x05E0` `ARCANE_BARRIER` — Arcane Barrier
- `0x05E5` `BIG_EVOLUTION_PILL` — Big Evolution Pill
- `0x05E7` `CHAIN_STRIKE` — Chain Strike
- `0x05E8` `CHAIN_SUMMONING` — Chain Summoning
- `0x05ED` `DE_SYNCHRO` — De-Synchro
- `0x05EF` `DOUBLE_TOOL_C_AND_D` — Double Tool C&D
- `0x05F0` `END_OF_THE_WORLD` — End of the World
- `0x05F2` `FIELD_BARRIER` — Field Barrier
- `0x05F6` `GEARTOWN` — Geartown
- `0x05F7` `GLADIATOR_PROVING_GROUND` — Gladiator Proving Ground
- `0x05F8` `GRAND_CONVERGENCE` — Grand Convergence
- `0x05FD` `DRAGONS_MIRROR` — Dragon's Mirror
- `0x0601` `LEVEL_TUNING` — Level Tuning
- `0x0609` `MORPHTRONIC_ACCELERATOR` — Morphtronic Accelerator
- `0x0610` `MORPHTRONIC_CONVERTER` — Morphtronic Converter
- `0x0611` `MORPHTRONIC_CORD` — Morphtronic Cord
- `0x0614` `MORPHTRONIC_ENGINE` — Morphtronic Engine
- `0x061A` `MORPHTRONIC_MAP` — Morphtronic Map
- `0x061E` `MORPHTRONIC_REPAIR_UNIT` — Morphtronic Repair Unit
- `0x061F` `MORPHTRONIC_RUSTY_ENGINE` — Morphtronic Rusty Engine
- `0x062B` `POWER_FILTER` — Power Filter
- `0x062C` `PSEUDO_SPACE` — Pseudo Space
- `0x0632` `SPELL_CHRONICLE` — Spell Chronicle
- `0x0633` `SPELL_GEAR` — Spell Gear
- `0x0634` `OVERFLOWING_TREASURE` — Overflowing Treasure
- `0x0640` `UNSTABLE_EVOLUTION` — Unstable Evolution
- `0x0643` `WATERHAZARD` — Water Hazard
- `0x0644` `WEAPON_CHANGE` — Weapon Change
- `0x0645` `WETLANDS` — Wetlands
- `0x064C` `AMAZONESS_FIGHTING_SPIRIT` — Amazoness Fighting Spirit
- `0x064D` `AMAZONESS_SPELLCASTER` — Amazoness Spellcaster
- `0x064E` `ANTE` — Ante
- `0x064F` `AQUA_JET` — Aqua Jet
- `0x0656` `DOUBLE_CYCLONE` — Double Cyclone
- `0x0667` `GRAVEKEEPERS_INSCRIPTION` — Gravekeeper's Inscription
- `0x066D` `GRAVEKEEPERS_STELE` — Gravekeeper's Stele
- `0x0671` `INFECTED_MAIL` — Infected Mail
- `0x0672` `INFERNO_FIRE_BLAST` — Inferno Fire Blast
- `0x0673` `INFERNO_TEMPEST` — Inferno Tempest
- `0x0674` `LEMURIA_THE_FORGOTTEN_CITY` — Lemuria, the Forgotten City
- `0x0681` `MORAY_OF_GREED` — Moray of Greed
- `0x0682` `ONE_DAY_OF_PEACE` — One Day of Peace
- `0x0683` `POT_OF_AVARICE` — Pot of Avarice
- `0x0684` `REASONING` — Reasoning
- `0x0687` `OBLITERATE_BLAZE` — Obliterate!!! Blaze
- `0x068B` `ROYAL_TRIBUTE` — Royal Tribute
- `0x068C` `SALVAGE` — Salvage
- `0x068D` `SHARD_OF_GREED` — Shard of Greed
- `0x0697` `THE_SACRED_WATERS_IN_THE_SKY` — The Sacred Waters in the Sky
- `0x0698` `TWISTER` — Twister

### Trap (122)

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
- `0x0382` `BLASTING_THE_RUINS` — Blasting The Ruins
- `0x0383` `CURSE_OF_DARKNESS` — Curse Of Darkness
- `0x0384` `COFFIN_SELLER` — Coffin Seller
- `0x038E` `SOLAR_RAY` — Solar Ray
- `0x038F` `SOLEMN_WISHES` — Solemn Wishes
- `0x0393` `IMPERIAL_ORDER` — Imperial Order
- `0x0395` `ROYAL_DECREE` — Royal Decree
- `0x03A3` `DROP_OFF` — Drop Off
- `0x03B4` `SEVEN_TOOLS_OF_THE_BANDIT` — Seven Tools of the Bandit
- `0x03B5` `RIVALRY_OF_WARLORDS` — Rivalry of Warlords
- `0x03B6` `RING_OF_DESTRUCTION` — Ring of Destruction
- `0x03BE` `BLAST_HELD_BY_A_TRIBUTE` — Blast Held by a Tribute
- `0x03C5` `JAR_ROBBER` — Jar Robber
- `0x03D2` `BOTTOMLESS_SHIFTING_SAND` — Bottomless Shifting Sand
- `0x03D8` `WALL_OF_REVEALING_LIGHT` — Wall of Revealing Light
- `0x03D9` `WORLD_SUPPRESSION` — World Suppression
- `0x03DF` `MIRROR_WALL` — Mirror Wall
- `0x03E1` `DUST_TORNADO` — Dust Tornado
- `0x03FB` `MIRROR_FORCE` — Mirror Force
- `0x03FC` `LEVEL_LIMIT_AREA_A` — Level Limit - Area A
- `0x0446` `ANGELS_TEAR` — Angel's Tear
- `0x0459` `A_HERO_EMERGES` — A Hero Emerges
- `0x045D` `ANTI_SPELL_FRAGRANCE` — Anti-Spell Fragrance
- `0x045E` `APPROPRIATE` — Appropriate
- `0x045F` `ATTACK_GUIDANCE_ARMOR` — Attack Guidance Armor
- `0x0460` `ATTACK_REFLECTOR_UNIT` — Attack Reflector Unit
- `0x0467` `ATTACK_AND_RECEIVE` — Attack and Receive
- `0x0468` `BACKFIRE` — Backfire
- `0x047C` `D_TACTICS` — D - Tactics
- `0x047D` `D_TIME` — D - Time
- `0x047E` `DAMAGE_POLARIZER` — Damage Polarizer
- `0x0487` `DES_COUNTERBLOW` — Des Counterblow
- `0x04A0` `DRAGON_S_RAGE` — Dragon's Rage
- `0x04A2` `DOPPELGANGER` — Doppelganger
- `0x04A5` `FATAL_ABACUS` — Fatal Abacus
- `0x04A8` `FORCED_REQUISITION` — Forced Requisition
- `0x04AC` `GIFT_CARD` — Gift Card
- `0x04BF` `LAST_TURN` — Last Turn
- `0x04C5` `MAGICAL_HATS` — Magical Hats
- `0x04D1` `METEORAIN` — Meteorain
- `0x04DA` `NEEDLE_WALL` — Needle Wall
- `0x04DC` `NUMINOUS_HEALER` — Numinous Healer
- `0x04E4` `RAIGEKI_BREAK` — Raigeki Break
- `0x04E5` `PROPHECY` — Prophecy
- `0x04E9` `RELAY_SOUL` — Relay Soul
- `0x04EA` `REVERSE_OF_REVERSE` — Reverse of Reverse
- `0x04EB` `ROPE_OF_LIFE` — Rope of Life
- `0x04F1` `SIXTH_SENSE` — Sixth Sense
- `0x04F4` `SOLEMN_JUDGMENT` — Solemn Judgment
- `0x04F9` `STATUE_OF_THE_WICKED` — Statue of the Wicked
- `0x04FA` `STAUNCH_DEFENDER` — Staunch Defender
- `0x04FC` `STRONGHOLD_THE_MOVING_FORTRESS` — Stronghold the Moving Fortress
- `0x050B` `TORNADO_WALL` — Tornado Wall
- `0x050E` `TRAP_DUSTSHOOT` — Trap Dustshoot
- `0x051A` `BLESSED_WINDS` — Blessed Winds
- `0x051C` `CHAIN_MATERIAL` — Chain Material
- `0x051F` `DAMAGE_REPTILE` — Damage = Reptile
- `0x0524` `DRIED_WINDS` — Dried Winds
- `0x0536` `HUMID_WINDS` — Humid Winds
- `0x053E` `OFFERING_TO_THE_SNAKE_DEITY` — Offering to the Snake Deity
- `0x0550` `SNAKE_WHISTLE` — Snake Whistle
- `0x0556` `VENOM_BURN` — Venom Burn
- `0x055F` `ACE_OF_WAND` — Ace of Wand
- `0x0560` `ARCANA_CALL` — Arcana Call
- `0x059F` `GLADIATOR_BEAST_WAR_CHARIOT` — Gladiator Beast War Chariot
- `0x05A3` `GLORIOUS_ILLUSION` — Glorious Illusion
- `0x05AA` `LIGHT_OF_DESTRUCTION` — Light of Destruction
- `0x05AB` `LIGHT_SPIRAL` — Light Spiral
- `0x05AC` `LIGHTSWORN_BARRIER` — Lightsworn Barrier
- `0x05BB` `NEXT` — NEXT
- `0x05C0` `REVERSAL_OF_FATE` — Reversal of Fate
- `0x05C5` `THUMBS_DOWN` — Thumbs Down
- `0x05C6` `TOUR_OF_DOOM` — Tour of Doom
- `0x05C7` `TROJAN_GLADIATOR_BEAST` — Trojan Gladiator Beast
- `0x05C9` `VANQUISHING_LIGHT` — Vanquishing Light
- `0x05CB` `ALL_OUT_ATTACKS` — All-Out Attacks
- `0x05E4` `BATTLE_MANIA` — Battle Mania
- `0x05E9` `CROSS_DIMENSONAL_DUEL` — Cross-Dimensional Duel
- `0x05EC` `DAMAGE_EQUALS_REPTILE` — Damage = Reptile
- `0x05F1` `EXCHANGE_OF_THE_SPIRIT` — Exchange of the Spirit
- `0x05F5` `FOSSIL_EXCAVATION` — Fossil Excavation
- `0x05FE` `HUNTING_INSTINCT` — Hunting Instinct
- `0x05FF` `ICARUS_ATTACK` — Icarus Attack
- `0x0603` `MACRO_COSMOS` — Macro Cosmos
- `0x0604` `MAGICAL_ARM_SHIELD` — Magical Arm Shield
- `0x0606` `MAGICIANS_CIRCLE` — Magician's Circle
- `0x060A` `MORPHTRONIC_BIND` — Morphtronic Bind
- `0x0615` `MORPHTRONIC_FORCEFIELD` — Morphtronic Forcefield
- `0x0616` `MORPHTRONIC_IMPACT_RETURN` — Morphtronic Impact Return
- `0x061B` `MORPHTRONIC_MONITRON` — Morphtronic Monitron
- `0x0623` `MORPHTRONIC_MIXUP` — Morphtronic Mix-up
- `0x062F` `SCRAP_IRON_SCARECROW` — Scrap-Iron Scarecrow
- `0x0641` `URGENT_TUNING` — Urgent Tuning
- `0x0657` `DRAMATIC_RESCUE` — Dramatic Rescue
- `0x0658` `FORGOTTEN_TEMPLE_OF_THE_DEEP` — Forgotten Temple of the Deep
- `0x066E` `GRAVEKEEPERS_TRAP` — Gravekeeper's Trap
- `0x0670` `HALF_COUNTER` — Half Counter
- `0x0688` `QUEENS_PAWN` — Queen's Pawn
- `0x0689` `RITE_OF_SPIRIT` — Rite of Spirit
- `0x068A` `SOUL_LEVY` — Soul Levy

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
