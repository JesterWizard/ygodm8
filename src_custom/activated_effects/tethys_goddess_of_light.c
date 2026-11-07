#include "global.h"
#include "effect_events.h"
#include "effect.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "six_card_hand.h"
#include "tethys_goddess_of_light.h"

extern unsigned char IsSkillDrainActiveOnField(void);
extern unsigned char TryActivateSkillDrainAndNegateCardId(u16 cardId);

static u8 HasEmptyHandSlot(u8 duelist)
{
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gDuel.hands[duelist][i].id == CARD_NONE)
      return TRUE;
  }

  if (IsExpandedCardHandEnabled()) {
    for (i = 0; i < MAX_HAND_EXTRA; i++) {
      if (gHandExtraSlots[duelist][i].id == CARD_NONE)
        return TRUE;
    }
  }

  return FALSE;
}

static u8 HasFaceUpTethysOnField(u8 duelist)
{
  u8 i;
  u8 monsterRow = Duel_FixedMonsterRowForDuelist(duelist);
  struct DuelCard *zone;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    zone = gFixedZones[monsterRow][i];
    if (zone->id == TETHYS_GODDESS_OF_LIGHT && zone->isFaceUp == TRUE)
      return TRUE;
  }

  return FALSE;
}

void TryApplyTethysGoddessOfLightOnDraw(u8 duelist, u16 cardDrawn, u8 handSlot)
{
  struct DuelCard *drawnCard;
  u8 drawnBefore;

  /* The opening hand (the first draws of the duel, seeded before the duel gfx) is not a draw for this card. */
  if (gDuelDecks[duelist].cardsDrawn <= MAX_ZONES_IN_ROW)
    return;

  /* unk18 != 0 means battle/damage resolution is active. */
  if (gUnk2023EA0.unk18 != 0)
    return;

  if (!HasFaceUpTethysOnField(duelist))
    return;

  if (!Duel_CardHasMonsterType(cardDrawn, TYPE_FAIRY))
    return;

  if (IsSkillDrainActiveOnField() && TryActivateSkillDrainAndNegateCardId(TETHYS_GODDESS_OF_LIGHT))
    return;

  drawnCard = SixCardHand_GetFixed(duelist, handSlot);
  if (drawnCard == NULL || drawnCard->id != cardDrawn)
    return;

  Duel_ShowEffectTextTyped(TETHYS_GODDESS_OF_LIGHT, 2);
  if (IsDuelOver() == TRUE)
    return;

  drawnCard->isFaceUp = TRUE;

  if (!HasEmptyHandSlot(duelist))
    return;

  /* OPP_DRAW_ONLY_IN_DRAW_PHASE (Protector of the Sanctuary): the same gate Duel_DrawCards applies. */
  if (!gDrawPhaseNormalDrawActive
      && Effect_GlobalRuleAgainstDuelist(EFFECT_RULE_OPP_DRAW_ONLY_IN_DRAW_PHASE, Duel_FixedDuelistForTurnDuelist(duelist)))
    return;

  drawnBefore = gDuelDecks[duelist].cardsDrawn;
  TryDrawingCard(duelist);
  /* One draw action (the card's draw): the ON_DRAW event, after the card reached the hand. duelist is a fixed duelist. */
  EffectEvent_EmitDraw(duelist, (u8)(gDuelDecks[duelist].cardsDrawn - drawnBefore), 0);
}
