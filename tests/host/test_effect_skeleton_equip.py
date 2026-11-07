"""SK_EQUIP: an Equip Spell from a manifest entry. The op is the shared equip block (effect_skeleton_equip.c, with the pick and
gate in effect_skeleton_ops.c). Its link and stages live in dynamic_equip.c (the skeleton equip rows are read there through
Effect_EquipRowOfCard), and its rules reach Effect_ZoneHasRule through EffectEquip_ZoneHasRule. One pilot:
GLADIATOR_BEASTS_BATTLE_GLADIUS (one stage: 500 ATK and DEF; the printed 300 ATK rounds up to a stage).

The C runtime is not run on the host. These tests check the generator (its accepted shapes, its rejections, the sample check),
the generated pilot row and equip row, the header enum (appended last), the C wiring, the removed legacy Gladius, the layout,
the tally, the card text and the docs.
"""

from __future__ import annotations

import importlib.util
import json
import re
import subprocess
import sys
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
    layout_number,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
EFFECT_H = ROOT / "include" / "effect.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
EQUIP_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_equip.c"
DYNAMIC_EQUIP_C = ROOT / "src_custom" / "spell_effects" / "dynamic_equip.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
SPELL_EFFECTS_H = ROOT / "include" / "spell_effects.h"
LEGACY_GLADIUS_C = ROOT / "src_custom" / "spell_effects" / "gladiator_beasts_battle_gladius.c"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
ACTIVATION_GATES = ROOT / "src_custom" / "generated" / "spell_activation_gates.c"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUT_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
LAYOUT_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECHANICS_TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"
SKILL_MD = ROOT / ".agents" / "skills" / "add-card-effect-skeleton" / "SKILL.md"

PILOT = "GLADIATOR_BEASTS_BATTLE_GLADIUS"
PILOT_STEP = {"op": "SK_EQUIP", "filter": {"card_kind": "MONSTER", "name_contains": "Gladiator Beast"}, "amount": 1}
PILOT_ROW_PREFIX = "{ EFFECT_SCRIPT_SK_EQUIP, EFFECT_WHO_SELF, EFFECT_STEP_PICK, 1, 0, "


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, signature: str) -> str:
    """Body of the C function whose header starts with signature (brace-matched)."""
    start = text.index(signature)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace:i + 1]
    raise AssertionError(f"unterminated body for {signature}")


