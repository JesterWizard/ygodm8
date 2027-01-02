#include "global.h"
#include "debug_tools.h"
#include "mods.h"
#include "mod_settings.h"
#include "ui_mods.h"
#include "custom_decks.h"
#include "narrow_font.h"


void RefreshScrollbarAndCursorGraphics (u8);
void LoadDeckMenuBackgroundGfx (void);
void DrawDeckMenuCardList (void);
void DrawDeckCardsByDisplayMode (void);
u8 GetDeckMenuDisplayMode (void);
void DrawDeckCardAtkDefDigits (void);
void DrawDeckCardAttributeTypeIcons (void);
void FillBlankDeckCardDetailTiles (void);
u16 GetSelectedCardWithOffset (u8);
void EnableDeckSortDisplayInVBlank (void);
int ProcessInputDeckSubmenus (void);
u8 IsCardIdInTerminatedList (u16, u16*);
int GetDeckCardQty (u16);
void LoadDeckSortSubmenuBackground (void);
void SetDeckSortCursorOam (void);
void MoveDeckSortCursorUp (void);
void MoveDeckSortCursorDown (void);
void MoveDeckSortCursorLeft (void);
void MoveDeckSortCursorRight (void);
void ConfirmDeckSortSelection (void);
void ClearDeckSortCursorOam (void);
void DeckMenuVBlankCallbackMode2Empty (void);
void LoadOamPalettesAndEnableDeckMenuDisplayInVBlank (void);
void DeckMenuVBlankCallbackMode4Empty (void);
void DeckMenuVBlankCallbackMode6Empty (void);
void DeckMenuVBlankCallbackMode5Empty (void);
void ApplyDeckMenuWindowAndLoadOamInVBlank (void);
void LoadOamAndPalettesForDeckMenuInVBlank (void);
void LoadOamPalettesAndApplyDeckWindowInVBlank (void);
void SetDeckMenuWindowAndBlendRegisters (void);
void SetupCardDetailBackgroundRegistersInVBlank (void);
void ClearBackgroundCbbsForCardDetailView (void);
void ClearBackgroundCbbs (void);
void LoadCardDetailScreenGraphics (void*);
void CopyCardDescriptionTilesToVram (void*);
void InitCardDetailViewBlendAndOffsets (void);
void LoadBgVRAMForCardDetailView (void);
void LoadPalettesAndEnableCardDetailBackgroundsInVBlank (void);
void WriteByteThroughPointer (u8*, u8);

void DeckMenuSortBy (u8);


extern u16 gTerminatedCardListB[];
extern u16 gTerminatedCardListA[];
extern u8 gCardSeparatorB[];
extern u8 gCardSeparatorA[];

extern u8 gDeckSortCursorNextD[];
extern u8 gDeckSortCursorNextC[];
extern u8 gDeckSortCursorNextB[];
extern u8 gDeckSortCursorNextA[];
extern u8 gDeckSortCursorTileA[];
extern u8 gDeckSortCursorTileB[];

extern struct OamData gOamBuffer[];
extern u8 gCurrentPageIndex;
extern u8 gNumPages;
extern u16 gPageTileBuffers[2][2240]; //2 -> NUM_DESCRIPTION_PAGES?
extern u16 gNewButtons;
extern unsigned short gVr[];

static inline int RowPlus3 (int r) { return r + 3; }
static inline int RowPlus4 (int r) { return r + 4; }

