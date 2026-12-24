"""DT8b (the designer decision "make the cards match their text"): De-Synchro is converted.

ACTIVATE SPELL: SK_RETURN_TO_EXTRA_DECK (who BOTH, one pick, color SYNCHRO: a normal filter row, 256), then
SK_SPECIAL_SUMMON_MATERIALS (optional_step, source SYNCHRO_RECORD: the Synchro material record of the LAST CARD, all or nothing from
the controller's Graveyard). Engine: gSynchroMaterialRecord (asm/ram_map_ewram.s, 0x78 bytes, AI-backed: AI_SIM_EFFECT_BACKUP_BYTES
0x6BF). The legacy src_custom/spell_effects/de_synchro.c is deleted. Proofs: layouts 729 to 733 (the DT8b block). The emulator
peeks are in the DT8b report and documentation/effect-data-system.md. Pins only: the backup size (0x647 -> 0x6BF, 1607 -> 1727) in the
tests listed in the DT8b report."""

import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
NOTES = ROOT / "tools" / "effect_scripts_notes.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
GATES_C = ROOT / "src_custom" / "generated" / "spell_activation_gates.c"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
LEGACY = ROOT / "src_custom" / "spell_effects" / "de_synchro.c"
RECORD_H = ROOT / "include" / "effect_synchro_record.h"
RECORD_C = ROOT / "src_custom" / "effect_system" / "effect_synchro_record.c"
SYNCHRO_C = ROOT / "src_custom" / "synchro_duel.c"
HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
FUSION_RETURN_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_fusion_return.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
AI_BACKUP_H = ROOT / "include" / "ai_sim_effect_backup.h"
AI_BACKUP_C = ROOT / "src_custom" / "ai_sim_effect_backup.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
RAM_DOC = ROOT / "documentation" / "ram-map.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
GX = ROOT / "documentation" / "card_streamlining" / "gx_research_status.json"
DOC = ROOT / "documentation" / "effect-data-system.md"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
DT8B_LAYOUTS = ("DT8bSyn", "DT8bSynNo", "DT8bOppSyn", "DT8bNoRec", "DT8bBanish")


def _read(path):
    return path.read_text(encoding="utf-8")


def _de_synchro_entry():
    for entry in json.loads(_read(MANIFEST))["scripts"]:
        if isinstance(entry, dict) and entry.get("cardId") == "DE_SYNCHRO":
            return entry
    raise AssertionError("no DE_SYNCHRO manifest entry")


class DeSynchroRowTests(unittest.TestCase):
    def test_manifest_steps(self):
        entry = _de_synchro_entry()
        self.assertEqual(entry["kind"], "SPELL")
        self.assertEqual(entry["trigger"], "ACTIVATE")
        self.assertEqual(entry["steps"], [
            {"op": "SK_RETURN_TO_EXTRA_DECK", "who": "BOTH", "filter": {"card_kind": "MONSTER", "color": "SYNCHRO"}},
            {"op": "SK_SPECIAL_SUMMON_MATERIALS", "optional_step": True, "source": "SYNCHRO_RECORD"},
        ])

    def test_rendered_rows(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_RETURN_TO_EXTRA_DECK, EFFECT_WHO_BOTH, (EFFECT_ZONE_MONSTERS | EFFECT_STEP_PICK), 1, 0, 255 }",
                      table)
        self.assertIn("{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS, EFFECT_WHO_SELF, (EFFECT_MATERIALS_SYNCHRO_RECORD), 0, "
                      "EFFECT_STEP_OPTIONAL, 0 }", table)
        self.assertIn("static const struct EffectFilter sEffectFilters[264]", table)
        self.assertIn("{ EFFECT_FILTER_KIND_MONSTER, EFFECT_FILTER_HAS_COLOR, 0, 0, SYNCHRO_CARD, 0, 0xFF, 0, 0xFFFF, 0, 0xFFFF, "
                      "CARD_NONE, 0, 0, NULL }, /* 255 */", table)

    def test_registry_has_de_synchro(self):
        self.assertIn("    DE_SYNCHRO,", _read(REGISTRY_INC))

    def test_notes_hold_the_approved_text(self):
        notes = json.loads(_read(NOTES))["notes"]
        self.assertIn("DE_SYNCHRO", notes)
        self.assertIn("popup_1", notes["DE_SYNCHRO"][0]["note"])

    def test_generator_self_check_passes(self):
        code = ("import sys; sys.path.insert(0, %r); import generate_effect_scripts as G; G.check_dt8b_desynchro()"
                % str(GENERATOR.parent))
        result = subprocess.run([sys.executable, "-c", code], capture_output=True, text=True, cwd=str(ROOT))
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("DT8b De-Synchro ok", result.stdout)

    def test_generator_accepts_synchro_and_still_refuses_other_colors(self):
        text = _read(GENERATOR)
        self.assertIn('RETURN_EXTRA_COLORS = ("FUSION", "SYNCHRO")', text)
        self.assertIn('"SYNCHRO": "SYNCHRO_CARD"', text)
        self.assertIn('SUMMON_MATERIALS_SOURCES = {"SYNCHRO_RECORD": "(EFFECT_MATERIALS_SYNCHRO_RECORD)"}', text)
        self.assertNotIn("RESERVED", text)  # normal-order filter registration (no reserved slots)


