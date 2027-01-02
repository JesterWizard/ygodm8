#ifndef GUARD_EXPANDED_CARD_HAND_H
#define GUARD_EXPANDED_CARD_HAND_H

#include "gba/types.h"

struct DuelCard;

/* Mid-turn hard cap. End-of-turn discard brings the hand down to
   HAND_SIZE_LIMIT. The board stays five wide: overflow cards live in
   gHandExtraSlots beside gDuel.hands, and the hand is kept packed to
   the front whenever a hand zone is cleared. */
#define MAX_HAND_CARDS 10
#define HAND_SIZE_LIMIT 6
#define MAX_HAND_EXTRA 5 /* MAX_HAND_CARDS - MAX_ZONES_IN_ROW (5) */
#define HAND_SLOT_FIRST_EXTRA 5
#define HAND_SLOT_LAST (MAX_HAND_CARDS - 1)

extern struct DuelCard gHandExtraSlots[2][MAX_HAND_EXTRA];

bool8 IsExpandedCardHandEnabled(void);
void ExpandedHand_Init(void);
void ExpandedHand_Save(void);
void ExpandedHand_Restore(void);
bool8 ExpandedHand_TryDrawCard(unsigned turn);

u8 ExpandedHand_Count(u8 fixedDuelist);
u8 ExpandedHand_MaxSlots(void);
bool8 ExpandedHand_HasDrawRoom(u8 fixedDuelist);
bool8 ExpandedHand_UsesCompressedLayout(u8 fixedDuelist);
bool8 ExpandedHand_UsesBlankOverlapLayout(u8 fixedDuelist);
bool8 ExpandedHand_ShouldHideHandAtkDef(u8 fixedDuelist);
s16 ExpandedHand_GetScreenX(u8 col, u8 fixedDuelist);

struct DuelCard *ExpandedHand_GetFixed(u8 fixedDuelist, u8 col);
struct DuelCard *ExpandedHand_GetPlayerHandZone(u8 col);
struct DuelCard *ExpandedHand_GetTurnHandZone(u8 turnDuelist, u8 col);
struct DuelCard *ExpandedHand_ZoneAtHandRow(struct DuelCard **handRow, u8 col);

u8 ExpandedHand_IsHandRowPtr(struct DuelCard **zonePtr);
u8 ExpandedHand_FixedDuelistForHandRow(struct DuelCard **zonePtr);
u8 ExpandedHand_IsHandZone(const struct DuelCard *zone);
u8 ExpandedHand_OwnerOf(const struct DuelCard *zone);
u8 ExpandedHand_CountMatchingInRow(struct DuelCard **zonePtr, unsigned short cardId);
s8 ExpandedHand_FirstEmptyExtra(struct DuelCard **zonePtr);

void ExpandedHand_Compact(u8 fixedDuelist);
void ExpandedHand_OnZoneCleared(struct DuelCard *zone);
void ExpandedHand_EnforceSizeLimit(u8 fixedDuelist);

u8 ExpandedHand_CursorMaxX(u8 row);
void ExpandedHand_ClampCursorX(void);

void ExpandedHand_DrawHandOam(void);
void ExpandedHand_HideExtraOam(void);
void ExpandedHand_RefreshExtraTiles(void);
void ExpandedHand_MaybeBlankHandTiles(void);
void ExpandedHand_ComposeGreyArtTile(u8 *tilePtr);
void ExpandedHand_ComposeCardTile(u8 *tilePtr, struct DuelCard *card, u8 opponent);

u16 ExpandedHand_ExtraTileIndex(void);

#endif