void DrawDeckMenuCardCosts (void) {
  u8 i;
  u8 j;
  u8 r;
  int a;
  int b;
  for (i = 0; i < 5; i++) {
    r = 0;
    if (i > 1) {
      r = 2;
      if (i == 2)
        r = 1;
    }
    SetCardInfo(GetSelectedCardWithOffset(i));
    if (gCardInfo.id) {
      gVr[(i * 3 + (a = r + 3)) * 32 + 0x7C14] = 0x5000;
      gVr[(i * 3 + a) * 32 + 0x7C15] = 0x5004;
      gVr[(i * 3 + a) * 32 + 0x7C16] = 0x5005;
      gVr[(i * 3 + a) * 32 + 0x7C17] = 0x5006;
      gVr[(i * 3 + a) * 32 + 0x7C18] = 0x5007;
      gVr[(i * 3 + a) * 32 + 0x7C19] = 0x5008;
      gVr[(i * 3 + (b = r + 4)) * 32 + 0x7C14] = 0x5000;
      ConvertU16ToDigitBuffer(gCardInfo.cost, DIGIT_FLAG_NONE);
      for (j = 0; j < 5; j++) {
        gVr[(0x7C15 + j) + (i * 3 + b) * 32] = gDigitBufferU16[j] + 0x5009;
      }
    } else {
      for (j = 0; j < 6; j++)
        gVr[(0x7C14 + j) + (i * 3 + RowPlus3(r)) * 32] = 0x5000;
      for (j = 0; j < 6; j++)
        gVr[(0x7C14 + j) + (i * 3 + RowPlus4(r)) * 32] = 0x5000;
    }
  }
}

void UpdateDeckSortModeIndicatorTiles (u8 arg0) {
  gVr[0xB838 / 2] = 0x5002 + arg0 * 4;
  gVr[0xB83A / 2] = 0x5003 + arg0 * 4;
  gVr[0xB878 / 2] = 0x5004 + arg0 * 4;
  gVr[0xB87A / 2] = 0x5005 + arg0 * 4;
}

void RefreshDeckMenuDisplay (u8 arg0) {
  switch (arg0) {
    case 0:
      RefreshScrollbarAndCursorGraphics(0);
      break;
    case 2:
      LoadDeckMenuBackgroundGfx();
      DrawDeckMenuCardList();
      DrawDeckCardsByDisplayMode();
      UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortMode);
      RefreshScrollbarAndCursorGraphics(1);
      break;
    case 3:
      DrawDeckMenuCardList();
    case 4:
      DrawDeckCardsByDisplayMode();
    case 5:
      RefreshScrollbarAndCursorGraphics(3);
      break;
    case 6:
    case 7:
      DrawDeckMenuCardList();
      DrawDeckCardsByDisplayMode();
      UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortMode);
      RefreshScrollbarAndCursorGraphics(3);
      break;
  }
}

void WriteCardIdDigitsToTilemap (u16 cardId, u16* arg1) {
  u8 i;
  if (cardId != CARD_NONE) {
    for (i = 0; i < 4; i++) {
      ConvertU16ToDigitBuffer(cardId, DIGIT_FLAG_ALIGN_LEFT);
      *arg1++ = gDigitBufferU16[i] + 0x5009;
    }
  }
  else {
    for (i = 0; i < 4; i++)
      *arg1++ = 0x5013;
  }
}

void WriteCardLevelTiles (u8 arg0, u16* arg1) {
  u8 i;
  for (i = 0; i < 12; i++)
    arg1[-i] = 0x5000;
  for (i = 0; i < arg0; i++)
    arg1[-i] = 0x5001;
}

void DrawDeckCardsByDisplayMode (void) {
  switch (GetDeckMenuDisplayMode()) {
    case 1:
      DrawDeckCardAtkDefDigits();
      break;
    case 2:
      DrawDeckCardAttributeTypeIcons();
      break;
    case 3:
      DrawDeckMenuCardCosts();
      break;
    case 0:
    default:
      FillBlankDeckCardDetailTiles();
      break;
  }
}

u8 IsCardWithinDeckQuantityLimit (u16 cardId) {
  u8 qty = GetDeckCardQty(cardId);
#if MOD_NO_BAN_LIST
  if (MOD_ON(NO_BAN_LIST))
    return 1;
#endif
  if (IsCardIdInTerminatedList(cardId, gTerminatedCardListB) == 1) {
    if (qty)
      return 0;
    return 1;
  }
  if (IsCardIdInTerminatedList(cardId, gTerminatedCardListA) == 1) {
    if (qty > 1)
      return 0;
    return 1;
  }
  if (qty > 2)
    return 0;
  return 1;
}

u8 IsCardIdInTerminatedList (u16 cardId, u16* arg1) {
  u16 i;
  for (i = 0; arg1[i]; i++)
    if (arg1[i] == cardId)
      return 1;
  return 0;
}

