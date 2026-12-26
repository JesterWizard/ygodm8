#include "global.h"

// This MP2K sound-driver helper matches only under agbcc -O2 (the
// default for a standalone TU); the rest of the code_80584B4 TU is
// built with agbcc -O1.
__attribute__((section(".text_805A5F0")))
void sub_805A5F0(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u16 volume)
{
  int count;
  int mask;
  struct MusicPlayerTrack *track;

  if (mplayInfo->ident != ID_NUMBER)
    return;
  mplayInfo->ident++;
  count = mplayInfo->trackCount;
  track = mplayInfo->tracks;
  mask = 1;
  while (count > 0) {
    if ((trackBits & mask) && (track->flags & MPT_FLG_EXIST)) {
      track->volX = volume >> 2;
      track->flags |= MPT_FLG_VOLCHG;
    }
    count--;
    track++;
    mask <<= 1;
  }
  mplayInfo->ident = ID_NUMBER;
}
