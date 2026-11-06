"""DT1 (the designer decision "make the cards match their text"): Elemental HERO Thunder Giant popup text, Rinyan
Lightsworn Rogue (ON_FLIP), Neo Space Connector (ON_SUMMON and IGNITION rows) converted; Bond Between Teacher and Student
DEFERRED (Dark Magic Twin Burst has no card id). Layouts 656 to 662 are the DT1 proofs."""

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
HOOKS = ROOT / "src_custom" / "monster_effect_hooks.c"
ZEXAL = ROOT / "documentation" / "card_streamlining" / "zexal_research_status.json"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
DOC = ROOT / "documentation" / "effect-data-system.md"

RINYAN_LEGACY = ROOT / "src_custom" / "activated_effects" / "rinyan_lightsworn_rogue.c"
NEO_LEGACY = ROOT / "src_custom" / "activated_effects" / "neo_space_connector.c"
BOND_LEGACY = ROOT / "src_custom" / "spell_effects" / "bond_between_teacher_and_student.c"

DT1_LAYOUTS = ("DT1RinyanFlipYes", "DT1RinyanFlipCtl", "DT1NeoSumDeckYes", "DT1NeoSumDeckCtl", "DT1NeoSumHandYes",
               "DT1NeoIgYes", "DT1NeoIgCtl")


def _read(path):
    return path.read_text(encoding="utf-8")


def _card(manifest, const):
    for card in manifest["cards"]:
        if card.get("card_const") == const:
            return card
    raise AssertionError(f"{const} not in the card data manifest")


def _rows(const):
    data = json.loads(_read(SCRIPTS))
    return [s for s in data["scripts"] if s.get("cardId") == const]


def _records(path, const):
    data = json.loads(_read(path))
    found = [r for r in data["cards"] if r.get("cardId") == const]
    assert len(found) == 1, (const, len(found))
    return found[0]


class ThunderGiantPopup(unittest.TestCase):
    def test_popup_matches_the_full_text(self):
        manifest = json.loads(_read(MANIFEST))
        card = _card(manifest, "ELEMENTAL_HERO_THUNDER_GIANT")
        self.assertEqual(card["effect_texts"]["popup_1"],
                         "Discard 1 card, destroy 1 monster with original ATK less than the ATK of Thunder Giant.")
        self.assertNotIn("less or equal", card["effect_texts"]["popup_1"])
        self.assertIn("original ATK less than the ATK of this card", card["description"]["pages"])

    def test_generated_activation_text_has_the_fix(self):
        generated = _read(ROOT / "src_custom" / "generated" / "card_activation_text_generated.inc")
        start = generated.index("gActivationDescription_ElementalHeroThunderGiant_Popup1")
        block = generated[start:generated.index("};", start)]
        # The text is stored as bytes: "original ATK" is 0x6F 0x72 0x69 0x67 0x69 0x6E 0x61 0x6C (among others).
        self.assertIn("0x6F, 0x72, 0x69, 0x67, 0x69, 0x6E, 0x61, 0x6C", block)
        self.assertNotIn("0x65, 0x73, 0x73, 0x20, 0x6F, 0x72, 0x20, 0x65, 0x71", block)  # "less or e"

    def test_row_is_strictly_below(self):
        rows = _rows("ELEMENTAL_HERO_THUNDER_GIANT")
        self.assertEqual(len(rows), 1)
        destroy = rows[0]["steps"][1]
        self.assertTrue(destroy["filter"]["atk_lt_source"])


class RinyanOnFlip(unittest.TestCase):
    def test_single_on_flip_row(self):
        rows = _rows("RINYAN_LIGHTSWORN_ROGUE")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "ON_FLIP")
        self.assertNotIn("optional", row)
        self.assertNotIn("opt", row)
        ret, draw = row["steps"]
        self.assertEqual(ret, {"op": "SK_RETURN_TO_DECK", "who": "SELF", "zone": "GRAVEYARD", "count": 1, "pick": True,
                               "filter": {"card_kind": "MONSTER", "name_contains": "Lightsworn"}})
        self.assertEqual(draw, {"op": "SK_DRAW", "who": "SELF", "count": 1})

    def test_legacy_removed(self):
        self.assertFalse(RINYAN_LEGACY.exists())
        self.assertNotIn("RINYAN_LIGHTSWORN_ROGUE", _read(HOOKS))

    def test_card_data_unchanged_and_no_menu_monster_effect(self):
        card = _card(json.loads(_read(MANIFEST)), "RINYAN_LIGHTSWORN_ROGUE")
        self.assertEqual(card["monsterEffect"], 0)


