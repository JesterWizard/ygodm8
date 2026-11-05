"""E1: six GX-era cards are skeleton rows (Dedication Through Light And Darkness, Divine Sanctuary, Elemental HERO Voltic,
Gravekeeper's Commandant, Hecatrice, Herald of Creation); Ancient Gear Statue, Angel's Tear, Babycerasaurus, Fog King and
Harpies' Hunting Ground are DEFERRED with their legacy kept.

Checks the wiring, not the counts or end positions: the manifest rows and notes, the RULE row and its Field Spell case, the legacy
files and hooks removed (and the deferred ones kept), the popup text, the tally rows, the era research records, and the E1 layouts.
"""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
GLOBAL_RULES_C = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
CODE_HOOKS_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
BATTLE_HOOKS_C = ROOT / "src_custom" / "battle_damage_hooks.c"
TRIBUTE_HOOKS_C = ROOT / "src_custom" / "tribute_hooks.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
BACKROW_C = ROOT / "src_custom" / "duel_activated_backrow.c"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
RESEARCH = ROOT / "documentation" / "card_streamlining"
DOC = ROOT / "documentation" / "effect-data-system.md"

CONVERTED = ("DEDICATION_THROUGH_LIGHT_AND_DARKNESS", "DIVINE_SANCTUARY", "ELEMENTAL_HERO_VOLTIC",
             "GRAVEKEEPERS_COMMANDANT", "HECATRICE", "HERALD_OF_CREATION")
DEFERRED = ("ANCIENT_GEAR_STATUE", "ANGELS_TEAR", "BABYCERASAURUS", "FOG_KING", "HARPIES_HUNTING_GROUND")

