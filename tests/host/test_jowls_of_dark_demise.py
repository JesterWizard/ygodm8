import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
CONTROL = ROOT / "src_custom" / "effect_system" / "effect_skeleton_control.c"
AI_ATTACK = ROOT / "src_custom" / "ai_attack_hooks.c"
PLAYER_HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
LEGACY = ROOT / "src_custom" / "activated_effects" / "jowls_of_dark_demise.c"


class TestJowlsOfDarkDemise(unittest.TestCase):
    """PG25: Jowls of Dark Demise is a skeleton ON_FLIP row (SK_TAKE_CONTROL, END_OF_TURN, direct_attack). The legacy effect file is gone;
    the direct-attack check is the skeleton one, read by the player's and the AI's attack checks."""

    def test_legacy_effect_file_is_removed(self):
        self.assertFalse(LEGACY.exists())

    def test_skeleton_row_takes_control_with_direct_attack(self):
        entries = [e for e in json.loads(MANIFEST.read_text())["scripts"] if e.get("cardId") == "JOWLS_OF_DARK_DEMISE"]
        self.assertEqual(len(entries), 1)
        self.assertEqual(entries[0]["trigger"], "ON_FLIP")
        self.assertEqual(entries[0]["steps"], [{"op": "SK_TAKE_CONTROL", "pick": True, "until": "END_OF_TURN",
                                               "direct_attack": True}])

    def test_direct_attack_check_is_shared_by_player_and_ai(self):
        control = CONTROL.read_text()
        self.assertIn("EffectSkeleton_TakenMonsterAttacksDirectly(const struct DuelCard *zone)", control)
        self.assertIn("EFFECT_CONTROL_DIRECT_BIT", control)
        self.assertNotIn("willChangeSides", control.split("EffectSkeleton_TakenMonsterAttacksDirectly")[1].split("}")[0])
        self.assertIn("EffectSkeleton_TakenMonsterAttacksDirectly(", PLAYER_HOOKS.read_text())
        self.assertIn("EffectSkeleton_TakenMonsterAttacksDirectly(attacker)", AI_ATTACK.read_text())


if __name__ == "__main__":
    unittest.main()
