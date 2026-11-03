#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "deck_menu.h"
#include "duel.h"
#include "duel_helpers.h"
#include "duel_prompt.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "expanded_graveyard.h"

void UpdateDuelGfxExceptField(void);

/* PG29 SK_DECK_TO_TOP (An Owl of Luck, A Cat of Ill Omen, ON_FLIP): the controller picks one undrawn Deck card matching the step's
 * filter and places it on top of its Deck. With or_hand_if (a1 EFFECT_DECK_TO_TOP_HAND_IF_CARD_ON_FIELD, s0 = a card id) and that
 * card face-up on either side's field, the card goes to the hand instead: the human is asked (Yes adds it to the hand), the AI and a
 * hidden text take the hand. The human picks from the Deck menu, filtered, and must pick (a cancel reopens the menu). The AI takes
 * the first matching card from the top of its Deck, as the legacy flip search did. The Deck keeps the order of its other cards. */

static const u8 sDeckTopPickLabels[] APPEND_RODATA = {
  DECK_MENU_PICK_LABEL_DETAILS,
  DECK_MENU_PICK_LABEL_SELECT_CARD,
};

static const u8 sDeckTopHandPrompt[] APPEND_RODATA = "Add it to your hand instead?#0  Yes#0  No";

static u8 FixedOfTurnForDeckTop(u8 turnDuelist)
{
  if (gTurnDuelistBattleState[turnDuelist] == &gDuel.duelistbattleState[DUEL_PLAYER])
    return DUEL_PLAYER;

  return DUEL_OPPONENT;
}

static u8 UndrawnDeckCount(u8 fixedDuelist)
{
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;

  return deckSize > top ? (u8)(deckSize - top) : 0;
}

/* The hand option's condition: the card is face-up in a backrow of either duelist (Duel_IsBackrowCardOnField, the legacy
 * Necrovalley test of An Owl of Luck and A Cat of Ill Omen). */
static u8 HandOptionHolds(const struct EffectScriptStep *step)
{
  if ((step->a1 & EFFECT_DECK_TO_TOP_HAND_IF_CARD_ON_FIELD) == 0)
    return FALSE;
  return Duel_IsBackrowCardOnField((u16)step->s0, TRUE);
}

static u8 DeckTopMatchingCount(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 fixedDuelist = FixedOfTurnForDeckTop(run->controller);
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;
  u8 count = 0;
  u8 i;

  for (i = top; i < deckSize; i++) {
    if (EffectFilter_MatchCard(step->filter, gDuelDecks[fixedDuelist].cards[i], NULL, run))
      count++;
  }
  return count;
}

/* The first matching undrawn card from the top, or 0xFF (the AI's choice, as the legacy search). */
static u8 FirstMatchingDeckIndex(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 fixedDuelist = FixedOfTurnForDeckTop(run->controller);
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;
  u8 i;

  for (i = top; i < deckSize; i++) {
    if (EffectFilter_MatchCard(step->filter, gDuelDecks[fixedDuelist].cards[i], NULL, run))
      return i;
  }
  return 0xFF;
}

/* The Deck menu with the matching undrawn cards (deckIndexMap gets each entry's Deck index). Returns the entry count. */
static u8 LoadDeckTopMenu(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 *deckIndexMap)
{
  u8 fixedDuelist = FixedOfTurnForDeckTop(run->controller);
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;
  u8 menuCount = 0;
  u8 i;

  for (i = 0; i < EXPANDED_GRAVEYARD_CAPACITY; i++)
    gDeckMenu.cards[i] = CARD_NONE;

  for (i = top; i < deckSize && menuCount < EXPANDED_GRAVEYARD_CAPACITY; i++) {
    if (!EffectFilter_MatchCard(step->filter, gDuelDecks[fixedDuelist].cards[i], NULL, run))
      continue;
    deckIndexMap[menuCount] = i;
    gDeckMenu.cards[menuCount] = gDuelDecks[fixedDuelist].cards[i];
    menuCount++;
  }

  gDeckMenu.cost = 0;
  gDeckMenu.currentPos = 0;
  gDeckMenu.sortMode = 0;
  gDeckMenu.displayMode = 1;
  gDeckMenu.cardCount = menuCount;
  return menuCount;
}

