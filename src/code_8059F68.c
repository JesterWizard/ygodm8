#include "global.h"

// This MP2K sound-driver helper matches only under old_agbcc -O2
// (see the per-file rule in the Makefile); the rest of the
// code_80584B4 TU is built with agbcc -O1.
__attribute__((section(".text_8059F68")))
void TrkVolPitSet(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track)
{
  u32 vol;
  s32 pan;
  s32 pit;
  s32 prod;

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
    // The double do/while nesting is load-bearing: it weights
    // prod's pseudo so the tune add ties to the tune register.
    do {
      do {
        prod = track->bend * track->bendRange;
      } while (0);
    } while (0);
    pit = (track->tune + prod) << 2;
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

