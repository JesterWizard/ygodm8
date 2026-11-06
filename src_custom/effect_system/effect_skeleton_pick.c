#include "global.h"
#include "common-chax.h"
#include "constants/music_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"
#include "expanded_card_hand.h"
#include "exchange_hand_selection.h"
#include "deck_menu.h"
#include "expanded_graveyard.h"

void DisplayCardInfoBar(void);
void sub_8041E70(u8, u8);

/* PickZone glue for skeleton ops with "pick": true. The PickZone API speaks fixed coordinates
 * (gFixedZones rows 0-3), so this is the only skeleton file that uses them. Callers in
 * effect_skeleton_ops.c pass zone pointers and never see a fixed row.
 *
 * Pick state lives in EWRAM (asm/ram_map_ewram.s). A nested pick (a permanent effect triggered
 * after the outer resolver) saves and restores the outer chosen / cancelled values.
 */

extern struct DuelCard *gEffectSkelPickChosen;
extern struct DuelCard *gEffectSkelPickCandidates[EFFECT_SKEL_PICK_MAX];
extern u8 gEffectSkelPickCount;
extern u8 gEffectSkelPickCancelled;

#define FIXED_PICK_ROWS 4

static u8 FindFixedZone(const struct DuelCard *zone, u8 *outRow, u8 *outCol)
{
  u8 row;
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (row = 0; row < FIXED_PICK_ROWS; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gFixedZones[row][col] == zone) {
        *outRow = row;
        *outCol = col;
        return TRUE;
      }
    }
  }
  return FALSE;
}

static u8 IsCandidate(const struct DuelCard *zone)
{
  u8 i;

  if (zone == NULL)
    return FALSE;

  for (i = 0; i < gEffectSkelPickCount; i++) {
    if (gEffectSkelPickCandidates[i] == zone)
      return TRUE;
  }
  return FALSE;
}

static u8 IsPickFieldTarget(u8 fixedRow, u8 fixedCol)
{
  if (fixedRow >= FIXED_PICK_ROWS || fixedCol >= MAX_ZONES_IN_ROW)
    return FALSE;

  return IsCandidate(gFixedZones[fixedRow][fixedCol]);
}

static void ResolvePickFieldTarget(u8 fixedRow, u8 fixedCol)
{
  if (!IsPickFieldTarget(fixedRow, fixedCol))
    return;

  gEffectSkelPickChosen = gFixedZones[fixedRow][fixedCol];
}

static void CancelPickFieldTarget(void)
{
  gEffectSkelPickCancelled = TRUE;
  PlayMusic(SFX_CANCEL);
}

static u8 AiPickFieldTarget(u8 *outRow, u8 *outCol)
{
  if (gEffectSkelPickCount == 0)
    return FALSE;

  return FindFixedZone(gEffectSkelPickCandidates[0], outRow, outCol);
}

/* One field pick. startOnFirst: the cursor starts on candidates[0] (the own-side first candidate of a two-pick mode); otherwise
 * Duel_EnterPickZoneTargeting starts it on the first valid target in row order. */
static struct DuelCard *PickZoneRun(struct DuelCard **candidates, u8 count, struct DuelCard *origin, u8 startOnFirst)
{
  struct DuelCard *savedChosen = gEffectSkelPickChosen;
  struct DuelCard *chosen;
  u8 savedCancelled = gEffectSkelPickCancelled;
  u8 startRow;
  u8 startCol;
  u8 i;

  if (candidates == NULL || count == 0 || count > EFFECT_SKEL_PICK_MAX)
    return NULL;

  for (i = 0; i < count; i++)
    gEffectSkelPickCandidates[i] = candidates[i];
  gEffectSkelPickCount = count;
  gEffectSkelPickChosen = NULL;
  gEffectSkelPickCancelled = FALSE;

  /* Cursor scroll origin: the owning card's zone when it is on the board, else the first candidate. */
  if (FindFixedZone(origin, &startRow, &startCol)
      || FindFixedZone(candidates[0], &startRow, &startCol)) {
    gDuelCursor.destY = startRow;
    gDuelCursor.destX = startCol;
  }

  Duel_SetupPickZone(IsPickFieldTarget, ResolvePickFieldTarget, CancelPickFieldTarget,
                     AiPickFieldTarget);
  if (startOnFirst && FindFixedZone(candidates[0], &startRow, &startCol)) {
    /* The loop does not enter targeting when the state is already PICK_ZONE, so the cursor stays where it is put here. */
    PlayMusic(SFX_SELECT);
    gDuelCursor.state = DUEL_CURSOR_PICK_ZONE;
    gPickZoneReentered = TRUE;
    gDuelCursor.currentY = startRow;
    gDuelCursor.currentX = startCol;
    DisplayCardInfoBar();
  }
  Duel_RunPickZoneInputLoop();
  /* Callers that block on the loop must not leave their callbacks registered: an end-of-turn
   * pass would otherwise re-enter targeting with a stale validator. */
  Duel_ClearPickZone();

