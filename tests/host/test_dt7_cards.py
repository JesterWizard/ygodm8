"""DT7 (the designer decision "make the cards match their text"). Dark Magician the Magician of Black Magic and Dark Magician the
Magician of Black Chaos are converted (approved text, tools/card_data_manifest.json description.pages). Per card: a HAND_IGNITION
Special Summon (Shining Sarcophagus face-up on either field) and an ON_SENT_TO_GY revive (destroyed by a card effect: cause
DESTROYED_BY_EFFECT, a face-up Level 5+ monster other than the card itself, Special Summon from the Graveyard, then the optional Set of a
Spell or Trap that mentions Dark Magician). The name rule is card_name_overrides.c, read by the field requirements through
Duel_ZoneNameCardId. Legacy files and hooks are deleted; the pending RAM (gDmPendingCardId, gDmPendingController) is removed.
Layouts 706 to 718 are the DT7 proofs (src_custom/debug/debug_menu_screenshot_layouts.c, the DT7 block)."""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
NAME_OVERRIDES_C = ROOT / "src_custom" / "card_passives" / "card_name_overrides.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
AI_SIM_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_SIM_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
CODE_8043EF4 = ROOT / "src_custom" / "code_8043EF4_hooks.c"
MONSTER_HOOKS = ROOT / "src_custom" / "monster_effect_hooks.c"
EFFECT_EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"

BLACK_MAGIC = "DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_MAGIC"
BLACK_CHAOS = "DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_CHAOS"
CARDS = (BLACK_MAGIC, BLACK_CHAOS)
LEGACY_GONE = (
    "src_custom/activated_effects/dark_magician_the_magician_of_black_magic.c",
    "src_custom/activated_effects/dark_magician_the_magician_of_black_chaos.c",
)
DT7_LAYOUTS = tuple(f"DT7{x}" for x in (
    "BMHandYes", "BMHandCtl", "BMHandAi", "BMReviveYes", "BMReviveNo", "BMReviveNoLv5", "BMBattleCtl", "BMBond",
    "BCHandYes", "BCReviveYes", "BCReviveNoLv5", "BCBattleCtl", "BCBond"))


def _read(path):
    return Path(path).read_text(encoding="utf-8")


def _rows(card, trigger):
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s["cardId"] == card and s.get("trigger") == trigger]


class RevivePlusHandRows(unittest.TestCase):
    def test_each_card_has_one_hand_row_and_one_revive_row(self):
        for card in CARDS:
            self.assertEqual(len(_rows(card, "HAND_IGNITION")), 1, card)
            self.assertEqual(len(_rows(card, "ON_SENT_TO_GY")), 1, card)

    def test_hand_row_is_a_sarcophagus_gate_then_a_self_summon(self):
        for card in CARDS:
            row = _rows(card, "HAND_IGNITION")[0]
            self.assertNotIn("opt", row)  # opt defaults to true for HAND_IGNITION (once per turn)
            ops = [s["op"] for s in row["steps"]]
            self.assertEqual(ops, ["SK_REQUIRE", "SK_SPECIAL_SUMMON"])
            req = row["steps"][0]
            self.assertEqual(req["who"], "BOTH")
            self.assertEqual(req["card_on_field_filter"], {"card_kind": "ANY", "card_id": "SHINING_SARCOPHAGUS"})
            summon = row["steps"][1]
            self.assertEqual((summon["from"], summon["count"]), ("HAND", 1))
            self.assertEqual(summon["filter"], {"card_kind": "MONSTER", "card_id": card})

    def test_revive_row_is_optional_once_per_turn_destroyed_by_effect(self):
        for card in CARDS:
            row = _rows(card, "ON_SENT_TO_GY")[0]
            self.assertEqual(row["from"], "FIELD")
            self.assertEqual(row["cause"], "DESTROYED_BY_EFFECT")
            self.assertIs(row["optional"], True)
            self.assertIs(row["opt"], True)

    def test_revive_steps_requirement_summon_then_optional_set(self):
        for card in CARDS:
            steps = _rows(card, "ON_SENT_TO_GY")[0]["steps"]
            self.assertEqual([s["op"] for s in steps], ["SK_REQUIRE", "SK_SPECIAL_SUMMON", "SK_SET_FROM_DECK"])
            req = steps[0]
            self.assertEqual(req["who"], "BOTH")
            self.assertEqual(req["card_on_field_filter"], {"card_kind": "MONSTER", "level_min": 5})
            self.assertIs(req["except_event_zone"], True)
            self.assertEqual((steps[1]["from"], steps[1]["count"]), ("GRAVEYARD", 1))
            self.assertEqual(steps[1]["filter"], {"card_kind": "MONSTER", "card_id": card})
            self.assertIs(steps[2]["optional_step"], True)
            self.assertEqual(steps[2]["filter"], {"card_kind": "SPELL_OR_TRAP", "mentions": "Dark Magician"})

    def test_no_battle_destroy_row(self):
        for card in CARDS:
            for s in _rows(card, "ON_SENT_TO_GY"):
                self.assertNotEqual(s.get("cause"), "BATTLE")
                self.assertNotIn("ON_BATTLE_DESTROYED", json.dumps(s))


