#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "ui_mods.h"

static unsigned char sA_SubmenuCursorState;

static unsigned short ProcessInput (void);
static void DeckMenuDefaultSort (void);
static void InitDeckMenuDisplay (void);
static void RefreshDeckMenuAfterMoveUp (void);
static void RefreshDeckMenuAfterMoveDown (void);
static void ToggleDeckDisplayModeAndRefresh (void);
static void ToggleDeckSortModeAndRefresh (void);
static void RefreshDeckMenuAfterMoveUp10 (void);
static void RefreshDeckMenuAfterMoveDown10 (void);
static void A_Submenu_Main (void);
static void A_Submenu_MoveUp (void);
static void A_Submenu_MoveDown (void);
static void ShowCardDetailsFromDeckASubmenu (void);
static void MoveSelectedCardToTrunkAndRefreshDeckMenu (void);
static void UpdateDeckASubmenuCursorOam (void);
static void HideDeckASubmenuCursorOam (void);
static void VBlankCbDeckASubmenu (void);

enum Deck_A_SubmenuOptions {
  DECK_MENU_CURSOR_DETAILS,
  DECK_MENU_CURSOR_MOVE_TO_TRUNK
};

static CONST_DATA enum Deck_A_SubmenuOptions gDeckSubmenuCursorB[] = {
  [DECK_MENU_CURSOR_DETAILS] = DECK_MENU_CURSOR_DETAILS,
  [DECK_MENU_CURSOR_MOVE_TO_TRUNK] = DECK_MENU_CURSOR_DETAILS
};

static CONST_DATA enum Deck_A_SubmenuOptions gDeckSubmenuCursorA[] = {
  [DECK_MENU_CURSOR_DETAILS] = DECK_MENU_CURSOR_MOVE_TO_TRUNK,
  [DECK_MENU_CURSOR_MOVE_TO_TRUNK] = DECK_MENU_CURSOR_MOVE_TO_TRUNK
};

//cursor y pos
static CONST_DATA unsigned char gSubmenuCursorOamB[3] = {
  [DECK_MENU_CURSOR_DETAILS] = 72,
  [DECK_MENU_CURSOR_MOVE_TO_TRUNK] = 88,
  104 //unused (probably copied from the trunk A submenu
}; 

//cursor x pos
static CONST_DATA unsigned char gSubmenuCursorOamA[3] = {
  [DECK_MENU_CURSOR_DETAILS] = 56,
  [DECK_MENU_CURSOR_MOVE_TO_TRUNK] = 56,
  56 //unused (probably copied from the trunk A submenu
};

static CONST_DATA unsigned char sFiller_E00ADE[2] = {0};

//TODO: use enum
static CONST_DATA unsigned char gCardSortModeTableC[] = {
  0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x37,
  0, 0//filler bytes? does this suggest a file split?
}; 

//TODO: use sorting enum
CONST_DATA unsigned char gDeckSortCursorNextD[] = {
  10, 10, 0, 1, 2, 3, 4, 5, 6, 7, 8
};

CONST_DATA unsigned char gDeckSortCursorNextC[] = {
  2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 0
};

CONST_DATA unsigned char gDeckSortCursorNextB[] = {
  1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 10
};

CONST_DATA unsigned char gDeckSortCursorNextA[] = {
  1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 10
};

//y pos
CONST_DATA unsigned char gDeckSortCursorTileA[] = {
  0x30, 0x30, 0x40, 0x40, 0x50, 0x50, 0x60, 0x60, 0x70, 0x70, 0x88
};

//x pos
CONST_DATA unsigned char gDeckSortCursorTileB[] = {
  0x10, 0x70, 0x10, 0x70, 0x10, 0x70, 0x10, 0x70, 0x10, 0x70, 0x10
};


unsigned IsPlayerDeckNonempty (void);
void RefreshDeckMenuGraphicsAfterCursorMove (void);
void SetDeckMenuVBlankCallbackForMode (unsigned char);
void RunDeckSortingMenu (void);
void RefreshDeckMenuDisplay (unsigned char);
void ReloadDeckCharblocksAfterSortMenu (void);
void ReloadDeckCharblocksAfterSortToggle (void);
void EmptyFunc_801F62C (void);
void RunPlayerDeckTask (unsigned char);
void RunTrunkTask (unsigned char);
void EmptyFunc_801F5EC (void);
void UpdateFilteredInput_NoRepeat (void);
unsigned char GetPlayerDeckSize (void);
void DeckMenuSort (void);
void LoadVRAMForDeckMenu (void);
void ToggleDeckSortMode (void);
void LoadDeckASubmenuBackground (void);
void TryMovePosDownByAmount (unsigned char);
void TryMovePosUpByAmount (unsigned char);
void ToggleDeckDisplayMode (void);
void EmptyFunc_801DCEC (void);
unsigned char DecreaseDeckCardCount (unsigned char);
extern unsigned short gStarterDeck[];

void LoadCharblocks234AndPalettesForDeckMenu (void);
unsigned short GetSelectedCardWithOffset (unsigned char);

extern unsigned short gNewButtons;
extern unsigned short gFilteredInput;
extern unsigned short gPressedButtons;
extern unsigned short gRepeatedOrNewButtons;

extern unsigned short gOamBuffer[];

extern unsigned short gDeckMenuCardBuffer[];
extern unsigned short gDeckMenuCardSource[];


void DeckMenuMain (void) {
  unsigned keepProcessing = 1;
  if ((unsigned char)IsPlayerDeckNonempty() != 1)
    return;
  DeckMenuDefaultSort();
  InitDeckMenuDisplay();
  while (keepProcessing) {
    switch (ProcessInput()) {
      case DPAD_UP:
        RefreshDeckMenuAfterMoveUp();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case DPAD_UP | R_BUTTON:
        RefreshDeckMenuAfterMoveUp10();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case DPAD_DOWN:
        RefreshDeckMenuAfterMoveDown();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case DPAD_DOWN | R_BUTTON:
        RefreshDeckMenuAfterMoveDown10();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case L_BUTTON:
        ToggleDeckDisplayModeAndRefresh();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case NEW_A_BUTTON:
        A_Submenu_Main();
        SetDeckMenuVBlankCallbackForMode(7);
        break;
      case NEW_B_BUTTON:
        keepProcessing = 0;
        PlayMusic(SFX_CANCEL);
        break;
      case NEW_START_BUTTON:
        RunDeckSortingMenu();
        RefreshDeckMenuDisplay(7);
        SetDeckMenuVBlankCallbackForMode(9);
        ReloadDeckCharblocksAfterSortMenu();
        break;
      case NEW_SELECT_BUTTON:
        ToggleDeckSortModeAndRefresh();
        RefreshDeckMenuDisplay(6);
        PlayMusic(SFX_SELECT);
        SetDeckMenuVBlankCallbackForMode(8);
        ReloadDeckCharblocksAfterSortToggle();
        break;
      case 0:
      default:
        RefreshDeckMenuDisplay(5);
        EmptyFunc_801F62C();
        SetDeckMenuVBlankCallbackForMode(5);
        break;
    }
    if (!(unsigned char)IsPlayerDeckNonempty())
      keepProcessing = 0;
  }
  RunPlayerDeckTask(8);
  RefreshDeckMenuDisplay(1);
  RunTrunkTask(9);
  EmptyFunc_801F5EC();
  SetDeckMenuVBlankCallbackForMode(2);
}

