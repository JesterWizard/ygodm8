#include "global.h"

//TODO: use enums
/*static*/ CONST_DATA unsigned char gCursorStepsB[] = {0, 0, 1};
/*static*/ CONST_DATA unsigned char gCursorStepsA[] = {1, 2, 2};
/*static*/ CONST_DATA unsigned char gCursorCoordYB[] = {72, 88, 104}; //cursor y coords
/*static*/ CONST_DATA unsigned char gCursorCoordXB[] = {56, 56, 56}; //cursor x coords
/*static*/ CONST_DATA unsigned char gNextUpOptionLowLevelAnteWarningPrompt[] = {0, 0};
/*static*/ CONST_DATA unsigned char gNextDownOptionLowLevelAnteWarningPrompt[] = {1, 1};
/*static*/ CONST_DATA unsigned char gCursorCoordYA[] = {96, 112}; //cursor y coords
/*static*/ CONST_DATA unsigned char gCursorCoordXA[] = {80, 80}; //cursor x coords
/*static*/ CONST_DATA unsigned char gNoAntePromptCursorUp[] = {0, 0}; //NoAntePrompt press up cursor state
/*static*/ CONST_DATA unsigned char gNoAntePromptCursorDown[] = {1, 1}; //NoAntePrompt press down cursor state
/*static*/ CONST_DATA unsigned char gTrunkCursorTileX[] = {96, 112};
/*static*/ CONST_DATA unsigned char gTrunkCursorTileY[] = {80, 80};
static CONST_DATA unsigned char gTrunkCursorNavD[] = {10, 10, 0, 1, 2, 3, 4, 5, 6, 7, 8};
static CONST_DATA unsigned char gTrunkCursorNavC[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 0};
static CONST_DATA unsigned char gTrunkCursorNavB[] = {1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 10};
static CONST_DATA unsigned char gTrunkCursorNavA[] = {1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 10};
/*static*/ CONST_DATA unsigned char gTrunkCursorOamA[] = {0x30, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x60, 0x70, 0x70, 0x88};
/*static*/ CONST_DATA unsigned char gTrunkCursorOamB[] = {0x10, 0x70, 0x10, 0x70, 0x10, 0x70, 0x10, 0x70, 0x10, 0x70, 0x10};



extern unsigned short gVr[];
extern unsigned short gAMenuTilemap[][30];
extern unsigned char gMenuTextTilesJ[];
unsigned char GetTrunkMenuDisplayMode (void);
unsigned GetPlayerDeckCost (void);
unsigned GetDeckCapacity (void);
unsigned char GetPlayerDeckSize (void);

void UpdateTrunkSortModeIndicatorTiles (unsigned char);
void ApplyNewSortMode (unsigned char);

void RefreshScrollbarAndCursorGraphics (unsigned char);
void CopyDuelTrunkMenuBgGfx (void);
void DrawDuelTrunkMenuHeader (void);
void LoadDuelTrunkMenuIcons (void);
void DrawDuelTrunkCardList (void);
void DrawDuelTrunkNoDetailTiles (void);
void DrawDuelTrunkCardAttributeTypeIcons (void);
void DrawDuelTrunkCardCostDigits (void);
void DrawDuelTrunkCardDetailByDisplayMode (void);

void CopySortingMenuBgGfx (void);
void SetDuelTrunkSortingCursorOam (void);
void UpdateDuelTrunkSortingVBlankDisplay (void);
int TrunkSubmenuProcessInput (void);
void MoveDuelTrunkSortingCursorUp (void);
void MoveDuelTrunkSortingCursorDown (void);
void MoveDuelTrunkSortingCursorLeft (void);
void MoveDuelTrunkSortingCursorRight (void);
void ConfirmDuelTrunkSortingSelection (void);
void LoadVRAMForTrunkMenu (void);
void ClearDuelTrunkSortingCursorOam (void);


unsigned short GetNthCardOnScreen (unsigned char);
void CopyAttributeIconPal (unsigned char, void *);
void CopyTypeIconPal (unsigned char, void *);

