#include "global.h"
#include "mods.h"
#include "overworld.h"
#include "ui_mods.h"

#if MOD_DUEL_ICON

/* OBJ tile, palette bank and OAM entries (one per NPC) unused by the overworld. */
#define ICON_TILE      0x3FF
#define ICON_PALETTE   11
#define ICON_FIRST_OAM 50
#define ICON_X_OFFSET  4
#define ICON_Y_OFFSET  36

u32 CheckFlag(u32);

extern struct OamData gOamBuffer[];

/* 8x8, 4bpp; from the old mods' assets/icons/duel.png. */
static const u8 sIconTiles[] = {
  0x00, 0x10, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x31, 0x10, 0x00, 0x10, 0x31, 0x31, 0x01, 0x31, 0x21, 0x33, 0x11, 0x31, 0x42, 0x24, 0x13, 0x31, 0x42, 0x24, 0x13, 0x10, 0x23, 0x32, 0x01
};
static const u16 sIconPalette[] = {
  0x0000, 0x241F, 0x13FF, 0x029F, 0x77DF
};

/*
 * A repeatable duelist's R script holds a DUEL command. A story duelist's
 * starts with a flag check, and they can be duelled while the flag is clear.
 */
static bool32 CanDuel(const struct Object *object) {
  const u8 *script;
  u32 i;

  if (object->scriptR == NULL || object->scriptR == object->scriptA)
    return FALSE;
  script = object->scriptR->start;
  if (script == NULL)
    return FALSE;
  if (script[0] == '#' && script[1] == '7')
    return !CheckFlag(script[2]);
  for (i = 0; i < 511 && script[i] != ']'; i++)
    if (script[i] == '@' && script[i + 1] == '0')
      return TRUE;
  return FALSE;
}

void DrawDuelIcons(void) {
  u32 i;

  CpuCopy16(sIconTiles, (void *)(0x06010000 + ICON_TILE * 32), sizeof(sIconTiles));
  CpuCopy16(sIconPalette, gPaletteBuffer + 0x100 + ICON_PALETTE * 16, sizeof(sIconPalette));
  CpuCopy16(sIconPalette, (void *)(OBJ_PLTT + ICON_PALETTE * 32), sizeof(sIconPalette));

  for (i = 1; i < 15; i++) {
    const struct Object *object = &gOverworld.objects[i];
    u16 *oam = (u16 *)gOamBuffer + (ICON_FIRST_OAM + i - 1) * 4;
    s32 x = object->x * 2 + gOverworld.shakeOffsetX - ICON_X_OFFSET;
    s32 y = object->y * 2 - object->elevation + gOverworld.shakeOffsetY - ICON_Y_OFFSET;

    if (x >= 0 && x < 240 && y >= 0 && y < 160 && CanDuel(object)) {
      oam[0] = y;
      oam[1] = x;
      oam[2] = ICON_TILE | (ICON_PALETTE << 12);
    }
    else {
      oam[0] = 0xA0;
      oam[1] = 0xF0;
      oam[2] = 0xC00;
    }
    oam[3] = 0;
  }
}

#endif
