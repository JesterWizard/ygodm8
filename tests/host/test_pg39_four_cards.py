"""PG39: Dimension Fusion and Metamorphosis are skeleton rows (the BANISHED and EXTRA_DECK summon sources, who BOTH, the
extra_level_rel tribute filter); Scapegoat and Call of the Haunted are DEFERRED (legacy kept).

Checks the wiring, not the counts or end positions: the generated rows, the generator rejections, the summon source runtime
and its dispatch, the legacy files removed, the tally and triage records, the layout fields that set banished monsters and the
Extra Deck, and the PG39 layouts 288 to 293 in the debug table.
"""

import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EXTRA_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_extra.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TIMED_DUEL_H = ROOT / "include" / "timed_duel.h"
TIMED_DUEL_C = ROOT / "src_custom" / "timed_duel.c"
MECHANICS_C = ROOT / "src_custom" / "mechanics_tutorial.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"

DIMENSION_FUSION_TEXT = ("Pay 2000 Life Points. Both players Special Summon as many of their removed from play monsters as "
                         "possible.")
METAMORPHOSIS_TEXT = ("Tribute 1 monster. Special Summon 1 Fusion Monster from your Extra Deck with the same Level as the "
                      "Tributed monster.")

LEGACY_FILES = [
    ROOT / "src_custom" / "spell_effects" / "dimension_fusion.c",
    ROOT / "src_custom" / "spell_effects" / "metamorphosis.c",
]
DEFERRED_LEGACY = [
    ROOT / "src_custom" / "spell_effects" / "scapegoat.c",
    ROOT / "src_custom" / "trap_effects" / "call_of_the_haunted.c",
]


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def _card(const: str) -> dict:
    matches = [c for c in json.loads(_read(CARD_MANIFEST))["cards"] if c["card_const"] == const]
    assert len(matches) == 1, const
    return matches[0]


def _triage(const: str) -> dict:
    matches = [r for r in json.loads(_read(TRIAGE)) if r.get("const") == const]
    assert len(matches) == 1, const
    return matches[0]


