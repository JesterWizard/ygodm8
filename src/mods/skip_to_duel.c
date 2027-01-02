/*
 * Boot straight into a duel. Ported from old-mods' skip_to_duel boot
 * hook: initialise a new game in memory, bypass the naming screen and
 * opening cutscene, and enter DuelMain. After the duel, drop into the
 * overworld, which the new-game init has set up, unless "Duel, Then
 * Title" is also on, in which case it progresses to the main (title)
 * screen instead. Off by default (see SetDefaults in mod_settings.c);
 * turn it on in System > Runtime Config. The choices are read at power
 * on, before the copyright screens, so they take effect on the next boot.
 */
#include "global.h"
#include "mod_settings.h"
#include "debug_tools.h"
#include "duel.h"
#include "duel_main.h"
#include "emu_shot_config.h"
#include "overworld.h"
#include "ui_mods.h"

#if MOD_SKIP_TO_DUEL

/* The duelist the boot duel is fought against. */
#define SKIP_TO_DUEL_OPPONENT 2

void InitNewGame(void);

bool8 TrySkipToDuel(void) {
  u32 opponent = SKIP_TO_DUEL_OPPONENT;
#if MOD_EMU_SHOT_CONFIG
  bool8 emu = EmuShotEnabled();

  if (emu && gEmuShotConfigRom.opponent != 0)
    opponent = gEmuShotConfigRom.opponent;
#else
  bool8 emu = FALSE;
#endif
  if (!MOD_ON(SKIP_TO_DUEL) && !emu)
    return FALSE;
  InitNewGame();
#if MOD_CUSTOM_CARDS
  /* Showcase the first custom card in the boot duel: the boot deck is
     all Magic Cylinders so it is in the opening hand to set and test,
     like a deck preset swaps the whole deck without touching trunk
     quantities (deck_presets.c). */
  {
    u32 i;
    for (i = 0; i < DECK_SIZE; i++)
      gDeckMenu.cards[i] = MAGIC_CYLINDER;
  }
#endif
  SetFlag(0x2b);
  SetFlag(0x8);
  gDuelData.opponent = opponent;
  REG_DISPCNT = 0;
#if MOD_EMU_SHOT_CONFIG && MOD_DEBUG_MENU
  if (emu && gEmuShotConfigRom.layout != 0)
    RunTutorial(gEmuShotConfigRom.layout);
  else
#endif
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
