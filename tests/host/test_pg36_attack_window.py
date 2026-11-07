"""PG36: the attack-window keys (prompt, negates_attack, attacker_tribute_summoned) and SK_CHANGE_LP "if_prior"; Blast Held by a
Tribute converted to a window row (its legacy file removed, the Tribute mark moved to src_custom/tribute_summon_marks.c); Wall of
Revealing Light deferred (its legacy kept).

Pins the flag bits (EFFECT_FLAG_WINDOW_PROMPT 1 << 13, EFFECT_FLAG_ATTACKER_TRIBUTE 1 << 14), the LP flag (EFFECT_LP_IF_PRIOR_FLAG
0x80), the generated Blast row and steps, the pass-through users (Mirror Wall, Magician's Circle, Fairy Box keep their rows with no
prompt and no attacker filter), the triage / missing-block / tally / notes records, and the PG36 debug layouts. Counts and end
positions are not pinned (see layout_helpers.py).
"""

import json
import re
import unittest
from pathlib import Path

from layout_helpers import SCRIPTS_MANIFEST, mechanics_symbols, read_text

ROOT = Path(__file__).resolve().parents[2]
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SCRIPTS_TABLE = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EFFECT_SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
TRIBUTE_C = ROOT / "src_custom" / "tribute_summon_marks.c"
TRIBUTE_H = ROOT / "include" / "tribute_summon_marks.h"
TRAP_HOOKS_C = ROOT / "src_custom" / "trap_effect_hooks.c"
TRAP_EFFECTS_HOOKS_C = ROOT / "src_custom" / "trap_effects_hooks.c"
RAM_IWRAM = ROOT / "asm" / "ram_map_iwram.s"
CARD_DATA = ROOT / "tools" / "card_data_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"
MISSING = ROOT / "documentation" / "card_streamlining" / "missing_blocks.json"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"

BLAST = "BLAST_HELD_BY_A_TRIBUTE"
WALL = "WALL_OF_REVEALING_LIGHT"
PASS_THROUGH_USERS = ["MIRROR_WALL", "MAGICIANS_CIRCLE", "FAIRY_BOX"]
PG36_LAYOUTS = ["PG36WallLegacyAi", "PG36WallLegacyControl", "PG36BlastLegacyAi", "PG36BlastLegacyControl",
                "PG36JinzoFaceUpAi", "PG36BewdFaceUpAi", "PG36BlastTributeAi"]
BLAST_POPUP = [
    "When an opponent's Tribute Summoned monster declares an attack: Destroy all their face-up Attack Position monsters.",
    "and inflict 1000 damage to their Life Points.",
]
LEGACY_REMOVED = ["src_custom/trap_effects/blast_held_by_a_tribute.c", "include/blast_held_by_a_tribute.h"]


def _registry_row(card: str) -> str:
    """The C text of one row of the generated effect registry (the row starts at the card's id)."""
    text = read_text(REGISTRY_INC)
    start = text.index(f"    {card},\n    EFFECT_KIND_")
    return text[start:text.index("}, /* row", start)]


def _record(path: Path, key: str, const: str) -> dict:
    data = json.loads(read_text(path))
    if isinstance(data, dict) and "cards" in data:  # tools/card_data_manifest.json keeps its cards under "cards"
        data = data["cards"]
    rows = [row for row in data if row.get(key) == const]
    if len(rows) != 1:
        raise AssertionError(f"{const} appears {len(rows)} times in {path.name}")
    return rows[0]


