#include "global.h"
#include "mods.h"
#include "m4a_hq_mixer.h"

extern struct MusicPlayer gMusicPlayerInfoTable[];

void CopyBytesRamResident (u8 *src, u8 *dst, int size);
void CopyBytesRomResident (u8 *src, u8 *dst, int len);
u8 *CompareBytesRamResident (u8 *, u8 *, u32);
void InstallRamResidentByteHelpers (void);

u8 *CompareBytesRamResident (u8 *src, u8 *dst, u32 len)
{
  *(u16 *)0x04000204 = (*(u16 *)0x04000204 & 0xFFFC) | 3;
  while (len-- != 0) {
    if (*dst++ != *src++) return dst - 1;
  }
  return NULL;
}

// Copies the two small RAM-resident sound helpers (CopyBytesRamResident and
// CompareBytesRamResident) into EWRAM and installs their Thumb pointers at
// 0x020245AC / 0x020245B0, then sets WAITCNT SRAM/ROM access bits.
// Function addresses carry the Thumb bit, so ^ 1 gives the even
// address to copy from. This TU is built at -O1 (see Makefile).
void InstallRamResidentByteHelpers (void) {
  u16 *src;
  u16 *dst;
  u16 i;

  src = (u16 *)CopyBytesRamResident;
  src = (u16 *)((u32)src ^ 1);
  dst = (u16 *)0x0201F0D0;
  i = ((u32)CopyBytesRomResident - (u32)CopyBytesRamResident) >> 1;
  while (i) {
    *dst++ = *src++;
    i--;
  }
  *(u32 *)0x020245AC = 0x0201F0D1;

  src = (u16 *)CompareBytesRamResident;
  src = (u16 *)((u32)src ^ 1);
  dst = (u16 *)0x0201F030;
  i = ((u32)InstallRamResidentByteHelpers - (u32)CompareBytesRamResident) >> 1;
  while (i) {
    *dst++ = *src++;
    i--;
  }
  *(u32 *)0x020245B0 = 0x0201F031;

  *(u16 *)0x04000204 = (*(u16 *)0x04000204 & 0xFFFC) | 3;
}

// Copies src to dst, then verifies via the RAM-resident compare helper
// installed at 0x020245B0, retrying up to three times on mismatch.
u8 *WriteBytesToSramVerified (u8 *src, u8 *dst, int len)
{
  u8 i;
  u8 *ret;

  for (i = 0; i < 3; i++) {
    CopyBytesRomResident(src, dst, len);
    ret = ((u8 *(*)(u8 *, u8 *, int))*(u32 *)0x020245B0)(src, dst, len);
    if (ret == NULL) break;
  }
  return ret;
}

__attribute__((section(".text_80587A0")))
void CopyBytesRomResident (u8 *src, u8 *dst, int len)
{
  *(u16 *)0x04000204 = (*(u16 *)0x04000204 & 0xFFFC) | 3;
  while (len--)
    *dst++ = *src++;
}

__attribute__((section(".text_8058760")))
void CopyBytesRamResident (u8 *src, u8 *dst, int size) {
  REG_WAITCNT = (REG_WAITCNT & 0xFFFC) | 3;
  while (size-- != 0) {
    *dst++ = *src++;
  }
}

__attribute__((section(".text_8059CC8")))
void m4aSoundVSyncOn (void)
{
  struct SoundInfo *soundInfo = SOUND_INFO_PTR;
  u32 ident = soundInfo->ident;

  if (ident != ID_NUMBER) {
    REG_DMA1CNT_H = 0xB600;
    REG_DMA2CNT_H = 0xB600;
    soundInfo->pcmDmaCounter = 0;
    soundInfo->ident = ident - 10;
  }
}

__attribute__((section(".text_8058E20")))
void ply_pend (struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track)
{
  register u32 level asm("r2");
  register u8 **stack asm("r3");
  register u8 *ptr asm("r2");

  level = track->patternLevel;
  if (level != 0) {
    level--;
    track->patternLevel = level;
    stack = (u8 **)((u8 *)track + (level << 2));
    ptr = *(stack + 17);
    track->cmdPtr = ptr;
  }
}

