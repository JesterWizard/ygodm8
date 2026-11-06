"""DT2 (the designer decision "make the cards match their text"): Bond Between Teacher and Student (SK_SET_FROM_DECK with
optional_step, the Graveyard send first), Elemental HERO Terra Firma (SK_STAT_DELTA LAST_CARD amount) and Elemental HERO Great
Tornado (SK_STAT_DELTA HALF_CURRENT amount, ON_SUMMON FUSION) converted. R - Righteous Justice, Blowback Dragon, Trishula and
Despair from the Dark are DEFERRED (their legacy files stay). Layouts 663 to 670 are the DT2 proofs."""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "card_data_manifest.json"
SCRIPTS = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
OPTIONAL_C = ROOT / "src_custom" / "effect_system" / "effect_optional.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
MONSTER_EFFECTS_H = ROOT / "include" / "constants" / "monster_effects.h"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
FIVEDS = ROOT / "documentation" / "card_streamlining" / "fiveds_research_status.json"
DOC = ROOT / "documentation" / "effect-data-system.md"

BOND_LEGACY = ROOT / "src_custom" / "spell_effects" / "bond_between_teacher_and_student.c"
BOND_HEADER = ROOT / "include" / "bond_between_teacher_and_student.h"
TERRA_LEGACY = ROOT / "src_custom" / "activated_effects" / "elemental_hero_terra_firma.c"
TERRA_HEADER = ROOT / "include" / "elemental_hero_terra_firma.h"
TORNADO_LEGACY = ROOT / "src_custom" / "activated_effects" / "elemental_hero_great_tornado.c"
TORNADO_HEADER = ROOT / "include" / "elemental_hero_great_tornado.h"

DEFERRED_LEGACY = (
    "src_custom/spell_effects/r_righteous_justice.c",
    "src_custom/activated_effects/blowback_dragon.c",
    "src_custom/activated_effects/trishula_dragon_of_the_ice_barrier.c",
    "src_custom/permanent_effects/despair_from_the_dark.c",
)
DT2_LAYOUTS = ("DT2BondYes", "DT2BondNo", "DT2BondCtl", "DT2BondFull", "DT2TerraYes", "DT2TerraCtl",
               "DT2TornadoFusion", "DT2TornadoPlaced")


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(cid):
    manifest = json.loads(_read(SCRIPTS))
    return [row for row in manifest["scripts"] if row["cardId"] == cid]


def _records(path, cid):
    data = json.loads(_read(path))
    matches = [card for card in data["cards"] if card.get("cardId") == cid]
    assert len(matches) == 1, cid
    return matches[0]


