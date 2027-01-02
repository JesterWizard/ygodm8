/*
 * The emu_shot harness config (include/emu_shot_config.h). The
 * wrapper patches a copy of this struct in the ROM copy it runs, so
 * the shipped values are all zero and the game boots normally.
 */
#include "global.h"
#include "mods.h"
#include "duel.h"
#include "emu_shot_config.h"

#if MOD_EMU_SHOT_CONFIG

const struct EmuShotConfig gEmuShotConfigRom = {0};

bool8 EmuShotEnabled(void) {
  return gEmuShotConfigRom.enabled != 0;
}

bool8 EmuShotSuppressInstantWin(void) {
  return gEmuShotConfigRom.enabled != 0 && gEmuShotConfigRom.suppressInstantWin != 0;
}

void EmuShotApplyOpeningHand(void) {
  u8 i;

  if (!EmuShotEnabled())
    return;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gEmuShotConfigRom.hand[i] != CARD_NONE)
      gDuel.hands[DUEL_PLAYER][i].id = gEmuShotConfigRom.hand[i];
  }
}

#endif
