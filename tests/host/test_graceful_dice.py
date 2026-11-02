#!/usr/bin/env python3

import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EFFECT = ROOT / "src_custom" / "spell_effects" / "graceful_dice.c"
MANIFEST = ROOT / "tools" / "card_data_manifest.json"


class GracefulDiceTests(unittest.TestCase):
    def test_multiplies_low_atk_monsters_by_dice_roll(self):
        # PG21: Graceful Dice is a skeleton row (roll a die; ATK and DEF of your face-up monsters + result x 100, until the End Phase).
        # The legacy ATK-only C (Riryoku store, ATK <= 500) is gone; the dice op and the DIE amount are the rows.
        # The legacy file is deleted (PG21); the rows below are the implementation.
        self.assertFalse(EFFECT.exists())
        table = (ROOT / "src_custom" / "generated" / "effect_scripts_table.inc").read_text()
        self.assertIn("{ EFFECT_SCRIPT_SK_ROLL_DIE, 0, 0, 0, 0, 0 },", table)
        self.assertIn("EFFECT_STAT_DELTA_BOTH | EFFECT_STAT_DELTA_UNTIL_EOT, EFFECT_STAT_DELTA_AMOUNT_DIE, 100,", table)

    def test_manifest_describes_custom_effect(self):
        manifest = MANIFEST.read_text()
        self.assertIn("All monsters you currently control gain ATK/DEF equal to the result x 100, until the end of this turn.", manifest)
        self.assertNotIn("500 or less ATK are multiplied", manifest)

    def test_get_final_stage_leaves_zone_for_set_final_stat(self):
        hooks = (ROOT / "src_custom" / "code_803F02C_hooks.c").read_text()
        body = extract_function_body(hooks, "GetFinalStage__Replacement")
        self.assertIn("gSetFinalStatZone = zone", body)
        self.assertNotIn("gSetFinalStatZone = NULL", body)


def extract_function_body(source: str, function_name: str) -> str:
    import re

    pattern = rf"(?:void|u8|int) {re.escape(function_name)}\([^)]*\)\s*\{{"
    match = re.search(pattern, source)
    if match is None:
        raise AssertionError(f"Could not find function {function_name}")

    start = match.end()
    depth = 1
    index = start
    while index < len(source) and depth:
        char = source[index]
        if char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
        index += 1

    return source[start : index - 1]


if __name__ == "__main__":
    unittest.main()