def _entry(step: dict, **over) -> dict:
    entry = {"cardId": PILOT, "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True, "steps": [step]}
    entry.update(over)
    return entry


class EquipGeneratorTests(unittest.TestCase):
    def test_pilot_entry_is_in_the_manifest_as_written(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        entries = [s for s in scripts if s["cardId"] == PILOT]
        self.assertEqual(entries, [{"cardId": PILOT, "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
                                    "steps": [PILOT_STEP]}])

    def test_generator_accepts_the_pilot_and_renders_its_row(self):
        text = GEN.render_scripts_table([_entry(dict(PILOT_STEP))], "test")
        self.assertIn(PILOT_ROW_PREFIX, text)
        table = _read(TABLE_INC)
        block = table[table.index("sGLADIATOR_BEASTS_BATTLE_GLADIUSSteps[] "):]
        block = block[:block.index("};")]
        rows = [r.strip() for r in block.splitlines() if r.strip().startswith("{ EFFECT_SCRIPT_")]
        self.assertEqual(rows[0], "{ EFFECT_SCRIPT_SHOW_TEXT, 0, 0, 0, 0, 0 },")
        self.assertTrue(rows[1].startswith(PILOT_ROW_PREFIX), rows[1])
        self.assertEqual(rows[-1], "{ EFFECT_SCRIPT_END, 0, 0, 0, 0, 0 },")
        self.assertFalse(any("SK_DESTROY_SELF" in r for r in rows))  # stays_on_field: no auto destroy

    def test_generator_refuses_no_amount_and_no_rules(self):
        with self.assertRaises(SystemExit) as cm:
            GEN.render_scripts_table([_entry({"op": "SK_EQUIP"})], "test")
        self.assertIn("needs amount above 0 or rules", str(cm.exception))

    def test_rejection_samples_pass_and_the_sample_check_runs(self):
        self.assertGreaterEqual(len(GEN.EQUIP_REJECTS), 20)
        GEN.check_equip_rejections()
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], capture_output=True,
                                text=True, cwd=str(ROOT))
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("SK_EQUIP rejections ok", result.stdout)

    def test_bad_keys_and_shapes_are_refused(self):
        cases = [
            (_entry({"op": "SK_EQUIP", "amount": 1, "count": 1}), "unknown keys ['count']"),
            (_entry({"op": "SK_EQUIP", "amount": 1, "zone": "MONSTERS"}), "unknown keys ['zone']"),
            (_entry({"op": "SK_EQUIP", "amount": 6}), "amount must be an integer 0..5"),
            (_entry({"op": "SK_EQUIP", "amount": 1, "rules": ["NO_TRAPS"]}), "is not wired to equips"),
            (_entry(dict(PILOT_STEP), stays_on_field=False), "needs trigger ACTIVATE, kind SPELL and stays_on_field true"),
            (_entry(dict(PILOT_STEP), kind="TRAP"), "needs trigger ACTIVATE, kind SPELL"),
            (_entry(dict(PILOT_STEP), steps=[dict(PILOT_STEP), {"op": "SK_DRAW", "who": "SELF", "count": 1}]),
             "must be the entry's only step"),
        ]
        for entry, fragment in cases:
            with self.subTest(fragment=fragment):
                with self.assertRaises(SystemExit) as cm:
                    GEN.render_scripts_table([entry], "test")
                self.assertIn(fragment, str(cm.exception))

    def test_rows_for_the_other_shapes(self):
        card_ids = GEN.load_card_ids()
        rules_only = _entry({"op": "SK_EQUIP", "who": "OPP", "pick": False, "rules": ["CANNOT_ATTACK", "PIERCING"]})
        text = GEN.render_scripts_table([rules_only], "test")
        self.assertIn("{ EFFECT_SCRIPT_SK_EQUIP, EFFECT_WHO_OPP, 0, 0, 1, 0 },", text)  # s0 = index of the mask
        self.assertIn("  (EFFECT_RULE_PIERCING | EFFECT_RULE_CANNOT_ATTACK), /* 1 */", text)
        rows = GEN.render_equip_table([rules_only], card_ids)
        self.assertIn(f"  {{ {PILOT}, 0, (EFFECT_RULE_PIERCING | EFFECT_RULE_CANNOT_ATTACK) }},", rows)
        both = GEN.render_scripts_table([_entry({"op": "SK_EQUIP", "who": "BOTH", "amount": 5})], "test")
        self.assertIn("{ EFFECT_SCRIPT_SK_EQUIP, EFFECT_WHO_BOTH, EFFECT_STEP_PICK, 5, 0, ", both)

    def test_equip_row_has_one_row_per_card(self):
        with self.assertRaises(SystemExit):
            GEN.render_equip_table([_entry(dict(PILOT_STEP)), _entry(dict(PILOT_STEP))], GEN.load_card_ids())


