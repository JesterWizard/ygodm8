"""PG41: the AI activates a Set manual Trap (the TMA2 deferral reason is stale), and Call of the Haunted stays legacy
(DEFERRED: a manual Trap never opens a trap window, and the legacy answers an opponent monster in that window).

Checks the wiring and the records, not the counts or end positions: the AI forced path for a manual Trap, the stale
TMA2 wording removed from the effect doc, the PG41 proof layouts in the debug table, the Call of the Haunted legacy files
still present, and the triage and missing-block records for Call of the Haunted.
"""

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"
AI_HOOKS = ROOT / "src_custom" / "ai_hooks.c"
AI_SPELL_TARGETS = ROOT / "src_custom" / "ai_spell_targets.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
COTH_LEGACY = [
    ROOT / "src_custom" / "trap_effects" / "call_of_the_haunted.c",
    ROOT / "include" / "call_of_the_haunted.h",
    ROOT / "src_custom" / "call_of_the_haunted_hooks.c",
]
PG41_LAYOUTS = ("PG41ExAi", "PG41ExAiControl", "PG41CothTiming", "PG41CothTimingControl")


def _triage_record(const):
    for row in json.loads(TRIAGE.read_text(encoding="utf-8")):
        if row.get("const") == const:
            return row
    return None


class ManualTrapAiTests(unittest.TestCase):
    def test_ai_forces_set_manual_trap(self):
        hooks = AI_HOOKS.read_text(encoding="utf-8")
        self.assertIn("AiForceSetNormalSpellActivation", hooks)
        self.assertIn("if (!AiIsManualTrapReady(zone))", hooks)
        targets = AI_SPELL_TARGETS.read_text(encoding="utf-8")
        self.assertIn("u8 AiIsManualTrapReady(struct DuelCard *zone)", targets)

    def test_effect_doc_has_no_stale_tma2_wording(self):
        doc = EFFECT_DOC.read_text(encoding="utf-8")
        self.assertNotIn("TMA2", doc)
        self.assertNotIn("AI support pending", doc)
        self.assertNotIn("cannot activate manual Traps yet", doc)
        self.assertIn("PG41, layout 301", doc)


class Pg41LayoutTests(unittest.TestCase):
    def test_proof_layouts_exist(self):
        layouts = LAYOUTS_C.read_text(encoding="utf-8")
        table = MECHANICS_TABLE.read_text(encoding="utf-8")
        for name in PG41_LAYOUTS:
            self.assertIn("sScreenshotLayout_" + name, layouts)
            self.assertIn("MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_" + name + ",", table)


class CallOfTheHauntedDeferredTests(unittest.TestCase):
    def test_legacy_files_kept(self):
        for path in COTH_LEGACY:
            self.assertTrue(path.exists(), str(path))

    def test_triage_record_is_deferred_with_timing_reason(self):
        row = _triage_record("CALL_OF_THE_HAUNTED")
        self.assertIsNotNone(row)
        self.assertEqual(row["status"], "DEFERRED")
        self.assertEqual(row["batch"], "PG41")
        self.assertIsNone(row["commit"])
        self.assertIn("trap window", row["missing"])
        self.assertNotIn("TMA2", row["missing"])

    def test_missing_block_still_open(self):
        data = json.loads(MISSING.read_text(encoding="utf-8"))
        entries = [e for e in data["cards"] if e.get("cardId") == "CALL_OF_THE_HAUNTED"]
        self.assertTrue(entries)
        self.assertIn("ACTIVATION_EVENT_TRIGGER", entries[0]["blocks"])


if __name__ == "__main__":
    unittest.main()
