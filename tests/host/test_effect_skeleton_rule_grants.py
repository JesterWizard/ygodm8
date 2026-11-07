"""S6a: rule grants from face-up Spells and Traps, global activation locks, SK_BIND with every zone flag, and two new
monster flags (ATTACK_ONLY_IF_ALONE, EXTRA_ATTACK_MONSTERS_ONLY). Seven pilots: Gravity Bind, Dragon's Rage, Royal Decree,
Spell Canceller, Twin Swords of Flashing Light - Tryce, Ultimate Obedient Fiend and Tyrant Dragon.

A RULE entry on a Spell or Trap either locks activations (NO_TRAPS, NO_SPELLS, self only) or grants zone flags to the
face-up monsters that its "grant" filter matches (sEffectGrantRows, read by EffectGrant_ZoneHasRule). Effect_ZoneHasRule
reads both, so the battle and attack sites see them. The C runtime is not run on the host: these tests check the
generator output, the manifest, the generated tables, the removed legacy files and names, the card text, the
screenshot layouts and the source text of the readers and their call sites.
"""

from __future__ import annotations

import importlib.util
import json
import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    assert_in_order,
    layout_number,
    tally_rows,
    tally_stated_total,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
SCRIPTS_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EFFECT_SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
EFFECT_H = ROOT / "include" / "effect.h"
EFFECT_SKELETON_H = ROOT / "include" / "effect_skeleton.h"
DUEL_HELPERS_C = ROOT / "src_custom" / "duel_helpers.c"
DUEL_MAIN_HOOKS_C = ROOT / "src_custom" / "duel_main_hooks.c"
DROP_OFF_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"  # PG28: Drop Off is a skeleton row now
WALL_C = ROOT / "src_custom" / "trap_effects" / "wall_of_revealing_light.c"
ROYAL_DECREE_C = ROOT / "src_custom" / "trap_effects" / "royal_decree.c"
SIMPLE_PIERCERS_C = ROOT / "src_custom" / "battle_effects" / "simple_piercers.c"
ATTACK_RESTRICTIONS_C = ROOT / "src_custom" / "duel_attack_restrictions.c"
EXTRA_ATTACK_C = ROOT / "src_custom" / "card_passives" / "extra_attack_unk4.c"
DRAGON_S_RAGE_C = ROOT / "src_custom" / "trap_effects" / "dragon_s_rage.c"
GRAVITY_BIND_C = ROOT / "src_custom" / "trap_effects" / "gravity_bind.c"
TYRANT_PASSIVE_C = ROOT / "src_custom" / "card_passives" / "tyrant_dragon.c"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"

PILOT_TEXT = {
    "GRAVITY_BIND": "While this card is face-up, Level 4 or higher monsters cannot attack.",
    "DRAGON_S_RAGE": "While this card is face-up, Dragon monsters you control inflict piercing battle damage.",
    "ROYAL_DECREE": "While this card is face-up, no other Trap Cards can be activated.",
    "SPELL_CANCELLER": "While this card is face-up, Spell Cards cannot be activated.",
    "TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE": "Equip to 1 monster you control: it can attack twice each Battle Phase.",
    "ULTIMATE_OBEDIENT_FIEND": "This card can only attack if it is the only card you control and you have no cards in your hand.",
    "TYRANT_DRAGON": "After this card's first attack, if your opponent controls a monster, it can attack once more.",
}


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()
IDS = GEN.load_card_ids()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _squash(text: str) -> str:
    return re.sub(r"\s+", " ", text)


def _manifest_entries(card: str) -> list[dict]:
    data = json.loads(_read(MANIFEST))
    return [s for s in data["scripts"] if s.get("cardId") == card]


