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
        self.assertIn("sub_800A3D8(2);", body)
        self.assertIn("LoadCharblock0();", body)
        self.assertIn("sub_800ABB4();", body)
        apply_pos = body.index("ApplyNewSortMode__Replacement(gTrunkMenu.sortMode);")
        self.assertLess(apply_pos, body.index("sub_800A3D8(2);"))
        self.assertLess(body.index("sub_800A3D8(2);"), body.index("LoadCharblock0();"))
        self.assertLess(body.index("LoadCharblock0();"), body.index("sub_800ABB4();"))
        self.assertLess(body.index("sub_800ABB4();"), body.index("SFX_SELECT"))

    def test_cycle_redraws_header_via_full_redraw(self):
        # Mode 2 re-runs sub_8009228 (title map) and sub_8009784 (header + era label).
        body = _body(self.source, "TrunkCycleEraFilter")
        self.assertIn("sub_800A3D8(2);", body)
        self.assertNotIn("sub_800A3D8(3);", body)


class TrunkEraLabelHeaderTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.source = TRUNK_HOOKS.read_text(encoding="utf-8")

    def test_header_replacement_is_wired_and_calls_label(self):
        self.assertIn("LYN_REPLACE_CHECK(sub_8009784);", self.source)
        body = _body(self.source, "sub_8009784__Replacement")
        self.assertIn("TrunkDrawEraLabel();", body)
        self.assertLess(
            body.index("gVr.b[0x5C3A] = 0x5209;"), body.index("TrunkDrawEraLabel();")
        )

    def test_header_replacement_matches_vanilla_body(self):
        # src/trunk.c spells the signature "void sub_8009784 (void) {", so extract it directly.
        trunk_c = (ROOT / "src" / "trunk.c").read_text(encoding="utf-8")
        match = re.search(r"void sub_8009784 \(void\) \{", trunk_c)
        self.assertIsNotNone(match)
        end = trunk_c.index("\n}\n", match.end())
        # The header strings are copies under new names (static data cannot be shared).
        renamed = {"g8090B94": "kTrunkHeaderSlash", "g8090B98": "kTrunkHeaderCols"}
        vanilla_lines = [
            l.strip()
            for l in trunk_c[match.end():end].splitlines()
            if l.strip()
        ]
        vanilla_lines = [
            re.sub(r"\b(g8090B94|g8090B98)\b", lambda m: renamed[m.group(1)], l)
            for l in vanilla_lines
        ]
        body = _body(self.source, "sub_8009784__Replacement")
        replacement_lines = [l.strip() for l in body.splitlines() if l.strip()]
        self.assertEqual(replacement_lines[: len(vanilla_lines)], vanilla_lines)
        self.assertEqual(replacement_lines[len(vanilla_lines):], ["TrunkDrawEraLabel();"])

    def test_label_strings_are_defined(self):
        for symbol, text in (
            ("kEraLabelPreGX", "Pre-GX"),
            ("kEraLabelGX", "GX"),
            ("kEraLabel5DS", "5D's"),
            ("kEraLabelZexal", "Zexal "),
            ("kEraLabelArcV", "Arc-V "),
            ("kEraLabelVrains", "VRAINS"),
        ):
            with self.subTest(symbol=symbol):
                self.assertIn(
                    f'static const u8 {symbol}[] APPEND_TEXT = "{text}";', self.source
                )
                self.assertLessEqual(len(text), 8)

    def test_label_maps_every_era_and_defaults_to_vrains(self):
        body = _body(self.source, "TrunkEraLabelText")
        for era, symbol in (
            ("CARD_ERA_PRE_GX", "kEraLabelPreGX"),
            ("CARD_ERA_GX", "kEraLabelGX"),
            ("CARD_ERA_5DS", "kEraLabel5DS"),
            ("CARD_ERA_ZEXAL", "kEraLabelZexal"),
            ("CARD_ERA_ARC_V", "kEraLabelArcV"),
        ):
            with self.subTest(era=era):
                self.assertIn(f"case {era}:\n      return {symbol};", body)
        self.assertIn("default:\n      return kEraLabelVrains;", body)

    def test_draw_is_gated_on_active_filter(self):
        body = _body(self.source, "TrunkDrawEraLabel")
        self.assertIn("if (!TrunkEraFilterActive())\n    return;", body)
        self.assertIn("TrunkEraLabelText(gTrunkEraFilter - 1)", body)

    def test_draw_uses_free_glyph_tiles_and_title_palette_bank(self):
        self.assertIn("#define TRUNK_ERA_LABEL_TILE 64", self.source)
        # Palette bank 1 (title bank); index 13 is the dark navy the glyphs are recoloured to.
        self.assertIn("#define TRUNK_ERA_LABEL_ENTRY 0x1000", self.source)
        self.assertIn("#define TRUNK_ERA_LABEL_COLOUR 13", self.source)
        body = _body(self.source, "TrunkDrawEraLabel")
        self.assertIn("CpuFill16(0, glyphs, 24 * 32);", body)
        self.assertIn("CopyStringTilesToVRAMBuffer(glyphs, label, 0x901);", body)
        self.assertIn("if (lo == 1)\n      lo = TRUNK_ERA_LABEL_COLOUR;", body)
        self.assertIn("TRUNK_ERA_LABEL_ENTRY | (TRUNK_ERA_LABEL_TILE + g8DF811C[i])", body)
        self.assertIn("TRUNK_ERA_LABEL_ENTRY | (TRUNK_ERA_LABEL_TILE + g8DF811C[i] + 2)", body)
        self.assertLess(
            body.index("CopyStringTilesToVRAMBuffer(glyphs, label, 0x901);"),
            body.index("TRUNK_ERA_LABEL_COLOUR;"),
        )
        self.assertIn("sbb->sbb17[0][1 + i]", body)
        self.assertIn("sbb->sbb17[1][1 + i]", body)

    def test_draw_blanks_title_rows_and_cols(self):
        body = _body(self.source, "TrunkDrawEraLabel")
        self.assertIn("sbb->sbb7[r][c] = TRUNK_ERA_TITLE_BLANK_ENTRY;", body)
        self.assertIn("r < 3", body)
        self.assertIn("c < 9", body)
        self.assertIn("#define TRUNK_ERA_TITLE_BLANK_ENTRY 0x1008", self.source)

    def test_header_strings_are_copied_verbatim(self):
        self.assertIn('kTrunkHeaderSlash[] APPEND_TEXT = __("／");', self.source)
        self.assertIn("kTrunkHeaderCols[] APPEND_TEXT = __(", self.source)
        self.assertIn('"No" "NM" "AT" "DF" "TY" "SU" "QT" "CS" "ST" "EF"', self.source)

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
