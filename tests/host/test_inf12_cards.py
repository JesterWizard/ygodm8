"""INF12: SK_CHOICE (a two-branch choose-one op, modelled on SK_COIN) and Poison of the Old Man converted to it; its legacy file
is removed. Gravekeeper's Nobleman stays DEFERRED (no row, legacy kept; the AI never destroyed it as the defender in the
emulator). Layouts 518 to 524 (the INF12 block: the Poison proofs and the Nobleman probes)."""
import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GEN = ROOT / "tools" / "generate_effect_scripts.py"
ENUM_H = ROOT / "include" / "effect_scripts.h"
RUNNER_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
GATE_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
OPTIONAL_C = ROOT / "src_custom" / "effect_system" / "effect_optional.c"
OPTIONAL_H = ROOT / "include" / "effect_optional.h"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
LEGACY_POISON = ROOT / "src_custom" / "spell_effects" / "poison_of_the_old_man.c"
LEGACY_NOBLEMAN = ROOT / "src_custom" / "activated_effects" / "gravekeepers_nobleman.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
VRAINS = ROOT / "documentation" / "card_streamlining" / "vrains_research_status.json"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
DOC = ROOT / "documentation" / "effect-data-system.md"


def _read(path):
    return path.read_text(encoding="utf-8")


def _load_generator():
    spec = importlib.util.spec_from_file_location("gen_effect_scripts", GEN)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def _rows(card):
    return [e for e in json.loads(_read(MANIFEST))["scripts"] if e.get("cardId") == card]


def _record(path, card):
    hits = [e for e in json.loads(_read(path))["cards"] if e.get("cardId") == card]
    assert len(hits) == 1, (card, len(hits))
    return hits[0]


class EnumAndGenerator(unittest.TestCase):
    def test_sk_choice_is_appended_after_set_from_deck(self):
        enum = _read(ENUM_H)
        self.assertRegex(enum, re.compile(r"EFFECT_SCRIPT_SK_SET_FROM_DECK,\s*/\*.*?\*/\s*EFFECT_SCRIPT_SK_CHOICE,[\s\S]*?EFFECT_SCRIPT_SK_SELECT,[\s\S]*?EFFECT_SCRIPT_SK_NO_EFFECT_DAMAGE_THIS_TURN\s*\n\};", re.S))

    def test_generator_maps_the_op_and_its_keys(self):
        gen = _load_generator()
        self.assertEqual(gen.OP_ENUM["SK_CHOICE"], "EFFECT_SCRIPT_SK_CHOICE")
        self.assertEqual(gen._choice_branch_counts({"op": "SK_CHOICE", "ai_branch": 2}, "t"), (1, 1, 2))
        self.assertIn('"SK_CHOICE": {"keys": {"first", "second", "ai_branch"}', _read(GEN))

    def test_generator_check_has_choice_samples(self):
        self.assertIn("CHOICE_SAMPLES", _read(GEN))
        self.assertIn("CHOICE_REJECTS", _read(GEN))
        self.assertIn("SK_CHOICE branches ok", _read(GEN))

    def test_poison_row_encoding(self):
        # a0 = second (1), a1 = first - 1 (0), a2 = ai_branch (2)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHOICE, 1, 0, 2, 0, 0 }", _read(TABLE_INC))


