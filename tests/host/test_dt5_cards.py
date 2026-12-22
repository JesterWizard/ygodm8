"""DT5 (the designer decision "make the cards match their text"). Arcana Force XIX - The Sun is converted: a HAND_IGNITION Special
Summon (SK_REQUIRE card_on_field_filter, either field, the coin_tossing id set) and an ON_SUMMON coin (heads: Set a coin Spell from the
Deck; tails: destroy the Spell & Trap cards on both sides). The new SK_REQUIRE kind EFFECT_REQ_CARD_ON_FIELD_FILTER is the engine block.
Its legacy file is deleted. CYBER_KIRIN, SOUL_LEVY, TURBO_BOOSTER and DE_SYNCHRO are DEFERRED (IMPORTANT RULE): no rows, legacy kept.
Layouts 689 to 692 are the DT5 proofs (src_custom/debug/debug_menu_screenshot_layouts.c, the DT5 block)."""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST_SCRIPTS = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
AI_SIM_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
DOC = ROOT / "documentation" / "effect-data-system.md"

LEGACY_GONE = (
    "src_custom/activated_effects/arcana_force_xix_the_sun.c",
    "src_custom/activated_effects/turbo_booster.c",  # DT8a converted TURBO_BOOSTER (its legacy file is gone)
    "src_custom/spell_effects/de_synchro.c",  # DT8b converted DE_SYNCHRO (its legacy file is gone)
)
LEGACY_KEPT = ()  # DT9 converted CYBER_KIRIN (its legacy stub is deleted; was: src_custom/permanent_effects/cyber_kirin.c)
DEFERRED = ()  # DT6 converted SOUL_LEVY; DT8a converted TURBO_BOOSTER; DT8b converted DE_SYNCHRO; DT9 converted CYBER_KIRIN (was ("CYBER_KIRIN",))
DT5_LAYOUTS = ("DT5ArcSun", "DT5ArcCtl", "DT5ArcCoinAi", "DT5VicNonFairy")


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card_id):
    """The one-line skeleton script rows of card_id (the multi-line C-callback "effects" entries are not rows)."""
    rows = []
    for line in _read(MANIFEST_SCRIPTS).split("\n"):
        if f'"cardId": "{card_id}"' in line:
            try:
                rows.append(json.loads(line.strip().rstrip(",")))
            except json.JSONDecodeError:
                continue
    return rows


def _gx_record(card_id):
    data = json.loads(_read(GX))
    matches = [item for item in data["cards"] if item.get("cardId") == card_id]
    assert len(matches) == 1, card_id
    return matches[0]


class ArcanaForceXixRows(unittest.TestCase):
    def test_two_rows_with_the_approved_steps(self):
        rows = _rows("ARCANA_FORCE_XIX_THE_SUN")
        self.assertEqual([r["trigger"] for r in rows], ["HAND_IGNITION", "ON_SUMMON"])
        hand, summon = rows
        self.assertEqual(hand["steps"][0], {"op": "SK_REQUIRE", "who": "BOTH",
                                            "card_on_field_filter": {"card_kind": "ANY", "coin_tossing": True}})
        self.assertEqual(hand["steps"][1]["op"], "SK_SPECIAL_SUMMON")
        self.assertEqual(hand["steps"][1]["from"], "HAND")
        self.assertNotIn("opt", hand)  # HAND_IGNITION is once per turn by default (the text's once per turn)
        self.assertEqual([s["op"] for s in summon["steps"]], ["SK_COIN", "SK_SET_FROM_DECK", "SK_DESTROY"])
        self.assertEqual(summon["steps"][0], {"op": "SK_COIN", "heads": 1, "tails": 1})  # heads: the next step; tails: the one after
        self.assertEqual(summon["steps"][1]["filter"], {"card_kind": "SPELL", "coin_tossing": True})
        self.assertEqual(summon["steps"][2], {"op": "SK_DESTROY", "who": "BOTH", "zone": "SPELL_TRAP", "count": "ALL"})

    def test_table_has_the_requirement_kind_on_both_duelists(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_REQUIRE, EFFECT_WHO_BOTH, EFFECT_REQ_CARD_ON_FIELD_FILTER, 0, 0,", table)

    def test_engine_requirement_kind_is_appended_last(self):
        skel = _read(SKELETON_H)
        self.assertIn("  EFFECT_REQ_NO_OTHER_OWN_CARDS,\n", skel)
        # DT8a appends EFFECT_REQ_NORMAL_SUMMONED_THIS_TURN after CARD_ON_FIELD_FILTER (the last entry is now the DT8a one).
        self.assertIn("  EFFECT_REQ_CARD_ON_FIELD_FILTER,\n", skel)
        self.assertIn("  EFFECT_REQ_NORMAL_SUMMONED_THIS_TURN\n};", skel)

    def test_runtime_checks_both_fields_and_face_up(self):
        ops = _read(OPS_C)
        self.assertIn("static u8 CardOnFieldFilterFor(", ops)
        self.assertIn("case EFFECT_REQ_CARD_ON_FIELD_FILTER:", ops)
        self.assertIn("|| (step->a1 == EFFECT_REQ_CARD_ON_FIELD_FILTER", ops)

    def test_legacy_file_and_hooks_are_gone(self):
        for rel in LEGACY_GONE:
            self.assertFalse((ROOT / rel).exists(), rel)
        for rel in ("src_custom/monster_effect_hooks.c", "src_custom/on_summon_hooks.c", "src_custom/code_8043EF4_hooks.c"):
            text = _read(ROOT / rel)
            self.assertNotIn("ArcanaForceXixTheSun", text, rel)
        # code_8043EF4_hooks.c keeps the card in CardRequiresSpecialSummonOnly (the text's Special Summon only); no legacy path.
        self.assertNotIn("TrySpecialSummonArcanaForceXixTheSunFromHand", _read(ROOT / "src_custom/code_8043EF4_hooks.c"))

    def test_tally_is_672_and_the_row_is_gone(self):  # DT6: 672 -> 670 (the Soul Levy and Reptilianne Spawn rows are gone)
        tally = _read(TALLY)
        self.assertIn("- `664` effects", tally)
        self.assertNotIn("Arcana Force Xix The Sun", tally)

    def test_notes_name_both_rows(self):
        notes = json.loads(_read(NOTES))["notes"]["ARCANA_FORCE_XIX_THE_SUN"]
        self.assertEqual([n["entry"] for n in notes], ["HAND_IGNITION", "ON_SUMMON"])

    def test_layouts_registered(self):
        layouts = _read(LAYOUTS_C)
        header = _read(LAYOUTS_H)
        for name in DT5_LAYOUTS:
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", layouts)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", header)
        self.assertIn("MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_DT5ArcCoinAi,", _read(MECH_TABLE))

    def test_gx_record_converted(self):
        record = _gx_record("ARCANA_FORCE_XIX_THE_SUN")
        self.assertEqual(record["status"], "CONVERTED")
        self.assertEqual(record["batch"], "DT5")
        self.assertIn("DT5", record["dt5_reason"])