  chosen = gEffectSkelPickCancelled ? NULL : gEffectSkelPickChosen;

  gEffectSkelPickCount = 0;
  gEffectSkelPickChosen = savedChosen;
  gEffectSkelPickCancelled = savedCancelled;
  return chosen;
}

struct DuelCard *EffectSkeleton_PlayerPickZone(struct DuelCard **candidates, u8 count, struct DuelCard *origin)
{
  return PickZoneRun(candidates, count, origin, FALSE);
}

struct DuelCard *EffectSkeleton_PlayerPickZoneOwnFirst(struct DuelCard **candidates, u8 count, struct DuelCard *origin)
{
  return PickZoneRun(candidates, count, origin, TRUE);
}

/* ---- hand row (SK_DISCARD "pick") ----------------------------------------------------------
 * The human's hand is fixed row PLAYER_HAND (4), columns 0..ExpandedHand_MaxSlots()-1 (the extra slots are
 * outside gFixedZones, so the hand is read through ExpandedHand_GetPlayerHandZone). The same EWRAM pick state
 * is used. Duel_EnterPickZoneTargeting only scans the four field rows, so the cursor is put on the hand row here.
 */

static u8 IsPickHandTarget(u8 fixedRow, u8 fixedCol)
{
  if (fixedRow != PLAYER_HAND)
    return FALSE;

  return IsCandidate(ExpandedHand_GetPlayerHandZone(fixedCol));
}

static void ResolvePickHandTarget(u8 fixedRow, u8 fixedCol)
{
  if (!IsPickHandTarget(fixedRow, fixedCol))
    return;

  gEffectSkelPickChosen = ExpandedHand_GetPlayerHandZone(fixedCol);
}

static u8 AiPickNoHandTarget(u8 *outRow, u8 *outCol)
{
  (void)outRow;
  (void)outCol;
  return FALSE; /* the AI never opens this pick; it takes the automatic discard */
}

struct DuelCard *EffectSkeleton_PlayerPickHandCard(struct DuelCard **candidates, u8 count)
{
  struct DuelCard *savedChosen = gEffectSkelPickChosen;
  struct DuelCard *chosen;
  u8 savedCancelled = gEffectSkelPickCancelled;
  u8 origRow = gDuelCursor.currentY;
  u8 origCol = gDuelCursor.currentX;
  u8 startCol = 0;
  u8 col;
  u8 i;

  if (candidates == NULL || count == 0 || count > EFFECT_SKEL_PICK_MAX)
    return NULL;

  for (i = 0; i < count; i++)
    gEffectSkelPickCandidates[i] = candidates[i];
  gEffectSkelPickCount = count;
  gEffectSkelPickChosen = NULL;
  gEffectSkelPickCancelled = FALSE;

  for (col = 0; col < ExpandedHand_MaxSlots(); col++) {
    if (ExpandedHand_GetPlayerHandZone(col) == candidates[0]) {
      startCol = col;
      break;
    }
  }

  /* The return spot is the cursor as it was (a finished or cancelled pick restores destY / destX). */
  gDuelCursor.destY = origRow;
  gDuelCursor.destX = origCol;
  gDuelCursor.currentY = PLAYER_HAND;
  gDuelCursor.currentX = startCol;
  gDuelCursor.state = DUEL_CURSOR_PICK_ZONE;
  gPickZoneReentered = TRUE;
  DisplayCardInfoBar();
  sub_8041E70(origRow, PLAYER_HAND);

  Duel_SetupPickZone(IsPickHandTarget, ResolvePickHandTarget, CancelPickFieldTarget,
                     AiPickNoHandTarget);
  Duel_RunPickZoneInputLoop();
  Duel_ClearPickZone();

  chosen = gEffectSkelPickCancelled ? NULL : gEffectSkelPickChosen;

  gEffectSkelPickCount = 0;
  gEffectSkelPickChosen = savedChosen;
  gEffectSkelPickCancelled = savedCancelled;
  return chosen;
}

/* ---- picker SELF on who OPP (PG8) ----------------------------------------------------------
 * The human controller looks at the opponent's hand (the same revealed-hand selection the legacy Confiscation and
 * The Forceful Sentry used) and picks one card. The selection has no cancel: a card must be chosen.
 */

