#include "global.h"

void RefreshScrollbarAndCursorGraphics (unsigned char);
void CopyTrunkMenuBgGfx (void);
void DrawTrunkMenuHeader (void);
void LoadTrunkMenuIcons (void);
void DrawTrunkCardsOnScreen (void);
void DrawTrunkCardsByDisplayMode (void);
void SetTrunkSortCursorOam (void);
void EnableTrunkSortDisplayInVBlank (void);
void CopySortingMenuBgGfx (void);
int TrunkSubmenuProcessInput (void);
void MoveTrunkSortCursorUp (void);
void MoveTrunkSortCursorDown (void);
void MoveTrunkSortCursorLeft (void);
void MoveTrunkSortCursorRight (void);
void ConfirmTrunkSortSelection (void);
void LoadVRAMForTrunkMenu (void);
void ClearTrunkSortCursorOam (void);


unsigned char GetTrunkMenuDisplayMode (void);
void DrawTrunkCardAtkDefTiles(void);
void DrawTrunkCardAttributeTypeIcons(void);
void DrawTrunkCardNameTiles(void);
void DrawTrunkCardCostTiles(void);

void ClearMenuOamBufferForRefresh (void);
void LoadScrollbarAndCursorGraphics (void);
void EmptyFunc_800A6C8 (void);
void EmptyFunc_800A6CC (void);

unsigned char IsCardWithinDeckQuantityLimit (unsigned short);
unsigned char GetPlayerDeckSize (void);
unsigned GetDeckCapacity(void);
unsigned GetPlayerDeckCost(void);

extern struct {unsigned short attr0, attr1, attr2;} gCardSlotOamTemplate;

extern unsigned short gVr[];
extern unsigned short gScrollThumbPalette[]; //scroll-thumb palette (or palette for the entire scrollbar?)
extern unsigned short gSubMenuCursorPalette[]; //sub menu cursor palette
extern unsigned char gScrollBarTiles[]; //scroll-bar tiles? there seem to be some unused scrollbar tiles (specifically scrolltrack)
extern unsigned char gTitleTiles[];

