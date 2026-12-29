#include "global.h"
#include "mods.h"
#include "duel.h"
#include "ui_mods.h"

#if MOD_CARD_DETAIL_NAV

extern u16 gRepeatedOrNewButtons;

u16 GetNthCardOnScreen(u8);

/*
 * Left and right move the list cursor the detail view was opened from, so the
 * menu is on the same card when the view closes. Returns TRUE after loading a
 * new card into gCardInfo.
 */
bool8 StepCardDetailNav(void) {
  s32 step;
  s32 position;
  u16 cardId;

  if (gRepeatedOrNewButtons & DPAD_LEFT)
    step = -1;
  else if (gRepeatedOrNewButtons & DPAD_RIGHT)
    step = 1;
  else
    return FALSE;

  if (gCardDetailNav == CARD_NAV_DECK && gDeckMenu.cardCount > 1) {
    position = gDeckMenu.currentPos + step;
    if (position < 0)
      position = gDeckMenu.cardCount - 1;
    else if (position >= gDeckMenu.cardCount)
      position = 0;
    gDeckMenu.currentPos = position;
    cardId = gDeckMenu.cards[position];
    SetCardInfo(cardId);
  }
  else if (gCardDetailNav == CARD_NAV_TRUNK) {
    position = gTrunkMenu.currentPos + step;
    if (position < 0)
      position = NUM_TRUE_CARDS - 1;
    else if (position >= NUM_TRUE_CARDS)
      position = 0;
    gTrunkMenu.currentPos = position;
    cardId = GetNthCardOnScreen(2);
    SetCardInfoWithWarning(&cardId);
  }
  else
    return FALSE;
  return TRUE;
}

#endif
