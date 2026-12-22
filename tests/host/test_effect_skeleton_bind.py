"""SK_BIND (target-bound rules), continuous skeleton spells (stays_on_field) and Nightmare Wheel on two entries.

SK_BIND {"who", "filter", "pick", "rules", "destroy_self_when_target_leaves"} picks one monster as the target of
the owning continuous spell and records a binding (src_custom/effect_system/effect_bind.c). Effect_ZoneHasRule
gives the bound target its rule bits (CANNOT_ATTACK, CANNOT_CHANGE_POSITION), Effect_OnZoneLeave ends the binding
when either zone leaves and destroys the binder when the flag is set, and EffectBind_ResetAll runs at duel start.
A stays_on_field ACTIVATE entry registers EFFECT_FLAG_STAYS_ON_FIELD; Effect_CardStaysOnField reads it for the
spell-type, activated-backrow and AI remain checks.

Nightmare Wheel is two entries: the ACTIVATE bind and an ON_STANDBY 500 damage. Its bespoke file, header, cursor
state and per-card hook calls are gone.

The C runtime is not run on the host. These tests check the generator output, the manifest, the removed files and
names, and the source text of the new helpers and their call sites.
"""

from __future__ import annotations

import importlib.util
import json
import re
import subprocess
import sys
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
EWRAM_S = ROOT / "asm" / "ram_map_ewram.s"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
BIND_C = ROOT / "src_custom" / "effect_system" / "effect_bind.c"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
INIT_HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
ATTACK_C = ROOT / "src_custom" / "duel_attack_restrictions.c"
MONSTER_HOOKS_C = ROOT / "src_custom" / "monster_effect_hooks.c"
TURN_HOOKS_C = ROOT / "src_custom" / "turn_effect_hooks.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
BACKROW_C = ROOT / "src_custom" / "duel_activated_backrow.c"
AI_SPELL_C = ROOT / "src_custom" / "ai_spell_hooks.c"
EXECUTOR_C = ROOT / "src_custom" / "permanent_effects" / "executor_makyura.c"
CODE_8043_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
DISPATCH_GEN = ROOT / "tools" / "generate_spell_effect_dispatch.py"

CARD = "NIGHTMARE_WHEEL"
DESIGNER_POPUP = (
    "Target 1 monster your opponent controls: it cannot attack or change its position. "
    "When it leaves the field, destroy this card. "
    "During your Standby Phase: inflict 500 damage to your opponent."
)
REMOVED_FILES = (
    ROOT / "src_custom" / "spell_effects" / "nightmare_wheel.c",
    ROOT / "include" / "nightmare_wheel.h",
)
REMOVED_NAMES = (
    "EffectNightmareWheel",
    "NightmareWheel_",
    "TryApplyNightmareWheel",
    "IsActivatedNightmareWheelZone",
    "IsNightmareWheelCard",
    "CanActivateNightmareWheel",
    "FieldHasNightmareWheelTarget",
    "BeginNightmareWheelTargeting",
    "TrySelectNightmareWheelTarget",
    "CancelNightmareWheelTargeting",
    "DUEL_CURSOR_NIGHTMARE_WHEEL_TARGET",
    "nightmare_wheel.h",
    "nightmare_wheel.c",
)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, signature: str) -> str:
    """Body of the C function whose header starts with signature (brace-matched)."""
    start = text.index(signature)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace:i + 1]
    raise AssertionError(f"unbalanced body for {signature}")


def _manifest_entries(card: str) -> list[dict]:
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s["cardId"] == card]


def _registry_rows(card: str) -> list[str]:
    text = _read(REGISTRY_INC)
    return re.findall(r"  \{\n    " + card + r",\n((?:    [^\n]*\n){10})  \}, /\* row", text)