__attribute__((section(".text_8009E3C")))
void DrawTrunkCardNameTiles (void) {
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


/*
void DrawTrunkCardNameTiles (void) {
  //r8 = 0x5000
  unsigned char i, j;
  unsigned r1;
  for (i = 0; i < 5; i++) {
    r1 = 0;
    if (i > 1) {
      r1 = 2;
      if (i == 2)
        r1 = 1;
    }
    //r3 = 0x7C10 + (i * 3 + r1 + 3) * 32
    //r1 = 0x7C10 + (i * 3 + r1 + 4) * 32
    for (j = 0; j < 6; j++) {
      gVr[0x7C10 + j + (i * 96 + (r1 + 3) * 32)] = 0x5000;
      gVr[0x7C10 + j + (i * 96 + (r1 + 4) * 32)] = 0x5000;
    }
  }
  for (i = 0; i < 5; i++) {
    r1 = 0;
    if (i > 1) {
      r1 = 2;
      if (i == 2)
        r1 = 1;
    }
    for (j = 0; j < 3; j++) {
      //r8 = (i * 3 + r1 + 3) * 32
      //sb = 7c10
      //sp = 7c11 + (i * 3 + r1 + 3) * 32
      //ip = i * 40
      //sl = i * 40 + 0x5114
      //sp8 = (i * 3 + r1 + 4) * 32
      //r4 =
      gVr[0x7C10 + j * 2 + (i * 96 + (r1 + 3) * 32)] = 0x5114 + j * 4 + i * 40;
      gVr[0x7C11 + j * 2 + (i * 96 + (r1 + 3) * 32)] = 0x5114 + j * 4 + i * 40 + 1;
      gVr[0x7C10 + j * 2 + (i * 96 + (r1 + 4) * 32)] = 0x5114 + j * 4 + i * 40 + 2;
      gVr[0x7C11 + j * 2 + (i * 96 + (r1 + 4) * 32)] = 0x5114 + j * 4 + i * 40 + 3;
    }
  }
}*/

unsigned GetNthCardOnScreen (unsigned char);
void CopyAttributeIconPal (unsigned char, void *);
void CopyTypeIconPal (unsigned char, void *);

__attribute__((section(".text_8009F58")))
void DrawTrunkCardAtkDefTiles (void) {
  unsigned char i, j;
  unsigned char rel;
  unsigned int relPlus4;
  unsigned int relPlus3;
  for (i = 0; i < 5; i++) {
    SetCardInfo(GetNthCardOnScreen(i));
    rel = 0;
    if (i > 1) {
      rel = 2;
      if (i == 2)
        rel = 1;
    }
    gVr[(i * 3 + (relPlus3 = rel + 3)) * 32 + 0x7C10] = 0x5002;
    ConvertU16ToDigitBuffer(gCardInfo.atk, 0);
    for (j = 0; j < 5; j++) {
      gVr[(0x7C11 + j) + (i * 3 + relPlus3) * 32] = gDigitBufferU16[j] + 0x2009;
    }
    gVr[(i * 3 + (relPlus4 = rel + 4)) * 32 + 0x7C10] = 0x5003;
    ConvertU16ToDigitBuffer(gCardInfo.def, 0);
    for (j = 0; j < 5; j++) {
      gVr[(0x7C11 + j) + (i * 3 + relPlus4) * 32] = gDigitBufferU16[j] + 0x1009;
    }
  }
}

__attribute__((section(".text_800A054")))
void DrawTrunkCardAttributeTypeIcons (void) {
  unsigned char i;
  unsigned char r;
  unsigned int off1;
  unsigned int off2;
  unsigned int tmp;
  for (i = 0; i < 5; i++) {
    SetCardInfo(GetNthCardOnScreen(i));
    r = 0;
    if (i > 1) {
      r = 2;
      if (i == 2)
        r = 1;
    }
    /* The inline assignments to off1/off2/tmp pin the offset association for matching. */
    gVr[0x7C10 + (off1 = (i * 3 + (tmp = r + 3)) * 32)] = 0x5000;
    gVr[0x7C15 + off1] = 0x5000;
    gVr[0x7C10 + (off2 = (i * 3 + (tmp = r + 4)) * 32)] = 0x5000;
    gVr[0x7C15 + off2] = 0x5000;
    CopyAttributeIconPal(gCardInfo.attribute, gPaletteBuffer + (i + 11) * 16);
    gVr[0x7C13 + off1] = ((i + 11) << 12) | ((gCardInfo.attribute << 2) + 0x13);
    gVr[0x7C14 + off1] = ((i + 11) << 12) | ((gCardInfo.attribute << 2) + 0x14);
    gVr[0x7C13 + off2] = ((i + 11) << 12) | ((gCardInfo.attribute << 2) + 0x15);
    gVr[0x7C14 + off2] = ((i + 11) << 12) | ((gCardInfo.attribute << 2) + 0x16);
    CopyTypeIconPal(gCardInfo.type, gPaletteBuffer + (i + 6) * 16);
    if ((unsigned char)(gCardInfo.type - 0x15) <= 2) {
      gVr[0x7C11 + off1] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x11);
      gVr[0x7C12 + off1] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x10);
      gVr[0x7C13 + off1] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0F);
      gVr[0x7C14 + off1] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0E);
      gVr[0x7C11 + off2] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0D);
      gVr[0x7C12 + off2] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0C);
      gVr[0x7C13 + off2] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0B);
      gVr[0x7C14 + off2] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0A);
    } else {
      /* The nested do-while wrappers are load-bearing for register allocation (matching). */
      do { do {
        gVr[0x7C11 + off1] = ((i + 6) << 12) | ((gCardInfo.type << 2) + 0x43);
        gVr[0x7C12 + off1] = ((i + 6) << 12) | ((gCardInfo.type << 2) + 0x44);
        gVr[0x7C11 + off2] = ((i + 6) << 12) | ((gCardInfo.type << 2) + 0x45);
        gVr[0x7C12 + off2] = ((i + 6) << 12) | ((gCardInfo.type << 2) + 0x46);
      } while (0); } while (0);
    }
  }
}

