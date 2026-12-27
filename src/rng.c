#include "global.h"

// RNG module uses LFSR (Linear Feedback Shift Register)

extern u32 gLfsrState; // main rng state/seed
extern u32 gLfsrStateBackup;
u8 LfsrNextBit (void);

// consumes 16 bits (0-65536)
u16 LfsrNextWord (void) {
  u8 r4 = 0, i;
  u16 r6;
  for (i = 0; i < 8; i++) {
    r4 <<= 1;
    r4 |= LfsrNextBit();
  }
  r6 = r4;
  r4 = 0;
  for (i = 0; i < 8; i++) {
    r4 <<= 1;
    r4 |= LfsrNextBit();
  }
  r6 <<= 8;
  return r6 | r4;
}

// reset bit stream for reproducability
void ResetLfsrStateBit (void) {
  gLfsrState = 1;
}

// consumes 8 bits (0–255)
u8 LfsrNextByte (void) {
  u8 r4 = 0, i;
  for (i = 0; i < 8; i++) {
    r4 <<= 1;
    r4 |= LfsrNextBit();
  }
  return r4;
}

// core bit generator: returns a single pseudorandom bit
u8 LfsrNextBit (void) {
  if (gLfsrState & 0x80000000) {
    gLfsrState = (gLfsrState ^ 0x10000) << 1 | 1;
    return 1;
  }
  gLfsrState <<= 1;
  return 0;
}

/*
int RandRangeU8 (u8 min, u8 max) {
  u8 r4, i;
  int temp;
  if (min == max)
    return min;
  r4 = 0;
  i = 0;
  temp = max - min;
  for (; i < 8; i++) {
    r4 <<= 1;
    r4 |= LfsrNextBit();
  }
  return (u8)(r4 % (temp + 1) + min);
}*/

// generates u8 in range
int RandRangeU8 (u8 min, u8 max) {
  u8 value, i;
  int temp;
  if (min == max)
    return min;
  value = 0;
  i = 0;
  temp = max - min;
  for (; i < 8; i++) {
    value <<= 1;
    value |= LfsrNextBit();
  }
  temp = value;
  return (u8)(temp % (max - min + 1) + min);
}

// generates u16 in range
u16 RandRangeU16 (u16 min, u16 max) {
  min += LfsrNextWord() % (max - min + 1);
  return min;
}

// backup current state and use a new seed
void SaveLfsrState (u32 seed) {
  gLfsrStateBackup = gLfsrState;
  gLfsrState = seed;
}

// restore state from backup
void RestoreLfsrState (void) {
  gLfsrState = gLfsrStateBackup;
}