#if MOD_DECK_VIEWER || MOD_SHOP_PACKS
/* The deck screen over someone else's cards: sort and inspect, no moving. */
static void ShowViewedCardDetails (void) {
  SetCardInfo(GetSelectedCardWithOffset(2));
  PlayMusic(SFX_SELECT);
#if MOD_CARD_DETAIL_NAV
  gCardDetailNav = CARD_NAV_DECK;
#endif
  ShowCardDetailView();
#if MOD_CARD_DETAIL_NAV
  gCardDetailNav = CARD_NAV_NONE;
#endif
  RefreshDeckMenuDisplay(0);
  RefreshDeckMenuDisplay(2);
  SetDeckMenuVBlankCallbackForMode(1);
  LoadVRAMForDeckMenu();
  SetDeckMenuVBlankCallbackForMode(3);
}

void DeckMenuMainReadOnly (void) {
  unsigned keepProcessing = 1;
  DeckMenuDefaultSort();
  InitDeckMenuDisplay();
  while (keepProcessing) {
    switch (ProcessInput()) {
      case DPAD_UP:
        RefreshDeckMenuAfterMoveUp();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case DPAD_UP | R_BUTTON:
        RefreshDeckMenuAfterMoveUp10();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case DPAD_DOWN:
        RefreshDeckMenuAfterMoveDown();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case DPAD_DOWN | R_BUTTON:
        RefreshDeckMenuAfterMoveDown10();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case L_BUTTON:
        ToggleDeckDisplayModeAndRefresh();
        RefreshDeckMenuGraphicsAfterCursorMove();
        SetDeckMenuVBlankCallbackForMode(4);
        break;
      case NEW_A_BUTTON:
        ShowViewedCardDetails();
        break;
      case NEW_B_BUTTON:
        keepProcessing = 0;
        PlayMusic(SFX_CANCEL);
        break;
      case NEW_START_BUTTON:
        RunDeckSortingMenu();
        RefreshDeckMenuDisplay(7);
        SetDeckMenuVBlankCallbackForMode(9);
        ReloadDeckCharblocksAfterSortMenu();
        break;
      case NEW_SELECT_BUTTON:
        ToggleDeckSortModeAndRefresh();
        RefreshDeckMenuDisplay(6);
        PlayMusic(SFX_SELECT);
        SetDeckMenuVBlankCallbackForMode(8);
        ReloadDeckCharblocksAfterSortToggle();
        break;
      default:
        RefreshDeckMenuDisplay(5);
        EmptyFunc_801F62C();
        SetDeckMenuVBlankCallbackForMode(5);
        break;
    }
  }
  RunPlayerDeckTask(8);
  RefreshDeckMenuDisplay(1);
  RunTrunkTask(9);
  EmptyFunc_801F5EC();
  SetDeckMenuVBlankCallbackForMode(2);
}
#endif

static unsigned short ProcessInput (void) {
  unsigned char i;
  unsigned short mask;
  unsigned short ret = 0;
  UpdateFilteredInput_NoRepeat();
  mask = 0x1;
  for (i = 0; i < NUM_BUTTONS; i++) {
    if (mask & gNewButtons)
      ret = mask & gNewButtons;
    mask <<= 1;
  }
  mask = 0x10;
  for (i = 0; i < 4; i++) {
    if (mask & gFilteredInput)
      ret = mask & gFilteredInput;
    mask <<= 1;
  }
  if (gFilteredInput & DPAD_UP && gPressedButtons & R_BUTTON)
    ret = NEW_DPAD_UP | R_BUTTON;
  if (gFilteredInput & DPAD_DOWN && gPressedButtons & R_BUTTON)
    ret = NEW_DPAD_DOWN | R_BUTTON;
  return ret;
}

// used for A submenu and Start (sorting) submenu
int ProcessInputDeckSubmenus (void) {
  unsigned char i;
  unsigned short mask;
  unsigned short ret = 0;
  UpdateFilteredInput_NoRepeat(); // pointless since we read gRepeatedOrNewButtons below instead of gFilteredInput -- devs should have used WithRepeat version?
  mask = 0x1;
  for (i = 0; i < NUM_BUTTONS; i++) {
    if (mask & gNewButtons)
      ret = mask & gNewButtons;
    mask <<= 1;
  }
  mask = 0x10;
  for (i = 0; i < 4; i++) {
    if (mask & gRepeatedOrNewButtons)
      ret = mask & gRepeatedOrNewButtons;
    mask <<= 1;
  }
  if (gRepeatedOrNewButtons & DPAD_UP && gPressedButtons & R_BUTTON)
    ret = REPEAT_DPAD_UP | R_BUTTON;
  if (gRepeatedOrNewButtons & DPAD_DOWN && gPressedButtons & R_BUTTON)
    ret = REPEAT_DPAD_DOWN | R_BUTTON;
  return ret;
}

unsigned IsPlayerDeckNonempty (void) {
  return GetPlayerDeckSize() != 0;
}

static void DeckMenuDefaultSort (void) {
  DeckMenuSort();
}

static void InitDeckMenuDisplay (void) {
  RefreshDeckMenuDisplay(0);
  RefreshDeckMenuDisplay(2);
  SetDeckMenuVBlankCallbackForMode(1);
  LoadVRAMForDeckMenu();
  SetDeckMenuVBlankCallbackForMode(3);
}

static void RefreshDeckMenuAfterMoveUp (void) {
  RunPlayerDeckTask(3);
  RefreshDeckMenuDisplay(3);
}

static void RefreshDeckMenuAfterMoveDown (void) {
  RunPlayerDeckTask(2);
  RefreshDeckMenuDisplay(3);
}

static void ToggleDeckDisplayModeAndRefresh (void) {
  RunPlayerDeckTask(6);
  RefreshDeckMenuDisplay(4);
}

static void ToggleDeckSortModeAndRefresh (void) {
  ToggleDeckSortMode();
  RefreshDeckMenuDisplay(6);
}

static void RefreshDeckMenuAfterMoveUp10 (void) {
  RunPlayerDeckTask(5);
  RefreshDeckMenuDisplay(3);
}

static void RefreshDeckMenuAfterMoveDown10 (void) {
  RunPlayerDeckTask(4);
  RefreshDeckMenuDisplay(3);
}

