#!/usr/bin/env python3
"""Task PG6: the draw event (EFFECT_EVENT_ON_DRAW) and the two draw traps.

Solemn Wishes (a continuous Trap the player activates; while face-up, each draw of its controller gives 500 LP once per draw
action) and Appropriate (a Set Trap that activates on the opponent's first draw outside a Draw Phase, then draws its controller 2
cards on each later such draw). The legacy hooks (solemn_wishes.c, appropriate.c and their call sites) are gone.

Checks are by name and shape, never by count or end position (tests/host/layout_helpers.py for the table helpers).
"""

from __future__ import annotations

import json
import subprocess
import sys
import unittest
from pathlib import Path

from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
    layout_index,
    mechanics_symbols,
    read_text,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING_BLOCKS = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
EVENTS_H = ROOT / "include" / "effect_events.h"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DRAW_PHASE_C = ROOT / "src_custom" / "duel_main_hooks.c"
TETHYS_C = ROOT / "src_custom" / "activated_effects" / "tethys_goddess_of_light.c"
DUEL_UTIL_HOOKS_C = ROOT / "src_custom" / "duel_util_hooks.c"
MAKYURA_C = ROOT / "src_custom" / "permanent_effects" / "executor_makyura.c"
CONT_TURN_C = ROOT / "src_custom" / "continuous_trap_turn_start.c"
TRAP_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
RAM_EWRAM = ROOT / "asm" / "ram_map_ewram.s"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"

SOLEMN_TEXT = "Increase your Life Points by 500 points each time you draw a card (or cards)."
APPROPRIATE_PAGES = ("Activate only when your opponent draws a card(s) outside of either Draw Phase. After that, each time "
                     "your opponent draws a card(s) outside of either Draw Phase, immediately draw 2 cards.")
LEGACY_FILES = ("src_custom/trap_effects/solemn_wishes.c", "src_custom/trap_effects/appropriate.c",
                "include/solemn_wishes.h", "include/appropriate.h")
LEGACY_SYMBOLS = ("TryApplySolemnWishesOnDraw", "TryApplyAppropriateOnDraw", "TryActivateAPPROPRIATEOnOpponentTurnStart",
                  "ActivateAPPROPRIATEZone", "ActivateSolemnWishesZone")
LAYOUTS = ("sScreenshotLayout_SolemnWishesPotOfGreed", "sScreenshotLayout_AppropriatePlayerSetAiPot")
FREEZE_LAYOUT = "sScreenshotLayout_CardOfSanctityProtectorFreeze"


def _manifest_rows(card: str) -> list[dict]:
    return [s for s in json.loads(read_text(MANIFEST))["scripts"] if s.get("cardId") == card]


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    return text[start:text.index("\n}\n", start)]


class DrawEventCodeTests(unittest.TestCase):
    def test_event_is_declared_with_its_flag_and_emitter(self):
        header = read_text(EVENTS_H)
        self.assertIn("EFFECT_EVENT_ON_DRAW,", header)
        self.assertIn("#define EFFECT_EVENT_DRAW_IN_DRAW_PHASE 0x01", header)
        self.assertIn("void EffectEvent_EmitDraw(u8 drawerFixedDuelist, u8 count, u8 flags);", header)
        self.assertIn("extern u8 gDrawEventDepth;", header)
        self.assertIn("extern u16 gDrawEventSourceCard;", header)
        self.assertLess(header.index("EFFECT_EVENT_ON_FLIP,"), header.index("EFFECT_EVENT_ON_DRAW,"))

    def test_emitter_skips_empty_and_ai_batch_draws(self):
        body = _function_body(read_text(EVENTS_C), "void EffectEvent_EmitDraw(")
        self.assertIn("count == 0", body)
        self.assertIn("gAiSimInBatch", body)
        self.assertIn("ev.type = EFFECT_EVENT_ON_DRAW;", body)
        self.assertIn("ev.controller = drawerFixedDuelist;", body)
        self.assertIn("ev.param = count;", body)

    def test_draw_action_emits_once_from_duel_draw_cards(self):
        helpers = read_text(DUEL_HELPERS_C)
        body = _function_body(helpers, "enum DuelActionResult Duel_DrawCards(")
        self.assertEqual(body.count("EmitDrawAction("), 1)
        self.assertIn("DrawCardsNoEmit(duelist, count, &drawn)", body)
        until = _function_body(helpers, "enum DuelActionResult Duel_DrawCardsUntilHandSize(")
        self.assertEqual(until.count("EmitDrawAction("), 1)
        self.assertNotIn("Duel_DrawCards(", until)  # one action for the loop, not one per card

    def test_draw_phase_draw_carries_the_draw_phase_flag(self):
        hooks = read_text(DRAW_PHASE_C)
        self.assertIn("EffectEvent_EmitDraw(turn, drawnThisPhase, EFFECT_EVENT_DRAW_IN_DRAW_PHASE);", hooks)

    def test_tethys_draw_emits_without_the_draw_phase_flag(self):
        body = _function_body(read_text(TETHYS_C), "void TryApplyTethysGoddessOfLightOnDraw(")
        self.assertIn("EffectEvent_EmitDraw(duelist,", body)
        self.assertNotIn("EFFECT_EVENT_DRAW_IN_DRAW_PHASE", body)

    def test_ram_latch_is_in_the_ram_map(self):
        ram = read_text(RAM_EWRAM)
        self.assertIn("_kernel_malloc_ewram gDrawEventDepth, 1", ram)
        self.assertIn("_kernel_malloc_ewram gDrawEventSourceCard, 2", ram)


