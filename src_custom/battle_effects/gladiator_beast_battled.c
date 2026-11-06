#include "global.h"
#include "effect_events.h"
#include "common-chax.h"
#include "archlord_kristya.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "dynamic_equip.h"
#include "gladiator_beast_battled.h"
#include "effect_cell_gb.h"
#include "monster_effect_usage.h"
#include "extra_attack_unk4.h"

void ClearZone(struct DuelCard *zone);
void UpdateDuelGfxExceptField(void);
void CheckWinConditionExodia(unsigned char);
void TryActivatingPermanentEffects(void);

#define FLAG_GRAVEYARD_PLAYER 1
#define FLAG_GRAVEYARD_OPPONENT 2

extern u8 gGladiatorBeastBattlePhaseActive;

static const char sGladiatorBeastName[] APPEND_RODATA = "Gladiator Beast";

struct GladiatorBeastBattledActionData {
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

extern struct GladiatorBeastBattledActionData sActionData;

static u8 IsGladiatorBeastMonster(u16 cardId)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  return Duel_CardNameContains(cardId, sGladiatorBeastName);
}

static void MarkBattledZone(u8 fixedRow, u8 fixedCol)
{
  /* GB1: the per-cell battled mark (effect_cell_gb.c), read by self_battled_this_turn. */
  EffectCellGb_SetBattled(gFixedZones[fixedRow][fixedCol]);
}

/* GB1: every monster that battled is marked (self_battled_this_turn reads it for any card); the Gladiator Beast readers
 * (GladiatorBeast_ZoneBattledThisBattlePhase) only ever ask about Gladiator Beast cards. */
static void MarkGladiatorFromBattle(u16 cardId, u8 fixedRow, u8 fixedCol)
{
  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return;

  MarkBattledZone(fixedRow, fixedCol);
}

u8 GladiatorBeast_InBattlePhase(void)
{
  return gGladiatorBeastBattlePhaseActive;
}

void GladiatorBeast_MarkBattlePhaseActive(void)
{
  gGladiatorBeastBattlePhaseActive = TRUE;
}

void GladiatorBeast_ClearBattlePhaseActive(void)
{
  gGladiatorBeastBattlePhaseActive = FALSE;
}

u8 GladiatorBeast_CanActivateTagOutEffect(const struct DuelCard *zone)
{
  if (!GladiatorBeast_InBattlePhase())
    return FALSE;

  return GladiatorBeast_ZoneBattledThisBattlePhase(zone);
}

static u8 FixedDuelistForActive(void)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[DUEL_PLAYER])
    return DUEL_PLAYER;

  return DUEL_OPPONENT;
}

static u16 FindOtherGladiatorBeastInDeck(u16 excludeId)
{
  u8 fixedDuelist = FixedDuelistForActive();
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;
  u8 i;

  for (i = top; i < deckSize; i++) {
    u16 cardId = gDuelDecks[fixedDuelist].cards[i];

    if (IsGladiatorBeastMonster(cardId) && cardId != excludeId)
      return cardId;
  }

  return CARD_NONE;
}

static void ReturnCardToDeckTop(u8 fixedDuelist, u16 cardId)
{
  if (cardId == CARD_NONE)
    return;

  if (gDuelDecks[fixedDuelist].cardsDrawn > 0)
    gDuelDecks[fixedDuelist].cardsDrawn--;

  gDuelDecks[fixedDuelist].cards[gDuelDecks[fixedDuelist].cardsDrawn] = cardId;
}

static void ShuffleSelfToDeck(struct DuelCard *self)
{
  u8 fixedDuelist = FixedDuelistForActive();
  u16 cardId = self->id;

  EffectEvent_ClearZoneNoSend(self);
  ReturnCardToDeckTop(fixedDuelist, cardId);
  Duel_ShuffleDeckFromDrawn(ACTIVE_DUELIST);
  NotifyDynamicEquipFieldChanged();
}