static void A_Submenu_Main (void) {
  unsigned keepProcessing;
  sA_SubmenuCursorState = 0;
  PlayMusic(SFX_SELECT);
  LoadDeckASubmenuBackground();
  UpdateDeckASubmenuCursorOam();
  LoadCharblock1();
  SetVBlankCallback(VBlankCbDeckASubmenu);
  WaitForVBlank();
  keepProcessing = 1;
  while (keepProcessing) {
    switch (ProcessInputDeckSubmenus()) {
      case REPEAT_DPAD_UP:
        A_Submenu_MoveUp();
        break;
      case REPEAT_DPAD_DOWN:
        A_Submenu_MoveDown();
        break;
      case NEW_A_BUTTON:
        switch (sA_SubmenuCursorState) {
          case 0:
            ShowCardDetailsFromDeckASubmenu();
            break;
          case 1:
            MoveSelectedCardToTrunkAndRefreshDeckMenu();
            keepProcessing = 0;
            break;
        }
        break;
      case NEW_B_BUTTON:
        keepProcessing = 0;
        PlayMusic(SFX_CANCEL);
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
  HideDeckASubmenuCursorOam();
}

static void A_Submenu_MoveUp (void) {
  sA_SubmenuCursorState = gDeckSubmenuCursorB[sA_SubmenuCursorState];
  UpdateDeckASubmenuCursorOam();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

static void A_Submenu_MoveDown (void) {
  sA_SubmenuCursorState = gDeckSubmenuCursorA[sA_SubmenuCursorState];
  UpdateDeckASubmenuCursorOam();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

static void ShowCardDetailsFromDeckASubmenu (void) {
  SetCardInfo(GetSelectedCardWithOffset(2));
  PlayMusic(SFX_SELECT);
#if MOD_CARD_DETAIL_NAV
  gCardDetailNav = CARD_NAV_DECK;
#endif
  ShowCardDetailView();
#if MOD_CARD_DETAIL_NAV
  gCardDetailNav = CARD_NAV_NONE;
#endif
  RefreshDeckMenuDisplay(0);
  RefreshDeckMenuDisplay(2);
  SetDeckMenuVBlankCallbackForMode(1);
  LoadVRAMForDeckMenu();
  LoadDeckASubmenuBackground();
  UpdateDeckASubmenuCursorOam();
  SetVBlankCallback(VBlankCbDeckASubmenu);
  WaitForVBlank();
  LoadCharblock1();
}

static void MoveSelectedCardToTrunkAndRefreshDeckMenu (void) {
  RunPlayerDeckTask(7);
  RefreshDeckMenuDisplay(3);
  LoadCharblocks234AndPalettesForDeckMenu();
  SetDeckMenuVBlankCallbackForMode(6);
}

static void UpdateDeckASubmenuCursorOam (void) {
  unsigned *oam = (unsigned*)&gOamBuffer[6 * 4];
  oam[0] = gSubmenuCursorOamB[sA_SubmenuCursorState] |
           gSubmenuCursorOamA[sA_SubmenuCursorState] << 16 | 0x40000000;
  oam[1] = 0xC120;
  oam[2] = gSubmenuCursorOamB[sA_SubmenuCursorState] |
           gSubmenuCursorOamA[sA_SubmenuCursorState] << 16 | 0x40000800;
  oam[3] = 0x120;
}

static void HideDeckASubmenuCursorOam (void) {
  unsigned *oam = (unsigned*)&gOamBuffer[6 * 4];
  oam[0] = 0;
  oam[1] = 0;
  oam[2] = 0;
  oam[3] = 0;
}

static void VBlankCbDeckASubmenu (void) {
  LoadPalettes();
  LoadOam();
  REG_DISPCNT = DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_OBJWIN_ON;
  REG_BLDALPHA = 6;
  REG_BLDY = 10;
  REG_BLDCNT |= 8;
}





// split?*****************************
extern unsigned gDeckCapacity;
extern unsigned gDuelistLevel;
extern unsigned short gDeckCapacityUpperLimitForDuelistLevel[];

void IncreaseDuelistLevel (void);
unsigned char ShouldDuelistLevelIncrease (void);

void InitDeckCapacity (void) {
  gDeckCapacity = 1600;
#if MOD_MAX_DECK_CAPACITY
  if (MOD_ON(MAX_DECK_CAPACITY))
    gDeckCapacity = 65000;
#endif
}

void IncreaseDeckCapacity (unsigned increase) {
  if (increase > 65000 - gDeckCapacity)
    gDeckCapacity = 65000;
  else
    gDeckCapacity += increase;
  IncreaseDuelistLevel();
}

void DecreaseDeckCapacity (unsigned decrease) {
  if (decrease > gDeckCapacity)
    gDeckCapacity = 0;
  else
    gDeckCapacity -= decrease;
}

unsigned GetDeckCapacity (void) {
  return gDeckCapacity;
}

void InitDuelistLevel (void) {
  gDuelistLevel = 72;
#if MOD_MAX_DUELIST_LEVEL
  if (MOD_ON(MAX_DUELIST_LEVEL))
    gDuelistLevel = 999;
#endif
}

unsigned GetDuelistLevel (void) {
  return gDuelistLevel;
}

void IncreaseDuelistLevel (void) {
  while (ShouldDuelistLevelIncrease())
    gDuelistLevel++;
}

unsigned char ShouldDuelistLevelIncrease (void) {
  if (gDuelistLevel < 999) {
    unsigned short temp = gDeckCapacityUpperLimitForDuelistLevel[gDuelistLevel + 1];
    if (gDeckCapacity >= temp) {
      gDuelData.duelistLevelUpPending = 1;
      return 1;
    }
  }
  return 0;
}

//unused?
void CopyPresetDeckCardsToSecondDeck (void) {
  unsigned char i;
  for (i = 0; i < 40; i++)
    gDeckMenuCardBuffer[i] = gDeckMenuCardSource[i];
}

void RemoveCardFromDeckAtIndex (unsigned char);
void SubtractCostFromDeckCapacity (unsigned);
void AddCardToTrunk (unsigned short);
unsigned char GetCardIndexInDeck (unsigned short);
void SortCardsAccordingToContext (void);
void CalculateCurrentDeckCost (void);

void TryMoveSelectedCardToTrunk (void) {
  unsigned short cardId = GetSelectedCardWithOffset(2);
  if (!cardId) {
    PlayMusic(SFX_FORBIDDEN);
    return;
  }
  SetCardInfo(cardId);
  AddCardToTrunk(cardId);
  RemoveCardFromDeckAtIndex(gDeckMenu.currentPos); // s8 to unsigned char conversion
  if (gDeckMenu.currentPos >= gDeckMenu.cardCount) {
    unsigned char temp = gDeckMenu.currentPos - gDeckMenu.cardCount + 1;
    if (gDeckMenu.currentPos) {
      if (temp <= gDeckMenu.currentPos)
        gDeckMenu.currentPos -= temp;
      else
        gDeckMenu.currentPos = 0;
      PlayMusic(SFX_MOVE_CURSOR);
    }
    else if (GetPlayerDeckSize()) {
      PlayMusic(SFX_FORBIDDEN);
      while (gPressedButtons & DPAD_UP)
        WaitForVBlank();
    }
  }
  SubtractCostFromDeckCapacity(gCardInfo.cost);
  PlayMusic(SFX_SELECT);
}

unsigned char TryRemoveCardFromDeck (unsigned short cardId) {
  unsigned char removalSucceeded = 0;
  unsigned char deckIndex;
  SetCardInfo(cardId);
  deckIndex = GetCardIndexInDeck(cardId);
  if (deckIndex < gDeckMenu.cardCount) {
    RemoveCardFromDeckAtIndex(deckIndex);
    SubtractCostFromDeckCapacity(gCardInfo.cost);
    removalSucceeded = 1;
  }
  if (gDeckMenu.currentPos >= gDeckMenu.cardCount) {
    unsigned char deckIndex = gDeckMenu.currentPos - gDeckMenu.cardCount + 1;
    if (gDeckMenu.currentPos) {
      if (deckIndex <= gDeckMenu.currentPos)
        gDeckMenu.currentPos -= deckIndex;
      else
        gDeckMenu.currentPos = 0;
      PlayMusic(SFX_MOVE_CURSOR);
    }
    else if (GetPlayerDeckSize()) {
      PlayMusic(SFX_FORBIDDEN);
      while (gPressedButtons & DPAD_UP)
        WaitForVBlank();
    }
  }
  return removalSucceeded;
}

//TODO: next sort mode (when pressing select)
void ToggleDeckSortMode (void) {
  unsigned char temp;
  if (++gDeckMenu.sortMode > 9)
    gDeckMenu.sortMode = 0;
  temp = gDeckMenu.sortMode;
  gCardSortContext.cards = gDeckMenu.cards;
  gCardSortContext.cardCount = gDeckMenu.cardCount;
  gCardSortContext.sortMode = gCardSortModeTableC[temp];
  SortCardsAccordingToContext();
  gDeckMenu.currentPos = 0;
}

void RemoveAllCopiesOfCardFromDeck (unsigned short id) {
  unsigned i, j;
  for (i = 0; i < 40; i++)
    if (gDeckMenu.cards[i] == id)
      gDeckMenu.cards[i] = CARD_NONE;
  i = 0;
  j = 39;
  while (i < j) {
    if (gDeckMenu.cards[i] != CARD_NONE)
      i++;
    else {
      if (gDeckMenu.cards[j] == CARD_NONE) {
        j--;
      }
      else {
        gDeckMenu.cards[i] = gDeckMenu.cards[j];
        gDeckMenu.cards[j] = CARD_NONE;
        i++;
        j--;
      }
    }
  }
}

void RemoveOneCopyOfCardFromDeck (unsigned short id) {
  unsigned i, j;
  for (i = 0; i < 40; i++)
    if (gDeckMenu.cards[i] == id) {
      gDeckMenu.cards[i] = CARD_NONE;
      break;
    }
  i = 0;
  j = 39;
  while (i < j) {
    if (gDeckMenu.cards[i] != CARD_NONE)
      i++;
    else {
      if (gDeckMenu.cards[j] == CARD_NONE) {
        j--;
      }
      else {
        gDeckMenu.cards[i] = gDeckMenu.cards[j];
        gDeckMenu.cards[j] = CARD_NONE;
        i++;
        j--;
      }
    }
  }
}

void InitDeckData (void) {
  unsigned i;
  gDeckMenu.sortMode = 0;
  gDeckMenu.currentPos = 0;
  gDeckMenu.displayMode = 1;
  gDeckMenu.cardCount = 0;
  for (i = 0; i < 40; i++)
    if (gDeckMenu.cards[i])
      gDeckMenu.cardCount++;
  CalculateCurrentDeckCost();
}

void InitNewGameDeck (void) {
  unsigned i;
  for (i = 0; i < 40; i++)
    gDeckMenu.cards[i] = gStarterDeck[i];
}

//TODO: DECK_MENU_TASK
enum {
  DECK_TASK_NEW_GAME,
  DECK_TASK_INIT_DATA,

};
//TODO: RunDeckMenuTask?
void RunPlayerDeckTask (unsigned char task) {
  switch (task) {
    case DECK_TASK_NEW_GAME:
      InitNewGameDeck();
      break;
    case DECK_TASK_INIT_DATA:
      InitDeckData();
      break;
    case 2:
      TryMovePosDownByAmount(1);
      break;
    case 3:
      TryMovePosUpByAmount(1);
      break;
    case 4:
      TryMovePosDownByAmount(10);
      break;
    case 5:
      TryMovePosUpByAmount(10);
      break;
    case 6:
      ToggleDeckDisplayMode();
      break;
    case 7:
      TryMoveSelectedCardToTrunk();
      break;
    case 8:
      EmptyFunc_801DCEC();
      break;
  }
}

// pass offset=2 to get selected card; offset=0 gives first card visible in viewport?
unsigned short GetSelectedCardWithOffset (unsigned char offset) {
  int temp = gDeckMenu.currentPos + offset - 2;
  if (temp < 0)
    return CARD_NONE;
  if (temp < 40)
    return gDeckMenu.cards[temp];
  return CARD_NONE;
}

unsigned char GetDeckMenuDisplayMode (void) {
  return gDeckMenu.displayMode;
}

void UpdateDeckMenuScrollbarState (void) {
  gTrunkMenuSnapshot.currentPos = gDeckMenu.currentPos;
  gTrunkMenuSnapshot.lastValidIndex = gDeckMenu.cardCount - 1;
}

//TODO: GetPlayerDeckCount?
unsigned char GetPlayerDeckSize (void) {
  return gDeckMenu.cardCount;
}

unsigned GetPlayerDeckCost (void) {
  return gDeckMenu.cost;
}

void AddCardToDeck (unsigned short cardId) {
  gDeckMenu.cards[gDeckMenu.cardCount] = cardId;
  gDeckMenu.cardCount++;
  CalculateCurrentDeckCost();
}

unsigned char GetDeckCardQty (unsigned short cardId) {
  unsigned char i, qty = 0;
  for (i = 0; i < 40; i++)
    if (gDeckMenu.cards[i] == cardId)
      qty++;
  return qty;
}

unsigned char IsPlayerDeckFull (void) {
  unsigned char i;
  for (i = 0; i < 40; i++)
    if (gDeckMenu.cards[i] == CARD_NONE)
      return 0;
  return 1;
}

s32 IsCostWithinCapacity (void) {
  if (GetDeckCapacity() < gDeckMenu.cost)
    return 0;
  return 1;
}

void TryMovePosDownByAmount (unsigned char amt) {
  if (gDeckMenu.currentPos != gDeckMenu.cardCount - 1) {
    if (amt < gDeckMenu.cardCount - gDeckMenu.currentPos)
      gDeckMenu.currentPos += amt;
    else
      gDeckMenu.currentPos = gDeckMenu.cardCount - 1;
    PlayMusic(SFX_MOVE_CURSOR);
  }
  else {
    PlayMusic(SFX_FORBIDDEN);
    while (gPressedButtons & DPAD_DOWN)
      WaitForVBlank();
  }
}

void TryMovePosUpByAmount (unsigned char amt) {
  if (gDeckMenu.currentPos) {
    if (amt <= gDeckMenu.currentPos)
      gDeckMenu.currentPos -= amt;
    else
      gDeckMenu.currentPos = 0;
    PlayMusic(SFX_MOVE_CURSOR);
  }
  else if (GetPlayerDeckSize()){
    PlayMusic(SFX_FORBIDDEN);
    while (gPressedButtons & DPAD_UP)
      WaitForVBlank();
  }
}

void ToggleDeckDisplayMode (void) {
  if (++gDeckMenu.displayMode > 3)
    gDeckMenu.displayMode = 0;
  PlayMusic(SFX_MOVE_CURSOR);
}

void EmptyFunc_801DCEC (void) {
}

void CalculateCurrentDeckCost (void) {
  unsigned char i;
  gDeckMenu.cost = 0;
  for (i = 0; i < gDeckMenu.cardCount; i++) {
    SetCardInfo(gDeckMenu.cards[i]);
    gDeckMenu.cost += gCardInfo.cost;
  }
}

void SubtractCostFromDeckCapacity (unsigned subtractCost) {
  if (subtractCost > gDeckMenu.cost)
    gDeckMenu.cost = 0;
  else
    gDeckMenu.cost -= subtractCost;
}

unsigned char GetCardIndexInDeck (unsigned short cardId) {
  unsigned char i;
  for (i = 0; i < gDeckMenu.cardCount && gDeckMenu.cards[i] != cardId; i++)
    ;
  return i;
}

// shuffle all later cards "up" by one to fill the gap
void RemoveCardFromDeckAtIndex (unsigned char i) {
  for (; i < gDeckMenu.cardCount - 1; i++)
    gDeckMenu.cards[i] = gDeckMenu.cards[i + 1];
  gDeckMenu.cards[gDeckMenu.cardCount - 1] = CARD_NONE;
  DecreaseDeckCardCount(1);
}

void DeckMenuSortBy (unsigned char arg0) {
  gCardSortContext.cards = gDeckMenu.cards;
  gCardSortContext.cardCount = gDeckMenu.cardCount;
  gCardSortContext.sortMode = gCardSortModeTableC[arg0];
  SortCardsAccordingToContext();
  gDeckMenu.currentPos = 0;
}

void DeckMenuSort (void) {
  gCardSortContext.cards = gDeckMenu.cards;
  gCardSortContext.cardCount = gDeckMenu.cardCount;
  gCardSortContext.sortMode = gCardSortModeTableC[gDeckMenu.sortMode];
  SortCardsAccordingToContext();
}

unsigned char DecreaseDeckCardCount (unsigned char amt) {
  if (gDeckMenu.cardCount < amt) {
    amt = gDeckMenu.cardCount;
    gDeckMenu.cardCount = 0;
  }
  else
    gDeckMenu.cardCount -= amt;
  return amt;
}

extern unsigned short gRomTileRows_013[][30];
extern unsigned char gMenuTextTilesF[];
extern unsigned char gTrunkTileIndexTable[];

unsigned short GetTileFromTileMapBuffer(unsigned char, unsigned char, unsigned short);
void SetTileInTileMapBuffer(unsigned char, unsigned char, unsigned short, unsigned short);

void LoadDeckASubmenuBackground (void) {
  unsigned char i;
  unsigned short r7;
  for (i = 0; i < 20; i++)
    CpuCopy32(gRomTileRows_013[i],  &(((struct Sbb*)&gBgVram)->sbbF[i]), 60);
  CpuFill16(0, gBgVram.cbb1, 32);
  r7 = GetTileFromTileMapBuffer(9, 9, 0x7800) & 0xFF00;
  for (i = 0; i < 20; i++) {
    SetTileInTileMapBuffer(i + 9, 11, 0x7800, (gTrunkTileIndexTable[i] + 21) | r7);
    SetTileInTileMapBuffer(i + 9, 12, 0x7800, (gTrunkTileIndexTable[i] + 23) | r7);
    SetTileInTileMapBuffer(i + 9, 13, 0x7800, (gTrunkTileIndexTable[i] + 61) | r7);
    SetTileInTileMapBuffer(i + 9, 14, 0x7800, (gTrunkTileIndexTable[i] + 63) | r7);
  }
  CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32], gMenuTextTilesF, 0x900);
}

extern unsigned short gRomTileRows_014[][30];
extern unsigned char gMenuTextTilesE[];
extern unsigned char gMenuTextTilesD[];
extern unsigned char gMenuTextTilesC[];

void LoadDeckSortSubmenuBackground(void)
{
    unsigned char i;
    unsigned short r8, sb;

    for (i = 0; i < 20; i++)
        CpuCopy32(gRomTileRows_014[i], &(((struct Sbb*)&gBgVram)->sbbF[i])/*fix*/, 60);

    CpuFill16(0, gBgVram.cbb1, 32);

    sb = GetTileFromTileMapBuffer(0, 2, 0x7800);
    r8 = GetTileFromTileMapBuffer(2, 2, 0x7800) & 0xFF00;

    for (i = 0; i < 6; i++)
    {
        SetTileInTileMapBuffer(i + 4, 6, 0x7800, (gTrunkTileIndexTable[i] + 29) | r8);
        SetTileInTileMapBuffer(i + 4, 7, 0x7800, (gTrunkTileIndexTable[i] + 31) | r8);
        SetTileInTileMapBuffer(i + 4, 8, 0x7800, (gTrunkTileIndexTable[i] + 61) | r8);
        SetTileInTileMapBuffer(i + 4, 9, 0x7800, (gTrunkTileIndexTable[i] + 63) | r8);
        SetTileInTileMapBuffer(i + 4, 10, 0x7800, (gTrunkTileIndexTable[i] + 93) | r8);
        SetTileInTileMapBuffer(i + 4, 11, 0x7800, (gTrunkTileIndexTable[i] + 95) | r8);
    }

    for (i = 0; i < 8; i++)
    {
        SetTileInTileMapBuffer(i + 4, 12, 0x7800, (gTrunkTileIndexTable[i] + 125) | r8);
        SetTileInTileMapBuffer(i + 4, 13, 0x7800, (gTrunkTileIndexTable[i] + 127) | r8);
        SetTileInTileMapBuffer(i + 16, 12, 0x7800, (gTrunkTileIndexTable[i] + 141) | r8);
        SetTileInTileMapBuffer(i + 16, 13, 0x7800, (gTrunkTileIndexTable[i] + 143) | r8);
        SetTileInTileMapBuffer(i + 4, 17, 0x7800, (gTrunkTileIndexTable[i] + 177) | r8);
        SetTileInTileMapBuffer(i + 4, 18, 0x7800, (gTrunkTileIndexTable[i] + 179) | r8);
    }

    for (i = 0; i < 4; i++)
    {
        SetTileInTileMapBuffer(i + 10, 6, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 7, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 8, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 9, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 10, 0x7800, sb);
        SetTileInTileMapBuffer(i + 10, 11, 0x7800, sb);
    }

    for (i = 0; i < 2; i++)
    {
        SetTileInTileMapBuffer(i + 12, 12, 0x7800, sb);
        SetTileInTileMapBuffer(i + 12, 13, 0x7800, sb);
    }

    for (i = 0; i < 10; i++)
    {
        SetTileInTileMapBuffer(i + 16, 6, 0x7800, (gTrunkTileIndexTable[i] + 41) | r8);
        SetTileInTileMapBuffer(i + 16, 7, 0x7800, (gTrunkTileIndexTable[i] + 43) | r8);
        SetTileInTileMapBuffer(i + 16, 8, 0x7800, (gTrunkTileIndexTable[i] + 73) | r8);
        SetTileInTileMapBuffer(i + 16, 9, 0x7800, (gTrunkTileIndexTable[i] + 75) | r8);
        SetTileInTileMapBuffer(i + 16, 10, 0x7800, (gTrunkTileIndexTable[i] + 105) | r8);
        SetTileInTileMapBuffer(i + 16, 11, 0x7800, (gTrunkTileIndexTable[i] + 107) | r8);
    }

    for (i = 0; i < 10; i++)
    {
        SetTileInTileMapBuffer(i + 16, 14, 0x7800, (gTrunkTileIndexTable[i] + 193) | r8);
        SetTileInTileMapBuffer(i + 16, 15, 0x7800, (gTrunkTileIndexTable[i] + 195) | r8);
        SetTileInTileMapBuffer(i + 4, 14, 0x7800, (gTrunkTileIndexTable[i] + 157) | r8);
        SetTileInTileMapBuffer(i + 4, 15, 0x7800, (gTrunkTileIndexTable[i] + 159) | r8);
    }
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32], gMenuTextTilesE, 0x900);
}