class EquipGeneratedTableTests(unittest.TestCase):
    def test_pilot_equip_row_is_generated(self):
        text = _read(REGISTRY_INC)
        self.assertIn("static const struct EffectEquipRow sEffectEquipRows[] __attribute__((section(\".text\"))) = {",
                      text)
        self.assertIn(f"  {{ {PILOT}, 1, 0 }},", text)
        # B3 appends Bubble Blaster (2 stages), Battle Manica (the battle rule) and Lightsworn Sabre (1 stage).
        self.assertIn("  { BUBBLE_BLASTER, 2, 0 },", text)
        self.assertIn("  { GLADIATOR_BEASTS_BATTLE_MANICA, 0, (EFFECT_RULE_CANNOT_BE_DESTROYED_BY_BATTLE) },", text)
        self.assertIn("  { LIGHTSWORN_SABRE, 1, 0 },", text)
        # PG10 appends United We Stand and Mage Power (0 stages, no rule: their stats come from the PERMANENT stat row).
        self.assertIn("  { UNITED_WE_STAND, 0, 0 },", text)
        self.assertIn("  { MAGE_POWER, 0, 0 },", text)
        self.assertIn("#define EFFECT_EQUIP_ROW_COUNT 7", text)

    def test_enum_value_is_appended_last(self):
        text = _read(SCRIPTS_H)
        match = re.search(r"enum\s+\w*\s*\{([^}]*EFFECT_SCRIPT_SK_DRAW[^}]*)\};", text, re.S)
        self.assertIsNotNone(match)
        body = re.sub(r"/\*.*?\*/", "", match.group(1), flags=re.S)
        names = re.findall(r"\b(EFFECT_SCRIPT_[A-Z0-9_]+)\b", body)
        assert_in_order(names, ["EFFECT_SCRIPT_SK_FUSION_SUMMON", "EFFECT_SCRIPT_SK_EQUIP",
                               "EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE", "EFFECT_SCRIPT_SK_TAKE_CONTROL",
                               "EFFECT_SCRIPT_SK_SWAP_CONTROL"])
        self.assertEqual(names.count("EFFECT_SCRIPT_SK_EQUIP"), 1)

    def test_struct_and_lookup_declared(self):
        header = _read(EFFECT_H)
        self.assertIn("struct EffectEquipRow {\n  u16 cardId;\n  u8 stages;\n  u64 rules;\n};", header)
        self.assertIn("const struct EffectEquipRow *Effect_EquipRowOfCard(u16 cardId);", header)
        self.assertIn("enum DuelActionResult EffectSkeleton_EquipTarget(const struct EffectScriptStep *step,",
                      _read(SKELETON_H))
        self.assertIn("u8 EffectEquip_ZoneHasRule(const struct DuelCard *zone, u64 rule);", _read(SKELETON_H))