// Unlinks chan from its track's channel list and clears chan->track.
// Retail keeps chan itself in r0 (next in r1, prev in r2, track in r3);
// pinning the chan alias to r0 makes the natural allocation follow suit.
__attribute__((section(".text_8058D54")))
void RealClearChain (struct SoundChannel *chan)
{
  register struct SoundChannel *c asm("r0") = chan;
  struct MusicPlayerTrack *track;
  struct SoundChannel *next;
  struct SoundChannel *prev;

  track = c->track;
  if (track != NULL) {
    next = (struct SoundChannel *)c->nextChannelPointer;
    prev = (struct SoundChannel *)c->prevChannelPointer;
    if (prev != NULL)
      prev->nextChannelPointer = next;
    else
      track->chan = next;
    if (next != NULL)
      next->prevChannelPointer = prev;
    c->track = NULL;
  }
}

__attribute__((section(".text_80594D0")))
void ClearPlyTrackModulation (struct MusicPlayerInfo *info, struct MusicPlayerTrack *track)
{
  register u32 v asm("r2");
  register u32 f asm("r3");

  v = 0;
  track->modM = v;
  track->lfoSpeedC = v;
  v = track->modT;
  if (v == 0)
    v = MPT_FLG_PITCHG;
  else
    v = MPT_FLG_VOLCHG;
  f = track->flags;
  track->flags = f | v;
}

