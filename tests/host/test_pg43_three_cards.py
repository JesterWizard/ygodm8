"""PG43: Imperial Order is a skeleton card (a RULE flag, the activation row and the Standby upkeep); Skill Drain and Soul Exchange are
DEFERRED (legacy kept).

Checks the wiring, not the counts or end positions: the RULE flag bit and its generator name, the new op (SK_PAY_OR_DESTROY_SELF) and its
encoding, the manifest rows and card data of Imperial Order, the rule readers that replaced the card-id checks, the legacy files and
hooks removed, the two deferred cards still on their legacy paths, the triage and missing-block records, the tally, and the PG43 layouts.
"""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
EFFECT_H = ROOT / "include" / "effect.h"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
GLOBAL_RULES_C = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
GLOBAL_RULES_H = ROOT / "include" / "effect_global_rules.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SPELL_HOOKS_C = ROOT / "src_custom" / "spell_effect_hooks.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
TRAP_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
TRAPS_HOOKS_C = ROOT / "src_custom" / "trap_effects_hooks.c"
MAKYURA_C = ROOT / "src_custom" / "permanent_effects" / "executor_makyura.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
DOC = ROOT / "documentation" / "effect-data-system.md"
CARD_DATA_GEN = ROOT / "src_custom" / "generated" / "card_data_generated.inc"

LEGACY_FILES = (
    ROOT / "src_custom" / "trap_effects" / "imperial_order.c",
    ROOT / "include" / "imperial_order.h",
)
DEFERRED_LEGACY = (
    ROOT / "src_custom" / "trap_effects" / "skill_drain.c",
    ROOT / "src_custom" / "soul_exchange.c",
    ROOT / "src_custom" / "spell_effects" / "soul_exchange.c",
    ROOT / "include" / "soul_exchange.h",
)
LEGACY_NAMES = ("IsImperialOrderNegatingSpell", "IsImperialOrderActiveOnField", "TryActivateImperialOrderOnSpellChain",
                "EffectImperialOrder", "ShouldActivateImperialOrderUpkeep", "ActivateImperialOrderUpkeep", "TRAP_IMPERIAL_ORDER",
                '#include "imperial_order.h"')


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _squash(text: str) -> str:
    return re.sub(r"\s+", " ", text)


class Pg43RuleFlag(unittest.TestCase):
    def test_bit_37_is_the_negation_flag(self):
        self.assertIn("#define EFFECT_RULE_NEGATE_SPELL_EFFECTS ((u64)1 << 37)", _read(EFFECT_H))

    def test_generator_names_the_flag_as_a_global_rule(self):
        text = _read(GENERATOR)
        self.assertIn('"NEGATE_SPELL_EFFECTS",', text)  # PG44: NO_ARCHFIEND_UPKEEP is appended after it
        self.assertIn("NEGATE_SPELL_EFFECTS is a global flag of a Spell or Trap card", text)

    def test_only_the_imperial_order_row_carries_the_flag(self):
        entries = json.loads(_read(MANIFEST))["scripts"]
        holders = [e["cardId"] for e in entries if "NEGATE_SPELL_EFFECTS" in e.get("rules", [])]
        self.assertEqual(holders, ["IMPERIAL_ORDER"])

    def test_bits_38_and_39_are_not_taken_by_pg43(self):
        # Skill Drain (deferred) would have been NEGATE_MONSTER_EFFECTS at bit 38: it is not added. PG44 takes bit 38
        # (NO_ARCHFIEND_UPKEEP, Pandemonium), so only the NEGATE_MONSTER_EFFECTS name stays absent here.
        self.assertNotIn("NEGATE_MONSTER_EFFECTS", _read(EFFECT_H))
        self.assertIn("#define EFFECT_RULE_NO_ARCHFIEND_UPKEEP ((u64)1 << 38)", _read(EFFECT_H))


