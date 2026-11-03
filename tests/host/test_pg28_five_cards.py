"""PG28: Drop Off, Reasoning and Vampire Baby as skeleton entries (Harpie Lady #2 and Cold Wave deferred).

Pins the manifest shapes, the new encodings (SK_DECLARE_LEVEL, SK_EXCAVATE_UNTIL SUMMON_UNLESS_DECLARED, SK_DISCARD event_card,
normal_draw, ON_END_OF_BATTLE_PHASE, SK_NOTE_BATTLE_KILL, SK_SPECIAL_SUMMON remembered), the legacy files and hook calls gone, the
battle-kill memory in the RAM map and the AI-sim backup, and the layouts. Counts and end positions are not pinned: entries and
layouts are found with tests/host/layout_helpers.py.
"""

import json
import unittest
from pathlib import Path

from layout_helpers import MECH_TABLE, SCRIPTS_MANIFEST, mechanics_symbols, read_text, layout_index

ROOT = Path(__file__).resolve().parents[2]
TABLE = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
OPS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIGGERS = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
BATTLE_PHASE_C = ROOT / "src_custom" / "effect_system" / "effect_battle_phase.c"
MAIN_HOOKS = ROOT / "src_custom" / "duel_main_hooks.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
LAYOUTS = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TRIAGE = ROOT / "documentation" / "card_streamlining" / "pregx_triage.json"

LEGACY_FILES = [
    "src_custom/trap_effects/drop_off.c",
    "include/drop_off.h",
    "src_custom/spell_effects/reasoning.c",
    "src_custom/battle_effects/vampire_baby.c",
    "include/vampire_baby.h",
]
# Deferred cards keep their legacy files (no manifest row).
KEPT_FILES = [
    "src_custom/battle_effects/harpie_lady_2.c",
    "include/harpie_lady_2.h",
    "src_custom/spell_effects/cold_wave.c",
    "include/cold_wave.h",
]
LEGACY_SYMBOLS = ["TryApplyDropOffOnDrawPhaseDraw", "ResolveVampireBabyBattleEffect", "MarkVampireBabyBattleDestruction",
                  "ClearVampireBabyPending", "gVampireBabyPending", "VAMPIRE_BABY_PENDING_NONE", "REASONING_ResolveBody",
                  "EffectREASONING", "CanActivateREASONING"]
LAYOUT_NAMES = ["PG28DropOff", "PG28DropOffControl", "PG28Reasoning", "PG28ReasoningAiActs", "PG28ReasoningAiActsDM",
                "PG28VampireBaby", "PG28VampireBabyControl"]


def _manifest_rows(card_id: str, trigger: str | None = None) -> list[dict]:
    rows = [s for s in json.loads(read_text(SCRIPTS_MANIFEST)).get("scripts", []) if s.get("cardId") == card_id]
    if trigger is not None:
        rows = [s for s in rows if s.get("trigger") == trigger]
    return rows


class TestManifestRows(unittest.TestCase):
    def test_drop_off_is_a_set_draw_trap_on_the_normal_draw(self):
        rows = _manifest_rows("DROP_OFF")
        self.assertTrue(rows)
        row = rows[0]
        self.assertEqual(row["trigger"], "TRAP_ON_OPP_DRAW")
        self.assertIs(row.get("normal_draw"), True)
        self.assertEqual(row.get("copy"), "SET")
        self.assertEqual(row["steps"], [{"op": "SK_DISCARD", "who": "OPP", "event_card": True}])

    def test_reasoning_declares_then_excavates(self):
        rows = _manifest_rows("REASONING")
        self.assertTrue(rows)
        steps = rows[0]["steps"]
        self.assertEqual(steps[0], {"op": "SK_DECLARE_LEVEL", "who": "OPP"})
        self.assertEqual(steps[1]["op"], "SK_EXCAVATE_UNTIL")
        self.assertEqual(steps[1]["dest"], "SUMMON_UNLESS_DECLARED")
        self.assertEqual(steps[1]["filter"], {"card_kind": "MONSTER", "normal_summonable": True})

    def test_vampire_baby_notes_then_summons_at_the_battle_phase_end(self):
        note = _manifest_rows("VAMPIRE_BABY", "ON_BATTLE_DESTROYS")
        end = _manifest_rows("VAMPIRE_BABY", "ON_END_OF_BATTLE_PHASE")
        self.assertTrue(note)
        self.assertEqual(note[0]["steps"], [{"op": "SK_NOTE_BATTLE_KILL"}])
        self.assertTrue(end)
        self.assertIs(end[0].get("optional"), True)
        self.assertEqual(end[0]["steps"], [{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "from_who": "OPP", "remembered": True}])

    def test_deferred_cards_have_no_row(self):
        for card in ("HARPIE_LADY_2", "COLD_WAVE"):
            with self.subTest(card=card):
                self.assertEqual(_manifest_rows(card), [])

    def test_triage_records_the_outcome(self):
        triage = {item["const"]: item for item in json.loads(read_text(TRIAGE))}
        for card in ("DROP_OFF", "REASONING", "VAMPIRE_BABY"):
            with self.subTest(card=card):
                self.assertEqual(triage[card]["status"], "CONVERTED")
                self.assertEqual(triage[card]["batch"], "PG28")
        for card in ("HARPIE_LADY_2", "COLD_WAVE"):
            with self.subTest(card=card):
                self.assertEqual(triage[card]["status"], "DEFERRED")
                self.assertTrue(triage[card]["missing"])

    def test_notes_name_each_entry(self):
        notes = json.loads(read_text(NOTES))["notes"]
        for card in ("DROP_OFF", "REASONING", "VAMPIRE_BABY"):
            self.assertIn(card, notes)
        self.assertEqual({n["entry"] for n in notes["VAMPIRE_BABY"]}, {"ON_BATTLE_DESTROYS", "ON_END_OF_BATTLE_PHASE"})