void RunDeckSortingMenu (void) {
  unsigned keepProcessing;
  gDeckMenu.sortCursorState = gDeckMenu.sortMode;
  LoadDeckSortSubmenuBackground();
  SetDeckSortCursorOam();
  LoadCharblock1();
  PlayMusic(SFX_SELECT);
  SetVBlankCallback(EnableDeckSortDisplayInVBlank);
  WaitForVBlank();
  keepProcessing = 1;
  while (keepProcessing == 1) {
    switch (ProcessInputDeckSubmenus()) {
      case 0x40:
        MoveDeckSortCursorUp();
        break;
      case 0x80:
        MoveDeckSortCursorDown();
        break;
      case 0x20:
        MoveDeckSortCursorLeft();
        break;
      case 0x10:
        MoveDeckSortCursorRight();
        break;
      case 1:
        ConfirmDeckSortSelection();
        keepProcessing = 0;
        break;
      case 2:
      case 8:
        PlayMusic(SFX_CANCEL);
        keepProcessing = 0;
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
  ClearDeckSortCursorOam();
}

void MoveDeckSortCursorUp (void) {
  gDeckMenu.sortCursorState = gDeckSortCursorNextD[gDeckMenu.sortCursorState];
  if (gDeckMenu.sortCursorState < 10)
    UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortCursorState);
  else
    UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortMode);
  SetDeckSortCursorOam();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void MoveDeckSortCursorDown (void) {
  gDeckMenu.sortCursorState = gDeckSortCursorNextC[gDeckMenu.sortCursorState];
  if (gDeckMenu.sortCursorState < 10)
    UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortCursorState);
  else
    UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortMode);
  SetDeckSortCursorOam();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void MoveDeckSortCursorLeft (void) {
  gDeckMenu.sortCursorState = gDeckSortCursorNextB[gDeckMenu.sortCursorState];
  if (gDeckMenu.sortCursorState < 10)
    UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortCursorState);
  else
    UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortMode);
  SetDeckSortCursorOam();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void MoveDeckSortCursorRight (void) {
  gDeckMenu.sortCursorState = gDeckSortCursorNextA[gDeckMenu.sortCursorState];
  if (gDeckMenu.sortCursorState < 10)
    UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortCursorState);
  else
    UpdateDeckSortModeIndicatorTiles(gDeckMenu.sortMode);
  SetDeckSortCursorOam();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
}

void ConfirmDeckSortSelection (void) {
  PlayMusic(SFX_SELECT);
  if (gDeckMenu.sortCursorState < 10) {
    gDeckMenu.sortMode = gDeckMenu.sortCursorState;
    DeckMenuSortBy(gDeckMenu.sortMode);
  }
}

void SetDeckSortCursorOam (void) {
  u32* oam = (u32*)&gOamBuffer[6];
  oam[0] = gDeckSortCursorTileA[gDeckMenu.sortCursorState] | gDeckSortCursorTileB[gDeckMenu.sortCursorState] << 16 | 0x40000000;
  oam[1] = 0xC120;
  oam[2] = gDeckSortCursorTileA[gDeckMenu.sortCursorState] | gDeckSortCursorTileB[gDeckMenu.sortCursorState] << 16 | 0x40000800;
  oam[3] = 0x120;
}

void ClearDeckSortCursorOam (void) {
  u32* oam = (u32*)&gOamBuffer[6];
  oam[0] = 0;
  oam[1] = 0;
  oam[2] = 0;
  oam[3] = 0;
}

void EnableDeckSortDisplayInVBlank (void) {
  LoadOam();
  REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_OBJWIN_ON;
  REG_BLDALPHA = 6;
  REG_BLDY = 10;
  REG_BLDCNT |= 8;
}

void InitDeckMenuWindowAndBackgrounds (void) {
  DisableDisplay();
  // SetDeckMenuWindowAndBlendRegisters inline?
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x18;
  REG_WIN1H = 0x3D4;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x103F;
  REG_BLDCNT = 0x28D2;
  REG_BLDALPHA = 0x10;
  REG_BLDY = 4;
  REG_BG0CNT = 0xF04;
  REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(31);
  REG_BG2CNT = 0x170A;
  REG_BG3CNT = 0x703;
  gBG0VOFS = 0;
  gBG0HOFS = 0;
  gBG1VOFS = 0xF8;
  gBG1HOFS = 0;
  gBG2VOFS = 0xFD;
  gBG2HOFS = 4;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LoadBgOffsets();
}