class GeneratorRules(unittest.TestCase):
    def test_cause_value_is_both_bits(self):
        gen = _read(GENERATOR)
        self.assertIn('"DESTROYED_BY_EFFECT": 0x28', gen)
        self.assertIn('SENT_TO_GY_BOTH_CAUSE = "DESTROYED_BY_EFFECT"', gen)

    def test_both_cause_is_refused_in_a_list(self):
        gen = _read(GENERATOR)
        self.assertIn("is one value (both bits), not a list item", gen)

    def test_optional_set_allowed_on_sent_to_gy_and_except_event_zone_is_sent_to_gy_only(self):
        gen = _read(GENERATOR)
        self.assertIn('("ACTIVATE", "IGNITION", "ON_SENT_TO_GY")', gen)
        self.assertIn('trigger != "ON_SENT_TO_GY"', gen)
        self.assertIn('"except_event_zone"', gen)

    def test_generated_table_names_the_two_revives_and_the_hand_rows(self):
        table = _read(TABLE_INC)
        for card in CARDS:
            self.assertIn(f"    {card},\n    EFFECT_KIND_ACTIVATED,", table, card)
        self.assertIn("EFFECT_REQ_FILTER_EXCEPT_EVENT_ZONE", table)
        self.assertIn("EFFECT_STEP_OPTIONAL", table)


