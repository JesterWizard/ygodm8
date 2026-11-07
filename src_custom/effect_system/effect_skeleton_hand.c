#include "global.h"
#include "common-chax.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_events.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "exchange_hand_selection.h"
#include "expanded_card_hand.h"

/* PG20 hand blocks: SK_SET_FROM_HAND (Dust Tornado's optional Set) and SK_HAND_EXCHANGE (Exchange). Both reuse the hand-pick
 * UI of the skeleton picks (EffectSkeleton_PlayerPickHandCard, EffectSkeleton_PlayerPickOppHand) and the AI heuristic
 * (AiPickFromCandidates). Neither opens a UI in an AI simulation (gHideEffectText). */

void UpdateAllDuelGfx(void);
void UpdateDuelGfxExceptField(void);

static u8 FixedOfTurn(u8 turnDuelist)
{
  if (gTurnDuelistBattleState[turnDuelist] == &gDuel.duelistbattleState[DUEL_PLAYER])
    return DUEL_PLAYER;
  return DUEL_OPPONENT;
}

static u8 OtherTurnDuelist(u8 turnDuelist)
{
  return turnDuelist == ACTIVE_DUELIST ? INACTIVE_DUELIST : ACTIVE_DUELIST;
}

static u8 BackrowRowOfTurn(u8 turnDuelist)
{
  return turnDuelist == ACTIVE_DUELIST ? ACTIVE_DUELIST_BACKROW : INACTIVE_DUELIST_BACKROW;
}

/* The filled hand zones of turnDuelist that match filter, in column order. Returns the count (at most EFFECT_SKEL_PICK_MAX). */
static u8 MatchingHandZones(u8 turnDuelist, u16 filter, const struct EffectRunCtx *run, struct DuelCard **out)
{
  struct DuelCard *zone;
  u8 n = 0;
  u8 col;

  for (col = 0; col < ExpandedHand_MaxSlots() && n < EFFECT_SKEL_PICK_MAX; col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[turnDuelist], col);
    if (zone == NULL || zone->id == CARD_NONE)
      continue;
    if (!EffectFilter_MatchCard(filter, zone->id, zone, run))
      continue;
    out[n++] = zone;
  }
  return n;
}

/* Every filled zone of turnDuelist's hand (no filter). */
static u8 FilledHandZones(u8 turnDuelist, struct DuelCard **out)
{
  struct DuelCard *zone;
  u8 n = 0;
  u8 col;

  for (col = 0; col < ExpandedHand_MaxSlots() && n < EFFECT_SKEL_PICK_MAX; col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[turnDuelist], col);
    if (zone != NULL && zone->id != CARD_NONE)
      out[n++] = zone;
  }
  return n;
}

/* A hand card placed into a zone (a Set, or the card an exchange gives): the fields a placed card starts with. */
static void PlaceHandCard(struct DuelCard *dst, const struct DuelCard *held, u8 faceUp)
{
  *dst = *held;
  dst->isFaceUp = faceUp;
  dst->isLocked = FALSE;
  dst->isDefending = FALSE;
  dst->unk4 = 0;
  dst->unkTwo = 0;
  dst->unkThree = 0;
  dst->willChangeSides = FALSE;
  ResetPermStage(dst);
  ResetTempStage(dst);
}

/* ---- SK_SET_FROM_HAND ----------------------------------------------------------------------- */

enum DuelActionResult EffectSkeleton_SetFromHand(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *handZone;
  struct DuelCard *backrowZone;
  struct DuelCard held;
  u8 turnDuelist = run->controller;
  u8 n;
  s8 backCol;

  n = MatchingHandZones(turnDuelist, step->filter, run, candidates);
  if (n == 0)
    return DUEL_ACTION_NO_TARGET;

  backCol = FirstEmptyZoneInRow(gTurnZones[BackrowRowOfTurn(turnDuelist)]);
  if (backCol < 0)
    return DUEL_ACTION_NO_TARGET;

  if (FixedOfTurn(turnDuelist) == DUEL_PLAYER && !gHideEffectText) {
    /* The human may decline: a cancel on the hand row is "no Set", and the rest of the activation goes on. */
    handZone = EffectSkeleton_PlayerPickHandCard(candidates, n);
    if (handZone == NULL)
      return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_NO_TARGET;
  } else {
    handZone = candidates[0];
  }

  held = *handZone;
  EffectEvent_ClearZoneNoSend(handZone);

  backrowZone = gTurnZones[BackrowRowOfTurn(turnDuelist)][(u8)backCol];
  PlaceHandCard(backrowZone, &held, FALSE);

  if (!gHideEffectText)
    UpdateDuelGfxExceptField();
  return DUEL_ACTION_OK;
}

