#include "global.h"
#include "constants/card_ids.h"

u8 IsImmuneToTrapEffectsOnField(u16 cardId, u8 turnRow) {
  if (turnRow != ACTIVE_DUELIST_MONSTER_ROW && turnRow != INACTIVE_DUELIST_MONSTER_ROW)
    return FALSE;

  return cardId == BLUE_EYES_TYRANT_DRAGON
      || cardId == ELEMENTAL_HERO_WILDHEART
      || cardId == LYRILUSC_INDEPENDENT_NIGHTINGALE;
}
