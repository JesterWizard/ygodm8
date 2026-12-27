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
  u16 unk0;
  u16 unk2;
  u16 unk4;
  u16 unk6;
};
struct Unk8FC488C {
  u8 unk0;
  u8 unk1;
  struct OamStuff *unk4;
};

extern u8 g80C1D06[];
extern struct Unk8FC488C *g8FC488C[];
extern u16 gOamBuffer[];

// Same as CopyNewGamePlusCursorOamEntries, with the sprite index taken from g80C1D06.
__attribute__((section(".text_8024D40")))
void CopyDifficultyMenuCursorOamEntries(struct GameMenuData *menuData) {
  u8 index;
  struct Unk8FC488C *entry;
  struct Unk8FC488C **table;
  u32 *oam;
  register u32 *base asm("r2");
  u32 *dst;
  u32 i;
  u32 tmp;
  u16 half;

  index = g80C1D06[menuData->cursorState];
  base = (u32 *)(gOamBuffer + 8);
  entry = g8FC488C[index];
  // Forces retail's register copy; a plain assignment is folded away.
  asm("" : "=r"(oam) : "0"(base));
  i = 0;
  table = g8FC488C;
  dst = oam - 4;
  for (; i < entry->unk1; i++) {
    *oam = ((entry->unk4[i].unk2 << 16) | entry->unk4[i].unk0) & 0xFFFFF3FF;
    *oam++ = *oam;
    *oam = entry->unk4[i].unk4 & 0xFFFFF3FF;
    *oam |= 0x800;
    oam++;
  }
  entry = table[index];
  oam = dst;
  for (i = 0; i < entry->unk1; i++) {
    // The two-step narrowing of unk2 is needed for the match.
    tmp = entry->unk4[i].unk2;
    half = tmp;
    *oam = ((half << 16) | entry->unk4[i].unk0) & 0xFFFFF3FF;
    *oam++ |= 0x400;
    *oam = entry->unk4[i].unk4 & 0xFFFFF3FF;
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
