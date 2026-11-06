"""INF13: Gravekeeper's Nobleman and Overflowing Treasure converted to skeleton rows (their legacy files removed); Crimson Blader
DEFERRED (no row, legacy kept). The Nobleman's battle-destroy row uses the INF10 as_defender flag and a face-down Defense summon;
Overflowing Treasure uses SK_STAT_DELTA with pick, any_face and the HAND_COUNT amount (a2 bits 0x08 and 0x20). Layouts 525 to 534
(the INF13 block: the Nobleman probes, the Overflowing Treasure proofs and controls, the AI parity probe)."""
import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GEN = ROOT / "tools" / "generate_effect_scripts.py"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
EFFECT_EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
LEGACY_NOBLEMAN_C = ROOT / "src_custom" / "activated_effects" / "gravekeepers_nobleman.c"
LEGACY_NOBLEMAN_H = ROOT / "include" / "gravekeepers_nobleman.h"
LEGACY_OVERFLOW_C = ROOT / "src_custom" / "spell_effects" / "overflowing_treasure.c"
LEGACY_CRIMSON_C = ROOT / "src_custom" / "activated_effects" / "crimson_blader.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
VRAINS = ROOT / "documentation" / "card_streamlining" / "vrains_research_status.json"
ZEXAL = ROOT / "documentation" / "card_streamlining" / "zexal_research_status.json"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
DOC = ROOT / "documentation" / "effect-data-system.md"