class Pg43Op(unittest.TestCase):
    def test_op_is_appended_last_and_named_in_the_generator(self):
        header = _read(SCRIPTS_H)
        self.assertRegex(header, r"EFFECT_SCRIPT_SK_TIMED_WATCH,[\s\S]*?EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF,[\s\S]*?EFFECT_SCRIPT_SK_COPY_SPELL_FROM_OPP_GY,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_RETURN_SELF_TO_DECK,[\s\S]*?EFFECT_SCRIPT_SK_SEND_FROM_DECK,\s*/\*[\s\S]*?\*/\s*EFFECT_SCRIPT_SK_SET_FROM_DECK,[\s\S]*?EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};")  # PG44: REVERT_FIELD and COPY are appended after it
        self.assertIn('"SK_PAY_OR_DESTROY_SELF": "EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF"', _read(GENERATOR))

    def test_op_is_dispatched_and_listed(self):
        ops = _read(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF:\n    return PayOrDestroySelfOp(step, run);", ops)
        self.assertIn("op == EFFECT_SCRIPT_SK_PAY_OR_DESTROY_SELF", ops)

    def test_op_pays_when_it_can_and_destroys_otherwise(self):
        body = _squash(_read(OPS_C))
        start = body.index("static enum DuelActionResult PayOrDestroySelfOp(")
        func = body[start:start + 900]
        self.assertIn("gDuelLifePoints[FixedOf(duelist)] >= step->s0", func)
        self.assertIn("Duel_PayLpCost(duelist, -step->s0, TRUE)", func)  # DT9: the Imperial Order upkeep is a cost
        self.assertIn("Duel_DestroyZone(run->source, run->controller, FALSE)", func)

    def test_encoding_is_self_with_the_amount_in_s0(self):
        text = _read(GENERATOR)
        self.assertIn('return (WHO_ENUM["SELF"], "0", "0", str(amount), "0")', text)
        self.assertIn('if trigger != "ON_STANDBY":', text)


class Pg43ImperialOrderCard(unittest.TestCase):
    def test_three_rows_for_the_card(self):
        entries = [e for e in json.loads(_read(MANIFEST))["scripts"] if e["cardId"] == "IMPERIAL_ORDER"]
        triggers = sorted(e.get("trigger") for e in entries)
        self.assertEqual(triggers, ["ON_STANDBY", "RULE", "TRAP_ON_OPP_SPELL"])
        standby = [e for e in entries if e["trigger"] == "ON_STANDBY"][0]
        self.assertEqual(standby["steps"], [{"op": "SK_PAY_OR_DESTROY_SELF", "who": "SELF", "amount": 700}])
        activation = [e for e in entries if e["trigger"] == "TRAP_ON_OPP_SPELL"][0]
        self.assertEqual(activation["steps"], [])
        self.assertTrue(activation.get("stays_on_field"))

    def test_card_data_is_the_skeleton_trap_shape(self):
        card = [c for c in json.loads(_read(CARD_MANIFEST))["cards"] if c["card_const"] == "IMPERIAL_ORDER"][0]
        self.assertEqual((card["trapEffect"], card["spellEffect"]), (0, 2))
        self.assertEqual(card["effect_texts"]["popup_1"],
                         "Negate all Spell effects on the field. Once per turn, during the Standby Phase, you must pay 700 LP "
                         "(this is not optional), or this card is destroyed.")
        self.assertIn("trapEffect = 0,", _read(CARD_DATA_GEN))
        self.assertNotIn("trapEffect = 28,", _read(CARD_DATA_GEN))

    def test_notes_cover_the_three_rows(self):
        notes = json.loads(_read(NOTES))["notes"]["IMPERIAL_ORDER"]
        self.assertEqual([n["entry"] for n in notes], ["RULE", "TRAP_ON_OPP_SPELL", "ON_STANDBY"])


class Pg43ReadersReplaceCardIdChecks(unittest.TestCase):
    def test_global_rule_file_has_the_non_recursive_form(self):
        text = _squash(_read(GLOBAL_RULES_C))
        self.assertIn("u8 Effect_SpellNegationOnField(void)", text)
        self.assertIn("if (GetTypeGroup(zone->id) == TYPE_GROUP_SPELL && Effect_SpellNegationOnField()) return FALSE;", text)
        self.assertIn("if (GetTypeGroup(cardId) == TYPE_GROUP_SPELL && Effect_SpellNegationOnField()) return FALSE;", text)
        self.assertIn("u8 Effect_SpellNegationOnField(void);", _read(GLOBAL_RULES_H))

    def test_spell_checks_read_the_rule(self):
        for path in (DUEL_HELPERS_C, ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"):
            text = _read(path)
            self.assertIn("Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)", text, msg=path.name)

    def test_activation_is_refused_after_a_response_flipped_the_order(self):
        text = _read(SPELL_HOOKS_C)
        response = text.index("EffectEvent_EmitCardActivate(gSpellEffectData.id, actZone, activateFlags);")
        recheck = text.index("if (Duel_IsCardActivationBlocked(gSpellEffectData.id)) {", response)
        self.assertLess(recheck - response, 900)


class Pg43LegacyRemoved(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for path in LEGACY_FILES:
            self.assertFalse(path.exists(), msg=str(path))

    def test_no_legacy_names_remain_in_src_custom_or_include(self):
        hits = []
        for folder in ("src", "src_custom", "include"):
            for path in (ROOT / folder).rglob("*"):
                if path.suffix not in (".c", ".h", ".inc") or "generated" in path.parts:
                    continue
                text = _read(path)
                for name in LEGACY_NAMES:
                    if name in text:
                        hits.append(f"{path.relative_to(ROOT)}: {name}")
        self.assertEqual(hits, [])

    def test_turn_and_trap_tables_no_longer_list_the_order(self):
        self.assertNotIn("IMPERIAL_ORDER", _read(TURN_HOOKS_C))
        self.assertNotIn("TRAP_IMPERIAL_ORDER", _read(TRAP_HOOKS_C))
        self.assertNotIn("TRAP_IMPERIAL_ORDER", _read(TRAPS_HOOKS_C))

    def test_makyura_keeps_its_hand_flip_entry(self):
        self.assertIn("case IMPERIAL_ORDER:", _read(MAKYURA_C))


class Pg43Deferred(unittest.TestCase):
    def test_skill_drain_and_soul_exchange_keep_their_legacy(self):
        for path in DEFERRED_LEGACY:
            self.assertTrue(path.exists(), msg=str(path))

    def test_no_negate_monster_rule_flag(self):
        self.assertNotIn("EFFECT_RULE_NEGATE_MONSTER_EFFECTS", _read(EFFECT_H))

    def test_triage_records_both_deferrals_with_reasons(self):
        rows = {e["const"]: e for e in json.loads(_read(TRIAGE))}
        self.assertEqual(rows["IMPERIAL_ORDER"]["status"], "CONVERTED")
        self.assertEqual(rows["IMPERIAL_ORDER"]["batch"], "PG43")
        self.assertEqual(rows["SKILL_DRAIN"]["status"], "DEFERRED")
        self.assertIn("1000 LP", rows["SKILL_DRAIN"]["missing"])
        self.assertEqual(rows["SOUL_EXCHANGE"]["status"], "DEFERRED")
        self.assertIn("gSoulExchangeActive", rows["SOUL_EXCHANGE"]["missing"])

    def test_missing_blocks_has_the_pg43_record(self):
        built = json.loads(_read(MISSING))["built"]
        pg43 = [b for b in built if b.get("batch") == "PG43"]
        self.assertEqual(len(pg43), 1)
        self.assertEqual(pg43[0]["cards"], ["IMPERIAL_ORDER"])
        cards = [c.get("cardId") for c in json.loads(_read(MISSING))["cards"]]
        self.assertNotIn("IMPERIAL_ORDER", cards)
        self.assertIn("SOUL_EXCHANGE", cards)

    def test_tally_has_no_imperial_order_row(self):
        text = _read(TALLY)
        self.assertNotIn("imperial_order.c", text)
        self.assertIn("- `664` effects", text)  # INF16: Power Filter, Amazoness Shamanism and Evil HERO Infernal Sniper rows dropped (700 -> 697)  # INF14: Destiny Draw, Dunker, Stele and Oil rows dropped (704 -> 700)  # INF12: Poison of the Old Man row dropped (707 -> 706)  # INF6 (Golden, Helios and Heat rows dropped, 724 -> 721). INF5 (Pot of Avarice row dropped, 725 -> 724). INF4 (five rows dropped, 730 -> 725)  # B1 (five rows dropped, 740 -> 735). GB2 (seven rows dropped, 747 -> 740). GB1 (five rows dropped, 752 -> 747). E2 (five rows dropped, 757 -> 752). E1 (five rows dropped, 761 -> 756). PG44 (two rows dropped, 763 -> 761)  # INF13: Overflowing Treasure and Gravekeepers Nobleman rows dropped (706 -> 704)


class Pg43Layouts(unittest.TestCase):
    NAMES = ("PG43IoEquipYes", "PG43IoEquipCtl", "PG43IoDhYes", "PG43IoDhCtl", "PG43IoAiYes", "PG43IoAiCtl",
             "PG43IoStbYes", "PG43IoStbCtl", "PG43IoPoorYes", "PG43IoPoorCtl", "PG43IoAiTurnYes", "PG43IoAiTurnCtl")

    def test_layouts_are_defined_declared_and_listed(self):
        c = _read(LAYOUTS_C)
        h = _read(LAYOUTS_H)
        table = _read(MECH_TABLE)
        titles = _read(MECH_SCRIPTS)
        for name in self.NAMES:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", c)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", h)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name},", table)
            self.assertIn(f"sShot_Title_{name}[]", titles)

    def test_every_layout_has_its_control(self):
        for name in self.NAMES:
            if name.endswith("Yes"):
                control = name[:-3] + "Ctl"
                self.assertIn(control, self.NAMES, msg=name)


if __name__ == "__main__":
    unittest.main()