class TestSkBindRender(unittest.TestCase):
    def test_wheel_bind_step_encodes_pick_destroy_and_rules(self):
        table = _read(TABLE_INC)
        self.assertIn(
            "{ EFFECT_SCRIPT_SK_BIND, EFFECT_WHO_OPP, EFFECT_STEP_PICK, EFFECT_BIND_DESTROY_SELF, 1, 0 },",
            table,
        )
        self.assertIn("  (EFFECT_RULE_CANNOT_ATTACK | EFFECT_RULE_CANNOT_CHANGE_POSITION), /* 1 */", table)

    def test_bind_without_pick_or_destroy_encodes_zeros(self):
        entry = {"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ACTIVATE",
                 "stays_on_field": True,
                 "steps": [{"op": "SK_BIND", "who": "BOTH", "rules": ["CANNOT_ATTACK"]}]}
        text = GEN.render_scripts_table([entry], "test bind plain")
        self.assertIn("{ EFFECT_SCRIPT_SK_BIND, EFFECT_WHO_BOTH, 0, 0, 1, 0 },", text)  # s0 = index of the mask
        self.assertIn("  (EFFECT_RULE_CANNOT_ATTACK), /* 1 */", text)

    def test_stays_on_field_registry_flag_on_the_activate_row_only(self):
        rows = _registry_rows(CARD)
        self.assertEqual(len(rows), 2, msg="Nightmare Wheel has one ACTIVATE row and one standby row")
        activate = [r for r in rows if "EFFECT_TYPE_ACTIVATE" in r]
        standby = [r for r in rows if "EFFECT_EVENT_ON_TURN_STANDBY" in r]
        self.assertEqual(len(activate), 1)
        self.assertEqual(len(standby), 1)
        self.assertIn("EFFECT_FLAG_STAYS_ON_FIELD", activate[0])
        self.assertNotIn("STAYS_ON_FIELD", standby[0])
        self.assertIn("EffectCond_SkeletonGate", activate[0])
        self.assertIn("EffectCond_SkelStandby", standby[0])

    def test_stays_flag_combines_with_opt(self):
        entry = {"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ACTIVATE",
                 "stays_on_field": True, "opt": True,
                 "steps": [{"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK"]}]}
        rows, _ = GEN.build_registry_rows({"scripts": [entry], "effects": []})
        self.assertEqual(len(rows), 1)
        self.assertEqual(rows[0].flags, "EFFECT_FLAG_OPT | EFFECT_FLAG_STAYS_ON_FIELD")

    def test_skeleton_sample_renders_the_bind_and_the_stays_flag(self):
        result = subprocess.run(
            [sys.executable, str(GENERATOR), "--check-skeleton-sample"],
            cwd=str(ROOT), capture_output=True, text=True,
        )
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn("SK_BIND rejections ok", result.stdout)

    def test_bind_op_is_inside_the_skeleton_range(self):
        header = _read(EFFECT_SCRIPTS_H)
        draw = header.index("EFFECT_SCRIPT_SK_DRAW,")
        bind = header.index("EFFECT_SCRIPT_SK_BIND,")
        negate = header.index("EFFECT_SCRIPT_SK_NEGATE")
        self.assertTrue(draw < bind < negate, msg="SK_BIND must sit inside EffectSkeleton_IsSkeletonOp's range")


