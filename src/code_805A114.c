#include "global.h"

// This MP2K sound-driver helper matches only under old_agbcc -O2
// (see the per-file rule in the Makefile); the rest of the
// code_80584B4 TU is built with agbcc -O1.
__attribute__((section(".text_805A114")))
void sub_805A114(u8 *track)
{
  if (track[2] >= track[3]) {
    if ((track[2] >> 1) < track[3])
      goto center;
    track[0x1B] = 0x0F;
  } else {
    if ((track[3] >> 1) < track[2])
      goto center;
    track[0x1B] = 0xF0;
  }
  goto noncenter;

center:
  track[0x1B] = 0xFF;
  track[0x0A] = ((u32)(track[2] + track[3])) >> 4;
  goto done;

noncenter:
  track[0x0A] = ((u32)(track[2] + track[3])) >> 4;
  if (track[0x0A] > 0xF)
    track[0x0A] = 0xF;

done:
  track[0x19] = ((track[0x0A] * track[6]) + 0xF) >> 4;
  track[0x1B] &= track[0x1C];
}
