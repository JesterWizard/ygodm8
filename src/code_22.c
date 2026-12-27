#include "global.h"

//this file might be part of main.c

static void DrawDebugCounterValue (void);


void IncrementIndexedDebugCounterField1 (u8);
void IncrementIndexedDebugCounterField0 (u8);
void IncrementFirstDebugCounterField0 (void);
void IncrementFirstDebugCounterField1 (void);

/*
struct {unsigned long attr01; unsigned short attr2;} gOamBuffer[];
doesn't work
*/
extern unsigned long gOamBuffer[];
extern unsigned short gDigitValue;
extern unsigned char gOamTileIndex;
extern unsigned short gOamTileTable[];
extern unsigned short gDebugTileRows[][30];
extern unsigned short gVr[];


extern const unsigned char* gVramStringPtrA;
extern const unsigned char* gVramStringPtrB;
extern const unsigned char* gVramStringPtrC;
extern const unsigned char* gVramStringPtrD;
extern const unsigned char* gVramStringPtrE;
extern const unsigned char* gVramStringPtrF;
extern const unsigned char* gVramStringPtrG;
extern const unsigned char* gVramStringPtrH;
extern const unsigned char* gVramStringPtrI;
extern const unsigned char* gVramStringPtrJ;
extern const unsigned char* gVramStringPtrK;
extern const unsigned char* gVramStringPtrL;
extern const unsigned char* gVramStringPtrM;
extern const unsigned char* gVramStringPtrN;
extern const unsigned char* gVramStringPtrO;

// nonsensical 2d array?
// these funcs seem to be unused.
// UB: these funcs access gDebugSlotTable out of bounds.
// TODO: UBFIX: expand array?
// These are probably part of the debug screen; arrays were likely shrunk
// since they are not needed in normal gameplay?
extern const u8 gDebugSlotIndexC[];
extern const u8 gDebugSlotIndexA[];
extern const u8 gDebugSlotIndexB[];
extern struct {u16 countA, countB;} gDebugSlotTable[][1];


static u8 GetFirstDebugCounterGroupBelowFive (void) {
  u32 i;
  u8 r3 = 0;
  for (i = 0; gDebugSlotIndexC[i] != 0xFF; i++) {
    if (gDebugSlotTable[gDebugSlotIndexC[i]][1].countA < 5)
      return r3;
  }
  r3++;
  for (i = 0; gDebugSlotIndexA[i] != 0xFF; i++) {
    if (gDebugSlotTable[gDebugSlotIndexA[i]][1].countA < 5)
      return r3;
  }
  r3++;
  for (i = 0; gDebugSlotIndexB[i] != 0xFF; i++) {
   if (gDebugSlotTable[gDebugSlotIndexB[i]][1].countA < 5)
      return r3;
  }
  r3++;
  return r3;
}

static void IncrementIndexedDebugCounter (u8 arg0, u8 unused, u8 arg2) {
  if (arg0 > 24)
    return;
  if (arg2 == 1)
    IncrementIndexedDebugCounterField0(arg0);
  else
    IncrementIndexedDebugCounterField1(arg0);
}

static void IncrementFirstDebugCounter (u8 arg0) {
  if (arg0 == 1)
    IncrementFirstDebugCounterField0();
  else
    IncrementFirstDebugCounterField1();
}

void InitDebugCounters (void) {
  u32 i;
  gDebugSlotTable[0][0].countA = 0;
  gDebugSlotTable[0][0].countB = 0;
  for (i = 0; i < 25; i++) {
    gDebugSlotTable[i + 1][0].countA = 0;
    gDebugSlotTable[i + 1][0].countB = 0;
  }
}

void EmptyFunc_8020188 (void) {
}

void IncrementIndexedDebugCounterField0 (unsigned char arg0) {
  if (gDebugSlotTable[1][arg0].countA < 1000)
    gDebugSlotTable[1][arg0].countA++;
}