class BondRow(unittest.TestCase):
    def setUp(self):
        self.rows = _rows("BOND_BETWEEN_TEACHER_AND_STUDENT")

    def test_one_activate_row_once_per_turn(self):
        self.assertEqual(len(self.rows), 1)
        row = self.rows[0]
        self.assertEqual((row["kind"], row["trigger"], row["opt"]), ("SPELL", "ACTIVATE", True))

    def test_steps_in_legacy_order(self):
        ops = [step["op"] for step in self.rows[0]["steps"]]
        self.assertEqual(ops, ["SK_REQUIRE", "SK_SEND_SELF_TO_GY", "SK_SPECIAL_SUMMON", "SK_SET_FROM_DECK"])

    def test_require_is_face_up_dark_magician(self):
        require = self.rows[0]["steps"][0]
        self.assertEqual(require["own_monster"], {"card_id": "DARK_MAGICIAN", "face_up_only": True})

    def test_summon_is_dark_magician_girl_from_three_zones(self):
        summon = self.rows[0]["steps"][2]
        self.assertEqual(summon["from"], ["HAND", "DECK", "GRAVEYARD"])
        self.assertEqual(summon["filter"], {"card_kind": "MONSTER", "card_id": "DARK_MAGICIAN_GIRL"})

    def test_set_is_optional_and_names_the_three_spells(self):
        set_step = self.rows[0]["steps"][3]
        self.assertIs(set_step["optional_step"], True)
        ids = [alt["card_id"] for alt in set_step["filter"]["any_of"]]
        self.assertEqual(ids, ["DARK_MAGIC_ATTACK", "DARK_BURNING_ATTACK", "DARK_BURNING_MAGIC"])

    def test_legacy_files_removed(self):
        self.assertFalse(BOND_LEGACY.is_file())
        self.assertFalse(BOND_HEADER.is_file())

    def test_generator_accepts_optional_step_on_set_only_for_activate_or_ignition(self):
        gen = _read(GENERATOR)
        self.assertIn('"SK_SET_FROM_DECK": {"keys": {"filter", "optional_step"}', gen)
        self.assertIn("def _set_from_deck_args(step: dict, card_id: str, filters: FilterTable,\n"
                      "                        trigger: Optional[str] = None)", gen)
        self.assertIn('if trigger not in ("ACTIVATE", "IGNITION"):\n'
                      '            raise SystemExit(f"{where}: optional_step is for an ACTIVATE or IGNITION entry', gen)

    def test_optional_step_is_read_as_optional_and_prompted(self):
        opt = _read(OPTIONAL_C)
        self.assertIn("|| step->op == EFFECT_SCRIPT_SK_SET_FROM_DECK)", opt)
        self.assertIn('"Set 1 card from your Deck?#0  Yes#0  No"', opt)
        self.assertIn("step->op == EFFECT_SCRIPT_SK_SET_FROM_DECK)\n    return AskOptionalPrompt(sText_OptionalSetFromDeckPrompt, run);",
                      opt)

    def test_record_and_note(self):
        record = _records(GX, "BOND_BETWEEN_TEACHER_AND_STUDENT")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "DT2"))
        self.assertNotIn("missing", record)
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([n["entry"] for n in notes["BOND_BETWEEN_TEACHER_AND_STUDENT"]], ["ACTIVATE"])


class TerraFirmaRow(unittest.TestCase):
    def setUp(self):
        self.rows = _rows("ELEMENTAL_HERO_TERRA_FIRMA")

    def test_one_ignition_row_with_no_opt(self):
        self.assertEqual(len(self.rows), 1)
        self.assertEqual((self.rows[0]["trigger"], self.rows[0]["opt"]), ("IGNITION", False))

    def test_tribute_then_last_card_atk_until_end_phase(self):
        tribute, delta = self.rows[0]["steps"]
        self.assertEqual(tribute["op"], "SK_TRIBUTE")
        self.assertTrue(tribute["note_last"])
        self.assertEqual(tribute["filter"], {"card_kind": "MONSTER", "name_contains": "Elemental HERO", "face_up_only": True,
                                             "exclude_self": True})
        self.assertEqual(delta, {"op": "SK_STAT_DELTA", "stat": "ATK", "mode": "UNTIL_EOT", "this_card": True,
                                 "amount": {"from": "LAST_CARD", "stat": "ATK"}})

    def test_legacy_and_monster_effect_slot(self):
        self.assertFalse(TERRA_LEGACY.is_file())
        self.assertFalse(TERRA_HEADER.is_file())
        header = _read(MONSTER_EFFECTS_H)
        self.assertIn("MONSTER_EFFECT_UNUSED_ELEMENTAL_HERO_TERRA_FIRMA", header)
        self.assertNotIn("  MONSTER_EFFECT_ELEMENTAL_HERO_TERRA_FIRMA,", header)
        manifest = json.loads(_read(MANIFEST))
        card = [c for c in manifest["cards"] if c.get("card_const") == "ELEMENTAL_HERO_TERRA_FIRMA"][0]
        self.assertEqual(card["monsterEffect"], 0)

    def test_no_cursor_or_reveal_left(self):
        for rel in ("src_custom/code_8043EF4_hooks.c", "src_custom/mini_card_hooks.c", "src_custom/monster_effect_hooks.c",
                    "src_custom/card_passives/chaos_command_magician.c"):
            self.assertNotIn("TERRA_FIRMA", _read(ROOT / rel), rel)
        self.assertNotIn("RevealsAllyZone", _read(ROOT / "src_custom" / "mini_card_hooks.c"))

    def test_record(self):
        record = _records(GX, "ELEMENTAL_HERO_TERRA_FIRMA")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "DT2"))