class NeoSpaceConnector(unittest.TestCase):
    def test_on_summon_row(self):
        rows = [r for r in _rows("NEO_SPACE_CONNECTOR") if r["trigger"] == "ON_SUMMON"]
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertIs(row["optional"], True)
        self.assertIs(row["opt"], True)
        self.assertEqual(row["summon_mode"], "NORMAL")
        step = row["steps"][0]
        self.assertEqual(step["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual(step["from"], ["HAND", "DECK"])
        self.assertEqual(step["count"], 1)
        self.assertEqual(step["position"], "DEFENSE")
        self.assertEqual(step["filter"]["any_of"], [{"card_kind": "MONSTER", "name_contains": "Neo-Spacian"},
                                                    {"card_kind": "MONSTER", "card_id": "ELEMENTAL_HERO_NEOS"}])

    def test_ignition_row(self):
        rows = [r for r in _rows("NEO_SPACE_CONNECTOR") if r["trigger"] == "IGNITION"]
        self.assertEqual(len(rows), 1)
        tribute, summon = rows[0]["steps"]
        self.assertEqual(tribute, {"op": "SK_TRIBUTE", "filter": {"card_id": "NEO_SPACE_CONNECTOR"}})
        self.assertEqual(summon["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual(summon["from"], "GRAVEYARD")
        self.assertIs(summon["pick"], True)
        self.assertEqual(summon["position"], "DEFENSE")
        self.assertEqual(summon["filter"], rows[0]["steps"][1]["filter"])

    def test_legacy_removed(self):
        self.assertFalse(NEO_LEGACY.exists())
        self.assertNotIn("NEO_SPACE_CONNECTOR", _read(HOOKS))

    def test_only_two_rows(self):
        self.assertEqual(len(_rows("NEO_SPACE_CONNECTOR")), 2)


class BondDeferred(unittest.TestCase):
    def test_no_row_and_legacy_kept(self):
        self.assertEqual(_rows("BOND_BETWEEN_TEACHER_AND_STUDENT"), [])
        self.assertTrue(BOND_LEGACY.is_file())

    def test_record_names_the_missing_card(self):
        record = _records(GX, "BOND_BETWEEN_TEACHER_AND_STUDENT")
        self.assertEqual(record["status"], "DEFERRED")
        self.assertEqual(record["batch"], "DT1")
        self.assertIn("Dark Magic Twin Burst", record["missing"])
        self.assertNotIn("designer decision", record.get("dt1_reason", "").lower())


class Records(unittest.TestCase):
    def test_rinyan_record(self):
        record = _records(ZEXAL, "RINYAN_LIGHTSWORN_ROGUE")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "DT1"))
        self.assertNotIn("deferred_reason", record)

    def test_neo_record(self):
        record = _records(GX, "NEO_SPACE_CONNECTOR")
        self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "DT1"))
        self.assertNotIn("deferred_reason", record)

    def test_thunder_giant_note_in_record(self):
        record = _records(GX, "ELEMENTAL_HERO_THUNDER_GIANT")
        self.assertIn("original ATK less than", record["dt1_reason"])

    def test_notes(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([e["entry"] for e in notes["RINYAN_LIGHTSWORN_ROGUE"]], ["ON_FLIP"])
        self.assertEqual([e["entry"] for e in notes["NEO_SPACE_CONNECTOR"]], ["ON_SUMMON", "IGNITION"])


class Tally(unittest.TestCase):
    def test_rows_removed_and_total(self):
        tally = _read(TALLY)
        self.assertNotIn("rinyan_lightsworn_rogue.c", tally)
        self.assertNotIn("neo_space_connector.c", tally)
        total = re.search(r"^- `(\d+)` effects$", tally, re.M)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(int(total.group(1)), len(rows))
        self.assertEqual(len(rows), 678)


class Layouts(unittest.TestCase):
    def test_declared_and_registered(self):
        table = _read(TABLE)
        titles = _read(ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc")
        header = _read(LAYOUTS_H)
        layouts = _read(LAYOUTS_C)
        for name in DT1_LAYOUTS:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts, name)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, ", table, name)
            self.assertIn(f"sShot_Title_{name}[]", titles, name)

    def test_table_count_is_662(self):
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", _read(TABLE))), 662)

    def test_rinyan_and_neo_layouts_are_the_expected_cards(self):
        layouts = _read(LAYOUTS_C)
        block = layouts[layouts.index("/* DT1 BEGIN"):layouts.index("/* DT1 END */")]
        self.assertIn("TD_SET_DEF(RINYAN_LIGHTSWORN_ROGUE)", block)
        self.assertIn("RAIDEN_HAND_OF_THE_LIGHTSWORN", block)
        self.assertIn("TD_FACEUP(NEO_SPACE_CONNECTOR)", block)
        self.assertIn("NEO_SPACIAN_AIR_HUMMINGBIRD", block)


if __name__ == "__main__":
    unittest.main()
