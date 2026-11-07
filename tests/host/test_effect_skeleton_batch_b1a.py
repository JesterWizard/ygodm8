"""Batch B1a: nine custom cards converted to one skeleton entry each (designer-approved one-effect suggestions).

Blue-Eyes Shining Dragon (PERMANENT stage per Dragon in GY), Spear Dragon, Kaiser Glider (ON_DESTROYED
return), Mefist, Airknight Parshath and Gyaku-Gire Panda (RULE PIERCING), Mataza the Zapper (RULE
EXTRA_ATTACK), Goblin King (PERMANENT stage per Fiend), Granadora (ON_DESTROYED LP damage).

This file checks the manifest entries, the generated registry rows, the removed legacy wiring, the card
text, the tally, and the screenshot layouts for these nine cards.
"""

from __future__ import annotations

import importlib.util
import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GENERATOR = ROOT / "tools" / "generate_effect_scripts.py"
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
RAM_MAP_S = ROOT / "asm" / "ram_map_ewram.s"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
SRC_CUSTOM = ROOT / "src_custom"

PERMANENT_ROW = ("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE", "EffectCond_SkelPermanent")
SELF_DESTROY_ROW = ("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_DESTROY", "EffectCond_SkelSelfEvent")
SELF_BATTLE_DESTROY_ROW = ("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_BATTLE_DESTROY",
                           "EffectCond_SkelSelfEvent")

NEW_BEWD = ("While face-up, this card gains 1 stage (500 ATK and DEF) for each Dragon monster in your Graveyard.")
NEW_SPEAR = ("This card has Piercing: when it attacks a Defense Position monster, the ATK minus DEF difference "
             "is inflicted as damage.")
NEW_KAISER = ("When this card is destroyed and sent to the GY: Target 1 monster on the field; return that target "
              "to the hand.")
NEW_PIERCE_DEF = "If this card attacks a Defense Position monster, inflict piercing battle damage."
NEW_MATAZA = "This card can make a second attack during each Battle Phase."
NEW_GOBLIN = ("This card's ATK and DEF are each 500 x the number of Fiend-Type monsters on the field "
              "(this card included).")
NEW_GRANADORA = "When this card is destroyed and sent to the Graveyard: You take 2000 damage."
NEW_GYAKU = ("This card has piercing: if its ATK is higher than the DEF of a monster it battles, inflict the "
             "difference as battle damage.")
BEWD_SUMMON_POPUP = "It will sacrifice the user's Blue Eyes Ultimate Dragon to summon itself."
BEWD_SUMMON_PAGES = ("Cannot be Normal Summoned/Set. Must be Special Summoned (from your hand) by Tributing 1 "
                     "Blue-Eyes Ultimate Dragon.")

# card -> expected skeleton entry: trigger, op list, and (for RULE) the flags; plus the registry rows.
B1A = {
    "BLUE_EYES_SHINING_DRAGON": {
        "trigger": "PERMANENT", "ops": ["SK_STAGE_PER_COUNT"], "rules": None,
        "rows": [PERMANENT_ROW], "new_text": NEW_BEWD,
    },
    "SPEAR_DRAGON": {"trigger": "RULE", "ops": [], "rules": ["PIERCING"], "rows": [], "new_text": NEW_SPEAR},
    "KAISER_GLIDER": {
        "trigger": "ON_DESTROYED", "ops": ["SK_RETURN_TO_HAND"], "rules": None,
        "rows": [SELF_DESTROY_ROW, SELF_BATTLE_DESTROY_ROW], "new_text": NEW_KAISER,
    },
    "MEFIST_THE_INFERNAL_GENERAL": {"trigger": "RULE", "ops": [], "rules": ["PIERCING"], "rows": [],
                                    "new_text": NEW_PIERCE_DEF},
    "AIRKNIGHT_PARSHATH": {"trigger": "RULE", "ops": [], "rules": ["PIERCING"], "rows": [],
                           "new_text": NEW_PIERCE_DEF},
    "MATAZA_THE_ZAPPER": {"trigger": "RULE", "ops": [], "rules": ["EXTRA_ATTACK"], "rows": [],
                          "new_text": NEW_MATAZA},
    "GOBLIN_KING": {
        "trigger": "PERMANENT", "ops": ["SK_STAGE_PER_COUNT"], "rules": None,
        "rows": [PERMANENT_ROW], "new_text": NEW_GOBLIN,
    },
    "GRANADORA": {
        "trigger": "ON_DESTROYED", "ops": ["SK_CHANGE_LP"], "rules": None,
        "rows": [SELF_DESTROY_ROW, SELF_BATTLE_DESTROY_ROW], "new_text": NEW_GRANADORA,
    },
    "GYAKU_GIRE_PANDA": {"trigger": "RULE", "ops": [], "rules": ["PIERCING"], "rows": [], "new_text": NEW_GYAKU},
}