class EquipCWiringTests(unittest.TestCase):
    def test_op_is_dispatched_gated_and_in_the_skeleton_range(self):
        ops = _read(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_EQUIP:\n    return EquipOneTarget(step, run, askPlayer);", ops)
        gate = _function_body(ops, "u8 EffectSkeleton_StepHasTargetAfterHands(")
        self.assertIn("case EFFECT_SCRIPT_SK_EQUIP:", gate)
        self.assertIn("CountTargetsForWho(&plain, run, EFFECT_ZONE_MONSTERS, SK_EQUIP_FLAGS) > 0", gate)
        self.assertIn("op == EFFECT_SCRIPT_SK_EQUIP", _function_body(ops, "u8 EffectSkeleton_IsSkeletonOp("))

    def test_pick_is_the_shared_field_pick_with_the_equip_flags(self):
        ops = _read(OPS_C)
        equip_one = _function_body(ops, "static enum DuelActionResult EquipOneTarget(")
        self.assertIn("PickOneField(SK_ACT_EQUIP, EFFECT_ZONE_MONSTERS, askPlayer, step, run)", equip_one)
        self.assertIn("DestroyUnboundBinder(run)", equip_one)
        self.assertLess(equip_one.index("return result;"), equip_one.index("DestroyUnboundBinder(run)"))
        self.assertIn("#define SK_FLAG_SPELL_TARGETABLE 0x08", ops)
        self.assertIn("#define SK_EQUIP_FLAGS (SK_FLAG_FACE_UP | SK_FLAG_SKIP_GODS | SK_FLAG_SPELL_TARGETABLE)", ops)
        self.assertIn("SK_FLAG_SPELL_TARGETABLE) && zone != NULL", ops)
        self.assertIn("Duel_SpellMayTargetMonsterZone((struct DuelCard *)zone)", ops)
        self.assertIn("return EffectSkeleton_EquipTarget(step, run, zone);", ops)
        # the bind pick keeps its own text (SK_BIND may pick gods; the bind routes stay as they were)
        self.assertIn("act == SK_ACT_BIND ? 0 : SK_FLAG_SKIP_GODS", ops)

    def test_equip_file_links_stages_and_has_no_static_state(self):
        text = _read(EQUIP_C)
        body = _function_body(text, "enum DuelActionResult EffectSkeleton_EquipTarget(")
        for call in ("RegisterDynamicEquip(", "ApplyDynamicEquipStages(", "Duel_ActivateContinuousZone(",
                     "NotifyDynamicEquipFieldChanged()"):
            self.assertIn(call, body)
        self.assertLess(body.index("RegisterDynamicEquip("), body.index("ApplyDynamicEquipStages("))
        self.assertNotRegex(text, r"^static (?!.*\().*;", msg="custom code has no writable RAM: no static variables")

    def test_dynamic_equip_treats_skeleton_equips_as_equip_spells(self):
        text = _read(DYNAMIC_EQUIP_C)
        active = _function_body(text, "u8 IsActiveDynamicEquipSpellZone(")
        self.assertIn("Effect_EquipRowOfCard(zone->id) != NULL", active)
        self.assertIn("return zone->isFaceUp == TRUE && zone->isLocked == TRUE", active)
        count = _function_body(text, "static u8 CountStagesForSpell(")
        self.assertIn("Effect_EquipRowOfCard(spellId)", count)
        self.assertIn("return equip->stages;", count)
        self.assertNotIn("MAGE_POWER", count)  # the legacy stage count for Mage Power / United We Stand is gone (PG10)
        self.assertNotIn("case GLADIATOR_BEASTS_BATTLE_GLADIUS:", text)  # the generated lookup covers it now
        self.assertIn("u8 EffectEquip_ZoneHasRule(const struct DuelCard *zone, u64 rule)", text)
        reader = _function_body(text, "u8 EffectEquip_ZoneHasRule(")
        self.assertIn("gDynamicEquipLinks[i]", reader)
        self.assertIn("equip->rules & rule", reader)
        self.assertIn("IsActiveDynamicEquipSpellZone(", reader)
        self.assertIn("MAX_DYNAMIC_EQUIP_SLOTS", reader)

    def test_effect_zone_has_rule_calls_the_equip_reader_after_the_binding(self):
        text = _read(EFFECT_C)
        self.assertIn("u8 Effect_ZoneHasRule(const struct DuelCard *zone, u64 rule)", text)
        body = _function_body(text, "u8 Effect_ZoneHasRule(")
        self.assertIn("EffectEquip_ZoneHasRule(zone, rule)", body)
        self.assertLess(body.index("EffectBind_ZoneHasRule"), body.index("EffectEquip_ZoneHasRule"))
        self.assertLess(body.index("EffectEquip_ZoneHasRule"), body.index("EffectZone_IsFaceUpForEffects"))
        lookup = _function_body(text, "const struct EffectEquipRow *Effect_EquipRowOfCard(")
        self.assertIn("sEffectEquipRows[mid].cardId < cardId", lookup)
        self.assertIn("EFFECT_EQUIP_ROW_COUNT", lookup)


class GladiusLegacyRemovedTests(unittest.TestCase):
    def test_legacy_file_and_its_wiring_are_gone(self):
        self.assertFalse(LEGACY_GLADIUS_C.exists())
        self.assertNotIn("EffectGLADIATOR_BEASTS_BATTLE_GLADIUS", _read(DISPATCH_CASES))
        self.assertNotIn("EffectGLADIATOR_BEASTS_BATTLE_GLADIUS", _read(DISPATCH_DECLS))
        self.assertNotIn("CanActivateGLADIATOR_BEASTS_BATTLE_GLADIUS", _read(ACTIVATION_GATES))
        self.assertNotIn("ApplyGladiatorBeastsBattleGladiusAtkCorrection", _read(CARD_HOOKS_C))
        self.assertNotIn("ApplyGladiatorBeastsBattleGladiusAtkCorrection", _read(SPELL_EFFECTS_H))
        self.assertNotIn("GladiatorBeastsBattleGladius_RecyclesWhenTargetReturnsToDeck", _read(SPELL_EFFECTS_H))

    def test_tally_row_is_removed_and_total_is_952(self):
        tally = _read(TALLY_MD)
        self.assertNotIn("gladiator_beasts_battle_gladius.c", tally)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); CF1 removes five Chrysalis rows (911 - 5); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows (952 - 7)  # V1 removes seven rows (959 - 7)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(len(rows), tally_stated_total(tally))  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows

    def test_card_text_is_the_approved_text(self):
        cards = json.loads(_read(CARD_MANIFEST))["cards"]
        card = [c for c in cards if c.get("card_const") == PILOT][0]
        approved = "Equip only to a Gladiator Beast monster. It gains 500 ATK and DEF."
        self.assertEqual(card["description"]["pages"], approved)
        self.assertEqual(card["effect_texts"]["popup_1"], approved)

    def test_note_records_the_rounding_and_the_def_side_effect(self):
        notes = json.loads(_read(NOTES))["notes"][PILOT]
        self.assertEqual(notes[0]["entry"], "ACTIVATE")
        self.assertIn("300", notes[0]["note"])
        self.assertIn("500", notes[0]["note"])
        self.assertIn("DEF", notes[0]["note"])


