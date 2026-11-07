"""INF4 host checks: the two engine gaps (the permanent scan after a battle resolution, Skill Drain on every skeleton monster row
and monster RULE bit), and the five conversions (Armageddon Knight, Iofiel, Seraphim Blaster, Shatiel, The A. Forces) with their
legacy removed. No count or end-position pins: the emulator layouts 430 to 445 carry the proofs."""
import json
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
RAM_DOC = ROOT / "documentation" / "ram-map.md"
TALLY = ROOT / "src_custom" / "card_effect_tally.md"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"


def _read(path):
    return path.read_text(encoding="utf-8")


def _squash(text):
    return " ".join(text.split())


def _rows(card):
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s["cardId"] == card]


class BattleRescan(unittest.TestCase):
    def test_attack_resolved_runs_one_permanent_scan(self):
        import re
        body = re.search(r"void EffectEvent_AttackResolved\(struct DuelCard \*defender\)\s*\{(.*?)\n\}", _read(EVENTS_C), re.S)
        self.assertIsNotNone(body)
        # The rescan is the last call, after the battle's own end-of-Damage-Step calls (comments may sit between them).
        import re as _re
        self.assertRegex(body.group(1), _re.compile(r"EffectAttackLock_End\(\);.*?EffectEvent_RescanPermanentsAfterBattle\(\);\s*$", _re.S))
        self.assertEqual(_read(EVENTS_C).count("EffectEvent_RescanPermanentsAfterBattle();"), 1)  # one call site

    def test_rescan_has_a_reentrancy_guard_and_skips_a_finished_duel(self):
        text = _squash(_read(EVENTS_C))
        self.assertIn("if (gPermanentScanAfterBattleActive || IsDuelOver() == TRUE) return;", text)
        # The rescan is silent: gHideEffectText is saved, forced TRUE around the scan, and restored (INF4 revision).
        self.assertIn("gPermanentScanAfterBattleActive = TRUE; savedHide = gHideEffectText; gHideEffectText = TRUE; "
                      "TryActivatingPermanentEffects(); gHideEffectText = savedHide; gPermanentScanAfterBattleActive = FALSE;", text)

    def test_guard_byte_is_in_the_ram_map_and_documented(self):
        self.assertIn("_kernel_malloc_ewram gPermanentScanAfterBattleActive, 1", _read(RAM_MAP))
        self.assertIn("gPermanentScanAfterBattleActive", _read(RAM_DOC))

    def test_no_new_game_state_in_the_ai_backup(self):
        self.assertIn("#define AI_SIM_EFFECT_BACKUP_BYTES 0x6BF", _read(ROOT / "include" / "ai_sim_effect_backup.h"))
        self.assertNotIn("gPermanentScanAfterBattleActive", _read(ROOT / "src_custom" / "ai_sim_effect_backup.c"))


class SkillDrainOnSkeletonRows(unittest.TestCase):
    def test_every_trigger_row_checks_the_monster_zone_negation(self):
        text = _squash(_read(EFFECT_C))
        self.assertIn("static u8 EffectPassesCondition(const struct Effect *e, struct EffectCtx *ctx) {", text)
        self.assertIn("if (SkillDrainNegatesRow(e, ctx)) return FALSE;", text)

    def test_monster_scope_is_the_monster_rows_only(self):
        text = _squash(_read(EFFECT_C))
        self.assertIn("if (!FieldRowOfZone(zone, &row) || (row != 1 && row != 2)) return FALSE;", text)
        self.assertIn("if (e->kind == EFFECT_KIND_SPELL || e->kind == EFFECT_KIND_TRAP) return FALSE;", text)

    def test_monster_rule_bits_are_negated_too(self):
        text = _squash(_read(EFFECT_C))
        self.assertIn("&& Effect_WhileHolds(row->whileCond, zone, ZoneTurnController(zone)) && !SkillDrainNegatesMonsterZone(zone))",
                      text)
        self.assertIn("&& Effect_WhileHolds(row->whileCond, zone, ZoneTurnController(zone)) && !SkillDrainNegatesMonsterZone(zone))",
                      text)

    def test_no_new_rule_flags(self):
        text = _read(ROOT / "include" / "effect_skeleton.h") + _read(ROOT / "include" / "effect.h")
        # INF16: bit 40 is SS_BLOCK_ATK_MAX (Power Filter). The INF4 claim is that no other flag takes it.
        self.assertEqual(text.count("(u64)1 << 40"), 1)
        self.assertIn("#define EFFECT_RULE_SS_BLOCK_ATK_MAX ((u64)1 << 40)", text)


class FiveConversions(unittest.TestCase):
    def test_rows_have_the_approved_triggers(self):
        (arma,) = _rows("ARMAGEDDON_KNIGHT")
        self.assertEqual((arma["trigger"], arma.get("optional")), ("ON_SUMMON", True))
        self.assertEqual(arma["steps"][0]["op"], "SK_SEND_FROM_DECK")
        (iof,) = _rows("IOFIEL")
        self.assertEqual([s["op"] for s in iof["steps"]], ["SK_SEND_FROM_DECK", "SK_STAT_DELTA"])
        self.assertEqual(iof["steps"][1]["mode"], "LASTING")
        (ser,) = _rows("SERAPHIM_BLASTER")
        self.assertEqual(ser["trigger"], "PERMANENT")
        self.assertEqual(ser["steps"][0]["mode"], "SCAN")
        (sha,) = _rows("SHATIEL")
        self.assertEqual(sha["trigger"], "PERMANENT")
        self.assertIn("per", sha["steps"][0])
        forces = _rows("THE_A_FORCES")
        self.assertEqual(sorted(r["trigger"] for r in forces), ["ACTIVATE", "PERMANENT"])

    def test_legacy_files_are_removed(self):
        for rel in ("src_custom/permanent_effects/armageddon_knight.c", "src_custom/activated_effects/iofiel.c",
                    "include/iofiel.h", "src_custom/permanent_effects/seraphim_blaster.c", "include/seraphim_blaster.h",
                    "src_custom/permanent_effects/shatiel.c", "include/shatiel.h", "src_custom/spell_effects/the_a_forces.c",
                    "include/the_a_forces.h"):
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_tally_drops_the_five_rows(self):
        text = _read(TALLY)
        for name in ("Armageddon Knight", "Iofiel", "Shatiel", "Seraphim Blaster", "The A Forces"):
            self.assertNotIn(f"`{name}` |", text, name)

    def test_iofiel_placement_hook_is_gone(self):
        for rel in ("src_custom/duel_helpers.c", "src_custom/code_8043EF4_hooks.c"):
            self.assertNotIn("TryIofielOnMonsterPlacement", _read(ROOT / rel), rel)


class EffectDocs(unittest.TestCase):
    def test_inf4_section_records_both_fixes(self):
        text = _read(EFFECT_DOC)
        self.assertIn("## INF4", text)
        self.assertIn("EffectEvent_RescanPermanentsAfterBattle", text)
        self.assertIn("SkillDrainNegatesRow", text)


if __name__ == "__main__":
    unittest.main()
