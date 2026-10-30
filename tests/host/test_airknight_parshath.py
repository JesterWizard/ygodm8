#!/usr/bin/env python3

import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


class AirknightParshathTests(unittest.TestCase):
    def test_draw_on_battle_damage_is_removed_with_the_legacy_file(self):
        # Batch B1a (designer decision): Airknight keeps only Piercing (RULE entry). The draw on
        # battle damage and its lock were dropped, so the battle_effects file that held them is gone.
        self.assertFalse((ROOT / "src_custom/battle_effects/airknight_parshath.c").exists())


if __name__ == "__main__":
    unittest.main()
