"""Batch B1b: nine custom cards converted to one skeleton entry each (designer-approved one-effect suggestions).

Spirit Reaper (RULE CANNOT_BE_DESTROYED_BY_BATTLE), Black Luster Soldier - Envoy of the Beginning (IGNITION banish;
the summon procedure stays), Emergency Provisions (ACTIVATE, destroy 1 other S/T then 1000 LP), King Dragun (IGNITION
Dragon summon from hand; no Fusion recipe yet), Red Gadget (ON_SUMMON search Yellow Gadget), Spell Absorption
(ACTIVATE, 500 LP), The Creator Incarnate and Gravekeeper's Cannonholder (opt false, new text), and Silent Swordsman
LV7 (ON_OPP_ACTIVATE negate).

This file checks the manifest entries, the generated registry rows, the removed legacy wiring, the card text, the
tally and the screenshot layouts for these nine cards.
"""

from __future__ import annotations

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "effect_scripts_manifest.json"
CARD_MANIFEST = ROOT / "tools" / "card_data_manifest.json"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
KEEP_LIST = ROOT / "tools" / "custom_card_keep_list.json"

ACTIVATED_ROW = ("EFFECT_KIND_ACTIVATED", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE", "EffectCond_SkeletonGate")
SPELL_ROW = ("EFFECT_KIND_SPELL", "EFFECT_TYPE_ACTIVATE", "EFFECT_CODE_ACTIVATE", "EffectCond_SkeletonGate")
SUMMON_ROW = ("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_SUMMON", "EffectCond_SkelSelfSummoned")
OPP_ACTIVATE_ROW = ("EFFECT_KIND_PERMANENT", "EFFECT_TYPE_TRIGGER", "EFFECT_EVENT_ON_CARD_ACTIVATE",
                    "EffectCond_SkelOppActivate")

NEW_SPIRIT_REAPER = "This card cannot be destroyed by battle."
NEW_BLS = "Once per turn: Target 1 monster on the field and banish it. This card cannot attack this turn."
NEW_EMERGENCY = "Send 1 other Spell or Trap Card you control to the GY; gain 1000 LP."
NEW_KING_DRAGUN = "Once per turn: You can Special Summon 1 Dragon monster from your hand."
NEW_RED_GADGET = ("When this card is Normal or Special Summoned: You can add 1 Yellow Gadget from your Deck to your "
                  "hand.")
NEW_SPELL_ABSORPTION = "When this card is activated: Gain 500 LP."
NEW_CREATOR_INCARNATE = "Tribute this card: Special Summon 1 The Creator from your hand."
NEW_CANNONHOLDER = "You can Tribute 1 other Gravekeeper's monster you control; inflict 700 damage to your opponent."
NEW_LV7 = "When your opponent activates a Spell: Negate it and destroy it."

# card -> expected manifest trigger, ops in order, RULE flags, registry rows, opt (None = not set), new text.
B1B = {
    "SPIRIT_REAPER": {"trigger": "RULE", "ops": [], "rules": ["CANNOT_BE_DESTROYED_BY_BATTLE"], "rows": [],
                      "opt": None, "new_text": NEW_SPIRIT_REAPER},
    "BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING": {
        "trigger": "IGNITION", "ops": ["SK_BANISH"], "rules": None, "rows": [ACTIVATED_ROW], "opt": None,
        "new_text": NEW_BLS},
    "EMERGENCY_PROVISIONS": {"trigger": "ACTIVATE", "ops": ["SK_DESTROY", "SK_CHANGE_LP"], "rules": None,
                             "rows": [SPELL_ROW], "opt": None, "new_text": NEW_EMERGENCY},
    "KING_DRAGUN": {"trigger": "IGNITION", "ops": ["SK_SPECIAL_SUMMON"], "rules": None, "rows": [ACTIVATED_ROW],
                    "opt": None, "new_text": NEW_KING_DRAGUN},
    "RED_GADGET": {"trigger": "ON_SUMMON", "ops": ["SK_SEARCH"], "rules": None, "rows": [SUMMON_ROW], "opt": None,
                   "new_text": NEW_RED_GADGET},
    "SPELL_ABSORPTION": {"trigger": "ACTIVATE", "ops": ["SK_CHANGE_LP"], "rules": None, "rows": [SPELL_ROW],
                         "opt": None, "new_text": NEW_SPELL_ABSORPTION},
    "THE_CREATOR_INCARNATE": {"trigger": "IGNITION", "ops": ["SK_DESTROY", "SK_SPECIAL_SUMMON"], "rules": None,
                              "rows": [ACTIVATED_ROW], "opt": False, "new_text": NEW_CREATOR_INCARNATE},
    "GRAVEKEEPERS_CANNONHOLDER": {"trigger": "IGNITION", "ops": ["SK_DESTROY", "SK_CHANGE_LP"], "rules": None,
                                  "rows": [ACTIVATED_ROW], "opt": False, "new_text": NEW_CANNONHOLDER},
    "SILENT_SWORDSMAN_LV7": {"trigger": "ON_OPP_ACTIVATE", "ops": ["SK_NEGATE"], "rules": None,
                             "rows": [OPP_ACTIVATE_ROW], "opt": None, "new_text": NEW_LV7},
}

# Source files that must be gone.
DELETED_FILES = [
    "src_custom/battle_effects/spirit_reaper.c",
    "include/spirit_reaper.h",
    "src_custom/card_passives/black_luster_soldier_envoy_of_the_beginning.c",
    "src_custom/activated_effects/silent_swordsman_lv7.c",
]

# Legacy names that must not exist in the code (src_custom, include, asm; generated/ and debug/ excluded).
REMOVED_NAMES = [
    "ApplySpiritReaperDiscardBattleEffect", "ResolveSpiritReaperDiscardBattleEffect",
    "ClearSpiritReaperDiscardPending", "gPendingSpiritReaperDiscardDuelist", "SPIRIT_REAPER_DISCARD_PENDING_NONE",
    "CanActivateBlackLusterSoldierEnvoyOfTheBeginning", "ActivateBlackLusterSoldierEnvoyOfTheBeginningEffect",
    "TrySelectBlackLusterSoldierEnvoyTarget", "CancelBlackLusterSoldierEnvoyTargeting",
    "TryUnlockBlackLusterSoldierEnvoyForSecondAttack", "DUEL_CURSOR_BLACK_LUSTER_SOLDIER_ENVOY_TARGET",
    "CanActivateSILENT_SWORDSMAN_LV7", "ActivateSILENT_SWORDSMAN_LV7Effect",
]

# Constant references that stay, with the reason. Paths are relative to ROOT.
KEPT_CONSTANT_REFERENCES = {
    "SPIRIT_REAPER": {
        "src_custom/duel_helpers.c": "DuelHelpers_SelfCheck asserts the RULE protection still holds",
        # R0 adds the missing recipes: REAPER_ON_THE_NIGHTMARE takes SPIRIT_REAPER as a material.
        "src_custom/fusion_recipes.c": "R0 adds the missing recipes (REAPER_ON_THE_NIGHTMARE material row)",
    },
    "BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING": {
        "src_custom/code_8043EF4_hooks.c": "summon procedure (cannot be Normal Summoned; hand special summon)",
        "src_custom/activated_effects/black_luster_soldier_envoy_of_the_beginning.c": "summon procedure",
    },
}


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _card_ids() -> set[str]:
    ids = set()
    for line in _read(CARD_IDS_H).splitlines():
        m = re.match(r"\s*#define\s+(\w+)\s+0x", line)
        if m:
            ids.add(m.group(1))
    return ids


def _code_files() -> list[Path]:
    """Source files searched for removed names: src_custom, include and asm, minus generated/ and debug/."""
    out = []
    for base, exts in ((ROOT / "src_custom", {".c", ".h", ".inc", ".s"}), (ROOT / "include", {".h", ".inc"}),
                       (ROOT / "asm", {".s", ".inc", ".h"})):
        for path in base.rglob("*"):
            if not path.is_file() or path.suffix not in exts:
                continue
            rel = path.relative_to(ROOT)
            if "generated" in rel.parts or "debug" in rel.parts or "_generated" in path.name:
                continue
            if rel.parts[:2] == ("include", "constants"):  # ID and enum definitions, not behaviour
                continue
            out.append(path)
    return out


REGISTRY_ROW_RE = re.compile(
    r"  \{\n    (\w+),\n    (\w+),\n    (\w+),\n    (\w+),\n    \w+,\n    ([\w |]+),\n    (\w+),\n"
)


def _registry_rows(text: str) -> dict[str, list[tuple]]:
    """card -> [(kind, type, code, condition), ...]; flags are checked separately."""
    out: dict[str, list[tuple]] = {}
    for m in REGISTRY_ROW_RE.finditer(text):
        card, kind, type_, code, flags, cond = m.groups()
        out.setdefault(card, []).append((kind, type_, code, cond))
    return out


def _registry_flags(text: str) -> dict[str, list[str]]:
    out: dict[str, list[str]] = {}
    for m in REGISTRY_ROW_RE.finditer(text):
        out.setdefault(m.group(1), []).append(m.group(5))
    return out


class B1bManifestTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.manifest = json.loads(_read(MANIFEST))

    def _entries(self, card: str) -> list[dict]:
        return [s for s in self.manifest["scripts"] if s.get("cardId") == card]

    def test_each_card_has_exactly_one_entry_with_the_expected_trigger(self):
        for card, spec in B1B.items():
            entries = self._entries(card)
            self.assertEqual(len(entries), 1, msg=card)
            self.assertEqual(entries[0].get("trigger"), spec["trigger"], msg=card)

    def test_steps_are_the_expected_ops_in_order(self):
        for card, spec in B1B.items():
            entry = self._entries(card)[0]
            ops = [step["op"] for step in entry.get("steps", [])]
            self.assertEqual(ops, spec["ops"], msg=card)

    def test_rule_flags_are_listed_on_the_rule_entry(self):
        entry = self._entries("SPIRIT_REAPER")[0]
        self.assertEqual(entry["rules"], ["CANNOT_BE_DESTROYED_BY_BATTLE"])
        self.assertNotIn("steps", entry)

    def test_opt_flags_follow_the_new_text(self):
        for card, spec in B1B.items():
            entry = self._entries(card)[0]
            if spec["opt"] is None:
                self.assertNotIn("opt", entry, msg=card)
            else:
                self.assertEqual(entry.get("opt"), spec["opt"], msg=card)

    def test_the_creator_incarnate_and_cannonholder_are_not_once_per_turn(self):
        for card in ("THE_CREATOR_INCARNATE", "GRAVEKEEPERS_CANNONHOLDER"):
            self.assertIs(self._entries(card)[0].get("opt"), False, msg=card)

    def test_black_luster_soldier_banishes_one_monster_from_either_field(self):
        step = self._entries("BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING")[0]["steps"][0]
        self.assertEqual((step["who"], step["zone"], step["count"], step["pick"]), ("BOTH", "FIELD", 1, True))
        self.assertEqual(step["filter"], {"card_kind": "MONSTER"})

    def test_emergency_provisions_destroys_one_other_spell_or_trap_then_gains_1000(self):
        entry = self._entries("EMERGENCY_PROVISIONS")[0]
        self.assertEqual(entry["kind"], "SPELL")
        destroy, lp = entry["steps"]
        self.assertEqual((destroy["who"], destroy["zone"], destroy["count"], destroy["pick"]),
                         ("SELF", "SPELL_TRAP", 1, True))
        self.assertEqual(destroy["filter"], {"card_kind": "SPELL_OR_TRAP", "face_up_only": True,
                                             "exclude_self": True})
        self.assertEqual(lp, {"op": "SK_CHANGE_LP", "who": "SELF", "amount": 1000})

    def test_king_dragun_summons_a_dragon_from_hand(self):
        step = self._entries("KING_DRAGUN")[0]["steps"][0]
        self.assertEqual((step["from"], step["count"]), ("HAND", 1))
        self.assertEqual(step["filter"], {"card_kind": "MONSTER", "type": "DRAGON"})

    def test_red_gadget_searches_yellow_gadget(self):
        step = self._entries("RED_GADGET")[0]["steps"][0]
        self.assertEqual((step["op"], step["count"]), ("SK_SEARCH", 1))
        self.assertEqual(step["filter"], {"card_id": "YELLOW_GADGET"})

    def test_spell_absorption_gains_500(self):
        entry = self._entries("SPELL_ABSORPTION")[0]
        self.assertEqual(entry["kind"], "SPELL")
        self.assertEqual(entry["steps"], [{"op": "SK_CHANGE_LP", "who": "SELF", "amount": 500}])

    def test_cannonholder_destroys_another_gravekeeper_then_deals_700(self):
        steps = self._entries("GRAVEKEEPERS_CANNONHOLDER")[0]["steps"]
        self.assertEqual(steps[0]["filter"], {"card_kind": "MONSTER", "name_contains": "Gravekeeper",
                                              "exclude_self": True})
        self.assertEqual(steps[1], {"op": "SK_CHANGE_LP", "who": "OPP", "amount": -700})

    def test_silent_swordsman_lv7_negates_an_opponent_spell(self):
        entry = self._entries("SILENT_SWORDSMAN_LV7")[0]
        self.assertEqual(entry["steps"], [{"op": "SK_NEGATE"}])

    def test_yellow_gadget_is_a_live_card_id_on_the_keep_list(self):
        self.assertIn("YELLOW_GADGET", _card_ids())
        keep = json.loads(_read(KEEP_LIST))["keep_consts"]
        self.assertIn("YELLOW_GADGET", keep)


class B1bRegistryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        text = _read(REGISTRY_INC)
        cls.rows = _registry_rows(text)
        cls.flags = _registry_flags(text)
        cls.text = text

    def test_each_card_has_the_expected_registry_rows(self):
        for card, spec in B1B.items():
            self.assertEqual(self.rows.get(card, []), spec["rows"], msg=card)

    def test_opt_flag_on_each_row_matches_the_entry(self):
        # IGNITION and ON_OPP_ACTIVATE are OPT by default; ACTIVATE and ON_SUMMON only with "opt".
        expected = {
            "BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING": "EFFECT_FLAG_OPT",
            "KING_DRAGUN": "EFFECT_FLAG_OPT",
            "SILENT_SWORDSMAN_LV7": "EFFECT_FLAG_OPT",
            "THE_CREATOR_INCARNATE": "EFFECT_FLAG_NONE",
            "GRAVEKEEPERS_CANNONHOLDER": "EFFECT_FLAG_NONE",
            "EMERGENCY_PROVISIONS": "EFFECT_FLAG_NONE",
            "SPELL_ABSORPTION": "EFFECT_FLAG_NONE",
            "RED_GADGET": "EFFECT_FLAG_FIRES_WITHOUT_TARGET | EFFECT_FLAG_OPTIONAL",  # S4a: not OPT; no-target; OPT2: optional
        }
        for card, flag in expected.items():
            self.assertEqual(self.flags.get(card), [flag], msg=card)

    def test_rule_row_is_in_the_rule_table_and_the_count_is_nine(self):
        self.assertIn("  { SPIRIT_REAPER, EFFECT_RULE_CANNOT_BE_DESTROYED_BY_BATTLE, 0 },", self.text)
        self.assertIn("#define EFFECT_RULE_ROW_COUNT 41", self.text)
        self.assertNotIn("SPIRIT_REAPER,\n    EFFECT_KIND", self.text)


class B1bRemovedLegacyTests(unittest.TestCase):
    def test_bespoke_files_are_deleted(self):
        for rel in DELETED_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_removed_names_are_gone_from_code(self):
        files = _code_files()
        for name in REMOVED_NAMES:
            hits = [str(p.relative_to(ROOT)) for p in files if re.search(rf"\b{name}\b", _read(p))]
            self.assertEqual(hits, [], msg=name)

    def test_constants_only_appear_where_other_code_needs_them(self):
        files = _code_files()
        for card, allowed in KEPT_CONSTANT_REFERENCES.items():
            hits = sorted(str(p.relative_to(ROOT)) for p in files if re.search(rf"\b{card}\b", _read(p)))
            self.assertEqual(hits, sorted(allowed), msg=card)

    def test_summon_procedure_of_black_luster_soldier_is_still_wired(self):
        hooks = _read(ROOT / "src_custom" / "code_8043EF4_hooks.c")
        self.assertIn("TrySpecialSummonBlackLusterSoldierEnvoyOfTheBeginningFromHand(gDuelCursor.currentX)", hooks)
        summon = _read(ROOT / "src_custom" / "activated_effects" / "black_luster_soldier_envoy_of_the_beginning.c")
        self.assertIn("u8 TrySpecialSummonBlackLusterSoldierEnvoyOfTheBeginningFromHand(u8 handZone)", summon)

    def test_torpedo_fish_keeps_the_other_silent_swordsmen(self):
        text = _read(ROOT / "src_custom" / "card_passives" / "torpedo_fish.c")
        self.assertIn("if (cardId == SILENT_MAGICIAN_LV8)", text)
        self.assertNotIn("SILENT_SWORDSMAN_LV5", text)

    def test_second_attack_unlock_calls_are_gone(self):
        for rel in ("src_custom/ai_attack_hooks.c", "src_custom/draining_shield_hooks.c",
                    "src_custom/call_of_the_haunted_hooks.c", "src_custom/code_8043EF4_hooks.c"):
            self.assertNotIn("TryUnlockBlackLusterSoldierEnvoyForSecondAttack", _read(ROOT / rel), msg=rel)

    def test_spirit_reaper_discard_calls_are_gone_from_the_battle_hooks(self):
        for rel in ("src_custom/battle_damage_hooks.c", "src_custom/code_8043EF4_hooks.c",
                    "src_custom/draining_shield_hooks.c", "src_custom/call_of_the_haunted_hooks.c",
                    "src_custom/code_8041C94_hooks.c", "src_custom/code_803F02C_hooks.c"):
            self.assertNotIn("SpiritReaper", _read(ROOT / rel), msg=rel)

    def test_ram_map_has_no_spirit_reaper_symbol(self):
        self.assertNotIn("gPendingSpiritReaperDiscardDuelist", _read(ROOT / "asm" / "ram_map_ewram.s"))


class B1bCardTextTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}

    def test_popup_1_is_the_new_text(self):
        for card, spec in B1B.items():
            self.assertEqual(self.cards[card]["effect_texts"]["popup_1"], spec["new_text"], msg=card)

    def test_each_card_has_only_one_popup(self):
        for card in B1B:
            popups = [k for k in self.cards[card]["effect_texts"] if k.startswith("popup_")]
            self.assertEqual(popups, ["popup_1"], msg=card)

    def test_description_pages_carry_the_new_text(self):
        for card, spec in B1B.items():
            self.assertIn(spec["new_text"], self.cards[card]["description"]["pages"], msg=card)

    def test_summon_procedure_sentences_are_kept(self):
        self.assertIn("Must first be Special Summoned (from your hand) by banishing 1 LIGHT and 1 DARK monster",
                      self.cards["BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING"]["description"]["pages"])
        self.assertIn("Must be Special Summoned by Silent Swordsman LV5",
                      self.cards["SILENT_SWORDSMAN_LV7"]["description"]["pages"])
        self.assertIn("Lord of D. + Divine Dragon Ragnarok", self.cards["KING_DRAGUN"]["description"]["pages"])

    def test_old_effect_sentences_are_gone(self):
        pages = {c: self.cards[c]["description"]["pages"] for c in B1B}
        self.assertNotIn("Discard 1 random card", pages["SPIRIT_REAPER"])
        self.assertNotIn("Negate all Spell effects", pages["SILENT_SWORDSMAN_LV7"])
        self.assertNotIn("Your opponent cannot target Dragon", pages["KING_DRAGUN"])
        self.assertNotIn("Each time a Spell Card", pages["SPELL_ABSORPTION"])
        self.assertNotIn("destroy this card, then", pages["THE_CREATOR_INCARNATE"])

    def test_black_luster_soldier_monster_effect_is_cleared(self):
        self.assertEqual(self.cards["BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING"]["monsterEffect"], 0)


