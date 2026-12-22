"""E2: seven later-era cards are skeleton rows (Solar Recharge, Trade-In, Terraforming, Wetlands, Spined Gillman, Valhalla Hall of
the Fallen, Waterhazard). Neo-Spacian Flare Scarab, Ocean Dragon Lord - Neo-Daedalus and T.G. Hyper Librarian are DEFERRED with
their legacy kept.

Checks the wiring, not the counts or end positions: the manifest rows and notes, the legacy files and hooks removed (and the
deferred ones kept), the approved popup text, the tally rows, the era research records, and the E2 layouts.
"""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
CODE_HOOKS_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
CODE_803F_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECHANICS_TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
RESEARCH = ROOT / "documentation" / "card_streamlining"

CONVERTED = ("SOLAR_RECHARGE", "TRADE_IN", "TERRAFORMING", "WETLANDS", "SPINED_GILLMAN",
             "VALHALLA_HALL_OF_THE_FALLEN", "WATERHAZARD")
DEFERRED = ("OCEAN_DRAGON_LORD_NEO_DAEDALUS", "T_G_HYPER_LIBRARIAN")  # INF18: NEO_SPACIAN_FLARE_SCARAB converted (block 6)

# The legacy files the conversions removed.
REMOVED_FILES = (
    "src_custom/spell_effects/solar_recharge.c",
    "src_custom/spell_effects/trade_in.c",
    "src_custom/spell_effects/wetlands.c",
    "include/wetlands.h",
    "src_custom/activated_effects/spined_gillman.c",
    "include/spined_gillman.h",
    "src_custom/spell_effects/valhalla_hall_of_the_fallen.c",
    "include/valhalla_hall_of_the_fallen.h",
    "src_custom/spell_effects/waterhazard.c",
)
# The legacy files of the deferred cards stay.
KEPT_FILES = (
    "src_custom/activated_effects/ocean_dragon_lord_neo_daedalus.c",
    "src_custom/activated_effects/t_g_hyper_librarian.c",
)

E2_LAYOUTS = ("E2ScarYes", "E2ScarCtl", "E2SolYes", "E2SolCtl", "E2TerYes", "E2TerCtl", "E2TraYes", "E2TraCtl",
              "E2ValYes", "E2ValCtl", "E2WatYes", "E2WatCtl", "E2WetYes", "E2WetCtl", "E2GilYes", "E2GilCtl",
              "E2WetNeg", "E2ValAi", "E2ValAiCtl", "E2WetAct", "E2WetActCtl")


def _manifest_rows(card):
    data = json.loads(MANIFEST.read_text(encoding="utf-8"))
    return [row for row in data["scripts"] if row.get("cardId") == card]


def _notes(card):
    data = json.loads(NOTES.read_text(encoding="utf-8"))
    return data["notes"].get(card, [])


def _research_record(card):
    for path in sorted(RESEARCH.glob("*_research_status.json")):
        data = json.loads(path.read_text(encoding="utf-8"))
        for rec in data["cards"]:
            if rec.get("cardId") == card:
                return path.name, rec
    return None, None


class E2ManifestRowsTests(unittest.TestCase):
    def test_each_converted_card_has_skeleton_rows(self):
        for card in CONVERTED:
            with self.subTest(card=card):
                self.assertTrue(_manifest_rows(card), f"{card} has no manifest row")

    def test_converted_cards_have_no_legacy_effects_rows(self):
        data = json.loads(MANIFEST.read_text(encoding="utf-8"))
        for row in data.get("effects", []):
            self.assertNotIn(row.get("cardId"), CONVERTED + DEFERRED)

    def test_deferred_cards_have_no_manifest_rows(self):
        for card in DEFERRED:
            with self.subTest(card=card):
                self.assertEqual(_manifest_rows(card), [])

    def test_wetlands_has_destroy_revert_and_the_scan(self):
        rows = _manifest_rows("WETLANDS")
        self.assertEqual(sorted(r["trigger"] for r in rows), ["ACTIVATE", "PERMANENT"])
        activate = [r for r in rows if r["trigger"] == "ACTIVATE"][0]
        self.assertEqual([s["op"] for s in activate["steps"]], ["SK_DESTROY", "SK_REVERT_FIELD"])
        scan = [r for r in rows if r["trigger"] == "PERMANENT"][0]["steps"][0]
        self.assertEqual(scan["amount"], 1200)
        # One monster must be Aqua-Type, WATER and Level 2 or lower (the legacy AND); no any_of.
        self.assertEqual(scan["filter"], {"card_kind": "MONSTER", "type": "AQUA", "attribute": "AQUA", "level_max": 2})

    def test_trade_in_discards_exactly_level_eight(self):
        step = _manifest_rows("TRADE_IN")[0]["steps"][0]
        self.assertEqual(step["op"], "SK_DISCARD")
        self.assertEqual((step["filter"]["level_min"], step["filter"]["level_max"]), (8, 8))

    def test_terraforming_searches_a_field_spell(self):
        step = _manifest_rows("TERRAFORMING")[0]["steps"][0]
        self.assertEqual(step, {"op": "SK_SEARCH", "count": 1, "filter": {"card_kind": "SPELL", "spell_kind": "FIELD"}})

    def test_spell_ignition_cards_gate_on_no_monsters_and_summon_from_hand(self):
        for card, attribute in (("VALHALLA_HALL_OF_THE_FALLEN", None), ("WATERHAZARD", "AQUA")):
            with self.subTest(card=card):
                rows = [r for r in _manifest_rows(card) if r["trigger"] == "SPELL_IGNITION"]
                self.assertEqual(len(rows), 1)
                self.assertTrue(rows[0].get("opt"))
                self.assertEqual(rows[0]["steps"][0], {"op": "SK_REQUIRE", "no_own_monster": True})
                summon = rows[0]["steps"][1]
                self.assertEqual((summon["op"], summon["from"]), ("SK_SPECIAL_SUMMON", "HAND"))
                if attribute is None:
                    self.assertEqual(summon["filter"], {"card_kind": "MONSTER", "type": "FAIRY"})
                else:
                    self.assertEqual(summon["filter"], {"card_kind": "MONSTER", "attribute": attribute, "level_max": 4})


