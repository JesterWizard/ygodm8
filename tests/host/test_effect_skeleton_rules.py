"""RULE trigger: passive restriction / permission flags of a monster, one row per card.

A manifest entry {"cardId": X, "trigger": "RULE", "rules": [...]} gives X passive EFFECT_RULE_* bits.
It has no steps, no script and no registry row. The generator renders them into sEffectRuleRows
(src_custom/generated/effect_registry.inc), and effect.c answers Effect_CardHasRule / Effect_ZoneHasRule
from that table. Each flag is checked at one central site in the game code.

The pilots GRAVEKEEPERS_SPEAR_SOLDIER (PIERCING) and SERVANT_OF_CATABOLISM (DIRECT_ATTACK) moved from
hand-written code onto this trigger, with no change in behaviour.
"""

from __future__ import annotations

import importlib.util
import json
import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    define_value,
    rule_rows,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"

FLAGS = ("PIERCING", "CANNOT_ATTACK", "EXTRA_ATTACK", "DIRECT_ATTACK",
         "CANNOT_BE_DESTROYED_BY_BATTLE", "CANNOT_CHANGE_POSITION", "UNTARGETABLE_BY_SPELLS",
         "NO_TRAPS_ON_YOUR_TURN", "ATTACK_ONLY_IF_ALONE", "EXTRA_ATTACK_MONSTERS_ONLY", "CANNOT_BE_ATTACKED",
         "MUST_BE_ATTACKED", "IMMUNE_TO_SPELLS", "IMMUNE_TO_OPP_SPELLS",
         "BATTLE_IMMUNE_VS_ATK_MIN", "DOUBLE_DIRECT_BATTLE_DAMAGE", "BATTLE_DAMAGE_AS_EFFECT",  # PG12: self-only (bits 22, 24, 26)
         "NO_TRAPS", "NO_SPELLS",  # S6b: CANNOT_BE_ATTACKED and MUST_BE_ATTACKED
         "NO_ATTACK_ON_SUMMON_TURN", "OPP_NO_TRAPS_IN_BATTLE_PHASE", "OPP_DRAW_ONLY_IN_DRAW_PHASE", "NO_TRIBUTES",
         "ONE_ATTACK_PER_BATTLE_PHASE",  # PG5: global rules (bits 16..20)
         "NO_SPELL_LP_COST",  # PG9: global rule (bit 21), own side only
         "BATTLE_IMMUNE_EQUAL_ATK", "BATTLE_DAMAGE_ZERO_FOR_TYPE", "SS_ONLY_ATTRIBUTE",  # PG12: globals (bits 23, 25, 27)
         "ATTACK_COST_LP", "ATTACK_COST_MILL_OPP", "HAND_PLAY_COST_LP")  # PG16: cost rules (bits 28, 29, 30)
# PG30: NO_BATTLE_DAMAGE_TO_CONTROLLER (bit 32) is a #define below the enum, like MUST_ATTACK (bit 31): not in FLAGS.
# PG32: OPP_MONSTER_CAP_BY_MINE (Kaiser Colosseum, bit 33) is a #define too.
# PG33: OPP_BATTLER_ORIGINAL_ATK_200 (Cat's Ear Tribe, bit 34) is a #define too.
# PG37: CANNOT_SWITCH_CONTROL (Horus LV4, bit 35) is a #define too.
DEFINE_FLAGS = ("MUST_ATTACK", "NO_BATTLE_DAMAGE_TO_CONTROLLER", "OPP_MONSTER_CAP_BY_MINE", "OPP_BATTLER_ORIGINAL_ATK_200",
                "CANNOT_SWITCH_CONTROL", "NEGATE_SPELL_EFFECTS",  # PG43: bit 37, a #define
                "NO_ARCHFIEND_UPKEEP",  # PG44: bit 38, a #define
                "ATTACK_LOCKS_OPP_SPELL_TRAP",  # B1: bit 39, a #define (Ancient Gear Soldier)
                "SS_BLOCK_ATK_MAX",  # INF16: bit 40, a #define (Power Filter, global with an ATK param)
                "CANNOT_BE_DESTROYED_BY_SPELLS",  # INF16: bit 41, a #define (Evil HERO Infernal Sniper, a zone flag)
                "IMMUNE_TO_TRAPS")  # INF23: bit 42, a #define (Elemental HERO Wildheart, a zone flag)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()