__attribute__((section(".text_800A260")))
void DrawTrunkCardCostTiles (void) {
  unsigned char i, j;
  unsigned char rel;
  unsigned int relPlus4;
  unsigned int relPlus3;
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
    SetCardInfo(GetNthCardOnScreen(i));
    ConvertU16ToDigitBuffer(gCardInfo.cost, 0);
    for (j = 0; j < 5; j++) {
      gVr[(0x7C11 + j) + (i * 3 + relPlus4) * 32] = gDigitBufferU16[j] + 0x5009;
    }
  }
}

void UpdateTrunkSortModeIndicatorTiles (unsigned char arg0) {
  gVr[0xB838 / 2] = 0x5002 + arg0 * 4;
  gVr[0xB83A / 2] = 0x5003 + arg0 * 4;
  gVr[0xB878 / 2] = 0x5004 + arg0 * 4;
  gVr[0xB87A / 2] = 0x5005 + arg0 * 4;
}

void RefreshTrunkMenuDisplay (unsigned char arg0) {
  switch (arg0) {
    case 0:
      RefreshScrollbarAndCursorGraphics(0);
      break;
    case 2:
      CopyTrunkMenuBgGfx();
      DrawTrunkMenuHeader();
      LoadTrunkMenuIcons();
      DrawTrunkCardsOnScreen();
      DrawTrunkCardsByDisplayMode();
      UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
      RefreshScrollbarAndCursorGraphics(1);
      break;
    case 3:
      DrawTrunkCardsOnScreen();
      DrawTrunkCardsByDisplayMode();
      RefreshScrollbarAndCursorGraphics(3);
      break;
    case 7:
      DrawTrunkCardsOnScreen();
      DrawTrunkCardsByDisplayMode();
      UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
      RefreshScrollbarAndCursorGraphics(3);
      DrawTrunkCardsByDisplayMode();
      RefreshScrollbarAndCursorGraphics(3);
      break;
    case 4:
      DrawTrunkCardsByDisplayMode();
      RefreshScrollbarAndCursorGraphics(3);
      break;
    case 5:
      RefreshScrollbarAndCursorGraphics(3);
      break;
  }
}

void DrawTrunkCardsByDisplayMode (void) {
  switch (GetTrunkMenuDisplayMode()) {
    case 1:
      DrawTrunkCardAtkDefTiles();
      break;
    case 2:
      DrawTrunkCardAttributeTypeIcons();
      break;
    case 3:
      DrawTrunkCardCostTiles();
      break;
    case 0:
    default:
      DrawTrunkCardNameTiles();
      break;
  }
}

unsigned short GetCardAddValidityPaletteBank (unsigned short id) {
  if (!gTrunkCardQty[id] || IsCardWithinDeckQuantityLimit(id) != TRUE || GetPlayerDeckSize() == 40)
    return 0x4000;
  SetCardInfo(id);
  if (GetDuelistLevel() < gCardInfo.cost)
    return 0x4000;
  return 0x5000;
}

unsigned short GetDeckCostValidityPaletteBank (void) {
  if (GetPlayerDeckCost() > GetDeckCapacity())
    return 0x4000;
  return 0x5000;
}

unsigned short GetDeckSizeCompletenessPaletteBank (void) {
  if (GetPlayerDeckSize() < 40)
    return 0x4000;
  return 0x5000;
}

extern union OamUnion {
  unsigned short oamU16[4];
  unsigned long oamU32[2];
  struct OamData oamStruct;
} gOamBuffer[];

