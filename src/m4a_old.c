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
