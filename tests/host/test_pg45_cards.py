"""PG45: A Legendary Ocean, Magical Hats and The Seal of Orichalcos are all DEFERRED. Their legacy paths stay, and the
records say which building blocks are missing.

Checks the records and the wiring, not counts or end positions: the three triage rows (status, batch, a non-empty reason),
the missing-block entries, the legacy files still present, the AI backup size and the free RULE bit (39) that PG45 must not
take, and the PG45 section of the effect doc.
"""

import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
EFFECT_H = ROOT / "include" / "effect.h"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
DOC = ROOT / "documentation" / "effect-data-system.md"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"

PG45_CARDS = ("A_LEGENDARY_OCEAN", "MAGICAL_HATS", "SEAL_OF_ORICHALCOS")

LEGACY_FILES = (
    ROOT / "src_custom" / "field_spell_effects" / "a_legendary_ocean.c",
    ROOT / "src_custom" / "a_legendary_ocean.c",
    ROOT / "include" / "a_legendary_ocean.h",
    ROOT / "src_custom" / "trap_effects" / "magical_hats.c",
    ROOT / "src_custom" / "field_spell_effects" / "seal_of_orichalcos.c",
)


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


class Pg45Deferrals(unittest.TestCase):
    def setUp(self):
        self.triage = {row["const"]: row for row in json.loads(_read(TRIAGE))}

    def test_each_card_is_deferred_in_batch_pg45(self):
        for name in PG45_CARDS:
            with self.subTest(card=name):
                row = self.triage[name]
                self.assertEqual(row["status"], "DEFERRED")
                self.assertEqual(row["batch"], "PG45")
                self.assertIsNone(row["commit"])
                self.assertIn("PG45", row["missing"])
                self.assertIn("legacy kept", row["missing"])

    def test_field_spell_host_is_the_reason_for_both_field_spells(self):
        for name in ("A_LEGENDARY_OCEAN", "SEAL_OF_ORICHALCOS"):
            with self.subTest(card=name):
                self.assertIn("NEW:FIELD_SPELL_HOST", self.triage[name]["missing"])

    def test_magical_hats_names_the_summon_op_and_the_battle_phase_trigger(self):
        text = self.triage["MAGICAL_HATS"]["missing"]
        self.assertIn("NEW:SUMMON_SPELL_TRAP_AS_MONSTER", text)
        self.assertIn("Battle Phase", text)

    def test_missing_block_entries_exist_for_the_three_cards(self):
        cards = json.loads(_read(MISSING))["cards"]
        by_id = {}
        for entry in cards:
            by_id.setdefault(entry["cardId"], []).append(entry)
        for name in PG45_CARDS:
            with self.subTest(card=name):
                self.assertEqual(len(by_id.get(name, [])), 1)
                entry = by_id[name][0]
                self.assertTrue(entry["blocks"])
                self.assertIn("PG45", entry["detail"])
        self.assertIn("NEW:FIELD_SPELL_HOST", by_id["A_LEGENDARY_OCEAN"][0]["blocks"])
        self.assertIn("NEW:FIELD_SPELL_HOST", by_id["SEAL_OF_ORICHALCOS"][0]["blocks"])


class Pg45Legacy(unittest.TestCase):
    def test_legacy_files_stay(self):
        for path in LEGACY_FILES:
            with self.subTest(path=path.name):
                self.assertTrue(path.exists(), str(path))

    def test_the_umi_alias_is_still_in_the_legacy_readers(self):
        text = _read(ROOT / "src_custom" / "effect_system" / "effect_global_rules.c")
        self.assertIn("IsLegendaryOceanActive()", text)
        self.assertIn("A_LEGENDARY_OCEAN", text)

    def test_card_manifest_spell_and_trap_fields_unchanged(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        self.assertEqual(cards["A_LEGENDARY_OCEAN"]["spellEffect"], 8)
        self.assertEqual(cards["SEAL_OF_ORICHALCOS"]["spellEffect"], 8)
        self.assertEqual(cards["MAGICAL_HATS"]["trapEffect"], 0)


class Pg45RamAndRules(unittest.TestCase):
    def test_ai_backup_size_is_unchanged(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x645", _read(AI_BACKUP_H))
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x645", _read(RAM_MAP))

    def test_rule_bit_39_is_the_attack_lock(self):
        # B1 took bit 39 (Ancient Gear Soldier, ATTACK_LOCKS_OPP_SPELL_TRAP); the PG45 cards never used it.
        self.assertIn("#define EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP ((u64)1 << 39)", _read(EFFECT_H))


class Pg45Doc(unittest.TestCase):
    def test_doc_has_the_pg45_section(self):
        text = _read(DOC)
        self.assertIn("### PG45: A Legendary Ocean, Magical Hats and The Seal of Orichalcos (all three deferred)", text)


if __name__ == "__main__":
    unittest.main()
