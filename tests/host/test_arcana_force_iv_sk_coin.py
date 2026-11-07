#!/usr/bin/env python3
"""Task LB1: Arcana Force IV - The Emperor runs from an ON_SUMMON skeleton entry (SK_COIN heads/tails, two SK_STAT_DELTA
LASTING steps). Its legacy permanent-effect code (override row, file, and the case in arcana_force_coin.c) is gone.

Arcana Force IV: "When this card is Summoned, toss a coin: Heads: All Arcana Force monsters you control gain 500 ATK. Tails: All
Arcana Force monsters you control lose 500 ATK." The toss is a summon coin, so Light Barrier can choose its result (see
test_light_barrier_summon_coin.py). DEF is unchanged.

Checks: the manifest row; the generated steps and registry row; the popup_1 text is the approved text; the legacy code is gone;
the notes, tally and progress records; the debug layouts 64 to 67 are declared, titled and appended.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import filter_name, filter_rows, step_filter_index  # noqa: E402
from tests.host.layout_helpers import (  # noqa: E402
    symbols_from,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
PERM_HOOKS = ROOT / "src_custom" / "permanent_effect_hooks.c"
COIN_C = ROOT / "src_custom" / "permanent_effects" / "arcana_force_coin.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"

IV_PAGES = ("When this card is Summoned, toss a coin: Heads: All Arcana Force monsters you control gain 500 ATK. "
            "Tails: All Arcana Force monsters you control lose 500 ATK.")

LEGACY_FILE = "src_custom/permanent_effects/arcana_force_iv_the_emperor.c"
LEGACY_SYMBOLS = (
    "ShouldActivateARCANA_FORCE_IV_THE_EMPEROR",
    "ActivateARCANA_FORCE_IV_THE_EMPEROR",
    "ApplyCoinToArcanaForceMonsters",
)

IV_FILTER = {"card_kind": "MONSTER", "name_contains": "Arcana Force"}


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _iv_entry() -> dict:
    rows = [e for e in json.loads(_read(MANIFEST))["scripts"] if e.get("cardId") == "ARCANA_FORCE_IV_THE_EMPEROR"]
    assert len(rows) == 1, len(rows)
    return rows[0]


class ManifestTests(unittest.TestCase):
    def test_iv_is_one_on_summon_row_with_a_coin_and_two_atk_steps(self):
        entry = _iv_entry()
        self.assertEqual(entry["trigger"], "ON_SUMMON")
        self.assertNotIn("summon_mode", entry)  # any summon
        self.assertEqual(entry["steps"], [
            {"op": "SK_COIN", "heads": 1, "tails": 1},
            {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "LASTING", "who": "SELF", "filter": IV_FILTER},
            {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -500, "mode": "LASTING", "who": "SELF", "filter": IV_FILTER},
        ])

    def test_popup_text_is_the_approved_text(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        card = cards["ARCANA_FORCE_IV_THE_EMPEROR"]
        self.assertEqual(card["description"]["pages"], IV_PAGES)
        self.assertEqual(card["effect_texts"]["popup_1"], IV_PAGES)

    def test_notes_exist_for_iv(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual(notes["ARCANA_FORCE_IV_THE_EMPEROR"][0]["entry"], "ON_SUMMON")


class GeneratedTests(unittest.TestCase):
    def test_iv_steps_are_generated(self):
        text = _read(TABLE_INC)
        self.assertIn("static const struct EffectScriptStep sARCANA_FORCE_IV_THE_EMPERORSteps[]", text)
        self.assertIn("{ EFFECT_SCRIPT_SK_COIN, 1, 0, 0, 0, 0 },", text)  # tails 1 step, heads 1 step (a1 = 0)
        # The filter is found by its content (a MONSTER filter named "Arcana Force"), not by its table number.
        for sign in ("500", "-500"):
            index = step_filter_index(text, "{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_SELF, EFFECT_STAT_DELTA_ATK | "
                                            "EFFECT_STAT_DELTA_LASTING, 0, %s, " % sign,
                                            "sARCANA_FORCE_IV_THE_EMPERORSteps")
            row = filter_rows(text)[index]
            self.assertEqual(row[0], "EFFECT_FILTER_KIND_MONSTER")
            self.assertEqual(filter_name(text, row), "Arcana Force")

    def test_iv_registry_row_is_an_on_summon_trigger(self):
        text = _read(REGISTRY_INC)
        self.assertRegex(text, r"\{\n    ARCANA_FORCE_IV_THE_EMPEROR,\n    EFFECT_KIND_PERMANENT,\n    EFFECT_TYPE_TRIGGER,\n"
                               r"    EFFECT_EVENT_ON_SUMMON,\n")


class LegacyRemovedTests(unittest.TestCase):
    def test_legacy_file_is_gone(self):
        self.assertFalse((ROOT / LEGACY_FILE).exists(), msg=LEGACY_FILE)

    def test_no_legacy_override_row_or_symbol(self):
        text = _read(PERM_HOOKS)
        self.assertNotIn("ARCANA_FORCE_IV_THE_EMPEROR", text)
        for sym in LEGACY_SYMBOLS:
            self.assertNotIn(sym, text, msg=sym)

    def test_no_iv_case_in_the_coin_file(self):
        text = _read(COIN_C)
        self.assertNotIn("ARCANA_FORCE_IV_THE_EMPEROR", text)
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
    def test_tally_row_removed(self):
        tally = _read(TALLY_MD)
        self.assertIsNone(re.search(r"`Arcana Force Iv The Emperor`", tally))

    def test_missing_blocks_progress_records_iv_and_the_ts2_commit(self):
        progress = json.loads(_read(MISSING_BLOCKS))["progress"]
        converted = {c: r for r in progress["converted"] for c in r["cards_converted"]}
        self.assertEqual(converted["ARCANA_FORCE_IV_THE_EMPEROR"]["commit"], "uncommitted (LB1)")
        commits = [r["commit"] for r in progress["converted"]]
        self.assertNotIn("uncommitted (TS2)", commits)
        self.assertIn("b42bd7f", commits)


class LayoutTests(unittest.TestCase):
    def test_layouts_64_to_69_are_declared_titled_and_appended(self):
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        # OPT2 appends layouts 68 (Red Gadget optional) and 69 (Cyber Phoenix optional on an AI attack) after layout 67.
        self.assertEqual(symbols_from(names, "sScreenshotLayout_ArcanaForceIvLightBarrierNone", 6), [
            "sScreenshotLayout_ArcanaForceIvLightBarrierNone",
            "sScreenshotLayout_ArcanaForceIvLightBarrier",
            "sScreenshotLayout_ArcanaForceIvLightBarrierHeads",
            "sScreenshotLayout_ArcanaForceILightBarrier",
            "sScreenshotLayout_RedGadgetOptional",
            "sScreenshotLayout_CyberPhoenixOptionalAi",
        ])
        for name in ("ArcanaForceIvLightBarrierNone", "ArcanaForceIvLightBarrier",
                     "ArcanaForceIvLightBarrierHeads", "ArcanaForceILightBarrier",
                     "RedGadgetOptional", "CyberPhoenixOptionalAi"):
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", _read(LAYOUTS_H))
            self.assertIn(f"static const u8 sShot_Title_{name}[] APPEND_RODATA", _read(MECH_SCRIPTS))
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", _read(LAYOUTS_C))


if __name__ == "__main__":
    unittest.main()
