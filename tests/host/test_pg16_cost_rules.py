"""PG16: the attack and hand-play cost RULE flags, and three pre-GX conversions (Toll, Gravekeeper's Servant, Chain Energy).

The flags are EFFECT_RULE_* bits 28..30 (include/effect.h). Their RULE rows (src_custom/generated/effect_registry.inc) carry
the param column (the LP per copy, or the mill count). The cost routines live in src_custom/effect_system/effect_cost_rules.c
and ask the rule readers; the legacy card scans are gone. The Toll, Servant and Chain Energy activation bodies stay (they
place the card). The tests pin structure and wiring, not counts or end positions.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EFFECT_H = ROOT / "include" / "effect.h"
COST_H = ROOT / "include" / "effect_cost_rules.h"
COST_C = ROOT / "src_custom" / "effect_system" / "effect_cost_rules.c"
GLOBAL_RULES = ROOT / "src_custom" / "effect_system" / "effect_global_rules.c"
REGISTRY = ROOT / "src_custom" / "generated" / "effect_registry.inc"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
HOOKS = ROOT / "src_custom" / "code_8043EF4_hooks.c"
SPELL_HOOKS = ROOT / "src_custom" / "spell_effect_hooks.c"
COPY_HOOKS = ROOT / "src_custom" / "code_803F02C_hooks.c"
BACKROW = ROOT / "src_custom" / "duel_activated_backrow.c"
SRC_CUSTOM = ROOT / "src_custom"
INCLUDE = ROOT / "include"

PG16_FLAGS = {
    "ATTACK_COST_LP": 28,
    "ATTACK_COST_MILL_OPP": 29,
    "HAND_PLAY_COST_LP": 30,
}

PG16_ROWS = [
    "  { TOLL, EFFECT_RULE_ATTACK_COST_LP, 0, 500 },",
    "  { GRAVEKEEPERS_SERVANT, EFFECT_RULE_ATTACK_COST_MILL_OPP, 0, 1 },",
    "  { CHAIN_ENERGY, EFFECT_RULE_HAND_PLAY_COST_LP, 0, 500 },",
]

MANIFEST_ROWS = [
    '{"cardId": "TOLL", "trigger": "RULE", "rules": ["ATTACK_COST_LP"], "param": 500}',
    '{"cardId": "GRAVEKEEPERS_SERVANT", "trigger": "RULE", "rules": ["ATTACK_COST_MILL_OPP"], "param": 1}',
    '{"cardId": "CHAIN_ENERGY", "trigger": "RULE", "rules": ["HAND_PLAY_COST_LP"], "param": 500}',
]

LEGACY_SYMBOLS = [
    "TOLL_LP_COST",
    "CHAIN_ENERGY_LP_COST",
    "CountFaceUpTollsOnField",
    "TryPayTollAttackCost",
    "IsTollActiveOnField",
    "IsActivatedTollZone",
    "IsGravekeepersServantActiveAgainstAttacker",
    "IsActivatedGravekeepersServantZone",
    "TryPayGravekeepersServantAttackCost",
    "IsChainEnergyActiveOnField",
    "IsActivatedChainEnergyZone",
    "TryPayChainEnergyCost",
    "ShouldPayChainEnergyForHandToFieldCopy",
]


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


class Pg16FlagTests(unittest.TestCase):
    def test_flags_are_appended_bits(self):
        header = _read(EFFECT_H)
        for name, bit in PG16_FLAGS.items():
            self.assertRegex(header, rf"EFFECT_RULE_{name}\s*=\s*1 << {bit}\b")

    def test_generator_knows_the_flags_and_their_param_kind(self):
        gen = _read(GENERATOR)
        for name in PG16_FLAGS:
            self.assertIn(f'"{name}"', gen)
        self.assertRegex(gen, r'"ATTACK_COST_LP": "int"')
        self.assertRegex(gen, r'"ATTACK_COST_MILL_OPP": "int"')
        self.assertRegex(gen, r'"HAND_PLAY_COST_LP": "int"')

    def test_readers_for_the_param_sum_and_the_mill_max_exist(self):
        header = _read(EFFECT_H)
        self.assertIn("u16 Effect_GlobalRuleParamSum(u32 rule);", header)
        self.assertIn("u16 Effect_GlobalRuleMaxParamAgainst(u32 rule, u8 victimFixedDuelist);", header)
        source = _read(GLOBAL_RULES)
        self.assertIn("u16 Effect_GlobalRuleParamSum(u32 rule)", source)
        self.assertIn("u16 Effect_GlobalRuleMaxParamAgainst(u32 rule, u8 victimFixedDuelist)", source)


class Pg16RowTests(unittest.TestCase):
    def test_registry_rows_are_verbatim(self):
        registry = _read(REGISTRY)
        for row in PG16_ROWS:
            self.assertIn(row, registry)

    def test_manifest_rows_are_verbatim(self):
        manifest = _read(MANIFEST)
        for row in MANIFEST_ROWS:
            self.assertIn(row, manifest)

    def test_each_card_has_exactly_one_rule_entry(self):
        manifest = _read(MANIFEST)
        for card in ("TOLL", "GRAVEKEEPERS_SERVANT", "CHAIN_ENERGY"):
            hits = re.findall(rf'"cardId": "{card}", "trigger": "RULE"', manifest)
            self.assertEqual(len(hits), 1, card)


class Pg16CostRoutineTests(unittest.TestCase):
    def test_cost_routines_read_the_rules(self):
        source = _read(COST_C)
        self.assertIn("Effect_GlobalRuleParamSum(EFFECT_RULE_ATTACK_COST_LP)", source)
        self.assertIn("Effect_GlobalRuleAgainstDuelist(EFFECT_RULE_ATTACK_COST_MILL_OPP", source)
        self.assertIn("Effect_GlobalRuleMaxParamAgainst(EFFECT_RULE_ATTACK_COST_MILL_OPP", source)
        self.assertIn("Effect_GlobalRuleParamSum(EFFECT_RULE_HAND_PLAY_COST_LP)", source)
        self.assertIn("Effect_GlobalRuleActive(EFFECT_RULE_HAND_PLAY_COST_LP)", source)

    def test_cost_routines_do_not_scan_for_card_ids(self):
        source = _read(COST_C)
        for card in ("TOLL", "CHAIN_ENERGY"):
            self.assertNotIn(f"zone->id == {card}", source)
            self.assertNotIn(f"IsImperialOrderNegatingSpell({card})", source)
        self.assertNotIn("gFixedZones", source)

    def test_header_declares_the_call_surface(self):
        header = _read(COST_H)
        for name in ("TryPayAttackFieldCosts", "AttackFieldCostsRequireCoTHResumeSkip", "TryPayHandPlayLpCost",
                     "ShouldPayHandPlayLpCostForHandToFieldCopy"):
            self.assertIn(name, header)

    def test_call_sites_use_the_neutral_names(self):
        self.assertIn("TryPayHandPlayLpCost()", _read(HOOKS))
        self.assertIn("TryPayHandPlayLpCost()", _read(SPELL_HOOKS))
        self.assertIn("ShouldPayHandPlayLpCostForHandToFieldCopy(dst, src)", _read(COPY_HOOKS))
        self.assertIn("TryPayAttackFieldCosts()", _read(HOOKS))

    def test_backrow_check_keeps_the_face_up_test(self):
        source = _read(BACKROW)
        self.assertIn("zone->id == CHAIN_ENERGY || zone->id == TOLL || zone->id == GRAVEKEEPERS_SERVANT", source)


class Pg16LegacyRemovedTests(unittest.TestCase):
    def test_legacy_symbols_are_gone_from_src_custom_and_include(self):
        for path in list(SRC_CUSTOM.rglob("*.c")) + list(SRC_CUSTOM.rglob("*.h")) + list(INCLUDE.rglob("*.h")):
            if "generated" in path.parts:
                continue
            text = _read(path)
            for sym in LEGACY_SYMBOLS:
                self.assertNotIn(sym, text, f"{path}: {sym}")

    def test_legacy_headers_are_removed(self):
        self.assertFalse((INCLUDE / "toll.h").exists())
        self.assertFalse((INCLUDE / "gravekeepers_servant.h").exists())

    def test_spell_wrappers_remain(self):
        for stem, fn in (("toll", "EffectToll"), ("gravekeepers_servant", "EffectGravekeepersServant"),
                         ("chain_energy", "EffectChainEnergy")):
            text = _read(SRC_CUSTOM / "spell_effects" / f"{stem}.c")
            self.assertIn(f"void {fn}(void)", text)


class Pg16CardTextTests(unittest.TestCase):
    APPROVED = {
        "TOLL": "Each player must pay 500 Life Points to declare an attack.",
        "GRAVEKEEPERS_SERVANT": "Your opponent must send 1 card from the top of their Deck to the Graveyard to declare an attack.",
        "CHAIN_ENERGY": "Each player must pay 500 Life Points per card to Normal Summon, Special Summon, Set or activate cards "
                        "from his/her respective hand.",
    }

    def test_popup_and_description_are_the_approved_text(self):
        import json
        data = json.loads(_read(CARD_MANIFEST))
        by_const = {c.get("card_const"): c for c in data["cards"]}
        for card, text in self.APPROVED.items():
            self.assertEqual(by_const[card]["description"]["pages"], text, card)
            self.assertEqual(by_const[card]["effect_texts"]["popup_1"], text, card)


if __name__ == "__main__":
    unittest.main()
