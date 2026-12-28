#include "global.h"
#include "mods.h"
#include "duel.h"
#include "ui_mods.h"

#if MOD_MILLENNIUM_TRACKER

#include "millennium_assets.h"

#define ICON_ROW             11
#define ICON_SIDE            4 /* tiles */
#define ICON_TILES           (ICON_SIDE * ICON_SIDE)
#define ICON_BASE            0xA0
#define SILHOUETTE_BASE      0x110
#define ICON_PALETTE         13
#define SILHOUETTE_PALETTE   14

void SetMillenniumItemOwned(u8 item, u8 owned) {
  if (item < MILLENNIUM_ITEM_COUNT)
    gMillenniumItemsOwned[item] = owned != 0;
}

/* Seven icons under the status numbers: colour if owned, black if not. */
void DrawMillenniumTracker(void) {
  u8 *chars = (u8 *)&gBgVram + 0xC000;
  u16 (*map)[32] = (u16 (*)[32])((u8 *)&gBgVram + 0xF800);
  u32 item, x, y;

  CpuCopy16(sMillenniumItemPalette, gPaletteBuffer + ICON_PALETTE * 16, 32);
  CpuCopy16(sMillenniumSilhouettePalette, gPaletteBuffer + SILHOUETTE_PALETTE * 16, 32);
  gPaletteBuffer[SILHOUETTE_PALETTE * 16 + 1] = 0;

  for (item = 0; item < MILLENNIUM_ITEM_COUNT; item++) {
    bool32 owned = gMillenniumItemsOwned[item];
    u32 tile = (owned ? ICON_BASE : SILHOUETTE_BASE) + item * ICON_TILES;
    u32 palette = owned ? ICON_PALETTE : SILHOUETTE_PALETTE;

    CpuCopy32(owned ? sMillenniumItemTileSets[item] : sMillenniumItemSilhouetteTileSets[item],
              chars + tile * 32, ICON_TILES * 32);
    for (y = 0; y < ICON_SIDE; y++)
      for (x = 0; x < ICON_SIDE; x++)
        map[ICON_ROW + y][sMillenniumItemMapCols[item] + x] =
            (palette << 12) | (tile + y * ICON_SIDE + x);
  }
}

#endif
