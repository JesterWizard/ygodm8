"""DT4 (the designer decision "make the cards match their text"): Blowback Dragon (IGNITION, once per turn: SK_SELECT on any card the
opponent controls, SK_COIN with three tosses and heads_min 2, SK_DESTROY target LAST_CARD) and R - Righteous Justice (ACTIVATE Spell:
SK_DESTROY pick with count FILTER_COUNT, one pick per face-up Elemental HERO) converted. Their legacy files are deleted. Layouts 677 to
688 are the DT4 proofs (src_custom/debug/debug_menu_screenshot_layouts.c, the DT4 block)."""

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST_SCRIPTS = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
CARD_DATA_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
CARD_DATA_GEN = ROOT / "src_custom" / "generated" / "card_data_generated.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
MONSTER_EFFECTS_H = ROOT / "include" / "constants" / "monster_effects.h"
AI_SIM_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
EFFECT_SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
DOC = ROOT / "documentation" / "effect-data-system.md"

LEGACY_GONE = (
    "src_custom/activated_effects/blowback_dragon.c",
    "include/blowback_dragon.h",
    "src_custom/spell_effects/r_righteous_justice.c",
    "include/r_righteous_justice.h",
)
DT4_LAYOUTS = ("DT4BlowWW", "DT4BlowSet", "DT4BlowCtl", "DT4BlowOnce", "DT4BlowNoTgt", "DT4RJ2H3", "DT4RJ0H",
               "DT4RJ2H1", "DT4RJ1H0", "DT4BlowCup", "DT4BlowCupSet", "DT4RJAi")


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card_id):
    rows = []
    for line in _read(MANIFEST_SCRIPTS).split("\n"):
        if f'"cardId": "{card_id}"' in line:
            rows.append(json.loads(line.strip().rstrip(",")))
    return rows


def _gx_record(card_id):
    data = json.loads(_read(GX))
    matches = [item for item in data["cards"] if item.get("cardId") == card_id]
    assert len(matches) == 1, card_id
    return matches[0]


class BlowbackRow(unittest.TestCase):
    def test_row_is_ignition_once_per_turn_with_select_coin_and_destroy(self):
        rows = _rows("BLOWBACK_DRAGON")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["trigger"], row["opt"]), ("IGNITION", True))
        self.assertEqual(row["steps"], [
            {"op": "SK_SELECT", "who": "OPP", "zone": "FIELD", "pick": True, "filter": {"card_kind": "ANY"}},
            {"op": "SK_COIN", "tosses": 3, "heads_min": 2, "heads": 1, "tails": 0},
            {"op": "SK_DESTROY", "target": "LAST_CARD"},
        ])

    def test_table_rows_are_verbatim(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_SELECT, EFFECT_WHO_OPP, (EFFECT_ZONE_FIELD | EFFECT_STEP_PICK), 0, 0, 0 },", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_COIN, 0, 0, 2, 3, 0 },", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_DESTROY, 0, 0, 0, EFFECT_STEP_LAST_TARGET, 0 },", table)

    def test_registry_row_is_activated_opt(self):
        reg = _read(REGISTRY_INC)
        start = reg.index("    BLOWBACK_DRAGON,\n")
        block = reg[start - 40:start + 400]
        self.assertIn("EFFECT_KIND_ACTIVATED", block)
        self.assertIn("EFFECT_FLAG_OPT", block)

    def test_card_data_monster_effect_is_zero(self):
        card = [c for c in _walk_cards(json.loads(_read(CARD_DATA_MANIFEST))) if c.get("card_const") == "BLOWBACK_DRAGON"]
        self.assertEqual(len(card), 1)
        self.assertEqual(card[0]["monsterEffect"], 0)

    def test_monster_effect_slot_is_kept_as_unused(self):
        text = _read(MONSTER_EFFECTS_H)
        self.assertIn("MONSTER_EFFECT_UNUSED_BLOWBACK_DRAGON", text)
        self.assertNotIn("  MONSTER_EFFECT_BLOWBACK_DRAGON,", text)


def _walk_cards(obj):
    if isinstance(obj, dict):
        if "card_const" in obj:
            yield obj
        for v in obj.values():
            yield from _walk_cards(v)
    elif isinstance(obj, list):
        for v in obj:
            yield from _walk_cards(v)


