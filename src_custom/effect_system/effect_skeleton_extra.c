#include "global.h"
#include "effect.h"
#include "common-chax.h"
#include "configs/runtime.h"
#include "constants/card_enums.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "duel_prompt.h"
#include "archlord_kristya.h"
#include "deck_menu.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "player_decks.h"
#include "removed_from_play.h"

/* PG39 summon sources for SK_SPECIAL_SUMMON (the generator writes them; effect_skeleton_ops.c hands the step over here).
 *
 * BANISHED (Dimension Fusion): each duelist Special Summons its own removed-from-play monsters into its monster row until the
 * row is full or no matching card is left (count ALL). "who" BOTH runs the controller's side first, then the opponent's. Each
 * summon takes the card out of the list only when it succeeded. The legacy gate also refused when Archlord Kristya locks Special
 * Summons (ArchlordKristya_IsSpecialSummonLocked) or the zone is off (RemovedFromPlay_IsEnabled); both are kept here.
 *
 * EXTRA_DECK (Metamorphosis): the active Extra Deck, which the legacy reads for both duelists (ActiveExtraDeck: the player's
 * selected deck, whatever the turn). The candidates are the cards that match the filter, each name once. One card: taken
 * without a menu. More than one: the player's Deck menu (mandatory, a cancel asks again, since the Tribute is already paid),
 * or the AI's highest base ATK. The chosen card leaves the Extra Deck (ExtraDeck_TryRemoveCard), then is Special Summoned. */

u8 ExtraDeck_TryRemoveCard(u16 cardId);

static const u8 sExtraPickLabels[] APPEND_RODATA = {
  DECK_MENU_PICK_LABEL_DETAILS,
  DECK_MENU_PICK_LABEL_SELECT_CARD,
};

static u8 OtherTurnDuelist(u8 turnDuelist)
{
  return turnDuelist == ACTIVE_DUELIST ? INACTIVE_DUELIST : ACTIVE_DUELIST;
}

static u8 SourceOf(const struct EffectScriptStep *step)
{
  return (u8)(step->a1 & EFFECT_STEP_A1_MASK);
}

u8 EffectSkeleton_SummonIsBanishedOrExtra(const struct EffectScriptStep *step)
{
  return step != NULL && (SourceOf(step) == EFFECT_ZONE_BANISHED || SourceOf(step) == EFFECT_ZONE_EXTRA_DECK);
}

/* ---- the Extra Deck (as the legacy Metamorphosis reads it) ----------------------------- */

static u16 *ActiveExtraDeck(void)
{
  switch (gActiveDeckIndex) {
  case 1:
    return gPlayerDeck1ExtraDeck;
  case 2:
    return gPlayerDeck2ExtraDeck;
  case 3:
    return gPlayerDeck3ExtraDeck;
  default:
    return gPlayerDeck1ExtraDeck;
  }
}

/* A monster of the Extra Deck that matches the filter. The zone is NULL: the PG39 filters carry no zone keys (the generator
 * refuses them on these sources). */
static u8 ExtraCardMatches(u16 cardId, u16 filterIndex, const struct EffectRunCtx *run)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  return EffectFilter_MatchCard(filterIndex, cardId, NULL, run);
}

u8 ExtraHoldsWithLast(u16 filterIndex, u16 lastCardId, const struct EffectRunCtx *run)
{
  struct EffectRunCtx probe;
  struct EffectLastCard fake;
  u16 *extra;
  u8 i;

  if (run == NULL || lastCardId == CARD_NONE || !gRuntimeConfig.enable_extra_deck)
    return FALSE;

  probe = *run;
  EffectLastCard_Set(&fake, lastCardId, Duel_FixedDuelistForTurnDuelist(run->controller));
  probe.last = &fake;
  extra = ActiveExtraDeck();
  for (i = 0; i < EXTRA_DECK_SIZE; i++) {
    if (ExtraCardMatches(extra[i], filterIndex, &probe))
      return TRUE;
  }
  return FALSE;
}

/* The gate before the Tribute: no LAST CARD yet, so each monster of the controller stands in for the tributed one. */
static u8 ExtraGateHoldsBeforeTribute(u16 filterIndex, const struct EffectRunCtx *run)
{
  struct DuelCard *zone;
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gTurnZones[Duel_TurnMonsterRowForDuelist(run->controller)][col];
    if (zone != NULL && zone->id != CARD_NONE && ExtraHoldsWithLast(filterIndex, zone->id, run))
      return TRUE;
  }
  return FALSE;
}

