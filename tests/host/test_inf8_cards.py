"""INF8: Brave Neos converted (PERMANENT GY scan and ON_BATTLE_DESTROYS search); contact-fusion return limited to the Neos
Fusions with the End Phase clause; Block A (no_own_faceup_monster), Block B (self_backrow_face_down) with A Hero Lives and
Elemental HERO Mariner converted; Block C (self_controls_monster) and Boot Up Soldier Dread Dynamo converted."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
CONTACT_C = ROOT / "src_custom" / "permanent_effects" / "contact_fusion_end_phase.c"
EFFECT_H = ROOT / "include" / "effect.h"
SKEL_H = ROOT / "include" / "effect_skeleton.h"
GEN = ROOT / "tools" / "generate_effect_scripts.py"


def _rows(card):
    return [s for s in json.loads(MANIFEST.read_text(encoding="utf-8"))["scripts"] if s.get("cardId") == card]


class BraveNeosRows(unittest.TestCase):
    def test_permanent_gy_scan(self):
        rows = _rows("ELEMENTAL_HERO_BRAVE_NEOS")
        scan = [r for r in rows if r.get("trigger") == "PERMANENT"]
        self.assertEqual(len(scan), 1)
        step = scan[0]["steps"][0]
        self.assertEqual(step["op"], "SK_STAT_DELTA")
        self.assertEqual((step["stat"], step["amount"], step["mode"], step["this_card"]), ("ATK", 100, "SCAN", True))
        self.assertEqual(step["per"]["zone"], "GRAVEYARD")
        self.assertEqual(step["per"]["who"], "SELF")
        self.assertEqual(step["per"]["filter"]["any_of"], [{"name_contains": "Neo-Spacian"}, {"name_contains": "HERO"}])

    def test_battle_destroys_search(self):
        rows = [r for r in _rows("ELEMENTAL_HERO_BRAVE_NEOS") if r.get("trigger") == "ON_BATTLE_DESTROYS"]
        self.assertEqual(len(rows), 1)
        self.assertTrue(rows[0]["optional"])
        self.assertEqual(rows[0]["steps"][0]["filter"]["mentions"], "Elemental HERO Neos")

    def test_legacy_brave_neos_removed(self):
        for rel in ("src_custom/activated_effects/elemental_hero_brave_neos.c", "include/elemental_hero_brave_neos.h"):
            self.assertFalse((ROOT / rel).exists(), rel)
        for rel in ("src_custom/duel_helpers.c", "src_custom/battle_damage_hooks.c", "src_custom/monster_effect_hooks.c"):
            text = (ROOT / rel).read_text(encoding="utf-8")
            self.assertNotIn("BraveNeos", text, rel)


class ContactReturnExclusion(unittest.TestCase):
    def test_neos_without_end_phase_clause_are_excluded(self):
        text = CONTACT_C.read_text(encoding="utf-8")
        block = re.search(r"sNoEndPhaseReturnNeosFusions\[\] APPEND_RODATA = \{(.*?)\};", text, re.S)
        self.assertIsNotNone(block)
        for card in ("ELEMENTAL_HERO_BRAVE_NEOS", "ELEMENTAL_HERO_NEOS_KLUGER", "ELEMENTAL_HERO_SHINING_NEOS_WINGMAN",
                     "EVIL_HERO_NEOS_LORD", "ARMED_NEOS", "ELEMENTAL_HERO_MARINE_NEOS"):
            self.assertIn(card, block.group(1))
        self.assertIn("End Phase", text)


class BlockA(unittest.TestCase):
    def test_generator_and_runtime_key(self):
        self.assertIn('"no_own_faceup_monster": ("EFFECT_REQ_NO_OWN_FACEUP_MONSTER"', GEN.read_text(encoding="utf-8"))
        self.assertIn("EFFECT_REQ_NO_OWN_FACEUP_MONSTER", SKEL_H.read_text(encoding="utf-8"))

    def test_a_hero_lives_row_and_legacy(self):
        rows = _rows("A_HERO_LIVES")
        self.assertEqual(len(rows), 1)
        ops = [s["op"] for s in rows[0]["steps"]]
        self.assertEqual(ops, ["SK_REQUIRE", "SK_CHANGE_LP", "SK_SPECIAL_SUMMON"])
        self.assertEqual(rows[0]["steps"][0], {"op": "SK_REQUIRE", "no_own_faceup_monster": True})
        self.assertFalse((ROOT / "src_custom" / "spell_effects" / "a_hero_lives.c").exists())


class BlockB(unittest.TestCase):
    def test_kind_in_enum_and_generator(self):
        self.assertIn("EFFECT_WHILE_SELF_BACKROW_FACE_DOWN", EFFECT_H.read_text(encoding="utf-8"))
        self.assertIn('"self_backrow_face_down": "SELF_BACKROW_FACE_DOWN"', GEN.read_text(encoding="utf-8"))

    def test_mariner_rule_row_and_legacy(self):
        rows = _rows("ELEMENTAL_HERO_MARINER")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "RULE")
        self.assertEqual(rows[0]["rules"], ["DIRECT_ATTACK"])
        self.assertEqual(rows[0]["while"], {"self_backrow_face_down": True})
        self.assertFalse((ROOT / "src_custom" / "card_passives" / "elemental_hero_mariner.c").exists())
        self.assertFalse((ROOT / "include" / "elemental_hero_mariner.h").exists())
        for rel in ("src_custom/code_8043EF4_hooks.c", "src_custom/ai_attack_hooks.c"):
            self.assertNotIn("ElementalHeroMariner", (ROOT / rel).read_text(encoding="utf-8"), rel)


class BlockC(unittest.TestCase):
    def test_boot_up_row_and_legacy(self):
        rows = _rows("BOOT_UP_SOLDIER_DREAD_DYNAMO")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "PERMANENT")
        self.assertEqual(rows[0]["while"], {"self_controls_monster": {"card_kind": "MONSTER", "name_contains": "Gadget"}})
        self.assertEqual(rows[0]["steps"][0], {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 2000, "mode": "SCAN",
                                               "this_card": True})
        self.assertFalse((ROOT / "src_custom" / "activated_effects" / "boot_up_soldier_dread_dynamo.c").exists())
        self.assertFalse((ROOT / "include" / "boot_up_soldier_dread_dynamo.h").exists())
        self.assertNotIn("BootUpSoldier", (ROOT / "src_custom" / "duel_helpers.c").read_text(encoding="utf-8"))

    def test_self_controls_monster_kind(self):
        self.assertIn("EFFECT_WHILE_SELF_CONTROLS_MONSTER", EFFECT_H.read_text(encoding="utf-8"))
        self.assertIn('"self_controls_monster": "SELF_CONTROLS_MONSTER"', GEN.read_text(encoding="utf-8"))


class LayoutsDeclared(unittest.TestCase):
    NAMES = ("INF8BraveNeosScanYes", "INF8BraveNeosScanCtl", "INF8AirNeosReturnCtl", "INF8BraveNeosSearchYes",
             "INF8BraveNeosSearchCtl", "INF8AHeroLivesYes", "INF8AHeroLivesFaceUpCtl", "INF8AHeroLivesSetCtl",
             "INF8MarinerDirectYes", "INF8MarinerDirectCtl", "INF8BootUpGadgetYes", "INF8BootUpGadgetCtl",
             "INF8BootUpAloneCtl")

    def test_layouts_477_to_489_declared(self):
        text = LAYOUTS_C.read_text(encoding="utf-8")
        for name in self.NAMES:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", text, name)
        table = TABLE.read_text(encoding="utf-8")
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table)), 733)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF18 appends 581 to 596 (Zeradias, Harpie Queen, King of the Swamp, Tyranno Infinity, Ancient Gear, Flare Scarab)  #  # INF16 appends 553 to 564 (12 layouts: Power Filter, Shamanism, Sniper)  # INF14b appends 551 and 552 (2 layouts); INF14 appends 535 to 550 (16 layouts)  # INF13 appends 525 to 534 (10 layouts)  # INF12 appends 518 to 524 (7 layouts)  # INF11 appends 515 to 517 (3 layouts)  # INF10 appends 503 to 514 (12 layouts)  # INF9 appends 490 to 502 (13 layouts)


if __name__ == "__main__":
    unittest.main()
