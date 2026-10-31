#!/usr/bin/env python3

import json
import re
import sys
import unittest
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

from card_manifest import filter_manifest_to_keep_list, load_manifest_json, validate_manifest  # noqa: E402
import add_card_art as card_art  # noqa: E402

CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
ERA_JSON = ROOT / "documentation" / "card_streamlining" / "era_classification.json"
ERA_C = ROOT / "src_custom" / "card_era.c"
ENTRY_RE = re.compile(r"^  (CARD_ERA_\w+), // 0x([0-9A-F]{4}) (\w+)$", re.M)


def define_value(name: str) -> int:
    match = re.search(rf"^#define\s+{name}\s+(0x[0-9A-Fa-f]+|\d+)\s*$", CARD_IDS_H.read_text(), re.M)
    if match is None:
        raise AssertionError(f"{name} not defined in card_ids.h")
    return int(match.group(1), 0)


def parse_table(text: str) -> list[tuple[str, int, str]]:
    entries = [(m.group(1), int(m.group(2), 16), m.group(3)) for m in ENTRY_RE.finditer(text)]
    return entries


def load_full_manifest() -> dict:
    return validate_manifest(load_manifest_json(card_art.CUSTOM_CARD_MANIFEST))


def expected_era_for_row(row: dict) -> str:
    if row["era"] == "PRE_GX":
        return "CARD_ERA_PRE_GX"
    return {
        "GX": "CARD_ERA_GX",
        "FIVE_DS": "CARD_ERA_5DS",
        "ZEXAL": "CARD_ERA_ZEXAL",
        "ARC_V": "CARD_ERA_ARC_V",
        "VRAINS_LATER": "CARD_ERA_VRAINS_LATER",
    }[row["series_era"]]


class CardEraTableTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.era_rows = json.loads(ERA_JSON.read_text(encoding="utf-8"))
        cls.full = load_full_manifest()
        cls.kept = filter_manifest_to_keep_list(cls.full, enabled=True)
        cls.trimmed_text = card_art.render_era_inc(cls.kept, cls.era_rows)
        cls.trimmed = parse_table(cls.trimmed_text)
        cls.full_text = card_art.render_era_inc(cls.full, cls.era_rows)
        cls.full_table = parse_table(cls.full_text)

    def test_table_length_equals_num_total_cards(self):
        num_total = define_value("NUM_TOTAL_CARDS")
        self.assertEqual(len(self.trimmed), num_total)
        self.assertEqual(len(self.trimmed), len(self.kept["cards"]))
        # One entry per id, in id order.
        self.assertEqual([idx for _, idx, _ in self.trimmed], list(range(num_total)))

    def test_known_ids_map_to_pre_gx(self):
        by_const = {const: (era, idx) for era, idx, const in self.trimmed}
        for name in ("SORCERER_OF_DARK_MAGIC", "DRAGONS_MIRROR", "BLUE_EYES_WHITE_DRAGON"):
            era, idx = by_const[name]
            self.assertEqual(idx, define_value(name), name)
            self.assertEqual(era, "CARD_ERA_PRE_GX", name)

    def test_every_kept_custom_row_matches_its_series(self):
        by_const = {const: era for era, _, const in self.trimmed}
        for row in self.era_rows:
            if row["const"] not in by_const:
                continue  # trimmed out by the keep list
            self.assertEqual(by_const[row["const"]], expected_era_for_row(row), row["const"])

    def test_full_manifest_maps_non_pre_gx_series(self):
        # Keep list off: the full manifest includes non-PRE_GX cards such as CYBER_DRAGON (GX).
        self.assertEqual(len(self.full_table), len(self.full["cards"]))
        by_const = {const: era for era, _, const in self.full_table}
        self.assertEqual(by_const["CYBER_DRAGON"], "CARD_ERA_GX")
        for row in self.era_rows:
            self.assertEqual(by_const[row["const"]], expected_era_for_row(row), row["const"])
        custom_start = define_value("SORCERER_OF_DARK_MAGIC")  # CUSTOM_CARD_START aliases this
        vanilla = [era for era, idx, _ in self.full_table if idx < custom_start]
        self.assertEqual(len(vanilla), custom_start)
        self.assertTrue(all(era == "CARD_ERA_PRE_GX" for era in vanilla))

    def test_generated_file_on_disk_matches_render(self):
        path = ROOT / "src_custom" / "generated" / "card_era_generated.inc"
        self.assertEqual(path.read_text(), self.trimmed_text)

    def test_accessor_source_uses_generated_table(self):
        src = ERA_C.read_text()
        self.assertIn('#include "generated/card_era_generated.inc"', src)
        self.assertIn("sCardEra[cardId]", src)
        self.assertIn("CARD_ERA_PRE_GX", src)


