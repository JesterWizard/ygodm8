# Custom Card Keep List (Pre-GX, GX, 5D's, ZEXAL, Arc-V and VRAINS-and-Later Eras)

Curated subset of the **1,287-card custom trunk** (IDs 801+). The keep list follows one rule: a custom card stays if its era is `PRE_GX` (first TCG print before **The Lost Millennium**, 2005-06-01), its `series_era` is `GX` (first print from The Lost Millennium up to The Duelist Genesis, 2008-09-02), or its `series_era` is `FIVE_DS` (first English TCG print from The Duelist Genesis, 2008-09-02, up to before the first Xyz products, mid-2011), or its `series_era` is `ZEXAL` (first English TCG print from the first Xyz products, mid-2011, up to before Duelist Alliance, 2014-08), or its `series_era` is `ARC_V` (first English TCG print from Duelist Alliance, 2014-08, up to before the Link era, mid-2017), or its `series_era` is `VRAINS_LATER` (first TCG print from the Link era, mid-2017, onward). The GX era went back into the build on 2026-10-31, the 5D's era (`FIVE_DS`) went back on 2026-10-31 by designer decision, the ZEXAL era went back on 2026-10-31 by designer decision, and the Arc-V era went back on 2026-10-31 by designer request, and the VRAINS-and-later era went back on 2026-10-31 by designer request. Every custom card is now kept, so none is trimmed. Any card that is trimmed later stays in the manifest but is removed from the build's trunk, shop and card tables.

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
| **Keep** (`era` = `PRE_GX`, 352; or `series_era` = `GX`, 388; or `series_era` = `FIVE_DS`, 157; or `series_era` = `ZEXAL`, 57; or `series_era` = `ARC_V`, 89; or `series_era` = `VRAINS_LATER`, 244) | 1287 |
| **Trimmed** (a non-`PRE_GX` card with no known `series_era`; none as of 2026-10-31) | 0 |
| Unsure entries (default call applied, see below) | 57 |

Build result with the keep list on (default): `NUM_TOTAL_CARDS` = `0x0828` (2088 = IDs `0x0000`–`0x0320` + 1287 kept custom cards at `0x0321`–`0x0827`), `NUM_CUSTOM_CARDS` = `0x0507` (1287).

### Policy

