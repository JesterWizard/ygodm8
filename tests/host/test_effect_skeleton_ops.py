"""Skeleton step ops (EFFECT_SCRIPT_SK_*): controller-relative targets and the filter table.

The ops must never reach for fixed rows; the generator must map every SK_ op and emit an
empty filter at sEffectFilters[0]; the generated legacy step rows only gained a trailing 0.
"""

from __future__ import annotations

import importlib.util
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
SKELETON_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_PICK_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_pick.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EWRAM_S = ROOT / "asm" / "ram_map_ewram.s"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"

FORBIDDEN_IN_SKELETON = (
    "PLAYER_MONSTER_ROW",
    "OPPONENT_MONSTER_ROW",
    "PLAYER_BACKROW",
    "OPPONENT_BACKROW",
    "gFixedZones",
    "APPEND_DATA",
)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


class TestEffectSkeletonOps(unittest.TestCase):
    def test_skeleton_sample_renders(self):
        result = subprocess.run(
            [sys.executable, str(GENERATOR), "--check-skeleton-sample"],
            cwd=str(ROOT),
            capture_output=True,
            text=True,
        )
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn("skeleton sample ok", result.stdout)

    def test_skeleton_ops_use_no_fixed_rows(self):
        text = SKELETON_C.read_text(encoding="utf-8")
        for token in FORBIDDEN_IN_SKELETON:
            self.assertNotIn(token, text, msg=f"{token} must not appear in effect_skeleton_ops.c")

    def test_every_skeleton_enum_is_mapped_in_generator(self):
        header = EFFECT_SCRIPTS_H.read_text(encoding="utf-8")
        names = sorted(set(re.findall(r"\bEFFECT_SCRIPT_SK_[A-Z_]+\b", header)))
        self.assertGreaterEqual(len(names), 12)
        mapped = set(GEN.OP_ENUM.values())
        unmapped = [n for n in names if n not in mapped]
        self.assertEqual(unmapped, [])

    def test_generated_table_has_empty_filter_at_index_zero(self):
        text = TABLE_INC.read_text(encoding="utf-8")
        self.assertIn("static const struct EffectFilter sEffectFilters[", text)
        self.assertIn(
            "{ EFFECT_FILTER_KIND_ANY, 0, 0, 0, 0, 0, 0xFF, 0, 0xFFFF, 0, 0xFFFF, CARD_NONE, 0, 0, NULL }, /* 0 */",
            text,
        )

    def test_legacy_step_rows_gained_only_filter_column(self):
        text = TABLE_INC.read_text(encoding="utf-8")
        # Legacy ops only: SK_ rows carry a real filter index (filter 0 means "any card").
        rows = re.findall(r"^  \{ EFFECT_SCRIPT_(?!SK_)[A-Z_]+, .*\},$", text, re.M)
        self.assertGreater(len(rows), 0)
        for row in rows:
            self.assertRegex(row, r", 0 \},$", msg=row)
            self.assertEqual(row.count(","), 6, msg=row)  # op, a0, a1, a2, s0, filter

    def test_skeleton_header_declares_the_public_surface(self):
        header = SKELETON_H.read_text(encoding="utf-8")
        for symbol in (
            "EffectFilter_MatchCard",
            "EffectSkeleton_RunStep",
            "EffectSkeleton_IsSkeletonOp",
            "EffectFilter_Get",
            "EFFECT_COUNT_ALL 0xFF",
        ):
            self.assertIn(symbol, header)

    def test_pick_helper_is_the_only_skeleton_file_with_fixed_rows(self):
        text = SKELETON_PICK_C.read_text(encoding="utf-8")
        self.assertIn("gFixedZones", text)
        self.assertNotIn("APPEND_DATA", text)
        self.assertNotIn("PLAYER_MONSTER_ROW", text)
        self.assertNotIn("OPPONENT_MONSTER_ROW", text)

    def test_pick_helper_keeps_pick_state_in_ewram_not_static_ram(self):
        text = SKELETON_PICK_C.read_text(encoding="utf-8")
        for symbol in (
            "gEffectSkelPickChosen",
            "gEffectSkelPickCandidates",
            "gEffectSkelPickCount",
            "gEffectSkelPickCancelled",
        ):
            self.assertRegex(text, rf"extern [^;]*\b{symbol}\b", msg=symbol)
        for line in text.splitlines():
            self.assertFalse(
                re.match(r"^static\s+(?!.*\()", line),
                msg=f"file-scope static RAM in effect_skeleton_pick.c: {line}",
            )

    def test_pick_symbols_are_allocated_in_ewram_map(self):
        text = EWRAM_S.read_text(encoding="utf-8")
        self.assertRegex(text, r"_kernel_malloc_ewram gEffectSkelPickChosen, 4\b")
        self.assertRegex(text, r"_kernel_malloc_ewram_array gEffectSkelPickCandidates, 0x50\b")
        self.assertRegex(text, r"_kernel_malloc_ewram gEffectSkelPickCount, 1\b")
        self.assertRegex(text, r"_kernel_malloc_ewram gEffectSkelPickCancelled, 1\b")
        header = SKELETON_H.read_text(encoding="utf-8")
        self.assertIn("#define EFFECT_SKEL_PICK_MAX (MAX_ZONES_IN_ROW * 4)", header)

    def test_pick_bit_constants_are_public(self):
        header = SKELETON_H.read_text(encoding="utf-8")
        self.assertRegex(header, r"#define EFFECT_STEP_PICK\s+0x80\b")
        self.assertRegex(header, r"#define EFFECT_STEP_A1_MASK\s+0x7F\b")

    def test_ops_mask_pick_bit_before_reading_zone_or_mode(self):
        text = SKELETON_C.read_text(encoding="utf-8")
        self.assertIn("plain.a1 &= EFFECT_STEP_A1_MASK;", text)
        self.assertIn("if (!(step->a1 & EFFECT_STEP_PICK))", text)

    def test_generator_renders_pick_bit_on_allowed_ops(self):
        cases = {
            "destroy": ({"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1,
                         "pick": True},
                        r"EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_OPP, \(EFFECT_ZONE_MONSTERS \| EFFECT_STEP_PICK\), 1, 0, 0 \}"),
            "return": ({"op": "SK_RETURN_TO_HAND", "who": "BOTH", "count": 1, "pick": True},
                       r"EFFECT_SCRIPT_SK_RETURN_TO_HAND, EFFECT_WHO_BOTH, \(EFFECT_ZONE_MONSTERS \| EFFECT_STEP_PICK\), 1, 0, 0 \}"),
            "banish": ({"op": "SK_BANISH", "who": "SELF", "zone": "FIELD", "count": 1, "pick": True},
                       r"EFFECT_SCRIPT_SK_BANISH, EFFECT_WHO_SELF, \(EFFECT_ZONE_FIELD \| EFFECT_STEP_PICK\), 1, 0, 0 \}"),
            "stage_temp": ({"op": "SK_STAGE", "who": "SELF", "mode": "TEMP", "count": 1, "amount": 1,
                            "pick": True},
                           r"EFFECT_SCRIPT_SK_STAGE, EFFECT_WHO_SELF, \(1 \| EFFECT_STEP_PICK\), 1, 1, 0 \}"),
        }
        for name, (step, pattern) in cases.items():
            script = {"cardId": "DARK_MAGICIAN", "kind": "SPELL", "steps": [step]}
            text = GEN.render_scripts_table([script], "test", card_ids={"DARK_MAGICIAN": 0x23})
            self.assertRegex(text, pattern, msg=name)

    def test_generator_leaves_non_pick_rows_unchanged(self):
        step = {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": False}
        script = {"cardId": "DARK_MAGICIAN", "kind": "SPELL", "steps": [step]}
        text = GEN.render_scripts_table([script], "test", card_ids={"DARK_MAGICIAN": 0x23})
        self.assertNotIn("EFFECT_STEP_PICK", text)
        self.assertRegex(text, r"EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_OPP, EFFECT_ZONE_MONSTERS, 1, 0, 0 \}")

    def test_generator_rejects_bad_pick_steps(self):
        bad = [
            {"op": "SK_DRAW", "who": "SELF", "count": 1, "pick": True},
            {"op": "SK_SEARCH", "count": 1, "pick": True},
            # PG25: a hand pick is allowed (Tribute Doll); a Deck pick is allowed too from INF3 (a Graveyard pick as well); BANISHED is refused.
            {"op": "SK_SPECIAL_SUMMON", "from": "BANISHED", "count": 1, "pick": True},
            {"op": "SK_STAGE_PER_COUNT", "who": "SELF", "zone": "GRAVEYARD", "amount": 1,
             "pick": True},
            # PG42: a Graveyard pick is allowed (Guardian Eatos, up to 5); a HAND pick is still refused.
            {"op": "SK_BANISH", "who": "SELF", "zone": "HAND", "count": 1, "pick": True},
            {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": "ALL", "pick": True},
            {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 2, "pick": True},
            {"op": "SK_RETURN_TO_HAND", "who": "OPP", "count": "ALL", "pick": True},
            {"op": "SK_STAGE", "who": "OPP", "mode": "PERM", "count": 2, "amount": 1, "pick": True},
            {"op": "SK_STAGE", "mode": "SELF_PERM", "amount": -1, "pick": True},
            {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": "yes"},
        ]
        for step in bad:
            script = {"cardId": "DARK_MAGICIAN", "kind": "SPELL", "steps": [step]}
            with self.assertRaises(SystemExit, msg=repr(step)) as ctx:
                GEN.render_scripts_table([script], "test", card_ids={"DARK_MAGICIAN": 0x23})
            self.assertIn("DARK_MAGICIAN", str(ctx.exception))

    def test_generator_rejects_unknown_skeleton_key(self):
        script = {
            "cardId": "DARK_MAGICIAN",
            "kind": "SPELL",
            "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1, "bogus": 3}],
        }
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([script], "test", card_ids={"DARK_MAGICIAN": 0x23})
        self.assertIn("DARK_MAGICIAN", str(ctx.exception))

    def test_generator_dedups_filters(self):
        script = {
            "cardId": "DARK_MAGICIAN",
            "kind": "SPELL",
            "steps": [
                {"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1,
                 "filter": {"card_kind": "MONSTER", "face_up_only": True}},
                {"op": "SK_DESTROY", "who": "SELF", "zone": "MONSTERS", "count": 1,
                 "filter": {"card_kind": "MONSTER", "face_up_only": True}},
                {"op": "SK_DESTROY", "who": "SELF", "zone": "FIELD", "count": "ALL", "filter": {}},
            ],
        }
        text = GEN.render_scripts_table([script], "test", card_ids={"DARK_MAGICIAN": 0x23})
        self.assertIn("sEffectFilters[2]", text)
        self.assertIn(
            "{ EFFECT_FILTER_KIND_MONSTER, EFFECT_FILTER_FACE_UP_ONLY, 0, 0, 0, 0, 0xFF, 0, 0xFFFF, 0, 0xFFFF, CARD_NONE, 0, 0, NULL }, /* 1 */",
            text,
        )
        # The empty filter {} maps back to index 0.
        self.assertRegex(text, r"EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_SELF, EFFECT_ZONE_FIELD, EFFECT_COUNT_ALL, 0, 0 \}")


if __name__ == "__main__":
    unittest.main()
