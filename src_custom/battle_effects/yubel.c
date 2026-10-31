#include "global.h"
#include "common-chax.h"
#include "constants/card_effect_texts.h"
#include "constants/card_ids.h"
#include "dynamic_equip.h"
#include "duel_helpers.h"
#include "yubel.h"

#define FLAG_GRAVEYARD_PLAYER 1
#define FLAG_GRAVEYARD_OPPONENT 2
#define FLAG_LOSER_PLAYER 4
#define FLAG_LOSER_OPPONENT 16

struct YubelActionData {
  unsigned short playerCardId;
  unsigned short playerCardAtkOrLifePointsMod;
  unsigned short playerCardDefense;
  unsigned short playerLifePoints;
  unsigned char playerCardAttribute;
  unsigned char playerMonsterRow;
  unsigned char unkA;
  unsigned short opponentCardId;
  unsigned short opponentCardAtkOrLifePointsMod;
  unsigned short opponentCardDefense;
  unsigned short opponentLifePoints;
  unsigned char opponentCardAttribute;
  unsigned char opponentMonsterRow;
  unsigned char unk16;
  unsigned char filler17;
  unsigned char id;
  unsigned char flags;
  unsigned char unk1A;
  unsigned char unk1B;
};

extern struct YubelActionData sActionData;
extern u8 gYubelAttackedReflectPending;
extern u8 gYubelTerrorAttackedReflectPending;

void Yubel_ClearBattlePending(void)
{
  gYubelAttackedReflectPending = FALSE;
  gYubelTerrorAttackedReflectPending = FALSE;
}

u8 Yubel_IsFamilyCard(u16 cardId)
{
  return cardId == YUBEL || cardId == YUBEL_TERROR_INCARNATE
      || cardId == YUBEL_THE_ULTIMATE_NIGHTMARE;
}

u8 Yubel_IsEvolutionForm(u16 cardId)
{
  return cardId == YUBEL_TERROR_INCARNATE || cardId == YUBEL_THE_ULTIMATE_NIGHTMARE;
}

static u8 IsMonsterBattleAction(u8 id)
{
  return id == 1 || id == 2 || id == 4 || id == 5 || id == 6;
}

static u8 ZoneIsFaceUpAtkMonster(struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;

  return zone->isFaceUp && !zone->isDefending;
}

static u8 IsYubelReflectCard(u16 cardId)
{
  return cardId == YUBEL || cardId == YUBEL_TERROR_INCARNATE;
}

static void InflictBattleBurn(u8 targetDuelist, u16 damage)
{
  if (damage == 0)
    return;

  if (gDuelLifePoints[targetDuelist] <= damage) {
    gDuelLifePoints[targetDuelist] = 0;
    if (targetDuelist == DUEL_PLAYER)
      sActionData.flags |= FLAG_LOSER_PLAYER;
    else
      sActionData.flags |= FLAG_LOSER_OPPONENT;
  } else {
    gDuelLifePoints[targetDuelist] -= damage;
  }

  gUnk2023EA0.unk0[targetDuelist].lifePointsAfterDamage = gDuelLifePoints[targetDuelist];
  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

static u8 HasYubelNoBattleDamage(u16 cardId)
{
  /* Yubel - The Ultimate Nightmare has no such passive (its text is the attack effect only). */
  return Yubel_IsFamilyCard(cardId) && cardId != YUBEL_THE_ULTIMATE_NIGHTMARE;
}

static void ApplyYubelNoBattleDamage(void)
{
  u16 playerDamage;
  u16 opponentDamage;

  if (!IsMonsterBattleAction(sActionData.id))
    return;

  playerDamage = gUnk2023EA0.unk0[0].initialLifePoints - gDuelLifePoints[DUEL_PLAYER];
  opponentDamage = gUnk2023EA0.unk0[1].initialLifePoints - gDuelLifePoints[DUEL_OPPONENT];

  if (HasYubelNoBattleDamage(sActionData.playerCardId) && playerDamage > 0) {
    gDuelLifePoints[DUEL_PLAYER] = gUnk2023EA0.unk0[0].initialLifePoints;
    gUnk2023EA0.unk0[0].lifePointsAfterDamage = gDuelLifePoints[DUEL_PLAYER];
    sActionData.flags &= ~FLAG_LOSER_PLAYER;
  }

  if (HasYubelNoBattleDamage(sActionData.opponentCardId) && opponentDamage > 0) {
    gDuelLifePoints[DUEL_OPPONENT] = gUnk2023EA0.unk0[1].initialLifePoints;
    gUnk2023EA0.unk0[1].lifePointsAfterDamage = gDuelLifePoints[DUEL_OPPONENT];
    sActionData.flags &= ~FLAG_LOSER_OPPONENT;
  }

  sActionData.playerLifePoints = gDuelLifePoints[DUEL_PLAYER];
  sActionData.opponentLifePoints = gDuelLifePoints[DUEL_OPPONENT];
}

static void ApplyYubelAttackedReflect(void)
{
  struct DuelCard *defenderZone;
  u16 attackerAtk;
  u8 burnTarget;
  u16 defenderCardId;

  if (sActionData.id != 2 && sActionData.id != 5)
    return;

  if (sActionData.id == 5) {
    defenderCardId = sActionData.playerCardId;
    defenderZone = gFixedZones[sActionData.playerMonsterRow][sActionData.unkA];
    attackerAtk = sActionData.opponentCardAtkOrLifePointsMod;
    burnTarget = DUEL_OPPONENT;
  } else {
    defenderCardId = sActionData.opponentCardId;
    defenderZone = gFixedZones[sActionData.opponentMonsterRow][sActionData.unk16];
    attackerAtk = sActionData.playerCardAtkOrLifePointsMod;
    burnTarget = DUEL_PLAYER;
  }

  if (!IsYubelReflectCard(defenderCardId))
    return;

  if (!ZoneIsFaceUpAtkMonster(defenderZone))
    return;

  if (gHideEffectText)
    return;

  InflictBattleBurn(burnTarget, attackerAtk);

  if (defenderCardId == YUBEL)
    gYubelAttackedReflectPending = TRUE;
  else
    gYubelTerrorAttackedReflectPending = TRUE;
}

void ResolveYubelAttackedReflectEffect(void)
{
  u8 hideEffectText;

  if (!gYubelAttackedReflectPending && !gYubelTerrorAttackedReflectPending)
    return;

  hideEffectText = gHideEffectText;
  gHideEffectText = FALSE;

  if (gYubelAttackedReflectPending) {
    gYubelAttackedReflectPending = FALSE;
    Duel_ShowCardEffectText(YUBEL, CARD_EFFECT_TEXT_YUBEL_POPUP_2);
  }

  if (gYubelTerrorAttackedReflectPending) {
    gYubelTerrorAttackedReflectPending = FALSE;
    Duel_ShowCardEffectText(YUBEL_TERROR_INCARNATE,
                            CARD_EFFECT_TEXT_YUBEL_TERROR_INCARNATE_POPUP_1);
  }

  gHideEffectText = hideEffectText;
}

void ApplyYubelBattleEffects(void)
{
  ApplyYubelNoBattleDamage();
  ApplyYubelAttackedReflect();
}
