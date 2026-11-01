"""Checks on the permanent-effect override table in src_custom/permanent_effect_hooks.c.

The table sPermanentEffectOverrides[] is const data (in .text) and is searched linearly by GetPermanentEffectOverride,
so it must not depend on any writable APPEND_DATA state (ROM, writes are lost). Each row names a card and two functions.
The skeleton dispatch (EffectDispatch) runs before the override, so a row for a card that has a manifest script is dead.
A row whose shouldActivate only returns FALSE/0 is a stub that the vanilla handler should keep covering.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HOOKS_C = ROOT / "src_custom" / "permanent_effect_hooks.c"
SRC_CUSTOM = ROOT / "src_custom"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"

TABLE_DECL = "static const PermanentEffectOverride sPermanentEffectOverrides[]"
TABLE_END = "/* END PERMANENT EFFECT OVERRIDES */"

ROW_RE = re.compile(
    r"\{\s*\.cardId\s*=\s*(\w+)\s*,\s*\.shouldActivate\s*=\s*(\w+)\s*,\s*\.activate\s*=\s*(\w+)\s*,\s*\}"
)
# A body whose only effect is to return FALSE/0, with an optional "(void)gActiveEffect;" no-op before it.
STUB_BODY_RE = re.compile(r"^(\(void\)\s*gActiveEffect\s*;\s*)?return\s+(FALSE|0)\s*;$")
APPEND_DATA_RE = re.compile(r"\bAPPEND_DATA\b")


def strip_comments(text: str) -> str:
    """Blanks out comments but keeps newlines so line numbers stay right."""
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.DOTALL)
    return re.sub(r"//[^\n]*", "", text)


def load_table_text(hooks_text: str) -> str:
    start = hooks_text.index(TABLE_DECL)
    end = hooks_text.index(TABLE_END, start)
    return hooks_text[start:end]


def parse_rows(hooks_text: str) -> list[tuple[str, str, str]]:
    body = load_table_text(hooks_text)
    body = body[body.index("{") + 1:]  # drop the declarator, keep the initialiser
    return ROW_RE.findall(strip_comments(body))


def function_definitions(name: str, tree_text: dict[str, str]) -> list[tuple[str, str]]:
    """(relative path, body text) for every `name(void) {` definition under src_custom."""
    found = []
    pattern = re.compile(r"\b%s\(void\)\s*\{" % re.escape(name))
    for rel, text in tree_text.items():
        clean = strip_comments(text)
        for match in pattern.finditer(clean):
            i = match.end() - 1
            depth = 0
            j = i
            while j < len(clean):
                if clean[j] == "{":
                    depth += 1
                elif clean[j] == "}":
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            found.append((rel, clean[i + 1:j]))
    return found


def normalise_body(body: str) -> str:
    return " ".join(body.split())


class PermanentEffectOverrideTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.hooks_text = HOOKS_C.read_text(encoding="utf-8")
        cls.rows = parse_rows(cls.hooks_text)
        cls.tree_text = {
            path.relative_to(ROOT).as_posix(): path.read_text(encoding="utf-8", errors="replace")
            for path in sorted(SRC_CUSTOM.rglob("*.c"))
        }
        manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
        cls.scripted_cards = {entry["cardId"] for entry in manifest["scripts"]}

    def test_table_parses_to_rows(self):
        # Sanity check on the parser: the table is non-empty and every row matched the row pattern.
        table = load_table_text(self.hooks_text)
        self.assertGreater(len(self.rows), 0)
        self.assertEqual(len(self.rows), table.count(".cardId"))

    def test_no_writable_append_data_in_hooks_file(self):
        clean = strip_comments(self.hooks_text)
        offending = []
        for line_no, line in enumerate(clean.splitlines(), start=1):
            if APPEND_DATA_RE.search(line) and not re.search(r"\bconst\b", line):
                offending.append(line_no)
        self.assertEqual(
            offending,
            [],
            "writable APPEND_DATA in permanent_effect_hooks.c is lost in ROM (lines %s); use EWRAM instead" % offending,
        )

    def test_no_duplicate_card_ids(self):
        ids = [card for card, _, _ in self.rows]
        duplicates = sorted({card for card in ids if ids.count(card) > 1})
        self.assertEqual(duplicates, [], "duplicate cardId in sPermanentEffectOverrides: the first row wins")

    def test_every_named_function_is_defined_under_src_custom(self):
        missing = []
        for card, should, activate in self.rows:
            for name in (should, activate):
                if not function_definitions(name, self.tree_text):
                    missing.append(f"{card}: {name}")
        self.assertEqual(missing, [], "override functions with no `name(void) {` definition under src_custom")

    def test_no_row_is_a_scripted_card(self):
        # EffectDispatch (skeleton manifest) runs before the override, so these rows could never run.
        dead = sorted(card for card, _, _ in self.rows if card in self.scripted_cards)
        self.assertEqual(dead, [], "override rows for cards that have a manifest script in tools/effect_scripts_manifest.json")

    def test_no_stub_should_activate(self):
        stubs = []
        for card, should, _ in self.rows:
            for rel, body in function_definitions(should, self.tree_text):
                if STUB_BODY_RE.match(normalise_body(body)):
                    stubs.append(f"{card}: {should} in {rel}")
        self.assertEqual(stubs, [], "stub shouldActivate (only returns FALSE/0); delete the row so vanilla handles the card")


if __name__ == "__main__":
    unittest.main()
