#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "ai_sim.h"
#include "effect.h"
#include "effect_system.h"
#include "expanded_card_hand.h"
#include "hand_ignition.h"

/* A HAND_IGNITION row of the card in handZone (the active duelist's hand): the row runs when its gate passes (the gate runs
 * first, Effect_QueryHandIgnition), so a card whose gate fails stays in the hand. TRUE only when the operation ran. */
u8 HandIgnition_TryAt(struct DuelCard *handZone)
{
  u16 cardId;

  if (handZone == NULL)
    return FALSE;
  cardId = handZone->id;
  if (cardId == CARD_NONE || !Effect_HasHandIgnition(cardId))
    return FALSE;
  if (Effect_QueryHandIgnition(cardId, handZone) != EFFECT_SHOULD_YES)
    return FALSE;

  return Effect_TryActivateHandIgnition(cardId, handZone) == EFFECT_DISPATCH_HANDLED;
}

/* The AI's hand ignition (AI_Main, ai_main_hooks.c): the active duelist's hand, in zone order, one activation per call. Never in
 * the AI batch simulation (the sim does not move hand cards). Each activation discards a hand card, so a caller's loop ends. */
u8 HandIgnition_AiTryOne(void)
{
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];
  u8 count = IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW;
  u8 i;

  if (gAiSimInBatch)
    return FALSE;

  for (i = 0; i < count; i++) {
    struct DuelCard *zone = SixCardHand_ZoneAtHandRow(handRow, i);

    if (zone == NULL)
      continue;
    if (HandIgnition_TryAt(zone))
      return TRUE;
  }
  return FALSE;
}
