#include "global.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "ai_actions.h"
#include "ai_decision.h"
#include "effect_unique.h"

/* DT6: one card per duelist on the field (a Trap whose text says "You can only control 1"). */
u8 EffectUnique_IsUniqueOnField(u16 cardId)
{
  return cardId == SOUL_LEVY;
}

u8 EffectUnique_FixedBackrowCopies(u8 fixedDuelist, u16 cardId)
{
  u8 backrow;
  u8 col;
  u8 n = 0;

  if (fixedDuelist > DUEL_OPPONENT || cardId == CARD_NONE)
    return 0;
  backrow = fixedDuelist == DUEL_PLAYER ? PLAYER_BACKROW : OPPONENT_BACKROW;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gFixedZones[backrow][col];

    if (zone != NULL && zone->id == cardId)
      n++;
  }
  return n;
}

u8 EffectUnique_BlocksPlacement(u8 fixedDuelist, u16 cardId)
{
  if (!EffectUnique_IsUniqueOnField(cardId))
    return FALSE;
  return EffectUnique_FixedBackrowCopies(fixedDuelist, cardId) > 0;
}

/* The AI's candidate action index is a Set from hand (a trap into the active duelist's backrow): the hand card is the template's
 * primary zone (ai_action_table_generated.inc: zones[0] is the hand slot 0x40 + col, zones[1] the backrow). */
u8 EffectUnique_AiSetBlocked(u16 actionIndex)
{
  struct AiDecodedAction decoded;
  u8 fixedDuelist = Duel_FixedDuelistForTurnDuelist(ACTIVE_DUELIST);
  u8 backrow = fixedDuelist == DUEL_PLAYER ? PLAYER_BACKROW : OPPONENT_BACKROW;
  u8 col;
  u8 any = FALSE;

  /* Cheap first: the decode runs for every candidate, so skip it unless a unique card is on the active duelist's backrow. */
  for (col = 0; col < MAX_ZONES_IN_ROW && !any; col++) {
    struct DuelCard *zone = gFixedZones[backrow][col];

    if (zone != NULL && EffectUnique_IsUniqueOnField(zone->id))
      any = TRUE;
  }
  if (!any)
    return FALSE;

  AiDecodeActionIndex(actionIndex, &decoded);
  if (!IsAiSetTrapAction(decoded.action) || decoded.primaryCardId == CARD_NONE)
    return FALSE;
  return EffectUnique_BlocksPlacement(fixedDuelist, decoded.primaryCardId);
}
