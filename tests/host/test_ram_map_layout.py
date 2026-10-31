#!/usr/bin/env python3

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

from ram_map_layout import (  # noqa: E402
    Allocation,
    load_size_constants,
    natural_alignment,
    parse_region_allocations,
    read_ram_map_text,
    simulate_bump,
    validate_allocation_alignment,
    validate_card_growth,
    validate_qty_cluster_integrity,
    validate_ram_map_layout,
)


class RamMapLayoutTests(unittest.TestCase):
    def test_repo_layout_passes(self):
        errors = validate_ram_map_layout()
        self.assertEqual(errors, [])

    def test_qty_cluster_rejects_interleaved_effect_state(self):
        allocs = [
            Allocation("gCustomTrunkCardQty", "CUSTOM_CARD_QTY_BYTES", 1),
            Allocation("gGreatMajuGarzettBoardStats", "0x64", 2),
            Allocation("gCustomShopTempCardQty", "CUSTOM_CARD_QTY_BYTES", 3),
        ]
        errors = validate_qty_cluster_integrity(allocs)
        self.assertTrue(errors)
        self.assertIn("gGreatMajuGarzettBoardStats", errors[0])

    def test_card_growth_simulation_passes_for_repo(self):
        errors = validate_card_growth(
            parse_region_allocations(read_ram_map_text(), "ewram"),
            total_cards=0x038D,
            custom_start=0x0321,
        )
        self.assertEqual(errors, [])

    def test_alignment_rejects_odd_u16_allocation(self):
        constants = load_size_constants()
        allocs = [
            Allocation("leading_byte", "1", 1),
            Allocation("misaligned_u16", "2", 2),
        ]
        regions, _ = simulate_bump(allocs, 0x03007E00, 0x03001678, constants)
        errors = validate_allocation_alignment(regions, "IWRAM")
        self.assertEqual(len(errors), 1)
        self.assertIn("misaligned_u16", errors[0])

    def test_alignment_accepts_padded_u16_allocation(self):
        constants = load_size_constants()
        allocs = [
            Allocation("leading_byte", "1", 1),
            Allocation("alignment_pad", "1", 2),
            Allocation("aligned_u16", "2", 3),
        ]
        regions, _ = simulate_bump(allocs, 0x03007E00, 0x03001678, constants)
        errors = validate_allocation_alignment(regions, "IWRAM")
        self.assertEqual(errors, [])

    def test_ewram_align4_keeps_u16_even_without_pad(self):
        """_kernel_malloc_ewram applies & ~3; simulator must match."""
        constants = load_size_constants()
        allocs = [
            Allocation("leading_byte", "1", 1),
            Allocation("u16_no_pad", "2", 2),
        ]
        regions, _ = simulate_bump(
            allocs, 0x02040000, 0x02025840, constants, align=4
        )
        errors = validate_allocation_alignment(regions, "EWRAM")
        self.assertEqual(errors, [])
        self.assertEqual(regions[1].start % 4, 0)

    def test_iwram_natural_align_keeps_words_aligned_without_pad(self):
        """_kernel_malloc aligns to min(size, 4); simulator must match."""
        constants = load_size_constants()
        allocs = [
            Allocation("leading_byte", "1", 1),
            Allocation("u16_no_pad", "2", 2),
            Allocation("bool32_no_pad", "4", 3),
            Allocation("odd_struct", "0x0B", 4),
            Allocation("trailing_byte", "1", 5),
        ]
        regions, _ = simulate_bump(
            allocs, 0x03007E00, 0x03001678, constants, natural_align=True
        )
        self.assertEqual(validate_allocation_alignment(regions, "IWRAM"), [])
        self.assertEqual(regions[1].start % 2, 0)
        self.assertEqual(regions[2].start % 4, 0)
        self.assertEqual(regions[3].start % 4, 0)
        self.assertEqual(regions[4].start, regions[3].start - 1)

    def test_alignment_rejects_unaligned_word_allocation(self):
        constants = load_size_constants()
        allocs = [
            Allocation("leading_u16", "2", 1),
            Allocation("misaligned_bool32", "4", 2),
        ]
        regions, _ = simulate_bump(allocs, 0x03007E00, 0x03001678, constants)
        errors = validate_allocation_alignment(regions, "IWRAM")
        self.assertEqual(len(errors), 1)
        self.assertIn("misaligned_bool32", errors[0])

    def test_explicit_aligned_allocation_is_parsed(self):
        text = (
            "@ IWRAM free space\n"
            "_kernel_malloc a_byte, 1\n"
            "_kernel_malloc_aligned a_u64, 8, 8\n"
            "@ Flash storage (SRAM)\n"
        )
        allocs = parse_region_allocations(text, "iwram")
        self.assertEqual([a.name for a in allocs], ["a_byte", "a_u64"])
        self.assertEqual(allocs[1].align, 8)
        regions, _ = simulate_bump(
            allocs, 0x03007E00, 0x03001678, load_size_constants(), natural_align=True
        )
        self.assertEqual(regions[1].start % 8, 0)

    def test_repo_iwram_allocations_naturally_aligned(self):
        """Every IWRAM global (incl. custom map bool32 flags) sits on its natural boundary."""
        constants = load_size_constants()
        allocs = parse_region_allocations(read_ram_map_text(), "iwram")
        names = {alloc.name for alloc in allocs}
        for required in ("gCustomMapActive", "gCustomMapOverridePending", "gAiDuelMemory"):
            self.assertIn(required, names)
        regions, _ = simulate_bump(
            allocs, 0x03007E00, 0x03001678, constants, natural_align=True
        )
        for region in regions:
            self.assertEqual(
                region.start % natural_alignment(region.size),
                0,
                msg=f"{region.name} at {region.start:#x} (size {region.size})",
            )

    def test_repo_has_no_misaligned_u16_allocations(self):
        errors = validate_ram_map_layout()
        alignment_errors = [error for error in errors if "2-byte aligned" in error]
        self.assertEqual(alignment_errors, [], msg="\n".join(alignment_errors))


if __name__ == "__main__":
    unittest.main()
