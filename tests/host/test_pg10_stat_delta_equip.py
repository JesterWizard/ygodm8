"""PG10: SK_STAT_DELTA per_level and equipped, and the Equip Spells United We Stand and Mage Power on skeleton rows.

Burden of the Mighty is a PERMANENT row (per_level, opponent's face-up monsters). United We Stand and Mage Power are an
ACTIVATE SK_EQUIP (stat_row, no stages) plus a PERMANENT SK_STAT_DELTA equipped row. The legacy stat code for the three is gone.

The C runtime is not run on the host. These tests check the generator's rows and rejections, the runtime's flags and link
read, and that the legacy files and hooks are removed.
"""

from __future__ import annotations

import importlib.util
import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
DYNAMIC_EQUIP_C = ROOT / "src_custom" / "spell_effects" / "dynamic_equip.c"
DYNAMIC_EQUIP_H = ROOT / "include" / "dynamic_equip.h"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
SPELL_EFFECT_HOOKS_C = ROOT / "src_custom" / "spell_effect_hooks.c"
SPELL_EFFECTS_H = ROOT / "include" / "constants" / "spell_effects.h"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SPELL_DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"

PG10_CARDS = ("BURDEN_OF_THE_MIGHTY", "UNITED_WE_STAND", "MAGE_POWER")
LEGACY_FILES = (
    ROOT / "src_custom" / "spell_effects" / "burden_of_the_mighty.c",
    ROOT / "src_custom" / "spell_effects" / "united_we_stand.c",
    ROOT / "src_custom" / "spell_effects" / "mage_power.c",
    ROOT / "include" / "burden_of_the_mighty.h",
)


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


def _manifest_entries(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


def _render(entries: list[dict]) -> str:
    return GEN.render_scripts_table(entries, "pg10 test")


class ManifestRowTests(unittest.TestCase):
    def test_burden_is_one_permanent_per_level_row(self):
        entries = _manifest_entries("BURDEN_OF_THE_MIGHTY")
        self.assertEqual([e["trigger"] for e in entries], ["PERMANENT"])
        text = _render(entries)
        self.assertIn("{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_OPP, EFFECT_STAT_DELTA_ATK | EFFECT_STAT_DELTA_PER_LEVEL, 0, -100, ",
                      text)

    def test_united_and_mage_have_an_activate_equip_and_an_equipped_permanent_row(self):
        for card in ("UNITED_WE_STAND", "MAGE_POWER"):
            entries = _manifest_entries(card)
            self.assertEqual(sorted(e["trigger"] for e in entries), ["ACTIVATE", "PERMANENT"], msg=card)
            activate = next(e for e in entries if e["trigger"] == "ACTIVATE")
            self.assertEqual(activate["steps"], [{"op": "SK_EQUIP", "stat_row": True}], msg=card)
            self.assertTrue(activate.get("stays_on_field"), msg=card)

    def test_united_permanent_counts_face_up_monsters_of_self(self):
        text = _render(_manifest_entries("UNITED_WE_STAND"))
        self.assertIn("EFFECT_STAT_DELTA_BOTH | EFFECT_STAT_DELTA_EQUIPPED | EFFECT_STAT_DELTA_PER, "
                      "(EFFECT_WHO_SELF | (EFFECT_ZONE_MONSTERS << EFFECT_STAT_DELTA_PER_ZONE_SHIFT)) | "
                      "EFFECT_STAT_DELTA_PER_FACE_UP, 800, 0 },", text)

    def test_mage_permanent_counts_all_spell_trap_cards_of_self(self):
        text = _render(_manifest_entries("MAGE_POWER"))
        self.assertIn("EFFECT_STAT_DELTA_BOTH | EFFECT_STAT_DELTA_EQUIPPED | EFFECT_STAT_DELTA_PER, "
                      "(EFFECT_WHO_SELF | (EFFECT_ZONE_SPELL_TRAP << EFFECT_STAT_DELTA_PER_ZONE_SHIFT)), 500, 0 },", text)
        self.assertNotIn("PER_FACE_UP", text)

    def test_equip_rows_have_no_stages_and_no_rules(self):
        text = _read(REGISTRY_INC)
        self.assertIn("  { MAGE_POWER, 0, 0 },", text)
        self.assertIn("  { UNITED_WE_STAND, 0, 0 },", text)

    def test_card_popups_are_the_approved_texts(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        self.assertEqual(cards["MAGE_POWER"]["effect_texts"]["popup_1"],
                         "The equipped monster gains 500 ATK and DEF for each Spell/Trap Card you control.")
        self.assertEqual(cards["UNITED_WE_STAND"]["effect_texts"]["popup_1"],
                         "The equipped monster gains 800 ATK/DEF for each face-up monster you control.")
        self.assertEqual(cards["BURDEN_OF_THE_MIGHTY"]["effect_texts"]["popup_1"],
                         "Each face-up monster your opponent controls loses 100 ATK x its own Level.")
        for card in ("MAGE_POWER", "UNITED_WE_STAND"):
            self.assertEqual(cards[card]["spellEffect"], 2, msg=card)


class GeneratorRejectionTests(unittest.TestCase):
    """Shapes the generator must refuse. Two-entry cases carry their companion entry."""

    EQUIP = {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
             "steps": [{"op": "SK_EQUIP", "amount": 1}]}

    def _rejects(self, entries, fragment):
        with self.assertRaises(SystemExit) as ctx:
            _render(entries)
        self.assertIn(fragment, str(ctx.exception))

    def test_per_level_with_per_is_refused(self):
        self._rejects([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
                        "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": -100, "mode": "SCAN", "who": "OPP",
                                   "per_level": True, "per": {"who": "SELF", "zone": "HAND"}}]}],
                      "per_level is exclusive with per and this_card")

    def test_equipped_with_who_is_refused(self):
        self._rejects([self.EQUIP, {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
                                    "steps": [{"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": 500, "mode": "SCAN",
                                               "equipped": True, "who": "SELF"}]}],
                      "equipped takes no who or filter")

    def test_face_up_only_must_be_a_bool(self):
        self._rejects([self.EQUIP, {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
                                    "steps": [{"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": 500, "mode": "SCAN",
                                               "equipped": True,
                                               "per": {"who": "SELF", "zone": "MONSTERS", "face_up_only": "yes"}}]}],
                      "face_up_only must be true or false")

    def test_stat_row_needs_its_permanent_row(self):
        self._rejects([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
                        "steps": [{"op": "SK_EQUIP", "stat_row": True}]}],
                      "SK_EQUIP stat_row needs a PERMANENT entry")

    def test_equipped_row_needs_an_equip_entry(self):
        self._rejects([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
                        "steps": [{"op": "SK_STAT_DELTA", "stat": "BOTH", "amount": 500, "mode": "SCAN",
                                   "equipped": True}]}],
                      "equipped needs an SK_EQUIP entry on the same card")

    def test_stat_row_with_no_stages_and_no_rules_is_accepted_with_its_row(self):
        text = _render([{"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
                         "steps": [{"op": "SK_EQUIP", "stat_row": True}]},
                        {"cardId": "SKELETON_SAMPLE", "kind": "SPELL", "trigger": "PERMANENT",
                         "steps": [{"op": "SK_STAT_DELTA", "stat": "ATK", "amount": 300, "mode": "SCAN", "equipped": True}]}])
        self.assertIn("EFFECT_STAT_DELTA_ATK | EFFECT_STAT_DELTA_EQUIPPED, 0, 300, 0 },", text)


