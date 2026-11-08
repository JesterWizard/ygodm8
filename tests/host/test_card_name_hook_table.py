#!/usr/bin/env python3

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

from card_manifest import filter_manifest_to_keep_list, load_manifest_json, validate_manifest  # noqa: E402
import add_card_art as card_art  # noqa: E402


def load_build_manifest() -> dict:
    # Mirror add_card_art.main(): the build sets the custom boundary before filtering.
    full_manifest = validate_manifest(load_manifest_json(card_art.CUSTOM_CARD_MANIFEST))
    boundary = card_art.manifest_custom_start_index(full_manifest)
    card_art.set_build_custom_boundary(boundary if card_art.keep_list_enabled() else None)
    try:
        return filter_manifest_to_keep_list(full_manifest)
    finally:
        card_art.set_build_custom_boundary(None)


class CardNameHookTableTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.manifest = load_build_manifest()
        cls.entries = card_art.manifest_name_hook_entries(cls.manifest)
        cls.render = card_art.render_name_inc(cls.manifest)

    def test_no_if_chain_in_generated_hook(self):
        self.assertNotIn("if (cardId ==", self.render)

    def test_every_entry_has_table_line(self):
        self.assertTrue(self.entries, "expected at least one name hook entry")
        min_index = self.entries[0][0]
        for index, item in self.entries:
            name_symbol = card_art.to_symbol(item["card_const"].lower(), "Name")
            expected = f"[0x{index - min_index:04X}] = {name_symbol},"
            self.assertIn(expected, self.render)

    def test_defines_match_entry_range(self):
        min_index = self.entries[0][0]
        max_index = self.entries[-1][0]
        self.assertIn(f"#define CARD_NAME_HOOK_MIN 0x{min_index:04X}\n", self.render)
        self.assertIn(f"#define CARD_NAME_HOOK_COUNT {max_index - min_index + 1}\n", self.render)

    def test_fallback_to_vanilla_names_is_present(self):
        self.assertIn("return gCardNames[cardId];", self.render)

    def test_checked_in_include_matches_generator(self):
        checked_in = card_art.GENERATED_NAME_INC.read_text()
        self.assertEqual(checked_in, self.render)


if __name__ == "__main__":
    unittest.main()