class PoisonRow(unittest.TestCase):
    def test_manifest_row(self):
        rows = _rows("POISON_OF_THE_OLD_MAN")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["kind"], row["trigger"]), ("SPELL", "ACTIVATE"))
        self.assertEqual(row["steps"], [
            {"op": "SK_CHOICE", "first": 1, "second": 1, "ai_branch": 2},
            {"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1200},
            {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -800},
        ])

    def test_generated_steps_and_show_text(self):
        text = _read(TABLE_INC)
        block = text[text.index("sPOISON_OF_THE_OLD_MANSteps[]"):]
        block = block[:block.index("};")]
        self.assertIn("EFFECT_SCRIPT_SHOW_TEXT", block)
        self.assertIn("{ EFFECT_SCRIPT_SK_CHOICE, 1, 0, 2, 0, 0 }", block)
        self.assertLess(block.index("EFFECT_SCRIPT_SK_CHOICE"), block.index("EFFECT_SCRIPT_SK_DESTROY_SELF") if
                        "EFFECT_SCRIPT_SK_DESTROY_SELF" in block else block.index("EFFECT_SCRIPT_END"))

    def test_note_present(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertIn("POISON_OF_THE_OLD_MAN", notes)

    def test_legacy_removed_everywhere(self):
        self.assertFalse(LEGACY_POISON.exists())
        self.assertNotIn("POISON_OF_THE_OLD_MAN", _read(DISPATCH_CASES))
        self.assertNotIn("EffectPOISON_OF_THE_OLD_MAN", _read(DISPATCH_DECLS))
        self.assertNotIn("EffectPOISON_OF_THE_OLD_MAN", _read(DISPATCH_CASES))

    def test_tally_is_704_without_poison(self):  # INF13: 706 -> 704 (Overflowing Treasure, Nobleman)
        text = _read(TALLY)
        self.assertIn("- `665` effects", text)  # INF16: Power Filter, Amazoness Shamanism and Evil HERO Infernal Sniper rows dropped (700 -> 697)  # INF14: Destiny Draw, Dunker, Stele and Oil rows dropped (704 -> 700)  # INF13: Overflowing Treasure and Gravekeepers Nobleman rows dropped (706 -> 704)
        self.assertNotIn("poison_of_the_old_man.c", text)

    def test_popup_text_unchanged(self):
        data = json.loads(_read(ROOT / "tools" / "card_data_manifest.json"))
        card = [c for c in data["cards"] if c.get("card_const") == "POISON_OF_THE_OLD_MAN"][0]
        self.assertEqual(card["effect_texts"]["popup_1"],
                         "Activate 1 of these effects: Gain 1200 LP or inflict 800 damage to your opponent.")


class Runtime(unittest.TestCase):
    def test_runner_has_the_choice_branch(self):
        text = _read(RUNNER_C)
        self.assertIn("if (script->steps[i].op == EFFECT_SCRIPT_SK_CHOICE)", text)
        self.assertIn("EffectChoice_PickBranch(run, script->steps[i].a2)", text)
        self.assertIn("#include \"effect_optional.h\"", text)

    def test_gate_reads_choice_as_coin(self):
        text = _read(GATE_C)
        self.assertIn("script->steps[i].op == EFFECT_SCRIPT_SK_CHOICE", text)

    def test_prompt_and_declaration(self):
        text = _read(OPTIONAL_C)
        self.assertIn('"Choose 1 effect:#0  1st effect#0  2nd effect"', text)
        self.assertIn("u8 EffectChoice_PickBranch(const struct EffectRunCtx *run, u8 aiBranch)", text)
        self.assertIn("gHideEffectText", text.split("EffectChoice_PickBranch(const")[1][:300])
        self.assertIn("u8 EffectChoice_PickBranch(const struct EffectRunCtx *run, u8 aiBranch);", _read(OPTIONAL_H))

    def test_skeleton_ops_list_still_excludes_branch_ops(self):
        text = _read(ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c")
        self.assertNotIn("EFFECT_SCRIPT_SK_CHOICE)", text)

    def test_ai_sim_backup_unchanged(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(AI_BACKUP_H))


class Nobleman(unittest.TestCase):
    def test_no_row_and_legacy_kept(self):
        # INF13: the Nobleman row exists and its legacy is removed (pin-only update; the INF12 expectation is superseded).
        self.assertEqual(len(_rows("GRAVEKEEPERS_NOBLEMAN")), 1)
        self.assertFalse(LEGACY_NOBLEMAN.exists())
        self.assertFalse((ROOT / "include" / "gravekeepers_nobleman.h").exists())

    def test_research_record_deferred(self):
        # INF13: the Nobleman is converted (pin-only: was DEFERRED with an inf12_reason in INF12).
        rec = _record(VRAINS, "GRAVEKEEPERS_NOBLEMAN")
        self.assertEqual(rec["status"], "CONVERTED")
        self.assertIn("INF13", rec.get("inf13_reason", ""))


class Records(unittest.TestCase):
    def test_poison_converted_in_gx(self):
        rec = _record(GX, "POISON_OF_THE_OLD_MAN")
        self.assertEqual(rec["status"], "CONVERTED")
        self.assertEqual(rec["batch"], "INF12")
        self.assertIn("inf12_reason", rec)


class Layouts(unittest.TestCase):
    NAMES = ["INF12PoisonYes", "INF12PoisonSecond", "INF12PoisonCtl", "INF12PoisonAi",
             "INF12NobleFaceUpDef", "INF12KuribohSetDef", "INF12NobleAtkPos"]

    def test_layouts_518_to_524_declared_and_registered(self):
        c = _read(LAYOUTS_C)
        h = _read(LAYOUTS_H)
        table = _read(TABLE)
        titles = _read(TITLES)
        for name in self.NAMES:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", c)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", h)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, DUELIST_TRISTAN_092,", table)
            self.assertIn(f"static const u8 sShot_Title_{name}[] APPEND_RODATA", titles)

    def test_table_entry_count(self):
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", _read(TABLE))), 743)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF18 appends 581 to 596 (Zeradias, Harpie Queen, King of the Swamp, Tyranno Infinity, Ancient Gear, Flare Scarab)  #  # INF16 appends 553 to 564 (12 layouts: Power Filter, Shamanism, Sniper)  # INF14b appends 551 and 552 (2 layouts); INF14 appends 535 to 550 (16 layouts)  # INF13 appends 525 to 534 (10 layouts)


class Docs(unittest.TestCase):
    def test_inf12_section_and_op_row(self):
        doc = _read(DOC)
        self.assertIn("## INF12 (SK_CHOICE built; Poison of the Old Man converted;", doc)
        self.assertIn("| `SK_CHOICE` (INF12) |", doc)


if __name__ == "__main__":
    unittest.main()
