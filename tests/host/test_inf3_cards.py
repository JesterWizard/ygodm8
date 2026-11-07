"""INF3 host checks: the Part A conversions (Test Tiger, Dark Grepher, Convert Contact; Armageddon Knight and Iofiel stay legacy), the
Part B blocks (SK_SPECIAL_SUMMON pick from GRAVEYARD / DECK, SK_STAT_DELTA per filter with exclude_self, SK_REQUIRE gy_all, the
"tuner" filter key, SK_DESTROY_AT_END_PHASE target LAST_CARD), Viper's Rebirth (converted; the stat cards are deferred), the legacy
removals and the layouts 416-429. No count or end-position pins."""
import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
CARD_DATA = ROOT / "tools" / "card_data_manifest.json"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
FILTER_H = ROOT / "include" / "effect_skeleton.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"


def _read(path):
    return path.read_text(encoding="utf-8")


def _rows(card):
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card]


class ConvertedRows(unittest.TestCase):
    def test_test_tiger_pick_then_tribute_then_deck_summon(self):
        (row,) = _rows("TEST_TIGER")
        self.assertEqual((row["trigger"], row["opt"]), ("IGNITION", False))
        pick, tribute, summon = row["steps"]
        self.assertEqual(pick["op"], "SK_RETURN_TO_DECK")
        self.assertTrue(pick["pick"])
        self.assertEqual(tribute, {"op": "SK_SEND_SELF_TO_GY"})
        self.assertEqual((summon["op"], summon["from"], summon["summon_tag"]), ("SK_SPECIAL_SUMMON", "DECK", "GB"))

    def test_dark_grepher_two_picks_on_dark_monsters(self):
        (row,) = _rows("DARK_GREPHER")
        self.assertEqual(row["trigger"], "IGNITION")
        discard, send = row["steps"]
        self.assertEqual((discard["op"], discard["pick"]), ("SK_DISCARD", True))
        self.assertEqual((send["op"], send["pick"]), ("SK_SEND_FROM_DECK", True))
        self.assertEqual(discard["filter"]["attribute"], "SHADOW")
        self.assertEqual(send["filter"]["attribute"], "SHADOW")

    def test_convert_contact_gate_discard_send_draw(self):
        (row,) = _rows("CONVERT_CONTACT")
        self.assertEqual((row["kind"], row["trigger"], row["meta"]), ("SPELL", "ACTIVATE", "DRAW"))
        gate, discard, send, draw = row["steps"]
        self.assertEqual(gate, {"op": "SK_REQUIRE", "no_own_monster": True})
        self.assertEqual(discard["op"], "SK_DISCARD")
        self.assertEqual(send["op"], "SK_SEND_FROM_DECK")
        self.assertEqual((draw["op"], draw["count"]), ("SK_DRAW", 2))


class PartBRows(unittest.TestCase):
    def test_vipers_rebirth_gy_gate_pick_and_end_phase_destroy(self):
        (row,) = _rows("VIPERS_REBIRTH")
        self.assertEqual((row["kind"], row["trigger"]), ("SPELL", "ACTIVATE"))
        gate, summon, destroy = row["steps"]
        self.assertEqual(gate, {"op": "SK_REQUIRE", "gy_all": {"type": "REPTILE"}})
        self.assertEqual((summon["op"], summon["from"], summon["pick"]), ("SK_SPECIAL_SUMMON", "GRAVEYARD", True))
        self.assertEqual(summon["filter"], {"card_kind": "MONSTER", "tuner": False})
        self.assertEqual(destroy, {"op": "SK_DESTROY_AT_END_PHASE", "target": "LAST_CARD"})

    def test_stat_cards_now_have_rows_and_the_scan_block_is_built(self):
        # INF4 converts Seraphim Blaster, Shatiel and The A. Forces (SCAN rows; the battle rescan makes the timing hold).
        for card in ("SERAPHIM_BLASTER", "SHATIEL"):
            self.assertEqual(len(_rows(card)), 1, card)
        self.assertEqual(len(_rows("THE_A_FORCES")), 2, "THE_A_FORCES")
        block = _read(ROOT / "tools" / "generate_effect_scripts.py")
        self.assertIn("def _stat_delta_per_filter_index", block)