class RighteousJusticeRow(unittest.TestCase):
    def test_row_is_spell_activate_with_filter_count_pick(self):
        rows = _rows("R_RIGHTEOUS_JUSTICE")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["kind"], row["trigger"]), ("SPELL", "ACTIVATE"))
        self.assertEqual(row["steps"], [{
            "op": "SK_DESTROY", "who": "BOTH", "zone": "SPELL_TRAP", "pick": True, "count": "FILTER_COUNT",
            "count_filter": {"card_kind": "MONSTER", "face_up_only": True, "name_contains": "Elemental HERO"},
            "filter": {"card_kind": "SPELL_OR_TRAP", "exclude_self": True},
        }])

    def test_table_row_is_verbatim(self):
        self.assertIn("{ EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_BOTH, (EFFECT_ZONE_SPELL_TRAP | EFFECT_STEP_PICK), EFFECT_COUNT_FILTER, 0, 64, 82 },",
                      _read(TABLE_INC))

    def test_engine_constants_and_pick_loop(self):
        skel = _read(SKELETON_H)
        self.assertIn("#define EFFECT_COUNT_FILTER 0xFA", skel)
        self.assertIn("#define EFFECT_STEP_LAST_TARGET 0x20", skel)
        ops = _read(OPS_C)
        self.assertIn("static enum DuelActionResult DestroyPickFilterCount(", ops)
        self.assertIn("if (wantsPick && step->a2 == EFFECT_COUNT_FILTER)", ops)
        self.assertIn("result = PickOneField(SK_ACT_DESTROY, (u8)(step->a1 & EFFECT_STEP_A1_MASK), askPlayer, step, run);", ops)

    def test_card_data_and_legacy_removed(self):
        for rel in LEGACY_GONE:
            self.assertFalse((ROOT / rel).exists(), rel)
        dispatch = _read(ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc")
        self.assertNotIn("EffectRRighteousJustice", dispatch)
        self.assertNotIn("CanActivateRRighteousJustice", _read(ROOT / "src_custom" / "code_8043EF4_hooks.c"))


class CoinAndSelectEngine(unittest.TestCase):
    def test_multi_toss_runner_and_popups(self):
        text = _read(EFFECT_SCRIPTS_C)
        self.assertIn("static u8 MultiTossHeadsEnough(const struct EffectRunCtx *run, u8 tosses, u8 needHeads)", text)
        self.assertIn("if (script->steps[i].s0 > 1) {", text)
        self.assertIn("ArcanaForce_AnnounceCoinResult(run->cardId, roll == 0);", text)
        self.assertIn('#include "ai_sim.h"', text)

    def test_single_toss_path_unchanged(self):
        text = _read(EFFECT_SCRIPTS_C)
        self.assertIn("tailsRoll = RandRangeU8(0, 1);", text)

    def test_select_zone_and_last_card_destroy(self):
        ops = _read(OPS_C)
        self.assertIn("static u8 SelectZoneOk(const struct EffectScriptStep *step)", ops)
        self.assertIn("return SelectZoneKind(step) == EFFECT_ZONE_FIELD ? 0 : SK_SELECT_FLAGS;", ops)
        self.assertIn("snap.zone = zone;", ops)
        self.assertIn("static enum DuelActionResult DestroyLastCardTarget(const struct EffectRunCtx *run)", ops)
        self.assertIn("if (step->s0 & EFFECT_STEP_LAST_TARGET)", ops)
        self.assertIn("if (plain.s0 & EFFECT_STEP_LAST_TARGET)\n      return TRUE;", ops)

    def test_generator_keys_and_refusals(self):
        text = _read(GENERATOR)
        self.assertIn('"zones": {"MONSTERS", "FIELD"}', text)
        self.assertIn('{"op", "heads", "tails", "tosses", "heads_min"}', text)
        self.assertIn("tosses must be an integer", text)
        self.assertIn("heads_min needs tosses above 1", text)
        self.assertIn("needs an SK_SELECT before it (the card it destroys)", text)
        self.assertIn("count {FILTER_COUNT} needs pick true", text)
        self.assertIn("an SK_DESTROY count must be below {FILTER_COUNT_VALUE}", text)

    def test_ram_backup_size_unchanged(self):
        self.assertIn("0x6BF", _read(AI_SIM_BACKUP_H))


class Bookkeeping(unittest.TestCase):
    def test_tally_is_673_and_rows_gone(self):
        tally = _read(TALLY)
        self.assertIn("- `666` effects", tally)
        self.assertNotIn("Blowback Dragon", tally)
        self.assertNotIn("R Righteous Justice", tally)

    def test_research_records_converted_in_dt4(self):
        for cid in ("BLOWBACK_DRAGON", "R_RIGHTEOUS_JUSTICE"):
            record = _gx_record(cid)
            self.assertEqual((record["status"], record["batch"]), ("CONVERTED", "DT4"), cid)
            self.assertTrue(record["dt4_reason"].startswith("DT4 (the decision"), cid)

    def test_notes_exist(self):
        notes = json.loads(_read(NOTES))
        self.assertIn("BLOWBACK_DRAGON", notes)
        self.assertIn("R_RIGHTEOUS_JUSTICE", notes)

    def test_doc_section_exists(self):
        self.assertIn("## DT4 (the designer decision", _read(DOC))


class Layouts(unittest.TestCase):
    def test_declared_registered_and_titled(self):
        decl = _read(LAYOUTS_H)
        layouts = _read(LAYOUTS_C)
        mech = _read(MECH_TABLE)
        titles = _read(MECH_SCRIPTS)
        for name in DT4_LAYOUTS:
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", decl, name)
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, ", mech, name)
            self.assertIn(f"sShot_Title_{name}[]", titles, name)
        self.assertIn("/* DT4 BEGIN (layouts 677+) */", layouts)
        self.assertIn("/* DT4 END */", layouts)


if __name__ == "__main__":
    unittest.main()
