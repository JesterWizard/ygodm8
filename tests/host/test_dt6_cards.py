"""DT6 (the designer decision "make the cards match their text"). Two token cards are added (REPTILIANNE_TOKEN, WICKED_TOKEN; ids
appended after THE_AGENT_OF_MYSTERU_EARTH). REPTILIANNE_SPAWN is converted to skeleton rows: a GY banish pick (exact 1) and an SK_TOKEN
of 2 with the new "all_or_nothing" flag (EFFECT_TOKEN_ALL_OR_NOTHING in a1: the row needs 2 empty zones, else nothing is summoned).
Its legacy file is deleted. Layouts 693 to 695 are the Reptilianne proofs (src_custom/debug/debug_menu_screenshot_layouts.c, the DT6 block)."""

import json
import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "tools" / "card_data_manifest.json"
MANIFEST_SCRIPTS = ROOT / "tools" / "effect_scripts_manifest.json"
ERA = ROOT / "documentation" / "card_streamlining" / "era_classification.json"
KEEP = ROOT / "tools" / "custom_card_keep_list.json"
CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
TABLE_INC = ROOT / "src_custom" / "generated" / "effect_scripts_table.inc"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
LEGACY_SPAWN = ROOT / "src_custom" / "spell_effects" / "reptilianne_spawn.c"
LEGACY_SOUL_LEVY = (ROOT / "src_custom" / "trap_effects" / "soul_levy.c", ROOT / "include" / "soul_levy.h")
UNIQUE_C = ROOT / "src_custom" / "effect_system" / "effect_unique.c"
UNIQUE_H = ROOT / "include" / "effect_unique.h"
EVENTS_C = ROOT / "src_custom" / "effect_system" / "effect_events.c"
TRIGGERS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c"
RAM_S = ROOT / "asm" / "ram_map_ewram.s"
DT6_LAYOUTS = ("DT6RepSpawn", "DT6RepSpawnFull", "DT6RepSpawnNoMon", "DT6Statue", "DT6StatueUp",
               "DT6SoulAiSS", "DT6SoulAiNS", "DT6SoulSecond", "DT6SoulAiSet", "DT6SoulAiSetCtl", "DT6SoulPlaceCtl",
               "DT6SoulBatch", "DT6SoulBatchCtl")


def _read(path):
    return path.read_text(encoding="utf-8")


def _manifest_card(const):
    matches = [c for c in json.loads(_read(MANIFEST))["cards"] if c["card_const"] == const]
    assert len(matches) == 1, const
    return matches[0]


def _rows(card_id):
    rows = []
    for line in _read(MANIFEST_SCRIPTS).split("\n"):
        if f'"cardId": "{card_id}"' in line:
            try:
                rows.append(json.loads(line.strip().rstrip(",")))
            except json.JSONDecodeError:
                continue
    return rows


class TokenCards(unittest.TestCase):
    def test_reptilianne_token_stats(self):
        c = _manifest_card("REPTILIANNE_TOKEN")
        self.assertEqual((c["atk"], c["def"], c["level"]), (0, 0, 1))
        self.assertEqual((c["attribute"], c["type"], c["color"]), ("ATTRIBUTE_EARTH", "TYPE_REPTILE", "NORMAL_CARD"))
        self.assertEqual(c["cost"], 0)  # the MOON_TOKEN flags: NORMAL_CARD, cost 0, era NO_TCG

    def test_wicked_token_stats(self):
        c = _manifest_card("WICKED_TOKEN")
        self.assertEqual((c["atk"], c["def"], c["level"]), (1000, 1000, 4))
        self.assertEqual((c["attribute"], c["type"], c["color"]), ("ATTRIBUTE_SHADOW", "TYPE_FIEND", "NORMAL_CARD"))
        self.assertEqual(c["cost"], 0)

    def test_ids_are_appended(self):
        text = _read(CARD_IDS_H)
        self.assertIn("#define REPTILIANNE_TOKEN                        0x0828", text)
        self.assertIn("#define WICKED_TOKEN                             0x0829", text)
        self.assertIn("#define NUM_TOTAL_CARDS                         0x082A", text)

    def test_token_eras_and_keep_list(self):
        era = {r["const"]: r for r in json.loads(_read(ERA))}
        self.assertEqual(era["REPTILIANNE_TOKEN"]["era"], "NO_TCG")
        self.assertEqual(era["WICKED_TOKEN"]["era"], "NO_TCG")
        keep = json.loads(_read(KEEP))
        self.assertIn("REPTILIANNE_TOKEN", keep["keep_consts"])
        self.assertIn("WICKED_TOKEN", keep["keep_consts"])
        self.assertEqual(keep["counts"]["custom_total"], len(keep["keep_consts"]))


