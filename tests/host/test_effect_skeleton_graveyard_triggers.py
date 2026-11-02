"""Task GY1: Graveyard turn triggers (GY_STANDBY, GY_END_PHASE) and Darklord Marie.

A card in a Graveyard runs its Standby or End Phase row once per Graveyard copy. The guards find the copy's position (bottom to
top) on the fixed duelist's side, and ResolveController reads that duelist from the context (gyFixed), not from the event.
Darklord Marie is the first card converted: GY_STANDBY, 200 LP for her owner, and her legacy turn-scan code is gone.

Part 1 checks the manifest row, the generated tables and the registry row. Part 2 checks the C side (the context fields, the
guards, ResolveController, every run construction site, the removed legacy wiring). Part 3 runs the generator's own check.
"""

from __future__ import annotations

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
EFFECT_H = ROOT / "include" / "effect.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EFFECT_SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
LEGACY_MARIE = ROOT / "src_custom" / "turn_effects" / "darklord_marie.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, head: str) -> str:
    start = text.index(head)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace:i + 1]
    raise AssertionError(f"no body for {head}")


class Part1ManifestAndGenerated(unittest.TestCase):
    def test_manifest_row_is_the_standby_with_200_lp_for_self(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        rows = [s for s in scripts if s["cardId"] == "DARKLORD_MARIE"]
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "GY_STANDBY")
        self.assertEqual(rows[0]["steps"], [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 200}])
        self.assertNotIn("opt", rows[0])

    def test_generated_table_has_the_marie_steps_and_entry(self):
        table = _read(TABLE_INC)
        self.assertIn("static const struct EffectScriptStep sDARKLORD_MARIESteps", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_SELF, 0, 0, 200, 0 },", table)

    def test_registry_row_is_a_per_copy_standby_row_on_the_turn_event(self):
        registry = _read(REGISTRY_INC)
        self.assertIn(
            "    DARKLORD_MARIE,\n    EFFECT_KIND_PERMANENT,\n    EFFECT_TYPE_TRIGGER,\n    EFFECT_EVENT_ON_TURN_STANDBY,\n"
            "    EFFECT_META_NONE,\n    EFFECT_FLAG_PER_COPY,\n    EffectCond_SkelGyStandby,\n    NULL,\n    NULL,\n"
            "    EffectOp_RunScript,",
            registry)

    def test_no_turn_kind_row_and_no_opt_on_the_graveyard_triggers(self):
        registry = _read(REGISTRY_INC)
        marie = registry[registry.index("    DARKLORD_MARIE,"):]
        marie = marie[:marie.index("}, /* row")]
        self.assertNotIn("EFFECT_KIND_TURN", marie)
        self.assertNotIn("EFFECT_FLAG_OPT", marie)