class GreatTornadoRow(unittest.TestCase):
    def setUp(self):
        self.rows = _rows("ELEMENTAL_HERO_GREAT_TORNADO")

    def test_one_fusion_on_summon_row(self):
        self.assertEqual(len(self.rows), 1)
        self.assertEqual((self.rows[0]["trigger"], self.rows[0]["summon_mode"]), ("ON_SUMMON", "FUSION"))

    def test_half_current_lasting_on_face_up_opponent_monsters(self):
        step = self.rows[0]["steps"][0]
        self.assertEqual(step, {"op": "SK_STAT_DELTA", "who": "OPP", "stat": "BOTH", "mode": "LASTING",
                                "filter": {"card_kind": "MONSTER", "face_up_only": True},
                                "amount": {"from": "HALF_CURRENT"}})

    def test_legacy_removed_and_no_callers_left(self):
        self.assertFalse(TORNADO_LEGACY.is_file())
        self.assertFalse(TORNADO_HEADER.is_file())
        for rel in ("src_custom/card_hooks.c", "src_custom/fusion_duel.c", "src_custom/duel_helpers.c",
                    "src_custom/code_8043EF4_hooks.c", "src_custom/monster_effect_hooks.c", "src_custom/code_803F02C_hooks.c"):
            text = _read(ROOT / rel)
            self.assertNotIn("GreatTornado", text, rel)
            self.assertNotIn("TryElementalHeroGreatTornado", text, rel)

    def test_engine_bits_and_writers(self):
        header = _read(SKELETON_H)
        self.assertIn("#define EFFECT_STAT_DELTA_AMOUNT_HALF_CURRENT 0x02", header)
        self.assertIn("#define EFFECT_STAT_DELTA_AMOUNT_LAST_CARD 0x03", header)
        ops = _read(OPS_C)
        self.assertIn("static u8 StatDeltaIsHalfCurrent(", ops)
        self.assertIn("(s32)(Duel_GetZoneFinalAtk(zone) / 2)", ops)
        self.assertIn("(s32)(Duel_GetZoneFinalDef(zone) / 2)", ops)
        self.assertIn("EffectStatDelta_AddLastingDef(zone, def);", ops)

    def test_record(self):
        record = _records(GX, "ELEMENTAL_HERO_GREAT_TORNADO")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "DT2"))


class DeferredCards(unittest.TestCase):
    def test_legacy_files_stay(self):
        for rel in DEFERRED_LEGACY:
            self.assertTrue((ROOT / rel).is_file(), rel)

    def test_no_rows_for_deferred(self):
        for cid in ("R_RIGHTEOUS_JUSTICE", "BLOWBACK_DRAGON", "TRISHULA_DRAGON_OF_THE_ICE_BARRIER", "DESPAIR_FROM_THE_DARK"):
            self.assertEqual(_rows(cid), [], cid)

    def test_records_say_deferred_with_reason(self):
        for cid in ("R_RIGHTEOUS_JUSTICE", "BLOWBACK_DRAGON", "DESPAIR_FROM_THE_DARK"):
            record = _records(GX, cid)
            self.assertEqual((record["status"], record["batch"]), ("DEFERRED", "DT2"), cid)
            self.assertTrue(record["dt2_reason"].startswith("DEFERRED (DT2"), cid)
        trishula = _records(FIVEDS, "TRISHULA_DRAGON_OF_THE_ICE_BARRIER")
        self.assertEqual((trishula["status"], trishula["batch"]), ("DEFERRED", "DT2"))


class Layouts(unittest.TestCase):
    def test_declared_and_registered(self):
        decl = _read(LAYOUTS_H)
        table = _read(TABLE)
        layouts = _read(LAYOUTS_C)
        for name in DT2_LAYOUTS:
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", decl)
            self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092", table)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts)

    def test_table_count_is_670(self):
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", _read(TABLE))), 670)


class Tally(unittest.TestCase):
    def test_total_and_bond_row(self):
        text = _read(TALLY)
        self.assertIn("- `677` effects", text)
        self.assertNotIn("Bond Between Teacher And Student", text)


class Docs(unittest.TestCase):
    def test_dt2_section(self):
        doc = _read(DOC)
        self.assertIn("## DT2 (", doc)
        self.assertIn("HALF_CURRENT", doc)
        self.assertIn("LAST_CARD", doc)
        self.assertIn("optional_step", doc)


if __name__ == "__main__":
    unittest.main()
