"""Costs and conditions on skeleton entries (S3): SK_DISCARD "pick", SK_SEND_SELF_TO_GY, SK_TRIBUTE, SK_REQUIRE (gate
only) and SK_CHANGE_LP "amount": "HALF".

A cost is an ordinary step placed first in an entry. The activation gate (EffectSkeleton_StepHasTarget) refuses the
activation when a cost cannot be paid, before any step runs. A cancelled cost pick on an IGNITION aborts the entry
(DUEL_ACTION_CANCELLED). The generator's encodings are checked here; the runtime is checked by reading the C source.
Pilots: Raigeki Break (discard pick, then destroy) and Solemn Judgment (pay half LP, then negate a Spell).
"""

from __future__ import annotations

import importlib.util
import re
import subprocess
import sys
import unittest
from pathlib import Path
from tests.host.layout_helpers import filter_name, filter_rows, step_filter_index  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_PICK_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_pick.c"
TRAP_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
RAIGEKI_C = ROOT / "src_custom" / "trap_effects" / "raigeki_break.c"
SOLEMN_C = ROOT / "src_custom" / "trap_effects" / "solemn_judgment.c"


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_scripts(card: str) -> list[dict]:
    import json

    scripts = json.loads(_read(MANIFEST))["scripts"]
    return [s for s in scripts if s.get("cardId") == card]


def _lines(entry: dict) -> list[str]:
    """The C step lines (one per step; SK_REQUIRE gives one line per condition) of a rendered entry."""
    text = GEN.render_scripts_table([dict(entry)], "costs test")
    return [line.strip() for line in text.splitlines() if line.strip().startswith("{ EFFECT_SCRIPT_")]


def _activate(steps: list[dict], card: str = "MONSTER_REBORN", kind: str = "SPELL") -> dict:
    return {"cardId": card, "kind": kind, "trigger": "ACTIVATE", "steps": steps}


