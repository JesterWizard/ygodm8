"""PG12: battle and summon RULE flags (with a param), and six pre-GX conversions.

The flags are EFFECT_RULE_* bits 22..27 (include/effect.h). Their RULE rows (src_custom/generated/effect_registry.inc) carry
the param column. The legacy card-specific code for Obnoxious Celtic Guardian, Kishido Spirit, Piranha Army, The Sanctuary
in the Sky, Gravekeeper's Vassal and Barrier Statue of the Stormwinds is gone (the Kishido and Sanctuary activation bodies
stay: they place the card). The tests pin structure and wiring, not counts or end positions.
"""

from __future__ import annotations

import re
import shutil
import subprocess
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EFFECT_H = ROOT / "include" / "effect.h"
MONSTER_EFFECTS_H = ROOT / "include" / "constants" / "monster_effects.h"
REGISTRY = ROOT / "src_custom" / "generated" / "effect_registry.inc"
GLOBAL_RULES = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
BATTLE = ROOT / "src_custom" / "battle_damage_hooks.c"
DUEL_HELPERS = ROOT / "src_custom" / "duel_helpers.c"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"

PG12_FLAGS = {
    "BATTLE_IMMUNE_VS_ATK_MIN": 22,
    "BATTLE_IMMUNE_EQUAL_ATK": 23,
    "DOUBLE_DIRECT_BATTLE_DAMAGE": 24,
    "BATTLE_DAMAGE_ZERO_FOR_TYPE": 25,
    "BATTLE_DAMAGE_AS_EFFECT": 26,
    "SS_ONLY_ATTRIBUTE": 27,
}

PG12_ROWS = [
    "  { OBNOXIOUS_CELTIC_GUARDIAN, EFFECT_RULE_BATTLE_IMMUNE_VS_ATK_MIN, 0, 1900 },",
    "  { KISHIDO_SPIRIT, EFFECT_RULE_BATTLE_IMMUNE_EQUAL_ATK, 0, 0 },",
    "  { PIRANHA_ARMY, EFFECT_RULE_DOUBLE_DIRECT_BATTLE_DAMAGE, 0, 0 },",
    "  { THE_SANCTUARY_IN_THE_SKY, EFFECT_RULE_BATTLE_DAMAGE_ZERO_FOR_TYPE, 0, TYPE_FAIRY },",
    "  { GRAVEKEEPERS_VASSAL, EFFECT_RULE_BATTLE_DAMAGE_AS_EFFECT, 0, 0 },",
    "  { BARRIER_STATUE_OF_THE_STORMWINDS, EFFECT_RULE_SS_ONLY_ATTRIBUTE, 0, ATTRIBUTE_WIND },",
]

LEGACY_SYMBOLS = [
    "ApplyObnoxiousCelticGuardianBattleProtection",
    "ApplyPiranhaArmyDoubleDirectDamage",
    "ApplySanctuaryInTheSkyBattleDamageProtection",
    "IsKishidoSpiritActiveForDuelist",
    "BarrierStatueOfTheStormwinds_BlocksSpecialSummon",
    "CanActivateGRAVEKEEPERS_VASSAL",
    "ActivateGRAVEKEEPERS_VASSALEffect",
    "CanActivateBARRIER_STATUE_OF_THE_STORMWINDS",
    "ActivateBARRIER_STATUE_OF_THE_STORMWINDSEffect",
]

LEGACY_FILES = [
    "src_custom/battle_effects/obnoxious_celtic_guardian.c",
    "src_custom/battle_effects/piranha_army.c",
    "include/piranha_army.h",
    "src_custom/activated_effects/gravekeepers_vassal.c",
    "src_custom/activated_effects/barrier_statue_of_the_stormwinds.c",
    "src_custom/card_passives/barrier_statue_wind_lock.c",
    "include/barrier_statue_wind_lock.h",
]

# Enum names that must keep their position: KAIBAMAN onward in monster_effects.h (the tables index them).
MONSTER_EFFECT_ANCHORS = ["MONSTER_EFFECT_KAIBAMAN", "MONSTER_EFFECT_NEEDLE_WORM", "MONSTER_EFFECT_CANNON_SOLDIER",
                          "MONSTER_EFFECT_WEATHER_REPORT", "MONSTER_EFFECT_STEALTH_BIRD"]


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _head(rel: str) -> str | None:
    """The text of a file at HEAD, or None when git or the file is not available (the test then skips that comparison)."""
    git = shutil.which("git")
    if git is None:
        return None
    result = subprocess.run([git, "-C", str(ROOT), "show", f"HEAD:{rel}"], capture_output=True, text=True)
    return result.stdout if result.returncode == 0 else None


