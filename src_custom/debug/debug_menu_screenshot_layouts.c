#include "global.h"
#include "configs/runtime.h"
#include "timed_duel.h"
#include "constants/card_ids.h"
#include "constants/duel_fields.h"
#include "debug_menu_timed_duel_macros.h"

/* Screenshot boards for tools/emu_shot (see documentation/screenshot-harness.md).
 * Board rows: opponent backrow, opponent monsters, player monsters, player backrow
 * (see MechanicsTutorial layouts and FixedRow in include/duel.h).
 * hands[0] = player, hands[1] = opponent. Layout index = position in the mechanics table + 1 for skip_to_duel_layout. */

/* SHOT_SMOKE: player GRAVEKEEPERS_GUARD (ATK) vs opponent KURIBOH (ATK), empty hands, 8000 LP each. */

const struct TimedDuelLayout sScreenshotLayout_Smoke APPEND_RODATA = {
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(KURIBOH), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_ATK(GRAVEKEEPERS_GUARD), TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
    { TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY, TD_EMPTY },
  },
  {
    { CARD_NONE },
    { CARD_NONE },
  },
  8000,
  8000,
  FIELD_NONE,
  0,
  0,
  CARD_NONE,
};
