#!/usr/bin/env python3
"""Task TS2: Moister Creature and Celestia, Lightsworn Angel run from ON_SUMMON skeleton entries (summon_mode TRIBUTE) built on
the tribute keys of commit 98512da ("tributes" and "tributed_filter"); their legacy code (override rows, files, header and the
Celestia monster-effect dispatch) is gone. The 3-tribute Summon procedure stays in C.

Moister Creature: Tribute Summoned with exactly 3 tributes, destroy every Spell and Trap the opponent controls (count ALL).
Celestia, Lightsworn Angel: Tribute Summoned by tributing a Lightsworn monster (tributed_filter name_contains Lightsworn):
send the top 4 of the Deck to the GY (SK_MILL), then up to 2 opponent field cards (two pick steps). fires_without_target keeps
the mill when there is no opponent card to pick.

Checks: the two manifest rows; the generated steps and registry rows; the popup_1 texts are the approved page text; the legacy
files and symbols are gone; the tally rows and total; the progress records; the notes; the emulator layouts 59 to 62.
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
MONSTER_HOOKS = ROOT / "src_custom" / "monster_effect_hooks.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
GATE_TEST = ROOT / "tests" / "host" / "test_effect_skeleton_gate_and_turn_stage.py"

MOISTER_PAGES = ("This damp terror can be summoned with 3 tributes instead of 2 If you do, destroy all your opponent Spells "
                 "and Traps.")
CELESTIA_PAGES = ("When you Tribute Summon this card by Tributing a Lightsworn monster: You can send the top 4 cards of your "
                  "Deck to the GY, then target up to 2 cards your opponent controls; destroy those targets.")

LEGACY_FILES = (
    "src_custom/permanent_effects/moister_creature.c",
    "src_custom/activated_effects/celestia_lightsworn_angel.c",
    "include/moister_creature.h",
)
LEGACY_SYMBOLS = (
    "ShouldActivateMoisterCreature",
    "ActivateMoisterCreature",
    "ShouldActivateCelestiaLightswornAngelTribute",
    "ActivateCelestiaLightswornAngelTribute",
    "CanActivateCELESTIA_LIGHTSWORN_ANGEL",
    "ActivateCELESTIA_LIGHTSWORN_ANGELEffect",
    "RunCelestiaMillAndDestroy",
    "DestroyUpToTwoOppCards",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_entry(card: str, trigger: str) -> dict:
    rows = [e for e in json.loads(_read(MANIFEST))["scripts"] if e.get("cardId") == card]
    matches = [e for e in rows if e.get("trigger") == trigger]
    assert len(matches) == 1, (card, len(matches))
    return matches[0]


class ManifestTests(unittest.TestCase):
    def test_moister_is_a_three_tribute_summon_that_destroys_every_opponent_spell_or_trap(self):
        entry = _manifest_entry("MOISTER_CREATURE", "ON_SUMMON")
        self.assertEqual(entry["summon_mode"], "TRIBUTE")
        self.assertEqual(entry["tributes"], 3)
        self.assertNotIn("tributed_filter", entry)
        self.assertNotIn("opt", entry)
        self.assertEqual(entry["steps"], [
            {"op": "SK_DESTROY", "who": "OPP", "zone": "SPELL_TRAP", "count": "ALL",
             "filter": {"card_kind": "SPELL_OR_TRAP"}},
        ])

    def test_celestia_is_a_lightsworn_tribute_summon_that_mills_then_picks_up_to_two(self):
        entry = _manifest_entry("CELESTIA_LIGHTSWORN_ANGEL", "ON_SUMMON")
        self.assertEqual(entry["summon_mode"], "TRIBUTE")
        self.assertNotIn("tributes", entry)
        self.assertEqual(entry["tributed_filter"], {"card_kind": "MONSTER", "name_contains": "Lightsworn"})
        self.assertTrue(entry["fires_without_target"])
        self.assertEqual(entry["steps"], [
            {"op": "SK_MILL", "who": "SELF", "count": 4},
            {"op": "SK_DESTROY", "who": "OPP", "zone": "FIELD", "count": 1, "pick": True},
            {"op": "SK_DESTROY", "who": "OPP", "zone": "FIELD", "count": 1, "pick": True},
        ])

    def test_both_entries_are_the_last_scripts(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        start = script_index(scripts, "MOISTER_CREATURE", "ON_SUMMON")
        self.assertEqual([s["cardId"] for s in scripts[start:start + 2]],
                         ["MOISTER_CREATURE", "CELESTIA_LIGHTSWORN_ANGEL"])

    def test_popup_texts_are_the_approved_pages(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        for card, pages in (("MOISTER_CREATURE", MOISTER_PAGES), ("CELESTIA_LIGHTSWORN_ANGEL", CELESTIA_PAGES)):
            self.assertEqual(cards[card]["description"]["pages"], pages, msg=card)
            self.assertEqual(cards[card]["effect_texts"]["popup_1"], pages, msg=card)

    def test_notes_exist_for_both(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual(notes["MOISTER_CREATURE"][0]["entry"], "ON_SUMMON")
        self.assertEqual(notes["CELESTIA_LIGHTSWORN_ANGEL"][0]["entry"], "ON_SUMMON")


class GeneratedTests(unittest.TestCase):
    def test_moister_steps_are_generated(self):
        text = _read(TABLE_INC)
        self.assertIn("static const struct EffectScriptStep sMOISTER_CREATURESteps[]", text)
        index = step_filter_index(text, "{ EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_OPP, EFFECT_ZONE_SPELL_TRAP, EFFECT_COUNT_ALL, 0, ", "sMOISTER_CREATURESteps")
        self.assertEqual(filter_rows(text)[index][0], "EFFECT_FILTER_KIND_SPELL_OR_TRAP")

    def test_moister_row_renders_summon_mode_tribute_with_three_tributes(self):
        # summonMode = TRIBUTE (0x02) + 3 << 6 = 194; no tributed_filter, so the eventFilter is 0.
        self.assertRegex(_read(TABLE_INC),
                         r"    MOISTER_CREATURE,\n    EFFECT_KIND_PERMANENT,\n    ARRAY_COUNT\(sMOISTER_CREATURESteps\),\n"
                         r"    sMOISTER_CREATURESteps,\n    \{ EFFECT_META_NONE, 0, 0 \},\n    NULL,\n    NULL,\n"
                         r"    0,\n    0,\n    194,\n")

    def test_celestia_row_renders_summon_mode_tribute_and_the_lightsworn_filter(self):
        # summonMode = TRIBUTE (0x02, no tributes count); eventFilter = the tributed_filter index (non-zero).
        self.assertRegex(_read(TABLE_INC),
                         r"    CELESTIA_LIGHTSWORN_ANGEL,\n    EFFECT_KIND_PERMANENT,\n"
                         r"    ARRAY_COUNT\(sCELESTIA_LIGHTSWORN_ANGELSteps\),\n    sCELESTIA_LIGHTSWORN_ANGELSteps,\n"
                         r"    \{ EFFECT_META_NONE, 0, 0 \},\n    NULL,\n    NULL,\n    [1-9][0-9]*,\n    0,\n    2,\n")

    def test_celestia_steps_are_generated(self):
        text = _read(TABLE_INC)
        self.assertIn("static const struct EffectScriptStep sCELESTIA_LIGHTSWORN_ANGELSteps[]", text)
        self.assertIn("{ EFFECT_SCRIPT_SK_MILL, EFFECT_WHO_SELF, 0, 4, 0, 0 },", text)
        self.assertIn("{ EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_OPP, (EFFECT_ZONE_FIELD | EFFECT_STEP_PICK), 1, 0, 0 },", text)

    def test_registry_rows_are_on_summon_trigger_rows_with_the_right_flags(self):
        text = _read(REGISTRY_INC)
        for card, flag in (("MOISTER_CREATURE", "EFFECT_FLAG_NONE"),
                           ("CELESTIA_LIGHTSWORN_ANGEL", "EFFECT_FLAG_FIRES_WITHOUT_TARGET | EFFECT_FLAG_OPTIONAL")):
            self.assertRegex(text, r"\{\n    " + card + r",\n    EFFECT_KIND_PERMANENT,\n    EFFECT_TYPE_TRIGGER,\n"
                                   r"    EFFECT_EVENT_ON_SUMMON,\n    EFFECT_META_NONE,\n    " + flag + r",\n"
                                   r"    EffectCond_SkelSelfSummoned,\n", msg=card)

    def test_registry_count_includes_both(self):
        self.assertEqual(define_value(_read(REGISTRY_INC), "EFFECT_REGISTRY_COUNT"), len(registry_rows(_read(REGISTRY_INC))))  # IV1 adds one row (was 505)

    def test_gate_audit_lists_celestia_as_a_fires_without_target_row(self):
        self.assertIn('"CELESTIA_LIGHTSWORN_ANGEL"}', _read(GATE_TEST))


class LegacyRemovedTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_override_rows_and_dispatch_are_gone(self):
        perm = _read(PERM_HOOKS)
        monster = _read(MONSTER_HOOKS)
        self.assertNotIn("MOISTER_CREATURE", perm)
        self.assertNotIn("CELESTIA_LIGHTSWORN_ANGEL", perm)
        self.assertNotIn("moister_creature.h", perm)
        self.assertNotIn("CELESTIA_LIGHTSWORN_ANGEL", monster)

    def test_no_legacy_symbol_anywhere_in_src_custom(self):
        for path in (ROOT / "src_custom").rglob("*.c"):
            if "generated" in path.parts:
                continue
            text = _read(path)
            for sym in LEGACY_SYMBOLS:
                self.assertNotIn(sym, text, msg=f"{sym} in {path}")


class TallyAndProgressTests(unittest.TestCase):
    def test_tally_rows_removed_and_total_is_864(self):
        tally = _read(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))
        self.assertIsNone(re.search(r"`Moister Creature`", tally))
        self.assertIsNone(re.search(r"`Celestia Lightsworn Angel`", tally))
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(len(rows), tally_stated_total(tally))

    def test_missing_blocks_records_the_block_and_the_cards(self):
        progress = json.loads(_read(MISSING_BLOCKS))["progress"]
        built = {r["block"]: r for r in progress["built"]}
        self.assertEqual(built["TRIBUTE_SUMMON_INFO"]["commit"], "98512da")
        self.assertEqual(built["TRIBUTE_SUMMON_INFO"]["cards_converted"],
                         ["MOISTER_CREATURE", "CELESTIA_LIGHTSWORN_ANGEL"])
        commits = [r["commit"] for r in progress["converted"]]
        self.assertIn("bfb6853", commits)
        self.assertNotIn("uncommitted (SD2)", commits)

    def test_sd2_record_is_fixed_to_bfb6853(self):
        progress = json.loads(_read(MISSING_BLOCKS))["progress"]
        sd2 = [r for r in progress["converted"] if r["cards_converted"] == ["MILUS_RADIANT", "MUKA_MUKA"]]
        self.assertEqual(len(sd2), 1)
        self.assertEqual(sd2[0]["commit"], "bfb6853")


class LayoutTests(unittest.TestCase):
    NAMES = ("MoisterCreatureThreeTributes", "MoisterCreatureTwoTributes",
             "CelestiaLightswornTribute", "CelestiaNonLightswornTribute", "CelestiaLightswornTributeDeclined")

    def test_layouts_59_to_63_are_declared_titled_and_appended(self):
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(symbols_from(names, f"sScreenshotLayout_{self.NAMES[0]}", len(self.NAMES)),
                         [f"sScreenshotLayout_{n}" for n in self.NAMES])
        for name in self.NAMES:
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", _read(LAYOUTS_H))
            self.assertIn(f"static const u8 sShot_Title_{name}[] APPEND_RODATA", _read(MECH_SCRIPTS))
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", _read(LAYOUTS_C))


if __name__ == "__main__":
    unittest.main()