/* The human's choice (mandatory: a cancel reopens the menu). The menu holds only the matching cards, and it may sort them, so the
 * chosen entry is read by its card id (gDeckMenu.cards at currentPos, read before the menu is restored) and mapped to the first
 * matching undrawn Deck card with that id. Returns the Deck index, or 0xFF. */
static u8 PickDeckTopIndex(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 deckIndexMap[EXPANDED_GRAVEYARD_CAPACITY];
  u8 savedDeckMenu[sizeof(gDeckMenu)];
  u8 fixedDuelist = FixedOfTurnForDeckTop(run->controller);
  u8 menuCount;
  u16 chosenId;
  u8 deckIndex = 0xFF;
  u8 i;

  DECKMENU_SAVE();
  menuCount = LoadDeckTopMenu(step, run, deckIndexMap);
  if (menuCount == 0) {
    DECKMENU_RESTORE();
    return 0xFF;
  }
  if (menuCount == 1) {
    deckIndex = deckIndexMap[0];
    DECKMENU_RESTORE();
    return deckIndex;
  }

  DeckMenu_BeginDuelTrunkView();
  while (!DeckMenuMainPickConfirmWithLabels(sDeckTopPickLabels, ARRAY_COUNT(sDeckTopPickLabels)))
    ;
  chosenId = gDeckMenu.cards[gDeckMenu.currentPos];
  DECKMENU_RESTORE();
  DeckMenu_EndDuelTrunkView();

  for (i = 0; i < menuCount; i++) {
    if (gDuelDecks[fixedDuelist].cards[deckIndexMap[i]] == chosenId) {
      deckIndex = deckIndexMap[i];
      break;
    }
  }
  return deckIndex;
}

/* Moves the undrawn card at deckIndex to the top of the undrawn part, keeping the order of the cards above it. */
static void MoveDeckCardToTop(u8 fixedDuelist, u8 deckIndex)
{
  u16 cardId = gDuelDecks[fixedDuelist].cards[deckIndex];
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;
  u8 i;

  for (i = deckIndex; i > top; i--)
    gDuelDecks[fixedDuelist].cards[i] = gDuelDecks[fixedDuelist].cards[i - 1];
  gDuelDecks[fixedDuelist].cards[top] = cardId;
}

u8 EffectSkeleton_DeckToTopHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 fixedDuelist = FixedOfTurnForDeckTop(run->controller);

  if (DeckTopMatchingCount(step, run) == 0)
    return FALSE;
  if (HandOptionHolds(step) && FirstEmptyZoneInRow(gTurnHands[run->controller]) < 0)
    return FALSE;
  return UndrawnDeckCount(fixedDuelist) > 0;
}

enum DuelActionResult EffectSkeleton_DeckToTop(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 fixedDuelist = FixedOfTurnForDeckTop(run->controller);
  u8 deckIndex;
  u16 cardId;
  u8 toHand = FALSE;

  if (!EffectSkeleton_DeckToTopHasTarget(step, run))
    return DUEL_ACTION_NO_TARGET;

  if (Duel_IsRealPlayerDecision(fixedDuelist) && !gHideEffectText)
    deckIndex = PickDeckTopIndex(step, run);
  else
    deckIndex = FirstMatchingDeckIndex(step, run);
  if (deckIndex == 0xFF || deckIndex >= NumCardsInDeck(fixedDuelist))
    return DUEL_ACTION_NO_TARGET;
  cardId = gDuelDecks[fixedDuelist].cards[deckIndex];

  if (HandOptionHolds(step)) {
    if (Duel_IsRealPlayerDecision(fixedDuelist) && !gHideEffectText) {
      gHideEffectText = FALSE;
      toHand = Duel_PromptTwoOption(sDeckTopHandPrompt, CARD_NONE, FALSE) == 0;
    } else {
      toHand = TRUE;
    }
  }

  if (toHand) {
    /* Duel_AddDeckCardToHand takes the first card with this id, the same card the player chose. */
    if (Duel_AddDeckCardToHand(run->controller, cardId, TRUE) != DUEL_ACTION_OK)
      return DUEL_ACTION_NO_TARGET;
  } else {
    MoveDeckCardToTop(fixedDuelist, deckIndex);
    UpdateDuelGfxExceptField();
  }
  return DUEL_ACTION_OK;
}
