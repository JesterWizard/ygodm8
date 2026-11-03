"""PG35: Call of the Mummy converted to skeleton rows; Blast Held by a Tribute, Wall of Revealing Light and Diffusion Wave-Motion
deferred (legacy kept).

Pins the SK_REQUIRE key no_own_monster (EFFECT_REQ_NO_OWN_MONSTER, appended after EFFECT_REQ_BOTH_GY_MIN), the two Call of the
Mummy rows, the removal of its legacy file and dispatch, the approved popup_1 text, the triage and missing-block records, the
notes, the three deferred legacy files that stay, and the PG35 debug layouts. Counts and end positions are not pinned (see
layout_helpers.py).
"""

import json
import re
import unittest
from pathlib import Path

from layout_helpers import SCRIPTS_MANIFEST, mechanics_symbols, read_text

ROOT = Path(__file__).resolve().parents[2]
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_DATA = ROOT / "tools" / "card_data_manifest.json"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
DOC = ROOT / "documentation" / "effect-data-system.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"

MUMMY_POPUP = (
    "Once per turn: You can Special Summon 1 Zombie monster from your hand. "
    "You must control no monsters to activate and to resolve this effect."
)
PG35_LAYOUTS = ["PG35MummyIgnition", "PG35MummyMonsterControl", "PG35MummyAiTurn"]
DEFERRED_LEGACY = {
    "BLAST_HELD_BY_A_TRIBUTE": ["src_custom/trap_effects/blast_held_by_a_tribute.c", "include/blast_held_by_a_tribute.h"],
    "WALL_OF_REVEALING_LIGHT": ["src_custom/trap_effects/wall_of_revealing_light.c", "include/wall_of_revealing_light.h"],
    "DIFFUSION_WAVE_MOTION": ["src_custom/spell_effects/diffusion_wave_motion.c", "include/diffusion_wave_motion.h"],
}


def _triage_row(const: str) -> dict:
    rows = [row for row in json.loads(read_text(TRIAGE)) if row.get("const") == const]
    if len(rows) != 1:
        raise AssertionError(f"{const} appears {len(rows)} times in the triage")
    return rows[0]


class CallOfTheMummySkeletonTests(unittest.TestCase):
    def test_require_key_and_enum(self):
        header = read_text(EFFECT_SKELETON_H)
        self.assertIn("EFFECT_REQ_NO_OWN_MONSTER", header)
        self.assertLess(header.index("EFFECT_REQ_BOTH_GY_MIN"), header.index("EFFECT_REQ_NO_OWN_MONSTER"))
        self.assertIn('"no_own_monster": ("EFFECT_REQ_NO_OWN_MONSTER"', read_text(GENERATOR))
        self.assertIn("case EFFECT_REQ_NO_OWN_MONSTER:", read_text(OPS_C))

    def test_spell_ignition_takes_require(self):
        self.assertRegex(read_text(GENERATOR), r'REQUIRE_TRIGGERS = frozenset\(\{[^}]*"SPELL_IGNITION"')

    def test_manifest_rows(self):
        rows = [row for row in json.loads(read_text(SCRIPTS_MANIFEST))["scripts"] if row.get("cardId") == "CALL_OF_THE_MUMMY"]
        triggers = sorted(row["trigger"] for row in rows)
        self.assertEqual(triggers, ["ACTIVATE", "SPELL_IGNITION"])
        activate = next(row for row in rows if row["trigger"] == "ACTIVATE")
        self.assertTrue(activate.get("stays_on_field"))
        self.assertEqual(activate["steps"], [{"op": "SK_REQUIRE", "no_own_monster": True}])
        ignition = next(row for row in rows if row["trigger"] == "SPELL_IGNITION")
        self.assertTrue(ignition.get("opt"))
        self.assertEqual(ignition["steps"][0], {"op": "SK_REQUIRE", "no_own_monster": True})
        summon = ignition["steps"][1]
        self.assertEqual(summon["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual(summon["from"], "HAND")
        self.assertEqual(summon["filter"], {"card_kind": "MONSTER", "type": "ZOMBIE"})

    def test_legacy_removed(self):
        self.assertFalse((ROOT / "src_custom" / "spell_effects" / "call_of_the_mummy.c").exists())
        self.assertNotIn("CALL_OF_THE_MUMMY", read_text(CARD_HOOKS_C))
        self.assertNotIn("call_of_the_mummy", read_text(TALLY_MD))
        generated = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
        self.assertNotIn("CALL_OF_THE_MUMMY", read_text(generated))

    def test_popup_is_approved_text(self):
        card = next(c for c in json.loads(read_text(CARD_DATA))["cards"] if c.get("card_const") == "CALL_OF_THE_MUMMY")
        self.assertEqual(card["description"]["pages"], MUMMY_POPUP)
        self.assertEqual(card["effect_texts"]["popup_1"], MUMMY_POPUP)

    def test_triage_and_missing_blocks(self):
        row = _triage_row("CALL_OF_THE_MUMMY")
        self.assertEqual(row["status"], "CONVERTED")
        self.assertEqual(row["batch"], "PG35")
        missing = json.loads(read_text(MISSING))
        self.assertFalse([c for c in missing["cards"] if c.get("cardId") == "CALL_OF_THE_MUMMY"])
        self.assertTrue([b for b in missing["built"] if b.get("block") == "SK_REQUIRE no_own_monster"])

    def test_notes_cover_both_rows(self):
        notes = json.loads(read_text(NOTES))["notes"]["CALL_OF_THE_MUMMY"]
        self.assertEqual(sorted(n["entry"] for n in notes), ["ACTIVATE", "SPELL_IGNITION"])

    def test_doc_mentions_pg35_and_u16(self):
        doc = read_text(DOC)
        self.assertIn("### PG35:", doc)
        self.assertNotIn("skip_to_duel_layout` is a `u8`", doc)


class DeferredCardsTests(unittest.TestCase):
    def test_legacy_kept_and_triage_deferred(self):
        for const, paths in DEFERRED_LEGACY.items():
            for rel in paths:
                self.assertTrue((ROOT / rel).exists(), f"{const} legacy file {rel} must stay")
            row = _triage_row(const)
            self.assertEqual(row["status"], "DEFERRED", const)
            self.assertEqual(row["batch"], "PG35", const)
            self.assertTrue(row["missing"], const)


class Pg35LayoutTests(unittest.TestCase):
    def test_layouts_present_after_256(self):
        symbols = mechanics_symbols()
        layouts = read_text(LAYOUTS_C)
        for name in PG35_LAYOUTS:
            symbol = "sScreenshotLayout_" + name
            self.assertIn(symbol, symbols)
            self.assertGreaterEqual(symbols.index(symbol), 256, name)
            self.assertRegex(layouts, r"sScreenshotLayout_%s APPEND_RODATA" % re.escape(name))


if __name__ == "__main__":
    unittest.main()