class TestEncoding(unittest.TestCase):
    def test_discard_pick_takes_the_pick_bit_on_a0_self(self):
        lines = _lines(_activate([{"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True}]))
        self.assertIn("{ EFFECT_SCRIPT_SK_DISCARD, EFFECT_WHO_SELF, (0 | EFFECT_STEP_PICK), 1, 0, 0 },", lines)

    def test_discard_without_pick_is_unchanged(self):
        lines = _lines(_activate([{"op": "SK_DISCARD", "who": "OPP", "count": 1}]))
        self.assertIn("{ EFFECT_SCRIPT_SK_DISCARD, EFFECT_WHO_OPP, 0, 1, 0, 0 },", lines)

    def test_half_lp_is_a1_flag_with_no_amount(self):
        lines = _lines(_activate([{"op": "SK_CHANGE_LP", "who": "SELF", "amount": "HALF"}]))
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_SELF, EFFECT_LP_HALF, 0, 0, 0 },", lines)

    def test_tribute_has_count_one_and_optional_pick_and_filter(self):
        entry = _activate([{"op": "SK_TRIBUTE", "filter": {"card_kind": "MONSTER"}, "pick": True}])
        lines = _lines(entry)
        tributes = [l for l in lines if "SK_TRIBUTE" in l]
        self.assertEqual(len(tributes), 1)
        self.assertTrue(tributes[0].startswith("{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, EFFECT_STEP_PICK, 1, 0, "))
        # The filter is found in the rendered filter table by its content (MONSTER), not by its number.
        table = GEN.render_scripts_table([dict(entry)], "costs test")
        row = filter_rows(table)[step_filter_index(table, "{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, EFFECT_STEP_PICK, 1, 0, ")]
        self.assertEqual(row[0], "EFFECT_FILTER_KIND_MONSTER")
        lines = _lines(_activate([{"op": "SK_TRIBUTE"}]))
        self.assertIn("{ EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, 0, 1, 0, 0 },", lines)

    def test_send_self_to_gy_has_no_arguments(self):
        lines = _lines({"cardId": "ARMED_DRAGON_LV5", "trigger": "IGNITION",
                        "steps": [{"op": "SK_SEND_SELF_TO_GY"}]})
        self.assertIn("{ EFFECT_SCRIPT_SK_SEND_SELF_TO_GY, 0, 0, 0, 0, 0 },", lines)

    def test_require_gives_one_step_per_key_with_its_who(self):
        lines = _lines(_activate([{"op": "SK_REQUIRE", "who": "SELF", "hand_min": 2, "gy_min": 1,
                                   "card_on_field": "DARK_MAGICIAN", "lp_min": 1000, "opp_lp_min": 500}]))
        req = [l for l in lines if "SK_REQUIRE" in l]
        # Key order follows REQUIRE_CONDITIONS: lp_min, opp_lp_min, hand_min, gy_min, card_on_field.
        self.assertEqual(req, [
            "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_LP_MIN, 0, 1000, 0 },",
            "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_OPP, EFFECT_REQ_LP_MIN, 0, 500, 0 },",
            "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_HAND_MIN, 0, 2, 0 },",
            "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_GY_MIN, 0, 1, 0 },",
            "{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_CARD_ON_FIELD, 0, "
            + str(GEN.load_card_ids()["DARK_MAGICIAN"]) + ", 0 },",
        ])

    def test_require_lp_keys_take_no_who(self):
        lines = _lines(_activate([{"op": "SK_REQUIRE", "lp_max": 4000}]))
        self.assertIn("{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_SELF, EFFECT_REQ_LP_MAX, 0, 4000, 0 },", lines)

    def test_require_is_refused_outside_gate_triggers(self):
        # Not a gate trigger: PERMANENT never checks the gate (the monster triggers now do, see S4a).
        with self.assertRaises(SystemExit):
            GEN.render_scripts_table([{"cardId": "SUMMONED_SKULL", "trigger": "PERMANENT",
                                       "steps": [{"op": "SK_REQUIRE", "lp_min": 1000}]}], "x")

    def test_gate_triggers_are_the_ones_that_run_skeleton_gate(self):
        self.assertEqual(GEN.REQUIRE_TRIGGERS,
                         frozenset({"ACTIVATE", "IGNITION", "SPELL_IGNITION", "TRAP_ON_ATTACK", "HAND_IGNITION", "GY_IGNITION"})  # INF18 block 1
                         | GEN.TRAP_EVENT_TRIGGERS  # PG35: SPELL_IGNITION
                         | GEN.GATED_TRIGGERS)


class TestCostRejections(unittest.TestCase):
    def test_every_cost_rejection_raises_with_its_fragment(self):
        for entry, fragment in GEN.COST_REJECTS:
            with self.subTest(steps=entry["steps"]):
                with self.assertRaises(SystemExit) as ctx:
                    GEN.render_scripts_table([dict(entry)], "rejection")
                self.assertIn(fragment, str(ctx.exception))

    def test_check_skeleton_sample_reports_the_cost_cases(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=str(ROOT),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn(f"cost rejections ok ({len(GEN.COST_REJECTS)} cases)", result.stdout)

    def test_sample_renders_every_new_op(self):
        # SK_REQUIRE is a gate, so it renders in the trigger samples (a plain entry may not use it).
        text = GEN.render_scripts_table([GEN.SKELETON_SAMPLE_SCRIPT], "sample")
        for op in ("EFFECT_SCRIPT_SK_TRIBUTE", "EFFECT_SCRIPT_SK_SEND_SELF_TO_GY"):
            self.assertIn(op, text)
        self.assertIn("EFFECT_LP_HALF", text)
        triggers = GEN.render_scripts_table(GEN.SKELETON_TRIGGER_SAMPLES, "triggers")
        self.assertIn("EFFECT_SCRIPT_SK_REQUIRE", triggers)

    def test_enum_has_the_three_new_ops_before_sk_negate(self):
        header = _read(EFFECT_SCRIPTS_H)
        self.assertLess(header.index("EFFECT_SCRIPT_SK_REQUIRE"), header.index("EFFECT_SCRIPT_SK_NEGATE,\n"))
        self.assertLess(header.index("EFFECT_SCRIPT_SK_TRIBUTE"), header.index("EFFECT_SCRIPT_SK_REQUIRE"))
        for name in ("EFFECT_SCRIPT_SK_TRIBUTE", "EFFECT_SCRIPT_SK_SEND_SELF_TO_GY", "EFFECT_SCRIPT_SK_REQUIRE"):
            self.assertIn(name, GEN.OP_ENUM.values())


class TestRuntimeWiring(unittest.TestCase):
    def test_header_declares_the_constants_and_the_hand_pick(self):
        header = _read(SKELETON_H)
        self.assertIn("#define EFFECT_LP_HALF 1", header)
        for name in ("EFFECT_REQ_LP_MIN", "EFFECT_REQ_LP_MAX", "EFFECT_REQ_HAND_MIN", "EFFECT_REQ_HAND_MAX",
                     "EFFECT_REQ_GY_MIN", "EFFECT_REQ_CARD_ON_FIELD"):
            self.assertIn(name, header)
        self.assertIn("struct DuelCard *EffectSkeleton_PlayerPickHandCard(struct DuelCard **candidates, u8 count);",
                      header)

    def test_ops_run_each_new_op(self):
        text = _read(SKELETON_OPS_C)
        for case in ("case EFFECT_SCRIPT_SK_TRIBUTE:", "case EFFECT_SCRIPT_SK_SEND_SELF_TO_GY:",
                     "case EFFECT_SCRIPT_SK_REQUIRE:", "return DiscardPick(step, run, askPlayer);"):
            self.assertIn(case, text)

    def test_send_helper_does_not_emit_destroy_events(self):
        text = _read(SKELETON_OPS_C)
        body = text[text.index("static enum DuelActionResult SendZoneToGraveyardCaused("):]
        body = body[:body.index("\n}\n") + 3]
        self.assertIn("ClearZoneAndSendMonToGraveyard(zone, turnDuelist);", body)
        self.assertNotIn("EFFECT_EVENT_ON_DESTROY", body)
        self.assertNotIn("Duel_DestroyZone", body)
        self.assertIn("return DUEL_ACTION_BLOCKED;", body)

    def test_require_is_gate_only_at_resolve(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("/* Gate only: EffectSkeleton_StepHasTarget checks it before any step runs. */", text)
        self.assertIn("return RequireHolds(&plain, run);", text)

    def test_discard_pick_uses_the_hand_row_and_the_automatic_rule(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("EffectSkeleton_PlayerPickHandCard(candidates, n)", text)
        auto = text[text.index("static struct DuelCard *AutoDiscardZone("):]
        auto = auto[:auto.index("\n}\n") + 3]
        self.assertIn("GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER", auto)
        self.assertIn("gCardInfo.atk < lowest", auto)

    def test_hand_pick_is_in_the_pick_file_on_the_player_hand_row(self):
        text = _read(SKELETON_PICK_C)
        self.assertIn("EffectSkeleton_PlayerPickHandCard(", text)
        self.assertIn("gDuelCursor.currentY = PLAYER_HAND;", text)
        self.assertIn("ExpandedHand_GetPlayerHandZone(", text)
        self.assertIn("Duel_RunPickZoneInputLoop();", text)

    def test_ops_file_still_reads_no_fixed_rows(self):
        text = _read(SKELETON_OPS_C)
        for token in ("gFixedZones", "PLAYER_MONSTER_ROW", "OPPONENT_MONSTER_ROW", "PLAYER_BACKROW",
                      "OPPONENT_BACKROW"):
            self.assertNotIn(token, text, msg=token)

    def test_cursor_cancel_on_a_cost_pick_returns_cancelled(self):
        text = _read(SKELETON_OPS_C)
        body = text[text.index("static enum DuelActionResult DiscardPick("):]
        body = body[:body.index("\n}\n") + 3]
        self.assertIn("return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_CANCELLED;", body)


class TestRaigekiBreakLayout(unittest.TestCase):
    """The S3b screenshot board: Raigeki Break on the AI's turn (tools/emu_shot.py --layout 19)."""

    @classmethod
    def setUpClass(cls):
        cls.layouts = _read(ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c")
        cls.header = _read(ROOT / "include" / "debug_menu_screenshot_layouts.h")
        cls.scripts = _read(ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc")
        cls.table = _read(ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc")

    def test_layout_is_defined_declared_and_titled_once(self):
        sym = "sScreenshotLayout_RaigekiBreak"
        self.assertEqual(self.layouts.count(f"const struct TimedDuelLayout {sym} APPEND_RODATA"), 1)
        self.assertIn(f"extern const struct TimedDuelLayout {sym};", self.header)
        self.assertIn('static const u8 sShot_Title_RaigekiBreak[] APPEND_RODATA = "Raigeki Break";', self.scripts)

    def test_board_has_the_trap_the_monsters_and_three_hand_cards(self):
        m = re.search(r"const struct TimedDuelLayout sScreenshotLayout_RaigekiBreak APPEND_RODATA = \{(.*?)\n\};",
                      self.layouts, re.S)
        self.assertIsNotNone(m)
        body = m.group(1)
        self.assertIn("{ TD_SET(RAIGEKI_BREAK), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("{ TD_ATK(GRAVEKEEPERS_GUARD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("{ TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_ATK(DARK_MAGICIAN), TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("{ TD_FACEUP(POT_OF_GREED), TD_FACEUP(KURIBOH), TD_FACEUP(KAIBAMAN), TD_EMPTY, TD_EMPTY },", body)
        self.assertTrue(body.rstrip().endswith("0,\n  2,\n  CARD_NONE,"))

    def test_table_entry_is_index_eighteen_with_null_text(self):
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", self.table)
        self.assertEqual(names[18], "sScreenshotLayout_RaigekiBreak")
        m = re.search(r"MECHANICS_TUTORIAL_ENTRY\(sScreenshotLayout_RaigekiBreak,[^)]*\)", self.table)
        self.assertTrue(m.group(0).endswith("NULL, NULL, CARD_NONE)"))


class TestPilotEntries(unittest.TestCase):
    def test_raigeki_break_is_a_turn_start_trap_discard_then_destroy(self):
        entries = _manifest_scripts("RAIGEKI_BREAK")
        self.assertEqual(len(entries), 1)
        entry = entries[0]
        self.assertEqual(entry["trigger"], "TRAP_ON_OPP_TURN_START")
        self.assertEqual(entry["kind"], "TRAP")
        self.assertEqual(entry["steps"], [
            {"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True},
            {"op": "SK_DESTROY", "who": "BOTH", "zone": "FIELD", "count": 1, "pick": True},
        ])
        self.assertNotIn("stays_on_field", entry)

    def test_solemn_judgment_pays_half_then_negates_a_spell(self):
        entries = _manifest_scripts("SOLEMN_JUDGMENT")
        self.assertEqual(len(entries), 1)
        entry = entries[0]
        self.assertEqual(entry["trigger"], "TRAP_ON_OPP_SPELL")
        self.assertEqual(entry["kind"], "TRAP")
        self.assertEqual(entry["steps"], [
            {"op": "SK_CHANGE_LP", "who": "SELF", "amount": "HALF"},
            {"op": "SK_NEGATE"},
        ])

    def test_pilot_text_matches_the_suggested_text(self):
        import json

        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        self.assertEqual(cards["SOLEMN_JUDGMENT"]["description"]["pages"],
                         "When a Spell Card is activated: Pay half your LP; negate the activation and destroy that card.")
        self.assertEqual(cards["SOLEMN_JUDGMENT"]["effect_texts"]["popup_1"],
                         cards["SOLEMN_JUDGMENT"]["description"]["pages"])
        self.assertEqual(cards["RAIGEKI_BREAK"]["effect_texts"]["popup_1"],
                         "Discard 1 card, then target 1 card on the field; destroy it.")

    def test_legacy_wiring_of_the_pilots_is_removed(self):
        self.assertFalse(RAIGEKI_C.exists())
        self.assertFalse(SOLEMN_C.exists())
        hooks = _read(TRAP_HOOKS_C)
        self.assertNotIn("TODO: wire RAIGEKI_BREAK", hooks)
        self.assertNotIn("TODO: wire SOLEMN_JUDGMENT", hooks)
        tally = _read(TALLY_MD)
        self.assertNotIn("raigeki_break.c", tally)
        self.assertNotIn("solemn_judgment.c", tally)

    def test_armed_dragon_lv5_keeps_its_working_ignition(self):
        # PG37: converted. The ignition is a skeleton row (SK_DISCARD pick, SK_DESTROY with atk_le_last) and the End Phase
        # evolution is a second row; the legacy C file is removed.
        self.assertEqual([s["trigger"] for s in _manifest_scripts("ARMED_DRAGON_LV5")], ["IGNITION", "ON_END_PHASE"])
        self.assertFalse((ROOT / "src_custom" / "activated_effects" / "armed_dragon_lv5.c").exists())


if __name__ == "__main__":
    unittest.main()
