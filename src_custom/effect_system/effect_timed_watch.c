#include "global.h"
#include "common-chax.h"
#include "card.h"
#include "constants/card_ids.h"
#include "ai_sim.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_events.h"
#include "effect_skeleton.h"
#include "effect_timed_watch.h"

/* PG42 timed draw watch (see effect_timed_watch.h). The slots are EWRAM (asm/ram_map_ewram.s), AI-backed. */

void EffectTimedWatch_Start(u8 fixedDuelist, u8 turns, u16 atkMax, u16 cardId)
{
  u8 best = 0;
  u8 i;

  if (fixedDuelist > DUEL_OPPONENT || turns == 0)
    return;

  for (i = 0; i < EFFECT_DRAW_WATCH_SLOTS; i++) {
    if (gEffectDrawWatch[i].turns == 0) {
      best = i;
      break;
    }
    if (gEffectDrawWatch[i].turns < gEffectDrawWatch[best].turns)
      best = i;
  }

  gEffectDrawWatch[best].fixedDuelist = fixedDuelist;
  gEffectDrawWatch[best].turns = turns;
  gEffectDrawWatch[best].atkMax = atkMax;
  gEffectDrawWatch[best].cardId = cardId;
}

/* A drawn card of a watched duelist: a monster with ATK at or below a watch's atkMax goes to the Graveyard (a draw, not a choice).
 * Not in the AI simulation, where the draw is not a real card move. The send is a destroy by a card effect (SENT_BY_EFFECT). */
void EffectTimedWatch_OnCardDrawn(u8 fixedDuelist, struct DuelCard *zone)
{
  u8 i;

  if (gAiSimInBatch || zone == NULL || zone->id == CARD_NONE || fixedDuelist > DUEL_OPPONENT)
    return;
  if (GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER)
    return;

  for (i = 0; i < EFFECT_DRAW_WATCH_SLOTS; i++) {
    struct EffectDrawWatch *watch = &gEffectDrawWatch[i];

    if (watch->turns == 0 || watch->fixedDuelist != fixedDuelist)
      continue;
    if (gCardData_NEW[zone->id].atk > watch->atkMax)
      continue;

    Duel_ShowEffectText(watch->cardId);
    EffectEvent_SetSentToGyCause(EFFECT_EVENT_SENT_BY_EFFECT);
    ClearZoneAndSendMonToGraveyard(zone, Duel_TurnDuelistForFixedDuelist(fixedDuelist));
    EffectEvent_SetSentToGyCause(0);
    return;
  }
}

void EffectTimedWatch_OnEndPhase(u8 endedFixedDuelist)
{
  u8 i;

  for (i = 0; i < EFFECT_DRAW_WATCH_SLOTS; i++) {
    struct EffectDrawWatch *watch = &gEffectDrawWatch[i];

    if (watch->turns == 0 || watch->fixedDuelist != endedFixedDuelist)
      continue;
    watch->turns--;
    if (watch->turns == 0)
      watch->cardId = CARD_NONE;
  }
}

void EffectTimedWatch_ResetAll(void)
{
  u8 i;

  for (i = 0; i < EFFECT_DRAW_WATCH_SLOTS; i++) {
    gEffectDrawWatch[i].fixedDuelist = 0;
    gEffectDrawWatch[i].turns = 0;
    gEffectDrawWatch[i].atkMax = 0;
    gEffectDrawWatch[i].cardId = CARD_NONE;
  }
}