__attribute__((section(".text_800D368")))
void DrawDuelTrunkNoDetailTiles (void) {
  unsigned char i;
  unsigned char j;
  unsigned char rel;
  for (i = 0; i < 5; i++) {
    /* Block-scoped offsets with inline assignments: load-bearing for matching
       (loop-local pseudos are moved by loop opt in first-use order). */
    unsigned int relPlus3;
    unsigned int relPlus4;
    rel = 0;
    if (i > 1) {
      rel = 2;
      if (i == 2)
        rel = 1;
    }
    j = 0;
    for (; j < 6; j++) {
      gVr[(0x7C10 + j) + (i * 3 + (relPlus3 = rel + 3)) * 32] = 0x5000;
      gVr[(0x7C10 + j) + (i * 3 + (relPlus4 = rel + 4)) * 32] = 0x5000;
    }
  }
  for (i = 0; i < 5; i++) {
    unsigned int relPlus3;
    unsigned int relPlus4;
    rel = 0;
    if (i > 1) {
      rel = 2;
      if (i == 2)
        rel = 1;
    }
    j = 0;
    for (; j < 3; j++) {
      gVr[(0x7C10 + j * 2) + (i * 3 + (relPlus3 = rel + 3)) * 32] = 0x5114 + j * 4 + i * 40;
      gVr[(0x7C11 + j * 2) + (i * 3 + relPlus3) * 32] = 0x5114 + j * 4 + i * 40 + 1;
      gVr[(0x7C10 + j * 2) + (i * 3 + (relPlus4 = rel + 4)) * 32] = 0x5114 + j * 4 + i * 40 + 2;
      gVr[(0x7C11 + j * 2) + (i * 3 + relPlus4) * 32] = 0x5114 + j * 4 + i * 40 + 3;
    }
  }
}

// Draws ATK/DEF digits for the 5 visible trunk cards (display mode 1).
// Placed in its own section so it lands at 0x0800D484 between the
// still-asm helpers in asm/code1.s (see ldscript.ld).
__attribute__((section(".text_800D484")))
void DrawDuelTrunkCardAtkDefDigits (void) {
  unsigned char i, j;
  unsigned char rel;
  unsigned int relPlus4;
  unsigned int iTimes2;
  unsigned int relPlus3;
  for (i = 0; i < 5; i++) {
    SetCardInfo((unsigned short)GetNthCardOnScreen(i));
    rel = 0;
    if (i > 1) {
      rel = 2;
      if (i == 2)
        rel = 1;
    }
    // The inline assignment pins the rel+3 temp r0 materialises (matching).
    gVr[(i * 3 + (relPlus3 = rel + 3)) * 32 + 0x7C10] = 0x5002;
    ConvertU16ToDigitBuffer(gCardInfo.atk, DIGIT_FLAG_NONE);
    j = 0;
    iTimes2 = i * 2;
    relPlus4 = rel + 4;
    while (j < 5) {
      gVr[(0x7C11 + j) + (i * 3 + relPlus3) * 32] = gDigitBufferU16[j] + 0x2009;
      j++;
    }
    gVr[(iTimes2 + i + relPlus4) * 32 + 0x7C10] = 0x5003;
    ConvertU16ToDigitBuffer(gCardInfo.def, DIGIT_FLAG_NONE);
    for (j = 0; j < 5; j++)
      gVr[(0x7C11 + j) + (iTimes2 + i + relPlus4) * 32] = gDigitBufferU16[j] + 0x1009;
  }
}

void DrawDuelTrunkSortModeIconTiles (unsigned char arg0) {
  gVr[0x5C1C] = arg0 * 4 + 0x5002;
  gVr[0x5C1D] = arg0 * 4 + 0x5003;
  gVr[0x5C3C] = arg0 * 4 + 0x5004;
  gVr[0x5C3D] = arg0 * 4 + 0x5005;
}

