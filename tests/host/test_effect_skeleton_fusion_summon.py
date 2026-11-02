"""SK_FUSION_SUMMON: a Spell Fusion Summons from a manifest entry. The op is the shared Fusion block (effect_skeleton_fusion.c,
fusion_duel.c): the materials come from the zones named in "from", the recipes from FusionDuel_BuildFeasibleRecipeIndices, the
player's list is cut by the Extra Deck gate that Polymerization uses (FusionDuel_FilterIndicesByExtraDeck), and the execute is
Polymerization's (SEND) or Miracle Fusion's (BANISH). One pilot: DRAGONS_MIRROR (BANISH, from FIELD and GRAVEYARD, a Dragon filter).

The C runtime is not run on the host. These tests check the generator (its accepted shapes, its rejections, the self-check),
the generated table row of the pilot, the header enum (appended last), the C wiring, the shared Extra Deck helper, the removed
legacy Dragon's Mirror, the tally, the screenshot layout and the docs.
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
SCRIPTS_H = ROOT / "include" / "effect_scripts.h"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
FUSION_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_fusion.c"
FUSION_DUEL_C = ROOT / "src_custom" / "fusion_duel.c"
FUSION_DUEL_H = ROOT / "include" / "fusion_duel.h"
POLYMERIZATION_C = ROOT / "src_custom" / "spell_effects" / "polymerization.c"
DRAGONS_MIRROR_C = ROOT / "src_custom" / "spell_effects" / "dragons_mirror.c"
DISPATCH_CASES = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_cases.inc"
DISPATCH_DECLS = ROOT / "src_custom" / "generated" / "spell_effect_dispatch_decls.inc"
TALLY_MD = ROOT / "src_custom" / "card_effect_tally.md"
LAYOUT_H = ROOT / "include" / "debug_menu_screenshot_layouts.h"
LAYOUT_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECHANICS_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
MECHANICS_TITLES = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_scripts.inc"
EFFECT_DOC = ROOT / "documentation" / "effect-data-system.md"
SKILL_MD = ROOT / ".agents" / "skills" / "add-card-effect-skeleton" / "SKILL.md"

PILOT_ROW = ("{ EFFECT_SCRIPT_SK_FUSION_SUMMON, 0, (EFFECT_FUSION_FROM_FIELD | EFFECT_FUSION_FROM_GRAVEYARD), 0, "
             "EFFECT_FUSION_BANISH, ")
PILOT_STEP = {"op": "SK_FUSION_SUMMON", "from": ["FIELD", "GRAVEYARD"], "materials": "BANISH",
              "filter": {"card_kind": "MONSTER", "type": "DRAGON"}}


def _load_generator():
    spec = importlib.util.spec_from_file_location("generate_effect_scripts", GENERATOR)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


GEN = _load_generator()


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _entry(step: dict, **over) -> dict:
    entry = {"cardId": "DRAGONS_MIRROR", "kind": "SPELL", "trigger": "ACTIVATE", "steps": [step]}
    entry.update(over)
    return entry


def _steps_block(text: str, symbol: str) -> list[str]:
    lines = text.splitlines()
    head = f"static const struct EffectScriptStep {symbol}[] __attribute__((section(\".text\"))) = {{"
    start = lines.index(head)
    end = lines.index("};", start)
    return lines[start + 1:end]


class FusionSummonGeneratorTests(unittest.TestCase):
    def test_pilot_entry_is_the_nineteenth_from_last_script_and_has_no_comment(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        last = scripts[-118]  # IV1 inserts Arcana Force IV before the Chaos Ruler entry (one more script; was -117). TS2 appends Moister Creature and Celestia (two more; was -115). SD2 appends Milus Radiant and Muka Muka (two more; was -113). C1b appends Dark Magician Knight and Mobius (two more after the C1a pair; was -111). C1a appends Giant Rat and Peten (two more after the NL2 pair; was -109). NL2 appends Sangan and Witch of the Black Forest (two more after the GY_IGNITION trio; was -107). GY_IGNITION appends Malicious, Mezuki and Necrom (three more script entries at the end; was -104). GY1 appends DARKLORD_MARIE (one more script entry at the end; was -103). STG1 appends four ON_SENT_TO_GY rows after the old -96 position. LPG1 appends FIRE_PRINCESS and DARK_ROOM_OF_NIGHTMARE (two more entries; three rows) after the old last entry. POS1 appends BOOK_OF_MOON, BOOK_OF_TAIYOU and THE_EXECUTOR_OF_THE_UNDERWORLD_PLUTO (three more after the old last entry, RECKLESS_GREED); SDP1 appends FENRIR, TIME_SEAL and RECKLESS_GREED (three more after the pilot). SMT1 appends seven more after the old last entry (the seven converted cards); FK1 appends DARK_MAGIC_INHERITANCE, MIRROR_FORCE and NEGATIVE_ENERGY (three more, after OVERLOAD_FUSION); COIN1 appends CUP_OF_ACE, PENTACLE_OF_ACE and SUIT_OF_SWORD_X after CHRYSALIS_PINNY (three more); CF1 appends five Chrysalis IGNITION entries after ATLANTEAN_MARKSMAN (five more); ARMED_DRAGON_LV3 and ATLANTEAN_MARKSMAN (appended after AMAZONESS_SPY) add two; PGU and AMAZONESS_SPY (appended after THE_SHALLOW_GRAVE) each add one; SSP2 appends three more after SURFACE (the last entry); SURFACE appends one more after OFFERING_TO_THE_SNAKE_DEITY (the last entry); TMA3 appends five more (after ICARUS_ATTACK); V5 appends nine more; V4 appends eight more; B2 appended the Gladius SK_EQUIP entry; B3 appends seven more after it; V1 appends ten; V2 appends ten; V3 appends nine
        self.assertEqual(last["cardId"], "DRAGONS_MIRROR")
        self.assertEqual(last["trigger"], "ACTIVATE")
        self.assertEqual(last["kind"], "SPELL")
        self.assertEqual(last["steps"], [PILOT_STEP])
        self.assertNotIn("comment", last)

    def test_generator_accepts_the_pilot_and_renders_its_row(self):
        scripts = json.loads(_read(MANIFEST))["scripts"]
        pilot = [s for s in scripts if s.get("cardId") == "DRAGONS_MIRROR"]
        self.assertEqual(len(pilot), 1)
        text = GEN.render_scripts_table(pilot, "pilot")
        self.assertIn(PILOT_ROW, text)
        self.assertIn("EFFECT_SCRIPT_SHOW_TEXT", text)
        self.assertIn("EFFECT_SCRIPT_SK_DESTROY_SELF", text)  # the Spell is used up

    def test_generator_accepts_banish_with_hand_and_every_zone_order(self):
        for zones in (["HAND"], ["GRAVEYARD", "HAND", "FIELD"], ["FIELD"], ["GRAVEYARD"]):
            step = {"op": "SK_FUSION_SUMMON", "from": zones, "materials": "BANISH"}
            GEN.render_scripts_table([_entry(step)], "accepted")  # must not raise
        text = GEN.render_scripts_table(
            [_entry({"op": "SK_FUSION_SUMMON", "from": ["GRAVEYARD", "HAND", "FIELD"], "materials": "BANISH"})], "x")
        self.assertIn("(EFFECT_FUSION_FROM_HAND | EFFECT_FUSION_FROM_FIELD | EFFECT_FUSION_FROM_GRAVEYARD), 0, "
                      "EFFECT_FUSION_BANISH, 0 },", text)

    def test_materials_default_to_send(self):
        text = GEN.render_scripts_table(
            [_entry({"op": "SK_FUSION_SUMMON", "from": ["HAND", "FIELD"]})], "x")
        self.assertIn("{ EFFECT_SCRIPT_SK_FUSION_SUMMON, 0, (EFFECT_FUSION_FROM_HAND | EFFECT_FUSION_FROM_FIELD), 0, "
                      "EFFECT_FUSION_SEND, 0 },", text)

    def test_rejections(self):
        cases = [
            (_entry({"op": "SK_FUSION_SUMMON"}), "missing keys ['from']"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": []}), "from must be a non-empty list"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": ["DECK"]}), "from 'DECK' is not one of"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD", "FIELD"]}), "from repeats a zone"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "count": 1}), "unknown keys ['count']"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "who": "SELF"}), "unknown keys ['who']"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "materials": "DESTROY"}),
             "materials 'DESTROY' is not one of"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "filter": {"card_kind": "TRAP"}}),
             "filter card_kind must be ANY or MONSTER"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "filter": {"special_summoned": True}}),
             "filter flag special_summoned needs a zone"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "filter": {"exclude_self": True}}),
             "filter flag exclude_self needs a zone"),
            (_entry({"op": "SK_FUSION_SUMMON", "from": ["FIELD"], "filter": {"bogus": 1}}), "unknown keys ['bogus']"),
            (_entry(dict(PILOT_STEP), trigger="IGNITION", kind=None), "SK_FUSION_SUMMON needs trigger ACTIVATE"),
            (_entry(dict(PILOT_STEP), kind="TRAP"), "SK_FUSION_SUMMON needs trigger ACTIVATE and kind SPELL"),
            (_entry(dict(PILOT_STEP), stays_on_field=True), "SK_FUSION_SUMMON needs no stays_on_field"),
            ({"cardId": "DRAGONS_MIRROR", "kind": "SPELL", "steps": [dict(PILOT_STEP)]},
             "SK_FUSION_SUMMON is only valid in an ACTIVATE SPELL entry"),
        ]
        for entry, fragment in cases:
            clean = {k: v for k, v in entry.items() if v is not None}
            with self.subTest(entry=clean, fragment=fragment):
                with self.assertRaises(SystemExit) as ctx:
                    GEN.render_scripts_table([clean], "rejection")
                self.assertIn(fragment, str(ctx.exception))

    def test_generator_self_check_passes(self):
        self.assertEqual(GEN.check_skeleton_sample(), 0)
        GEN.check_fusion_summon()

    def test_generated_table_has_the_pilot_row(self):
        text = _read(TABLE_INC)
        rows = _steps_block(text, "sDRAGONS_MIRRORSteps")
        self.assertEqual(rows[0].strip(), "{ EFFECT_SCRIPT_SHOW_TEXT, 0, 0, 0, 0, 0 },")
        fusion = [r for r in rows if "EFFECT_SCRIPT_SK_FUSION_SUMMON" in r]
        self.assertEqual(len(fusion), 1)
        self.assertTrue(fusion[0].strip().startswith(PILOT_ROW), fusion[0])
        self.assertEqual(rows[-2].strip(), "{ EFFECT_SCRIPT_SK_DESTROY_SELF, 0, 0, 0, 0, 0 },")
        self.assertEqual(rows[-1].strip(), "{ EFFECT_SCRIPT_END, 0, 0, 0, 0, 0 },")


class FusionSummonCTests(unittest.TestCase):
    def test_enum_value_is_appended_last(self):
        text = _read(SCRIPTS_H)
        match = re.search(r"enum\s+\w*\s*\{([^}]*EFFECT_SCRIPT_SK_DRAW[^}]*)\};", text, re.S)
        self.assertIsNotNone(match)
        body = re.sub(r"/\*.*?\*/", "", match.group(1), flags=re.S)
        names = re.findall(r"\b(EFFECT_SCRIPT_[A-Z0-9_]+)\b", body)
        self.assertEqual(names[-8:-6], ["EFFECT_SCRIPT_SK_CHANGE_LP_PER_COUNT", "EFFECT_SCRIPT_SK_FUSION_SUMMON"])  # B2 appends SK_EQUIP last
        self.assertEqual(names.count("EFFECT_SCRIPT_SK_FUSION_SUMMON"), 1)

    def test_c_op_case_exists_and_is_wired(self):
        ops = _read(OPS_C)
        self.assertIn("case EFFECT_SCRIPT_SK_FUSION_SUMMON:\n    return EffectSkeleton_FusionSummon(step, run);", ops)
        self.assertIn("case EFFECT_SCRIPT_SK_FUSION_SUMMON:\n    return EffectSkeleton_FusionSummonHasTarget(&plain, run);",
                      ops)
        self.assertIn("op == EFFECT_SCRIPT_SK_FUSION_SUMMON", ops)  # IsSkeletonOp

    def test_runtime_file_and_declarations(self):
        fusion = _read(FUSION_C)
        self.assertIn("u8 EffectSkeleton_FusionSummonHasTarget(", fusion)
        self.assertIn("enum DuelActionResult EffectSkeleton_FusionSummon(", fusion)
        self.assertIn("FusionDuel_CollectSourcesFromZones(", fusion)
        self.assertIn("FusionDuel_FilterIndicesByExtraDeck(", fusion)
        self.assertIn("FusionDuel_AiPickBestRecipeIndexFromList(", fusion)
        self.assertIn("FusionDuel_ExecuteMiracleFusion(", fusion)
        self.assertIn("FusionDuel_ExecutePolymerization(", fusion)
        self.assertNotIn("static u8 sFusionSummon", fusion)  # no writable RAM in custom code: no static state
        skeleton = _read(SKELETON_H)
        self.assertIn("EffectSkeleton_FusionSummonHasTarget", skeleton)
        self.assertIn("EffectSkeleton_FusionSummon(", skeleton)
        self.assertIn("#define EFFECT_FUSION_BANISH 1", skeleton)
        self.assertIn("#define EFFECT_FUSION_SEND 0", skeleton)

    def test_shared_extra_deck_helper_is_used_by_polymerization(self):
        fusion_duel = _read(FUSION_DUEL_C)
        header = _read(FUSION_DUEL_H)
        poly = _read(POLYMERIZATION_C)
        self.assertIn("u8 FusionDuel_FilterIndicesByExtraDeck(u8 *indices, u8 count)", fusion_duel)
        self.assertIn("u8 FusionDuel_FilterIndicesByExtraDeck(u8 *indices, u8 count);", header)
        self.assertIn("u8 FusionDuel_CollectSourcesFromZones(u8 zoneMask, struct FusionMaterialSource *out, u8 maxOut);",
                      header)
        self.assertIn("FusionDuel_FilterIndicesByExtraDeck(feasibleIndices, feasibleCount)", poly)
        # the Extra Deck arrays are read in one place (fusion_duel.c), not copied into Polymerization
        self.assertNotIn("gPlayerDeck1ExtraDeck", poly)
        self.assertNotIn("EXTRA_DECK_SIZE", poly)
        self.assertEqual(fusion_duel.count("case 1: extra = gPlayerDeck1ExtraDeck; break;"), 1)

    def test_legacy_dragons_mirror_is_gone(self):
        self.assertFalse(DRAGONS_MIRROR_C.exists())
        self.assertNotIn("DRAGONS_MIRROR", _read(DISPATCH_CASES))
        self.assertNotIn("EffectDRAGONS_MIRROR", _read(DISPATCH_DECLS))

    def test_tally_row_is_removed_and_total_is_952(self):  # B2 removes the Gladius row (966 - 1)
        tally = _read(TALLY_MD)
        self.assertNotIn("dragons_mirror.c", tally)
        self.assertIn("- `862` effects", tally)  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); CF1 removes five Chrysalis rows (911 - 5); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows (952 - 7)  # V1 removes seven rows (959 - 7)
        rows = [line for line in tally.splitlines() if line.startswith("| `")]
        self.assertEqual(len(rows), 862)  # STG1 removes four rows (885 - 4: Burning Algae, Light Serpent, The White Stone of Legend, Wulf); POS1 removes three rows (890 - 3); SDP1 removes three rows (893 - 3); SMT1 removes seven rows (900 - 7); FK1 removes three rows (903 - 3); COIN1 removes three rows (906 - 3); SSP2 removes three rows (916 - 3); V4 removes seven rows (938 - 7)  # V3 removes seven rows (945 - 7)  # V2 removes seven rows


class FusionSummonLayoutAndDocsTests(unittest.TestCase):
    def test_layout_is_appended_and_numbered_37(self):
        # LB1 appends layouts 64 to 67 after the old last entry: from-the-end indices are four further out.
        # OPT1 appends layout 63 (--layout 63) after the old last entry: from-the-end indices are one further out.
        entries = re.findall(r"^\s*MECHANICS_TUTORIAL_ENTRY\((\w+),", _read(MECHANICS_TABLE), re.M)
        self.assertEqual(len(entries), 70)  # OPT2 appends layouts 68 (Red Gadget) and 69 (Cyber Phoenix, AI). was 67.  # TS2 appends layouts 59 to 62 (was 58). C1b appends layouts 55 (Dark Magician Knight) and 56 (Mobius). POS1 appends Book of Moon (--layout 44). Surface appends --layout 41. Icarus Attack (AI) appends --layout 40. B2 appends Gladiator Beast's Battle Gladius (--layout 38).
        self.assertEqual(entries[-28], "sScreenshotLayout_MirrorForceAi")  # POS1 appends Book of Moon (--layout 44). 
        self.assertEqual(entries[-27], "sScreenshotLayout_BookOfMoon")  # FK1: MIRROR_FORCE_AI appends --layout 43 (PHOTON_GENERATOR_UNIT is --layout 42)  # --layout 41
        self.assertEqual(entries[-26], "sScreenshotLayout_FirePrincess")  # LPG1: --layout 45
        self.assertEqual(entries[-25], "sScreenshotLayout_InvaderOfTheThrone")  # ITT: Invader of the Throne is --layout 46, the last entry
        self.assertEqual(entries[-24], "sScreenshotLayout_Fenrir")
        self.assertEqual(entries[-23], "sScreenshotLayout_DarklordMarie")  # GY1: Darklord Marie is --layout 48
        self.assertEqual(entries[-22], "sScreenshotLayout_DestinyHeroMalicious")  # GY_IGNITION: Destiny HERO - Malicious is --layout 49, the last entry
        self.assertEqual(entries[-30], "sScreenshotLayout_Surface")  # --layout 41
        self.assertEqual(entries[-31], "sScreenshotLayout_IcarusAttackAi")  # --layout 40
        self.assertEqual(entries[-32], "sScreenshotLayout_IcarusAttack")  # --layout 39
        self.assertEqual(entries[-33], "sScreenshotLayout_GladiatorBeastsBattleGladius")
        self.assertEqual(entries[-34], "sScreenshotLayout_DragonsMirror")
        self.assertEqual(entries[-35], "sScreenshotLayout_Kaibaman")  # existing layouts keep their numbers
        self.assertIn("extern const struct TimedDuelLayout sScreenshotLayout_DragonsMirror;", _read(LAYOUT_H))
        self.assertIn("const struct TimedDuelLayout sScreenshotLayout_DragonsMirror APPEND_RODATA = {", _read(LAYOUT_C))
        self.assertIn('static const u8 sShot_Title_DragonsMirror[] APPEND_RODATA = "Dragon\'s Mirror";',
                      _read(MECHANICS_TITLES))

    def test_docs_have_the_op_row_and_the_subsection(self):
        doc = _read(EFFECT_DOC)
        self.assertRegex(doc, r"\| `SK_FUSION_SUMMON` \|")
        self.assertIn("### Fusion Summon", doc)
        self.assertIn("effect_skeleton_fusion.c", doc)
        self.assertIn("SK_FUSION_SUMMON", _read(SKILL_MD))


if __name__ == "__main__":
    unittest.main()
