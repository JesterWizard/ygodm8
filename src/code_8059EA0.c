#include "global.h"

// This MP2K sound-driver helper (FadeOutBody) matches only under
// old_agbcc -O2 (see the per-file rule in the Makefile); the rest
// of the code_80584B4 TU is built with agbcc -O1.
void sub_805921C (struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);

__attribute__((section(".text_8059EA0")))
void sub_8059EA0 (struct MusicPlayerInfo *mplayInfo)
{
  s32 i;
  struct MusicPlayerTrack *track;
  u16 fadeOV;
  u16 fadeOI;

  fadeOI = mplayInfo->fadeOI;
  if (fadeOI == 0)
    return;
  if (--mplayInfo->fadeOC != 0)
    return;
  mplayInfo->fadeOC = fadeOI;
  if (mplayInfo->fadeOV & FADE_IN) {
    if ((u16)(mplayInfo->fadeOV += (4 << FADE_VOL_SHIFT)) >= (64 << FADE_VOL_SHIFT)) {
      mplayInfo->fadeOV = (64 << FADE_VOL_SHIFT);
      mplayInfo->fadeOI = 0;
    }
  } else {
    if ((s16)(mplayInfo->fadeOV -= (4 << FADE_VOL_SHIFT)) <= 0) {
      i = mplayInfo->trackCount;
      track = mplayInfo->tracks;
      while (i > 0) {
        u32 val;

        sub_805921C(mplayInfo, track);
        val = TEMPORARY_FADE;
        fadeOV = mplayInfo->fadeOV;
        val &= fadeOV;
        if (!val)
          track->flags = 0;
        i--;
        track++;
      }
      if (mplayInfo->fadeOV & TEMPORARY_FADE)
        mplayInfo->status |= MUSICPLAYER_STATUS_PAUSE;
      else
        mplayInfo->status = MUSICPLAYER_STATUS_PAUSE;
      mplayInfo->fadeOI = 0;
      return;
    }
  }
  i = mplayInfo->trackCount;
  track = mplayInfo->tracks;
  while (i > 0) {
    if (track->flags & MPT_FLG_EXIST) {
      fadeOV = mplayInfo->fadeOV;
      track->volX = (fadeOV >> FADE_VOL_SHIFT);
      track->flags |= MPT_FLG_VOLCHG;
    }
    i--;
    track++;
  }
}