# Source files that must be gone.
DELETED_FILES = [
    "src_custom/battle_effects/spear_dragon.c",
    "include/spear_dragon.h",
    "src_custom/battle_effects/kaiser_glider.c",
    "src_custom/permanent_effects/kaiser_glider.c",
    "include/kaiser_glider.h",
    "src_custom/battle_effects/mefist_the_infernal_general.c",
    "include/mefist_the_infernal_general.h",
    "src_custom/battle_effects/airknight_parshath.c",
    "include/airknight_parshath.h",
    "src_custom/battle_effects/gyaku_gire_panda.c",
    "src_custom/permanent_effects/gyaku_gire_panda.c",
    "include/gyaku_gire_panda.h",
    "src_custom/permanent_effects/goblin_king.c",
    "src_custom/permanent_effects/granadora.c",
]

# Files that stay on purpose, with the reason.
KEPT_FILES = {
    # Only the summon procedure (forced Special Summon from hand) is left; the summon sentence stays in the card text.
    "src_custom/permanent_effects/blue_eyes_shining_dragon.c": "summon procedure, still printed on the card",
    # IsImmuneToControlSwitch still covers Lyrilusc; Mataza is no longer in it.
    "src_custom/card_passives/mataza_the_zapper.c": "IsImmuneToControlSwitch still serves Lyrilusc",
    # Sangan, Witch of the Black Forest and others still use this file.
    "src_custom/activated_effects/graveyard_draw_on_destroy.c": "shared by Sangan, Witch and others",
}

# Legacy function names that must not exist in src_custom (outside generated/ and debug/).
REMOVED_FUNCTIONS = [
    "ShouldActivateKaiserGlider", "ActivateKaiserGlider", "ApplyKaiserGliderBattleProtection",
    "BeginKaiserGliderTargeting", "TrySelectKaiserGliderTarget", "CancelKaiserGliderTargeting",
    "ApplySpearDragonBattleEffect", "ApplySpearDragonPiercingDamage", "SwitchSpearDragonToDefensePosition",
    "ApplyMefistTheInfernalGeneralPiercingBattleEffect", "ApplyMefistTheInfernalGeneralDiscardBattleEffect",
    "ResolveMefistTheInfernalGeneralDiscardBattleEffect", "ClearMefistDiscardPending",
    "ApplyMefistPiercingDamage", "ApplyAirknightParshathPiercingBattleEffect",
    "ApplyAirknightParshathDrawBattleEffect", "ResolveAirknightParshathDrawBattleEffect",
    "ClearAirknightParshathDrawPending", "ApplyAirknightPiercingDamage",
    "ApplyGyakuGirePandaBattleEffect", "ApplyGyakuGirePandaPiercingDamage",
    "GoblinKing_ApplyDynamicZoneStats", "GoblinKing_SelfCheck", "GyakuGirePanda_ApplyDynamicZoneStats",
    "GyakuGirePanda_SelfCheck", "ShouldActivateGranadora", "ActivateGranadora",
    "TryActivateGranadoraOnMonsterPlacement", "ShouldActivateBlueEyesShiningDragon",
    "ActivateBlueEyesShiningDragon", "ApplyDragonStageBoost", "CountDragonsForDuelist",
]

# Card constants whose wiring must be gone everywhere in src_custom / include (outside generated/ and debug/).
REMOVED_CONSTANTS = [
    "SPEAR_DRAGON", "KAISER_GLIDER", "MEFIST_THE_INFERNAL_GENERAL", "AIRKNIGHT_PARSHATH", "MATAZA_THE_ZAPPER",
    "GOBLIN_KING", "GRANADORA", "GYAKU_GIRE_PANDA",
]