1. **Keep** — the card's earliest TCG (English) print is before 2005-06-01. Any product counts: booster, starter or structure deck, tin, promo, video-game promo, tournament pack, movie pack.
2. **Keep (GX era)** — the card is not `PRE_GX` but its `series_era` is `GX`: first print from 2005-06-01 up to The Duelist Genesis (2008-09-02). `NO_TCG` cards are placed by the series they first appeared in, so a GX `NO_TCG` card is kept too.
3. **Keep (5D's era)** — the card is not `PRE_GX` but its `series_era` is `FIVE_DS`: first English TCG print from The Duelist Genesis (2008-09-02) up to before the first Xyz products (mid-2011). `NO_TCG` cards are placed by the series they first appeared in, so a 5D's `NO_TCG` card is kept too.
4. **Keep (ZEXAL era)** — the card is not `PRE_GX` but its `series_era` is `ZEXAL`: first English TCG print from the first Xyz products (mid-2011) up to before Duelist Alliance (2014-08). `NO_TCG` cards are placed by the series they first appeared in, so a ZEXAL `NO_TCG` card is kept too. (Designer decision, 2026-10-31.)
5. **Keep (Arc-V era)** — the card is not `PRE_GX` but its `series_era` is `ARC_V`: first English TCG print from Duelist Alliance (2014-08) up to before the Link era (mid-2017). `NO_TCG` cards are placed by the series they first appeared in, so an Arc-V `NO_TCG` card is kept too. (Designer request, 2026-10-31.)
6. **Keep (VRAINS and later era)** — the card is not `PRE_GX` but its `series_era` is `VRAINS_LATER`: first TCG print from the Link era (mid-2017) onward. `NO_TCG` cards are placed by the series they first appeared in, so a VRAINS-and-later `NO_TCG` card is kept too. (Designer request, 2026-10-31.)
7. **Trim** — a card that is not `PRE_GX` and has no known `series_era` (`NO_TCG` with no series, or a missing value). Every card with a known `series_era` is kept, so none is trimmed as of 2026-10-31.
8. **No hand exceptions.** Archetype caps, the unwired-exclusion list and the Morphtronic cut from the 2026-09-04 trim are gone. An unwired pre-GX card is kept.
9. **Earliest print wins.** A card printed early and reprinted later counts as pre-GX.

The `policy` string in the JSON repeats rules 1 to 6. `exclude_consts` is empty.

### Changing the list

1. Edit `era` (and, if needed, `unsure`) for the card in `documentation/card_streamlining/era_classification.json`. Valid `era` values: `PRE_GX`, `GX_OR_LATER`, `NO_TCG`. `PRE_GX` is kept, and so is a non-`PRE_GX` card whose `series_era` is `GX`, `FIVE_DS`, `ZEXAL`, `ARC_V` or `VRAINS_LATER`.
2. Regenerate `tools/custom_card_keep_list.json`: set `keep_consts` to every kept entry (`PRE_GX`, plus `GX`, `FIVE_DS`, `ZEXAL`, `ARC_V` and `VRAINS_LATER` series) in manifest order, then update `groups.pre_gx`, `groups.gx`, `groups.five_ds`, `groups.zexal`, `groups.arc_v`, `groups.vrains_later`, `counts` and `generated`. There is no generator script yet (see [TODO](#todo)), so this step is manual.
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
| 1252 | `GUARDIAN_DREADSCYTHE` | Guardian Dreadscythe | keep (`GX_OR_LATER`, `VRAINS_LATER`) |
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

### Monster (799)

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
- `0x033D` `BLUE_EYES_ALTERNATIVE_WHITE_DRAGON` — Blue-Eyes Alternative White Dragon
- `0x0341` `FAMILIAR_KNIGHT` — Familiar Knight
- `0x0343` `SPEAR_DRAGON` — Spear Dragon
- `0x0345` `BOWGANIAN` — Bowganian
- `0x0347` `CATS_EAR_TRIBE` — Cat's Ear Tribe
- `0x0348` `CURE_MERMAID` — Cure Mermaid
- `0x0349` `DES_KOALA` — Des Koala
- `0x034D` `MAD_SWORD_BEAST` — Mad Sword Beast
- `0x034F` `LUSTER_DRAGON` — Luster Dragon
- `0x0350` `MYSTICAL_SHINE_BALL` — Mystical Shine Ball
- `0x0352` `HAYABUSA_KNIGHT` — Hayabusa Knight
- `0x035A` `SOLAR_FLARE_DRAGON` — Solar Flare Dragon
- `0x035B` `YATA_GARASU` — Yata-Garasu
- `0x035F` `MARAUDING_CAPTAIN` — Marauding Captain
- `0x0364` `KAISER_GLIDER` — Kaiser Glider
- `0x0365` `PIRANHA_ARMY` — Piranha Army
- `0x0366` `MOISTER_CREATURE` — Moister Creature
- `0x0367` `WHITE_MAGICIAN_PIKERU` — White Magician Pikeru
- `0x0368` `EBON_MAGICIAN_CURRAN` — Ebon Magician Curran
- `0x0369` `WEATHER_REPORT` — Weather Report
- `0x036A` `WARRIOR_OF_ZERA` — Warrior of Zera
- `0x036E` `SWIFT_GAIA_THE_FIERCE_KNIGHT` — Swift Gaia The Fierce Knight
- `0x0371` `NIGHTMARE_HORSE` — Nightmare Horse
- `0x0372` `VAMPIRE_BABY` — Vampire Baby
- `0x0374` `TERRORKING_SALMON` — Terrorking Salmon
- `0x0375` `SASUKE_SAMURAI` — Sasuke Samurai
- `0x0376` `MARYOKUTAI` — Maryokutai
- `0x0377` `MERMAID_KNIGHT` — Mermaid Knight
- `0x0378` `MEFIST_THE_INFERNAL_GENERAL` — Mefist The Infernal General
- `0x0379` `GUARDIAN_ANGEL_JOAN` — Guardian Angel Joan
- `0x037A` `PETEN_THE_DARK_CLOWN` — Peten The Dark Clown
- `0x037D` `GILASAURUS` — Gilasaurus
- `0x0381` `AIRKNIGHT_PARSHATH` — Airknight Parshath
- `0x0382` `AMPHIBIOUS_BUGROTH_MK_3` — Amphibious Bugroth MK-3
- `0x0383` `BLACK_TYRANNO` — Black Tyranno
- `0x0384` `THE_AGENT_OF_CREATION_VENUS` — The Agent Of Creation - Venus
- `0x038A` `DARK_DRICERATOPS` — Dark Driceratops
- `0x038C` `GREAT_MAJU_GARZETT` — Great Maju Garzett
- `0x0393` `STEALTH_BIRD` — Stealth Bird
- `0x0394` `NEEDLE_BURROWER` — Needle Burrower
- `0x0395` `KA_2_DES_SCISSORS` — KA-2 Des Scissors
- `0x0397` `GREN_MAJU_DA_EIZA` — Gren Maju Da Eiza
- `0x0399` `REAPER_ON_THE_NIGHTMARE` — Reaper on the Nightmare
- `0x039B` `MATAZA_THE_ZAPPER` — Mataza the Zapper
- `0x039C` `DOUBLE_COSTON` — Double Coston
- `0x039E` `TYRANT_DRAGON` — Tyrant Dragon
- `0x03A0` `ABSORBING_KID_FROM_THE_SKY` — Absorbing Kid from the Sky
- `0x03A1` `ARSENAL_BUG` — Arsenal Bug
- `0x03A3` `BATTLE_FOOTBALLER` — Battle Footballer
- `0x03A4` `DANCING_FAIRY` — Dancing Fairy
- `0x03A5` `SPIRIT_OF_THE_BREEZE` — Spirit of the Breeze
- `0x03A7` `GOBLIN_KING` — Goblin King
- `0x03A8` `GRANADORA` — Granadora
- `0x03A9` `HYPER_HAMMERHEAD` — Hyper Hammerhead
- `0x03AA` `GYAKU_GIRE_PANDA` — Gyaku-Gire Panda
- `0x03AC` `BERSERK_GORILLA` — Berserk Gorilla
- `0x03AF` `BURNING_ALGAE` — Burning Algae
- `0x03B0` `DARKLORD_MARIE` — Darklord Marie
- `0x03B1` `FENRIR` — Fenrir
- `0x03B2` `MAGICAL_MERCHANT` — Magical Merchant
- `0x03B4` `SPIRIT_REAPER` — Spirit Reaper
- `0x03B6` `TORPEDO_FISH` — Torpedo Fish
- `0x03BA` `SASUKE_SAMURAI_2` — Sasuke Samurai #2
- `0x03BB` `SASUKE_SAMURAI_3` — Sasuke Samurai #3
- `0x03BC` `SERVANT_OF_CATABOLISM` — Servant of Catabolism
- `0x03BD` `MAN_THRO_TRO` — Man-Thro-Thro
- `0x03BF` `SPIRIT_RYU` — Spirit Ryu
- `0x03C0` `AMAZONESS_TIGER` — Amazoness Tiger
- `0x03C2` `D_D_WARRIOR` — D.D. Warrior
- `0x03C4` `BREAKER_THE_MAGICAL_WARRIOR` — Breaker the Magical Warrior
- `0x03C5` `DES_KANGAROO` — Des Kangaroo
- `0x03C6` `DRILLAGO` — Drillago
- `0x03CA` `DICE_JAR` — Dice Jar
- `0x03CC` `JOWLS_OF_DARK_DEMISE` — Jowls of Dark Demise
- `0x03CE` `POSSESSED_DARK_SOUL` — Possessed Dark Soul
- `0x03CF` `ROYAL_KNIGHT` — Royal Knight
- `0x03D0` `THE_THING_IN_THE_CRATER` — The Thing in the Crater
- `0x03D2` `LESSER_FIEND` — Lesser Fiend
- `0x03D3` `SPIRIT_OF_THE_POT_OF_GREED` — Spirit of the Pot of Greed
- `0x03D4` `ZABORG_THE_THUNDER_MONARCH` — Zaborg the Thunder Monarch
- `0x03D6` `FIRE_PRINCESS` — Fire Princess
- `0x03D7` `INVADER_OF_THE_THRONE` — Invader of the Throne
- `0x03D9` `SPIRIT_CALLER` — Spirit Caller
- `0x03DD` `RYU_KISHIN_CLOWN` — Ryu-Kishin Clown
- `0x03DE` `DARK_DUST_SPIRIT` — Dark Dust Spirit
- `0x03DF` `GHOST_KNIGHT_OF_JACKAL` — Ghost Knight of Jackal
- `0x03E3` `MAJU_GARZETT` — Maju Garzett
- `0x03E6` `LEVIA_DRAGON_DAEDALUS` — Levia Dragon Daedalus
- `0x03E7` `THEBAN_NIGHTMARE` — Theban Nightmare
- `0x03EA` `CYBER_DRAGON` — Cyber Dragon
- `0x03EB` `CYBER_TWIN_DRAGON` — Cyber Twin Dragon
- `0x03EC` `CYBER_END_DRAGON` — Cyber End Dragon
- `0x03ED` `CAIUS_THE_SHADOW_MONARCH` — Caius the Shadow Monarch
- `0x03EE` `MOBIUS_THE_FROST_MONARCH` — Mobius the Frost Monarch
- `0x03EF` `PROTO_CYBER_DRAGON` — Proto-Cyber Dragon
- `0x03F0` `AMAZONESS_ARCHER` — Amazoness Archer
- `0x03F1` `ELEMENTAL_HERO_AVIAN` — Elemental HERO Avian
- `0x03F2` `ELEMENTAL_HERO_BURSTINATRIX` — Elemental HERO Burstinatrix
- `0x03F3` `ELEMENTAL_HERO_SPARKMAN` — Elemental HERO Sparkman
- `0x03F4` `ELEMENTAL_HERO_BUBBLEMAN` — Elemental HERO Bubbleman
- `0x03F5` `ELEMENTAL_HERO_WILDHEART` — Elemental HERO Wildheart
- `0x03F6` `ELEMENTAL_HERO_BLADEDGE` — Elemental HERO Bladedge
- `0x03F7` `ELEMENTAL_HERO_CLAYMAN` — Elemental HERO Clayman
- `0x03F8` `ELEMENTAL_HERO_MUDBALLMAN` — Elemental HERO Mudballman
- `0x03F9` `HARPIE_LADY_1` — Harpie Lady 1
- `0x03FA` `HARPIE_LADY_2` — Harpie Lady 2
- `0x03FB` `HARPIE_LADY_3` — Harpie Lady 3
- `0x03FD` `THE_UNSTOPPABLE_EXODIA_INCARNATE` — The Unstoppable Exodia Incarnate
- `0x0401` `HARPIES_PET_BABY_DRAGON` — Harpie's Pet Baby Dragon
- `0x0402` `BLUE_EYES_CHAOS_DRAGON` — Blue-Eyes Chaos Dragon
- `0x0403` `BLOWBACK_DRAGON` — Blowback Dragon
- `0x0404` `CHAOS_COMMAND_MAGICIAN` — Chaos Command Magician
- `0x040A` `ELEMENTAL_HERO_RAMPART_BLASTER` — Elemental HERO Rampart Blaster
- `0x040C` `DARK_MAGICIAN_OF_CHAOS` — Dark Magician of Chaos
- `0x040E` `ELEMENTAL_HERO_STEAM_HEALER` — Elemental HERO Steam Healer
- `0x040F` `ELEMENTAL_HERO_PHOENIX_ENFORCER` — Elemental HERO Phoenix Enforcer
- `0x0410` `ELEMENTAL_HERO_SHINING_PHOENIX_ENFORCER` — Elemental HERO Shining Phoenix Enforcer
- `0x0411` `ELEMENTAL_HERO_FLAME_WINGMAN` — Elemental HERO Flame Wingman
- `0x0412` `ELEMENTAL_HERO_SHINING_FLARE_WINGMAN` — Elemental HERO Shining Flare Wingman
- `0x0413` `ELEMENTAL_HERO_TEMPEST` — Elemental HERO Tempest
- `0x0414` `ELEMENTAL_HERO_WILDEDGE` — Elemental HERO Wildedge
- `0x0415` `ELEMENTAL_HERO_THUNDER_GIANT` — Elemental HERO Thunder Giant
- `0x0416` `ELEMENTAL_HERO_MARINER` — Elemental HERO Mariner
- `0x0417` `ELEMENTAL_HERO_ELECTRUM` — Elemental HERO Electrum
- `0x0418` `ELEMENTAL_HERO_NECROSHADE` — Elemental HERO Necroshade
- `0x041A` `THE_AGENT_OF_FORCE_MARS` — The Agent of Force - Mars
- `0x041B` `CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END` — Chaos Emperor Dragon - Envoy of the End
- `0x041C` `BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING` — Black Luster Soldier - Envoy of the Beginning
- `0x041D` `ELEMENTAL_HERO_NEOS` — Elemental HERO Neos
- `0x041E` `ELEMENTAL_HERO_WOODSMAN` — Elemental HERO Woodsman
- `0x041F` `ELEMENTAL_HERO_OCEAN` — Elemental HERO Ocean
- `0x0420` `ELEMENTAL_HERO_HEAT` — Elemental HERO Heat
- `0x0421` `ELEMENTAL_HERO_LADY_HEAT` — Elemental HERO Lady Heat
- `0x0422` `ELEMENTAL_HERO_NEOS_ALIUS` — Elemental HERO Neos Alius
- `0x0423` `ELEMENTAL_HERO_GREAT_TORNADO` — Elemental HERO Great Tornado
- `0x0424` `ELEMENTAL_HERO_TERRA_FIRMA` — Elemental HERO Terra Firma
- `0x0425` `ELEMENTAL_HERO_KNOSPE` — Elemental HERO Knospe
- `0x0426` `ELEMENTAL_HERO_POISON_ROSE` — Elemental HERO Poison Rose
- `0x0427` `ELEMENTAL_HERO_ABSOLUTE_ZERO` — Elemental HERO Absolute Zero
- `0x0428` `ELEMENTAL_HERO_WILD_WINGMAN` — Elemental HERO Wild Wingman
- `0x0429` `ELEMENTAL_HERO_VOLTIC` — Elemental HERO Voltic
- `0x042A` `ELEMENTAL_HERO_FLASH` — Elemental HERO Flash
- `0x042B` `ELEMENTAL_HERO_GAIA` — Elemental HERO Gaia
- `0x042C` `ELEMENTAL_HERO_ESCURIDAO` — Elemental HERO Escuridao
- `0x042D` `ELEMENTAL_HERO_THE_SHINING` — Elemental HERO The Shining
- `0x042E` `ELEMENTAL_HERO_INFERNO` — Elemental HERO Inferno
- `0x042F` `ELEMENTAL_HERO_NECROID_SHAMAN` — Elemental HERO Necroid Shaman
- `0x0430` `ELEMENTAL_HERO_PLASMA_VICE` — Elemental HERO Plasma Vice
- `0x0438` `ELEMENTAL_HERO_CORE` — Elemental HERO Core
- `0x0439` `ELEMENTAL_HERO_SUNRISE` — Elemental HERO Sunrise
- `0x043A` `ELEMENTAL_HERO_CAPTAIN_GOLD` — Elemental HERO Captain Gold
- `0x043B` `ELEMENTAL_HERO_ICE_EDGE` — Elemental HERO Ice Edge
- `0x043C` `ELEMENTAL_HERO_BLAZEMAN` — Elemental HERO Blazeman
- `0x043D` `ELEMENTAL_HERO_STRATOS` — Elemental HERO Stratos
- `0x043E` `CHIMERATECH_OVERDRAGON` — Chimeratech Overdragon
- `0x0443` `LYRILUSC_INDEPENDENT_NIGHTINGALE` — Lyrilusc - Independent Nightingale
- `0x0444` `THE_TYRANT_NEPTUNE` — The Tyrant Neptune
- `0x0445` `THE_SPLENDID_VENUS` — The Splendid Venus
- `0x0446` `THE_BIG_SATURN` — The Big Saturn
- `0x0447` `THE_TRIPPER_MERCURY` — The Tripper Mercury
- `0x0448` `THE_GRAND_JUPITER` — The Grand Jupiter
- `0x0449` `THE_DESPAIR_URANUS` — The Despair Uranus
- `0x044A` `THE_BLAZING_MARS` — The Blazing Mars
- `0x044B` `THE_SUPPRESSION_PLUTO` — The Suppression Pluto
- `0x044C` `THE_SUPREMACY_SUN` — The Supremacy Sun
- `0x044D` `MIGHTY_ANGEL_VIRCH` — Mighty Angel Virch
- `0x044E` `TINY_ANGEL` — Tiny Angel
- `0x044F` `ZERIEL` — Zeriel
- `0x0450` `SHATIEL` — Shatiel
- `0x0451` `SERAPHIM_BLASTER` — Seraphim Blaster
- `0x0452` `IOFIEL` — Iofiel
- `0x0453` `ARCHLORD_KRISTYA` — Archlord Kristya
- `0x0454` `TETHYS_GODDESS_OF_LIGHT` — Tethys, Goddess of Light
- `0x0455` `ATHENA` — Athena
- `0x045A` `HECATRICE` — Hecatrice
- `0x045C` `YUBEL` — Yubel
- `0x045D` `YUBEL_TERROR_INCARNATE` — Yubel - Terror Incarnate
- `0x045E` `YUBEL_THE_ULTIMATE_NIGHTMARE` — Yubel - The Ultimate Nightmare
- `0x045F` `THE_TRICKY` — The Tricky
- `0x0460` `THE_WICKED_DREADROOT` — The Wicked Dreadroot
- `0x0461` `THE_WICKED_ERASER` — The Wicked Eraser
- `0x0462` `THE_WICKED_AVATAR` — The Wicked Avatar
- `0x0465` `CYBER_BARRIER_DRAGON` — Cyber Barrier Dragon
- `0x0466` `CYBER_LASER_DRAGON` — Cyber Laser Dragon
- `0x0467` `DARK_END_DRAGON` — Dark End Dragon
- `0x0468` `LIGHT_END_DRAGON` — Light End Dragon
- `0x0469` `DARK_ARMED_DRAGON` — Dark Armed Dragon
- `0x046E` `AMULET_DRAGON` — Amulet Dragon
- `0x046F` `ANDRO_SPHINX` — Andro Sphinx
- `0x0472` `APPRENTICE_ILLUSION_MAGICIAN` — Apprentice Illusion Magician
- `0x0477` `ARMAGEDDON_KNIGHT` — Armageddon Knight
- `0x0478` `ARMED_DRAGON_LV3` — Armed Dragon LV3
- `0x0479` `ARMED_DRAGON_LV5` — Armed Dragon LV5
- `0x047A` `ARMED_DRAGON_LV7` — Armed Dragon LV7
- `0x047B` `ARMED_DRAGON_LV10` — Armed Dragon LV10
- `0x047E` `HAMON_LORD_OF_STRIKING_THUNDER` — Hamon, Lord of Striking Thunder
- `0x047F` `URIA_LORD_OF_SEARING_FLAMES` — Uria, Lord of Searing Flames
- `0x0480` `RAVIEL_LORD_OF_PHANTASMS` — Raviel, Lord of Phantasms
- `0x0482` `BIRDFACE` — Birdface
- `0x0483` `BLUE_EYES_ALTERNATIVE_ULTIMATE_DRAGON` — Blue-Eyes Alternative Ultimate Dragon
- `0x0488` `CANNONBALL_SPEAR_SHELLFISH` — Cannonball Spear Shellfish
- `0x048C` `CHIMERATECH_FORTRESS_DRAGON` — Chimeratech Fortress Dragon
- `0x048D` `CHIMERATECH_MEGAFLEET_DRAGON` — Chimeratech Megafleet Dragon
- `0x048E` `CHIMERATECH_RAMPAGE_DRAGON` — Chimeratech Rampage Dragon
- `0x0492` `CYBER_ELTANIN` — Cyber Eltanin
- `0x0493` `CYBER_KIRIN` — Cyber Kirin
- `0x0494` `CYBER_PHOENIX` — Cyber Phoenix
- `0x0495` `CYBER_VALLEY` — Cyber Valley
- `0x049C` `DARK_BLADE_THE_DRAGON_KNIGHT` — Dark Blade the Dragon Knight
- `0x049D` `DARK_GREPHER` — Dark Grepher
- `0x049E` `DARK_MAGICIAN_GIRL_THE_DRAGON_KNIGHT` — Dark Magician Girl the Dragon Knight
- `0x049F` `DARKLORD_NURSE_REFICULE` — Darklord Nurse Reficule
- `0x04A0` `DARKNESS_NEOSPHERE` — Darkness Neosphere
- `0x04A2` `DARK_MAGICIAN_THE_DRAGON_KNIGHT` — Dark Magician the Dragon Knight
- `0x04A3` `DECOY_DRAGON` — Decoy Dragon
- `0x04A5` `DESPAIR_FROM_THE_DARK` — Despair from the Dark
- `0x04A7` `DESTINY_END_DRAGOON` — Destiny End Dragoon
- `0x04A8` `DESTINY_HERO_BLADE_MASTER` — Destiny HERO - Blade Master
- `0x04A9` `DESTINY_HERO_CAPTAIN_TENACIOUS` — Destiny HERO - Captain Tenacious
- `0x04AA` `DESTINY_HERO_CELESTIAL` — Destiny HERO - Celestial
- `0x04AB` `DESTINY_HERO_DANGEROUS` — Destiny HERO - Dangerous
- `0x04AC` `DESTINY_HERO_DARK_ANGEL` — Destiny HERO - Dark Angel
- `0x04AD` `DESTINY_HERO_DASHER` — Destiny HERO - Dasher
- `0x04AE` `DESTINY_HERO_DECIDER` — Destiny HERO - Decider
- `0x04AF` `DESTINY_HERO_DEFENDER` — Destiny HERO - Defender
- `0x04B0` `DESTINY_HERO_DENIER` — Destiny HERO - Denier
- `0x04B1` `DESTINY_HERO_DESTROYER_PHOENIX_ENFORCER` — Destiny HERO - Destroyer Phoenix Enforcer
- `0x04B2` `DESTINY_HERO_DIAMOND_DUDE` — Destiny HERO - Diamond Dude
- `0x04B3` `DESTINY_HERO_DISK_COMMANDER` — Destiny HERO - Disk Commander
- `0x04B4` `DESTINY_HERO_DOGMA` — Destiny HERO - Dogma
- `0x04B5` `DESTINY_HERO_DOMINANCE` — Destiny HERO - Dominance
- `0x04B6` `DESTINY_HERO_DOOM_LORD` — Destiny HERO - Doom Lord
- `0x04B7` `DESTINY_HERO_DOUBLE_DUDE` — Destiny HERO - Double Dude
- `0x04B8` `DESTINY_HERO_DRAWHAND` — Destiny HERO - Drawhand
- `0x04B9` `DESTINY_HERO_DREAD_SERVANT` — Destiny HERO - Dread Servant
- `0x04BA` `DESTINY_HERO_DREADMASTER` — Destiny HERO - Dreadmaster
- `0x04BB` `DESTINY_HERO_DOOM_OVERLORD` — Destiny HERO - Doom Overlord
- `0x04BC` `DESTINY_HERO_DREADNOUGHT_MASTER` — Destiny HERO - Dreadnought Master
- `0x04BD` `DESTINY_HERO_DREADNOUGHT_SERVANT` — Destiny HERO - Dreadnought Servant
- `0x04BE` `DESTINY_HERO_DREAMER` — Destiny HERO - Dreamer
- `0x04BF` `DESTINY_HERO_DRILLDARK` — Destiny HERO - Drilldark
- `0x04C0` `DESTINY_HERO_DUNKER` — Destiny HERO - Dunker
- `0x04C1` `DESTINY_HERO_DYNATAG` — Destiny HERO - Dynatag
- `0x04C2` `DESTINY_HERO_DYSTOPIA` — Destiny HERO - Dystopia
- `0x04C3` `DESTINY_HERO_FEAR_MONGER` — Destiny HERO - Fear Monger
- `0x04C4` `DESTINY_HERO_MALICIOUS` — Destiny HERO - Malicious
- `0x04C5` `DESTINY_HERO_PLASMA` — Destiny HERO - Plasma
- `0x04C7` `DESTINY_HERO_DUSKTOPIA` — Destiny HERO - Dusktopia
- `0x04C9` `DIVINE_SERPENT_GEH` — Divine Serpent Geh
- `0x04CA` `DON_ZALOOG` — Don Zaloog
- `0x04CD` `DESTINY_HERO_DESTROY_DOGMA` — Destiny HERO - Destro-Dogma
- `0x04CF` `DOOM_VIRUS_DRAGON` — Doom Virus Dragon
- `0x04D1` `EGYPTIAN_GOD_SLIME` — Egyptian God Slime
- `0x04D2` `ELEMENTAL_HERO_NEOS_KLUGER` — Elemental HERO Neos Kluger
- `0x04D4` `EXODIUS_THE_ULTIMATE_FORBIDDEN_LORD` — Exodius the Ultimate Forbidden Lord
- `0x04D6` `FELGRAND_DRAGON` — Felgrand Dragon
- `0x04DD` `GATE_GUARDIANS_COMBINED` — Gate Guardians Combined
- `0x04DF` `GODDESS_BOW` — Goddess Bow
- `0x04E0` `GORZ_THE_EMISSARY_OF_DARKNESS` — Gorz the Emissary of Darkness
- `0x04E1` `GRANMARG_THE_ROCK_MONARCH` — Granmarg the Rock Monarch
- `0x04E2` `GREEN_GADGET` — Green Gadget
- `0x04E4` `GUARDIAN_DREADSCYTHE` — Guardian Dreadscythe
- `0x04E9` `GUARDIAN_EATOS` — Guardian Eatos
- `0x04EA` `HERALD_OF_CREATION` — Herald of Creation
- `0x04EB` `HOLACTIE_THE_CREATOR_OF_LIGHT` — Holactie the Creator of Light
- `0x04EC` `HORUS_THE_BLACK_FLAME_DRAGON_LV8` — Horus the Black Flame Dragon LV8
- `0x04ED` `HORUS_THE_BLACK_FLAME_DRAGON_LV4` — Horus the Black Flame Dragon LV4
- `0x04EE` `HORUS_THE_BLACK_FLAME_DRAGON_LV6` — Horus the Black Flame Dragon LV6
- `0x04EF` `JOWGEN_THE_SPIRITUALIST` — Jowgen the Spiritualist
- `0x04F0` `JUDGMENT_DRAGON` — Judgment Dragon
- `0x04F1` `KING_DRAGUN` — King Dragun
- `0x04F2` `KING_OF_THE_SWAMP` — King of the Swamp
- `0x04F3` `KURAZ_THE_LIGHT_MONARCH` — Kuraz the Light Monarch
- `0x04F4` `KURIBANDIT` — Kuribandit
- `0x04F7` `LEGENDARY_FLAME_LORD` — Legendary Flame Lord
- `0x04F8` `KING_TIGER_WANGHU` — King Tiger Wanghu
- `0x04F9` `LEGENDARY_KNIGHT_CRITIAS` — Legendary Knight Critias
- `0x04FA` `LEGENDARY_KNIGHT_HERMOS` — Legendary Knight Hermos
- `0x04FB` `LEGENDARY_KNIGHT_TIMAEUS` — Legendary Knight Timaeus
- `0x04FC` `LEKUNGA` — Lekunga
- `0x04FD` `LIGHT_AND_DARKNESS_DRAGON` — Light and Darkness Dragon
- `0x04FE` `LORD_OF_THE_RED` — Lord of the Red
- `0x04FF` `MA_AT` — Ma'at
- `0x0502` `MAGICAL_PLANT_MANDRAGOLA` — Magical Plant Mandragola
- `0x0503` `MAGICAL_SCIENTIST` — Magical Scientist
- `0x0505` `MAJESTIC_MECH_GORYU` — Majestic Mech - Goryu
- `0x0506` `MANJU_OF_THE_TEN_THOUSAND_HANDS` — Manju of the Ten Thousand Hands
- `0x0507` `MARSHMALLON` — Marshmallon
- `0x0509` `MASTER_PEACE_THE_TRUE_DRACOSLAYING_KING` — Master Peace, the True Dracoslaying King
- `0x050C` `MAZERA_DEVILLE` — Mazera DeVille
- `0x0510` `MIRROR_FORCE_DRAGON` — Mirror Force Dragon
- `0x0511` `MOLTEN_ZOMBIE` — Molten Zombie
- `0x0515` `MUCUS_YOLK` — Mucus Yolk
- `0x0519` `NEO_BLUE_EYES_ULTIMATE_DRAGON` — Neo Blue-Eyes Ultimate Dragon
- `0x051A` `NEOS_WISEMAN` — Neos Wiseman
- `0x051B` `NIBIRU_THE_PRIMAL_BEING` — Nibiru, the Primal Being
- `0x051D` `OJAMA_KING` — Ojama King
- `0x051E` `ORICHALCOS_SHUNOROS` — Orichalcos Shunoros
- `0x0525` `PROTECTOR_OF_THE_SANCTUARY` — Protector of the Sanctuary
- `0x0526` `QUINTET_MAGICIAN` — Quintet Magician
- `0x052A` `RED_EYES_BLACK_DRAGON_SWORD` — Red-Eyes Black Dragon Sword
- `0x052B` `RED_EYES_DARK_DRAGOON` — Red-Eyes Dark Dragoon
- `0x052C` `RED_EYES_DARKNESS_METAL_DRAGON` — Red-Eyes Darkness Metal Dragon
- `0x052E` `RED_GADGET` — Red Gadget
- `0x0531` `ROCKET_HERMOS_CANNON` — Rocket Hermos Cannon
- `0x0533` `ROYAL_MAGICAL_LIBRARY` — Royal Magical Library
- `0x0539` `SKILLED_DARK_MAGICIAN` — Skilled Dark Magician
- `0x053A` `SKILLED_WHITE_MAGICIAN` — Skilled White Magician
- `0x053F` `SPHINX_TELEIA` — Sphinx Teleia
- `0x0544` `SUMMONER_MONK` — Summoner Monk
- `0x0545` `SUMMONER_OF_ILLUSIONS` — Summoner of Illusions
- `0x0549` `THE_AGENT_OF_JUDGMENT_SATURN` — The Agent of Judgment - Saturn
- `0x054A` `THE_AGENT_OF_WISDOM_MERCURY` — The Agent of Wisdom - Mercury
- `0x054C` `THE_CREATOR` — The Creator
- `0x054D` `THE_CREATOR_INCARNATE` — The Creator Incarnate
- `0x0551` `THE_LEGENDARY_EXODIA_INCARNATE` — The Legendary Exodia Incarnate
- `0x0553` `THEINEN_THE_GREAT_SPHINX` — Theinen the Great Sphinx
- `0x0554` `THESTALOS_THE_FIRESTORM_MONARCH` — Thestalos the Firestorm Monarch
- `0x0555` `THUNDER_DRAGON_COLOSSUS` — Thunder Dragon Colossus
- `0x0556` `THUNDER_DRAGON_TITAN` — Thunder Dragon Titan
- `0x0557` `TIMAEUS_THE_KNIGHT_OF_DESTINY` — Timaeus the Knight of Destiny
- `0x0558` `TIME_MAGIC_HAMMER` — Time Magic Hammer
- `0x055B` `TORNADO_BIRD` — Tornado Bird
- `0x055D` `TYRANT_BURST_DRAGON` — Tyrant Burst Dragon
- `0x055F` `ULTIMATE_CONDUCTOR_TYRANNO` — Ultimate Conductor Tyranno
- `0x0560` `ULTIMATE_OBEDIENT_FIEND` — Ultimate Obedient Fiend
- `0x0562` `VISION_HERO_ADORATION` — Vision HERO Adoration
- `0x0563` `VISION_HERO_FARIS` — Vision HERO Faris
- `0x0564` `VISION_HERO_GRAVITO` — Vision HERO Gravito
- `0x0565` `VISION_HERO_INCREASE` — Vision HERO Increase
- `0x0566` `VISION_HERO_MINIMUM_RAY` — Vision HERO Minimum Ray
- `0x0567` `VISION_HERO_MULTIPLY_GUY` — Vision HERO Multiply Guy
- `0x0568` `VISION_HERO_POISONER` — Vision HERO Poisoner
- `0x0569` `VISION_HERO_TRINITY` — Vision HERO Trinity
- `0x056A` `VISION_HERO_VYON` — Vision HERO Vyon
- `0x056C` `WATAPON` — Watapon
- `0x056F` `WOUGHTWEILER` — Wroughtweiler
- `0x0570` `YELLOW_GADGET` — Yellow Gadget
- `0x0571` `VISION_HERO_WITCH_RAIDER` — Vision HERO Witch Raider
- `0x0574` `ARCANITE_MAGICIAN` — Arcanite Magician
- `0x0575` `ARMORY_ARM` — Armory Arm
- `0x0579` `AROMA_JAR` — Aroma Jar
- `0x057A` `AROMAGE_BERGAMOT` — Aromage Bergamot
- `0x057B` `AROMAGE_CANANGA` — Aromage Cananga
- `0x057C` `AROMAGE_JASMINE` — Aromage Jasmine
- `0x057D` `AROMAGE_LAUREL` — Aromage Laurel
- `0x057E` `AROMAGE_MARJORAM` — Aromage Marjoram
- `0x057F` `AROMAGE_ROSEMARY` — Aromage Rosemary
- `0x0580` `AROMALILITH_MAGNOLIA` — Aromalilith Magnolia
- `0x0581` `AROMALILITH_ROSALINA` — Aromalilith Rosalina
- `0x0582` `AROMALILITH_ROSEMARY` — Aromalilith Rosemary
- `0x0583` `AROMASERAPHY_JASMINE` — Aromaseraphy Jasmine
- `0x0584` `AROMASERAPHY_ROSEMARY` — Aromaseraphy Rosemary
- `0x0585` `AROMASERAPHY_SWEET_MARJORAM` — Aromaseraphy Sweet Marjoram
- `0x0587` `AZURE_EYES_SILVER_DRAGON` — Azure-Eyes Silver Dragon
- `0x0588` `BLACK_ROSE_DRAGON` — Black Rose Dragon
- `0x058A` `BLUE_EYES_JET_DRAGON` — Blue-Eyes Jet Dragon
- `0x058B` `BLUE_EYES_SOLID_DRAGON` — Blue-Eyes Solid Dragon
- `0x058C` `BLUE_EYES_TYRANT_DRAGON` — Blue-Eyes Tyrant Dragon
- `0x058D` `BLUE_EYES_ULTIMATE_SPIRIT_DRAGON` — Blue-Eyes Ultimate Spirit Dragon
- `0x058F` `BLUE_EYES_SPIRIT_DRAGON` — Blue-Eyes Spirit Dragon
- `0x0590` `BRIONAC_DRAGON_OF_THE_ICE_BARRIER` — Brionac, Dragon of the Ice Barrier
- `0x0592` `COLOSSAL_FIGHTER` — Colossal Fighter
- `0x0594` `CYBER_SLASH_HARPIE_LADY` — Cyber Slash Harpie Lady
- `0x059F` `DARK_MAGICIAN_GIRL_THE_MAGICIAN_S_APPRENTICE` — Dark Magician Girl the Magician's Apprentice
- `0x05A0` `DARK_MAGICIAN_OF_DESTRUCTION` — Dark Magician of Destruction
- `0x05A1` `DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_MAGIC` — Dark Magician the Magician of Black Magic
- `0x05A3` `DARK_STRIKE_FIGHTER` — Dark Strike Fighter
- `0x05A9` `DEEP_EYES_WHITE_DRAGON` — Deep-Eyes White Dragon
- `0x05AA` `DRAGON_MASTER_MAGIA` — Dragon Master Magia
- `0x05AB` `DRAGON_SPIRIT_OF_WHITE` — Dragon Spirit of White
- `0x05AC` `EBON_ILLUSION_MAGICIAN` — Ebon Illusion Magician
- `0x05AD` `EL_SHADDOLL_ANOYATYLLIS` — El Shaddoll Anoyatyllis
- `0x05AE` `EL_SHADDOLL_APKALLONE` — El Shaddoll Apkallone
- `0x05AF` `EL_SHADDOLL_CONSTRUCT` — El Shaddoll Construct
- `0x05B1` `EL_SHADDOLL_GRYSTA` — El Shaddoll Grysta
- `0x05B2` `EL_SHADDOLL_MESHAHRAIL` — El Shaddoll Meshahrail
- `0x05B3` `EL_SHADDOLL_SHEKHINAGA` — El Shaddoll Shekhinaga
- `0x05B4` `EL_SHADDOLL_WENDIGO` — El Shaddoll Wendigo
- `0x05B5` `EL_SHADDOLL_WINDA` — El Shaddoll Winda
- `0x05B8` `EVIL_DRAGON_ANANTA` — Evil Dragon Ananta
- `0x05B9` `EVIL_HERO_ADUSTED_GOLD` — Evil HERO Adusted Gold
- `0x05BA` `EVIL_HERO_DARK_GAIA` — Evil HERO Dark Gaia
- `0x05BB` `EVIL_HERO_DARKEST_KNIGHT` — Evil HERO Darkest Knight
- `0x05BC` `EVIL_HERO_DEAD_END_PRISON` — Evil HERO Dead-End Prison
- `0x05BD` `EVIL_HERO_INFERNAL_GAINER` — Evil HERO Infernal Gainer
- `0x05BE` `EVIL_HERO_INFERNAL_PRODIGY` — Evil HERO Infernal Prodigy
- `0x05BF` `EVIL_HERO_INFERNAL_RIDER` — Evil HERO Infernal Rider
- `0x05C0` `EVIL_HERO_INFERNAL_SNIPER` — Evil HERO Infernal Sniper
- `0x05C1` `EVIL_HERO_INFERNO_WING` — Evil HERO Inferno Wing
- `0x05C2` `EVIL_HERO_INFERNO_WING_BACKFIRE` — Evil HERO Inferno Wing - Backfire
- `0x05C3` `EVIL_HERO_LIGHTNING_GOLEM` — Evil HERO Lightning Golem
- `0x05C4` `EVIL_HERO_MALICIOUS_BANE` — Evil HERO Malicious Bane
- `0x05C5` `EVIL_HERO_MALICIOUS_EDGE` — Evil HERO Malicious Edge
- `0x05C6` `EVIL_HERO_MALICIOUS_FIEND` — Evil HERO Malicious Fiend
- `0x05C7` `EVIL_HERO_NEOS_LORD` — Evil HERO Neos Lord
- `0x05C8` `EVIL_HERO_SINISTER_NECROM` — Evil HERO Sinister Necrom
- `0x05C9` `EVIL_HERO_TOXIC_BUBBLE` — Evil HERO Toxic Bubble
- `0x05CA` `EVIL_HERO_VICIOUS_CLAWS` — Evil HERO Vicious Claws
- `0x05CB` `EVIL_HERO_WILD_CYCLONE` — Evil HERO Wild Cyclone
- `0x05CE` `GANDORA_G_THE_DRAGON_OF_DESTRUCTION` — Gandora-G the Dragon of Destruction
- `0x05CF` `GANDORA_X_THE_DRAGON_OF_DEMOLITION` — Gandora-X the Dragon of Demolition
- `0x05D0` `GOYO_GUARDIAN` — Goyo Guardian
- `0x05D1` `GRINDER_GOLEM` — Grinder Golem
- `0x05D2` `HARPIE_CHANNELER` — Harpie Channeler
- `0x05D3` `HARPIE_CONDUCTOR` — Harpie Conductor
- `0x05D4` `HARPIE_DANCER` — Harpie Dancer
- `0x05D5` `HARPIE_HARPIST` — Harpie Harpist
- `0x05D7` `HARPIE_ORACLE` — Harpie Oracle
- `0x05D8` `HARPIE_PERFUMER` — Harpie Perfumer
- `0x05D9` `HARPIE_QUEEN` — Harpie Queen
- `0x05DD` `HARPIES_PET_PHANTASMAL_DRAGON` — Harpie's Pet Phantasmal Dragon
- `0x05DE` `HELSHADDOLL_HOLLOW` — Helshaddoll Hollow
- `0x05DF` `HERALD_OF_PERFECTION` — Herald of Perfection
- `0x05E0` `HERALD_OF_ULTIMATENESS` — Herald of Ultimateness
- `0x05E1` `HERO_KID` — Hero Kid
- `0x05E6` `ILLUSION_OF_CHAOS` — Illusion of Chaos
- `0x05E7` `IPIRIA` — Ipiria
- `0x05E8` `JUNK_WARRIOR` — Junk Warrior
- `0x05E9` `KEEPER_OF_DRAGON_MAGIC` — Keeper of Dragon Magic
- `0x05EA` `LEGENDARY_MAJU_GARZETT` — Legendary Maju Garzett
- `0x05EC` `LIGHT_SERPENT` — Lightserpent
- `0x05ED` `LIGHTNING_WARRIOR` — Lightning Warrior
- `0x05EE` `LONEFIRE_BLOSSOM` — Lonefire Blossom
- `0x05F0` `MAGICIAN_OF_DARK_ILLUSION` — Magician of Dark Illusion
- `0x05F2` `MAGICIANS_ROBE` — Magician's Robe
- `0x05F3` `MAGICIANS_ROD` — Magician's Rod
- `0x05F4` `MAGICIANS_SOULS` — Magicians' Souls
- `0x05F5` `MASTER_OF_CHAOS` — Master of Chaos
- `0x05F7` `MILLENNIUM_EYES_RESTRICT` — Millennium-Eyes Restrict
- `0x05FA` `NAELSHADDOLL_ARIEL` — Naelshaddoll Ariel
- `0x05FB` `NEHSHADDOLL_GENIUS` — Nehshaddoll Genius
- `0x05FF` `OSHALEON` — Oshaleon
- `0x0600` `POWER_TOOL_DRAGON` — Power Tool Dragon
- `0x0601` `PREDAPLANT_VERTE_ANACONDA` — Predaplant Verte Anaconda
- `0x0602` `QADSHADDOLL_KEIOS` — Qadshaddoll Keios
- `0x0603` `RED_DRAGON_ARCHFIEND` — Red Dragon Archfiend
- `0x0605` `REESHADDOLL_WENDI` — Reeshaddoll Wendi
- `0x0606` `REESHADDOLL_WENDIKURUHU` — Reeshaddoll Wendikurhu
- `0x0608` `REPTILIANNE_ECHIDNA` — Reptilianne Echidna
- `0x0609` `REPTILIANNE_GARDNA` — Reptilianne Gardna
- `0x060A` `REPTILIANNE_GORGON` — Reptilianne Gorgon
- `0x060B` `REPTILIANNE_HYDRA` — Reptilianne Hydra
- `0x060C` `REPTILIANNE_LAMIA` — Reptilianne Lamia
- `0x060D` `REPTILIANNE_MEDUSA` — Reptilianne Medusa
- `0x060E` `REPTILIANNE_NAGA` — Reptilianne Naga
- `0x0610` `REPTILIANNE_SCYLLA` — Reptilianne Scylla
- `0x0611` `REPTILIANNE_SERVANT` — Reptilianne Servant
- `0x0613` `REPTILIANNE_VASKII` — Reptilianne Vaskii
- `0x0614` `REPTILIANNE_VIPER` — Reptilianne Viper
- `0x0619` `SHADDOLL_BEAST` — Shaddoll Beast
- `0x061B` `SHADDOLL_DRAGON` — Shaddoll Dragon
- `0x061C` `SHADDOLL_FALCO` — Shaddoll Falco
- `0x061E` `SHADDOLL_HEDGEHOG` — Shaddoll Hedgehog
- `0x061F` `SHADDOLL_HOUND` — Shaddoll Hound
- `0x0621` `SHADDOLL_SQUAMATA` — Shaddoll Squamata
- `0x0627` `STARDUST_DRAGON` — Stardust Dragon
- `0x062A` `THE_DARK_MAGICIANS` — The Dark Magicians
- `0x062D` `THE_WHITE_STONE_OF_ANCIENTS` — The White Stone of Ancients
- `0x062E` `THE_WHITE_STONE_OF_LEGEND` — The White Stone of Legend
- `0x062F` `TIMEAEUS_THE_UNITED_MAGICAL_DRAGON` — Timaeus the United Magical Dragon
- `0x0630` `TIMEAUS_THE_UNITED_DRAGON` — Timaeus the United Dragon
- `0x0631` `TOHUSHADDOLL_GRYSTA` — Tohushaddoll Grysta
- `0x0635` `VENNOMINAGA_THE_DEITY_OF_POISONOUS_SNAKES` — Vennominaga the Deity of Poisonous Snakes
- `0x0636` `VENNOMINON_THE_KING_OF_POISONOUS_SNAKES` — Vennominon the King of Poisonous Snakes
- `0x0637` `VENOM_BOA` — Venom Boa
- `0x0639` `VENOM_COBRA` — Venom Cobra
- `0x063A` `VENOM_SERPENT` — Venom Serpent
- `0x063C` `VENOM_SNAKE` — Venom Snake
- `0x063F` `YAMORIMORI` — Yamorimori
- `0x0640` `YOWIE` — Yowie
- `0x0644` `ARCANA_FORCE_0_THE_FOOL` — Arcana Force 0 - The Fool
- `0x0645` `ARCANA_FORCE_EX_THE_DARK_RULER` — Arcana Force EX - The Dark Ruler
- `0x0646` `ARCANA_FORCE_EX_THE_LIGHT_RULER` — Arcana Force EX - The Light Ruler
- `0x0647` `ARCANA_FORCE_I_THE_MAGICIAN` — Arcana Force I - The Magician
- `0x0648` `ARCANA_FORCE_III_THE_EMPRESS` — Arcana Force III - The Empress
- `0x0649` `ARCANA_FORCE_IV_THE_EMPEROR` — Arcana Force IV - The Emperor
- `0x064A` `ARCANA_FORCE_THE_CHAOS_RULER` — Arcana Force EX - The Chaos Ruler
- `0x064B` `ARCANA_FORCE_V_THE_HIEROPHANT` — Arcana Force V - The Hierophant
- `0x064C` `ARCANA_FORCE_VI_THE_LOVERS` — Arcana Force VI - The Lovers
- `0x064D` `ARCANA_FORCE_VII_THE_CHARIOT` — Arcana Force VII - The Chariot
- `0x064E` `ARCANA_FORCE_VIII_THE_STRENGTH` — Arcana Force VIII - The Strength
- `0x064F` `ARCANA_FORCE_XII_THE_HANGMAN` — Arcana Force XII - The Hangman
- `0x0650` `ARCANA_FORCE_XIV_TEMPERANCE` — Arcana Force XIV - Temperance
- `0x0651` `ARCANA_FORCE_XIX_THE_SUN` — Arcana Force XIX - The Sun
- `0x0652` `ARCANA_FORCE_XV_THE_FIEND` — Arcana Force XV - The Fiend
- `0x0653` `ARCANA_FORCE_XVIII_THE_MOON` — Arcana Force XVIII - The Moon
- `0x0654` `ARCANA_FORCE_XXI_THE_WORLD` — Arcana Force XXI - The World
- `0x0657` `ARMED_NEOS` — Armed Neos
- `0x0658` `AURKUS_LIGHTSWORN_DRUID` — Aurkus, Lightsworn Druid
- `0x0659` `CELESTIA_LIGHTSWORN_ANGEL` — Celestia, Lightsworn Angel
- `0x065B` `CHRYSALIS_CHICKY` — Chrysalis Chicky
- `0x065C` `CHRYSALIS_DOLPHIN` — Chrysalis Dolphin
- `0x065D` `CHRYSALIS_MOLE` — Chrysalis Mole
- `0x065E` `CHRYSALIS_PANTAIL` — Chrysalis Pantail
- `0x065F` `CHRYSALIS_PINNY` — Chrysalis Pinny
- `0x0666` `CROSS_KEEPER` — Cross Keeper
- `0x0667` `CURIOUS_THE_LIGHTSWORN_DOMINION` — Curious, the Lightsworn Dominion
- `0x0668` `EHREN_LIGHTSWORN_MONK` — Ehren, Lightsworn Monk
- `0x0669` `ELEMENTAL_HERO_AIR_NEOS` — Elemental HERO Air Neos
- `0x066A` `ELEMENTAL_HERO_AQUA_NEOS` — Elemental HERO Aqua Neos
- `0x066B` `ELEMENTAL_HERO_BRAVE_NEOS` — Elemental HERO Brave Neos
- `0x066C` `ELEMENTAL_HERO_CHAOS_NEOS` — Elemental HERO Chaos Neos
- `0x066D` `ELEMENTAL_HERO_COSMO_NEOS` — Elemental HERO Cosmo Neos
- `0x066E` `ELEMENTAL_HERO_DARK_NEOS` — Elemental HERO Dark Neos
- `0x066F` `ELEMENTAL_HERO_FLARE_NEOS` — Elemental HERO Flare Neos
- `0x0670` `ELEMENTAL_HERO_GLOW_NEOS` — Elemental HERO Glow Neos
- `0x0671` `ELEMENTAL_HERO_GRAND_NEOS` — Elemental HERO Grand Neos
- `0x0672` `ELEMENTAL_HERO_MAGMA_NEOS` — Elemental HERO Magma Neos
- `0x0673` `ELEMENTAL_HERO_MARINE_NEOS` — Elemental HERO Marine Neos
- `0x0674` `ELEMENTAL_HERO_NEBULA_NEOS` — Elemental HERO Nebula Neos
- `0x0675` `ELEMENTAL_HERO_SHINING_NEOS_WINGMAN` — Elemental HERO Shining Neos Wingman
- `0x0676` `ELEMENTAL_HERO_SPIRIT_OF_NEOS` — Elemental HERO Spirit of Neos
- `0x0677` `ELEMENTAL_HERO_STORM_NEOS` — Elemental HERO Storm Neos
- `0x067B` `ENLIGHTENMENT_DRAGON` — Enlightenment Dragon
- `0x067D` `FELIS_LIGHTSWORN_ARCHER` — Felis, Lightsworn Archer
- `0x067F` `GARONITH_LIGHTSWORN_DRAGON` — Gragonith, Lightsworn Dragon
- `0x0680` `GAROTH_LIGHTSWORN_WARRIOR` — Garoth, Lightsworn Warrior
- `0x0682` `GLADIATOR_BEAST_ALEXANDER` — Gladiator Beast Alexander
- `0x0683` `GLADIATOR_BEAST_ANDABATA` — Gladiator Beast Andabata
- `0x0684` `GLADIATOR_BEAST_ANDAL` — Gladiator Beast Andal
- `0x0685` `GLADIATOR_BEAST_ATTORIX` — Gladiator Beast Attorix
- `0x0686` `GLADIATOR_BEAST_AUGUSTUS` — Gladiator Beast Augustus
- `0x0688` `GLADIATOR_BEAST_BESTIARI` — Gladiator Beast Bestiari
- `0x0689` `GLADIATOR_BEAST_CLAUDIUS` — Gladiator Beast Claudius
- `0x068A` `GLADIATOR_BEAST_DAREIOS` — Gladiator Beast Dareios
- `0x068B` `GLADIATOR_BEAST_DARIUS` — Gladiator Beast Darius
- `0x068C` `GLADIATOR_BEAST_DIMACARI` — Gladiator Beast Dimacari
- `0x068D` `GLADIATOR_BEAST_DOMITIANUS` — Gladiator Beast Domitianus
- `0x068E` `GLADIATOR_BEAST_DRAGASES` — Gladiator Beast Dragases
- `0x068F` `GLADIATOR_BEAST_EQUESTE` — Gladiator Beast Equeste
- `0x0690` `GLADIATOR_BEAST_ESSEDARII` — Gladiator Beast Essedarii
- `0x0691` `GLADIATOR_BEAST_GAIODIAZ` — Gladiator Beast Gaiodiaz
- `0x0692` `GLADIATOR_BEAST_GISTEL` — Gladiator Beast Gistel
- `0x0693` `GLADIATOR_BEAST_GYZARUS` — Gladiator Beast Gyzarus
- `0x0694` `GLADIATOR_BEAST_HERAKLINOS` — Gladiator Beast Heraklinos
- `0x0695` `GLADIATOR_BEAST_HOPLOMUS` — Gladiator Beast Hoplomus
- `0x0696` `GLADIATOR_BEAST_LANISTA` — Gladiator Beast Lanista
- `0x0697` `GLADIATOR_BEAST_LAQUARI` — Gladiator Beast Laquari
- `0x0698` `GLADIATOR_BEAST_MURMILLO` — Gladiator Beast Murmillo
- `0x0699` `GLADIATOR_BEAST_NEROKIUS` — Gladiator Beast Nerokius
- `0x069A` `GLADIATOR_BEAST_NOXIOUS` — Gladiator Beast Noxious
- `0x069B` `GLADIATOR_BEAST_OCTAVIUS` — Gladiator Beast Octavius
- `0x069C` `GLADIATOR_BEAST_RETIARI` — Gladiator Beast Retiari
- `0x069D` `GLADIATOR_BEAST_SAGITTARII` — Gladiator Beast Sagittarii
- `0x069E` `GLADIATOR_BEAST_SAMNITE` — Gladiator Beast Samnite
- `0x069F` `GLADIATOR_BEAST_SECUTOR` — Gladiator Beast Secutor
- `0x06A0` `GLADIATOR_BEAST_SPARTACUS` — Gladiator Beast Spartacus
- `0x06A1` `GLADIATOR_BEAST_TAMER_EDITOR` — Gladiator Beast Tamer Editor
- `0x06A2` `GLADIATOR_BEAST_TORAX` — Gladiator Beast Torax
- `0x06A3` `GLADIATOR_BEAST_TYGERIUS` — Gladiator Beast Tygerius
- `0x06A4` `GLADIATOR_BEAST_VESPASIUS` — Gladiator Beast Vespasius
- `0x06AF` `JAIN_LIGHTSWORN_PALADIN` — Jain, Lightsworn Paladin
- `0x06B0` `JAIN_TWILIGHTSWORN_GENERAL` — Jain, Twilightsworn General
- `0x06B1` `JENIS_LIGHTSWORN_MENDER` — Jenis, Lightsworn Mender
- `0x06B2` `JUDGMENT_THE_DRAGON_OF_HEAVEN` — Judgment, the Dragon of Heaven
- `0x06B3` `KNIGHT_OF_PENTACLES` — Knight of Pentacles
- `0x06BA` `LIGHTSWORN_DRAGONLING` — Lightsworn Dragonling
- `0x06BE` `LUMINA_LIGHTSWORN_SUMMONER` — Lumina, Lightsworn Summoner
- `0x06BF` `LUMINA_TWILIGHTSWORN_SHAMAN` — Lumina, Twilightsworn Shaman
- `0x06C0` `LYLA_LIGHTSWORN_SORCERESS` — Lyla, Lightsworn Sorceress
- `0x06C1` `LYLA_TWILIGHTSWORN_ENCHANTRESS` — Lyla, Twilightsworn Enchantress
- `0x06C3` `MICHAEL_THE_ARCH_LIGHTSWORN` — Michael, the Arch-Lightsworn
- `0x06C4` `MINERVA_LIGHTSWORN_MAIDEN` — Minerva, Lightsworn Maiden
- `0x06C5` `MINERVA_THE_ATHENIAN_LIGHTSWORN` — Minerva, the Athenian Lightsworn
- `0x06C6` `MINERVA_THE_EXHALTED_LIGHTSWORN` — Minerva, the Exalted Lightsworn
- `0x06C8` `MOON_TOKEN` — Moon Token
- `0x06CA` `NEO_SPACE_CONNECTOR` — Neo Space Connector
- `0x06CB` `NEO_SPACIAN_AIR_HUMMINGBIRD` — Neo-Spacian Air Hummingbird
- `0x06CC` `NEO_SPACIAN_AQUA_DOLPHIN` — Neo-Spacian Aqua Dolphin
- `0x06CD` `NEO_SPACIAN_DARK_PANTHER` — Neo-Spacian Dark Panther
- `0x06CE` `NEO_SPACIAN_FLARE_SCARAB` — Neo-Spacian Flare Scarab
- `0x06CF` `NEO_SPACIAN_GLOW_MOSS` — Neo-Spacian Glow Moss
- `0x06D0` `NEO_SPACIAN_GRAND_MOLE` — Neo-Spacian Grand Mole
- `0x06D1` `NEO_SPACIAN_MARINE_DOLPHIN` — Neo-Spacian Marine Dolphin
- `0x06D2` `NEO_SPACIAN_TWINKLE_MOSS` — Neo-Spacian Twinkle Moss
- `0x06D6` `PUNISHMENT_DRAGON` — Punishment Dragon
- `0x06D7` `RAIDEN_HAND_OF_THE_LIGHTSWORN` — Raiden, Hand of the Lightsworn
- `0x06D9` `RESCUE_CAT` — Rescue Cat
- `0x06DA` `RESCUE_RABBIT` — Rescue Rabbit
- `0x06DC` `RINYAN_LIGHTSWORN_ROGUE` — Rinyan, Lightsworn Rogue
- `0x06DD` `RYKO_LIGHTSWORN_HUNTER` — Ryko, Lightsworn Hunter
- `0x06DE` `RYKO_TWILIGHTSWORN_FIGHTER` — Ryko, Twilightsworn Fighter
- `0x06DF` `SHIRE_LIGHTSWORN_SPIRIT` — Shire, Lightsworn Spirit
- `0x06E2` `TEST_BEAR` — Test Bear
- `0x06E3` `TEST_PANTHER` — Test Panther
- `0x06E4` `TEST_TIGER` — Test Tiger
- `0x06EC` `WEISS_LIGHTSWORN_ARCHFIEND` — Weiss, Lightsworn Archfiend
- `0x06ED` `WULF_LIGHTSWORN_BEAST` — Wulf, Lightsworn Beast
- `0x06EF` `ANCIENT_FAIRY_DRAGON` — Ancient Fairy Dragon
- `0x06F0` `ANCIENT_GEAR` — Ancient Gear
- `0x06F2` `ANCIENT_GEAR_BEAST` — Ancient Gear Beast
- `0x06F3` `ANCIENT_GEAR_CANNON` — Ancient Gear Cannon
- `0x06F5` `ANCIENT_GEAR_COMMANDER` — Ancient Gear Commander
- `0x06F6` `ANCIENT_GEAR_DARK_GOLEM` — Ancient Gear Dark Golem
- `0x06F7` `ANCIENT_GEAR_DRAGON` — Ancient Gear Dragon
- `0x06FA` `ANCIENT_GEAR_ENGINEER` — Ancient Gear Engineer
- `0x06FE` `ANCIENT_GEAR_FRAME` — Ancient Gear Frame
- `0x0700` `ANCIENT_GEAR_GADJILTRON_CHIMERA` — Ancient Gear Gadjiltron Chimera
- `0x0701` `ANCIENT_GEAR_GADJILTRON_DRAGON` — Ancient Gear Gadjiltron Dragon
- `0x0702` `ANCIENT_GEAR_GOLEM` — Ancient Gear Golem
- `0x0703` `ANCIENT_GEAR_GOLEM_ULTIMATE_POUND` — Ancient Gear Golem - Ultimate Pound
- `0x0704` `ANCIENT_GEAR_KNIGHT` — Ancient Gear Knight
- `0x0705` `ANCIENT_GEAR_MEGATON_GOLEM` — Ancient Gear Megaton Golem
- `0x0706` `ANCIENT_GEAR_SOLDIER` — Ancient Gear Soldier
- `0x0707` `ANCIENT_GEAR_STATUE` — Ancient Gear Statue
- `0x0709` `ANCIENT_GEAR_TANKER` — Ancient Gear Tanker
- `0x070C` `ANCIENT_SACRED_WYVERN` — Ancient Sacred Wyvern
- `0x070D` `ARCANA_KNIGHT_JOKER` — Arcana Knight Joker
- `0x070F` `ARMITYLE_THE_CHAOS_PHANTASM` — Armityle the Chaos Phantasm
- `0x0710` `BABYCERASAURUS` — Babycerasaurus
- `0x0711` `BARRIER_STATUE_OF_THE_STORMWINDS` — Barrier Statue of the Stormwinds
- `0x0714` `BLACK_WINGED_DRAGON` — Black-Winged Dragon
- `0x0715` `BEAST_MACHINE_KING_BARBAROS_UR` — Beast Machine King Barbaros Ür
- `0x0718` `CHAOS_ANCIENT_GEAR_GIANT` — Chaos Ancient Gear Giant
- `0x0719` `CORAL_DRAGON` — Coral Dragon
- `0x071A` `CRIMSON_BLADER` — Crimson Blader
- `0x071B` `CRIMSON_DRAGON` — Crimson Dragon
- `0x071D` `CYBER_DRAGON_INFINITY` — Cyber Dragon Infinity
- `0x071E` `CYBER_SLASH_HARPY_LADY` — Cyber Slash Harpie Lady
- `0x071F` `DARK_HORUS` — Dark Horus
- `0x0720` `DARK_MAGICIAN_GIRL_THE_MAGICIANS_APPRENTICE` — Dark Magician Girl the Magician's Apprentice
- `0x0721` `DARKBLAZE_DRAGON` — Darkblaze Dragon
- `0x0722` `BOOT_UP_SOLDIER_DREAD_DYNAMO` — Boot-Up Soldier - Dread Dynamo
- `0x0723` `CASTEL_THE_SKY_BLASTER_MUSKETEER` — Castel, the Skyblaster Musketeer
- `0x0726` `DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_CHAOS` — Dark Magician the Magician of Black Magic
- `0x0728` `DEMISE_KING_OF_ARMAGEDDON` — Demise, King of Armageddon
- `0x072B` `EVOLZAR_DOLKKA` — Evolzar Dolkka
- `0x072F` `FLAME_RULER` — Flame Ruler
- `0x0730` `FORMULA_SYNCHRON` — Formula Synchron
- `0x0733` `GANDORA_X_THE_DRAGON_OF_DESTRUCTION` — Gandora-X the Dragon of Demolition
- `0x0737` `GREAT_POSEIDON_BEETLE` — Great Poseidon Beetle
- `0x0738` `GREEN_BABOON_DEFENDER_OF_THE_FOREST` — Green Baboon, Defender of the Forest
- `0x0739` `GUNGNIR_DRAGON_OF_THE_ICE_BARRIER` — Gungnir, Dragon of the Ice Barrier
- `0x073A` `HERALD_OF_THE_ARC_LIGHT` — Herald of the Arc Light
- `0x073B` `HERALD_OF_ULIMATENESS` — Herald of Ultimateness
- `0x073C` `HONEST` — Honest
- `0x0740` `JUNK_SYNCHRON` — Junk Synchron
- `0x0742` `LEVIAIR_THE_SEA_DRAGON` — Leviair the Sea Dragon
- `0x0743` `LIFE_STREAM_DRAGON` — Life Stream Dragon
- `0x0746` `MAGICAL_MARIONETTE` — Magical Marionette
- `0x0748` `MAGNA_DRAGO` — Magna Drago
- `0x0749` `MIRAGE_DRAGON` — Mirage Dragon
- `0x074A` `MONTAGE_DRAGON` — Montage Dragon
- `0x074D` `MORPHTRONIC_BOARDEN` — Morphtronic Boarden
- `0x074E` `MORPHTRONIC_BOOMBOXEN` — Morphtronic Boomboxen
- `0x074F` `MORPHTRONIC_CAMERAN` — Morphtronic Cameran
- `0x0750` `MORPHTRONIC_CELFON` — Morphtronic Celfon
- `0x0751` `MORPHTRONIC_CLOCKEN` — Morphtronic Clocken
- `0x0754` `MORPHTRONIC_DATATRON` — Morphtronic Datatron
- `0x0755` `MORPHTRONIC_EARFON` — Morphtronic Earfon
- `0x0759` `MORPHTRONIC_LANTRON` — Morphtronic Lantron
- `0x075A` `MORPHTRONIC_MAGNEN` — Morphtronic Magnen
- `0x075B` `MORPHTRONIC_MAGNEN_BAR` — Morphtronic Magnen Bar
- `0x075E` `MORPHTRONIC_RADION` — Morphtronic Radion
- `0x075F` `MORPHTRONIC_REMOTEN` — Morphtronic Remoten
- `0x0762` `MORPHTRONIC_SCANNEN` — Morphtronic Scannen
- `0x0763` `MORPHTRONIC_SCOPEN` — Morphtronic Scopen
- `0x0764` `MORPHTRONIC_SLINGEN` — Morphtronic Slingen
- `0x0766` `MORPHTRONIC_SMARTFON` — Morphtronic Smartfon
- `0x0767` `MORPHTRONIC_STAPLEN` — Morphtronic Staplen
- `0x0768` `MORPHTRONIC_TELEFON` — Morphtronic Telefon
- `0x0769` `MORPHTRONIC_VACUUMEN` — Morphtronic Vacuumen
- `0x076A` `MORPHTRONIC_VIDEON` — Morphtronic Videon
- `0x076B` `NATURIA_BEAST` — Naturia Beast
- `0x076C` `NITRO_WARRIOR` — Nitro Warrior
- `0x076E` `POWER_TOOL_BRAVER_DRAGON` — Power Tool Braver Dragon
- `0x0770` `RAINBOW_DARK_DRAGON` — Rainbow Dark Dragon
- `0x0771` `ROAD_SYNCHRON` — Road Synchron
- `0x0772` `ROAD_WARRIOR` — Road Warrior
- `0x0774` `SILENT_MAGICIAN_LV4` — Silent Magician LV4
- `0x0775` `SILENT_MAGICIAN_LV8` — Silent Magician LV8
- `0x0776` `SIMORGH_BIRD_OF_ANCESTRY` — Simorgh, Bird of Ancestry
- `0x077A` `SPELL_STRIKER` — Spell Striker
- `0x077B` `T_G_HYPER_LIBRARIAN` — T.G. Hyper Librarian
- `0x077C` `TATSUNOKO` — Tatsunoko
- `0x077D` `TIME_THIEF_REDOER` — Time Thief Redoer
- `0x077E` `TRISHULA_DRAGON_OF_THE_ICE_BARRIER` — Trishula, Dragon of the Ice Barrier
- `0x077F` `TUNINGWARE` — Tuningware
- `0x0780` `TURBO_BOOSTER` — Turbo Booster
- `0x0781` `TURBO_CANNON` — Turbo Cannon
- `0x0782` `TURBO_ROCKET` — Turbo Rocket
- `0x0783` `TURBO_SYNCHRON` — Turbo Synchron
- `0x0784` `TYRANNO_INFINITY` — Tyranno Infinity
- `0x0785` `ULTIMATE_ANCIENT_GEAR_GOLEM` — Ultimate Ancient Gear Golem
- `0x0786` `ULTIMATE_TYRANNO` — Ultimate Tyranno
- `0x0789` `WARRIOR_OF_ATLANTIS` — Warrior of Atlantis
- `0x078D` `X_SABER_AIRBELLUM` — X-Saber Airbellum
- `0x078E` `A_CAT_OF_ILL_OMEN` — A Cat of Ill Omen
- `0x078F` `AMAZONESS_AUGUSTA` — Amazoness Augusta
- `0x0790` `AMAZONESS_BABY_TIGER` — Amazoness Baby Tiger
- `0x0791` `AMAZONESS_EMPRESS` — Amazoness Empress
- `0x0792` `AMAZONESS_PET_LIGER` — Amazoness Pet Liger
- `0x0793` `AMAZONESS_PET_LIGER_KING` — Amazoness Pet Liger King
- `0x0794` `AMAZONESS_PRINCESS` — Amazoness Princess
- `0x0795` `AMAZONESS_QUEEN` — Amazoness Queen
- `0x0796` `AMAZONESS_SAGE` — Amazoness Sage
- `0x0797` `AMAZONESS_SCOUTS` — Amazoness Scouts
- `0x0798` `ALECTOR_SOVEREIGN_OF_BIRDS` — Alector, Sovereign of Birds
- `0x07A7` `AMAZONESS_SPIRITUALIST` — Amazoness Spiritualist
- `0x07A8` `AMAZONESS_SPY` — Amazoness Spy
- `0x07A9` `AMAZONESS_TRAINEE` — Amazoness Trainee
- `0x07AA` `AMAZONESS_WAR_CHIEF` — Amazoness War Chief
- `0x07AB` `AN_OWL_OF_LUCK` — An Owl of Luck
- `0x07AC` `ATLANTEAN_ATTACK_SQUAD` — Atlantean Attack Squad
- `0x07AD` `ATLANTEAN_DRAGOONS` — Atlantean Dragoons
- `0x07AE` `ATLANTEAN_HEAVY_INFANTRY` — Atlantean Heavy Infantry
- `0x07AF` `ATLANTEAN_MARKSMAN` — Atlantean Marksman
- `0x07B0` `BEAST_KING_BARBAROS` — Beast King Barbaros
- `0x07B1` `CELESTIAL_KNIGHTLORD_PARSHATH` — Celestial Knightlord Parshath
- `0x07B2` `CHAINSAW_INSECT` — Chainsaw Insect
- `0x07B3` `CHARM_OF_SHABTI` — Charm of Shabti
- `0x07B4` `BAZOO_THE_SOUL_EATER` — Bazoo the Soul-Eater
- `0x07B5` `ASH_BLOSSOM_AND_JOYOUS_SPRING` — Ash Blossom & Joyous Spring
- `0x07BC` `CLEAR_VICE_DRAGON` — Clear Vice Dragon
- `0x07BD` `CYBERNETIC_MAGICIAN` — Cybernetic Magician
- `0x07BE` `DARKLORD_DESIRE` — Darklord Desire
- `0x07BF` `DEEP_SEA_DIVA` — Deep Sea Diva
- `0x07C0` `DIVINER_OF_THE_HERALD` — Diviner of the Herald
- `0x07C1` `ELDER_ENTITY_NORDEN` — Elder Entity Norden
- `0x07C2` `ENRAGED_BATTLE_OX` — Enraged Battle Ox
- `0x07C3` `FOG_KING` — Fog King
- `0x07C4` `GAGAGIGO_THE_RISEN` — Gagagigo the Risen
- `0x07C5` `GOLDEN_HOMUNCULUS` — Golden Homunculus
- `0x07C6` `FUSILIER_DRAGON_THE_DUAL_MODE_BEAST` — Fusilier Dragon, the Dual-Mode Beast
- `0x07C7` `GAMECIAL_THE_SEA_TURTLE_KAIJU` — Gameciel, the Sea Turtle Kaiju
- `0x07C8` `GRAVEKEEPERS_AMBUSHER` — Gravekeeper's Ambusher
- `0x07C9` `GRAVEKEEPERS_CANNONHOLDER` — Gravekeeper's Cannonholder
- `0x07CA` `GRAVEKEEPERS_CHIEF` — Gravekeeper's Chief
- `0x07CB` `GRAVEKEEPERS_COMMANDANT` — Gravekeeper's Commandant
- `0x07CC` `GRAVEKEEPERS_CURSE` — Gravekeeper's Curse
- `0x07CD` `GRAVEKEEPERS_DESCENDANT` — Gravekeeper's Descendant
- `0x07CE` `GRAVEKEEPERS_GUARD` — Gravekeeper's Guard
- `0x07CF` `GRAVEKEEPERS_HEADMAN` — Gravekeeper's Headman
- `0x07D0` `GRAVEKEEPERS_HERATIC` — Gravekeeper's Heretic
- `0x07D2` `GRAVEKEEPERS_NOBLEMAN` — Gravekeeper's Nobleman
- `0x07D3` `GRAVEKEEPERS_ORACLE` — Gravekeeper's Oracle
- `0x07D4` `GRAVEKEEPERS_PRIESTESS` — Gravekeeper's Priestess
- `0x07D5` `GRAVEKEEPERS_RECRUITER` — Gravekeeper's Recruiter
- `0x07D6` `GRAVEKEEPERS_SHAMAN` — Gravekeeper's Shaman
- `0x07D7` `GRAVEKEEPERS_SPEAR_SOLDIER` — Gravekeeper's Spear Soldier
- `0x07D8` `GRAVEKEEPERS_SPIRITUALIST` — Gravekeeper's Spiritualist
- `0x07D9` `GRAVEKEEPERS_SPY` — Gravekeeper's Spy
- `0x07DB` `GRAVEKEEPERS_SUPERNATURALIST` — Gravekeeper's Supernaturalist
- `0x07DD` `GRAVEKEEPERS_VASSAL` — Gravekeeper's Vassal
- `0x07E7` `HELIOS_DUO_MEGISTUS` — Helios Duo Megistus
- `0x07E8` `HELIOS_THE_PRIMORDIAL_SUN` — Helios - The Primordial Sun
- `0x07E9` `HELIOS_TRICE_MEGISTUS` — Helios Trice Megistus
- `0x07EA` `LADY_OF_D` — Lady of D.
- `0x07EB` `LEVEL_EATER` — Level Eater
- `0x07EC` `LIGHTRAY_DAEDALUS` — Lightray Daedalus
- `0x07ED` `LIGHTRAY_GEARFRIED` — Lightray Gearfried
- `0x07EE` `GRAVEKEEPERS_VISIONARY` — Gravekeeper's Visionary
- `0x07EF` `GRAVEKEEPERS_WATCHER` — Gravekeeper's Watcher
- `0x07F2` `MAJESTY_HYPERION` — Majesty Hyperion
- `0x07F3` `MASTER_HYPERION` — Master Hyperion
- `0x07F4` `MASTERFLARE_HYPERION` — Masterflare Hyperion
- `0x07F5` `MEZUKI` — Mezuki
- `0x07F6` `NECROFACE` — Necroface
- `0x07FF` `NUMBER_39_UTOPIA` — Number 39: Utopia
- `0x0800` `OCEAN_DRAGON_LORD_NEO_DAEDALUS` — Ocean Dragon Lord - Neo-Daedalus
- `0x0801` `POSEIDRA_THE_ATLANTEAN_DRAGON` — Poseidra, the Atlantean Dragon
- `0x0802` `PROTECTOR_OF_THE_AGENTS_MOON` — Protector of The Agents - Moon
- `0x0803` `MAXX_C` — Maxx C
- `0x080D` `SILENT_SWORDSMAN` — Silent Swordsman
- `0x080E` `SILENT_SWORDSMAN_LV3` — Silent Swordsman LV3
- `0x080F` `SILENT_SWORDSMAN_LV5` — Silent Swordsman LV5
- `0x0810` `SILENT_SWORDSMAN_LV7` — Silent Swordsman LV7
- `0x0811` `SILENT_SWORDSMAN_ZERO` — Silent Swordsman Zero
- `0x0812` `SOUL_ABSORBING_BONE_TOWER` — Soul-Absorbing Bone Tower
- `0x0813` `SPINED_GILLMAN` — Spined Gillman
- `0x0814` `SUBSTITOAD` — Substitoad
- `0x0815` `THE_AGENT_OF_DESTRUCTION_VENUS` — The Agent of Destruction - Venus
- `0x0816` `THE_AGENT_OF_ENTROPY_URANUS` — The Agent of Entropy - Uranus
- `0x0817` `THE_AGENT_OF_LIFE_NEPTUNE` — The Agent of Life - Neptune
- `0x0818` `THE_AGENT_OF_MIRACLES_JUPITER` — The Agent of Miracles - Jupiter
- `0x081C` `THE_CALCULATOR` — The Calculator
- `0x081D` `THE_EXECUTOR_OF_THE_UNDERWORLD_PLUTO` — The Executor of the Underworld - Pluto
- `0x081E` `THUNDER_END_DRAGON` — Thunder End Dragon
- `0x081F` `TOADALLY_AWESOME` — Toadally Awesome
- `0x0820` `TREEBORN_FROG` — Treeborn Frog
- `0x0821` `TROOP_DRAGON` — Troop Dragon
- `0x0822` `TUALATIN` — Tualatin
- `0x0823` `VICTORIA` — Victoria
- `0x0824` `WARM_WORM` — Warm Worm
- `0x0825` `WHITE_HORNED_DRAGON` — White-Horned Dragon
- `0x0826` `ZERADIAS_HERALD_OF_HEAVEN` — Zeradias, Herald of Heaven
- `0x0827` `THE_AGENT_OF_MYSTERU_EARTH` — The Agent of Mystery - Earth

### Spell (327)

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
- `0x033E` `ANCIENT_RULES` — Ancient Rules
- `0x0340` `SEAL_OF_ORICHALCOS` — Seal of Orichalcos
- `0x0342` `RIRYOKU` — Riryoku
- `0x0344` `SAGES_STONE` — Sage's Stone
- `0x0346` `DARK_MAGIC_CURTAIN` — Dark Magic Curtain
- `0x034B` `GUARDIAN_TREASURE` — Guardian Treasure
- `0x0351` `GOBLIN_THIEF` — Goblin Thief
- `0x0354` `BLOCK_ATTACK` — Block Attack
- `0x0355` `DELINQUENT_DUO` — Delinquent Duo
- `0x0357` `METEOR_OF_DESTRUCTION` — Meteor of Destruction
- `0x0358` `TOLL` — Toll
- `0x0359` `RAIN_OF_MERCY` — Rain of Mercy
- `0x035C` `UPSTART_GOBLIN` — Upstart Goblin
- `0x035E` `RELOAD` — Reload
- `0x036C` `THOUSAND_ENERGY` — Thousand Energy
- `0x036D` `THE_DARK_DOOR` — The Dark Door
- `0x0373` `THE_FORCEFUL_SENTRY` — The Forceful Sentry
- `0x037B` `LIMITER_REMOVAL` — Limiter Removal
- `0x0388` `CARD_DESTRUCTION` — Card Destruction
- `0x0389` `DARK_ROOM_OF_NIGHTMARE` — Dark Room Of Nightmare
- `0x038B` `GRACEFUL_CHARITY` — Graceful Charity
- `0x038D` `TRIANGLE_POWER` — Triangle Power
- `0x038E` `TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE` — Twin Swords of Flashing Light - Tryce
- `0x038F` `THOUSAND_KNIVES` — Thousand Knives
- `0x0390` `SOUL_TAKER` — Soul Taker
- `0x039A` `NEGATIVE_ENERGY` — Negative Energy
- `0x039D` `PRECIOUS_CARDS_FROM_BEYOND` — Precious Cards From Beyond
- `0x039F` `FINAL_COUNTDOWN` — Final Countdown
- `0x03A2` `BURNING_LAND` — Burning Land
- `0x03AB` `GRACEFUL_DICE` — Graceful Dice
- `0x03AD` `CHAOS_GREED` — Chaos Greed
- `0x03AE` `BOOK_OF_MOON` — Book of Moon
- `0x03B3` `RAREGOLD_ARMOR` — Raregold Armor
- `0x03B5` `THUNDER_CRASH` — Thunder Crash
- `0x03BE` `LEVEL_LIMIT_AREA_B` — Level Limit Area B
- `0x03C3` `CONFISCATION` — Confiscation
- `0x03C7` `DARK_SNAKE_SYNDROME` — Dark Snake Syndrome
- `0x03C9` `GRAVEKEEPERS_SERVANT` — Gravekeeper's Servant
- `0x03CB` `KNIGHTS_TITLE` — Knight's Title
- `0x03CD` `KISHIDO_SPIRIT` — Kishido Spirit
- `0x03D1` `CREATURE_SWAP` — Creature Swap
- `0x03D8` `THE_FLUTE_OF_SUMMONING_DRAGON` — The Flute of Summoning Dragon
- `0x03DA` `VENGEFUL_BOG_SPIRIT` — Vengeful Bog Spirit
- `0x03E0` `KAISER_COLOSSEUM` — Kaiser Colosseum
- `0x03E1` `NIGHTMARE_WHEEL` — Nightmare Wheel
- `0x03E5` `ECTOPLASMER` — Ectoplasmer
- `0x03E8` `BIG_BANG_SHOT` — Big Bang Shot
- `0x03E9` `POLYMERIZATION` — Polymerization
- `0x03FC` `SPELL_ECONOMICS` — Spell Economics
- `0x03FE` `THE_SANCTUARY_IN_THE_SKY` — The Sanctuary in the Sky
- `0x0405` `BOOK_OF_LIFE` — Book of Life
- `0x0406` `BOOK_OF_TAIYOU` — Book of Taiyou
- `0x0407` `DE_FUSION` — De-Fusion
- `0x0408` `DIFFUSION_WAVE_MOTION` — Diffusion Wave-Motion
- `0x0409` `AUTONOMOUS_ACTION_UNIT` — Autonomous Action Unit
- `0x040B` `A_LEGENDARY_OCEAN` — A Legendary Ocean
- `0x040D` `DEDICATION_THROUGH_LIGHT_AND_DARKNESS` — Dedication through Light and Darkness
- `0x0419` `MIRACLE_FUSION` — Miracle Fusion
- `0x0431` `FUSION_RECOVERY` — Fusion Recovery
- `0x0432` `SKYSCRAPER` — Skyscraper
- `0x0433` `H_HEATED_HEART` — H - Heated Heart
- `0x0434` `E_EMERGENCY_CALL` — E - Emergency Call
- `0x0435` `R_RIGHTEOUS_JUSTICE` — R - Righteous Justice
- `0x0436` `O_OVERSOUL` — O - Oversoul
- `0x0437` `FUTURE_FUSION` — Future Fusion
- `0x043F` `CYBERNETIC_FUSION_SUPPORT` — Cybernetic Fusion Support
- `0x0440` `OVERLOAD_FUSION` — Overload Fusion
- `0x0441` `POWER_BOND` — Power Bond
- `0x0442` `FUSION_SAGE` — Fusion Sage
- `0x0456` `VALHALLA_HALL_OF_THE_FALLEN` — Valhalla, Hall of the Fallen
- `0x0458` `DIVINE_SANCTUARY` — Divine Sanctuary
- `0x0459` `COURT_OF_JUSTICE` — Court of Justice
- `0x045B` `PREMATURE_BURIAL` — Premature Burial
- `0x0463` `TRIBUTE_DOLL` — Tribute Doll
- `0x0464` `TRADE_IN` — Trade-In
- `0x046B` `A_HERO_LIVES` — A Hero Lives
- `0x046C` `A_WINGBEAT_OF_GIANT_DRAGON` — A Wingbeat of Giant Dragon
- `0x046D` `ALLURE_OF_DARKNESS` — Allure of Darkness
- `0x0476` `BACKUP_SQUAD` — Backup Squad
- `0x0481` `BERSERKER_SOUL` — Berserker Soul
- `0x0485` `BUBBLE_BLASTER` — Bubble Blaster
- `0x0486` `BURDEN_OF_THE_MIGHTY` — Burden of the Mighty
- `0x0487` `CALL_OF_THE_MUMMY` — Call of the Mummy
- `0x0489` `CELESTIAL_SWORD_EATOS` — Celestial Sword - Eatos
- `0x048A` `CHAOS_FORM` — Chaos Form
- `0x048B` `CHICKEN_GAME` — Chicken Game
- `0x048F` `CLOCK_TOWER_PRISON` — Clock Tower Prison
- `0x0490` `COLD_WAVE` — Cold Wave
- `0x0491` `CONTINUOUS_DESTRUCTION_PUNCH` — Continuous Destruction Punch
- `0x0496` `CYBERNETIC_ZONE` — Cybernetic Zone
- `0x049A` `D_BURST` — D - Burst
- `0x049B` `D_FORCE` — D - Force
- `0x04A1` `DARK_CITY_AT_MIDNIGHT` — Dark City at Midnight
- `0x04A6` `DESTINY_DRAW` — Destiny Draw
- `0x04C6` `DIFFERENT_DIMENSION_CAPSULE` — Different Dimension Capsule
- `0x04C8` `DIMENSION_FUSION` — Dimension Fusion
- `0x04CB` `DOUBLE_SPELL` — Double Spell
- `0x04CE` `DOCTOR_D` — Doctor D
- `0x04D3` `EMERGENCY_PROVISIONS` — Emergency Provisions
- `0x04D7` `FIRES_OF_DOOMSDAY` — Fires of Doomsday
- `0x04D9` `DRAIN_TIME` — Drain Time
- `0x04DA` `FIELDS_SANCTUARY` — Fields Sanctuary
- `0x04DB` `FUSION_DESTINY` — Fusion Destiny
- `0x04DC` `FUSION_GATE` — Fusion Gate
- `0x04E3` `GROUND_COLLAPSE` — Ground Collapse
- `0x04E5` `HARPIE_LADY_PHOENIX_FORMATION` — Harpie Lady Phoenix Formation
- `0x04E6` `HERO_FLASH` — Hero Flash!!
- `0x04E7` `INSECT_IMITATION` — Insect Imitation
- `0x04E8` `INSTANT_FUSION` — Instant Fusion
- `0x04F6` `LEGEND_OF_HEART` — Legend of Heart
- `0x0500` `MAGICAL_DIMENSION` — Magical Dimension
- `0x0504` `MAGICAL_STONE_EXCAVATION` — Magical Stone Excavation
- `0x0508` `MASK_OF_DISPEL` — Mask of Dispel
- `0x050A` `MASK_OF_THE_ACCURSED` — Mask of the Accursed
- `0x050B` `MAUSOLEUM_OF_THE_EMPEROR` — Mausoleum of the Emperor
- `0x050D` `METAMORPHOSIS` — Metamorphosis
- `0x050F` `MIRAGE_OF_NIGHTMARE` — Mirage of Nightmare
- `0x0512` `MONSTER_GATE` — Monster Gate
- `0x0513` `MONSTER_RECOVERY` — Monster Recovery
- `0x0514` `MORALE_BOOST` — Morale Boost
- `0x0516` `MYSTIK_WOK` — Mystik Wok
- `0x0517` `NECROVALLEY` — Necrovalley
- `0x051F` `OVER_DESTINY` — Over Destiny
- `0x0520` `PAINFUL_CHOICE` — Painful Choice
- `0x0521` `PANDEMONIUM` — Pandemonium
- `0x0522` `PARALLEL_WORLD_FUSION` — Parallel World Fusion
- `0x0523` `PHOTON_GENERATOR_UNIT` — Photon Generator Unit
- `0x0524` `POISON_OF_THE_OLD_MAN` — Poison of the Old Man
- `0x0529` `REAPER_SCYTHE_DREADSCYTHE` — Reaper Scythe - Dreadscythe
- `0x052D` `RED_EYES_TRANSMIGRATION` — Red-Eyes Transmigration
- `0x0534` `SCAPEGOAT` — Scapegoat
- `0x0535` `SECOND_COIN_TOSS` — Second Coin Toss
- `0x0536` `SECRET_VILLAGE_OF_THE_SPELLCASTERS` — Secret Village of the Spellcasters
- `0x0537` `SHARE_THE_PAIN` — Share the Pain
- `0x053C` `SPARK_BLASTER` — Spark Blaster
- `0x053D` `SKYSCRAPER_2_HERO_CITY` — Skyscraper 2 - Hero City
- `0x053E` `SPELL_ABSORPTION` — Spell Absorption
- `0x0542` `STRAY_LAMBS` — Stray Lambs
- `0x0546` `SUPER_POLYMERIZATION` — Super Polymerization
- `0x0547` `TERRAFORMING` — Terraforming
- `0x0548` `THE_A_FORCES` — The A. Forces
- `0x054B` `THE_CLAW_OF_HERMOS` — The Claw of Hermos
- `0x054E` `THE_EYE_OF_TIMAEUS` — The Eye of Timaeus
- `0x054F` `THE_FANG_OF_CRITIAS` — The Fang of Critias
- `0x0550` `THE_LAW_OF_THE_NORMAL` — The Law of the Normal
- `0x0552` `THE_SHALLOW_GRAVE` — The Shallow Grave
- `0x055A` `TOON_WORLD` — Toon World
- `0x0561` `VISION_FUSION` — Vision Fusion
- `0x056B` `VISION_RELEASE` — Vision Release
- `0x056D` `WHITE_DRAGON_RITUAL` — White Dragon Ritual
- `0x056E` `WILD_NATURES_RELEASE` — Wild Nature's Release
- `0x0572` `ALLURING_MIRROR_SPLIT` — Alluring Mirror Split
- `0x0576` `AROMA_BLEND` — Aroma Blend
- `0x0577` `AROMA_GARDEN` — Aroma Garden
- `0x0578` `AROMA_GARDENING` — Aroma Gardening
- `0x0586` `ATTACK_PHEROMONES` — Attack Pheromones
- `0x058E` `BOND_BETWEEN_TEACHER_AND_STUDENT` — Bond Between Teacher and Student
- `0x0593` `CUP_OF_ACE` — Cup of Ace
- `0x0596` `DARK_BURNING_ATTACK` — Dark Burning Attack
- `0x0597` `DARK_BURNING_MAGIC` — Dark Burning Magic
- `0x0598` `DARK_CALLING` — Dark Calling
- `0x0599` `DARK_CONTACT` — Dark Contact
- `0x059A` `DARK_FUSION` — Dark Fusion
- `0x059B` `DARK_MAGIC_ATTACK` — Dark Magic Attack
- `0x059C` `DARK_MAGIC_INHERITANCE` — Dark Magic Inheritance
- `0x059D` `DARK_MAGIC_VEIL` — Dark Magic Veil
- `0x059E` `DARK_MAGICAL_CIRCLE` — Dark Magical Circle
- `0x05A7` `DRAGON_RAVINE` — Dragon Ravine
- `0x05A8` `DRAGON_SHRINE` — Dragon Shrine
- `0x05B0` `EL_SHADDOLL_FUSION` — El Shaddoll Fusion
- `0x05B7` `EVIL_ASSAULT` — Evil Assault
- `0x05CC` `EVIL_MIND` — Evil Mind
- `0x05CD` `FUSION_DEPLOYMENT` — Fusion Deployment
- `0x05DA` `HARPIES_FEATHER_REST` — Harpie's Feather Rest
- `0x05DC` `HARPIES_HUNTING_GROUND` — Harpies' Hunting Ground
- `0x05E4` `HYSTERIC_SIGN` — Hysteric Sign
- `0x05E5` `ILLUSION_MAGIC` — Illusion Magic
- `0x05EB` `LEV_SHADDOLL_FUSION` — Lev Shaddoll Fusion
- `0x05F8` `MOLTING_ESCAPE` — Molting Escape
- `0x05F9` `MYSTIC_MINE` — Mystic Mine
- `0x05FC` `NEPHE_SHADDOLL_FUSION` — Nephe Shaddoll Fusion
- `0x05FD` `NEUTRON_BLAST` — Neutron Blast
- `0x0607` `REPTILANNE_RAGE` — Reptilianne Rage
- `0x060F` `REPTILIANNE_POISON` — Reptilianne Poison
- `0x0612` `REPTILIANNE_SPAWN` — Reptilianne Spawn
- `0x0615` `RETURN_OF_THE_DRAGON_LORDS` — Return of the Dragon Lords
- `0x0617` `SECRETS_OF_DARK_MAGIC` — Secrets of Dark Magic
- `0x061D` `SHADDOLL_FUSION` — Shaddoll Fusion
- `0x0622` `SILVERS_CRY` — Silver's Cry
- `0x0624` `SNAKE_RAIN` — Snake Rain
- `0x0626` `SOUL_SERVANT` — Soul Servant
- `0x0628` `SUPREME_KINGS_CASTLE` — Supreme King's Castle
- `0x0629` `THAT_GRASS_LOOKS_GREENER` — That Grass Looks Greener
- `0x062B` `THE_GAZE_OF_TIMAEUS` — The Gaze of Timaeus
- `0x062C` `THE_MELODY_OF_AWAKENING_DRAGON` — The Melody of Awakening Dragon
- `0x0633` `TRIANGLE_ECSTASY_SPARK` — Triangle Ecstasy Spark
- `0x0634` `ULTRA_POLYMERIZATION` — Ultra Polymerization
- `0x063B` `VENOM_SHOT` — Venom Shot
- `0x063D` `VENOM_SWAMP` — Venom Swamp
- `0x063E` `VIPERS_REBIRTH` — Viper's Rebirth
- `0x0641` `ACE_OF_SWORD` — Ace of Sword
- `0x0655` `ARCANA_READING` — Arcana Reading
- `0x0656` `ARCANA_SPREAD` — Arcana Spread
- `0x065A` `CHARGE_OF_THE_LIGHT_BRIGADE` — Charge of the Light Brigade
- `0x0660` `COCOON_PARTY` — Cocoon Party
- `0x0661` `COCOON_REBIRTH` — Cocoon Rebirth
- `0x0662` `COLOSSEUM_CAGE_OF_THE_GLADIATOR_BEASTS` — Colosseum - Cage of the Gladiator Beasts
- `0x0663` `CONTACT` — Contact
- `0x0664` `CONTACT_GATE` — Contact Gate
- `0x0665` `CONVERT_CONTACT` — Convert Contact
- `0x0678` `EN_ENGAGE_NEO_SPACE` — EN - Engage Neo Space
- `0x0679` `EN_SHUFFLE` — EN Shuffle
- `0x067A` `EN_WAVE` — EN Wave
- `0x067E` `FLAVIAN_COLOSSEUM_OF_THE_GLADIATOR_BEASTS` — Flavian - Colosseum of the Gladiator Beasts
- `0x0681` `GENERATION_NEXT` — Generation Next
- `0x0687` `GLADIATOR_BEAST_BATTLE_HALBERD` — Gladiator Beast's Battle Halberd
- `0x06A6` `GLADIATOR_BEASTS_BATTLE_ARCHFIEND_SHIELD` — Gladiator Beast's Battle Archfiend Shield
- `0x06A7` `GLADIATOR_BEASTS_BATTLE_GLADIUS` — Gladiator Beast's Battle Gladius
- `0x06A8` `GLADIATOR_BEASTS_BATTLE_MANICA` — Gladiator Beast's Battle Manica
- `0x06AD` `INSTANT_CONTACT` — Instant Contact
- `0x06AE` `INSTANT_NEO_SPACE` — Instant Neo Space
- `0x06B4` `LIGHT_BARRIER` — Light Barrier
- `0x06B5` `LIGHT_FORCE` — Light Force
- `0x06BC` `LIGHTSWORN_SABRE` — Lightsworn Sabre
- `0x06BD` `LIGHTSWORN_SANCTUARY` — Lightsworn Sanctuary
- `0x06C2` `MARCH_OF_THE_DARK_BRIGADE` — March of the Dark Brigade
- `0x06C7` `MIRACLE_CONTACT` — Miracle Contact
- `0x06C9` `NEO_SPACE` — Neo Space
- `0x06D3` `NEX` — NEX
- `0x06D5` `PENTACLE_OF_ACE` — Pentacle of Ace
- `0x06D8` `REALM_OF_LIGHT` — Realm of Light
- `0x06E0` `SOLAR_RECHARGE` — Solar Recharge
- `0x06E1` `SUIT_OF_SWORD_X` — Suit of Sword X
- `0x06EA` `TWLIGHT_TWIN_DRAGONS` — Twilight Twin Dragons
- `0x06F1` `ANCIENT_GEAR_ADVANCE` — Ancient Gear Advance
- `0x06F4` `ANCIENT_GEAR_CASTLE` — Ancient Gear Castle
- `0x06F8` `ANCIENT_GEAR_DRILL` — Ancient Gear Drill
- `0x06FB` `ANCIENT_GEAR_EXPLOSIVE` — Ancient Gear Explosive
- `0x06FC` `ANCIENT_GEAR_FACTORY` — Ancient Gear Factory
- `0x06FD` `ANCIENT_GEAR_FIST` — Ancient Gear Fist
- `0x06FF` `ANCIENT_GEAR_FUSION` — Ancient Gear Fusion
- `0x0708` `ANCIENT_GEAR_TANK` — Ancient Gear Tank
- `0x070A` `ANCIENT_GEAR_WORKSHOP` — Ancient Gear Workshop
- `0x070B` `ANCIENT_LEAF` — Ancient Leaf
- `0x070E` `ARCANE_BARRIER` — Arcane Barrier
- `0x0713` `BIG_EVOLUTION_PILL` — Big Evolution Pill
- `0x0716` `CHAIN_STRIKE` — Chain Strike
- `0x0717` `CHAIN_SUMMONING` — Chain Summoning
- `0x0725` `DARK_MAGICIAN_CIRCLE` — Dark Magical Circle
- `0x0727` `DE_SYNCHRO` — De-Synchro
- `0x0729` `DOUBLE_TOOL_C_AND_D` — Double Tool C&D
- `0x072A` `END_OF_THE_WORLD` — End of the World
- `0x072D` `FACTORY_OF_ONE_HUNDRED_MACHINES` — Factory of 100 Machines
- `0x072E` `FIELD_BARRIER` — Field Barrier
- `0x0732` `GADGET_BOX` — Gadget Box
- `0x0734` `GEARTOWN` — Geartown
- `0x0735` `GLADIATOR_PROVING_GROUND` — Gladiator Proving Ground
- `0x0736` `GRAND_CONVERGENCE` — Grand Convergence
- `0x073D` `DRAGONS_MIRROR` — Dragon's Mirror
- `0x0741` `LEVEL_TUNING` — Level Tuning
- `0x074B` `MORPHTRONIC_ACCELERATOR` — Morphtronic Accelerator
- `0x0752` `MORPHTRONIC_CONVERTER` — Morphtronic Converter
- `0x0753` `MORPHTRONIC_CORD` — Morphtronic Cord
- `0x0756` `MORPHTRONIC_ENGINE` — Morphtronic Engine
- `0x075C` `MORPHTRONIC_MAP` — Morphtronic Map
- `0x0760` `MORPHTRONIC_REPAIR_UNIT` — Morphtronic Repair Unit
- `0x0761` `MORPHTRONIC_RUSTY_ENGINE` — Morphtronic Rusty Engine
- `0x076D` `POWER_FILTER` — Power Filter
- `0x076F` `PSEUDO_SPACE` — Pseudo Space
- `0x0777` `SPELL_CHRONICLE` — Spell Chronicle
- `0x0778` `SPELL_GEAR` — Spell Gear
- `0x0779` `OVERFLOWING_TREASURE` — Overflowing Treasure
- `0x0787` `UNSTABLE_EVOLUTION` — Unstable Evolution
- `0x078A` `WATERHAZARD` — Water Hazard
- `0x078B` `WEAPON_CHANGE` — Weapon Change
- `0x078C` `WETLANDS` — Wetlands
- `0x0799` `AMAZONESS_CALL` — Amazoness Call
- `0x079A` `AMAZONESS_FIGHTING_SPIRIT` — Amazoness Fighting Spirit
- `0x079B` `AMAZONESS_HEIRLOOM` — Amazoness Heirloom
- `0x079C` `AMAZONESS_SECRET_ARTS` — Amazoness Secret Arts
- `0x07A2` `AMAZONESS_SPELLCASTER` — Amazoness Spellcaster
- `0x07A3` `AMAZONESS_VILLAGE` — Amazoness Village
- `0x07A4` `ANTE` — Ante
- `0x07A5` `AQUA_JET` — Aqua Jet
- `0x07B6` `DOUBLE_CYCLONE` — Double Cyclone
- `0x07B7` `FORBIDDEN_CHALICE` — Forbidden Chalice
- `0x07B8` `FORBIDDEN_DRESS` — Forbidden Dress
- `0x07B9` `FORBIDDEN_LANCE` — Forbidden Lance
- `0x07D1` `GRAVEKEEPERS_INSCRIPTION` — Gravekeeper's Inscription
- `0x07DA` `GRAVEKEEPERS_STELE` — Gravekeeper's Stele
- `0x07E1` `HIDDEN_TEMPLES_OF_NECROVALLEY` — Hidden Temples of Necrovalley
- `0x07E2` `INFECTED_MAIL` — Infected Mail
- `0x07E3` `INFERNO_FIRE_BLAST` — Inferno Fire Blast
- `0x07E4` `INFERNO_TEMPEST` — Inferno Tempest
- `0x07E5` `LEMURIA_THE_FORGOTTEN_CITY` — Lemuria, the Forgotten City
- `0x07E6` `LIGHTNING_STORM` — Lightning Storm
- `0x07F0` `MAGICIANS_LEFT_HAND` — Magician's Left Hand
- `0x07F1` `MAGICIANS_RIGHT_HAND` — Magician's Right Hand
- `0x07F7` `MORAY_OF_GREED` — Moray of Greed
- `0x07F8` `NECROVALLEY_THRONE` — Necrovalley Throne
- `0x07F9` `OIL` — Oil
- `0x07FA` `ONE_DAY_OF_PEACE` — One Day of Peace
- `0x07FB` `POT_OF_AVARICE` — Pot of Avarice
- `0x07FC` `POT_OF_EXTRAVAGANCE` — Pot of Extravagance
- `0x07FD` `REASONING` — Reasoning
- `0x0804` `OBLITERATE_BLAZE` — Obliterate!!! Blaze
- `0x0808` `ROYAL_TRIBUTE` — Royal Tribute
- `0x0809` `SALVAGE` — Salvage
- `0x080A` `SHARD_OF_GREED` — Shard of Greed
- `0x080B` `SHINING_SARCOPHAGUS` — Shining Sarcophagus
- `0x080C` `SURFACE` — Surface
- `0x0819` `SUMMONERS_ART` — Summoner's Art
- `0x081A` `THE_SACRED_WATERS_IN_THE_SKY` — The Sacred Waters in the Sky
- `0x081B` `TWISTER` — Twister

### Trap (161)

- `0x0322` `DECK_DESTRUCTION_VIRUS` — Deck Destruction Virus
- `0x0330` `ULTIMATE_OFFERING` — Ultimate Offering
- `0x033A` `MASK_OF_RESTRICT` — Mask of Restrict
- `0x033B` `FAIRY_BOX` — Fairy Box
- `0x033F` `MAGIC_JAMMER` — Magic Jammer
- `0x034A` `SKILL_DRAIN` — Skill Drain
- `0x034C` `JAR_OF_GREED` — Jar of Greed
- `0x034E` `OJAMA_TRIO` — Ojama Trio
- `0x0353` `MAGIC_CYLINDER` — Magic Cylinder
- `0x0356` `DRAINING_SHIELD` — Draining Shield
- `0x035D` `NEGATE_ATTACK` — Negate Attack
- `0x0360` `SECRET_BARREL` — Secret Barrel
- `0x0361` `ROBBIN_GOBLIN` — Robbin' Goblin
- `0x0362` `ROBBIN_ZOMBIE` — Robbin' Zombie
- `0x0363` `CALL_OF_THE_HAUNTED` — Call of the Haunted
- `0x036B` `TIME_SEAL` — Time Seal
- `0x036F` `SELF_DESTRUCT_BUTTON` — Self-Destruct Button
- `0x0370` `SKULL_INVITATION` — Skull Invitation
- `0x037C` `JUST_DESERTS` — Just Deserts
- `0x037E` `GRAVITY_BIND` — Gravity Bind
- `0x037F` `GIFT_OF_THE_MYSTICAL_ELF` — Gift Of The Mystical Elf
- `0x0380` `RECKLESS_GREED` — Reckless Greed
- `0x0385` `BLASTING_THE_RUINS` — Blasting The Ruins
- `0x0386` `CURSE_OF_DARKNESS` — Curse Of Darkness
- `0x0387` `COFFIN_SELLER` — Coffin Seller
- `0x0391` `SOLAR_RAY` — Solar Ray
- `0x0392` `SOLEMN_WISHES` — Solemn Wishes
- `0x0396` `IMPERIAL_ORDER` — Imperial Order
- `0x0398` `ROYAL_DECREE` — Royal Decree
- `0x03A6` `DROP_OFF` — Drop Off
- `0x03B7` `SEVEN_TOOLS_OF_THE_BANDIT` — Seven Tools of the Bandit
- `0x03B8` `RIVALRY_OF_WARLORDS` — Rivalry of Warlords
- `0x03B9` `RING_OF_DESTRUCTION` — Ring of Destruction
- `0x03C1` `BLAST_HELD_BY_A_TRIBUTE` — Blast Held by a Tribute
- `0x03C8` `JAR_ROBBER` — Jar Robber
- `0x03D5` `BOTTOMLESS_SHIFTING_SAND` — Bottomless Shifting Sand
- `0x03DB` `WALL_OF_REVEALING_LIGHT` — Wall of Revealing Light
- `0x03DC` `WORLD_SUPPRESSION` — World Suppression
- `0x03E2` `MIRROR_WALL` — Mirror Wall
- `0x03E4` `DUST_TORNADO` — Dust Tornado
- `0x03FF` `MIRROR_FORCE` — Mirror Force
- `0x0400` `LEVEL_LIMIT_AREA_A` — Level Limit - Area A
- `0x0457` `ANGELS_TEAR` — Angel's Tear
- `0x046A` `A_HERO_EMERGES` — A Hero Emerges
- `0x0470` `ANTI_SPELL_FRAGRANCE` — Anti-Spell Fragrance
- `0x0471` `APPROPRIATE` — Appropriate
- `0x0473` `APPARATION` — Apparition
- `0x0474` `ATTACK_GUIDANCE_ARMOR` — Attack Guidance Armor
- `0x0475` `ATTACK_REFLECTOR_UNIT` — Attack Reflector Unit
- `0x047C` `ATTACK_AND_RECEIVE` — Attack and Receive
- `0x047D` `BACKFIRE` — Backfire
- `0x0484` `BREAK_THE_DESTINY` — Break the Destiny
- `0x0497` `D_TACTICS` — D - Tactics
- `0x0498` `D_TIME` — D - Time
- `0x0499` `DAMAGE_POLARIZER` — Damage Polarizer
- `0x04A4` `DES_COUNTERBLOW` — Des Counterblow
- `0x04CC` `DRAGON_S_RAGE` — Dragon's Rage
- `0x04D0` `DOPPELGANGER` — Doppelganger
- `0x04D5` `FATAL_ABACUS` — Fatal Abacus
- `0x04D8` `FORCED_REQUISITION` — Forced Requisition
- `0x04DE` `GIFT_CARD` — Gift Card
- `0x04F5` `LAST_TURN` — Last Turn
- `0x0501` `MAGICAL_HATS` — Magical Hats
- `0x050E` `METEORAIN` — Meteorain
- `0x0518` `NEEDLE_WALL` — Needle Wall
- `0x051C` `NUMINOUS_HEALER` — Numinous Healer
- `0x0527` `RAIGEKI_BREAK` — Raigeki Break
- `0x0528` `PROPHECY` — Prophecy
- `0x052F` `RELAY_SOUL` — Relay Soul
- `0x0530` `REVERSE_OF_REVERSE` — Reverse of Reverse
- `0x0532` `ROPE_OF_LIFE` — Rope of Life
- `0x0538` `SIXTH_SENSE` — Sixth Sense
- `0x053B` `SOLEMN_JUDGMENT` — Solemn Judgment
- `0x0540` `STATUE_OF_THE_WICKED` — Statue of the Wicked
- `0x0541` `STAUNCH_DEFENDER` — Staunch Defender
- `0x0543` `STRONGHOLD_THE_MOVING_FORTRESS` — Stronghold the Moving Fortress
- `0x0559` `TORNADO_WALL` — Tornado Wall
- `0x055C` `TRAP_DUSTSHOOT` — Trap Dustshoot
- `0x055E` `TYRANT_WING` — Tyrant Wing
- `0x0573` `AMBUSH_FANGS` — Ambush Fangs
- `0x0589` `BLESSED_WINDS` — Blessed Winds
- `0x0591` `CHAIN_MATERIAL` — Chain Material
- `0x0595` `DAMAGE_REPTILE` — Damage = Reptile
- `0x05A2` `DARK_RENEWAL` — Dark Renewal
- `0x05A4` `DARK_SUPREMACY` — Dark Supremacy
- `0x05A5` `DESTINED_RIVALS` — Destined Rivals
- `0x05A6` `DRIED_WINDS` — Dried Winds
- `0x05B6` `ETERNAL_SOUL` — Eternal Soul
- `0x05D6` `HARPIE_LADY_ELEGANCE` — Harpie Lady Elegance
- `0x05DB` `HARPIES_FEATHER_STORM` — Harpie's Feather Storm
- `0x05E2` `HUMID_WINDS` — Humid Winds
- `0x05E3` `HYSTERIC_PARTY` — Hysteric Party
- `0x05EF` `MAGICIAN_NAVIGATION` — Magician Navigation
- `0x05F1` `MAGICIANS_COMBINATION` — Magicians' Combination
- `0x05F6` `METAVERSE` — Metaverse
- `0x05FE` `OFFERING_TO_THE_SNAKE_DEITY` — Offering to the Snake Deity
- `0x0604` `RED_REBOOT` — Red Reboot
- `0x0616` `RISE_OF_THE_SNAKE_DEITY` — Rise of the Snake Deity
- `0x0618` `SERPENT_SUPPRESSION` — Serpent Suppression
- `0x061A` `SHADDOLL_CORE` — Shaddoll Core
- `0x0620` `SHADDOLL_SCHISM` — Shaddoll Schism
- `0x0623` `SNAKE_DEITYS_COMMAND` — Snake Deity's Command
- `0x0625` `SNAKE_WHISTLE` — Snake Whistle
- `0x0632` `TRAP_TRICK` — Trap Trick
- `0x0638` `VENOM_BURN` — Venom Burn
- `0x0642` `ACE_OF_WAND` — Ace of Wand
- `0x0643` `ARCANA_CALL` — Arcana Call
- `0x067C` `FAVOURITE_CONTACT` — Favorite Contact
- `0x06A5` `GLADIATOR_BEAST_WAR_CHARIOT` — Gladiator Beast War Chariot
- `0x06A9` `GLADIATOR_BEASTS_MEDUSA_SHIELD` — Gladiator Beast's Medusa Shield
- `0x06AA` `GLADIATOR_BEASTS_VALOR` — Gladiator Beast's Valor
- `0x06AB` `GLADIATOR_NAUMACHIA` — Gladiator Naumachia
- `0x06AC` `GLORIOUS_ILLUSION` — Glorious Illusion
- `0x06B6` `LIGHT_OF_DESTRUCTION` — Light of Destruction
- `0x06B7` `LIGHT_SPIRAL` — Light Spiral
- `0x06B8` `LIGHTSWORN_AEGIS` — Lightsworn Aegis
- `0x06B9` `LIGHTSWORN_BARRIER` — Lightsworn Barrier
- `0x06BB` `LIGHTSWORN_JUDGEMENT` — Lightsworn Judgment
- `0x06D4` `NEXT` — NEXT
- `0x06DB` `REVERSAL_OF_FATE` — Reversal of Fate
- `0x06E5` `THUMBS_DOWN` — Thumbs Down
- `0x06E6` `TOUR_OF_DOOM` — Tour of Doom
- `0x06E7` `TROJAN_GLADIATOR_BEAST` — Trojan Gladiator Beast
- `0x06E8` `TWILIGHT_CLOTH` — Twilight Cloth
- `0x06E9` `TWILIGHT_ERASER` — Twilight Eraser
- `0x06EB` `VANQUISHING_LIGHT` — Vanquishing Light
- `0x06EE` `ALL_OUT_ATTACKS` — All-Out Attacks
- `0x06F9` `ANCIENT_GEAR_DUEL` — Ancient Gear Duel
- `0x0712` `BATTLE_MANIA` — Battle Mania
- `0x071C` `CROSS_DIMENSONAL_DUEL` — Cross-Dimensional Duel
- `0x0724` `DAMAGE_EQUALS_REPTILE` — Damage = Reptile
- `0x072C` `EXCHANGE_OF_THE_SPIRIT` — Exchange of the Spirit
- `0x0731` `FOSSIL_EXCAVATION` — Fossil Excavation
- `0x073E` `HUNTING_INSTINCT` — Hunting Instinct
- `0x073F` `ICARUS_ATTACK` — Icarus Attack
- `0x0744` `MACRO_COSMOS` — Macro Cosmos
- `0x0745` `MAGICAL_ARM_SHIELD` — Magical Arm Shield
- `0x0747` `MAGICIANS_CIRCLE` — Magician's Circle
- `0x074C` `MORPHTRONIC_BIND` — Morphtronic Bind
- `0x0757` `MORPHTRONIC_FORCEFIELD` — Morphtronic Forcefield
- `0x0758` `MORPHTRONIC_IMPACT_RETURN` — Morphtronic Impact Return
- `0x075D` `MORPHTRONIC_MONITRON` — Morphtronic Monitron
- `0x0765` `MORPHTRONIC_MIXUP` — Morphtronic Mix-up
- `0x0773` `SCRAP_IRON_SCARECROW` — Scrap-Iron Scarecrow
- `0x0788` `URGENT_TUNING` — Urgent Tuning
- `0x079D` `AEGIS_OF_THE_OCEAN_DRAGON_LORD` — Aegis of the Ocean Dragon Lord
- `0x079E` `AMAZONESS_HALL` — Amazoness Hall
- `0x079F` `AMAZONESS_HOT_SPRING` — Amazoness Hot Spring
- `0x07A0` `AMAZONESS_ONSLAUGHT` — Amazoness Onslaught
- `0x07A1` `AMAZONESS_SHAMANISM` — Amazoness Shamanism
- `0x07A6` `AMAZONESS_WILLPOWER` — Amazoness Willpower
- `0x07BA` `DRAMATIC_RESCUE` — Dramatic Rescue
- `0x07BB` `FORGOTTEN_TEMPLE_OF_THE_DEEP` — Forgotten Temple of the Deep
- `0x07DC` `GRAVEKEEPERS_TRAP` — Gravekeeper's Trap
- `0x07DE` `HALF_COUNTER` — Half Counter
- `0x07DF` `IMPERIAL_TOMBS_OF_NECROVALLEY` — Imperial Tombs of Necrovalley
- `0x07E0` `INFINITE_IMPERMANENCE` — Infinite Impermanence
- `0x07FE` `NECROVALLEY_TEMPLE` — Necrovalley Temple
- `0x0805` `QUEENS_PAWN` — Queen's Pawn
- `0x0806` `RITE_OF_SPIRIT` — Rite of Spirit
- `0x0807` `SOUL_LEVY` — Soul Levy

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
- **Debug menu names trimmed cards (only when a card is trimmed).** As of 2026-10-31 no custom card is trimmed, so the debug menu names resolve to real IDs. If a card is trimmed again, `src_custom/debug/debug_menu_deck.c`, `src_custom/debug/debug_menu_mechanics_layouts.c`, `src_custom/debug/debug_menu_mechanics_table.inc` and `src_custom/debug/debug_menu_timed_duel_layouts.c` name it, and its name resolves to a `0xE000 +` stub ID above `NUM_TOTAL_CARDS`.
- **Host test.** `tests/host/test_effect_skeleton_pilots.py::test_pilot_filters_name_only_kept_cards` fails because the Vision HERO Increase pilot filters on `Vision HERO`, and no kept card has that name.
- **`groups` is informational.** `groups.pre_gx` mirrors `keep_consts`. No tool reads it.