void SetDeckMenuVBlankCallbackForMode (u8 arg0) {
  switch (arg0) {
    case 0:
      break;
    case 1:
      SetVBlankCallback(InitDeckMenuWindowAndBackgrounds);
      break;
    case 2:
      SetVBlankCallback(DeckMenuVBlankCallbackMode2Empty);
      break;
    case 3:
      SetVBlankCallback(LoadOamPalettesAndEnableDeckMenuDisplayInVBlank);
      break;
    case 4:
      SetVBlankCallback(DeckMenuVBlankCallbackMode4Empty);
      break;
    case 6:
      SetVBlankCallback(DeckMenuVBlankCallbackMode6Empty);
      break;
    case 5:
      SetVBlankCallback(DeckMenuVBlankCallbackMode5Empty);
      break;
    case 7:
      SetVBlankCallback(ApplyDeckMenuWindowAndLoadOamInVBlank);
      break;
    case 8:
      SetVBlankCallback(LoadOamAndPalettesForDeckMenuInVBlank);
      break;
    case 9:
      SetVBlankCallback(LoadOamPalettesAndApplyDeckWindowInVBlank);
      break;

  }
  WaitForVBlank();
}

void DeckMenuVBlankCallbackMode2Empty (void) {
}

void LoadOamPalettesAndEnableDeckMenuDisplayInVBlank (void) {
  LoadOam();
  LoadPalettes();
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
}

void DeckMenuVBlankCallbackMode4Empty (void) {
}

void DeckMenuVBlankCallbackMode6Empty (void) {
}

void DeckMenuVBlankCallbackMode5Empty (void) {
}

void ApplyDeckMenuWindowAndLoadOamInVBlank (void) {
  SetDeckMenuWindowAndBlendRegisters();
  REG_DISPCNT |= DISPCNT_WIN1_ON;
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  LoadOam();
}

void LoadOamAndPalettesForDeckMenuInVBlank (void) {
  LoadOam();
  LoadPalettes();
}

void LoadOamPalettesAndApplyDeckWindowInVBlank (void) {
  LoadOam();
  LoadPalettes();
  SetDeckMenuWindowAndBlendRegisters();
  REG_DISPCNT |= DISPCNT_WIN1_ON;
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
}

void EmptyFunc_801F5EC (void) {
}

void LoadVRAMForDeckMenu (void) {
  LoadVRAM();
}

void RefreshDeckMenuGraphicsAfterCursorMove (void) {
  LoadCharblock3();
  LoadCharblock4();
  LoadPalettes();
  LoadOam();
}

void LoadCharblocks234AndPalettesForDeckMenu (void) {
  LoadCharblock3();
  LoadCharblock4();
  LoadPalettes();
  LoadCharblock2();
}

void EmptyFunc_801F62C (void) {
}

void ReloadDeckCharblocksAfterSortToggle (void) {
  LoadCharblock2();
  LoadCharblock3();
  LoadCharblock4();
}

void ReloadDeckCharblocksAfterSortMenu (void) {
  LoadCharblock2();
  LoadCharblock3();
  LoadCharblock4();
}

void SetDeckMenuWindowAndBlendRegisters (void) {
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x18;
  REG_WIN1H = 0x3D4;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x103F;
  REG_BLDCNT = 0x28D2;
  REG_BLDALPHA = 0x10;
  REG_BLDY = 4;
}