/* ---- SK_HAND_EXCHANGE ----------------------------------------------------------------------- */

u8 EffectSkeleton_HandExchangeHasTarget(const struct EffectRunCtx *run)
{
  struct DuelCard *candidates[EFFECT_SKEL_PICK_MAX];

  (void)run;
  if (FilledHandZones(ACTIVE_DUELIST, candidates) == 0)
    return FALSE;
  return FilledHandZones(INACTIVE_DUELIST, candidates) > 0;
}

/* Reveals every card of turnDuelist's hand (Exchange: both hands are shown). */
static void RevealHand(u8 turnDuelist)
{
  struct DuelCard *zone;
  u8 col;

  for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
    zone = ExpandedHand_ZoneAtHandRow(gTurnHands[turnDuelist], col);
    if (zone != NULL && zone->id != CARD_NONE)
      zone->isFaceUp = TRUE;
  }
}

enum DuelActionResult EffectSkeleton_HandExchange(const struct EffectRunCtx *run)
{
  struct DuelCard *aiCandidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *humanCandidates[EFFECT_SKEL_PICK_MAX];
  struct DuelCard *fromAi;
  struct DuelCard *fromHuman;
  struct DuelCard heldAi;
  struct DuelCard heldHuman;
  u8 humanTurn;
  u8 aiTurn;
  u8 nAi;
  u8 nHuman;

  humanTurn = FixedOfTurn(ACTIVE_DUELIST) == DUEL_PLAYER ? ACTIVE_DUELIST : INACTIVE_DUELIST;
  aiTurn = OtherTurnDuelist(humanTurn);

  nAi = FilledHandZones(aiTurn, aiCandidates);
  nHuman = FilledHandZones(humanTurn, humanCandidates);
  if (nAi == 0 || nHuman == 0)
    return DUEL_ACTION_NO_TARGET;

  RevealHand(ACTIVE_DUELIST);
  RevealHand(INACTIVE_DUELIST);

  /* The human takes one card of the AI's hand (the revealed-hand pick, no cancel); the AI takes its best card of the human's. */
  if (!gHideEffectText)
    fromAi = EffectSkeleton_PlayerPickOppHand(gTurnHands[aiTurn]);
  else
    fromAi = AiPickFromCandidates(aiCandidates, nAi);
  if (fromAi == NULL)
    return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_NO_TARGET;

  fromHuman = AiPickFromCandidates(humanCandidates, nHuman);

  /* Both cards move at once: each is held, then both slots are cleared and each is placed in the other hand. */
  heldAi = *fromAi;
  heldHuman = *fromHuman;
  EffectEvent_ClearZoneNoSend(fromAi);
  EffectEvent_ClearZoneNoSend(fromHuman);

  /* The card that goes to the INACTIVE side is face-up, the card the ACTIVE side takes is not (the legacy Exchange). */
  PlaceHandCard(fromAi, &heldHuman, humanTurn == INACTIVE_DUELIST ? FALSE : TRUE);
  PlaceHandCard(fromHuman, &heldAi, humanTurn == ACTIVE_DUELIST ? FALSE : TRUE);

  if (gHideEffectText)
    return DUEL_ACTION_OK;
  if (humanTurn == ACTIVE_DUELIST)
    EffectSkeleton_ShowOppHandResult();
  else
    UpdateAllDuelGfx();
  return DUEL_ACTION_OK;
}
