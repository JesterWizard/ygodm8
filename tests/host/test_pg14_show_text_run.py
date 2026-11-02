#!/usr/bin/env python3
"""PG14: a SHOW_TEXT step does not end a script run. The PG13 "no draw" for Precious Cards From Beyond was the run waiting
on the activation popup (RunStep returns when the popup closes). Grep-level checks on the loop's break conditions, the
SHOW_TEXT handler, the generated Precious rows and the records. No counts and no end positions."""

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
SCRIPTS = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
TABLE = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
DOC = ROOT / "documentation" / "effect-data-system.md"


def _read(path):
    return path.read_text(encoding="utf-8")


def _run_body():
    source = _read(SCRIPTS)
    start = source.index("u8 EffectScript_RunAsCancellable(")
    end = source.index("u8 EffectScript_RunAs(", start)
    return source[start:end]


def _show_text_case():
    source = _read(SCRIPTS)
    start = source.index("  case EFFECT_SCRIPT_SHOW_TEXT:")
    end = source.index("  case EFFECT_SCRIPT_DRAW:", start)
    return source[start:end]


class Pg14ShowTextRunTest(unittest.TestCase):
    def test_show_text_case_only_returns_ok_or_duel_over(self):
        case = _show_text_case()
        self.assertIn("Duel_ShowEffectText(script->cardId);", case)
        self.assertIn("return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_OK;", case)
        self.assertNotIn("CANCELLED", case)
        self.assertNotIn("BLOCKED", case)
        self.assertNotIn("NO_TARGET", case)

    def test_show_text_helper_returns_void_and_has_no_stop_result(self):
        source = _read(ROOT / "src_custom" / "duel_helpers.c")
        start = source.index("void Duel_ShowEffectText(u16 cardId)")
        body = source[start:start + 260]
        self.assertTrue(body.startswith("void Duel_ShowEffectText(u16 cardId)"))
        self.assertIn("if (gHideEffectText)", body)
        self.assertIn("ActivateCardEffectText();", body)

    def test_loop_breaks_only_on_end_blocked_duel_over_or_activated_cancel(self):
        body = _run_body()
        # The loop: END, the activated cancel, BLOCKED and DUEL_OVER / IsDuelOver are the only breaks.
        loop_start = body.index("for (i = 0; i < script->stepCount; i++)")
        loop = body[loop_start:body.index("  if (cancelled) {", loop_start)]
        self.assertGreaterEqual(loop.count("break;"), 4, msg=loop)
        self.assertIn("script->steps[i].op == EFFECT_SCRIPT_END", loop)
        self.assertIn("script->kind == EFFECT_KIND_ACTIVATED", loop)
        self.assertIn("result == DUEL_ACTION_BLOCKED", loop)
        self.assertIn("result == DUEL_ACTION_DUEL_OVER || IsDuelOver() == TRUE", loop)
        # No break on the SHOW_TEXT op or on a generic non-OK result.
        self.assertNotIn("EFFECT_SCRIPT_SHOW_TEXT", loop)
        self.assertNotIn("result != DUEL_ACTION_OK", loop)

    def test_cancel_only_stops_an_activated_run(self):
        body = _run_body()
        self.assertIn("if (result == DUEL_ACTION_CANCELLED) {", body)
        cancel = body[body.index("if (result == DUEL_ACTION_CANCELLED) {"):]
        cancel = cancel[:cancel.index("if (result == DUEL_ACTION_BLOCKED)")]
        self.assertIn("if (script->kind == EFFECT_KIND_ACTIVATED) {", cancel)
        self.assertIn("result = DUEL_ACTION_NO_TARGET;", cancel)

    def test_precious_summon_row_has_the_default_show_text_then_the_draw(self):
        rows = [r for r in json.loads(_read(MANIFEST))["scripts"]
                if r["cardId"] == "PRECIOUS_CARDS_FROM_BEYOND" and r["trigger"] == "ON_MY_SUMMON"]
        self.assertEqual(len(rows), 1)
        self.assertNotIn("show_text", rows[0])
        table = _read(TABLE)
        start = table.index("static const struct EffectScriptStep sPRECIOUS_CARDS_FROM_BEYOND_2Steps[]")
        block = table[start:table.index("};", start)]
        self.assertIn("{ EFFECT_SCRIPT_SHOW_TEXT, 0, 0, 0, 0, 0 },", block)
        self.assertLess(block.index("EFFECT_SCRIPT_SHOW_TEXT"), block.index("EFFECT_SCRIPT_SK_DRAW"))

    def test_precious_known_gap_is_removed_from_the_records(self):
        notes = json.loads(_read(NOTES))["notes"]["PRECIOUS_CARDS_FROM_BEYOND"]
        on_my_summon = [n for n in notes if n["entry"] == "ON_MY_SUMMON"][0]
        self.assertNotIn("show_text is false", on_my_summon["note"])
        self.assertNotIn("known gap", on_my_summon["note"].lower())
        missing = _read(MISSING)
        self.assertNotIn("ON_MY_SUMMON show_text false", missing)
        self.assertNotIn("A Spell-kind trigger row's SHOW_TEXT ended the run", missing)
        doc = _read(DOC)
        self.assertNotIn("its manifest row sets `show_text` false", doc)
        self.assertIn("a SHOW_TEXT step never ends the run", doc)


if __name__ == "__main__":
    unittest.main()