/* INF7: the filter flags that read LAST CARD (Level, ATK or the Extra/Deck Level relations). Only a step with one of them needs a
 * monster to stand in for the tributed card before the Tribute; any other step (e.g. Instant Fusion's Level 5 or lower Fusion) scans
 * the Extra Deck directly, so an empty monster row does not block it. */
#define EXTRA_SUMMON_LAST_DEPENDENT_FLAGS2 (EFFECT_FILTER2_LEVEL_REL_LAST | EFFECT_FILTER2_ATK_LE_LAST | EFFECT_FILTER2_LEVEL_LT_LAST \
                                            | EFFECT_FILTER2_DECK_LEVEL_REL | EFFECT_FILTER2_EXTRA_LEVEL_REL)

static u8 ExtraSummonHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u16 *extra;
  u8 i;

  if (!gRuntimeConfig.enable_extra_deck)
    return FALSE;
  if ((run->last == NULL || run->last->cardId == CARD_NONE)
      && (EffectFilter_Get(step->filter)->flags2 & EXTRA_SUMMON_LAST_DEPENDENT_FLAGS2) != 0)
    return ExtraGateHoldsBeforeTribute(step->filter, run);

  extra = ActiveExtraDeck();
  for (i = 0; i < EXTRA_DECK_SIZE; i++) {
    if (ExtraCardMatches(extra[i], step->filter, run))
      return TRUE;
  }
  return FALSE;
}

static u8 CollectExtraCandidates(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                 u16 *targets, u8 maxOut)
{
  u16 *extra = ActiveExtraDeck();
  u8 count = 0;
  u8 i;
  u8 j;

  if (!gRuntimeConfig.enable_extra_deck)
    return 0;
  for (i = 0; i < EXTRA_DECK_SIZE && count < maxOut; i++) {
    u16 cardId = extra[i];

    if (!ExtraCardMatches(cardId, step->filter, run))
      continue;
    for (j = 0; j < count; j++) {
      if (targets[j] == cardId)
        break;
    }
    if (j == count)
      targets[count++] = cardId;
  }
  return count;
}

static u16 PlayerPickExtraCard(const u16 *targets, u8 count)
{
  u8 savedDeckMenu[sizeof(gDeckMenu)];
  u16 chosenId;
  u8 i;

  DECKMENU_SAVE();
  for (i = 0; i < EXTRA_DECK_SIZE; i++)
    gDeckMenu.cards[i] = CARD_NONE;
  for (i = 0; i < count; i++)
    gDeckMenu.cards[i] = targets[i];

  gDeckMenu.cost = 0;
  gDeckMenu.currentPos = 0;
  gDeckMenu.sortMode = 0;
  gDeckMenu.displayMode = 1;
  gDeckMenu.cardCount = count;

  DeckMenu_BeginDuelTrunkView();
  if (!DeckMenuMainPickConfirmWithLabels(sExtraPickLabels, ARRAY_COUNT(sExtraPickLabels))) {
    DECKMENU_RESTORE();
    DeckMenu_EndDuelTrunkView();
    return CARD_NONE;
  }

  chosenId = gDeckMenu.cards[gDeckMenu.currentPos];
  DECKMENU_RESTORE();
  DeckMenu_EndDuelTrunkView();
  return chosenId;
}

static u16 AiPickExtraCard(const u16 *targets, u8 count)
{
  u8 i;
  u16 chosenId = CARD_NONE;
  u16 bestAtk = 0;

  for (i = 0; i < count; i++) {
    SetCardInfo(targets[i]);
    if (chosenId == CARD_NONE || gCardInfo.atk > bestAtk) {
      chosenId = targets[i];
      bestAtk = gCardInfo.atk;
    }
  }
  return chosenId;
}

/* PG40 (Magical Scientist): the Special Summon position of an EXTRA_DECK step (the high byte of s0). CHOICE is the player's
 * Attack or Defense pick; the AI takes Attack, as the legacy card. */
static u8 ExtraSummonPositionOf(const struct EffectScriptStep *step)
{
  return (u8)(((u16)step->s0 >> EFFECT_SUMMON_POS_SHIFT) & 0xFF);
}

static const u8 sText_ExtraSummonPositionPrompt[] APPEND_RODATA = "Special Summon in which position?#0  Attack Position#0  Defense Position";