u8 GladiatorBeast_HasOtherMonsterInDeck(u16 excludeId)
{
  return FindOtherGladiatorBeastInDeck(excludeId) != CARD_NONE;
}

u8 GladiatorBeast_CanActivateDeckTagOut(u16 cardId, struct DuelCard *zone)
{
  if (zone == NULL || zone->id != cardId)
    return FALSE;

  if (!GladiatorBeast_CanActivateTagOutEffect(zone))
    return FALSE;

  if (!CanUseMonsterEffect(zone))
    return FALSE;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return FALSE;

  if (FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return FALSE;

  return GladiatorBeast_HasOtherMonsterInDeck(cardId);
}

u8 GladiatorBeast_CanActivateDeckTagOutTwo(u16 cardId, struct DuelCard *zone)
{
  if (zone == NULL || zone->id != cardId)
    return FALSE;

  if (!GladiatorBeast_CanActivateTagOutEffect(zone))
    return FALSE;

  if (!CanUseMonsterEffect(zone))
    return FALSE;

  if (ArchlordKristya_IsSpecialSummonLocked())
    return FALSE;

  if (FirstEmptyZoneInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) < 0)
    return FALSE;

  return GladiatorBeast_DeckHasTwoDifferentGladiatorBeasts(cardId);
}

void GladiatorBeast_ActivateDeckTagOut(struct DuelCard *self, u16 selfCardId)
{
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);
  u16 tagId;

  if (self == NULL || IsDuelOver() == TRUE)
    return;

  MarkMonsterEffectUsed(self);
  ShuffleSelfToDeck(self);

  if (IsDuelOver() == TRUE)
    return;

  tagId = FindOtherGladiatorBeastInDeck(selfCardId);
  if (tagId == CARD_NONE)
    return;

  /* GB1: a Gladiator Beast effect summon (the TAG_SS mark, EFFECT_SUMMON_TAG_GB). */
  opts.summonByGb = TRUE;
  Duel_SpecialSummonFromDeck(ACTIVE_DUELIST, tagId, opts);
  GladiatorBeast_MarkTagSummonedZone(tagId);
  UpdateDuelGfxExceptField();
  CheckWinConditionExodia(WhoseTurn());
  if (IsDuelOver() != TRUE)
    TryActivatingPermanentEffects();
}

void GladiatorBeast_ActivateDeckTagOutDraw(struct DuelCard *self, u16 selfCardId)
{
  (void)selfCardId;

  if (self == NULL || IsDuelOver() == TRUE)
    return;

  MarkMonsterEffectUsed(self);
  ShuffleSelfToDeck(self);

  if (IsDuelOver() == TRUE)
    return;

  if (Duel_DrawCards(ACTIVE_DUELIST, 1, TRUE) == DUEL_ACTION_DUEL_OVER)
    return;

  UpdateDuelGfxExceptField();
  CheckWinConditionExodia(WhoseTurn());
  if (IsDuelOver() != TRUE)
    TryActivatingPermanentEffects();
}

u8 GladiatorBeast_CanActivateTagOutDraw(u16 cardId, struct DuelCard *zone)
{
  if (zone == NULL || zone->id != cardId)
    return FALSE;

  if (!GladiatorBeast_CanActivateTagOutEffect(zone))
    return FALSE;

  return CanUseMonsterEffect(zone);
}

void GladiatorBeast_MarkTagSummonedZone(u16 cardId)
{
  u8 row = WhoseTurn() == DUEL_PLAYER ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gFixedZones[row][col];

    if (zone != NULL && zone->id == cardId) {
      TryMarkBuiltInExtraAttackOnPlacement(zone);
      GladiatorBeast_TryTagSummonTriggers(zone);
      return;
    }
  }
}

u8 GladiatorBeast_ZoneBattledThisBattlePhase(const struct DuelCard *zone)
{
  return EffectCellGb_Battled(zone);
}