void UpdateListScrollbarThumbOam (void) {
  //TODO: is the type punning here ok?
  union OamUnion* oamUnion;
  unsigned short r3;
  if (gTrunkMenuSnapshot.currentPos <= gTrunkMenuSnapshot.lastValidIndex && gTrunkMenuSnapshot.lastValidIndex) {
    r3 = gTrunkMenuSnapshot.currentPos * 124 / gTrunkMenuSnapshot.lastValidIndex;
  }
  else
    r3 = 0;
  gOamBuffer[5].oamU16[0] = gCardSlotOamTemplate.attr0;
  gOamBuffer[5].oamU16[1] = gCardSlotOamTemplate.attr1;
  gOamBuffer[5].oamU16[2] = gCardSlotOamTemplate.attr2;
  oamUnion = gOamBuffer + 5;
  oamUnion->oamStruct.y += 25 + r3;
  oamUnion->oamStruct.bpp = 1;
  oamUnion->oamStruct.objMode = 1;
  oamUnion->oamStruct.x += 511;
  oamUnion->oamStruct.tileNum += 544;
  oamUnion->oamStruct.priority = 1;
}

void RefreshScrollbarAndCursorGraphics (unsigned char arg0) {
  switch (arg0) {
    case 0:
      ClearMenuOamBufferForRefresh();
      break;
    case 1:
      LoadScrollbarAndCursorGraphics();
      EmptyFunc_800A6C8();
      EmptyFunc_800A6CC();
      break;
    case 2:
      EmptyFunc_800A6C8();
      break;
    case 3:
      EmptyFunc_800A6C8();
      break;
  }
}

void ClearMenuOamBufferForRefresh (void) {
  CpuFill16(0, gOamBuffer, 0x400);
}

void LoadScrollbarAndCursorGraphics (void) {
  CpuCopy16(gScrollThumbPalette, gPaletteBuffer + 0x1B1, 32);
  CpuCopy32(gScrollBarTiles, gVr + 0x14400 / 2, 0x1000);
  CpuCopy16(gSubMenuCursorPalette, gPaletteBuffer + 0x1C0, 32);
  CpuCopy16(gTitleTiles, gVr + 0x12400 / 2, 64);
  CpuCopy16(gTitleTiles + 0x40, gVr + 0x12800 / 2, 64);
}

void EmptyFunc_800A6C8 (void) {
}

void EmptyFunc_800A6CC (void) {
}

