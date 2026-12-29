/* The opponent's dialogue portrait, top left, while their turn-start line shows.
 * The next board redraw clears it. Ported from the old mods' voice portraits. */
#include "global.h"
#include "mods.h"
#include "duel.h"
#include "gfx_reg_buffers.h"
#include "overworld.h"
#include "ai.h"
#include "ui_mods.h"

#if MOD_VOICE_PORTRAITS

/* OBJ tile rows 4-11, columns 0-7 (2D mapping). No mini card uses them. */
#define PORTRAIT_VRAM_OFFSET 0x1000
#define PORTRAIT_BYTES       0x1000
#define PORTRAIT_OAM_SLOT    127

extern u8 **gPortraitTileTable[];
extern u16 **gPortraitPaletteTable[];
extern u8 gSharedMem[];
extern struct OamData gOamBuffer[];

void LZ77UnCompWram(const void *src, void *dest);
void WaitForVBlank(void);

static const u8 sPortraitByOpponent[] = {
#include "voice_portrait_table.inc"
};

static u8 PortraitForOpponent(void) {
  if (gDuelData.opponent < ARRAY_COUNT(sPortraitByOpponent)
      && sPortraitByOpponent[gDuelData.opponent] != PORTRAIT_NONE)
    return sPortraitByOpponent[gDuelData.opponent];

  switch (gDuelData.duelist.id) {
  case AI_DUELIST_YUGI:
    return PORTRAIT_YUGI;
  case AI_DUELIST_ATEM:
    return PORTRAIT_ATEM;
  case AI_DUELIST_KAIBA:
    return PORTRAIT_SETO;
  case AI_DUELIST_JOEY:
    return PORTRAIT_JOEY;
  case AI_DUELIST_EVIL_JOEY:
    return PORTRAIT_DARK_JOEY;
  }
  return PORTRAIT_NONE;
}

/* Cursor sprites, and any mini card reaching into the portrait's tiles. */
static void HideClashingSprites(void) {
  u32 i;

  for (i = 0; i < PORTRAIT_OAM_SLOT; i++) {
    u32 offset = gOamBuffer[i].tileNum * 32;

    if (i < 4
        || (offset >= PORTRAIT_VRAM_OFFSET && offset < PORTRAIT_VRAM_OFFSET + 8 * 0x400
            && offset % 0x400 < 0x200))
      HideOamSprite(&gOamBuffer[i]);
  }
}

void ShowVoicePortrait(void) {
  ShowDuelPortrait(PortraitForOpponent());
}

void ShowDuelPortrait(u8 portrait) {
  struct OamData *oam = &gOamBuffer[PORTRAIT_OAM_SLOT];
  u32 row;

  if (portrait == PORTRAIT_NONE)
    return;

  LZ77UnCompWram(gPortraitTileTable[portrait][0], gSharedMem);
  for (row = 0; row < 8; row++)
    CpuCopy16(gSharedMem + row * (PORTRAIT_BYTES / 8),
              gBgVram.cbb4 + PORTRAIT_VRAM_OFFSET + row * 0x400, PORTRAIT_BYTES / 8);
  CpuCopy16(*gPortraitPaletteTable[portrait], gPaletteBuffer + 256 + 0xC0, 128);
  /* Tiles and palette go up before the sprite does. */
  WaitForVBlank();
  LoadObjVRAM();
  LoadPalettes();

  HideClashingSprites();
  HideOamSprite(oam);
  oam->affineMode = ST_OAM_AFFINE_OFF;
  oam->objMode = ST_OAM_OBJ_NORMAL;
  oam->mosaic = 0;
  oam->bpp = 1;
  oam->shape = ST_OAM_SQUARE;
  oam->size = 3; /* 64x64 */
  oam->priority = 0;
  oam->tileNum = PORTRAIT_VRAM_OFFSET / 32;
  oam->x = 8;
  oam->y = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->paletteNum = 12;
  LoadOam();
}

#endif
