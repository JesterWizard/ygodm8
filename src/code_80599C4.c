#include "global.h"

void EmptyFunc_805AAB4(void);

// MP2K SoundInit. This matches only at -O2 (the -O1 build of the
// code_80584B4 TU recomputes the DMA mask/zero constants and allocates
// the SOUNDBIAS_H byte differently), so it lives in its own TU like
// ClearModM; the rest of that TU stays at -O1. m4aSoundVSyncOff below
// likewise matches only at -O2 (at -O1 the DMA enable mask is
// recomputed into r1 for the second test instead of being kept in r3).
void MPlayJumpTableCopy (MPlayFunc *);
void SampleFreqSet (u32);
void m4aSoundVSyncOn (void);
void ply_note (u32, struct MusicPlayerInfo *, struct MusicPlayerTrack *);
extern u16 gSoundPcmSamplesPerVBlank[];

__attribute__((section(".text_80599C4")))
void SoundInit (struct SoundInfo *soundInfo)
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
  soundInfo->plynote = (PlyNoteFunc)ply_note;
  soundInfo->CgbSound = (CgbSoundFunc)(void *)EmptyFunc_805AAB4;
  soundInfo->CgbOscOff = (CgbOscOffFunc)(void *)EmptyFunc_805AAB4;
  soundInfo->MidiKeyToCgbFreq = (MidiKeyToCgbFreqFunc)(void *)EmptyFunc_805AAB4;
  soundInfo->ExtVolPit = (ExtVolPitFunc)(void *)EmptyFunc_805AAB4;
  MPlayJumpTableCopy((MPlayFunc *)0x02025570);
  soundInfo->MPlayJumpTable = (MPlayFunc *)0x02025570;
  SampleFreqSet(0x40000);
  soundInfo->ident = ID_NUMBER;
}

__attribute__((section(".text_8059ABC")))
void SampleFreqSet (u32 freq)
{
  struct SoundInfo *soundInfo = SOUND_INFO_PTR;

  freq = (freq & SOUND_MODE_FREQ) >> SOUND_MODE_FREQ_SHIFT;
  soundInfo->freq = freq;
  soundInfo->pcmSamplesPerVBlank = gSoundPcmSamplesPerVBlank[freq - 1];
  soundInfo->pcmDmaPeriod = PCM_DMA_BUF_SIZE / soundInfo->pcmSamplesPerVBlank;
  soundInfo->pcmFreq = (soundInfo->pcmSamplesPerVBlank * 597275 + 5000) / 10000;
  soundInfo->divFreq = (16777216 / soundInfo->pcmFreq + 1) >> 1;
  REG_TM0CNT_H = 0;
  REG_TM0CNT_L = -(280896 / soundInfo->pcmSamplesPerVBlank);
  m4aSoundVSyncOn();
  while ((*(volatile u8 *)0x04000006) == 0x9F) {}
  while ((*(volatile u8 *)0x04000006) != 0x9F) {}
  REG_TM0CNT_H = 0x80;
}

__attribute__((section(".text_8059C4C")))
void m4aSoundVSyncOff (void)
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

__attribute__((section(".text_8059B60")))
void m4aSoundMode(u32 mode)
{
    struct SoundInfo *soundInfo = SOUND_INFO_PTR;
    u32 temp;

    if (soundInfo->ident != ID_NUMBER)
        return;

    soundInfo->ident++;

    temp = mode & (SOUND_MODE_REVERB_SET | SOUND_MODE_REVERB_VAL);

    if (temp)
        soundInfo->reverb = temp & SOUND_MODE_REVERB_VAL;

    temp = mode & SOUND_MODE_MAXCHN;

    if (temp)
    {
        struct SoundChannel *chan;

        soundInfo->maxChans = temp >> SOUND_MODE_MAXCHN_SHIFT;

        temp = MAX_DIRECTSOUND_CHANNELS;
        chan = &soundInfo->chans[0];

        while (temp != 0)
        {
            chan->statusFlags = 0;
            temp--;
            chan++;
        }
    }

    temp = mode & SOUND_MODE_MASVOL;

    if (temp)
        soundInfo->masterVolume = temp >> SOUND_MODE_MASVOL_SHIFT;

    temp = mode & SOUND_MODE_DA_BIT;

    if (temp)
    {
        temp = (temp & 0x300000) >> 14;
        REG_SOUNDBIAS_H = (REG_SOUNDBIAS_H & 0x3F) | temp;
    }

    temp = mode & SOUND_MODE_FREQ;

    if (temp)
    {
        m4aSoundVSyncOff();
        SampleFreqSet(temp);
    }

    soundInfo->ident = ID_NUMBER;
}
asm(".align 2, 0");

__attribute__((section(".text_8059BF8")))
void StopAllSoundChannels(void)
{
    struct SoundInfo *soundInfo = SOUND_INFO_PTR;
    s32 i;
    void *chan;

    if (soundInfo->ident != ID_NUMBER)
        return;

    soundInfo->ident++;

    i = MAX_DIRECTSOUND_CHANNELS;
    chan = &soundInfo->chans[0];

    while (i > 0)
    {
        ((struct SoundChannel *)chan)->statusFlags = 0;
        i--;
        chan = (void *)((s32)chan + sizeof(struct SoundChannel));
    }

    chan = soundInfo->cgbChans;

    if (chan)
    {
        i = 1;

        while (i <= 4)
        {
            soundInfo->CgbOscOff(i);
            ((struct CgbChannel *)chan)->statusFlags = 0;
            i++;
            chan = (void *)((s32)chan + sizeof(struct CgbChannel));
        }
    }

    soundInfo->ident = ID_NUMBER;
}
asm(".align 2, 0");
