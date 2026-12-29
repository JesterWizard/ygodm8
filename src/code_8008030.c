#include "global.h"
#include "mods.h"
#include "debug_tools.h"

union {
  u8 tileSet[0x8000];
  u16 tileMap[0x4000];
} extern gVr;

extern u8 gTrunkTileIndexTable[];

//unused?
void OrVerticalTilePairIntoTileMap (u8 arg0, u8 arg1, u16 arg2) {
  gVr.tileMap[0x7C00 + arg1 * 32 + arg0] |= gTrunkTileIndexTable[arg2] + 1;
  gVr.tileMap[0x7C00 + (arg1 + 1) * 32 + arg0] |= gTrunkTileIndexTable[arg2] + 3;
}

void OrSingleTileIntoTileMap (u8 arg0, u8 arg1, u16 arg2) {
  gVr.tileMap[0x7C00 + arg1 * 32 + arg0] |= arg2 + 0x76;
}

u16 GetTileFromTileMapBuffer (u8 arg0, u8 arg1, u16 arg2) {
  return gVr.tileMap[arg2 / 2 + arg1 * 32 + arg0];
}

void SetTileInTileMapBuffer (u8 arg0, u8 arg1, u16 arg2, u16 arg3) {
  gVr.tileMap[arg2 / 2 + arg1 * 32 + arg0] = arg3;
}


//split?


//share.c SDK 3.0

//filename: init_RAM?

static void InitWRAM (void);
void InitGfxRAM (void);
static void InitVRAM (void);
static void InitOAM (void);
static void InitPalRAM (void);

// ZeroRAM(s)?
void InitAllRAM (void) {
  InitWRAM();
  InitGfxRAM();
}

//ZeroWRAM?
static void InitWRAM (void) {
  DmaFill32(3, 0, EWRAM_START, 0x40000);
  DmaFill32(3, 0, IWRAM_START, 0x7E00);
}

void InitGfxRAM (void) {
  InitVRAM();
  InitOAM();
  InitPalRAM();
}

static void InitVRAM (void) {
  DmaFill16(3, 0, VRAM, 0x18000);
}

static void InitOAM (void) {
  u16* oam = (u16*)OAM;
  int i;
  for (i = 0; i < 32; i++) {
    *oam++ = 0x200;
    *oam++ = 0;
    *oam++ = 0;
    *oam++ = 0x100;

    *oam++ = 0x200;
    *oam++ = 0;
    *oam++ = 0;
    *oam++ = 0;

    *oam++ = 0x200;
    *oam++ = 0;
    *oam++ = 0;
    *oam++ = 0;

    *oam++ = 0x200;
    *oam++ = 0;
    *oam++ = 0;
    *oam++ = 0x100;
  }
}

static void InitPalRAM (void) {
  DmaFill16(3, 0, PLTT, 0x400);
}

s16 fix_mul (s16 arg0, s16 arg1) {
  s32 tmp = arg0;
  tmp *= arg1;
  tmp /= 0x100;
  return tmp;
}

s16 fix_div (s16 arg0, s16 arg1) {
  s32 tmp = arg0;
  tmp *= 0x100;
  tmp /= arg1;
  return tmp;
}

s16 fix_inverse (s16 arg0) {
  s32 tmp = 0x10000;
  tmp /= arg0;
  return tmp;
}

void ClearVBlankInterruptFlag (void);
void DoNothingCallback (void);
void IntrMain (void);
void UpdateButtonRepeatState (void);

extern void (*gRomTileRows_010[])(void);
extern void (*gInterruptHandlerTable[])(void);
extern void (*gVBlankCallback)(void);
extern void (*gHBlankCallback)(void);
extern void (*gSerialInterruptCallback)(void);
extern void (*gTimer3InterruptCallback)(void);
extern u32 gIntrMainBuffer[0x200];
extern vu16 gSerialStatus;
extern vu8 gRepeatedButtonsCounter; //vu8?
extern vu16 gPressedButtons;
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;
void m4aSoundVSync (void);
void m4aSoundMain (void);
void UpdateDelayTimer (void);
void AcknowledgeSerialInterrupt (void);
void AcknowledgeTimer3Interrupt (void);


void InitializeInterruptHandlers (void) {
  CpuCopy32(gRomTileRows_010, gInterruptHandlerTable, 56);
  ClearVBlankInterruptFlag();
  gVBlankCallback = DoNothingCallback;
  CpuCopy32(IntrMain, gIntrMainBuffer, sizeof(gIntrMainBuffer));
  *(vu32*)0x3007FFC = (vu32)gIntrMainBuffer; // (u32)?
}

