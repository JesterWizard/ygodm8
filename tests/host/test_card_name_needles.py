#!/usr/bin/env python3

import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

import generate_card_name_needles as needles_gen  # noqa: E402

ROM = ROOT / "baserom.gba"
CHECKED_IN = ROOT / "src_custom" / "generated" / "card_name_needles_generated.inc"
CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
HIDDEN_TEMPLES = ROOT / "src_custom" / "spell_effects" / "hidden_temples_of_necrovalley.c"
ANCIENT_GEAR = ROOT / "src_custom" / "spell_effects" / "ancient_gear_castle.c"


def read_define(name: str) -> int:
    text = CARD_IDS_H.read_text(encoding="utf-8")
    match = re.search(rf"#define\s+{name}\s+(0x[0-9A-Fa-f]+|\d+)", text)
    if match is None:
        raise AssertionError(f"{name} not defined in {CARD_IDS_H}")
    value = match.group(1)
    return int(value, 16) if value.lower().startswith("0x") else int(value, 10)


def needle_bit(bits: list[list[int]], needle_index: int, card_id: int) -> int:
    word = bits[card_id][needle_index // 32]
    return (word >> (needle_index % 32)) & 1


@unittest.skipUnless(ROM.exists(), "baserom.gba is required for card name needle tests")
class CardNameNeedlesTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.needles = needles_gen.collect_needles(
            needles_gen.DEFAULT_SRC_ROOT, needles_gen.DEFAULT_SCRIPTS_INC
        )
        cls.card_count = needles_gen.parse_num_total_cards(CARD_IDS_H)
        cls.names = needles_gen.load_card_names(ROM, needles_gen.DEFAULT_NAME_INC, CARD_IDS_H)
        cls.render = needles_gen.render_from_repo(
            ROM,
            needles_gen.DEFAULT_NAME_INC,
            needles_gen.DEFAULT_SCRIPTS_INC,
            needles_gen.DEFAULT_SRC_ROOT,
            CARD_IDS_H,
        )
        cls.words = needles_gen.needle_words(len(cls.needles))
        cls.bits = needles_gen.compute_bits(cls.needles, cls.names)

    def test_checked_in_include_matches_generator(self):
        self.assertEqual(CHECKED_IN.read_text(encoding="utf-8"), self.render)

    def test_gravekeeper_needle_bits(self):
        needle = b"Gravekeeper"
        self.assertIn(needle, self.needles)
        index = self.needles.index(needle)
        gravekeepers_spy = read_define("GRAVEKEEPERS_SPY")
        blue_eyes = read_define("BLUE_EYES_WHITE_DRAGON")
        self.assertEqual(needle_bit(self.bits, index, gravekeepers_spy), 1)
        self.assertEqual(needle_bit(self.bits, index, blue_eyes), 0)

    def test_needles_resolved_from_hidden_temples_and_ancient_gear(self):
        hidden_temples = HIDDEN_TEMPLES.read_text(encoding="utf-8")
        ancient_gear = ANCIENT_GEAR.read_text(encoding="utf-8")
        self.assertIn('"Gravekeeper"', hidden_temples)
        self.assertIn('"Ancient Gear"', ancient_gear)
        self.assertIn(b"Gravekeeper", self.needles)
        self.assertIn(b"Ancient Gear", self.needles)

    def test_words_cover_needle_count(self):
        self.assertGreaterEqual(needles_gen.needle_words(len(self.needles)) * 32, len(self.needles))
        self.assertGreaterEqual(self.words * 32, len(self.needles))
        self.assertIn(f"#define CARD_NAME_NEEDLE_WORDS {self.words}\n", self.render)
        self.assertIn(f"#define CARD_NAME_NEEDLE_COUNT {len(self.needles)}\n", self.render)

    def test_needles_are_sorted_unique_and_clean(self):
        self.assertEqual(self.needles, sorted(self.needles))
        self.assertEqual(len(set(self.needles)), len(self.needles))
        for needle in self.needles:
            self.assertTrue(needle)
            self.assertNotIn(b"\\", needle)
            self.assertNotIn(b'"', needle)

    def test_card_zero_has_no_bits(self):
        self.assertEqual(self.bits[0], [0] * self.words)


if __name__ == "__main__":
    unittest.main()
