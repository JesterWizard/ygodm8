"""INF21b: the ON_FLIP controller check (Des Koala and Shaddoll Beast flipped by an attack on either turn; the flip owner is the
controller), the layouts 636 to 648 (the proofs, documentation/effect-data-system.md, INF21b section; outputs in
/home/user/shots/inf21b_N), and the SUMMONER_OF_ILLUSIONS DEFERRED record (no row). No engine change in this batch."""
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
GX_STATUS = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
DOC = ROOT / "documentation" / "effect-data-system.md"

INF21B_NAMES = [
    "INF21bKoalaAiYes", "INF21bKoalaAiCtl", "INF21bKoalaPlYes", "INF21bKoalaPlCtl", "INF21bKoalaAiNoHand",
    "INF21bShadAiYes", "INF21bShadAiCtl", "INF21bShadPlYes", "INF21bShadAiHandYes", "INF21bShadPlHandYes",
    "INF21bShadPlAiHandYes", "INF21bSumAiYes", "INF21bSumAiCtl",
]


def _read(path):
    return path.read_text(encoding="utf-8")


class Layouts(unittest.TestCase):
    def test_thirteen_layouts_declared_and_registered(self):
        text = _read(LAYOUTS_C)
        header = _read(LAYOUTS_H)
        for name in INF21B_NAMES:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", text, name)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name},", _read(TABLE), name)

    def test_table_count_is_655(self):
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", _read(TABLE))), 655)

    def test_layouts_are_after_635(self):
        table = _read(TABLE)
        inf20_end = table.index("/* INF20 END */")
        inf21b_begin = table.index("/* INF21B BEGIN (layouts 636+) */")
        self.assertLess(inf20_end, inf21b_begin)

    def test_koala_layouts_use_the_des_koala_and_kuriboh_cards(self):
        text = _read(LAYOUTS_C)
        self.assertIn("TD_SET_DEF(DES_KOALA)", text)
        self.assertIn("TD_SET_DEF(SHADDOLL_BEAST)", text)


class Controller(unittest.TestCase):
    """The owner-relative proofs (emulator, peeks in the INF21b section). The ON_FLIP run takes its controller from the flipped zone
    (EffectCond_SkelSelfFlipped sets ctx->zone; ResolveController reads the zone's row). These constants pin the observed results."""

    def test_ontrigger_controller_reads_the_zone_row(self):
        text = _read(ROOT / "src_custom" / "effect_system" / "effect.c")
        self.assertIn("if (ctx->zone != NULL) {", text)
        self.assertIn("controller = ActiveEffectRowController(row);", text)

    def test_flip_emit_uses_the_monsters_duelist(self):
        text = _read(ROOT / "src_custom" / "effect_system" / "effect_events.c")
        self.assertIn("ev.controller = Duel_FixedDuelistForMonsterRow(fixedRow);", text)

    def test_des_koala_row_is_unchanged(self):
        text = _read(MANIFEST)
        self.assertIn('{"cardId": "DES_KOALA", "trigger": "ON_FLIP", "steps": [{"op": "SK_CHANGE_LP_PER_COUNT", "who": "OPP", "count_who": "OPP", "zone": "HAND", "each": -500}]}', text)


class Summoner(unittest.TestCase):
    def test_summoner_has_no_row(self):
        self.assertNotIn('"cardId": "SUMMONER_OF_ILLUSIONS"', _read(MANIFEST))
        self.assertNotIn("EFFECT_EVENT_ON_FLIP", "".join(
            line for line in _read(REGISTRY_INC).split("\n") if "SUMMONER_OF_ILLUSIONS" in line))

    def test_summoner_status_is_deferred_with_reason(self):
        data = json.loads(_read(GX_STATUS))
        entries = [c for c in data["cards"] if c["cardId"] == "SUMMONER_OF_ILLUSIONS"]
        self.assertEqual(len(entries), 1)
        entry = entries[0]
        self.assertEqual(entry["status"], "DEFERRED")
        self.assertEqual(entry["batch"], "INF21b")
        self.assertIn("inf21b_reason", entry)
        self.assertIn("647", entry["inf21b_reason"])


class NoRamChange(unittest.TestCase):
    def test_ai_sim_backup_size_unchanged(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x646", _read(AI_BACKUP_H))


class Documentation(unittest.TestCase):
    def test_inf21b_section_exists(self):
        text = _read(DOC)
        self.assertIn("## INF21b", text)
        self.assertIn("controller", text.split("## INF21b", 1)[1])


if __name__ == "__main__":
    unittest.main()
