"""INF6 host checks: the BANISHED per zone (Golden Homunculus, Helios), the LP_DIFF bit fix (a PER zone bit 0x10 is not an
LP_DIFF amount), and the cards kept on legacy (no row, legacy file present). No count pins beyond the layout table total,
which tests/host/test_b3_cards.py and test_pg39_four_cards.py already pin (455 after INF6)."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card):
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


class BanishedPerZone(unittest.TestCase):
    def test_generator_accepts_banished_per_zone(self):
        self.assertIn('STAT_DELTA_PER_ZONES = ("MONSTERS", "SPELL_TRAP", "FIELD", "HAND", "GRAVEYARD", "BANISHED")', _read(GENERATOR))

    def test_runtime_counts_the_removed_from_play_list(self):
        ops = _read(OPS_C)
        self.assertIn("if (zoneKind == EFFECT_ZONE_BANISHED) {", ops)
        self.assertIn("n = RemovedFromPlay_GetCount(fixedDuelist);", ops)
        self.assertIn("SlotMatches(RemovedFromPlay_GetCardAt(fixedDuelist, i), NULL, filter, run, flags)", ops)

    def test_per_zone_refusal_admits_banished_only(self):
        ops = _read(OPS_C)
        self.assertIn("(perZone > EFFECT_ZONE_GRAVEYARD && perZone != EFFECT_ZONE_BANISHED)", ops)

    def test_lp_diff_bit_is_read_only_without_per(self):
        # a2 bit 0x10 is EFFECT_STAT_DELTA_AMOUNT_LP_DIFF and also the PER zone bits of GRAVEYARD (5 << 2) and BANISHED (6 << 2).
        ops = _read(OPS_C)
        self.assertIn("if (!perCount && (step->a2 & EFFECT_STAT_DELTA_AMOUNT_LP_DIFF)", ops)

    def test_rows_are_the_approved_scan_shapes(self):
        self.assertEqual(_rows("GOLDEN_HOMUNCULUS"), [{"cardId": "GOLDEN_HOMUNCULUS", "trigger": "PERMANENT", "steps": [
            {"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": 300, "mode": "SCAN", "this_card": True,
             "per": {"who": "SELF", "zone": "BANISHED"}}]}])
        self.assertEqual(_rows("HELIOS_THE_PRIMORDIAL_SUN")[0]["steps"][0]["per"],
                         {"who": "BOTH", "zone": "BANISHED", "filter": {"card_kind": "MONSTER"}})
        self.assertEqual(_rows("ELEMENTAL_HERO_HEAT")[0]["steps"][0]["per"]["zone"], "MONSTERS")

    def test_generated_table_has_the_banished_zone_flag(self):
        table = _read(TABLE_INC)
        self.assertIn("EFFECT_STAT_DELTA_BOTH | EFFECT_STAT_DELTA_THIS_CARD | EFFECT_STAT_DELTA_PER, "
                      "(EFFECT_WHO_SELF | (EFFECT_ZONE_BANISHED << EFFECT_STAT_DELTA_PER_ZONE_SHIFT))", table)
        self.assertIn("(EFFECT_WHO_BOTH | (EFFECT_ZONE_BANISHED << EFFECT_STAT_DELTA_PER_ZONE_SHIFT))", table)


class LegacyKept(unittest.TestCase):
    def test_converted_legacy_files_are_gone(self):
        for rel in ("src_custom/activated_effects/golden_homunculus.c", "include/golden_homunculus.h",
                    "src_custom/activated_effects/helios_the_primordial_sun.c", "include/helios_the_primordial_sun.h",
                    "src_custom/permanent_effects/elemental_hero_heat.c"):
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_deferred_or_reverted_cards_have_no_row_and_keep_legacy(self):
        for card in ("ELEMENTAL_HERO_BRAVE_NEOS", "REAPER_SCYTHE_DREADSCYTHE", "VICTORIA", "SUBSTITOAD",
                     "SUMMONER_OF_ILLUSIONS", "INSTANT_FUSION", "NEO_SPACE_CONNECTOR"):
            self.assertEqual(_rows(card), [], card)
        for rel in ("src_custom/activated_effects/elemental_hero_brave_neos.c", "src_custom/activated_effects/victoria.c",
                    "src_custom/activated_effects/substitoad.c", "src_custom/spell_effects/instant_fusion.c",
                    "src_custom/activated_effects/neo_space_connector.c"):
            self.assertTrue((ROOT / rel).is_file(), rel)


class LayoutsRegistered(unittest.TestCase):
    def test_layouts_450_to_455_are_declared(self):
        text = _read(LAYOUTS_C)
        for name in ("INF6HeatYes", "INF6HeatCtl", "INF6GoldenYes", "INF6GoldenCtl", "INF6HeliosYes", "INF6HeliosCtl"):
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", text)
        self.assertEqual(len(re.findall(r"sScreenshotLayout_INF6\w+ APPEND_RODATA", text)), 6)


if __name__ == "__main__":
    unittest.main()
