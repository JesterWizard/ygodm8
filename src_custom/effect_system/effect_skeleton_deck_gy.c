#include "global.h"
#include "common-chax.h"
#include "duel.h"
#include "duel_helpers.h"
#include "ai_sim.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "expanded_graveyard.h"

void UpdateDuelGfxExceptField(void);

/* PG31 SK_SWAP_DECK_GRAVEYARD (Exchange of the Spirit): for one fixed duelist, the Graveyard becomes the Deck (the Graveyard's
 * order, bottom to top, is the Deck's order), and the undrawn Deck cards become the Graveyard. The cards drawn from the Deck
 * (before cardsDrawn) are in the hand or on the field, so they do not move. The new Deck is shuffled from its first card.
 * The caller has checked the Graveyard expansion (the vanilla single Graveyard slot cannot hold 15 cards). */
static void SwapDeckGraveyardOf(u8 fixedDuelist)
{
  u16 gyCards[EXPANDED_GRAVEYARD_CAPACITY];
  u16 undrawn[41];
  u8 gyCount;
  u8 undrawnCount;
  u8 deckSize;
  u8 top;
  u8 turnDuelist;
  u8 i;

  gyCount = GraveyardExpand_GetCount(fixedDuelist);
  if (gyCount > EXPANDED_GRAVEYARD_CAPACITY)
    gyCount = EXPANDED_GRAVEYARD_CAPACITY;
  for (i = 0; i < gyCount; i++)
    gyCards[i] = GraveyardExpand_GetCardAt(fixedDuelist, i);

  deckSize = NumCardsInDeck(fixedDuelist);
  top = gDuelDecks[fixedDuelist].cardsDrawn;
  undrawnCount = (deckSize > top) ? (u8)(deckSize - top) : 0;
  for (i = 0; i < undrawnCount; i++)
    undrawn[i] = gDuelDecks[fixedDuelist].cards[top + i];

  while (GraveyardExpand_GetCount(fixedDuelist) > 0)
    GraveyardExpand_PopFixed(fixedDuelist);
  for (i = 0; i < undrawnCount; i++)
    GraveyardExpand_PushFixed(fixedDuelist, undrawn[i]);

  for (i = 0; i < ARRAY_COUNT(gDuelDecks[fixedDuelist].cards); i++)
    gDuelDecks[fixedDuelist].cards[i] = CARD_NONE;
  for (i = 0; i < gyCount; i++)
    gDuelDecks[fixedDuelist].cards[i] = gyCards[i];
  gDuelDecks[fixedDuelist].cardsDrawn = 0;

  GraveyardExpand_SyncLegacyTop(fixedDuelist);
  turnDuelist = (gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[fixedDuelist])
      ? ACTIVE_DUELIST
      : INACTIVE_DUELIST;
  Duel_ShuffleDeckFromDrawn(turnDuelist);
}

enum DuelActionResult EffectSkeleton_SwapDeckGraveyard(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  (void)run;
  if (step->a0 != EFFECT_WHO_BOTH)
    return DUEL_ACTION_INVALID;
  if (!GraveyardExpand_IsEnabled())
    return DUEL_ACTION_NO_TARGET;
  /* The AI batch simulation does not move cards (the Graveyard mutations are suppressed there), so the step counts as done. */
  if (AiSimSuppressesGraveyardMutations())
    return DUEL_ACTION_OK;

  SwapDeckGraveyardOf(DUEL_PLAYER);
  SwapDeckGraveyardOf(DUEL_OPPONENT);
  UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}