def _enum_values(text: str, enum_name: str) -> dict[str, int | None]:
    """Name -> explicit value (None when the enumerator has no '= value') of enum enum_name, in declaration order."""
    block = re.search(r"enum\s+" + enum_name + r"\s*\{(.*?)\};", text, re.S)
    assert block is not None, f"enum {enum_name} not found"
    body = re.sub(r"/\*.*?\*/", "", block.group(1), flags=re.S)
    values: dict[str, int | None] = {}
    for item in body.split(","):
        item = item.strip()
        if not item:
            continue
        m = re.match(r"([A-Z_0-9]+)\s*(?:=\s*(.+))?$", item)
        if m is None:
            continue
        expr = m.group(2)
        values[m.group(1)] = None if expr is None else _eval_shift(expr.strip())
    return values


def _eval_shift(expr: str) -> int:
    m = re.fullmatch(r"(\d+)\s*<<\s*(\d+)", expr)
    if m:
        return int(m.group(1)) << int(m.group(2))
    return int(expr, 0)


def _monster_effect_positions(text: str) -> dict[str, int]:
    """Index of each enumerator in the monster-effect enum, counting every item (so a removed slot moves the later ones)."""
    block = re.search(r"enum\s*\{(.*?)\};", text, re.S)
    assert block is not None
    body = re.sub(r"/\*.*?\*/", "", block.group(1), flags=re.S)
    names = [m.group(1) for m in re.finditer(r"\b(MONSTER_EFFECT_[A-Z0-9_]+)\b", body)]
    return {name: index for index, name in enumerate(names)}


class Pg12FlagTests(unittest.TestCase):
    def setUp(self):
        self.enum = _enum_values(_read(EFFECT_H), "EffectRule")

    def test_new_flags_are_declared_at_their_bits(self):
        for name, bit in PG12_FLAGS.items():
            self.assertIn(f"EFFECT_RULE_{name}", self.enum, msg=name)
            self.assertEqual(self.enum[f"EFFECT_RULE_{name}"], 1 << bit, msg=name)

    def test_all_flags_fit_the_u32_masks(self):
        for name, value in self.enum.items():
            self.assertIsNotNone(value, msg=name)
            self.assertLess(value, 1 << 32, msg=name)

    def test_existing_flags_keep_their_bits_against_head(self):
        head_text = _head("include/effect.h")
        if head_text is None:
            self.skipTest("git HEAD of include/effect.h is not available")
        head = _enum_values(head_text, "EffectRule")
        for name, value in head.items():
            self.assertEqual(self.enum.get(name), value, msg=f"{name} moved or changed")

    def test_param_row_field_is_declared(self):
        text = _read(EFFECT_H)
        self.assertRegex(text, r"struct EffectRuleRow \{\s*u16 cardId;\s*u32 rules;\s*u8 whileCond;\s*u16 param;[^}]*\};")
        self.assertRegex(text, r"u16 Effect_CardRuleParam\(u16 cardId\);")
        self.assertRegex(text, r"u8 Effect_GlobalRuleParamMatch\(u32 rule, u16 value\);")
        self.assertRegex(text, r"u8 Effect_GlobalRuleParamMismatch\(u32 rule, u16 value\);")
        self.assertRegex(text, r"u8 Effect_SpecialSummonBlockedByAttribute\(u16 cardId\);")


class Pg12RegistryTests(unittest.TestCase):
    def setUp(self):
        self.registry = _read(REGISTRY)

    def test_rule_rows_render(self):
        for row in PG12_ROWS:
            self.assertIn(row, self.registry)

    def test_manifest_rows_are_rule_entries_with_the_param(self):
        import json
        scripts = json.loads(_read(MANIFEST))["scripts"]
        by_card = {s["cardId"]: s for s in scripts if s.get("trigger") == "RULE"}
        self.assertEqual(by_card["OBNOXIOUS_CELTIC_GUARDIAN"]["param"], 1900)
        self.assertEqual(by_card["THE_SANCTUARY_IN_THE_SKY"]["param"], "FAIRY")
        self.assertEqual(by_card["BARRIER_STATUE_OF_THE_STORMWINDS"]["param"], "WIND")
        self.assertNotIn("param", by_card["KISHIDO_SPIRIT"])
        self.assertEqual(by_card["KISHIDO_SPIRIT"]["rules"], ["BATTLE_IMMUNE_EQUAL_ATK"])

    def test_generator_refuses_bad_params(self):
        import importlib.util
        spec = importlib.util.spec_from_file_location("generate_effect_scripts",
                                                      ROOT / "tools" / "generate_effect_scripts.py")
        gen = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(gen)
        bad = [
            [{"cardId": "OBNOXIOUS_CELTIC_GUARDIAN", "trigger": "RULE", "rules": ["BATTLE_IMMUNE_VS_ATK_MIN"]}],
            [{"cardId": "PIRANHA_ARMY", "trigger": "RULE", "rules": ["DOUBLE_DIRECT_BATTLE_DAMAGE"], "param": 2}],
        ]
        for entries in bad:
            with self.assertRaises(SystemExit):
                gen.render_rule_table(entries, gen.load_card_ids())