class DrawLatchTests(unittest.TestCase):
    def test_script_run_sets_and_restores_the_draw_latch(self):
        body = _function_body(read_text(EFFECT_C), "enum DuelActionResult EffectOp_RunScript(")
        self.assertIn("drawLatch = ctx->event != NULL && ctx->event->type == EFFECT_EVENT_ON_DRAW;", body)
        self.assertIn("gDrawEventDepth = (u8)(savedDrawDepth + 1);", body)
        self.assertIn("gDrawEventSourceCard = script->cardId;", body)
        self.assertIn("gDrawEventDepth = savedDrawDepth;", body)

    def test_draw_guards_refuse_at_depth_and_for_the_own_run(self):
        body = _function_body(read_text(TRIGGERS_C), "static struct DuelCard *TrapDrawZone(")
        self.assertIn("gDrawEventDepth >= 2", body)
        self.assertIn("owner == gDrawEventSourceCard", body)

    def test_the_draw_guards_run_the_skeleton_gate(self):
        text = read_text(TRIGGERS_C)
        for guard in ("EffectCond_SkelTrapOppDraw", "EffectCond_SkelTrapMyDraw"):
            with self.subTest(guard=guard):
                body = _function_body(text, f"u8 {guard}(")
                self.assertIn("return EffectCond_SkeletonGate(ctx);", body)

    def test_copy_flags_are_defined_and_read_by_the_copy_picker(self):
        effect = read_text(EFFECT_H)
        self.assertIn("EFFECT_FLAG_SET_COPY_ONLY = 1 << 9", effect)
        self.assertIn("EFFECT_FLAG_FACE_UP_COPY_ONLY = 1 << 10", effect)
        body = _function_body(read_text(TRIGGERS_C), "static struct DuelCard *TrapDrawCopy(")
        self.assertIn("EFFECT_FLAG_SET_COPY_ONLY", body)
        self.assertIn("EFFECT_FLAG_FACE_UP_COPY_ONLY", body)

    def test_opp_draw_guard_ignores_the_draw_phase_draw(self):
        body = _function_body(read_text(TRIGGERS_C), "u8 EffectCond_SkelTrapOppDraw(")
        self.assertIn("EFFECT_EVENT_DRAW_IN_DRAW_PHASE", body)
        self.assertIn("OtherFixedDuelist(ev->controller)", body)


