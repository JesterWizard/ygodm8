"""S4b: SK_CHANGE_POSITION and SK_TOKEN skeleton ops, the "exact" count flag on SK_BANISH / SK_DISCARD, and the six pilot
conversions (Ryu-Kishin Clown, Battle Mania, Level Limit Area B, Ojama Trio, Stray Lambs, Lekunga).

The generator's encodings and rejections are checked by running the generator; the registry rows by rendering the pilot
entries; the runtime by reading the C source (the host build has no duel to run an op on).
"""

from __future__ import annotations

import importlib.util
import json
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
SKELETON_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
DUEL_HELPERS_H = ROOT / "include" / "duel_helpers.h"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
LLAB_C = ROOT / "src_custom" / "spell_effects" / "level_limit_area_b.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
SCREENSHOT_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
REMOVED_FILES = [
    ROOT / "src_custom" / "activated_effects" / "ryu_kishin_clown.c",
    ROOT / "include" / "ryu_kishin_clown.h",
    ROOT / "src_custom" / "activated_effects" / "lekunga.c",
    ROOT / "src_custom" / "trap_effects" / "battle_mania.c",
    ROOT / "src_custom" / "trap_effects" / "ojama_trio.c",
    ROOT / "include" / "ojama_trio.h",
]
PILOTS = ("RYU_KISHIN_CLOWN", "BATTLE_MANIA", "LEVEL_LIMIT_AREA_B", "OJAMA_TRIO", "STRAY_LAMBS", "LEKUNGA")


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, signature: str) -> str:
    start = text.index(signature)
    return text[start:text.index("\n}\n", start)]


def _pilot_entries() -> dict:
    manifest = json.loads(_read(MANIFEST))
    return {s["cardId"]: s for s in manifest["scripts"] if s["cardId"] in PILOTS and "trigger" in s}


class TestGeneratorEncodings(unittest.TestCase):
    def test_skeleton_sample_check_passes_and_covers_the_new_ops(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], cwd=str(ROOT),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("position/token rejections ok (20 cases)", result.stdout)
        self.assertIn("trigger samples ok (34 triggers", result.stdout)  # S7b adds ON_FLIP; LPG1 adds ON_LP_GAIN and ON_EFFECT_DAMAGE; STG1 adds ON_SENT_TO_GY

    def test_op_enum_and_c_enum_agree_and_sk_negate_stays_last(self):
        header = _read(EFFECT_SCRIPTS_H)
        for name in ("SK_CHANGE_POSITION", "SK_TOKEN"):
            self.assertIn(f"EFFECT_SCRIPT_{name}", header)
            self.assertEqual(GEN.OP_ENUM[name], f"EFFECT_SCRIPT_{name}")
        negate = re.search(r"\bEFFECT_SCRIPT_SK_NEGATE\b", header)  # not EFFECT_SCRIPT_SK_NEGATE_ATTACK
        self.assertLess(header.index("EFFECT_SCRIPT_SK_TOKEN"), negate.start())

    def test_position_and_token_encodings(self):
        filters = GEN.FilterTable(GEN.load_card_ids())
        step = {"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": 1, "position": "TOGGLE", "pick": True,
                "filter": {"card_kind": "MONSTER", "face_up_only": True}}
        a0, a1, a2, s0, filt = GEN._skeleton_args(step, "X", filters, "ON_SUMMON")
        self.assertEqual((a0, a1, a2, s0), ("EFFECT_WHO_BOTH", "(EFFECT_POS_TOGGLE | EFFECT_STEP_PICK)", "1", "0"))
        self.assertNotEqual(filt, "0")

        token = {"op": "SK_TOKEN", "who": "OPP", "count": 3, "token": "MOON_TOKEN", "position": "DEFENSE"}
        # MOON_TOKEN's id moves with the keep list (a kept card is 0xHEX in card_ids.h; a removed card is
        # 0xE000 + N in custom_card_removed_stubs.h), so derive the value from whichever generated header defines it.
        constants = ROOT / "include" / "constants"
        ids_h = (constants / "card_ids.h").read_text(encoding="utf-8")
        stubs_h = (constants / "custom_card_removed_stubs.h").read_text(encoding="utf-8")
        m_id = re.search(r"#define\s+MOON_TOKEN\s+0x([0-9A-Fa-f]+)\b", ids_h)
        m_stub = re.search(r"#define\s+MOON_TOKEN\s+\(0xE000 \+ (\d+)\)", stubs_h)
        self.assertTrue(m_id or m_stub, "MOON_TOKEN not defined in card_ids.h or custom_card_removed_stubs.h")
        token_value = int(m_id.group(1), 16) if m_id else 0xE000 + int(m_stub.group(1))
        expected_token = str(token_value) if token_value <= 0x7FFF else f"(s16){token_value}"
        self.assertEqual(GEN._skeleton_args(token, "X", filters, "TRAP_ON_OPP_TURN_START"),
                         ("EFFECT_WHO_OPP", "EFFECT_POS_DEFENSE", "3", expected_token, "0"))

    def test_exact_flag_encodes_as_s0_on_banish_and_discard(self):
        filters = GEN.FilterTable(GEN.load_card_ids())
        banish = {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 2, "exact": True}
        self.assertEqual(GEN._skeleton_args(banish, "X", filters, "IGNITION")[3], "EFFECT_STEP_EXACT")
        plain = {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 2}
        self.assertEqual(GEN._skeleton_args(plain, "X", filters, "IGNITION")[3], "0")

    def test_token_is_refused_in_permanent_and_position_toggle_too(self):
        filters = GEN.FilterTable(GEN.load_card_ids())
        with self.assertRaises(SystemExit) as ctx:
            GEN._skeleton_args({"op": "SK_TOKEN", "who": "SELF", "count": 1, "token": "MOON_TOKEN",
                                "position": "ATTACK"}, "X", filters, "PERMANENT")
        self.assertIn("not allowed in a PERMANENT entry", str(ctx.exception))
        with self.assertRaises(SystemExit) as ctx:
            GEN._skeleton_args({"op": "SK_CHANGE_POSITION", "who": "BOTH", "count": "ALL", "position": "TOGGLE"},
                               "X", filters, "PERMANENT")
        self.assertIn("TOGGLE is not allowed in a PERMANENT entry", str(ctx.exception))