void IncrementIndexedDebugCounterField1 (unsigned char arg0) {
  if (gDebugSlotTable[1][arg0].countB < 1000)
    gDebugSlotTable[1][arg0].countB++;
}

void IncrementFirstDebugCounterField0 (void) {
  if (gDebugSlotTable[0][0].countA < 1000)
    gDebugSlotTable[0][0].countA++;
}

void IncrementFirstDebugCounterField1 (void) {
  if (gDebugSlotTable[0][0].countB < 1000)
    gDebugSlotTable[0][0].countB++;
}

void LoadDebugScreenTextTiles (void) {
  REG_BG2CNT = 0x5E02;
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x1E00, gVramStringPtrN, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x20, gVramStringPtrA, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0xC0, gVramStringPtrB, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x1A0, gVramStringPtrC, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x200, gVramStringPtrD, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x260, gVramStringPtrE, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x300, gVramStringPtrF, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x380, gVramStringPtrG, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x4A0, gVramStringPtrH, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x5E0, gVramStringPtrI, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x6A0, gVramStringPtrJ, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x780, gVramStringPtrK, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x820, gVramStringPtrL, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x8E0, gVramStringPtrM, 1);
  CopyStringTilesToVRAMBuffer(gVramBuffer + 0x10000, gVramStringPtrO, 1);
  gPaletteBuffer[0] = 0;
  gPaletteBuffer[0x30] = 0;
  gPaletteBuffer[0x31] = 0x7FFF;
  gPaletteBuffer[0x100] = 0;
  gPaletteBuffer[0x101] = 0x7FFF;
  DrawDebugCounterValue();
}

static void DrawDebugCounterValue (void) {
  int i;
  //UB: copying past source buffer?
  for (i = 0; i < 20; i++)
    CpuCopy16(gDebugTileRows[i], gVr + 0x7800 + i * 32, 64);
  //TODO: macroize?
  ConvertU16ToDigitBuffer(gDigitValue, 0);
  gVr[0x7840] = gDigitBufferU16[0] | 0x30F0;
  gVr[0x7841] = gDigitBufferU16[1] | 0x30F0;
  gVr[0x7842] = gDigitBufferU16[2] | 0x30F0;
  gVr[0x7843] = gDigitBufferU16[3] | 0x30F0;
  gVr[0x7844] = gDigitBufferU16[4] | 0x30F0;
}

static void LoadDebugScreenVRAM (void) {
  CpuCopy16(gVramBuffer, (void*)0x6000000, 0x4000);
  CpuCopy16(gVramBuffer + 0x10000, (void*)0x6010000, 0x400);
  CpuCopy16(gVramBuffer + 0xF000, (void*)0x600F000, 0x800);
  CpuCopy16(gPaletteBuffer, (void*)0x5000000, 0x400);
  LoadOam();
}

static void FlushDebugScreenStaticTiles (void) {
  CpuCopy16(gVramBuffer, (void*)0x6000000, 0x4000);
  CpuCopy16(gVramBuffer + 0xF000, (void*)0x600F000, 0x800);
}

static void UpdateDebugSpriteYFromIndexTable (void) {
  gOamBuffer[0] = gOamTileTable[gOamTileIndex] & 0xFF;
  *(unsigned short*)&gOamBuffer[1] = 0x800;
}
//debug menu stuff
static void InitDebugMenuScreen (void) {
  CpuFill16(0, gVramBuffer, 0x2000);
  CpuFill16(0, gVramBuffer + 0xF000, 0x800);
  CpuFill16(0, gOamBuffer, 0x400);
  gBLDCNT = 0;
  gBLDALPHA = 0;
  gBLDY = 0;
  LoadBlendingRegs();
  REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
  REG_BG2VOFS = 0;
  REG_BG2HOFS = 0;
  LoadDebugScreenTextTiles();
  LoadDebugScreenVRAM();
  WaitForVBlank();
}