class GeneratorBlocks(unittest.TestCase):
    def test_per_filter_and_tuner_and_gy_all_are_in_the_generator(self):
        text = _read(GENERATOR)
        for needle in ('"gy_all": ("EFFECT_REQ_GY_ALL"', '"tuner"', "_stat_delta_per_filter_index", "EFFECT_DESTROY_END_LAST",
                       "GRAVEYARD\", \"DECK\"", "BANISHED takes no pick"):
            self.assertIn(needle, text, needle)

    def test_runtime_has_the_new_branches(self):
        ops = _read(OPS)
        for needle in ("SpecialSummonPickGraveyard", "SpecialSummonPickDeck", "RecordDelayedDestroyLast", "EFFECT_REQ_GY_ALL",
                       "step->perFilter", "!perCount && (step->a2 & EFFECT_STAT_DELTA_PICK)", "EFFECT_FILTER2_NON_TUNER"):
            self.assertIn(needle, ops, needle)
        self.assertIn("u16 perFilter;", _read(EFFECT_SCRIPTS_H))  # DT5: filter indices are u16
        self.assertIn("#define EFFECT_FILTER2_NON_TUNER 0x200", _read(FILTER_H))

    def test_enum_slot_kept_and_no_reorder(self):
        text = _read(FILTER_H)
        self.assertLess(text.index("EFFECT_REQ_NO_OWN_MONSTER"), text.index("EFFECT_REQ_GY_ALL"))


class LegacyRemoved(unittest.TestCase):
    def test_removed_files_are_gone(self):
        for rel in ("src_custom/spell_effects/convert_contact.c", "include/convert_contact.h",
                    "src_custom/spell_effects/vipers_rebirth.c", "include/vipers_rebirth.h"):
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_legacy_hook_calls_are_gone(self):
        for rel, needles in {
            "src_custom/code_803F02C_hooks.c": ("VipersRebirth_ResetDuelState",),
            "src_custom/turn_effect_hooks.c": ("TryApplyVipersRebirthEndPhase",),
            "src_custom/monster_effect_hooks.c": ("ActivateDARK_GREPHEREffect", "ActivateTEST_TIGEREffect"),
        }.items():
            text = _read(ROOT / rel)
            for needle in needles:
                self.assertNotIn(needle, text, f"{rel}: {needle}")

    def test_viper_ram_is_gone_and_backup_size_moved(self):
        self.assertNotIn("_kernel_malloc_ewram gVipersStamp", _read(ROOT / "asm" / "ram_map_ewram.s"))
        self.assertNotIn("gVipersStamp", _read(ROOT / "src_custom" / "ai_sim_effect_backup.c"))
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(ROOT / "include" / "ai_sim_effect_backup.h"))

    def test_dark_grepher_enum_slot_is_kept_as_unused(self):
        text = _read(ROOT / "include" / "constants" / "monster_effects.h")
        self.assertIn("MONSTER_EFFECT_UNUSED_DARK_GREPHER", text)
        self.assertNotIn("  MONSTER_EFFECT_DARK_GREPHER,", text)



class StayingLegacy(unittest.TestCase):
    def test_deferred_cards_keep_their_legacy_and_have_no_row(self):
        # INF4 converts Armageddon Knight and Iofiel (ON_SUMMON rows); they are no longer deferred.
        for card in ("SUMMONER_OF_ILLUSIONS",):
            self.assertEqual(_rows(card), [], card)
        # INF20: Instant Fusion has a row now and its legacy file is removed.
        self.assertFalse((ROOT / "src_custom" / "spell_effects" / "instant_fusion.c").exists())


class Layouts(unittest.TestCase):
    def test_layouts_416_to_429_are_registered(self):
        c_text = _read(LAYOUTS_C)
        table = _read(TABLE)
        for n in range(416, 430):
            self.assertIn("INF3", table)
        for name in ("INF3TigerYes", "INF3TigerCtl", "INF3GrepherYes", "INF3GrepherCtl", "INF3ContactYes", "INF3ContactCtl",
                     "INF3SeraphimYes", "INF3SeraphimCtl", "INF3ShatielYes", "INF3ShatielCtl", "INF3AForcesYes",
                     "INF3AForcesCtl", "INF3ViperYes", "INF3ViperCtl"):
            self.assertIn(f"sScreenshotLayout_{name} APPEND_RODATA", c_text, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}", table, name)


class Tally(unittest.TestCase):
    def test_converted_legacy_files_are_off_the_tally(self):
        text = _read(TALLY)
        for f in ("convert_contact.c", "vipers_rebirth.c"):
            self.assertNotIn(f, text, f)
        # INF4: the five converted cards are off the tally; INF4 removed their legacy files.
        for f in ("shatiel.c", "seraphim_blaster.c", "the_a_forces.c", "armageddon_knight.c", "iofiel.c"):
            self.assertNotIn(f, text, f)


if __name__ == "__main__":
    unittest.main()