class E2NotesTests(unittest.TestCase):
    def test_each_converted_card_has_a_note(self):
        for card in CONVERTED:
            with self.subTest(card=card):
                self.assertTrue(_notes(card), f"{card} has no note")

    def test_deferred_cards_have_no_note(self):
        for card in DEFERRED:
            with self.subTest(card=card):
                self.assertEqual(_notes(card), [])


class E2LegacyRemovedTests(unittest.TestCase):
    def test_removed_files_are_gone(self):
        for rel in REMOVED_FILES:
            with self.subTest(path=rel):
                self.assertFalse((ROOT / rel).exists(), rel)

    def test_deferred_files_are_kept(self):
        for rel in KEPT_FILES:
            with self.subTest(path=rel):
                self.assertTrue((ROOT / rel).exists(), rel)

    def test_no_legacy_symbol_left_in_the_hooks(self):
        text = "\n".join(p.read_text(encoding="utf-8") for p in (
            DUEL_HELPERS_C, CARD_HOOKS_C, MONSTER_HOOKS_C, CODE_HOOKS_C, CODE_803F_C))
        for symbol in ("ApplySpinedGillmanAtkBoostToCardInfo", "ApplyWetlandsAtkBoostToCardInfo",
                       "ActivateSPINED_GILLMANEffect", "CanActivateValhallaHallOfTheFallenIgnition",
                       "TryUnlockHandForValhallaHallOfTheFallenIgnition"):
            with self.subTest(symbol=symbol):
                self.assertNotIn(symbol, text)

    def test_neo_spacian_legacy_row_is_removed(self):
        # INF18 (block 6): the Flare Scarab legacy row and file are removed (the converted row replaces them).
        self.assertNotIn("NEO_SPACIAN_FLARE_SCARAB", DUEL_HELPERS_C.read_text(encoding="utf-8"))

    def test_stays_on_field_lists_no_longer_name_valhalla_or_waterhazard(self):
        text = CARD_HOOKS_C.read_text(encoding="utf-8")
        self.assertNotIn("VALHALLA_HALL_OF_THE_FALLEN", text)
        self.assertNotIn("WATERHAZARD", text)


class E2PopupTextTests(unittest.TestCase):
    def test_popup_1_is_the_approved_text(self):
        data = json.loads(CARD_MANIFEST.read_text(encoding="utf-8"))
        by_const = {c["card_const"]: c for c in data["cards"]}
        for card in CONVERTED:
            with self.subTest(card=card):
                entry = by_const[card]
                self.assertEqual(entry["effect_texts"]["popup_1"], entry["description"]["pages"])


class E2TallyAndRecordTests(unittest.TestCase):
    def test_converted_cards_are_marked_in_their_research_file(self):
        for card in CONVERTED:
            with self.subTest(card=card):
                name, rec = _research_record(card)
                self.assertIsNotNone(rec, f"{card} has no research record")
                self.assertEqual(rec["status"], "CONVERTED")
                self.assertEqual((rec["batch"], rec["commit"]), ("E2", "E2"))

    def test_deferred_cards_are_kept_in_tally(self):
        text = TALLY.read_text(encoding="utf-8")
        for name in ("Ocean Dragon Lord Neo Daedalus",):  # INF18: Neo Spacian Flare Scarab row removed
            with self.subTest(name=name):
                self.assertIsNotNone(re.search(r"\| `\w+` \| `%s` \|" % re.escape(name), text), name)

    def test_deferred_cards_carry_a_reason(self):
        for card in DEFERRED:
            with self.subTest(card=card):
                name, rec = _research_record(card)
                self.assertIsNotNone(rec, f"{card} has no research record")
                self.assertEqual(rec["status"], "DEFERRED")
                self.assertTrue(rec.get("deferred_reason"))

    def test_tally_has_no_removed_rows(self):
        text = TALLY.read_text(encoding="utf-8")
        for name in ("Solar Recharge", "Trade In", "Wetlands", "Spined Gillman", "Waterhazard"):
            with self.subTest(name=name):
                self.assertIsNone(re.search(r"\| `\w+` \| `%s` \|" % re.escape(name), text), name)


class E2LayoutTests(unittest.TestCase):
    def test_layouts_are_declared_titled_and_appended(self):
        header = LAYOUTS_H.read_text(encoding="utf-8")
        body = LAYOUTS_C.read_text(encoding="utf-8")
        titles = MECHANICS_TITLES.read_text(encoding="utf-8")
        table = MECHANICS_TABLE.read_text(encoding="utf-8")
        for name in E2_LAYOUTS:
            with self.subTest(layout=name):
                self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
                self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", body)
                self.assertIn(f"sShot_Title_{name}[]", titles)
                self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name},", table)

    def test_e2_layouts_come_after_e1(self):
        table = MECHANICS_TABLE.read_text(encoding="utf-8")
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", table)
        self.assertGreater(names.index("sScreenshotLayout_E2ScarYes"), names.index("sScreenshotLayout_E1HeraldCtl"))


if __name__ == "__main__":
    unittest.main()