class ReptilianneSpawnRows(unittest.TestCase):
    def test_one_spell_row_with_the_approved_steps(self):
        rows = _rows("REPTILIANNE_SPAWN")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["kind"], row["trigger"]), ("SPELL", "ACTIVATE"))
        banish, token = row["steps"]
        self.assertEqual(banish, {"op": "SK_BANISH", "who": "SELF", "zone": "GRAVEYARD", "count": 1, "pick": True,
                                  "exact": True, "filter": {"card_kind": "MONSTER", "name_contains": "Reptilianne"}})
        self.assertEqual(token, {"op": "SK_TOKEN", "who": "SELF", "count": 2, "token": "REPTILIANNE_TOKEN",
                                 "position": "DEFENSE", "all_or_nothing": True})

    def test_engine_flag_and_gate(self):
        self.assertIn("#define EFFECT_TOKEN_ALL_OR_NOTHING 0x40", _read(SKELETON_H))
        ops = _read(OPS_C)
        self.assertIn("step->a1 & EFFECT_TOKEN_ALL_OR_NOTHING", ops)
        self.assertIn("NumEmptyZonesInRow(gTurnZones[MonsterRowOf(duelist)]) < step->a2", ops)

    def test_table_row_encodes_the_flag(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_TOKEN, EFFECT_WHO_SELF, (EFFECT_POS_DEFENSE | EFFECT_TOKEN_ALL_OR_NOTHING), 2, 2088, 0 },",
                      table)
        self.assertIn("{ EFFECT_SCRIPT_SK_BANISH, EFFECT_WHO_SELF, (EFFECT_ZONE_GRAVEYARD | EFFECT_STEP_PICK), 1, EFFECT_STEP_EXACT, 11 },",
                      table)

    def test_legacy_file_is_gone(self):
        self.assertFalse(LEGACY_SPAWN.exists())


class StatueOfTheWickedRow(unittest.TestCase):
    def test_one_trap_row_on_its_own_destruction(self):
        rows = _rows("STATUE_OF_THE_WICKED")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["kind"], row["trigger"]), ("TRAP", "ON_SENT_TO_GY"))
        self.assertEqual({k: row[k] for k in ("from", "cause", "was_face_down")},
                         {"from": "FIELD", "cause": "DESTROYED", "was_face_down": True})
        self.assertEqual(row["steps"], [{"op": "SK_TOKEN", "who": "SELF", "count": 1, "token": "WICKED_TOKEN",
                                         "position": "ATTACK"}])

    def test_engine_face_down_bit(self):
        events = _read(ROOT / "include" / "effect_events.h")
        self.assertIn("#define EFFECT_EVENT_SENT_WAS_FACE_DOWN 0x80", events)
        self.assertIn("#define EFFECT_SENT_WAS_FACE_DOWN_ROW   0x80", events)
        emit = _read(ROOT / "src_custom" / "effect_system" / "effect_events.c")
        self.assertIn("if (!zone->isFaceUp)\n        ev.flags |= EFFECT_EVENT_SENT_WAS_FACE_DOWN;", emit)
        trig = _read(ROOT / "src_custom" / "effect_system" / "effect_skeleton_triggers.c")
        self.assertIn("(mode & EFFECT_SENT_WAS_FACE_DOWN_ROW) && !(ev->flags & EFFECT_EVENT_SENT_WAS_FACE_DOWN)", trig)

    def test_table_row_has_the_face_down_summon_mode(self):
        table = _read(TABLE_INC)
        self.assertIn("{ EFFECT_SCRIPT_SK_TOKEN, EFFECT_WHO_SELF, EFFECT_POS_ATTACK, 1, 2089, 0 },", table)
        self.assertIn("    STATUE_OF_THE_WICKED,\n    EFFECT_KIND_TRAP,\n    EFFECT_TYPE_TRIGGER,\n    EFFECT_EVENT_ON_SENT_TO_GY,", _read(ROOT / "src_custom" / "generated" / "effect_registry.inc"))


