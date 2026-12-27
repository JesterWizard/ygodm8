#include "global.h"

extern u16 gOamBuffer[];

struct OamData_4D7C {
  u16 attr0;
  u16 attr1;
  u16 attr2;
};
struct Holder_8FA389C {
  u32 duration;
  struct OamData_4D7C *sprites;
};
extern struct Holder_8FA389C *gCutsceneSpriteHolder;

// The d2/d1 assignments inside the loop and the (w = ...) inline
// assignment in the first store are load-bearing: they give loop.c
// the movable set (d2 add, 0x400, d1 add) in this order, with the
// loop big enough that only d2 moves on the first scan and the
// 0xC00 constant stays in the loop on the second, as in retail.
__attribute__((section(".text_8004D7C")))
void CopyCutsceneOamEntries15 (void)
{
  u8 i;
  u16 *d0;
  u16 *d1;
  u16 *d2;
  struct OamData_4D7C *src;
  u32 v;
  u32 w;
  u16 *p;

  i = 0;
  d0 = gOamBuffer;
  src = gCutsceneSpriteHolder->sprites;
  for (; i <= 14; i++) {
    d2 = d0 + 2;
    d0[i * 4] = (w = src[i].attr0 | 0x400);
    d1 = d0 + 1;
    d1[i * 4] = src[i].attr1;
    p = d2 + i * 4;
    v = src[i].attr2;
    *p = v | 0xC00;
  }
}