class TestSkBindValidation(unittest.TestCase):
    def test_every_rejection_case_raises_with_its_fragment(self):
        GEN.check_bind_rejections()

    def test_bind_outside_a_stays_on_field_activate_is_refused(self):
        entry = {"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ON_STANDBY",
                 "steps": [{"op": "SK_BIND", "who": "OPP", "rules": ["CANNOT_ATTACK"]}]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([entry], "test")
        self.assertIn("SK_BIND needs trigger ACTIVATE", str(ctx.exception))

    def test_only_zone_checked_rules_can_be_bound(self):
        entry = {"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ACTIVATE",
                 "stays_on_field": True,
                 "steps": [{"op": "SK_BIND", "who": "OPP", "rules": ["NO_TRAPS"]}]}
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table([entry], "test")
        # S6a: every zone flag can be bound; the global locks (NO_TRAPS, NO_SPELLS) are per-card, so they are refused.
        self.assertIn("is not wired to bindings", str(ctx.exception))


class TestNightmareWheelManifest(unittest.TestCase):
    def test_two_entries_activate_bind_and_standby_damage(self):
        entries = _manifest_entries(CARD)
        self.assertEqual(len(entries), 2)
        bind = [e for e in entries if e.get("trigger") == "ACTIVATE"]
        standby = [e for e in entries if e.get("trigger") == "ON_STANDBY"]
        self.assertEqual(len(bind), 1)
        self.assertEqual(len(standby), 1)
        self.assertTrue(bind[0]["stays_on_field"])
        self.assertEqual(bind[0]["kind"], "SPELL")
        self.assertEqual(bind[0]["steps"], [{
            "op": "SK_BIND", "who": "OPP", "pick": True,
            "rules": ["CANNOT_ATTACK", "CANNOT_CHANGE_POSITION"],
            "destroy_self_when_target_leaves": True,
        }])
        self.assertEqual(standby[0]["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}])

    def test_popup_is_the_designer_text(self):
        data = json.loads(_read(CARD_MANIFEST))
        card = next(c for c in data["cards"] if c.get("card_const") == CARD)
        self.assertEqual(card["effect_texts"]["popup_1"], DESIGNER_POPUP)

    def test_printed_description_is_the_designer_text_without_once_per_turn(self):
        data = json.loads(_read(CARD_MANIFEST))
        card = next(c for c in data["cards"] if c.get("card_const") == CARD)
        self.assertEqual(card["description"]["pages"], DESIGNER_POPUP)
        self.assertNotIn("Once per turn", card["description"]["pages"])
        self.assertNotIn("must be on the field", card["description"]["pages"])

    def test_generated_standby_and_bind_rows_cover_the_card(self):
        self.assertIn("sNIGHTMARE_WHEELSteps", _read(TABLE_INC))
        self.assertIn("sNIGHTMARE_WHEEL_2Steps", _read(TABLE_INC))


class TestPerCopyTurnRows(unittest.TestCase):
    """ON_STANDBY / ON_END_PHASE rows run once per face-up copy on the side (the legacy Wheel loop)."""

    def test_flag_on_turn_trigger_rows_only(self):
        for trigger in ("ON_STANDBY", "ON_END_PHASE"):
            entry = {"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": trigger,
                     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]}
            rows, _ = GEN.build_registry_rows({"scripts": [entry], "effects": []})
            self.assertEqual(len(rows), 1)
            self.assertIn("EFFECT_FLAG_PER_COPY", rows[0].flags, msg=trigger)
        for trigger, extra in (("ON_SUMMON", {}), ("ON_DESTROYED", {"kind": "SPELL"}),
                               ("ON_OPP_ACTIVATE", {"kind": "SPELL"})):
            entry = {"cardId": "NIGHTMARE_WHEEL", "trigger": trigger, "steps": [], **extra}
            entry.setdefault("kind", "SPELL")
            entry["steps"] = [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -500}]
            if trigger == "ON_OPP_ACTIVATE":
                entry["steps"] = [{"op": "SK_NEGATE"}]
            rows, _ = GEN.build_registry_rows({"scripts": [entry], "effects": []})
            for r in rows:
                self.assertNotIn("EFFECT_FLAG_PER_COPY", r.flags, msg=trigger)
        activate = [r for r in _registry_rows(CARD) if "EFFECT_TYPE_ACTIVATE" in r]
        self.assertNotIn("PER_COPY", activate[0])

    def test_every_manifest_turn_entry_has_the_flag(self):
        data = json.loads(_read(MANIFEST))
        turn = [s for s in data["scripts"] if s.get("trigger") in ("ON_STANDBY", "ON_END_PHASE")]
        # B3b adds the Standby rows of Burning Land (two) and Mask of the Accursed (one). S4a adds the two Silent
        # Swordsman Standby pilots (ON_STANDBY).
        # S7b adds Mirage of Nightmare (ON_END_PHASE, the opponent's Standby draw).
        # C6 adds Ebon Magician Curran and White Magician Pikeru (ON_STANDBY).
        # B2 converts Dancing Fairy from a TURN row to an ON_STANDBY row with a "while" (self_position DEFENSE).
        # G5 adds Destiny HERO - Defender, Elemental HERO Lady Heat, Evil Dragon Ananta and Jain (ON_END_PHASE).
        # F2 adds Aurkus, Ehren and Shire (ON_END_PHASE).
        # C7 converts Spirit of the Breeze from a turn_effects row to an ON_STANDBY row with a "while" (self_position ATTACK).
        # G6 adds Elemental HERO Ocean and Elemental HERO Woodsman (ON_STANDBY), The Agent of Wisdom - Mercury (ON_STANDBY)
        # and Yubel - Terror Incarnate (ON_END_PHASE).
        # F3 adds The Legendary Exodia Incarnate (ON_END_PHASE).
        # A1 adds Azure-Eyes Silver Dragon (ON_STANDBY, Normal Monster revival from the GY).
        # V2 adds The Unstoppable Exodia Incarnate (ON_STANDBY).
        # V5 adds Silent Swordsman and Silent Swordsman Zero (ON_STANDBY).
        # ARMED_DRAGON_LV3 converts from a turn_effects row to an ON_STANDBY row (SSM2).
        # PG21 adds Ectoplasmer (ON_END_PHASE, "turn": "BOTH": each End Phase, either side).
        # PG24 adds Yata-Garasu (ON_END_PHASE return, while self_summoned_or_flipped_this_turn).
        # PG29 adds Weapon Change (ON_STANDBY, optional, the swap until the opponent's End Phase).
        # PG31 adds Wave-Motion Cannon (ON_STANDBY, the counter: its own permStage, one per own Standby Phase).
        # PG32 adds Mask of Dispel (ON_STANDBY, 500 to the controller of the Spell it marked, on its own Standby Phase).
        # PG37 adds Armed Dragon LV5 and Horus the Black Flame Dragon LV4 (ON_END_PHASE, optional, while self_battle_killed_this_turn).
        # INF16 adds Evil HERO Infernal Sniper (ON_STANDBY, the 1000 burn while face-up Defense; its RULE row is not a turn row).
        self.assertEqual(sorted(s["cardId"] for s in turn),
                         ["ARMED_DRAGON_LV3", "ARMED_DRAGON_LV5", "AURKUS_LIGHTSWORN_DRUID", "AZURE_EYES_SILVER_DRAGON", "BOWGANIAN", "BURNING_LAND", "BURNING_LAND", "CURE_MERMAID", "DANCING_FAIRY", "DESTINY_HERO_DEFENDER", "EBON_MAGICIAN_CURRAN", "ECTOPLASMER",
                          "EHREN_LIGHTSWORN_MONK", "ELEMENTAL_HERO_LADY_HEAT", "ELEMENTAL_HERO_OCEAN", "ELEMENTAL_HERO_WOODSMAN", "EVIL_DRAGON_ANANTA", "EVIL_HERO_INFERNAL_SNIPER", "HORUS_THE_BLACK_FLAME_DRAGON_LV4",
                          "IMPERIAL_ORDER", "JAIN_LIGHTSWORN_PALADIN", "MASK_OF_DISPEL", "MASK_OF_THE_ACCURSED", "MIRAGE_OF_NIGHTMARE", "NIGHTMARE_WHEEL", "SHIRE_LIGHTSWORN_SPIRIT",
                          "SILENT_MAGICIAN_LV4", "SILENT_SWORDSMAN", "SILENT_SWORDSMAN_LV3", "SILENT_SWORDSMAN_LV5", "SILENT_SWORDSMAN_ZERO",
                          "SOLAR_FLARE_DRAGON", "SOUL_ABSORBING_BONE_TOWER",
                          "SPIRIT_OF_THE_BREEZE", "THE_AGENT_OF_WISDOM_MERCURY", "THE_LEGENDARY_EXODIA_INCARNATE", "THE_UNSTOPPABLE_EXODIA_INCARNATE", "WAVE_MOTION_CANNON", "WEAPON_CHANGE", "WHITE_MAGICIAN_PIKERU", "YATA_GARASU", "YUBEL_TERROR_INCARNATE"])
        standby = [r for r in _registry_rows(CARD) if "EFFECT_EVENT_ON_TURN_STANDBY" in r]
        self.assertEqual(len(standby), 1)
        self.assertIn("EFFECT_FLAG_PER_COPY", standby[0])

    def test_effect_ctx_carries_copy_index(self):
        self.assertIn("u8 copyIndex;", _read(EFFECT_H))

    def test_dispatch_runs_the_copy_loop_for_flagged_rows(self):
        text = _read(EFFECT_C)
        body = _function_body(text, "void Effect_DispatchEvent(")
        self.assertIn("EFFECT_FLAG_PER_COPY", body)
        self.assertIn("RunPerCopyRow(e, ev)", body)
        loop = _function_body(text, "static void RunPerCopyRow(")
        self.assertIn("for (copy = 0; copy < EFFECT_PER_COPY_MAX; copy++)", loop)
        self.assertIn("ctx.copyIndex = copy;", loop)
        self.assertIn("e->condition(&ctx)", loop)
        self.assertIn("break;", loop)

    def test_copy_loop_stops_on_the_condition_not_the_opt_mark(self):
        loop = _function_body(_read(EFFECT_C), "static void RunPerCopyRow(")
        # The condition decides the copy; OPT is checked once before the loop and marked once after it.
        self.assertLess(loop.index("EffectOpt_IsUsed"), loop.index("for (copy"))
        self.assertGreater(loop.index("EffectOpt_MarkUsed"), loop.index("for (copy"))
        self.assertNotIn("EffectRunPipeline", loop)

    def test_face_up_owner_counts_copies(self):
        text = _read(TRIGGERS_C)
        body = _function_body(text, "static struct DuelCard *FaceUpOwnerOnSide(")
        self.assertIn("u8 skip = copyIndex;", body)
        self.assertIn("FaceUpZoneOnRow(cardId, monsterRow, &skip)", body)
        self.assertIn("FaceUpZoneOnRow(cardId, backRow, &skip)", body)
        row = _function_body(text, "static struct DuelCard *FaceUpZoneOnRow(")
        self.assertIn("if (*skip == 0)", row)
        self.assertIn("(*skip)--;", row)

    def test_standby_and_end_phase_pass_the_copy_index(self):
        text = _read(TRIGGERS_C)
        self.assertIn("ACTIVE_DUELIST_BACKROW, ctx->copyIndex);", _function_body(text, "u8 EffectCond_SkelStandby("))
        self.assertIn("INACTIVE_DUELIST_BACKROW, ctx->copyIndex);", _function_body(text, "u8 EffectCond_SkelEndPhase("))

    def test_imperial_order_guard_still_per_copy(self):
        text = _read(TRIGGERS_C)
        for name in ("u8 EffectCond_SkelStandby(", "u8 EffectCond_SkelEndPhase("):
            self.assertIn("Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)", _function_body(text, name))


class TestLegacyWiringRemoved(unittest.TestCase):
    def test_bespoke_files_are_absent(self):
        for path in REMOVED_FILES:
            self.assertFalse(path.exists(), msg=f"{path} must be deleted")

    def test_no_removed_name_remains_in_hand_written_sources(self):
        roots = [ROOT / "src_custom", ROOT / "include", ROOT / "asm"]
        for base in roots:
            for path in base.rglob("*"):
                if not path.is_file() or path.suffix not in (".c", ".h", ".s", ".inc"):
                    continue
                parts = path.relative_to(ROOT).parts
                if "generated" in parts or "debug" in parts:
                    continue
                text = _read(path)
                for name in REMOVED_NAMES:
                    self.assertNotIn(name, text, msg=f"{name} still referenced in {path}")

    def test_no_card_constant_wiring_left_in_hook_files(self):
        for path in (CARD_HOOKS_C, EXECUTOR_C, CODE_8043_C, BACKROW_C, AI_SPELL_C):
            self.assertNotIn(CARD, _read(path), msg=f"{CARD} still in {path}")

    def test_dispatch_generator_no_longer_skips_the_wheel_stem(self):
        self.assertNotIn('"nightmare_wheel"', _read(DISPATCH_GEN))
        self.assertNotIn("EffectNightmareWheel", _read(DISPATCH_CASES))

    def test_tally_row_and_total_updated(self):
        tally = _read(TALLY_MD)
        self.assertNotIn("nightmare_wheel.c", tally)
        self.assertEqual(tally_stated_total(tally), len(tally_rows(tally)))  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); CF1 removes five Chrysalis rows (911 - 5); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows (952 - 7)  # V1 removes seven rows (959 - 7)  # A1 removes seven rows (981 - 7)  # G10 removes five rows (1023 - 5)  # G9 removes ten rows (1033 - 10)  # G8 removes six rows (1039 - 6)  # G7 removes eight rows (1047 - 8)  # G6 removes nine rows (1056 - 9)  # G5 removes ten rows (1066 - 10)  # G4 removes eight rows (1074 - 8)  # S7b removes three rows (1144 - 3)  # S7a removes six rows (1150 - 6)  # S6a removed four tally rows (1159 - 4); B3b removed nine tally rows (1187 - 9); S4a removed four (1178 - 4); S4b removed four (1174 - 4); S5a four (1167 - 4)  # C2 removes eight rows (1137 - 8)  # G1 removes six rows (1094 - 6)  # G2 removes seven rows (1088 - 7)

    def test_pre_activation_branch_and_cursor_cases_are_gone(self):
        text = _read(CODE_8043_C)
        self.assertNotIn("IsNightmareWheelCard", text)
        self.assertNotIn("DUEL_CURSOR_NIGHTMARE_WHEEL_TARGET", text)