IDS = GEN.load_card_ids()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _squash(text: str) -> str:
    """Collapse runs of whitespace so a call wrapped over several lines matches one pattern."""
    return re.sub(r"\s+", " ", text)


def _rule(card: str, *rules: str) -> dict:
    return {"cardId": card, "trigger": "RULE", "rules": list(rules)}


def _draw(who="SELF"):
    return [{"op": "SK_DRAW", "who": who, "count": 1}]


def _rule_lines(scripts: list[dict]) -> list[str]:
    return [line for line in GEN.render_rule_table(scripts, IDS) if line.startswith("  { ")]


class TestRuleTableRendering(unittest.TestCase):
    def test_rows_sorted_by_card_value_with_masks(self):
        scripts = [
            _rule("DARK_MAGICIAN", "CANNOT_ATTACK"),
            _rule("BLUE_EYES_WHITE_DRAGON", "DIRECT_ATTACK", "PIERCING"),
            _rule("SUMMONED_SKULL", "UNTARGETABLE_BY_SPELLS", "EXTRA_ATTACK", "CANNOT_CHANGE_POSITION"),
        ]
        lines = _rule_lines(scripts)
        cards = ["BLUE_EYES_WHITE_DRAGON", "DARK_MAGICIAN", "SUMMONED_SKULL"]
        expected_order = sorted(cards, key=lambda c: IDS[c])
        self.assertEqual([line.split()[1].rstrip(",") for line in lines], expected_order)
        self.assertIn("  { BLUE_EYES_WHITE_DRAGON, EFFECT_RULE_PIERCING | EFFECT_RULE_DIRECT_ATTACK, 0, 0 },",
                      lines)
        self.assertIn("  { DARK_MAGICIAN, EFFECT_RULE_CANNOT_ATTACK, 0, 0 },", lines)
        self.assertIn("  { SUMMONED_SKULL, EFFECT_RULE_EXTRA_ATTACK | EFFECT_RULE_CANNOT_CHANGE_POSITION"
                      " | EFFECT_RULE_UNTARGETABLE_BY_SPELLS, 0, 0 },", lines)

    def test_mask_follows_enum_order_not_manifest_order(self):
        lines = _rule_lines([_rule("BLUE_EYES_WHITE_DRAGON", "DIRECT_ATTACK", "PIERCING")])
        self.assertEqual(lines, ["  { BLUE_EYES_WHITE_DRAGON, EFFECT_RULE_PIERCING | EFFECT_RULE_DIRECT_ATTACK, 0, 0 },"])

    def test_count_macro_and_table_declaration(self):
        text = "\n".join(GEN.render_rule_table([_rule("DARK_MAGICIAN", "PIERCING")], IDS))
        self.assertIn("static const struct EffectRuleRow sEffectRuleRows[] "
                      "__attribute__((section(\".text\"))) = {", text)
        self.assertEqual(define_value(text, "EFFECT_RULE_ROW_COUNT"), len(rule_rows(text)))

    def test_empty_table_is_a_valid_placeholder(self):
        text = "\n".join(GEN.render_rule_table([], IDS))
        self.assertIn("  { CARD_NONE, 0, 0, 0 },", text)
        self.assertEqual(define_value(text, "EFFECT_RULE_ROW_COUNT"), len(rule_rows(text)))

    def test_registry_file_carries_the_rule_table(self):
        text = _read(REGISTRY_INC)
        self.assertIn("  { SERVANT_OF_CATABOLISM, EFFECT_RULE_DIRECT_ATTACK, 0, 0 },", text)
        self.assertIn("  { GRAVEKEEPERS_SPEAR_SOLDIER, EFFECT_RULE_PIERCING, 0, 0 },", text)
        self.assertIn("  { SORCERER_OF_DARK_MAGIC, EFFECT_RULE_NO_TRAPS_ON_YOUR_TURN, 0, 0 },", text)
        self.assertEqual(define_value(text, "EFFECT_RULE_ROW_COUNT"), len(rule_rows(text)))

    def test_rule_rows_never_become_registry_rows(self):
        rows, _ = GEN.build_registry_rows({"scripts": [_rule("BLUE_EYES_WHITE_DRAGON", "PIERCING")],
                                           "effects": []})
        self.assertEqual(rows, [])


