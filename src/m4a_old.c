#include "global.h"

extern struct MusicPlayer gMusicPlayerInfoTable[];
extern struct Song gSongInfoTable[];
void MPlayContinue(struct MusicPlayerInfo *);
void MPlayStart(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_8059648")))
void m4aSongNumStart(unsigned short n) {
  struct MusicPlayer *mplayTable = gMusicPlayerInfoTable;
  struct Song *songTable = gSongInfoTable;
  struct Song *song = &songTable[n];
  struct MusicPlayer *mplay = &mplayTable[song->ms];
  MPlayStart(mplay->info, song->header);
}
asm(".align 2, 0");

extern struct MusicPlayer gMusicPlayerInfoTable[];
extern struct Song gSongInfoTable[];
void MPlayContinue(struct MusicPlayerInfo *);
void MPlayStart(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_8059674")))
void m4aSongNumStartOrChange(unsigned short n) {
  struct MusicPlayer *mplayTable = gMusicPlayerInfoTable;
  struct Song *songTable = gSongInfoTable;
  struct Song *song = &songTable[n];
  struct MusicPlayer *mplay = &mplayTable[song->ms];
  if (mplay->info->songHeader != song->header) {
    MPlayStart(mplay->info, song->header);
  } else if ((mplay->info->status & 0xFFFF) == 0 || (mplay->info->status & 0x80000000)) {
    MPlayStart(mplay->info, song->header);
  }
}
asm(".align 2, 0");

extern struct MusicPlayer gMusicPlayerInfoTable[];
extern struct Song gSongInfoTable[];
void MPlayContinue(struct MusicPlayerInfo *);
void MPlayStart(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_80596C0")))
void m4aSongNumStartOrContinue(unsigned short n) {
  struct MusicPlayer *mplayTable = gMusicPlayerInfoTable;
  struct Song *songTable = gSongInfoTable;
  struct Song *song = &songTable[n];
  struct MusicPlayer *mplay = &mplayTable[song->ms];
  if (mplay->info->songHeader != song->header) {
    MPlayStart(mplay->info, song->header);
  } else if ((mplay->info->status & 0xFFFF) == 0) {
    MPlayStart(mplay->info, song->header);
  } else if (mplay->info->status & 0x80000000) {
    MPlayContinue(mplay->info);
  }
}
asm(".align 2, 0");

void ClearModM(struct MusicPlayerTrack *track);

__attribute__((section(".text_805A754")))
void m4aMPlayModDepthSet(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 modDepth)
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
                track->mod = modDepth;

                if (!track->mod)
                    ClearModM(track);
            }
        }

        i--;
        track++;
        bit <<= 1;
    }

    mplayInfo->ident = ID_NUMBER;
}
asm(".align 2, 0");

void ClearModM(struct MusicPlayerTrack *track);

__attribute__((section(".text_805A7C8")))
void m4aMPlayLFOSpeedSet(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 lfoSpeed)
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
                track->lfoSpeed = lfoSpeed;

                if (!track->lfoSpeed)
                    ClearModM(track);
            }
        }

        i--;
        track++;
        bit <<= 1;
    }

    mplayInfo->ident = ID_NUMBER;
}
asm(".align 2, 0");

void MPlayContinue(struct MusicPlayerInfo *);
void MPlayStart(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_8059714")))
void m4aSongNumStop(unsigned short n) {
  struct MusicPlayerInfo *info;
  info = gMusicPlayerInfoTable[gSongInfoTable[n].ms].info;
  if (info->songHeader == gSongInfoTable[n].header)
    m4aMPlayStop(info);
}
asm(".align 2, 0");

void MPlayContinue(struct MusicPlayerInfo *);
void MPlayStart(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_8059748")))
void m4aSongNumContinue(unsigned short n) {
  struct MusicPlayerInfo *info;
  info = gMusicPlayerInfoTable[gSongInfoTable[n].ms].info;
  if (info->songHeader == gSongInfoTable[n].header)
    MPlayContinue(info);
}
asm(".align 2, 0");

__attribute__((section(".text_805A83C")))
void ply_memacc (struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  u32 op;
  u8 *addr;
  u8 data;
  op = *track->cmdPtr;
  track->cmdPtr++;
  addr = mplayInfo->memAccArea + *track->cmdPtr;
  track->cmdPtr++;
  data = *track->cmdPtr;
  track->cmdPtr++;
  switch (op) {
  case 0:
    *addr = data;
    return;
  case 1:
    *addr += data;
    return;
  case 2:
    *addr -= data;
    return;
  case 3:
    *addr = mplayInfo->memAccArea[data];
    return;
  case 4:
    *addr += mplayInfo->memAccArea[data];
    return;
  case 5:
    *addr -= mplayInfo->memAccArea[data];
    return;
  case 6:
    if (*addr == data) goto cond_true; else goto cond_false;
  case 7:
    if (*addr != data) goto cond_true; else goto cond_false;
  case 8:
    if (*addr > data) goto cond_true; else goto cond_false;
  case 9:
    if (*addr >= data) goto cond_true; else goto cond_false;
  case 10:
    if (*addr <= data) goto cond_true; else goto cond_false;
  case 11:
    if (*addr < data) goto cond_true; else goto cond_false;
  case 12:
    if (*addr == mplayInfo->memAccArea[data]) goto cond_true; else goto cond_false;
  case 13:
    if (*addr != mplayInfo->memAccArea[data]) goto cond_true; else goto cond_false;
  case 14:
    if (*addr > mplayInfo->memAccArea[data]) goto cond_true; else goto cond_false;
  case 15:
    if (*addr >= mplayInfo->memAccArea[data]) goto cond_true; else goto cond_false;
  case 16:
    if (*addr <= mplayInfo->memAccArea[data]) goto cond_true; else goto cond_false;
  case 17:
    if (*addr < mplayInfo->memAccArea[data]) goto cond_true; else goto cond_false;
  default:
    return;
  }
cond_true:
  ((MPlayFunc *)0x02025570)[1](mplayInfo, track);
  return;
cond_false:
  track->cmdPtr += 4;
}
asm(".align 2, 0");
