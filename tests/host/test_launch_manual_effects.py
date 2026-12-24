"""The game has no flip effects: listed launch-set monsters use manual, continuous or graveyard triggers."""

import json
import pathlib
import unittest

TOOLS = pathlib.Path(__file__).resolve().parents[2] / "tools"

SAMPLE = (
    "DARK_DUST_SPIRIT",
    "LEGENDARY_FLAME_LORD",
    "PALADIN_OF_WHITE_DRAGON",
    "BOWGANIAN",
    "DON_ZALOOG",
    "BREAKER_THE_MAGICAL_WARRIOR",
    "TORNADO_BIRD",
    "DICE_JAR",
)


class LaunchManualEffectsTest(unittest.TestCase):
    def test_listed_cards_have_no_summon_or_flip_triggers(self):
        scripts = json.loads((TOOLS / "effect_scripts_manifest.json").read_text(encoding="utf-8"))["scripts"]
        for card_id in SAMPLE:
            triggers = {s.get("trigger") for s in scripts if s["cardId"] == card_id}
            self.assertFalse(triggers & {"ON_FLIP", "ON_SUMMON", "ON_NORMAL_SUMMON"}, card_id)

    def test_once_per_turn_and_once_per_flip_are_marked(self):
        cards = json.loads((TOOLS / "card_data_manifest.json").read_text(encoding="utf-8"))["cards"]
        usage = {c["card_const"]: c.get("effect_usage") for c in cards}
        self.assertEqual(usage["FAIRYS_GIFT"], "turn")
        self.assertIsNone(usage["MYSTIC_LAMP"])
        self.assertIsNone(usage["DORON"])
        self.assertEqual(usage["DARK_DUST_SPIRIT"], "flip")


if __name__ == "__main__":
    unittest.main()
