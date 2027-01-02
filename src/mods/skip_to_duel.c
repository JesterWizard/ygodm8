/*
 * Boot straight into a duel. Ported from old-mods' skip_to_duel boot
 * hook: initialise a new game in memory, bypass the naming screen and
 * opening cutscene, and enter DuelMain. After the duel, drop into the
 * overworld, which the new-game init has set up, unless "Duel, Then
 * Title" is also on, in which case it progresses to the main (title)
 * screen instead. Off unless chosen in System > Runtime Config; the
 * choices are read at power on, before the copyright screens, so they
 * take effect on the next boot.
 */
#include "global.h"
#include "mod_settings.h"
#include "duel.h"
#include "duel_main.h"
#include "overworld.h"
#include "ui_mods.h"

#if MOD_SKIP_TO_DUEL

/* The duelist the boot duel is fought against. */
#define SKIP_TO_DUEL_OPPONENT 2

void InitNewGame(void);

bool8 TrySkipToDuel(void) {
  if (!MOD_ON(SKIP_TO_DUEL))
    return FALSE;
  InitNewGame();
  SetFlag(0x2b);
  SetFlag(0x8);
  gDuelData.opponent = SKIP_TO_DUEL_OPPONENT;
  REG_DISPCNT = 0;
  DuelMain();
  if (MOD_ON(SKIP_TO_DUEL_TITLE))
    return TRUE; /* progress to the main screen: CopyrightScreensMain
                    returns and AgbMain goes to TitleScreenMain */
  /* DuelMain returns after the duel ends. Enter the overworld, which
     never returns, so TitleScreenMain is never reached. */
  OverworldMain();
  return TRUE;
}

#endif
