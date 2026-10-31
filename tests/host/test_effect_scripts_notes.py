"""Design notes for effect script entries live in tools/effect_scripts_notes.json, not in the manifest.

The manifest entries carry no "comment" key (the generator refuses one), and every note still names a
card (and, when tagged, a trigger or code) that has a manifest entry, so notes do not outlive their entry.
"""

from __future__ import annotations

import importlib.util
import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


class EffectScriptNotesTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.scripts = json.loads(MANIFEST.read_text(encoding="utf-8"))["scripts"]
        cls.notes = json.loads(NOTES.read_text(encoding="utf-8"))["notes"]

    def test_manifest_entries_have_no_comments(self):
        self.assertEqual([s["cardId"] for s in self.scripts if "comment" in s], [])

    def test_every_note_matches_a_manifest_entry(self):
        tags = {}
        for s in self.scripts:
            tags.setdefault(s["cardId"], set()).add(s.get("trigger") or s.get("code"))
        for card_id, notes in self.notes.items():
            self.assertIn(card_id, tags, f"note for {card_id} has no manifest entry")
            self.assertIsInstance(notes, list)
            for n in notes:
                self.assertTrue(n.get("note"), f"{card_id}: empty note")
                if "entry" in n:
                    self.assertIn(n["entry"], tags[card_id], f"{card_id}: no {n['entry']} entry")

    def test_generator_refuses_entry_comment(self):
        gen = _load_generator()
        with self.assertRaises(SystemExit) as cm:
            gen.check_no_entry_comments([{"cardId": "HEAVY_STORM", "comment": "x"}])
        self.assertIn("effect_scripts_notes.json", str(cm.exception))


if __name__ == "__main__":
    unittest.main()