class RuntimeWiringTests(unittest.TestCase):
    def test_layout_flags_are_defined(self):
        text = _read(EFFECT_SKELETON_H)
        self.assertIn("#define EFFECT_STAT_DELTA_PER_LEVEL  0x20", text)
        self.assertIn("#define EFFECT_STAT_DELTA_EQUIPPED   0x40", text)
        self.assertIn("#define EFFECT_STAT_DELTA_PER_FACE_UP    0x20", text)

    def test_stat_delta_op_reads_flags_and_the_link(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult StatDeltaOp(")
        self.assertIn("EFFECT_STAT_DELTA_PER_LEVEL", body)
        self.assertIn("EFFECT_STAT_DELTA_EQUIPPED", body)
        self.assertIn("StatDeltaEquippedTarget(run)", body)
        self.assertIn("EFFECT_STAT_DELTA_PER_FACE_UP", _read(OPS_C))
        target = _function_body(_read(OPS_C), "static struct DuelCard *StatDeltaEquippedTarget(")
        self.assertIn("DynamicEquip_TargetOfSpellZone(run->source)", target)
        self.assertIn("EffectZone_IsFaceUpForEffects(target)", target)

    def test_per_level_scales_by_the_zone_own_level(self):
        body = _function_body(_read(OPS_C), "static void StatDeltaApplyTo(")
        self.assertIn("total *= StatDeltaLevelOf(zone);", body)
        level = _function_body(_read(OPS_C), "static s32 StatDeltaLevelOf(")
        self.assertIn("gCardData_NEW[zone->id].level", level)

    def test_link_reader_returns_the_target_of_the_matching_link(self):
        body = _function_body(_read(DYNAMIC_EQUIP_C), "struct DuelCard *DynamicEquip_TargetOfSpellZone(")
        self.assertIn("link->spellId != spellZone->id", body)
        self.assertIn("GetZoneFromFixedCoords(link->targetFixedRow, link->targetFixedCol)", body)
        self.assertIn("DynamicEquip_TargetOfSpellZone(const struct DuelCard *spellZone);", _read(DYNAMIC_EQUIP_H))

    def test_legacy_stage_counts_are_gone(self):
        text = _read(DYNAMIC_EQUIP_C)
        self.assertNotIn("CountDuelistSpellTrapBackrowCards", text)
        self.assertNotIn("CountDuelistMonsterRowCards", text)
        self.assertNotIn("MAGE_POWER", text)
        self.assertNotIn("UNITED_WE_STAND", text)


class LegacyRemovalTests(unittest.TestCase):
    def test_legacy_files_are_deleted(self):
        for path in LEGACY_FILES:
            self.assertFalse(path.exists(), msg=str(path))

    def test_no_stat_hook_or_dispatch_for_the_three_cards(self):
        self.assertNotIn("ApplyBurdenOfTheMighty", _read(CARD_HOOKS_C))
        self.assertNotIn("burden_of_the_mighty.h", _read(CARD_HOOKS_C))
        self.assertNotIn("MAGE_POWER", _read(SPELL_EFFECT_HOOKS_C))
        self.assertNotIn("UNITED_WE_STAND", _read(SPELL_EFFECT_HOOKS_C))
        self.assertNotIn("SPELL_EFFECT_MAGE_POWER", _read(SPELL_EFFECTS_H))
        self.assertNotIn("SPELL_EFFECT_UNITED_WE_STAND", _read(SPELL_EFFECTS_H))
        cases = _read(SPELL_DISPATCH_CASES)
        for name in ("EffectMagePower", "EffectUnitedWeStand", "EffectBURDEN_OF_THE_MIGHTY"):
            self.assertNotIn(name, cases, msg=name)


if __name__ == "__main__":
    unittest.main()
