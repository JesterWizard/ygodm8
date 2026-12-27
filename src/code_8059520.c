#include "global.h"

// This MP2K sound-driver helper (MidiKeyToFreq) matches only at -O2;
// the rest of the code_80584B4 TU is built at -O1, so it lives in its
// own TU (built by the default -O2 rule).
__attribute__((section(".text_8059520")))
u32 MidiKeyToFreq (struct WaveData *wav, u8 key, u8 fineAdjust)
{
  u32 val1;
  u32 val2;
  u32 fineAdjustShifted = fineAdjust << 24;

  if (key > 178) {
    key = 178;
    fineAdjustShifted = 255 << 24;
  }

  val1 = gScaleTable[key];
  val1 = gFreqTable[val1 & 0xF] >> (val1 >> 4);

  val2 = gScaleTable[key + 1];
  val2 = gFreqTable[val2 & 0xF] >> (val2 >> 4);

  return umul3232H32(wav->freq, val1 + umul3232H32(val2 - val1, fineAdjustShifted));
}

__attribute__((section(".text_8059584")))
void EmptyFunc_8059584(void) {}
asm(".align 2, 0");
