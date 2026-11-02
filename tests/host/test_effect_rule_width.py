"""RULE flag width: every EFFECT_RULE_* flag fits in the u32 rules fields, and no rule mask is declared u16 or u8 again.

The RULE bits were 16 wide (EffectRuleRow.rules, EffectGrantRow.rules, EffectEquipRow.rules, EffectBinding.rules, the SK_BIND /
SK_EQUIP step mask in EffectScriptStep.s0). The last two bits were used up, so the widths are u32. This test checks:

1. every EFFECT_RULE_* value in the EffectRule enum (include/effect.h) is written "1 << N" with N < 32 (fits 1 << 32);
2. the storage fields are u32 (the row structs, the binding slot and the script step mask);
3. no declaration (variable, parameter, struct field) in the files that carry rule masks is u8, u16, s8 or s16 with a name
   containing "rule". Function names are skipped (Effect_CardRules returns u32; a u16 cardId parameter is not a mask).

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

RULE_WIDTH_BITS = 32
NARROW_TYPES = ("u8", "u16", "s8", "s16")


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


def _struct_body(text: str, name: str) -> str:
    match = re.search(r"struct " + re.escape(name) + r" \{(.*?)\};", _strip_comments(text), re.S)
    if match is None:
        raise AssertionError(f"no struct {name}")
    return match.group(1)


class RuleFlagValueTests(unittest.TestCase):
    def setUp(self) -> None:
        self.values = _rule_enum_values(_read(EFFECT_H))

    def test_enum_has_flags(self) -> None:
        self.assertGreater(len(self.values), 0)

    def test_every_flag_is_one_shift_below_the_width(self) -> None:
        for name, expr in self.values:
            match = re.fullmatch(r"1\s*<<\s*(\d+)", expr.strip())
            self.assertIsNotNone(match, msg=f"{name} = {expr.strip()!r} is not written as 1 << N")
            bit = int(match.group(1))
            self.assertLess(bit, RULE_WIDTH_BITS, msg=f"{name} = 1 << {bit} does not fit {RULE_WIDTH_BITS} bits")
            self.assertLess(1 << bit, 1 << RULE_WIDTH_BITS, msg=name)

    def test_flags_are_distinct_bits(self) -> None:
        bits = [int(re.fullmatch(r"1\s*<<\s*(\d+)", expr.strip()).group(1)) for _, expr in self.values]
        self.assertEqual(len(bits), len(set(bits)))


class RuleStorageWidthTests(unittest.TestCase):
    def test_row_and_step_storage_is_u32(self) -> None:
        effect = _read(EFFECT_H)
        self.assertRegex(_struct_body(effect, "EffectRuleRow"), r"\bu32 rules;")
        self.assertRegex(_struct_body(effect, "EffectGrantRow"), r"\bu32 rules;")
        self.assertRegex(_struct_body(effect, "EffectEquipRow"), r"\bu32 rules;")
        self.assertRegex(_read(EFFECT_SCRIPTS_H), r"\bs32 s0;")

    def test_binding_slot_is_u32(self) -> None:
        self.assertRegex(_struct_body(_read(EFFECT_BIND_C), "EffectBinding"), r"\bu32 rules;")

    def test_step_mask_is_read_as_u32(self) -> None:
        self.assertIn("EffectBind_Record(run->source, target, (u32)step->s0, step->a2)", _read(EFFECT_SKELETON_OPS_C))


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
        self.assertEqual(offenders, [], msg="rule masks must be u32:\n" + "\n".join(offenders))

    def test_rule_functions_take_and_return_u32(self) -> None:
        effect = _strip_comments(_read(EFFECT_H))
        for want in ("u32 Effect_CardRules(u16 cardId);",
                     "u8 Effect_CardHasRule(u16 cardId, u32 rule);",
                     "u8 Effect_ZoneHasRule(const struct DuelCard *zone, u32 rule);",
                     "u8 Effect_GlobalRuleLocks(u32 rule, u16 exceptCardId);",
                     "u8 Effect_RowHasRule(u8 turnRow, u32 rule);"):
            self.assertIn(want, effect)
        skeleton = _strip_comments(_read(EFFECT_SKELETON_H))
        for want in ("u8 EffectGrant_ZoneHasRule(const struct DuelCard *zone, u32 rule);",
                     "u8 EffectEquip_ZoneHasRule(const struct DuelCard *zone, u32 rule);",
                     "u8 EffectBind_Record(struct DuelCard *binder, struct DuelCard *target, u32 rules, u8 flags);",
                     "u8 EffectBind_ZoneHasRule(const struct DuelCard *zone, u32 rule);"):
            self.assertIn(want, skeleton)


if __name__ == "__main__":
    unittest.main()
