#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "deck_menu.h"
#include "duel_helpers.h"
#include "effect_copy_spell.h"
#include "effect_skeleton.h"
#include "expanded_graveyard.h"
#include "spell_effect.h"

/* PG44 SK_COPY_SPELL_FROM_OPP_GY (Double Spell, ACTIVATE): the controller takes one Spell from the opponent's Graveyard and places it in
 * the Spell zone of the Double Spell, then runs its effect as if the controller had used it. The logic is the legacy double_spell.c
 * (the same pick menu, the same zone swap and the same ActivateSpellEffect call). The Double Spell's own discard is an earlier step. */

static const u8 sCopySpellPickLabels[] APPEND_RODATA = {
  DECK_MENU_PICK_LABEL_DETAILS,
  DECK_MENU_PICK_LABEL_SELECT_CARD,
};

static u8 FixedDuelistForTurnDuelist(u8 turnDuelist)
{
  if (gTurnDuelistBattleState[turnDuelist] == &gDuel.duelistbattleState[DUEL_PLAYER])
    return DUEL_PLAYER;

  return DUEL_OPPONENT;
}

static u8 IsSpellCard(u16 cardId)
{
  return cardId != CARD_NONE && GetTypeGroup(cardId) == TYPE_GROUP_SPELL;
}

/* The opponent of the controller (a Spell is always used by the active duelist, so the opponent is the inactive one). */
static u8 OppFixedDuelist(const struct EffectRunCtx *run)
{
  return FixedDuelistForTurnDuelist(run->controller == ACTIVE_DUELIST ? INACTIVE_DUELIST : ACTIVE_DUELIST);
}

static u8 OppGyHasSpell(u8 fixedDuelist)
{
  u8 i;
  u8 gyCount;

  if (!GraveyardExpand_IsEnabled())
    return IsSpellCard(gDuel.duelistbattleState[fixedDuelist].graveyard);

  gyCount = GraveyardExpand_GetCount(fixedDuelist);
  for (i = 0; i < gyCount; i++) {
    if (IsSpellCard(GraveyardExpand_GetCardAt(fixedDuelist, i)))
      return TRUE;
  }

  return FALSE;
}

static s8 FindFirstSpellGyIndex(u8 fixedDuelist)
{
  u8 i;
  u8 gyCount;

  if (!GraveyardExpand_IsEnabled()) {
    if (IsSpellCard(gDuel.duelistbattleState[fixedDuelist].graveyard))
      return 0;
    return -1;
  }

  gyCount = GraveyardExpand_GetCount(fixedDuelist);
  for (i = 0; i < gyCount; i++) {
    if (IsSpellCard(GraveyardExpand_GetCardAt(fixedDuelist, i)))
      return (s8)i;
  }

  return -1;
}

static u8 LoadSpellGyMenu(u8 fixedDuelist, u8 *gyIndexMap)
{
  u8 gyCount;
  u8 menuCount = 0;
  u8 i;

  for (i = 0; i < EXPANDED_GRAVEYARD_CAPACITY; i++)
    gDeckMenu.cards[i] = CARD_NONE;

  if (!GraveyardExpand_IsEnabled()) {
    u16 top = gDuel.duelistbattleState[fixedDuelist].graveyard;

    if (!IsSpellCard(top)) {
      gDeckMenu.cardCount = 0;
      return 0;
    }

    gyIndexMap[0] = 0;
    gDeckMenu.cards[0] = top;
    gDeckMenu.cost = 0;
    gDeckMenu.currentPos = 0;
    gDeckMenu.sortMode = 0;
    gDeckMenu.displayMode = 1;
    gDeckMenu.cardCount = 1;
    return 1;
  }

  gyCount = GraveyardExpand_GetCount(fixedDuelist);
  for (i = 0; i < gyCount; i++) {
    u16 cardId = GraveyardExpand_GetCardAt(fixedDuelist, i);

    if (!IsSpellCard(cardId))
      continue;

    gyIndexMap[menuCount] = i;
    gDeckMenu.cards[menuCount] = cardId;
    menuCount++;
  }

  gDeckMenu.cost = 0;
  gDeckMenu.currentPos = 0;
  gDeckMenu.sortMode = 0;
  gDeckMenu.displayMode = 1;
  gDeckMenu.cardCount = menuCount;
  return menuCount;
}