union {
  unsigned char a[0x4000];
  unsigned short b[0x2000];
} extern gVr;

void CopyCardNameTilesToBuffer (unsigned short, unsigned*);
void DrawDeckMiniCardSprite (unsigned short, unsigned char);
void WriteCardLevelTiles (unsigned char, unsigned short*);
unsigned short GetDeckCostValidityPaletteBank (void);
unsigned short GetDeckSizeCompletenessPaletteBank (void);
void UpdateListScrollbarThumbOam (void);

extern unsigned gTrunkMenuTileset[];
extern unsigned char gTitleTileBlockD[];
extern unsigned char gTitleTileBlockC[];
extern unsigned char gTitleTileBlockB[];
extern unsigned char gTitleTileBlockA[];
extern unsigned short gTrunkMenuBgPalette[];
extern unsigned short gRomTileRows_011[][30];
extern unsigned char gMenuTextTilesB[];
extern unsigned char gMenuTextTilesA[];
extern unsigned char gStarTile[];
extern unsigned char gSwordTile[];
extern unsigned char gShieldTile[];
extern unsigned char *gAttributeIconTiles[][NUM_LANGUAGES];
extern unsigned char *gTypeIconTiles[][NUM_LANGUAGES];
extern unsigned short gTrunkCharPalette[];
extern unsigned short gTrunkPalette2[];
extern unsigned short gTrunkBgRowsA[][30];
void LoadDeckMenuBackgroundGfx (void) {
  unsigned char i;
  unsigned char xtra;
  unsigned char o;
  unsigned char j;
  int rel;
  int idx1;
  int idx1b;
  int baseOff;
  int tilePos;
  int tile;
  int idx2;
  int idx2b;
  unsigned short *vram;
  struct Sbb *sbb;
  unsigned char *base;
  unsigned short *v;
  unsigned short w;
  unsigned short *dst;
  unsigned char *d;
  int off;
  unsigned short t;
  int i3;
  int rel3;
  int inext;
  int c03;

  LZ77UnCompWram(gTrunkMenuTileset, gVr.a);
  switch (gLanguage) {
    case FRENCH:
      CpuFastSet(gTitleTileBlockD, gVr.a + 320, 0x50);
      break;
    case GERMAN:
      CpuFastSet(gTitleTileBlockC, gVr.a + 320, 0x50);
      break;
    case ITALIAN:
      CpuFastSet(gTitleTileBlockB, gVr.a + 320, 0x50);
      break;
    case SPANISH:
      CpuFastSet(gTitleTileBlockA, gVr.a + 320, 0x50);
      break;
  }
  CpuCopy32(gTrunkMenuBgPalette, gPaletteBuffer, 128);
  for (i = 0; i < 20; i++)
    CpuCopy32(gRomTileRows_011[i], gVr.a + 0x3800 + i * 64, 60);
  CpuFill16(0, gVr.a + 0x8000, 32);
  CpuFill16(0, gVr.a + 0xB800, 0x800);
  CopyStringTilesToVRAMBuffer(gVr.a + 0x8020, gMenuTextTilesD, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.a + 0x8040, gMenuTextTilesC, 0x901);
  base = gVr.a + 0x3800;
  dst = ((unsigned short *)base) + 0x402F;
  w = 0x5001;
  *dst = w;
  ConvertU16ToDigitBuffer(GetDeckCapacity(), DIGIT_FLAG_NONE);
  i = 0;
  v = (unsigned short *)(base - 0x3800);
  off = 0x5C30;
  d = gDigitBufferU16;
  for (i = 0; i < 5; i++) {
    v[i + off] = *(unsigned char *)(i + (int)d) + 0x5209;
    sbb = (struct Sbb *)(base - 0x3800);
  }
  sbb->sbb17[1][24] = 0x5001;
  sbb->sbb17[1][25] = 0x520D;
  sbb->sbb17[1][26] = 0x5209;
  CpuFill16(0, &sbb->sbb18[0][0], 32);
  CpuCopy32(gStarTile, &sbb->sbb18[0][16], 32);
  CpuCopy32(gSwordTile, &sbb->sbb18[1][0], 32);
  CpuCopy32(gShieldTile, &sbb->sbb18[1][16], 32);
  CopyStringTilesToVRAMBuffer(&sbb->sbb18[2][0], gMenuTextTilesB, 0x801);
  CopyStringTilesToVRAMBuffer(&sbb->sbb18[4][16], gMenuTextTilesA, 0x1801);
  for (i = 0; i < 12; i++)
    CpuCopy32(gAttributeIconTiles[i][gLanguage], gVr.a + 0xC000 + (i * 4 + 19) * 32, 128);
  xtra = 0;
  for (i = 0; i < 24; i++) {
    if ((unsigned char)(i - 21) <= 2) {
      CpuCopy32(gTypeIconTiles[i][gLanguage], gVr.a + 0xC000 + (xtra + 67) * 32, 256);
      xtra += 8;
    } else {
      CpuCopy32(gTypeIconTiles[i][gLanguage], gVr.a + 0xC000 + (xtra + 67) * 32, 128);
      xtra += 4;
    }
  }
  CpuCopy32(gTrunkCharPalette, gPaletteBuffer + 0x50, 32);
  CpuCopy32(gTrunkPalette2, gPaletteBuffer + 0x40, 32);
  for (i = 0; i < 20; i++)
    CpuCopy32(gTrunkBgRowsA[i], gVr.b + 0x7C00 + i * 32, 60);
  for (o = 0; o < 5; o = inext) {
    rel = 0;
    if (o > 1) {
      rel = 2;
      if (o == 2)
        rel = 1;
    }
    j = 0;
    i3 = o * 2;
    do { rel3 = rel + 3; rel += 4; } while (0);
    inext = o + 1;
    vram = (unsigned short *)&gBgVram;
    i3 += o;
    idx1 = (i3 + rel3) * 32;
    baseOff = 0x7C02;
    c03 = (0x7C03 ^ i3) ^ i3;
    idx1b = idx1;
    idx1b += c03;
    tilePos = i3 << 4;
    tile = tilePos + 0x50D0;
    idx2 = (i3 + rel) * 32;
    idx2b = idx2 + c03;
    for (; j < 9; j++) {
      vram[idx1 + baseOff + j * 2] = j * 4 + 0x50D0 + tilePos;
      vram[idx1b + j * 2] = j * 4 + tile + 1;
      vram[idx2 + baseOff + j * 2] = j * 4 + tile + 2;
      vram[idx2b + j * 2] = j * 4 + tile + 3;
    }
  }
  CopyMiniCardPalette(gPaletteBuffer + 0x100);
}

