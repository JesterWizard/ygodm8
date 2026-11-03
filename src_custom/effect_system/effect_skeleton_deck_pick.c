#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "deck_menu.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "expanded_graveyard.h"
#include "six_card_hand.h"

void UpdateDuelGfxExceptField(void);

/* PG20 SK_DECK_SELECT_OPP_PICK (Painful Choice): the controller selects a2 cards from its Deck, the opponent picks one of them,
 * that one goes to the controller's hand and the rest go to the Graveyard. The Deck menu pickers are the legacy Painful Choice
 * ones, moved here unchanged. The AI controller takes its best cards by heuristic (highest ATK monsters first); the AI opponent
 * takes the lowest-ATK monster of the five (the first card when none is a monster). */

static const u8 sDeckSelectPickLabels[] APPEND_RODATA = {
  DECK_MENU_PICK_LABEL_DETAILS,
  DECK_MENU_PICK_LABEL_SELECT_CARD,
};

#define DECK_SELECT_MAX 5

static u8 FixedOfTurn(u8 turnDuelist)
{
  if (gTurnDuelistBattleState[turnDuelist] == &gDuel.duelistbattleState[DUEL_PLAYER])
    return DUEL_PLAYER;

  return DUEL_OPPONENT;
}

static u8 OtherTurn(u8 turnDuelist)
{
  return turnDuelist == ACTIVE_DUELIST ? INACTIVE_DUELIST : ACTIVE_DUELIST;
}

/* Undrawn Deck cards of turnDuelist (the cards from the top of the Deck that have not been drawn). */
static u8 CountUndrawnDeckCards(u8 turnDuelist)
{
  u8 fixedDuelist = FixedOfTurn(turnDuelist);
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;

  if (deckSize <= top)
    return 0;

  return deckSize - top;
}

u8 EffectSkeleton_DeckSelectOppPickHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 count = step->a2 == 0 ? DECK_SELECT_MAX : (u8)step->a2;

  if (CountUndrawnDeckCards(run->controller) < count)
    return FALSE;

  return FirstEmptyZoneInRow(gTurnHands[run->controller]) >= 0;
}

