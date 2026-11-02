#!/usr/bin/env python3

import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
COST_RULES = ROOT / "src_custom" / "effect_system" / "effect_cost_rules.c"
TOLL = ROOT / "src_custom" / "spell_effects" / "toll.c"
MANIFEST = ROOT / "tools" / "card_data_manifest.json"


# PG16: Toll's attack cost is the ATTACK_COST_LP RULE flag, charged by effect_cost_rules.c (test_pg16_cost_rules.py pins it).
class TollTests(unittest.TestCase):
    def test_attack_cost_is_the_rule_flag_not_a_card_scan(self):
        source = COST_RULES.read_text()
        self.assertIn("Effect_GlobalRuleParamSum(EFFECT_RULE_ATTACK_COST_LP)", source)
        self.assertNotIn("CountFaceUpTollsOnField", source)
        self.assertNotIn("IsActivatedTollZone", source)
        self.assertNotIn("CountActiveDuelistMonsters", source)
        self.assertNotIn("ACTIVE_DUELIST_MONSTER_ROW", source)

    def test_toll_file_keeps_only_the_activation(self):
        source = TOLL.read_text()
        self.assertIn("APPEND_TEXT void EffectToll(void)", source)
        self.assertNotIn("TryPayTollAttackCost", source)

    def test_manifest_describes_flat_attack_cost(self):
        manifest = MANIFEST.read_text()
        self.assertIn("Each player must pay 500 Life Points to declare an attack.", manifest)
        self.assertNotIn("500LP per monster when attacking", manifest)


if __name__ == "__main__":
    unittest.main()
