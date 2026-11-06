"""INF14: Destiny Draw, Destiny HERO - Dunker, Cyber Laser Dragon, Gravekeeper's Stele and Oil converted to skeleton rows (their legacy
files and hooks removed). Two engine blocks: SK_DISCARD "ai": "FIRST_COLUMN" (the AI's automatic discard, first match by column) and
SK_ADD_FROM_GY "ignore_necrovalley" / "distinct_names" (a1 bits EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY 0x04 and _DISTINCT_NAMES 0x08;
the discard bit is EFFECT_DISCARD_AI_FIRST_COLUMN 0x04). Layouts 535 to 550 (the INF14 block; output /home/user/shots/inf14_N)."""
import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GEN = ROOT / "tools" / "generate_effect_scripts.py"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
CARD_DATA_INC = ROOT / "src_custom" / "generated" / "card_data_generated.inc"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
CODE_HOOKS_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
MONSTER_EFFECTS_H = ROOT / "include" / "constants" / "monster_effects.h"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
GATES_C = ROOT / "src_custom" / "generated" / "spell_activation_gates.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
VRAINS = ROOT / "documentation" / "card_streamlining" / "vrains_research_status.json"
ZEXAL = ROOT / "documentation" / "card_streamlining" / "zexal_research_status.json"
DOC = ROOT / "documentation" / "effect-data-system.md"

LEGACY_FILES = (
    ROOT / "src_custom" / "spell_effects" / "destiny_draw.c",
    ROOT / "src_custom" / "activated_effects" / "destiny_hero_dunker.c",
    ROOT / "src_custom" / "activated_effects" / "cyber_laser_dragon.c",
    ROOT / "include" / "cyber_laser_dragon.h",
    ROOT / "src_custom" / "spell_effects" / "gravekeepers_stele.c",
    ROOT / "src_custom" / "spell_effects" / "oil.c",
)
INF14_CARDS = ("DESTINY_DRAW", "DESTINY_HERO_DUNKER", "CYBER_LASER_DRAGON", "GRAVEKEEPERS_STELE", "OIL")
INF14_LAYOUTS = (
    "INF14DestinyDrawYes", "INF14DestinyDrawCtl", "INF14DunkerYes", "INF14DunkerOnce", "INF14LaserYes", "INF14LaserCtl",
    "INF14SteleNecro", "INF14SalvageNecroCtl", "INF14OilSameName", "INF14OilDistinct", "INF14OilMenu", "INF14SalvageNoNecro", "INF14LaserOnce",
    "INF14OilNecroRefused", "INF14OilFullHand", "INF14OilFourHandCtl",
)


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card):
    return [e for e in json.loads(_read(MANIFEST))["scripts"] if e.get("cardId") == card]


def _record(path, card):
    hits = [e for e in json.loads(_read(path))["cards"] if e.get("cardId") == card]
    assert len(hits) == 1, (card, len(hits))
    return hits[0]


def _load_generator():
    spec = importlib.util.spec_from_file_location("gen_effect_scripts", GEN)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


