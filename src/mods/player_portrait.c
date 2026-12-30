/*
 * A dialogue portrait of the player, PORTRAIT_PLAYER in a script's portrait
 * command. See documentation/custom-portraits.md.
 */
#include "global.h"
#include "mods.h"
#include "ui_mods.h"

#if MOD_PLAYER_PORTRAIT

extern u8 gSharedMem[];

/* The pixels are shifted to the portrait palette, 0xC0, by offset_portrait_8bpp.py. */
static const u32 sTiles[] = INCBIN_U32("graphics/mods/portraits/player.8bpp.lz");
static const u16 sPalette[] = INCBIN_U16("graphics/mods/portraits/player.gbapal");

void LoadPlayerPortrait(void) {
  u32 row;

  LZ77UnCompWram(sTiles, gSharedMem);
  for (row = 0; row < 8; row++)
    CpuCopy16(gSharedMem + row * 512, gBgVram.cbb4 + 0x2000 + row * 1024, 512);
  CpuCopy16(sPalette, gPaletteBuffer + 256 + 0xC0, sizeof(sPalette));
}

#endif
