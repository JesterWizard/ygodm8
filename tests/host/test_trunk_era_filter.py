#!/usr/bin/env python3

import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TOOLS = ROOT / "tools"
TRUNK_HOOKS = ROOT / "src_custom" / "trunk_hooks.c"
RAM_MAP_EWRAM = ROOT / "asm" / "ram_map_ewram.s"
LYN_JUMP_EVENT = ROOT / "src_custom" / "LynJump.event"
START_MENU_HOOKS = ROOT / "src_custom" / "start_menu_hooks.c"


def _body(source, name):
    sys.path.insert(0, str(TOOLS))
    from validate_trunk_sort import _extract_function_body  # noqa: E402

    return _extract_function_body(source, name)


class TrunkEraFilterSourceTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = TRUNK_HOOKS.read_text(encoding="utf-8")

    def test_era_filter_default_is_all(self):
        self.assertIn("#define TRUNK_ERA_FILTER_ALL 0", self.source)

    def test_list_filter_helper_combines_hide_unowned_and_era(self):
        body = _body(self.source, "TrunkListIsFiltered")
        self.assertIn("TrunkHidesUnownedCards()", body)
        self.assertIn("TrunkEraFilterActive()", body)

    def test_era_filter_active_is_gated_on_out_of_duel_flag(self):
        body = _body(self.source, "TrunkEraFilterActive")
        self.assertIn("gTrunkEraFilterEnabled == TRUE", body)
        self.assertIn("gTrunkEraFilter != TRUNK_ERA_FILTER_ALL", body)

    def test_card_visibility_uses_gated_era_helper(self):
        body = _body(self.source, "CardIsVisibleInTrunkList")
        self.assertIn("TrunkEraFilterActive()", body)
        self.assertNotIn("gTrunkEraFilter != TRUNK_ERA_FILTER_ALL", body)

    def test_card_visibility_checks_era(self):
        body = _body(self.source, "CardIsVisibleInTrunkList")
        self.assertIn("Card_GetEra(cardId)", body)
        self.assertIn("gTrunkEraFilter - 1", body)
        self.assertIn("CARD_NONE", body)

    def test_card_visibility_keeps_ownership_only_when_hiding_unowned(self):
        body = _body(self.source, "CardIsVisibleInTrunkList")
        hide_pos = body.index("TrunkHidesUnownedCards()")
        owned_pos = body.index("GetTrunkQtyForCard(cardId)")
        self.assertLess(hide_pos, owned_pos)

    def test_rebuild_visible_list_uses_list_filter(self):
        body = _body(self.source, "RebuildVisibleTrunkCardList")
        self.assertIn("TrunkListIsFiltered()", body)
        self.assertNotIn("TrunkHidesUnownedCards()", body)

    def test_list_count_and_indexing_use_list_filter(self):
        for name in (
            "GetTrunkCardCount",
            "GetTrunkSortCardCount",
            "BuildTrunkSortCardList",
            "ApplyTrunkSortCardList",
            "GetTrunkMenuCardAtIndex",
            "RebuildFullTrunkMenuCardList",
        ):
            with self.subTest(function=name):
                body = _body(self.source, name)
                self.assertIn("TrunkListIsFiltered()", body)
                self.assertNotIn("TrunkHidesUnownedCards()", body)

    def test_sort_replacements_use_list_filter(self):
        for name in (
            "TrunkMenuDefaultSort__Replacement",
            "ApplyNewSortMode__Replacement",
        ):
            with self.subTest(function=name):
                body = _body(self.source, name)
                self.assertIn("TrunkListIsFiltered()", body)
                self.assertNotIn("TrunkHidesUnownedCards()", body)

    def test_process_input_replacement_is_wired_and_gated(self):
        self.assertIn("LYN_REPLACE_CHECK(TrunkProcessInput);", self.source)
        body = _body(self.source, "TrunkProcessInput__Replacement")
        self.assertIn("UpdateFilteredInput_NoRepeat();", body)
        gate = body.index("if (gTrunkEraFilterEnabled == TRUE) {")
        cycle = body.index("TrunkCycleEraFilter();")
        self.assertLess(gate, cycle)
        # The R-tap block closes before the vanilla return value is computed.
        self.assertLess(cycle, body.index("mask = 1;"))
        self.assertIn("gNewButtons & R_BUTTON", body)
        self.assertIn("gTrunkRTapArmed = 1;", body)
        self.assertIn("gPressedButtons & (DPAD_UP | DPAD_DOWN | DPAD_LEFT | DPAD_RIGHT)", body)
        self.assertIn("gTrunkRTapArmed = 0;", body)
        self.assertIn("return 0;", body[cycle:])
        # Vanilla return paths are kept.
        self.assertIn("REPEAT_DPAD_UP | REPEAT_R_BUTTON", body)
        self.assertIn("REPEAT_DPAD_DOWN | REPEAT_R_BUTTON", body)

    def test_only_expected_hide_unowned_call_sites_remain(self):
        # TrunkHidesUnownedCards() must only be consulted by the list-filter helper and the
        # per-card ownership check; everything else goes through TrunkListIsFiltered().
        names = []
        for match in re.finditer(r"TrunkHidesUnownedCards\(\)", self.source):
            preceding = self.source[: match.start()]
            fn = re.findall(r"\b(\w+)\([^)]*\)\s*\{", preceding)
            names.append(fn[-1] if fn else "<global>")
        self.assertEqual(
            sorted(names),
            sorted(["TrunkListIsFiltered", "CardIsVisibleInTrunkList"]),
        )

    def test_cycle_skips_extra_deck_view_and_plays_feedback(self):
        body = _body(self.source, "TrunkCycleEraFilter")
        self.assertIn("gTrunkExtraDeckViewActive", body)
        self.assertIn("SFX_FORBIDDEN", body)
        self.assertIn("ApplyNewSortMode__Replacement(gTrunkMenu.sortMode);", body)
        self.assertIn("SFX_SELECT", body)

    def test_cycle_skips_empty_eras(self):
        body = _body(self.source, "TrunkCycleEraFilter")
        self.assertIn("TrunkHasCardInEra(next - 1)", body)
        has_body = _body(self.source, "TrunkHasCardInEra")
        self.assertIn("Card_GetEra(i) == era", has_body)
        self.assertIn("NUM_TRUE_CARDS", has_body)

    def test_cycle_redraws_rows_and_uploads_them(self):
        # ApplyNewSortMode only rebuilds the card array; the redraw calls must follow it.
        body = _body(self.source, "TrunkCycleEraFilter")
        self.assertIn("sub_800A3D8(3);", body)
        self.assertIn("sub_800ABB4();", body)
        apply_pos = body.index("ApplyNewSortMode__Replacement(gTrunkMenu.sortMode);")
        self.assertLess(apply_pos, body.index("sub_800A3D8(3);"))
        self.assertLess(apply_pos, body.index("sub_800ABB4();"))
        self.assertLess(body.index("sub_800ABB4();"), body.index("SFX_SELECT"))

    def test_init_resets_era_filter_and_r_latch(self):
        body = _body(self.source, "InitTrunkData__Replacement")
        self.assertIn("gTrunkEraFilter = TRUNK_ERA_FILTER_ALL;", body)
        self.assertIn("gTrunkRTapArmed = 0;", body)
        self.assertLess(
            body.index("gTrunkEraFilter = TRUNK_ERA_FILTER_ALL;"),
            body.index("RebuildVisibleTrunkCardList();"),
        )


class StartMenuEraFilterResetTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = START_MENU_HOOKS.read_text(encoding="utf-8")

    def test_init_start_menu_clears_era_filter_enabled(self):
        body = _body(self.source, "InitStartMenu__Replacement")
        self.assertTrue(body.lstrip().startswith("gTrunkEraFilterEnabled = FALSE;"))

    def test_init_start_menu_from_script_clears_era_filter_enabled(self):
        body = _body(self.source, "InitStartMenuFromScript__Replacement")
        self.assertTrue(body.lstrip().startswith("gTrunkEraFilterEnabled = FALSE;"))


class TrunkEraFilterEventTests(unittest.TestCase):
    def test_lynjump_entry_for_trunk_process_input(self):
        text = LYN_JUMP_EVENT.read_text(encoding="utf-8")
        self.assertRegex(
            text,
            r"PUSH\nORG \$8644\nALIGN 4\nWORD \$46C04778 \$E59FC000 \$E12FFF1C\n"
            r"POIN TrunkProcessInput__Replacement\nPOP",
        )


class TrunkEraFilterStartMenuTests(unittest.TestCase):
    def test_out_of_duel_trunk_calls_set_and_clear_gate(self):
        text = START_MENU_HOOKS.read_text(encoding="utf-8")
        calls = list(re.finditer(r"TrunkMenuMain\(\);", text))
        self.assertEqual(len(calls), 2)
        for match in calls:
            before = text[: match.start()]
            after = text[match.end():]
            self.assertTrue(
                before.rstrip().endswith("gTrunkEraFilterEnabled = TRUE;"),
                msg="flag must be set TRUE right before TrunkMenuMain()",
            )
            self.assertTrue(
                after.lstrip().startswith("gTrunkEraFilterEnabled = FALSE;"),
                msg="flag must be cleared right after TrunkMenuMain()",
            )


class TrunkEraFilterRamMapTests(unittest.TestCase):
    def test_ram_map_declares_all_bytes(self):
        text = RAM_MAP_EWRAM.read_text(encoding="utf-8")
        self.assertRegex(
            text, r"(?m)^_kernel_malloc_ewram gTrunkEraFilterEnabled, 0x1$"
        )
        self.assertRegex(
            text, r"(?m)^_kernel_malloc_ewram gTrunkEraFilter, 0x1$"
        )
        self.assertRegex(
            text, r"(?m)^_kernel_malloc_ewram gTrunkRTapArmed, 0x1$"
        )


if __name__ == "__main__":
    unittest.main()
