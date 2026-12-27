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

__attribute__((section(".text_805A9B4")))
void sub_805A9B4(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  ((void (*)(struct MusicPlayerInfo *, struct MusicPlayerTrack *))*(u32 *)0x02025570)(mplayInfo, track);
}
asm(".align 2, 0");

__attribute__((section(".text_805A9C8")))
void sub_805A9C8(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track)
{
  union {
    u8 byte[4];
    struct WaveData *wav;
  } v;

  v.byte[0] = track->cmdPtr[0];
  v.byte[1] = track->cmdPtr[1];
  v.byte[2] = track->cmdPtr[2];
  v.byte[3] = track->cmdPtr[3];
  track->tone.wav = v.wav;
  track->cmdPtr += 4;
}
asm(".align 2, 0");

__attribute__((section(".text_805AA10")))
void sub_805AA10(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  track->tone.type = *track->cmdPtr;
  track->cmdPtr++;
}
asm(".align 2, 0");

__attribute__((section(".text_805AA24")))
void sub_805AA24(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  track->tone.attack = *track->cmdPtr;
  track->cmdPtr++;
}
asm(".align 2, 0");

__attribute__((section(".text_805AA38")))
void sub_805AA38(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  track->tone.decay = *track->cmdPtr;
  track->cmdPtr++;
}
asm(".align 2, 0");

__attribute__((section(".text_805AA4C")))
void sub_805AA4C(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  track->tone.sustain = *track->cmdPtr;
  track->cmdPtr++;
}
asm(".align 2, 0");

__attribute__((section(".text_805AA60")))
void sub_805AA60(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  track->tone.release = *track->cmdPtr;
  track->cmdPtr++;
}
asm(".align 2, 0");

__attribute__((section(".text_805AA74")))
void sub_805AA74(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  track->pseudoEchoVolume = *track->cmdPtr;
  track->cmdPtr++;
}
asm(".align 2, 0");

__attribute__((section(".text_805AA80")))
void sub_805AA80(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  track->pseudoEchoLength = *track->cmdPtr;
  track->cmdPtr++;
}
asm(".align 2, 0");

__attribute__((section(".text_805AA8C")))
void sub_805AA8C(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  track->tone.length = *track->cmdPtr;
  track->cmdPtr++;
}
asm(".align 2, 0");

__attribute__((section(".text_805AAA0")))
void sub_805AAA0(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track) {
  track->tone.pan_sweep = *track->cmdPtr;
  track->cmdPtr++;
}
asm(".align 2, 0");

__attribute__((section(".text_805AAB4")))
void sub_805AAB4(void) {}
asm(".align 2, 0");
