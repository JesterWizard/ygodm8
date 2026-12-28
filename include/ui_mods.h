#ifndef GUARD_UI_MODS_H
#define GUARD_UI_MODS_H

/* MOD_DUEL_ICON */
void DrawDuelIcons(void);

/* MOD_PASSWORD_FEEDBACK */
void ShowPasswordResult(bool8 accepted);

/* MOD_CARD_DETAIL_NAV: the list the card detail view was opened from. */
#define CARD_NAV_NONE 0
#define CARD_NAV_DECK 1
#define CARD_NAV_TRUNK 2

extern u8 gCardDetailNav;

bool8 StepCardDetailNav(void);

/* MOD_SHOP_DROP_TEXT: cards the last win added to the shop. */
extern u16 gShopDrops[3];

void AddRecordedCardDrop(u32 slot, u16 cardId);
void DisplayShopDropText(void);

#endif
