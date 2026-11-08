"""HiddenTemplesOfNecrovalley_CheckAfterFieldChange fast path: cheap check first."""

from __future__ import annotations

import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "src_custom/spell_effects/hidden_temples_of_necrovalley.c"


def function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace : i + 1]
    raise AssertionError("unterminated function body")


class TestHiddenTemplesFieldChangeFastPath(unittest.TestCase):
    def test_face_up_check_precedes_gravekeeper_check(self):
        text = SRC.read_text(encoding="utf-8")
        body = function_body(text, "void HiddenTemplesOfNecrovalley_CheckAfterFieldChange(void)")
        self.assertIn("if (!FaceUpHiddenTemplesOnField())", body)
        self.assertIn("FieldHasGravekeeperMonster()", body)
        self.assertLess(
            body.index("if (!FaceUpHiddenTemplesOnField())"),
            body.index("FieldHasGravekeeperMonster()"),
        )

    def test_helper_exists_and_is_static(self):
        text = SRC.read_text(encoding="utf-8")
        self.assertIn("static u8 FaceUpHiddenTemplesOnField(void)", text)
        helper = function_body(text, "static u8 FaceUpHiddenTemplesOnField(void)")
        self.assertIn("HIDDEN_TEMPLES_OF_NECROVALLEY", helper)
        self.assertIn("isFaceUp", helper)


if __name__ == "__main__":
    unittest.main()