class TestPilotEntries(unittest.TestCase):
    def test_each_pilot_has_one_entry_with_the_briefed_shape(self):
        entries = _pilot_entries()
        self.assertEqual(sorted(entries), sorted(PILOTS))

        ryu = entries["RYU_KISHIN_CLOWN"]
        self.assertEqual(ryu["trigger"], "ON_SUMMON")
        self.assertEqual(ryu["steps"][0]["op"], "SK_CHANGE_POSITION")
        self.assertEqual((ryu["steps"][0]["who"], ryu["steps"][0]["position"], ryu["steps"][0]["pick"]),
                         ("BOTH", "TOGGLE", True))

        mania = entries["BATTLE_MANIA"]
        self.assertEqual(mania["trigger"], "TRAP_ON_OPP_TURN_START")
        self.assertEqual((mania["steps"][0]["who"], mania["steps"][0]["count"], mania["steps"][0]["position"]),
                         ("OPP", "ALL", "ATTACK"))

        llab = entries["LEVEL_LIMIT_AREA_B"]
        self.assertEqual((llab["kind"], llab["trigger"]), ("SPELL", "PERMANENT"))
        self.assertEqual(llab["steps"][0]["position"], "DEFENSE")
        self.assertEqual(llab["steps"][0]["filter"], {"card_kind": "MONSTER", "level_min": 4})

        ojama = entries["OJAMA_TRIO"]
        self.assertEqual(ojama["steps"][0], {"op": "SK_TOKEN", "who": "OPP", "count": 3,
                                             "token": "MOON_TOKEN", "position": "DEFENSE"})

        lambs = entries["STRAY_LAMBS"]
        self.assertEqual((lambs["kind"], lambs["trigger"]), ("SPELL", "ACTIVATE"))
        self.assertEqual(lambs["steps"][0]["count"], 2)

        lekunga = entries["LEKUNGA"]
        self.assertEqual((lekunga["trigger"], lekunga["opt"]), ("IGNITION", False))
        self.assertEqual(lekunga["steps"][0], {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 2,
                                               "exact": True, "filter": {"card_kind": "MONSTER", "attribute": "AQUA"}})
        self.assertEqual(lekunga["steps"][1]["op"], "SK_TOKEN")

    def test_pilots_render_with_the_expected_registry_rows(self):
        entries = _pilot_entries()
        scripts = [entries[name] for name in PILOTS]
        rows, _ = GEN.build_registry_rows({"scripts": scripts, "effects": []})
        conditions = {}
        for row in rows:
            conditions.setdefault(scripts[row.script_index]["cardId"], []).append(row)
        self.assertEqual(len(conditions["LEVEL_LIMIT_AREA_B"]), 1)
        self.assertEqual(conditions["RYU_KISHIN_CLOWN"][0].condition, "EffectCond_SkelSelfSummoned")
        self.assertEqual(conditions["OJAMA_TRIO"][0].condition, "EffectCond_SkelTrapOppTurnStart")
        self.assertEqual(conditions["LEKUNGA"][0].condition, "EffectCond_SkeletonGate")
        self.assertNotIn("EFFECT_FLAG_OPT", conditions["LEKUNGA"][0].flags)

    def test_card_data_text_matches_the_new_text(self):
        data = json.loads(_read(CARD_MANIFEST))
        cards = {c["card_const"]: c for c in data["cards"]}
        self.assertEqual(cards["RYU_KISHIN_CLOWN"]["monsterEffect"], 0)
        for name in ("RYU_KISHIN_CLOWN", "BATTLE_MANIA", "LEVEL_LIMIT_AREA_B", "OJAMA_TRIO", "STRAY_LAMBS", "LEKUNGA"):
            popup = cards[name]["effect_texts"]["popup_1"]
            self.assertEqual(cards[name]["description"]["pages"], popup, name)
        self.assertNotIn("300 damage", cards["OJAMA_TRIO"]["description"]["pages"])
        self.assertIn("Defense Position", cards["LEVEL_LIMIT_AREA_B"]["effect_texts"]["popup_1"])