void WriteCardIdDigitsToTilemap (unsigned short, unsigned short*);

void DrawDeckMenuCardList (void) {
  unsigned char i;
  unsigned char rel;
  unsigned i3;
  unsigned row;
  unsigned relPlus;
  unsigned nameOff;
  unsigned short cardId;
  unsigned short qtyPal;

  CpuFill32(0, gVr.a + 0xDA00, 0x1E00);
  CpuFill32(0, gVr.a + 0x10400, 0x2000);
  for (i = 0; i < 5; i++) {
    SetCardInfo(GetSelectedCardWithOffset(i));
    rel = 0;
    if (i > 1) {
      rel = 2;
      if (i == 2)
        rel = 1;
    }
    cardId = gCardInfo.id;
    i3 = i * 3;
    relPlus = rel + 2;
    row = i3 + relPlus;
    WriteCardIdDigitsToTilemap(cardId, &gVr.b[row * 32 + 0x7C01]);
    cardId = gCardInfo.id;
    nameOff = i * 0x300 + 0xD00;
    CopyCardNameTilesToBuffer(cardId, (unsigned *)(gVr.b + 0x6000 + nameOff));
    WriteCardLevelTiles(gCardInfo.level, &gVr.b[row * 32 + 0x7C10]);
    DrawDeckMiniCardSprite(gCardInfo.id, i);
  }
  ConvertU16ToDigitBuffer(GetPlayerDeckCost(), DIGIT_FLAG_NONE);
  qtyPal = GetDeckCostValidityPaletteBank();
  for (i = 0; i < 5; i++) {
    gVr.b[0x5C2A + i] = gDigitBufferU16[i] + 0x209;
    gVr.b[0x5C2A + i] += qtyPal;
  }
  ConvertU16ToDigitBuffer(GetPlayerDeckSize(), DIGIT_FLAG_NONE);
  qtyPal = GetDeckSizeCompletenessPaletteBank();
  for (i = 0; i < 2; i++) {
    gVr.b[0x5C36 + i] = gDigitBufferU16[i + 3] + 0x209;
    gVr.b[0x5C36 + i] += qtyPal;
  }
  UpdateDeckMenuScrollbarState();
  UpdateListScrollbarThumbOam();
}
void CopyCardNameTilesToBuffer (unsigned short unused_CardId, unsigned* arg1) {
  unsigned char buffer[52];
  unsigned char r6, r5, r3;
  const unsigned char* name = gCardInfo.name;
  name = GetCurrentLanguageString(name);
  r6 = 0, r5 = 0, r3 = 0;
  while (name[r5] && name[r5] != '$') {
    if (name[r5] <= 127) {
      if (r6 < 24) {
        buffer[r3] = name[r5];
        r3++;
      }
      r5++;
    }
    else {
      if (r6 < 24) {
        buffer[r3] = name[r5];
        buffer[r3 + 1] = name[r5 + 1];
        r3 += 2;
      }
      r5 += 2;
    }
    r6++;
  }
  buffer[r3] = '\0';
  CopyStringTilesToVRAMBuffer(arg1, buffer, 0x901);
}

