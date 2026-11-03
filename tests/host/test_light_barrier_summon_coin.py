#!/usr/bin/env python3
"""Task LB1: Light Barrier's summon-coin choice (the approved "When you Summon an Arcana Force monster, choose which effect to
apply without tossing a coin") is honoured by every Arcana Force summon coin, in the legacy code and in the skeleton.

Design: ArcanaForce_SummonCoinHeads(controllerFixed, cardId) (arcana_force_coin.c) returns the result. With an active, not
negated Light Barrier on controllerFixed it is a choice: the player's own choice on the player's turn (a prompt, outside an AI
batch simulation), otherwise the side that favours the card (Tails for Arcana Force 0 - The Fool and XII - The Hangman, Heads
for the rest). Without Light Barrier it is one RandRangeU8 toss, as before.

Summon coins routed through it: the nine legacy permanent_effects files (0, I, III, VI, VII, VIII, XIV, XVIII, XXI), the
summon coins of activated_effects XII, XIX, V and XV (their TryOn...OnMonsterPlacement path), and every ON_SUMMON row of an
Arcana Force card that runs SK_COIN (effect_scripts.c, ArcanaForce_SkeletonSummonCoinHeads). Not routed (plain toss): the
Hangman, Sun, Hierophant and Fiend OPT coins (their activated effects).

Checks: the helper and its prompt gate; each summon call site; the OPT call sites stay plain; the SK_COIN routing and its run
context field; the card-by-card AI side; no legacy IV symbol remains.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
COIN_H = ROOT / "include" / "arcana_force_coin.h"
COIN_C = ROOT / "src_custom" / "permanent_effects" / "arcana_force_coin.c"
EFFECT_SCRIPTS_C = ROOT / "src_custom" / "effect_system" / "effect_scripts.c"
EFFECT_C = ROOT / "src_custom" / "effect_system" / "effect.c"
EFFECT_OPS_C = ROOT / "src_custom" / "effect_system" / "effect_skeleton_ops.c"
SKELETON_H = ROOT / "include" / "effect_skeleton.h"
PERM_DIR = ROOT / "src_custom" / "permanent_effects"
ACT_DIR = ROOT / "src_custom" / "activated_effects"

# Legacy permanent summon coins: each one tosses from its ArcanaForce_CoinPending zone, through the helper.
PERMANENT_SUMMON_FILES = (
    "arcana_force_0_the_fool.c",
    "arcana_force_i_the_magician.c",
    "arcana_force_iii_the_empress.c",
    "arcana_force_vi_the_lovers.c",
    "arcana_force_vii_the_chariot.c",
    "arcana_force_viii_the_strength.c",
    "arcana_force_xiv_temperance.c",
    "arcana_force_xviii_the_moon.c",
    "arcana_force_xxi_the_world.c",
)

# The AI side for each card: Tails only where Tails is the better result for the controller.
AI_TAILS_CARDS = ("ARCANA_FORCE_0_THE_FOOL", "ARCANA_FORCE_XII_THE_HANGMAN")


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _squash(text: str) -> str:
    return re.sub(r"\s+", " ", text)


class HelperTests(unittest.TestCase):
    def test_helper_is_declared_in_the_header(self):
        header = _read(COIN_H)
        self.assertIn("u8 ArcanaForce_SummonCoinHeads(u8 controllerFixed, u16 cardId);", header)
        self.assertIn("u8 ArcanaForce_IsArcanaForceCard(u16 cardId);", header)
        self.assertIn("u8 ArcanaForce_SkeletonSummonCoinHeads(u8 controllerFixed, u16 cardId);", header)

    def test_helper_checks_the_light_barrier_choice_first(self):
        text = _squash(_read(COIN_C))
        self.assertIn("u8 ArcanaForce_SummonCoinHeads(u8 controllerFixed, u16 cardId) {", text)
        self.assertIn("if (!LightBarrier_AllowsArcanaForceCoinChoice(controllerFixed)) return RandRangeU8(0, 1) == 1;", text)

    def test_player_prompt_gate_is_the_real_player_decision(self):
        text = _squash(_read(COIN_C))
        self.assertIn("if (Duel_IsRealPlayerDecision(controllerFixed)) {", text)
        # The gate is not the turn and not the hidden-text flag (the permanent scan hides text in a real duel).
        self.assertNotIn("WhoseTurn", text)
        helper = text[text.index("u8 ArcanaForce_SummonCoinHeads(u8 controllerFixed, u16 cardId) {"):
                      text.index("u8 ArcanaForce_SkeletonSummonCoinHeads(")]
        code = re.sub(r"/\*.*?\*/", "", helper)
        self.assertNotIn("gHideEffectText", code.split("if (Duel_IsRealPlayerDecision")[0])
        # gHideEffectText is cleared around the prompt (the permanent scan hides text), then restored.
        self.assertIn("hideEffectText = gHideEffectText; gHideEffectText = FALSE;", text)
        self.assertIn("answer = Duel_PromptTwoOption(sLightBarrierSummonCoinPrompt, cardId, FALSE);", text)
        self.assertIn("gHideEffectText = hideEffectText; return answer == 0;", text)

    def test_prompt_text_fits_the_textbox(self):
        text = _read(COIN_C)
        m = re.search(r'sLightBarrierSummonCoinPrompt\[\] APPEND_RODATA = "([^"]*)";', text)
        self.assertIsNotNone(m)
        # Two lines of question/options are split by "#0"; no "#2" card name, which would push the options off the box.
        self.assertEqual(m.group(1).count("#0"), 2)
        self.assertNotIn("#2", m.group(1))

    def test_ai_and_hidden_side_is_tails_only_for_the_fool_and_the_hangman(self):
        text = _squash(_read(COIN_C))
        m = re.search(r"static u8 SummonCoinAiFavoursTails\(u16 cardId\) \{ return (.*?); \}", text)
        self.assertIsNotNone(m)
        self.assertEqual(sorted(re.findall(r"cardId == (\w+)", m.group(1))), sorted(AI_TAILS_CARDS))
        self.assertIn("return !SummonCoinAiFavoursTails(cardId);", text)

    def test_arcana_force_name_check_is_the_archetype_name(self):
        text = _read(COIN_C)
        self.assertIn('sArcanaForceArchetypeName[] APPEND_RODATA = "Arcana Force";', text)
        self.assertIn("return Duel_CardNameContains(cardId, sArcanaForceArchetypeName);", text)


class SummonSiteTests(unittest.TestCase):
    def test_legacy_permanent_summon_coins_use_the_helper(self):
        for name in PERMANENT_SUMMON_FILES:
            text = _read(PERM_DIR / name)
            self.assertIn("heads = ArcanaForce_SummonCoinHeads(GetDuelistForZone(zone), zone->id);", text, msg=name)
            self.assertNotIn("RandRangeU8", text, msg=name)

    def test_legacy_iv_is_not_a_permanent_file(self):
        self.assertFalse((PERM_DIR / "arcana_force_iv_the_emperor.c").exists())

    def test_hangman_summon_coin_uses_the_helper_and_the_opt_coin_stays_plain(self):
        text = _read(ACT_DIR / "arcana_force_xii_the_hangman.c")
        self.assertIn("ResolveArcanaForceXiiTheHangmanCoin(NULL, TRUE, GetDuelistForZone(zone));", text)  # summon
        self.assertIn("ResolveArcanaForceXiiTheHangmanCoin(self, FALSE, 0xFF);", text)  # OPT: plain
        self.assertIn("heads = ArcanaForce_SummonCoinHeads(summonFixed, ARCANA_FORCE_XII_THE_HANGMAN);", text)

    def test_sun_summon_coin_uses_the_helper_and_the_opt_coin_stays_plain(self):
        text = _read(ACT_DIR / "arcana_force_xix_the_sun.c")
        self.assertIn("(void)ResolveArcanaForceXixTheSunCoin(GetDuelistForZone(zone));", text)  # summon
        self.assertIn("if (!ResolveArcanaForceXixTheSunCoin(0xFF))", text)  # OPT: plain
        self.assertIn("heads = ArcanaForce_SummonCoinHeads(summonFixed, ARCANA_FORCE_XIX_THE_SUN);", text)

    def test_hierophant_summon_coin_uses_the_helper_and_the_opt_coin_stays_plain(self):
        text = _read(ACT_DIR / "arcana_force_v_the_hierophant.c")
        self.assertIn("(void)ResolveArcanaForceVTheHierophantCoin(zone, turnDuelist, fixedDuelist);", text)  # summon
        self.assertIn("if (!ResolveArcanaForceVTheHierophantCoin(self, ACTIVE_DUELIST, 0xFF))", text)  # OPT: plain
        self.assertIn("heads = ArcanaForce_SummonCoinHeads(summonFixed, ARCANA_FORCE_V_THE_HIEROPHANT);", text)

    def test_fiend_summon_coin_uses_the_helper_and_the_opt_coin_stays_plain(self):
        text = _read(ACT_DIR / "arcana_force_xv_the_fiend.c")
        self.assertIn("u8 heads = ArcanaForce_SummonCoinHeads(GetDuelistForZone(zone), ARCANA_FORCE_XV_THE_FIEND);", text)
        # The OPT coin is the one remaining plain toss in this file (ActivateARCANA_FORCE_XV_THE_FIENDEffect).
        self.assertEqual(text.count("RandRangeU8(0, 1)"), 1)
        opt_body = text[text.index("void ActivateARCANA_FORCE_XV_THE_FIENDEffect"):text.index("void TryArcanaForceXvTheFiendOnMonsterPlacement")]
        self.assertIn("u8 heads = RandRangeU8(0, 1) == 1;", opt_body)
        self.assertNotIn("ArcanaForce_SummonCoinHeads", opt_body)

    def test_non_summon_activated_coins_are_plain_tosses(self):
        # Hangman, Sun, Hierophant: one plain toss each, the helper only in the summonFixed branch.
        for name in ("arcana_force_xii_the_hangman.c", "arcana_force_xix_the_sun.c", "arcana_force_v_the_hierophant.c"):
            text = _read(ACT_DIR / name)
            self.assertEqual(text.count("heads = RandRangeU8(0, 1) == 1;"), 1, msg=name)
            self.assertIn("if (summonFixed <= DUEL_OPPONENT)", text, msg=name)


class SkeletonRoutingTests(unittest.TestCase):
    def test_sk_coin_routes_arcana_on_summon_rows_through_the_helper(self):
        text = _squash(_read(EFFECT_SCRIPTS_C))
        self.assertIn("if (run->summonFixed <= DUEL_OPPONENT && run->eventCardId == run->cardId "
                      "&& ArcanaForce_IsArcanaForceCard(run->cardId))", text)
        self.assertIn("tailsRoll = !ArcanaForce_SkeletonSummonCoinHeads(run->summonFixed, run->cardId);", text)
        self.assertIn("tailsRoll = RandRangeU8(0, 1);", text)
        self.assertIn("if (tailsRoll != 0) {", text)
        self.assertIn('#include "arcana_force_coin.h"', _read(EFFECT_SCRIPTS_C))

    def test_run_context_carries_the_summon_controller(self):
        skeleton = _squash(_read(SKELETON_H))
        self.assertRegex(skeleton, r"u8 gyIndex; .*? u8 summonFixed; .*? u8 \*die; .*?\};")

    def test_set_run_event_sets_it_only_for_the_owners_own_summon(self):
        text = _squash(_read(EFFECT_C))
        self.assertIn("run->summonFixed = 0xFF;", text)
        self.assertIn("if (ev->type == EFFECT_EVENT_ON_SUMMON && ev->cardId == run->cardId "
                      "&& ev->controller <= DUEL_OPPONENT)", text)
        self.assertIn("run->summonFixed = ev->controller;", text)

    def test_every_run_context_initializes_it(self):
        for path in (EFFECT_C, EFFECT_SCRIPTS_C, EFFECT_OPS_C):
            self.assertIn("summonFixed = 0xFF;", _read(path), msg=str(path))


if __name__ == "__main__":
    unittest.main()