# Legacy files the conversions removed (the card's own file; the Field Spell activation file stays for Divine Sanctuary).
REMOVED_FILES = (
    "src_custom/spell_effects/dedication_through_light_and_darkness.c",
    "include/dedication_through_light_and_darkness.h",
    "src_custom/divine_sanctuary.c",
    "include/divine_sanctuary.h",
    "src_custom/battle_effects/elemental_hero_voltic.c",
    "include/elemental_hero_voltic.h",
    "src_custom/activated_effects/gravekeepers_commandant.c",
    "src_custom/activated_effects/hecatrice.c",
    "src_custom/activated_effects/herald_of_creation.c",
)
# Legacy files of the deferred cards that must stay.
KEPT_FILES = (
    "src_custom/activated_effects/ancient_gear_statue.c",
    "src_custom/trap_effects/angels_tear.c",
    "src_custom/activated_effects/babycerasaurus.c",
    "src_custom/activated_effects/fog_king.c",
    "src_custom/field_spell_effects/divine_sanctuary.c",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _scripts() -> list:
    return json.loads(_read(MANIFEST))["scripts"]


class E1ManifestRows(unittest.TestCase):
    def test_converted_cards_have_skeleton_rows(self):
        rows = _scripts()
        for card in CONVERTED:
            with self.subTest(card=card):
                self.assertTrue([r for r in rows if r.get("cardId") == card], card)

    def test_dedication_row_shape(self):
        row = [r for r in _scripts() if r.get("cardId") == "DEDICATION_THROUGH_LIGHT_AND_DARKNESS"][0]
        self.assertEqual(row["trigger"], "ACTIVATE")
        self.assertEqual(row["kind"], "SPELL")
        self.assertEqual([s["op"] for s in row["steps"]], ["SK_TRIBUTE", "SK_SPECIAL_SUMMON"])
        self.assertEqual(row["steps"][0]["filter"], {"card_id": "DARK_MAGICIAN"})
        self.assertEqual(row["steps"][1]["from"], ["HAND", "DECK", "GRAVEYARD"])
        self.assertEqual(row["steps"][1]["filter"], {"card_id": "DARK_MAGICIAN_OF_CHAOS"})

    def test_divine_sanctuary_rule_row(self):
        row = [r for r in _scripts() if r.get("cardId") == "DIVINE_SANCTUARY"]
        self.assertEqual(row, [{"cardId": "DIVINE_SANCTUARY", "trigger": "RULE",
                                "rules": ["BATTLE_DAMAGE_ZERO_FOR_TYPE"], "param": "FAIRY"}])

    def test_voltic_is_optional_on_battle_damage_from_banished(self):
        row = [r for r in _scripts() if r.get("cardId") == "ELEMENTAL_HERO_VOLTIC"][0]
        self.assertEqual(row["trigger"], "ON_BATTLE_DAMAGE")
        self.assertIs(row["optional"], True)
        self.assertEqual(row["steps"][0]["from"], "BANISHED")
        self.assertNotIn("pick", row["steps"][0])

    def test_hand_ignition_rows_are_opt_false(self):
        for card in ("GRAVEKEEPERS_COMMANDANT", "HECATRICE"):
            row = [r for r in _scripts() if r.get("cardId") == card][0]
            with self.subTest(card=card):
                self.assertEqual(row["trigger"], "HAND_IGNITION")
                self.assertIs(row["opt"], False)
                self.assertEqual(row["steps"][0]["op"], "SK_DISCARD_SELF")
                self.assertEqual(row["steps"][1]["op"], "SK_SEARCH")

    def test_herald_row_picks_discard_and_level_seven(self):
        row = [r for r in _scripts() if r.get("cardId") == "HERALD_OF_CREATION"][0]
        self.assertEqual(row["trigger"], "IGNITION")
        self.assertNotIn("opt", row)
        self.assertEqual(row["steps"][0], {"op": "SK_DISCARD", "who": "SELF", "count": 1, "pick": True})
        self.assertEqual(row["steps"][1]["filter"], {"card_kind": "MONSTER", "level_min": 7})
        self.assertTrue(row["steps"][1]["pick"])

    def test_deferred_cards_have_no_skeleton_row(self):
        cards = {r.get("cardId") for r in _scripts()}
        for card in DEFERRED:
            with self.subTest(card=card):
                self.assertNotIn(card, cards)

    def test_harpies_old_effects_row_is_kept(self):
        self.assertIn('"cardId": "HARPIES_HUNTING_GROUND", "kind": "SPELL", "type": "TRIGGER"', _read(MANIFEST))

    def test_fog_king_has_no_row(self):
        self.assertNotIn('"cardId": "FOG_KING"', _read(MANIFEST))

    def test_notes_exist_for_converted_cards(self):
        notes = json.loads(_read(NOTES))["notes"]
        for card in CONVERTED:
            with self.subTest(card=card):
                self.assertIn(card, notes)
        self.assertNotIn("FOG_KING", notes)


class E1RuleAndGenerated(unittest.TestCase):
    def test_active_field_spell_rule_case_for_divine_sanctuary(self):
        text = _read(GLOBAL_RULES_C)
        self.assertRegex(text, r"case CUSTOM_FIELD_SPELL_DIVINE_SANCTUARY:\s*return DIVINE_SANCTUARY;")

    def test_registry_has_the_divine_sanctuary_rule(self):
        self.assertRegex(_read(REGISTRY_INC), r"\{ DIVINE_SANCTUARY, EFFECT_RULE_BATTLE_DAMAGE_ZERO_FOR_TYPE, ")

    def test_dedication_has_no_spell_dispatch_case(self):
        self.assertNotIn("DEDICATION_THROUGH_LIGHT_AND_DARKNESS", _read(DISPATCH_CASES))

    def test_divine_sanctuary_popup_is_the_approved_text(self):
        cards = json.loads(_read(CARD_MANIFEST))["cards"]
        card = [c for c in cards if c["card_const"] == "DIVINE_SANCTUARY"][0]
        self.assertEqual(card["effect_texts"]["popup_1"], card["description"]["pages"])
        self.assertNotIn("500 ATK", card["effect_texts"]["popup_1"])


class E1LegacyRemoved(unittest.TestCase):
    def test_removed_files_are_absent(self):
        for rel in REMOVED_FILES:
            with self.subTest(path=rel):
                self.assertFalse((ROOT / rel).exists(), rel)

    def test_deferred_legacy_files_are_kept(self):
        for rel in KEPT_FILES:
            with self.subTest(path=rel):
                self.assertTrue((ROOT / rel).is_file(), rel)

    def test_no_legacy_references_remain(self):
        names = ("DivineSanctuaryTributeOverride", "ApplyDivineSanctuaryFieldStatPenalty", "IsActivatedDivineSanctuaryZone",
                 "ApplyElementalHeroVolticBattleEffect", "TryActivateHecatriceFromHand",
                 "TryActivateGRAVEKEEPERS_COMMANDANTFromHand", "ActivateHERALD_OF_CREATIONEffect",
                 "EffectDEDICATION_THROUGH_LIGHT_AND_DARKNESS", "CanActivateDedicationThroughLightAndDarkness")
        for path in (MONSTER_HOOKS_C, CODE_HOOKS_C, BATTLE_HOOKS_C, TRIBUTE_HOOKS_C, CARD_HOOKS_C, BACKROW_C):
            text = _read(path)
            for name in names:
                with self.subTest(path=path.name, name=name):
                    self.assertNotIn(name, text)

    def test_monster_hooks_keep_fog_king_and_drop_gravekeepers(self):
        text = _read(MONSTER_HOOKS_C)
        self.assertIn("if (gMonEffect.id == FOG_KING) {", text)
        self.assertNotIn("GRAVEKEEPERS_COMMANDANT", text)

    def test_tally_has_no_rows_for_removed_files(self):
        text = _read(TALLY)
        for rel in ("dedication_through_light_and_darkness.c", "herald_of_creation.c", "gravekeepers_commandant.c",
                    "elemental_hero_voltic.c"):
            with self.subTest(file=rel):
                self.assertNotIn(rel, text)
        self.assertIn("activated_effects/fog_king.c", text)  # deferred: the row stays


class E1Records(unittest.TestCase):
    def _record(self, file: str, card: str) -> dict:
        data = json.loads(_read(RESEARCH / file))
        return [r for r in data["cards"] if r.get("cardId", r.get("const")) == card][0]

    def test_converted_records(self):
        files = {"DEDICATION_THROUGH_LIGHT_AND_DARKNESS": "gx_research_status.json",
                 "DIVINE_SANCTUARY": "gx_research_status.json", "ELEMENTAL_HERO_VOLTIC": "gx_research_status.json",
                 "GRAVEKEEPERS_COMMANDANT": "gx_research_status.json", "HECATRICE": "gx_research_status.json",
                 "HERALD_OF_CREATION": "gx_research_status.json"}
        for card, file in files.items():
            with self.subTest(card=card):
                rec = self._record(file, card)
                self.assertEqual((rec["status"], rec["batch"], rec["commit"]), ("CONVERTED", "E1", "E1"))

    def test_deferred_records_carry_the_reason(self):
        files = {"ANCIENT_GEAR_STATUE": "arcv_research_status.json", "ANGELS_TEAR": "gx_research_status.json",
                 "BABYCERASAURUS": "fiveds_research_status.json", "FOG_KING": "gx_research_status.json",
                 "HARPIES_HUNTING_GROUND": "gx_research_status.json"}
        for card, file in files.items():
            with self.subTest(card=card):
                rec = self._record(file, card)
                self.assertEqual(rec["status"], "DEFERRED")
                self.assertTrue(rec.get("deferred_reason"))

    def test_conversions_list_the_six_cards(self):
        data = json.loads(_read(RESEARCH / "gx_conversions.json"))
        e1 = {c["cardId"] for c in data["cards"] if c.get("batch") == "E1"}
        self.assertEqual(e1, set(CONVERTED))


class E1Layouts(unittest.TestCase):
    def test_e1_layouts_are_defined_and_listed(self):
        layouts = _read(LAYOUTS_C)
        table = _read(MECHANICS_TABLE)
        names = sorted(set(re.findall(r"sScreenshotLayout_(E1\w+) APPEND_RODATA", layouts)))
        self.assertEqual(len(names), 12)
        for name in names:
            with self.subTest(layout=name):
                self.assertIn(f"sScreenshotLayout_{name}, ", table)

    def test_fog_king_layouts_are_not_kept(self):
        self.assertNotIn("sScreenshotLayout_E1Fog", _read(LAYOUTS_C))


class E1Documentation(unittest.TestCase):
    def test_effect_data_system_has_the_e1_section(self):
        text = _read(DOC)
        self.assertIn("### E1: six GX-era conversions", text)
        for name in ("Babycerasaurus", "Fog King", "Harpies' Hunting Ground"):
            self.assertIn(name, text)


if __name__ == "__main__":
    unittest.main()
