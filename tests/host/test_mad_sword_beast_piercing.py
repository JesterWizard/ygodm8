#!/usr/bin/env python3
"""Task PG1: Mad Sword Beast is a RULE row with PIERCING (tools/effect_scripts_manifest.json), not bespoke C.

The engine rule is read by ApplySimplePiercersBattleEffect (src_custom/battle_effects/simple_piercers.c). It runs only for
battle action ids 2 and 5, which SetAttackAction (src/duel/code_803F02C.c) sets when the defender isDefending, so the piercing
is for attacks on a Defense Position monster and never for an Attack Position one. The damage is ATK minus DEF, dealt only when
the defender goes to the GY. The legacy src_custom/battle_effects/mad_sword_beast.c ran the same rule and was removed: running both
would pierce twice.

Checks: the manifest row and the notes; the popup and description texts are the approved page text; the legacy files and
symbols are gone; the battle hook has one piercing call and no Mad Sword Beast call; the registry rule row and its count; the
tally row and total; the progress and triage records; the emulator layout 70 (Mad Sword Beast attacks a Defense Position Kuriboh).
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    define_value,
    layout_number,
    rule_rows,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
HOOKS = ROOT / "src_custom" / "battle_damage_hooks.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
PREGX = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
SIMPLE_PIERCERS = ROOT / "src_custom" / "battle_effects" / "simple_piercers.c"

PAGES = "If this card attacks a Defense Position monster, inflict piercing battle damage."
LEGACY_FILES = (
    "src_custom/battle_effects/mad_sword_beast.c",
    "include/mad_sword_beast.h",
)
LEGACY_SYMBOLS = ("ApplyMadSwordBeastBattleEffect", "ApplyMadSwordBeastPiercingDamage", "mad_sword_beast.h")
LAYOUT_NAME = "MadSwordBeastPiercing"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


class ManifestAndNotesTests(unittest.TestCase):
    def test_one_rule_row_with_piercing_and_nothing_else(self):
        rows = [e for e in json.loads(_read(MANIFEST))["scripts"] if e.get("cardId") == "MAD_SWORD_BEAST"]
        self.assertEqual(rows, [{"cardId": "MAD_SWORD_BEAST", "trigger": "RULE", "rules": ["PIERCING"]}])

    def test_notes_has_a_rule_entry(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([n["entry"] for n in notes["MAD_SWORD_BEAST"]], ["RULE"])

    def test_popup_and_description_are_the_approved_pages(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        card = cards["MAD_SWORD_BEAST"]
        self.assertEqual(card["description"]["pages"], PAGES)
        self.assertEqual(card["effect_texts"]["popup_1"], PAGES)
        self.assertEqual((card["atk"], card["def"]), (1400, 1200))


class LegacyRemovedTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_hook_has_no_mad_sword_beast_call_or_include(self):
        text = _read(HOOKS)
        for sym in LEGACY_SYMBOLS:
            self.assertNotIn(sym, text, msg=sym)

    def test_piercing_is_applied_once_by_the_engine(self):
        text = _read(HOOKS)
        self.assertEqual(text.count("ApplySimplePiercersBattleEffect();"), 1)

    def test_no_legacy_symbol_anywhere_in_src_custom_or_include(self):
        for base in (ROOT / "src_custom", ROOT / "include"):
            for path in base.rglob("*"):
                if path.suffix not in (".c", ".h", ".inc") or "generated" in path.parts:
                    continue
                text = _read(path)
                for sym in LEGACY_SYMBOLS:
                    self.assertNotIn(sym, text, msg=f"{sym} in {path}")

    def test_engine_piercing_is_only_for_defending_monster_actions(self):
        text = _read(SIMPLE_PIERCERS)
        self.assertIn("if (sActionData.id == 2", text)
        self.assertIn("if (sActionData.id == 5", text)
        self.assertNotIn("sActionData.id == 1", text)


class GeneratedAndTallyTests(unittest.TestCase):
    def test_registry_has_the_piercing_rule_row(self):
        text = _read(REGISTRY_INC)
        self.assertIn("  { MAD_SWORD_BEAST, EFFECT_RULE_PIERCING, 0, 0 },", text)
        self.assertEqual(text.count("MAD_SWORD_BEAST"), 1, "only the sEffectRuleRows row may name the card")
        self.assertEqual(define_value(text, "EFFECT_RULE_ROW_COUNT"), len(rule_rows(text)))

    def test_tally_row_removed_and_total_is_862(self):
        tally = _read(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))
        self.assertIsNone(re.search(r"`Mad Sword Beast`", tally))
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(len(rows), tally_stated_total(tally))


class ProgressTests(unittest.TestCase):
    def test_missing_blocks_records_the_conversion(self):
        progress = json.loads(_read(MISSING_BLOCKS))["progress"]
        pg1 = [r for r in progress["converted"] if r["cards_converted"] == ["MAD_SWORD_BEAST"]]
        self.assertEqual(len(pg1), 1)
        self.assertEqual(pg1[0]["commit"], "uncommitted (PG1)")

    def test_pregx_triage_is_converted_in_batch_pg1(self):
        rows = [r for r in json.loads(_read(PREGX)) if r.get("const") == "MAD_SWORD_BEAST"]
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["status"], "CONVERTED")
        self.assertEqual(row["batch"], "PG1")
        self.assertEqual(row["commit"], "PG1")
        self.assertIsNone(row["missing"])
        self.assertEqual(row["deviation"], "none")


class LayoutTests(unittest.TestCase):
    def test_layout_70_is_declared_titled_and_appended_last(self):
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(layout_number(f"sScreenshotLayout_{LAYOUT_NAME}", names), 70)
        self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{LAYOUT_NAME};", _read(LAYOUTS_H))
        self.assertIn(f"static const u8 sShot_Title_{LAYOUT_NAME}[] APPEND_RODATA", _read(MECH_SCRIPTS))
        self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{LAYOUT_NAME} APPEND_RODATA", _read(LAYOUTS_C))

    def test_layout_has_mad_sword_beast_attacking_a_defense_position_kuriboh(self):
        text = _read(LAYOUTS_C)
        start = text.index(f"const struct TimedDuelLayout sScreenshotLayout_{LAYOUT_NAME} APPEND_RODATA")
        body = text[start:text.index("};", start)]
        self.assertIn("{ TD_ATK(MAD_SWORD_BEAST), TD_EMPTY", body)
        self.assertIn("{ TD_DEF(KURIBOH), TD_EMPTY", body)
        self.assertIn("8000,\n  8000,", body)  # both LP start at 8000, so the opponent reads 8000 - (1400 - 200) = 6800


if __name__ == "__main__":
    unittest.main()