class FlagAndEncodingTests(unittest.TestCase):
    def test_flag_bits_are_free_and_in_order(self):
        text = read_text(EFFECT_H)
        self.assertIn("EFFECT_FLAG_WINDOW_PROMPT = 1 << 13", text)
        self.assertIn("EFFECT_FLAG_ATTACKER_TRIBUTE = 1 << 14", text)
        self.assertLess(text.index("EFFECT_FLAG_ONCE_PER_DUEL = 1 << 12"), text.index("EFFECT_FLAG_WINDOW_PROMPT = 1 << 13"))

    def test_lp_if_prior_flag_and_runner_gate(self):
        self.assertIn("#define EFFECT_LP_IF_PRIOR_FLAG 0x80", read_text(EFFECT_SKELETON_H))
        runner = read_text(EFFECT_SCRIPTS_C)
        self.assertIn("priorOk = (u8)(result == DUEL_ACTION_OK);", runner)
        self.assertIn("EFFECT_LP_IF_PRIOR_FLAG", runner)
        self.assertIn('"if_prior"', read_text(GENERATOR))

    def test_generator_keys_and_flags(self):
        gen = read_text(GENERATOR)
        self.assertIn('ATTACK_WINDOW_KEYS = ("prompt", "negates_attack", "attacker_tribute_summoned")', gen)
        self.assertIn('"EFFECT_FLAG_WINDOW_PROMPT"', gen)
        self.assertIn('"EFFECT_FLAG_ATTACKER_TRIBUTE"', gen)
        self.assertIn("def check_pg36_attack_window()", gen)


class EffectRuntimeTests(unittest.TestCase):
    def test_window_opens_only_for_tribute_summoned_attacker(self):
        text = read_text(EFFECT_C)
        start = text.index("u8 Effect_TrapAttackWindowShouldActivate(u16 cardId)")
        body = text[start:text.index("u8 Effect_RunTrapAttackPassThrough", start)]
        self.assertIn("EFFECT_FLAG_ATTACKER_TRIBUTE", body)
        self.assertIn("TributeMark_AttackerIsTributeSummoned()", body)

    def test_pass_through_gates_attacker_tribute_too(self):
        text = read_text(EFFECT_C)
        start = text.index("u8 Effect_RunTrapAttackPassThrough(u16 cardId)")
        body = text[start:text.index("u8 Effect_ZoneHasRule", start)]
        self.assertIn("EFFECT_FLAG_ATTACKER_TRIBUTE", body)
        self.assertIn("EFFECT_FLAG_NEGATES_ATTACK", body)

    def test_optional_check_asks_window_prompt_rows(self):
        text = read_text(EFFECT_C)
        self.assertIn("(EFFECT_FLAG_OPTIONAL | EFFECT_FLAG_WINDOW_PROMPT)", text)