class TestSharedHelpers(unittest.TestCase):
    def test_effect_bind_file_defines_the_api(self):
        text = _read(BIND_C)
        for sig in ("u8 EffectBind_Record(", "u8 EffectBind_ZoneHasRule(",
                    "void Effect_OnZoneLeave(", "void EffectBind_ResetAll(void)"):
            self.assertIn(sig, text)

    def test_declared_in_headers(self):
        self.assertIn("u8 Effect_CardStaysOnField(u16 cardId);", _read(EFFECT_H))
        self.assertIn("void Effect_OnZoneLeave(struct DuelCard *zone);", _read(EFFECT_H))
        self.assertIn("EFFECT_FLAG_STAYS_ON_FIELD = 1 << 1", _read(EFFECT_H))
        skel = _read(SKELETON_H)
        self.assertIn("u8 EffectBind_ZoneHasRule(const struct DuelCard *zone, u64 rule);", skel)
        self.assertIn("#define EFFECT_BIND_DESTROY_SELF 0x01", skel)

    def test_zone_has_rule_consults_bindings_before_the_face_up_test(self):
        body = _function_body(_read(EFFECT_C), "u8 Effect_ZoneHasRule(")
        self.assertIn("EffectBind_ZoneHasRule(zone, rule)", body)
        self.assertLess(body.index("EffectBind_ZoneHasRule"), body.index("EffectZone_IsFaceUpForEffects"))

    def test_stays_on_field_query_reads_the_registry_flag(self):
        body = _function_body(_read(EFFECT_C), "u8 Effect_CardStaysOnField(")
        self.assertIn("EFFECT_FLAG_STAYS_ON_FIELD", body)

    def test_ram_map_has_the_binding_array_at_100_bytes(self):
        text = _read(EWRAM_S)
        self.assertIn("_kernel_malloc_ewram_array gEffectBindings, 0xA0", text)

    def test_binding_slots_are_two_backrows_by_five_columns(self):
        text = _read(BIND_C)
        self.assertIn("#define BIND_BACKROWS 2", text)
        self.assertIn("gEffectBindings[BIND_BACKROWS][MAX_ZONES_IN_ROW]", text)
        # 2 * MAX_ZONES_IN_ROW slots of struct EffectBinding (16 bytes: 2 u16, 1 u64 rules, 3 u8, 1 pad) = 0xA0 bytes in EWRAM.
        self.assertEqual(2 * 5 * 16, 0xA0)


