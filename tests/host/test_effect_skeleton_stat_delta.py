"""SD1: SK_STAT_DELTA, a signed ATK / DEF change of face-up monsters (SCAN in PERMANENT entries, LASTING elsewhere).

The C runtime is not run on the host. These tests check the generator (its accepted shapes, their C rows and its rejections),
the op's wiring in the enum, the dispatch predicate, the run switch and the gate, the apply function in both stat overlay
lists, the reset and clear sites, the RAM map entries and the AI-sim backup entries.
"""

from __future__ import annotations

import importlib.util
import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
STAT_DELTA_H = ROOT / "include" / "effect_stat_delta.h"
STAT_DELTA_C = ROOT / "src_custom" / "effect_system" / "effect_stat_delta.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
PERMANENT_HOOKS_C = ROOT / "src_custom" / "permanent_effect_hooks.c"
CODE_803_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
DOC = ROOT / "documentation" / "effect-data-system.md"
RAM_DOC = ROOT / "documentation" / "ram-map.md"

STAT_DELTA_SYMBOLS = ("gEffectScanAtkDelta", "gEffectScanDefDelta", "gEffectLastingDefDelta")


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    open_brace = text.index("{", start)
    end = text.index("\n}", open_brace)
    return text[open_brace + 1:end]


def _predicate_body(ops_text: str) -> str:
    start = ops_text.index("u8 EffectSkeleton_IsSkeletonOp(u8 op)\n{")
    return ops_text[start:ops_text.index("\n}\n", start)]


class StatDeltaGeneratorTests(unittest.TestCase):
    def test_op_is_mapped_to_its_enumerator(self):
        self.assertEqual(GEN.OP_ENUM["SK_STAT_DELTA"], "EFFECT_SCRIPT_SK_STAT_DELTA")

    def test_op_is_appended_after_banish_self_from_gy(self):
        names = re.findall(r"\bEFFECT_SCRIPT_SK_[A-Z_]+\b", _read(EFFECT_SCRIPTS_H))
        assert_in_order(names, ["EFFECT_SCRIPT_SK_BANISH_SELF_FROM_GY", "EFFECT_SCRIPT_SK_STAT_DELTA"])

    def test_every_rejection_raises_its_fragment(self):
        self.assertGreaterEqual(len(GEN.STAT_DELTA_REJECTS), 10)
        for entry, fragment in GEN.STAT_DELTA_REJECTS:
            with self.subTest(steps=entry["steps"]):
                with self.assertRaises(SystemExit) as ctx:
                    GEN.render_scripts_table([entry], "test")
                self.assertIn(fragment, str(ctx.exception))

    def test_every_accepted_sample_renders_its_row(self):
        for entry, row in GEN.STAT_DELTA_SAMPLES:
            with self.subTest(row=row):
                self.assertIn(row, GEN.render_scripts_table([entry], "test"))

    def test_scan_is_refused_outside_permanent_and_lasting_inside_it(self):
        scan_outside = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
                        "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "SCAN"}]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([scan_outside], "test")
        self.assertIn("only valid in a PERMANENT entry", str(ctx.exception))
        lasting_inside = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
                          "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 500, "mode": "LASTING"}]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([lasting_inside], "test")
        self.assertIn("not valid in a PERMANENT entry", str(ctx.exception))

    def test_amount_range_is_enforced_at_both_ends(self):
        for amount in (-5001, 5001, 0):
            with self.subTest(amount=amount):
                entry = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
                         "steps": [{"op": "SK_STAT_DELTA", "stat": "DEF", "amount": amount, "mode": "LASTING"}]}
                with self.assertRaises(SystemExit):
                    GEN.render_scripts_table([entry], "test")
        edge = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL",
                "steps": [{"op": "SK_STAT_DELTA", "stat": "DEF", "amount": -5000, "mode": "LASTING"}]}
        self.assertIn("EFFECT_STAT_DELTA_DEF | EFFECT_STAT_DELTA_LASTING, 0, -5000, 0 }",
                      GEN.render_scripts_table([edge], "test"))

    def test_skeleton_sample_check_passes(self):
        GEN.check_stat_delta()

    def test_skeleton_sample_renders_every_op_including_stat_delta(self):
        # check_skeleton_sample refuses to pass unless every op renders; the stat delta samples are part of that text.
        text = "".join(GEN.render_scripts_table([entry], "test") for entry, _ in GEN.STAT_DELTA_SAMPLES)
        self.assertIn("EFFECT_SCRIPT_SK_STAT_DELTA", text)