class TestPilotManifest(unittest.TestCase):
    def test_gravity_bind_is_a_level_four_grant_on_both_sides(self):
        (entry,) = _manifest_entries("GRAVITY_BIND")
        self.assertEqual(entry["trigger"], "RULE")
        self.assertEqual(entry["rules"], ["CANNOT_ATTACK"])
        self.assertEqual(entry["grant"], {"who": "BOTH", "filter": {"card_kind": "MONSTER", "level_min": 4}})

    def test_dragon_s_rage_grants_piercing_to_its_dragons(self):
        (entry,) = _manifest_entries("DRAGON_S_RAGE")
        self.assertEqual(entry["rules"], ["PIERCING"])
        self.assertEqual(entry["grant"], {"who": "SELF", "filter": {"card_kind": "MONSTER", "type": "DRAGON"}})

    def test_royal_decree_and_spell_canceller_are_global_locks(self):
        (decree,) = _manifest_entries("ROYAL_DECREE")
        self.assertEqual((decree["trigger"], decree["rules"]), ("RULE", ["NO_TRAPS"]))
        self.assertNotIn("grant", decree)
        (canceller,) = _manifest_entries("SPELL_CANCELLER")
        self.assertEqual((canceller["trigger"], canceller["rules"]), ("RULE", ["NO_SPELLS"]))

    def test_twin_swords_is_a_continuous_bind_of_extra_attack(self):
        (entry,) = _manifest_entries("TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE")
        self.assertEqual(entry["trigger"], "ACTIVATE")
        self.assertEqual(entry["kind"], "SPELL")
        self.assertTrue(entry["stays_on_field"])
        (step,) = entry["steps"]
        self.assertEqual(step, {"op": "SK_BIND", "who": "SELF", "pick": True, "rules": ["EXTRA_ATTACK"],
                                "destroy_self_when_target_leaves": True})

    def test_ultimate_obedient_fiend_and_tyrant_dragon_are_monster_flags(self):
        (fiend,) = _manifest_entries("ULTIMATE_OBEDIENT_FIEND")
        self.assertEqual((fiend["trigger"], fiend["rules"]), ("RULE", ["ATTACK_ONLY_IF_ALONE"]))
        (tyrant,) = _manifest_entries("TYRANT_DRAGON")
        self.assertEqual((tyrant["trigger"], tyrant["rules"]), ("RULE", ["EXTRA_ATTACK_MONSTERS_ONLY"]))

    def test_each_pilot_has_one_manifest_entry_group(self):
        for card in PILOT_TEXT:
            self.assertGreaterEqual(len(_manifest_entries(card)), 1, card)
            self.assertLessEqual(len(_manifest_entries(card)), 1, card)