class SoulLevyRows(unittest.TestCase):
    def test_one_continuous_trap_row(self):
        rows = _rows("SOUL_LEVY")
        self.assertEqual(len(rows), 1)
        row = rows[0]
        self.assertEqual((row["kind"], row["trigger"], row["summon_mode"]), ("TRAP", "TRAP_ON_OPP_SUMMON", "SPECIAL"))
        self.assertTrue(row["stays_on_field"])
        self.assertEqual(row["steps"], [{"op": "SK_MILL", "who": "OPP", "count": 3}])

    def test_legacy_is_gone(self):
        for path in LEGACY_SOUL_LEVY:
            self.assertFalse(path.exists(), path)
        self.assertNotIn("Cond_SoulLevyOnSummon", _read(MANIFEST_SCRIPTS))
        self.assertNotIn("TryActivateSOUL_LEVYOnOpponentTurnStart", _read(ROOT / "src_custom" / "continuous_trap_turn_start.c"))

    def test_guard_and_table(self):
        triggers = _read(TRIGGERS_C)
        self.assertIn("u8 EffectCond_SkelTrapOppSummon(struct EffectCtx *ctx)", triggers)
        self.assertIn("if (EffectEvent_IsSummonBatchFollower())", triggers)
        self.assertIn("EffectUnique_FixedBackrowCopies(fixedOwner, owner) > 1", triggers)
        table = _read(TABLE_INC)
        self.assertIn("static const struct EffectScriptStep sSOUL_LEVYSteps", table)
        self.assertIn("{ EFFECT_SCRIPT_SK_MILL, EFFECT_WHO_OPP, 0, 3, 0, 0 },", table)
        self.assertIn("EffectCond_SkelTrapOppSummon", _read(ROOT / "src_custom" / "generated" / "effect_registry.inc"))

    def test_batch_flag_is_ram_mapped(self):
        self.assertIn("_kernel_malloc_ewram gSummonBatchFollower, 1", _read(RAM_S))
        self.assertIn("extern u8 gSummonBatchFollower;", _read(EVENTS_C))
        ops = _read(OPS_C)
        self.assertIn("EffectEvent_SetSummonBatchFollower(i > 0);", ops)
        self.assertIn("EffectEvent_SetSummonBatchFollower(FALSE);", ops)


class UniqueOnField(unittest.TestCase):
    def test_helper_names_soul_levy_only_and_is_used_at_each_placement(self):
        self.assertTrue(UNIQUE_H.is_file())
        src = _read(UNIQUE_C)
        self.assertIn("return cardId == SOUL_LEVY;", src)
        self.assertIn("EffectUnique_BlocksPlacement(DUEL_PLAYER, gSelectedCard.id)", _read(ROOT / "src_custom" / "code_8043EF4_hooks.c"))
        self.assertIn("EffectUnique_AiSetBlocked(i)", _read(ROOT / "src_custom" / "ai_hooks.c"))
        self.assertIn("EffectUnique_BlocksPlacement(fixedDuelist, cardId)", _read(OPS_C))


class ExcludeTokenAndBatchFiles(unittest.TestCase):
    def test_exclude_token_matches_every_token_card(self):
        ops = _read(OPS_C)
        self.assertIn("(cardId == MOON_TOKEN || cardId == REPTILIANNE_TOKEN || cardId == WICKED_TOKEN)", ops)


class StatueProofs(unittest.TestCase):
    def test_layout_names_are_in_the_table(self):
        self.assertIn("sScreenshotLayout_DT6Statue", _read(LAYOUTS_C))

class Dt6Layouts(unittest.TestCase):
    def test_layouts_declared_and_in_the_table(self):
        layouts = _read(LAYOUTS_C)
        mech = _read(MECH_TABLE)
        for name in DT6_LAYOUTS:
            self.assertIn(f"const struct TimedDuelLayout sScreenshotLayout_{name} APPEND_RODATA", layouts, name)
            self.assertIn(f"MECHANICS_TUTORIAL_ENTRY(sScreenshotLayout_{name}, ", mech, name)


if __name__ == "__main__":
    unittest.main()
