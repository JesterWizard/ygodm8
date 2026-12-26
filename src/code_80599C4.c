#include "global.h"

// MP2K SoundInit. This matches only at -O2 (the -O1 build of the
// code_80584B4 TU recomputes the DMA mask/zero constants and allocates
// the SOUNDBIAS_H byte differently), so it lives in its own TU like
// sub_805A734; the rest of that TU stays at -O1. sub_8059C4C below
// likewise matches only at -O2 (at -O1 the DMA enable mask is
// recomputed into r1 for the second test instead of being kept in r3).
void sub_8058DA4 (MPlayFunc *);
void sub_8059ABC (u32);
void sub_8059290 (u32, struct MusicPlayerInfo *, struct MusicPlayerTrack *);

__attribute__((section(".text_80599C4")))
void sub_80599C4 (struct SoundInfo *soundInfo)
{
  soundInfo->ident = 0;
  if (REG_DMA1CNT & 0x02000000)
    REG_DMA1CNT = 0x84400004;
  if (REG_DMA2CNT & 0x02000000)
    REG_DMA2CNT = 0x84400004;
  REG_DMA1CNT_H = 0x400;
  REG_DMA2CNT_H = 0x400;
  REG_SOUNDCNT_X = 0x8F;
  REG_SOUNDCNT_H = 0xA90E;
  REG_SOUNDBIAS_H = (REG_SOUNDBIAS_H & 0x3F) | 0x40;
  REG_DMA1SAD = (u32)soundInfo->pcmBuffer;
  REG_DMA1DAD = REG_ADDR_FIFO_A;
  REG_DMA2SAD = (u32)&soundInfo->pcmBuffer[PCM_DMA_BUF_SIZE];
  REG_DMA2DAD = REG_ADDR_FIFO_B;
  SOUND_INFO_PTR = soundInfo;
  CpuFill32(0, soundInfo, sizeof(struct SoundInfo));
  soundInfo->maxChans = 8;
  soundInfo->masterVolume = 0xF;
  soundInfo->plynote = (PlyNoteFunc)sub_8059290;
  soundInfo->CgbSound = (CgbSoundFunc)(void *)0x0805AAB5;
  soundInfo->CgbOscOff = (CgbOscOffFunc)(void *)0x0805AAB5;
  soundInfo->MidiKeyToCgbFreq = (MidiKeyToCgbFreqFunc)(void *)0x0805AAB5;
  soundInfo->ExtVolPit = (ExtVolPitFunc)(void *)0x0805AAB5;
  sub_8058DA4((MPlayFunc *)0x02025570);
  soundInfo->MPlayJumpTable = (MPlayFunc *)0x02025570;
  sub_8059ABC(0x40000);
  soundInfo->ident = ID_NUMBER;
}

__attribute__((section(".text_8059C4C")))
void sub_8059C4C (void)
{
  struct SoundInfo *soundInfo = SOUND_INFO_PTR;
  u32 ident = soundInfo->ident;

  if ((ident - ID_NUMBER) <= 1) {
    soundInfo->ident = ident + 10;
    if (REG_DMA1CNT & 0x02000000)
      REG_DMA1CNT = 0x84400004;
    if (REG_DMA2CNT & 0x02000000)
      REG_DMA2CNT = 0x84400004;
    REG_DMA1CNT_H = 0x400;
    REG_DMA2CNT_H = 0x400;
    CpuFill32(0, soundInfo->pcmBuffer, sizeof(soundInfo->pcmBuffer));
  }
}

