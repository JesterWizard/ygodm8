"""OPT1: the labeled two-option duel prompt (Duel_PromptTwoOption) and the "optional" flag (EFFECT_FLAG_OPTIONAL) for skeleton
trigger rows, so the controller can decline a "You can ..." effect. Celestia, Lightsworn Angel is the first row that uses it.

Part 1 runs the generator: "optional" is accepted only as true on a row that fires on its own, and rejected elsewhere. Part 2
checks the C side: the flag, the prompt API, the pipeline and per-copy gates, the AI rule, PromptDuelRetry on the shared prompt,
and the Celestia manifest and registry rows.
"""

from __future__ import annotations

import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
OPTIONAL_H = ROOT / "include" / "effect_optional.h"
OPTIONAL_C = ROOT / "src_custom" / "effect_system" / "effect_optional.c"
PROMPT_H = ROOT / "include" / "duel_prompt.h"
PROMPT_C = ROOT / "src_custom" / "duel_prompt.c"
DUEL_MAIN_HOOKS_C = ROOT / "src_custom" / "duel_main_hooks.c"
DOC = ROOT / "documentation" / "effect-data-system.md"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts_optional", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def _function_body(text: str, signature: str) -> str:
    """The text of a C function from its signature line to the closing brace at column 0."""
    start = text.index(signature)
    end = text.index("\n}\n", start)
    return text[start:end]


GEN = _load_generator()

FIRES_ON_ITS_OWN_SAMPLE = {
    "cardId": "CELESTIA_LIGHTSWORN_ANGEL", "trigger": "ON_SUMMON", "fires_without_target": True, "optional": True,
    "steps": [{"op": "SK_MILL", "who": "SELF", "count": 4}],
}