class Part2CSide(unittest.TestCase):
    def test_both_contexts_carry_the_graveyard_fields_with_0xff_default(self):
        effect_h = _read(EFFECT_H)
        self.assertRegex(effect_h, r"struct EffectCtx \{[^}]*u8 gyFixed;\s*u8 gyIndex;")
        skeleton_h = _read(SKELETON_H)
        self.assertRegex(skeleton_h, r"struct EffectRunCtx \{[\s\S]*?u8 gyFixed;\s*u8 gyIndex;[\s\S]*?u8 summonFixed;\s*\};")

    def test_init_helpers_set_0xff(self):
        text = _read(EFFECT_C)
        for head in ("static void InitCtxActivate(", "static void InitCtxEvent("):
            body = _function_body(text, head)
            self.assertIn("ctx->gyFixed = 0xFF;", body, head)
            self.assertIn("ctx->gyIndex = 0xFF;", body, head)

    def test_every_run_construction_site_copies_or_clears_the_fields(self):
        # Effect_ScriptRunFor (the gate and the run of an event) and EffectOp_RunScript copy the context's fields.
        text = _read(EFFECT_C)
        self.assertIn("run->gyFixed = ctx->gyFixed;", _function_body(text, "u8 Effect_ScriptRunFor("))
        self.assertIn("run.gyFixed = ctx->gyFixed;", _function_body(text, "enum DuelActionResult EffectOp_RunScript("))
        # The runs built from nothing (a script run with no context, a filter match owned by a card) are 0xFF.
        self.assertIn("run.gyFixed = 0xFF;", _function_body(_read(EFFECT_SCRIPTS_C), "u8 EffectScript_Run("))
        self.assertIn("run.gyFixed = 0xFF;", _function_body(_read(SKELETON_OPS_C), "u8 EffectFilter_MatchCardOwnedBy("))

    def test_resolve_controller_reads_gy_fixed_before_the_switch(self):
        body = _function_body(_read(EFFECT_C), "static u8 ResolveController(")
        self.assertIn("ctx->gyFixed <= DUEL_OPPONENT", body)
        self.assertLess(body.index("ctx->gyFixed <= DUEL_OPPONENT"), body.index("switch (ctx->kind)"))
        self.assertIn("TurnDuelistOfFixed(ctx->gyFixed)", body)

    def test_guards_are_defined_and_declared(self):
        triggers = _read(TRIGGERS_C)
        self.assertIn("u8 EffectCond_SkelGyStandby(struct EffectCtx *ctx)", triggers)
        self.assertIn("u8 EffectCond_SkelGyEndPhase(struct EffectCtx *ctx)", triggers)
        self.assertIn("u8 EffectCond_SkelGyStandby(struct EffectCtx *ctx);", _read(SKELETON_H))
        self.assertIn("u8 EffectCond_SkelGyEndPhase(struct EffectCtx *ctx);", _read(SKELETON_H))

    def test_standby_uses_the_event_controller_and_end_phase_the_other_duelist(self):
        triggers = _read(TRIGGERS_C)
        standby = _function_body(triggers, "u8 EffectCond_SkelGyStandby(")
        end = _function_body(triggers, "u8 EffectCond_SkelGyEndPhase(")
        self.assertIn("GraveyardOwnerGuard(ctx, ev->controller)", standby)
        self.assertIn("GraveyardOwnerGuard(ctx, OtherFixedDuelist(ev->controller))", end)

    def test_guard_counts_graveyard_copies_and_sets_the_position(self):
        body = _function_body(_read(TRIGGERS_C), "static u8 GraveyardOwnerGuard(")
        self.assertIn("GraveyardExpand_GetCount(fixedDuelist)", body)
        self.assertIn("GraveyardExpand_GetCardAt(fixedDuelist, i)", body)
        self.assertIn("ctx->gyFixed = fixedDuelist;", body)
        self.assertIn("ctx->gyIndex = i;", body)
        self.assertIn("ctx->zone = NULL;", body)
        self.assertIn("return SkelTargetGate(ctx);", body)

    def test_legacy_marie_is_removed_and_the_gy_scan_stays_for_other_cards(self):
        self.assertFalse(LEGACY_MARIE.exists())
        hooks = _read(TURN_HOOKS_C)
        self.assertNotIn("DARKLORD_MARIE", hooks)
        self.assertNotIn("ActivateDarklordMarieTurnEffect", hooks)
        # The legacy Graveyard scan still runs for the cards that use it (rows 6 and 7).
        self.assertIn("static void ScanTurnEffectGraveyard__Hook(", hooks)
        self.assertIn("ScanTurnEffectGraveyard__Hook(6, ACTIVE_DUELIST, FALSE);", hooks)
        self.assertIn("{ GIANT_GERM, MatchGraveyardRows", hooks)

    def test_tally_row_removed_and_total_matches_the_rows(self):
        tally = _read(TALLY_MD)
        self.assertNotIn("Darklord Marie", tally)
        total = int(re.search(r"- `(\d+)` effects", tally).group(1))
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(total, len(rows))

    def test_layout_48_is_declared_titled_and_second_to_last(self):
        # LB1 appends layouts 64 to 67 after the old last entry: from-the-end indices are four further out.
        # OPT1 appends layout 63 (--layout 63) after the old last entry: from-the-end indices are one further out.
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_DarklordMarie;",
                      _read(ROOT / "include" / "debug_menu_screenshot_layouts.h"))
        entries = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(entries[-22], "sScreenshotLayout_DarklordMarie")
        self.assertEqual(entries[-21], "sScreenshotLayout_DestinyHeroMalicious")  # GY_IGNITION: Malicious is --layout 49, the last entry
        layout = _read(LAYOUTS_C)
        self.assertIn("{ DARKLORD_MARIE, KURIBOH, CARD_NONE },", layout)


class Part3GeneratorCheck(unittest.TestCase):
    def test_generator_skeleton_sample_check_passes(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=str(ROOT),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("graveyard trigger rules ok (4 rejections, 2 triggers)", result.stdout)


if __name__ == "__main__":
    unittest.main()