class B1bTallyTests(unittest.TestCase):
    def test_deleted_files_have_no_tally_rows(self):
        tally = _read(TALLY_MD)
        for name in ("spirit_reaper.c", "silent_swordsman_lv7.c", "black_luster_soldier_envoy_of_the_beginning.c"):
            self.assertNotIn(name, tally, msg=name)

    def test_tally_total_matches_the_rows(self):
        tally = _read(TALLY_MD)
        total = re.search(r"^- `(\d+)` effects$", tally, re.M)
        self.assertIsNotNone(total)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(int(total.group(1)), len(rows))


class B1bLayoutTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.layouts = _read(LAYOUTS_C)
        cls.header = _read(LAYOUTS_H)
        cls.scripts = _read(MECH_SCRIPTS)
        cls.table = _read(MECH_TABLE)

    def test_two_layouts_are_defined_declared_and_titled(self):
        for key, title in (("BlackLusterSoldier", "Black Luster Soldier"), ("SilentSwordsmanLv7", "Silent Swordsman LV7")):
            sym = f"sScreenshotLayout_{key}"
            self.assertEqual(self.layouts.count(f"const struct TimedDuelLayout {sym} APPEND_RODATA"), 1, msg=sym)
            self.assertIn(f"extern const struct TimedDuelLayout {sym};", self.header, msg=sym)
            self.assertIn(f'static const u8 sShot_Title_{key}[] APPEND_RODATA = "{title}";', self.scripts, msg=sym)

    def test_layouts_use_null_text_no_reward_and_turn_two(self):
        for key in ("BlackLusterSoldier", "SilentSwordsmanLv7"):
            m = re.search(rf"const struct TimedDuelLayout sScreenshotLayout_{key} APPEND_RODATA = \{{(.*?)\n\}};",
                          self.layouts, re.S)
            self.assertIsNotNone(m, msg=key)
            body = m.group(1)
            self.assertTrue(body.rstrip().endswith("0,\n  2,\n  CARD_NONE,"), msg=key)

    def test_table_entries_are_index_twelve_and_thirteen(self):
        # --layout N is the table index + 1, so these are --layout 13 and --layout 14.
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", self.table)
        self.assertEqual(names[12], "sScreenshotLayout_BlackLusterSoldier")
        self.assertEqual(names[13], "sScreenshotLayout_SilentSwordsmanLv7")
        # S1b added the Attack Guidance Armor and Robbin' Goblin boards at indices 14 and 15 (--layout 15 and 16).
        self.assertEqual(names[14], "sScreenshotLayout_AttackGuidanceArmor")
        self.assertEqual(names[15], "sScreenshotLayout_RobbinGoblin")
        # Batch B2 appends Des Counterblow and Damage Polarizer at indices 16 and 17 (--layout 17 and 18).
        # S3b appends Raigeki Break at index 18 (--layout 19).
        self.assertEqual(len(names), 69)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7b appends Wild Nature's Release (--layout 33). S7a appends White-Horned Dragon (--layout 32). S6b appends Paladin of White Dragon (--layout 31). S6a appends Gravity Bind (--layout 29) and Mirror Wall (--layout 30). S5b appends Limiter Removal (--layout 28). S5a appends Ring of Destruction (--layout 27). B4 appends Horus LV6 (--layout 26). B3a appends Dark Dust Spirit (--layout 20); B3b appends Royal Magical Library (--layout 21); S4a appends Silent Swordsman LV5 and Theinen (--layout 22 and 23); S4b Ryu-Kishin Clown and Ojama Trio (--layout 24 and 25)
        for key in ("BlackLusterSoldier", "SilentSwordsmanLv7", "AttackGuidanceArmor", "RobbinGoblin"):
            m = re.search(rf"MECHANICS_TUTORIAL_ENTRY\(sScreenshotLayout_{key},[^)]*\)", self.table)
            self.assertIsNotNone(m, msg=key)
            self.assertTrue(m.group(0).endswith("NULL, NULL, CARD_NONE)"), msg=key)


if __name__ == "__main__":
    unittest.main()
