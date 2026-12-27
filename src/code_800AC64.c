#include "global.h"

u8 sub_800B194 (void);
u8 sub_800B088 (void);
int sub_800B10C (void);
int sub_800B0E4 (void);
void sub_800AE1C (void);
void sub_800AE70 (void);
void sub_800AED0 (void);
u16 GetSaveDataChecksum (void);
void CopyRamSegmentsToSaveBuffer (void);
int sub_800B050 (void);
int sub_800AD84 (void);
int sub_800B0AC (u16);
int sub_800B06C (void);
int sub_800ADA4 (void);
int sub_800B0C8 (u16);
int sub_800B034 (void);

u8 sub_800AC64 (void) {
  u8 temp;
  int code = 0xFF;
  int ret;
  if (!sub_800B194())
    return 0;
  temp = sub_800B088();
  if (temp < 3) {
    code = (temp << 2) & 0xC;
    code |= (sub_800B0E4() << 1) & 2;
    code |= sub_800B10C() & 1;
  }
  // The case group order determines the switch block layout (matching).
  switch (code) {
    case 2:
    case 10:
    case 11:
      ret = 2; break;
    case 1:
    case 5:
    case 7:
      ret = 3; break;
    case 0:
    case 4:
    case 6:
    case 8:
    case 9:
    case 255:
      ret = 0; break;
    case 3:
      ret = 1; break;
    default: ret = 0; break;
  }
  return ret;
}

void sub_800ACE8 (u8 arg0) {
  switch (arg0) {
    case 2:
      sub_800AE1C();
      break;
    case 3:
      sub_800AE70();
      break;
    case 0:
      sub_800AED0();
      break;
    case 1:
      break;
    default:
      sub_800AED0();
      break;
  }
}

void sub_800AD24 (void) {
  switch (sub_800AC64()) {
    case 2:
      sub_800AE1C();
      break;
    case 3:
      sub_800AE70();
      break;
    case 0:
      break;
  }
}

//save.c?
extern  u8 * g8E0CD10;
int WriteBytesToSramVerified (u8*, int, int); //TODO
extern void (*g20245AC)(int, u8*, int);


void SaveGame (void) {
  u16 temp;
  CopyRamSegmentsToSaveBuffer();
  temp = GetSaveDataChecksum();
  sub_800B050();
  sub_800AD84();
  sub_800B0AC(temp);
  sub_800B06C();
  sub_800ADA4();
  sub_800B0C8(temp);
  sub_800B034();
}

static inline void Test (int a, u8 *b, int c) {
  g20245AC(a, b, c);
}

int sub_800AD84 (void) {
  int temp = 0xE000040; //TODO inline?
  return WriteBytesToSramVerified(g8E0CD10, temp, 0x747);
}

int sub_800ADA4 (void) {
  int temp = 0xE004020; //TODO inline?
  return WriteBytesToSramVerified(g8E0CD10, temp, 0x747);
}

void CopySaveBufferToRamSegments (void);

void sub_800ADC4 (void) {
  u8 *temp2 = g8E0CD10;
  int temp = 0xE000040;
  g20245AC(temp, temp2, 0x747);
  CopySaveBufferToRamSegments();
}

void sub_800ADF0 (void) {
  u8 *temp2 = g8E0CD10;
  int temp = 0xE004020;
  g20245AC(temp, temp2, 0x747);
  CopySaveBufferToRamSegments();
}

u16 sub_800B134 (void);
u16 sub_800B158 (void);

void sub_800AE1C (void) {
  u16 temp;
  Test(0xE000040, g8E0CD10, 0x747);
  CopySaveBufferToRamSegments();
  temp = sub_800B134();
  sub_800B06C();
  WriteBytesToSramVerified(g8E0CD10, 0xE004020, 0x747);
  sub_800B0C8(temp);
  sub_800B034();
}

void sub_800AE70 (void) {
  u16 temp;
  Test(0xE004020, g8E0CD10, 0x747);
  CopySaveBufferToRamSegments();
  temp = sub_800B158();
  sub_800B050();
  WriteBytesToSramVerified(g8E0CD10, 0xE000040, 0x747);
  sub_800B0AC(temp);
  sub_800B034();
}

void InstallRamResidentByteHelpers (void);
void sub_800AEC4 (void) {
  InstallRamResidentByteHelpers();
}

void InitNewGame (void);
int sub_800B1E4 (void);
int sub_800B17C (void);

void sub_800AED0 (void) {
  u8 *ptr = g8E0CD10;
  int temp2 = 0xE000000;
  u16 temp;
  CpuFill16(0, ptr, 0x2000);
  WriteBytesToSramVerified(ptr, temp2, 0x2000);
  WriteBytesToSramVerified(ptr, temp2 += 0x2000, 0x2000);
  WriteBytesToSramVerified(ptr, temp2 += 0x2000, 0x2000);
  WriteBytesToSramVerified(ptr, temp2 += 0x2000, 0x2000);
  InitNewGame();
  CopyRamSegmentsToSaveBuffer();
  temp = GetSaveDataChecksum();
  sub_800B050();
  sub_800AD84();
  sub_800B0AC(temp);
  sub_800B06C();
  sub_800ADA4();
  sub_800B0C8(temp);
  sub_800B1E4();
  sub_800B17C();
  sub_800B034();
}