static s8 PlayerPickSpellGyIndex(u8 fixedDuelist)
{
  u8 savedDeckMenu[sizeof(gDeckMenu)];
  u8 gyIndexMap[EXPANDED_GRAVEYARD_CAPACITY];
  u8 menuCount;
  s8 chosenGyIndex;

  DECKMENU_SAVE();

  menuCount = LoadSpellGyMenu(fixedDuelist, gyIndexMap);
  if (menuCount == 0) {
    DECKMENU_RESTORE();
    return -1;
  }

  if (menuCount == 1) {
    chosenGyIndex = (s8)gyIndexMap[0];
    DECKMENU_RESTORE();
    return chosenGyIndex;
  }

  DeckMenu_BeginDuelTrunkView();
  if (!DeckMenuMainPickConfirmWithLabels(sCopySpellPickLabels, ARRAY_COUNT(sCopySpellPickLabels))) {
    DECKMENU_RESTORE();
    DeckMenu_EndDuelTrunkView();
    return -1;
  }

  chosenGyIndex = (s8)gyIndexMap[gDeckMenu.currentPos];

  DECKMENU_RESTORE();
  DeckMenu_EndDuelTrunkView();
  return chosenGyIndex;
}

static u16 TakeSpellFromOppGy(u8 fixedDuelist, u8 gyIndex)
{
  u16 cardId;

  if (!GraveyardExpand_IsEnabled()) {
    cardId = GetGraveCardAndClearGrave(INACTIVE_DUELIST);
    if (!IsSpellCard(cardId))
      return CARD_NONE;
    return cardId;
  }

  cardId = GraveyardExpand_GetCardAt(fixedDuelist, gyIndex);
  if (!IsSpellCard(cardId))
    return CARD_NONE;

  cardId = GraveyardExpand_RemoveAtFixed(fixedDuelist, gyIndex);
  GraveyardExpand_SyncLegacyTop(fixedDuelist);
  GraveyardExpand_RefreshDisplay();
  return cardId;
}

static void InitBackrowSlotFromCard(struct DuelCard *zone, u16 cardId)
{
  zone->id = cardId;
  zone->isFaceUp = TRUE;
  zone->isLocked = FALSE;
  zone->isDefending = FALSE;
  zone->unkTwo = 0;
  zone->unkThree = 0;
  zone->unk4 = 0;
  zone->willChangeSides = FALSE;
  ResetPermStage(zone);
  ResetTempStage(zone);
}

/* The Double Spell's zone is sent to the Graveyard, the copied Spell takes it, and the copy is activated from it. The Double Spell's own
 * row then finds the zone holding another card, so its SK_DESTROY_SELF does nothing (effect_skeleton_ops.c, DestroySelfZone). */
static void PlaceAndActivateCopiedSpell(struct DuelCard *spellZone, u16 cardId)
{
  u16 savedId;
  u8 savedRow;
  u8 savedCol;
  u8 row;
  u8 col;

  if (spellZone == NULL || cardId == CARD_NONE)
    return;

  row = gSpellEffectData.row1;
  col = gSpellEffectData.col1;
  if (gTurnZones[row][col] != spellZone)
    return;

  ClearZoneAndSendMonToGraveyard(spellZone, ACTIVE_DUELIST);
  InitBackrowSlotFromCard(gTurnZones[row][col], cardId);

  savedId = gSpellEffectData.id;
  savedRow = gSpellEffectData.row1;
  savedCol = gSpellEffectData.col1;
  gSpellEffectData.id = cardId;
  gSpellEffectData.row1 = row;
  gSpellEffectData.col1 = col;
  ActivateSpellEffect();
  gSpellEffectData.id = savedId;
  gSpellEffectData.row1 = savedRow;
  gSpellEffectData.col1 = savedCol;
}

u8 EffectSkeleton_CopySpellFromOppGyHolds(const struct EffectRunCtx *run)
{
  if (run == NULL || run->controller > INACTIVE_DUELIST)
    return FALSE;
  return OppGyHasSpell(OppFixedDuelist(run));
}

enum DuelActionResult EffectSkeleton_CopySpellFromOppGy(const struct EffectRunCtx *run)
{
  u8 oppFixed;
  s8 gyIndex;
  u16 cardId;

  if (run == NULL || run->controller > INACTIVE_DUELIST || run->source == NULL)
    return DUEL_ACTION_NO_TARGET;

  oppFixed = OppFixedDuelist(run);
  if (!OppGyHasSpell(oppFixed))
    return DUEL_ACTION_NO_TARGET;

  if (!GraveyardExpand_IsEnabled()) {
    gyIndex = 0;
  } else if (WhoseTurn() == DUEL_PLAYER && !gHideEffectText) {
    gyIndex = PlayerPickSpellGyIndex(oppFixed);
  } else {
    gyIndex = FindFirstSpellGyIndex(oppFixed);
  }

  if (gyIndex < 0)
    return DUEL_ACTION_NO_TARGET;

  cardId = TakeSpellFromOppGy(oppFixed, (u8)gyIndex);
  if (cardId == CARD_NONE)
    return DUEL_ACTION_NO_TARGET;

  PlaceAndActivateCopiedSpell(run->source, cardId);
  return DUEL_ACTION_OK;
}
