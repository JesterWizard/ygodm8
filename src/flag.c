#include "global.h"
#include "mods.h"

#if MOD_THOUGHT_BUBBLES
extern u8 gThoughtBubbleShown;
extern u16 gThoughtBubbleFlag;
#endif

extern unsigned char gFlags[]; // 50 * 8 flags: gFlags[NUM_FLAGS / 8 (CHAR_BIT?)]
extern u8 gFlagBitMasks[];

void InitFlags (void) {
  u8 i;
  for (i = 0; i < 50; i++)
    gFlags[i] = 0;
#if MOD_THOUGHT_BUBBLES
  gThoughtBubbleShown = 0;
  gThoughtBubbleFlag = 0;
#endif
}

void SetFlag (u32 flag) {
  if (flag >= 400) // >= NUM_FLAGS
    return;
  gFlags[flag >> 3] |= gFlagBitMasks[flag & 7];
#if MOD_THOUGHT_BUBBLES
  gThoughtBubbleFlag = flag;
#endif
}

void ClearFlag (u32 flag) {
  gFlags[flag >> 3] &= ~gFlagBitMasks[flag & 7];
}

u32 CheckFlag (u32 flag) {
  if (gFlags[flag >> 3] & gFlagBitMasks[flag & 7])
    return 1;
  return 0;
}