class TestWiringAtCallSites(unittest.TestCase):
    def test_clear_zone_hook_calls_effect_on_zone_leave(self):
        text = _read(INIT_HOOKS_C)
        self.assertIn("Effect_OnZoneLeave(zone);", text)
        self.assertNotIn("TryApplyNightmareWheelOnTargetLeave", text)

    def test_init_board_resets_bindings(self):
        text = _read(INIT_HOOKS_C)
        self.assertIn("EffectBind_ResetAll();", text)

    def test_attack_check_uses_the_generic_cannot_attack_rule(self):
        text = _read(ATTACK_C)
        self.assertIn("Effect_ZoneHasRule(zone, EFFECT_RULE_CANNOT_ATTACK)", text)

    def test_position_checks_use_the_generic_rule(self):
        text = _read(MONSTER_HOOKS_C)
        self.assertNotIn("NightmareWheel_CannotChangeBattlePosition", text)
        self.assertGreaterEqual(text.count("Duel_ZoneCannotChangeBattlePosition("), 3)

    def test_standby_damage_is_the_skeleton_row_not_a_hook(self):
        self.assertNotIn("TryApplyNightmareWheelStandbyDamage", _read(TURN_HOOKS_C))

    def test_activated_backrow_uses_the_generic_check(self):
        text = _read(BACKROW_C)
        self.assertIn("Effect_CardStaysOnField(zone->id) && EffectZone_IsFaceUpForEffects(zone)", text)

    def test_spell_type_treats_stays_on_field_as_normal(self):
        text = _read(CARD_HOOKS_C)
        self.assertIn("Effect_CardStaysOnField(cardId)", text)

    def test_ai_keeps_a_stays_on_field_spell_on_the_field(self):
        text = _read(AI_SPELL_C)
        body = _function_body(text, "static u8 SpellShouldRemainOnFieldAfterActivation(")
        self.assertIn("Effect_CardStaysOnField(cardId)", body)