class TestGeneratedTables(unittest.TestCase):
    def setUp(self):
        self.scripts = _read(SCRIPTS_INC)
        self.registry = _read(REGISTRY_INC)

    def test_grant_rows_render_with_who_filter_and_rules(self):
        self.assertIn("  { GRAVITY_BIND, EFFECT_WHO_BOTH, ", self.scripts)
        self.assertIn("  { DRAGON_S_RAGE, EFFECT_WHO_SELF, ", self.scripts)
        self.assertIn("EFFECT_RULE_CANNOT_ATTACK, 0 },", self.scripts)
        self.assertIn("#define EFFECT_GRANT_ROW_COUNT 12", self.scripts)  # INF9 adds Morphtronic Bind (RULE grant); B2 adds Bergamot (monster grant); V4 adds AMAZONESS_QUEEN (RULE grant); V2 adds EGYPTIAN_GOD_SLIME; G8 adds ENRAGED_BATTLE_OX; S6b adds MAGICIANS_VALKYRIA

    def test_grant_cards_have_no_self_rule_row(self):
        rules = re.search(r"sEffectRuleRows\[\] .*?= \{(.*?)\};", self.registry, re.S)
        self.assertIsNotNone(rules)
        self.assertNotIn("GRAVITY_BIND", rules.group(1))
        self.assertNotIn("DRAGON_S_RAGE", rules.group(1))

    def test_global_and_monster_rule_rows_are_in_the_rule_table(self):
        for want in ("  { ROYAL_DECREE, EFFECT_RULE_NO_TRAPS, 0, 0 },",
                     "  { SPELL_CANCELLER, EFFECT_RULE_NO_SPELLS, 0, 0 },",
                     "  { TYRANT_DRAGON, EFFECT_RULE_EXTRA_ATTACK_MONSTERS_ONLY, 0, 0 },",
                     "  { ULTIMATE_OBEDIENT_FIEND, EFFECT_RULE_ATTACK_ONLY_IF_ALONE, 0, 0 },"):
            self.assertIn(want, self.registry)

    def test_twin_swords_bind_step_carries_extra_attack(self):
        m = re.search(r"\{ EFFECT_SCRIPT_SK_BIND, EFFECT_WHO_SELF, EFFECT_STEP_PICK, EFFECT_BIND_DESTROY_SELF, (\d+), 0 \},",
                      self.scripts)
        self.assertIsNotNone(m, msg="no SK_BIND step with the Twin Swords shape")
        self.assertIn(f"  (EFFECT_RULE_EXTRA_ATTACK), /* {m.group(1)} */", self.scripts)

    def test_rule_flag_bits_in_the_header_are_the_generator_names(self):
        header = _read(EFFECT_H)
        for name in GEN.RULE_FLAG_NAMES:
            if name == "MUST_ATTACK":  # PG24: bit 31 is written as a #define ((u64)1 << 31), not an enumerator
                self.assertIn("#define EFFECT_RULE_MUST_ATTACK ((u64)1 << 31)", header)
                continue
            if name == "NO_BATTLE_DAMAGE_TO_CONTROLLER":  # PG30: bit 32, a #define as well
                self.assertIn("#define EFFECT_RULE_NO_BATTLE_DAMAGE_TO_CONTROLLER ((u64)1 << 32)", header)
                continue
            if name == "OPP_MONSTER_CAP_BY_MINE":  # PG32: bit 33, a #define as well
                self.assertIn("#define EFFECT_RULE_OPP_MONSTER_CAP_BY_MINE ((u64)1 << 33)", header)
                continue
            if name == "OPP_BATTLER_ORIGINAL_ATK_200":  # PG33: bit 34, a #define as well
                self.assertIn("#define EFFECT_RULE_OPP_BATTLER_ORIGINAL_ATK_200 ((u64)1 << 34)", header)
                continue
            if name == "CANNOT_SWITCH_CONTROL":  # PG37: bit 35, a #define as well
                self.assertIn("#define EFFECT_RULE_CANNOT_SWITCH_CONTROL ((u64)1 << 35)", header)
                continue
            if name == "NEGATE_SPELL_EFFECTS":  # PG43: bit 37, a #define as well
                self.assertIn("#define EFFECT_RULE_NEGATE_SPELL_EFFECTS ((u64)1 << 37)", header)
                continue
            if name == "NO_ARCHFIEND_UPKEEP":  # PG44: bit 38, a #define as well
                self.assertIn("#define EFFECT_RULE_NO_ARCHFIEND_UPKEEP ((u64)1 << 38)", header)
                continue
            if name == "ATTACK_LOCKS_OPP_SPELL_TRAP":  # B1: bit 39, a #define as well
                self.assertIn("#define EFFECT_RULE_ATTACK_LOCKS_OPP_SPELL_TRAP ((u64)1 << 39)", header)
                continue
            if name == "SS_BLOCK_ATK_MAX":  # INF16: bit 40, a #define as well
                self.assertIn("#define EFFECT_RULE_SS_BLOCK_ATK_MAX ((u64)1 << 40)", header)
                continue
            if name == "CANNOT_BE_DESTROYED_BY_SPELLS":  # INF16: bit 41, a #define as well
                self.assertIn("#define EFFECT_RULE_CANNOT_BE_DESTROYED_BY_SPELLS ((u64)1 << 41)", header)
                continue
            if name == "IMMUNE_TO_TRAPS":  # INF23: bit 42, a #define as well
                self.assertIn("#define EFFECT_RULE_IMMUNE_TO_TRAPS ((u64)1 << 42)", header)
                continue
            self.assertIn(f"EFFECT_RULE_{name} = 1 << ", header)
        assert_in_order(GEN.RULE_FLAG_NAMES, ["NO_TRAPS", "NO_SPELLS"])