void DrawDeckMiniCardSprite (unsigned short arg0, unsigned char arg1) {
  struct OamData* oam = (struct OamData*)(gOamBuffer + arg1 * 4);
  if (arg0)
    CopyMiniCardTiles(gBgVram.cbb0 + (arg1 % 4 << 8 | (arg1 / 4 << 12) + 0x10400), arg0);
  oam->shape = 0;
  oam->size = 2;
  if (arg1 == 2)
    oam->objMode = 1;
  else
    oam->objMode = 0;
  oam->bpp = 1;
  oam->priority = 2;
  oam->y = arg1 * 32 + 12;
  oam->tileNum = arg1 % 4 * 8 + 32 + arg1 / 4 * 128;
  oam->x = 210;
}

//sp4 = i++
//r4 = j
//r5 = gBgVram

void FillBlankDeckCardDetailTiles (void) {
  unsigned char i;
  unsigned char j;
  int col;
  int idx1;
  int idx1b;
  int baseOff;
  int tilePos;
  int tile;
  int idx2;
  int idx2b;
  unsigned short * vram;
  int i3;
  int col3;
  int inext;
  int c15;
  for (i = 0; i < 5; i = inext) {
    col = 0;
    if (i > 1) { col = 2; if (i == 2) col = 1; }
    j = 0;
    i3 = i * 2;
    // Load-bearing do-while wrapper: keeps col in its retail register.
    do { col3 = col + 3; col += 4; } while (0);
    inext = i + 1;
    vram = gVr.b;
    i3 += i;
    idx1 = (i3 + col3) * 32;
    baseOff = 0x7C14;
    // Load-bearing: the xor pair keeps this constant from being
    // hoisted out of the loop by loop.c (it would spill/rematerialize).
    c15 = (0x7C15 ^ i3) ^ i3;
    idx1b = idx1;
    idx1b += c15;
    tilePos = i3 << 4;
    tile = tilePos + 0x50F4;
    idx2 = (i3 + col) * 32;
    idx2b = idx2 + c15;
    for (; j < 3; j++) {
      vram[idx1 + baseOff + j * 2] = j * 4 + 0x50F4 + tilePos;
      vram[idx1b + j * 2] = j * 4 + tile + 1;
      vram[idx2 + baseOff + j * 2] = j * 4 + tile + 2;
      vram[idx2b + j * 2] = j * 4 + tile + 3;
    }
  }
}

