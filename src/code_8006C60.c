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

extern struct NamingScreenState *gNamingScreenState;
extern struct NamingSpriteGroup *gSpriteFrameTableA[];
extern u16 gOamBuffer[];
extern const char *gNamingScreenTexts[];
u32 strlen(const char *);

// The inline (t = gNamingScreenState) assignment in the first loop2 store is
// load-bearing: it makes the &gNamingScreenState load happen inside that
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
  if (gNamingScreenState->scrollAnimTimer == gSpriteFrameTableA[12][gNamingScreenState->scrollAnimFrame].duration) {
    gNamingScreenState->scrollAnimTimer = 0;
    gNamingScreenState->scrollAnimFrame++;
  } else {
    gNamingScreenState->scrollAnimTimer++;
  }
  if (gSpriteFrameTableA[12][gNamingScreenState->scrollAnimFrame].duration == 0)
    gNamingScreenState->scrollAnimFrame = 0;
  for (i = 0; i < gSpriteFrameTableA[12][gNamingScreenState->scrollAnimFrame].spriteCount; i++, ip++) {
    s = gNamingScreenState;
    if (s->textScrollOffset && s->keyboardMode != 5) {
      ((u16 (*)[4])gOamBuffer)[ip][0] = gSpriteFrameTableA[12][s->scrollAnimFrame].sprites[i].attr0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = gSpriteFrameTableA[12][s->scrollAnimFrame].sprites[i].attr1;
      ((u16 (*)[4])gOamBuffer)[ip][2] = gSpriteFrameTableA[12][s->scrollAnimFrame].sprites[i].attr2 | 0x400;
    } else {
      ((u16 (*)[4])gOamBuffer)[ip][0] = 0xA0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = 0xF0;
      ((u16 (*)[4])gOamBuffer)[ip][2] = 0xC00;
    }
  }
  for (i = 0; i < gSpriteFrameTableA[13][gNamingScreenState->scrollAnimFrame].spriteCount; i++, ip++) {
    if (gNamingScreenState->textScrollOffset + 154 < strlen(gNamingScreenTexts[gNamingScreenState->keyboardMode]) / 2) {
      ((u16 (*)[4])gOamBuffer)[ip][0] = gSpriteFrameTableA[13][(t = gNamingScreenState)->scrollAnimFrame].sprites[i].attr0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = gSpriteFrameTableA[13][t->scrollAnimFrame].sprites[i].attr1;
      ((u16 (*)[4])gOamBuffer)[ip][2] = gSpriteFrameTableA[13][t->scrollAnimFrame].sprites[i].attr2 | 0x400;
    } else {
      ((u16 (*)[4])gOamBuffer)[ip][0] = 0xA0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = 0xF0;
      ((u16 (*)[4])gOamBuffer)[ip][2] = 0xC00;
    }
  }
}