class TestRuleEntriesWithOtherEntries(unittest.TestCase):
    def test_rule_plus_ignition_on_one_card(self):
        scripts = [
            _rule("DARK_MAGICIAN", "CANNOT_ATTACK"),
            {"cardId": "DARK_MAGICIAN", "trigger": "IGNITION", "steps": _draw()},
        ]
        text = GEN.render_scripts_table(scripts, "rule plus ignition")
        self.assertIn("sDARK_MAGICIANSteps[]", text)
        self.assertNotIn("sDARK_MAGICIAN_2Steps", text)
        rows, _ = GEN.build_registry_rows({"scripts": scripts, "effects": []})
        mine = [r for r in rows if r.card == "DARK_MAGICIAN"]
        self.assertEqual([r.kind for r in mine], ["EFFECT_KIND_ACTIVATED"])
        self.assertEqual([r.script_index for r in mine], [0])
        self.assertIn("  { DARK_MAGICIAN, EFFECT_RULE_CANNOT_ATTACK, 0, 0 },",
                      GEN.render_rule_table(scripts, IDS))

    def test_rule_counts_toward_the_two_entry_limit(self):
        # PG30: the limit is three; a RULE entry counts, so a fourth entry is the refusal.
        scripts = [
            _rule("DARK_MAGICIAN", "CANNOT_ATTACK"),
            {"cardId": "DARK_MAGICIAN", "trigger": "IGNITION", "steps": _draw()},
            {"cardId": "DARK_MAGICIAN", "trigger": "ON_SUMMON", "steps": _draw()},
            {"cardId": "DARK_MAGICIAN", "trigger": "ON_ATTACKED", "steps": _draw()},
        ]
        with self.assertRaises(SystemExit) as ctx:
            GEN.build_registry_rows({"scripts": scripts, "effects": []})
        self.assertIn("at most 3", str(ctx.exception))

    def test_rule_and_a_second_entry_is_allowed(self):
        scripts = [
            _rule("DARK_MAGICIAN", "CANNOT_ATTACK"),
            {"cardId": "DARK_MAGICIAN", "trigger": "ON_SUMMON", "steps": _draw()},
        ]
        rows, _ = GEN.build_registry_rows({"scripts": scripts, "effects": []})
        self.assertEqual(len([r for r in rows if r.card == "DARK_MAGICIAN"]), 1)


class TestRuleValidation(unittest.TestCase):
    def assertRejects(self, scripts, fragment):
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts(scripts)
            GEN.render_rule_table(scripts, IDS)
        self.assertIn(fragment, str(ctx.exception))

    def test_steps_are_rejected(self):
        entry = _rule("BLUE_EYES_WHITE_DRAGON", "PIERCING")
        entry["steps"] = _draw()
        self.assertRejects([entry], "may not have 'steps'")

    def test_opt_show_text_stays_on_field_are_rejected(self):
        for key, value in (("opt", True), ("show_text", False), ("stays_on_field", True)):
            entry = _rule("BLUE_EYES_WHITE_DRAGON", "PIERCING")
            entry[key] = value
            self.assertRejects([entry], f"may not have {key!r}")

    def test_unknown_flag_is_rejected(self):
        self.assertRejects([_rule("BLUE_EYES_WHITE_DRAGON", "INVINCIBLE")], "unknown rule 'INVINCIBLE'")

    def test_lowercase_flag_is_rejected(self):
        self.assertRejects([_rule("BLUE_EYES_WHITE_DRAGON", "piercing")], "unknown rule 'piercing'")

    def test_repeated_flag_is_rejected(self):
        self.assertRejects([_rule("BLUE_EYES_WHITE_DRAGON", "PIERCING", "PIERCING")], "repeats a flag")

    def test_empty_or_non_list_rules_are_rejected(self):
        self.assertRejects([_rule("BLUE_EYES_WHITE_DRAGON")], "rules must be a non-empty list")
        bad = {"cardId": "BLUE_EYES_WHITE_DRAGON", "trigger": "RULE", "rules": "PIERCING"}
        self.assertRejects([bad], "rules must be a non-empty list")

    def test_spell_and_trap_cards_are_rejected(self):
        self.assertRejects([_rule("MONSTER_REBORN", "PIERCING")], "MONSTER_REBORN is a SPELL_CARD")
        self.assertRejects([_rule("MIRROR_FORCE", "PIERCING")], "MIRROR_FORCE is a TRAP_CARD")

    def test_card_missing_from_card_data_manifest_is_rejected(self):
        self.assertRejects([_rule("CARD_NOT_IN_THE_MANIFEST", "PIERCING")],
                           "is not in tools/card_data_manifest.json")

    def test_two_rule_entries_on_one_card_are_rejected(self):
        self.assertRejects([_rule("DARK_MAGICIAN", "PIERCING"), _rule("DARK_MAGICIAN", "CANNOT_ATTACK")],
                           "two RULE entries")

    def test_rule_keys_on_a_plain_entry_are_rejected(self):
        plain = {"cardId": "BLUE_EYES_WHITE_DRAGON", "kind": "SPELL", "rules": ["PIERCING"],
                 "steps": _draw()}
        self.assertRejects([plain], "needs a trigger")

    def test_unknown_key_on_a_rule_entry_is_rejected(self):
        entry = _rule("BLUE_EYES_WHITE_DRAGON", "PIERCING")
        entry["meta"] = "DRAW"
        self.assertRejects([entry], "may not have 'meta'")
        entry = _rule("BLUE_EYES_WHITE_DRAGON", "PIERCING")
        entry["flags"] = []
        self.assertRejects([entry], "unknown keys ['flags']")

    def test_the_real_manifest_has_no_rule_error(self):
        data = json.loads(_read(MANIFEST))
        GEN.render_rule_table(data["scripts"], IDS)  # must not raise


