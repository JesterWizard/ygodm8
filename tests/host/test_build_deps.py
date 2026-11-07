"""Make dependency wiring: stale objects after a generated header/input changes.

Grep-level checks on the Makefile (no build is run):
  * every C object is compiled with -MMD -MP and its .d file is included, so headers
    (including src_custom/generated/*.inc) are tracked automatically;
  * the card-data stamp lists every header and tool input its generator reads;
  * the effect-script and spell-dispatch generated outputs are make targets with their
    full input sets (including the scanned file list, so deletions rerun them).
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAKEFILE = ROOT / "Makefile"
ADD_CARD_ART = ROOT / "tools" / "add_card_art.py"
GENERATE_EFFECT_SCRIPTS = ROOT / "tools" / "generate_effect_scripts.py"


def _logical_lines(text: str) -> list[str]:
    """Join backslash-continued lines; keep recipe lines (tab-prefixed) as they are."""
    out: list[str] = []
    buf = ""
    for raw in text.splitlines():
        if buf:
            line = buf + raw.lstrip()
        else:
            line = raw
        if line.endswith("\\"):
            buf = line[:-1].rstrip() + " "
            continue
        buf = ""
        out.append(line)
    return out


def _variables(lines: list[str]) -> dict[str, str]:
    variables: dict[str, str] = {}
    for line in lines:
        m = re.match(r"^([A-Za-z_][A-Za-z0-9_]*)\s*:?=\s*(.*)$", line)
        if m:
            variables[m.group(1)] = m.group(2).strip()
    return variables


def _expand(value: str, variables: dict[str, str], depth: int = 0) -> str:
    if depth > 20:
        return value

    def repl(m: re.Match) -> str:
        name = m.group(1)
        if name in variables:
            return _expand(variables[name], variables, depth + 1)
        return m.group(0)

    return re.sub(r"\$\((\w+)\)", repl, value)


def _rules(lines: list[str], variables: dict[str, str]) -> list[tuple[set[str], list[str]]]:
    """(expanded targets, expanded prerequisites without order-only ones) per rule line."""
    rules = []
    for line in lines:
        if not line or line[0] in "\t#" or re.match(r"^[A-Za-z_][A-Za-z0-9_]*\s*:?=", line):
            continue
        m = re.match(r"^([^:=]+?):(?!=)\s*(.*)$", line)
        if not m:
            continue
        targets = set(_expand(m.group(1), variables).split())
        prereq_text = _expand(m.group(2), variables).split("|")[0]
        rules.append((targets, prereq_text.split()))
    return rules


class BuildDependencyWiringTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        cls.text = MAKEFILE.read_text()
        cls.lines = _logical_lines(cls.text)
        cls.vars = _variables(cls.lines)
        cls.rules = _rules(cls.lines, cls.vars)

    def prereqs_of(self, target: str) -> list[str]:
        found: list[str] = []
        hits = 0
        for targets, prereqs in self.rules:
            if target in targets:
                hits += 1
                found.extend(prereqs)
        self.assertGreater(hits, 0, f"no rule with target {target!r} in Makefile")
        return found

    def assertPrereqs(self, target: str, expected: list[str]) -> None:
        prereqs = set(self.prereqs_of(target))
        missing = [p for p in expected if p not in prereqs]
        self.assertEqual([], missing, f"{target} is missing prerequisites {missing}")

    # --- C objects -----------------------------------------------------------

    def test_compile_rule_writes_dependency_files(self) -> None:
        self.assertIn("-MMD -MP -MT $$@ -MF $1/$$*.d", self.text)

    def test_special_object_rules_write_dependency_files(self) -> None:
        self.assertIn("-MMD -MP -MT $@ -MF $(C_BUILDDIR)/duel/trap_effects.d", self.text)
        self.assertIn("-MMD -MP -MT $@ -MF $(C_BUILDDIR_CUSTOM)/video_player.d", self.text)

    def test_dependency_files_are_included_for_all_c_objects(self) -> None:
        self.assertIn("C_DEPS := $(C_OBJS:.o=.d) $(CUSTOM_OBJS:.o=.d) $(CONFIGS_OBJS:.o=.d)", self.text)
        self.assertRegex(self.text, r"(?m)^-include \$\(C_DEPS\)$")

    def test_custom_objects_use_the_dependency_rule(self) -> None:
        # src_custom objects go through the same compile_c_object_rule as src/.
        self.assertRegex(self.text, r"\$\(eval \$\(call compile_c_object_rule,\$\(C_BUILDDIR_CUSTOM\),\$\(C_SUBDIR_CUSTOM\)\)\)")

    # --- card data stamp -----------------------------------------------------

    def test_card_stamp_lists_effect_enum_headers(self) -> None:
        self.assertPrereqs(
            "build/.card_generated.stamp",
            [
                "include/constants/monster_effects.h",
                "include/constants/spell_effects.h",
                "include/constants/custom_field_spells.h",
                "include/constants/custom_field_spells_generated.h",
            ],
        )

    def test_card_stamp_lists_generator_and_manifest_inputs(self) -> None:
        self.assertPrereqs(
            "build/.card_generated.stamp",
            [
                "tools/card_data_manifest.json",
                "tools/add_card_art.py",
                "tools/card_manifest.py",
                "tools/custom_card_keep_list.json",
                "configs/runtime.c",
                "src/data/cards_data.c",
                "include/constants/card_ids.h",
                "documentation/card_streamlining/era_classification.json",
            ],
        )

    def test_card_stamp_covers_every_enum_header_the_generator_parses(self) -> None:
        # Every header in add_card_art.EFFECT_ENUM_HEADERS must be a prerequisite of the stamp.
        src = ADD_CARD_ART.read_text()
        block = re.search(r"EFFECT_ENUM_HEADERS = \{(.*?)\n\}", src, re.S)
        self.assertIsNotNone(block, "EFFECT_ENUM_HEADERS not found in add_card_art.py")
        headers = re.findall(r'ROOT / "([^"]+)"', block.group(1))
        self.assertTrue(headers, "no enum headers parsed")
        self.assertPrereqs("build/.card_generated.stamp", headers)

    # --- effect scripts ------------------------------------------------------

    def test_effect_scripts_outputs_depend_on_every_generator_input(self) -> None:
        self.assertPrereqs(
            "src_custom/generated/effect_registry.inc",
            [
                "tools/effect_scripts_manifest.json",
                "tools/generate_effect_scripts.py",
                "tools/card_data_manifest.json",
                "tools/effect_scripts_notes.json",
                "include/card.h",
                "include/effect.h",
                "include/constants/card_ids.h",
                "include/constants/card_enums.h",
                "include/constants/custom_card_removed_stubs.h",
                "include/constants/duel_fields.h",
                "include/effect_events.h",
                "include/effect_system.h",
            ],
        )
        self.assertPrereqs(
            "src_custom/generated/effect_scripts_table.inc",
            ["tools/effect_scripts_manifest.json", "tools/generate_effect_scripts.py"],
        )

    def test_effect_scripts_inputs_cover_generator_reads(self) -> None:
        src = GENERATE_EFFECT_SCRIPTS.read_text()
        wanted = [
            'ROOT / "include" / "effect.h"',
            'ROOT / "include" / "card.h"',
            'ROOT / "include" / "constants" / "card_enums.h"',
            'ROOT / "include" / "constants" / "duel_fields.h"',
            'ROOT / "tools" / "card_data_manifest.json"',
            'ROOT / "tools" / "effect_scripts_notes.json"',
        ]
        prereqs = set(self.prereqs_of("src_custom/generated/effect_registry.inc"))
        for needle in wanted:
            self.assertIn(needle, src, f"generator no longer reads {needle}; update this test")
        for rel in [
            "include/effect.h",
            "include/card.h",
            "include/constants/card_enums.h",
            "include/constants/duel_fields.h",
            "tools/card_data_manifest.json",
            "tools/effect_scripts_notes.json",
        ]:
            self.assertIn(rel, prereqs)

    # --- spell dispatch ------------------------------------------------------

    def test_spell_dispatch_stamp_tracks_scanned_sources(self) -> None:
        stamp = "build/.spell_effect_dispatch.stamp"
        self.assertPrereqs(
            stamp,
            [
                "tools/generate_spell_effect_dispatch.py",
                "build/.spell_effect_dispatch_inputs.list",
            ],
        )
        prereqs = self.prereqs_of(stamp)
        self.assertTrue(any(p.startswith("src_custom/spell_effects/") for p in prereqs))
        self.assertTrue(any(p.startswith("src_custom/trap_effects/") for p in prereqs))

    def test_spell_dispatch_input_list_is_rewritten_only_on_change(self) -> None:
        self.assertPrereqs("build/.spell_effect_dispatch_inputs.list", ["FORCE"])
        self.assertIn("if cmp -s $@.tmp $@; then rm -f $@.tmp; else mv -f $@.tmp $@; fi", self.text)

    def test_spell_dispatch_outputs_are_targets_of_the_stamp(self) -> None:
        self.assertPrereqs(
            "src_custom/generated/spell_activation_gates.c",
            ["build/.spell_effect_dispatch.stamp"],
        )
        self.assertPrereqs(
            "include/spell_activation_gates.h",
            ["build/.spell_effect_dispatch.stamp"],
        )

    def test_spell_dispatch_objects_depend_on_generated_files(self) -> None:
        self.assertIn(
            "$(eval $(call custom_object_dep,generated/spell_activation_gates,$(SPELL_EFFECT_DISPATCH_GENERATED)))",
            self.text,
        )
        self.assertIn(
            "$(eval $(call custom_object_dep,spell_effect_hooks,$(SPELL_EFFECT_DISPATCH_GENERATED)))",
            self.text,
        )


if __name__ == "__main__":
    unittest.main()