class OptionalGeneratorTests(unittest.TestCase):
    def test_true_on_an_on_summon_row_is_accepted_and_sets_the_flag(self):
        expanded = GEN.expand_scripts([dict(FIRES_ON_ITS_OWN_SAMPLE)])[0]
        self.assertTrue(expanded["_optional"])
        rows, _ = GEN.build_registry_rows({"scripts": [dict(FIRES_ON_ITS_OWN_SAMPLE)], "effects": []})
        self.assertEqual(len(rows), 1)
        self.assertIn("EFFECT_FLAG_OPTIONAL", rows[0].flags)

    def test_a_row_without_the_key_has_no_flag(self):
        plain = dict(FIRES_ON_ITS_OWN_SAMPLE)
        del plain["optional"]
        self.assertFalse(GEN.expand_scripts([plain])[0]["_optional"])
        rows, _ = GEN.build_registry_rows({"scripts": [plain], "effects": []})
        self.assertNotIn("EFFECT_FLAG_OPTIONAL", rows[0].flags)

    def test_accepted_trigger_families(self):
        samples = [
            {"cardId": "SUMMONED_SKULL", "trigger": "ON_SENT_TO_GY", "optional": True,
             "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
            {"cardId": "POT_OF_GREED", "kind": "SPELL", "trigger": "ON_STANDBY", "optional": True,
             "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
            {"cardId": "POT_OF_GREED", "trigger": "GY_STANDBY", "optional": True,
             "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
        ]
        for sample in samples:
            with self.subTest(trigger=sample["trigger"]):
                GEN.expand_scripts([dict(sample)])

    def test_non_true_values_are_rejected(self):
        for value in (False, "yes", 1, None):
            with self.subTest(value=value):
                bad = dict(FIRES_ON_ITS_OWN_SAMPLE, optional=value)
                with self.assertRaises(SystemExit) as caught:
                    GEN.expand_scripts([bad])
                self.assertIn("optional must be true", str(caught.exception))

    def test_player_choice_rows_are_rejected(self):
        cases = (
            {"cardId": "POT_OF_GREED", "kind": "SPELL", "trigger": "ACTIVATE", "optional": True,
             "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
            {"cardId": "MONSTER_REBORN", "kind": "TRAP", "trigger": "ACTIVATE", "optional": True,
             "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
            {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "IGNITION", "optional": True,
             "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
            {"cardId": "SUMMONED_SKULL", "trigger": "PERMANENT", "optional": True,
             "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
            {"cardId": "SUMMONED_SKULL", "trigger": "TRAP_ON_ATTACK", "optional": True,
             "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]},
        )
        for case in cases:
            with self.subTest(trigger=case["trigger"], kind=case.get("kind")):
                with self.assertRaises(SystemExit) as caught:
                    GEN.expand_scripts([dict(case)])
                self.assertIn("optional is only for the rows that fire on their own", str(caught.exception))

    def test_rule_entries_reject_the_key(self):
        rule = {"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"], "optional": True}
        with self.assertRaises(SystemExit) as caught:
            GEN.expand_scripts([rule])
        self.assertIn("'optional'", str(caught.exception))

    def test_optional_key_is_a_trigger_key(self):
        self.assertIn("optional", GEN.TRIGGER_ONLY_KEYS)
        self.assertIn("optional", GEN.RULE_FORBIDDEN_KEYS)

    def test_optional_key_without_a_trigger_is_refused(self):
        plain = {"cardId": "POT_OF_GREED", "kind": "SPELL", "optional": True,
                 "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}
        with self.assertRaises(SystemExit):
            GEN.expand_scripts([plain])


class OptionalFlagAndPipelineTests(unittest.TestCase):
    def test_flag_is_defined_past_the_old_byte_and_the_field_is_wide(self):
        text = _read(EFFECT_H)
        self.assertIn("EFFECT_FLAG_OPTIONAL = 1 << 8", text)
        self.assertRegex(text, r"\n  u16 flags;")
        self.assertNotRegex(text, r"\n  u8 flags;")

    def test_pipeline_checks_the_flag_before_the_cost(self):
        text = _read(EFFECT_C)
        # INF23: EffectRunPipeline is the TRAP-resolve wrapper; the gate, cost and target order is in EffectRunPipelineBody.
        body = _function_body(text, "static enum DuelActionResult EffectRunPipelineBody(")
        self.assertIn("EffectOptionalAccepts(e, ctx)", body)
        self.assertLess(body.index("EffectOptionalAccepts(e, ctx)"), body.index("e->cost(ctx)"))
        self.assertIn("return DUEL_ACTION_NO_TARGET", body)

    def test_per_copy_row_asks_once_before_the_first_cost(self):
        text = _read(EFFECT_C)
        body = _function_body(text, "static void RunPerCopyRow(")
        self.assertIn("EFFECT_FLAG_OPTIONAL", body)
        self.assertIn("asked", body)
        self.assertLess(body.index("EffectOptionalAccepts(e, &ctx)"), body.index("e->cost(&ctx)"))
        self.assertLess(body.index("if (!accepted)"), body.index("e->cost(&ctx)"))

    def test_gate_splits_player_from_ai_by_the_real_decision_test(self):
        body = _function_body(_read(EFFECT_C), "static u8 EffectOptionalAccepts(")
        self.assertIn("EFFECT_FLAG_OPTIONAL", body)
        self.assertIn("Duel_IsRealPlayerDecision(controllerFixed)", body)
        self.assertNotIn("gHideEffectText", body)
        self.assertNotIn("WhoseTurn", body)
        self.assertIn("EffectOptional_PlayerAccepts", body)
        self.assertIn("EffectOptional_AiAccepts", body)

    def test_real_player_decision_is_player_and_not_in_a_simulation(self):
        text = _read(PROMPT_C)
        body = _function_body(text, "u8 Duel_IsRealPlayerDecision(")
        self.assertIn("controllerFixed == DUEL_PLAYER && !gAiSimInBatch", body)
        self.assertNotIn("gHideEffectText", body)
        self.assertNotIn("WhoseTurn", body)
        self.assertIn("u8 Duel_IsRealPlayerDecision(u8 controllerFixed);", _read(PROMPT_H))

    def test_player_prompt_shows_through_a_hidden_permanent_scan(self):
        body = _function_body(_read(OPTIONAL_C), "u8 EffectOptional_PlayerAccepts(")
        clear = body.index("gHideEffectText = FALSE;")
        prompt = body.index("Duel_PromptTwoOption(sText_OptionalEffectPrompt, cardId, TRUE)")
        restore = body.index("gHideEffectText = hideEffectText;")
        self.assertLess(clear, prompt)
        self.assertLess(prompt, restore)

    def test_celestia_row_carries_the_flag_in_the_registry(self):
        text = _read(REGISTRY_INC)
        self.assertRegex(text, r"\{\n    CELESTIA_LIGHTSWORN_ANGEL,\n    EFFECT_KIND_PERMANENT,\n    EFFECT_TYPE_TRIGGER,\n"
                               r"    EFFECT_EVENT_ON_SUMMON,\n    EFFECT_META_NONE,\n"
                               r"    EFFECT_FLAG_FIRES_WITHOUT_TARGET \| EFFECT_FLAG_OPTIONAL,\n")

    def test_celestia_manifest_row_is_optional(self):
        manifest = json.loads(_read(MANIFEST))
        scripts = manifest["scripts"]
        celestia = [s for s in scripts if s.get("cardId") == "CELESTIA_LIGHTSWORN_ANGEL"]
        self.assertEqual(len(celestia), 1)
        self.assertIs(celestia[0].get("optional"), True)
        # The full set of optional rows is frozen in test_optional_trigger_rows.py.


class SharedPromptTests(unittest.TestCase):
    def test_public_api_is_declared(self):
        header = _read(PROMPT_H)
        self.assertIn("u8 Duel_PromptTwoOption(const u8 *text, u16 cardId, u8 defaultSecond);", header)
        self.assertIn("void Duel_EnsureVBlankInterruptEnabled(void);", header)

    def test_prompt_is_guarded_by_hidden_text_and_returns_the_default(self):
        body = _function_body(_read(PROMPT_C), "u8 Duel_PromptTwoOption(")
        guard = body.index("if (gHideEffectText)")
        self.assertLess(guard, body.index("ShowDuelPromptText(text, cardId)"))
        self.assertIn("return defaultSecond ? 1 : 0;", body)
        self.assertIn("answer = 1;", body)

    def test_card_name_goes_to_unk14(self):
        body = _function_body(_read(PROMPT_C), "static void ShowDuelPromptText(")
        self.assertIn("textbox.unk14 = cardId;", body)

    def test_option_rows_follow_the_last_two_lines(self):
        text = _read(PROMPT_C)
        self.assertIn("#define DUEL_PROMPT_LINE_TILES 28", text)
        self.assertIn("(lines - 2) * DUEL_PROMPT_LINE_TILES", text)
        self.assertIn("(lines - 1) * DUEL_PROMPT_LINE_TILES", text)

    def test_retry_prompt_uses_the_shared_prompt(self):
        text = _read(DUEL_MAIN_HOOKS_C)
        body = _function_body(text, "static bool8 PromptDuelRetry(void) {")
        self.assertIn("Duel_PromptTwoOption(sText_DuelRetryPrompt, CARD_NONE, TRUE) == 0", body)
        self.assertIn("#include \"duel_prompt.h\"", text)
        self.assertIn("Retry duel?#0  Yes#0  No", text)
        for moved in ("WriteDuelTextboxTile", "HighlightDuelRetryOption", "ShowDuelRetryPromptText",
                      "RestoreDuelPromptTextboxDisplay", "static void EnsureVBlankInterruptEnabled"):
            self.assertNotIn(moved, text, msg=moved)

    def test_optional_prompt_text_is_a_question_and_two_answers(self):
        text = _read(OPTIONAL_C)
        self.assertIn('"Activate effect?#0  Yes#0  No"', text)
        self.assertIn("answer = Duel_PromptTwoOption(sText_OptionalEffectPrompt, cardId, TRUE);", text)
        self.assertIn("return answer == 0;", text)


class AiRuleTests(unittest.TestCase):
    def test_ai_decision_function_exists_and_is_declared(self):
        self.assertIn("u8 EffectOptional_AiAccepts(const struct EffectScript *script, u8 controllerFixed);",
                      _read(OPTIONAL_H))
        self.assertIn("u8 EffectOptional_AiAccepts(const struct EffectScript *script, u8 controllerFixed)",
                      _read(OPTIONAL_C))

    def test_mill_rule_compares_count_with_the_controllers_remaining_deck(self):
        text = _read(OPTIONAL_C)
        body = _function_body(text, "static u8 MillWouldEmptyDeck(")
        self.assertIn("EFFECT_WHO_SELF", body)
        self.assertIn(">= DeckCardsLeft(controllerFixed)", body)
        left = _function_body(text, "static u16 DeckCardsLeft(")
        self.assertIn("NumCardsInDeck(fixedDuelist) - (s32)gDuelDecks[fixedDuelist].cardsDrawn", left)

    def test_lp_rule_compares_the_plain_loss_with_current_lp(self):
        text = _read(OPTIONAL_C)
        body = _function_body(text, "static u8 LpLossWouldKill(")
        self.assertIn("EFFECT_WHO_SELF", body)
        self.assertIn("loss >= (s32)gDuelLifePoints[controllerFixed]", body)
        self.assertIn("EFFECT_LP_HALF", body)

    def test_ai_walks_the_steps_for_the_two_ops(self):
        body = _function_body(_read(OPTIONAL_C), "u8 EffectOptional_AiAccepts(")
        self.assertIn("EFFECT_SCRIPT_SK_MILL", body)
        self.assertIn("EFFECT_SCRIPT_SK_CHANGE_LP", body)


class DocumentationTests(unittest.TestCase):
    def test_effect_data_doc_describes_optional(self):
        text = _read(DOC)
        self.assertIn('"optional"', text)
        self.assertIn("EFFECT_FLAG_OPTIONAL", text)


if __name__ == "__main__":
    unittest.main()