class EngineWiring(unittest.TestCase):
    def test_destroyed_by_effect_is_an_and_of_its_two_bits(self):
        t = _read(TRIGGERS_C)
        self.assertIn("static u8 SentByGroupHolds(u8 mode, u8 flags)", t)
        body = t.split("static u8 SentByGroupHolds(u8 mode, u8 flags)", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("EFFECT_EVENT_SENT_BY_EFFECT | EFFECT_EVENT_SENT_BY_DESTROY", body)
        self.assertIn("return (flags & by) == by;", body)
        self.assertEqual(t.count("if (!SentByGroupHolds(mode, ev->flags))"), 2)

    def test_field_requirements_use_the_name_rule_id(self):
        ops = _read(OPS_C)
        self.assertIn("if (Duel_ZoneNameCardId(zone) == cardId && EffectZone_IsFaceUpForEffects(zone))", ops)
        self.assertIn("SlotMatches(Duel_ZoneNameCardId(zone), zone, filter, run, 0)", ops)
        self.assertIn("if (exceptEventZone && run != NULL && zone == run->eventZone)", ops)
        self.assertIn("u8 exceptEvent = (step->s0 & EFFECT_REQ_FILTER_EXCEPT_EVENT_ZONE) != 0;", ops)

    def test_count_zones_for_field_uses_the_name_rule_id(self):
        ops = _read(OPS_C)
        self.assertIn("if (SlotMatches(Duel_ZoneNameCardId(zone), zone, filter, run, flags))", ops)

    def test_name_helper_covers_both_black_magic_cards_and_is_declared(self):
        h = _read(DUEL_HELPERS_H)
        self.assertIn("u16 Duel_ZoneNameCardId(struct DuelCard *zone);", h)
        c = _read(DUEL_HELPERS_C)
        body = c.split("u16 Duel_ZoneNameCardId(struct DuelCard *zone)", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("DarkMagicianTheMagicianOfBlackMagic_TreatsNameAsDarkMagician(zone)", body)
        self.assertIn("DarkMagicianTheMagicianOfBlackChaos_TreatsNameAsDarkMagician(zone)", body)

    def test_name_rule_overrides_still_exist(self):
        n = _read(NAME_OVERRIDES_C)
        self.assertIn("u8 DarkMagicianTheMagicianOfBlackMagic_TreatsNameAsDarkMagician(", n)
        self.assertIn("u8 DarkMagicianTheMagicianOfBlackChaos_TreatsNameAsDarkMagician(", n)

    def test_requirement_bit_and_header_comment(self):
        h = _read(SKELETON_H)
        self.assertIn("#define EFFECT_REQ_FILTER_EXCEPT_EVENT_ZONE 0x01", h)


class LegacyRemoved(unittest.TestCase):
    def test_legacy_files_are_gone(self):
        for rel in LEGACY_GONE:
            self.assertFalse((ROOT / rel).is_file(), rel)

    def test_no_legacy_hooks_left(self):
        code = _read(CODE_8043EF4)
        self.assertNotIn("TrySpecialSummonDarkMagicianTheMagicianOfBlack", code)
        self.assertNotIn("DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_MAGIC\n", code)
        mon = _read(MONSTER_HOOKS)
        self.assertNotIn("ActivateDARK_MAGICIAN_THE_MAGICIAN_OF_BLACK", mon)
        self.assertNotIn("CanActivateDARK_MAGICIAN_THE_MAGICIAN_OF_BLACK", mon)
        ev = _read(EFFECT_EVENTS_C)
        self.assertNotIn("DarkMagicianDestroyRevive", ev)

    def test_pending_ram_is_removed_from_the_map_and_the_backup(self):
        ram = _read(RAM_MAP)
        self.assertNotIn("_kernel_malloc_ewram gDmPendingCardId", ram)  # the map comment names them as history only
        self.assertNotIn("_kernel_malloc_ewram gDmPendingController", ram)
        self.assertNotIn("gDmPendingCardId", _read(AI_SIM_BACKUP_C))
        self.assertNotIn("gDmPendingController", _read(AI_SIM_BACKUP_C))

    def test_backup_size_is_0x645(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x645", _read(AI_SIM_BACKUP_H))
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x645", _read(RAM_MAP))


class LayoutsAndRecords(unittest.TestCase):
    def test_dt7_layouts_are_declared_and_in_the_table(self):
        c = _read(LAYOUTS_C)
        table = _read(MECH_TABLE)
        for name in DT7_LAYOUTS:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", c, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, ", table, name)
        self.assertEqual(len(re.findall(r"MECHANICS_TUTORIAL_ENTRY\(", table)), 718)

    def test_tally_has_no_black_magic_rows_and_matches_the_rows(self):
        t = _read(TALLY)
        self.assertNotIn("dark_magician_the_magician_of_black_magic.c", t)
        self.assertNotIn("dark_magician_the_magician_of_black_chaos.c", t)
        rows = [line for line in t.split("\n") if line.startswith("| `")]
        self.assertIn(f"- `{len(rows)}` effects", t)

    def test_research_records_are_converted_in_batch_dt7(self):
        status = {r["cardId"]: r for r in json.loads(_read(GX))["cards"]}
        for card in CARDS:
            self.assertEqual(status[card]["status"], "CONVERTED", card)
            self.assertEqual(status[card]["batch"], "DT7", card)

    def test_notes_have_both_entries(self):
        notes = json.loads(_read(NOTES))
        for card in CARDS:
            self.assertEqual([n["entry"] for n in notes[card]], ["HAND_IGNITION", "ON_SENT_TO_GY"], card)

    def test_doc_has_the_dt7_section(self):
        doc = _read(ROOT / "documentation" / "effect-data-system.md")
        self.assertIn("## DT7 (", doc)


if __name__ == "__main__":
    unittest.main()