class TestEffectHeader(unittest.TestCase):
    def setUp(self):
        self.text = _read(EFFECT_H)

    def test_three_query_functions_are_declared(self):
        self.assertIn("u64 Effect_CardRules(u16 cardId);", self.text)
        self.assertIn("u8 Effect_CardHasRule(u16 cardId, u64 rule);", self.text)
        self.assertIn("u8 Effect_ZoneHasRule(const struct DuelCard *zone, u64 rule);", self.text)

    def test_all_flags_are_in_the_enum(self):
        enum = re.search(r"enum EffectRule \{(.*?)\};", self.text, re.S)
        self.assertIsNotNone(enum)
        names = re.findall(r"\b(EFFECT_RULE_[A-Z_]+)\s*=", enum.group(1))
        self.assertEqual(names, [f"EFFECT_RULE_{name}" for name in FLAGS])

    def test_row_struct(self):
        self.assertRegex(self.text, r"struct EffectRuleRow \{\s*u16 cardId;\s*u64 rules;\s*u8 whileCond;\s*u16 param;[^}]*\};")

    def test_generator_enum_check_passes(self):
        GEN.check_rule_enum()  # raises SystemExit on drift

    def test_manifest_flag_names_match_the_generator(self):
        # PG24: MUST_ATTACK (bit 31) is a #define below the enum (EFFECT_RULE_MUST_ATTACK), so it is not an enumerator.
        self.assertIn("MUST_ATTACK", GEN.RULE_FLAG_NAMES)
        self.assertIn("NO_BATTLE_DAMAGE_TO_CONTROLLER", GEN.RULE_FLAG_NAMES)
        self.assertEqual(tuple(n for n in GEN.RULE_FLAG_NAMES if n not in DEFINE_FLAGS), FLAGS)


class TestEffectC(unittest.TestCase):
    def setUp(self):
        self.text = _squash(_read(EFFECT_C))

    def test_functions_are_defined(self):
        self.assertIn("u64 Effect_CardRules(u16 cardId) {", self.text)
        self.assertIn("u8 Effect_CardHasRule(u16 cardId, u64 rule) {", self.text)
        self.assertIn("u8 Effect_ZoneHasRule(const struct DuelCard *zone, u64 rule) {", self.text)

    def test_zone_query_requires_a_face_up_card(self):
        # Face-up for effects is the shared helper (attack-position monsters count; see test_effect_skeleton_counters.py).
        self.assertIn("if (!EffectZone_IsFaceUpForEffects(zone)) return FALSE;", self.text)

    def test_lookup_is_a_binary_search_over_the_rule_table(self):
        self.assertIn("u16 hi = EFFECT_RULE_ROW_COUNT;", self.text)
        self.assertIn("if (sEffectRuleRows[mid].cardId < cardId) lo = (u16)(mid + 1);", self.text)
        self.assertIn("sEffectRuleRows[lo].cardId == cardId) return &sEffectRuleRows[lo];", self.text)