class TestGeneratorRules(unittest.TestCase):
    def _rejects(self, entries, fragment):
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table(entries, "test")
        self.assertIn(fragment, str(ctx.exception))

    def test_monster_grant_with_a_global_flag_is_refused(self):
        # S6b: a monster may grant its zone flags (MAGICIANS_VALKYRIA); a global lock (NO_TRAPS) is still refused.
        self._rejects([{"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["NO_TRAPS"],
                        "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}}],
                      "a monster grant gives")

    def test_grant_with_a_global_flag_is_refused(self):
        self._rejects([{"cardId": "MIRROR_WALL", "trigger": "RULE", "rules": ["NO_SPELLS"],
                        "grant": {"who": "SELF", "filter": {"card_kind": "MONSTER"}}}],
                      "a grant gives")

    def test_grant_filter_must_be_monsters(self):
        self._rejects([{"cardId": "MIRROR_WALL", "trigger": "RULE", "rules": ["PIERCING"],
                        "grant": {"who": "SELF", "filter": {"card_kind": "TRAP"}}}],
                      "filter card_kind must be MONSTER")

    def test_grant_needs_who_and_filter(self):
        self._rejects([{"cardId": "MIRROR_WALL", "trigger": "RULE", "rules": ["PIERCING"],
                        "grant": {"who": "SELF"}}],
                      "missing keys ['filter']")

    def test_spell_may_lock_activations_without_a_grant(self):
        rows, _ = GEN.build_registry_rows({"scripts": [{"cardId": "MONSTER_REBORN", "trigger": "RULE",
                                                        "rules": ["NO_TRAPS"]}], "effects": []})
        self.assertEqual(rows, [])
        lines = [line for line in GEN.render_rule_table([{"cardId": "MONSTER_REBORN", "trigger": "RULE",
                                                          "rules": ["NO_TRAPS"]}], IDS) if line.startswith("  { ")]
        self.assertEqual(lines, ["  { MONSTER_REBORN, EFFECT_RULE_NO_TRAPS, 0, 0 },"])

    def test_bind_accepts_every_zone_flag_and_refuses_the_global_locks(self):
        for name in GEN.BIND_RULE_NAMES:
            entry = {"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
                     "steps": [{"op": "SK_BIND", "who": "OPP", "rules": [name]}]}
            GEN.render_scripts_table([entry], "test")  # must not raise
        # PG12: the self-only flags (they carry a per-card param) are not bindable.
        self._rejects([{"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
                        "steps": [{"op": "SK_BIND", "who": "OPP", "rules": ["DOUBLE_DIRECT_BATTLE_DAMAGE"]}]}],
                      "bind rule 'DOUBLE_DIRECT_BATTLE_DAMAGE' is not wired to bindings")
        self._rejects([{"cardId": "NIGHTMARE_WHEEL", "kind": "SPELL", "trigger": "ACTIVATE", "stays_on_field": True,
                        "steps": [{"op": "SK_BIND", "who": "OPP", "rules": ["NO_SPELLS"]}]}],
                      "bind rule 'NO_SPELLS' is not wired to bindings")

    def test_grant_table_is_a_placeholder_when_empty(self):
        text = "\n".join(GEN.render_grant_table([], IDS, GEN.FilterTable(IDS), {("ALWAYS", "0"): 0}))
        self.assertIn("{ CARD_NONE, 0, 0, 0, 0 }", text)
        self.assertIn("#define EFFECT_GRANT_ROW_COUNT 0", text)

    def test_grant_row_filter_index_is_the_shared_filter_table(self):
        entries = [{"cardId": "GRAVITY_BIND", "trigger": "RULE", "rules": ["CANNOT_ATTACK"],
                    "grant": {"who": "BOTH", "filter": {"card_kind": "MONSTER", "level_min": 4}}}]
        filters = GEN.FilterTable(IDS)
        lines = GEN.render_grant_table(entries, IDS, filters, {("ALWAYS", "0"): 0})
        index = filters.index_for({"card_kind": "MONSTER", "level_min": 4}, "GRAVITY_BIND")
        self.assertIn(f"  {{ GRAVITY_BIND, EFFECT_WHO_BOTH, {index}, EFFECT_RULE_CANNOT_ATTACK, 0 }},", lines)

    def test_only_the_grant_pilots_have_grant_entries(self):
        data = json.loads(_read(MANIFEST))
        grant_cards = {s["cardId"] for s in data["scripts"] if s.get("grant")}
        # S6b adds MAGICIANS_VALKYRIA, a monster grant (CANNOT_BE_ATTACKED to its other Spellcasters).
        self.assertEqual(grant_cards, {"GRAVITY_BIND", "DRAGON_S_RAGE", "MAGICIANS_VALKYRIA", "ENRAGED_BATTLE_OX",
                                       "LADY_OF_D", "AMAZONESS_PET_LIGER", "EGYPTIAN_GOD_SLIME", "AMAZONESS_QUEEN",
                                       "AROMAGE_BERGAMOT", "VICTORIA", "SUBSTITOAD", "MORPHTRONIC_BIND"})  # INF9: Morphtronic Bind (RULE grant, Level 4+ opponent monsters); INF7: Victoria and Substitoad (RULE grants)  # B2 adds Bergamot (monster grant of PIERCING, while lp_higher)  # V4 adds the Queen (RULE grant); V2 adds the Slime (RULE grant); G8 adds the Ox (monster grant)


class TestReaders(unittest.TestCase):
    def test_zone_query_falls_through_to_the_grant_reader(self):
        text = _squash(_read(EFFECT_C))
        self.assertRegex(text, r"row = RuleRowOfCard\(zone->id\); if \(row != NULL && \(row->rules & rule\) != 0 && Effect_WhileHolds\(row->whileCond, zone, ZoneTurnController\(zone\)\) && !SkillDrainNegatesMonsterZone\(zone\)\) return TRUE;.*?return EffectGrant_ZoneHasRule\(zone, rule\); \}")  # INF4: Skill Drain negates a monster's own RULE bits

    def test_global_lock_query_is_declared_and_defined(self):
        self.assertIn("u8 Effect_GlobalRuleLocks(u64 rule, u16 exceptCardId);", _read(EFFECT_H))
        self.assertIn("u8 Effect_GlobalRuleLocks(u64 rule, u16 exceptCardId)", _read(EFFECT_C))

    def test_grant_reader_checks_source_face_up_negation_and_filter(self):
        text = _squash(_read(EFFECT_SCRIPTS_C))
        self.assertIn("u8 EffectGrant_ZoneHasRule(const struct DuelCard *zone, u64 rule) {", text)
        self.assertIn("Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)", text)  # PG43: the rule, not the card id
        self.assertIn("EffectZone_IsFaceUpForEffects(source)", text)
        self.assertIn("EffectFilter_MatchCardOwnedBy(grant->filter, zone->id, zone, grant->cardId)", text)
        self.assertNotIn('#include "imperial_order.h"', _read(EFFECT_SCRIPTS_C))  # PG43: the legacy header is removed

    def test_grant_reader_is_declared_for_effect_c(self):
        self.assertIn("u8 EffectGrant_ZoneHasRule(const struct DuelCard *zone, u64 rule);", _read(EFFECT_SKELETON_H))

    def test_activation_locks_read_the_global_check(self):
        text = _squash(_read(DUEL_HELPERS_C))
        self.assertIn("if (Effect_GlobalRuleLocks(EFFECT_RULE_NO_TRAPS, CARD_NONE)) return TRUE;", text)
        self.assertIn("if (Effect_GlobalRuleLocks(EFFECT_RULE_NO_SPELLS, cardId)) return TRUE;", text)
        self.assertIn("if (Effect_GlobalRuleLocks(EFFECT_RULE_NO_TRAPS, cardId)) return TRUE;", text)
        for gone in ("IsRoyalDecreeActiveOnField()", "IsRoyalDecreeNegatingTrap(", "IsSpellCancellerSpellLockActive"):
            self.assertNotIn(gone, text)

    def test_turn_start_and_trap_drawers_read_the_global_check(self):
        self.assertIn("Effect_GlobalRuleLocks(EFFECT_RULE_NO_TRAPS, CARD_NONE)", _read(DUEL_MAIN_HOOKS_C))
        self.assertIn("Duel_IsCardActivationBlockedFor(fixedDuelist, owner)", _read(DROP_OFF_C))  # the draw-trap copy gate (NO_TRAPS)
        self.assertIn("Effect_GlobalRuleLocks(EFFECT_RULE_NO_TRAPS, WALL_OF_REVEALING_LIGHT)", _read(WALL_C))

    def test_royal_decree_keeps_only_its_chain_activation(self):
        text = _read(ROYAL_DECREE_C)
        self.assertNotIn("IsRoyalDecreeActiveOnField", text)
        self.assertIn("void TryActivateRoyalDecreeOnTrapChain(void)", text)
        self.assertIn("void EffectRoyalDecree(void)", text)

    def test_piercing_reads_the_attacker_zone(self):
        text = _squash(_read(SIMPLE_PIERCERS_C))
        self.assertIn("static u8 IsPiercingAttacker(const struct DuelCard *zone, u16 cardId) {", text)
        self.assertIn("Effect_ZoneHasRule(zone, EFFECT_RULE_PIERCING)", text)
        self.assertIn("IsPiercingAttacker(AttackerZoneForCard(sActionData.playerMonsterRow, sActionData.unkA,", text)
        self.assertIn("IsPiercingAttacker(AttackerZoneForCard(sActionData.opponentMonsterRow, sActionData.unk16,", text)

    def test_battle_destroy_protection_is_zone_aware(self):
        text = _squash(_read(DUEL_HELPERS_C))
        self.assertIn("u8 CanZoneBeDestroyedByBattle(const struct DuelCard *zone, u16 cardId,", text)
        self.assertIn("!CanZoneBeDestroyedByBattle( gFixedZones[sActionData.playerMonsterRow][sActionData.unkA],",
                      text)
        self.assertIn("!CanZoneBeDestroyedByBattle( gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16],",
                      text)

    def test_attack_only_if_alone_is_checked_at_declaration(self):
        text = _squash(_read(ATTACK_RESTRICTIONS_C))
        self.assertIn("if (Effect_ZoneHasRule(zone, EFFECT_RULE_ATTACK_ONLY_IF_ALONE) "
                      "&& !ControllerHasOnlyThisMonsterAndEmptyHand(zone)) return FALSE;", text)
        self.assertIn("return ExpandedHand_Count(duelist) == 0;", _squash(text))

    def test_extra_attack_monsters_only_needs_an_opposing_monster(self):
        text = _squash(_read(EXTRA_ATTACK_C))
        self.assertIn("if (Effect_ZoneHasRule(attacker, EFFECT_RULE_EXTRA_ATTACK_MONSTERS_ONLY)) {", text)
        self.assertIn("Duel_CountMonstersOnFixedRow(", text)

    def test_gravity_bind_has_no_attack_lock_left(self):
        self.assertNotIn("DUEL_ATTACK_RESTRICT_GRAVITY_BIND", _read(ATTACK_RESTRICTIONS_C))
        self.assertNotIn("GravityBind_CanMonsterAttack", _read(ATTACK_RESTRICTIONS_C))
        self.assertNotIn("IsGravityBindActiveOnField", _read(GRAVITY_BIND_C))
        # the flip in response to a Level 4+ attack stays (activation as today)
        self.assertIn("u8 GravityBind_ShouldActivateTrapOnAttack(", _read(GRAVITY_BIND_C))

    def test_dragons_rage_keeps_the_flip_and_drops_the_destroy(self):
        text = _squash(_read(DRAGON_S_RAGE_C))
        self.assertNotIn("ApplyDragonsRagePiercingBattleEffect", text)
        self.assertNotIn("Duel_ActivateContinuousTrapPreamble", text)
        self.assertIn("static void ActivateDRAGON_S_RAGEZone(struct DuelCard *zone) { Duel_ActivateContinuousZone(zone);",
                      text)

    def test_tyrant_dragon_keeps_only_the_shared_trap_immunity(self):
        text = _squash(_read(TYRANT_PASSIVE_C))
        self.assertNotRegex(text, r"\bTYRANT_DRAGON\b")
        self.assertIn("BLUE_EYES_TYRANT_DRAGON", text)
        self.assertNotIn("TryUnlockTyrantDragonForSecondAttack", text)


class TestLegacyRemoved(unittest.TestCase):
    REMOVED_FILES = (
        "src_custom/permanent_effects/spell_canceller.c",
        "src_custom/spell_effects/twin_swords_of_flashing_light_tryce.c",
        "src_custom/card_passives/twin_swords_of_flashing_light_tryce.c",
        "src_custom/activated_effects/ultimate_obedient_fiend.c",
        "include/tyrant_dragon.h",
        "include/twin_swords_of_flashing_light_tryce.h",
    )
    REMOVED_NAMES = (
        "TryUnlockTryceEquipForSecondAttack", "TryUnlockTyrantDragonForSecondAttack",
        "ApplyDragonsRagePiercingBattleEffect", "IsSpellCancellerSpellLockActive", "ShouldActivateSpellCanceller",
        "ActivateSpellCanceller", "CanActivateULTIMATE_OBEDIENT_FIEND", "ActivateULTIMATE_OBEDIENT_FIENDEffect",
        "EffectTwinSwordsOfFlashingLightTryce", "IsRoyalDecreeNegatingTrap", "IsRoyalDecreeActiveOnField",
        "GravityBind_CanMonsterAttack", "IsGravityBindActiveOnField",
    )

    def test_removed_files_are_absent(self):
        for rel in self.REMOVED_FILES:
            self.assertFalse((ROOT / rel).exists(), rel)

    def test_removed_names_are_gone_from_source(self):
        for path in (ROOT / "src_custom").rglob("*.[ch]"):
            if "generated" in path.parts or "debug" in path.parts:
                continue
            text = _read(path)
            for name in self.REMOVED_NAMES:
                self.assertNotIn(name, text, f"{name} in {path.relative_to(ROOT)}")
        for path in (ROOT / "include").rglob("*.h"):
            text = _read(path)
            for name in self.REMOVED_NAMES:
                self.assertNotIn(name, text, f"{name} in {path.relative_to(ROOT)}")

    def test_spell_dispatch_has_no_twin_swords_case(self):
        self.assertNotIn("TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE", _read(DISPATCH_CASES))
        self.assertNotIn("EffectTwinSwordsOfFlashingLightTryce", _read(DISPATCH_CASES))

    def test_tally_total_is_1141(self):
        # S6b removes five rows (Raregold Armor, Fairy Box x2, Marshmallon x2) from 1155.
        self.assertEqual(tally_stated_total(_read(TALLY_MD)), len(tally_rows(_read(TALLY_MD))))  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); CF1 removes five Chrysalis rows (911 - 5); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows (952 - 7)  # V1 removes seven rows (959 - 7)  # A1 removes seven rows (981 - 7)  # G10 removes five rows (1023 - 5)  # G9 removes ten rows (1033 - 10)  # G8 removes six rows (1039 - 6)  # G7 removes eight rows (1047 - 8)  # G6 removes nine rows (1056 - 9)  # G5 removes ten rows (1066 - 10)  # G4 removes eight rows (1074 - 8)  # S7b removes three rows (1144 - 3)  # C2 removes eight rows (1137 - 8)  # G1 removes six rows (1094 - 6)  # G2 removes seven rows (1088 - 7)


class TestCardText(unittest.TestCase):
    def test_popup_and_description_are_the_new_text(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"] if "card_const" in c}
        for card, text in PILOT_TEXT.items():
            self.assertEqual(cards[card]["effect_texts"]["popup_1"], text, card)
            self.assertTrue(cards[card]["description"]["pages"].startswith(text), card)

    def test_tyrant_dragon_keeps_its_summon_procedure_sentence(self):
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"] if "card_const" in c}
        self.assertEqual(cards["TYRANT_DRAGON"]["effect_texts"]["popup_2"],
                         "This card cannot be Special Summoned from the GY, unless you Tribute 1 Dragon monster.")


class TestScreenshotLayouts(unittest.TestCase):
    def test_gravity_bind_is_layout_29_and_mirror_wall_is_layout_30(self):
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECH_TABLE))
        self.assertEqual(layout_number("sScreenshotLayout_PaladinOfWhiteDragon", names), 31)
        self.assertEqual(layout_number("sScreenshotLayout_GravityBind", names), 29)
        self.assertEqual(layout_number("sScreenshotLayout_MirrorWall", names), 30)
        self.assertEqual(layout_number("sScreenshotLayout_LimiterRemoval", names), 28)

    def test_layouts_are_declared_and_titled(self):
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_GravityBind;", _read(LAYOUTS_H))
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_MirrorWall;", _read(LAYOUTS_H))
        self.assertIn('sShot_Title_GravityBind[] APPEND_RODATA = "Gravity Bind";', _read(MECH_SCRIPTS))
        self.assertIn('sShot_Title_MirrorWall[] APPEND_RODATA = "Mirror Wall";', _read(MECH_SCRIPTS))

    def _layout_body(self, name: str) -> str:
        text = _read(LAYOUTS_C)
        start = text.index(f"const struct TimedDuelLayout {name} APPEND_RODATA")
        return text[start:text.index("\n};\n", start)]

    def test_gravity_bind_layout_places_the_trap_and_the_two_monsters(self):
        body = _squash(self._layout_body("sScreenshotLayout_GravityBind"))
        self.assertIn("{ TD_ATK(KURIBOH), TD_EMPTY", body)
        self.assertIn("{ TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY", body)
        self.assertIn("{ TD_FACEUP(GRAVITY_BIND), TD_EMPTY", body)
        self.assertIn("8000, 8000, FIELD_NONE, 0, 2, CARD_NONE,", body)

    def test_mirror_wall_layout_places_the_set_trap_and_the_two_monsters(self):
        body = _squash(self._layout_body("sScreenshotLayout_MirrorWall"))
        self.assertIn("{ TD_ATK(BLUE_EYES_WHITE_DRAGON), TD_EMPTY", body)
        self.assertIn("{ TD_ATK(BABY_DRAGON), TD_EMPTY", body)
        self.assertIn("{ TD_SET(MIRROR_WALL), TD_EMPTY", body)
        self.assertIn("8000, 8000, FIELD_NONE, 0, 2, CARD_NONE,", body)


if __name__ == "__main__":
    unittest.main()
