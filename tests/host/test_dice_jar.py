import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EFFECT = ROOT / "src_custom" / "activated_effects" / "dice_jar.c"
DICE = ROOT / "src_custom" / "effect_system" / "effect_skeleton_dice.c"


class DiceJarTests(unittest.TestCase):
    def test_flip_rerolls_ties_and_scales_damage(self):
        # PG21: Dice Jar is a skeleton ON_FLIP row, SK_DICE_DUEL (effect_skeleton_dice.c). The legacy file has no C left.
        self.assertFalse(EFFECT.exists())
        source = DICE.read_text()
        self.assertIn("DICE_JAR_MAX_DAMAGE 6000", source)
        self.assertIn("while (activeRoll == inactiveRoll)", source)
        self.assertIn("DICE_JAR_DAMAGE_PER_PIP 500", source)
        table = (ROOT / "src_custom" / "generated" / "effect_scripts_table.inc").read_text()
        self.assertIn("{ EFFECT_SCRIPT_SK_DICE_DUEL, 0, 0, 0, 0, 0 },", table)


if __name__ == "__main__":
    unittest.main()