// Inline helpers are load-bearing: they keep (r7+3)/(r7+4) from being
// reassociated into (i*3+3)+r7 by fold, matching retail's temps.
static inline int RowPlus3 (int r) { return r + 3; }
static inline int RowPlus4 (int r) { return r + 4; }

__attribute__((section(".text_801E9EC")))
void DrawDeckCardAtkDefDigits (void) {
  unsigned char i, j;
  unsigned char r7;
  int a, b;
  for (i = 0; i < 5; i++) {
    SetCardInfo(GetSelectedCardWithOffset(i));
    r7 = 0;
    if (i > 1) {
      r7 = 2;
      if (i == 2)
        r7 = 1;
    }
    if (gCardInfo.id != CARD_NONE) {
      gVr.b[(i * 3 + (a = r7 + 3)) * 32 + 0x7C14] = 0x5002;
      ConvertU16ToDigitBuffer(gCardInfo.atk, DIGIT_FLAG_NONE);
      for (j = 0; j < 5; j++)
        gVr.b[(0x7C15 + j) + (i * 3 + a) * 32] = gDigitBufferU16[j] + 0x2009;
      gVr.b[(i * 3 + (b = r7 + 4)) * 32 + 0x7C14] = 0x5003;
      ConvertU16ToDigitBuffer(gCardInfo.def, DIGIT_FLAG_NONE);
      for (j = 0; j < 5; j++)
        gVr.b[(0x7C15 + j) + (i * 3 + b) * 32] = gDigitBufferU16[j] + 0x1009;
    }
    else {
      for (j = 0; j < 6; j++)
        gVr.b[(0x7C14 + j) + (i * 3 + RowPlus3(r7)) * 32] = 0x5000;
      for (j = 0; j < 6; j++)
        gVr.b[(0x7C14 + j) + (i * 3 + RowPlus4(r7)) * 32] = 0x5000;
    }
  }
}

