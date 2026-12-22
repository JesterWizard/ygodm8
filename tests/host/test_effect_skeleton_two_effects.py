"""Two skeleton entries on one card: distinct step arrays, one registry row per effect, per-effect OPT.

A card may carry up to two "scripts" entries with a "trigger" (for example an IGNITION plus a
PERMANENT). The first entry keeps s<CARD>Steps, the second is s<CARD>_2Steps. The OPT mark is keyed
by script entry, not by card id. No real card has two entries yet, so the committed generated
files must still match the manifest byte for byte.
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
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
REGISTRY_INC = ROOT / "src_custom" / "generated" / "effect_registry.inc"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()

CARD = "BLUE_EYES_WHITE_DRAGON"


def _draw(who="SELF"):
    return [{"op": "SK_DRAW", "who": who, "count": 1}]


def _pair():
    """An IGNITION plus a PERMANENT on one card."""
    return [
        {"cardId": CARD, "trigger": "IGNITION", "steps": _draw()},
        {"cardId": CARD, "trigger": "PERMANENT", "steps": _draw("OPP")},
    ]


def _two_effect_rows():
    rows, _ = GEN.build_registry_rows({"scripts": _pair(), "effects": []})
    return [r for r in rows if r.card == CARD]


class TestTwoEntryRendering(unittest.TestCase):
    def test_second_entry_gets_its_own_step_array(self):
        text = GEN.render_scripts_table(_pair(), "test pair")
        self.assertIn(f"static const struct EffectScriptStep s{CARD}Steps[]", text)
        self.assertIn(f"static const struct EffectScriptStep s{CARD}_2Steps[]", text)
        self.assertIn(f"    ARRAY_COUNT(s{CARD}Steps),", text)
        self.assertIn(f"    ARRAY_COUNT(s{CARD}_2Steps),", text)
        self.assertIn(f"    s{CARD}_2Steps,", text)

    def test_two_entries_give_two_registry_rows_on_distinct_scripts(self):
        rows = _two_effect_rows()
        self.assertEqual(len(rows), 2)
        self.assertEqual(sorted(r.script_index for r in rows), [0, 1])
        self.assertEqual(sorted(r.kind for r in rows),
                         ["EFFECT_KIND_ACTIVATED", "EFFECT_KIND_PERMANENT"])

    def test_steps_symbol_numbering(self):
        self.assertEqual(GEN.steps_symbol("ABC", 0), "sABCSteps")
        self.assertEqual(GEN.steps_symbol("ABC", 1), "sABC_2Steps")
        self.assertEqual(GEN.steps_symbol("ABC", 2), "sABC_3Steps")

    def test_symbols_are_numbered_per_card_in_manifest_order(self):
        scripts = [
            {"cardId": "ZZ", "trigger": "IGNITION", "steps": _draw()},
            {"cardId": "YY", "trigger": "ON_SUMMON", "kind": "SPELL", "steps": _draw()},
            {"cardId": "ZZ", "trigger": "PERMANENT", "steps": _draw()},
        ]
        self.assertEqual(GEN.steps_symbols(scripts), ["sZZSteps", "sYYSteps", "sZZ_2Steps"])

    def test_symbol_clash_between_card_ids_is_rejected(self):
        # Card "ZZ" with two entries names its second array sZZ_2Steps, which card "ZZ_2" already uses.
        scripts = [
            {"cardId": "ZZ_2", "trigger": "ON_SUMMON", "kind": "SPELL", "steps": _draw()},
            {"cardId": "ZZ", "trigger": "IGNITION", "steps": _draw()},
            {"cardId": "ZZ", "trigger": "PERMANENT", "steps": _draw()},
        ]
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table(scripts, "clash")
        self.assertIn("step array sZZ_2Steps", str(ctx.exception))

    def test_plain_entry_and_trigger_with_different_kinds_render(self):
        plain = {"cardId": CARD, "kind": "SPELL",
                 "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}, {"op": "END"}]}
        trig = {"cardId": CARD, "trigger": "PERMANENT", "steps": _draw()}
        text = GEN.render_scripts_table([plain, trig], "plain plus trigger")
        self.assertIn(f"s{CARD}_2Steps[]", text)


class TestTwoEntryRejections(unittest.TestCase):
    def assertRejects(self, scripts, fragment):
        with self.assertRaises(SystemExit) as ctx:
            GEN.render_scripts_table(scripts, "test two effects")
            GEN.build_registry_rows({"scripts": scripts, "effects": []})
        self.assertIn(fragment, str(ctx.exception))
        self.assertIn(CARD, str(ctx.exception))

    def test_more_than_two_trigger_entries(self):
        # PG30: three trigger entries are allowed (Tornado Wall, Morale Boost); a fourth is refused.
        scripts = _pair() + [{"cardId": CARD, "trigger": "ON_SUMMON", "steps": _draw()},
                             {"cardId": CARD, "trigger": "ON_ATTACKED", "steps": _draw()}]
        self.assertRejects(scripts, "at most 3")

    def test_two_ignitions_are_rejected(self):
        scripts = [{"cardId": CARD, "trigger": "IGNITION", "steps": _draw()},
                   {"cardId": CARD, "trigger": "IGNITION", "steps": _draw("OPP")}]
        self.assertRejects(scripts, "two player-activated entries (IGNITION and IGNITION)")

    def test_two_activates_are_rejected(self):
        scripts = [{"cardId": CARD, "trigger": "ACTIVATE", "kind": "SPELL", "steps": _draw()},
                   {"cardId": CARD, "trigger": "ACTIVATE", "kind": "SPELL", "steps": _draw("OPP")}]
        self.assertRejects(scripts, "two player-activated entries (ACTIVATE and ACTIVATE)")

    def test_exact_duplicate_trigger_is_rejected(self):
        scripts = [{"cardId": CARD, "trigger": "ON_SUMMON", "steps": _draw()},
                   {"cardId": CARD, "trigger": "ON_SUMMON", "steps": _draw("OPP")}]
        self.assertRejects(scripts, "two entries with trigger ON_SUMMON")

    def test_on_destroyed_with_on_battle_destroyed_is_rejected(self):
        scripts = [{"cardId": CARD, "trigger": "ON_DESTROYED", "kind": "SPELL", "steps": _draw()},
                   {"cardId": CARD, "trigger": "ON_BATTLE_DESTROYED", "kind": "SPELL", "steps": _draw("OPP")}]
        self.assertRejects(scripts, "ON_DESTROYED already covers battle destruction")

    def test_plain_and_trigger_with_the_same_kind_is_rejected(self):
        plain = {"cardId": CARD, "kind": "SPELL",
                 "steps": [{"op": "SK_DRAW", "who": "SELF", "count": 1}, {"op": "END"}]}
        trig = {"cardId": CARD, "trigger": "ACTIVATE", "kind": "SPELL", "steps": _draw()}
        self.assertRejects([plain, trig], "their kinds must differ")

    def test_two_different_triggers_on_one_card_are_allowed(self):
        scripts = [{"cardId": CARD, "trigger": "ON_STANDBY", "kind": "SPELL", "steps": _draw()},
                   {"cardId": CARD, "trigger": "ON_END_PHASE", "kind": "SPELL", "steps": _draw()}]
        rows, _ = GEN.build_registry_rows({"scripts": scripts, "effects": []})
        self.assertEqual(len([r for r in rows if r.card == CARD]), 2)


class TestOptKeyedPerEffect(unittest.TestCase):
    def setUp(self):
        self.text = EFFECT_C.read_text(encoding="utf-8")

    def test_helper_keys_script_rows_by_entry_index(self):
        self.assertIn("static u16 EffectOptKey(const struct Effect *e)", self.text)
        self.assertIn("(e->scriptIndex != EFFECT_SCRIPT_INDEX_NONE) ? (u16)(0x8000 | e->scriptIndex) : e->cardId",
                      self.text)

    def test_both_opt_places_use_the_helper(self):
        self.assertIn("EffectOpt_IsUsed(EffectOptKey(e))", self.text)
        self.assertIn("EffectOpt_MarkUsed(EffectOptKey(e))", self.text)

    def test_no_card_id_opt_call_left_in_the_pipeline(self):
        self.assertNotIn("EffectOpt_IsUsed(e->cardId)", self.text)
        self.assertNotIn("EffectOpt_MarkUsed(e->cardId)", self.text)
        # 2 in the single-row pipeline, 2 in RunPerCopyRow (per-copy turn rows: OPT checked once before the loop, marked once after).
        self.assertEqual(len(re.findall(r"EffectOpt_(?:IsUsed|MarkUsed)\(EffectOptKey\(e\)\)", self.text)), 4)


class TestRealManifestUnchanged(unittest.TestCase):
    def test_table_renders_byte_identical(self):
        data = json.loads(MANIFEST.read_text(encoding="utf-8"))
        text = GEN.render_scripts_table(data["scripts"], str(MANIFEST.relative_to(ROOT)))
        self.assertEqual(text, TABLE_INC.read_text(encoding="utf-8"))

    def test_registry_renders_byte_identical(self):
        self.assertEqual(GEN.render_registry(MANIFEST), REGISTRY_INC.read_text(encoding="utf-8"))

    def test_only_breaker_and_nightmare_wheel_have_two_entries(self):
        # Breaker the Magical Warrior: ON_SUMMON (counter) plus IGNITION (remove counter, destroy).
        # Nightmare Wheel: ACTIVATE (bind a monster) plus ON_STANDBY (500 damage).
        # Batch B2 adds Needle Wall: TRAP_ON_OPP_TURN_START (flip face-up) plus TRAP_ON_MY_STANDBY (destroy).
        data = json.loads(MANIFEST.read_text(encoding="utf-8"))
        ids = [s["cardId"] for s in data["scripts"]]
        dupes = {i for i in ids if ids.count(i) > 1}
        # Batch B3b adds Burning Land (ON_STANDBY + ON_END_PHASE), Mask of the Accursed (bind + Standby),
        # Royal Magical Library and the two Skilled Magicians (counter + IGNITION).
        # Batch B4 adds Silent Magician LV4 (ON_ANY_SPELL counter plus ON_STANDBY evolve).
        # PG6 adds Solemn Wishes (ACTIVATE plus TRAP_ON_MY_DRAW) and Appropriate (two TRAP_ON_OPP_DRAW copies).
        self.assertEqual(dupes, {"BREAKER_THE_MAGICAL_WARRIOR", "NIGHTMARE_WHEEL", "NEEDLE_WALL", "BOTTOMLESS_SHIFTING_SAND",
                                 # DT8a: Turbo Booster (HAND_IGNITION Special Summon plus IGNITION Tribute and destroy; the one allowed pair)
                                 "TURBO_BOOSTER",
                                 # INF7: Victoria (IGNITION plus the RULE grant) and Substitoad (IGNITION plus the RULE grant)
                                 "VICTORIA", "SUBSTITOAD",
                                 # INF9: Captain Gold (HAND_IGNITION search plus the PERMANENT destroy) and Morphtronic Bind (flip plus RULE)
                                 "ELEMENTAL_HERO_CAPTAIN_GOLD", "MORPHTRONIC_BIND",
                                 # INF18: Zeradias (HAND_IGNITION search plus the PERMANENT destroy)
                                 "ZERADIAS_HERALD_OF_HEAVEN",
                                 # INF24: Colossal Fighter (PERMANENT ATK row plus ON_BATTLE_DESTROYED GY pick)
                                 "COLOSSAL_FIGHTER",
                                 # DT7: Dark Magician the Magician of Black Magic and of Black Chaos (HAND_IGNITION Special Summon plus the ON_SENT_TO_GY revive)
                                 "DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_MAGIC", "DARK_MAGICIAN_THE_MAGICIAN_OF_BLACK_CHAOS",
                                 # DT1: Neo Space Connector (ON_SUMMON optional row plus IGNITION)
                                 "NEO_SPACE_CONNECTOR",
                                 # DT5: Arcana Force XIX - The Sun (HAND_IGNITION Special Summon plus ON_SUMMON coin)
                                 "ARCANA_FORCE_XIX_THE_SUN",
                                 # INF19: Elemental HERO Knospe (ON_BATTLE_DAMAGE stat step plus the RULE CANNOT_BE_ATTACKED / DIRECT_ATTACK)
                                 "ELEMENTAL_HERO_KNOSPE",
                                 # INF19: Elemental HERO Poison Rose (ON_BATTLE_DAMAGE stat step plus the RULE MUST_BE_ATTACKED)
                                 "ELEMENTAL_HERO_POISON_ROSE",
                                 # INF19: Court of Justice (ACTIVATE stays_on_field plus SPELL_IGNITION, the Valhalla shape)
                                 "COURT_OF_JUSTICE",
                                 # INF20: Evil HERO Inferno Wing (RULE PIERCING plus the ON_BATTLE_DESTROYS burn)
                                 "EVIL_HERO_INFERNO_WING",
                                 # INF19: Elemental HERO Bubbleman (HAND_IGNITION Special Summon plus the ON_SUMMON draw)
                                 "ELEMENTAL_HERO_BUBBLEMAN",
                                 # INF10: Evil HERO Adusted Gold (HAND_IGNITION search plus the RULE CANNOT_ATTACK while)
                                 "EVIL_HERO_ADUSTED_GOLD",
                                 # INF11: Backfire (TRAP_ON_OPP_TURN_START flip plus TRAP_ON_CARD_SENT_TO_GY)
                                 "BACKFIRE",
                                 # INF8: Brave Neos (PERMANENT scan plus the ON_BATTLE_DESTROYS search)
                                 "ELEMENTAL_HERO_BRAVE_NEOS",
                                 # INF4: The A. Forces (ACTIVATE stays_on_field and the PERMANENT ATK scan)
                                 "THE_A_FORCES",
                                 # B2: Aromage Cananga (PERMANENT stat clause plus ON_LP_GAIN) and Aromage Bergamot (RULE grant plus ON_LP_GAIN)
                                 "AROMAGE_CANANGA", "AROMAGE_BERGAMOT",
                                 # PG43: Imperial Order (RULE, the activation row and the Standby upkeep)
                                 "IMPERIAL_ORDER",
                                 # PG44: Pandemonium (RULE, the activation row and the ON_ANY_SENT_TO_GY search: three entries)
                                 # GB2: Retiari, Sagittarii (ON_SUMMON plus the tag-out), Dimacari (RULE plus the tag-out), Alexander (RULE plus the tag-out)
                                 "GLADIATOR_BEAST_RETIARI", "GLADIATOR_BEAST_SAGITTARII", "GLADIATOR_BEAST_DIMACARI", "GLADIATOR_BEAST_ALEXANDER",
                                 "PANDEMONIUM",
                                 # PG37: Armed Dragon LV5 (IGNITION plus ON_END_PHASE) and Horus LV4 (RULE plus ON_END_PHASE)
                                 "ARMED_DRAGON_LV5", "HORUS_THE_BLACK_FLAME_DRAGON_LV4",
                                 "SOLEMN_WISHES", "APPROPRIATE",
                                 # PG35: Call of the Mummy (ACTIVATE stays_on_field, SPELL_IGNITION)
                                 "CALL_OF_THE_MUMMY",
                                 # E2: Wetlands (ACTIVATE stays_on_field, PERMANENT), Valhalla and Waterhazard (ACTIVATE, SPELL_IGNITION)
                                 "WETLANDS", "VALHALLA_HALL_OF_THE_FALLEN", "WATERHAZARD",
                                 # PG32: Mask of Dispel (ACTIVATE, ON_STANDBY, PERMANENT) and Kaiser Colosseum (ACTIVATE, RULE)
                                 "MASK_OF_DISPEL", "KAISER_COLOSSEUM",
                                 # INF16: Power Filter (ACTIVATE stays_on_field plus the RULE SS_BLOCK_ATK_MAX param 1000)
                                 "POWER_FILTER",
                                 # INF16: Evil HERO Infernal Sniper (RULE CANNOT_BE_DESTROYED_BY_SPELLS plus the ON_STANDBY burn)
                                 "EVIL_HERO_INFERNAL_SNIPER",
                                 # PG28: Vampire Baby (ON_BATTLE_DESTROYS note plus ON_END_OF_BATTLE_PHASE summon)
                                 "VAMPIRE_BABY",
                                 # GB1: Laquari and Hoplomus (PERMANENT stat plus the tag-out), Murmillo, Bestiari and Equeste (ON_SUMMON plus the tag-out)
                                 "GLADIATOR_BEAST_LAQUARI", "GLADIATOR_BEAST_HOPLOMUS", "GLADIATOR_BEAST_MURMILLO",
                                 "GLADIATOR_BEAST_BESTIARI", "GLADIATOR_BEAST_EQUESTE",
                                 # PG29: Weapon Change (ACTIVATE placement plus the optional ON_STANDBY swap)
                                 "WEAPON_CHANGE",
                                 # PG31: Wave-Motion Cannon (ACTIVATE placement, ON_STANDBY counter, SPELL_IGNITION fire): three entries
                                 "WAVE_MOTION_CANNON",
                                 # PG30: Tornado Wall (TRAP_ON_OPP_TURN_START, RULE, PERMANENT) and Morale Boost (ACTIVATE, ON_ANY_EQUIP,
                                 # ON_ANY_EQUIP_LEAVE): three entries each
                                 "TORNADO_WALL", "MORALE_BOOST",
                                 # PG13: Precious Cards From Beyond (ACTIVATE plus ON_MY_SUMMON)
                                 "PRECIOUS_CARDS_FROM_BEYOND",
                                 # PG21: Ectoplasmer (ACTIVATE stay-on-field plus ON_END_PHASE "turn": "BOTH")
                                 "ECTOPLASMER",
                                 # PG24: Stealth Bird (IGNITION plus ON_FLIP "flip_summon"), Berserk Gorilla (RULE plus PERMANENT),
                                 # Yata-Garasu (ON_BATTLE_DAMAGE plus ON_END_PHASE)
                                 "STEALTH_BIRD", "BERSERK_GORILLA", "YATA_GARASU",
                                 "BURNING_LAND", "MASK_OF_THE_ACCURSED", "ROYAL_MAGICAL_LIBRARY",
                                 "SKILLED_DARK_MAGICIAN", "SKILLED_WHITE_MAGICIAN", "SILENT_MAGICIAN_LV4",
                                 "MARSHMALLON",
                                 # G10: Ancient Gear Tank (ON_DESTROYED burn plus a stays-on-field ACTIVATE)
                                 "ANCIENT_GEAR_TANK",
                                 # LPG1: Dark Room of Nightmare (stays-on-field ACTIVATE plus ON_EFFECT_DAMAGE)
                                 "DARK_ROOM_OF_NIGHTMARE",
                                 # G3: Legendary Flame Lord (counter + IGNITION), Magical Marionette (counter + IGNITION),
                                 # Chainsaw Insect (ON_ATTACK_DECLARED + ON_ATTACKED)
                                 "LEGENDARY_FLAME_LORD", "MAGICAL_MARIONETTE", "CHAINSAW_INSECT",
                                 # PG10: United We Stand and Mage Power (stays-on-field ACTIVATE equip plus PERMANENT stat row)
                                 "UNITED_WE_STAND", "MAGE_POWER",
                                 # INF7: Reaper Scythe - Dreadscythe (stays-on-field ACTIVATE equip plus PERMANENT stat row)
                                 "REAPER_SCYTHE_DREADSCYTHE",
                                 "METEORAIN", "WALL_OF_REVEALING_LIGHT"})  # S6b: ON_ATTACKED plus its battle-indestructible RULE


if __name__ == "__main__":
    unittest.main()
