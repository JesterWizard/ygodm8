"""INF7 host checks: Victoria, Substitoad and Reaper Scythe converted (rows, legacy removed); Brave Neos, Instant Fusion and
Summoner of Illusions DEFERRED (legacy kept, no row for Summoner); the Extra Deck gate fix (LAST-dependent filters only); layouts
456 to 473 declared and counted. The AI-sim backup stays at 0x648 (no RAM change in INF7)."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
EXTRA_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_extra.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
TABLE_INC = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card):
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


class ConvertedRows(unittest.TestCase):
    def test_victoria_ignition_and_grant(self):
        rows = _rows("VICTORIA")
        self.assertEqual(rows[0]["trigger"], "IGNITION")
        self.assertEqual(rows[0]["steps"][0], {"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "count": 1,
                                               "pick": True, "filter": {"card_kind": "MONSTER", "type": "DRAGON"}})
        self.assertEqual(rows[1]["trigger"], "RULE")
        self.assertEqual(rows[1]["rules"], ["CANNOT_BE_ATTACKED"])

    def test_substitoad_tribute_summon_and_grant(self):
        rows = _rows("SUBSTITOAD")
        self.assertEqual(rows[0]["steps"][0]["op"], "SK_TRIBUTE")
        self.assertEqual(rows[0]["steps"][1]["filter"]["card_id"], "TREEBORN_FROG")
        self.assertEqual(rows[1]["rules"], ["CANNOT_BE_DESTROYED_BY_BATTLE"])
        self.assertEqual(rows[1]["grant"]["filter"]["card_id"], "TREEBORN_FROG")

    def test_scythe_equip_and_scan(self):
        rows = _rows("REAPER_SCYTHE_DREADSCYTHE")
        self.assertEqual(rows[0]["steps"][0], {"op": "SK_EQUIP", "filter": {"card_kind": "MONSTER", "card_id": "GUARDIAN_DREADSCYTHE"},
                                               "stat_row": True})
        self.assertEqual(rows[1]["steps"][0]["per"], {"who": "BOTH", "zone": "GRAVEYARD", "filter": {"card_kind": "MONSTER"}})
        self.assertEqual(rows[1]["steps"][0]["amount"], 500)

    def test_deferred_cards_have_no_inf7_row(self):
        self.assertTrue(_rows("INSTANT_FUSION"))  # INF20 converted Instant Fusion (INF7 kept it deferred)
        self.assertEqual(_rows("SUMMONER_OF_ILLUSIONS"), [])


class LegacyRemovedOrKept(unittest.TestCase):
    def test_converted_legacy_is_gone(self):
        for rel in ("src_custom/activated_effects/victoria.c", "include/victoria.h",
                    "src_custom/activated_effects/substitoad.c", "include/substitoad.h"):
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_deferred_legacy_is_kept(self):
        # INF20 converted Instant Fusion: its legacy file and header are removed (the INF7 deferral is superseded).
        for rel in ("src_custom/spell_effects/instant_fusion.c", "include/instant_fusion.h"):
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_guardian_dreadscythe_has_no_static_stages(self):
        text = _read(ROOT / "src_custom" / "activated_effects" / "guardian_dreadscythe.c")
        self.assertNotIn("ReaperScytheStagesFromGyCount", text)
        self.assertNotIn("CountAllGyMonsters", text)
        self.assertNotIn("ApplyDynamicEquipStages", text)


class ExtraGateFix(unittest.TestCase):
    def test_stand_in_path_only_for_last_dependent_filters(self):
        text = _read(EXTRA_C)
        self.assertIn("#define EXTRA_SUMMON_LAST_DEPENDENT_FLAGS2", text)
        self.assertIn("EffectFilter_Get(step->filter)->flags2 & EXTRA_SUMMON_LAST_DEPENDENT_FLAGS2", text)


class LayoutsAndRam(unittest.TestCase):
    def test_layouts_456_to_476_declared(self):
        text = _read(LAYOUTS_C)
        names = re.findall(r"const struct TimedDuelLayout sScreenshotLayout_(INF7\w+) APPEND_RODATA", text)
        self.assertEqual(len(names), 21)
        self.assertIn("INF7VictoriaYes", names)
        self.assertIn("INF7VictoriaAi", names)

    def test_table_entry_count(self):
        table = _read(TABLE_INC)
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table)), 728)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF18 appends 581 to 596 (Zeradias, Harpie Queen, King of the Swamp, Tyranno Infinity, Ancient Gear, Flare Scarab)  #  # INF16 appends 553 to 564 (12 layouts: Power Filter, Shamanism, Sniper)  # INF14b appends 551 and 552 (2 layouts); INF14 appends 535 to 550 (16 layouts)  # INF13 appends 525 to 534 (10 layouts)  # INF12 appends 518 to 524 (7 layouts)  # INF11 appends 515 to 517 (3 layouts)  # INF10 appends 503 to 514 (12 layouts)  # INF9 appends 490 to 502 (13 layouts)

    def test_ai_backup_unchanged(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x647", _read(AI_BACKUP_H))


if __name__ == "__main__":
    unittest.main()
