#include "global.h"

extern u16 gOamBuffer[];

struct OamData_4DE0 {
  u16 attr0;
  u16 attr1;
  u16 attr2;
  u16 padding;
};
struct Holder_8FA3770 {
  u32 duration;
  struct OamData_4DE0 *sprites;
};
extern struct Holder_8FA3770 *gCutsceneOamFramesB;

// Copies 39 OAM entries from the ROM table (semi-transparent, priority 3).
__attribute__((section(".text_8004DE0")))
void CopyCutsceneOamEntries39 (void) {
  u8 i;
  u16 *d0;
  u16 *d1;
  u16 *d2;
  struct OamData_4DE0 *src;
  u32 w;

  i = 0;
  d0 = gOamBuffer;
  src = gCutsceneOamFramesB->sprites;
  for (; i <= 38; i++) {
    d2 = d0 + 2;
    d0[i * 4] = src[i].attr0 | 0x400;
    d1 = d0 + 1;
    d1[i * 4] = src[i].attr1;
    d2[i * 4] = (src[i].attr2 & 0x3FF) | (w = 0xC00);
  }
}