class StatDeltaRuntimeWiringTests(unittest.TestCase):
    def setUp(self) -> None:
        self.ops = _read(OPS_C)

    def test_is_listed_in_the_skeleton_predicate(self):
        self.assertIn("op == EFFECT_SCRIPT_SK_STAT_DELTA", _predicate_body(self.ops))

    def test_run_switch_dispatches_to_the_op(self):
        self.assertIn("case EFFECT_SCRIPT_SK_STAT_DELTA:\n    return StatDeltaOp(step, run);", self.ops)

    def test_gate_has_a_case_that_uses_the_stat_delta_gate(self):
        self.assertIn("case EFFECT_SCRIPT_SK_STAT_DELTA:\n    return StatDeltaStepHasTarget(&plain, run);", self.ops)

    def test_scan_gate_always_passes_and_lasting_needs_a_match(self):
        body = _function_body(self.ops, "static u8 StatDeltaStepHasTarget(")
        self.assertIn("if (!(step->a1 & (EFFECT_STAT_DELTA_LASTING | EFFECT_STAT_DELTA_UNTIL_EOT)) && !StatDeltaUntilOppEnd(step))\n    return TRUE;", body)
        self.assertIn("CountAtkScaleTargetsForWho(step, run) > 0", body)

    def test_op_refreshes_the_overlays_once(self):
        body = _function_body(self.ops, "static enum DuelActionResult StatDeltaOp(")
        self.assertEqual(body.count("Duel_RefreshMonsterStatOverlays();"), 1)

    def test_ops_file_reads_no_fixed_rows(self):
        for token in ("gFixedZones", "PLAYER_MONSTER_ROW", "OPPONENT_MONSTER_ROW"):
            self.assertNotIn(token, self.ops)

    def test_ops_file_uses_the_stat_delta_store_through_its_api(self):
        self.assertIn("EffectStatDelta_AddScan(zone, atk, def);", self.ops)
        self.assertIn("EffectStatDelta_AddLastingDef(zone, def);", self.ops)
        self.assertIn("EffectAtkScale_AddDelta(zone, atk);", self.ops)


class StatDeltaStoreTests(unittest.TestCase):
    def test_header_declares_the_three_stores_and_the_api(self):
        text = _read(STAT_DELTA_H)
        for symbol in STAT_DELTA_SYMBOLS:
            self.assertIn(f"extern s16 {symbol}[2][MAX_ZONES_IN_ROW];", text)
        for fn in ("EffectStatDelta_IsMonsterCell", "EffectStatDelta_AddScan", "EffectStatDelta_AddLastingDef",
                   "EffectStatDelta_ResetScan", "EffectStatDelta_OnZoneCleared", "EffectStatDelta_ResetAll",
                   "ApplyEffectStatDeltasToCardInfo"):
            self.assertIn(fn, text)

    def test_apply_is_clamped_and_floored_at_zero(self):
        body = _function_body(_read(STAT_DELTA_C), "static void ApplyDeltaToStat(")
        self.assertIn("if (value <= 0)", body)
        self.assertIn("*stat = 0;", body)
        self.assertIn("Duel_ClampStat((u32)value)", body)

    def test_apply_adds_scan_atk_and_scan_plus_lasting_def(self):
        body = _function_body(_read(STAT_DELTA_C), "void ApplyEffectStatDeltasToCardInfo(")
        self.assertIn("ApplyDeltaToStat(&gCardInfo.atk, (s32)gEffectScanAtkDelta[slot][col] + (s32)gEffectEotAtkDelta[slot][col]", body)
        self.assertIn("(s32)gEffectOppEndAtkDelta[slot][col]);", body)  # B2
        self.assertIn("gEffectScanDefDelta[slot][col] + (s32)gEffectLastingDefDelta[slot][col]", body)

    def test_reset_all_clears_every_store(self):
        text = _read(STAT_DELTA_C)
        body = _function_body(text, "void EffectStatDelta_ResetAll(")
        self.assertIn("EffectStatDelta_ResetScan();", body)
        self.assertIn("gEffectLastingDefDelta[slot][col] = 0;", body)

    def test_cleared_cell_loses_its_scan_and_lasting_def(self):
        body = _function_body(_read(STAT_DELTA_C), "void EffectStatDelta_OnZoneCleared(")
        for line in ("gEffectScanAtkDelta[slot][col] = 0;", "gEffectScanDefDelta[slot][col] = 0;",
                     "gEffectLastingDefDelta[slot][col] = 0;"):
            self.assertIn(line, body)


