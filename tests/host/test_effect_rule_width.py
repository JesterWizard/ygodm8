"""RULE flag width: every RULE mask is u64, every flag fits, and no rule mask is declared u32, u16 or u8 again.

The RULE bits were 16 wide, then 32 (c0f9a60), then 64 (PG17): the rules fields (EffectRuleRow, EffectGrantRow, EffectEquipRow,
EffectBinding) and the readers take u64. Bits 0..30 are enum members of enum EffectRule, unchanged. Bit 31 and up are
"#define EFFECT_RULE_X ((u64)1 << N)" below the enum, because an enum is 32-bit (agbcc truncates a 64-bit enumerator) and an
enumerator at bit 31 is negative and sign-extends. SK_BIND / SK_EQUIP keep their mask in sEffectStepRuleMasks (u64, generated); the step's s0 is
its index, since s0 is 32 bits. This test checks:

1. every flag is an enum member 1 << N with N <= 30, or a #define ((u64)1 << N) with 31 <= N <= 63; no bit is used twice;
2. the storage fields are u64 (the row structs, the binding slot), and s0 is still s32;
3. the SK_BIND / SK_EQUIP steps read their mask through EffectStep_RuleMask and no step line carries a mask inline;
4. no declaration (variable, parameter, struct field) in the files that carry rule masks is u32, u16, u8, s8 or s16 with a
   name containing "rule". Function names are skipped (a u16 cardId parameter is not a mask).

Grep-level on purpose: it reads the sources as text, no compile.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EFFECT_BIND_C = ROOT / "src_custom" / "effect_system" / "effect_bind.c"
EFFECT_SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
EFFECT_SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
DYNAMIC_EQUIP_C = ROOT / "src_custom" / "spell_effects" / "dynamic_equip.c"
EFFECT_TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"

# Every file that declares or stores a rule mask (the files changed by the width change).
RULE_MASK_FILES = (
    EFFECT_H,
    EFFECT_SKELETON_H,
    EFFECT_SCRIPTS_H,
    EFFECT_C,
    EFFECT_BIND_C,
    EFFECT_SCRIPTS_C,
    EFFECT_SKELETON_OPS_C,
    DYNAMIC_EQUIP_C,
)

RULE_WIDTH_BITS = 64
ENUM_MAX_BIT = 30
NARROW_TYPES = ("u32", "u16", "u8", "s8", "s16")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def _rule_enum_values(text: str) -> list[tuple[str, str]]:
    block = re.search(r"enum EffectRule \{(.*?)\};", _strip_comments(text), re.S)
    if block is None:
        raise AssertionError("include/effect.h: no enum EffectRule")
    return re.findall(r"(EFFECT_RULE_[A-Z_]+)\s*=\s*([^,]+),", block.group(1))


def _rule_defines(text: str) -> list[tuple[str, str]]:
    return re.findall(r"#define\s+(EFFECT_RULE_[A-Z_0-9]+)\s+(\(\(u64\)1\s*<<\s*\d+\))", _strip_comments(text))


def _struct_body(text: str, name: str) -> str:
    match = re.search(r"struct " + re.escape(name) + r" \{(.*?)\};", _strip_comments(text), re.S)
    if match is None:
        raise AssertionError(f"no struct {name}")
    return match.group(1)


class RuleFlagValueTests(unittest.TestCase):
    def setUp(self) -> None:
        self.header = _read(EFFECT_H)
        self.values = _rule_enum_values(self.header)
        self.defines = _rule_defines(self.header)

    def test_enum_has_flags(self) -> None:
        self.assertGreater(len(self.values), 0)

    def test_enum_members_stay_below_bit_31(self) -> None:
        for name, expr in self.values:
            match = re.fullmatch(r"1\s*<<\s*(\d+)", expr.strip())
            self.assertIsNotNone(match, msg=f"{name} = {expr.strip()!r} is not written as 1 << N")
            bit = int(match.group(1))
            self.assertLessEqual(bit, ENUM_MAX_BIT, msg=f"{name} = 1 << {bit}: bit 31 and up are #define flags")

    def test_defines_are_u64_shifts_from_bit_31_to_63(self) -> None:
        for name, expr in self.defines:
            bit = int(re.search(r"<<\s*(\d+)", expr).group(1))
            self.assertTrue(31 <= bit < RULE_WIDTH_BITS, msg=f"{name} = ((u64)1 << {bit}) is outside 31..63")

    def test_flags_are_distinct_bits(self) -> None:
        bits = [int(re.fullmatch(r"1\s*<<\s*(\d+)", expr.strip()).group(1)) for _, expr in self.values]
        bits += [int(re.search(r"<<\s*(\d+)", expr).group(1)) for _, expr in self.defines]
        self.assertEqual(len(bits), len(set(bits)))


class RuleStorageWidthTests(unittest.TestCase):
    def test_row_storage_is_u64(self) -> None:
        effect = _read(EFFECT_H)
        self.assertRegex(_struct_body(effect, "EffectRuleRow"), r"\bu64 rules;")
        self.assertRegex(_struct_body(effect, "EffectGrantRow"), r"\bu64 rules;")
        self.assertRegex(_struct_body(effect, "EffectEquipRow"), r"\bu64 rules;")

    def test_script_step_s0_is_still_32_bits(self) -> None:
        self.assertRegex(_read(EFFECT_SCRIPTS_H), r"\bs32 s0;")

    def test_binding_slot_is_u64(self) -> None:
        self.assertRegex(_struct_body(_read(EFFECT_BIND_C), "EffectBinding"), r"\bu64 rules;")

    def test_step_mask_is_read_through_the_step_table(self) -> None:
        self.assertIn("EffectBind_Record(run->source, target, EffectStep_RuleMask(step), step->a2)",
                      _read(EFFECT_SKELETON_OPS_C))
        self.assertIn("u64 EffectStep_RuleMask(const struct EffectScriptStep *step)", _read(EFFECT_SCRIPTS_C))
        self.assertIn("static const u64 sEffectStepRuleMasks[", _read(EFFECT_TABLE_INC))

    def test_bind_and_equip_steps_carry_an_index_not_a_mask(self) -> None:
        steps = [line for line in _read(EFFECT_TABLE_INC).splitlines()
                 if "EFFECT_SCRIPT_SK_BIND" in line or "EFFECT_SCRIPT_SK_EQUIP" in line]
        self.assertTrue(steps, msg="no SK_BIND / SK_EQUIP steps in the generated table")
        for line in steps:
            self.assertNotIn("EFFECT_RULE_", line, msg=line)


class RuleMaskDeclarationTests(unittest.TestCase):
    # A declaration: a narrow type, a name, then anything but "(" (a function name is not a mask). Covers parameters,
    # locals, struct fields and the return type of a function whose name does not contain "rule".
    DECL = re.compile(r"\b(?:%s)\s+\**\s*([A-Za-z_]\w*)\b(?!\s*\()" % "|".join(NARROW_TYPES))

    def test_no_narrow_rule_declaration_in_rule_mask_files(self) -> None:
        offenders = []
        for path in RULE_MASK_FILES:
            text = _strip_comments(_read(path))
            for lineno, line in enumerate(text.splitlines(), 1):
                for match in self.DECL.finditer(line):
                    if "rule" in match.group(1).lower():
                        offenders.append(f"{path.relative_to(ROOT)}:{lineno}: {match.group(0)}")
        self.assertEqual(offenders, [], msg="rule masks must be u64:\n" + "\n".join(offenders))

    def test_rule_functions_take_and_return_u64(self) -> None:
        effect = _strip_comments(_read(EFFECT_H))
        for want in ("u64 Effect_CardRules(u16 cardId);",
                     "u8 Effect_CardHasRule(u16 cardId, u64 rule);",
                     "u8 Effect_ZoneHasRule(const struct DuelCard *zone, u64 rule);",
                     "u8 Effect_GlobalRuleLocks(u64 rule, u16 exceptCardId);",
                     "u8 Effect_RowHasRule(u8 turnRow, u64 rule);"):
            self.assertIn(want, effect)
        skeleton = _strip_comments(_read(EFFECT_SKELETON_H))
        for want in ("u8 EffectGrant_ZoneHasRule(const struct DuelCard *zone, u64 rule);",
                     "u8 EffectEquip_ZoneHasRule(const struct DuelCard *zone, u64 rule);",
                     "u8 EffectBind_Record(struct DuelCard *binder, struct DuelCard *target, u64 rules, u8 flags);",
                     "u8 EffectBind_ZoneHasRule(const struct DuelCard *zone, u64 rule);"):
            self.assertIn(want, skeleton)


if __name__ == "__main__":
    unittest.main()
