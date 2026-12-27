#include "global.h"

extern u16 gOamBuffer[];
extern u16 gWorldMapLocationUnlocks[];

struct SprData {
  u16 attr0;
  u16 attr1;
  u16 attr2;
};

struct WorldMapLocationSpriteFrame {
  unsigned char duration; // ticks per animation frame
  unsigned char spriteCount;
  u16 filler2;
  struct SprData *sprites;
};

extern struct WorldMapLocationSpriteFrame *gWorldMapLocationSpriteTables[];

extern struct WorldMapState {
  u16 buttons; // effective buttons after repeat filtering
  unsigned char buttonRepeatTimer;
  unsigned char locationAnimTimer[13];
  unsigned char filler16[3];
  unsigned char locationAnimFrame[16];
  unsigned char cursorAnimTimer;
  unsigned char cursorAnimFrame;
} *gWorldMapState;

// The *(gOamBuffer + oamIndex * 4 + k) dereference forms (rather than
// subscripting) are load-bearing: they make loop.c create the
// oamIndex*8 / gOamBuffer giv pseudos that land in r9 (sb), and the
// spilled first-entry pointer at [sp, #8], matching retail.
__attribute__((section(".text_80052E4")))
void DrawWorldMapLocationSprites (unsigned char arg0) {
  unsigned char oamIndex;
  unsigned char i;
  unsigned char j;

  oamIndex = 4;
  for (i = 0; i <= 12; i++) {
    if (gWorldMapState->locationAnimTimer[i] == gWorldMapLocationSpriteTables[i][gWorldMapState->locationAnimFrame[i]].duration) {
      gWorldMapState->locationAnimTimer[i] = 0;
      gWorldMapState->locationAnimFrame[i]++;
      if (gWorldMapState->locationAnimFrame[i] > 6)
        gWorldMapState->locationAnimFrame[i] = 0;
    } else {
      gWorldMapState->locationAnimTimer[i]++;
    }
    if ((gWorldMapLocationUnlocks[arg0] >> i) & 1) {
      for (j = 0; j < gWorldMapLocationSpriteTables[i][gWorldMapState->locationAnimFrame[i]].spriteCount; j++, oamIndex++) {
        *(gOamBuffer + oamIndex * 4) = gWorldMapLocationSpriteTables[i][gWorldMapState->locationAnimFrame[i]].sprites[j].attr0 | 0x400;
        *(gOamBuffer + oamIndex * 4 + 1) = gWorldMapLocationSpriteTables[i][gWorldMapState->locationAnimFrame[i]].sprites[j].attr1;
        *(gOamBuffer + oamIndex * 4 + 2) = gWorldMapLocationSpriteTables[i][gWorldMapState->locationAnimFrame[i]].sprites[j].attr2 | 0x9610;
      }
    } else {
      for (j = 0; j < gWorldMapLocationSpriteTables[i][gWorldMapState->locationAnimFrame[i]].spriteCount; j++, oamIndex++) {
        *(gOamBuffer + oamIndex * 4) = 0xA0;
        *(gOamBuffer + oamIndex * 4 + 1) = 0xF0;
        *(gOamBuffer + oamIndex * 4 + 2) = 0xC00;
      }
    }
  }
}