# Old printed sentences that must be gone from the card descriptions and popups.
OLD_PHRASES = {
    "BLUE_EYES_SHINING_DRAGON": ["Gains 300 ATK", "targets this card", "You can negate"],
    "SPEAR_DRAGON": ["changed to Defense Position"],
    "KAISER_GLIDER": ["same ATK", "Return one monster on the field to the owner's hand."],
    "MEFIST_THE_INFERNAL_GENERAL": ["discard 1 random card", "Discard 1 random card"],
    "AIRKNIGHT_PARSHATH": ["draw 1 card", "Draw 1 card", "Batte damage"],
    "MATAZA_THE_ZAPPER": ["Control of this", "cannot be switched", "cannot switch"],
    "GOBLIN_KING": ["cannot be attacked", "x 1000", "x 500."],
    "GRANADORA": ["increase your Life Points", "1000 points", "Gain 1000 LP"],
    "GYAKU_GIRE_PANDA": ["Increase the ATK of this card", "500 ATK per"],
}

LAYOUT_SYMBOLS = {
    "ShiningDragon": "Shining Dragon",
    "SpearDragon": "Spear Dragon",
    "KaiserGlider": "Kaiser Glider",
    "Mefist": "Mefist",
    "Airknight": "Airknight",
    "Mataza": "Mataza",
    "GoblinKing": "Goblin King",
    "Granadora": "Granadora",
    "GyakuGirePanda": "Gyaku-Gire",
}

REGISTRY_ROW_RE = re.compile(
    r"  \{\n    (\w+),\n    (\w+),\n    (\w+),\n    (\w+),\n    \w+,\n    [^\n]+,\n    (\w+),\n"
)


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _source_files():
    for path in SRC_CUSTOM.rglob("*"):
        if path.suffix not in (".c", ".h", ".inc"):
            continue
        rel = path.relative_to(SRC_CUSTOM)
        if rel.parts[0] in ("generated", "debug"):
            continue
        yield path