/* TRUE when the summon goes to Defense Position: the position is DEFENSE, or CHOICE and the player picks its second option. */
static u8 ExtraSummonIsDefense(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u8 position = ExtraSummonPositionOf(step);
  u8 hideEffectText;
  u8 answer;

  if (position == EFFECT_SUMMON_POS_DEFENSE)
    return TRUE;
  if (position != EFFECT_SUMMON_POS_CHOICE)
    return FALSE;
  if (!Duel_IsRealPlayerDecision(Duel_FixedDuelistForTurnDuelist(run->controller)))
    return FALSE;

  hideEffectText = gHideEffectText;
  gHideEffectText = FALSE;
  answer = Duel_PromptTwoOption(sText_ExtraSummonPositionPrompt, CARD_NONE, FALSE);
  gHideEffectText = hideEffectText;
  return answer == 1;
}

static enum DuelActionResult SummonExtraDeck(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  u16 targets[EXTRA_DECK_SIZE];
  u8 count;
  u16 chosenId = CARD_NONE;
  u8 summonTurn = run->controller;
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);
  enum DuelActionResult result;
  s8 cell;

  count = CollectExtraCandidates(step, run, targets, ARRAY_COUNT(targets));
  if (count == 0)
    return DUEL_ACTION_NO_TARGET;
  if (FirstEmptyZoneInRow(gTurnZones[Duel_TurnMonsterRowForDuelist(summonTurn)]) < 0)
    return DUEL_ACTION_NO_ZONE;

  if (count == 1) {
    chosenId = targets[0];
  } else if (WhoseTurn() == DUEL_PLAYER) {
    /* Mandatory: the Tribute is paid before this step, so a cancel asks again. */
    while (chosenId == CARD_NONE && IsDuelOver() != TRUE)
      chosenId = PlayerPickExtraCard(targets, count);
    if (chosenId == CARD_NONE)
      return DUEL_ACTION_DUEL_OVER;
  } else {
    chosenId = AiPickExtraCard(targets, count);
  }

  /* PG40: the position is asked before the card leaves the Extra Deck (a cancel is not possible: the prompt has two options). */
  if (ExtraSummonIsDefense(step, run))
    opts.mode = DUEL_SUMMON_SPECIAL_FACE_UP_DEF;

  if (!ExtraDeck_TryRemoveCard(chosenId))
    return DUEL_ACTION_NO_TARGET;

  cell = (s8)FirstEmptyZoneInRow(gTurnZones[Duel_TurnMonsterRowForDuelist(summonTurn)]);
  result = Duel_SpecialSummonMonsterId(summonTurn, chosenId, opts);
  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  if (result == DUEL_ACTION_OK) {
    /* PG25 / PG40: the monster is LAST CARD (a bind or the End Phase record); PG40 records the return to the Extra Deck. */
    EffectSkeleton_NoteSummonedLast(run, summonTurn, cell);
    if ((step->s0 & EFFECT_SUMMON_RETURN_EXTRA_AT_END) != 0 && cell >= 0)
      EffectSkeleton_RecordEndPhaseReturn(gTurnZones[Duel_TurnMonsterRowForDuelist(summonTurn)][cell]);
  }
  return result;
}

/* ---- BANISHED (the removed-from-play list of each duelist) ----------------------------- */

static u8 BanishedMatches(u16 cardId, u16 filterIndex, const struct EffectRunCtx *run)
{
  if (cardId == CARD_NONE || !Duel_CardIsMonster(cardId) || Duel_CardCannotBeSpecialSummoned(cardId))
    return FALSE;
  if (ArchlordKristya_BlocksSpecialSummon(cardId))
    return FALSE;
  return EffectFilter_MatchCard(filterIndex, cardId, NULL, run);
}

static s16 FindBanishedIndex(u8 fixedDuelist, u16 filterIndex, const struct EffectRunCtx *run)
{
  u8 count = RemovedFromPlay_GetCount(fixedDuelist);
  u8 i;

  for (i = 0; i < count; i++) {
    if (BanishedMatches(RemovedFromPlay_GetCardAt(fixedDuelist, i), filterIndex, run))
      return (s16)i;
  }
  return -1;
}

static u8 BanishedSourceOpen(void)
{
  return RemovedFromPlay_IsEnabled() && !ArchlordKristya_IsSpecialSummonLocked();
}

