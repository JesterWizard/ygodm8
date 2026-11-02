"""S6b: attack-target restriction rules (human and AI), monster attack triggers (ON_ATTACK_DECLARED, ON_ATTACKED), the coin
toss op (SK_COIN) and the battle-only ATK ZERO factor. Six pilots: Magician's Valkyria, Raregold Armor, Staunch Defender,
Paladin of White Dragon, Marshmallon and Fairy Box.

The C runtime is not run on the host. These tests check the manifest, the generator output and its rejections, the generated
tables, the source text of the attack flows (the four call sites that emit the attack events), the removed legacy files and
names, the screenshot layout and the tally.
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
SCRIPTS_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_EVENTS_H = ROOT / "include" / "effect_events.h"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
EFFECT_EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
EFFECT_ATK_SCALE_C = ROOT / "src_custom" / "effect_system" / "effect_atk_scale.c"
EFFECT_BIND_C = ROOT / "src_custom" / "effect_system" / "effect_bind.c"
EFFECT_TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
CARD_HOOKS_C = ROOT / "src_custom" / "card_hooks.c"
HUMAN_HOOKS_C = ROOT / "src_custom" / "code_8043EF4_hooks.c"
AI_ATTACK_C = ROOT / "src_custom" / "ai_attack_hooks.c"
AI_DECISION_C = ROOT / "src_custom" / "ai_decision" / "ai_decision_core.c"
RAM_MAP = ROOT / "asm" / "ram_map_ewram.s"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"

PILOTS = ("MAGICIANS_VALKYRIA", "RAREGOLD_ARMOR", "STAUNCH_DEFENDER", "PALADIN_OF_WHITE_DRAGON", "MARSHMALLON", "FAIRY_BOX")
REMOVED_FILES = (
    "src_custom/trap_effects/fairy_box.c", "include/fairy_box.h",
    "src_custom/spell_effects/raregold_armor.c", "include/raregold_armor.h",
    "src_custom/activated_effects/marshmallon.c", "include/marshmallon.h",
)
REMOVED_NAMES = (
    "IsActivatedFairyBoxZone", "MarkFairyBoxJustSet", "AgeFairyBoxSetFlags", "ShouldActivateFairyBoxUpkeep",
    "ActivateFairyBoxUpkeep", "ActivateFairyBoxTurnEffect", "FAIRY_BOX_LP_COST", "RaregoldArmor_", "ApplyMarshmallonBattleEffect", "CanActivateMARSHMALLON",
    "ActivateMARSHMALLONEffect", "TryApplyFairyBoxToPendingAction",
)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _squash(text: str) -> str:
    return re.sub(r"\s+", " ", text)


def _entries(card: str) -> list[dict]:
    return [s for s in json.loads(_read(MANIFEST))["scripts"] if s.get("cardId") == card]


class TestPilotManifest(unittest.TestCase):
    def test_valkyria_is_a_monster_grant_of_cannot_be_attacked(self):
        (entry,) = _entries("MAGICIANS_VALKYRIA")
        self.assertEqual((entry["trigger"], entry["rules"]), ("RULE", ["CANNOT_BE_ATTACKED"]))
        self.assertEqual(entry["grant"], {"who": "SELF", "filter": {"card_kind": "MONSTER", "type": "SPELLCASTER",
                                                                   "exclude_self": True}})

    def test_raregold_is_a_continuous_bind_of_must_be_attacked(self):
        (entry,) = _entries("RAREGOLD_ARMOR")
        self.assertEqual((entry["trigger"], entry["kind"]), ("ACTIVATE", "SPELL"))
        self.assertTrue(entry["stays_on_field"])
        self.assertEqual(entry["steps"], [{"op": "SK_BIND", "who": "SELF", "pick": True, "rules": ["MUST_BE_ATTACKED"],
                                           "destroy_self_when_target_leaves": True}])

    def test_staunch_defender_binds_until_the_end_of_the_turn_and_does_not_negate(self):
        (entry,) = _entries("STAUNCH_DEFENDER")
        self.assertEqual((entry["trigger"], entry["kind"]), ("TRAP_ON_ATTACK", "TRAP"))
        self.assertNotIn("stays_on_field", entry)
        self.assertEqual(entry["steps"], [{"op": "SK_BIND", "who": "SELF", "pick": True,
                                           "filter": {"card_kind": "MONSTER", "face_up_only": True},
                                           "rules": ["MUST_BE_ATTACKED"], "until": "END_OF_TURN"}])
        self.assertFalse(any(s.get("op") == "SK_NEGATE_ATTACK" for s in entry["steps"]))

    def test_paladin_destroys_the_face_down_defense_target_on_attack_declaration(self):
        (entry,) = _entries("PALADIN_OF_WHITE_DRAGON")
        self.assertEqual(entry["trigger"], "ON_ATTACK_DECLARED")
        self.assertEqual(entry["event_filter"], {"card_kind": "MONSTER", "face_down_only": True, "defense_only": True})
        self.assertEqual(entry["steps"], [{"op": "SK_DESTROY", "target": "EVENT"}])

    def test_marshmallon_damages_the_attacker_after_damage_and_stays_battle_indestructible(self):
        (trigger,) = [s for s in _entries("MARSHMALLON") if s["trigger"] == "ON_ATTACKED"]
        self.assertEqual(trigger["timing"], "AFTER_DAMAGE")
        self.assertEqual(trigger["steps"], [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1000}])
        (rule,) = [s for s in _entries("MARSHMALLON") if s["trigger"] == "RULE"]
        self.assertEqual(rule["rules"], ["CANNOT_BE_DESTROYED_BY_BATTLE"])

    def test_fairy_box_tosses_a_coin_then_zeroes_the_attacker_for_the_battle(self):
        (entry,) = _entries("FAIRY_BOX")
        self.assertEqual((entry["trigger"], entry["kind"]), ("TRAP_ON_ATTACK", "TRAP"))
        self.assertTrue(entry["stays_on_field"])
        self.assertEqual(entry["steps"], [{"op": "SK_COIN"},
                                          {"op": "SK_ATK_SCALE", "target": "ATTACKER", "factor": "ZERO"}])

    def test_every_pilot_has_its_entries_and_the_card_text(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        for card in PILOTS:
            self.assertTrue(_entries(card), card)
            self.assertIn("popup_1", cards[card]["effect_texts"], card)
        self.assertEqual(cards["FAIRY_BOX"]["effect_texts"]["popup_1"],
                         "When your opponent's monster declares an attack: toss a coin; on heads its ATK becomes 0 for this battle.")
        self.assertEqual(set(cards["MARSHMALLON"]["effect_texts"]), {"popup_1", "popup_2"})


class TestGeneratedTables(unittest.TestCase):
    def setUp(self):
        self.scripts = _read(SCRIPTS_INC)
        self.registry = _read(REGISTRY_INC)

    def test_coin_step_and_zero_factor_render(self):
        self.assertIn("{ EFFECT_SCRIPT_SK_COIN, 0, 0, 0, 0, 0 },", self.scripts)
        self.assertIn("{ EFFECT_SCRIPT_SK_ATK_SCALE, EFFECT_STEP_ATTACKER, EFFECT_ATK_ZERO, 1, 0, 0 },", self.scripts)
        self.assertIn("EFFECT_ATK_ZERO = 2", _read(ROOT / "include" / "effect_skeleton.h"))

    def test_until_end_of_turn_bind_sets_its_flag(self):
        self.assertRegex(self.scripts, r"\{ EFFECT_SCRIPT_SK_BIND, EFFECT_WHO_SELF, EFFECT_STEP_PICK, "
                                       r"EFFECT_BIND_UNTIL_END_OF_TURN, \(EFFECT_RULE_MUST_BE_ATTACKED\), \d+ \},")

    def test_valkyria_grant_row_carries_its_filter_and_flag(self):
        match = re.search(r"\{ MAGICIANS_VALKYRIA, EFFECT_WHO_SELF, (\d+), EFFECT_RULE_CANNOT_BE_ATTACKED \},", self.scripts)
        self.assertIsNotNone(match)
        self.assertIn("#define EFFECT_GRANT_ROW_COUNT 8", self.scripts)  # V4 adds AMAZONESS_QUEEN; V2 adds EGYPTIAN_GOD_SLIME

    def test_rule_rows_for_the_new_flags(self):
        self.assertIn("  { MARSHMALLON, EFFECT_RULE_CANNOT_BE_DESTROYED_BY_BATTLE, 0 },", self.registry)
        self.assertIn("#define EFFECT_RULE_ROW_COUNT 42", self.registry)
        self.assertNotIn("MAGICIANS_VALKYRIA, EFFECT_RULE_CANNOT_BE_ATTACKED", self.registry.split("sEffectRuleRows")[1][:400])

    def test_attack_events_are_registered_and_marshmallon_is_after_damage(self):
        self.assertIn("    EFFECT_EVENT_ON_ATTACK_DECLARED,", self.registry)
        self.assertIn("    EFFECT_EVENT_ON_ATTACKED,", self.registry)
        self.assertRegex(self.registry, r"MARSHMALLON,\s+EFFECT_KIND_PERMANENT,\s+EFFECT_TYPE_TRIGGER,\s+EFFECT_EVENT_ON_ATTACKED,"
                                        r"\s+EFFECT_META_NONE,\s+EFFECT_FLAG_ATTACK_AFTER_DAMAGE,\s+EffectCond_SkelAttacked,")
        self.assertRegex(self.registry, r"PALADIN_OF_WHITE_DRAGON,\s+EFFECT_KIND_PERMANENT,\s+EFFECT_TYPE_TRIGGER,"
                                        r"\s+EFFECT_EVENT_ON_ATTACK_DECLARED,\s+EFFECT_META_NONE,\s+EFFECT_FLAG_NONE,"
                                        r"\s+EffectCond_SkelAttackDeclared,")

    def test_fairy_box_row_is_a_pass_through_window_row(self):
        self.assertRegex(self.registry, r"FAIRY_BOX,\s+EFFECT_KIND_TRAP,\s+EFFECT_TYPE_ACTIVATE,")
        self.assertIn("EFFECT_FLAG_WINDOW_ATTACK", self.registry.split("FAIRY_BOX,")[1][:200])
        self.assertNotIn("EFFECT_FLAG_NEGATES_ATTACK", self.registry.split("FAIRY_BOX,")[1][:200])

    def test_generator_check_passes_in_a_subprocess(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"], capture_output=True,
                                text=True, cwd=str(ROOT))
        self.assertEqual(result.returncode, 0, msg=result.stdout + result.stderr)
        self.assertIn("skeleton sample ok", result.stdout)


class TestGeneratorRejections(unittest.TestCase):
    def _rejects(self, entries, fragment):
        with self.assertRaises(SystemExit) as ctx:
            GEN.expand_scripts(entries)
        self.assertIn(fragment, str(ctx.exception))

    def test_coin_must_be_followed_by_a_step(self):
        self._rejects([{"cardId": "FAIRY_BOX", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK", "stays_on_field": True,
                        "steps": [{"op": "SK_COIN"}]}], "SK_COIN needs 1 step(s) after it")

    def test_coin_takes_no_keys(self):
        self._rejects([{"cardId": "FAIRY_BOX", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK", "stays_on_field": True,
                        "steps": [{"op": "SK_COIN", "who": "SELF"}, {"op": "SK_DRAW", "who": "SELF", "count": 1}]}],
                      "SK_COIN takes heads and tails only")

    def test_zero_factor_is_only_for_the_attacker(self):
        self._rejects([{"cardId": "FAIRY_BOX", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK", "stays_on_field": True,
                        "steps": [{"op": "SK_ATK_SCALE", "who": "OPP", "count": 1, "factor": "ZERO"}]}],
                      "factor ZERO is only for target ATTACKER")

    def test_timing_is_only_for_on_attacked(self):
        self._rejects([{"cardId": "MARSHMALLON", "trigger": "ON_BATTLE_DAMAGE", "timing": "AFTER_DAMAGE",
                        "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}]}],
                      "timing is only for trigger ON_ATTACKED")

    def test_timing_values_are_checked(self):
        self._rejects([{"cardId": "MARSHMALLON", "trigger": "ON_ATTACKED", "timing": "DURING",
                        "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1000}]}], "is not one of")

    def test_until_must_be_end_of_turn(self):
        self._rejects([{"cardId": "STAUNCH_DEFENDER", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
                        "steps": [{"op": "SK_BIND", "who": "SELF", "rules": ["MUST_BE_ATTACKED"], "until": "END_OF_PHASE"}]}],
                      "until must be END_OF_TURN")

    def test_a_trap_bind_needs_until(self):
        self._rejects([{"cardId": "STAUNCH_DEFENDER", "kind": "TRAP", "trigger": "TRAP_ON_ATTACK",
                        "steps": [{"op": "SK_BIND", "who": "SELF", "rules": ["MUST_BE_ATTACKED"]}]}],
                      "SK_BIND needs trigger ACTIVATE")

    def test_event_filter_is_for_the_attack_target_trigger(self):
        self._rejects([{"cardId": "MARSHMALLON", "trigger": "ON_ATTACKED", "event_filter": {"card_kind": "MONSTER"},
                        "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -1000}]}],
                      "event_filter is only for")

    def test_attacker_target_is_not_allowed_on_on_attacked(self):
        self._rejects([{"cardId": "MARSHMALLON", "trigger": "ON_ATTACKED",
                        "steps": [{"op": "SK_DESTROY", "target": "ATTACKER"}]},],
                      "a step with target ATTACKER is only valid in a TRAP_ON_ATTACK")

    def test_monster_grant_takes_zone_flags_only(self):
        self._rejects([{"cardId": "MAGICIANS_VALKYRIA", "trigger": "RULE", "rules": ["NO_SPELLS"],
                        "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER", "type": "SPELLCASTER"}}}],
                      "a monster grant gives")


class TestAttackFlows(unittest.TestCase):
    """The four attack call sites (the trap attack window's places) emit the attack events, and the pass-through is
    followed by the declaration emit. The AI simulation emits nothing (gHideEffectText, inside the emitters)."""

    def setUp(self):
        self.human = _squash(_read(HUMAN_HOOKS_C))
        self.ai = _squash(_read(AI_ATTACK_C))

    def test_human_direct_attack_declares_and_resolves_with_no_defender(self):
        self.assertEqual(self.human.count("EffectEvent_EmitAttackDeclared(NULL);"), 1)
        self.assertRegex(self.human, r"TrapWindow_RunAttackPassThrough\(\); EffectEvent_EmitAttackDeclared\(NULL\);")
        self.assertEqual(self.human.count("EffectEvent_AttackResolved(NULL);"), 1)

    def test_human_monster_attack_declares_against_the_target_and_resolves_after_damage(self):
        target = "EffectEvent_EmitAttackDeclared(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);"
        self.assertEqual(self.human.count(target), 1)
        self.assertRegex(self.human, r"TrapWindow_RunAttackPassThrough\(\); " + re.escape(target))
        self.assertEqual(self.human.count("EffectEvent_AttackResolved(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);"), 1)
        # After damage: the resolve comes after the damage-flag check that CheckGraveyardAndLoserFlags makes in this flow.
        self.assertRegex(self.human, r"CheckGraveyardAndLoserFlags\(\); EffectEvent_AttackResolved\(gFixedZones")

    def test_ai_attacks_declare_and_resolve_at_the_same_points(self):
        self.assertRegex(self.ai, r"TrapWindow_RunAttackPassThrough\(\); EffectEvent_EmitAttackDeclared\(NULL\);")
        self.assertRegex(self.ai, r"TrapWindow_RunAttackPassThrough\(\); EffectEvent_EmitAttackDeclared\(defender\);")
        self.assertRegex(self.ai, r"CheckGraveyardAndLoserFlags\(\); EffectEvent_AttackResolved\(NULL\);")
        self.assertRegex(self.ai, r"CheckGraveyardAndLoserFlags\(\); EffectEvent_AttackResolved\(defender\);")

    def test_no_attack_flow_runs_the_removed_fairy_box_hook(self):
        for path in (HUMAN_HOOKS_C, AI_ATTACK_C, ROOT / "src_custom" / "draining_shield_hooks.c",
                     ROOT / "src_custom" / "call_of_the_haunted_hooks.c"):
            self.assertNotIn("TryApplyFairyBoxToPendingAction", _read(path), msg=str(path))

    def test_the_emitters_skip_the_ai_simulation_and_void_a_destroyed_target(self):
        text = _squash(_read(EFFECT_EVENTS_C))
        body = text[text.index("void EffectEvent_EmitAttackDeclared"):text.index("void EffectEvent_AttackResolved")]
        self.assertIn("if (gHideEffectText) return;", body)
        self.assertIn("VoidPendingBattleIfOpponentCardGone();", body)
        self.assertLess(body.index("EffectEvent_Emit(&ev);"), body.index("VoidPendingBattleIfOpponentCardGone();"))
        resolved = text[text.index("void EffectEvent_AttackResolved"):text.index("void EffectEvent_EmitCardActivate")]
        self.assertIn("EffectAtkScale_EndBattle();", resolved)

    def test_void_helper_clears_only_a_monster_action_whose_target_is_gone(self):
        text = _squash(_read(CARD_HOOKS_C))
        body = text[text.index("void VoidPendingBattleIfOpponentCardGone(void)"):text.index("void RefreshPendingBattleActionStatsFromZones")]
        self.assertIn("IsPendingMonsterAttackAction(sActionData.id)", body)
        self.assertIn("sActionData.opponentCardId == CARD_NONE", body)
        self.assertIn("sActionData.id = 0;", body)


class TestAttackSourceChecks(unittest.TestCase):
    def test_attack_triggers_read_the_origin_and_the_defender(self):
        text = _squash(_read(EFFECT_TRIGGERS_C))
        attack = text[text.index("u8 EffectCond_SkelAttackDeclared"):text.index("u8 EffectCond_SkelAttacked")]
        self.assertIn("EffectSkeleton_AttackOriginZone()", attack)
        self.assertIn("EffectFilter_MatchCardOwnedBy(script->eventFilter, ev->cardId, ev->zone, owner)", attack)
        attacked = text[text.index("u8 EffectCond_SkelAttacked"):text.index("u8 EffectCond_SkelOppSummon")]
        self.assertIn("rowAfter != eventAfter", attacked)

    def test_monster_grants_skip_the_granter_copy_and_read_monster_rows(self):
        text = _squash(_read(EFFECT_SCRIPTS_C))
        grant = text[text.index("static u8 MonsterGrantCovers"):text.index("u8 EffectGrant_ZoneHasRule")]
        self.assertIn("excludeSelf && source == zone", grant)
        self.assertIn("EFFECT_FILTER_EXCLUDE_SELF", grant)
        self.assertIn("GetTypeGroup(grant->cardId) == TYPE_GROUP_MONSTER", text)

    def test_coin_gate_reads_the_heads_and_tails_branches(self):
        text = _squash(_read(ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"))
        self.assertIn("if (!headsOk && !tailsOk)", text)  # at least one branch has its targets
        self.assertIn("CoinBranchHasTargets(script, &run, (u8)(i + 1 + heads), tails, monsterZoneFreed, &tailsFreed)", text)
        self.assertIn("i = (u8)(i + heads + tails);", text)  # the branch steps are not checked as plain steps

    def test_coin_op_is_run_by_the_script_runner_before_each_step(self):
        text = _squash(_read(EFFECT_SCRIPTS_C))
        self.assertIn("if (script->steps[i].op == EFFECT_SCRIPT_SK_COIN)", text)
        self.assertIn("tailsRoll = RandRangeU8(0, 1);", text)  # the plain toss; an Arcana Force ON_SUMMON row takes the Light Barrier path
        self.assertIn("if (tailsRoll != 0) {", text)
        self.assertIn("if (i >= skipFrom && i < skipTo)", text)

    def test_zero_factor_is_battle_only_and_undone_after_damage(self):
        text = _squash(_read(EFFECT_ATK_SCALE_C))
        self.assertIn("gEffectAtkBattleOnly[slot][col] = 1;", text)
        end = text[text.index("void EffectAtkScale_EndBattle"):text.index("void ApplyEffectAtkScaleToCardInfo")]
        self.assertIn("if (!gEffectAtkBattleOnly[slot][col]) continue;", end)
        self.assertIn("AddCellDelta(slot, col, -(s32)gEffectAtkTrapAmounts[slot][col]);", end)
        self.assertIn("gEffectAtkBattleOnly", _read(RAM_MAP))

    def test_end_of_turn_binds_survive_their_binder_and_end_at_the_boundary(self):
        text = _squash(_read(EFFECT_BIND_C))
        slot = text[text.index("static u8 SlotIsActive"):text.index("u8 EffectBind_Record")]
        self.assertIn("if (!(slot->flags & EFFECT_BIND_UNTIL_END_OF_TURN)) {", slot)
        self.assertIn("EFFECT_BIND_UNTIL_END_OF_TURN", text[text.index("void EffectBind_OnTurnBoundary"):text.index("void EffectBind_ResetAll")])
        events = _read(ROOT / "src_custom" / "effect_system" / "effect_events.c")
        self.assertIn("EffectBind_OnTurnBoundary();", events)

    def test_targets_refuse_cannot_be_attacked_and_forced_targets(self):
        text = _squash(_read(DUEL_HELPERS_C))
        can = text[text.index("u8 Duel_CanAttackMonsterZone(struct DuelCard *zone)"):text.index("struct DuelCard *Duel_GetForcedAttackTarget")]
        self.assertIn("if (Effect_ZoneHasRule(zone, EFFECT_RULE_CANNOT_BE_ATTACKED)) return FALSE;", can)
        self.assertIn("{ Duel_GetMustBeAttackedTarget },", text)
        must = text[text.index("struct DuelCard *Duel_GetMustBeAttackedTarget"):text.index("struct DuelCard *Duel_GetForcedAttackTarget(u8")]
        self.assertIn("Effect_ZoneHasRule(zone, EFFECT_RULE_MUST_BE_ATTACKED)", must)

    def test_ai_decision_drops_attacks_the_target_rules_refuse(self):
        text = _squash(_read(AI_DECISION_C))
        self.assertIn("AiDecision_AttackTargetRefused(&decoded))", text)
        self.assertIn("if (AiDecision_AttackTargetsRestricted())", text)

    def test_removed_legacy_files_and_names_are_gone(self):
        for rel in REMOVED_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)
        hits = []
        for folder in (ROOT / "src_custom", ROOT / "include"):
            for path in folder.rglob("*"):
                if not path.is_file() or path.suffix not in (".c", ".h", ".inc"):
                    continue
                rel = path.relative_to(ROOT).as_posix()
                if "/generated/" in rel or "/debug/" in rel:
                    continue
                text = path.read_text(encoding="utf-8", errors="ignore")
                for name in REMOVED_NAMES:
                    if name in text:
                        hits.append(f"{rel}: {name}")
        self.assertEqual(hits, [])

    def test_event_handler_reservation_covers_sixteen_events(self):
        ram = _read(RAM_MAP)
        self.assertIn("_kernel_malloc_ewram_array gEffectEventHandlers, 0x800", ram)  # S7b adds ON_FLIP (16 events)
        self.assertIn("_kernel_malloc_ewram_array gEffectEventHandlerCounts, 16", ram)
        self.assertIn("EFFECT_EVENT_COUNT(16) * EFFECT_EVENT_MAX_SUBSCRIBERS(32) * 4 = 2048", ram)
        self.assertIn("gEffectAtkBattleOnly, 0xA", ram)


class TestScreenshotLayoutAndTally(unittest.TestCase):
    def test_paladin_layout_is_declared_titled_and_the_last_entry(self):
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_PaladinOfWhiteDragon;", _read(LAYOUTS_H))
        self.assertIn('static const u8 sShot_Title_PaladinOfWhiteDragon[] APPEND_RODATA = "Paladin of White Dragon";',
                      _read(MECH_SCRIPTS))
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(len(names), 70)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7a appends White-Horned Dragon (--layout 32); S7b appends Wild Nature's Release (--layout 33)
        self.assertEqual(names[30], "sScreenshotLayout_PaladinOfWhiteDragon")  # --layout 31

    def test_paladin_layout_has_a_face_up_attacker_and_a_face_down_defense_target(self):
        text = _squash(_read(LAYOUTS_C))
        body = text[text.index("const struct TimedDuelLayout sScreenshotLayout_PaladinOfWhiteDragon"):]
        body = body[:body.index("};")]
        self.assertIn("{ TD_SET_DEF(BABY_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("{ TD_ATK(PALADIN_OF_WHITE_DRAGON), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("8000, 8000, FIELD_NONE, 0, 2, CARD_NONE,", body)  # turnNumber 2

    def test_tally_total_matches_its_rows_and_no_row_names_a_removed_file(self):
        text = _read(TALLY_MD)
        rows = sum(1 for line in text.split("\n") if line.startswith("| `"))
        self.assertIn(f"- `{rows}` effects", text)
        for rel in REMOVED_FILES:
            self.assertNotIn(rel, text)



class TestOpValuesAreStable(unittest.TestCase):
    """Regression (S6b, Mirror Wall stopped halving the attacker): EFFECT_SCRIPT_SK_COIN was first inserted before
    EFFECT_SCRIPT_SK_ATK_SCALE, which moved the ATK_SCALE value. The build has no header dependencies (the Makefile
    rebuilds a .c only when the .c changes), so any object not recompiled kept the old numbering and read the generated
    Mirror Wall step as another op. Existing op values must never move: new ops are appended, and a full rebuild is
    needed after a header change."""

    def _ops(self):
        text = _read(ROOT / "include" / "effect_scripts.h")
        body = text[text.index("enum EffectScriptStepOp {"):]
        body = body[:body.index("};")]
        return re.findall(r"\b(EFFECT_SCRIPT_[A-Z0-9_]+)\b", body)

    def test_atk_scale_keeps_the_value_it_had_before_s6b(self):
        ops = self._ops()
        self.assertEqual(ops.index("EFFECT_SCRIPT_SK_ATK_SCALE"), 55)  # 55 at HEAD (315a926) and before S6b
        self.assertEqual(ops[-9:-7], ["EFFECT_SCRIPT_SK_RETURN_TO_DECK", "EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT"])  # S7b appends SK_RETURN_TO_DECK after SK_COIN; the per-count LP op follows it. B1 appends SK_FUSION_SUMMON; B2 appends SK_EQUIP
        self.assertEqual(ops[-7], "EFFECT_SCRIPT_SK_FUSION_SUMMON")  # B1 appends SK_FUSION_SUMMON (B2 appends SK_EQUIP after it)
        self.assertEqual(ops[-6], "EFFECT_SCRIPT_SK_EQUIP")
        self.assertEqual(ops[-5], "EFFECT_SCRIPT_SK_SKIP_DRAW_PHASE")  # SDP1 appends SK_SKIP_DRAW_PHASE; the control ops follow it
        self.assertEqual(ops[-4:-2], ["EFFECT_SCRIPT_SK_TAKE_CONTROL", "EFFECT_SCRIPT_SK_SWAP_CONTROL"])  # TAKE and SWAP appended last

    def test_the_generator_maps_names_not_numbers(self):
        self.assertEqual(GEN.OP_ENUM["SK_ATK_SCALE"], "EFFECT_SCRIPT_SK_ATK_SCALE")
        self.assertEqual(GEN.OP_ENUM["SK_COIN"], "EFFECT_SCRIPT_SK_COIN")


class TestMirrorWallPassThrough(unittest.TestCase):
    """Mirror Wall (layout 30, the AI attack): its row is a pass-through window row that halves the attacker. Pins the
    generated row and the attack-flow order that runs it (verified in the emulator: Blue-Eyes 1500, LP 7928 -> 7550)."""

    def test_mirror_wall_row_is_a_pass_through_window_row(self):
        registry = _read(REGISTRY_INC)
        self.assertRegex(registry, r"MIRROR_WALL,\s+EFFECT_KIND_TRAP,\s+EFFECT_TYPE_ACTIVATE,\s+EFFECT_CODE_ACTIVATE,"
                                   r"\s+EFFECT_META_NONE,\s+EFFECT_FLAG_STAYS_ON_FIELD \| EFFECT_FLAG_WINDOW_ATTACK,")
        scripts = _read(SCRIPTS_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_ATK_SCALE, EFFECT_STEP_ATTACKER, EFFECT_ATK_HALF, 1, 0, 0 },", scripts)

    def test_ai_monster_attack_runs_the_pass_through_before_the_declared_emit(self):
        text = _squash(_read(AI_ATTACK_C))
        monster = text[text.index("static void AiAttackMonster"):text.index("LYN_REPLACE_CHECK(sub_800E50C);")]
        self.assertRegex(monster, r"SetAttackAction\(playerCol, opponentCol\); TrapWindow_RunAttackPassThrough\(\); "
                                  r"EffectEvent_EmitAttackDeclared\(defender\);")
        self.assertRegex(monster, r"CheckGraveyardAndLoserFlags\(\); EffectEvent_AttackResolved\(defender\);")

    def test_the_human_monster_attack_has_the_same_order(self):
        text = _squash(_read(HUMAN_HOOKS_C))
        self.assertRegex(text, r"SetAttackAction\(gDuelCursor\.destX, gDuelCursor\.currentX\); "
                               r"TrapWindow_RunAttackPassThrough\(\); EffectEvent_EmitAttackDeclared\(gFixedZones")


if __name__ == "__main__":
    unittest.main()