class TestLegacyRemoved(unittest.TestCase):
    def test_bespoke_files_are_gone(self):
        for path in REMOVED_FILES:
            self.assertFalse(path.exists(), path)

    def test_no_legacy_references_remain(self):
        monster_hooks = _read(MONSTER_HOOKS_C)
        self.assertNotIn("RyuKishinClown", monster_hooks)
        self.assertNotIn("LEKUNGA", monster_hooks)
        self.assertNotIn("DUEL_CURSOR_RYU_KISHIN_CLOWN_TARGET", _read(ROOT / "src_custom" / "code_8043EF4_hooks.c"))
        self.assertNotIn("ojama_trio.h", _read(ROOT / "src_custom" / "card_hooks.c"))
        hooks = []
        for path in (ROOT / "src_custom").rglob("*.c"):
            if "generated" in path.parts or "debug" in path.parts:
                continue
            text = _read(path)
            if "OjamaTrioZoneIsMonsterForm" in text or "TryLevelLimitAreaBOnMonsterPlacement" in text:
                hooks.append(path)
        self.assertEqual(hooks, [])

    def test_level_limit_area_b_keeps_activation_and_attack_ban_only(self):
        text = _read(LLAB_C)
        self.assertNotIn("EnforceDefensePosition", text)
        self.assertNotIn("LevelLimitAreaB_EnforceOnField", text)
        self.assertIn("LevelLimitAreaB_CannotUseAttackPosition", text)
        self.assertIn("LevelLimitAreaB_CanMonsterAttack", text)
        self.assertIn("APPEND_TEXT void EffectLevelLimitAreaB(void)", text)

    def test_tally_row_and_total(self):
        tally = _read(TALLY_MD)
        for name in ("ryu_kishin_clown.c", "lekunga.c", "battle_mania.c", "ojama_trio.c"):
            self.assertNotIn(name, tally)
        self.assertIn("- `862` effects", tally)  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); CF1 removes five Chrysalis rows (911 - 5); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows (952 - 7)  # V1 removes seven rows (959 - 7)  # A1 removes seven rows (981 - 7)  # G10 removes five rows (1023 - 5)  # G9 removes ten rows (1033 - 10)  # G8 removes six rows (1039 - 6)  # G7 removes eight rows (1047 - 8)  # G6 removes nine rows (1056 - 9)  # G5 removes ten rows (1066 - 10)  # G4 removes eight rows (1074 - 8)  # C2 removes eight rows (1137 - 8)  # G1 removes six rows (1094 - 6)  # G2 removes seven rows (1088 - 7)