class DrawTrapManifestTests(unittest.TestCase):
    def test_solemn_wishes_is_a_manual_trap_then_a_face_up_reaction(self):
        rows = _manifest_rows("SOLEMN_WISHES")
        by_trigger = {r["trigger"]: r for r in rows}
        self.assertEqual(set(by_trigger), {"ACTIVATE", "TRAP_ON_MY_DRAW"})
        activate = by_trigger["ACTIVATE"]
        self.assertTrue(activate.get("stays_on_field"))
        self.assertEqual(activate["kind"], "TRAP")
        reaction = by_trigger["TRAP_ON_MY_DRAW"]
        self.assertEqual(reaction.get("copy"), "FACE_UP")
        self.assertTrue(reaction.get("stays_on_field"))
        self.assertIn({"op": "SK_CHANGE_LP", "who": "SELF", "amount": 500}, reaction["steps"])

    def test_appropriate_face_up_reaction_precedes_the_set_activation(self):
        rows = _manifest_rows("APPROPRIATE")
        self.assertEqual([r["trigger"] for r in rows], ["TRAP_ON_OPP_DRAW", "TRAP_ON_OPP_DRAW"])
        face_up, activation = rows
        self.assertEqual(face_up.get("copy"), "FACE_UP")
        self.assertIn({"op": "SK_DRAW", "who": "SELF", "count": 2}, face_up["steps"])
        self.assertEqual(activation.get("copy"), "SET")
        self.assertTrue(activation.get("optional"))
        self.assertTrue(activation.get("stays_on_field"))
        self.assertEqual(activation["steps"], [])

    def test_card_data_is_the_approved_text_and_a_continuous_trap(self):
        cards = {c["card_const"]: c for c in json.loads(read_text(CARD_MANIFEST))["cards"] if "card_const" in c}
        solemn = cards["SOLEMN_WISHES"]
        self.assertEqual(solemn["spellEffect"], 2)
        self.assertEqual(solemn["description"]["pages"], SOLEMN_TEXT)
        self.assertEqual(solemn["effect_texts"]["popup_1"], SOLEMN_TEXT)
        appropriate = cards["APPROPRIATE"]
        self.assertEqual(appropriate["spellEffect"], 2)
        self.assertEqual(appropriate["description"]["pages"], APPROPRIATE_PAGES)

    def test_generator_check_passes(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=ROOT,
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn("trigger samples ok", result.stdout)

    def test_notes_exist_for_each_entry(self):
        notes = json.loads(read_text(NOTES))["notes"]
        self.assertEqual({n["entry"] for n in notes["SOLEMN_WISHES"]}, {"ACTIVATE", "TRAP_ON_MY_DRAW"})
        self.assertEqual({n["entry"] for n in notes["APPROPRIATE"]}, {"TRAP_ON_OPP_DRAW"})

    def test_registry_rows_carry_the_copy_and_latch_flags(self):
        registry = read_text(REGISTRY_INC)
        self.assertIn("EFFECT_FLAG_STAYS_ON_FIELD | EFFECT_FLAG_FACE_UP_COPY_ONLY | EFFECT_FLAG_PER_COPY,\n    EffectCond_SkelTrapMyDraw,",
                      registry)
        self.assertIn("EffectCond_SkelTrapOppDraw,", registry)
        self.assertIn("EFFECT_FLAG_OPTIONAL | EFFECT_FLAG_SET_COPY_ONLY | EFFECT_FLAG_PER_COPY,\n    EffectCond_SkelTrapOppDraw,",
                      registry)


class HandRefillBoundTests(unittest.TestCase):
    def test_refill_loop_stops_when_a_draw_adds_no_card(self):
        body = _function_body(read_text(DUEL_HELPERS_C), "enum DuelActionResult Duel_DrawCardsUntilHandSize(")
        self.assertIn("if (oneDrawn == 0)\n      break;", body)

    def test_refill_loop_is_capped_at_the_target_hand_size(self):
        body = _function_body(read_text(DUEL_HELPERS_C), "enum DuelActionResult Duel_DrawCardsUntilHandSize(")
        self.assertIn("u8 attempts = 0;", body)
        self.assertIn("if (attempts >= targetHandSize)\n      break;", body)
        self.assertIn("attempts++;", body)

    def test_refill_loop_emits_once_for_the_cards_drawn(self):
        body = _function_body(read_text(DUEL_HELPERS_C), "enum DuelActionResult Duel_DrawCardsUntilHandSize(")
        self.assertEqual(body.count("EmitDrawAction("), 1)

    def test_freeze_check_layout_is_declared_and_titled(self):
        self.assertIn(f"extern const struct TimedDuelLayout {FREEZE_LAYOUT};", read_text(LAYOUTS_H))
        self.assertIn(f"const struct TimedDuelLayout {FREEZE_LAYOUT} APPEND_RODATA = {{", read_text(LAYOUTS_C))
        self.assertIn('"Card of Sanctity vs Protector";', read_text(MECH_SCRIPTS))
        symbols = mechanics_symbols()
        assert_in_order(symbols, (LAYOUTS[-1], FREEZE_LAYOUT))


class LegacyRemovalTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            with self.subTest(file=rel):
                self.assertFalse((ROOT / rel).exists())

    def test_legacy_symbols_are_gone_from_custom_code(self):
        for path in (DUEL_UTIL_HOOKS_C, CONT_TURN_C, TRAP_HOOKS_C, MAKYURA_C):
            text = read_text(path)
            for symbol in LEGACY_SYMBOLS:
                with self.subTest(file=path.name, symbol=symbol):
                    self.assertNotIn(symbol, text)

    def test_makyura_no_longer_names_solemn_wishes(self):
        self.assertNotIn("case SOLEMN_WISHES:", read_text(MAKYURA_C))

    def test_draw_hooks_no_longer_call_the_legacy_draw_hooks(self):
        body = _function_body(read_text(DUEL_UTIL_HOOKS_C), "void TryDrawingCard__Replacement(")
        self.assertNotIn("SolemnWishes", body)
        self.assertNotIn("Appropriate", body)
        self.assertIn("TryApplyTethysGoddessOfLightOnDraw", body)

    def test_tally_rows_removed_and_total_agrees_with_the_rows(self):
        tally = read_text(TALLY_MD)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))
        self.assertNotIn("| `Solemn Wishes` |", tally)
        self.assertNotIn("| `Appropriate` |", tally)