/* Loads the Deck menu with the undrawn cards, skipping the indices in exclude. deckIndexOut gets the Deck index of each entry. */
static u8 LoadDeckMenuExcluding(u8 turnDuelist, const u8 *exclude, u8 excludeCount, u8 *deckIndexOut)
{
  u8 fixedDuelist = FixedOfTurn(turnDuelist);
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;
  u8 menuCount = 0;
  u8 i;
  u8 e;

  for (i = 0; i < EXPANDED_GRAVEYARD_CAPACITY; i++)
    gDeckMenu.cards[i] = CARD_NONE;

  for (i = top; i < deckSize; i++) {
    u8 skip = FALSE;

    for (e = 0; e < excludeCount; e++) {
      if (exclude[e] == i) {
        skip = TRUE;
        break;
      }
    }
    if (skip)
      continue;

    deckIndexOut[menuCount] = i;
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

/* The human's pick of one undrawn Deck card (the Deck menu). 0xFF on cancel. A single card, a CPU turn or a hidden text is taken
 * without the menu (the first undrawn card). */
static u8 PickDeckIndexExcluding(u8 turnDuelist, const u8 *exclude, u8 excludeCount)
{
  u8 deckIndexMap[EXPANDED_GRAVEYARD_CAPACITY];
  u8 menuCount;
  u8 savedDeckMenu[sizeof(gDeckMenu)];
  u8 deckIndex;
  u16 chosenId;
  u8 i;

  DECKMENU_SAVE();

  menuCount = LoadDeckMenuExcluding(turnDuelist, exclude, excludeCount, deckIndexMap);
  if (menuCount == 0) {
    DECKMENU_RESTORE();
    return 0xFF;
  }

  if (menuCount == 1 || WhoseTurn() != DUEL_PLAYER || gHideEffectText) {
    deckIndex = deckIndexMap[0];
    DECKMENU_RESTORE();
    return deckIndex;
  }

  DeckMenu_BeginDuelTrunkView();
  if (!DeckMenuMainPickConfirmWithLabels(sDeckSelectPickLabels, ARRAY_COUNT(sDeckSelectPickLabels))) {
    DECKMENU_RESTORE();
    DeckMenu_EndDuelTrunkView();
    return 0xFF;
  }

  /* PG30: the menu is shown sorted, so currentPos is a displayed position, not an index into deckIndexMap (Deck order). The chosen
   * entry is read by its card id (gDeckMenu.cards at currentPos, before the menu is restored) and mapped to the first undrawn Deck
   * card with that id, as the PG29 picker does (effect_skeleton_deck_top.c PickDeckTopIndex). */
  chosenId = gDeckMenu.cards[gDeckMenu.currentPos];
  DECKMENU_RESTORE();
  DeckMenu_EndDuelTrunkView();
  deckIndex = 0xFF;
  for (i = 0; i < menuCount; i++) {
    if (gDuelDecks[FixedOfTurn(turnDuelist)].cards[deckIndexMap[i]] == chosenId) {
      deckIndex = deckIndexMap[i];
      break;
    }
  }
  return deckIndex;
}

/* Takes the Deck card at deckIndex out of turnDuelist's Deck (undrawn cards only), then shuffles the undrawn part. */
static u8 TakeDeckCardAtIndex(u8 turnDuelist, u8 deckIndex, u16 *outId)
{
  u8 fixedDuelist = FixedOfTurn(turnDuelist);
  u16 cardId;

  if (deckIndex < gDuelDecks[fixedDuelist].cardsDrawn || deckIndex >= NumCardsInDeck(fixedDuelist))
    return FALSE;

  cardId = gDuelDecks[fixedDuelist].cards[deckIndex];
  if (Duel_RemoveDeckCardAt(turnDuelist, deckIndex, FALSE) != DUEL_ACTION_OK)
    return FALSE;

  Duel_ShuffleDeckFromDrawn(turnDuelist);
  *outId = cardId;
  return TRUE;
}

/* The AI's choice of one undrawn Deck card: the highest-ATK monster, else the first undrawn card (AiPickFromCandidates rule). */
static u8 AiBestDeckIndex(u8 turnDuelist)
{
  u8 fixedDuelist = FixedOfTurn(turnDuelist);
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;
  u8 best = 0xFF;
  u8 bestIsMonster = FALSE;
  u16 bestAtk = 0;
  u8 i;

  for (i = top; i < deckSize; i++) {
    u16 cardId = gDuelDecks[fixedDuelist].cards[i];

    if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER) {
      /* A non-monster is the fallback only while no monster has been seen. */
      if (best == 0xFF)
        best = i;
      continue;
    }
    SetCardInfo(cardId);
    if (!bestIsMonster || gCardInfo.atk > bestAtk) {
      best = i;
      bestAtk = gCardInfo.atk;
      bestIsMonster = TRUE;
    }
  }
  return best;
}

/* Takes up to count cards from turnDuelist's Deck into ids. The human picks each from the Deck menu (a cancel takes the rest from
 * the top); the AI takes its best by AiBestDeckIndex. Returns how many were taken. */
static u8 SelectFromDeck(u8 turnDuelist, u8 count, u16 *ids)
{
  u8 selected = 0;
  u8 i;

  for (i = 0; i < count; i++) {
    u8 deckIndex;
    u16 cardId;

    if (CountUndrawnDeckCards(turnDuelist) == 0)
      break;

    if (FixedOfTurn(turnDuelist) != DUEL_PLAYER || gHideEffectText)
      deckIndex = AiBestDeckIndex(turnDuelist);
    else
      deckIndex = PickDeckIndexExcluding(turnDuelist, NULL, 0);

    if (deckIndex == 0xFF) {
      /* The human cancelled the menu: the rest comes from the top, as the legacy card did. */
      while (selected < count && CountUndrawnDeckCards(turnDuelist) > 0) {
        u8 top = gDuelDecks[FixedOfTurn(turnDuelist)].cardsDrawn;

        if (!TakeDeckCardAtIndex(turnDuelist, top, &cardId))
          break;
        ids[selected++] = cardId;
      }
      break;
    }

    if (!TakeDeckCardAtIndex(turnDuelist, deckIndex, &cardId))
      break;
    ids[selected++] = cardId;
  }

  return selected;
}

/* The revealed cards as the Deck menu's list. */
static u8 LoadRevealedMenu(const u16 *ids, u8 count)
{
  u8 i;

  for (i = 0; i < EXPANDED_GRAVEYARD_CAPACITY; i++)
    gDeckMenu.cards[i] = CARD_NONE;

  for (i = 0; i < count; i++)
    gDeckMenu.cards[i] = ids[i];

  gDeckMenu.cost = 0;
  gDeckMenu.currentPos = 0;
  gDeckMenu.sortMode = 0;
  gDeckMenu.displayMode = 1;
  gDeckMenu.cardCount = count;
  return count;
}

/* The opponent's choice among the revealed cards (opponentTurn is the opposing turn duelist). A human opponent gets the Deck menu;
 * the AI takes the lowest-ATK monster (the first card when none is a monster). A hidden text or a single card is the AI's
 * choice. Returns the index in ids. */
static u8 OpponentPickAmongRevealed(u8 opponentTurn, const u16 *ids, u8 count)
{
  u8 savedDeckMenu[sizeof(gDeckMenu)];
  u8 chosen = 0;
  u8 i;

  if (count == 0)
    return 0xFF;

  if (count == 1 || gHideEffectText || FixedOfTurn(opponentTurn) != DUEL_PLAYER) {
    /* The AI opponent is the one that picks: the lowest-ATK monster, else the first card. */
    u8 found = FALSE;
    u16 lowest = 0;

    for (i = 0; i < count; i++) {
      if (GetTypeGroup(ids[i]) != TYPE_GROUP_MONSTER)
        continue;
      SetCardInfo(ids[i]);
      if (!found || gCardInfo.atk < lowest) {
        chosen = i;
        lowest = gCardInfo.atk;
        found = TRUE;
      }
    }
    return chosen;
  }

  DECKMENU_SAVE();
  LoadRevealedMenu(ids, count);
  DeckMenu_BeginDuelTrunkView();
  if (!DeckMenuMainPickConfirmWithLabels(sDeckSelectPickLabels, ARRAY_COUNT(sDeckSelectPickLabels))) {
    DECKMENU_RESTORE();
    DeckMenu_EndDuelTrunkView();
    return 0;
  }

  chosen = (u8)gDeckMenu.currentPos;
  DECKMENU_RESTORE();
  DeckMenu_EndDuelTrunkView();
  return chosen;
}

static void AddCardIdToHand(u8 turnDuelist, u16 cardId)
{
  s8 handZone;
  struct DuelCard *handSlot;

  handZone = FirstEmptyZoneInRow(gTurnHands[turnDuelist]);
  if (handZone < 0)
    return;

  handSlot = SixCardHand_ZoneAtHandRow(gTurnHands[turnDuelist], (u8)handZone);
  handSlot->id = cardId;
  handSlot->isFaceUp = FALSE;
  handSlot->isLocked = FALSE;
  handSlot->isDefending = FALSE;
  handSlot->unkTwo = 0;
  handSlot->unkThree = 0;
  handSlot->unk4 = 0;
  handSlot->willChangeSides = FALSE;
  ResetPermStage(handSlot);
  ResetTempStage(handSlot);
}

enum DuelActionResult EffectSkeleton_DeckSelectOppPick(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u16 revealed[DECK_SELECT_MAX];
  u8 count = step->a2 == 0 ? DECK_SELECT_MAX : (u8)step->a2;
  u8 selected;
  u8 keepIndex;
  u8 i;

  if (count > DECK_SELECT_MAX)
    return DUEL_ACTION_INVALID;
  if (!EffectSkeleton_DeckSelectOppPickHasTarget(step, run))
    return DUEL_ACTION_NO_TARGET;

  selected = SelectFromDeck(run->controller, count, revealed);
  if (selected == 0)
    return DUEL_ACTION_NO_TARGET;

  keepIndex = OpponentPickAmongRevealed(OtherTurn(run->controller), revealed, selected);
  if (keepIndex >= selected)
    keepIndex = 0;

  AddCardIdToHand(run->controller, revealed[keepIndex]);
  for (i = 0; i < selected; i++) {
    if (i != keepIndex)
      GraveyardExpand_PushTurn(run->controller, revealed[i]);
  }

  if (!gHideEffectText)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}