void RefreshDuelTrunkMenu (unsigned char arg0) {
  switch (arg0) {
    case 0:
      RefreshScrollbarAndCursorGraphics(0);
      break;
    case 2:
      CopyDuelTrunkMenuBgGfx();
      DrawDuelTrunkMenuHeader();
      LoadDuelTrunkMenuIcons();
      DrawDuelTrunkCardList();
      DrawDuelTrunkCardDetailByDisplayMode();
      DrawDuelTrunkSortModeIconTiles(gTrunkMenu.sortMode);
      RefreshScrollbarAndCursorGraphics(1);
      break;
    case 3:
      DrawDuelTrunkCardList();
      DrawDuelTrunkCardDetailByDisplayMode();
      RefreshScrollbarAndCursorGraphics(3);
      break;
    case 7:
      DrawDuelTrunkCardList();
      DrawDuelTrunkCardDetailByDisplayMode();
      DrawDuelTrunkSortModeIconTiles(gTrunkMenu.sortMode);
      RefreshScrollbarAndCursorGraphics(3);
    case 4:
      DrawDuelTrunkCardDetailByDisplayMode();
      RefreshScrollbarAndCursorGraphics(3);
      break;
    case 5:
      RefreshScrollbarAndCursorGraphics(3);
      break;
  }
}

//unused? it copies the text for the A menu that allows the player to move cards
//between deck and trunk
//instead of the "Use as Ante" one
static void CopyDuelTrunkMoveCardsMenuTextTilesUnused (void) {
  unsigned char i;
  for (i = 0; i < 20; i++)
    CpuCopy32(gAMenuTilemap[i], gVr + 0x3C00 + i * 32, 60);
  CpuFill16(0, gVr + 0x2000, 32);
  CopyStringTilesToVRAMBuffer(gVr + 0x2010, gMenuTextTilesJ, 0x900);
}

void DrawDuelTrunkCardDetailByDisplayMode (void) {
  switch (GetTrunkMenuDisplayMode()) {
    case 1:
      DrawDuelTrunkCardAtkDefDigits();
      break;
    case 2:
      DrawDuelTrunkCardAttributeTypeIcons();
      break;
    case 3:
      DrawDuelTrunkCardCostDigits();
      break;
    case 0:
    default:
      DrawDuelTrunkNoDetailTiles();
      break;
  }
}

unsigned short GetDuelTrunkCardQtyTileAttribute (unsigned short cardId) {
  if (!gTrunkCardQty[cardId])
    return 0x4000;
  return 0x5000;
}

unsigned short GetDuelTrunkDeckCostTileAttribute (void) {
  if (GetPlayerDeckCost() > GetDeckCapacity())
    return 0x4000;
  return 0x5000;
}

unsigned short GetDuelTrunkDeckSizeTileAttribute (void) {
  if (GetPlayerDeckSize() < 40)
    return 0x4000;
  return 0x5000;
}

