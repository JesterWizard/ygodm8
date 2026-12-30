/* What the dealer and the patron on map 25 say. A talks about the rules, R
 * asks for a game. The retail scripts are swapped for these as they start. */
#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "casino.h"
#include "overworld.h"

#if MOD_CASINO

/* The retail scripts: A dealer, R dealer, A patron, R patron for states 1 and
 * 2 of the map, and state 3's R dealer, A patron and R patron. */
extern struct Script gDataPtr_08E99588, gDataPtr_08E99594, gDataPtr_08E995A0, gDataPtr_08E995AC;
extern struct Script gDataPtr_08E995B8, gDataPtr_08E995DC, gDataPtr_08E995E8, gDataPtr_08E995F4;
extern struct Script gDataPtr_08E99600, gDataPtr_08E9960C, gDataPtr_08E99618;

#define NODE(name, text, yes, no) \
  static const struct Script name = {(u8 *)text, (struct Script *)yes, (struct Script *)no}
#define YES_NO "#2Yes#0No#3#1"

/* In script text "%" is a comma, "#0" a new line and "#1" a new box. */
/* The first eight bytes load the two sprites the scene uses. */
static const struct {
  u8 load[8];
  u8 text[72];
} sDealerRulesText = {
  {0x7C, '4', 1, SPRITE_SHIP_DEALER, 0x7C, '4', 2, SPRITE_CASINO_PLAYER},
  "I like dealing Blackjack.#1Want me to explain the#0rules?#1" YES_NO
};
static const u8 sDealerPlayText[] = "Care for a hand of#0Blackjack?#1" YES_NO;
static const u8 sPatronRulesText[] =
  "I like to play#0Concentration.#1Want me to explain the#0rules?#1" YES_NO;
static const u8 sPatronPlayText[] =
  "I'm not a duelist...#1But I can challenge you to#0a game of Concentration!#1" YES_NO;

static const u8 sBlackjackRulesText[] =
  "Monster levels are your#0card ranks.#1The level eleven monster#0counts as an Ace.#1"
  "Get close to twenty-one#0without going over.#1Hit to take another card.#0Stand to hold your total.#1"
  "I stand on all seventeens.#0Bust% and you lose.#1"
  "Bet Domino money or ante a#0card from your trunk.#1";
static const u8 sConcentrationRulesText[] =
  "Twenty cards lay face down#0on a board.#1Each turn% the current#0player flips two cards.#1"
  "If they match% those cards#0are removed and you score.#1"
  "We alternate turns% trying#0to match cards for points.#1"
  "Whoever gets the most#0points wins the game.#1"
  "You can bet Domino money or#0ante a card from your trunk.#1";

static const u8 sBlackjackText[] = {0x5E, '5', CASINO_SPECIAL_BLACKJACK, 0};
static const u8 sConcentrationText[] = {0x5E, '5', CASINO_SPECIAL_CONCENTRATION, 0};

NODE(sBlackjackRules, sBlackjackRulesText, &gNullScript, &gNullScript);
NODE(sConcentrationRules, sConcentrationRulesText, &gNullScript, &gNullScript);
NODE(sBlackjack, sBlackjackText, &gNullScript, &gNullScript);
NODE(sConcentration, sConcentrationText, &gNullScript, &gNullScript);
NODE(sDealerRules, &sDealerRulesText, &sBlackjackRules, &gNullScript);
NODE(sDealerPlay, sDealerPlayText, &sBlackjack, &gNullScript);
NODE(sPatronRules, sPatronRulesText, &sConcentrationRules, &gNullScript);
NODE(sPatronPlay, sPatronPlayText, &sConcentration, &gNullScript);

struct Script *CasinoMapScript(struct Script *script) {
  static const struct {
    struct Script *retail;
    const struct Script *casino;
  } sSwaps[] = {
    {&gDataPtr_08E99588, &sDealerRules},  {&gDataPtr_08E99594, &sDealerPlay},
    {&gDataPtr_08E995A0, &sPatronRules},  {&gDataPtr_08E995AC, &sPatronPlay},
    {&gDataPtr_08E995B8, &sDealerRules},  {&gDataPtr_08E995DC, &sDealerPlay},
    {&gDataPtr_08E995E8, &sPatronRules},  {&gDataPtr_08E995F4, &sPatronPlay},
    {&gDataPtr_08E99600, &sDealerPlay},   {&gDataPtr_08E9960C, &sPatronRules},
    {&gDataPtr_08E99618, &sPatronPlay},
  };
  u32 i;

  if (!MOD_ON(CASINO))
    return script;
  for (i = 0; i < sizeof(sSwaps) / sizeof(sSwaps[0]); i++)
    if (script == sSwaps[i].retail)
      return (struct Script *)sSwaps[i].casino;
  return script;
}

#endif
