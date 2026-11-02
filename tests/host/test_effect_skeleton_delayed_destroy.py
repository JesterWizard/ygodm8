"""SK_DESTROY_AT_END_PHASE (delayed destroy) and Triangle Power on skeleton entries.

SK_DESTROY_AT_END_PHASE {"who", "filter"} records every monster zone of `who` that matches the filter, as
(fixed row, column, card id), when the step resolves. EffectSkeleton_RunDelayedDestroys runs at the end
phase (the same call sites as the old DestroyTrianglePowerMonstersAtEndOfTurn) and destroys each recorded
zone that still holds the recorded card. EffectSkeleton_ResetDelayedDestroys runs at duel start. The
record and the fixed-row logic live in src_custom/effect_system/effect_skeleton_delayed.c; the ops file
stays controller-relative.

Triangle Power is an ACTIVATE skeleton entry: SK_STAGE PERM (+4 on every Level 1 monster, both rows) and
SK_DESTROY_AT_END_PHASE with the same filter. Its bespoke file, header, dispatch case and the two EWRAM
mask symbols are gone.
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
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
EWRAM_S = ROOT / "asm" / "ram_map_ewram.s"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_DELAYED_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_delayed.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
INIT_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
CARD = "TRIANGLE_POWER"
MONSTER_LEVEL_1 = {"card_kind": "MONSTER", "level_min": 1, "level_max": 1}
DELAYED_FILES = (
    ROOT / "src_custom" / "spell_effects" / "triangle_power.c",
    ROOT / "include" / "triangle_power.h",
)
REMOVED_NAMES = (
    "EffectTrianglePower",
    "DestroyTrianglePowerMonstersAtEndOfTurn",
    "ResetTrianglePowerState",
    "gTrianglePowerDestroyMaskPlayer",
    "gTrianglePowerDestroyMaskOpponent",
)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()
IDS = GEN.load_card_ids()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _manifest_entry() -> dict:
    matches = [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == CARD]
    assert len(matches) == 1, matches
    return matches[0]


def _card_entry_text(text: str, name: str) -> str:
    """Body of a `static const struct EffectScriptStep <name>[]` array from the generated table."""
    m = re.search(r"static const struct EffectScriptStep " + re.escape(name) + r"\[\][^=]*= \{(.*?)\n\};",
                  text, re.S)
    assert m is not None, name
    return m.group(1)


def _step_line(op: str, who: str, a1: str, a2: str, s0: str) -> str:
    return f"{{ EFFECT_SCRIPT_{op}, {who}, {a1}, {a2}, {s0}, "


class TestGeneratorOp(unittest.TestCase):
    def test_op_is_mapped_and_its_spec_is_who_and_filter_only(self):
        self.assertEqual(GEN.OP_ENUM["SK_DESTROY_AT_END_PHASE"], "EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE")
        spec = GEN.SKELETON_SPECS["SK_DESTROY_AT_END_PHASE"]
        self.assertEqual(spec["keys"], {"who", "filter"})
        self.assertEqual(spec["required"], {"who"})
        self.assertTrue(spec["filter"])

    def test_enum_is_declared_before_destroy_self_and_inside_the_skeleton_range(self):
        names = re.findall(r"\bEFFECT_SCRIPT_SK_[A-Z_]+\b", _read(EFFECT_SCRIPTS_H))
        self.assertIn("EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE", names)
        self.assertLess(names.index("EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE"),
                        names.index("EFFECT_SCRIPT_SK_DESTROY_SELF"))
        # EffectSkeleton_IsSkeletonOp is a range check from SK_DRAW to SK_NEGATE; the new op must sit in it.
        self.assertEqual(names[-11:-7], ["EFFECT_SCRIPT_SK_ATK_SCALE", "EFFECT_SCRIPT_SK_COIN", "EFFECT_SCRIPT_SK_RETURN_TO_DECK", "EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT"])  # B2 appends SK_EQUIP after SK_FUSION_SUMMON (B1 appended that one)
        self.assertEqual(names[-7], "EFFECT_SCRIPT_SK_FUSION_SUMMON")  # B1 appends SK_FUSION_SUMMON
        self.assertEqual(names[-6], "EFFECT_SCRIPT_SK_EQUIP")
        self.assertEqual(names[-5], "EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE")  # SDP1 appends SK_SKIP_DRAW_PHASE last  # B2 appends SK_EQUIP

    def test_row_renders_with_who_and_no_zone_count_or_pick(self):
        script = {"cardId": "DARK_MAGICIAN", "kind": "SPELL",
                  "steps": [{"op": "SK_DESTROY_AT_END_PHASE", "who": "OPP"}]}
        text = GEN.render_scripts_table([script], "test", card_ids={"DARK_MAGICIAN": 0x23})
        self.assertIn(_step_line("SK_DESTROY_AT_END_PHASE", "EFFECT_WHO_OPP", "0", "0", "0"), text)

    def test_filter_index_is_recorded_in_the_step(self):
        script = {"cardId": "DARK_MAGICIAN", "kind": "SPELL",
                  "steps": [{"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH",
                             "filter": {"card_kind": "MONSTER", "level_min": 1, "level_max": 1}}]}
        text = GEN.render_scripts_table([script], "test", card_ids={"DARK_MAGICIAN": 0x23})
        m = re.search(r"\{ EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE, EFFECT_WHO_BOTH, 0, 0, 0, (\d+) \}", text)
        self.assertIsNotNone(m, text)
        self.assertNotEqual(m.group(1), "0")

    def test_sample_check_passes(self):
        GEN.check_delayed_destroy_rejections()  # raises SystemExit on drift


class TestRejections(unittest.TestCase):
    def _rejects(self, step: dict, fragment: str) -> None:
        script = {"cardId": "DARK_MAGICIAN", "kind": "SPELL", "steps": [step]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([script], "test", card_ids={"DARK_MAGICIAN": 0x23})
        self.assertIn(fragment, str(ctx.exception))

    def test_count_is_refused(self):
        self._rejects({"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH", "count": 1},
                      "unknown keys ['count']")

    def test_zone_is_refused(self):
        self._rejects({"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH", "zone": "MONSTERS"},
                      "unknown keys ['zone']")

    def test_pick_is_refused(self):
        self._rejects({"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH", "pick": True},
                      "pick is not used by this op")

    def test_who_is_required(self):
        self._rejects({"op": "SK_DESTROY_AT_END_PHASE", "filter": {"card_kind": "MONSTER"}},
                      "missing keys ['who']")

    def test_unknown_who_is_refused(self):
        self._rejects({"op": "SK_DESTROY_AT_END_PHASE", "who": "ALL"}, "who 'ALL' is not one of")

    def test_bad_filter_key_is_refused(self):
        self._rejects({"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH", "filter": {"colour": "RED"}},
                      "unknown keys")


class TestTriangleManifestEntry(unittest.TestCase):
    def test_manifest_has_one_activate_spell_entry_with_the_two_steps(self):
        entry = _manifest_entry()
        self.assertEqual(entry["trigger"], "ACTIVATE")
        self.assertEqual(entry["kind"], "SPELL")
        self.assertEqual(entry["steps"], [
            {"op": "SK_STAGE", "who": "BOTH", "mode": "PERM", "count": "ALL", "amount": 4,
             "filter": MONSTER_LEVEL_1, "include_face_down": True},
            {"op": "SK_DESTROY_AT_END_PHASE", "who": "BOTH", "filter": MONSTER_LEVEL_1},
        ])

    def test_expanded_steps_add_show_text_and_self_destroy_only(self):
        expanded = GEN.expand_scripts([_manifest_entry()])
        ops = [st["op"] for st in expanded[0]["steps"]]
        self.assertEqual(ops, ["SHOW_TEXT", "SK_STAGE", "SK_DESTROY_AT_END_PHASE",
                               "SK_DESTROY_SELF", "END"])

    def test_generated_step_array_matches_the_manifest(self):
        body = _card_entry_text(_read(TABLE_INC), "sTRIANGLE_POWERSteps")
        lines = [line.strip() for line in body.splitlines() if line.strip()]
        self.assertEqual(lines[0], "{ EFFECT_SCRIPT_SHOW_TEXT, 0, 0, 0, 0, 0 },")
        stage = lines[1]
        self.assertTrue(stage.startswith(
            "{ EFFECT_SCRIPT_SK_STAGE, (EFFECT_WHO_BOTH | EFFECT_STEP_FACE_DOWN), 0, EFFECT_COUNT_ALL, 4, "),
            stage)
        destroy = lines[2]
        self.assertTrue(destroy.startswith("{ EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE, EFFECT_WHO_BOTH, 0, 0, 0, "),
                        destroy)
        # Both steps share one filter row (the same level 1 monster filter).
        self.assertEqual(stage.rstrip(" },").split(", ")[-1], destroy.rstrip(" },").split(", ")[-1])
        self.assertEqual(lines[3], "{ EFFECT_SCRIPT_SK_DESTROY_SELF, 0, 0, 0, 0, 0 },")
        self.assertEqual(lines[4], "{ EFFECT_SCRIPT_END, 0, 0, 0, 0, 0 },")

    def test_registry_has_one_activate_row_with_the_skeleton_gate(self):
        text = _read(REGISTRY_INC)
        m = re.search(r"\{\s*TRIANGLE_POWER,\s*EFFECT_KIND_SPELL,\s*EFFECT_TYPE_ACTIVATE,\s*EFFECT_CODE_ACTIVATE,"
                      r"[^}]*EffectCond_SkeletonGate", text)
        self.assertIsNotNone(m)
        self.assertEqual(len(re.findall(r"^\s*TRIANGLE_POWER,\s*$", text, re.M)), 1)

    def test_stage_perm_path_is_four_applications_on_every_row(self):
        """SK_STAGE PERM with count ALL: ApplyStages(zone, FALSE, 4) calls IncrementPermStage 4 times."""
        ops = (ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c").read_text(encoding="utf-8")
        self.assertRegex(ops, r"static void ApplyStages\(struct DuelCard \*zone, u8 mode, s32 delta\)")
        self.assertRegex(ops, r"IncrementPermStage\(zone\);")
        # The count limit for ALL is unbounded; both duelists come from who = BOTH.
        self.assertRegex(ops, r"#define SK_LIMIT_ALL 0xFFFF")


class TestIncludeFaceDown(unittest.TestCase):
    """SK_STAGE "include_face_down": a0 carries EFFECT_STEP_FACE_DOWN (0x40); runtime strips it."""

    def _stage(self, **extra) -> dict:
        step = {"op": "SK_STAGE", "who": "BOTH", "mode": "PERM", "count": "ALL", "amount": 1}
        step.update(extra)
        return step

    def _render(self, step: dict) -> str:
        script = {"cardId": "DARK_MAGICIAN", "kind": "SPELL", "steps": [step]}
        return GEN.render_scripts_table([script], "test", card_ids={"DARK_MAGICIAN": 0x23})

    def test_true_sets_the_face_down_bit_in_who(self):
        text = self._render(self._stage(include_face_down=True))
        self.assertIn("{ EFFECT_SCRIPT_SK_STAGE, (EFFECT_WHO_BOTH | EFFECT_STEP_FACE_DOWN), 0, "
                      "EFFECT_COUNT_ALL, 1, ", text)

    def test_false_and_absent_render_the_plain_who(self):
        for step in (self._stage(include_face_down=False), self._stage()):
            text = self._render(step)
            self.assertIn("{ EFFECT_SCRIPT_SK_STAGE, EFFECT_WHO_BOTH, 0, EFFECT_COUNT_ALL, 1, ", text)

    def test_header_defines_the_bit_and_its_mask(self):
        text = _read(SKELETON_H)
        self.assertRegex(text, r"#define EFFECT_STEP_FACE_DOWN\s+0x40\b")
        self.assertRegex(text, r"#define EFFECT_STEP_A0_MASK\s+0x3F\b")

    def test_runtime_strips_the_bit_and_picks_the_any_face_walk(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("step->a0 &= EFFECT_STEP_A0_MASK;", text)
        self.assertIn("faceDown ? StageAnyFor : StageFor", text)
        self.assertRegex(text, r"static enum DuelActionResult StageAnyFor\(")
        # The default walk still needs a face-up monster; the any walk passes flags 0.
        self.assertRegex(text, r"return StageDuelist\(duelist, step, run, SK_FLAG_FACE_UP\);")
        self.assertRegex(text, r"return StageDuelist\(duelist, step, run, 0\);")

    def test_mode_and_pick_checks_reject_the_flag(self):
        cases = [
            (self._stage(mode="SELF_PERM", who=None, count=None, include_face_down=True),
             "include_face_down is only for mode PERM, TEMP or TURN"),
            (self._stage(count=1, pick=True, include_face_down=True),
             "include_face_down cannot be used with pick"),
            (self._stage(include_face_down="yes"), "include_face_down must be true or false"),
            ({"op": "SK_DRAW", "who": "SELF", "count": 1, "include_face_down": True},
             "unknown keys ['include_face_down']"),
        ]
        for step, fragment in cases:
            step = {k: v for k, v in step.items() if v is not None}
            with self.assertRaises(SystemExit, msg=str(step)) as ctx:
                self._render(step)
            self.assertIn(fragment, str(ctx.exception))

    def test_sample_and_check_pass(self):
        sample_steps = GEN.SKELETON_SAMPLE_SCRIPT["steps"]
        self.assertTrue(any(st.get("include_face_down") is True for st in sample_steps))
        GEN.check_include_face_down_rejections()  # raises SystemExit on drift


class TestOverlayRefresh(unittest.TestCase):
    """SK_STAGE refreshes the stat overlays once, and only when a zone changed."""

    def test_refresh_is_called_once_in_the_stage_op_on_success(self):
        text = _read(SKELETON_OPS_C)
        start = text.index("static enum DuelActionResult StageOp(")
        body = text[start:text.index("\n}\n", start)]
        self.assertEqual(body.count("Duel_RefreshMonsterStatOverlays();"), 1)
        self.assertIn("if (result == DUEL_ACTION_OK)", body)
        # StageOp (SK_STAGE), AddCountersSelf and RemoveCountersSelf (SK_ADD_COUNTER / SK_REMOVE_COUNTER), and
        # AttackerStep (SK_STAGE with target ATTACKER) and EventStep (SK_STAGE with target EVENT), effect_skeleton_ops.c.
        # S4b adds ChangePositionOp (SK_CHANGE_POSITION), which refreshes once after a change.
        # S5b adds AtkScaleOp and AtkScaleAttacker (effect_skeleton_ops.c), each refreshing once after a change.
        # S7b adds AtkScalePickOne (SK_ATK_SCALE with pick), which refreshes once after a change.
        # SD1 adds StatDeltaOp (SK_STAT_DELTA), which refreshes once after a change.
        self.assertEqual(text.count("Duel_RefreshMonsterStatOverlays();"), 11)  # TAKE_CONTROL (batch-aware) and SWAP_CONTROL

    def test_every_stage_mode_goes_through_the_op(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("return StageOp(&plain, run, askPlayer, wantsPick);", text)
        self.assertIn("result = StageSelf(step, run);", text)
        self.assertIn("result = PickStageOne(step, run);", text)
        self.assertIn("result = ForEachWho(step, run, faceDown ? StageAnyFor : StageFor);", text)

    def test_the_helper_is_declared_and_has_the_ai_batch_guard(self):
        self.assertIn("void Duel_RefreshMonsterStatOverlays(void);", _read(ROOT / "include" / "duel_helpers.h"))
        mini = _read(ROOT / "src_custom" / "mini_card_hooks.c")
        self.assertIn("if (gAiSimInBatch)\n    return;", mini)


class TestLegacyRemoved(unittest.TestCase):
    def test_bespoke_files_are_deleted(self):
        for path in DELAYED_FILES:
            self.assertFalse(path.exists(), msg=str(path))

    def test_no_source_outside_generated_or_debug_names_the_removed_functions(self):
        for path in (ROOT / "src_custom").rglob("*.c"):
            rel = path.relative_to(ROOT).as_posix()
            if "/generated/" in rel or "/debug/" in rel:
                continue
            text = _read(path)
            for name in REMOVED_NAMES:
                self.assertNotIn(name, text, msg=f"{name} still in {rel}")

    def test_no_include_or_prototype_of_the_removed_header(self):
        for path in list((ROOT / "src_custom").rglob("*.[ch]")) + list((ROOT / "include").rglob("*.h")):
            if "/generated/" in path.as_posix():
                continue
            self.assertNotIn("triangle_power.h", _read(path), msg=str(path))

    def test_dispatch_has_no_triangle_power_case_or_declaration(self):
        self.assertNotIn("TRIANGLE_POWER", _read(DISPATCH_CASES))
        self.assertNotIn("EffectTrianglePower", _read(DISPATCH_DECLS))

    def test_ewram_mask_symbols_are_gone(self):
        text = _read(EWRAM_S)
        self.assertNotIn("gTrianglePowerDestroyMask", text)

    def test_tally_has_no_row_and_total_matches_rows(self):
        tally = _read(TALLY_MD)
        self.assertNotIn("triangle_power.c", tally)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        total = re.search(r"^- `(\d+)` effects$", tally, re.M)
        self.assertIsNotNone(total)
        self.assertEqual(int(total.group(1)), len(rows))


class TestHookWiring(unittest.TestCase):
    def test_ram_symbol_is_allocated_through_the_ram_map(self):
        text = _read(EWRAM_S)
        self.assertRegex(text, r"_kernel_malloc_ewram_array gEffectDelayedDestroyIds, 0x14\b")

    def test_header_declares_the_storage_and_three_functions(self):
        text = _read(SKELETON_H)
        self.assertRegex(text, r"extern u16 gEffectDelayedDestroyIds\[2\]\[MAX_ZONES_IN_ROW\];")
        self.assertIn("void EffectSkeleton_RunDelayedDestroys(void);", text)
        self.assertIn("void EffectSkeleton_ResetDelayedDestroys(void);", text)
        self.assertIn("EffectSkeleton_RecordDelayedDestroy(u8 fixedDuelist, u8 filter,", text)

    def test_helper_file_defines_the_three_functions(self):
        text = _read(SKELETON_DELAYED_C)
        self.assertIn("enum DuelActionResult EffectSkeleton_RecordDelayedDestroy(", text)
        self.assertIn("void EffectSkeleton_ResetDelayedDestroys(void)", text)
        self.assertIn("void EffectSkeleton_RunDelayedDestroys(void)", text)
        # Only a card that still matches the recorded id is destroyed.
        self.assertRegex(text, r"if \(zone->id == cardId\)\s*\n\s*Duel_DestroyZone\(zone, fixedDuelist, FALSE\);")

    def test_ops_file_dispatches_the_op_through_the_helper_and_keeps_fixed_rows_out(self):
        text = _read(SKELETON_OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_DESTROY_AT_END_PHASE:", text)
        self.assertIn("RecordDelayedDestroyFor", text)
        for token in ("gFixedZones", "PLAYER_MONSTER_ROW", "OPPONENT_MONSTER_ROW", "gEffectDelayedDestroyIds"):
            self.assertNotIn(token, text, msg=token)

    def test_gate_does_not_refuse_on_this_op(self):
        """EffectSkeleton_StepHasTarget has no case for the op, so its default (TRUE) applies."""
        text = _read(SKELETON_OPS_C)
        start = text.index("u8 EffectSkeleton_StepHasTarget(")
        end = text.index("/* ---- trigger-entry ops", start)
        self.assertNotIn("SK_DESTROY_AT_END_PHASE", text[start:end])

    def test_end_phase_destroy_runs_where_the_old_call_was(self):
        turn = _read(TURN_HOOKS_C)
        self.assertEqual(turn.count("EffectSkeleton_RunDelayedDestroys();"), 1)
        init = _read(INIT_HOOKS_C)
        self.assertEqual(init.count("EffectSkeleton_RunDelayedDestroys();"), 2)
        self.assertEqual(init.count("EffectSkeleton_ResetDelayedDestroys();"), 1)
        self.assertIn("ResetDelayedDestroys", init)
        self.assertNotRegex(init, r"ResetTrianglePowerState")


if __name__ == "__main__":
    unittest.main()