void sub_800AF68 (void) {
  u8 *ptr = g8E0CD10;
  int temp2 = 0xE000000;
  CpuFill16(0, ptr, 0x2000);
  WriteBytesToSramVerified(ptr, temp2, 0x2000);
  WriteBytesToSramVerified(ptr, temp2 += 0x2000, 0x2000);
  WriteBytesToSramVerified(ptr, temp2 += 0x2000, 0x2000);
  WriteBytesToSramVerified(ptr, temp2 += 0x2000, 0x2000);
  InitNewGame();
  sub_800B050();
  sub_800B0AC(0xFFFF);
  sub_800B06C();
  sub_800B0C8(0xFFFF);
  sub_800B1E4();
  sub_800B17C();
  sub_800B034();
}

extern u8 g2021C8C;

void InitNewGame (void) {
  ClearPlayerName();
  InitTrunkCards();
  InitNewGameDeck();
  InitDeckCapacity();
  InitDuelistLevel();
  InitDebugCounters();
  InitSavedFlagBits();
  InitNewGameShopCards();
  InitMoney();
  ResetLfsrStateBit();
  InitFlags();
  ClearSpecialPasswordFlags1();
  ClearPointedByteToZero(&g2021C8C);
  InitLifePoints();
}

int sub_800B034 (void) {
  u8 fill = 0;
  int temp = 0xE000000;
  return WriteBytesToSramVerified(&fill, temp, 1);
}

int sub_800B050 (void) {
  u8 fill = 1;
  int temp = 0xE000000;
  return WriteBytesToSramVerified(&fill, temp, 1);
}

int sub_800B06C (void) {
  u8 fill = 2;
  int temp = 0xE000000;
  return WriteBytesToSramVerified(&fill, temp, 1);
}

u8 sub_800B088 (void) {
  u8 temp;
  u32 a = 0xE000000;
  g20245AC(a, &temp, 1);
  return temp;
}

// Placed in its own section so it lands at 0x0800B17C between the
// still-asm helpers in asm/code_8009228.s (see ldscript.ld).
// Writes the 15-byte save magic at 0x080D2CF0 ("021024_DM8_KCEJ")
// to SRAM offset 1.
__attribute__((section(".text_800B17C")))
int sub_800B17C (void) {
  return WriteBytesToSramVerified((u8 *)0x080D2CF0, 0x0E000001, 0xF);
}
// Placed in its own section so it lands at 0x0800B0AC between the
// still-asm helpers in asm/code_8009228.s (see ldscript.ld).
// Writes the u16 arg to SRAM at 0x0E00401E via WriteBytesToSramVerified.
__attribute__((section(".text_800B0AC")))
int sub_800B0AC (u16 arg0) {
  u16 fill = arg0;
  int temp = 0x0E00401E;
  return WriteBytesToSramVerified((u8 *)&fill, temp, 2);
}

int sub_800B0C8 (u16);

__attribute__((section(".text_800B0E4")))
int sub_800B0E4 (void) {
  u16 temp;
  int result = 0;
  sub_800ADC4();
  temp = GetSaveDataChecksum();
  if (temp == sub_800B134())
    result = 1;
  return result;
}

__attribute__((section(".text_800B0C8")))
int sub_800B0C8 (u16 arg0) {
  u16 fill = arg0;
  u32 temp = 0x0E007FFE;
  return WriteBytesToSramVerified((u8 *)&fill, temp, 2);
}

__attribute__((section(".text_800B10C")))
int sub_800B10C (void) {
  int result = 0;
  u16 temp;
  sub_800ADF0();
  temp = GetSaveDataChecksum();
  if (temp == sub_800B158())
    result = 1;
  return result;
}

__attribute__((section(".text_800B134")))
u16 sub_800B134 (void) {
  u16 temp;
  u32 a = 0x0E00401E;
  g20245AC(a, (u8 *)&temp, 2);
  return temp;
}

__attribute__((section(".text_800B158")))
u16 sub_800B158 (void) {
  u16 temp;
  int temp2 = 0x0E007FFE;
  g20245AC(temp2, (u8 *)&temp, 2);
  return temp;
}

int sub_800B1E4 (void);

__attribute__((section(".text_800B1E4")))
int sub_800B1E4 (void) {
  u8 fill = 3;
  int temp = 0xE000000;
  return WriteBytesToSramVerified(&fill, temp, 1);
}


/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following object
   with a Thumb NOP (c0 46) instead. */
asm(".section .text_800B1E4\n\t.byte 0, 0\n");

extern u8 g8D2CF0[15];

__attribute__((section(".text_800B194")))
u8 sub_800B194 (void) {
  u8 buf[15];
  u32 i;
  u8 result = 1;
  int temp = 0x0E000001;
  g20245AC(temp, buf, 0xF);
  for (i = 0; i < 15; i++) {
    if (buf[i] != g8D2CF0[i]) {
      result = 0;
      break;
    }
  }
  return result;
}