# Each flag's central site: (file, regex over whitespace-squashed text). A DIRECT_ATTACK flag appears in
# two lists (player and AI), so it has two sites.
SITES = {
    # S6b: the attack-target gate (Duel_CanAttackMonsterZone, read by the human and AI target choice) and the forced
    # target of a bound MUST_BE_ATTACKED monster (Duel_GetMustBeAttackedTarget).
    "CANNOT_BE_ATTACKED": [
        ("src_custom/duel_helpers.c", r"if \(Effect_ZoneHasRule\(zone, EFFECT_RULE_CANNOT_BE_ATTACKED\)\) return FALSE;"),
    ],
    "MUST_BE_ATTACKED": [
        ("src_custom/duel_helpers.c", r"Effect_ZoneHasRule\(zone, EFFECT_RULE_MUST_BE_ATTACKED\)"),
    ],
    "PIERCING": [
        ("src_custom/battle_effects/simple_piercers.c",
         r"static u8 IsPiercingAttacker\(const struct DuelCard \*zone, u16 cardId\) \{ if \(zone != NULL \? Effect_ZoneHasRule\(zone, EFFECT_RULE_PIERCING\) : Effect_CardHasRule\(cardId, EFFECT_RULE_PIERCING\)\) return TRUE;"),
    ],
    "CANNOT_ATTACK": [
        ("src_custom/duel_attack_restrictions.c",
         r"if \(Effect_ZoneHasRule\(zone, EFFECT_RULE_CANNOT_ATTACK\)\) return FALSE;"),
    ],
    "EXTRA_ATTACK": [
        ("src_custom/card_passives/extra_attack_unk4.c",
         r"!EffectCellGb_ExtraAttackGranted\(attacker\) && !Effect_ZoneHasRule\(attacker, EFFECT_RULE_EXTRA_ATTACK\)\)"),  # BUG1: the per-cell grant, not unk4
    ],
    "DIRECT_ATTACK": [
        ("src_custom/code_8043EF4_hooks.c",
         r"\|\| Effect_ZoneHasRule\( gFixedZones\[gDuelCursor\.currentY\]\[gDuelCursor\.currentX\], EFFECT_RULE_DIRECT_ATTACK\)"),
        ("src_custom/ai_attack_hooks.c",
         r"&& !Effect_ZoneHasRule\(attacker, EFFECT_RULE_DIRECT_ATTACK\)\) return;"),
    ],
    "CANNOT_BE_DESTROYED_BY_BATTLE": [
        ("src_custom/duel_helpers.c",
         r"if \(Effect_CardHasRule\(cardId, EFFECT_RULE_CANNOT_BE_DESTROYED_BY_BATTLE\)\) return FALSE;"),
    ],
    "CANNOT_CHANGE_POSITION": [
        ("src_custom/duel_helpers.c",
         r"\|\| Effect_ZoneHasRule\(zone, EFFECT_RULE_CANNOT_CHANGE_POSITION\);"),
    ],
    "UNTARGETABLE_BY_SPELLS": [
        ("src_custom/duel_helpers.c",
         r"if \(Effect_ZoneHasRule\(zone, EFFECT_RULE_UNTARGETABLE_BY_SPELLS\)\) return FALSE;"),
    ],
    "IMMUNE_TO_SPELLS": [
        ("src_custom/duel_helpers.c",
         r"if \(Effect_ZoneHasRule\(zone, EFFECT_RULE_IMMUNE_TO_SPELLS\)\) return TRUE;"),
    ],
    "IMMUNE_TO_OPP_SPELLS": [
        ("src_custom/duel_helpers.c",
         r"&& Effect_ZoneHasRule\(zone, EFFECT_RULE_IMMUNE_TO_OPP_SPELLS\)\)"),
    ],
    "NO_TRAPS_ON_YOUR_TURN": [
        ("src_custom/duel_helpers.c",
         r"if \(Effect_RowHasRule\(ACTIVE_DUELIST_MONSTER_ROW, EFFECT_RULE_NO_TRAPS_ON_YOUR_TURN\)\) return TRUE;"),
    ],
    "ATTACK_ONLY_IF_ALONE": [
        ("src_custom/duel_attack_restrictions.c",
         r"if \(Effect_ZoneHasRule\(zone, EFFECT_RULE_ATTACK_ONLY_IF_ALONE\) &&"),
    ],
    "EXTRA_ATTACK_MONSTERS_ONLY": [
        ("src_custom/card_passives/extra_attack_unk4.c",
         r"if \(Effect_ZoneHasRule\(attacker, EFFECT_RULE_EXTRA_ATTACK_MONSTERS_ONLY\)\)"),
    ],
    "NO_TRAPS": [
        ("src_custom/duel_helpers.c",
         r"Effect_GlobalRuleLocks\(EFFECT_RULE_NO_TRAPS, CARD_NONE\)"),
    ],
    "NO_SPELLS": [
        ("src_custom/duel_helpers.c",
         r"Effect_GlobalRuleLocks\(EFFECT_RULE_NO_SPELLS, cardId\)"),
    ],
    "NO_ATTACK_ON_SUMMON_TURN": [
        ("src_custom/duel_attack_restrictions.c",
         r"if \(Effect_GlobalRuleActive\(EFFECT_RULE_NO_ATTACK_ON_SUMMON_TURN\)\)"),
        ("src_custom/effect_system/effect_global_rules.c",
         r"if \(!Effect_GlobalRuleActive\(EFFECT_RULE_NO_ATTACK_ON_SUMMON_TURN\)\) return TRUE;"),
    ],
    "OPP_NO_TRAPS_IN_BATTLE_PHASE": [
        ("src_custom/duel_helpers.c",
         r"Effect_GlobalRuleAgainstDuelist\(EFFECT_RULE_OPP_NO_TRAPS_IN_BATTLE_PHASE, fixedDuelist\)"),
    ],
    "OPP_DRAW_ONLY_IN_DRAW_PHASE": [
        ("src_custom/duel_helpers.c",
         r"Effect_GlobalRuleAgainstDuelist\(EFFECT_RULE_OPP_DRAW_ONLY_IN_DRAW_PHASE, fixedDuelist\)"),
    ],
    "NO_TRIBUTES": [
        ("src_custom/tribute_hooks.c",
         r"Effect_GlobalRuleActive\(EFFECT_RULE_NO_TRIBUTES\)"),
    ],
    "ONE_ATTACK_PER_BATTLE_PHASE": [
        ("src_custom/effect_system/effect_global_rules.c",
         r"if \(!Effect_GlobalRuleActive\(EFFECT_RULE_ONE_ATTACK_PER_BATTLE_PHASE\)\)"),
    ],
    # PG9: the skeleton cost waiver (a Spell's cost step and its lp_min) and the legacy LP-cost reader, both through the
    # controller's own side (Effect_GlobalRuleOfDuelist, not the both-sides reader).
    "NO_SPELL_LP_COST": [
        ("src_custom/effect_system/effect_skeleton_ops.c",
         r"Effect_GlobalRuleOfDuelist\(EFFECT_RULE_NO_SPELL_LP_COST, FixedOf\(run->controller\)\)"),
        ("src_custom/spell_effects/spell_economics.c",
         r"Effect_GlobalRuleOfDuelist\(EFFECT_RULE_NO_SPELL_LP_COST, duelist\)"),
    ],
    # PG12: the battle and summon check sites (battle_damage_hooks.c, duel_helpers.c, effect_global_rules.c).
    "BATTLE_IMMUNE_VS_ATK_MIN": [
        ("src_custom/battle_damage_hooks.c",
         r"Effect_ZoneHasRule\(zone, EFFECT_RULE_BATTLE_IMMUNE_VS_ATK_MIN\)"),
    ],
    "BATTLE_IMMUNE_EQUAL_ATK": [
        ("src_custom/duel_helpers.c",
         r"Effect_GlobalRuleOfDuelist\(EFFECT_RULE_BATTLE_IMMUNE_EQUAL_ATK, DUEL_PLAYER\)"),
    ],
    "DOUBLE_DIRECT_BATTLE_DAMAGE": [
        ("src_custom/battle_damage_hooks.c",
         r"Effect_ZoneHasRule\(zone, EFFECT_RULE_DOUBLE_DIRECT_BATTLE_DAMAGE\)"),
    ],
    "BATTLE_DAMAGE_ZERO_FOR_TYPE": [
        ("src_custom/battle_damage_hooks.c",
         r"Effect_GlobalRuleParamMatch\(EFFECT_RULE_BATTLE_DAMAGE_ZERO_FOR_TYPE, gCardInfo.type\)"),
    ],
    "BATTLE_DAMAGE_AS_EFFECT": [
        ("src_custom/battle_damage_hooks.c",
         r"Effect_ZoneHasRule\(dealer, EFFECT_RULE_BATTLE_DAMAGE_AS_EFFECT\)"),
    ],
    "SS_ONLY_ATTRIBUTE": [
        ("src_custom/effect_system/effect_global_rules.c",
         r"Effect_GlobalRuleParamMismatch\(EFFECT_RULE_SS_ONLY_ATTRIBUTE, gCardInfo.attribute\)"),
    ],
    # INF16: the Spell destruction block (Evil HERO Infernal Sniper) is read by Duel_DestroyZone while a Spell resolves.
    "CANNOT_BE_DESTROYED_BY_SPELLS": [
        ("src_custom/duel_helpers.c",
         r"Duel_IsSpellEffectResolving\(\) && Effect_ZoneHasRule\(zone, EFFECT_RULE_CANNOT_BE_DESTROYED_BY_SPELLS\)"),
    ],
    # INF16: the ATK-max summon block (Power Filter) reads the global source through Effect_GlobalRuleActive.
    "SS_BLOCK_ATK_MAX": [
        ("src_custom/effect_system/effect_global_rules.c",
         r"Effect_GlobalRuleActive\(EFFECT_RULE_SS_BLOCK_ATK_MAX\)"),
    ],
    # PG16: the cost routines (effect_cost_rules.c) read the three cost flags.
    "ATTACK_COST_LP": [
        ("src_custom/effect_system/effect_cost_rules.c", r"Effect_GlobalRuleParamSum\(EFFECT_RULE_ATTACK_COST_LP\)"),
    ],
    "ATTACK_COST_MILL_OPP": [
        ("src_custom/effect_system/effect_cost_rules.c",
         r"Effect_GlobalRuleAgainstDuelist\(EFFECT_RULE_ATTACK_COST_MILL_OPP, attacker\)"),
    ],
    "HAND_PLAY_COST_LP": [
        ("src_custom/effect_system/effect_cost_rules.c", r"Effect_GlobalRuleParamSum\(EFFECT_RULE_HAND_PLAY_COST_LP\)"),
    ],
    # PG30: the controller's battle damage is refused (battle_damage_hooks.c, both players).
    "NO_BATTLE_DAMAGE_TO_CONTROLLER": [
        ("src_custom/battle_damage_hooks.c", r"Effect_ControllerTakesNoBattleDamage\(DUEL_PLAYER\)"),
    ],
}