void ShowCardDetailView (void) {
  u8 i;
  u8 j;
  const u8 *text;
  u8 *separator;
  u8 buffer[144];
#if MOD_CARD_DETAIL_NAV
render:
#endif
  for (i = 0; i < 2; i++)
    CpuFastFill16(0, gPageTileBuffers[i], 4480);
  text = gCardInfo.description;
  text += 2;
  text = GetCurrentLanguageString(text);
#if MOD_NARROW_FONT
  if (MOD_ON(NARROW_FONT)) {
    gNumPages = NarrowDescriptionPrepare(text);
    NarrowDescriptionRender(gPageTileBuffers[0], 0, gNumPages);
  }
  else
#endif
  if (*text == '^') {
    text++;
    switch (*text) {
      case '2':
        gNumPages = 2;
        break;
      case '3':
        gNumPages = 3;
        break;
      case '4':
        gNumPages = 4;
        break;
      case '5':
        gNumPages = 5;
        break;
      case '6':
        gNumPages = 6;
        break;
      case '7':
        gNumPages = 7;
        break;
      case '8':
        gNumPages = 8;
        break;
      case '9':
        gNumPages = 9;
        break;
      default:
        gNumPages = 1;
        break;
    }
    text++;
    for (gCurrentPageIndex = 0; gCurrentPageIndex < gNumPages; gCurrentPageIndex++) {
      for (i = 0, j = 0; *text != '^';) {
        buffer[i] = *text;
        if (*text > 127) {
          i++;
          text++;
          buffer[i] = *text;
        }
        i++;
        text++;
        j++;
        if (j == 12) {
          buffer[i] = ' ';
          i++;
          if (gCurrentPageIndex) {
            separator = gCardSeparatorB;
            buffer[i] = separator[0];
            i++;
            buffer[i] = separator[1];
          }
          else {
            buffer[i] = ' ';
          }
          i++;
          j += 2;
        }
      }
      if (gCurrentPageIndex >= gNumPages - 1) {
        while (j < 70) {
          buffer[i] = ' ';
          i++;
          j++;
        }
      }
      else {
        while (j < 69) {
          buffer[i] = ' ';
          i++;
          j++;
        }
        separator = gCardSeparatorA;
        buffer[i] = separator[0];
        i++;
        buffer[i] = separator[1];
        i++;
      }
      buffer[i] = 0;
      CopyStringTilesToVRAMBuffer(gPageTileBuffers[gCurrentPageIndex], buffer, 0x901);
      text++;
    }
  }
  else {
    for (i = 0, j = 0; *text && *text != '$';) {
      buffer[i] = *text;
      if (*text > 127) {
        i++;
        text++;
        buffer[i] = *text;
      }
      i++;
      text++;
      j++;
      if (j == 12) {
        buffer[i] = ' ';
        i++;
        buffer[i] = ' ';
        i++;
      }
    }
    buffer[i] = 0;
    CopyStringTilesToVRAMBuffer(gPageTileBuffers[0], buffer, 0x901);
    gNumPages = 0;
  }
  gCurrentPageIndex = 0;
  ClearBackgroundCbbsForCardDetailView();
  LoadCardDetailScreenGraphics(gPageTileBuffers[gCurrentPageIndex]);
#if MOD_BIG_CARD_ART_PALETTE_EXTENSION
  ApplyCardDetailPaletteExtension();
#endif
#if MOD_NARROW_FONT
  if (MOD_ON(NARROW_FONT))
    NarrowFontApplyDescriptionTilemap();
#endif
  InitCardDetailViewBlendAndOffsets();
  SetVBlankCallback(SetupCardDetailBackgroundRegistersInVBlank);
  WaitForVBlank();
  LoadBgVRAMForCardDetailView();
  SetVBlankCallback(LoadPalettesAndEnableCardDetailBackgroundsInVBlank);
  WaitForVBlank();
  while (1) {
    if (gNewButtons & DPAD_UP && gNumPages > 1 && gCurrentPageIndex) {
      gCurrentPageIndex--;
      PlayMusic(SFX_MOVE_CURSOR);
#if MOD_NARROW_FONT
      if (MOD_ON(NARROW_FONT)) {
        NarrowDescriptionRender(gPageTileBuffers[0], gCurrentPageIndex, gNumPages);
        CopyCardDescriptionTilesToVram(gPageTileBuffers[0]);
      }
      else
#endif
      CopyCardDescriptionTilesToVram(gPageTileBuffers[gCurrentPageIndex]);
      LoadCharblock1();
    }
    if (gNewButtons & DPAD_DOWN && gNumPages > 1 && gCurrentPageIndex < gNumPages - 1) {
      gCurrentPageIndex++;
      PlayMusic(SFX_MOVE_CURSOR);
#if MOD_NARROW_FONT
      if (MOD_ON(NARROW_FONT)) {
        NarrowDescriptionRender(gPageTileBuffers[0], gCurrentPageIndex, gNumPages);
        CopyCardDescriptionTilesToVram(gPageTileBuffers[0]);
      }
      else
#endif
      CopyCardDescriptionTilesToVram(gPageTileBuffers[gCurrentPageIndex]);
      LoadCharblock1();
    }
#if MOD_CARD_DETAIL_NAV
    if (MOD_ON(CARD_DETAIL_NAV) && StepCardDetailNav()) {
      PlayMusic(SFX_MOVE_CURSOR);
      ClearBackgroundCbbsForCardDetailView();
      goto render;
    }
#endif
    if (gNewButtons & B_BUTTON || gNewButtons & A_BUTTON)
      break;
    WaitForVBlank();
  }
  PlayMusic(SFX_CANCEL);
  ClearBackgroundCbbsForCardDetailView();
}

