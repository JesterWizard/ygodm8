#include "global.h"

// This MP2K sound-driver helper (MPlayStart) matches only under
// old_agbcc -O2 (see the per-file rule in the Makefile); the rest
// of the code_80584B4 TU is built with agbcc -O1.
void TrackStop(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);

__attribute__((section(".text_8059D7C")))
void MPlayStart(struct MusicPlayerInfo *mplayInfo, struct SongHeader *songHeader)
{
  s32 i;
  struct MusicPlayerTrack *track;
  u8 priority;
  u8 unkFlag;

  if (mplayInfo->ident != ID_NUMBER)
    return;
  unkFlag = mplayInfo->unk_B;
  priority = songHeader->priority;
  if (unkFlag != 0) {
    if (mplayInfo->songHeader == NULL || (mplayInfo->tracks[0].flags & MPT_FLG_START) == 0) {
      if ((u16)mplayInfo->status == 0)
        goto start;
      if ((s32)mplayInfo->status < 0)
        goto start;
    }
    // Retail reloads the priority here instead of reusing the
    // value loaded above; the volatile read blocks that CSE.
    priority = *(volatile u8 *)&songHeader->priority;
    if (mplayInfo->priority > priority)
      return;
  }
start:
  mplayInfo->ident++;
  mplayInfo->status = 0;
  mplayInfo->songHeader = songHeader;
  mplayInfo->tone = songHeader->tone;
  mplayInfo->priority = priority;
  mplayInfo->clock = 0;
  mplayInfo->tempoD = 0x96;
  mplayInfo->tempoI = 0x96;
  mplayInfo->tempoU = 0x96 + 0x6A;
  mplayInfo->tempoC = 0;
  mplayInfo->fadeOI = 0;
  i = 0;
  track = mplayInfo->tracks;
  while (i < songHeader->trackCount && i < mplayInfo->trackCount) {
    TrackStop(mplayInfo, track);
    track->flags = MPT_FLG_START | MPT_FLG_EXIST;
    track->chan = 0;
    track->cmdPtr = songHeader->part[i];
    i++;
    track++;
  }
  while (i < mplayInfo->trackCount) {
    TrackStop(mplayInfo, track);
    track->flags = 0;
    i++;
    track++;
  }
  if (songHeader->reverb & SOUND_MODE_REVERB_SET)
    m4aSoundMode(songHeader->reverb);
  mplayInfo->ident = ID_NUMBER;
}
