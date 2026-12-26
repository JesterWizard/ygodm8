#include "global.h"

// This MP2K sound-driver helper matches only under old_agbcc -O2
// (see the per-file rule in the Makefile); the rest of the
// code_80584B4 TU is built with agbcc -O1. Best effort so far:
// 88/90 insns; the tune add still ties its destination to the
// product register instead of the tune register.
__attribute__((section(".text_8059F68")))
void sub_8059F68(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track)
{
  u32 vol;
  s32 pan;
  s32 pit;

  if (track->flags & MPT_FLG_VOLSET) {
    vol = ((u32)(track->vol * track->volX)) >> 5;
    if (track->modT == 1)
      vol = (vol * (track->modM + 0x80)) >> 7;
    pan = (track->pan << 1) + track->panX;
    if (track->modT == 2)
      pan += track->modM;
    if (pan < -128)
      pan = -128;
    else if (pan > 127)
      pan = 127;
    track->volMR = (vol * (pan + 0x80)) >> 8;
    track->volML = (vol * (127 - pan)) >> 8;
  }
  if (track->flags & MPT_FLG_PITSET) {
    pit = ((track->bend * track->bendRange) + track->tune) << 2;
    pit += track->keyShift << 8;
    pit += track->keyShiftX << 8;
    pit += track->pitX;
    if (track->modT == 0)
      pit += track->modM << 4;
    track->keyM = pit >> 8;
    track->pitM = pit;
  }
  track->flags &= 0xFA;
}
