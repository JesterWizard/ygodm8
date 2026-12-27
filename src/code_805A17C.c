#include "global.h"

// MP2K CgbMain. This function matches only under old_agbcc -O2
// (see the per-file rule in the Makefile); the rest of the
// code_80584B4 TU is built with agbcc -O1.
void sub_805A114 (u8 *track);
void sub_805A0C4 (u8 index);
extern const u8 gCgb3Vol[];

__attribute__((section(".text_805A17C")))
void sub_805A17C (void)
{
  s32 ch;
  struct CgbChannel *channels;
  s32 prevC15;
  struct SoundInfo *soundInfo = SOUND_INFO_PTR;
  vu8 *nrx0ptr;
  vu8 *nrx1ptr;
  vu8 *nrx2ptr;
  vu8 *nrx3ptr;
  vu8 *nrx4ptr;
  s32 envelopeStepTimeAndDir;
  int mask = 0xFF;

  if (soundInfo->c15)
    soundInfo->c15--;
  else
    soundInfo->c15 = 14;

  for (ch = 1, channels = soundInfo->cgbChans; ch <= 4; ch++, channels++)
  {
    if (!(channels->statusFlags & SOUND_CHANNEL_SF_ON))
      continue;

    switch (ch)
    {
    case 1:
      nrx0ptr = (vu8 *)(REG_ADDR_NR10);
      nrx1ptr = (vu8 *)(REG_ADDR_NR11);
      nrx2ptr = (vu8 *)(REG_ADDR_NR12);
      nrx3ptr = (vu8 *)(REG_ADDR_NR13);
      nrx4ptr = (vu8 *)(REG_ADDR_NR14);
      break;
    case 2:
      nrx0ptr = (vu8 *)(REG_ADDR_NR10 + 1);
      nrx1ptr = (vu8 *)(REG_ADDR_NR21);
      nrx2ptr = (vu8 *)(REG_ADDR_NR22);
      nrx3ptr = (vu8 *)(REG_ADDR_NR23);
      nrx4ptr = (vu8 *)(REG_ADDR_NR24);
      break;
    case 3:
      nrx0ptr = (vu8 *)(REG_ADDR_NR30);
      nrx1ptr = (vu8 *)(REG_ADDR_NR31);
      nrx2ptr = (vu8 *)(REG_ADDR_NR32);
      nrx3ptr = (vu8 *)(REG_ADDR_NR33);
      nrx4ptr = (vu8 *)(REG_ADDR_NR34);
      break;
    default:
      nrx0ptr = (vu8 *)(REG_ADDR_NR30 + 1);
      nrx1ptr = (vu8 *)(REG_ADDR_NR41);
      nrx2ptr = (vu8 *)(REG_ADDR_NR42);
      nrx3ptr = (vu8 *)(REG_ADDR_NR43);
      nrx4ptr = (vu8 *)(REG_ADDR_NR44);
      break;
    }

    prevC15 = soundInfo->c15;
    envelopeStepTimeAndDir = *nrx2ptr;

    if (channels->statusFlags & SOUND_CHANNEL_SF_START)
    {
      if (!(channels->statusFlags & SOUND_CHANNEL_SF_STOP))
      {
        channels->statusFlags = SOUND_CHANNEL_SF_ENV_ATTACK;
        channels->modify = CGB_CHANNEL_MO_PIT | CGB_CHANNEL_MO_VOL;
        sub_805A114((u8 *)channels);
        switch (ch)
        {
        case 1:
          *nrx0ptr = channels->sweep;
        case 2:
          *nrx1ptr = ((u32)channels->wavePointer << 6) + channels->length;
          goto init_env_step_time_dir;
        case 3:
          if (channels->wavePointer != channels->currentPointer)
          {
            *nrx0ptr = 0x40;
            REG_WAVE_RAM0 = channels->wavePointer[0];
            REG_WAVE_RAM1 = channels->wavePointer[1];
            REG_WAVE_RAM2 = channels->wavePointer[2];
            REG_WAVE_RAM3 = channels->wavePointer[3];
            channels->currentPointer = channels->wavePointer;
          }
          *nrx0ptr = 0;
          *nrx1ptr = channels->length;
          if (channels->length)
            channels->n4 = 0xC0;
          else
            channels->n4 = 0x80;
          break;
        default:
          *nrx1ptr = channels->length;
          *nrx3ptr = (u32)channels->wavePointer << 3;
        init_env_step_time_dir:
          envelopeStepTimeAndDir = channels->attack + CGB_NRx2_ENV_DIR_INC;
          if (channels->length)
            channels->n4 = 0x40;
          else
            channels->n4 = 0x00;
          break;
        }
        channels->envelopeCounter = channels->attack;
        if ((s8)(channels->attack & mask))
        {
          channels->envelopeVolume = 0;
          goto envelope_step_complete;
        }
        else
        {
          goto envelope_decay_start;
        }
      }
      else
      {
        goto oscillator_off;
      }
    }
    else if (channels->statusFlags & SOUND_CHANNEL_SF_IEC)
    {
      channels->pseudoEchoLength--;
      if ((s8)(channels->pseudoEchoLength & mask) <= 0)
      {
      oscillator_off:
        sub_805A0C4(ch);
        channels->statusFlags = 0;
        goto channel_complete;
      }
      goto envelope_complete;
    }
    else if ((channels->statusFlags & SOUND_CHANNEL_SF_STOP) && (channels->statusFlags & SOUND_CHANNEL_SF_ENV))
    {
      channels->statusFlags &= ~SOUND_CHANNEL_SF_ENV;
      channels->envelopeCounter = channels->release;
      if ((s8)(channels->release & mask))
      {
        channels->modify |= CGB_CHANNEL_MO_VOL;
        if (ch != 3)
          envelopeStepTimeAndDir = channels->release | CGB_NRx2_ENV_DIR_DEC;
        goto envelope_step_complete;
      }
      else
      {
        goto envelope_pseudoecho_start;
      }
    }
    else
    {
    envelope_step_repeat:
      if (channels->envelopeCounter == 0)
      {
        if (ch == 3)
          channels->modify |= CGB_CHANNEL_MO_VOL;
        sub_805A114((u8 *)channels);
        if ((channels->statusFlags & SOUND_CHANNEL_SF_ENV) == SOUND_CHANNEL_SF_ENV_RELEASE)
        {
          channels->envelopeVolume--;
          if ((s8)(channels->envelopeVolume & mask) <= 0)
          {
          envelope_pseudoecho_start:
            channels->envelopeVolume = ((channels->envelopeGoal * channels->pseudoEchoVolume) + 0xFF) >> 8;
            if (channels->envelopeVolume)
            {
              channels->statusFlags |= SOUND_CHANNEL_SF_IEC;
              channels->modify |= CGB_CHANNEL_MO_VOL;
              if (ch != 3)
                envelopeStepTimeAndDir = 0 | CGB_NRx2_ENV_DIR_INC;
              goto envelope_complete;
            }
            else
            {
              goto oscillator_off;
            }
          }
          else
          {
            channels->envelopeCounter = channels->release;
          }
        }
        else if ((channels->statusFlags & SOUND_CHANNEL_SF_ENV) == SOUND_CHANNEL_SF_ENV_SUSTAIN)
        {
        envelope_sustain:
          channels->envelopeVolume = channels->sustainGoal;
          channels->envelopeCounter = 7;
        }
        else if ((channels->statusFlags & SOUND_CHANNEL_SF_ENV) == SOUND_CHANNEL_SF_ENV_DECAY)
        {
          int envelopeVolume, sustainGoal;
          channels->envelopeVolume--;
          envelopeVolume = (s8)(channels->envelopeVolume & mask);
          sustainGoal = (s8)(channels->sustainGoal);
          if (envelopeVolume <= sustainGoal)
          {
          envelope_sustain_start:
            if (channels->sustain == 0)
            {
              channels->statusFlags &= ~SOUND_CHANNEL_SF_ENV;
              goto envelope_pseudoecho_start;
            }
            else
            {
              channels->statusFlags--;
              channels->modify |= CGB_CHANNEL_MO_VOL;
              if (ch != 3)
                envelopeStepTimeAndDir = 0 | CGB_NRx2_ENV_DIR_INC;
              goto envelope_sustain;
            }
          }
          else
          {
            channels->envelopeCounter = channels->decay;
          }
        }
        else
        {
          channels->envelopeVolume++;
          if ((u8)(channels->envelopeVolume & mask) >= channels->envelopeGoal)
          {
          envelope_decay_start:
            channels->statusFlags--;
            channels->envelopeCounter = channels->decay;
            if ((u8)(channels->envelopeCounter & mask))
            {
              channels->modify |= CGB_CHANNEL_MO_VOL;
              channels->envelopeVolume = channels->envelopeGoal;
              if (ch != 3)
                envelopeStepTimeAndDir = channels->decay | CGB_NRx2_ENV_DIR_DEC;
            }
            else
            {
              goto envelope_sustain_start;
            }
          }
          else
          {
            channels->envelopeCounter = channels->attack;
          }
        }
      }
    }

  envelope_step_complete:
    channels->envelopeCounter--;
    if (prevC15 == 0)
    {
      prevC15--;
      goto envelope_step_repeat;
    }

  envelope_complete:
    if (channels->modify & CGB_CHANNEL_MO_PIT)
    {
      if (ch < 4 && (channels->type & TONEDATA_TYPE_FIX))
      {
        int dac_pwm_rate = REG_SOUNDBIAS_H;
        if (dac_pwm_rate < 0x40)
          channels->frequency = (channels->frequency + 2) & 0x7FC;
        else if (dac_pwm_rate < 0x80)
          channels->frequency = (channels->frequency + 1) & 0x7FE;
      }
      if (ch != 4)
        *nrx3ptr = channels->frequency;
      else
        *nrx3ptr = (*nrx3ptr & 0x08) | channels->frequency;
      channels->n4 = (channels->n4 & 0xC0) + (*((u8 *)(&channels->frequency) + 1));
      *nrx4ptr = (s8)(channels->n4 & mask);
    }

    if (channels->modify & CGB_CHANNEL_MO_VOL)
    {
      REG_NR51 = (REG_NR51 & ~channels->panMask) | channels->pan;
      if (ch == 3)
      {
        *nrx2ptr = gCgb3Vol[channels->envelopeVolume];
        if (channels->n4 & 0x80)
        {
          *nrx0ptr = 0x80;
          *nrx4ptr = channels->n4;
          channels->n4 &= 0x7F;
        }
      }
      else
      {
        u32 envMask = 0xF;
        *nrx2ptr = (envelopeStepTimeAndDir & envMask) + (channels->envelopeVolume << 4);
        *nrx4ptr = channels->n4 | 0x80;
        if (ch == 1 && !(*nrx0ptr & 0x08))
          *nrx4ptr = channels->n4 | 0x80;
      }
    }

  channel_complete:
    channels->modify = 0;
  }
}
