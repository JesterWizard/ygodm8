#include "global.h"
#include "configs/runtime.h"
#include "duel.h"
#include "duel_prompt.h"
#include "effect_optional.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"

/* The labeled prompt for an optional row: the question, then the two answers. Yes is the first option, No the second (the
 * decline). No "#2" name here: a card name wraps to two lines in the 4-line textbox and pushes the options off the box. The
 * card's name is in the duel's info bar (the card that is activating). */
static const u8 sText_OptionalEffectPrompt[] APPEND_RODATA = "Activate effect?#0  Yes#0  No";

u8 EffectOptional_PlayerAccepts(u16 cardId)
{
  u8 hideEffectText = gHideEffectText;
  u8 answer;

  /* The caller has already decided this is the real player's choice (Duel_IsRealPlayerDecision). A hidden permanent scan
   * hides the text, so it is shown for this prompt and the flag is restored after it. No: the second option, the default.
   * The prompt returns 0 for Yes. */
  gHideEffectText = FALSE;
  answer = Duel_PromptTwoOption(sText_OptionalEffectPrompt, cardId, TRUE);
  gHideEffectText = hideEffectText;
  return answer == 0;
}

/* Cards left in a fixed duelist's Deck (the Deck's size minus the cards already drawn or milled). */
static u16 DeckCardsLeft(u8 fixedDuelist)
{
  s32 left = (s32)NumCardsInDeck(fixedDuelist) - (s32)gDuelDecks[fixedDuelist].cardsDrawn;

  return left > 0 ? (u16)left : 0;
}

/* A SK_MILL step that puts the controller's whole Deck (or more) in its Graveyard: the Deck-out loss. */
static u8 MillWouldEmptyDeck(const struct EffectScriptStep *step, u8 controllerFixed)
{
  return step->a0 == EFFECT_WHO_SELF && step->a2 > 0 && step->a2 >= DeckCardsLeft(controllerFixed);
}

/* A SK_CHANGE_LP step that takes the controller's LP to 0 or below. Only a plain amount (s0) counts: the amount modes
 * (HALF, LAST_CARD, ATTACKER, EVENT) are computed at run time and are not judged here. */
static u8 LpLossWouldKill(const struct EffectScriptStep *step, u8 controllerFixed)
{
  s32 loss;

  if (step->a0 != EFFECT_WHO_SELF)
    return FALSE;
  if (step->a1 == EFFECT_LP_HALF || step->a1 == EFFECT_LP_LAST_CARD || step->a1 == EFFECT_LP_ATTACKER
      || step->a1 == EFFECT_LP_EVENT)
    return FALSE;

  loss = -(s32)step->s0;
  return loss > 0 && loss >= (s32)gDuelLifePoints[controllerFixed];
}

u8 EffectOptional_AiAccepts(const struct EffectScript *script, u8 controllerFixed)
{
  u8 i;

  if (script == NULL || controllerFixed > DUEL_OPPONENT)
    return FALSE;

  for (i = 0; i < script->stepCount; i++) {
    const struct EffectScriptStep *step = &script->steps[i];

    if (step->op == EFFECT_SCRIPT_SK_MILL && MillWouldEmptyDeck(step, controllerFixed))
      return FALSE;
    if (step->op == EFFECT_SCRIPT_SK_CHANGE_LP && LpLossWouldKill(step, controllerFixed))
      return FALSE;
  }
  return TRUE;
}

u8 EffectStep_IsOptional(const struct EffectScriptStep *step)
{
  /* PG40: SK_SPECIAL_SUMMON_MATERIALS (De-Fusion, "you can Special Summon all of them") is optional too. */
  /* DT2: SK_SET_FROM_DECK ("optional_step", Bond Between Teacher and Student) is optional the same way. */
  return step != NULL
      && (step->op == EFFECT_SCRIPT_SK_DESTROY || step->op == EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS
          || step->op == EFFECT_SCRIPT_SK_SET_FROM_DECK)
      && (step->s0 & EFFECT_STEP_OPTIONAL) != 0;
}

/* The labeled prompt for an optional step (no card name: the step's card is in the info bar). */
static const u8 sText_OptionalStepPrompt[] APPEND_RODATA = "Destroy 1 monster?#0  Yes#0  No";

/* The fixed duelist of a run's turn controller (Duel_IsRealPlayerDecision takes a fixed duelist). */
static u8 FixedOfRunController(u8 turnDuelist)
{
  if (gTurnDuelistBattleState[turnDuelist] == &gDuel.duelistbattleState[DUEL_PLAYER])
    return DUEL_PLAYER;

  return DUEL_OPPONENT;
}

/* PG40: the optional Special Summon of De-Fusion's Materials (SK_SPECIAL_SUMMON_MATERIALS). */
static const u8 sText_OptionalMaterialsPrompt[] APPEND_RODATA = "Special Summon the Materials?#0  Yes#0  No";

/* DT2: the optional Set of Bond Between Teacher and Student (SK_SET_FROM_DECK). */
static const u8 sText_OptionalSetFromDeckPrompt[] APPEND_RODATA = "Set 1 card from your Deck?#0  Yes#0  No";

static u8 AskOptionalPrompt(const u8 *text, const struct EffectRunCtx *run)
{
  u8 hideEffectText = gHideEffectText;
  u8 answer;

  if (run == NULL || !Duel_IsRealPlayerDecision(FixedOfRunController(run->controller)))
    return TRUE;

  gHideEffectText = FALSE;
  answer = Duel_PromptTwoOption(text, CARD_NONE, TRUE);
  gHideEffectText = hideEffectText;
  return answer == 0;
}

u8 EffectOptionalStep_Accepts(const struct EffectRunCtx *run)
{
  return AskOptionalPrompt(sText_OptionalStepPrompt, run);
}

u8 EffectOptionalStep_AcceptsStep(const struct EffectScriptStep *step, const struct EffectRunCtx *run)
{
  if (step != NULL && step->op == EFFECT_SCRIPT_SK_SPECIAL_SUMMON_MATERIALS)
    return AskOptionalPrompt(sText_OptionalMaterialsPrompt, run);
  if (step != NULL && step->op == EFFECT_SCRIPT_SK_SET_FROM_DECK)
    return AskOptionalPrompt(sText_OptionalSetFromDeckPrompt, run);
  return AskOptionalPrompt(sText_OptionalStepPrompt, run);
}

/* INF12 (SK_CHOICE): the two-option prompt of a choose-one row. The question and the two options are the printed order of the
 * card's effects (the first option is the first effect in its text). Shown only to the real player with the text on (a
 * hidden text or the AI simulation takes the AI branch, as the legacy card did). */
static const u8 sText_ChoicePrompt[] APPEND_RODATA = "Choose 1 effect:#0  1st effect#0  2nd effect";

u8 EffectChoice_PickBranch(const struct EffectRunCtx *run, u8 aiBranch)
{
  u8 answer;

  if (run == NULL || gHideEffectText || !Duel_IsRealPlayerDecision(FixedOfRunController(run->controller)))
    return aiBranch;

  answer = Duel_PromptTwoOption(sText_ChoicePrompt, CARD_NONE, FALSE);
  return answer == 0 ? 1 : 2;
}