//almost the same as RunDuelTrunkSortingMenu in duel trunk
//the functions below are also repeated (the data is duplicated too, so the arrays are different)
void SortingMenuMain (void) {
  unsigned keepProcessing;
  gTrunkMenu.cursorState = gTrunkMenu.sortMode;
  CopySortingMenuBgGfx();
  SetTrunkSortCursorOam();
  LoadCharblock1();
  PlayMusic(0x37);
  SetVBlankCallback(EnableTrunkSortDisplayInVBlank);
  WaitForVBlank();
  keepProcessing = 1;
  while (keepProcessing == 1) {
    switch (TrunkSubmenuProcessInput()) {
      case 0x40:
        MoveTrunkSortCursorUp();
        break;
      case 0x80:
        MoveTrunkSortCursorDown();
        break;
      case 0x20:
        MoveTrunkSortCursorLeft();
        break;
      case 0x10:
        MoveTrunkSortCursorRight();
        break;
      case 1:
        ConfirmTrunkSortSelection();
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
  RefreshTrunkMenuDisplay(7);
  LoadVRAMForTrunkMenu();
  ClearTrunkSortCursorOam();
}

extern unsigned char gTrunkCursorNavH[];
extern unsigned char gTrunkCursorNavG[];
extern unsigned char gTrunkCursorNavF[];
extern unsigned char gTrunkCursorNavE[];
void ApplyNewSortMode (unsigned char);


void MoveTrunkSortCursorUp (void) {
  gTrunkMenu.cursorState = gTrunkCursorNavH[gTrunkMenu.cursorState];
  if (gTrunkMenu.cursorState < 10)
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.cursorState);
  else
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
  SetTrunkSortCursorOam();
  PlayMusic(0x36);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void MoveTrunkSortCursorDown (void) {
  gTrunkMenu.cursorState = gTrunkCursorNavG[gTrunkMenu.cursorState];
  if (gTrunkMenu.cursorState < 10)
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.cursorState);
  else
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
  SetTrunkSortCursorOam();
  PlayMusic(0x36);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void MoveTrunkSortCursorLeft (void) {
  gTrunkMenu.cursorState = gTrunkCursorNavF[gTrunkMenu.cursorState];
  if (gTrunkMenu.cursorState < 10)
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.cursorState);
  else
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
  SetTrunkSortCursorOam();
  PlayMusic(0x36);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void MoveTrunkSortCursorRight (void) {
  gTrunkMenu.cursorState = gTrunkCursorNavE[gTrunkMenu.cursorState];
  if (gTrunkMenu.cursorState < 10)
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.cursorState);
  else
    UpdateTrunkSortModeIndicatorTiles(gTrunkMenu.sortMode);
  SetTrunkSortCursorOam();
  PlayMusic(0x36);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void ConfirmTrunkSortSelection (void) {
  PlayMusic(0x37);
  if (gTrunkMenu.cursorState < 10) {
    gTrunkMenu.sortMode = gTrunkMenu.cursorState;
    ApplyNewSortMode(gTrunkMenu.sortMode);
  }
}

extern unsigned char gTrunkCursorAttrA[];
extern unsigned char gTrunkCursorAttrB[];

void SetTrunkSortCursorOam (void) {
  union OamUnion* oamUnion = gOamBuffer + 6;
  oamUnion[0].oamU32[0] = gTrunkCursorAttrA[gTrunkMenu.cursorState] |
                        (gTrunkCursorAttrB[gTrunkMenu.cursorState] << 16) |
                        0x40000000;
  oamUnion[0].oamU32[1] = 0xC120;
  oamUnion[1].oamU32[0] = gTrunkCursorAttrA[gTrunkMenu.cursorState] |
                        (gTrunkCursorAttrB[gTrunkMenu.cursorState] << 16) |
                        0x40000800;
  oamUnion[1].oamU32[1] = 0x120;
}

void ClearTrunkSortCursorOam (void) {
  union OamUnion* oamUnion = gOamBuffer + 6;
  oamUnion[0].oamU32[0] = 0;
  oamUnion[0].oamU32[1] = 0;
  oamUnion[1].oamU32[0] = 0;
  oamUnion[1].oamU32[1] = 0;
}

void EnableTrunkSortDisplayInVBlank (void) {
  LoadOam();
  REG_DISPCNT = 0xBF00;
  REG_BLDALPHA = 6;
  REG_BLDY = 10;
  REG_BLDCNT |= 8;
}

void InitTrunkMenuWindowAndBackgrounds (void) {
  DisableDisplay();
  REG_WIN0H = 240;
  REG_WIN0V = 24;
  REG_WIN1H = 980;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x103F;
  REG_BLDCNT = 0x28D2;
  REG_BLDALPHA = 16;
  REG_BLDY = 4;
  REG_BG0CNT = 0xF04;
  REG_BG1CNT = 0x1F0D;
  REG_BG2CNT = 0x170A;
  REG_BG3CNT = 0x703;
  gBG0VOFS = 0;
  gBG0HOFS = 0;
  gBG1VOFS = 248;
  gBG1HOFS = 0;
  gBG2VOFS = 253;
  gBG2HOFS = 4;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LoadBgOffsets();
}

void TrunkMenuVBlankCallbackMode2Empty (void);
void LoadOamPalettesAndEnableTrunkDisplayInVBlank (void);
void TrunkMenuVBlankCallbackMode4Empty (void);
void TrunkMenuVBlankCallbackMode6Empty (void);
void TrunkMenuVBlankCallbackMode5Empty (void);
void ApplyTrunkWindowAndLoadOamInVBlank (void);
void LoadOamAndPalettesForTrunkMenuInVBlank (void);
void LoadOamPalettesAndApplyTrunkWindowInVBlank (void);
void SetTrunkMenuWindowAndBlendRegisters (void);


void SetTrunkMenuVBlankCallbackForMode (unsigned char arg0) {
  switch (arg0) {
    case 1:
      SetVBlankCallback(InitTrunkMenuWindowAndBackgrounds);
      break;
    case 2:
      SetVBlankCallback(TrunkMenuVBlankCallbackMode2Empty);
      break;
    case 3:
      SetVBlankCallback(LoadOamPalettesAndEnableTrunkDisplayInVBlank);
      break;
    case 4:
      SetVBlankCallback(TrunkMenuVBlankCallbackMode4Empty);
      break;
    case 6:
      SetVBlankCallback(TrunkMenuVBlankCallbackMode6Empty);
      break;
    case 5:
      SetVBlankCallback(TrunkMenuVBlankCallbackMode5Empty);
      break;
    case 7:
      SetVBlankCallback(ApplyTrunkWindowAndLoadOamInVBlank);
      break;
    case 8:
      SetVBlankCallback(LoadOamPalettesAndApplyTrunkWindowInVBlank);
      break;
    case 9:
      SetVBlankCallback(LoadOamAndPalettesForTrunkMenuInVBlank);
      break;
  }
  WaitForVBlank();
}

void TrunkMenuVBlankCallbackMode2Empty (void) {
}

void LoadOamPalettesAndEnableTrunkDisplayInVBlank (void) {
  LoadOam();
  LoadPalettes();
  REG_DISPCNT = 0xFC << 7;
}

void TrunkMenuVBlankCallbackMode4Empty (void) {
}

void TrunkMenuVBlankCallbackMode6Empty (void) {
}

void TrunkMenuVBlankCallbackMode5Empty (void) {
}

void ApplyTrunkWindowAndLoadOamInVBlank (void) {
  LoadOam();
  SetTrunkMenuWindowAndBlendRegisters();
  REG_DISPCNT |= 0x80 << 7;
  REG_DISPCNT &= 0xFEFF;
}

void LoadOamAndPalettesForTrunkMenuInVBlank (void) {
  LoadOam();
  LoadPalettes();
}

void LoadOamPalettesAndApplyTrunkWindowInVBlank (void) {
  LoadOam();
  LoadPalettes();
  SetTrunkMenuWindowAndBlendRegisters();
  REG_DISPCNT |= 0x80 << 7;
  REG_DISPCNT &= 0xFEFF;
}

void EmptyFunc_800ABA4 (void) {
}

void LoadVRAMForTrunkMenu (void) {
  LoadVRAM();
}

void LoadTrunkCharblocks234PalettesAndOam (void) {
  LoadPalettes();
  LoadCharblock2();
  LoadCharblock3();
  LoadCharblock4();
  LoadOam();
}

void LoadTrunkCharblocks2And3 (void) {
  LoadCharblock2();
  LoadCharblock3();
}

void EmptyFunc_800ABE0 (void) {
}

void ReloadTrunkCharblocksAfterSortToggle (void) {
  LoadCharblock2();
  LoadCharblock3();
  LoadCharblock4();
}

void SetTrunkMenuWindowAndBlendRegisters (void) {
  REG_WIN0H = 240;
  REG_WIN0V = 24;
  REG_WIN1H = 980;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x103F;
  REG_BLDCNT = 0x28D2;
  REG_BLDALPHA = 16;
  REG_BLDY = 4;
}

void LoadMenuCharblocks2To4AtTail (void) {
  LoadCharblock2();
  LoadCharblock3();
  LoadCharblock4();
}
