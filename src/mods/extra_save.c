#include "global.h"
#include "mods.h"
#include "ui_mods.h"

/*
 * Mod state kept beside each save copy, in SRAM past the retail data, which
 * ends at 0x787 and 0x4767.
 */
#define FIRST_EXTRA   0x0E000790
#define SECOND_EXTRA  0x0E004770

#if MOD_SHINY_ZONES || MOD_MILLENNIUM_TRACKER

int WriteBytesToSramVerified(u8 *, int, int);
extern void (*gSaveAccessFunc)(int, u8 *, int);

void ResetModSaveData(void) {
  CpuFill16(0, gShinyZoneFlags, sizeof(gShinyZoneFlags));
  CpuFill16(0, gMillenniumItemsOwned, sizeof(gMillenniumItemsOwned));
}

void SaveModData(u32 copy) {
  int address = copy == 0 ? FIRST_EXTRA : SECOND_EXTRA;

  WriteBytesToSramVerified(gShinyZoneFlags, address, sizeof(gShinyZoneFlags));
  WriteBytesToSramVerified(gMillenniumItemsOwned, address + sizeof(gShinyZoneFlags),
                           sizeof(gMillenniumItemsOwned));
}

void LoadModData(u32 copy) {
  int address = copy == 0 ? FIRST_EXTRA : SECOND_EXTRA;

  gSaveAccessFunc(address, gShinyZoneFlags, sizeof(gShinyZoneFlags));
  gSaveAccessFunc(address + sizeof(gShinyZoneFlags), gMillenniumItemsOwned,
                  sizeof(gMillenniumItemsOwned));
}

#endif
