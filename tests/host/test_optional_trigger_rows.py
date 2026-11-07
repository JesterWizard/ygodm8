"""OPT2 (part B): the trigger rows whose approved clause starts with "You can" carry "optional": true, so the controller may
decline them (EFFECT_FLAG_OPTIONAL, effect.c EffectOptionalAccepts).

The list below is frozen on purpose. It is the approved set from the candidate review (candidates.md in the task scratchpad:
OPTIONAL verdicts plus the already-optional Celestia row). A later edit that adds or removes an optional row must change this
list in the same commit, so the change is deliberate. The UNSURE rows stay out of the list until the designer decides them.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"

# (cardId, trigger), sorted. 70 rows (PG7 adds Ghost Knight of Jackal and Goyo Guardian, ON_BATTLE_DESTROYS): 63 converted in OPT2, GIANT_RAT, PETEN and MORPHTRONIC_MAP (OPT2 revision), plus Celestia, Lightsworn Angel (OPT1),
# and Appropriate's Set copy (PG6: the player is asked whether to activate it when the opponent draws outside a Draw Phase).
APPROVED_OPTIONAL_ROWS = (
    ("AMAZONESS_AUGUSTA", "ON_SUMMON"),
    ("AMAZONESS_PRINCESS", "ON_SUMMON"),
    ("AMAZONESS_SPIRITUALIST", "ON_SUMMON"),
    ("AMAZONESS_SPY", "ON_BATTLE_DESTROYED"),
    ("AMULET_DRAGON", "ON_DESTROYED"),
    ("ANCIENT_GEAR_TANKER", "ON_SUMMON"),
    ("ANCIENT_SACRED_WYVERN", "ON_BATTLE_DESTROYED"),
    ("APPRENTICE_ILLUSION_MAGICIAN", "ON_SUMMON"),
    ("APPROPRIATE", "TRAP_ON_OPP_DRAW"),
    ("ARMAGEDDON_KNIGHT", "ON_SUMMON"),  # INF4: "You can" send 1 DARK monster from the Deck (optional)
    ("ARMED_DRAGON_LV3", "ON_STANDBY"),
    ("ARMED_DRAGON_LV5", "ON_END_PHASE"),  # PG37: optional "You can" End Phase row
    ("AROMALILITH_ROSEMARY", "ON_SUMMON"),
    ("ATLANTEAN_MARKSMAN", "ON_BATTLE_DAMAGE"),
    ("AZURE_EYES_SILVER_DRAGON", "ON_STANDBY"),
    ("BLACK_ROSE_DRAGON", "ON_SUMMON"),
    ("CELESTIA_LIGHTSWORN_ANGEL", "ON_SUMMON"),
    ("COLOSSAL_FIGHTER", "ON_SENT_TO_GY"),
    ("CRIMSON_DRAGON", "ON_SUMMON"),
    ("CYBER_PHOENIX", "ON_BATTLE_DESTROYED"),
    ("DARK_BLADE_THE_DRAGON_KNIGHT", "ON_BATTLE_DAMAGE"),
    ("DARK_HORUS", "ON_OPP_ACTIVATE"),
    ("DARK_MAGICIAN_GIRL_THE_MAGICIANS_APPRENTICE", "ON_SUMMON"),
    ("DARK_MAGICIAN_GIRL_THE_MAGICIAN_S_APPRENTICE", "ON_SUMMON"),
    ("DARK_MAGICIAN_OF_DESTRUCTION", "ON_SUMMON"),
    ("DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_CHAOS", "ON_SENT_TO_GY"),
    ("DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_MAGIC", "ON_SENT_TO_GY"),
    ("DEEP_SEA_DIVA", "ON_SUMMON"),
    ("DESTINY_HERO_CELESTIAL", "ON_ATTACK_DECLARED"),
    ("DESTINY_HERO_DISK_COMMANDER", "ON_SUMMON"),  # INF20: Special Summoned from the GY, draw 2 (once per Duel)
    ("DESTINY_HERO_DOMINANCE", "ON_BATTLE_DESTROYS"),
    ("DESTINY_HERO_DREADNOUGHT_MASTER", "ON_SUMMON"),
    ("DESTINY_HERO_DREAD_SERVANT", "ON_BATTLE_DESTROYED"),
    ("DESTINY_HERO_DRILLDARK", "ON_SUMMON"),
    ("DRAGON_SPIRIT_OF_WHITE", "ON_SUMMON"),
    ("ELEMENTAL_HERO_BLAZEMAN", "ON_SUMMON"),
    ("ELEMENTAL_HERO_BRAVE_NEOS", "ON_BATTLE_DESTROYS"),
    ("ELEMENTAL_HERO_BUBBLEMAN", "ON_SUMMON"),  # INF19: the summon draw 2 (the text's "You can draw 2 cards")
    ("ELEMENTAL_HERO_OCEAN", "ON_STANDBY"),
    ("ELEMENTAL_HERO_SUNRISE", "ON_SUMMON"),
    ("ELEMENTAL_HERO_VOLTIC", "ON_BATTLE_DAMAGE"),
    ("ELEMENTAL_HERO_WOODSMAN", "ON_STANDBY"),
    ("EVIL_HERO_DARK_GAIA", "ON_ATTACK_DECLARED"),
    ("EVIL_HERO_NEOS_LORD", "ON_SUMMON"),
    ("FORMULA_SYNCHRON", "ON_SUMMON"),
    ("GHOST_KNIGHT_OF_JACKAL", "ON_BATTLE_DESTROYS"),
    ("GIANT_RAT", "ON_BATTLE_DESTROYED"),
    ("GILASAURUS", "ON_SUMMON"),  # PG38: "your opponent can" (decider OPP, EFFECT_FLAG_OPTIONAL_OPP_DECIDER)
    ("GLADIATOR_BEAST_ALEXANDER", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_BESTIARI", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_DIMACARI", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_EQUESTE", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_GYZARUS", "ON_SUMMON"),
    ("GLADIATOR_BEAST_HOPLOMUS", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_LAQUARI", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_MURMILLO", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_RETIARI", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_RETIARI", "ON_SUMMON"),
    ("GLADIATOR_BEAST_SAGITTARII", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_SAGITTARII", "ON_SUMMON"),
    ("GLADIATOR_BEAST_SAMNITE", "ON_BATTLE_DESTROYS"),
    ("GLADIATOR_BEAST_SECUTOR", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_TORAX", "ON_END_OF_BATTLE_PHASE"),
    ("GLADIATOR_BEAST_TYGERIUS", "ON_SUMMON"),
    ("GOYO_GUARDIAN", "ON_BATTLE_DESTROYS"),
    ("GRAVEKEEPERS_HEADMAN", "ON_SUMMON"),
    ("GRAVEKEEPERS_NOBLEMAN", "ON_BATTLE_DESTROYED"),  # INF13: the defender-only battle-destroy Deck summon (as_defender)
    ("GREEN_GADGET", "ON_SUMMON"),
    ("HARPIE_HARPIST", "ON_SUMMON"),
    ("HERO_KID", "ON_SUMMON"),
    ("HORUS_THE_BLACK_FLAME_DRAGON_LV4", "ON_END_PHASE"),  # PG37: optional "You can" End Phase row
    ("LEGENDARY_KNIGHT_CRITIAS", "ON_SUMMON"),
    ("LEGENDARY_KNIGHT_HERMOS", "ON_SUMMON"),
    ("LEGENDARY_KNIGHT_TIMAEUS", "ON_SUMMON"),
    ("LIGHTSWORN_DRAGONLING", "ON_DESTROYED"),
    ("LIGHT_END_DRAGON", "ON_ATTACK_DECLARED"),
    ("LIGHT_SERPENT", "ON_SENT_TO_GY"),
    ("MAGICIANS_ROD", "ON_SUMMON"),
    ("MARAUDING_CAPTAIN", "ON_SUMMON"),
    ("MASTERFLARE_HYPERION", "ON_OPP_ACTIVATE"),
    ("MOBIUS_THE_FROST_MONARCH", "ON_SUMMON"),
    ("MORPHTRONIC_MAP", "ON_DESTROYED"),
    ("NEO_SPACE_CONNECTOR", "ON_SUMMON"),  # DT1: optional Normal Summon Special Summon (Neo-Spacian / Elemental HERO Neos)
    ("NITRO_WARRIOR", "ON_BATTLE_DESTROYS"),
    ("OSHALEON", "ON_BATTLE_DESTROYED"),
    ("PANDEMONIUM", "ON_ANY_SENT_TO_GY"),  # PG44: the Field Spell search row (optional, decider EVENT_OWNER)
    ("PETEN_THE_DARK_CLOWN", "ON_SENT_TO_GY"),
    ("QADSHADDOLL_KEIOS", "ON_FLIP"),
    ("RED_GADGET", "ON_SUMMON"),
    ("SHADDOLL_BEAST", "ON_FLIP"),
    ("SHADDOLL_HEDGEHOG", "ON_FLIP"),
    ("SHADDOLL_HOUND", "ON_FLIP"),
    ("SHADDOLL_SQUAMATA", "ON_FLIP"),
    ("SNAKE_WHISTLE", "TRAP_ON_CARD_SENT_TO_GY"),  # INF11: the Set copy of a sent-to-GY Normal Trap (the player is asked)
    ("SPIRIT_OF_THE_POT_OF_GREED", "ON_ANY_SPELL"),
    ("TEST_PANTHER", "ON_SUMMON"),
    ("THE_AGENT_OF_CREATION_VENUS", "ON_SUMMON"),
    ("THE_LEGENDARY_EXODIA_INCARNATE", "ON_END_PHASE"),
    ("THE_THING_IN_THE_CRATER", "ON_DESTROYED"),
    ("TRISHULA_DRAGON_OF_THE_ICE_BARRIER", "ON_SUMMON"),
    ("ULTIMATE_ANCIENT_GEAR_GOLEM", "ON_DESTROYED"),
    ("VAMPIRE_BABY", "ON_END_OF_BATTLE_PHASE"),
    ("WATAPON", "ON_ADDED_TO_HAND_FROM_DECK"),
    ("WEAPON_CHANGE", "ON_STANDBY"),
)

# UNSURE rows (left unchanged, a later task): each row mixes a "You can" clause with a mandatory clause in one row, so it
# needs a row split before the flag can be set. FAMILIAR_KNIGHT: "each player can" (controller and opponent halves in one row).
# RYKO_LIGHTSWORN_HUNTER: "You can destroy 1 card" plus a mandatory mill in one row.
UNSURE_ROWS = (
    ("FAMILIAR_KNIGHT", "ON_BATTLE_DESTROYED"),
    ("RYKO_LIGHTSWORN_HUNTER", "ON_FLIP"),
)


def _optional_pairs(scripts):
    return sorted((s["cardId"], s["trigger"]) for s in scripts if s.get("optional") is True)


class OptionalTriggerRowTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.scripts = json.loads(MANIFEST.read_text(encoding="utf-8"))["scripts"]

    def test_frozen_list_is_sorted_and_unique(self):
        self.assertEqual(list(APPROVED_OPTIONAL_ROWS), sorted(set(APPROVED_OPTIONAL_ROWS)))
        self.assertEqual(len(APPROVED_OPTIONAL_ROWS), 104)  # DT7: + Dark Magician the Magician of Black Magic and of Black Chaos (ON_SENT_TO_GY from FIELD, cause DESTROYED_BY_EFFECT, optional revive). DT3: + Trishula (ON_SUMMON SYNCHRO, optional, "You can"). DT1: + Neo Space Connector (ON_SUMMON, optional). INF24: + Colossal Fighter (ON_SENT_TO_GY from FIELD cause BATTLE, optional, GY pick). INF20: + Destiny HERO - Disk Commander (ON_SUMMON, optional, once per Duel). INF19: + Elemental HERO Bubbleman (ON_SUMMON, optional)  # INF13: + Gravekeepers Nobleman (ON_BATTLE_DESTROYED, as_defender, optional)  # INF11: + Snake Whistle (TRAP_ON_CARD_SENT_TO_GY, Set copy, optional)  # INF8: + Brave Neos (ON_BATTLE_DESTROYS, optional search). INF4: + Armageddon Knight (ON_SUMMON, optional). GB2: + nine Gladiator Beast rows (Retiari, Sagittarii and Tygerius ON_SUMMON; the tag-outs of Retiari, Sagittarii, Dimacari, Alexander, Secutor, Torax). GB1: + the five Gladiator Beast tag-out rows (79 before GB1). E1: + Elemental HERO Voltic (ON_BATTLE_DAMAGE, optional). PG44: + Pandemonium (ON_ANY_SENT_TO_GY). PG38: + Gilasaurus (ON_SUMMON, decider OPP). PG37: + Armed Dragon LV5 and Horus LV4 (End Phase). 68 + Ghost Knight of Jackal and Goyo Guardian (PG7); + Watapon (PG18); + Spirit of the Pot of Greed (PG24); + Vampire Baby (PG28); + Weapon Change (PG29)

    def test_optional_rows_equal_the_approved_list(self):
        self.assertEqual(_optional_pairs(self.scripts), list(APPROVED_OPTIONAL_ROWS))

    def test_every_optional_row_is_on_a_trigger_that_fires_on_its_own(self):
        for s in self.scripts:
            if s.get("optional") is True:
                # PG6: the Set copy of a draw trap (TRAP_ON_OPP_DRAW, "copy": "SET") is the player's activation, asked as a prompt.
                draw_set = s["trigger"] in ("TRAP_ON_OPP_DRAW", "TRAP_ON_MY_DRAW") and s.get("copy") == "SET"
                # INF11: the Set copy of TRAP_ON_CARD_SENT_TO_GY (Snake Whistle) is the same kind of prompt.
                draw_set = draw_set or (s["trigger"] == "TRAP_ON_CARD_SENT_TO_GY" and s.get("copy") == "SET")
                self.assertTrue(s["trigger"].startswith("ON_") or s["trigger"] in ("GY_STANDBY", "GY_END_PHASE")
                                or draw_set, msg=s["cardId"])

    def test_unsure_rows_are_not_optional(self):
        optional = set(APPROVED_OPTIONAL_ROWS)
        for pair in UNSURE_ROWS:
            with self.subTest(row=pair):
                self.assertNotIn(pair, optional)
                matches = [s for s in self.scripts if (s["cardId"], s.get("trigger")) == pair]
                self.assertTrue(matches)
                for s in matches:
                    self.assertNotIn("optional", s)

    def test_registry_carries_the_flag_once_per_registered_event(self):
        # An ON_DESTROYED row is registered twice (EFFECT_EVENT_ON_DESTROY and EFFECT_EVENT_ON_BATTLE_DESTROY). A single
        # destruction emits only one of them (the battle path emits ON_BATTLE_DESTROY, the effect path ON_DESTROY), so the
        # player is asked once.
        text = REGISTRY_INC.read_text(encoding="utf-8")
        destroyed = sum(1 for _, trigger in APPROVED_OPTIONAL_ROWS if trigger == "ON_DESTROYED")
        # PG24: \b keeps EFFECT_FLAG_OPTIONAL_EVENT_DECIDER (the Spirit's decider flag) out of the count.
        self.assertEqual(len(re.findall(r"EFFECT_FLAG_OPTIONAL\b", text)), len(APPROVED_OPTIONAL_ROWS) + destroyed)


if __name__ == "__main__":
    unittest.main()
