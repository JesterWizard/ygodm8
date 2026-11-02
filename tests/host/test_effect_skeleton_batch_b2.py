"""Batch B2: nine trap cards converted to skeleton trap entries (designer-approved one-effect suggestions).

Robbin' Zombie (TRAP_ON_BATTLE_DAMAGE_DEALT, opponent mills 1), Des Counterblow (TRAP_ON_DIRECT_DAMAGE_TAKEN, destroy the
attacker), Damage Polarizer (TRAP_ON_OPP_SPELL, negate and draw 1 each), Attack and Receive (TRAP_ON_DAMAGE_TAKEN, 700
damage), Needle Wall (TRAP_ON_OPP_TURN_START flip plus TRAP_ON_MY_STANDBY destroy), Rope of Life, Rite of Spirit,
Dramatic Rescue and Forgotten Temple of the Deep (TRAP_ON_OPP_TURN_START).

This file checks the manifest entries, the generated step tables and registry rows, the removed legacy wiring, the card
text, the tally and the two screenshot layouts for these nine cards.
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
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
LAYOUTS_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECH_SCRIPTS = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"

NEW_ROBBIN_ZOMBIE = ("When a monster you control inflicts battle damage to your opponent: Your opponent sends the top "
                     "card of their Deck to the GY.")
NEW_DES_COUNTERBLOW = ("When a monster inflicts Battle Damage to your Life Points by attacking directly: destroy that "
                       "monster.")
NEW_DAMAGE_POLARIZER = ("When your opponent activates a Spell Card: Negate that activation and destroy it. Each player "
                        "draws 1 card.")
NEW_ATTACK_AND_RECEIVE = "Only when you take damage to your Life Points: inflict 700 damage to your opponent's Life Points."
NEW_NEEDLE_WALL = "During your Standby Phase: Destroy 1 face-up monster your opponent controls."
NEW_ROPE_OF_LIFE = "When this card is activated: Special Summon 1 monster from your Graveyard."
NEW_RITE_OF_SPIRIT = "Special Summon 1 Gravekeeper monster from your Graveyard."
NEW_DRAMATIC_RESCUE = ("Return 1 face-up Amazoness monster you control to your hand; then Special Summon 1 monster from "
                       "your hand.")
NEW_FORGOTTEN_TEMPLE = "Activate: Banish 1 Level 4 or lower Fish, Sea Serpent or Aqua monster you control."

# Registry rows per card, in table order: (event, flags, condition). Every row is EFFECT_KIND_TRAP, EFFECT_TYPE_TRIGGER
# and EFFECT_META_NONE (these entries have no meta key), and the test checks that.
STAYS_PER_COPY = "EFFECT_FLAG_STAYS_ON_FIELD | EFFECT_FLAG_PER_COPY"
PER_COPY = "EFFECT_FLAG_PER_COPY"

B2 = {
    "ROBBIN_ZOMBIE": {
        "new_text": NEW_ROBBIN_ZOMBIE,
        "entries": [{"trigger": "TRAP_ON_BATTLE_DAMAGE_DEALT", "stays": True,
                     "steps": [{"op": "SK_MILL", "who": "OPP", "count": 1}]}],
        "rows": [("EFFECT_EVENT_ON_BATTLE_DAMAGE", STAYS_PER_COPY, "EffectCond_SkelTrapBattleDamageDealt")],
    },
    "DES_COUNTERBLOW": {
        "new_text": NEW_DES_COUNTERBLOW,
        "entries": [{"trigger": "TRAP_ON_DIRECT_DAMAGE_TAKEN", "stays": True,
                     "steps": [{"op": "SK_DESTROY", "target": "ATTACKER"}]}],
        "rows": [("EFFECT_EVENT_ON_BATTLE_DAMAGE", STAYS_PER_COPY, "EffectCond_SkelTrapDirectDamageTaken")],
    },
    "DAMAGE_POLARIZER": {
        "new_text": NEW_DAMAGE_POLARIZER,
        "entries": [{"trigger": "TRAP_ON_OPP_SPELL", "stays": False,
                     "steps": [{"op": "SK_NEGATE"}, {"op": "SK_DRAW", "who": "BOTH", "count": 1}]}],
        "rows": [("EFFECT_EVENT_ON_CARD_ACTIVATE", PER_COPY, "EffectCond_SkelTrapOppSpell")],
    },
    "ATTACK_AND_RECEIVE": {
        "new_text": NEW_ATTACK_AND_RECEIVE,
        "entries": [{"trigger": "TRAP_ON_DAMAGE_TAKEN", "stays": False,
                     "steps": [{"op": "SK_CHANGE_LP", "who": "OPP", "amount": -700}]}],
        "rows": [("EFFECT_EVENT_ON_LP_LOSS", PER_COPY, "EffectCond_SkelTrapDamageTaken"),
                 ("EFFECT_EVENT_ON_BATTLE_DAMAGE", PER_COPY, "EffectCond_SkelTrapDamageTaken")],
    },
    "NEEDLE_WALL": {
        "new_text": NEW_NEEDLE_WALL,
        "entries": [
            {"trigger": "TRAP_ON_OPP_TURN_START", "stays": True, "steps": []},
            {"trigger": "TRAP_ON_MY_STANDBY", "stays": True,
             "steps": [{"op": "SK_DESTROY", "who": "OPP", "zone": "MONSTERS", "count": 1, "pick": True,
                        "filter": {"card_kind": "MONSTER", "face_up_only": True}}]},
        ],
        "rows": [("EFFECT_EVENT_ON_TURN_STANDBY", STAYS_PER_COPY, "EffectCond_SkelTrapOppTurnStart"),
                 ("EFFECT_EVENT_ON_TURN_STANDBY", STAYS_PER_COPY, "EffectCond_SkelTrapMyStandby")],
    },
    "ROPE_OF_LIFE": {
        "new_text": NEW_ROPE_OF_LIFE,
        "entries": [{"trigger": "TRAP_ON_OPP_TURN_START", "stays": False,
                     "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "count": 1,
                                "filter": {"card_kind": "MONSTER"}}]}],
        "rows": [("EFFECT_EVENT_ON_TURN_STANDBY", PER_COPY, "EffectCond_SkelTrapOppTurnStart")],
    },
    "RITE_OF_SPIRIT": {
        "new_text": NEW_RITE_OF_SPIRIT,
        "entries": [{"trigger": "TRAP_ON_OPP_TURN_START", "stays": False,
                     "steps": [{"op": "SK_SPECIAL_SUMMON", "from": "GRAVEYARD", "count": 1,
                                "filter": {"card_kind": "MONSTER", "name_contains": "Gravekeeper"}}]}],
        "rows": [("EFFECT_EVENT_ON_TURN_STANDBY", PER_COPY, "EffectCond_SkelTrapOppTurnStart")],
    },
    "DRAMATIC_RESCUE": {
        "new_text": NEW_DRAMATIC_RESCUE,
        "entries": [{"trigger": "TRAP_ON_OPP_TURN_START", "stays": False,
                     "steps": [{"op": "SK_RETURN_TO_HAND", "who": "SELF", "count": 1, "pick": True,
                                "filter": {"card_kind": "MONSTER", "name_contains": "Amazoness",
                                           "face_up_only": True}},
                               {"op": "SK_SPECIAL_SUMMON", "from": "HAND", "count": 1,
                                "filter": {"card_kind": "MONSTER"}}]}],
        "rows": [("EFFECT_EVENT_ON_TURN_STANDBY", PER_COPY, "EffectCond_SkelTrapOppTurnStart")],
    },
    "FORGOTTEN_TEMPLE_OF_THE_DEEP": {
        "new_text": NEW_FORGOTTEN_TEMPLE,
        "entries": [{"trigger": "TRAP_ON_OPP_TURN_START", "stays": False,
                     "steps": [{"op": "SK_BANISH", "who": "SELF", "zone": "MONSTERS", "count": 1, "pick": True,
                                "filter": {"card_kind": "MONSTER", "level_max": 4,
                                           "types": ["FISH", "SEA_SERPENT", "AQUA"]}}]}],
        "rows": [("EFFECT_EVENT_ON_TURN_STANDBY", PER_COPY, "EffectCond_SkelTrapOppTurnStart")],
    },
}

# Source files that must be gone: the bespoke .c files and the headers that only they used.
DELETED_FILES = [
    "src_custom/trap_effects/robbin_zombie.c",
    "src_custom/trap_effects/des_counterblow.c",
    "src_custom/trap_effects/damage_polarizer.c",
    "src_custom/trap_effects/attack_and_receive.c",
    "src_custom/trap_effects/needle_wall.c",
    "src_custom/trap_effects/rite_of_spirit.c",
    "src_custom/trap_effects/dramatic_rescue.c",
    "src_custom/trap_effects/forgotten_temple_of_the_deep.c",
    "include/robbin_zombie.h",
    "include/des_counterblow.h",
    "include/needle_wall.h",
]

# Legacy names that must not exist in the code (src_custom, include, asm; generated/ and debug/ excluded).
REMOVED_NAMES = [
    "ApplyRobbinZombieBattleEffect", "TryActivateRobbinZombieOnOpponentTurnStart", "DidDuelistDealBattleDamage",
    "TryApplyDesCounterblowAfterDirectDamage", "TryActivateDES_COUNTERBLOWOnOpponentTurnStart",
    "ActivateDES_COUNTERBLOWZone", "EffectDAMAGE_POLARIZER", "EffectATTACK_AND_RECEIVE",
    "CountAttackAndReceiveInGy", "EffectRITE_OF_SPIRIT", "EffectDRAMATIC_RESCUE",
    "TryApplyNeedleWallStandby", "TryActivateNEEDLE_WALLOnOpponentTurnStart", "NeedleWallRollDestroy",
    "TryActivateFORGOTTEN_TEMPLE_OF_THE_DEEPOnOpponentTurnStart", "IsFishSeaAquaLv4OrLower",
]

# The card constants: no code outside generated/ and debug/ may name them any more (the manifests and the keep list
# still do, and they are not code). No constant reference is kept.
CONSTANTS = ["ROBBIN_ZOMBIE", "DES_COUNTERBLOW", "DAMAGE_POLARIZER", "ATTACK_AND_RECEIVE", "NEEDLE_WALL",
             "ROPE_OF_LIFE", "RITE_OF_SPIRIT", "DRAMATIC_RESCUE", "FORGOTTEN_TEMPLE_OF_THE_DEEP"]

# Screenshot layouts added by this batch: symbol key -> title (the title string in debug_menu_mechanics_scripts.inc).
LAYOUT_SYMBOLS = {"DesCounterblow": "Des Counterblow", "DamagePolarizer": "Damage Polarizer"}


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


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


# One registry row: card, kind, type, event code, meta, flags, condition (flags may be an OR of two names).
REGISTRY_ROW_RE = re.compile(
    r"  \{\n    (\w+),\n    (\w+),\n    (\w+),\n    (\w+),\n    (\w+),\n    ([^\n]+),\n    (\w+),\n")


def _registry_rows(text: str) -> dict[str, list[tuple]]:
    """card -> [(event, flags, condition), ...] in table order, with the kind, type and meta checked by the test."""
    out: dict[str, list[tuple]] = {}
    for m in REGISTRY_ROW_RE.finditer(text):
        card, kind, type_, event, meta, flags, cond = m.groups()
        out.setdefault(card, []).append((kind, type_, event, meta, flags, cond))
    return out


def _script_block(text: str, card: str, ordinal: int = 0) -> list[str]:
    """Step lines of one generated step array (s<CARD>Steps, or s<CARD>_2Steps for the second entry)."""
    symbol = f"s{card}Steps" if ordinal == 0 else f"s{card}_{ordinal + 1}Steps"
    m = re.search(rf"static const struct EffectScriptStep {symbol}\[\][^=]*= \{{\n(.*?)\n\}};", text, re.S)
    if m is None:
        return []
    return [line.strip() for line in m.group(1).split("\n")]


class B2ManifestTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.manifest = json.loads(_read(MANIFEST))

    def _entries(self, card: str) -> list[dict]:
        return [s for s in self.manifest["scripts"] if s.get("cardId") == card]

    def test_each_card_has_the_expected_number_of_entries(self):
        for card, spec in B2.items():
            self.assertEqual(len(self._entries(card)), len(spec["entries"]), msg=card)

    def test_each_entry_is_a_trap_trigger_with_the_expected_steps(self):
        for card, spec in B2.items():
            entries = self._entries(card)
            for entry, want in zip(entries, spec["entries"]):
                self.assertEqual(entry.get("kind"), "TRAP", msg=card)
                self.assertEqual(entry.get("trigger"), want["trigger"], msg=card)
                self.assertEqual(entry.get("steps", []), want["steps"], msg=card)

    def test_stays_on_field_is_set_only_where_the_card_stays(self):
        for card, spec in B2.items():
            for entry, want in zip(self._entries(card), spec["entries"]):
                self.assertEqual(bool(entry.get("stays_on_field", False)), want["stays"],
                                 msg=f"{card} {want['trigger']}")

    def test_no_entry_uses_a_key_outside_the_trigger_entry_keys(self):
        allowed = {"cardId", "kind", "trigger", "steps", "stays_on_field"}
        for card in B2:
            for entry in self._entries(card):
                self.assertLessEqual(set(entry), allowed, msg=card)

    def test_needle_wall_flips_on_the_opponents_turn_and_destroys_on_its_standby(self):
        triggers = [e["trigger"] for e in self._entries("NEEDLE_WALL")]
        self.assertEqual(triggers, ["TRAP_ON_OPP_TURN_START", "TRAP_ON_MY_STANDBY"])

    def test_forgotten_temple_filter_is_fish_sea_serpent_aqua(self):
        step = self._entries("FORGOTTEN_TEMPLE_OF_THE_DEEP")[0]["steps"][0]
        self.assertEqual(step["filter"]["types"], ["FISH", "SEA_SERPENT", "AQUA"])
        self.assertNotIn("type", step["filter"])
        self.assertEqual(step["filter"]["level_max"], 4)


class B2RegistryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.text = _read(REGISTRY_INC)
        cls.rows = _registry_rows(cls.text)

    def test_each_card_has_the_expected_registry_rows(self):
        for card, spec in B2.items():
            got = [(event, flags, cond) for (_, _, event, _, flags, cond) in self.rows.get(card, [])]
            self.assertEqual(got, spec["rows"], msg=card)

    def test_every_row_is_a_trap_trigger_with_no_meta(self):
        for card in B2:
            for kind, type_, _, meta, _, _ in self.rows.get(card, []):
                self.assertEqual((kind, type_, meta), ("EFFECT_KIND_TRAP", "EFFECT_TYPE_TRIGGER", "EFFECT_META_NONE"),
                                 msg=card)

    def test_no_opt_flag_on_any_trap_event_row(self):
        for card in B2:
            for _, _, _, _, flags, _ in self.rows.get(card, []):
                self.assertNotIn("EFFECT_FLAG_OPT", flags, msg=card)


class B2GeneratedTableTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.table = _read(TABLE_INC)

    def test_needle_wall_opponent_turn_flip_is_show_text_only(self):
        # Empty steps: the generator adds SHOW_TEXT and END, nothing else (the flip is the trap's resolve).
        self.assertEqual(_script_block(self.table, "NEEDLE_WALL", 0),
                         ["{ EFFECT_SCRIPT_SHOW_TEXT, 0, 0, 0, 0, 0 },", "{ EFFECT_SCRIPT_END, 0, 0, 0, 0, 0 },"])

    def test_face_down_trap_entries_that_stay_do_not_destroy_themselves(self):
        for card in ("ROBBIN_ZOMBIE", "DES_COUNTERBLOW"):
            self.assertNotIn("EFFECT_SCRIPT_SK_DESTROY_SELF", "\n".join(_script_block(self.table, card)), msg=card)

    def test_entries_that_resolve_and_leave_destroy_themselves(self):
        for card in ("DAMAGE_POLARIZER", "ATTACK_AND_RECEIVE", "ROPE_OF_LIFE", "RITE_OF_SPIRIT", "DRAMATIC_RESCUE",
                     "FORGOTTEN_TEMPLE_OF_THE_DEEP"):
            self.assertIn("EFFECT_SCRIPT_SK_DESTROY_SELF", "\n".join(_script_block(self.table, card)), msg=card)

    def test_damage_polarizer_negates_then_draws_for_both(self):
        block = _script_block(self.table, "DAMAGE_POLARIZER")
        self.assertIn("{ EFFECT_SCRIPT_SK_NEGATE, 0, 0, 0, 0, 0 },", block)
        self.assertIn("{ EFFECT_SCRIPT_SK_DRAW, EFFECT_WHO_BOTH, 0, 1, 0, 0 },", block)


class B2RemovedLegacyTests(unittest.TestCase):
    def test_bespoke_files_are_deleted(self):
        for rel in DELETED_FILES:
            self.assertFalse((ROOT / rel).exists(), msg=rel)

    def test_removed_names_are_gone_from_code(self):
        files = _code_files()
        for name in REMOVED_NAMES:
            hits = [str(p.relative_to(ROOT)) for p in files if re.search(rf"\b{name}\b", _read(p))]
            self.assertEqual(hits, [], msg=name)

    def test_card_constants_are_no_longer_named_in_code(self):
        files = _code_files()
        for card in CONSTANTS:
            hits = sorted(str(p.relative_to(ROOT)) for p in files if re.search(rf"\b{card}\b", _read(p)))
            self.assertEqual(hits, [], msg=card)

    def test_turn_start_and_battle_hooks_no_longer_call_the_legacy_bodies(self):
        for rel in ("src_custom/continuous_trap_turn_start.c", "src_custom/duel_main_hooks.c",
                    "src_custom/battle_damage_hooks.c", "src_custom/turn_effect_hooks.c",
                    "src_custom/trap_effect_hooks.c"):
            text = _read(ROOT / rel)
            for word in ("RobbinZombie", "DES_COUNTERBLOW", "DesCounterblow", "NEEDLE_WALL", "NeedleWall",
                         "FORGOTTEN_TEMPLE", "robbin_zombie.h", "des_counterblow.h", "needle_wall.h"):
                self.assertNotIn(word, text, msg=f"{word} in {rel}")

    def test_des_counterblow_direct_damage_call_is_gone_but_berserker_soul_stays(self):
        text = _read(ROOT / "src_custom" / "battle_damage_hooks.c")
        self.assertEqual(text.count("BerserkerSoul_OnDirectDamage("), 2)
        self.assertNotIn("TryApplyDesCounterblowAfterDirectDamage", text)


class B2CardTextTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cards = {c["card_const"]: c for c in json.loads(_read(CARD_MANIFEST))["cards"]}

    def test_popup_1_is_the_new_text(self):
        for card, spec in B2.items():
            self.assertEqual(self.cards[card]["effect_texts"]["popup_1"], spec["new_text"], msg=card)

    def test_each_card_has_only_popup_1(self):
        for card in B2:
            popups = [k for k in self.cards[card]["effect_texts"] if k.startswith("popup_")]
            self.assertEqual(popups, ["popup_1"], msg=card)

    def test_description_pages_are_the_new_text(self):
        for card, spec in B2.items():
            self.assertEqual(self.cards[card]["description"]["pages"], spec["new_text"], msg=card)

    def test_old_effect_sentences_are_gone(self):
        pages = {c: self.cards[c]["description"]["pages"] for c in B2}
        self.assertNotIn("Pyramid of Light", pages["ROBBIN_ZOMBIE"])
        self.assertNotIn("half of the DEF", pages["ROBBIN_ZOMBIE"])
        self.assertNotIn("Roll a six-sided die", pages["NEEDLE_WALL"])
        self.assertNotIn("Necrovalley", pages["RITE_OF_SPIRIT"])
        self.assertNotIn("Umi", pages["FORGOTTEN_TEMPLE_OF_THE_DEEP"])
        self.assertNotIn("End Phase", pages["FORGOTTEN_TEMPLE_OF_THE_DEEP"])
        self.assertNotIn("Attack and Receive card in your Graveyard", pages["ATTACK_AND_RECEIVE"])
        self.assertNotIn("targets an Amazoness", pages["DRAMATIC_RESCUE"])

    def test_the_trap_cards_stay_traps(self):
        for card in B2:
            self.assertEqual(self.cards[card]["type"], "TYPE_TRAP", msg=card)


class B2TallyTests(unittest.TestCase):
    def test_deleted_files_have_no_tally_rows(self):
        tally = _read(TALLY_MD)
        for rel in DELETED_FILES:
            if rel.startswith("src_custom/trap_effects/"):
                self.assertNotIn(rel, tally, msg=rel)

    def test_tally_total_matches_the_rows(self):
        tally = _read(TALLY_MD)
        total = re.search(r"^- `(\d+)` effects$", tally, re.M)
        self.assertIsNotNone(total)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(int(total.group(1)), len(rows))


class B2LayoutTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.layouts = _read(LAYOUTS_C)
        cls.header = _read(LAYOUTS_H)
        cls.scripts = _read(MECH_SCRIPTS)
        cls.table = _read(MECH_TABLE)

    def _body(self, key: str) -> str:
        m = re.search(rf"const struct TimedDuelLayout sScreenshotLayout_{key} APPEND_RODATA = \{{(.*?)\n\}};",
                      self.layouts, re.S)
        self.assertIsNotNone(m, msg=key)
        return m.group(1)

    def test_each_layout_is_defined_declared_and_titled_once(self):
        for key, title in LAYOUT_SYMBOLS.items():
            sym = f"sScreenshotLayout_{key}"
            self.assertEqual(self.layouts.count(f"const struct TimedDuelLayout {sym} APPEND_RODATA"), 1, msg=sym)
            self.assertIn(f"extern const struct TimedDuelLayout {sym};", self.header, msg=sym)
            self.assertIn(f'static const u8 sShot_Title_{key}[] APPEND_RODATA = "{title}";', self.scripts, msg=sym)

    def test_layouts_use_null_text_no_reward_and_turn_two(self):
        for key in LAYOUT_SYMBOLS:
            self.assertTrue(self._body(key).rstrip().endswith("0,\n  2,\n  CARD_NONE,"), msg=key)

    def test_des_counterblow_board_has_the_trap_opposite_a_direct_attacker(self):
        body = self._body("DesCounterblow")
        self.assertIn("{ TD_SET(DES_COUNTERBLOW), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("{ TD_ATK(GRAVEKEEPERS_GUARD)", body)

    def test_damage_polarizer_board_has_the_trap_and_pot_of_greed_in_hand(self):
        body = self._body("DamagePolarizer")
        self.assertIn("{ TD_SET(DAMAGE_POLARIZER), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },", body)
        self.assertIn("{ TD_FACEUP(POT_OF_GREED), TD_EMPTY", body)

    def test_table_entries_are_index_sixteen_and_seventeen(self):
        # --layout N is the table index + 1: Des Counterblow is --layout 17, Damage Polarizer is --layout 18.
        # S3b appends Raigeki Break at index 18 (--layout 19); test_effect_skeleton_costs.py checks that entry.
        names = re.findall(r"MECHANICS_TUTORIAL_ENTRY\((\w+),", self.table)
        self.assertEqual(names[16], "sScreenshotLayout_DesCounterblow")
        self.assertEqual(names[17], "sScreenshotLayout_DamagePolarizer")
        self.assertEqual(len(names), 69)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 and 56 (was 54). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38). B1 appends Dragon's Mirror (--layout 37). C4b appends MST (--layout 35) and Kaibaman (--layout 36). S8 appends Tornado Bird (--layout 34). S7b appends Wild Nature's Release (--layout 33). S7a appends White-Horned Dragon (--layout 32). S6b appends Paladin of White Dragon (--layout 31). S6a appends Gravity Bind (--layout 29) and Mirror Wall (--layout 30). S5b appends Limiter Removal (--layout 28). S5a appends Ring of Destruction (--layout 27). B3a appends Dark Dust Spirit (--layout 20); B3b Royal Magical Library (--layout 21); S4a two more; S4b two more; B4 one more
        for key in LAYOUT_SYMBOLS:
            m = re.search(rf"MECHANICS_TUTORIAL_ENTRY\(sScreenshotLayout_{key},[^)]*\)", self.table)
            self.assertIsNotNone(m, msg=key)
            self.assertTrue(m.group(0).endswith("NULL, NULL, CARD_NONE)"), msg=key)


if __name__ == "__main__":
    unittest.main()
