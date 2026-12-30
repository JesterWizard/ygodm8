/*
 * L on the overworld shows a thought bubble over the player; L again hides it.
 * The picture follows the latest event flag set. See
 * documentation/thought-bubbles.md for adding one.
 */
#include "global.h"
#include "mod_settings.h"
#include "overworld.h"
#include "duel.h"
#include "constants/music_ids.h"
#include "ui_mods.h"

#if MOD_THOUGHT_BUBBLES

/* 128x64 as two 64x64 objects; OBJ tiles, palette and OAM unused by the overworld. */
#define BUBBLE_TILE       0x300
#define BUBBLE_PALETTE    15
#define BUBBLE_OAM        65
#define BUBBLE_WIDTH      128
#define BUBBLE_HEIGHT     64

extern struct OamData gOamBuffer[];
extern u16 gNewButtons;
extern u8 gThoughtBubbleShown;
extern u16 gThoughtBubbleFlag;

static const u32 sDefaultTiles[] = INCBIN_U32("graphics/mods/thought_bubbles/event_01/thought.lz");
static const u16 sDefaultPalette[] = INCBIN_U16("graphics/mods/thought_bubbles/event_01/thought.gbapal");
static const u32 sNecklaceTiles[] = INCBIN_U32("graphics/mods/thought_bubbles/event_02/thought.lz");
static const u16 sNecklacePalette[] = INCBIN_U16("graphics/mods/thought_bubbles/event_02/thought.gbapal");

struct ThoughtBubble {
  u16 flag; /* shown while this was the latest flag set */
  const u32 *tiles;
  const u16 *palette;
};

/* The first row is the one for every other flag. */
static const struct ThoughtBubble sBubbles[] = {
  {0, sDefaultTiles, sDefaultPalette},
  {0x2B, sNecklaceTiles, sNecklacePalette},
};

static void LoadBubbleGraphics(void) {
  const struct ThoughtBubble *bubble = &sBubbles[0];
  u32 i;

  for (i = 1; i < ARRAY_COUNT(sBubbles); i++)
    if (sBubbles[i].flag == gThoughtBubbleFlag)
      bubble = &sBubbles[i];
  LZ77UnCompVram(bubble->tiles, (void *)(0x06010000 + BUBBLE_TILE * 32));
  CpuCopy16(bubble->palette, gPaletteBuffer + 0x100 + BUBBLE_PALETTE * 16, 0x20);
  CpuCopy16(bubble->palette, (void *)(OBJ_PLTT + BUBBLE_PALETTE * 32), 0x20);
}

/* TRUE while the bubble has the buttons: it is up, or L has just been used. */
bool8 ThoughtBubbleInput(void) {
  if (gThoughtBubbleShown) {
    if (gNewButtons & L_BUTTON) {
      gThoughtBubbleShown = 0;
      PlayMusic(SFX_SELECT);
    }
    return TRUE;
  }
  if (!(gNewButtons & L_BUTTON) || !MOD_ON(THOUGHT_BUBBLES))
    return FALSE;
  gThoughtBubbleShown = 1;
  LoadBubbleGraphics();
  PlayMusic(SFX_SELECT);
  return TRUE;
}

static s32 Clamp(s32 value, s32 max) {
  if (value < 0)
    return 0;
  return value > max ? max : value;
}

void DrawThoughtBubble(void) {
  const struct Object *player = &gOverworld.objects[0];
  u16 *oam = (u16 *)gOamBuffer + BUBBLE_OAM * 4;
  s32 x = Clamp(player->x * 2 + gOverworld.shakeOffsetX - BUBBLE_WIDTH / 2 - 8,
                240 - BUBBLE_WIDTH);
  s32 y = Clamp(player->y * 2 - player->elevation + gOverworld.shakeOffsetY - BUBBLE_HEIGHT - 10,
                160 - BUBBLE_HEIGHT);
  u32 i;

  for (i = 0; i < 2; i++, oam += 4) {
    if (gThoughtBubbleShown) {
      oam[0] = y;
      oam[1] = (x + i * BUBBLE_WIDTH / 2) | 0xC000; /* 64x64 */
      oam[2] = (BUBBLE_TILE + i * 8) | (BUBBLE_PALETTE << 12);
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
