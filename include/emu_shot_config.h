#ifndef GUARD_EMU_SHOT_CONFIG_H
#define GUARD_EMU_SHOT_CONFIG_H

#include "gba/types.h"

/*
 * ROM-resident config for the headless emu_shot harness
 * (tools/emu_shot.py), patched in a copy of the ROM before running:
 * enabled boots into a duel (or tutorial layout) at power on, with
 * the given opponent, player deck card and opening hand. All zero in
 * the shipped ROM, so the game boots normally. The wrapper reads
 * field offsets from this struct with a host probe; keep field
 * names/order in sync with tools/emu_shot.py.
 */
struct EmuShotConfig {
  u8 enabled;
  u8 suppressInstantWin;
  u16 opponent;
  u16 layout; /* absolute tutorial index; 0 = plain duel */
  u16 deckCard;
  u16 hand[5];
};

extern const struct EmuShotConfig gEmuShotConfigRom;

bool8 EmuShotEnabled(void);
bool8 EmuShotSuppressInstantWin(void);
void EmuShotApplyOpeningHand(void);

#endif