class B1aManifestTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.scripts = json.loads(_read(MANIFEST))["scripts"]

    def _entries(self, card):
        return [s for s in self.scripts if s.get("cardId") == card]

    def test_each_card_has_exactly_one_entry(self):
        for card in B1A:
            self.assertEqual(len(self._entries(card)), 1, msg=card)

    def test_trigger_and_ops_match_the_designer_suggestion(self):
        for card, spec in B1A.items():
            entry = self._entries(card)[0]
            self.assertEqual(entry["trigger"], spec["trigger"], msg=card)
            ops = [step["op"] for step in entry.get("steps", [])]
            self.assertEqual(ops, spec["ops"], msg=card)

    def test_rule_entries_carry_only_their_flags(self):
        for card, spec in B1A.items():
            if spec["trigger"] != "RULE":
                continue
            entry = self._entries(card)[0]
            self.assertEqual(entry["rules"], spec["rules"], msg=card)
            self.assertFalse(set(entry) & {"steps", "kind", "opt", "show_text", "meta"}, msg=card)

    def test_blue_eyes_shining_stages_per_dragon_in_own_graveyard(self):
        step = self._entries("BLUE_EYES_SHINING_DRAGON")[0]["steps"][0]
        self.assertEqual(step, {"op": "SK_STAGE_PER_COUNT", "who": "SELF", "zone": "GRAVEYARD", "amount": 1,
                                "filter": {"card_kind": "MONSTER", "type": "DRAGON"}})

    def test_goblin_king_stages_per_fiend_on_both_fields(self):
        step = self._entries("GOBLIN_KING")[0]["steps"][0]
        self.assertEqual(step, {"op": "SK_STAGE_PER_COUNT", "who": "BOTH", "zone": "FIELD", "amount": 1,
                                "filter": {"card_kind": "MONSTER", "type": "FIEND"}})

    def test_kaiser_glider_returns_one_monster_by_pick_from_both_sides(self):
        step = self._entries("KAISER_GLIDER")[0]["steps"][0]
        self.assertEqual(step, {"op": "SK_RETURN_TO_HAND", "who": "BOTH", "count": 1, "pick": True,
                                "filter": {"card_kind": "MONSTER"}})

    def test_granadora_damages_its_owner_by_2000(self):
        step = self._entries("GRANADORA")[0]["steps"][0]
        self.assertEqual(step, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": -2000})

    def test_mataza_gets_extra_attack_not_the_control_immunity(self):
        self.assertEqual(self._entries("MATAZA_THE_ZAPPER")[0]["rules"], ["EXTRA_ATTACK"])


class B1aRegistryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.text = _read(REGISTRY_INC)
        cls.rows = {}
        for m in REGISTRY_ROW_RE.finditer(cls.text):
            card, kind, type_, code, cond = m.groups()
            cls.rows.setdefault(card, []).append((kind, type_, code, cond))

    def test_trigger_rows_match_the_trigger_table(self):
        for card, spec in B1A.items():
            want = spec["rows"]
            got = [r for r in self.rows.get(card, [])]
            if spec["trigger"] == "RULE":
                self.assertEqual(got, [], msg=card)
                continue
            self.assertEqual(got, want, msg=card)

    def test_rule_flags_are_in_the_rule_table(self):
        for card, spec in B1A.items():
            if spec["trigger"] != "RULE":
                continue
            for flag in spec["rules"]:
                self.assertIn(f"  {{ {card}, EFFECT_RULE_{flag}, 0, 0 }},", self.text, msg=card)

    def test_generator_output_is_current(self):
        self.assertEqual(GEN.render_registry(MANIFEST), self.text)


class B1aLegacyRemovalTests(unittest.TestCase):
    def test_bespoke_files_are_gone(self):
        for rel in DELETED_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_kept_files_are_still_there_for_the_reason_given(self):
        for rel, reason in KEPT_FILES.items():
            self.assertTrue((ROOT / rel).exists(), msg=f"{rel}: {reason}")

    def test_no_removed_function_is_left_in_src_custom(self):
        for path in _source_files():
            text = _read(path)
            for name in REMOVED_FUNCTIONS:
                self.assertNotRegex(text, rf"\b{name}\b", msg=f"{path.relative_to(ROOT)}: {name}")

    def test_no_removed_card_constant_is_left_in_src_custom_or_include(self):
        roots = [SRC_CUSTOM, ROOT / "include"]
        for base in roots:
            for path in base.rglob("*"):
                if path.suffix not in (".c", ".h", ".inc"):
                    continue
                if path.relative_to(base).parts[0] in ("generated", "debug"):
                    continue
                if path == CARD_IDS_H:
                    continue
                text = _read(path)
                for const in REMOVED_CONSTANTS:
                    self.assertNotRegex(text, rf"\b{const}\b", msg=f"{path.relative_to(ROOT)}: {const}")

    def test_shining_dragon_is_only_named_by_its_summon_procedure(self):
        hits = []
        for path in _source_files():
            if re.search(r"\bBLUE_EYES_SHINING_DRAGON\b", _read(path)):
                hits.append(str(path.relative_to(ROOT)))
        self.assertEqual(hits, ["src_custom/permanent_effects/blue_eyes_shining_dragon.c"])

    def test_shining_dragon_summon_procedure_is_still_wired(self):
        text = _read(ROOT / "src_custom" / "permanent_effect_hooks.c")
        self.assertIn("u8 TryAutoSummonBlueEyesShiningDragon(void);", text)
        self.assertIn("TryAutoSummonBlueEyesShiningDragon() == TRUE", text)

    def test_control_immunity_keeps_lyrilusc_only(self):
        text = _read(ROOT / "src_custom" / "card_passives" / "mataza_the_zapper.c")
        self.assertIn("LYRILUSC_INDEPENDENT_NIGHTINGALE", text)
        self.assertNotIn("MATAZA_THE_ZAPPER", text)

    def test_hayabusa_second_attack_no_longer_names_mataza(self):
        self.assertFalse((ROOT / "src_custom" / "card_passives" / "hayabusa_knight.c").exists())
        self.assertFalse((ROOT / "include" / "hayabusa_knight.h").exists())

    def test_mefist_and_airknight_pending_ram_symbols_are_gone(self):
        text = _read(RAM_MAP_S)
        self.assertNotIn("gPendingMefistDiscardDuelist", text)
        self.assertNotIn("gPendingAirknightParshathDrawDuelist", text)

    def test_goblin_and_gyaku_stat_hooks_are_out_of_the_dynamic_table(self):
        text = _read(ROOT / "src_custom" / "duel_helpers.c")
        self.assertNotIn("GoblinKing", text)
        self.assertNotIn("GyakuGirePanda", text)
        self.assertIn("Duel_IsFiendZone", text)  # still used by Evil Mind, kept

    def test_airknight_test_no_longer_pins_the_draw(self):
        text = _read(ROOT / "tests" / "host" / "test_airknight_parshath.py")
        self.assertNotIn("TryDrawingCard", text)


class B1aCardTextTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}

    def test_popup_1_is_the_new_effect_text(self):
        for card, spec in B1A.items():
            self.assertEqual(self.cards[card]["effect_texts"]["popup_1"], spec["new_text"], msg=card)

    def test_description_pages_carry_the_new_effect_text(self):
        for card, spec in B1A.items():
            self.assertIn(spec["new_text"], self.cards[card]["description"]["pages"], msg=card)

    def test_old_effect_sentences_are_gone(self):
        for card, phrases in OLD_PHRASES.items():
            text = self.cards[card]["description"]["pages"] + " " + " ".join(
                self.cards[card]["effect_texts"].values())
            for phrase in phrases:
                self.assertNotIn(phrase, text, msg=f"{card}: {phrase}")

    def test_shining_keeps_the_summon_sentence_and_its_own_popup(self):
        card = self.cards["BLUE_EYES_SHINING_DRAGON"]
        self.assertTrue(card["description"]["pages"].startswith(BEWD_SUMMON_PAGES + " "))
        self.assertEqual(card["effect_texts"]["popup_2"], BEWD_SUMMON_POPUP)

    def test_popups_are_numbered_without_gaps(self):
        for card in B1A:
            keys = sorted(self.cards[card]["effect_texts"])
            self.assertEqual(keys, [f"popup_{i}" for i in range(1, len(keys) + 1)], msg=card)

    def test_spear_dragon_has_no_self_switch_popup(self):
        self.assertEqual(list(self.cards["SPEAR_DRAGON"]["effect_texts"]), ["popup_1"])