void ApplyGladiatorBeastBattledMarks(void)
{
  if (sActionData.id == 0)
    return;

  MarkGladiatorFromBattle(sActionData.playerCardId, sActionData.playerMonsterRow,
                          sActionData.unkA);
  MarkGladiatorFromBattle(sActionData.opponentCardId, sActionData.opponentMonsterRow,
                          sActionData.unk16);
}

void ClearGladiatorBeastBattledMarks(void)
{
  EffectCellGb_ClearBattled();
}

u16 GladiatorBeast_GetCopiedEffectCardId(const struct DuelCard *zone)
{
  u16 copied;

  if (zone == NULL || zone->id == CARD_NONE || zone->unkTwo == 0)
    return CARD_NONE;

  if (zone->id != GLADIATOR_BEAST_ATTORIX && zone->id != GLADIATOR_BEAST_LANISTA)
    return CARD_NONE;

  copied = (u16)zone->unkTwo;
  if (copied == CARD_NONE || GetTypeGroup(copied) != TYPE_GROUP_MONSTER)
    return CARD_NONE;

  return copied;
}

u8 GladiatorBeast_DeckHasTwoDifferentGladiatorBeasts(u16 excludeId)
{
  u8 fixedDuelist = FixedDuelistForActive();
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;
  u16 first = CARD_NONE;
  u8 i;

  for (i = top; i < deckSize; i++) {
    u16 cardId = gDuelDecks[fixedDuelist].cards[i];

    if (!IsGladiatorBeastMonster(cardId) || cardId == excludeId)
      continue;

    if (first == CARD_NONE) {
      first = cardId;
      continue;
    }

    if (cardId != first)
      return TRUE;
  }

  return FALSE;
}

void GladiatorBeast_SpecialSummonTwoFromDeck(u16 excludeId)
{
  u8 fixedDuelist = FixedDuelistForActive();
  u8 deckSize = NumCardsInDeck(fixedDuelist);
  u8 top = gDuelDecks[fixedDuelist].cardsDrawn;
  struct DuelSummonOpts opts = Duel_DefaultSpecialSummonOpts(TRUE);
  u16 first = CARD_NONE;
  u16 second = CARD_NONE;
  u8 i;

  for (i = top; i < deckSize; i++) {
    u16 cardId = gDuelDecks[fixedDuelist].cards[i];

    if (!IsGladiatorBeastMonster(cardId) || cardId == excludeId)
      continue;

    if (first == CARD_NONE) {
      first = cardId;
      continue;
    }

    if (cardId != first) {
      second = cardId;
      break;
    }
  }

  opts.summonByGb = TRUE; /* GB1: a Gladiator Beast effect summon (the TAG_SS mark). */
  if (first != CARD_NONE)
    Duel_SpecialSummonFromDeck(ACTIVE_DUELIST, first, opts);

  if (IsDuelOver() == TRUE)
    return;

  if (second != CARD_NONE)
    Duel_SpecialSummonFromDeck(ACTIVE_DUELIST, second, opts);
}

void GladiatorBeast_ActivateDeckTagOutTwo(struct DuelCard *self, u16 selfCardId)
{
  if (self == NULL || IsDuelOver() == TRUE)
    return;

  MarkMonsterEffectUsed(self);
  ShuffleSelfToDeck(self);

  if (IsDuelOver() == TRUE)
    return;

  GladiatorBeast_SpecialSummonTwoFromDeck(selfCardId);
  UpdateDuelGfxExceptField();
  CheckWinConditionExodia(WhoseTurn());
  if (IsDuelOver() != TRUE)
    TryActivatingPermanentEffects();
}

#if !defined(__GNUC__)
void GladiatorBeastBattled_SelfCheck(void);
#endif

void GladiatorBeastBattled_SelfCheck(void)
{
  struct DuelCard fake;

  fake.id = GLADIATOR_BEAST_ATTORIX;
  fake.unkTwo = (u8)GLADIATOR_BEAST_LAQUARI;
  if (GladiatorBeast_GetCopiedEffectCardId(&fake) != GLADIATOR_BEAST_LAQUARI)
    return;
}
