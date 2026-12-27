#include "global.h"

extern struct MusicPlayer g8AFBD0C[];
extern struct Song g8AFBDE4[];
void sub_8059588(struct MusicPlayerInfo *);
void sub_8059D7C(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_8059648")))
void m4aSongNumStart(unsigned short n) {
  struct MusicPlayer *mplayTable = g8AFBD0C;
  struct Song *songTable = g8AFBDE4;
  struct Song *song = &songTable[n];
  struct MusicPlayer *mplay = &mplayTable[song->ms];
  sub_8059D7C(mplay->info, song->header);
}
asm(".align 2, 0");

extern struct MusicPlayer g8AFBD0C[];
extern struct Song g8AFBDE4[];
void sub_8059588(struct MusicPlayerInfo *);
void sub_8059D7C(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_8059674")))
void m4aSongNumStartOrChange(unsigned short n) {
  struct MusicPlayer *mplayTable = g8AFBD0C;
  struct Song *songTable = g8AFBDE4;
  struct Song *song = &songTable[n];
  struct MusicPlayer *mplay = &mplayTable[song->ms];
  if (mplay->info->songHeader != song->header) {
    sub_8059D7C(mplay->info, song->header);
  } else if ((mplay->info->status & 0xFFFF) == 0 || (mplay->info->status & 0x80000000)) {
    sub_8059D7C(mplay->info, song->header);
  }
}
asm(".align 2, 0");

extern struct MusicPlayer g8AFBD0C[];
extern struct Song g8AFBDE4[];
void sub_8059588(struct MusicPlayerInfo *);
void sub_8059D7C(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_80596C0")))
void sub_80596C0(unsigned short n) {
  struct MusicPlayer *mplayTable = g8AFBD0C;
  struct Song *songTable = g8AFBDE4;
  struct Song *song = &songTable[n];
  struct MusicPlayer *mplay = &mplayTable[song->ms];
  if (mplay->info->songHeader != song->header) {
    sub_8059D7C(mplay->info, song->header);
  } else if ((mplay->info->status & 0xFFFF) == 0) {
    sub_8059D7C(mplay->info, song->header);
  } else if (mplay->info->status & 0x80000000) {
    sub_8059588(mplay->info);
  }
}
asm(".align 2, 0");

void sub_805A734(struct MusicPlayerTrack *track);

__attribute__((section(".text_805A754")))
void sub_805A754(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 modDepth)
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
                    sub_805A734(track);
            }
        }

        i--;
        track++;
        bit <<= 1;
    }

    mplayInfo->ident = ID_NUMBER;
}
asm(".align 2, 0");

void sub_805A734(struct MusicPlayerTrack *track);

__attribute__((section(".text_805A7C8")))
void sub_805A7C8(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 lfoSpeed)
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
                    sub_805A734(track);
            }
        }

        i--;
        track++;
        bit <<= 1;
    }

    mplayInfo->ident = ID_NUMBER;
}
asm(".align 2, 0");

void sub_8059588(struct MusicPlayerInfo *);
void sub_8059D7C(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_8059714")))
void m4aSongNumStop(unsigned short n) {
  struct MusicPlayerInfo *info;
  info = g8AFBD0C[g8AFBDE4[n].ms].info;
  if (info->songHeader == g8AFBDE4[n].header)
    m4aMPlayStop(info);
}
asm(".align 2, 0");

void sub_8059588(struct MusicPlayerInfo *);
void sub_8059D7C(struct MusicPlayerInfo *, struct SongHeader *);
__attribute__((section(".text_8059748")))
void sub_8059748(unsigned short n) {
  struct MusicPlayerInfo *info;
  info = g8AFBD0C[g8AFBDE4[n].ms].info;
  if (info->songHeader == g8AFBDE4[n].header)
    sub_8059588(info);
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
