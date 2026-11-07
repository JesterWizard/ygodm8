"""B3 host checks: Thunder End Dragon conversion, the Extra Deck / Xyz / deck-send / LP-difference forms, the AI backup
tables, the legacy cards that stay, and the layouts 407-413."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"


def _read(path):
    return path.read_text(encoding="utf-8")


class B3ManifestRows(unittest.TestCase):
    def test_thunder_end_dragon_is_an_ignition_with_detach_then_destroy(self):
        rows = [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == "THUNDER_END_DRAGON"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "IGNITION")
        ops = [st["op"] for st in rows[0]["steps"]]
        self.assertEqual(ops, ["SK_DETACH_MATERIAL", "SK_DESTROY"])
        destroy = rows[0]["steps"][1]
        self.assertEqual((destroy["who"], destroy["zone"], destroy["count"]), ("BOTH", "MONSTERS", "ALL"))
        self.assertTrue(destroy["may_be_empty"])
        self.assertTrue(destroy["filter"]["exclude_self"])

    def test_legacy_cards_keep_no_skeleton_row_yet(self):
        ids = {s["cardId"] for s in json.loads(_read(MANIFEST))["scripts"]}
        for card in ("ELEMENTAL_HERO_FLARE_NEOS", "ELEMENTAL_HERO_AIR_NEOS", "SNAKE_RAIN", "LEVEL_TUNING"):  # H_HEATED_HEART converted in INF2
            self.assertNotIn(card, ids)


class B3Encodings(unittest.TestCase):
    def test_new_ops_are_appended_after_return_self_to_deck(self):
        enum = _read(SCRIPTS_H)
        self.assertRegex(enum, r"EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,[\s\S]*?EFFECT_SCRIPT_SK_DETACH_MATERIAL,[\s\S]*?"
                               r"EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};")

    def test_lp_difference_flag_is_bit_four_of_a2(self):
        self.assertIn("#define EFFECT_STAT_DELTA_AMOUNT_LP_DIFF 0x10", _read(SKELETON_H))

    def test_detach_count_is_one_and_the_gate_reads_the_overlays(self):
        ops = _read(OPS_C)
        self.assertIn("#define DETACH_MATERIAL_STEP_COUNT 1", _read(SKELETON_H))
        self.assertIn("XyzOverlays_DetachToGraveyard(fixed, col, ACTIVE_DUELIST)", ops)
        self.assertIn("XyzOverlays_GetCount(*fixedOut, col)", ops)


class B3AiBackup(unittest.TestCase):
    def test_xyz_tables_are_backed_up_and_sized(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(AI_BACKUP_H))
        backup = _read(AI_BACKUP_C)
        self.assertIn("AiSimEffectBackupOut(b, gXyzOverlayCount, AI_SIM_SIZE_XYZ_OVERLAY_COUNT)", backup)
        self.assertIn("AiSimEffectBackupIn(b, gXyzOverlayIds, AI_SIM_SIZE_XYZ_OVERLAY_IDS)", backup)


class B3Layouts(unittest.TestCase):
    def test_layouts_407_to_413_are_declared_and_registered(self):
        layouts = _read(LAYOUTS_C)
        header = _read(LAYOUTS_H)
        table = _read(TABLE)
        names = ["B3FlareYes", "B3FlareCtl", "B3AirYes", "B3AirCtl", "B3AirHigherCtl", "B3ThunderYes", "B3ThunderCtl"]
        for name in names:
            self.assertIn("sScreenshotLayout_" + name + " APPEND_RODATA", layouts)
            self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_" + name + ";", header)
            self.assertIn("sScreenshotLayout_" + name + ",", table)
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table)), 743)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF18 appends 581 to 596 (Zeradias, Harpie Queen, King of the Swamp, Tyranno Infinity, Ancient Gear, Flare Scarab)  #  # INF16 appends 553 to 564 (12 layouts: Power Filter, Shamanism, Sniper)  # INF14b appends 551 and 552 (2 layouts); INF14 appends 535 to 550 (16 layouts)  # INF13 appends 525 to 534 (10 layouts)  # INF12 appends 518 to 524 (7 layouts)  # INF11 appends 515 to 517 (3 layouts)  # INF10 appends 503 to 514 (12 layouts)  # INF9 appends 490 to 502 (13 layouts)  # INF5 appends 447, 448 and 449 (Pot yes / control / Necrovalley). INF4 appends 430 to 446 (layout 446 added in the INF4 revision) (INF3 ends at 429). INF3 appends 416 to 429 (415 before INF3; INF2 appends 414 and 415, Heated Heart)


if __name__ == "__main__":
    unittest.main()