class DocumentationRecordTests(unittest.TestCase):
    def test_triage_records_the_conversion(self):
        for item in json.loads(read_text(TRIAGE)):
            if item.get("const") in ("SOLEMN_WISHES", "APPROPRIATE"):
                with self.subTest(card=item["const"]):
                    self.assertEqual(item["status"], "CONVERTED")
                    self.assertEqual(item["batch"], "PG6")
                    self.assertEqual(item["commit"], "PG6")
                    self.assertIsNone(item["missing"])

    def test_missing_blocks_records_the_built_draw_block(self):
        data = json.loads(read_text(MISSING_BLOCKS))
        built = [r for r in data["progress"]["built"] if r.get("block") == "TRAP_ON_DRAW"]
        self.assertEqual(len(built), 1)
        self.assertEqual(built[0]["commit"], "PG6")
        self.assertEqual(sorted(built[0]["cards_converted"]), ["APPROPRIATE", "SOLEMN_WISHES"])
        gaps = " ".join(built[0].get("known_gaps", []))
        self.assertIn("Skelengel", gaps)
        self.assertIn("opening hand", gaps)
        blocked = {c["cardId"] for c in data["cards"]}
        self.assertFalse(blocked & {"APPROPRIATE", "SOLEMN_WISHES"})


class DrawLayoutTests(unittest.TestCase):
    def test_layouts_are_declared_and_appended_after_the_last_debug_layout(self):
        header = read_text(LAYOUTS_H)
        source = read_text(LAYOUTS_C)
        for name in LAYOUTS:
            with self.subTest(layout=name):
                self.assertIn(f"extern const struct TimedDuelLayout {name};", header)
                self.assertIn(f"const struct TimedDuelLayout {name} APPEND_RODATA = {{", source)
        symbols = mechanics_symbols()
        assert_in_order(symbols, ("sScreenshotLayout_MirageDragonNoTrap",) + LAYOUTS)
        self.assertEqual(layout_index(LAYOUTS[0], symbols) + 1, layout_index(LAYOUTS[1], symbols))

    def test_titles_are_declared(self):
        scripts = read_text(MECH_SCRIPTS)
        for title in ("Solemn Wishes Pot of Greed", "Appropriate (player) vs AI Pot"):
            with self.subTest(title=title):
                self.assertIn(f'"{title}";', scripts)


if __name__ == "__main__":
    unittest.main()