void CopyAttributeIconPal (u8, void *);
void CopyTypeIconPal (u8, void *);

__attribute__((section(".text_801EB4C")))
void DrawDeckCardAttributeTypeIcons (void) {
  u8 i;
  u8 off;
  u32 t3;
  u32 t4;
  for (i = 0; i < 5; i++) {
    SetCardInfo(GetSelectedCardWithOffset(i));
    off = 0;
    if (i > 1) {
      off = 2;
      if (i == 2)
        off = 1;
    }
    gVr.b[(i * 3 + (t3 = off + 3)) * 32 + 0x7C14] = 0x5000;
    gVr.b[(i * 3 + t3) * 32 + 0x7C19] = 0x5000;
    t4 = off + 4;
    gVr.b[(i * 3 + t4) * 32 + 0x7C14] = 0x5000;
    gVr.b[(i * 3 + t4) * 32 + 0x7C19] = 0x5000;
    CopyAttributeIconPal(gCardInfo.attribute, (u8 *)gPaletteBuffer + ((i + 11) << 5));
    gVr.b[(i * 3 + t3) * 32 + 0x7C17] = ((i + 11) << 12) | ((gCardInfo.attribute << 2) + 0x13);
    gVr.b[(i * 3 + t3) * 32 + 0x7C18] = ((i + 11) << 12) | ((gCardInfo.attribute << 2) + 0x14);
    gVr.b[(i * 3 + t4) * 32 + 0x7C17] = ((i + 11) << 12) | ((gCardInfo.attribute << 2) + 0x15);
    gVr.b[(i * 3 + t4) * 32 + 0x7C18] = ((i + 11) << 12) | ((gCardInfo.attribute << 2) + 0x16);
    CopyTypeIconPal(gCardInfo.type, (u8 *)gPaletteBuffer + ((i + 6) << 5));
    if ((u8)(gCardInfo.type - 21) <= 2) {
      gVr.b[(i * 3 + t3) * 32 + 0x7C15] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x11);
      gVr.b[(i * 3 + t3) * 32 + 0x7C16] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x10);
      gVr.b[(i * 3 + t3) * 32 + 0x7C17] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0F);
      gVr.b[(i * 3 + t3) * 32 + 0x7C18] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0E);
      gVr.b[(i * 3 + t4) * 32 + 0x7C15] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0D);
      gVr.b[(i * 3 + t4) * 32 + 0x7C16] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0C);
      gVr.b[(i * 3 + t4) * 32 + 0x7C17] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0B);
      gVr.b[(i * 3 + t4) * 32 + 0x7C18] = ((i + 6) << 12) | ((gCardInfo.type << 3) - 0x0A);
    } else {
      // The nested do-while wrappers are load-bearing for register allocation (matching):
      // they raise the row-offset pseudo's priority past &gCardInfo's, giving retail's
      // rowA=r5 / &gCardInfo=r6 assignment (same shape as twin DrawTrunkCardAttributeTypeIcons).
      do { do {
        gVr.b[(i * 3 + t3) * 32 + 0x7C15] = ((i + 6) << 12) | ((gCardInfo.type << 2) + 0x43);
        gVr.b[(i * 3 + t3) * 32 + 0x7C16] = ((i + 6) << 12) | ((gCardInfo.type << 2) + 0x44);
        gVr.b[(i * 3 + t4) * 32 + 0x7C15] = ((i + 6) << 12) | ((gCardInfo.type << 2) + 0x45);
        gVr.b[(i * 3 + t4) * 32 + 0x7C16] = ((i + 6) << 12) | ((gCardInfo.type << 2) + 0x46);
      } while (0); } while (0);
    }
  }
}
