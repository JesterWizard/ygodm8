#include "global.h"

__attribute__((section(".text_80595A4")))
void MPlayFadeOut(struct MusicPlayerInfo *mplayInfo, u16 speed)
{
    if (mplayInfo->ident == ID_NUMBER)
    {
        mplayInfo->ident++;
        mplayInfo->fadeOC = speed;
        mplayInfo->fadeOI = speed;
        mplayInfo->fadeOV = (64 << FADE_VOL_SHIFT);
        mplayInfo->ident = ID_NUMBER;
    }
}
asm(".align 2, 0");

__attribute__((section(".text_805963C")))
void m4aSoundMain(void) {
  SoundMain();
}
asm(".align 2, 0");

void sub_8059588(struct MusicPlayerInfo *);
__attribute__((section(".text_80597A8")))
void sub_80597A8(struct MusicPlayerInfo *p) {
  sub_8059588(p);
}
asm(".align 2, 0");

extern struct MusicPlayer g8AFBD0C[];
extern struct Song g8AFBDE4[];
void sub_8059588(struct MusicPlayerInfo *);
void sub_8059D7C(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_80597B4")))
void sub_80597B4(void) {
  struct MusicPlayer *mplay;
  u16 numPlayers;
  u32 i;
  numPlayers = (u16)UNK12;
  if (numPlayers != 0) {
    mplay = g8AFBD0C;
    i = numPlayers;
    do {
      sub_8059588(mplay->info);
      mplay++;
    } while (--i != 0);
  }
}
asm(".align 2, 0");

__attribute__((section(".text_80597E0")))
void m4aMPlayFadeOut(struct MusicPlayerInfo *mplayInfo, u16 speed)
{
    MPlayFadeOut(mplayInfo, speed);
}
asm(".align 2, 0");

__attribute__((section(".text_80597F0")))
void sub_80597F0(struct MusicPlayerInfo *mplayInfo, u16 speed)
{
    if (mplayInfo->ident == ID_NUMBER)
    {
        mplayInfo->ident++;
        mplayInfo->fadeOC = speed;
        mplayInfo->fadeOI = speed;
        mplayInfo->fadeOV = (64 << FADE_VOL_SHIFT) | TEMPORARY_FADE;
        mplayInfo->ident = ID_NUMBER;
    }
}
asm(".align 2, 0");

__attribute__((section(".text_8059810")))
void sub_8059810(struct MusicPlayerInfo *mplayInfo, u16 speed)
{
    if (mplayInfo->ident == ID_NUMBER)
    {
        mplayInfo->ident++;
        mplayInfo->fadeOC = speed;
        mplayInfo->fadeOI = speed;
        mplayInfo->fadeOV = (0 << FADE_VOL_SHIFT) | FADE_IN;
        mplayInfo->status &= ~MUSICPLAYER_STATUS_PAUSE;
        mplayInfo->ident = ID_NUMBER;
    }
}
asm(".align 2, 0");

void sub_805921C(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
__attribute__((section(".text_8059E60")))
void m4aMPlayStop(struct MusicPlayerInfo *mplayInfo)
{
    s32 i;
    struct MusicPlayerTrack *track;

    if (mplayInfo->ident != ID_NUMBER)
        return;

    mplayInfo->ident++;
    mplayInfo->status |= MUSICPLAYER_STATUS_PAUSE;

    i = mplayInfo->trackCount;
    track = mplayInfo->tracks;

    while (i > 0)
    {
        sub_805921C(mplayInfo, track);
        i--;
        track++;
    }

    mplayInfo->ident = ID_NUMBER;
}
asm(".align 2, 0");

void sub_80599B0 (struct MusicPlayerInfo *info);
__attribute__((section(".text_8059838")))
void sub_8059838(struct MusicPlayerInfo *mplayInfo)
{
    s32 trackCount = mplayInfo->trackCount;
    struct MusicPlayerTrack *track = mplayInfo->tracks;

    while (trackCount > 0)
    {
        if (track->flags & MPT_FLG_EXIST)
        {
            if (track->flags & MPT_FLG_START)
            {
                sub_80599B0((void *)track);
                track->flags = MPT_FLG_EXIST;
                track->bendRange = 2;
                track->volX = 64;
                track->lfoSpeed = 22;
                track->tone.type = 1;
            }
        }

        trackCount--;
        track++;
    }
}
asm(".align 2, 0");