class B1aTallyTests(unittest.TestCase):
    def test_tally_total_matches_the_rows(self):
        lines = _read(TALLY_MD).split("\n")
        rows = [ln for ln in lines if ln.startswith("| `")]
        self.assertIn(f"- `{len(rows)}` effects", lines)

    def test_deleted_files_have_no_tally_rows(self):
        tally = _read(TALLY_MD)
        for rel in DELETED_FILES:
            self.assertNotIn(f"`{rel}`", tally, msg=rel)


class B1aLayoutTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.layouts = _read(LAYOUTS_C)
        cls.header = _read(LAYOUTS_H)
        cls.scripts = _read(MECH_SCRIPTS)
        cls.table = _read(MECH_TABLE)

    def test_each_card_has_one_layout_declared_and_defined(self):
        for key in LAYOUT_SYMBOLS:
            sym = f"sScreenshotLayout_{key}"
            self.assertEqual(self.layouts.count(f"const struct TimedDuelLayout {sym} APPEND_RODATA"), 1, msg=sym)
            self.assertIn(f"extern const struct TimedDuelLayout {sym};", self.header, msg=sym)

    def test_each_layout_has_a_title_of_at_most_15_characters(self):
        for key, title in LAYOUT_SYMBOLS.items():
            m = re.search(rf'static const u8 sShot_Title_{key}\[\] APPEND_RODATA = "([^"]*)";', self.scripts)
            self.assertIsNotNone(m, msg=key)
            self.assertLessEqual(len(m.group(1)), 15, msg=key)
            self.assertEqual(m.group(1), title, msg=key)

    def test_each_layout_is_a_table_entry_with_no_textbox_and_no_win_card(self):
        for key in LAYOUT_SYMBOLS:
            entry = (f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{key}, DUELIST_TRISTAN_092,\n"
                     f"                           sShot_Title_{key}, NULL, NULL, CARD_NONE)")
            self.assertEqual(self.table.count(entry), 1, msg=key)

    def test_table_has_the_smoke_layout_then_the_nine_new_ones_in_order(self):
        # Batch B1b appends two more layouts (BlackLusterSoldier, SilentSwordsmanLv7) after these nine.
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", self.table)
        self.assertEqual(names[2], "sScreenshotLayout_Smoke")
        self.assertEqual(names[3:3 + len(LAYOUT_SYMBOLS)], [f"sScreenshotLayout_{k}" for k in LAYOUT_SYMBOLS])


if __name__ == "__main__":
    unittest.main()
