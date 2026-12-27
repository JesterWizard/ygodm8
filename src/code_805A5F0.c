#include "global.h"

// Retail keeps ident in r3 across the compare and tempoD in r4
// across the multiply; agbcc allocates those temps to r1 and r0,
// so pin them (cf. MPlayContinue). The remaining allocation (this
// in r2, tempo in r1, ID_NUMBER in r0) then follows naturally.
__attribute__((section(".text_805A5C8")))
void m4aMPlayTempoControl(struct MusicPlayerInfo *mplayInfo, u16 tempo)
{
  register u32 ident asm("r3");
  register u16 tempoD asm("r4");

  ident = mplayInfo->ident;
  if (ident != ID_NUMBER)
    return;
  mplayInfo->tempoU = tempo;
  tempoD = mplayInfo->tempoD;
  mplayInfo->tempoI = (tempo * tempoD) >> 8;
}

// This MP2K sound-driver helper matches only under agbcc -O2 (the
// default for a standalone TU); the rest of the code_80584B4 TU is
// built with agbcc -O1.
__attribute__((section(".text_805A5F0")))
void m4aMPlayVolumeControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u16 volume)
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

__attribute__((section(".text_805A658")))
void m4aMPlayPitchControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s16 pitch)
{
    s32 i;
    u32 bit;
    struct MusicPlayerTrack *track;

    if (mplayInfo->ident != ID_NUMBER)
        return;

    mplayInfo->ident++;

    i = mplayInfo->trackCount;
    track = mplayInfo->tracks;
    bit = 1;

    while (i > 0)
    {
        if (trackBits & bit)
        {
            if (track->flags & MPT_FLG_EXIST)
            {
                track->keyShiftX = pitch >> 8;
                track->pitX = pitch;
                track->flags |= MPT_FLG_PITCHG;
            }
        }

        i--;
        track++;
        bit <<= 1;
    }

    mplayInfo->ident = ID_NUMBER;
}
asm(".align 2, 0");

__attribute__((section(".text_805A6CC")))
void m4aMPlayPanpotControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 pan)
{
    s32 i;
    u32 bit;
    struct MusicPlayerTrack *track;

    if (mplayInfo->ident != ID_NUMBER)
        return;

    mplayInfo->ident++;

    i = mplayInfo->trackCount;
    track = mplayInfo->tracks;
    bit = 1;

    while (i > 0)
    {
        if (trackBits & bit)
        {
            if (track->flags & MPT_FLG_EXIST)
            {
                track->panX = pan;
                track->flags |= MPT_FLG_VOLCHG;
            }
        }

        i--;
        track++;
        bit <<= 1;
    }

    mplayInfo->ident = ID_NUMBER;
}
asm(".align 2, 0");