void InitCardDetailViewBlendAndOffsets (void) {
  gBLDCNT = 0;
  gBLDALPHA = 0;
  gBLDY = 0;
  gBG1VOFS = 506;
  gBG1HOFS = 0;
  gBG2VOFS = 511;
  gBG2HOFS = 0;
  gBG3VOFS = 0;
  gBG3HOFS = 4;
}

void SetupCardDetailBackgroundRegistersInVBlank (void) {
  DisableDisplay();
  REG_BG1CNT = 0x1D81;
  REG_BG2CNT = 0x1E06;
  REG_BG3CNT = 0x1F0B;
  LoadBlendingRegs();
  LoadBgOffsets();
}

void LoadPalettesAndEnableCardDetailBackgroundsInVBlank (void) {
  LoadPalettes();
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON;
}

void ClearBackgroundCbbsForCardDetailView (void) {
  ClearBackgroundCbbs();
}

void LoadBgVRAMForCardDetailView (void) {
  LoadBgVRAM();
}

void ClearPointedByteToZero (u8* arg0) {
  WriteByteThroughPointer(arg0, 0);
}

void WriteByteThroughPointer (u8* arg0, u8 arg1) {
  *arg0 = arg1;
}

u8 ReadByteThroughPointer (u8* arg0) {
  return *arg0;
}



//split?

extern struct Duelist* gDuelistTable[];
void IncreaseDeckCapacity(u32);
static void AddRewardCardToTrunk (void);
void AddCardDropsToShop (void);
void AddMoneyFromDuelVictory (void);
void DisplayMoneyRewardText (void);
int GetCardsDrawn (u8 arg0);
u16 RandRangeU16 (u16, u16);
u16 PickRandomAnteCardDrop (void);
void AddCardQtyToShop2 (u16, u8);
u16 PickRandomShopCardDrop (void);