/* One from_who list into one to_who row (the same duelist for the BOTH sides). */
static u8 BanishedPairHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run, u8 fromTurn,
                                u8 summonTurn)
{
  u8 fixedDuelist = Duel_FixedDuelistForTurnDuelist(fromTurn);

  if (FirstEmptyZoneInRow(gTurnZones[Duel_TurnMonsterRowForDuelist(summonTurn)]) < 0)
    return FALSE;
  return FindBanishedIndex(fixedDuelist, step->filter, run) >= 0;
}

static enum DuelActionResult BanishedPairSummon(const struct EffectScriptStep *step, const struct EffectRunCtx *run,
                                                u8 fromTurn, u8 summonTurn)
{
  u8 fixedDuelist = Duel_FixedDuelistForTurnDuelist(fromTurn);
  u16 limit = step->a2 == EFFECT_COUNT_ALL ? 0xFFFF : step->a2;
  u16 done = 0;
  enum DuelActionResult lastErr = DUEL_ACTION_NO_TARGET;
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);

  while (done < limit) {
    s16 index;
    u16 cardId;
    enum DuelActionResult result;

    if (FirstEmptyZoneInRow(gTurnZones[Duel_TurnMonsterRowForDuelist(summonTurn)]) < 0) {
      lastErr = DUEL_ACTION_NO_ZONE;
      break;
    }
    index = FindBanishedIndex(fixedDuelist, step->filter, run);
    if (index < 0)
      break;

    cardId = RemovedFromPlay_GetCardAt(fixedDuelist, (u8)index);
    result = Duel_SpecialSummonMonsterId(summonTurn, cardId, opts);
    if (result != DUEL_ACTION_OK && result != DUEL_ACTION_DUEL_OVER) {
      lastErr = result;
      break;
    }
    RemovedFromPlay_RemoveAt(fixedDuelist, (u8)index);
    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    done++;
  }

  if (IsDuelOver() == TRUE)
    return DUEL_ACTION_DUEL_OVER;
  return done > 0 ? DUEL_ACTION_OK : lastErr;
}

static u8 SourceWhoIsBoth(const struct EffectScriptStep *step)
{
  return (u8)(((u16)step->s0) & 0xFF) == EFFECT_WHO_BOTH;
}

/* The turn duelist a who value names: SELF is the controller, OPP the other one (the same map as WhoDuelistAt). */
static u8 TurnDuelistOfWho(u8 who, u8 controller)
{
  return who == EFFECT_WHO_OPP ? OtherTurnDuelist(controller) : controller;
}

u8 EffectSkeleton_SummonBanishedOrExtraHasTarget(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  if (SourceOf(step) == EFFECT_ZONE_EXTRA_DECK)
    return ExtraSummonHasTarget(step, run);
  if (!BanishedSourceOpen())
    return FALSE;
  if (SourceWhoIsBoth(step)) {
    return BanishedPairHasTarget(step, run, run->controller, run->controller)
        || BanishedPairHasTarget(step, run, OtherTurnDuelist(run->controller), OtherTurnDuelist(run->controller));
  }
  return BanishedPairHasTarget(step, run, TurnDuelistOfWho((u8)(((u16)step->s0) & 0xFF), run->controller),
                               TurnDuelistOfWho(step->a0, run->controller));
}

enum DuelActionResult EffectSkeleton_SummonBanishedOrExtra(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  enum DuelActionResult result;

  if (SourceOf(step) == EFFECT_ZONE_EXTRA_DECK)
    return SummonExtraDeck(step, run);
  if (!BanishedSourceOpen())
    return DUEL_ACTION_NO_TARGET;

  if (SourceWhoIsBoth(step)) {
    enum DuelActionResult second;

    /* The controller's list first, then the opponent's (each into its own row). The second side runs even when the first
     * found nothing, as the legacy did. */
    result = BanishedPairSummon(step, run, run->controller, run->controller);
    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    second = BanishedPairSummon(step, run, OtherTurnDuelist(run->controller), OtherTurnDuelist(run->controller));
    if (IsDuelOver() == TRUE)
      return DUEL_ACTION_DUEL_OVER;
    return (result == DUEL_ACTION_OK || second == DUEL_ACTION_OK) ? DUEL_ACTION_OK : second;
  }
  return BanishedPairSummon(step, run, TurnDuelistOfWho((u8)(((u16)step->s0) & 0xFF), run->controller),
                            TurnDuelistOfWho(step->a0, run->controller));
}