class TestCheckSites(unittest.TestCase):
    def test_every_flag_has_its_site_line(self):
        for flag, sites in SITES.items():
            for rel, pattern in sites:
                text = _squash(_read(ROOT / rel))
                self.assertRegex(text, pattern, msg=f"{flag} in {rel}")

    def test_every_flag_is_checked_somewhere(self):
        self.assertEqual(sorted(SITES), sorted(FLAGS + ("NO_BATTLE_DAMAGE_TO_CONTROLLER", "SS_BLOCK_ATK_MAX", "CANNOT_BE_DESTROYED_BY_SPELLS")))  # PG30: a #define flag (bit 32); INF16: bits 40, 41

    def test_each_site_file_includes_effect_h(self):
        for rel in {rel for sites in SITES.values() for rel, _ in sites}:
            self.assertIn('#include "effect.h"', _read(ROOT / rel), msg=rel)

    def test_cannot_attack_check_runs_before_the_restriction_fast_path(self):
        text = _squash(_read(ROOT / "src_custom" / "duel_attack_restrictions.c"))
        rule = text.index("Effect_ZoneHasRule(zone, EFFECT_RULE_CANNOT_ATTACK)")
        fast = text.index("if (gDuelAttackRestrictionsActive == 0) return TRUE;")
        self.assertLess(rule, fast)

    def test_piercing_check_runs_before_the_listed_piercers(self):
        text = _squash(_read(ROOT / "src_custom" / "battle_effects" / "simple_piercers.c"))
        body = text[text.index("static u8 IsPiercingAttacker"):]
        self.assertLess(body.index("EFFECT_RULE_PIERCING"), body.index("IsListedPiercer(cardId)"))

    def test_extra_attack_guard_reads_the_per_cell_grant_not_unk4(self):
        # BUG1: a Special Summon sets unk4 = 2, so the guard must not read unk4 (test_bug1_extra_attack.py).
        text = _squash(_read(ROOT / "src_custom" / "card_passives" / "extra_attack_unk4.c"))
        self.assertIn("!EffectCellGb_ExtraAttackGranted(attacker) && !Effect_ZoneHasRule(attacker, EFFECT_RULE_EXTRA_ATTACK)", text)
        self.assertNotIn("attacker->unk4 < 2", text)


