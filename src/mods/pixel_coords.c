/*
 * Player screen pixel coordinates on the overworld, from old-mods.
 * The text sits on BG0 at row 1, column 2, in the spare char tiles
 * above the textbox tiles, refreshed on the overworld refresh paths.
 */
#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "overworld.h"
#include "text.h"

#if MOD_SHOW_PIXEL_COORDS

#define OVERLAY_BASE_TILE 0x134
#define OVERLAY_MAX_CHARS 12
#define OVERLAY_ROW       1
#define OVERLAY_COL       2
/* The spare char tiles just below the BG0 tilemap (sbb1D) in VRAM:
   the buffer copy sits 0x180 bytes before sbb1D in both. */
#define OVERLAY_CHARBUF_VRAM ((void *)0x0600E680)
#define OVERLAY_CHARBUF_BUF ((u8 *)gBgVram.sbb1D - 0x180)
#define OVERLAY_TILEMAP_VRAM ((vu16 *)0x0600E800)

static s32 ClampInt(s32 value, s32 min, s32 max) {
  if (value < min)
    return min;
  if (value > max)
    return max;
  return value;
}

static char *AppendSignedInt(char *out, s32 value) {
  char tmp[12];
  unsigned u;
  int n = 0;

  if (value < 0) {
    *out++ = '-';
    u = (unsigned)-value;
  } else {
    u = (unsigned)value;
  }
  do {
    tmp[n++] = (char)('0' + (u % 10));
    u /= 10;
  } while (u != 0 && n < (int)sizeof(tmp));
  while (n > 0)
    *out++ = tmp[--n];
  return out;
}

static void WriteOverlayString(const char *str) {
  u16 *tilemap = gBgVram.sbb1D[OVERLAY_ROW];
  u16 attrs = tilemap[OVERLAY_COL] & 0xFC00;
  int i;

  CopyStringTilesToVRAMBuffer(OVERLAY_CHARBUF_BUF, (const u8 *)str, 0x001);
  for (i = 0; i < OVERLAY_MAX_CHARS && str[i] != '\0'; i++)
    tilemap[OVERLAY_COL + i] = attrs | (OVERLAY_BASE_TILE + i);
  for (; i < OVERLAY_MAX_CHARS; i++)
    tilemap[OVERLAY_COL + i] = attrs | 0xC0;
}

static void ClearOverlay(void) {
  u16 *tilemap = gBgVram.sbb1D[OVERLAY_ROW];
  u16 attrs = tilemap[OVERLAY_COL] & 0xFC00;
  int i;

  for (i = 0; i < OVERLAY_MAX_CHARS; i++)
    tilemap[OVERLAY_COL + i] = attrs | 0xC0;
}

static void PatchOverlayVram(int drawText) {
  vu16 *vramMap = OVERLAY_TILEMAP_VRAM;
  u16 *bufMap = gBgVram.sbb1D[OVERLAY_ROW];
  int i;

  if (drawText)
    CpuCopy16(OVERLAY_CHARBUF_BUF, OVERLAY_CHARBUF_VRAM,
              OVERLAY_MAX_CHARS * 32);
  for (i = 0; i < OVERLAY_MAX_CHARS; i++)
    vramMap[OVERLAY_ROW * 32 + OVERLAY_COL + i] = bufMap[OVERLAY_COL + i];
}

void UpdatePixelCoordsOverlay(void) {
  char buf[OVERLAY_MAX_CHARS + 1];
  char *p;
  s32 screenX;
  s32 screenY;

  if (!MOD_ON(SHOW_PIXEL_COORDS)) {
    ClearOverlay();
    PatchOverlayVram(FALSE);
    return;
  }
  /* The same sums SetObjectSpriteOam uses for the player's OAM. */
  screenX = gOverworld.objects[0].x * 2 + gOverworld.shakeOffsetX - 16;
  screenY = gOverworld.objects[0].y * 2 - gOverworld.objects[0].elevation
            + gOverworld.shakeOffsetY - 24
            - gOverworld.objects[0].scriptYOffset;
  screenX = ClampInt(screenX, 0, 239);
  screenY = ClampInt(screenY, 0, 159);
  p = buf;
  *p++ = 'X';
  *p++ = ':';
  p = AppendSignedInt(p, screenX);
  *p++ = ' ';
  *p++ = 'Y';
  *p++ = ':';
  p = AppendSignedInt(p, screenY);
  *p = '\0';
  WriteOverlayString(buf);
  PatchOverlayVram(TRUE);
}

#endif