class Pg39SkeletonRows(unittest.TestCase):
    def test_manifest_has_the_two_rows(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        ids = [s["cardId"] for s in scripts]
        self.assertEqual(ids.count("DIMENSION_FUSION"), 1)
        self.assertEqual(ids.count("METAMORPHOSIS"), 1)
        self.assertNotIn("SCAPEGOAT", ids)
        self.assertNotIn("CALL_OF_THE_HAUNTED", ids)

    def test_generated_table_has_the_banished_and_extra_steps(self):
        table = _read(TABLE_INC)
        self.assertIn("sDIMENSION_FUSIONSteps", table)
        self.assertIn("EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_BOTH, EFFECT_ZONE_BANISHED, EFFECT_COUNT_ALL, EFFECT_WHO_BOTH,",
                      table)
        self.assertIn("EFFECT_SCRIPT_SK_TRIBUTE, EFFECT_WHO_SELF, EFFECT_STEP_PICK | EFFECT_TRIBUTE_NOTE_LAST, 1, "
                      "EFFECT_STEP_CANCEL_ENDS_ROW", table)
        self.assertIn("EFFECT_SCRIPT_SK_SPECIAL_SUMMON, EFFECT_WHO_SELF, EFFECT_ZONE_EXTRA_DECK, 1, EFFECT_WHO_SELF,", table)
        self.assertIn("EFFECT_FILTER2_EXTRA_LEVEL_REL", table)

    def test_generator_renders_and_rejects(self):
        gen = _load_generator()
        self.assertTrue(hasattr(gen, "check_pg39_four_cards"))
        gen.check_pg39_four_cards()

    def test_new_zone_and_filter_constants(self):
        header = _read(SKELETON_H)
        self.assertRegex(header, r"EFFECT_ZONE_BANISHED")
        self.assertRegex(header, r"EFFECT_ZONE_EXTRA_DECK")
        self.assertRegex(header, r"#define EFFECT_ZONE_MULTI_BANISHED\s+0x08")
        self.assertRegex(header, r"#define EFFECT_ZONE_MULTI_EXTRA\s+0x10")
        self.assertRegex(header, r"#define EFFECT_ZONE_MULTI_MASK\s+0x1F")
        self.assertRegex(header, r"#define EFFECT_FILTER2_EXTRA_LEVEL_REL 0x20")

    def test_summon_sources_are_dispatched_before_the_zone_loop(self):
        ops = _read(OPS_C)
        extra = _read(EXTRA_C)
        self.assertIn("EffectSkeleton_SummonIsBanishedOrExtra(step)", ops)
        self.assertIn("EffectSkeleton_SummonIsBanishedOrExtra(&plain)", ops)
        self.assertIn("EffectSkeleton_SummonBanishedOrExtraHasTarget(&plain, run)", ops)
        self.assertIn("ExtraHoldsWithLast(filter->subFilter, cardId, run)", ops)
        self.assertIn("EFFECT_FILTER2_EXTRA_LEVEL_REL", ops)
        # The enforcement of the legacy refusals.
        self.assertIn("RemovedFromPlay_IsEnabled()", extra)
        self.assertIn("ArchlordKristya_IsSpecialSummonLocked()", extra)
        self.assertIn("ExtraDeck_TryRemoveCard(chosenId)", extra)
        self.assertIn("Duel_SpecialSummonMonsterId", extra)
        self.assertIn("RemovedFromPlay_RemoveAt", extra)

    def test_zone_filter_keys_are_refused_by_the_generator(self):
        gen = _load_generator()
        self.assertIn("face_up_only", gen.PG39_ZONE_FILTER_KEYS)
        self.assertIn("owned_by_self", gen.PG39_ZONE_FILTER_KEYS)


class Pg39LegacyRemoved(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for path in LEGACY_FILES:
            self.assertFalse(path.exists(), path)

    def test_deferred_legacy_files_stay(self):
        for path in DEFERRED_LEGACY:
            self.assertTrue(path.exists(), path)

    def test_generated_dispatch_has_no_case(self):
        for name in ("spell_effect_dispatch_cases.inc", "spell_effect_dispatch_decls.inc", "spell_activation_gates.c"):
            text = _read(ROOT / "src_custom" / "generated" / name)
            self.assertNotIn("DIMENSION_FUSION", text, name)
            self.assertNotIn("METAMORPHOSIS", text, name)

    def test_tally_rows_removed_and_total(self):
        text = _read(TALLY)
        self.assertNotIn("`src_custom/spell_effects/dimension_fusion.c`", text)
        self.assertNotIn("`src_custom/spell_effects/metamorphosis.c`", text)
        rows = [line for line in text.split("\n") if line.startswith("| `")]
        self.assertEqual(len(rows), 668)  # INF20: Disk Commander row dropped  # INF18: Zeradias row dropped  # INF16: 700 -> 697 (Power Filter, Shamanism and Sniper rows dropped)  # INF14: 704 -> 700 (Destiny Draw, Dunker, Stele, Oil rows dropped)  # INF12: Poison of the Old Man row dropped (707 -> 706)  # INF11: Backfire (2 legacy rows) and Snake Whistle rows dropped (710 -> 707)  # INF10: Adusted Gold row dropped (711 -> 710). INF9: Atlantean, Morphtronic Bind, Captain Gold, Cybernetic Magician and Moray rows dropped (716 -> 711)  # INF6: 724 -> 721 (Golden, Helios, Heat rows dropped). INF5 (Pot of Avarice row dropped, 725 -> 724). INF4 (five rows dropped: Armageddon Knight, Iofiel, Shatiel, Seraphim Blaster, The A. Forces; 730 -> 725). INF3 (two tally rows dropped: 732 -> 730). B3 (Thunder End Dragon row dropped: 733 -> 732). GB2 (seven rows dropped: Retiari, Sagittarii, Dimacari, Tygerius, Secutor, Alexander, Torax): 747 -> 740. GB1 (five rows dropped): 752 -> 747. E2 (five rows dropped): 757 -> 752. E1 (five rows dropped): 761 -> 756. PG44 (Double Spell and Pandemonium: two rows dropped): 763 -> 761. PG43 (Imperial Order: two rows dropped): 765 -> 763
        self.assertIn("- `668` effects", text)  # INF16: Power Filter, Amazoness Shamanism and Evil HERO Infernal Sniper rows dropped (700 -> 697)  # INF14: 704 -> 700  # INF12: Poison of the Old Man row dropped (707 -> 706)  # INF9: 716 -> 711  # INF6: 724 -> 721. INF5: 725 -> 724 (Pot of Avarice dropped). INF4: 730 -> 725 (five rows dropped). B1: 740 -> 735 (five rows dropped). GB2: 747 -> 740. GB1: 752 -> 747. E2: 757 -> 752. E1: 761 -> 756  # INF13: Overflowing Treasure and Gravekeepers Nobleman rows dropped (706 -> 704)


class Pg39CardTextAndRecords(unittest.TestCase):
    def test_card_texts_are_the_approved_pages(self):
        self.assertEqual(_card("DIMENSION_FUSION")["description"]["pages"], DIMENSION_FUSION_TEXT)
        self.assertEqual(_card("DIMENSION_FUSION")["effect_texts"]["popup_1"], DIMENSION_FUSION_TEXT)
        self.assertEqual(_card("METAMORPHOSIS")["description"]["pages"], METAMORPHOSIS_TEXT)

    def test_triage_statuses(self):
        for const in ("DIMENSION_FUSION", "METAMORPHOSIS"):
            row = _triage(const)
            self.assertEqual(row["status"], "CONVERTED", const)
            self.assertEqual(row["batch"], "PG39", const)
        for const in ("SCAPEGOAT", "CALL_OF_THE_HAUNTED"):
            row = _triage(const)
            self.assertEqual(row["status"], "DEFERRED", const)
            # PG41 re-checked Call of the Haunted (batch PG41); Scapegoat stays PG39.
            self.assertEqual(row["batch"], "PG41" if const == "CALL_OF_THE_HAUNTED" else "PG39", const)
            self.assertIn("PG39" if const == "SCAPEGOAT" else "PG41", row["missing"])

    def test_missing_blocks_built_records(self):
        built = json.loads(_read(MISSING))["built"]
        pg39 = [b for b in built if b.get("batch") == "PG39"]
        self.assertEqual(len(pg39), 2)
        cards = sorted(c for b in pg39 for c in b["cards"])
        self.assertEqual(cards, ["DIMENSION_FUSION", "METAMORPHOSIS"])

    def test_effect_doc_has_the_pg39_section(self):
        self.assertIn("### PG39: Dimension Fusion and Metamorphosis", _read(EFFECT_DOC))


class Pg39Layouts(unittest.TestCase):
    def test_layout_fields_and_apply(self):
        header = _read(TIMED_DUEL_H)
        self.assertRegex(header, r"u16 removedFromPlay\[2\]\[TIMED_DUEL_REMOVED_SLOTS\];")
        self.assertRegex(header, r"u16 playerExtraDeck\[TIMED_DUEL_EXTRA_SLOTS\];")
        timed = _read(TIMED_DUEL_C)
        self.assertIn("TimedDuel_ApplyRemovedFromPlay(layout);", timed)
        self.assertIn("TimedDuel_ApplyPlayerExtraDeck(layout);", timed)
        mech = _read(MECHANICS_C)
        self.assertIn("TimedDuel_ApplyRemovedFromPlay(layout);", mech)
        self.assertIn("TimedDuel_ApplyPlayerExtraDeck(layout);", mech)

    def test_layouts_288_to_293_exist(self):
        layouts = _read(LAYOUTS_C)
        header = _read(LAYOUTS_H)
        table = _read(MECHANICS_TABLE)
        for name in ("PG39DfYes", "PG39DfControl", "PG39DfLowLp", "PG39MetaYes", "PG39MetaControl", "PG39MetaNoLevel"):
            self.assertIn("sScreenshotLayout_" + name + " APPEND_RODATA", layouts)
            self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_" + name + ";", header)
            self.assertIn("sScreenshotLayout_" + name + ",", table)
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table)), 718)  # INF24 appends 5 (651 to 655)  # INF21b appends 13 (636 to 648)  # INF18 appends 581 to 596 (Zeradias, Harpie Queen, King of the Swamp, Tyranno Infinity, Ancient Gear, Flare Scarab)  #  # INF16 appends 553 to 564 (12 layouts: Power Filter, Shamanism, Sniper)  # INF14b appends 551 and 552 (2 layouts); INF14 appends 535 to 550 (16 layouts)  # INF13 appends 525 to 534 (10 layouts)  # INF12 appends 518 to 524 (7 layouts)  # INF11 appends 515 to 517 (3 layouts)  # INF10 appends 503 to 514 (12 layouts)  # INF9 appends 490 to 502 (13 layouts)  # INF5 appends 447, 448 and 449 (Pot yes / control / Necrovalley) (Pot yes / control). INF4 appends 430 to 446 (layout 446 added in the INF4 revision). INF3 appends 416 to 429 (415 before INF3); INF2 appends layouts 414 and 415 (Heated Heart yes / control). B3 appends layouts 407 to 413 (Flare, Air, Thunder). B2 appends layouts 399 to 406 (Cananga, Bergamot). B1 appends layouts 389 to 398 (BUG1 appends layouts 387 and 388). GB2 appends layouts 375 to 386 (374 before GB2). GB1 appends layouts 367 to 374 (366 before GB1)  # E2 appends layouts 346 to 366. PG40 appends layouts 294 to 300, PG41 301 to 304, PG42 305 to 310, PG43 311 to 322, PG44 323 to 333, E1 334 to 345


if __name__ == "__main__":
    unittest.main()