class Pg12LegacyRemovalTests(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_legacy_symbols_are_gone_from_source_and_include(self):
        for root in ("src_custom", "include"):
            for path in (ROOT / root).rglob("*"):
                if path.suffix not in (".c", ".h", ".inc"):
                    continue
                text = path.read_text(encoding="utf-8", errors="replace")
                for symbol in LEGACY_SYMBOLS:
                    self.assertNotIn(symbol, text, msg=f"{symbol} still in {path.relative_to(ROOT)}")


class Pg12CheckSiteTests(unittest.TestCase):
    def test_battle_hooks_read_the_flags(self):
        text = _read(BATTLE)
        self.assertIn("Effect_ZoneHasRule(zone, EFFECT_RULE_BATTLE_IMMUNE_VS_ATK_MIN)", text)
        self.assertIn("Effect_ZoneHasRule(zone, EFFECT_RULE_DOUBLE_DIRECT_BATTLE_DAMAGE)", text)
        self.assertIn("Effect_GlobalRuleActive(EFFECT_RULE_BATTLE_DAMAGE_ZERO_FOR_TYPE)", text)
        self.assertIn("Effect_GlobalRuleParamMatch(EFFECT_RULE_BATTLE_DAMAGE_ZERO_FOR_TYPE, gCardInfo.type)", text)
        self.assertIn("Effect_ZoneHasRule(dealer, EFFECT_RULE_BATTLE_DAMAGE_AS_EFFECT)", text)
        self.assertIn("EffectEvent_EmitLpChange(damagedDuelist, -loss, EFFECT_EVENT_LP_EFFECT)", text)

    def test_equal_atk_reads_the_controller_side(self):
        text = _read(DUEL_HELPERS)
        self.assertIn("Effect_GlobalRuleOfDuelist(EFFECT_RULE_BATTLE_IMMUNE_EQUAL_ATK, DUEL_PLAYER)", text)
        self.assertIn("Effect_GlobalRuleOfDuelist(EFFECT_RULE_BATTLE_IMMUNE_EQUAL_ATK, DUEL_OPPONENT)", text)

    def test_summon_gates_read_the_attribute(self):
        text = _read(DUEL_HELPERS)
        self.assertIn("Effect_SpecialSummonBlockedByAttribute(cardId)", text)
        self.assertIn("Effect_SpecialSummonBlockedByAttribute(cardId)", text.split("u8 Duel_BlocksExtraDeckSpecialSummon")[1])
        self.assertIn("Effect_GlobalRuleParamMismatch(EFFECT_RULE_SS_ONLY_ATTRIBUTE, gCardInfo.attribute)",
                      _read(GLOBAL_RULES))

    def test_field_spell_source_is_listed(self):
        text = _read(GLOBAL_RULES)
        self.assertIn("case CUSTOM_FIELD_SPELL_SANCTUARY_IN_THE_SKY:", text)
        self.assertIn("return THE_SANCTUARY_IN_THE_SKY;", text)
        self.assertIn("|| FieldSpellGivesGlobalRule(rule);", text)

    def test_piranha_direct_damage_is_applied_once_more(self):
        text = _read(BATTLE)
        self.assertIn("ApplyDirectDamageToOpponent(sActionData.playerCardAtkOrLifePointsMod);", text)
        self.assertIn("ApplyDirectDamageToPlayer(sActionData.opponentCardAtkOrLifePointsMod);", text)


class Pg12MonsterEffectEnumTests(unittest.TestCase):
    def test_monster_effect_positions_after_kaibaman_match_head(self):
        head_text = _head("include/constants/monster_effects.h")
        if head_text is None:
            self.skipTest("git HEAD of include/constants/monster_effects.h is not available")
        now = _monster_effect_positions(_read(MONSTER_EFFECTS_H))
        head = _monster_effect_positions(head_text)
        for name in MONSTER_EFFECT_ANCHORS:
            self.assertIn(name, head, msg=name)
            self.assertEqual(now.get(name), head[name], msg=f"{name} moved")


if __name__ == "__main__":
    unittest.main()
