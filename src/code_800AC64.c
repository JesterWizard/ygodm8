#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "debug_menu.h"
#include "ui_mods.h"

extern unsigned char gSaveCheckBytes[];

u8 VerifySaveMagicHeader (void);
u8 ReadSaveWriteStateByte (void);
int IsSecondSaveCopyChecksumValid (void);
int IsFirstSaveCopyChecksumValid (void);
void RestoreSecondSaveCopyFromFirst (void);
void RestoreFirstSaveCopyFromSecond (void);
void FormatAndCreateNewSaveData (void);
u16 GetSaveDataChecksum (void);
void CopyRamSegmentsToSaveBuffer (void);
int MarkFirstSaveCopyWriteInProgress (void);
int WriteFirstSaveCopyToSram (void);
int WriteFirstSaveCopyChecksum (u16);
int MarkSecondSaveCopyWriteInProgress (void);
int WriteSecondSaveCopyToSram (void);
int WriteSecondSaveCopyChecksum (u16);
int ClearSaveWriteInProgress (void);

u8 EvaluateSaveCopyStatus (void) {
  u8 temp;
  int code = 0xFF;
  int ret;
  if (!VerifySaveMagicHeader())
    return 0;
  temp = ReadSaveWriteStateByte();
  if (temp < 3) {
    code = (temp << 2) & 0xC;
    code |= (IsFirstSaveCopyChecksumValid() << 1) & 2;
    code |= IsSecondSaveCopyChecksumValid() & 1;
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

void RepairOrFormatSaveData (u8 arg0) {
  switch (arg0) {
    case 2:
      RestoreSecondSaveCopyFromFirst();
      break;
    case 3:
      RestoreFirstSaveCopyFromSecond();
      break;
    case 0:
      FormatAndCreateNewSaveData();
      break;
    case 1:
      break;
    default:
      FormatAndCreateNewSaveData();
      break;
  }
}

void RepairSaveDataIfCorrupt (void) {
  switch (EvaluateSaveCopyStatus()) {
    case 2:
      RestoreSecondSaveCopyFromFirst();
      break;
    case 3:
      RestoreFirstSaveCopyFromSecond();
      break;
    case 0:
      break;
  }
}

//save.c?
extern  u8 * gSaveBuffer;
int WriteBytesToSramVerified (u8*, int, int); //TODO
extern void (*gSaveAccessFunc)(int, u8*, int);


void SaveGame (void) {
  u16 temp;
  CopyRamSegmentsToSaveBuffer();
  temp = GetSaveDataChecksum();
  MarkFirstSaveCopyWriteInProgress();
  WriteFirstSaveCopyToSram();
  WriteFirstSaveCopyChecksum(temp);
  MarkSecondSaveCopyWriteInProgress();
  WriteSecondSaveCopyToSram();
  WriteSecondSaveCopyChecksum(temp);
#if MOD_DEBUG_MENU
  ForgetSavedSpot();
#endif
#if MOD_EXTRA_SAVE
  SaveModData(0);
  SaveModData(1);
#endif
  ClearSaveWriteInProgress();
}

static inline void Test (int a, u8 *b, int c) {
  gSaveAccessFunc(a, b, c);
}

int WriteFirstSaveCopyToSram (void) {
  int temp = 0xE000040; //TODO inline?
  return WriteBytesToSramVerified(gSaveBuffer, temp, 0x747);
}

int WriteSecondSaveCopyToSram (void) {
  int temp = 0xE004020; //TODO inline?
  return WriteBytesToSramVerified(gSaveBuffer, temp, 0x747);
}

void CopySaveBufferToRamSegments (void);

void LoadFirstSaveCopyFromSram (void) {
  u8 *temp2 = gSaveBuffer;
  int temp = 0xE000040;
  gSaveAccessFunc(temp, temp2, 0x747);
  CopySaveBufferToRamSegments();
#if MOD_EXTRA_SAVE
  LoadModData(0);
#endif
}

void LoadSecondSaveCopyFromSram (void) {
  u8 *temp2 = gSaveBuffer;
  int temp = 0xE004020;
  gSaveAccessFunc(temp, temp2, 0x747);
  CopySaveBufferToRamSegments();
#if MOD_EXTRA_SAVE
  LoadModData(1);
#endif
}

u16 ReadFirstSaveCopyChecksum (void);
u16 ReadSecondSaveCopyChecksum (void);

void RestoreSecondSaveCopyFromFirst (void) {
  u16 temp;
  Test(0xE000040, gSaveBuffer, 0x747);
  CopySaveBufferToRamSegments();
  temp = ReadFirstSaveCopyChecksum();
  MarkSecondSaveCopyWriteInProgress();
  WriteBytesToSramVerified(gSaveBuffer, 0xE004020, 0x747);
  WriteSecondSaveCopyChecksum(temp);
#if MOD_EXTRA_SAVE
  LoadModData(0);
  SaveModData(1);
#endif
  ClearSaveWriteInProgress();
}

void RestoreFirstSaveCopyFromSecond (void) {
  u16 temp;
  Test(0xE004020, gSaveBuffer, 0x747);
  CopySaveBufferToRamSegments();
  temp = ReadSecondSaveCopyChecksum();
  MarkFirstSaveCopyWriteInProgress();
  WriteBytesToSramVerified(gSaveBuffer, 0xE000040, 0x747);
  WriteFirstSaveCopyChecksum(temp);
#if MOD_EXTRA_SAVE
  LoadModData(1);
  SaveModData(0);
#endif
  ClearSaveWriteInProgress();
}

void InstallRamResidentByteHelpers (void);
void InitializeSramAccessHelpers (void) {
  InstallRamResidentByteHelpers();
}

void InitNewGame (void);
int MarkSaveHeaderWriteInProgress (void);
int WriteSaveMagicHeader (void);

void FormatAndCreateNewSaveData (void) {
  u8 *ptr = gSaveBuffer;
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
  MarkFirstSaveCopyWriteInProgress();
  WriteFirstSaveCopyToSram();
  WriteFirstSaveCopyChecksum(temp);
  MarkSecondSaveCopyWriteInProgress();
  WriteSecondSaveCopyToSram();
  WriteSecondSaveCopyChecksum(temp);
  MarkSaveHeaderWriteInProgress();
  WriteSaveMagicHeader();
  ClearSaveWriteInProgress();
}

void EraseSaveDataForNewGame (void) {
  u8 *ptr = gSaveBuffer;
  int temp2 = 0xE000000;
  CpuFill16(0, ptr, 0x2000);
  WriteBytesToSramVerified(ptr, temp2, 0x2000);
  WriteBytesToSramVerified(ptr, temp2 += 0x2000, 0x2000);
  WriteBytesToSramVerified(ptr, temp2 += 0x2000, 0x2000);
  WriteBytesToSramVerified(ptr, temp2 += 0x2000, 0x2000);
  InitNewGame();
  MarkFirstSaveCopyWriteInProgress();
  WriteFirstSaveCopyChecksum(0xFFFF);
  MarkSecondSaveCopyWriteInProgress();
  WriteSecondSaveCopyChecksum(0xFFFF);
  MarkSaveHeaderWriteInProgress();
  WriteSaveMagicHeader();
  ClearSaveWriteInProgress();
}

extern u8 gGodCardRemovalFlag;

void InitNewGame (void) {
  ClearPlayerName();
  InitTrunkCards();
  InitNewGameDeck();
#if MOD_DECK_TO_TRUNK
  if (MOD_ON(DECK_TO_TRUNK))
    AddStarterDeckToTrunk();
#endif
  InitDeckCapacity();
  InitDuelistLevel();
  InitDebugCounters();
  InitSavedFlagBits();
  InitNewGameShopCards();
  InitMoney();
  ResetLfsrStateBit();
  InitFlags();
  ClearSpecialPasswordFlags1();
  ClearPointedByteToZero(&gGodCardRemovalFlag);
  InitLifePoints();
#if MOD_EXTRA_SAVE
  ResetModSaveData();
#endif
#if MOD_RANDOMIZE_CARD_COSTS
  InitRandomizedCardCostsAtNewGame();
#endif
}

int ClearSaveWriteInProgress (void) {
  u8 fill = 0;
  int temp = 0xE000000;
  return WriteBytesToSramVerified(&fill, temp, 1);
}

int MarkFirstSaveCopyWriteInProgress (void) {
  u8 fill = 1;
  int temp = 0xE000000;
  return WriteBytesToSramVerified(&fill, temp, 1);
}

int MarkSecondSaveCopyWriteInProgress (void) {
  u8 fill = 2;
  int temp = 0xE000000;
  return WriteBytesToSramVerified(&fill, temp, 1);
}

u8 ReadSaveWriteStateByte (void) {
  u8 temp;
  u32 a = 0xE000000;
  gSaveAccessFunc(a, &temp, 1);
  return temp;
}

// Placed in its own section so it lands at 0x0800B17C between the
// still-asm helpers in asm/code_8009228.s (see ldscript.ld).
// Writes the 15-byte save magic at 0x080D2CF0 ("021024_DM8_KCEJ")
// to SRAM offset 1.
__attribute__((section(".text_800B17C")))
int WriteSaveMagicHeader (void) {
  return WriteBytesToSramVerified((u8 *)gSaveCheckBytes, 0x0E000001, 0xF);
}
// Placed in its own section so it lands at 0x0800B0AC between the
// still-asm helpers in asm/code_8009228.s (see ldscript.ld).
// Writes the u16 arg to SRAM at 0x0E00401E via WriteBytesToSramVerified.
__attribute__((section(".text_800B0AC")))
int WriteFirstSaveCopyChecksum (u16 arg0) {
  u16 fill = arg0;
  int temp = 0x0E00401E;
  return WriteBytesToSramVerified((u8 *)&fill, temp, 2);
}

int WriteSecondSaveCopyChecksum (u16);

__attribute__((section(".text_800B0E4")))
int IsFirstSaveCopyChecksumValid (void) {
  u16 temp;
  int result = 0;
  LoadFirstSaveCopyFromSram();
  temp = GetSaveDataChecksum();
  if (temp == ReadFirstSaveCopyChecksum())
    result = 1;
  return result;
}

__attribute__((section(".text_800B0C8")))
int WriteSecondSaveCopyChecksum (u16 arg0) {
  u16 fill = arg0;
  u32 temp = 0x0E007FFE;
  return WriteBytesToSramVerified((u8 *)&fill, temp, 2);
}

__attribute__((section(".text_800B10C")))
int IsSecondSaveCopyChecksumValid (void) {
  int result = 0;
  u16 temp;
  LoadSecondSaveCopyFromSram();
  temp = GetSaveDataChecksum();
  if (temp == ReadSecondSaveCopyChecksum())
    result = 1;
  return result;
}

__attribute__((section(".text_800B134")))
u16 ReadFirstSaveCopyChecksum (void) {
  u16 temp;
  u32 a = 0x0E00401E;
  gSaveAccessFunc(a, (u8 *)&temp, 2);
  return temp;
}

__attribute__((section(".text_800B158")))
u16 ReadSecondSaveCopyChecksum (void) {
  u16 temp;
  int temp2 = 0x0E007FFE;
  gSaveAccessFunc(temp2, (u8 *)&temp, 2);
  return temp;
}

int MarkSaveHeaderWriteInProgress (void);

__attribute__((section(".text_800B1E4")))
int MarkSaveHeaderWriteInProgress (void) {
  u8 fill = 3;
  int temp = 0xE000000;
  return WriteBytesToSramVerified(&fill, temp, 1);
}


/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following object
   with a Thumb NOP (c0 46) instead. */
asm(".section .text_800B1E4\n\t.byte 0, 0\n");

extern u8 gSaveCheckBytes[15];

__attribute__((section(".text_800B194")))
u8 VerifySaveMagicHeader (void) {
  u8 buf[15];
  u32 i;
  u8 result = 1;
  int temp = 0x0E000001;
  gSaveAccessFunc(temp, buf, 0xF);
  for (i = 0; i < 15; i++) {
    if (buf[i] != gSaveCheckBytes[i]) {
      result = 0;
      break;
    }
  }
  return result;
}
