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
