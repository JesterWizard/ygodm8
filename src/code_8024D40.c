#include "global.h"

struct GameMenuData {
  u8 action;
  u8 cursorState;
  u8 textAnimationState;
  u8 textAnimationCounter;
  u8 cursorAnimationState;
  u8 cursorAnimationCounter;
};
struct OamStuff {
  u16 attr0;
  u16 attr1;
  u16 attr2;
  u16 attr3;
};
struct SpriteAnimGroup {
  u8 duration;
  u8 spriteCount;
  struct OamStuff *sprites;
};

extern u8 gGameMenuIndexA[];
extern struct SpriteAnimGroup *gSpriteAnimGroupTable[];
extern u16 gOamBuffer[];

// Same as CopyNewGamePlusCursorOamEntries, with the sprite index taken from gGameMenuIndexA.
__attribute__((section(".text_8024D40")))
void CopyDifficultyMenuCursorOamEntries(struct GameMenuData *menuData) {
  u8 index;
  struct SpriteAnimGroup *entry;
  struct SpriteAnimGroup **table;
  u32 *oam;
  register u32 *base asm("r2");
  u32 *dst;
  u32 i;
  u32 tmp;
  u16 half;

  index = gGameMenuIndexA[menuData->cursorState];
  base = (u32 *)(gOamBuffer + 8);
  entry = gSpriteAnimGroupTable[index];
  // Forces retail's register copy; a plain assignment is folded away.
  asm("" : "=r"(oam) : "0"(base));
  i = 0;
  table = gSpriteAnimGroupTable;
  dst = oam - 4;
  for (; i < entry->spriteCount; i++) {
    *oam = ((entry->sprites[i].attr1 << 16) | entry->sprites[i].attr0) & 0xFFFFF3FF;
    *oam++ = *oam;
    *oam = entry->sprites[i].attr2 & 0xFFFFF3FF;
    *oam |= 0x800;
    oam++;
  }
  entry = table[index];
  oam = dst;
  for (i = 0; i < entry->spriteCount; i++) {
    // The two-step narrowing of attr1 is needed for the match.
    tmp = entry->sprites[i].attr1;
    half = tmp;
    *oam = ((half << 16) | entry->sprites[i].attr0) & 0xFFFFF3FF;
    *oam++ |= 0x400;
    *oam = entry->sprites[i].attr2 & 0xFFFFF3FF;
    *oam |= 0x800;
    oam++;
  }
}

__attribute__((section(".text_8024DF8")))
void FadeToBlack (void) {
  unsigned short i;
  unsigned short j;
  for (i = 0; i < 16; i++) {
    j = 0;
    do {
      struct PlttData *pltt = (struct PlttData*)&gPaletteBuffer[j];
      if (pltt->r > 1)
        pltt->r -= 2;
      else
        pltt->r = 0;
      if (pltt->g > 1)
        pltt->g -= 2;
      else
        pltt->g = 0;
      if (pltt->b > 1)
        pltt->b -= 2;
      else
        pltt->b = 0;
      j++;
    } while (j < 512);
    SetVBlankCallback(LoadPalettes);
    WaitForVBlank();
  }
}
asm(".align 2, 0");