class FilterIndexWidths(unittest.TestCase):
    """DT5 revise: every filter-index carrier is u16 (the table passes 255 entries; a u8 index 256 wraps to 0 = every card)."""

    def test_struct_fields_are_u16(self):
        scripts_h = _read(ROOT / "include" / "effect_scripts.h")
        for field in ("filter", "perFilter", "eventFilter"):
            self.assertRegex(scripts_h, rf"\bu16 {field};", field)
            self.assertNotRegex(scripts_h, rf"\bu8 {field};", field)
        skel = _read(ROOT / "include" / "effect_skeleton.h")
        self.assertRegex(skel, r"\bu16 subFilter;")
        self.assertIn("extern u16 gEffectTimedGrantFilter[2];", skel)
        self.assertIn("void EffectTimedGrant_Set(u8 fixedDuelist, u64 rules, u16 filter);", skel)
        self.assertIn("u8 EffectFilter_MatchCard(u16 filterIndex", skel)
        self.assertIn("u8 EffectFilter_MatchCardOwnedBy(u16 filterIndex", skel)
        self.assertIn("EffectSkeleton_RecordDelayedDestroy(u8 fixedDuelist, u16 filter", skel)
        self.assertIn("u8 ExtraHoldsWithLast(u16 filterIndex", skel)
        self.assertIn("const struct EffectFilter *EffectFilter_Get(u16 index);", skel)
        effect_h = _read(ROOT / "include" / "effect.h")
        self.assertRegex(effect_h, r"\bu16 filter; /\* index into sEffectFilters")

    def test_no_u8_filter_index_left_in_the_effect_system(self):
        import glob
        for path in glob.glob(str(ROOT / "src_custom" / "effect_system" / "*.c")):
            text = _read(Path(path))
            self.assertNotRegex(text, r"\bu8 (filter|filterIndex|subFilter|perFilter|eventFilter)\b", path)
            self.assertNotIn("(u8)step->filter", text, path)
            self.assertNotIn("(u8)filterIndex", text, path)

    def test_generator_guard_is_wired(self):
        gen = _read(GENERATOR)
        self.assertIn("def check_filter_index_widths()", gen)
        self.assertIn("check_filter_index_widths()\n", gen)
        self.assertIn("does not fit", gen)

    def test_timed_grant_ram_is_four_bytes(self):
        ram = _read(ROOT / "asm" / "ram_map_ewram.s")
        self.assertIn("_kernel_malloc_ewram_array gEffectTimedGrantFilter, 4", ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6C5", ram)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(AI_SIM_BACKUP_H))


class DeferredCards(unittest.TestCase):
    def test_no_rows_for_deferred_cards(self):
        for card in DEFERRED:
            self.assertEqual(_rows(card), [], card)

    def test_legacy_kept_for_deferred_cards(self):
        for rel in LEGACY_KEPT:
            self.assertTrue((ROOT / rel).is_file(), rel)

    def test_records_say_deferred_with_reason(self):
        for card in DEFERRED:
            record = _gx_record(card)
            self.assertEqual(record["status"], "DEFERRED", card)
            self.assertEqual(record["batch"], "DT5", card)
            self.assertTrue(record["dt5_reason"].startswith("DEFERRED (DT5"), card)

    def test_doc_has_the_dt5_section(self):
        doc = _read(DOC)
        self.assertIn("## DT5 (the designer decision", doc)
        for card in ("ARCANA_FORCE_XIX_THE_SUN",) + DEFERRED:
            self.assertIn(card, doc.split("## DT5 (the designer decision", 1)[1], card)


if __name__ == "__main__":
    unittest.main()
