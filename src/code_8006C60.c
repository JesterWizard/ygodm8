#include "global.h"

struct NamingScreenState {
  s8 cursorX;
  s8 cursorY;
  u8 nameIndex;
  u8 inputMode;
  u8 filler4[3];
  u8 scrollAnimTimer;
  u8 scrollAnimFrame;
  u8 filler9[41];
  u16 keyboardMode;
  u8 filler34[310];
  u16 textScrollOffset;
};
struct OamTriple {
  u16 attr0;
  u16 attr1;
  u16 attr2;
};
struct NamingSpriteGroup {
  u8 duration;
  u8 spriteCount;
  u8 filler2[2];
  struct OamTriple *sprites;
};

extern struct NamingScreenState *gUnk_8DF8114;
extern struct NamingSpriteGroup *gUnk_8DF7FD4[];
extern u16 gOamBuffer[];
extern const char *g8DF8030[];
u32 strlen(const char *);

// The inline (t = gUnk_8DF8114) assignment in the first loop2 store is
// load-bearing: it makes the &gUnk_8DF8114 load happen inside that
// store's rhs expansion (after the dest address and table-base loads),
// so the loop2 address pseudo dies there, conflicts with r4-r7, spills
// across strlen from r2, and the S temp lands in r3 with no reload, as
// in retail. A plain t assignment before the stores is scheduled first
// and allocates r5 with no spill.
__attribute__((section(".text_8006C60")))
void DrawNamingScreenScrollIndicators (void)
{
  struct NamingScreenState *s;
  struct NamingScreenState *t;
  u16 ip;
  u16 i;

  ip = 0x15;
  if (gUnk_8DF8114->scrollAnimTimer == gUnk_8DF7FD4[12][gUnk_8DF8114->scrollAnimFrame].duration) {
    gUnk_8DF8114->scrollAnimTimer = 0;
    gUnk_8DF8114->scrollAnimFrame++;
  } else {
    gUnk_8DF8114->scrollAnimTimer++;
  }
  if (gUnk_8DF7FD4[12][gUnk_8DF8114->scrollAnimFrame].duration == 0)
    gUnk_8DF8114->scrollAnimFrame = 0;
  for (i = 0; i < gUnk_8DF7FD4[12][gUnk_8DF8114->scrollAnimFrame].spriteCount; i++, ip++) {
    s = gUnk_8DF8114;
    if (s->textScrollOffset && s->keyboardMode != 5) {
      ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[12][s->scrollAnimFrame].sprites[i].attr0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[12][s->scrollAnimFrame].sprites[i].attr1;
      ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[12][s->scrollAnimFrame].sprites[i].attr2 | 0x400;
    } else {
      ((u16 (*)[4])gOamBuffer)[ip][0] = 0xA0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = 0xF0;
      ((u16 (*)[4])gOamBuffer)[ip][2] = 0xC00;
    }
  }
  for (i = 0; i < gUnk_8DF7FD4[13][gUnk_8DF8114->scrollAnimFrame].spriteCount; i++, ip++) {
    if (gUnk_8DF8114->textScrollOffset + 154 < strlen(g8DF8030[gUnk_8DF8114->keyboardMode]) / 2) {
      ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[13][(t = gUnk_8DF8114)->scrollAnimFrame].sprites[i].attr0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[13][t->scrollAnimFrame].sprites[i].attr1;
      ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[13][t->scrollAnimFrame].sprites[i].attr2 | 0x400;
    } else {
      ((u16 (*)[4])gOamBuffer)[ip][0] = 0xA0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = 0xF0;
      ((u16 (*)[4])gOamBuffer)[ip][2] = 0xC00;
    }
  }
}