void SoundInit (struct SoundInfo *soundInfo);
void MPlayExtender (struct CgbChannel *cgbChans);
void MPlayOpen (struct MusicPlayerInfo *info, struct MusicPlayerTrack *tracks, u8 trackCount);
void ply_lfos (struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_mod (struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_endtie (struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void TrackStop (struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void CgbSound (void);
void SampleFreqSet (u32);
void FadeOutBody (struct MusicPlayerInfo *mplayInfo);
void TrkVolPitSet (struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void ply_xcmd (struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void CgbOscOff (u8 index);
s32 MidiKeyToCgbFreq (u8 mode, u8 note, u8 frac);
extern u8 gSoundMainIwramCopy[];

__attribute__((section(".text_80595C4")))
void m4aSoundInit (void)
{
  struct MusicPlayer *mplay;
  struct MusicPlayerInfo *info;
  u16 numPlayers;
  u32 i;
  u32 src;
  s32 mask;

  src = (u32)SoundMainRAM;
  mask = -2;
  CpuSet((const void *)(src & mask), (void *)gSoundMainIwramCopy, 0x04000100);
#if MOD_HQ_MIXER
  /* Copy via DMA3 registers instead of the CpuSet SWI: No$GBA's HLE BIOS
     hangs on this copy (white screen at boot), everything else is fine
     with a direct DMA transfer. */
  REG_DMA3SAD = (u32)M4aHqMixerIwramStart;
  REG_DMA3DAD = (u32)MixerBuffer;
  REG_DMA3CNT_L = ((MixerSize + 3) / 4) | DMA_32BIT;
  REG_DMA3CNT_H = DMA_ENABLE;
#endif
  SoundInit((void *)0x020245C0);
  MPlayExtender((void *)0x02025600);
  m4aSoundMode(0x0097FC00);
  numPlayers = (u16)UNK12;
  if (numPlayers != 0) {
    mplay = (struct MusicPlayer *)gMusicPlayerInfoTable;
    i = numPlayers;
    do {
      info = mplay->info;
      MPlayOpen(info, mplay->track, mplay->numTracks);
      info->unk_B = mplay->unk_A;
      info->memAccArea = (u8 *)0x02025AC0;
      mplay++;
    } while (--i != 0);
  }
}

__attribute__((section(".text_805977C")))
void StopAllMusicPlayerInfos (void)
{
  struct MusicPlayer *mplay;
  u16 numPlayers;
  u32 i;

  numPlayers = (u16)UNK12;
  if (numPlayers != 0) {
    mplay = (struct MusicPlayer *)gMusicPlayerInfoTable;
    i = numPlayers;
    do {
      m4aMPlayStop(mplay->info);
      mplay++;
    } while (--i != 0);
  }
}

__attribute__((section(".text_8059880")))
void MPlayExtender (struct CgbChannel *cgbChans)
{
  struct SoundInfo *soundInfo;
  u32 ident;
  MPlayFunc *jumpTable;

  REG_SOUNDCNT_X = 0x8F;
  REG_SOUNDCNT_L = 0;
  REG_NR12 = 8;
  REG_NR22 = 8;
  REG_NR42 = 8;
  REG_NR14 = 0x80;
  REG_NR24 = 0x80;
  REG_NR44 = 0x80;
  REG_NR30 = 0;
  REG_NR50 = 0x77;

  soundInfo = SOUND_INFO_PTR;
  ident = soundInfo->ident;
  if (ident == ID_NUMBER) {
    soundInfo->ident = ident + 1;
    jumpTable = (MPlayFunc *)0x02025570;
    jumpTable[8] = (MPlayFunc)ply_memacc;
    jumpTable[17] = (MPlayFunc)ply_lfos;
    jumpTable[19] = (MPlayFunc)ply_mod;
    jumpTable[28] = (MPlayFunc)ply_xcmd;
    jumpTable[29] = (MPlayFunc)ply_endtie;
    jumpTable[30] = (MPlayFunc)SampleFreqSet;
    jumpTable[31] = (MPlayFunc)TrackStop;
    jumpTable[32] = (MPlayFunc)FadeOutBody;
    jumpTable[33] = (MPlayFunc)TrkVolPitSet;
    soundInfo->cgbChans = cgbChans;
    soundInfo->CgbSound = (CgbSoundFunc)CgbSound;
    soundInfo->CgbOscOff = (CgbOscOffFunc)CgbOscOff;
    soundInfo->MidiKeyToCgbFreq = (MidiKeyToCgbFreqFunc)MidiKeyToCgbFreq;
    soundInfo->maxLines = MAX_LINES;
    CpuFill32(0, cgbChans, sizeof(struct CgbChannel) * 4);
    cgbChans[0].type = 1;
    cgbChans[0].panMask = 0x11;
    cgbChans[1].type = 2;
    cgbChans[1].panMask = 0x22;
    cgbChans[2].type = 3;
    cgbChans[2].panMask = 0x44;
    cgbChans[3].type = 4;
    cgbChans[3].panMask = 0x88;
    soundInfo->ident = ident;
  }
}

__attribute__((section(".text_805999C")))
void ClearChain (struct MusicPlayerTrack *track)
{
  ((void (*)(struct MusicPlayerTrack *))*(u32 *)0x020255F8)(track);
}

void Clear64byte (struct MusicPlayerInfo *info);

__attribute__((section(".text_8059D04")))
void MPlayOpen (struct MusicPlayerInfo *info, struct MusicPlayerTrack *tracks, u8 trackCount)
{
  struct SoundInfo *soundInfo;

  if (trackCount == 0)
    return;
  if (trackCount > MAX_MUSICPLAYER_TRACKS)
    trackCount = MAX_MUSICPLAYER_TRACKS;
  soundInfo = SOUND_INFO_PTR;
  if (soundInfo->ident != ID_NUMBER)
    return;
  soundInfo->ident++;
  Clear64byte(info);
  info->tracks = tracks;
  info->trackCount = trackCount;
  info->status = MUSICPLAYER_STATUS_PAUSE;
  while (trackCount != 0) {
    tracks->flags = 0;
    trackCount--;
    tracks++;
  }
  if (soundInfo->MPlayMainHead != NULL) {
    info->MPlayMainNext = soundInfo->MPlayMainHead;
    info->musicPlayerNext = soundInfo->musicPlayerHead;
    soundInfo->MPlayMainHead = NULL;
  }
  soundInfo->musicPlayerHead = info;
  soundInfo->MPlayMainHead = MPlayMain;
  soundInfo->ident = ID_NUMBER;
  info->ident = ID_NUMBER;
}

__attribute__((section(".text_80599B0")))
void Clear64byte (struct MusicPlayerInfo *info)
{
  (*(MPlayMainFunc *)0x020255FC)(info);
}

extern u8 gSoundNoteTable[];
extern s16 gSoundPitchTable[];
extern u8 gSoundNoteTableB[];

__attribute__((section(".text_805A01C")))
s32 MidiKeyToCgbFreq (u8 mode, u8 note, u8 frac)
{
  s32 v;
  s32 d;
  s32 b1;

  if (mode == 4) {
    if (note <= 0x14) {
      note = 0;
    } else {
      note = note - 0x15;
      if (note > 0x3B)
        note = 0x3B;
    }
    return gSoundNoteTableB[note];
  }
  if (note <= 0x23) {
    frac = 0;
    note = 0;
  } else {
    note = note - 0x24;
    if (note > 0x82) {
      note = 0x82;
      frac = 0xFF;
    }
  }
  v = gSoundNoteTable[note];
  v = gSoundPitchTable[v & 0xF] >> (v >> 4);
  b1 = gSoundNoteTable[note + 1];
  d = frac * ((gSoundPitchTable[b1 & 0xF] >> (b1 >> 4)) - v);
  return v + (d >> 8) + 0x800;
}