void HandleWin (void) {
  struct DuelText duelText;
#if MOD_DEBUG_MENU
  if (IsPuzzleDuel()) {
    PuzzleWon();
    return;
  }
#endif
  gDuelData.capacityYield = gDuelistTable[gDuelData.opponent]->capacityYield;
#if MOD_CUSTOM_DECKS
  if (MOD_ON(CUSTOM_DECKS)) {
    const CustomDuelRewardEntry *entry = CustomDecks_GetPendingCardShopDuelRewardEntry();

    if (entry != NULL)
      gDuelData.capacityYield = entry->capacityYield;
  }
#endif
#if MOD_BIGGER_WIN_REWARDS
  if (MOD_ON(BIGGER_WIN_REWARDS)) {
    if (gDuelData.capacityYield == 1)
      gDuelData.capacityYield = MOD_REPEATABLE_CAPACITY_REWARD;
    else if (gDuelData.capacityYield == 3)
      gDuelData.capacityYield = MOD_STORY_CAPACITY_REWARD;
    if (gDuelLifePoints[DUEL_OPPONENT])
      gDuelData.capacityYield *= MOD_ALTERNATE_WIN_MULTIPLIER;
  }
#endif
  IncreaseDeckCapacity(gDuelData.capacityYield);
  AddRewardCardToTrunk();
  AddCardDropsToShop();
  AddMoneyFromDuelVictory();
#if MOD_BIGGER_WIN_REWARDS
  if (MOD_ON(BIGGER_WIN_REWARDS) && gDuelLifePoints[DUEL_OPPONENT]) {
    AddMoney(gDuelData.moneyReward * (MOD_ALTERNATE_WIN_MULTIPLIER - 1));
    gDuelData.moneyReward *= MOD_ALTERNATE_WIN_MULTIPLIER;
  }
#endif
  if (!gDuelLifePoints[DUEL_OPPONENT]) {
    FadeOutMusic(4);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_OPPONENT_OUT_OF_LP;
    DisplayDuelText(&duelText);
  }
  else if (NumCardsInDeck(1) < GetCardsDrawn(1)) {
    FadeOutMusic(4);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_OPPONENT_DECK_OUT;
    DisplayDuelText(&duelText);
  }
  if (gDuelData.isDuelOver) {
    u8 i;
    PlayMusic(gDuelData.winMusic);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_DUEL_VICTORY;
    DisplayDuelText(&duelText);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_CAPACITY_INCREASED;
    duelText.rewardAmount = gDuelData.capacityYield;
    DisplayDuelText(&duelText);
    DisplayMoneyRewardText();
#if MOD_SHOP_DROP_TEXT
    if (MOD_ON(SHOP_DROP_TEXT))
      DisplayShopDropText();
#endif
    for (i = 0; i < 10; i++) {
      if (!gDuelData.rewardCards[i])
        break;
      ResetDuelTextData(&duelText);
      duelText.textId = DUEL_TEXT_CARD_OBTAINED;
      duelText.cardId = gDuelData.rewardCards[i];
      DisplayDuelText(&duelText);
      SetCardInfo(gDuelData.rewardCards[i]);
      ShowCardDetailView();
    }
  }
  if (gDuelType == DUEL_TYPE_INGAME)
    CapLifePointsAfterDuel();
#if MOD_CUSTOM_DECKS
  CustomDecks_ClearPendingCardShopDuel();
#endif
}

void HandleLoss (void) {
  struct DuelText duelText;
  if (gAnte != CARD_NONE)
    RemoveCardQtyFromTrunk(gAnte, 1);
  if (!gDuelLifePoints[DUEL_PLAYER]) {
    FadeOutMusic(4);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_PLAYER_OUT_OF_LP;
    DisplayDuelText(&duelText);
  }
  else if (NumCardsInDeck(0) < GetCardsDrawn(0)) {
    FadeOutMusic(4);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_PLAYER_DECK_OUT;
    DisplayDuelText(&duelText);
  }
  if (gDuelData.isDuelOver) {
    PlayMusic(gDuelData.lossMusic);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_DUEL_LOSS;
    DisplayDuelText(&duelText);
  }
}

void AddMoneyFromDuelVictory (void) {
  u64 temp;
  switch (gDuelistTable[gDuelData.opponent]->moneyRewardExponent) {
    case 1:
      temp = 10;
      break;
    case 2:
      temp = 100;
      break;
    case 3:
      temp = 1000;
      break;
    case 4:
      temp = 10000;
      break;
    case 5:
      temp = 100000;
      break;
    case 6:
      temp = 1000000;
      break;
    case 7:
      temp = 10000000;
      break;
    case 8:
      temp = 100000000;
      break;
    case 9:
      temp = 1000000000;
      break;
    case 10:
      temp = 10000000000;
      break;
    case 11:
      temp = 100000000000;
      break;
    case 12:
      temp = 1000000000000;
      break;
    case 13:
      temp = 10000000000000;
      break;
    case 14:
      temp = 100000000000000;
      break;
    case 15:
      temp = 1000000000000000;
      break;
    case 0:
    default:
      temp = 1;
      break;
  }
#if MOD_CUSTOM_DECKS
  if (MOD_ON(CUSTOM_DECKS)) {
    const CustomDuelRewardEntry *entry = CustomDecks_GetPendingCardShopDuelRewardEntry();

    if (entry != NULL) {
      gDuelData.moneyReward = RandRangeU16(entry->minDomino, entry->maxDomino) * temp;
      AddMoney(gDuelData.moneyReward);
      return;
    }
  }
#endif
  gDuelData.moneyReward = RandRangeU16(gDuelistTable[gDuelData.opponent]->minDomino, gDuelistTable[gDuelData.opponent]->maxDomino) * temp;
  AddMoney(gDuelData.moneyReward);
}

