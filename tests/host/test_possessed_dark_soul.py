import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
LEGACY_C = ROOT / "src_custom" / "activated_effects" / "possessed_dark_soul.c"


class TestPossessedDarkSoul(unittest.TestCase):
    def test_entry_tributes_then_takes_all_level_3_or_lower(self):
        scripts = [s for s in json.loads(MANIFEST.read_text(encoding="utf-8"))["scripts"]
                   if s["cardId"] == "POSSESSED_DARK_SOUL"]
        self.assertEqual(len(scripts), 1)
        entry = scripts[0]
        self.assertEqual(entry["trigger"], "IGNITION")
        self.assertIs(entry["opt"], False)
        self.assertEqual([s["op"] for s in entry["steps"]], ["SK_SEND_SELF_TO_GY", "SK_TAKE_CONTROL"])
        take = entry["steps"][1]
        self.assertEqual((take["who"], take["count"], take["until"]), ("OPP", "ALL", "PERMANENT"))
        self.assertEqual(take["filter"], {"card_kind": "MONSTER", "level_max": 3})

    def test_legacy_c_file_is_gone(self):
        self.assertFalse(LEGACY_C.exists())


if __name__ == "__main__":
    unittest.main()