class TestRuntimeSource(unittest.TestCase):
    def test_position_op_uses_the_shared_helper_and_the_pick_rules(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("Duel_SetMonsterBattlePosition(zone, !zone->isDefending);", ops)
        match = _function_body(ops, "static u8 PositionTargetMatches(")
        self.assertIn("SK_FLAG_FACE_UP | SK_FLAG_SKIP_GODS", match)
        self.assertIn("GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER", match)
        self.assertIn("return !zone->isDefending;", match)
        self.assertIn("return zone->isDefending ? TRUE : FALSE;", match)
        # The op refreshes the field once, and a step with nothing to change returns NO_TARGET (no text, no cost).
        body = _function_body(ops, "static enum DuelActionResult ChangePositionOp(")
        self.assertIn("if (result == DUEL_ACTION_OK) {", body)
        self.assertIn("return DUEL_ACTION_NO_TARGET;", body)

    def test_position_helper_is_declared_and_defined_once(self):
        self.assertIn("void Duel_SetMonsterBattlePosition(struct DuelCard *zone, u8 defending);", _read(DUEL_HELPERS_H))
        helper = _function_body(_read(DUEL_HELPERS_C), "void Duel_SetMonsterBattlePosition(")
        self.assertIn("zone->isFaceUp = TRUE;", helper)
        self.assertIn("Duel_NotifyMonsterZoneChanged(zone);", helper)

    def test_token_op_locks_and_stops_at_a_full_row(self):
        ops = _read(SKELETON_OPS_C)
        body = _function_body(ops, "static enum DuelActionResult SummonTokensFor(")
        self.assertIn("opts.lockMonster = TRUE;", body)
        self.assertIn("if (result != DUEL_ACTION_OK)\n      break;", body)
        self.assertIn("(u16)step->s0", body)
        gate = _function_body(ops, "static u8 TokenStepHasTarget(")
        self.assertIn("ArchlordKristya_BlocksSpecialSummon((u16)step->s0)", gate)

    def test_exact_flag_is_checked_on_gate_and_resolve(self):
        ops = _read(SKELETON_OPS_C)
        self.assertIn("EFFECT_STEP_EXACT", _read(SKELETON_H))
        self.assertIn("if (plain.s0 == EFFECT_STEP_EXACT)", ops)
        self.assertIn("if (step->s0 == EFFECT_STEP_EXACT", ops)
        self.assertGreaterEqual(ops.count("EFFECT_STEP_EXACT"), 4)


class TestScreenshotLayouts(unittest.TestCase):
    def test_two_layouts_follow_the_last_entry(self):
        layouts = _read(SCREENSHOT_C)
        self.assertIn("const struct TimedDuelLayout sScreenshotLayout_RyuKishinClown", layouts)
        self.assertIn("const struct TimedDuelLayout sScreenshotLayout_OjamaTrio", layouts)
        table = [line for line in _read(MECHANICS_TABLE).splitlines() if "MECHANICS_TUTORIAL_ENTRY(" in line]
        self.assertEqual(len(table), 70)  # PG1 appends Mad Sword Beast (--layout 70). OPT2 appends Red Gadget (--layout 68) and Cyber Phoenix (--layout 69): was 67. TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7b appends Wild Nature's Release (--layout 33). S7a appends White-Horned Dragon (--layout 32). B4 appends Horus LV6 after Ojama Trio; S5a Ring of Destruction; S5b Limiter Removal
        self.assertIn("sScreenshotLayout_RyuKishinClown", table[23])
        self.assertIn("sScreenshotLayout_OjamaTrio", table[24])


if __name__ == "__main__":
    unittest.main()