class CardEraMappingTests(unittest.TestCase):
    def test_pre_gx_row_ignores_series(self):
        row = {"const": "X", "era": "PRE_GX", "series_era": "GX"}
        self.assertEqual(card_art.card_era_enum_for_row(row), "CARD_ERA_PRE_GX")

    def test_series_rows_map_to_enum(self):
        cases = {
            "GX": "CARD_ERA_GX",
            "FIVE_DS": "CARD_ERA_5DS",
            "ZEXAL": "CARD_ERA_ZEXAL",
            "ARC_V": "CARD_ERA_ARC_V",
            "VRAINS_LATER": "CARD_ERA_VRAINS_LATER",
        }
        for series, enum in cases.items():
            row = {"const": "X", "era": "GX_OR_LATER", "series_era": series}
            self.assertEqual(card_art.card_era_enum_for_row(row), enum)

    def test_non_pre_gx_without_series_fails(self):
        with self.assertRaises(SystemExit):
            card_art.card_era_enum_for_row({"const": "X", "era": "GX_OR_LATER", "series_era": None})
        with self.assertRaises(SystemExit):
            card_art.card_era_enum_for_row({"const": "X", "era": "NO_TCG"})

    def test_unknown_series_fails(self):
        with self.assertRaises(SystemExit):
            card_art.card_era_enum_for_row({"const": "X", "era": "GX_OR_LATER", "series_era": "SPEED_DUEL"})

    def test_missing_row_for_kept_custom_card_fails(self):
        manifest = {"cards": [
            {"card_const": "CARD_NONE"},
            {"card_const": "BLUE_EYES_WHITE_DRAGON"},
            {"card_const": "SORCERER_OF_DARK_MAGIC"},
            {"card_const": "NOT_IN_ERA_FILE"},
        ]}
        rows = [{"const": "SORCERER_OF_DARK_MAGIC", "era": "PRE_GX", "series_era": None}]
        with self.assertRaises(SystemExit):
            card_art.render_era_inc(manifest, rows)

    def test_render_uses_filtered_order_and_vanilla_default(self):
        manifest = {"cards": [
            {"card_const": "CARD_NONE"},
            {"card_const": "BLUE_EYES_WHITE_DRAGON"},
            {"card_const": "SORCERER_OF_DARK_MAGIC"},
            {"card_const": "CYBER_DRAGON"},
        ]}
        rows = [
            {"const": "SORCERER_OF_DARK_MAGIC", "era": "PRE_GX", "series_era": None},
            {"const": "CYBER_DRAGON", "era": "GX_OR_LATER", "series_era": "GX"},
        ]
        entries = parse_table(card_art.render_era_inc(manifest, rows))
        self.assertEqual(entries, [
            ("CARD_ERA_PRE_GX", 0, "CARD_NONE"),
            ("CARD_ERA_PRE_GX", 1, "BLUE_EYES_WHITE_DRAGON"),
            ("CARD_ERA_PRE_GX", 2, "SORCERER_OF_DARK_MAGIC"),
            ("CARD_ERA_GX", 3, "CYBER_DRAGON"),
        ])


if __name__ == "__main__":
    unittest.main()
