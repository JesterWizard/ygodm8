"""R0 adds the missing Fusion recipes to gFusionRecipes (src_custom/fusion_recipes.c).

The C runtime is not run on the host. These tests read the source: each new recipe row is present with its materials,
the skipped recipes (a material missing from the build) are absent, the new wildcard values sit outside the Attribute
family values, and the name wildcards are tested before the Attribute check in FusionRecipe_MaterialMatches.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
RECIPES_C = ROOT / "src_custom" / "fusion_recipes.c"
RECIPES_H = ROOT / "include" / "fusion_recipes.h"
CARD_ENUMS_H = ROOT / "include" / "constants" / "card_enums.h"
FUSION_DUEL_C = ROOT / "src_custom" / "fusion_duel.c"

# Result -> materials, in the order written in the table.
NEW_RECIPES = [
    ("EL_SHADDOLL_CONSTRUCT", ["FUSION_RECIPE_SHADDOLL", "FUSION_RECIPE_ATTRIBUTE_LIGHT"]),
    ("EL_SHADDOLL_WINDA", ["FUSION_RECIPE_SHADDOLL", "FUSION_RECIPE_ATTRIBUTE_SHADOW"]),
    ("EL_SHADDOLL_ANOYATYLLIS", ["FUSION_RECIPE_SHADDOLL", "FUSION_RECIPE_ATTRIBUTE_WATER"]),
    ("EL_SHADDOLL_GRYSTA", ["FUSION_RECIPE_SHADDOLL", "FUSION_RECIPE_ATTRIBUTE_FIRE"]),
    ("EL_SHADDOLL_SHEKHINAGA", ["FUSION_RECIPE_SHADDOLL", "FUSION_RECIPE_ATTRIBUTE_EARTH"]),
    ("EL_SHADDOLL_WENDIGO", ["FUSION_RECIPE_SHADDOLL", "FUSION_RECIPE_ATTRIBUTE_WIND"]),
    ("REAPER_ON_THE_NIGHTMARE", ["SPIRIT_REAPER", "NIGHTMARE_HORSE"]),
    ("DESTINY_END_DRAGOON", ["DESTINY_HERO_PLASMA", "DESTINY_HERO_DOGMA"]),
    ("ARCANA_KNIGHT_JOKER", ["QUEENS_KNIGHT", "JACKS_KNIGHT", "KINGS_KNIGHT"]),
    ("DARK_MAGICIAN_THE_DRAGON_KNIGHT", ["DARK_MAGICIAN", "FUSION_RECIPE_DRAGON"]),
    ("DARK_MAGICIAN_GIRL_THE_DRAGON_KNIGHT", ["DARK_MAGICIAN_GIRL", "FUSION_RECIPE_DRAGON"]),
    ("VISION_HERO_ADORATION", ["FUSION_RECIPE_HERO", "FUSION_RECIPE_HERO"]),
    ("VISION_HERO_TRINITY", ["FUSION_RECIPE_HERO", "FUSION_RECIPE_HERO", "FUSION_RECIPE_HERO"]),
    ("ULTIMATE_ANCIENT_GEAR_GOLEM", ["ANCIENT_GEAR_GOLEM", "FUSION_RECIPE_ANCIENT_GEAR", "FUSION_RECIPE_ANCIENT_GEAR"]),
    ("CHAOS_ANCIENT_GEAR_GIANT", ["FUSION_RECIPE_ANCIENT_GEAR"] * 4),
    ("AMAZONESS_PET_LIGER", ["AMAZONESS_TIGER", "FUSION_RECIPE_AMAZONESS"]),
]

# Skipped: a material (or the result's own material) is not defined in the build, and no stub exists.
SKIPPED_RECIPES = [
    "ST_JOAN",
    "DARK_BLADE_THE_DRAGON_KNIGHT",
    "KING_DRAGUN",
    "OJAMA_KING",
]

NAME_WILDCARDS = {
    "FUSION_RECIPE_AMAZONESS": "AMAZONESS",
    "FUSION_RECIPE_ANCIENT_GEAR": "ANCIENT_GEAR",
    "FUSION_RECIPE_HERO": "HERO",
    "FUSION_RECIPE_SHADDOLL": "SHADDOLL",
}


def _define_value(text: str, name: str) -> int:
    m = re.search(rf"^#define {name}\s+(0x[0-9A-Fa-f]+|\d+)\s*$", text, re.M)
    assert m, f"{name} is not a plain numeric #define"
    return int(m.group(1), 0)


def _table_rows(text: str) -> list[str]:
    body = text.split("APPEND_RODATA const struct FusionRecipe gFusionRecipes[] = {", 1)[1]
    body = body.split("\n};", 1)[0]
    # Strip comments, then split rows on the closing brace of each initializer.
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    return [m.group(1) for m in re.finditer(r"\{([^{}]*)\}", body)]


def _row_materials(row: str) -> tuple[str, list[str]]:
    parts = [p.strip() for p in row.split(",")]
    parts = [re.sub(r"^\.\w+=", "", p) for p in parts]
    result = parts[0]
    mats = [p for p in parts[1:] if p not in ("0", "CARD_NONE", "")]
    return result, mats


class FusionRecipesMissingTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.c_text = RECIPES_C.read_text()
        cls.h_text = RECIPES_H.read_text()
        cls.enums_text = CARD_ENUMS_H.read_text()
        cls.rows = {}
        for row in _table_rows(cls.c_text):
            result, mats = _row_materials(row)
            cls.rows.setdefault(result, []).append(mats)

    def test_each_new_recipe_row_is_present_with_its_materials(self) -> None:
        for result, mats in NEW_RECIPES:
            with self.subTest(result=result):
                self.assertIn(result, self.rows, f"no gFusionRecipes row for {result}")
                self.assertIn(mats, self.rows[result], f"{result} row has the wrong materials")

    def test_skipped_recipes_are_absent(self) -> None:
        for result in SKIPPED_RECIPES:
            with self.subTest(result=result):
                self.assertNotIn(result, self.rows)

    def test_new_rows_are_appended_after_existing_rows(self) -> None:
        rows = _table_rows(self.c_text)
        last_old = "CYBER_END_DRAGON"
        idx_old = next(i for i, r in enumerate(rows) if last_old in r)
        idx_new = [i for i, r in enumerate(rows) if _row_materials(r)[0] == NEW_RECIPES[0][0]]
        self.assertEqual(len(idx_new), 1)
        self.assertGreater(idx_new[0], idx_old)

    def test_new_wildcard_values_are_outside_attribute_range(self) -> None:
        attribute_values = set()
        for m in re.finditer(r"^#define ATTRIBUTE_\w+\s+(\d+)\s*$", self.enums_text, re.M):
            attribute_values.add(0xFF80 | int(m.group(1)))
        self.assertTrue(attribute_values, "no ATTRIBUTE_ defines parsed")
        for name in NAME_WILDCARDS:
            with self.subTest(name=name):
                value = _define_value(self.h_text, name)
                self.assertTrue(0xFFF0 <= value <= 0xFFFB, hex(value))
                self.assertNotIn(value, attribute_values)
                # The attribute family mask also covers it; the name check must come first in the matcher.
                self.assertEqual(value & ~0x007F, 0xFF80)

    def test_fire_attribute_wildcard_is_in_family(self) -> None:
        self.assertIn("#define FUSION_RECIPE_ATTRIBUTE_FIRE (FUSION_RECIPE_ATTRIBUTE_BASE | ATTRIBUTE_FIRE)", self.h_text)

    def test_name_wildcards_are_tested_before_attribute_check(self) -> None:
        matcher = self.c_text.split("u8 FusionRecipe_MaterialMatches(u16 need, u16 cardId)", 1)[1]
        matcher = matcher.split("u8 FusionRecipe_CardIsFusionMaterial", 1)[0]
        attr_pos = matcher.index("if ((need & ~FUSION_RECIPE_ATTRIBUTE_VALUE_MASK) == FUSION_RECIPE_ATTRIBUTE_BASE")
        for name in NAME_WILDCARDS:
            with self.subTest(name=name):
                self.assertLess(matcher.index(f"need == {name}"), attr_pos)

    def test_attribute_branches_accept_only_real_attribute_values(self) -> None:
        guard = (
            "(need & FUSION_RECIPE_ATTRIBUTE_VALUE_MASK) >= ATTRIBUTE_SHADOW\n"
            "      && (need & FUSION_RECIPE_ATTRIBUTE_VALUE_MASK) <= ATTRIBUTE_DIVINE"
        )
        fusion_duel = FUSION_DUEL_C.read_text()
        self.assertIn(guard, fusion_duel)
        matcher = self.c_text.split("u8 FusionRecipe_MaterialMatches(u16 need, u16 cardId)", 1)[1]
        matcher = matcher.split("u8 FusionRecipe_CardIsFusionMaterial", 1)[0]
        self.assertIn(guard, matcher)
        enums = self.enums_text
        self.assertEqual(_define_value(enums, "ATTRIBUTE_SHADOW"), 1)
        self.assertEqual(_define_value(enums, "ATTRIBUTE_DIVINE"), 11)

    def test_name_wildcards_are_never_concrete(self) -> None:
        concrete = self.c_text.split("u8 FusionRecipe_MaterialIsConcrete(u16 material)", 1)[1]
        concrete = concrete.split("u8 FusionRecipe_MaterialMatches", 1)[0]
        for name in NAME_WILDCARDS:
            with self.subTest(name=name):
                self.assertIn(f"material == {name}", concrete)


if __name__ == "__main__":
    unittest.main()