//almost the same as SortingMenuMain in regular trunk
//the functions below are also repeated (the data is duplicated too, so the arrays are different)
void RunDuelTrunkSortingMenu (void) {
  unsigned keepProcessing;
  gTrunkMenu.cursorState = gTrunkMenu.sortMode;
  CopySortingMenuBgGfx();
  SetDuelTrunkSortingCursorOam();
  LoadCharblock1();
  PlayMusic(0x37);
  SetVBlankCallback(UpdateDuelTrunkSortingVBlankDisplay);
  WaitForVBlank();
  keepProcessing = 1;
  while (keepProcessing == 1) {
    switch (TrunkSubmenuProcessInput()) {
      case 0x40:
        MoveDuelTrunkSortingCursorUp();
        break;
      case 0x80:
        MoveDuelTrunkSortingCursorDown();
        break;
      case 0x20:
        MoveDuelTrunkSortingCursorLeft();
        break;
      case 0x10:
        MoveDuelTrunkSortingCursorRight();
        break;
      case 1:
        ConfirmDuelTrunkSortingSelection();
        keepProcessing = 0;
        break;
      case 2:
      case 8:
        PlayMusic(0x38);
        keepProcessing = 0;
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
  RefreshDuelTrunkMenu(7);
  LoadVRAMForTrunkMenu();
  ClearDuelTrunkSortingCursorOam();
}

void MoveDuelTrunkSortingCursorUp (void) {
  gTrunkMenu.cursorState = gTrunkCursorNavD[gTrunkMenu.cursorState];
  if (gTrunkMenu.cursorState < 10)
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.cursorState);
  else
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
  SetDuelTrunkSortingCursorOam();
  PlayMusic(0x36);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void MoveDuelTrunkSortingCursorDown (void) {
  gTrunkMenu.cursorState = gTrunkCursorNavC[gTrunkMenu.cursorState];
  if (gTrunkMenu.cursorState < 10)
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.cursorState);
  else
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
  SetDuelTrunkSortingCursorOam();
  PlayMusic(0x36);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void MoveDuelTrunkSortingCursorLeft (void) {
  gTrunkMenu.cursorState = gTrunkCursorNavB[gTrunkMenu.cursorState];
  if (gTrunkMenu.cursorState < 10)
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.cursorState);
  else
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
  SetDuelTrunkSortingCursorOam();
  PlayMusic(0x36);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void MoveDuelTrunkSortingCursorRight (void) {
  gTrunkMenu.cursorState = gTrunkCursorNavA[gTrunkMenu.cursorState];
  if (gTrunkMenu.cursorState < 10)
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.cursorState);
  else
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
  SetDuelTrunkSortingCursorOam();
  PlayMusic(0x36);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void ConfirmDuelTrunkSortingSelection (void) {
  PlayMusic(0x37);
  if (gTrunkMenu.cursorState < 10) {
    gTrunkMenu.sortMode = gTrunkMenu.cursorState;
    ApplyNewSortMode(gTrunkMenu.sortMode);
  }
}

extern unsigned short gOamBuffer[];

// Placed in its own section so it lands at 0x0800DCAC between the
// still-asm helpers in asm/code1.s (see ldscript.ld).
__attribute__((section(".text_800DCAC")))
void SetDuelTrunkSortingCursorOam (void) {
  u32 *oam = (u32 *)&gOamBuffer[6 * 4];
  oam[0] = gTrunkCursorOamA[gTrunkMenu.cursorState] | gTrunkCursorOamB[gTrunkMenu.cursorState] << 16 | 0x40000000;
  oam[1] = 0xC120;
  oam[2] = gTrunkCursorOamA[gTrunkMenu.cursorState] | gTrunkCursorOamB[gTrunkMenu.cursorState] << 16 | 0x40000800;
  oam[3] = 0x120;
}

// Placed in its own section so it lands at 0x0800DD08 between the
// still-asm helpers in asm/code1.s (see ldscript.ld).
__attribute__((section(".text_800DD08")))
void ClearDuelTrunkSortingCursorOam (void) {
  unsigned *oam = (unsigned *)&gOamBuffer[6 * 4];
  oam[0] = 0;
  oam[1] = 0;
  oam[2] = 0;
  oam[3] = 0;
}

// Placed in its own section so it lands at 0x0800DD1C (see ldscript.ld).
__attribute__((section(".text_800DD1C")))
void UpdateDuelTrunkSortingVBlankDisplay (void) {
  LoadOam();
  REG_DISPCNT = DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_OBJWIN_ON;
  REG_BLDALPHA = 6;
  REG_BLDY = 10;
  REG_BLDCNT |= 8;
}

__attribute__((section(".text_800D580")))
void DrawDuelTrunkCardAttributeTypeIcons (void) {
  unsigned char i;
  unsigned char offset;
  int offsetTop;
  int offsetBottom;
  for (i = 0; i < 5; i++) {
    SetCardInfo((unsigned short)GetNthCardOnScreen(i));
    offset = 0;
    if (i > 1) {
      offset = 2;
      if (i == 2)
        offset = 1;
    }
    gVr[0x7C10 + (i * 3 + (offsetTop = offset + 3)) * 32] = 0x5000;
    gVr[0x7C15 + (i * 3 + offsetTop) * 32] = 0x5000;
    gVr[0x7C10 + (i * 3 + (offsetBottom = offset + 4)) * 32] = 0x5000;
    gVr[0x7C15 + (i * 3 + offsetBottom) * 32] = 0x5000;
    CopyAttributeIconPal(gCardInfo.attribute, gPaletteBuffer + (i + 11) * 16);
    gVr[0x7C13 + (i * 3 + offsetTop) * 32] = ((i + 11) << 12) | (gCardInfo.attribute * 4 + 0x13);
    gVr[0x7C14 + (i * 3 + offsetTop) * 32] = ((i + 11) << 12) | (gCardInfo.attribute * 4 + 0x14);
    gVr[0x7C13 + (i * 3 + offsetBottom) * 32] = ((i + 11) << 12) | (gCardInfo.attribute * 4 + 0x15);
    gVr[0x7C14 + (i * 3 + offsetBottom) * 32] = ((i + 11) << 12) | (gCardInfo.attribute * 4 + 0x16);
    CopyTypeIconPal(gCardInfo.type, gPaletteBuffer + (i + 6) * 16);
    // The bottom-row spell tiles are written from (type - 1); combine
    // folds them to type * 8 - 13..10, and the extra RTL insns in this
    // branch lengthen the gCardInfo address live range just enough
    // that the rowTop giv wins r5 over it in global allocation.
    if ((unsigned char)(gCardInfo.type - 21) <= 2) {
      gVr[0x7C11 + (i * 3 + offsetTop) * 32] = ((i + 6) << 12) | (gCardInfo.type * 8 - 0x11);
      gVr[0x7C12 + (i * 3 + offsetTop) * 32] = ((i + 6) << 12) | (gCardInfo.type * 8 - 0x10);
      gVr[0x7C13 + (i * 3 + offsetTop) * 32] = ((i + 6) << 12) | (gCardInfo.type * 8 - 0xF);
      gVr[0x7C14 + (i * 3 + offsetTop) * 32] = ((i + 6) << 12) | (gCardInfo.type * 8 - 0xE);
      gVr[0x7C11 + (i * 3 + offsetBottom) * 32] = ((i + 6) << 12) | ((gCardInfo.type - 1) * 8 - 0x5);
      gVr[0x7C12 + (i * 3 + offsetBottom) * 32] = ((i + 6) << 12) | ((gCardInfo.type - 1) * 8 - 0x4);
      gVr[0x7C13 + (i * 3 + offsetBottom) * 32] = ((i + 6) << 12) | ((gCardInfo.type - 1) * 8 - 0x3);
      gVr[0x7C14 + (i * 3 + offsetBottom) * 32] = ((i + 6) << 12) | ((gCardInfo.type - 1) * 8 - 0x2);
    } else {
      gVr[0x7C11 + (i * 3 + offsetTop) * 32] = ((i + 6) << 12) | (gCardInfo.type * 4 + 0x43);
      gVr[0x7C12 + (i * 3 + offsetTop) * 32] = ((i + 6) << 12) | (gCardInfo.type * 4 + 0x44);
      gVr[0x7C11 + (i * 3 + offsetBottom) * 32] = ((i + 6) << 12) | (gCardInfo.type * 4 + 0x45);
      gVr[0x7C12 + (i * 3 + offsetBottom) * 32] = ((i + 6) << 12) | (gCardInfo.type * 4 + 0x46);
    }
  }
}

// Draws cost digits for the 5 visible trunk cards (display mode 3).
__attribute__((section(".text_800D78C")))
void DrawDuelTrunkCardCostDigits (void) {
  unsigned char i, j;
  unsigned char rel;
  unsigned int relPlus3;
  unsigned int relPlus4;
  for (i = 0; i < 5; i++) {
    rel = 0;
    if (i > 1) {
      rel = 2;
      if (i == 2)
        rel = 1;
    }
    gVr[(i * 3 + (relPlus3 = rel + 3)) * 32 + 0x7C10] = 0x5000;
    gVr[(i * 3 + relPlus3) * 32 + 0x7C11] = 0x5004;
    gVr[(i * 3 + relPlus3) * 32 + 0x7C12] = 0x5005;
    gVr[(i * 3 + relPlus3) * 32 + 0x7C13] = 0x5006;
    gVr[(i * 3 + relPlus3) * 32 + 0x7C14] = 0x5007;
    gVr[(i * 3 + relPlus3) * 32 + 0x7C15] = 0x5008;
    gVr[(i * 3 + (relPlus4 = rel + 4)) * 32 + 0x7C10] = 0x5000;
    SetCardInfo((unsigned short)GetNthCardOnScreen(i));
    ConvertU16ToDigitBuffer((unsigned short)gCardInfo.cost, DIGIT_FLAG_NONE);
    for (j = 0; j < 5; j++)
      gVr[(0x7C11 + j) + (i * 3 + relPlus4) * 32] = gDigitBufferU16[j] + 0x5009;
  }
}

void SetTrunkScrollbarPosition (void);
void UpdateListScrollbarThumbOam (void);

unsigned char GetTrunkCardQuantity (unsigned short);
unsigned char GetDeckCardQty (unsigned short);

__attribute__((section(".text_800CFD0")))
void DrawDuelTrunkCardList (void) {
  unsigned char buf[41];
  unsigned char i;
  unsigned char j;
  struct OamData *oam;
  unsigned char count;
  unsigned int nameOffset;
  const unsigned char *cardName;
  unsigned short trunkFlag;
  unsigned char dst;
  unsigned char rel;
  unsigned int i2;
  unsigned int rel2;

  CpuFill32(0, gVr + 0xDF00 / 2, 0x1900);
  for (i = 0; i < 5; i++) {
    trunkFlag = GetDuelTrunkCardQtyTileAttribute(GetNthCardOnScreen(i));
    SetCardInfo((unsigned short)GetNthCardOnScreen(i));
    rel = 0;
    if (i > 1) {
      rel = 2;
      if (i == 2)
        rel = 1;
    }
    ConvertU16ToDigitBuffer(gCardInfo.id, 1);
    i2 = i * 2;
    rel2 = rel + 2;
    for (j = 0; j < 4; j++)
      gVr[0x7C01 + j + (i2 + i + rel2) * 32] = gDigitBufferU16[j] + 9 | 0x5000;
    cardName = gCardInfo.name;
    cardName = GetCurrentLanguageString(cardName);
    count = 0;
    j = 0;
    dst = 0;
    while (cardName[j] != 0 && cardName[j] != 0x24) {
      if (cardName[j] <= 127) {
        if (count < 20) {
          buf[dst] = cardName[j];
          dst++;
        }
        j++;
      } else {
        if (count < 20) {
          buf[dst] = cardName[j];
          buf[dst + 1] = cardName[j + 1];
          dst += 2;
        }
        j += 2;
      }
      count++;
    }
    buf[dst] = 0;
    nameOffset = i * 0x280 + 0xF80;
    CopyStringTilesToVRAMBuffer(gVr + 0x6000 + nameOffset, buf, 0x901);
    for (j = 0; j < 12; j++) {
      if (j < gCardInfo.level)
        gVr[0x7C10 - j + ((rel + 2) * 32 + i * 96)] = 0x5001;
      else
        gVr[0x7C10 - j + ((rel + 2) * 32 + i * 96)] = 0x5000;
    }
    ConvertU16ToDigitBuffer(GetTrunkCardQuantity(gCardInfo.id), 1);
    for (j = 0; j < 3; j++)
      gVr[0x7C17 + j + ((rel + 3) * 32 + i * 96)] = gDigitBufferU16[j] + 9 | trunkFlag;
    ConvertU16ToDigitBuffer(GetDeckCardQty(gCardInfo.id), 0);
    for (j = 0; j < 3; j++)
      gVr[0x7C17 + j + ((rel + 4) * 32 + i * 96)] = gDigitBufferU16[j + 2] + 9 | 0x5000;
    CopyMiniCardTiles((unsigned char *)gVr + (((i & 3) << 8) | ((i / 4 << 12) + 0x10400)), gCardInfo.id);
    oam = (struct OamData *)gOamBuffer + i;
    oam->shape = 0;
    oam->size = 2;
    if (i == 2)
      oam->objMode = 1;
    else
      oam->objMode = 0;
    oam->bpp = 1;
    oam->priority = 2;
    oam->y = i * 32 + 12;
    oam->x = 210;
    oam->tileNum = i % 4 * 8 + 32 + i / 4 * 128;
  }
  ConvertU16ToDigitBuffer(GetPlayerDeckCost(), 0);
  for (j = 0; j < 5; j++)
    gVr[0x5C2A + j] = gDigitBufferU16[j] + 0x5209;
  ConvertU16ToDigitBuffer(GetPlayerDeckSize(), 0);
  for (j = 0; j < 2; j++)
    gVr[0x5C36 + j] = gDigitBufferU16[j + 3] + 0x5209;
  SetTrunkScrollbarPosition();
  UpdateListScrollbarThumbOam();
}