class TestSkeletonOpSource(unittest.TestCase):
    def test_bind_step_target_check_exists(self):
        body = _function_body(_read(OPS_C), "u8 EffectSkeleton_StepHasTargetAfterHands(")
        self.assertIn("case EFFECT_SCRIPT_SK_BIND:", body)

    def test_bind_routes_through_the_pick_and_auto_pick_machinery(self):
        text = _read(OPS_C)
        body = _function_body(text, "static enum DuelActionResult BindOneTarget(")
        self.assertIn("PickOneField(SK_ACT_BIND, EFFECT_ZONE_MONSTERS, askPlayer, step, run)", body)
        self.assertIn("DestroyUnboundBinder(run)", body)
        self.assertIn("SK_ACT_BIND", text)

    def test_no_binding_destroys_the_binder_and_other_results_do_not(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult BindOneTarget(")
        self.assertIn("result == DUEL_ACTION_OK", body)
        self.assertIn("result == DUEL_ACTION_INVALID", body)
        self.assertLess(body.index("return result;"), body.index("DestroyUnboundBinder(run)"))

    def test_unbound_binder_goes_to_its_controller_graveyard_turn_relative(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult DestroyUnboundBinder(")
        self.assertIn("Duel_DestroyZone(run->source, run->controller, TRUE)", body)

    def test_bind_flips_the_binder_face_up_and_records(self):
        body = _function_body(_read(OPS_C), "static enum DuelActionResult BindChosenZone(")
        self.assertIn("EffectBind_Record(run->source, target, EffectStep_RuleMask(step), step->a2)", body)
        self.assertIn("Duel_ActivateContinuousZone(run->source)", body)

    def test_gods_are_not_skipped_for_the_bind_pick(self):
        text = _read(OPS_C)
        self.assertIn("act == SK_ACT_BIND ? 0 : SK_FLAG_SKIP_GODS", text)
        body = _function_body(text, "static enum DuelActionResult AutoPickFieldAndAct(")
        self.assertIn("if (act == SK_ACT_BIND)", body)

    def test_standby_and_end_phase_guards_check_imperial_order(self):
        text = _read(TRIGGERS_C)
        for name in ("u8 EffectCond_SkelStandby(", "u8 EffectCond_SkelEndPhase("):
            self.assertIn("Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)", _function_body(text, name))


class TestPickCursorForSpells(unittest.TestCase):
    def test_cancel_path_is_wired_to_the_destroy(self):
        # Spells reach the pick through HandlePlayerBackrowAction -> ActivateSpellEffect -> the registry row. The
        # cursor is the same blocking pick used by IGNITION; this only checks that a cancel is not left unhandled.
        body = _function_body(_read(OPS_C), "static enum DuelActionResult BindOneTarget(")
        self.assertIn("DestroyUnboundBinder", body)


if __name__ == "__main__":
    unittest.main()
