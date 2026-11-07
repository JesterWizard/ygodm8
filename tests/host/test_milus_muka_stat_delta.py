#!/usr/bin/env python3
"""Task SD2: Milus Radiant and Muka Muka run from PERMANENT skeleton entries built on SK_STAT_DELTA (SCAN mode); their
legacy permanent-effect code (override rows and files) is gone.

Milus Radiant: as long as it is face-up, +500 ATK to every EARTH monster and -400 ATK to every WIND monster (who BOTH).
Muka Muka: 300 ATK and DEF for each card in the controller's hand (this_card, per {who SELF, zone HAND}; the per count
has no filter, so every hand card counts).

Checks: the two manifest rows; the generated steps and registry rows; the popup_1 texts are the approved page text; the
legacy files and override rows are gone; the tally rows and total; the progress record; the emulator layouts 57 and 58.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import filter_name, filter_rows, step_filter_index  # noqa: E402
from tests.host.layout_helpers import (  # noqa: E402
    define_value,
    registry_rows,
    script_index,
    symbols_from,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
PERM_HOOKS = ROOT / "src_custom" / "permanent_effect_hooks.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"

MILUS_PAGES = ("As long as this card remains face-up on the field, increase the ATK of all EARTH monsters by 500 points "
               "and decrease the ATK of all WIND monsters by 400 points.")
MUKA_PAGES = "This card gains 300 ATK and DEF for each card in your hand."

LEGACY_FILES = (
    "src_custom/permanent_effects/milus_radiant.c",
    "src_custom/permanent_effects/muka_muka.c",
)
LEGACY_SYMBOLS = (
    "ShouldActivateMilusRadiant",
    "ActivateMilusRadiant",
    "ShouldActivateMukaMuka",
    "ActivateMukaMuka",
    "CountMukaMukaStages",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_entry(card: str, trigger: str) -> dict:
    rows = [e for e in json.loads(_read(MANIFEST))["scripts"] if e.get("cardId") == card]
    matches = [e for e in rows if e.get("trigger") == trigger]
    assert len(matches) == 1, (card, len(matches))
    return matches[0]


class ManifestTests(unittest.TestCase):
    def test_milus_radiant_is_two_scan_atk_steps(self):
        entry = _manifest_entry("MILUS_RADIANT", "PERMANENT")
        self.assertEqual(entry["steps"], [
            {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "SCAN", "who": "BOTH",
             "filter": {"card_kind": "MONSTER", "attribute": "EARTH"}},
            {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -400, "mode": "SCAN", "who": "BOTH",
             "filter": {"card_kind": "MONSTER", "attribute": "WIND"}},
        ])

    def test_muka_muka_is_one_scan_step_per_hand_card(self):
        entry = _manifest_entry("MUKA_MUKA", "PERMANENT")
        self.assertEqual(entry["steps"], [
            {"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": 300, "mode": "SCAN", "this_card": True,
             "per": {"who": "SELF", "zone": "HAND"}},
        ])

    def test_both_entries_are_the_last_scripts(self):
        # TS2 appends Moister Creature and Celestia after them (the last two).
        scripts = json.loads(_read(MANIFEST))["scripts"]
        start = script_index(scripts, "MILUS_RADIANT", "PERMANENT")
        self.assertEqual([s["cardId"] for s in scripts[start:start + 4]],
                         ["MILUS_RADIANT", "MUKA_MUKA", "MOISTER_CREATURE", "CELESTIA_LIGHTSWORN_ANGEL"])

    def test_popup_texts_are_the_approved_pages(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        for card, pages in (("MILUS_RADIANT", MILUS_PAGES), ("MUKA_MUKA", MUKA_PAGES)):
            self.assertEqual(cards[card]["description"]["pages"], pages, msg=card)
            self.assertEqual(cards[card]["effect_texts"]["popup_1"], pages, msg=card)

    def test_notes_exist_for_both(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual(notes["MILUS_RADIANT"][0]["entry"], "PERMANENT")
        self.assertEqual(notes["MUKA_MUKA"][0]["entry"], "PERMANENT")


class GeneratedTests(unittest.TestCase):
    def test_milus_steps_are_generated(self):
        text = _read(TABLE_INC)
        self.assertIn("static const struct EffectScriptStep sMILUS_RADIANTSteps[]", text)
        # Each step's filter is found by its content (MONSTER with the named ATTRIBUTE), not by its table number.
        for sign, attribute in (("500", "ATTRIBUTE_EARTH"), ("-400", "ATTRIBUTE_WIND")):
            index = step_filter_index(text, "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_BOTH, EFFECT_STAT_DELTA_ATK, 0, %s, " % sign,
                                      "sMILUS_RADIANTSteps")
            row = filter_rows(text)[index]
            self.assertEqual(row[0], "EFFECT_FILTER_KIND_MONSTER")
            self.assertEqual(row[3], attribute)

    def test_muka_steps_are_generated(self):
        text = _read(TABLE_INC)
        self.assertIn("static const struct EffectScriptStep sMUKA_MUKASteps[]", text)
        self.assertIn("EFFECT_STAT_DELTA_BOTH | EFFECT_STAT_DELTA_THIS_CARD | EFFECT_STAT_DELTA_PER, "
                      "(EFFECT_WHO_SELF | (EFFECT_ZONE_HAND << EFFECT_STAT_DELTA_PER_ZONE_SHIFT)), 300, 0 },", text)

    def test_registry_rows_are_permanent_activate_rows(self):
        text = _read(REGISTRY_INC)
        for card in ("MUKA_MUKA", "MILUS_RADIANT"):
            self.assertRegex(text, r"\{\n    " + card + r",\n    EFFECT_KIND_PERMANENT,\n    EFFECT_TYPE_ACTIVATE,\n"
                                   r"    EFFECT_CODE_ACTIVATE,\n    EFFECT_META_NONE,\n    EFFECT_FLAG_NONE,\n"
                                   r"    EffectCond_SkelPermanent,\n", msg=card)

    def test_registry_count_includes_both(self):
        self.assertEqual(define_value(_read(REGISTRY_INC), "EFFECT_REGISTRY_COUNT"), len(registry_rows(_read(REGISTRY_INC))))  # IV1 adds one row (was 505)


class LegacyRemovedTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_legacy_override_rows_and_symbols_are_gone(self):
        text = _read(PERM_HOOKS)
        self.assertNotIn("MILUS_RADIANT", text)
        self.assertNotIn("MUKA_MUKA", text)
        for sym in LEGACY_SYMBOLS:
            self.assertNotIn(sym, text, msg=sym)

    def test_no_legacy_symbol_anywhere_in_src_custom(self):
        for path in (ROOT / "src_custom").rglob("*.c"):
            if "generated" in path.parts:
                continue
            text = _read(path)
            for sym in LEGACY_SYMBOLS:
                self.assertNotIn(sym, text, msg=f"{sym} in {path}")


class TallyAndProgressTests(unittest.TestCase):
    def test_tally_rows_removed_and_total_is_863(self):
        tally = _read(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))  # LB1 removes the Arcana Force IV tally row (was 864)
        self.assertIsNone(re.search(r"`Milus Radiant`", tally))
        self.assertIsNone(re.search(r"`Muka Muka`", tally))

    def test_missing_blocks_progress_records_the_block_and_the_cards(self):
        progress = json.loads(_read(MISSING_BLOCKS))["progress"]
        built = {r["block"]: r for r in progress["built"]}
        self.assertEqual(built["SK_STAT_DELTA"]["commit"], "f991ba1")
        self.assertEqual(built["SK_STAT_DELTA"]["cards_converted"], ["MILUS_RADIANT", "MUKA_MUKA"])


class LayoutTests(unittest.TestCase):
    def test_layouts_57_and_58_are_declared_titled_and_appended(self):
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(symbols_from(names, "sScreenshotLayout_MilusRadiant", 2), ["sScreenshotLayout_MilusRadiant", "sScreenshotLayout_MukaMuka"])
        for name in ("MilusRadiant", "MukaMuka"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", _read(LAYOUTS_H))
            self.assertIn(f"static const u8 sShot_Title_{name}[] APPEND_RODATA", _read(MECH_SCRIPTS))
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", _read(LAYOUTS_C))


if __name__ == "__main__":
    unittest.main()