class EquipLayoutAndDocsTests(unittest.TestCase):
    def test_layout_is_appended_as_38(self):
        entries = re.findall(r"^\s*MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECHANICS_TABLE), re.M)
        self.assertEqual(layout_number("sScreenshotLayout_MirrorForceAi", entries), 43)  # POS1 appends Book of Moon (--layout 44). 
        self.assertEqual(layout_number("sScreenshotLayout_BookOfMoon", entries), 44)  # FK1: MIRROR_FORCE_AI appends --layout 43 (PHOTON_GENERATOR_UNIT is --layout 42)  # --layout 41
        self.assertEqual(layout_number("sScreenshotLayout_FirePrincess", entries), 45)  # LPG1: --layout 45
        self.assertEqual(layout_number("sScreenshotLayout_InvaderOfTheThrone", entries), 46)  # ITT: Invader of the Throne is --layout 46, the last entry
        self.assertEqual(layout_number("sScreenshotLayout_Fenrir", entries), 47)
        self.assertEqual(layout_number("sScreenshotLayout_DarklordMarie", entries), 48)  # GY1: Darklord Marie is --layout 48
        self.assertEqual(layout_number("sScreenshotLayout_DestinyHeroMalicious", entries), 49)  # GY_IGNITION: Destiny HERO - Malicious is --layout 49, the last entry
        self.assertEqual(layout_number("sScreenshotLayout_Surface", entries), 41)  # --layout 41
        self.assertEqual(layout_number("sScreenshotLayout_IcarusAttackAi", entries), 40)  # --layout 40
        self.assertEqual(layout_number("sScreenshotLayout_IcarusAttack", entries), 39)  # --layout 39
        self.assertEqual(layout_number("sScreenshotLayout_GladiatorBeastsBattleGladius", entries), 38)
        self.assertEqual(layout_number("sScreenshotLayout_DragonsMirror", entries), 37)  # --layout 37 keeps its number
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_GladiatorBeastsBattleGladius;", _read(LAYOUT_H))
        block = _read(LAYOUT_C)
        body = block[block.index("const struct TimedDuelLayout sScreenshotLayout_GladiatorBeastsBattleGladius"):]
        body = body[:body.index("};")]
        self.assertIn("{ TD_SET(GLADIATOR_BEASTS_BATTLE_GLADIUS), TD_EMPTY", body)  # a real hand card is face-down
        self.assertIn("TD_ATK(GLADIATOR_BEAST_ANDAL)", body)
        self.assertIn("TD_ATK(KURIBOH)", body)
        self.assertIn('static const u8 sShot_Title_GladiatorBeastsBattleGladius[] APPEND_RODATA = "Gladiator Beast\'s Battle Gladius";',
                      _read(MECHANICS_TITLES))

    def test_docs_have_the_op_row_the_subsection_and_the_skill_line(self):
        doc = _read(EFFECT_DOC)
        self.assertRegex(doc, r"\| `SK_EQUIP` \|")
        self.assertIn("### Equip Spells", doc)
        self.assertIn("effect_skeleton_equip.c", doc)
        self.assertIn("SK_EQUIP", _read(SKILL_MD))


if __name__ == "__main__":
    unittest.main()
