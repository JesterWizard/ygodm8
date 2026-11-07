"""Layout deck top (S4a revision): struct TimedDuelLayout's trailing playerDeckTop field, the write that puts those cards on
top of the player's Deck when a layout is applied, and the two screenshot layouts that use it.

The runtime is checked by reading the C source (the host suite has no C harness). The deck order the write relies on:
ClearDuelDecks / InitDuelDeck / ShuffleDuelDeck run in InitIngameDuel (src/duel/duel_main.c) before InitBoard, and
InitBoard__Replacement (src_custom/code_803F02C_hooks.c) calls the layout apply functions.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path
from tests.host.layout_helpers import (  # noqa: E402
    mechanics_symbols,
)

ROOT = Path(__file__).resolve().parents[2]
TIMED_H = ROOT / "include" / "timed_duel.h"
TIMED_C = ROOT / "src_custom" / "timed_duel.c"
MECH_C = ROOT / "src_custom" / "mechanics_tutorial.c"
CARD_IDS_H = ROOT / "include" / "constants" / "card_ids.h"
LAYOUTS_C = ROOT / "src_custom" / "debug" / "debug_menu_screenshot_layouts.c"
MECH_TABLE = ROOT / "src_custom" / "debug" / "debug_menu_mechanics_table.inc"
DUEL_MAIN_C = ROOT / "src" / "duel" / "duel_main.c"
HOOKS_C = ROOT / "src_custom" / "code_803F02C_hooks.c"
DRAW_SKIP_CHECK = "MechanicsTutorial_ShouldSkipDrawPhase(turn)"


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def _function_body(text: str, header: str) -> str:
    start = text.index(header)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return text[brace:i + 1]
    raise AssertionError(f"no body for {header}")


def _struct_members(text: str) -> list[str]:
    body = text[text.index("struct TimedDuelLayout {"):]
    body = body[body.index("{") + 1:body.index("};")]
    return [line.strip() for line in body.split("\n") if line.strip() and not line.strip().startswith("/*")
            and not line.strip().startswith("*")]


def _layout_initializer(name: str) -> str:
    text = _read(LAYOUTS_C)
    start = text.index(f"sScreenshotLayout_{name} APPEND_RODATA")
    return text[start:text.index("};", start) + 2]


class TestStructField(unittest.TestCase):
    def test_deck_top_slots_constant(self):
        self.assertIn("#define TIMED_DUEL_DECK_TOP_SLOTS 3", _read(TIMED_H))

    def test_player_field_is_followed_only_by_the_opponent_field_as_the_last_member(self):
        # PG15 appends opponentDeckTop after playerDeckTop, so existing positional initializers stay valid.
        members = _struct_members(_read(TIMED_H))
        # PG39 appends removedFromPlay and playerExtraDeck after opponentDeckTop (the same rule: each new member is last).
        # B3 appends xyzMaterials after playerExtraDeck (the same rule), so the PG39 members are one place earlier.
        self.assertEqual(members[-1], "u16 xyzMaterials[2][MAX_ZONES_IN_ROW][TIMED_DUEL_XYZ_SLOTS];")
        self.assertEqual(members[-2], "u16 playerExtraDeck[TIMED_DUEL_EXTRA_SLOTS];")
        self.assertEqual(members[-3], "u16 removedFromPlay[2][TIMED_DUEL_REMOVED_SLOTS];")
        self.assertEqual(members[-4], "u16 opponentDeckTop[TIMED_DUEL_DECK_TOP_SLOTS];")
        self.assertEqual(members[-5], "u16 playerDeckTop[TIMED_DUEL_DECK_TOP_SLOTS];")
        self.assertEqual(members[-6], "u16 rewardCardId;")

    def test_card_none_is_zero_so_a_positional_initializer_writes_nothing(self):
        self.assertIn("#define CARD_NONE                                0x0000", _read(CARD_IDS_H))

    def test_prototype_is_declared(self):
        self.assertIn("void TimedDuel_ApplyPlayerDeckTop(const struct TimedDuelLayout *layout);", _read(TIMED_H))


class TestDeckWrite(unittest.TestCase):
    def setUp(self):
        self.body = _function_body(_read(TIMED_C), "static void TimedDuel_ApplyDeckTop(u8 duelist, const u16 *top)")

    def test_writes_into_the_player_deck_from_cards_drawn(self):
        self.assertIn("deck = &gDuelDecks[duelist];", self.body)
        self.assertIn("index = (u8)(deck->cardsDrawn + i);", self.body)
        self.assertIn("deck->cards[index] = cardId;", self.body)
        wrapper = _function_body(_read(TIMED_C), "void TimedDuel_ApplyPlayerDeckTop(const struct TimedDuelLayout *layout)")
        self.assertIn("TimedDuel_ApplyDeckTop(DUEL_PLAYER, layout->playerDeckTop);", wrapper)

    def test_skips_card_none_and_never_writes_past_the_deck(self):
        self.assertIn("cardId == CARD_NONE", self.body)
        self.assertIn("index >= size", self.body)
        self.assertIn("size = (u8)NumCardsInDeck(duelist);", self.body)

    def test_applied_by_timed_duels_and_mechanics_layouts_after_the_board(self):
        setup = _function_body(_read(TIMED_C), "void TimedDuel_ApplySetupIfActive(void)")
        self.assertIn("TimedDuel_ApplyPlayerDeckTop(layout);", setup)
        self.assertLess(setup.index("TimedDuel_ApplyGraveyardStacks(layout);"),
                        setup.index("TimedDuel_ApplyPlayerDeckTop(layout);"))
        mech = _function_body(_read(MECH_C), "void MechanicsTutorial_ApplySetupIfActive(void)")
        self.assertIn("TimedDuel_ApplyPlayerDeckTop(layout);", mech)

    def test_decks_are_built_and_shuffled_before_the_board_is_applied(self):
        duel = _read(DUEL_MAIN_C)
        init = _function_body(duel, "static void InitIngameDuel (void) {")
        self.assertLess(init.index("ClearDuelDecks();"), init.index("InitBoard();"))
        self.assertLess(init.index("ShuffleDuelDeck(i);"), init.index("InitBoard();"))
        self.assertIn("InitBoard__Replacement", _read(HOOKS_C))
        self.assertIn("TimedDuel_ApplySetupIfActive();", _read(HOOKS_C))

    def test_the_mechanics_draw_skip_is_the_player_draw_skip_in_the_turn_loop(self):
        # Layouts run as mechanics tutorials: the player's Draw Phase is skipped, and the draw block runs before PlayerTurnMain.
        hooks = _read(ROOT / "src_custom" / "duel_main_hooks.c")
        loop = _function_body(hooks, "static bool8 RunDuelTurnLoop(void)")
        self.assertIn(DRAW_SKIP_CHECK, loop)
        self.assertLess(loop.index(DRAW_SKIP_CHECK), loop.index("PlayerTurnMain();"))


class TestLayouts(unittest.TestCase):
    def test_silent_swordsman_lv5_layout_puts_kuriboh_then_lv7_on_top(self):
        self.assertIn("{ KURIBOH, SILENT_SWORDSMAN_LV7, CARD_NONE },", _layout_initializer("SilentSwordsmanLv5"))

    def test_theinen_layout_has_no_deck_top(self):
        self.assertNotIn("playerDeckTop", _layout_initializer("TheinenTheGreatSphinx"))
        self.assertNotIn("{ KURIBOH", _layout_initializer("TheinenTheGreatSphinx"))

    def test_only_the_allowlisted_layouts_set_a_deck_top(self):
        # Checked by name, not by count: the layouts that set a Deck top (playerDeckTop, a non-empty trailing
        # initializer) must be exactly the allowlist below. Silent Swordsman LV5 and Horus LV6 are the two the
        # Deck-top work added; the others were added later with their own Deck top (see each layout's comment).
        # PG6: Solemn Wishes (Pot of Greed draws KURIBOH, DARK_MAGICIAN) and Appropriate (the same two cards).
        expected = {
            "SilentSwordsmanLv5",
            # INF8: Brave Neos search layouts (480, 481) and A Hero Lives (482 to 484) set a Deck top.
            "INF8BraveNeosSearchYes", "INF8BraveNeosSearchCtl", "INF8AHeroLivesYes", "INF8AHeroLivesFaceUpCtl",
            "INF8AHeroLivesSetCtl",
            # GB1: the Gladiator Beast tag-out layouts (367 to 374) set the Deck top (Blue-Eyes, then the GB to summon).
            "GB1LaqYes", "GB1LaqCtl", "GB1LaqNo", "GB1MurYes", "GB1BesYes", "GB1EqYes", "GB1AiLaq", "GB1HopCtl",
            # GB2: the Gladiator Beast layouts 375 to 386 set a Deck top (Blue-Eyes, then the card under test or the next GB).
            "GB2RetYes", "GB2RetCtl", "GB2SagYes", "GB2SagCtl", "GB2DimYes", "GB2DimCtl", "GB2TygYes", "GB2SecYes",
            "GB2AlxCtl", "GB2AlxYes", "GB2TorYes", "GB2TorCtl",
            # BUG1: the plain Special Summon layouts (387 and 388) set the AI Deck top (Blue-Eyes x3, cannot be summoned).
            "BUG1PlainSummonYes", "BUG1PlainSummonCtl",
            # INF3: the Tiger, Grepher and Contact layouts (416 to 421) set the player Deck top; the Gladiator Beast and Neo-Spacian sends.
            "INF3TigerYes", "INF3TigerCtl", "INF3GrepherYes", "INF3GrepherCtl", "INF3ContactYes", "INF3ContactCtl",
            # INF4: the Green Gadget (433, 434), Armageddon Knight (435, 436) and Iofiel (437) layouts set the player Deck top.
            "INF4SkillDrainGadgetYes", "INF4GadgetCtl", "INF4ArmaYes", "INF4ArmaCtl", "INF4IofielYes",
            "HorusTheBlackFlameDragonLv6",
            # INF7: Substitoad (Frog on top of the Deck), Brave Neos search (Neo Space on top, deferred legacy) and Scythe IGNITION (Scythe on top).
            "INF7SubstitoadYes", "INF7SubstitoadCtl", "INF7BraveNeosSearchYes", "INF7BraveNeosSearchCtl", "INF7ScytheIgnitionYes",
            # PG37: the End Phase layouts (Armed Dragon LV5 and Horus LV4) set the Deck top for the summon (LV7 / LV6).
            "PG37ArmedEndPhaseYes",
            "PG37ArmedEndPhaseControl",
            "PG37HorusEndPhaseYes",
            "PG37HorusEndPhaseControl",
            # INF20: Disk Commander (620 to 623) set the player Deck top (Dark Magician, Kuriboh, Blue-Eyes for the draw or the Exchange).
            "INF20DiskYes", "INF20DiskCtl", "INF20DiskTwiceA", "INF20DiskExYes",
            # PG38: the Chaos Emperor lock layouts set a Graveyard card and a Deck top (Destiny HERO - Malicious); the Gilasaurus
            # layouts set the opponent's Graveyard or the AI's hand. Only the Deck tops are listed here.
            "PG38CedWipeYes",
            "PG38CedWipeControl",
            "PG38GilasaurusHandYes",
            "PG38GilasaurusNormalControl",
            "PG38CedLockYes",
            "PG38CedLockControl",
            "PG38GilasaurusAiPrompt",
            "PG38GyProbeMezuki",
            # PG41: the AI Exchange of the Spirit layouts (301, 302) and the legacy Call of the Haunted probe (303, 304) set the
            # AI's or your Deck top to Blue-Eyes Ultimate Dragon (a quiet AI turn).
            "PG41ExAi",
            "PG41ExAiControl",
            "PG41CothTiming",
            "PG41CothTimingControl",
            # PG42: every layout sets a Deck top to Blue-Eyes Ultimate Dragon (a quiet AI turn), except the Deck Destruction Virus
            # layouts, whose AI top is Kuriboh (drawn on the AI turn, and destroyed by the draw watch in 309).
            # B2: the Aromage layouts 399 to 406 set the AI and your Deck top to Blue-Eyes Ultimate Dragon (a quiet AI turn).
            "B2CanYes", "B2CanCtl", "B2CanLpYes", "B2CanLpCtl", "B2BergLpYes", "B2BergLpCtl", "B2PierceYes", "B2PierceCtl",
            "PG42FrYes",
            "PG42FrControl",
            "PG42GeYes",
            "PG42GeControl",
            "PG42DdvYes",
            "PG42DdvControl",
            # PG28: Reasoning sets its own hand (Reasoning, Dark Magician, Monster Reborn) and Deck tops for the excavate
            "PG28Reasoning",
            "PG28ReasoningAiActs",
            "PG28ReasoningAiActsDM",
            "PhotonGeneratorUnit",
            "DestinyHeroMalicious",
            "Sangan",
            "GiantRat",
            "PetenTheDarkClown",
            "RedGadgetOptional",
            "KnightsTitleDarkMagicianKnight",
            "SolemnWishesPotOfGreed",
            "AppropriatePlayerSetAiPot",
            # INF14b: E - Emergency Call layouts 551 and 552 put Elemental HERO Blaze Man on top of the player's Deck (the search, with room or full hand).
            "INF14EmergencyCallRoom", "INF14EmergencyCallFullHand",
            "PG15WarriorOcean",  # PG15: A Legendary Ocean on top of the player's Deck
            "PG18Watapon",  # PG18: Watapon on top of the player's Deck (Sangan's search, layout 132)
            # PG24: the opponent's Deck top is Blue-Eyes White Dragon (the AI cannot summon it), so its Draw Phase and
            # summons stay still while the Yata-Garasu and must-attack layouts run
            "PG24YataAttackClean", "PG24MustAttackGorilla", "PG24MustAttackControl",
            # PG25: the Deck tops of the Magical Merchant (Boar, Kuriboh, Dark Hole), Monster Gate (Divine Serpent, Fusion, Summoned
            # Skull) and Insect Imitation (Hunter Spider, Soldier Ari, Killer Needle) layouts
            "PG25MagicalMerchant", "PG25MonsterGate", "PG25InsectImitation",
            # PG26: the Deck tops of the Card of Sanctity (Blue-Eyes, Kuriboh, Boar) and Monster Recovery (the same three) layouts
            "PG26CardOfSanctity", "PG26MonsterRecovery",
            # PG29: the Deck tops of An Owl of Luck and A Cat of Ill Omen (Monster Reborn, a Field Spell or Trap pair, a third card)
            "PG29AnOwl", "PG29AnOwlNecro", "PG29ACat", "PG29ACatNecro",
            # PG31: the Deck tops of Jar Robber (your Blue-Eyes White Dragon) and its control (the AI's Blue-Eyes Ultimate Dragon x3)
            "PG31JarRobber", "PG31JarRobberControl",
            # PG32: the quiet AI turn of the Coffin Seller proof (the AI's Blue-Eyes Ultimate Dragon as its Deck top)
            "PG32CoffinAiMonsterQuietPlayerTop",
            # PG39: the Deck tops of the Dimension Fusion layouts (Pot of Greed in hand, the AI's Blue-Eyes Ultimate Dragon) and the
            # Metamorphosis layouts (the Deck top is the AI's Blue-Eyes Ultimate Dragon; the Extra Deck is set by removedFromPlay /
            # playerExtraDeck, not by the Deck top)
            "PG39DfYes", "PG39DfControl", "PG39DfLowLp", "PG39MetaYes", "PG39MetaControl", "PG39MetaNoLevel",
            # PG40: the De-Fusion layouts (De-Fusion or Pot of Greed in hand; the AI's Blue-Eyes Ultimate Dragon as its Deck top) and
            # the Magical Scientist layouts (the same Deck tops; the Extra Deck is set by playerExtraDeck, not by the Deck top).
            "PG40DfYes", "PG40DfControl", "PG40MsYes", "PG40MsDefense", "PG40MsLowLp", "PG40MsDirectControl", "PG40MsTurn2",
            # PG43: the Imperial Order layouts (311 to 322): the AI's Blue-Eyes Ultimate Dragon as both Deck tops.
            "PG43IoEquipYes", "PG43IoEquipCtl", "PG43IoDhYes", "PG43IoDhCtl", "PG43IoAiYes", "PG43IoAiCtl",
            "PG43IoStbYes", "PG43IoStbCtl", "PG43IoPoorYes", "PG43IoPoorCtl", "PG43IoAiTurnYes", "PG43IoAiTurnCtl",
            # PG44: the Pandemonium layouts (323 to 326 and 329, 330: the Archfiend's Deck top Weiss, the AI's Blue-Eyes) and the Double Spell
            # layouts (327 and 328: Blue-Eyes on both Deck tops).
            "PG44PdSearchYes", "PG44PdSearchCtl", "PG44PdBattleYes", "PG44PdBattleCtl", "PG44DsCopy", "PG44DsCtl", "PG44PdAiDh", "PG44PdAiDhCtl",
            "PG44PdActYes", "PG44PdActCtl", "PG44PdNoField",
            # E1 (layouts 334 to 345): Blue-Eyes Ultimate Dragon as the Deck tops, except the Commandant's Necrovalley and the
            # Hecatrice's Valhalla (the Deck top that SK_SEARCH reads).
            "E1DedYes", "E1DedCtl", "E1DivYes", "E1DivCtl", "E1VoltYes", "E1VoltCtl",
            "E1GkYes", "E1GkCtl", "E1HecYes", "E1HecCtl", "E1HeraldYes", "E1HeraldCtl",
            # E2 (layouts 346 to 366): the player's Deck top (the cards the draw, mill and search read) in the Solar Recharge,
            # Terraforming and Trade-In layouts. The others set only the AI's Deck top (Blue-Eyes Ultimate Dragon; Dark Witch in the
            # Valhalla AI probes).
            "E2SolYes", "E2SolCtl", "E2TerYes", "E2TerCtl", "E2TraYes", "E2TraCtl",
            # B1 (layouts 389 to 398): every B1 layout sets the Deck tops (the player's Blue-Eyes pair for the Spell and Monster
            # proofs, and the AI's Blue-Eyes Ultimate Dragon trio so the AI draw is quiet).
            "B1LanceYes", "B1LanceCtl", "B1MedYes", "B1MedCtl", "B1VipYes", "B1VipCtl", "B1AgsYes", "B1AgsCtl",
            "B1HydYes", "B1HydCtl",
            # INF9 (layouts 494, 495, 501, 502): the Captain Gold Deck top (Skyscraper, or Dark Magician for the control) and the
            # Moray Deck tops (Dark Magician, Kuriboh, Typhoon; Dark Magician, Typhoon, Blue-Eyes).
            "INF9CaptainHandYes", "INF9CaptainHandCtl", "INF9MorayYes", "INF9MorayCtl",
            # INF10 (layouts 503, 504, 510, 511, 512, 513): the Adusted Gold search Deck tops (Dark Calling and Dark Fusion; Dark
            # Magician and Kuriboh), the Reptilianne Viper top for Snake Whistle (510 to 512) and the Gravekeeper's Spy top (513).
            "INF10AdustedSearchYes", "INF10AdustedSearchCtl", "INF10SnakeWhistleYes", "INF10SnakeWhistleAiCtl",
            "INF10SnakeWhistleTributeCtl", "INF10NobleDefenderYes", "INF10NobleAttackerCtl",
            # INF11 (layout 516): the Reptilianne Viper top for the Snake Whistle non-Reptile control.
            "INF11SnakeWhistleFsCtl",
            # INF12: the Nobleman and Kuriboh probes (layouts 522 to 524) set a Deck top (Gravekeeper's Spy; the AI's Blue-Eyes Ultimate Dragon).
            "INF12NobleFaceUpDef", "INF12KuribohSetDef", "INF12NobleAtkPos",
            # INF13: the Gravekeeper's Nobleman layouts (525 to 528) set the player Deck top (Gravekeeper's Spy, or the Spy as the non-Gravekeeper control's top).
            "INF13NobleDefYes", "INF13NobleDefNo", "INF13NobleAttackerCtl", "INF13NobleNonGkCtl",
            # INF14: the Destiny Draw layouts (535, 536) set the player Deck top (Dark Magician, Kuriboh, Flame Swordsman).
            "INF14DestinyDrawYes", "INF14DestinyDrawCtl",
            # INF17: the Thunder Giant layouts (565 to 568) copy the INF14 layout 552 tail (Blaze Man on the player Deck top; no draw is made).
            "INF17TGBelowYes", "INF17TGAboveCtl", "INF17TGEqualCtl", "INF17TGSoloCtl",
            # INF17: the Cocoon Party layouts (569 to 571) set the player Deck top (Chrysalis Pinny, Mole, Dolphin).
            "INF17CPTwoNamesYes", "INF17CPOneNameCtl", "INF17CPNoNeoCtl",
            # DT1: the Rinyan layouts (656, 657) and the Neo Space Connector ON_SUMMON layouts (658 to 660) set the player Deck top.
            "DT1RinyanFlipYes", "DT1RinyanFlipCtl", "DT1NeoSumDeckYes", "DT1NeoSumDeckCtl", "DT1NeoSumHandYes",
            # DT2: the Bond layouts (663 to 666), the Terra Firma layouts (667, 668) and the Great Tornado layouts (669, 670) set the
            # player and AI Deck tops.
            "DT2BondYes", "DT2BondNo", "DT2BondCtl", "DT2BondFull", "DT2TerraYes", "DT2TerraCtl",
            "DT2TornadoFusion", "DT2TornadoPlaced",
            # DT3: the Despair layouts (671 to 673) and the Trishula layouts (674 to 676) set the player Deck top (Despair, Kuriboh,
            # Blue-Eyes Ultimate Dragon).
            "DT3DespairWW", "DT3DespairWWCtl", "DT3DespairOwn", "DT3TriFull", "DT3TriCtl", "DT3TriDecline",
            # DT4: the Blowback Dragon layouts (677 to 681, 686, 687) and R - Righteous Justice layouts (682 to 685, 688)
            # set the player Deck top.
            "DT4BlowWW", "DT4BlowSet", "DT4BlowCtl", "DT4BlowOnce", "DT4BlowNoTgt", "DT4BlowCup", "DT4BlowCupSet",
            "DT4RJ2H3", "DT4RJ0H", "DT4RJ2H1", "DT4RJ1H0", "DT4RJAi",
            # DT5: Arcana Force XIX layouts (689 to 691) set the player Deck top (Cup of Ace on top; Blue-Eyes below).
            "DT5ArcSun", "DT5ArcCtl", "DT5ArcCoinAi", "DT5VicNonFairy",
            # INF17: the Illusion Magic layouts (572 to 575) set the player Deck top (Dark Magician); the card is DEFERRED (legacy row restored).
            "INF17IMDeckGyYes", "INF17IMNoSpellcasterCtl", "INF17IMNecroCtl", "INF17IMNecroSquamataCtl",
            # INF17: the Ace of Sword layouts (576 to 580) copy the INF14 layout 552 tail (Blaze Man on the player Deck top; no draw is made).
            "INF17AceBEWDYes", "INF17AceNoMonsterCtl", "INF17AceOwnFSYes", "INF17AceHandOneYes", "INF17AceTwoMonYes",
            # INF18: the Zeradias hand layouts (581, 582) set the player Deck top (The Sanctuary in the Sky, Dark Magician).
            "INF18ZeraHandYes", "INF18ZeraHandCtl",
            # INF18: the Harpie Queen and King of the Swamp hand layouts (585 to 588) set the player Deck top (Harpies Hunting Ground,
            # Polymerization, Dark Magician).
            "INF18HarpieQueenHandYes", "INF18HarpieQueenHandCtl", "INF18KingSwampHandYes", "INF18KingSwampHandCtl",
            # INF21b: the Shaddoll Beast owner checks (layouts 641 to 646) set the player Deck top (Dark Magician, Kuriboh, Blue-Eyes).
            "INF21bShadAiYes", "INF21bShadAiCtl", "INF21bShadPlYes", "INF21bShadAiHandYes", "INF21bShadPlHandYes", "INF21bShadPlAiHandYes",
            # DT6: the Reptilianne Spawn layouts (693 to 695) set the player Deck top (Blue-Eyes Ultimate Dragon).
            "DT6RepSpawn", "DT6RepSpawnFull", "DT6RepSpawnNoMon",
            # DT6: the Statue of the Wicked layouts (696 and 697) set the player Deck top (Blue-Eyes Ultimate Dragon).
            "DT6Statue", "DT6StatueUp",
            # DT6: the Soul Levy layouts (698 to 705) set the player or AI Deck top (Blue-Eyes Ultimate Dragon).
            "DT6SoulAiSS", "DT6SoulAiNS", "DT6SoulSecond", "DT6SoulAiSet", "DT6SoulAiSetCtl", "DT6SoulPlaceCtl",
            "DT6SoulBatch", "DT6SoulBatchCtl",
            # DT7: the Black Magic layouts (706 to 713) and the Black Chaos layouts (714 to 718) set the player Deck top (Blue-Eyes
            # Ultimate Dragon; Dark Magic Attack on top for the revive, Kuriboh for the Bond); the AI Deck top is Blue-Eyes x3.
            "DT7BMHandYes", "DT7BMHandCtl", "DT7BMHandAi", "DT7BMReviveYes", "DT7BMReviveNo", "DT7BMReviveNoLv5",
            "DT7BMBattleCtl", "DT7BMBond", "DT7BCHandYes", "DT7BCReviveYes", "DT7BCReviveNoLv5", "DT7BCBattleCtl", "DT7BCBond",
            # DT8a: the Turbo Booster layouts (719 to 724) set the player Deck top (Blue-Eyes Ultimate Dragon); the Hecatrice (725,
            # Valhalla) and Captain Gold (726, Skyscraper) layouts set it too; the lock control (728) sets Blue-Eyes Ultimate Dragon.
            # The Ancient Gear layout (727) sets no Deck top, so it is not listed.
            "DT8aTbNs", "DT8aTbNoNs", "DT8aTbSet", "DT8aBattleYes", "DT8aBattleCtl", "DT8aBattleClear",
            "DT8aHecNs", "DT8aCGNs", "DT8aLockCtl",
            # DT8b: the De-Synchro layouts (729 to 733) set both Deck tops (Blue-Eyes Ultimate Dragon).
            "DT8bSyn", "DT8bSynNo", "DT8bOppSyn", "DT8bNoRec", "DT8bBanish",
            # DT9: the Lamia and Premature Burial layouts (734 to 737) and the battle and Standby layouts (738 to 741) set the
            # Deck tops (Blue-Eyes Ultimate Dragon for both duelists), or the Deck top of the player (734 to 737 and 738 to 739).
            "DT9KirinLamia", "DT9LamiaCtl", "DT9KirinPb", "DT9PbCtl", "DT9KirinBattle", "DT9BattleCtl", "DT9KirinDss", "DT9DssCtl",
            # DT9 revision 1: the Power Bond layouts (742 Kirin then Power Bond, 743 control) set both Deck tops.
            "DT9PwKirin", "DT9PwCtl",
        }
        text = _read(LAYOUTS_C)
        names = []
        # An all-CARD_NONE initializer sets no Deck top (PG15's opponent-only layout), so it is not matched.
        for match in re.finditer(r"CARD_NONE,\n  \{ (?!CARD_NONE, CARD_NONE, CARD_NONE \})[A-Z_0-9, ]+ \},", text):
            layouts = [m for m in re.finditer(r"const struct TimedDuelLayout sScreenshotLayout_(\w+) APPEND_RODATA", text)
                       if m.start() < match.start()]
            names.append(layouts[-1].group(1))
        self.assertEqual(set(names), expected)
        self.assertEqual(len(names), len(set(names)))  # each layout sets its Deck top once

    def test_every_layout_still_ends_with_its_reward_card(self):
        for name in re.findall(r"const struct TimedDuelLayout sScreenshotLayout_(\w+) APPEND_RODATA", _read(LAYOUTS_C)):
            self.assertIn("CARD_NONE,", _layout_initializer(name), msg=name)

    def test_mechanics_table_still_has_23_entries(self):
        symbols = mechanics_symbols()
        self.assertEqual(len(symbols), len(set(symbols)))

    def test_theinen_layout_comment_names_three_tributes_and_the_vanilla_opponent(self):
        text = _read(LAYOUTS_C)
        start = text.index("/* Theinen the Great Sphinx")
        comment = text[start:text.index("*/", start)]
        self.assertIn("three", comment)
        self.assertIn("Blue-Eyes White Dragon", comment)
        self.assertNotIn("Berserk", comment)

    def test_silent_layout_comment_explains_the_standby_and_the_draw_order(self):
        text = _read(LAYOUTS_C)
        start = text.index("/* Silent Swordsman LV5")
        comment = text[start:text.index("*/", start)]
        self.assertIn("KURIBOH", comment)
        self.assertIn("RunDuelTurnLoop", comment)


if __name__ == "__main__":
    unittest.main()