class Rows(unittest.TestCase):
    def test_destiny_draw_discards_a_destiny_hero_then_draws_two(self):
        rows = _rows("DESTINY_DRAW")
        self.assertEqual(len(rows), 1)
        self.assertEqual((rows[0]["kind"], rows[0]["trigger"]), ("SPELL", "ACTIVATE"))
        discard, draw = rows[0]["steps"]
        self.assertEqual(discard, {"op": "SK_DISCARD", "who": "SELF", "count": 1, "exact": True, "pick": True, "ai": "FIRST_COLUMN",
                                   "filter": {"card_kind": "MONSTER", "name_contains": "Destiny HERO"}})
        self.assertEqual(draw, {"op": "SK_DRAW", "who": "SELF", "count": 2})

    def test_dunker_is_an_ignition_discard_and_500_damage(self):
        rows = _rows("DESTINY_HERO_DUNKER")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "IGNITION")
        self.assertNotIn("opt", rows[0])  # IGNITION is once per turn by default (the legacy CanUseMonsterEffect)
        discard, damage = rows[0]["steps"]
        self.assertEqual(discard["ai"], "FIRST_COLUMN")
        self.assertEqual((discard["op"], discard["exact"], discard["pick"]), ("SK_DISCARD", True, True))
        self.assertEqual(damage, {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500})

    def test_laser_destroys_an_opponent_monster_with_printed_atk_or_def_2400(self):
        rows = _rows("CYBER_LASER_DRAGON")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["trigger"], "IGNITION")
        step = rows[0]["steps"][0]
        self.assertEqual((step["op"], step["who"], step["zone"], step["count"], step["pick"]),
                         ("SK_DESTROY", "OPP", "MONSTERS", 1, True))
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "face_up_only": True,
                                          "any_of": [{"card_kind": "MONSTER", "atk_min": 2400},
                                                     {"card_kind": "MONSTER", "def_min": 2400}]})

    def test_stele_adds_two_gravekeepers_and_ignores_necrovalley(self):
        rows = _rows("GRAVEKEEPERS_STELE")
        self.assertEqual(len(rows), 1)
        self.assertEqual((rows[0]["kind"], rows[0]["trigger"]), ("SPELL", "ACTIVATE"))
        step = rows[0]["steps"][0]
        self.assertEqual(step, {"op": "SK_ADD_FROM_GY", "count": 2, "pick": True, "exact": True, "ignore_necrovalley": True,
                                "filter": {"card_kind": "MONSTER", "name_contains": "Gravekeeper's"}})

    def test_oil_adds_up_to_two_distinct_names_once_per_turn(self):
        rows = _rows("OIL")
        self.assertEqual(len(rows), 1)
        self.assertEqual((rows[0]["kind"], rows[0]["trigger"], rows[0]["opt"]), ("SPELL", "ACTIVATE", True))
        step = rows[0]["steps"][0]
        self.assertEqual(step, {"op": "SK_ADD_FROM_GY", "count": 2, "pick": True, "distinct_names": True,
                                "filter": {"card_kind": "MONSTER", "attribute": "PYRO", "level_max": 4}})