INF13_LAYOUTS = (
    "INF13NobleDefYes", "INF13NobleDefNo", "INF13NobleAttackerCtl", "INF13NobleNonGkCtl",
    "INF13OverflowYes", "INF13OverflowOurOnly", "INF13OverflowAiOnly", "INF13OverflowFaceDown",
    "INF13OverflowNoTarget", "INF13OverflowAi",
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


class _NoFilters:
    """Stands in for the generator's FilterTable: every filter gets index 0 (the rejections fire before the index is used)."""

    def index_for(self, _filter, _card):
        return 0


class Nobleman(unittest.TestCase):
    def test_row_is_the_defender_battle_destroy_summon(self):
        rows = _rows("GRAVEKEEPERS_NOBLEMAN")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual(row["trigger"], "ON_BATTLE_DESTROYED")
        self.assertIs(row.get("optional"), True)
        self.assertIs(row.get("as_defender"), True)
        self.assertEqual(len(row["steps"]), 1)
        step = row["steps"][0]
        self.assertEqual(step["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual((step["from"], step["count"], step["pick"], step["position"]), ("DECK", 1, True, "FACE_DOWN_DEFENSE"))
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "name_contains": "Gravekeeper's", "except_self_name": True})

    def test_generated_row_carries_the_defender_bit(self):
        table = _read(TABLE_INC)
        self.assertIn("EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF", table)
        self.assertIn("EFFECT_SUMMON_POS_FACE_DOWN_DEFENSE", table)

    def test_as_defender_is_refused_on_other_triggers(self):
        gen = _load_generator()
        with self.assertRaises(SystemExit):
            gen._as_defender_check({"as_defender": True}, "ON_DESTROYED", "t")

    def test_legacy_removed(self):
        self.assertFalse(LEGACY_NOBLEMAN_C.exists())
        self.assertFalse(LEGACY_NOBLEMAN_H.exists())
        self.assertNotIn("GravekeepersNobleman_EnsureInit", _read(EFFECT_EVENTS_C))
        self.assertNotIn("GRAVEKEEPERS_NOBLEMAN", _read(MONSTER_HOOKS_C))
        for path in (ROOT / "src_custom", ROOT / "include"):
            for f in path.rglob("*.[ch]"):
                if "generated" in f.parts or "debug" in f.parts:
                    continue
                self.assertNotIn("gravekeepers_nobleman.h", _read(f), f)

    def test_record_converted(self):
        rec = _record(VRAINS, "GRAVEKEEPERS_NOBLEMAN")
        self.assertEqual((rec["status"], rec["batch"]), ("CONVERTED", "INF13"))
        self.assertIn("INF13", rec["inf13_reason"])

    def test_notes_cover_the_row(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([n["entry"] for n in notes["GRAVEKEEPERS_NOBLEMAN"]], ["ON_BATTLE_DESTROYED"])


class OverflowingTreasure(unittest.TestCase):
    def test_row_is_one_shot_atk_pick_with_hand_count(self):
        rows = _rows("OVERFLOWING_TREASURE")
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0]["kind"], "SPELL")
        self.assertEqual(rows[0]["trigger"], "ACTIVATE")
        step = rows[0]["steps"][0]
        self.assertEqual(step["op"], "SK_STAT_DELTA")
        self.assertEqual(step["stat"], "ATK")  # the text says ATK only (the legacy also boosted DEF)
        self.assertEqual(step["amount"], {"from": "HAND_COUNT", "mul": 500})
        self.assertEqual(step["mode"], "UNTIL_EOT")
        self.assertEqual(step["who"], "SELF")
        self.assertIs(step["pick"], True)
        self.assertIs(step["any_face"], True)

    def test_generated_row_encoding(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_STAT_DELTA, EFFECT_WHO_SELF, EFFECT_STAT_DELTA_ATK | EFFECT_STAT_DELTA_UNTIL_EOT, "
                      "EFFECT_STAT_DELTA_PICK | EFFECT_STAT_DELTA_PICK_ANY_FACE | EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT, 500, 1 },",
                      table)

    def test_header_bits(self):
        header = _read(SKELETON_H)
        self.assertIn("#define EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT 0x20", header)
        self.assertIn("#define EFFECT_STAT_DELTA_PICK_ANY_FACE 0x08", header)
        # the existing bits keep their values
        self.assertIn("#define EFFECT_STAT_DELTA_PICK    0x04", header)
        self.assertIn("#define EFFECT_STAT_DELTA_UNTIL_OPP_END 0x08", header)
        self.assertIn("#define EFFECT_STAT_DELTA_PER_FACE_UP    0x20", header)

    def test_runtime_guards_the_shared_bits(self):
        ops = _read(SKELETON_OPS)
        # UNTIL_OPP_END is read only without PICK (0x08 is PICK_ANY_FACE with PICK)
        self.assertIn("(step->a2 & EFFECT_STAT_DELTA_PICK) == 0", ops)
        self.assertIn("if (step != NULL && (step->a2 & EFFECT_STAT_DELTA_PICK) && (step->a2 & EFFECT_STAT_DELTA_PICK_ANY_FACE))", ops)
        self.assertIn("EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT) {", ops)

    def test_generator_accepts_only_the_pick_form(self):
        gen = _load_generator()
        base = {"op": "SK_STAT_DELTA", "stat": "ATK", "amount": {"from": "HAND_COUNT", "mul": 500}, "mode": "UNTIL_EOT", "pick": True}
        a0, a1, a2, s0, _ = gen._stat_delta_args(dict(base), "OVERFLOWING_TREASURE", _NoFilters(), "ACTIVATE")
        self.assertEqual((a2, s0), ("EFFECT_STAT_DELTA_PICK | EFFECT_STAT_DELTA_AMOUNT_HAND_COUNT", "500"))
        bad = [
            {**base, "pick": False},
            {**base, "mode": "LASTING"},
            {**base, "per": {"who": "BOTH", "zone": "HAND"}},
            {**base, "this_card": True},
            {k: v for k, v in base.items() if k != "pick"} | {"any_face": True},
            {**base, "amount": {"from": "HAND_COUNT", "mul": 501}},
        ]
        for step in bad:
            with self.subTest(step=step), self.assertRaises(SystemExit):
                gen._stat_delta_args(dict(step), "OVERFLOWING_TREASURE", _NoFilters(), "ACTIVATE")

    def test_legacy_removed(self):
        self.assertFalse(LEGACY_OVERFLOW_C.exists())
        self.assertNotIn("OVERFLOWING_TREASURE", _read(DISPATCH_CASES))
        self.assertNotIn("EffectOVERFLOWING_TREASURE", _read(DISPATCH_DECLS))

    def test_record_converted(self):
        rec = _record(GX, "OVERFLOWING_TREASURE")
        self.assertEqual((rec["status"], rec["batch"]), ("CONVERTED", "INF13"))
        self.assertIn("DEF is no longer boosted", rec["inf13_reason"])

    def test_notes_cover_the_row(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertEqual([n["entry"] for n in notes["OVERFLOWING_TREASURE"]], ["ACTIVATE"])


class CrimsonBlader(unittest.TestCase):
    def test_no_row_and_legacy_kept(self):
        self.assertEqual(_rows("CRIMSON_BLADER"), [])
        self.assertTrue(LEGACY_CRIMSON_C.exists())

    def test_deferred_record_names_the_mutual_gap(self):
        rec = _record(ZEXAL, "CRIMSON_BLADER")
        self.assertEqual((rec["status"], rec["batch"]), ("DEFERRED", "INF13"))
        self.assertIn("MUTUAL", rec["inf13_reason"])
        self.assertIn("battle_damage_hooks.c", rec["inf13_reason"])

    def test_battle_emit_skips_the_mutual_case(self):
        hooks = _read(ROOT / "src_custom" / "battle_damage_hooks.c")
        self.assertRegex(hooks, r"if \(\(sActionData\.flags & 2\) == 0\)\s*EmitBattleDestroysFor\(DUEL_OPPONENT")
        self.assertRegex(hooks, r"if \(\(sActionData\.flags & 1\) == 0\)\s*EmitBattleDestroysFor\(DUEL_PLAYER")


class Layouts(unittest.TestCase):
    def test_declared_registered_and_titled(self):
        layouts = _read(LAYOUTS_C)
        header = _read(LAYOUTS_H)
        table = _read(TABLE)
        titles = _read(TITLES)
        for name in INF13_LAYOUTS:
            with self.subTest(name=name):
                self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts)
                self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
                self.assertIn(f"sScreenshotLayout_{name}, DUELIST_TRISTAN_092,", table)
                self.assertIn(f"sShot_Title_{name}[] APPEND_RODATA", titles)

    def test_table_entry_count(self):
        # INF13 appends 525 to 534 (10 layouts); the INF12 count of 524 is pinned in the other INF test files.
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", _read(TABLE))), 670)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF18 appends 581 to 596 (Zeradias, Harpie Queen, King of the Swamp, Tyranno Infinity, Ancient Gear, Flare Scarab)  #  # INF16 appends 553 to 564 (12 layouts: Power Filter, Shamanism, Sniper)  # INF14b appends 551 and 552 (2 layouts); INF14 appends 535 to 550 (16 layouts)

    def test_ai_backup_unchanged(self):
        # INF13 adds no game-state RAM (Crimson Blader stays on the legacy globals), so the AI-sim backup size is unchanged.
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x646", _read(AI_BACKUP_H))


class Docs(unittest.TestCase):
    def test_inf13_section(self):
        doc = _read(DOC)
        self.assertIn("## INF13 (", doc)
        self.assertIn("Crimson Blader DEFERRED", doc)


if __name__ == "__main__":
    unittest.main()