void SetVBlankCallback(void (*func)(void)) {
  gVBlankCallback = func ? func : DoNothingCallback;
}

void ClearVBlankInterruptFlag (void) {
  gSerialStatus &= 0xFFFE;
}

void AcknowledgeVBlankInterrupt (void) {
  REG_IF = 1;
  gSerialStatus |= 1;
}

void WaitForVBlank (void) {
  gSerialStatus &= 0xFFFE;
  while (1) {
    // Halt()?
    if (gSerialStatus & 1)
      break;
  }
  gVBlankCallback = DoNothingCallback;
#if MOD_DEBUG_MENU
  PuzzleTick();
#endif
  UpdateButtonRepeatState();
}

void ClearHBlankInterruptFlag (void) {
  gSerialStatus &= 0xFFFD;
}

void AcknowledgeHBlankInterrupt (void) {
  REG_IF = 2;
  gSerialStatus |= 2;
}

void WaitForHBlank (void) {
  gSerialStatus &= 0xFFFD;
  while (1) {
    if (gSerialStatus & 2)
      break;
  }
  gHBlankCallback = DoNothingCallback;
}

void InitButtonMaps (void) {
  gPressedButtons = 0;
  gNewButtons = 0;
  gRepeatedOrNewButtons = 0;
  gRepeatedButtonsCounter = 10;
}

void UpdateButtonRepeatState (void) {
  unsigned short currentInputs = ~REG_KEYINPUT;
  gNewButtons = currentInputs & ~gPressedButtons;
  if (gPressedButtons == currentInputs) {
    gRepeatedOrNewButtons = 0;
    gRepeatedButtonsCounter--;
    if (!gRepeatedButtonsCounter) {
      gRepeatedButtonsCounter = 3;
      gRepeatedOrNewButtons = gPressedButtons;
    }
  }
  else {
    gRepeatedOrNewButtons = currentInputs;
    gRepeatedButtonsCounter = 10;
  }
  gPressedButtons = currentInputs;
}

// unused?
s32 MathUtil_Mul32(s32 x, s32 y)
{
    s64 result;

    result = x;
    result *= y;
    result /= 256;
    return result;
}

// unused?
s32 MathUtil_Div32(s32 x, s32 y)
{
    s64 _x;
    //pokeemerald has a check for a 0 divisor
    
    _x = x;
    _x *= 256;
    return _x / y;
}

void HandleVBlankInterrupt (void) {
  REG_IME = 0;
  REG_IE &= ~1;
  REG_IME = 1;
  m4aSoundVSync();
  UpdateDelayTimer();
  if (gVBlankCallback)
    gVBlankCallback();
  AcknowledgeVBlankInterrupt();
  m4aSoundMain();
  REG_IME = 0;
  REG_IE |= 1;
  REG_IME = 1;
}

void HandleHBlankInterrupt (void) {
  if (gHBlankCallback)
    gHBlankCallback();
  AcknowledgeHBlankInterrupt();
}

void DoNothingCallback (void) {
}

void HandleSerialInterrupt (void) {
  REG_IME = 0;
  REG_IE &= ~128;
  REG_IME = 1;
  if (gSerialInterruptCallback)
    gSerialInterruptCallback();
  AcknowledgeSerialInterrupt();
  REG_IME = 0;
  REG_IE |= 128;
  REG_IME = 1;
}

void SetSerialInterruptCallback (void (*func)(void)) {
  gSerialInterruptCallback = func;
  if (!func)
    gSerialInterruptCallback = DoNothingCallback;
}

void ClearSerialInterruptFlag (void) {
  gSerialStatus &= ~128;
}

void AcknowledgeSerialInterrupt (void) {
  REG_IF = 128;
  gSerialStatus |= 128;
}

void HandleTimer3Interrupt (void) {
  REG_IME = 0;
  REG_IE &= ~64;
  REG_IME = 1;
  if (gTimer3InterruptCallback)
    gTimer3InterruptCallback();
  AcknowledgeTimer3Interrupt();
  REG_IME = 0;
  REG_IE |= 64;
  REG_IME = 1;
}

void SetTimer3InterruptCallback (void (*func)(void)) {
  gTimer3InterruptCallback = func;
  if (!func)
    gTimer3InterruptCallback = DoNothingCallback;
}

void ClearTimer3InterruptFlag (void) {
  gSerialStatus &= ~64;
}

void AcknowledgeTimer3Interrupt (void) {
  REG_IF = 64;
  gSerialStatus |= 64;
}