class BlastConversionTests(unittest.TestCase):
    def test_registry_row_negates_and_needs_tribute(self):
        row = _registry_row(BLAST)
        self.assertIn("EFFECT_FLAG_WINDOW_ATTACK | EFFECT_FLAG_NEGATES_ATTACK | EFFECT_FLAG_ATTACKER_TRIBUTE", row)
        self.assertNotIn("EFFECT_FLAG_WINDOW_PROMPT", row)

    def test_generated_steps(self):
        text = read_text(SCRIPTS_TABLE)
        start = text.index(f"s{BLAST}Steps[]")
        steps = text[start:text.index("};", start)]
        self.assertIn("EFFECT_SCRIPT_SK_DESTROY, EFFECT_WHO_OPP, EFFECT_ZONE_MONSTERS, EFFECT_COUNT_ALL", steps)
        self.assertIn("EFFECT_SCRIPT_SK_CHANGE_LP, EFFECT_WHO_OPP, 0, EFFECT_LP_IF_PRIOR_FLAG, -1000", steps)

    def test_manifest_entry_and_trap_effect(self):
        scripts = json.loads(read_text(SCRIPTS_MANIFEST))["scripts"]
        entries = [s for s in scripts if s.get("cardId") == BLAST]
        self.assertEqual(len(entries), 1)
        entry = entries[0]
        self.assertTrue(entry["negates_attack"])
        self.assertTrue(entry["attacker_tribute_summoned"])
        self.assertNotIn("prompt", entry)
        self.assertEqual(entry["trigger"], "TRAP_ON_ATTACK")
        self.assertEqual(_record(CARD_DATA, "card_const", BLAST)["trapEffect"], 0)

    def test_legacy_blast_removed_and_dispatch_gone(self):
        for rel in LEGACY_REMOVED:
            self.assertFalse((ROOT / rel).exists(), rel)
        for path in (TRAP_HOOKS_C, TRAP_EFFECTS_HOOKS_C):
            text = read_text(path)
            self.assertNotIn("TRAP_BLAST_HELD_BY_A_TRIBUTE", text, path.name)
            self.assertNotIn("blast_held_by_a_tribute.h", text, path.name)

    def test_tribute_mark_module_and_api(self):
        header = read_text(TRIBUTE_H)
        for name in ("TributeMark_ClearAll", "TributeMark_ClearZone", "TributeMark_TransferZone",
                     "TributeMark_OnMonsterPlacement", "TributeMark_MarkTributeSummonedMonster",
                     "TributeMark_WasTributeSummoned", "TributeMark_AttackerIsTributeSummoned"):
            self.assertIn(name, header)
            self.assertIn(name + "(", read_text(TRIBUTE_C))
        self.assertIn("gTributeSummonedMonsterMaskOpponentRow", read_text(RAM_IWRAM))
        self.assertIn("gTributeSummonedMonsterMaskPlayerRow", read_text(RAM_IWRAM))

    def test_evil_hero_reads_the_neutral_api(self):
        text = read_text(ROOT / "src_custom" / "permanent_effects" / "evil_hero_infernal_prodigy.c")
        self.assertIn('#include "tribute_summon_marks.h"', text)
        self.assertIn("TributeMark_WasTributeSummoned(zone)", text)

    def test_popup_text_is_the_approved_text(self):
        card = _record(CARD_DATA, "card_const", BLAST)
        self.assertEqual(card["effect_texts"]["popup_1"], BLAST_POPUP)

    def test_triage_and_missing_blocks(self):
        row = _record(TRIAGE, "const", BLAST)
        self.assertEqual(row["status"], "CONVERTED")
        self.assertEqual(row["batch"], "PG36")
        blocks = json.loads(read_text(MISSING))["progress"]["built"]
        pg36 = [b for b in blocks if b.get("batch") == "PG36"]
        self.assertGreaterEqual(len(pg36), 4)
        self.assertTrue(any(BLAST in b.get("cards_converted", []) for b in pg36))

    def test_note_present(self):
        notes = json.loads(read_text(NOTES))["notes"]
        self.assertIn(BLAST, notes)

    def test_tally_has_no_blast_row(self):
        text = read_text(TALLY_MD)
        self.assertNotIn("blast_held_by_a_tribute.c", text)
        self.assertRegex(text, re.compile(r"^- `\d+` effects$", re.M))


class WallDeferredTests(unittest.TestCase):
    def test_wall_legacy_kept_and_deferred(self):
        self.assertTrue((ROOT / "src_custom" / "trap_effects" / "wall_of_revealing_light.c").exists())
        self.assertTrue((ROOT / "include" / "wall_of_revealing_light.h").exists())
        row = _record(TRIAGE, "const", WALL)
        self.assertEqual(row["status"], "DEFERRED")
        self.assertEqual(row["batch"], "PG36")
        self.assertIn("does not ask", row["missing"])


class PassThroughUsersTests(unittest.TestCase):
    def test_mirror_wall_magician_fairy_box_keep_pass_through_rows(self):
        for card in PASS_THROUGH_USERS:
            row = _registry_row(card)
            self.assertIn("EFFECT_FLAG_WINDOW_ATTACK", row, card)
            self.assertNotIn("EFFECT_FLAG_NEGATES_ATTACK", row, card)
            self.assertNotIn("EFFECT_FLAG_WINDOW_PROMPT", row, card)
            self.assertNotIn("EFFECT_FLAG_ATTACKER_TRIBUTE", row, card)

    def test_no_shipped_row_uses_prompt_yet(self):
        text = read_text(REGISTRY_INC)
        self.assertNotIn("EFFECT_FLAG_WINDOW_PROMPT", text)


class Pg36LayoutTests(unittest.TestCase):
    def test_layouts_present(self):
        symbols = mechanics_symbols()
        for name in PG36_LAYOUTS:
            self.assertIn(f"sScreenshotLayout_{name}", symbols)


if __name__ == "__main__":
    unittest.main()
