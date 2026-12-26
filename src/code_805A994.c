#include "global.h"

// MP2K ply_xcmd dispatcher: reads the extended-command byte at the
// track's cmd pointer, advances the pointer, and calls the handler
// from gXcmdTable (0x08AEA904) for that byte. The real array symbol
// (rather than a cast pointer) is load-bearing: it makes the table
// base pool load come before the index shift, as in retail.
__attribute__((section(".text_805A994")))
void sub_805A994(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track)
{
  u8 cmd = *track->cmdPtr++;
  gXcmdTable[cmd](mplayInfo, track);
}
