"""Host checks for The Blazing Mars: the skeleton field burn entry and the removed C path."""

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def read(path: str) -> str:
    return (ROOT / path).read_text()


class TestTheBlazingMars(unittest.TestCase):
    def test_manifest_entry(self):
        manifest = read("tools/card_data_manifest.json")
        self.assertIn('"card_const": "THE_BLAZING_MARS"', manifest)
        self.assertIn('"password": [1, 5, 0, 3, 3, 5, 2, 5]', manifest)
        self.assertNotIn('"monsterEffect": "MONSTER_EFFECT_THE_BLAZING_MARS"', manifest)
        card = manifest.split('"card_const": "THE_BLAZING_MARS"', 1)[1].split('"card_const"', 1)[0]
        self.assertIn('"monsterEffect": 0', card)
        self.assertNotIn('"effect_usage"', card)
        self.assertIn('"popup_1": "You can send all other monsters you control to the Graveyard;', card)
        self.assertNotIn('"popup_2":', card)

    def test_skeleton_entry(self):
        scripts = json.loads(read("tools/effect_scripts_manifest.json"))["scripts"]
        entries = [s for s in scripts if s.get("cardId") == "THE_BLAZING_MARS"]
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]["trigger"], "IGNITION")
        self.assertEqual([s["op"] for s in entries[0]["steps"]],
                         ["SK_CHANGE_LP_PER_COUNT", "SK_DESTROY"])

    def test_legacy_field_burn_removed(self):
        self.assertFalse((ROOT / "src_custom/activated_effects/the_blazing_mars.c").exists())
        self.assertFalse((ROOT / "include/the_blazing_mars.h").exists())

    def test_monster_effect_hooks_not_wired(self):
        hooks = read("src_custom/monster_effect_hooks.c")
        self.assertNotIn("THE_BLAZING_MARS", hooks)
        self.assertNotIn("TheBlazingMars", hooks)
        self.assertIn("MONSTER_EFFECT_THE_BLAZING_MARS", read("include/constants/monster_effects.h"))


if __name__ == "__main__":
    unittest.main()
