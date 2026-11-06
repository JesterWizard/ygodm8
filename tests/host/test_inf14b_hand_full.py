"""INF14b: a card added to a FULL hand must not leave the Deck.

The vanilla FirstEmptyZoneInRow returns 0 (not -1) when the base hand is full, so every "has room" test in src_custom
either passed on a full hand or wrote slot 0. Duel_FirstEmptyHandSlot (duel_helpers.c) returns -1 for a full hand, and
Duel_AddDeckCardToHand checks it before Duel_RemoveDeckCardAt. Every src_custom hand caller now goes through the helper."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC_CUSTOM = ROOT / "src_custom"
DUEL_HELPERS_C = SRC_CUSTOM / "duel_helpers.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"

# Hand callers that may keep FirstEmptyZoneInRow(gTurnHands...) on purpose: none so far. Add "path:line" with a reason if needed.
ALLOWLIST = {}

HAND_PATTERN = re.compile(r"FirstEmptyZoneInRow\s*\(\s*gTurnHands\b")
NEG_CHECK_PATTERN = re.compile(r"FirstEmptyZoneInRow\s*\(\s*gTurnHands\b[^;]*?\)\s*(<\s*0|==\s*-1)")


def _read(path):
    return path.read_text(encoding="utf-8", errors="replace")


def _function_body(source, signature):
    start = source.index(signature)
    brace = source.index("{", start)
    depth = 0
    for i in range(brace, len(source)):
        if source[i] == "{":
            depth += 1
        elif source[i] == "}":
            depth -= 1
            if depth == 0:
                return source[brace:i + 1]
    raise AssertionError("unterminated body: " + signature)


class HandFullDeckSafetyTests(unittest.TestCase):
    def test_helper_is_declared_and_defined(self):
        self.assertIn("s8 Duel_FirstEmptyHandSlot(u8 duelist);", _read(DUEL_HELPERS_H))
        self.assertRegex(_read(DUEL_HELPERS_C), r"s8 Duel_FirstEmptyHandSlot\(u8 duelist\)\s*\{")

    def test_helper_returns_minus_one_when_full(self):
        body = _function_body(_read(DUEL_HELPERS_C), "s8 Duel_FirstEmptyHandSlot(u8 duelist)")
        self.assertIn("ExpandedHand_MaxSlots()", body)
        self.assertIn("ExpandedHand_ZoneAtHandRow(gTurnHands[duelist], col)", body)
        self.assertIn("return -1;", body)
        self.assertNotIn("FirstEmptyZoneInRow", body)

    def test_add_deck_card_to_hand_checks_room_before_deck_removal(self):
        body = _function_body(_read(DUEL_HELPERS_C), "enum DuelActionResult Duel_AddDeckCardToHand(")
        helper_at = body.find("Duel_FirstEmptyHandSlot(duelist)")
        remove_at = body.find("Duel_RemoveDeckCardAt(")
        self.assertNotEqual(helper_at, -1, "Duel_AddDeckCardToHand must call Duel_FirstEmptyHandSlot")
        self.assertNotEqual(remove_at, -1)
        self.assertLess(helper_at, remove_at, "room check must come before Duel_RemoveDeckCardAt")
        self.assertNotIn("FirstEmptyZoneInRow", body)
        # The full-hand refusal is NO_ZONE, returned before the Deck is touched.
        guard = body[helper_at:remove_at]
        self.assertRegex(guard, r"if\s*\(\s*handZone\s*<\s*0\s*\)\s*return\s+DUEL_ACTION_NO_ZONE;")

    def test_no_hand_has_room_test_uses_vanilla_first_empty(self):
        offenders = []
        for path in sorted(SRC_CUSTOM.rglob("*.c")) + sorted(SRC_CUSTOM.rglob("*.h")):
            rel = path.relative_to(ROOT).as_posix()
            text = _read(path)
            for m in HAND_PATTERN.finditer(text):
                line = text.count("\n", 0, m.start()) + 1
                key = f"{rel}:{line}"
                if key not in ALLOWLIST:
                    offenders.append(key)
        self.assertEqual(offenders, [], "FirstEmptyZoneInRow(gTurnHands...) left in src_custom: use Duel_FirstEmptyHandSlot")

    def test_no_negative_compare_on_hand_zone_remains(self):
        offenders = []
        for path in sorted(SRC_CUSTOM.rglob("*.c")):
            rel = path.relative_to(ROOT).as_posix()
            text = _read(path)
            for m in NEG_CHECK_PATTERN.finditer(text):
                line = text.count("\n", 0, m.start()) + 1
                key = f"{rel}:{line}"
                if key not in ALLOWLIST:
                    offenders.append(key)
        self.assertEqual(offenders, [])

    def test_amazoness_chain_master_takes_nothing_on_full_hand(self):
        text = _read(SRC_CUSTOM / "activated_effects" / "amazoness_chain_master.c")
        body = _function_body(text, "static void TransferRandomOpponentHandCard(void)")
        self.assertIn("Duel_FirstEmptyHandSlot(ACTIVE_DUELIST)", body)
        guard = body.index("if (destZone < 0)")
        self.assertLess(guard, body.index("ClearZone(gTurnHands[INACTIVE_DUELIST][i])"))


if __name__ == "__main__":
    unittest.main()
