#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_cost_rules.h"

/* PG16: the cost routines. The RULE rows (ATTACK_COST_LP, ATTACK_COST_MILL_OPP, HAND_PLAY_COST_LP; effect_global_rules.c) say
 * what the face-up cards charge; this file charges it. The legacy Toll, Gravekeeper's Servant and Chain Energy routines were
 * here before, scanning the field for their card ids. Each cost reads the rule's param, so a new card with one of the flags
 * takes the same path. Imperial Order negation is in the rule readers (a negated Spell gives no rule).
 *
 * Call sites: the player's attack (code_8043EF4_hooks.c), the AI attack (ai_attack_hooks.c), the attacks resumed after a
 * trap window (draining_shield_hooks.c, call_of_the_haunted_hooks.c), and the hand plays: the Spell activation from the hand
 * (spell_effect_hooks.c), the hand-to-field copy of a Set (code_803F02C_hooks.c) and the placement of a monster from the hand
 * (code_8043EF4_hooks.c, PlaceCursorCardOnField). */

/* The duelist whose turn it is: the one who declares the attack and pays the costs. */
static u8 AttackingDuelist(void)
{
  if (WhoseTurn() == DUEL_PLAYER)
    return DUEL_PLAYER;
  return DUEL_OPPONENT;
}

/* ATTACK_COST_LP (global, both players): the attacker pays the summed param of the sources (one per face-up copy). The
 * payment does not show the card's effect text (the popup stays hidden, as before). */
static u8 TryPayAttackLpCost(void)
{
  u8 hideEffectText;
  u16 cost = Effect_GlobalRuleParamSum(EFFECT_RULE_ATTACK_COST_LP);

  if (cost == 0)
    return TRUE;

  if (gDuelLifePoints[AttackingDuelist()] < cost)
    return FALSE;

  hideEffectText = gHideEffectText;
  gHideEffectText = TRUE;
  Duel_PayLpCost(ACTIVE_DUELIST, -(s32)cost, TRUE);
  gHideEffectText = hideEffectText;

  return IsDuelOver() != TRUE;
}

/* ATTACK_COST_MILL_OPP (the opponent of the card's controller): the attacker mills the param from the top of its own Deck,
 * and the attack is refused when the Deck does not have that many. The largest param counts once, not per copy. */
static u8 TryPayAttackMillCost(void)
{
  u8 attacker = AttackingDuelist();
  u16 count;

  if (!Effect_GlobalRuleAgainstDuelist(EFFECT_RULE_ATTACK_COST_MILL_OPP, attacker))
    return TRUE;

  count = Effect_GlobalRuleMaxParamAgainst(EFFECT_RULE_ATTACK_COST_MILL_OPP, attacker);
  if ((int)gDuelDecks[attacker].cardsDrawn + count > NumCardsInDeck(attacker))
    return FALSE;

  Duel_ShowEffectText(GRAVEKEEPERS_SERVANT);

  if (IsDuelOver() == TRUE)
    return FALSE;

  if (Duel_MillTopDeckCards(ACTIVE_DUELIST, (u8)count, TRUE) != DUEL_ACTION_OK)
    return FALSE;

  return IsDuelOver() != TRUE;
}

u8 TryPayAttackFieldCosts(void)
{
  if (!TryPayAttackLpCost())
    return FALSE;

  return TryPayAttackMillCost();
}

u8 AttackFieldCostsRequireCoTHResumeSkip(void)
{
  return Effect_GlobalRuleActive(EFFECT_RULE_ATTACK_COST_LP)
      || Effect_GlobalRuleAgainstDuelist(EFFECT_RULE_ATTACK_COST_MILL_OPP, AttackingDuelist());
}

/* HAND_PLAY_COST_LP (global, both players): the active duelist pays the summed param of the sources, once per card it
 * places from the hand (the cursor placement: Normal Summon, Set) or activates from the hand. */
u8 TryPayHandPlayLpCost(void)
{
  u16 cost = Effect_GlobalRuleParamSum(EFFECT_RULE_HAND_PLAY_COST_LP);

  if (cost == 0)
    return TRUE;

  if (gDuelLifePoints[AttackingDuelist()] < cost)
    return FALSE;

  Duel_PayLpCost(ACTIVE_DUELIST, -(s32)cost, TRUE);

  return IsDuelOver() != TRUE;
}

static u8 IsActiveDuelistHandZone(const struct DuelCard *zone)
{
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnHands[ACTIVE_DUELIST][i] == zone)
      return TRUE;
  }

  return FALSE;
}

static u8 IsTurnFieldZone(const struct DuelCard *zone)
{
  u8 row;
  u8 i;

  for (row = 0; row < ACTIVE_DUELIST_HAND; row++) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[row][i] == zone)
        return TRUE;
    }
  }

  return FALSE;
}

/* A Set (or a monster placed) from the hand onto the field is a hand play: it pays HAND_PLAY_COST_LP. */
u8 ShouldPayHandPlayLpCostForHandToFieldCopy(const struct DuelCard *dst, const struct DuelCard *src)
{
  if (!Effect_GlobalRuleActive(EFFECT_RULE_HAND_PLAY_COST_LP))
    return FALSE;

  return IsActiveDuelistHandZone(src) && IsTurnFieldZone(dst);
}
