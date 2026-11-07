#include "global.h"
#include "constants/card_ids.h"

u8 IsImmuneToTrapEffectsOnField(u16 cardId, u8 turnRow) {
  if (turnRow != ACTIVE_DUELIST_MONSTER_ROW && turnRow != INACTIVE_DUELIST_MONSTER_ROW)
    return FALSE;

  /* INF23: the Elemental HERO Wildheart zone flag IMMUNE_TO_TRAPS (see the manifest) replaces its entry here. */
  return cardId == BLUE_EYES_TYRANT_DRAGON
      || cardId == LYRILUSC_INDEPENDENT_NIGHTINGALE;
}
