"""INF15 F1 and F2: the SK_SEARCH gate needs one empty hand slot.

A search adds a card to the hand. With a full hand the add moves nothing, so the activation is refused (the Spell stays Set).
The gate takes handFreed (an earlier step of the same entry sent a hand card to the Graveyard) as room, as SK_ADD_FROM_GY does.
Proofs are emulator layouts 549 to 552 (documentation/effect-data-system.md, INF15 section)."""
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
DOC = ROOT / "documentation" / "effect-data-system.md"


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


class SearchGateHandRoomTests(unittest.TestCase):
    def test_search_gate_takes_hand_freed_flag(self):
        source = _read(OPS_C)
        self.assertIn("static u8 SearchGateHolds(u8 controller, const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 handFreed)", source)
        self.assertIn("return SearchGateHolds(controller, &plain, run, handFreed);", source)

    def test_search_gate_requires_free_hand_slot_unless_freed(self):
        body = _function_body(_read(OPS_C), "static u8 SearchGateHolds(")
        self.assertRegex(body, r"if \(!handFreed && CountEmptyHandZones\(controller\) < 1\)\s*return FALSE;")
        # The room test comes before any Deck count, so a full hand never reaches the Deck probe.
        self.assertLess(body.index("CountEmptyHandZones"), body.index("CountDeckFor"))


class Inf14DocTests(unittest.TestCase):
    def test_layout_549_paragraph_records_fixed_script(self):
        text = _read(DOC)
        self.assertIn("INF15 (F2): the INF14 script for 549 did not dismiss the start banner", text)
        self.assertIn("wait 1200, A (dismiss), UP to the backrow, A (Set card), A (Activate)", text)
        self.assertIn("/home/user/shots/inf15_3", text)
        self.assertIn("/home/user/shots/inf15_5", text)


if __name__ == "__main__":
    unittest.main()
