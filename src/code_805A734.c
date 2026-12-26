#include "global.h"

// This MP2K sound-driver helper matches only under old_agbcc -O2
// (see the per-file rule in the Makefile); the rest of the
// code_80584B4 TU is built with agbcc -O1.
__attribute__((section(".text_805A734")))
void sub_805A734(struct MusicPlayerTrack *track)
{
  track->lfoSpeedC = 0;
  track->modM = 0;
  if (track->modT == 0)
    track->flags |= 0xC;
  else
    track->flags |= 3;
}