class GeneratedEncodings(unittest.TestCase):
    def test_table_rows(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_DISCARD, EFFECT_WHO_SELF, ((0 | EFFECT_STEP_PICK) | EFFECT_DISCARD_AI_FIRST_COLUMN), 1, "
                      "EFFECT_STEP_EXACT,", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_ADD_FROM_GY, 0, ((0 | EFFECT_STEP_PICK) | EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY), 2, "
                      "EFFECT_STEP_EXACT,", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_ADD_FROM_GY, 0, ((0 | EFFECT_STEP_PICK) | EFFECT_ADD_FROM_GY_DISTINCT_NAMES), 2, 0,", table)

    def test_header_bits(self):
        header = _read(SKELETON_H)
        self.assertIn("#define EFFECT_DISCARD_AI_FIRST_COLUMN 0x04", header)
        self.assertIn("#define EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY 0x04", header)
        self.assertIn("#define EFFECT_ADD_FROM_GY_DISTINCT_NAMES     0x08", header)

    def test_runtime_reads_the_bits(self):
        ops = _read(SKELETON_OPS)
        self.assertIn("step->a1 & EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY", ops)
        self.assertIn("(step->a1 & EFFECT_ADD_FROM_GY_DISTINCT_NAMES) != 0", ops)
        self.assertIn("(step->a1 & EFFECT_DISCARD_AI_FIRST_COLUMN) != 0", ops)
        self.assertIn("SharesNameWithTaken", ops)
        self.assertIn("Duel_CardsShareName", _read(DUEL_HELPERS_C))
        self.assertIn("u8 Duel_CardsShareName(u16 a, u16 b);", _read(DUEL_HELPERS_H))

    def test_card_data_only_cyber_laser_changes(self):
        cards = json.loads(_read(CARD_MANIFEST))["cards"]
        laser = [c for c in cards if c.get("card_const") == "CYBER_LASER_DRAGON"]
        self.assertEqual(len(laser), 1)
        self.assertEqual(laser[0]["monsterEffect"], 0)


class Generator(unittest.TestCase):
    def test_ai_refused_without_a_picked_self_discard(self):
        gen = _load_generator()
        with self.assertRaises(SystemExit):
            gen._discard_ai_a1({"ai": "FIRST_COLUMN", "who": "SELF", "count": 1}, "0", "t")
        with self.assertRaises(SystemExit):
            gen._discard_ai_a1({"ai": "FIRST_COLUMN", "pick": True, "who": "OPP", "count": 1}, "0", "t")
        with self.assertRaises(SystemExit):
            gen._discard_ai_a1({"ai": "LOWEST_ATK", "pick": True, "who": "SELF", "count": 1}, "0", "t")

    def test_ai_renders_the_discard_bit(self):
        gen = _load_generator()
        self.assertEqual(gen._discard_ai_a1({"ai": "FIRST_COLUMN", "pick": True, "who": "SELF", "count": 1}, "(0 | EFFECT_STEP_PICK)",
                                            "t"), "((0 | EFFECT_STEP_PICK) | EFFECT_DISCARD_AI_FIRST_COLUMN)")

    def test_distinct_names_needs_pick_and_ignore_needs_true(self):
        gen = _load_generator()
        with self.assertRaises(SystemExit):
            gen._add_from_gy_flags({"distinct_names": True}, "0", "t")
        with self.assertRaises(SystemExit):
            gen._add_from_gy_flags({"ignore_necrovalley": False}, "0", "t")
        self.assertEqual(gen._add_from_gy_flags({"ignore_necrovalley": True}, "0", "t"),
                         "(0 | EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY)")
        self.assertEqual(gen._add_from_gy_flags({"distinct_names": True, "pick": True}, "0", "t"),
                         "(0 | EFFECT_ADD_FROM_GY_DISTINCT_NAMES)")


class GraveyardAddGate(unittest.TestCase):
    """INF14 revision: the SK_ADD_FROM_GY activation gate refuses under Necrovalley (unless ignore_necrovalley) and, for a non-exact add,
    with no empty hand slot (a hand card sent by an earlier SK_DISCARD / SK_DISCARD_SELF of the entry counts as a free slot)."""

    def test_gate_clauses(self):
        ops = _read(SKELETON_OPS)
        self.assertIn("!(plain.a1 & EFFECT_ADD_FROM_GY_IGNORE_NECROVALLEY) && Necrovalley_BlocksGraveyardMove()", ops)
        self.assertIn("return CountZonesFor(controller, EFFECT_ZONE_GRAVEYARD, plain.filter, run, 0) > 0\n        && (handFreed || CountEmptyHandZones(controller) >= 1);", ops)
        self.assertIn("EffectSkeleton_StepFreesHand", _read(ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"))


class HandOverflow(unittest.TestCase):
    """INF14 revision 2: a full hand refuses an add (Duel_AddCardIdToHand no longer writes slot 0), and a non-exact Graveyard add
    takes no more cards than there are empty hand slots (AddChosenFromGraveyard caps the picks)."""

    def test_add_refuses_an_occupied_slot(self):
        text = _read(DUEL_HELPERS_C)
        self.assertIn("if (handSlot == NULL || handSlot->id != CARD_NONE)\n    return DUEL_ACTION_NO_ZONE;", text)

    def test_graveyard_add_caps_picks_at_the_room(self):
        self.assertIn("if (!exact && limit > CountEmptyHandZones(controller))", _read(SKELETON_OPS))


class Legacy(unittest.TestCase):
    def test_legacy_files_removed(self):
        for path in LEGACY_FILES:
            self.assertFalse(path.exists(), str(path))

    def test_hooks_and_dispatch_no_longer_name_the_cards(self):
        for path in (MONSTER_HOOKS_C, CODE_HOOKS_C):
            text = _read(path)
            self.assertNotIn("CYBER_LASER_DRAGON_TARGET", text)
            self.assertNotIn("CanActivateCYBER_LASER_DRAGON", text)
            self.assertNotIn("DESTINY_HERO_DUNKER", text)
            self.assertNotIn("cyber_laser_dragon.h", text)
        self.assertNotIn("CanActivateDESTINY_DRAW", _read(GATES_C))
        self.assertNotIn("CanActivateOIL", _read(GATES_C))
        self.assertNotIn("EffectDESTINY_DRAW", _read(DISPATCH_CASES))
        self.assertNotIn("EffectOIL", _read(DISPATCH_DECLS))
        self.assertNotIn("EffectGRAVEKEEPERS_STELE", _read(DISPATCH_DECLS))

    def test_monster_effect_slot_kept(self):
        text = _read(MONSTER_EFFECTS_H)
        self.assertIn("MONSTER_EFFECT_UNUSED_CYBER_LASER_DRAGON", text)
        self.assertNotRegex(text, r"\n  MONSTER_EFFECT_CYBER_LASER_DRAGON,")

    def test_tally_has_no_inf14_rows(self):
        tally = _read(TALLY)
        for name in ("destiny_draw.c", "destiny_hero_dunker.c", "gravekeepers_stele.c", "oil.c"):
            self.assertNotIn(name, tally)
        total = re.search(r"^- `(\d+)` effects$", tally, re.M)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(int(total.group(1)), len(rows))
        self.assertEqual(len(rows), 678)  # INF20: Disk Commander row dropped  # INF18: Zeradias row dropped  # INF13 704 - four rows (Cyber Laser had no tally row); INF16: Power Filter, Shamanism and Sniper rows dropped (700 -> 697)


class Records(unittest.TestCase):
    def test_records_converted_in_batch_inf14(self):
        for path, card in ((GX, "DESTINY_DRAW"), (VRAINS, "DESTINY_HERO_DUNKER"), (GX, "CYBER_LASER_DRAGON"),
                           (GX, "GRAVEKEEPERS_STELE"), (ZEXAL, "OIL")):
            rec = _record(path, card)
            self.assertEqual((rec["status"], rec["batch"]), ("CONVERTED", "INF14"), card)
            self.assertIn("INF14", rec["inf14_reason"], card)

    def test_notes_cover_the_rows(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([n["entry"] for n in notes["DESTINY_DRAW"]], ["ACTIVATE"])
        self.assertEqual([n["entry"] for n in notes["DESTINY_HERO_DUNKER"]], ["IGNITION"])
        self.assertEqual([n["entry"] for n in notes["CYBER_LASER_DRAGON"]], ["IGNITION"])
        self.assertEqual([n["entry"] for n in notes["GRAVEKEEPERS_STELE"]], ["ACTIVATE"])
        self.assertEqual([n["entry"] for n in notes["OIL"]], ["ACTIVATE"])


class Layouts(unittest.TestCase):
    def test_layouts_are_registered_after_534(self):
        table = _read(TABLE)
        titles = _read(TITLES)
        header = _read(LAYOUTS_H)
        c_file = _read(LAYOUTS_C)
        for name in INF14_LAYOUTS:
            self.assertIn(f"sScreenshotLayout_{name}", table, name)
            self.assertIn(f"sShot_Title_{name}", titles, name)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header, name)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", c_file, name)
        self.assertEqual(table.count("MECHANICS_TUTORIAL_ENTRY("), 662)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF18 appends 581 to 596 (Zeradias, Harpie Queen, King of the Swamp, Tyranno Infinity, Ancient Gear, Flare Scarab)  # INF16 appends 553 to 564


class Docs(unittest.TestCase):
    def test_doc_section(self):
        self.assertIn("## INF14", _read(DOC))


if __name__ == "__main__":
    unittest.main()