void DisplayMoneyRewardText (void) {
  struct DuelText duelText;
  ResetDuelTextData(&duelText);
  if (!gDuelData.moneyReward) {
    duelText.textId = DUEL_TEXT_NO_MONEY_OBTAINED;
    duelText.rewardAmount = gDuelData.moneyReward;
  }
  else if (gDuelData.moneyReward <= 9999) {
    duelText.textId = DUEL_TEXT_MONEY_OBTAINED;
    duelText.rewardAmount = gDuelData.moneyReward;
  }
  else if (gDuelData.moneyReward <= 99999999) {
    duelText.textId = DUEL_TEXT_ABOUT_DOMINO_OBTAINED;
    duelText.rewardAmount = gDuelData.moneyReward / 10000;
  }
  else if (gDuelData.moneyReward <= 999999999999) {
    duelText.textId = DUEL_TEXT_ABOUT_MILLION_OBTAINED;
    duelText.rewardAmount = gDuelData.moneyReward / 100000000;
  }
  else {
    duelText.textId = DUEL_TEXT_ABOUT_BILLION_OBTAINED;
    duelText.rewardAmount = gDuelData.moneyReward / 1000000000000;
  }
  DisplayDuelText(&duelText);
}

// TODO: DuelHandleOutcome/HandleDuelOutcome (same for HandleWin and Loss funcs)
void HandleOutcome (void) {
  if (gDuelData.winner == DUEL_WINNER_PLAYER)
    HandleWin();
  else
    HandleLoss();
}

static void AddRewardCardToTrunk (void) {
  u8 i;
  if (gAnte == CARD_NONE)
    return;
  for (i = 0; i < 10 && i < gDuelData.numRewardCards; i++) {
    gDuelData.rewardCards[i] = PickRandomAnteCardDrop();
    AddCardQtyToTrunk(gDuelData.rewardCards[i], 1);
  }
}

u16 PickRandomAnteCardDrop (void) {
  u16 random;
  struct CardDrop* cardDrops;
#if MOD_CUSTOM_DECKS
  if (MOD_ON(CUSTOM_DECKS)) {
    const CustomDuelRewardEntry *entry = CustomDecks_GetPendingCardShopDuelRewardEntry();

    if (entry != NULL) {
      const u16 *drops = IsNormalAnte(gAnte) == TRUE ? entry->normalDrops : entry->lowDrops;
      unsigned count = IsNormalAnte(gAnte) == TRUE ? entry->normalDropCount : entry->lowDropCount;

      return drops[RandRangeU16(1, count) - 1];
    }
  }
#endif
  if (IsNormalAnte(gAnte) == TRUE)
    cardDrops = gDuelData.duelist.goodDrops;
  else
    cardDrops = gDuelData.duelist.badDrops;
  random = RandRangeU16(0, 2047);
  while (cardDrops->card != CARD_NONE && random > cardDrops->chance)
    cardDrops++;
  return cardDrops->card;
}

void AddCardDropsToShop (void) {
  unsigned i;
  //TOOD: make define for the 3?
  for (i = 0; i < 3; i++) {
#if MOD_SHOP_DROP_TEXT
    u16 cardId = PickRandomShopCardDrop();

    AddRecordedCardDrop(i, cardId);
    AddCardQtyToShop2(cardId, 1);
#else
    AddCardQtyToShop2(PickRandomShopCardDrop(), 1);
#endif
  }
}

// TODO: is >= problematic here?
u16 PickRandomShopCardDrop (void) {
  struct CardDrop* cardDrops = gDuelData.duelist.shopCards;
  u16 random = RandRangeU16(0, 29999);
  while (cardDrops->card != CARD_NONE && random >= cardDrops->chance)
    cardDrops++;
  return cardDrops->card;
}