class TestPilots(unittest.TestCase):
    PILOTS = {
        "GRAVEKEEPERS_SPEAR_SOLDIER": ["PIERCING"],
        "SERVANT_OF_CATABOLISM": ["DIRECT_ATTACK"],
    }

    @classmethod
    def setUpClass(cls):
        cls.manifest = json.loads(_read(MANIFEST))

    def test_each_pilot_has_one_rule_entry_and_no_other_entry(self):
        for card, rules in self.PILOTS.items():
            entries = [s for s in self.manifest["scripts"] if s.get("cardId") == card]
            self.assertEqual(len(entries), 1, msg=card)
            self.assertEqual(entries[0]["trigger"], "RULE", msg=card)
            self.assertEqual(entries[0]["rules"], rules, msg=card)
            self.assertNotIn("steps", entries[0], msg=card)

    def test_piercer_list_no_longer_names_the_spear_soldier(self):
        text = _read(ROOT / "src_custom" / "battle_effects" / "simple_piercers.c")
        block = re.search(r"sPiercerIds\[\] APPEND_RODATA = \{(.*?)\};", text, re.S)
        self.assertIsNotNone(block)
        self.assertNotIn("GRAVEKEEPERS_SPEAR_SOLDIER", block.group(1))
        self.assertNotIn("ENRAGED_BATTLE_OX", block.group(1))  # G8: the Ox is a PIERCING grant now
        self.assertNotIn("EVIL_HERO_MALICIOUS_EDGE", block.group(1))  # G8: PIERCING rule now
        self.assertNotIn("MAJESTIC_MECH_GORYU", block.group(1))  # G8: PIERCING rule now
        self.assertNotIn("DESTINY_HERO_DRILLDARK", block.group(1))  # V1: Drilldark PIERCING dropped; the other piercers are untouched

    def test_player_direct_attack_list_no_longer_calls_the_servant_function(self):
        text = _squash(_read(ROOT / "src_custom" / "code_8043EF4_hooks.c"))
        self.assertNotIn("CanServantOfCatabolismAttackDirectly", text)
        self.assertNotIn("servant_of_catabolism.h", text)

    def test_monster_effect_dispatch_no_longer_names_the_spear_soldier(self):
        text = _read(ROOT / "src_custom" / "monster_effect_hooks.c")
        self.assertNotIn("GRAVEKEEPERS_SPEAR_SOLDIER", text)
        self.assertNotIn("ActivateGRAVEKEEPERS_SPEAR_SOLDIEREffect", text)
        self.assertNotIn("CanActivateGRAVEKEEPERS_SPEAR_SOLDIER", text)

    def test_deleted_files_are_absent(self):
        for rel in ("src_custom/activated_effects/gravekeepers_spear_soldier.c",
                    "src_custom/card_passives/servant_of_catabolism.c",
                    "include/servant_of_catabolism.h"):
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_no_hand_written_code_names_the_removed_functions(self):
        removed = ("CanServantOfCatabolismAttackDirectly", "CanActivateGRAVEKEEPERS_SPEAR_SOLDIER",
                   "ActivateGRAVEKEEPERS_SPEAR_SOLDIEREffect", "servant_of_catabolism.h",
                   "gravekeepers_spear_soldier.c")
        src = ROOT / "src_custom"
        for path in list(src.rglob("*.c")) + list(src.rglob("*.h")):
            rel = path.relative_to(ROOT).as_posix()
            if "/generated/" in f"/{rel}" or "/debug/" in f"/{rel}":
                continue
            text = _read(path)
            for name in removed:
                self.assertNotIn(name, text, msg=f"{name} still in {rel}")

    def test_tally_total_matches_its_rows_and_drops_the_spear_soldier(self):
        text = _read(TALLY_MD)
        total = re.search(r"^- `(\d+)` effects", text, re.M)
        self.assertIsNotNone(total)
        rows = re.findall(r"^\| `", text, re.M)
        self.assertEqual(int(total.group(1)), len(rows))
        self.assertNotIn("gravekeepers_spear_soldier.c", text)


if __name__ == "__main__":
    unittest.main()