struct DuelCard *EffectSkeleton_PlayerPickOppHand(struct DuelCard **handRow)
{
  s8 col;

  col = SelectExchangeHandCard(handRow);
  if (col < 0)
    return NULL;
  return handRow[(u8)col];
}

void EffectSkeleton_ShowOppHandResult(void)
{
  ShowExchangeOpponentHandResult();
}

/* ---- Graveyard pick (SK_ADD_FROM_GY "pick", PG18 Salvage) ---------------------------------- */

/* The player's choice of one Graveyard card: the menu lists the cards at indices (newest first, as the caller built them). One
 * candidate needs no menu. Cancel gives -1. The deck menu state is saved and restored, as the legacy Salvage pick did. */
s16 EffectSkeleton_PlayerPickGraveyardIndex(u8 fixedDuelist, const u8 *indices, u8 count)
{
  static const u8 labels[] APPEND_RODATA = {
    DECK_MENU_PICK_LABEL_DETAILS,
    DECK_MENU_PICK_LABEL_SELECT_CARD,
  };
  u8 savedDeckMenu[sizeof(gDeckMenu)];
  u8 i;
  s16 chosen;

  if (count == 0 || count > EXPANDED_GRAVEYARD_CAPACITY)
    return -1;

  DECKMENU_SAVE();

  for (i = 0; i < EXPANDED_GRAVEYARD_CAPACITY; i++)
    gDeckMenu.cards[i] = CARD_NONE;
  for (i = 0; i < count; i++)
    gDeckMenu.cards[i] = GraveyardExpand_GetCardAt(fixedDuelist, indices[i]);

  gDeckMenu.cost = 0;
  gDeckMenu.currentPos = 0;
  gDeckMenu.sortMode = 0;
  gDeckMenu.displayMode = 1;
  gDeckMenu.cardCount = count;

  if (count == 1) {
    chosen = (s16)indices[0];
    DECKMENU_RESTORE();
    return chosen;
  }

  DeckMenu_BeginDuelTrunkView();
  if (!DeckMenuMainPickConfirmWithLabels(labels, ARRAY_COUNT(labels))) {
    DECKMENU_RESTORE();
    DeckMenu_EndDuelTrunkView();
    return -1;
  }

  chosen = (s16)indices[gDeckMenu.currentPos];
  DECKMENU_RESTORE();
  DeckMenu_EndDuelTrunkView();
  return chosen;
}

/* B3 (Snake Rain): the human's pick of one undrawn Deck card of fixedDuelist from indices[] (the Deck menu). The chosen entry is read
 * by its card id (the menu is shown sorted, so currentPos is not an index into indices), and mapped to the first index with that
 * id, as PickDeckIndexExcluding does (effect_skeleton_deck_pick.c). -1 on cancel. */
s16 EffectSkeleton_PlayerPickDeckIndex(u8 fixedDuelist, const u8 *indices, u8 count)
{
  static const u8 labels[] APPEND_RODATA = {
    DECK_MENU_PICK_LABEL_DETAILS,
    DECK_MENU_PICK_LABEL_SELECT_CARD,
  };
  u8 savedDeckMenu[sizeof(gDeckMenu)];
  u16 chosenId;
  u8 i;
  s16 chosen = -1;

  if (count == 0 || count > EXPANDED_GRAVEYARD_CAPACITY)
    return -1;

  DECKMENU_SAVE();

  for (i = 0; i < EXPANDED_GRAVEYARD_CAPACITY; i++)
    gDeckMenu.cards[i] = CARD_NONE;
  for (i = 0; i < count; i++)
    gDeckMenu.cards[i] = gDuelDecks[fixedDuelist].cards[indices[i]];

  gDeckMenu.cost = 0;
  gDeckMenu.currentPos = 0;
  gDeckMenu.sortMode = 0;
  gDeckMenu.displayMode = 1;
  gDeckMenu.cardCount = count;

  if (count == 1) {
    chosen = (s16)indices[0];
    DECKMENU_RESTORE();
    return chosen;
  }

  DeckMenu_BeginDuelTrunkView();
  if (!DeckMenuMainPickConfirmWithLabels(labels, ARRAY_COUNT(labels))) {
    DECKMENU_RESTORE();
    DeckMenu_EndDuelTrunkView();
    return -1;
  }

  chosenId = gDeckMenu.cards[gDeckMenu.currentPos];
  DECKMENU_RESTORE();
  DeckMenu_EndDuelTrunkView();
  for (i = 0; i < count; i++) {
    if (gDuelDecks[fixedDuelist].cards[indices[i]] == chosenId) {
      chosen = (s16)indices[i];
      break;
    }
  }
  return chosen;
}