class TestEncodings(unittest.TestCase):
    def test_generator_knows_the_new_ops_keys_and_trigger(self):
        gen = read_text(GENERATOR)
        for name in ("SK_DECLARE_LEVEL", "SK_NOTE_BATTLE_KILL"):
            self.assertIn(f'"{name}": "EFFECT_SCRIPT_{name}"', gen)
        self.assertIn('"ON_END_OF_BATTLE_PHASE": TriggerSpec', gen)
        self.assertIn('"remembered"', gen)
        self.assertIn("EFFECT_COUNT_REMEMBERED_KILL", gen)
        self.assertIn("SUMMON_UNLESS_DECLARED", gen)

    def test_generated_table_renders_the_pg28_rows(self):
        table = read_text(TABLE)
        self.assertIn("EFFECT_SCRIPT_SK_DECLARE_LEVEL, EFFECT_WHO_OPP", table)
        self.assertIn("EFFECT_EXCAVATE_SUMMON_UNLESS_DECLARED", table)
        self.assertIn("EFFECT_DISCARD_EVENT_CARD", table)
        self.assertIn("EFFECT_SCRIPT_SK_NOTE_BATTLE_KILL", table)
        self.assertIn("EFFECT_COUNT_REMEMBERED_KILL", table)

    def test_runtime_sources_implement_the_ops(self):
        ops = read_text(OPS)
        for needle in ("DeclareLevelOp", "ExcavateMatchToGraveyard", "DiscardEventCard", "NoteBattleKillOp",
                       "SpecialSummonRemembered", "RememberedKillGraveyardIndex"):
            self.assertIn(needle, ops)
        self.assertIn("EFFECT_SCRIPT_SK_NOTE_BATTLE_KILL", ops)
        self.assertIn("EFFECT_SCRIPT_SK_DECLARE_LEVEL", ops)
        self.assertIn("EFFECT_COUNT_REMEMBERED_KILL", ops)

    def test_trigger_and_event_are_wired(self):
        self.assertIn("EffectCond_SkelTrapOppNormalDraw", read_text(TRIGGERS))
        self.assertIn("EffectCond_SkelEndOfBattlePhase", read_text(TRIGGERS))
        self.assertIn("EffectEvent_EmitEndOfBattlePhase", read_text(EVENTS_C))
        self.assertIn("EffectBattlePhase_ClearKills", read_text(EVENTS_C))
        self.assertIn("EffectEvent_EmitEndOfBattlePhase(turn);", read_text(MAIN_HOOKS))

    def test_battle_kill_memory_is_in_the_ram_map_and_the_backup(self):
        ram = read_text(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gEffectBattleKillCardIds, 4", ram)
        self.assertIn("gEffectBattleKillCardIds", read_text(BATTLE_PHASE_C))
        self.assertIn("gEffectBattleKillCardIds", read_text(AI_BACKUP_C))
        self.assertIn("AI_SIM_SIZE_BATTLE_KILL_CARD_IDS", read_text(AI_BACKUP_C))
        self.assertIn("AI_SIM_EFFECT_BACKUP_BYTES", read_text(AI_BACKUP_H))

    def test_no_legacy_pending_ram_is_left(self):
        self.assertNotIn("gVampireBabyPending", read_text(RAM_MAP))


class TestLegacyRemoved(unittest.TestCase):
    def test_legacy_files_are_deleted(self):
        for rel in LEGACY_FILES:
            with self.subTest(file=rel):
                self.assertFalse((ROOT / rel).exists(), rel)

    def test_deferred_legacy_files_are_kept(self):
        for rel in KEPT_FILES:
            with self.subTest(file=rel):
                self.assertTrue((ROOT / rel).exists(), rel)

    def test_no_legacy_symbol_is_referenced_in_src_or_include(self):
        hits = []
        for base in ("src", "src_custom", "include"):
            for path in (ROOT / base).rglob("*"):
                if path.suffix not in (".c", ".h", ".inc") or "generated" in path.parts:
                    continue
                text = read_text(path)
                for sym in LEGACY_SYMBOLS:
                    if sym in text and not (path.name == "debug_menu_screenshot_layouts.c"):
                        hits.append((str(path.relative_to(ROOT)), sym))
        self.assertEqual(hits, [])


class TestLayouts(unittest.TestCase):
    def test_pg28_layouts_are_in_the_mechanics_table(self):
        symbols = mechanics_symbols(read_text(MECH_TABLE))
        for name in LAYOUT_NAMES:
            with self.subTest(layout=name):
                layout_index(f"sScreenshotLayout_{name}", symbols)

    def test_pg28_layouts_are_declared_and_defined(self):
        header = read_text(LAYOUTS_H)
        source = read_text(LAYOUTS)
        for name in LAYOUT_NAMES:
            with self.subTest(layout=name):
                self.assertIn(f"sScreenshotLayout_{name};", header)
                self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", source)


if __name__ == "__main__":
    unittest.main()