class StatDeltaApplySiteTests(unittest.TestCase):
    def setUp(self) -> None:
        self.card_hooks = _read(CARD_HOOKS_C)

    def test_info_bar_static_list_applies_it(self):
        body = _function_body(self.card_hooks, "void ApplyFieldZoneStatsToCardInfo(struct DuelCard *zone)")
        self.assertIn("ApplyEffectAtkScaleToCardInfo(zone);\n  ApplyEffectStatDeltasToCardInfo(zone);", body)

    def test_info_bar_dynamic_branch_applies_it(self):
        body = _function_body(self.card_hooks, "void ApplyFieldZoneStatsToCardInfo(struct DuelCard *zone)")
        dynamic = body[body.index("Duel_TryApplyDynamicZoneStats(zone)"):]
        dynamic = dynamic[:dynamic.index("return;")]
        self.assertIn("ApplyEffectStatDeltasToCardInfo(zone);", dynamic)

    def test_set_final_stat_overlay_list_applies_it(self):
        body = _function_body(self.card_hooks, "void SetFinalStat__Replacement(struct StatMod *ptr)")
        self.assertIn("ApplyEffectAtkScaleToCardInfo(gSetFinalStatZone);\n    ApplyEffectStatDeltasToCardInfo(gSetFinalStatZone);", body)

    def test_the_header_is_included_by_card_hooks(self):
        self.assertIn('#include "effect_stat_delta.h"', self.card_hooks)


class StatDeltaResetSiteTests(unittest.TestCase):
    def test_every_permanent_scan_reset_clears_the_scan_before_the_temp_stages(self):
        text = _read(PERMANENT_HOOKS_C)
        self.assertEqual(text.count("EffectStatDelta_ResetScan();"), 3)
        self.assertEqual(text.count("EffectTurnStages_Reapply();"), 3)
        self.assertIn("EffectStatDelta_ResetScan();\n    ResetTempStagesForFieldCards();\n    EffectTurnStages_Reapply();", text)
        self.assertIn("EffectStatDelta_ResetScan();\n    ResetTempStagesForAllCards();\n    EffectTurnStages_Reapply();", text)
        self.assertIn("EffectStatDelta_ResetScan();\n  ResetTempStagesForAllCards();\n  EffectTurnStages_Reapply();", text)

    def test_duel_start_resets_every_store(self):
        text = _read(CODE_803_C)
        self.assertIn("EffectAtkScale_ResetAll();\n  EffectStatDelta_ResetAll();", text)

    def test_clear_zone_clears_the_monster_cell(self):
        body = _function_body(_read(CODE_803_C), "void ClearZone__Replacement(struct DuelCard *zone)")
        self.assertIn("EffectStatDelta_OnZoneCleared(zone);", body)
        self.assertIn("EffectAtkScale_OnZoneCleared(zone);", body)


class StatDeltaRamMapTests(unittest.TestCase):
    def setUp(self) -> None:
        self.ram = _read(RAM_MAP)

    def test_each_store_is_declared_with_its_size(self):
        for symbol in STAT_DELTA_SYMBOLS:
            with self.subTest(symbol=symbol):
                self.assertRegex(self.ram, rf"_kernel_malloc_ewram_array {symbol}, 0x14\b")

    def test_stores_sit_after_the_name_lock_and_before_the_ai_backup(self):
        lock = self.ram.index("_kernel_malloc_ewram_array gNameLockCardId, 4")
        backup_block = self.ram.index("@ -- AI simulation effect-table backup")
        for symbol in STAT_DELTA_SYMBOLS:
            pos = self.ram.index(f"_kernel_malloc_ewram_array {symbol}, 0x14")
            self.assertGreater(pos, lock)
            self.assertLess(pos, backup_block)

    def test_ai_backup_total_is_the_sum_with_the_stat_delta_stores(self):
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x656", self.ram)
        self.assertIn("0x656", _read(ROOT / "include" / "ai_sim_effect_backup.h"))


class StatDeltaAiBackupTests(unittest.TestCase):
    def test_save_and_restore_visit_the_stat_delta_stores(self):
        text = _read(AI_BACKUP_C)
        save = _function_body(text, "void AiSimEffectBackup_Save(void)")
        restore = _function_body(text, "void AiSimEffectBackup_Restore(void)")
        for symbol in STAT_DELTA_SYMBOLS:
            self.assertIn(f"AiSimEffectBackupOut(b, {symbol},", save)
            self.assertIn(f"AiSimEffectBackupIn(b, {symbol},", restore)


class StatDeltaDocTests(unittest.TestCase):
    def test_effect_data_system_lists_the_op(self):
        self.assertIn("SK_STAT_DELTA", _read(DOC))

    def test_ram_map_doc_lists_the_stores(self):
        text = _read(RAM_DOC)
        for symbol in STAT_DELTA_SYMBOLS:
            self.assertIn(symbol, text)


if __name__ == "__main__":
    unittest.main()
