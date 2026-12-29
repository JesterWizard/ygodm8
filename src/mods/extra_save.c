#include "global.h"
#include "mods.h"
#include "debug_menu.h"
#include "ui_mods.h"

/*
 * Mod state kept beside each save copy, in SRAM past the retail data, which
 * ends at 0x787 and 0x4767.
 */
#define FIRST_EXTRA   0x0E000790
#define SECOND_EXTRA  0x0E004770

#if MOD_EXTRA_SAVE

/* The card animation setting follows the two arrays: this mark and then the
 * setting, so that an older save without one keeps the default. */
#define SETTING_OFFSET (sizeof(gShinyZoneFlags) + sizeof(gMillenniumItemsOwned))
#define SETTING_MARK   0xA5
#define SPOT_OFFSET    (SETTING_OFFSET + 2)

extern u8 gCardAnimSpeed;

int WriteBytesToSramVerified(u8 *, int, int);
extern void (*gSaveAccessFunc)(int, u8 *, int);

void ResetModSaveData(void) {
  CpuFill16(0, gShinyZoneFlags, sizeof(gShinyZoneFlags));
  CpuFill16(0, gMillenniumItemsOwned, sizeof(gMillenniumItemsOwned));
#if MOD_DEBUG_MENU
  ForgetSavedSpot();
#endif
}

void SaveModData(u32 copy) {
  int address = copy == 0 ? FIRST_EXTRA : SECOND_EXTRA;
  u8 setting[2];

  WriteBytesToSramVerified(gShinyZoneFlags, address, sizeof(gShinyZoneFlags));
  WriteBytesToSramVerified(gMillenniumItemsOwned, address + sizeof(gShinyZoneFlags),
                           sizeof(gMillenniumItemsOwned));
  setting[0] = SETTING_MARK;
  setting[1] = gCardAnimSpeed;
  WriteBytesToSramVerified(setting, address + SETTING_OFFSET, sizeof(setting));
#if MOD_DEBUG_MENU
  WriteBytesToSramVerified((u8 *)&gSavedSpot, address + SPOT_OFFSET, sizeof(gSavedSpot));
#endif
}

void LoadModData(u32 copy) {
  int address = copy == 0 ? FIRST_EXTRA : SECOND_EXTRA;
  u8 setting[2];

  gSaveAccessFunc(address, gShinyZoneFlags, sizeof(gShinyZoneFlags));
  gSaveAccessFunc(address + sizeof(gShinyZoneFlags), gMillenniumItemsOwned,
                  sizeof(gMillenniumItemsOwned));
  gSaveAccessFunc(address + SETTING_OFFSET, setting, sizeof(setting));
  if (setting[0] == SETTING_MARK)
    gCardAnimSpeed = setting[1];
#if MOD_DEBUG_MENU
  gSaveAccessFunc(address + SPOT_OFFSET, (u8 *)&gSavedSpot, sizeof(gSavedSpot));
#endif
}

#endif
