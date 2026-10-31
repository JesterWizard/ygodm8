"""Build-time Effect registry: the runtime must not keep an index in ROM-resident data.

The generator (tools/generate_effect_scripts.py) emits sEffectRegistry, the event
index and the kind mask as const tables; these tests check the emitted text and the
generator's parsing against the real manifest.
"""

from __future__ import annotations

import importlib.util
import json
import re
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EFFECT_SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _registry_card_tokens(text: str) -> list[str]:
    """First token (cardId) of every struct Effect row: rows start with a line `  {`."""
    lines = text.splitlines()
    tokens = []
    for i, line in enumerate(lines):
        if line == "  {":
            tokens.append(lines[i + 1].strip().rstrip(","))
    return tokens


def _u16_array_values(text: str, decl: str) -> list[int]:
    start = text.index(decl)
    body_start = text.index("{", start) + 1
    body_end = text.index("};", body_start)
    return [int(v) for v in re.findall(r"\d+", text[body_start:body_end])]


class TestEffectRegistryBuildTime(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
        cls.registry_text = GEN.render_registry(MANIFEST)
        cls.committed_text = REGISTRY_INC.read_text(encoding="utf-8")

    def test_no_append_data_in_effect_runtime(self):
        self.assertNotIn("APPEND_DATA", EFFECT_C.read_text(encoding="utf-8"))
        self.assertNotIn("APPEND_DATA", EFFECT_SCRIPTS_C.read_text(encoding="utf-8"))

    def test_registry_card_ids_are_sorted(self):
        ids = GEN.load_card_ids()
        tokens = _registry_card_tokens(self.registry_text)
        # One token per registry row: a trigger entry can emit several rows (e.g. ON_DESTROYED).
        self.assertEqual(len(tokens), len(GEN.build_registry_rows(self.manifest)[0]))
        values = [ids[t] for t in tokens]  # KeyError here means an unresolved cardId
        self.assertEqual(values, sorted(values))  # non-decreasing sort by numeric cardId

    def test_event_start_table_shape(self):
        event_order = GEN.load_event_order()
        starts = _u16_array_values(self.registry_text, "sEffectEventStart[EFFECT_EVENT_COUNT + 1]")
        self.assertEqual(len(starts), len(event_order) + 1)
        self.assertEqual(starts, sorted(starts))
        self.assertEqual(starts[0], 0)

        event_rows = _u16_array_values(self.registry_text, "sEffectEventRows[]")
        self.assertEqual(starts[-1], len(event_rows))

    def test_every_effect_row_is_in_registry(self):
        tokens = set(_registry_card_tokens(self.registry_text))
        for entry in self.manifest["effects"]:
            self.assertIn(entry["cardId"], tokens)

    def test_manifest_effects_array_has_30_rows(self):
        self.assertEqual(len(self.manifest["effects"]), 27)  # V4 removes the Call CARD_NONE ON_TURN_STANDBY row (28 - 1)  # F1 removes MORPHTRONIC_MAP ON_DESTROY (29 - 1)  # G10 removes ANCIENT_GEAR_TANK ON_DESTROY (30 - 1)  # G9 removes DARK_CITY_AT_MIDNIGHT ON_SUMMON and ON_DESTROY (32 - 2)
        table_text = (ROOT / "src_custom" / "generated" / "effect_scripts_table.inc").read_text(encoding="utf-8")
        generated_scripts = re.findall(r"^    ARRAY_COUNT\(s\w+Steps\),$", table_text, re.M)
        # A RULE entry is passive flags only: it gets no step array.
        scripts = [s for s in self.manifest["scripts"] if s.get("trigger") != "RULE"]
        self.assertEqual(len(generated_scripts), len(scripts))

    def test_registry_count_macro_matches_rows(self):
        m = re.search(r"#define EFFECT_REGISTRY_COUNT (\d+)", self.registry_text)
        self.assertIsNotNone(m)
        self.assertEqual(int(m.group(1)), len(_registry_card_tokens(self.registry_text)))
        self.assertEqual(int(m.group(1)), len(GEN.build_registry_rows(self.manifest)[0]))

    def test_committed_registry_matches_generator(self):
        self.assertEqual(self.committed_text, self.registry_text)

    def test_generator_rejects_unknown_card_id(self):
        bad = json.loads(json.dumps(self.manifest))
        bad["effects"][0]["cardId"] = "NOT_A_REAL_CARD_FOR_T1"
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "bad_manifest.json"
            path.write_text(json.dumps(bad), encoding="utf-8")
            with self.assertRaises(SystemExit) as ctx:
                GEN.render_registry(path)
        self.assertIn("unknown cardId", str(ctx.exception))

    def test_generator_rejects_trigger_with_activate_code(self):
        bad = json.loads(json.dumps(self.manifest))
        bad["effects"][1]["code"] = "ACTIVATE"
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "bad_manifest.json"
            path.write_text(json.dumps(bad), encoding="utf-8")
            with self.assertRaises(SystemExit):
                GEN.render_registry(path)


if __name__ == "__main__":
    unittest.main()