class LegacyRemovedTests(unittest.TestCase):
    def test_legacy_file_is_gone(self):
        self.assertFalse(LEGACY.exists())

    def test_no_generated_legacy_gate_or_dispatch(self):
        for path in (GATES_C, DISPATCH_CASES, DISPATCH_DECLS):
            self.assertNotIn("DE_SYNCHRO", _read(path), path.name)
            self.assertNotIn("EffectDE_SYNCHRO", _read(path), path.name)
            self.assertNotIn("CanActivateDE_SYNCHRO", _read(path), path.name)

    def test_generator_keeps_the_pg40_recipe_source(self):
        # The De-Fusion row (no source key) still renders the recipe: a1 0.
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS, EFFECT_WHO_SELF, 0, 0, EFFECT_STEP_OPTIONAL, 0 }", table)


class EngineTests(unittest.TestCase):
    def test_record_header_layout(self):
        text = _read(RECORD_H)
        self.assertIn("#define SYNCHRO_RECORD_MAX_MATERIALS 5", text)
        self.assertIn("u16 cardIds[SYNCHRO_RECORD_MAX_MATERIALS];", text)
        self.assertIn("u8 count;", text)
        self.assertIn("u8 owner;", text)
        self.assertIn("extern struct SynchroMaterialRecord gSynchroMaterialRecord[2][MAX_ZONES_IN_ROW];", text)

    def test_record_module_functions(self):
        text = _read(RECORD_C)
        for needle in ("void EffectSynchroRecord_Write(", "void EffectSynchroRecord_Clear(", "void EffectSynchroRecord_ResetAll(",
                       "const struct SynchroMaterialRecord *EffectSynchroRecord_Of(",
                       "void EffectSynchroRecord_NoteInLastCard("):
            self.assertIn(needle, text)
        # The cell is found through the fixed monster rows (as effect_cell_gb.c does).
        self.assertIn("gFixedZones[PLAYER_MONSTER_ROW][col] == zone", text)
        self.assertIn("gFixedZones[OPPONENT_MONSTER_ROW][col] == zone", text)

    def test_synchro_summon_writes_the_record_after_the_summon(self):
        text = _read(SYNCHRO_C)
        self.assertIn("#include \"effect_synchro_record.h\"", text)
        execute = text.split("void SynchroDuel_Execute(", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("materialIds[materialCount++] = selected[i].zone->id;", execute)
        self.assertIn("Duel_SpecialSummonMonsterId(ACTIVE_DUELIST, resultId, opts);", execute)
        self.assertLess(execute.index("Duel_SpecialSummonMonsterId("), execute.index("EffectSynchroRecord_Write("))
        self.assertIn("Duel_FixedDuelistForTurnDuelist(ACTIVE_DUELIST)", execute)

    def test_cell_clear_and_init_hooks(self):
        hooks = _read(HOOKS_C)
        self.assertIn("EffectSynchroRecord_Clear(zone); /* DT8b */", hooks)
        self.assertIn("EffectSynchroRecord_ResetAll(); /* DT8b", hooks)
        clear_zone = hooks.split("void ClearZone__Replacement(struct DuelCard *zone) {", 1)[1].split("\n}", 1)[0]
        self.assertIn("EffectSynchroRecord_Clear(zone)", clear_zone)
        init_board = hooks.split("void InitBoard__Replacement(void) {", 1)[1].split("\n}", 1)[0]
        self.assertIn("EffectSynchroRecord_ResetAll()", init_board)

    def test_control_changes_clear_the_records(self):
        text = _read(DUEL_HELPERS_C)
        take = text.split("struct DuelCard *Duel_TakeControlZone(", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("EffectSynchroRecord_Clear(dst)", take)
        swap = text.split("void Duel_SwapControlZones(", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("EffectSynchroRecord_Clear(zoneA);", swap)
        self.assertIn("EffectSynchroRecord_Clear(zoneB);", swap)

    def test_last_card_copies_the_record_before_the_clear(self):
        ops = _read(OPS_C)
        noting = ops.split("static enum DuelActionResult ActOnFieldZoneNoting(", 1)[1].split("\n}\n", 1)[0]
        # The general path (after EffectLastCard_Set) copies the record, then runs the act (the tribute branch above it is not this path).
        general = noting[noting.index("EffectLastCard_Set(&snap, zone->id, FixedOf(turnDuelist));"):]
        self.assertLess(general.index("EffectSynchroRecord_NoteInLastCard(zone, &snap)"),
                        general.index("result = ActOnFieldZone(act, turnDuelist, zone);"))
        self.assertIn("last->materialCount = 0;", ops)
        self.assertIn("u16 materials[5];", _read(SKELETON_H))
        self.assertIn("#define EFFECT_MATERIALS_SYNCHRO_RECORD 0x01", _read(SKELETON_H))

    def test_summon_materials_reads_the_record_for_the_synchro_source(self):
        text = _read(FUSION_RETURN_C)
        last = text.split("static u8 LastMaterials(", 1)[1].split("\n}\n", 1)[0]
        self.assertIn("step->a1 & EFFECT_MATERIALS_SYNCHRO_RECORD", last)
        self.assertIn("run->last->materialOwner != FixedOfController(run)", last)
        self.assertIn("ConcreteMaterialsOf(run->last->cardId, out, maxOut)", last)  # the recipe path is kept


class RamAndBackupTests(unittest.TestCase):
    def test_ram_map_entry_and_size(self):
        ram = _read(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gSynchroMaterialRecord, 0x78", ram)
        self.assertIn(".set AI_SIM_EFFECT_BACKUP_BYTES, 0x6C5", ram)
        self.assertIn("Total 0x6C5 = 1733 bytes", ram)
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6C5", _read(AI_BACKUP_H))

    def test_backup_saves_and_restores_the_record_last(self):
        backup = _read(AI_BACKUP_C)
        self.assertIn("#define AI_SIM_SIZE_SYNCHRO_MATERIAL_RECORD 0x78", backup)
        self.assertIn("AiSimEffectBackupOut(b, gSynchroMaterialRecord, AI_SIM_SIZE_SYNCHRO_MATERIAL_RECORD);", backup)
        self.assertIn("AiSimEffectBackupIn(b, gSynchroMaterialRecord, AI_SIM_SIZE_SYNCHRO_MATERIAL_RECORD);", backup)
        out = re.findall(r"AiSimEffectBackupOut\(b, &?(\w+)", backup)
        self.assertEqual(out[-3], "gSynchroMaterialRecord")  # DT9 appends gNoEffectDamageThisTurn after it
        self.assertEqual(out[-2], "gNoEffectDamageThisTurn")  # DT9 rev 1 appends gEffectTurnSerial last
        self.assertEqual(out[-1], "gEffectTurnSerial")

    def test_ram_doc_row(self):
        self.assertIn("gSynchroMaterialRecord", _read(RAM_DOC))
        self.assertIn("1727 = 0x6BF bytes after DT8b", _read(RAM_DOC))

    def test_rule_bit_43_is_not_used(self):
        # DT8b needs no RULE flag: bit 43 stays free for the next worker.
        self.assertNotIn("(u64)1 << 43", _read(SKELETON_H))


class LayoutTests(unittest.TestCase):
    def test_layouts_declared_and_listed(self):
        layouts_c = _read(LAYOUTS_C)
        layouts_h = _read(LAYOUTS_H)
        mech = _read(MECH_TABLE)
        titles = _read(MECH_SCRIPTS)
        for name in DT8B_LAYOUTS:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts_c, name)
            self.assertIn(f"extern const struct TimedDuelLayout sScreenshotLayout_{name};", layouts_h, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, ", mech, name)
            self.assertIn(f"sShot_Title_{name}[]", titles, name)
        self.assertIn("/* DT8b END */", layouts_c)

    def test_the_junk_warrior_materials_are_the_proof_board(self):
        block = _read(LAYOUTS_C).split("/* DT8b BEGIN", 1)[1].split("/* DT8b END */", 1)[0]
        self.assertIn("TD_FACEUP(FORMULA_SYNCHRON), TD_FACEUP(WARM_WORM)", block)
        self.assertIn("{ JUNK_WARRIOR, CARD_NONE, CARD_NONE, CARD_NONE }", block)


class DocsAndRecordsTests(unittest.TestCase):
    def test_gx_record_converted(self):
        record = [r for r in json.loads(_read(GX))["cards"] if r.get("cardId") == "DE_SYNCHRO"][0]
        self.assertEqual(record["status"], "CONVERTED")
        self.assertEqual(record["batch"], "DT8b")
        self.assertTrue(record["dt8b_reason"].startswith("CONVERTED (DT8b"))

    def test_doc_section(self):
        doc = _read(DOC)
        self.assertIn("## DT8b (the designer decision", doc)
        section = doc.split("## DT8b (the designer decision", 1)[1]
        for name in ("729", "730", "731", "732", "733", "gSynchroMaterialRecord", "SYNCHRO_RECORD"):
            self.assertIn(name, section)

    def test_tally_lost_the_legacy_row(self):
        tally = _read(TALLY)
        self.assertNotIn("De Synchro", tally)
        self.assertIn("- `638` effects", tally)


if __name__ == "__main__":
    unittest.main()
