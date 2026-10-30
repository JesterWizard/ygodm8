"""PickZone A handler: a resolver that only records its choice must still finish the pick.

Duel_HandlePickZoneA used to skip its cleanup whenever gDuelCursor.state was still DUEL_CURSOR_PICK_ZONE after the
resolver ran, meaning "the resolver re-entered targeting (Mobius-style multi-pick)". A resolver that only records
its choice (the skeleton pick, src_custom/effect_system/effect_skeleton_pick.c ResolvePickFieldTarget) never changes
the state, so the cleanup was skipped, the state stayed PICK, and the blocking Duel_RunPickZoneInputLoop spun on A
forever. gPickZoneReentered (asm/ram_map_ewram.s) is set by Duel_EnterPickZoneTargetingFromRow and cleared before each
resolver, and the early return now needs both the PICK state and that flag.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
EWRAM_S = ROOT / "asm" / "ram_map_ewram.s"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    return text[start:text.index("\n}\n", start)]


class TestPickZoneReentry(unittest.TestCase):
    def test_flag_is_one_byte_in_ram_map(self):
        text = _read(EWRAM_S)
        self.assertRegex(text, r"_kernel_malloc_ewram gPickZoneReentered, 1\b")

    def test_flag_is_declared_in_header(self):
        self.assertIn("extern u8 gPickZoneReentered;", _read(DUEL_HELPERS_H))

    def test_entering_targeting_sets_flag(self):
        body = _function_body(_read(DUEL_HELPERS_C), "void Duel_EnterPickZoneTargetingFromRow(u8 fromFixedRow)")
        state_at = body.index("gDuelCursor.state = DUEL_CURSOR_PICK_ZONE;")
        flag_at = body.index("gPickZoneReentered = TRUE;")
        self.assertGreater(flag_at, state_at)

    def test_handler_clears_flag_before_resolver(self):
        body = _function_body(_read(DUEL_HELPERS_C), "void Duel_HandlePickZoneA(void)")
        clear_at = body.index("gPickZoneReentered = FALSE;")
        resolve_at = body.index("gPickZoneState.resolver(targetRow, targetCol);")
        self.assertLess(clear_at, resolve_at)

    def test_early_return_needs_state_and_flag(self):
        body = _function_body(_read(DUEL_HELPERS_C), "void Duel_HandlePickZoneA(void)")
        self.assertIn("if (gDuelCursor.state == DUEL_CURSOR_PICK_ZONE && gPickZoneReentered)\n    return;", body)
        # The bare state test is the bug: it treats "still PICK" as "re-entered".
        self.assertIsNone(re.search(r"if \(gDuelCursor\.state == DUEL_CURSOR_PICK_ZONE\)\s*return;", body))


if __name__ == "__main__":
    unittest.main()
