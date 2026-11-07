#include "global.h"
#include "configs/runtime.h"
#include "thought_bubble.h"
#include "shiny_zones.h"

extern unsigned char gFlags[];
extern u8 g8E0FD44[];

extern u16 gLatestThoughtBubbleEventFlag;

u16 GetLatestThoughtBubbleEventFlag(void) {
  return gLatestThoughtBubbleEventFlag;
}

LYN_REPLACE_CHECK(InitFlags);
void InitFlags__Replacement(void) {
  u8 i;

  for (i = 0; i < 50; i++)
    gFlags[i] = 0;

  gLatestThoughtBubbleEventFlag = THOUGHT_BUBBLE_EVENT_FLAG_NONE;
  gShowThoughtBubbles = 0;
  ShinyZones_ResetFlags();
}

LYN_REPLACE_CHECK(SetFlag);
void SetFlag__Replacement(u32 flag) {
  if (flag >= 400)
    return;

  gFlags[flag >> 3] |= g8E0FD44[flag & 7];
  gLatestThoughtBubbleEventFlag = (u16)flag;
}
