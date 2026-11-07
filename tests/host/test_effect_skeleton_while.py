"""B2: the shared "while" conditions of skeleton entries. A scripts entry (RULE, trigger, ACTIVATE, PERMANENT) may carry one
"while" key: field, self_position, opp_only_defense, opp_only_faceup_atk_min, self_hand_and_backrow_empty or opp_turn. The
generator numbers the distinct conditions (sEffectWhileConds in effect_registry.inc, index 0 always true) and writes the index
into each RULE row and each EffectScript row. Effect_WhileHolds evaluates them; Effect_ZoneHasRule, Effect_CardHasRule,
Effect_GlobalRuleLocks and the row pipeline (EffectPassesCondition, RunPerCopyRow) call it. Three pilots: Amphibious Bugroth
MK-3 (field UMI), Black Tyranno (opponent only Defense Position) and Dancing Fairy (self in Defense Position, ON_STANDBY).

The C runtime is not run on the host. These tests check the generator (its table, its rows, its rejections and the
self-check), the generated files, the C sources and headers, the removed legacy wiring, the card texts and the docs.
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
    define_value,
    rule_rows,
)

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EFFECT_H = ROOT / "include" / "effect.h"
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"
SKILL_MD = ROOT / ".agents" / "skills" / "add-card-effect-skeleton" / "SKILL.md"

PILOT_TEXTS = {
    "AMPHIBIOUS_BUGROTH_MK_3": "While Umi is face-up on the field, this card can attack your opponent's Life Points directly.",
    "BLACK_TYRANNO": "If the only cards your opponent controls are Defense Position monsters, this card can attack directly.",
    "DANCING_FAIRY": "As long as this card is face-up in Defense Position on your side: Gain 1000 LP during each of your Standby Phases.",
}
LEGACY_FILES = [
    ROOT / "src_custom" / "card_passives" / "amphibious_bugroth_mk_3.c",
    ROOT / "src_custom" / "card_passives" / "black_tyranno.c",
    ROOT / "include" / "amphibious_bugroth_mk_3.h",
    ROOT / "include" / "black_tyranno.h",
    ROOT / "src_custom" / "turn_effects" / "dancing_fairy.c",
]
LEGACY_NAMES = ["CanAmphibiousBugrothMk3AttackDirectly", "CanBlackTyrannoAttackDirectly",
                "TryShowBlackTyrannoDirectAttackText", "ShouldActivateDancingFairyTurnEffect",
                "ActivateDancingFairyTurnEffect", "amphibious_bugroth_mk_3.h", "black_tyranno.h"]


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


def _function_body(text: str, signature: str) -> str:
    """The text of the function whose header starts with signature, up to the next line that is just '}'."""
    start = text.index(signature)
    end = text.index("\n}", start)
    return text[start:end]


def _script_row(text: str, card: str) -> list[str]:
    """Lines of the sEffectScripts row for card (from '    CARD,' to its '  },')."""
    lines = text.splitlines()
    head = lines.index("static const struct EffectScript sEffectScripts[] __attribute__((section(\".text\"))) = {")
    start = lines.index(f"    {card},", head)
    end = start
    while lines[end] != "  },":
        end += 1
    return lines[start:end]


class WhileTableTests(unittest.TestCase):
    def setUp(self):
        self.manifest = json.loads(_read(MANIFEST))
        self.scripts = self.manifest["scripts"]
        self.table, self.index = GEN.while_table(self.scripts)

    def test_pilots_are_in_the_manifest_with_their_while(self):
        want = {
            "AMPHIBIOUS_BUGROTH_MK_3": ("RULE", ["DIRECT_ATTACK"], {"field": "UMI"}),
            "BLACK_TYRANNO": ("RULE", ["DIRECT_ATTACK"], {"opp_only_defense": True}),
            "DANCING_FAIRY": ("ON_STANDBY", None, {"self_position": "DEFENSE"}),
        }
        for card, (trigger, rules, while_obj) in want.items():
            entries = [s for s in self.scripts if s["cardId"] == card]
            self.assertEqual(len(entries), 1, card)
            self.assertEqual(entries[0]["trigger"], trigger, card)
            self.assertEqual(entries[0].get("rules"), rules, card)
            self.assertEqual(entries[0]["while"], while_obj, card)

    def test_pilot_steps_and_text(self):
        (dancing,) = [s for s in self.scripts if s["cardId"] == "DANCING_FAIRY"]
        self.assertEqual(dancing["steps"], [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1000}])
        cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}
        for card, text in PILOT_TEXTS.items():
            self.assertEqual(cards[card]["description"]["pages"], text, card)
            self.assertEqual(cards[card]["monsterEffect"], 0, card)

    def test_table_index_zero_is_always_and_each_pilot_condition_has_a_row(self):
        self.assertEqual(self.table[0], GEN.WHILE_ALWAYS)
        self.assertEqual(self.index[GEN.WHILE_ALWAYS], 0)
        self.assertEqual(self.index[("FIELD", "FIELD_UMI")], self.table.index(("FIELD", "FIELD_UMI")))
        self.assertIn(("OPP_ONLY_DEFENSE", "0"), self.index)
        self.assertIn(("SELF_POSITION", "EFFECT_POS_DEFENSE"), self.index)
        self.assertEqual(len(self.table), len(self.index))

    def test_generated_registry_has_the_table_and_the_pilot_rows(self):
        text = _read(REGISTRY_INC)
        self.assertIn("static const struct EffectWhileCond sEffectWhileConds[]", text)
        self.assertIn("  { EFFECT_WHILE_ALWAYS, 0, 0 },", text)
        self.assertIn(f"  {{ EFFECT_WHILE_FIELD, 0, FIELD_UMI }},", text)
        self.assertIn("  { EFFECT_WHILE_OPP_ONLY_DEFENSE, 0, 0 },", text)
        self.assertIn("  { EFFECT_WHILE_SELF_POSITION, 0, EFFECT_POS_DEFENSE },", text)
        self.assertIn(f"#define EFFECT_WHILE_COND_COUNT {len(self.table)}", text)
        field = self.index[("FIELD", "FIELD_UMI")]
        defense = self.index[("OPP_ONLY_DEFENSE", "0")]
        self.assertIn(f"  {{ AMPHIBIOUS_BUGROTH_MK_3, EFFECT_RULE_DIRECT_ATTACK, {field}, 0 }},", text)
        self.assertIn(f"  {{ BLACK_TYRANNO, EFFECT_RULE_DIRECT_ATTACK, {defense}, 0 }},", text)
        self.assertEqual(define_value(text, "EFFECT_RULE_ROW_COUNT"), len(rule_rows(text)))

    def test_generated_script_row_carries_the_dancing_fairy_index(self):
        text = _read(TABLE_INC)
        block = _script_row(text, "DANCING_FAIRY")
        self.assertEqual(block[-2], f"    {self.index[('SELF_POSITION', 'EFFECT_POS_DEFENSE')]},")
        self.assertEqual(block[-3], "    0,", "eventFilter stays before whileCond")
        self.assertEqual(block[-1], "    0,", "summonMode (SMT1) is the last field: 0 for a row with no summon_mode")

    def test_entries_without_while_keep_index_zero(self):
        text = _read(TABLE_INC)
        plain = [s for s in self.scripts if s.get("trigger") not in (None, "RULE") and "while" not in s]
        self.assertTrue(plain)
        name = plain[0]["cardId"]
        self.assertEqual(_script_row(text, name)[-1], "    0,", name)

    def test_generated_files_match_the_generator(self):
        scripts_text = GEN.render_scripts_table(self.scripts, "tools/effect_scripts_manifest.json")
        self.assertEqual(_read(TABLE_INC), scripts_text)
        self.assertEqual(_read(REGISTRY_INC), GEN.render_registry(MANIFEST))


class WhileGeneratorChecksTests(unittest.TestCase):
    def test_skeleton_sample_runs_the_while_checks(self):
        result = subprocess.run([sys.executable, str(GENERATOR), "--check-skeleton-sample"],
                                capture_output=True, text=True, cwd=ROOT)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("while conditions ok (23 entries, 17 rejections)", result.stdout)  # INF9: + field_not (Captain Gold) and self_controls_no_monster (Adusted Gold) samples; 21 before INF9. GB2: + Alexander (self_special_summoned) and Torax (self_summoned_by_gb_and_battled) samples; 15 before GB2. GB1: + the two Gladiator Beast rows (13 before GB1); PG37: + the Armed Dragon LV5 battle-kill row (12 before PG37)

    def test_every_while_kind_has_a_sample(self):
        kinds = {kind for kind, _ in GEN.while_table(GEN.WHILE_SAMPLES)[0]}
        self.assertEqual(kinds, set(GEN.WHILE_KIND_NAMES))

    def test_rejections_raise_with_their_fragment(self):
        for label, entries, fragment in GEN.WHILE_REJECTS:
            with self.subTest(label=label):
                with self.assertRaises(SystemExit) as caught:
                    GEN.render_scripts_table(entries, label)
                    GEN.build_registry_rows({"scripts": entries, "effects": []})
                self.assertIn(fragment, str(caught.exception))

    def test_unknown_key_two_keys_bad_field_bad_position_and_atk_are_refused(self):
        card = {"cardId": "SUMMONED_SKULL", "trigger": "RULE", "rules": ["PIERCING"]}
        cases = {
            "unknown key": {"turn": True},
            "two keys": {"field": "UMI", "opp_turn": True},
            "bad field": {"field": "MOON"},
            "bad position": {"self_position": "SIDEWAYS"},
            "ATK out of range": {"opp_only_faceup_atk_min": 10001},
        }
        for label, while_obj in cases.items():
            with self.subTest(label=label):
                with self.assertRaises(SystemExit):
                    GEN.build_registry_rows({"scripts": [{**card, "while": while_obj}], "effects": []})

    def test_field_names_come_from_the_vanilla_field_enum(self):
        names = GEN._field_names()
        self.assertIn("UMI", names)
        self.assertNotIn("NUM_VANILLA_FIELDS", names)
        self.assertNotIn("NONE", names)

    def test_the_field_enum_has_umi_in_the_header(self):
        self.assertIn("FIELD_UMI,", _read(ROOT / "include" / "constants" / "duel_fields.h"))


class WhileEngineTests(unittest.TestCase):
    def test_effect_header_declares_the_kinds_the_row_and_the_function(self):
        text = _squash(_read(EFFECT_H))
        for kind in ("EFFECT_WHILE_ALWAYS = 0,", "EFFECT_WHILE_FIELD,", "EFFECT_WHILE_SELF_POSITION,",
                     "EFFECT_WHILE_OPP_ONLY_DEFENSE,", "EFFECT_WHILE_OPP_ONLY_FACEUP_ATK_MIN,",
                     "EFFECT_WHILE_SELF_HAND_AND_BACKROW_EMPTY,", "EFFECT_WHILE_OPP_TURN,"):
            self.assertIn(kind, text)
        self.assertRegex(text, r"struct EffectWhileCond \{.*?u8 kind;.*?u8 pad;.*?u16 param;.*?\};")
        self.assertRegex(text, r"struct EffectRuleRow \{\s*u16 cardId;\s*u64 rules;\s*u8 whileCond;\s*u16 param;[^}]*\};")
        self.assertIn("u8 Effect_WhileHolds(u8 condIndex, const struct DuelCard *ownerZone, u8 ownerController);", text)

    def test_script_struct_appends_whilecond_after_eventfilter(self):
        text = _squash(_read(SCRIPTS_H))
        self.assertRegex(text, r"u16 eventFilter; .*?u8 whileCond; .*?u8 summonMode; \};")

    def test_effect_zone_has_rule_calls_effect_while_holds(self):
        body = _function_body(_read(EFFECT_C), "u8 Effect_ZoneHasRule(")
        self.assertIn("Effect_WhileHolds(row->whileCond, zone, ZoneTurnController(zone))", body)
        self.assertLess(body.index("EffectZone_IsFaceUpForEffects"), body.index("Effect_WhileHolds("))
        self.assertLess(body.index("Effect_WhileHolds("), body.index("EffectGrant_ZoneHasRule"))

    def test_card_has_rule_and_global_locks_check_the_while(self):
        text = _read(EFFECT_C)
        self.assertIn("Effect_WhileHolds(row->whileCond, zone, ZoneTurnController(zone))",
                      _function_body(text, "u8 Effect_CardHasRule("))
        self.assertIn("Effect_WhileHolds(row->whileCond, zone, ZoneTurnController(zone))",
                      _function_body(text, "u8 Effect_GlobalRuleLocks("))

    def test_condition_pipeline_checks_the_row_while(self):
        text = _read(EFFECT_C)
        passes = _function_body(text, "static u8 EffectPassesCondition(")
        self.assertIn("EffectPassesWhile(e, ctx)", passes)
        self.assertLess(passes.index("e->condition(ctx)"), passes.index("EffectPassesWhile(e, ctx)"))
        per_copy = _function_body(text, "static void RunPerCopyRow(")
        self.assertIn("EffectPassesWhile(e, &ctx)", per_copy)
        self.assertLess(per_copy.index("e->condition(&ctx)"), per_copy.index("EffectPassesWhile(e, &ctx)"))
        helper = _function_body(text, "static u8 EffectPassesWhile(")
        self.assertIn("ResolveController(ctx, &zone)", helper)
        self.assertIn("Effect_WhileHolds(script->whileCond, zone, controller)", helper)

    def test_while_helper_names_each_kind(self):
        text = _read(EFFECT_C)
        body = _function_body(text, "u8 Effect_WhileHolds(")
        for kind in ("EFFECT_WHILE_FIELD", "EFFECT_WHILE_OPP_TURN", "EFFECT_WHILE_SELF_POSITION",
                     "EFFECT_WHILE_OPP_ONLY_DEFENSE", "EFFECT_WHILE_OPP_ONLY_FACEUP_ATK_MIN",
                     "EFFECT_WHILE_SELF_HAND_AND_BACKROW_EMPTY"):
            self.assertIn(kind, body)
        self.assertIn("gDuel.field == cond->param", body)
        self.assertIn("ownerController != ACTIVE_DUELIST", body)
        self.assertIn("isDefending", _read(EFFECT_C))
        atk = _read(EFFECT_C)
        self.assertIn("Duel_GetZoneFinalAtk(zone) < minAtk", atk)
        self.assertIn("Duel_CountCardsInHand(gTurnHands[TurnDuelistOfFixed(ownFixed)]) == 0", atk)


class LegacyPilotsRemovedTests(unittest.TestCase):
    def test_legacy_files_are_deleted(self):
        for path in LEGACY_FILES:
            self.assertFalse(path.exists(), path)

    def test_no_legacy_name_is_left_in_the_hooks(self):
        for root in ("src_custom", "include"):
            for path in (ROOT / root).rglob("*"):
                if path.suffix not in (".c", ".h") or "generated" in path.parts:
                    continue
                text = _read(path)
                for name in LEGACY_NAMES:
                    self.assertNotIn(name, text, f"{name} still in {path}")

    def test_tally_has_no_dancing_fairy_row(self):
        tally = _read(TALLY_MD)
        self.assertNotIn("dancing_fairy.c", tally)
        self.assertNotIn("Dancing Fairy", tally)

    def test_tally_total_is_unchanged_because_dancing_fairy_was_not_a_counted_row(self):
        # The total counts the "| `" rows. Dancing Fairy's row was tab-formatted (outside that count), so its removal
        # leaves the counted rows at the same number.
        tally = _read(TALLY_MD)
        total = re.search(r"^- `(\d+)` effects$", tally, re.M)
        self.assertIsNotNone(total)
        self.assertEqual(int(total.group(1)), len(re.findall(r"^\| `", tally, re.M)))


class WhileDocsTests(unittest.TestCase):
    def test_effect_doc_has_the_while_section_and_the_rule_note(self):
        text = _read(EFFECT_DOC)
        self.assertIn("### While conditions", text)
        section = text[text.index("### While conditions"):]
        section = section[:section.index("\n## ") if "\n## " in section else len(section)]
        for key in ("field", "self_position", "opp_only_defense", "opp_only_faceup_atk_min",
                    "self_hand_and_backrow_empty", "opp_turn"):
            self.assertIn(f"`{key}`", section)
        self.assertIn("The while applies to all its flags", _squash(text))

    def test_skill_has_one_while_bullet(self):
        text = _read(SKILL_MD)
        self.assertEqual(text.count('"while"'), 1)
        self.assertIn("documentation/effect-data-system.md#while-conditions", text)


if __name__ == "__main__":
    unittest.main()
