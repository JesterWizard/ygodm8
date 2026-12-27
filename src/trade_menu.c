#include "global.h"

extern const unsigned char gRomPtr_35[];
extern const unsigned char gRomPtr_36[];
extern const unsigned char gRomPtr_38[];
extern const unsigned char gRomPtr_39[];
extern const unsigned char gRomPtr_40[];
extern const unsigned char gRomPtr_41[];
extern const unsigned char gRomPtr_42[];
extern const unsigned char gRomPtr_43[];
extern const unsigned char gRomPtr_44[];
extern const unsigned char gRomPtr_45[];
extern const unsigned char gRomPtr_46[];
extern const unsigned char gRomPtr_47[];
extern const unsigned char gRomPtr_48[];
extern const unsigned char gRomPtr_51[];
extern const unsigned char gRomPtr_52[];
extern const unsigned char gRomPtr_53[];
extern const unsigned char gRomPtr_54[];

unsigned char gTradeCursorState; //cursor state: select, confirm, start, exit

static unsigned short ProcessInput (void); //TODO: there's 3 different ProcessInput funcs in this file
static void TradeSucceeded (void);
static void TradeFailed (void);
static void RunTradeCardSelectionLoop (void);
static void AdjustTradeCardQtyMenu (void);
static void SelectTradeTrunkSortMode (void);
static unsigned short ProcessTradeSelectionInputNoRepeat (void);
static unsigned short ProcessTradeSubmenuInputWithRepeat (void);
static void BuildTradeTrunkCardList (void);
static void ResetTradeQtyMenuCursor (void);
static u32 HasNoCardsToTrade (void);
static void MoveTradeTrunkCursorDown (u16);
static void MoveTradeTrunkCursorUp (u16);
static void ResetTradeTrunkCursor (void);
static void RemoveTradeTrunkQty (u16, u8);
static int GetTradeTrunkQty (u16);
static void SetNextTradeTrunkSortMode (void);
static void ResortTradeTrunkCardList (void);
static void MoveUpInTradeQtyMenu (void);
static void MoveDownInTradeQtyMenu (void);
static void MoveLeftInTradeQtyMenu (void);
static void MoveRightInTradeQtyMenu (void);
static void MoveUpInTradeTrunkSortModeMenu (void);
static void MoveDownInTradeTrunkSortModeMenu (void);
static void MoveLeftInTradeTrunkSortModeMenu (void);
static void MoveRightInTradeTrunkSortModeMenu (void);
static void CycleTradeTrunkDisplayMode (void);
static void BuildTradeReceivedCardList (void);
static u32 HasNoReceivedCards (void);

struct TradeState {
  u8 trunkQty[801];
  u8 offerQty[801];
  u8 receivedQty[801];
  u8 filler963;
  u16 sortedCards[NUM_TRUE_CARDS]; // sorted trunk
  u16 trunkCardListCount;
  u16 trunkCursorPos;
  u8 trunkSortModeCursor;
  u8 trunkDisplayMode;
  u8 trunkSortMode;
  u8 fillerFAB;
  u16 offerCardCount;
  u16 offerCursorPos;
  u8 offerCursor;
  u8 offerDisplayMode;
  u8 offerSortMode;
  u8 fillerFB3;
  u16 receivedCardCount;
  u16 receivedCursorPos;
  u8 receivedQtyCursor;
  u8 receivedDisplayMode;
  u8 receivedSortMode;
  u8 mainMenuCursor;
  u8 blendStepIndex;
  u8 blendTimer;
  u8 mainMenuAnimFrame;
  u8 mainMenuAnimDelay;
} extern gTradeState;

struct SortableEntry {
  u16 cardId;
  u64 sortKey;
};

extern struct SortableEntry *gSortableEntries;


extern u8 gTradeMenuPhase;
extern void (*gTradeMenuFuncs[])(void); // TradeMenu funcs (input: cursor state)
extern void (*gTradeMenuPhaseFuncs[])(void);
extern void (*gTradeSortHandlersTrunk[])(void);
extern void (*gTradeSortHandlersReceived[])(void);
extern void (*gTradeSortHandlersOffer[])(void);
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;
extern u16 gPressedButtons;
extern u16 gFilteredInput;

void RedrawTradeTrunkSortModeCursor (void);
void InitTradeMenuState (void);
void ResetTradeMainMenuAnimation (void);
void LoadTradeMainMenuScreen (void);

void MoveTradeMainMenuCursorUp (void);
void AdvanceTradeMenuBlendStep (void);
void AdvanceTradeMainMenuAnimation (void);
void UpdateTradeMainMenuBlendAndItems (void);
void MoveTradeMainMenuCursorDown (void);


void ResetTradeMenuBlend (void);
void ShowTradeNoCardsMessage (void);
void UpdateTradeMessageBlendAlpha (void);
void HideTradeMessageScreen (void);

void BuildTradeOfferCardList (void);
u32 HasNoTradeOfferCards (void);
void ShowTradeNoOfferCardsMessage (void);
void ShowTradeOfferConfirmationScreen (void);
void RestoreTradeReceivedScreenAfterDetail (void);
void ShowTradeSendingMessage (void);
void BuildTradeOfferLinkSendBuffer (void);
void InitLinkSerialHardware (void);
void ExchangeLinkDataTryingBothFlows (void);
void FadeTradeMenuPalettesToBlack (void);
void IncreaseDeckCapacity (u32);
void ApplyTradeExchangeToTrunk (void);
void SaveGame (void);
void ShowTradeSucceededMessage (void);


void ShowTradeReceivedCardsScreen (void);
void ShowTradeFailedMessage (void);
void SetupTradeTrunkSelectionScreen (void);
void RedrawTradeTrunkRowsAfterCursorUp (void);
void RedrawTradeTrunkRowsAfterCursorDown (void);
void RedrawTradeTrunkRowsAfterPageOrSortCycle (void);
u32 GetTradeTrunkCardIdAtCursorOffset (unsigned);
u32 WouldUnderflowTradeOfferQty (u16, u8);
void RemoveTradeOfferQty (u16, u8);
void RedrawTradeTrunkSelectedCardQuantities (void);
void AddTradeOfferQty (u16, u8);
void ShowTradeOneOfKindForbiddenScreen (void);
void RedrawTradeTrunkRowsAfterSortMenu (void);
void CloseTradeQtyMenuGraphics (void);

void RedrawTradeTrunkDisplayModeRows (void);
void SetupTradeQtyMenuScreen (void);
void AddTradeTrunkQty (u16, u8);
void RedrawTradeQtyMenuCursor (void);
void SetupTradeTrunkSortModeScreen (void);

void UpdateFilteredInput_NoRepeat (void);
void UpdateFilteredInput_WithRepeat (void);
void RestoreTradeQtyMenuScreenAfterDetail (void);
void SetTradeQtyMenuCursorOam (void);
void ClearCardSortContext (void);
void SortCardsDescendingIfCountInRange (void);
u16 GetTradeReceivedCardIdAtCursorOffset (u8);
u16 GetTradeOfferCardIdAtCursorOffset (u8);
void SetCardInfo(); //TODO
extern u8 gCardTypes[];
extern u8 gCardAttributes[];
extern u8 gCardLevels[];
extern u8 gCardMonsterEffects[];
extern u8 gMonsterEffectFlags[];
extern u32 gCardCosts[];
extern u16 gCardSortKeyTable[][801];
extern u8 gTradeXTable[];
extern u8 gTradeYTable[];
extern u8 gTradeTrunkSortNextB[];
extern u8 gTradeTrunkSortNext[];
extern u16 gTradeMiniCardTileIds[];
extern u8 gTradeTrunkCursorNextH[];
extern u8 gTradeTrunkCursorNextG[];
extern u8 gTradeTrunkCursorNextF[];
extern u8 gTradeTrunkCursorNextE[];
extern u8 gTradeTrunkCursorNextD[];
extern u8 gTradeTrunkCursorNextC[];
extern u8 gTradeTrunkCursorNextB[];
extern u8 gTradeTrunkCursorNextA[];
extern u8 gTradeTrunkDisplayNext[];
extern u8 gTradeReceivedSortNextB[];
extern u8 gTradeReceivedSortNext[];
extern u8 gTradeQtyCursorNextH[];
extern u8 gTradeQtyCursorNextG[];
extern u8 gTradeQtyCursorNextF[];
extern u8 gTradeQtyCursorNextE[];
extern u8 gTradeQtyCursorNextD[];
extern u8 gTradeQtyCursorNextC[];
extern u8 gTradeQtyCursorNextB[];
extern u8 gTradeQtyCursorNextA[];
extern u8 gTradeReceivedDisplayNext[];
extern u8 gTradeOfferSortNextB[];
extern u8 gTradeOfferSortNext[];
extern u8 gTradeOfferCursorNextH[];
extern u8 gTradeOfferCursorNextG[];
extern u8 gTradeOfferCursorNextF[];
extern u8 gTradeOfferCursorNextE[];
extern u8 gTradeOfferCursorNextD[];
extern u8 gTradeOfferCursorNextC[];
extern u8 gTradeOfferCursorNextB[];
extern u8 gTradeOfferCursorNextA[];
extern u8 gTradeOfferDisplayNext[];
extern u8 gTradeMainMenuCursorNextB[];
extern u8 gTradeMainMenuCursorNextA[];
extern u8 gTradeBlendStepTable[];
extern u16 gTradeBlendAlphaSteps[];

void TradeMenuMain (void) {
  unsigned stopProcessing;
  void (**funcTable) (void);
  PlayMusic(MUSIC_DECK_ADJUSTMENT_MENU);
  InitTradeMenuState();
  ResetTradeMainMenuAnimation();
  LoadTradeMainMenuScreen();
  stopProcessing = 0;
  funcTable = gTradeMenuFuncs;
  while (stopProcessing != 1) {
    switch (ProcessInput()) {
      case REPEAT_DPAD_UP:
        MoveTradeMainMenuCursorUp();
        AdvanceTradeMenuBlendStep();
        AdvanceTradeMainMenuAnimation();
        PlayMusic(SFX_MOVE_CURSOR);
        UpdateTradeMainMenuBlendAndItems();
        break;
      case REPEAT_DPAD_DOWN:
        MoveTradeMainMenuCursorDown();
        AdvanceTradeMenuBlendStep();
        AdvanceTradeMainMenuAnimation();
        PlayMusic(SFX_MOVE_CURSOR);
        UpdateTradeMainMenuBlendAndItems();
        break;
      case NEW_A_BUTTON:
        funcTable[gTradeCursorState]();
        if (gTradeCursorState == 3)
          stopProcessing = 1;
        break;
      case NEW_B_BUTTON:
        gTradeCursorState = 3;
        AdvanceTradeMenuBlendStep();
        AdvanceTradeMainMenuAnimation();
        PlayMusic(SFX_CANCEL);
        UpdateTradeMainMenuBlendAndItems();
        break;
      default:
        AdvanceTradeMenuBlendStep();
        AdvanceTradeMainMenuAnimation();
        UpdateTradeMainMenuBlendAndItems();
        break;
    }
  }
}

static unsigned short ProcessInput (void) {
  if (gNewButtons & A_BUTTON)
    return NEW_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    return NEW_B_BUTTON;
  if (gNewButtons & L_BUTTON)
    return NEW_L_BUTTON;
  if (gRepeatedOrNewButtons & DPAD_RIGHT)
    return REPEAT_DPAD_RIGHT;
  if (gRepeatedOrNewButtons & DPAD_LEFT)
    return REPEAT_DPAD_LEFT;
  if (gRepeatedOrNewButtons & DPAD_UP)
    return REPEAT_DPAD_UP;
  if (gRepeatedOrNewButtons & DPAD_DOWN)
    return REPEAT_DPAD_DOWN;
  return 0;
}

static void SelectCardsToBeTraded (void) {
  BuildTradeTrunkCardList();
  if (HasNoCardsToTrade()) {
    ResetTradeMenuBlend();
    ShowTradeNoCardsMessage();
    while (1) {
      unsigned short buttons = ProcessInput();
      if (buttons == NEW_A_BUTTON || buttons == NEW_B_BUTTON)
        break;
      AdvanceTradeMenuBlendStep();
      UpdateTradeMessageBlendAlpha();
    }
    HideTradeMessageScreen();
  }
  else {
    PlayMusic(SFX_SELECT);
    RunTradeCardSelectionLoop();
    ResetTradeMenuBlend();
    ResetTradeMainMenuAnimation();
    LoadTradeMainMenuScreen();
  }
}

static void ConfirmCardsToBeTraded (void) {
  BuildTradeOfferCardList();
  if (HasNoTradeOfferCards()) {
    ResetTradeMenuBlend();
    PlayMusic(SFX_FORBIDDEN);
    ShowTradeNoOfferCardsMessage();
    while (1) {
      unsigned short buttons = ProcessInput();
      if (buttons == NEW_A_BUTTON || buttons == NEW_B_BUTTON)
        break;
      AdvanceTradeMenuBlendStep();
      UpdateTradeMessageBlendAlpha();
    }
    PlayMusic(SFX_CANCEL);
    HideTradeMessageScreen();
  }
  else {
    PlayMusic(SFX_SELECT);
    ShowTradeOfferConfirmationScreen();
    ResetTradeMenuBlend();
    ResetTradeMainMenuAnimation();
    LoadTradeMainMenuScreen();
  }
}

// TryStartTrade
static void TryStartTrade (void) {
  ResetTradeMenuBlend();
  PlayMusic(SFX_SELECT);
  ShowTradeSendingMessage();
  BuildTradeOfferLinkSendBuffer();
  InitLinkSerialHardware();
  ExchangeLinkDataTryingBothFlows();
  if (!gLinkState.status)
    TradeSucceeded();
  else
    TradeFailed();
}

static void ExitTradeMenu (void) {
  PlayMusic(SFX_SELECT);
  UpdateTradeMainMenuBlendAndItems();
  FadeTradeMenuPalettesToBlack();
}

static void TradeSucceeded (void) {
  ApplyTradeExchangeToTrunk();
  IncreaseDeckCapacity(2);
  SaveGame();
  ResetTradeMenuBlend();
  PlayMusic(SFX_SELECT);
  ShowTradeSucceededMessage();
  while (1) {
    unsigned short buttons = ProcessInput();
    if (buttons == NEW_A_BUTTON || buttons == NEW_B_BUTTON)
      break;
    AdvanceTradeMenuBlendStep();
    UpdateTradeMessageBlendAlpha();
  }
  BuildTradeReceivedCardList();
  if (!HasNoReceivedCards()) {
    PlayMusic(SFX_SELECT);
    ShowTradeReceivedCardsScreen();
    InitTradeMenuState();
    LoadTradeMainMenuScreen();
  }
  else {
    InitTradeMenuState();
    PlayMusic(SFX_CANCEL);
    HideTradeMessageScreen();
  }
}

static void TradeFailed (void) {
  ResetTradeMenuBlend();
  PlayMusic(SFX_FORBIDDEN);
  ShowTradeFailedMessage();
  while (1) {
    unsigned short buttons = ProcessInput();
    if (buttons == NEW_A_BUTTON || buttons == NEW_B_BUTTON)
      break;
    AdvanceTradeMenuBlendStep();
    UpdateTradeMessageBlendAlpha();
  }
  ResetTradeMenuBlend();
  PlayMusic(SFX_CANCEL);
  HideTradeMessageScreen();
}

static void RunTradeCardSelectionLoop (void) {
  unsigned stopProcessing;
  SetupTradeTrunkSelectionScreen();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    unsigned short temp2;
    switch (ProcessTradeSelectionInputNoRepeat()) {
      case NEW_DPAD_UP:
        MoveTradeTrunkCursorUp(1);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkRowsAfterCursorUp();
        break;
      case NEW_DPAD_DOWN:
        MoveTradeTrunkCursorDown(1);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkRowsAfterCursorDown();
        break;
      case NEW_DPAD_UP | REPEAT_R_BUTTON:
        MoveTradeTrunkCursorUp(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkRowsAfterPageOrSortCycle();
        break;
      case NEW_DPAD_DOWN | REPEAT_R_BUTTON:
        MoveTradeTrunkCursorDown(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkRowsAfterPageOrSortCycle();
        break;
      case NEW_DPAD_LEFT:
          temp2 = GetTradeTrunkCardIdAtCursorOffset(2);
          if (!WouldUnderflowTradeOfferQty(temp2, 1)) {
            RemoveTradeOfferQty(temp2, 1);
            AddTradeTrunkQty(temp2, 1);
            goto a;
          }
          else {
            PlayMusic(SFX_FORBIDDEN);
            RedrawTradeTrunkSelectedCardQuantities();
            while (gPressedButtons & DPAD_LEFT)
              WaitForVBlank();
          }
        
        break;
      case NEW_DPAD_RIGHT:
          temp2 = GetTradeTrunkCardIdAtCursorOffset(2);
          if (GetTradeTrunkQty(temp2) > 1) {
            RemoveTradeTrunkQty(temp2, 1);
            AddTradeOfferQty(temp2, 1);
            a:
            PlayMusic(SFX_MOVE_CURSOR);
            RedrawTradeTrunkSelectedCardQuantities();
          }
          else {
            PlayMusic(SFX_FORBIDDEN);
            ShowTradeOneOfKindForbiddenScreen();
            while (gPressedButtons & DPAD_RIGHT)
              WaitForVBlank();
            RedrawTradeTrunkRowsAfterSortMenu();
          }
        
        break;
      case NEW_A_BUTTON:
        AdjustTradeCardQtyMenu();
        CloseTradeQtyMenuGraphics();
        break;
      case NEW_B_BUTTON:
        stopProcessing = 1;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case NEW_L_BUTTON:
        CycleTradeTrunkDisplayMode();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkDisplayModeRows();
        break;
      case NEW_START_BUTTON:
        SelectTradeTrunkSortMode();
        RedrawTradeTrunkRowsAfterSortMenu();
        break;
      case NEW_SELECT_BUTTON:
        SetNextTradeTrunkSortMode();
        ResortTradeTrunkCardList();
        ResetTradeTrunkCursor();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkRowsAfterPageOrSortCycle();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

static void AdjustTradeCardQtyMenu (void) {
  unsigned keepProcessing;
  ResetTradeQtyMenuCursor();
  PlayMusic(SFX_SELECT);
  SetupTradeQtyMenuScreen();
  keepProcessing = 0;
  while (keepProcessing != 1) {
    switch (ProcessTradeSubmenuInputWithRepeat()) {
      case REPEAT_DPAD_UP:
        MoveUpInTradeQtyMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeQtyMenuCursor();
        break;
      case REPEAT_DPAD_DOWN:
        MoveDownInTradeQtyMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeQtyMenuCursor();
        break;
      case REPEAT_DPAD_LEFT:
        MoveLeftInTradeQtyMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeQtyMenuCursor();
        break;
      case REPEAT_DPAD_RIGHT:
        MoveRightInTradeQtyMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeQtyMenuCursor();
        break;
      case NEW_A_BUTTON:
        gTradeMenuPhaseFuncs[gTradeMenuPhase]();
        if (gTradeMenuPhase == 3)
          keepProcessing = 1;
        break;
      case NEW_B_BUTTON:
        keepProcessing = 1;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case NEW_L_BUTTON:
        CycleTradeTrunkDisplayMode();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkDisplayModeRows();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

static void SelectTradeTrunkSortMode (void) {
  u8 r6;
  unsigned stopProcessing;
  gTradeState.trunkSortModeCursor = gTradeState.trunkSortMode;
  r6 = gTradeState.trunkSortMode;
  PlayMusic(SFX_SELECT);
  SetupTradeTrunkSortModeScreen();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch (ProcessTradeSubmenuInputWithRepeat()) {
      case REPEAT_DPAD_UP:
        MoveUpInTradeTrunkSortModeMenu();
        switch (gTradeState.trunkSortModeCursor) {
          case 10:
            gTradeState.trunkSortMode = r6;
            break;
          default:
            gTradeState.trunkSortMode = gTradeState.trunkSortModeCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkSortModeCursor();
        break;
      case REPEAT_DPAD_DOWN:
        MoveDownInTradeTrunkSortModeMenu();
        switch (gTradeState.trunkSortModeCursor) {
          case 10:
            gTradeState.trunkSortMode = r6;
            break;
          default:
            gTradeState.trunkSortMode = gTradeState.trunkSortModeCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkSortModeCursor();
        break;
      case REPEAT_DPAD_LEFT:
        MoveLeftInTradeTrunkSortModeMenu();
        switch (gTradeState.trunkSortModeCursor) {
          case 10:
            gTradeState.trunkSortMode = r6;
            break;
          default:
            gTradeState.trunkSortMode = gTradeState.trunkSortModeCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkSortModeCursor();
        break;
      case REPEAT_DPAD_RIGHT:
        MoveRightInTradeTrunkSortModeMenu();
        switch (gTradeState.trunkSortModeCursor) {
          case 10:
            gTradeState.trunkSortMode = r6;
            break;
          default:
            gTradeState.trunkSortMode = gTradeState.trunkSortModeCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeTrunkSortModeCursor();
        break;
      case NEW_A_BUTTON:
       switch (gTradeState.trunkSortModeCursor) {
          case 10:
            gTradeState.trunkSortMode = r6;
            break;
          default:
            gTradeState.trunkSortMode = gTradeState.trunkSortModeCursor;
        }
        ResortTradeTrunkCardList();
        ResetTradeTrunkCursor();
        PlayMusic(SFX_SELECT);
        WaitForVBlank();
        stopProcessing = 1;
        break;
      case NEW_B_BUTTON:
      case NEW_START_BUTTON:
        PlayMusic(SFX_CANCEL);
        gTradeState.trunkSortMode = r6;
        WaitForVBlank();
        stopProcessing = 1;
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

static unsigned short ProcessTradeSelectionInputNoRepeat (void) {
  UpdateFilteredInput_NoRepeat();
  if (gNewButtons & A_BUTTON)
    return NEW_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    return NEW_B_BUTTON;
  if (gNewButtons & L_BUTTON)
    return NEW_L_BUTTON;
  if (gNewButtons & START_BUTTON)
    return NEW_START_BUTTON;
  if (gNewButtons & SELECT_BUTTON)
    return NEW_SELECT_BUTTON;
  if (gFilteredInput & DPAD_UP && gPressedButtons & R_BUTTON)
    return NEW_DPAD_UP | R_BUTTON;
  if (gFilteredInput & DPAD_DOWN && gPressedButtons & R_BUTTON)
    return NEW_DPAD_DOWN | R_BUTTON;
  if (gFilteredInput & DPAD_UP)
    return NEW_DPAD_UP;
  if (gFilteredInput & DPAD_DOWN)
    return NEW_DPAD_DOWN;
  if (gFilteredInput & DPAD_LEFT)
    return NEW_DPAD_LEFT;
  if (gFilteredInput & DPAD_RIGHT)
    return NEW_DPAD_RIGHT;
  return 0;
}

static unsigned short ProcessTradeSubmenuInputWithRepeat (void) {
  UpdateFilteredInput_WithRepeat();
  if (gNewButtons & A_BUTTON)
    return NEW_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    return NEW_B_BUTTON;
  if (gNewButtons & L_BUTTON)
    return NEW_L_BUTTON;
  if (gNewButtons & START_BUTTON)
    return NEW_START_BUTTON;
  if (gFilteredInput & DPAD_UP)
    return REPEAT_DPAD_UP;
  if (gFilteredInput & DPAD_DOWN)
    return REPEAT_DPAD_DOWN;
  if (gFilteredInput & DPAD_LEFT)
    return REPEAT_DPAD_LEFT;
  if (gFilteredInput & DPAD_RIGHT)
    return REPEAT_DPAD_RIGHT;
  return 0;
}

static void ShowSelectedTrunkCardDetail (void) {
  PlayMusic(SFX_SELECT);
  SetCardInfo(GetTradeTrunkCardIdAtCursorOffset(2));
  ShowCardDetailView();
  RestoreTradeQtyMenuScreenAfterDetail();
}

static void TransferOneTrunkCopyToTradeOffer (void) {
  u16 r4 = GetTradeTrunkCardIdAtCursorOffset(2);
  if (GetTradeTrunkQty(r4) < 2) {
    PlayMusic(SFX_FORBIDDEN);
    ShowTradeOneOfKindForbiddenScreen();
    while (!(gNewButtons & (A_BUTTON | B_BUTTON)))
      WaitForVBlank();
    PlayMusic(SFX_CANCEL);
    SetupTradeQtyMenuScreen();
  }
  else {
    RemoveTradeTrunkQty(r4, 1);
    AddTradeOfferQty(r4, 1);
    PlayMusic(SFX_SELECT);
    RedrawTradeTrunkSelectedCardQuantities();
  }
}

static void TransferAllButOneTrunkCopiesToTradeOffer (void) {
  u16 r5 = GetTradeTrunkCardIdAtCursorOffset(2);
  u8 temp = GetTradeTrunkQty(r5);
  if (temp < 2) {
    PlayMusic(SFX_FORBIDDEN);
    ShowTradeOneOfKindForbiddenScreen();
    while (!(gNewButtons & (A_BUTTON | B_BUTTON)))
      WaitForVBlank();
    PlayMusic(SFX_CANCEL);
    SetupTradeQtyMenuScreen();
  }
  else {
    temp--;
    RemoveTradeTrunkQty(r5, temp);
    AddTradeOfferQty(r5, temp);
    PlayMusic(SFX_SELECT);
    RedrawTradeTrunkSelectedCardQuantities();
  }
}

static void TransferOneTradeOfferCopyToTrunk (void) {
  u16 r4 = GetTradeTrunkCardIdAtCursorOffset(2);
  if (!WouldUnderflowTradeOfferQty(r4, 1)) {
    RemoveTradeOfferQty(r4, 1);
    AddTradeTrunkQty(r4, 1);
    PlayMusic(SFX_SELECT);
    RedrawTradeTrunkSelectedCardQuantities();
  }
  else {
    PlayMusic(SFX_FORBIDDEN);
    RedrawTradeTrunkSelectedCardQuantities();
  }
}

static void TransferAllTradeOfferCopiesToTrunk (void) {
  u16 r5 = GetTradeTrunkCardIdAtCursorOffset(2);
  u8 temp = gTradeState.offerQty[r5];
  if (temp) {
    RemoveTradeOfferQty(r5, temp);
    AddTradeTrunkQty(r5, temp);
    PlayMusic(SFX_SELECT);
    RedrawTradeTrunkSelectedCardQuantities();
  }
  else {
    PlayMusic(SFX_FORBIDDEN);
    RedrawTradeTrunkSelectedCardQuantities();
  }
}

static void CancelTradeCardQtyMenu (void) {
  PlayMusic(SFX_CANCEL);
  WaitForVBlank();
}

static void BuildTradeTrunkSortKeysByCardId (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r1 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r1;
    gSortableEntries[i].sortKey = 800 - r1;
    if (gTradeState.trunkQty[r1] || gTradeState.offerQty[r1])
      gSortableEntries[i].sortKey += 800;
  }
}

static void BuildTradeTrunkSortKeysByTotalQty (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r3 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r3;
    temp = (gTradeState.trunkQty[r3] + gTradeState.offerQty[r3]) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r3;
  }
}

static void BuildTradeTrunkSortKeysByAtk (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = (gCardAtks[r4] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.trunkQty[r4] || gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

static void BuildTradeTrunkSortKeysByDef (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = (gCardDefs[r4] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.trunkQty[r4] || gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

static void BuildTradeTrunkSortKeysByType (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = (23 - gCardTypes[r4]) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.trunkQty[r4] || gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x4B00;
  }
}

static void BuildTradeTrunkSortKeysByAttribute (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = (256 - gCardAttributes[r4] & 0xFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.trunkQty[r4] || gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x32000;
  }
}

static void BuildTradeTrunkSortKeysByName (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - gCardSortKeyTable[gLanguage][r4];
    if (gTradeState.trunkQty[r4] || gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x320;
  }
}

static void BuildTradeTrunkSortKeysByLevel (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardLevels[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.trunkQty[r4] || gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x28A0;
  }
}

static void BuildTradeTrunkSortKeysByCost (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u32 temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardCosts[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.trunkQty[r4] || gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x03200000;
  }
}

static void BuildTradeTrunkSortKeysByEffect (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - r4;
    if (gCardMonsterEffects[r4] || gMonsterEffectFlags[r4])
      gSortableEntries[i].sortKey += 0x320;
    if (gTradeState.trunkQty[r4] || gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x640;
  }
}

static void BuildTradeTrunkCardList (void) {
  u32 i, ii;
  gTradeState.trunkCardListCount = 0;
  for (i = 0; i < 800; i++) {
    gTradeState.sortedCards[i] = i + 1;
    gTradeState.trunkCardListCount++;
  }
  ClearCardSortContext();
  gCardSortContext.cardCount = 800;
  gTradeSortHandlersTrunk[gTradeState.trunkSortMode]();
  SortCardsDescendingIfCountInRange();
  for (ii = 0; ii < gCardSortContext.cardCount; ii++)
    gTradeState.sortedCards[ii] = gSortableEntries[ii].cardId;
}

static void ResetTradeQtyMenuCursor (void) {
  gTradeState.trunkSortModeCursor = 0;
}

static u32 HasNoCardsToTrade (void) {
  u32 ret = 1;
  u16 i;
  for (i = 1; i < 801; i++)
    if (gTradeState.trunkQty[i] || gTradeState.offerQty[i]) {
      ret = 0;
      break;
    }
  return ret;
}

u32 GetTradeTrunkCardIdAtCursorOffset (unsigned arg0) {
  unsigned char arg0_u8 = arg0;
  int temp = arg0_u8 + gTradeState.trunkCursorPos - 2;
  if (temp < 0)
    temp = arg0_u8 + gTradeState.trunkCursorPos + 798;
  if (temp >= 800)
    temp -= 800;
  return gTradeState.sortedCards[(u16)temp];
}

static void MoveTradeTrunkCursorDown (u16 arg0) {
  int temp = gTradeState.trunkCursorPos + arg0;
  if (temp >= 800)
    temp -= 800;
  gTradeState.trunkCursorPos = temp;
}

static void MoveTradeTrunkCursorUp (u16 arg0) {
  int temp = gTradeState.trunkCursorPos - arg0;
  if (temp < 0)
    temp += 800;
  gTradeState.trunkCursorPos = temp;
}

static void ResetTradeTrunkCursor (void) {
  gTradeState.trunkCursorPos = 0;
}

//TODO
static inline u8 WouldExceedTradeTrunkQtyLimitInline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.trunkQty[arg0] > 250 - arg1)
    return 1;
  return 0;
}

static u8 WouldExceedTradeTrunkQtyLimit (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.trunkQty[arg0] > 250 - arg1)
    return 1;
  return 0;
}

static inline u8 WouldUnderflowTradeTrunkQtyInline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.trunkQty[arg0] < arg1)
    return 1;
  return 0;
}

static u8 WouldUnderflowTradeTrunkQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.trunkQty[arg0] < arg1)
    return 1;
  return 0;
}

void AddTradeTrunkQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!WouldExceedTradeTrunkQtyLimitInline(arg0, arg1))
    gTradeState.trunkQty[arg0] += arg1;
  else
    gTradeState.trunkQty[arg0] = 250;
}

static void RemoveTradeTrunkQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!WouldUnderflowTradeTrunkQtyInline(arg0, arg1))
    gTradeState.trunkQty[arg0] -= arg1;
  else
    gTradeState.trunkQty[arg0] = 0;
}

static int GetTradeTrunkQty (u16 arg0) {
  return gTradeState.trunkQty[arg0];
}

static void SetNextTradeTrunkSortMode (void) {
  gTradeState.trunkSortMode = gTradeTrunkSortNextB[gTradeState.trunkSortMode];
}

static void SetPreviousTradeTrunkSortMode (void) {
  gTradeState.trunkSortMode = gTradeTrunkSortNext[gTradeState.trunkSortMode];
}

static void ResortTradeTrunkCardList (void) {
  u32 i;
  ClearCardSortContext();
  gCardSortContext.cardCount = 800;
  gTradeSortHandlersTrunk[gTradeState.trunkSortMode]();
  SortCardsDescendingIfCountInRange();
  for (i = 0; i < gCardSortContext.cardCount; i++)
    gTradeState.sortedCards[i] = gSortableEntries[i].cardId;
}

static void MoveUpInTradeQtyMenu (void) {
  gTradeState.trunkSortModeCursor = gTradeTrunkCursorNextH[gTradeState.trunkSortModeCursor];
}

static void MoveDownInTradeQtyMenu (void) {
  gTradeState.trunkSortModeCursor = gTradeTrunkCursorNextG[gTradeState.trunkSortModeCursor];
}

static void MoveLeftInTradeQtyMenu (void) {
  gTradeState.trunkSortModeCursor = gTradeTrunkCursorNextF[gTradeState.trunkSortModeCursor];
}

static void MoveRightInTradeQtyMenu (void) {
  gTradeState.trunkSortModeCursor = gTradeTrunkCursorNextE[gTradeState.trunkSortModeCursor];
}

static void MoveUpInTradeTrunkSortModeMenu (void) {
  gTradeState.trunkSortModeCursor = gTradeTrunkCursorNextD[gTradeState.trunkSortModeCursor];
}

static void MoveDownInTradeTrunkSortModeMenu (void) {
  gTradeState.trunkSortModeCursor = gTradeTrunkCursorNextC[gTradeState.trunkSortModeCursor];
}

static void MoveLeftInTradeTrunkSortModeMenu (void) {
  gTradeState.trunkSortModeCursor = gTradeTrunkCursorNextB[gTradeState.trunkSortModeCursor];
}

static void MoveRightInTradeTrunkSortModeMenu (void) {
  gTradeState.trunkSortModeCursor = gTradeTrunkCursorNextA[gTradeState.trunkSortModeCursor];
}

static void CycleTradeTrunkDisplayMode (void) {
  gTradeState.trunkDisplayMode = gTradeTrunkDisplayNext[gTradeState.trunkDisplayMode];
}

void MoveTradeReceivedCursorDown (u16 arg0) {
  int test = gTradeState.receivedCursorPos + 1;
  if (test < gTradeState.receivedCardCount) {
    test = gTradeState.receivedCursorPos + arg0;
    if (test < gTradeState.receivedCardCount)
      gTradeState.receivedCursorPos = test;
    else
      gTradeState.receivedCursorPos = gTradeState.receivedCardCount - 1;
  }
  else
    gTradeState.receivedCursorPos = 0;
}

static inline void MoveTradeReceivedCursorUpInline (u16 arg0) {
  if (gTradeState.receivedCursorPos)
    if (gTradeState.receivedCursorPos < arg0)
      gTradeState.receivedCursorPos = 0;
    else
      gTradeState.receivedCursorPos -= arg0;
  else
    gTradeState.receivedCursorPos = gTradeState.receivedCardCount - 1;
}

static void SkipTradeReceivedCursorToNonZeroQtyCard (void) {
  if ((u8)HasNoReceivedCards())
    return;
  while (1) {
    u16 temp = GetTradeReceivedCardIdAtCursorOffset(2);
    if (gTradeState.receivedQty[temp])
      break;
    MoveTradeReceivedCursorUpInline(1);
  }
}

static void BuildTradeReceivedSortKeysByCardId (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r1 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r1;
    gSortableEntries[i].sortKey = 800 - r1;
    if (gTradeState.receivedQty[r1])
      gSortableEntries[i].sortKey += 800;
  }
}

static void BuildTradeReceivedSortKeysByAtk (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r2 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r2;
    temp = (gCardAtks[r2] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r2;
    if (gTradeState.receivedQty[r2])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

static void BuildTradeReceivedSortKeysByDef (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r2 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r2;
    temp = (gCardDefs[r2] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r2;
    if (gTradeState.receivedQty[r2])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

static void BuildTradeReceivedSortKeysByType (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = (23 - gCardTypes[r4]) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.receivedQty[r4])
      gSortableEntries[i].sortKey += 0x4B00;
  }
}

static void BuildTradeReceivedSortKeysByAttribute (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = (256 - gCardAttributes[r4] & 0xFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.receivedQty[r4])
      gSortableEntries[i].sortKey += 0x32000;
  }
}

static void BuildTradeReceivedSortKeysByName (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - gCardSortKeyTable[gLanguage][r4];
    if (gTradeState.receivedQty[r4])
      gSortableEntries[i].sortKey += 0x320;
  }
}

static void BuildTradeReceivedSortKeysByLevel (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardLevels[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.receivedQty[r4])
      gSortableEntries[i].sortKey += 0x28A0;
  }
}

static void BuildTradeReceivedSortKeysByCost (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u32 temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardCosts[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.receivedQty[r4])
      gSortableEntries[i].sortKey += 0x03200000;
  }
}

static void BuildTradeReceivedSortKeysByEffect (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - r4;
    if (gCardMonsterEffects[r4] || gMonsterEffectFlags[r4])
      gSortableEntries[i].sortKey += 0x320;
    if (gTradeState.receivedQty[r4])
      gSortableEntries[i].sortKey += 0x640;
  }
}

static void BuildTradeReceivedCardList (void) {
  u32 i, ii;
  gTradeState.receivedCardCount = 0;
  for (i = 0; i < 800; i++) {
    gTradeState.sortedCards[i] = i + 1;
    if (gTradeState.receivedQty[i + 1])
      gTradeState.receivedCardCount++;
  }
  ClearCardSortContext();
  gCardSortContext.cardCount = 800;
  gTradeSortHandlersReceived[gTradeState.receivedSortMode]();
  SortCardsDescendingIfCountInRange();
  for (ii = 0; ii < gCardSortContext.cardCount; ii++)
    gTradeState.sortedCards[ii] = gSortableEntries[ii].cardId;
}

void ResetTradeReceivedMenuCursor (void) {
  gTradeState.receivedQtyCursor = 0;
}

static u32 HasNoReceivedCards (void) {
  u32 ret = 1;
  u16 i;
  for (i = 1; i < 801; i++)
    if (gTradeState.receivedQty[i]) {
      ret = 0;
      break;
    }
  return ret;
}

u16 GetTradeReceivedCardIdAtCursorOffset (u8 arg0) {
  int temp = arg0 + gTradeState.receivedCursorPos - 2;
  if (temp < 0)
    return 0;
  if (temp >= 800)
    return 0;
  return gTradeState.sortedCards[temp];
}

void MoveTradeReceivedCursorUp (u16 arg0) {
  if (gTradeState.receivedCursorPos)
    if (gTradeState.receivedCursorPos < arg0)
      gTradeState.receivedCursorPos = 0;
    else
      gTradeState.receivedCursorPos -= arg0;
  else
    gTradeState.receivedCursorPos = gTradeState.receivedCardCount - 1;
}

void ResetTradeReceivedCursor (void) {
  gTradeState.receivedCursorPos = 0;
}

u8 WouldExceedTradeReceivedQtyLimit (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.receivedQty[arg0] > 250 - arg1)
    return 1;
  return 0;
}

u8 WouldUnderflowTradeReceivedQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.receivedQty[arg0] < arg1)
    return 1;
  return 0;
}

static inline u8 WouldExceedTradeReceivedQtyLimitInline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.receivedQty[arg0] > 250 - arg1)
    return 1;
  return 0;
}

static inline u8 WouldUnderflowTradeReceivedQtyInline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.receivedQty[arg0] < arg1)
    return 1;
  return 0;
}

void AddTradeReceivedQty (u32 arg0, u32 arg1) {
  u16 arg0_u16 = arg0;
  u8 arg1_u16 = arg1;
  if (!arg0_u16)
    return;
  if (arg0_u16 > 800)
    return;
  if (!WouldExceedTradeReceivedQtyLimitInline(arg0_u16, arg1_u16))
    gTradeState.receivedQty[arg0_u16] += arg1_u16;
  else
    gTradeState.receivedQty[arg0_u16] = 250;
}

static void RemoveTradeReceivedQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!WouldUnderflowTradeReceivedQtyInline(arg0, arg1))
    gTradeState.receivedQty[arg0] -= arg1;
  else
    gTradeState.receivedQty[arg0] = 0;
}

void SetNextTradeReceivedSortMode (void) {
  gTradeState.receivedSortMode = gTradeReceivedSortNextB[gTradeState.receivedSortMode];
}

void SetPreviousTradeReceivedSortMode (void) {
  gTradeState.receivedSortMode = gTradeReceivedSortNext[gTradeState.receivedSortMode];
}

void ResortTradeReceivedCardList (void) {
  u32 i;
  ClearCardSortContext();
  gCardSortContext.cardCount = 800;
  gTradeSortHandlersReceived[gTradeState.receivedSortMode]();
  SortCardsDescendingIfCountInRange();
  for (i = 0; i < gCardSortContext.cardCount; i++)
    gTradeState.sortedCards[i] = gSortableEntries[i].cardId;
}

void BuildTradeReceivedSortKeysByQty (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r3 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r3;
    temp = gTradeState.receivedQty[r3] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r3;
  }
}

void MoveUpInTradeReceivedMenu (void) {
  gTradeState.receivedQtyCursor = gTradeQtyCursorNextH[gTradeState.receivedQtyCursor];
}

void MoveDownInTradeReceivedMenu (void) {
  gTradeState.receivedQtyCursor = gTradeQtyCursorNextG[gTradeState.receivedQtyCursor];
}

void MoveLeftInTradeReceivedMenu (void) {
  gTradeState.receivedQtyCursor = gTradeQtyCursorNextF[gTradeState.receivedQtyCursor];
}

void MoveRightInTradeReceivedMenu (void) {
  gTradeState.receivedQtyCursor = gTradeQtyCursorNextE[gTradeState.receivedQtyCursor];
}

void MoveUpInTradeReceivedSortModeMenu (void) {
  gTradeState.receivedQtyCursor = gTradeQtyCursorNextD[gTradeState.receivedQtyCursor];
}

void MoveDownInTradeReceivedSortModeMenu (void) {
  gTradeState.receivedQtyCursor = gTradeQtyCursorNextC[gTradeState.receivedQtyCursor];
}

void MoveLeftInTradeReceivedSortModeMenu (void) {
  gTradeState.receivedQtyCursor = gTradeQtyCursorNextB[gTradeState.receivedQtyCursor];
}

void MoveRightInTradeReceivedSortModeMenu (void) {
  gTradeState.receivedQtyCursor = gTradeQtyCursorNextA[gTradeState.receivedQtyCursor];
}

void CycleTradeReceivedDisplayMode (void) {
  gTradeState.receivedDisplayMode = gTradeReceivedDisplayNext[gTradeState.receivedDisplayMode];
}

void MoveTradeOfferCursorDown (u16 arg0) {
  int test = gTradeState.offerCursorPos + 1;
  if (test < gTradeState.offerCardCount) {
    test = gTradeState.offerCursorPos + arg0;
    if (test < gTradeState.offerCardCount)
      gTradeState.offerCursorPos = test;
    else
      gTradeState.offerCursorPos = gTradeState.offerCardCount - 1;
  }
  else
    gTradeState.offerCursorPos = 0;
}

static inline void MoveTradeOfferCursorUpInline (u16 arg0) {
  if (gTradeState.offerCursorPos)
    if (gTradeState.offerCursorPos < arg0)
      gTradeState.offerCursorPos = 0;
    else
      gTradeState.offerCursorPos -= arg0;
  else
    gTradeState.offerCursorPos = gTradeState.offerCardCount - 1;
}

void SkipTradeOfferCursorToNonZeroQtyCard (void) {
  if ((u8)HasNoTradeOfferCards())
    return;
  while (1) {
    u16 temp = GetTradeOfferCardIdAtCursorOffset(2);
    if (gTradeState.offerQty[temp])
      break;
    MoveTradeOfferCursorUpInline(1);
  }
}

void BuildTradeOfferSortKeysByCardId (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r1 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r1;
    gSortableEntries[i].sortKey = 800 - r1;
    if (gTradeState.offerQty[r1])
      gSortableEntries[i].sortKey += 800;
  }
}

void BuildTradeOfferSortKeysByAtk (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r2 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r2;
    temp = (gCardAtks[r2] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r2;
    if (gTradeState.offerQty[r2])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

void BuildTradeOfferSortKeysByDef (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r2 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r2;
    temp = (gCardDefs[r2] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r2;
    if (gTradeState.offerQty[r2])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

void BuildTradeOfferSortKeysByType (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = (23 - gCardTypes[r4]) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x4B00;
  }
}

void BuildTradeOfferSortKeysByAttribute (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = (256 - gCardAttributes[r4] & 0xFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x32000;
  }
}

void BuildTradeOfferSortKeysByName (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - gCardSortKeyTable[gLanguage][r4];
    if (gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x320;
  }
}

void BuildTradeOfferSortKeysByLevel (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardLevels[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x28A0;
  }
}

void BuildTradeOfferSortKeysByCost (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u32 temp;
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardCosts[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x03200000;
  }
}

void BuildTradeOfferSortKeysByEffect (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = gTradeState.sortedCards[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - r4;
    if (gCardMonsterEffects[r4] || gMonsterEffectFlags[r4])
      gSortableEntries[i].sortKey += 0x320;
    if (gTradeState.offerQty[r4])
      gSortableEntries[i].sortKey += 0x640;
  }
}

void BuildTradeOfferCardList (void) {
  u32 i, ii;
  gTradeState.offerCardCount = 0;
  for (i = 0; i < 800; i++) {
    gTradeState.sortedCards[i] = i + 1;
    if (gTradeState.offerQty[i + 1])
      gTradeState.offerCardCount++;
  }
  ClearCardSortContext();
  gCardSortContext.cardCount = 800;
  gTradeSortHandlersOffer[gTradeState.offerSortMode]();
  SortCardsDescendingIfCountInRange();
  for (ii = 0; ii < gCardSortContext.cardCount; ii++)
    gTradeState.sortedCards[ii] = gSortableEntries[ii].cardId;
}

void ResetTradeOfferMenuCursor (void) {
  gTradeState.offerCursor = 0;
}

void RemoveTradeOfferCardAtCursor (void) {
  u16 offerCursorPos = gTradeState.offerCursorPos;
  for (; offerCursorPos < gTradeState.offerCardCount - 1; offerCursorPos++)
    gTradeState.sortedCards[offerCursorPos] = gTradeState.sortedCards[offerCursorPos + 1];
  gTradeState.sortedCards[offerCursorPos] = 0; // CARD_NONE
}

u32 HasNoTradeOfferCards (void) {
  u32 ret = 1;
  u16 i;
  for (i = 1; i < 801; i++)
    if (gTradeState.offerQty[i]) {
      ret = 0;
      break;
    }
  return ret;
}

u16 GetTradeOfferCardIdAtCursorOffset (u8 arg0) {
  int temp = gTradeState.offerCursorPos + arg0 - 2;
  if (temp < 0)
    return 0;
  if (temp >= gTradeState.offerCardCount)
    return 0;
  return gTradeState.sortedCards[temp];
}

void MoveTradeOfferCursorUp (u16 arg0) {
  if (gTradeState.offerCursorPos)
    if (gTradeState.offerCursorPos < arg0)
      gTradeState.offerCursorPos = 0;
    else
      gTradeState.offerCursorPos -= arg0;
  else
    gTradeState.offerCursorPos = gTradeState.offerCardCount - 1;
}

void ResetTradeOfferCursor (void) {
  gTradeState.offerCursorPos = 0;
}

u8 WouldExceedTradeOfferQtyLimit (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.offerQty[arg0] > 250 - arg1)
    return 1;
  return 0;
}

u32 WouldUnderflowTradeOfferQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.offerQty[arg0] < arg1)
    return 1;
  return 0;
}

static inline u8 WouldExceedTradeOfferQtyLimitInline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.offerQty[arg0] > 250 - arg1)
    return 1;
  return 0;
}

static inline u8 WouldUnderflowTradeOfferQtyInline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (gTradeState.offerQty[arg0] < arg1)
    return 1;
  return 0;
}

void AddTradeOfferQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!WouldExceedTradeOfferQtyLimitInline(arg0, arg1))
    gTradeState.offerQty[arg0] += arg1;
  else
    gTradeState.offerQty[arg0] = 250;
}

void RemoveTradeOfferQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!WouldUnderflowTradeOfferQtyInline(arg0, arg1))
    gTradeState.offerQty[arg0] -= arg1;
  else
    gTradeState.offerQty[arg0] = 0;
}

void IncreaseTradeOfferCardCount (u16 arg0) {
  if (800 - gTradeState.offerCardCount < arg0)
    gTradeState.offerCardCount = 800;
  else
    gTradeState.offerCardCount += arg0;
}

void DecreaseTradeOfferCardCount (u16 arg0) {
  if (gTradeState.offerCardCount < arg0)
    gTradeState.offerCardCount = 0;
  else
    gTradeState.offerCardCount -= arg0;
}

void SetNextTradeOfferSortMode (void) {
  gTradeState.offerSortMode = gTradeOfferSortNextB[gTradeState.offerSortMode];
}

void SetPreviousTradeOfferSortMode (void) {
  gTradeState.offerSortMode = gTradeOfferSortNext[gTradeState.offerSortMode];
}

void ResortTradeOfferCardList (void) {
  u32 i;
  ClearCardSortContext();
  gCardSortContext.cardCount = 800;
  gTradeSortHandlersOffer[gTradeState.offerSortMode]();
  SortCardsDescendingIfCountInRange();
  for (i = 0; i < gCardSortContext.cardCount; i++)
    gTradeState.sortedCards[i] = gSortableEntries[i].cardId;
}

void BuildTradeOfferSortKeysByQty (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r3 = gTradeState.sortedCards[i];
    int temp;
    gSortableEntries[i].cardId = r3;
    temp = gTradeState.offerQty[r3] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r3;
  }
}

void MoveUpInTradeOfferMenu (void) {
  gTradeState.offerCursor = gTradeOfferCursorNextH[gTradeState.offerCursor];
}

void MoveDownInTradeOfferMenu (void) {
  gTradeState.offerCursor = gTradeOfferCursorNextG[gTradeState.offerCursor];
}

void MoveLeftInTradeOfferMenu (void) {
  gTradeState.offerCursor = gTradeOfferCursorNextF[gTradeState.offerCursor];
}

void MoveRightInTradeOfferMenu (void) {
  gTradeState.offerCursor = gTradeOfferCursorNextE[gTradeState.offerCursor];
}

void MoveUpInTradeOfferSortModeMenu (void) {
  gTradeState.offerCursor = gTradeOfferCursorNextD[gTradeState.offerCursor];
}

void MoveDownInTradeOfferSortModeMenu (void) {
  gTradeState.offerCursor = gTradeOfferCursorNextC[gTradeState.offerCursor];
}

void MoveLeftInTradeOfferSortModeMenu (void) {
  gTradeState.offerCursor = gTradeOfferCursorNextB[gTradeState.offerCursor];
}

void MoveRightInTradeOfferSortModeMenu (void) {
  gTradeState.offerCursor = gTradeOfferCursorNextA[gTradeState.offerCursor];
}

void CycleTradeOfferDisplayMode (void) {
  gTradeState.offerDisplayMode = gTradeOfferDisplayNext[gTradeState.offerDisplayMode];
}

extern u8 gLinkSendBuffer[];
extern u8 gLinkRecvBuffer[];

extern u8 gTradeSendStaging[];
extern u8 gTrunkCardQty[];

extern u8 gTradeTitleChars[]; // {'Y', 'U', 'G', 'I', 'O', 'H'};
extern u8 gTradeMainMenuCursorTiles[];

struct TradeAnimEntry {
  u8 duration;
  u8 filler4[4];
} extern *gTradeAnimTable[];

u16 ComputeLinkDataChecksum (u8*, u32);
void InitializeLinkTransferState (void);
void TickTradeMenuBlendTimer (void);
void ResetTradeMenuBlendTimer (void);

void BuildTradeOfferLinkSendBuffer (void) {
  u32 i;
  //TODO: use initializer
  u8 arr[6]; //sizeof gTradeTitleChars
  memcpy(arr, gTradeTitleChars, 6); //sizeof arr
  InitializeLinkTransferState();
  gLinkSendBuffer[0] = 0;
  for (i = 1; i < 801; i++)
    gLinkSendBuffer[i] = gTradeSendStaging[i];
  gLinkSendBuffer[801 + 0] = arr[0];
  gLinkSendBuffer[801 + 1] = arr[1];
  gLinkSendBuffer[801 + 2] = arr[2];
  gLinkSendBuffer[801 + 3] = arr[3];
  gLinkSendBuffer[801 + 4] = arr[4];
  gLinkSendBuffer[801 + 5] = arr[5];
  gLinkState.sendBufferBase = gLinkSendBuffer;
  gLinkState.recvBufferBase = gLinkRecvBuffer;
  gLinkState.transferWordLimit = 807;
  gLinkState.dataChecksum = ComputeLinkDataChecksum(gLinkSendBuffer, 807);
}

void TickTradeMainMenuAnimationDelay (void) {
  if (!gTradeState.mainMenuAnimDelay) {
    u8 temp = gTradeMainMenuCursorTiles[gTradeState.mainMenuCursor];
    gTradeState.mainMenuAnimDelay = gTradeAnimTable[temp][gTradeState.mainMenuAnimFrame].duration;
  }
  else
    gTradeState.mainMenuAnimDelay--;
}

void AdvanceTradeMainMenuAnimation (void) {
  if (!gTradeState.mainMenuAnimDelay) {
    u8 temp = gTradeMainMenuCursorTiles[gTradeState.mainMenuCursor];
    gTradeState.mainMenuAnimFrame++;
    if (!gTradeAnimTable[temp][gTradeState.mainMenuAnimFrame].duration)
      gTradeState.mainMenuAnimFrame = 0;
  }
  TickTradeMainMenuAnimationDelay();
}

void InitTradeMenuState (void) {
  u32 i;
  for (i = 0; i < 801; i++) {
    gTradeState.trunkQty[i] = gTrunkCardQty[i];
    gTradeState.offerQty[i] = 0;
    gTradeState.receivedQty[i] = 0;
  }
  gTradeState.trunkQty[0] = 0;
  gTradeState.trunkCardListCount = 0;
  gTradeState.trunkCursorPos = 0;
  gTradeState.trunkSortModeCursor = 0;
  gTradeState.trunkDisplayMode = 0;
  gTradeState.trunkSortMode = 0;
  gTradeState.offerCardCount = 0;
  gTradeState.offerCursorPos = 0;
  gTradeState.offerCursor = 0;
  gTradeState.offerDisplayMode = 0;
  gTradeState.offerSortMode = 0;
  gTradeState.receivedCardCount = 0;
  gTradeState.receivedCursorPos = 0;
  gTradeState.receivedQtyCursor = 0;
  gTradeState.receivedDisplayMode = 0;
  gTradeState.receivedSortMode = 0;
  gTradeState.mainMenuCursor = 0;
  gTradeState.blendStepIndex = 0;
  gTradeState.blendTimer = 3;
}

void MoveTradeMainMenuCursorUp (void) {
  gTradeState.mainMenuCursor = gTradeMainMenuCursorNextB[gTradeState.mainMenuCursor];
}

void MoveTradeMainMenuCursorDown (void) {
  gTradeState.mainMenuCursor = gTradeMainMenuCursorNextA[gTradeState.mainMenuCursor];
}

void AdvanceTradeMenuBlendStep (void) {
  if (!gTradeState.blendTimer)
    gTradeState.blendStepIndex = gTradeBlendStepTable[gTradeState.blendStepIndex];
  TickTradeMenuBlendTimer();
}

void ResetTradeMenuBlend (void) {
  gTradeState.blendStepIndex = gTradeBlendStepTable[0];
  ResetTradeMenuBlendTimer();
}

void TickTradeMenuBlendTimer (void) {
  if (gTradeState.blendTimer)
    gTradeState.blendTimer--;
  else
    gTradeState.blendTimer = 3;
}

void ResetTradeMenuBlendTimer (void) {
  gTradeState.blendTimer = 3;
}

void ApplyTradeExchangeToTrunk (void) {
  u32 i;
  for (i = 1; i < 801; i++) {
    AddTradeReceivedQty(i, gLinkRecvBuffer[i]);
    RemoveCardQtyFromTrunk(i, gTradeState.offerQty[i]);
    AddCardQtyToTrunk(i, gTradeState.receivedQty[i]);
  }
}

void ResetTradeMainMenuAnimation (void) {
  u8 temp = gTradeMainMenuCursorTiles[gTradeState.mainMenuCursor];
  gTradeState.mainMenuAnimFrame = 0;
  gTradeState.mainMenuAnimDelay = gTradeAnimTable[temp][gTradeState.mainMenuAnimFrame].duration;
}

void SetTradeMainMenuCursorToExit (void) {
  gTradeState.mainMenuCursor = 3;
}

extern u16 gOamBuffer[];
void LoadTradeTrunkCardIcons(void);
void LoadTradeTrunkColumnHeaderText(void);
void LoadTradeTrunkBackgroundTiles(void);
void SetupTradeTrunkMiniCardOam(void);
void SetTradeTrunkHighlightedCardOam(void);
void SetTradeTrunkScrollbarOam(void);
void SetTradeTrunkBlending(void);

static inline void bhai (void) {
  gBG0VOFS = 0;
  gBG0HOFS = 0;
  gBG1VOFS = 0;
  gBG1HOFS = 0;
  gBG2VOFS = 0x1FD;
  gBG2HOFS = 4;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
}

void LoadTradeTrunkScreenGraphics (void) {
  u32 i;
  u16* oamBuff = gOamBuffer;
  // initializing 4 objects per iteration
  for (i = 0; i < 32; i++) {
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x100;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x100;
  }
  bhai();
  LoadTradeTrunkCardIcons();
  LoadTradeTrunkColumnHeaderText();
  LoadTradeTrunkBackgroundTiles();
  SetupTradeTrunkMiniCardOam();
  SetTradeTrunkHighlightedCardOam();
  SetTradeTrunkScrollbarOam();
  SetTradeTrunkBlending();
}

extern u8 gTradeColTableM[];
extern u8 gTradeOffsetTableM[];
__attribute__((section(".text6_80390B8")))
void DrawTradeTrunkCardId (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &gTradeColTableM[arg0];
  offset = (gTradeOffsetTableM[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  ConvertU16ToDigitBuffer(gCardInfo.id, 1);
  *ptr++ = gDigitBufferU16[0] + 7 | 0x5000;
  *ptr++ = gDigitBufferU16[1] + 7 | 0x5000;
  ptr[0] = gDigitBufferU16[2] + 7 | 0x5000;
  ptr[1] = gDigitBufferU16[3] + 7 | 0x5000;
}
void DrawTradeTrunkCardName (u8);
void DrawTradeTrunkCardLevelStars (u8);
extern u8 gTradeColTableK[];
extern u8 gTradeOffsetTableK[];
__attribute__((section(".text6_803A264")))
void DrawTradeTrunkCardTrunkQty (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &gTradeColTableK[arg0];
  offset = (gTradeOffsetTableK[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  ConvertU16ToDigitBuffer(gTradeState.trunkQty[GetTradeTrunkCardIdAtCursorOffset(arg0)], 1);
  *ptr = gDigitBufferU16[0] + 7 | 0x5000;
  ptr++;
  *ptr = gDigitBufferU16[1] + 7 | 0x5000;
  ptr[1] = gDigitBufferU16[2] + 7 | 0x5000;
}
void DrawTradeTrunkCardOfferQty (u8);
extern u8 gTradeColTableJ[];
extern u8 gTradeOffsetTableJ[];
__attribute__((section(".text6_803A2D4")))
void DrawTradeTrunkCardOfferQty (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &gTradeColTableJ[arg0];
  offset = (gTradeOffsetTableJ[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  ConvertU16ToDigitBuffer(gTradeState.offerQty[GetTradeTrunkCardIdAtCursorOffset(arg0)], 0);
  *ptr = gDigitBufferU16[2] + 7 | 0x5000;
  ptr++;
  *ptr = gDigitBufferU16[3] + 7 | 0x5000;
  ptr[1] = gDigitBufferU16[4] + 7 | 0x5000;
}

__attribute__((section(".text6_803A34C")))
void DrawTradeTrunkCardMiniCardImage (u8 arg0) {
  CopyMiniCardTiles(gBgVram.cbb4 + gTradeMiniCardTileIds[arg0] * 32, gCardInfo.id);
}

void DrawTradeTrunkSortModeLabel (void);
__attribute__((section(".text6_803A378")))
void LoadTradeTrunkColumnHeaderText (void) {
  u8 *base;
  CpuFill16(0, base = (void *)0x02004400, 32);
  CopyStringTilesToVRAMBuffer(base + 0x20, (const u8 *)0x080DDF7C, 0x901);
  CpuFill16(0x5000, base + 0x3000, 0x800);
  DrawTradeTrunkSortModeLabel();
}

void LoadTradeOfferCardIcons (void);
void LoadTradeOfferHeaderText (void);
void LoadTradeOfferBackgroundTiles (void);
void SetupTradeOfferMiniCardOam (void);
void SetTradeOfferHighlightedCardOam (void);
void SetTradeOfferScrollbarOam (void);
void SetTradeOfferBlending (void);

// Placed here (not next to its twin LoadTradeTrunkScreenGraphics) so agbcc allocates the BG
// address registers in retail order; next to the twin it swaps gBG0VOFS/gBG0HOFS.
__attribute__((section(".text6_803C03C")))
void LoadTradeOfferScreenGraphics(void) {
  u32 i;
  u16* oamBuff = gOamBuffer;
  for (i = 0; i < 32; i++) {
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x100;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x100;
  }
  gBG0VOFS = 0;
  gBG0HOFS = 0;
  gBG1VOFS = 0;
  gBG1HOFS = 0;
  gBG2VOFS = 0x1FD;
  gBG2HOFS = 4;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LoadTradeOfferCardIcons();
  LoadTradeOfferHeaderText();
  LoadTradeOfferBackgroundTiles();
  SetupTradeOfferMiniCardOam();
  SetTradeOfferHighlightedCardOam();
  SetTradeOfferScrollbarOam();
  SetTradeOfferBlending();
}

extern u16 gTradeTileIdsD[];
__attribute__((section(".text6_803BD18")))
void DrawTradeReceivedCardMiniCardImage (u8 arg0) {
  u8 *dest = gBgVram.cbb4 + gTradeTileIdsD[arg0] * 32;
  u8 val = gTradeState.receivedQty[gCardInfo.id];
  if (val != 0) {
    CopyMiniCardTiles(dest, gCardInfo.id);
  } else {
    CpuFill16(val, dest, 0x100);
    dest += 0x400;
    CpuFill16(val, dest, 0x100);
    dest += 0x400;
    CpuFill16(val, dest, 0x100);
    dest += 0x400;
    CpuFill16(val, dest, 0x100);
  }
}

void HideTradeQtyMenuCursorOam (void);
void HideTradeQtyMenuCursorWindowOam (void);
void CopyTradeTrunkScrollbarOamToWindow (void);
void ScrollTradeTrunkRowsUp (void);
void DrawTradeTrunkSortModeLabel (void);
void SetTradeTrunkSortModeCursorOam (void);
void CopyTradeTrunkSortModeCursorOamToWindow (void);
extern u8 gTradeCursorStateA;
extern void (*gTradeCursorHandlersA[])(u8);
extern u8 gTradeCursorStateC;
extern void (*gTradeCursorHandlersC[])(u8);
void DrawTradeReceivedCardId (u8);
void DrawTradeReceivedCardName (u8);

extern u8 gTradeColTableD[];
extern u8 gTradeOffsetTableC[];

__attribute__((section(".text6_803BC88")))
void DrawTradeReceivedCardLevelStars (u8 arg0) {
  u32 offset;
  u16 *ptr;
  u8 i;
  const u8 *col = &gTradeColTableD[arg0];
  offset = (gTradeOffsetTableC[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  i = 0;
  if (gTradeState.receivedQty[gCardInfo.id]) {
    for (; i <= 11 && i < gCardInfo.level; i++)
      *ptr-- = 0x5001;
  }
  for (; i <= 11; i++)
    *ptr-- = 0x5000;
}

extern u8 gTradeColTableG[];
extern u8 gTradeOffsetTableH[];

__attribute__((section(".text6_803D768")))
void DrawTradeOfferCardLevelStars (u8 arg0) {
  u32 offset;
  u16 *ptr;
  u8 i;
  const u8 *col = &gTradeColTableG[arg0];
  offset = (gTradeOffsetTableH[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  i = 0;
  if (gTradeState.offerQty[gCardInfo.id]) {
    for (; i <= 11 && i < gCardInfo.level; i++)
      *ptr-- = 0x5001;
  }
  for (; i <= 11; i++)
    *ptr-- = 0x5000;
}

extern u8 gTradeColTableB[];
extern u8 gTradeOffsetTableA[];
__attribute__((section(".text6_803AC2C")))
void DrawTradeReceivedCardQty (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &gTradeColTableB[arg0];
  offset = (gTradeOffsetTableA[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (gTradeState.receivedQty[gCardInfo.id]) {
    ConvertU16ToDigitBuffer(gTradeState.receivedQty[((u32 (*)(u8))GetTradeReceivedCardIdAtCursorOffset)(arg0)], 0);
    *ptr = gDigitBufferU16[2] + 7 | 0x5000;
    ptr++;
    *ptr = gDigitBufferU16[3] + 7 | 0x5000;
    ptr[1] = gDigitBufferU16[4] + 7 | 0x5000;
  } else {
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
  }
}

void DrawTradeReceivedCardMiniCardImage (u8);
void HideTradeReceivedSubmenuCursorOam (void);
void HideTradeReceivedSubmenuCursorWindowOam (void);
void SetTradeReceivedScrollbarOam (void);
void CopyTradeReceivedScrollbarOamToWindow (void);
void SetTradeReceivedHighlightedCardOam (void);
void DrawTradeReceivedSortModeLabel (void);
extern u8 gTradeCursorStateB;
extern void (*gTradeCursorHandlersB[])(u8);
extern void (*gTradeFuncsA[])(void);
u16 ProcessTradeReceivedSelectionInputNoRepeat (void);
void SetupTradeReceivedScreen (void);
void LoadTradeReceivedScreenGraphics (void);
void SetTradeReceivedWindowRegs (void);
void RunTradeReceivedCardSubmenu (void);
void HideTradeReceivedScrollbarWindowOam (void);
void SetTradeReceivedSubmenuBlending (void);
void SetTradeReceivedSubmenuCursorOam (void);
void CopyTradeReceivedSubmenuCursorOamToWindow (void);
void RedrawTradeReceivedSubmenuCursor (void);
u16 ProcessTradeReceivedSubmenuInputWithRepeat (void);
void CloseTradeReceivedSubmenuGraphics (void);
void RedrawTradeReceivedDisplayModeRows (void);
void RedrawTradeReceivedRowsAfterCursorMove (void);
void SelectTradeReceivedSortMode (void);
void SetupTradeReceivedSortModeScreen (void);
void SetTradeReceivedSortModeCursorOam (void);
void CopyTradeReceivedSortModeCursorOamToWindow (void);
void RedrawTradeReceivedSortModeCursor (void);
void HideTradeOfferSubmenuCursorOam (void);
void HideTradeOfferSubmenuCursorWindowOam (void);
void SetTradeOfferScrollbarOam (void);
void CopyTradeOfferScrollbarOamToWindow (void);
void SetTradeOfferHighlightedCardOam (void);
void DrawTradeOfferSortModeLabel (void);
void SetTradeOfferSortModeCursorOam (void);
void CopyTradeOfferSortModeCursorOamToWindow (void);
void LoadTradeOfferSortMenuHeader (void);
void HideTradeOfferScrollbarWindowOam (void);
void HideTradeOfferHighlightedCardOam (void);
void DrawTradeOfferCardId (u8);
void DrawTradeOfferCardName (u8);
void DrawTradeOfferCardLevelStars (u8);
void DrawTradeOfferCardQty (u8);
void DrawTradeOfferCardMiniCardImage (u8);
void CopyStarTile(void*);
void CopySwordTile(void*);
void CopyShieldTile(void*);


extern u16 gTitleBgRowsL[][30];
extern u8 gTitleTilesetD[];
extern u8 gTitleBlobA[];
extern u8 gTitleTilesetC[];
extern u16 gTitleBgRowsH[][30];
extern u16 gTitlePaletteE[];
extern u16 gTitleBgRowsJ[][30];
extern u16 gTitlePaletteF[];
extern const u8 gTradeTextTilesJ[];
extern const u8 gStringTilesGfx[];
extern u16 gTitleBgRowsG[][30];
extern const u8 gTradeTextTilesI[];
extern const u8 gTradeTextTilesH[];
extern const u8 gTradeTextTilesG[];
extern u16 gTrunkTileRows[][30];
u16 GetTileFromTileMapBuffer (u8, u8, u16);
void SetTileInTileMapBuffer(u8, u8, u16, u16);
void CopyCardIconPalette (void * dest);
extern const u8 gTradeTextTilesF[];
extern u8 gTrunkTileIndexTable[];
extern u8 *gAttributeIconTiles[][NUM_LANGUAGES];
void DrawTradeReceivedCardRows (void);
extern u16 gTradeTileIdsC[];
extern u8 gTradeQxTableA[];
extern u8 gTradeOffsetTableD[];
void DrawTradeTrunkCardRows (void);
extern u16 gTradeTileIdsB[];
extern u8 gTradeDestIndexB[];
extern u8 gTradeDestIndexA[];

__attribute__((section(".text6_803A10C")))
void ScrollTradeTrunkRowsDown (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + gTradeTileIdsB[3] * 32;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(0));
  DrawTradeTrunkCardName(0);
}

void RedrawTradeTrunkRowsAfterSortMenu (void) {
  u32 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersA;
  u8* ptr = &gTradeCursorStateA;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    DrawTradeTrunkCardId(i);
    DrawTradeTrunkCardName(i);
    DrawTradeTrunkCardLevelStars(i);
    DrawTradeTrunkCardTrunkQty(i);
    DrawTradeTrunkCardOfferQty(i);
    funcTable[*ptr](i);
    DrawTradeTrunkCardMiniCardImage(i);
  }
  HideTradeQtyMenuCursorOam();
	HideTradeQtyMenuCursorWindowOam();
	SetTradeTrunkScrollbarOam();
	CopyTradeTrunkScrollbarOamToWindow();
	SetTradeTrunkHighlightedCardOam();
	DrawTradeTrunkSortModeLabel();
  gBLDY = 4;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
	LoadCharblock3();
	LoadCharblock4();
	LoadCharblock1();
	LoadBlendingRegs();
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  REG_DISPCNT |= DISPCNT_WIN1_ON;
}

__attribute__((section(".text6_8039BDC")))
void RedrawTradeTrunkRowsAfterPageOrSortCycle (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersA;
  u8 *ptr = &gTradeCursorStateA;
  do {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    DrawTradeTrunkCardId(i);
    DrawTradeTrunkCardName(i);
    DrawTradeTrunkCardLevelStars(i);
    DrawTradeTrunkCardTrunkQty(i);
    DrawTradeTrunkCardOfferQty(i);
    funcTable[*ptr](i);
    DrawTradeTrunkCardMiniCardImage(i);
  } while (++i <= 4);
  SetTradeTrunkScrollbarOam();
  CopyTradeTrunkScrollbarOamToWindow();
  DrawTradeTrunkSortModeLabel();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock1();
  LoadCharblock3();
  LoadCharblock4();
}

void LoadTradeTrunkSortMenuHeader (void);
void HideTradeTrunkScrollbarWindowOam (void);
void HideTradeTrunkHighlightedCardOam (void);
void SetTradeTrunkSortModeBlending (void);

__attribute__((section(".text6_8039EDC")))
void SetupTradeTrunkSortModeScreen (void) {
  LoadTradeTrunkSortMenuHeader();
  HideTradeTrunkScrollbarWindowOam();
  HideTradeTrunkHighlightedCardOam();
  SetTradeTrunkSortModeCursorOam();
  CopyTradeTrunkSortModeCursorOamToWindow();
  SetTradeTrunkSortModeBlending();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT &= ~DISPCNT_WIN1_ON;
  REG_DISPCNT |= DISPCNT_BG0_ON;
}

__attribute__((section(".text6_8039F40")))
void RedrawTradeTrunkSortModeCursor (void) {
  DrawTradeTrunkSortModeLabel();
  SetTradeTrunkSortModeCursorOam();
  CopyTradeTrunkSortModeCursorOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock1();
}

__attribute__((section(".text6_8039C68")))
void RedrawTradeTrunkRowsAfterCursorUp (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersA;
  u8* ptr = &gTradeCursorStateA;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    DrawTradeTrunkCardId(i);
    DrawTradeTrunkCardLevelStars(i);
    DrawTradeTrunkCardTrunkQty(i);
    DrawTradeTrunkCardOfferQty(i);
    funcTable[*ptr](i);
    DrawTradeTrunkCardMiniCardImage(i);
  }
  ScrollTradeTrunkRowsDown();
  SetTradeTrunkScrollbarOam();
  CopyTradeTrunkScrollbarOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}

__attribute__((section(".text6_803A3D4")))
void LoadTradeTrunkBackgroundTiles (void) {
  u32 i;
  LZ77UnCompWram(gTitleTilesetD, gBgVram.cbb0);
  for (i = 0; i < 20; i++)
    CpuCopy16(gTitleBgRowsJ[i], gBgVram.cbb0 + 0x7800 + i * 64, 60);
  CpuCopy16(gTitlePaletteF, gPaletteBuffer, 128);
}

__attribute__((section(".text6_803A588")))
void SetTradeQtyMenuBlending (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803A6F8")))
void RedrawTradeReceivedRowsAfterSortMenu (void) {
  u32 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersC;
  u8 *ptr = &gTradeCursorStateC;
  for (; i < 5; i++) {
    SetCardInfo((u16)((u16 (*)(u32))GetTradeReceivedCardIdAtCursorOffset)(i));
    DrawTradeReceivedCardId(i);
    DrawTradeReceivedCardName(i);
    DrawTradeReceivedCardLevelStars(i);
    DrawTradeReceivedCardQty(i);
    funcTable[*ptr](i);
    DrawTradeReceivedCardMiniCardImage(i);
  }
  HideTradeReceivedSubmenuCursorOam();
  HideTradeReceivedSubmenuCursorWindowOam();
  SetTradeReceivedScrollbarOam();
  CopyTradeReceivedScrollbarOamToWindow();
  SetTradeReceivedHighlightedCardOam();
  DrawTradeReceivedSortModeLabel();
  gBLDY = 4;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
  LoadCharblock1();
  LoadBlendingRegs();
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  REG_DISPCNT |= DISPCNT_WIN1_ON;
}

__attribute__((section(".text6_803A7B4")))
void LoadTradeReceivedSubmenuLabels (void) {
  u32 i;
  u16 r7;
  CpuFill16(0, gBgVram.cbb0 + 0x8000, 32);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8020, gTradeTextTilesI, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(gTitleBgRowsG[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
  r7 = GetTileFromTileMapBuffer(4, 3, 0xB800) & 0xFF00;
  for (i = 0; i < 10; i++) {
    SetTileInTileMapBuffer(i + 4, 15, 0xB800, (gTrunkTileIndexTable[i] + 61) | r7);
    SetTileInTileMapBuffer(i + 4, 16, 0xB800, (gTrunkTileIndexTable[i] + 63) | r7);
  }
}

extern u8 *gTypeIconTiles[][NUM_LANGUAGES];

__attribute__((section(".text6_803A878")))
void LoadTradeReceivedCardIcons (void) {
  u8 i;
  u8 j;
  u16 tile;
  u16 *p;
  const u8 *qx;
  u32 off;
  CpuFill16(0, gBgVram.cbb0 + 0xC000, 32);
  CopyStarTile(gBgVram.cbb0 + 0xC020);
  CopySwordTile(gBgVram.cbb0 + 0xC040);
  CopyShieldTile(gBgVram.cbb0 + 0xC060);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC0E0, gTradeTextTilesF, 0x1801);
  i = 0;
  do {
    CpuCopy16(gAttributeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xC220 + i * 128, 128);
  } while (++i <= 11);
  i = 0;
  do {
    CpuCopy16(gTypeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xC820 + i * 128, 128);
  } while (++i <= 20);
  i = 0;
  do {
    CpuCopy16(gTypeIconTiles[i + 21][gLanguage], gBgVram.cbb0 + 0xD2A0 + i * 256, 256);
  } while (++i <= 2);
  CopyCardIconPalette(gPaletteBuffer + 0x50);
  CpuFill16(0x5000, gBgVram.cbb0 + 0xF800, 0x800);
  i = 0;
  do {
    tile = gTradeTileIdsC[i];
    /* Forming qx before off is load-bearing: it materialises the x-table address first, as in retail. */
    qx = gTradeQxTableA + i;
    off = (gTradeOffsetTableD[i] << 5) + 0x7C00;
    p = (u16 *)(gBgVram.cbb0 + ((off + *qx) << 1));
    j = 0;
    do {
      p[0] = (tile & 0x3FF) | 0x5000;
      p[1] = ((tile + 1) & 0x3FF) | 0x5000;
      p[32] = ((tile + 2) & 0x3FF) | 0x5000;
      p[33] = ((tile + 3) & 0x3FF) | 0x5000;
      tile += 4;
      p += 2;
    } while (++j <= 6);
  } while (++i <= 4);
  DrawTradeReceivedCardRows();
}

__attribute__((section(".text6_803B71C")))
void SetupTradeReceivedScreen (void) {
  LoadTradeReceivedScreenGraphics();
  CopyTradeReceivedScrollbarOamToWindow();
  DisableDisplay();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadVRAM();
  LoadBgOffsets();
  LoadBlendingRegs();
  REG_BG1CNT = 0x1F0D;
  REG_BG2CNT = 0x0E06;
  REG_BG3CNT = 0x0F03;
  SetTradeReceivedWindowRegs();
  REG_DISPCNT = 0xFE00;
}

__attribute__((section(".text6_803B780")))
void RedrawTradeReceivedDisplayModeRows (void) {
  u8 i = 0;
  struct TradeState *g = &gTradeState;
  void (**funcTable)(u8) = gTradeCursorHandlersC;
  u8 *ptr = &g->receivedDisplayMode;
  u16 temp;
  do {
    u8 *receivedQtyPtr;
    temp = GetTradeReceivedCardIdAtCursorOffset(i);
    receivedQtyPtr = g->receivedQty;
    if (*(u8 *)((u32)temp + (u32)receivedQtyPtr)) {
      SetCardInfo(temp);
      funcTable[*ptr](i);
    }
    i++;
  } while (i <= 4);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
}

__attribute__((section(".text6_803B7EC")))
void RedrawTradeReceivedRowsAfterCursorMove (void) {
  DrawTradeReceivedCardRows();
  SetTradeReceivedScrollbarOam();
  CopyTradeReceivedScrollbarOamToWindow();
  DrawTradeReceivedSortModeLabel();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock1();
  LoadCharblock3();
  LoadCharblock4();
}

__attribute__((section(".text6_803B924")))
void CloseTradeReceivedSubmenuGraphics (void) {
  HideTradeReceivedSubmenuCursorOam();
  HideTradeReceivedSubmenuCursorWindowOam();
  CopyTradeReceivedScrollbarOamToWindow();
  gBLDY = 4;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803B964")))
void SetupTradeReceivedSubmenuScreen (void) {
  LoadTradeReceivedSubmenuLabels();
  HideTradeReceivedScrollbarWindowOam();
  SetTradeReceivedSubmenuCursorOam();
  CopyTradeReceivedSubmenuCursorOamToWindow();
  SetTradeReceivedSubmenuBlending();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT |= DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803B9B8")))
void RedrawTradeReceivedSubmenuCursor (void) {
  SetTradeReceivedSubmenuCursorOam();
  CopyTradeReceivedSubmenuCursorOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

__attribute__((section(".text6_803B9D4")))
void RestoreTradeReceivedScreenAfterDetail (void) {
  LoadTradeReceivedScreenGraphics();
  LoadTradeReceivedSubmenuLabels();
  SetTradeReceivedSubmenuCursorOam();
  CopyTradeReceivedSubmenuCursorOamToWindow();
  SetTradeReceivedSubmenuBlending();
  DisableDisplay();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadVRAM();
  LoadBgOffsets();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_BG1CNT = 0x1F0D;
  REG_BG2CNT = 0x0E06;
  REG_BG3CNT = 0x0F03;
  SetTradeReceivedWindowRegs();
  REG_DISPCNT = 0xFF00;
}

void LoadTradeReceivedSortMenuHeader (void);
void HideTradeReceivedHighlightedCardOam (void);
void SetTradeReceivedSortModeBlending (void);

__attribute__((section(".text6_803BA50")))
void SetupTradeReceivedSortModeScreen (void) {
  LoadTradeReceivedSortMenuHeader();
  HideTradeReceivedScrollbarWindowOam();
  HideTradeReceivedHighlightedCardOam();
  SetTradeReceivedSortModeCursorOam();
  CopyTradeReceivedSortModeCursorOamToWindow();
  SetTradeReceivedSortModeBlending();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT &= ~DISPCNT_WIN1_ON;
  REG_DISPCNT |= DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803BAB4")))
void RedrawTradeReceivedSortModeCursor (void) {
  DrawTradeReceivedSortModeLabel();
  SetTradeReceivedSortModeCursorOam();
  CopyTradeReceivedSortModeCursorOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock1();
}

__attribute__((section(".text6_803BAD8")))
void LoadTradeReceivedSortMenuHeader (void) {
  u32 i;
  CpuFill16(0, gBgVram.cbb0 + 0x8000, 32);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8020, gTradeTextTilesH, 0x901);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x9920, gTradeTextTilesG, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(gTrunkTileRows[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
}

__attribute__((section(".text6_803BB4C")))
void DrawTradeReceivedCardRows (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersC;
  u8* ptr = &gTradeCursorStateC;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(i));
    DrawTradeReceivedCardId(i);
    DrawTradeReceivedCardName(i);
    DrawTradeReceivedCardLevelStars(i);
    DrawTradeReceivedCardQty(i);
    funcTable[*ptr](i);
    DrawTradeReceivedCardMiniCardImage(i);
  }
}

__attribute__((section(".text6_803BC18")))
void ScrollTradeReceivedRowsUp (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + (gTradeTileIdsC[1] << 5);
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(4));
  DrawTradeReceivedCardName(4);
}

__attribute__((section(".text6_803BBA8")))
void ScrollTradeReceivedRowsDown (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + gTradeTileIdsC[3] * 32;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(0));
  DrawTradeReceivedCardName(0);
}

__attribute__((section(".text6_803C128")))
void RedrawTradeOfferRowsAfterSortMenu (void) {
  u32 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersB;
  u8 *ptr = &gTradeCursorStateB;
  for (; i < 5; i++) {
    SetCardInfo((u16)((u16 (*)(u32))GetTradeOfferCardIdAtCursorOffset)(i));
    DrawTradeOfferCardId(i);
    DrawTradeOfferCardName(i);
    DrawTradeOfferCardLevelStars(i);
    DrawTradeOfferCardQty(i);
    funcTable[*ptr](i);
    DrawTradeOfferCardMiniCardImage(i);
  }
  HideTradeOfferSubmenuCursorOam();
  HideTradeOfferSubmenuCursorWindowOam();
  SetTradeOfferScrollbarOam();
  CopyTradeOfferScrollbarOamToWindow();
  SetTradeOfferHighlightedCardOam();
  DrawTradeOfferSortModeLabel();
  gBLDY = 4;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
  LoadCharblock1();
  LoadBlendingRegs();
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  REG_DISPCNT |= DISPCNT_WIN1_ON;
}

extern u16 gTitleBgRowsI[][30];

__attribute__((section(".text6_803C1E4")))
void LoadTradeOfferSubmenuLabels (void) {
  u32 i;
  u8 *base;
  u16 r7;

  CpuFill16(0, base = (void *)0x02008400, 32);
  CopyStringTilesToVRAMBuffer(base + 0x20, (const u8 *)gRomPtr_38, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(gTitleBgRowsI[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
  r7 = GetTileFromTileMapBuffer(4, 3, 0xB800) & 0xFF00;
  for (i = 0; i < 10; i++) {
    SetTileInTileMapBuffer(i + 4, 5, 0xB800, (gTrunkTileIndexTable[i] + 21) | r7);
    SetTileInTileMapBuffer(i + 4, 6, 0xB800, (gTrunkTileIndexTable[i] + 23) | r7);
    SetTileInTileMapBuffer(i + 4, 15, 0xB800, (gTrunkTileIndexTable[i] + 61) | r7);
    SetTileInTileMapBuffer(i + 4, 16, 0xB800, (gTrunkTileIndexTable[i] + 63) | r7);
  }
  for (i = 0; i < 14; i++) {
    SetTileInTileMapBuffer(i + 16, 5, 0xB800, (gTrunkTileIndexTable[i] + 81) | r7);
    SetTileInTileMapBuffer(i + 16, 6, 0xB800, (gTrunkTileIndexTable[i] + 83) | r7);
  }
}

extern u8 *gTypeIconTiles[][NUM_LANGUAGES];
extern u8 gTradeColTableH[];
extern u8 gTradeRowOffsetTableA[];
extern u16 gTradeTileIds[];
void DrawTradeOfferCardRows (void);

__attribute__((section(".text6_803C308")))
void LoadTradeOfferCardIcons (void) {
  u8 i;
  u8 *ptr;
  CpuFill16(0, gBgVram.cbb0 + 0xC000, 32);
  ptr = gBgVram.cbb0 + 0xC000;
  CopyStarTile(ptr + 0x20);
  CopySwordTile(ptr + 0x40);
  CopyShieldTile(ptr + 0x60);
  CopyStringTilesToVRAMBuffer(ptr + 0xE0, (const u8 *)gRomPtr_39, 0x1801);
  i = 0;
  do {
    CpuCopy16(gAttributeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xC220 + i * 128, 128);
  } while (++i <= 11);
  i = 0;
  do {
    CpuCopy16(gTypeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xC820 + i * 128, 128);
  } while (++i <= 20);
  i = 0;
  do {
    CpuCopy16(gTypeIconTiles[i + 21][gLanguage], gBgVram.cbb0 + 0xD2A0 + i * 256, 256);
  } while (++i <= 2);
  CopyCardIconPalette((void *)0x020000A0);
  CpuFill16(0x5000, gBgVram.cbb0 + 0xF800, 0x800);
  {
    u8 j;
    for (i = 0; i < 5; i++) {
      u16 tile = gTradeTileIds[i];
      u16 col = gTradeColTableH[i];
      u32 rowOff = (gTradeRowOffsetTableA[i] << 5) + 0x7C00;
      u16 *dest = (u16 *)(gBgVram.cbb0 + ((rowOff + col) << 1));
      for (j = 0; j < 7; j++) {
        dest[0] = (tile & 0x3FF) | 0x5000;
        dest[1] = ((tile + 1) & 0x3FF) | 0x5000;
        dest[32] = ((tile + 2) & 0x3FF) | 0x5000;
        dest[33] = ((tile + 3) & 0x3FF) | 0x5000;
        tile += 4;
        dest += 2;
      }
    }
  }
  DrawTradeOfferCardRows();
}

extern u8 gTradeColOffsets[];
extern u8 gTradeRowOffsets[];

__attribute__((section(".text6_803CCAC")))
void DrawTradeOfferCardBlankInfoTiles (u8 arg0) {
  u16 tile;
  u16 *dest;
  const u8 *qx;
  u32 off;
  u8 i;
  tile = gTradeTileIds[arg0] + 0x1C;
  /* Forming qx before off is load-bearing: it materialises the x-table address first, as in retail. */
  qx = gTradeColOffsets + arg0;
  off = (gTradeRowOffsets[arg0] << 5) + 0x7C00;
  dest = (u16 *)(gBgVram.cbb0 + ((off + *qx) << 1));
  i = 0;
  do {
    dest[0] = (tile & 0x3FF) | 0x5000;
    dest[1] = ((tile + 1) & 0x3FF) | 0x5000;
    dest[32] = ((tile + 2) & 0x3FF) | 0x5000;
    dest[33] = ((tile + 3) & 0x3FF) | 0x5000;
    tile += 4;
    dest += 2;
  } while (++i <= 2);
}

extern u16 gTradeOfferSortTiles[];

__attribute__((section(".text6_after_803CCAC")))
void DrawTradeOfferSortModeLabel (void) {
  u16 *dest = (u16 *)0x02007438;
  *dest = (gTradeOfferSortTiles[gTradeState.offerSortMode] & 0x3FF) | 0x5000;
  dest++;
  *dest = ((gTradeOfferSortTiles[gTradeState.offerSortMode] + 1) & 0x3FF) | 0x5000;
  dest += 31;
  *dest = ((gTradeOfferSortTiles[gTradeState.offerSortMode] + 2) & 0x3FF) | 0x5000;
  dest[1] = ((gTradeOfferSortTiles[gTradeState.offerSortMode] + 3) & 0x3FF) | 0x5000;
}

__attribute__((section(".text6_after_8039C68_803E488")))
void ShowTradeReceivedCardsScreen (void) {
  unsigned stopProcessing;
  u8 *receivedQtyPtr;
  SetupTradeReceivedScreen();
  stopProcessing = 0;
  receivedQtyPtr = gTradeState.receivedQty;
  while (stopProcessing != 1) {
    switch ((u16)ProcessTradeReceivedSelectionInputNoRepeat()) {
      case 0x40:
        MoveTradeReceivedCursorUp(1);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedRowsAfterCursorMove();
        break;
      case 0x80:
        MoveTradeReceivedCursorDown(1);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedRowsAfterCursorMove();
        break;
      case 0x140:
        MoveTradeReceivedCursorUp(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedRowsAfterCursorMove();
        break;
      case 0x180:
        MoveTradeReceivedCursorDown(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedRowsAfterCursorMove();
        break;
      case 1:
        /* Cast to a u32-returning call: retail adds the return value
           to the base with no u16 zero-extension. */
        if (*(u8 *)(((u32 (*)(u8))GetTradeReceivedCardIdAtCursorOffset)(2) + (u32)receivedQtyPtr)) {
          RunTradeReceivedCardSubmenu();
          CloseTradeReceivedSubmenuGraphics();
        }
        else {
          PlayMusic(SFX_FORBIDDEN);
          WaitForVBlank();
        }
        break;
      case 2:
        stopProcessing = 1;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case 0x200:
        CycleTradeReceivedDisplayMode();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedDisplayModeRows();
        break;
      case 8:
        SelectTradeReceivedSortMode();
        RedrawTradeReceivedRowsAfterSortMenu();
        break;
      case 4:
        SetNextTradeReceivedSortMode();
        ResortTradeReceivedCardList();
        ResetTradeReceivedCursor();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedRowsAfterCursorMove();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

asm(".section .text6_after_8039C68_803E488\n\t.byte 0, 0\n");

__attribute__((section(".text6_after_803E488_803E56C")))
void RunTradeReceivedCardSubmenu (void) {
  unsigned stopProcessing;
  u8 *ptr;
  ResetTradeReceivedMenuCursor();
  PlayMusic(SFX_SELECT);
  SetupTradeReceivedSubmenuScreen();
  stopProcessing = 0;
  ptr = &gTradeState.receivedQtyCursor;
  while (stopProcessing != 1) {
    switch ((u16)ProcessTradeReceivedSubmenuInputWithRepeat()) {
      case 0x40:
        MoveUpInTradeReceivedMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedSubmenuCursor();
        break;
      case 0x80:
        MoveDownInTradeReceivedMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedSubmenuCursor();
        break;
      case 0x20:
        MoveLeftInTradeReceivedMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedSubmenuCursor();
        break;
      case 0x10:
        MoveRightInTradeReceivedMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedSubmenuCursor();
        break;
      case 1:
        gTradeFuncsA[*ptr]();
        if (*ptr == 1)
          stopProcessing = 1;
        break;
      case 2:
        stopProcessing = 1;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case 0x200:
        CycleTradeReceivedDisplayMode();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedDisplayModeRows();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

__attribute__((section(".text6_after_803E488_803E7CC")))
u16 ProcessTradeReceivedSubmenuInputWithRepeat (void) {
  UpdateFilteredInput_WithRepeat();
  if (gNewButtons & A_BUTTON)
    return NEW_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    return NEW_B_BUTTON;
  if (gNewButtons & L_BUTTON)
    return NEW_L_BUTTON;
  if (gNewButtons & START_BUTTON)
    return NEW_START_BUTTON;
  if (gFilteredInput & DPAD_UP)
    return REPEAT_DPAD_UP;
  if (gFilteredInput & DPAD_DOWN)
    return REPEAT_DPAD_DOWN;
  if (gFilteredInput & DPAD_LEFT)
    return REPEAT_DPAD_LEFT;
  if (gFilteredInput & DPAD_RIGHT)
    return REPEAT_DPAD_RIGHT;
  return 0;
}

asm(".section .text6_after_803E488_803E7CC\n\t.byte 0, 0\n");

__attribute__((section(".text6_after_803E488_803E6F8")))
u16 ProcessTradeReceivedSelectionInputNoRepeat (void) {
  UpdateFilteredInput_NoRepeat();
  if (gNewButtons & A_BUTTON)
    return NEW_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    return NEW_B_BUTTON;
  if (gNewButtons & L_BUTTON)
    return NEW_L_BUTTON;
  if (gNewButtons & START_BUTTON)
    return NEW_START_BUTTON;
  if (gNewButtons & SELECT_BUTTON)
    return NEW_SELECT_BUTTON;
  if (gFilteredInput & DPAD_UP && gPressedButtons & R_BUTTON)
    return NEW_DPAD_UP | R_BUTTON;
  if (gFilteredInput & DPAD_DOWN && gPressedButtons & R_BUTTON)
    return NEW_DPAD_DOWN | R_BUTTON;
  if (gFilteredInput & DPAD_UP)
    return NEW_DPAD_UP;
  if (gFilteredInput & DPAD_DOWN)
    return NEW_DPAD_DOWN;
  if (gFilteredInput & DPAD_LEFT)
    return NEW_DPAD_LEFT;
  if (gFilteredInput & DPAD_RIGHT)
    return NEW_DPAD_RIGHT;
  return 0;
}

__attribute__((section(".text6_after_803E488_803E62C")))
void SelectTradeReceivedSortMode (void) {
  u8 r6;
  unsigned stopProcessing;
  gTradeState.receivedQtyCursor = gTradeState.receivedSortMode;
  r6 = gTradeState.receivedSortMode;
  PlayMusic(SFX_SELECT);
  SetupTradeReceivedSortModeScreen();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch ((u16)ProcessTradeReceivedSubmenuInputWithRepeat()) {
      case REPEAT_DPAD_UP:
        MoveUpInTradeReceivedSortModeMenu();
        switch (gTradeState.receivedQtyCursor) {
          case 10:
            gTradeState.receivedSortMode = r6;
            break;
          default:
            gTradeState.receivedSortMode = gTradeState.receivedQtyCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedSortModeCursor();
        break;
      case REPEAT_DPAD_DOWN:
        MoveDownInTradeReceivedSortModeMenu();
        switch (gTradeState.receivedQtyCursor) {
          case 10:
            gTradeState.receivedSortMode = r6;
            break;
          default:
            gTradeState.receivedSortMode = gTradeState.receivedQtyCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedSortModeCursor();
        break;
      case REPEAT_DPAD_LEFT:
        MoveLeftInTradeReceivedSortModeMenu();
        switch (gTradeState.receivedQtyCursor) {
          case 10:
            gTradeState.receivedSortMode = r6;
            break;
          default:
            gTradeState.receivedSortMode = gTradeState.receivedQtyCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedSortModeCursor();
        break;
      case REPEAT_DPAD_RIGHT:
        MoveRightInTradeReceivedSortModeMenu();
        switch (gTradeState.receivedQtyCursor) {
          case 10:
            gTradeState.receivedSortMode = r6;
            break;
          default:
            gTradeState.receivedSortMode = gTradeState.receivedQtyCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeReceivedSortModeCursor();
        break;
      case NEW_A_BUTTON:
        switch (gTradeState.receivedQtyCursor) {
          case 10:
            gTradeState.receivedSortMode = r6;
            break;
          default:
            gTradeState.receivedSortMode = gTradeState.receivedQtyCursor;
        }
        ResortTradeReceivedCardList();
        ResetTradeReceivedCursor();
        PlayMusic(SFX_SELECT);
        WaitForVBlank();
        stopProcessing = 1;
        break;
      case NEW_B_BUTTON:
      case NEW_START_BUTTON:
        gTradeState.receivedSortMode = r6;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        stopProcessing = 1;
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

void LoadTradeQtyMenuLabels (void) {
  u16 r7;
  u32 i;
  CpuFill16(0, gBgVram.cbb0 + 0x8000, 32);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8020, gTradeTextTilesJ, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(gTitleBgRowsL[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
  r7 = GetTileFromTileMapBuffer(4, 3, 0xB800) & 0xFF00;
  for (i = 0; i < 10; i++) {
    SetTileInTileMapBuffer(i + 4, 5, 0xB800, (gTrunkTileIndexTable[i] + 21) | r7);
    SetTileInTileMapBuffer(i + 4, 6, 0xB800, (gTrunkTileIndexTable[i] + 23) | r7);
    SetTileInTileMapBuffer(i + 4, 7, 0xB800, (gTrunkTileIndexTable[i] + 41) | r7);
    SetTileInTileMapBuffer(i + 4, 8, 0xB800, (gTrunkTileIndexTable[i] + 43) | r7);
    SetTileInTileMapBuffer(i + 4, 15, 0xB800, (gTrunkTileIndexTable[i] + 61) | r7);
    SetTileInTileMapBuffer(i + 4, 16, 0xB800, (gTrunkTileIndexTable[i] + 63) | r7);
  }
  for (i = 0; i < 14; i++) {
    SetTileInTileMapBuffer(i + 16, 5, 0xB800, (gTrunkTileIndexTable[i] + 81) | r7);
    SetTileInTileMapBuffer(i + 16, 6, 0xB800, (gTrunkTileIndexTable[i] + 83) | r7);
  }
  for (i = 0; i < 12; i++) {
    SetTileInTileMapBuffer(i + 16, 7, 0xB800, (gTrunkTileIndexTable[i] + 109) | r7);
    SetTileInTileMapBuffer(i + 16, 8, 0xB800, (gTrunkTileIndexTable[i] + 111) | r7);
  }
}

// In .text6c so this lands at 0x08039CE8 between asm/code3.o(.text6) and (.text6b);
// trade_menu.o(.text) itself is linked before .text6 (see ldscript.ld).
__attribute__((section(".text6c"))) void RedrawTradeTrunkRowsAfterCursorDown (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersA;
  u8* ptr = &gTradeCursorStateA;
  do {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    DrawTradeTrunkCardId(i);
    DrawTradeTrunkCardLevelStars(i);
    DrawTradeTrunkCardTrunkQty(i);
    DrawTradeTrunkCardOfferQty(i);
    funcTable[*ptr](i);
    DrawTradeTrunkCardMiniCardImage(i);
    i++;
  } while (i <= 4);
  ScrollTradeTrunkRowsUp();
  SetTradeTrunkScrollbarOam();
  CopyTradeTrunkScrollbarOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
__attribute__((section(".text6a"))) void DrawTradeTrunkCardRows (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersA;
  u8 *ptr = &gTradeCursorStateA;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    DrawTradeTrunkCardId(i);
    DrawTradeTrunkCardName(i);
    DrawTradeTrunkCardLevelStars(i);
    DrawTradeTrunkCardTrunkQty(i);
    DrawTradeTrunkCardOfferQty(i);
    funcTable[*ptr](i);
    DrawTradeTrunkCardMiniCardImage(i);
  }
}
/*
void LoadTradeTrunkCardIcons (void) {
  u8 i, j;
  CpuFill16(0, gBgVram.cbb0 + 0xC000, 32);
  CopyStarTile(gBgVram.cbb0 + 0xC020);
  CopySwordTile(gBgVram.cbb0 + 0xC040);
  CopyShieldTile(gBgVram.cbb0 + 0xC060);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC0E0, gStringTilesGfx, 0x1801);
  for (i = 0; i < 2; i++)
    CpuCopy16(gAttributeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xD2A0 + i * 256, 256);
  CopyCardIconPalette(gPaletteBuffer + 0xA0);
  CpuFill16(0x5000, gBgVram.cbb0 + 0xF7A6, 0x800);
  for (i = 0; i < 5; i++) {
    u16 r3 = gTradeTileIdsB[i];
    for (j = 0; j < 7; j++) {
      
    }
    
  }
  DrawTradeTrunkCardRows();
}
*/

__attribute__((section(".text6_803D208")))
void RedrawTradeOfferDisplayModeRows (void) {
  u8 i = 0;
  struct TradeState *data = &gTradeState;
  void (**funcTable)(u8) = gTradeCursorHandlersB;
  u8 *ptr = &data->offerDisplayMode;
  do {
    u16 idx = GetTradeOfferCardIdAtCursorOffset(i);
    u8 *tbl = data->offerQty;
    // Form the address as idx + tbl: retail adds the index first.
    if (*(u8 *)(idx + (u32)tbl)) {
      SetCardInfo(idx);
      funcTable[*ptr](i);
    }
  } while (++i <= 4);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
}

__attribute__((section(".text6_803D62C")))
void DrawTradeOfferCardRows (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersB;
  u8 *ptr = &gTradeCursorStateB;
  do {
    SetCardInfo((u16)GetTradeOfferCardIdAtCursorOffset(i));
    DrawTradeOfferCardId(i);
    DrawTradeOfferCardName(i);
    DrawTradeOfferCardLevelStars(i);
    DrawTradeOfferCardQty(i);
    funcTable[*ptr](i);
    DrawTradeOfferCardMiniCardImage(i);
  } while (++i <= 4);
}

extern u16 gTradeTileIds[];

__attribute__((section(".text6_803D688")))
void ScrollTradeOfferRowsDown (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + gTradeTileIds[3] * 32;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  SetCardInfo((u16)GetTradeOfferCardIdAtCursorOffset(0));
  DrawTradeOfferCardName(0);
}

__attribute__((section(".text6_803D274")))
void RedrawTradeOfferRowsAfterCursorMove (void) {
  DrawTradeOfferCardRows();
  SetTradeOfferScrollbarOam();
  CopyTradeOfferScrollbarOamToWindow();
  DrawTradeOfferSortModeLabel();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock1();
  LoadCharblock3();
  LoadCharblock4();
}

__attribute__((section(".text6_803D3CC")))
void CloseTradeOfferSubmenuGraphics (void) {
  HideTradeOfferSubmenuCursorOam();
  HideTradeOfferSubmenuCursorWindowOam();
  CopyTradeOfferScrollbarOamToWindow();
  gBLDY = 4;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803D40C")))
void RedrawTradeOfferRowsAfterSubmenuAction (void) {
  DrawTradeOfferCardRows();
  SetTradeOfferScrollbarOam();
  DrawTradeOfferSortModeLabel();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock1();
  LoadCharblock3();
  LoadCharblock4();
}

__attribute__((section(".text6_803D528")))
void SetupTradeOfferSortModeScreen (void) {
  LoadTradeOfferSortMenuHeader();
  HideTradeOfferScrollbarWindowOam();
  HideTradeOfferHighlightedCardOam();
  SetTradeOfferSortModeCursorOam();
  CopyTradeOfferSortModeCursorOamToWindow();
  gBLDY = 8;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT &= ~DISPCNT_WIN1_ON;
  REG_DISPCNT |= DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803D594")))
void RedrawTradeOfferSortModeCursor (void) {
  DrawTradeOfferSortModeLabel();
  SetTradeOfferSortModeCursorOam();
  CopyTradeOfferSortModeCursorOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock1();
}

__attribute__((section(".text6")))
void RedrawTradeTrunkDisplayModeRows (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersA;
  u8 *ptr = &gTradeCursorStateA;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    funcTable[*ptr](i);
  }
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
}

void LoadTradeOfferScreenGraphics (void);
void SetTradeOfferWindowRegs (void);

__attribute__((section(".text6_803D1A4")))
void SetupTradeOfferScreen (void) {
  LoadTradeOfferScreenGraphics();
  CopyTradeOfferScrollbarOamToWindow();
  DisableDisplay();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadVRAM();
  LoadBgOffsets();
  LoadBlendingRegs();
  REG_BG1CNT = 0x1F0D;
  REG_BG2CNT = 0x0E06;
  REG_BG3CNT = 0x0F03;
  SetTradeOfferWindowRegs();
  REG_DISPCNT = 0xFE00;
}
u16 ProcessTradeOfferSubmenuInputWithRepeat (void);

__attribute__((section(".text6_803EA34")))
void SelectTradeOfferSortMode (void) {
  u8 r6;
  unsigned stopProcessing;
  gTradeState.offerCursor = gTradeState.offerSortMode;
  r6 = gTradeState.offerSortMode;
  PlayMusic(SFX_SELECT);
  SetupTradeOfferSortModeScreen();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch (ProcessTradeOfferSubmenuInputWithRepeat()) {
      case NEW_DPAD_UP:
        MoveUpInTradeOfferSortModeMenu();
        switch (gTradeState.offerCursor) {
          case 10:
            gTradeState.offerSortMode = r6;
            break;
          default:
            gTradeState.offerSortMode = gTradeState.offerCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferSortModeCursor();
        break;
      case NEW_DPAD_DOWN:
        MoveDownInTradeOfferSortModeMenu();
        switch (gTradeState.offerCursor) {
          case 10:
            gTradeState.offerSortMode = r6;
            break;
          default:
            gTradeState.offerSortMode = gTradeState.offerCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferSortModeCursor();
        break;
      case NEW_DPAD_LEFT:
        MoveLeftInTradeOfferSortModeMenu();
        switch (gTradeState.offerCursor) {
          case 10:
            gTradeState.offerSortMode = r6;
            break;
          default:
            gTradeState.offerSortMode = gTradeState.offerCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferSortModeCursor();
        break;
      case NEW_DPAD_RIGHT:
        MoveRightInTradeOfferSortModeMenu();
        switch (gTradeState.offerCursor) {
          case 10:
            gTradeState.offerSortMode = r6;
            break;
          default:
            gTradeState.offerSortMode = gTradeState.offerCursor;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferSortModeCursor();
        break;
      case NEW_A_BUTTON:
        switch (gTradeState.offerCursor) {
          case 10:
            gTradeState.offerSortMode = r6;
            break;
          default:
            gTradeState.offerSortMode = gTradeState.offerCursor;
        }
        ResortTradeOfferCardList();
        ResetTradeOfferCursor();
        PlayMusic(SFX_SELECT);
        WaitForVBlank();
        stopProcessing = 1;
        break;
      case NEW_B_BUTTON:
      case NEW_START_BUTTON:
        gTradeState.offerSortMode = r6;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        stopProcessing = 1;
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

void RunTradeOfferCardSubmenu (void);
void RedrawTradeOfferRowsAfterSortMenu (void);

__attribute__((section(".text6_803EB00")))
u16 ProcessTradeOfferSelectionInputNoRepeat (void) {
  UpdateFilteredInput_NoRepeat();
  if (gNewButtons & A_BUTTON)
    return NEW_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    return NEW_B_BUTTON;
  if (gNewButtons & L_BUTTON)
    return NEW_L_BUTTON;
  if (gNewButtons & START_BUTTON)
    return NEW_START_BUTTON;
  if (gNewButtons & SELECT_BUTTON)
    return NEW_SELECT_BUTTON;
  if (gFilteredInput & DPAD_UP && gPressedButtons & R_BUTTON)
    return NEW_DPAD_UP | R_BUTTON;
  if (gFilteredInput & DPAD_DOWN && gPressedButtons & R_BUTTON)
    return NEW_DPAD_DOWN | R_BUTTON;
  if (gFilteredInput & DPAD_UP)
    return NEW_DPAD_UP;
  if (gFilteredInput & DPAD_DOWN)
    return NEW_DPAD_DOWN;
  if (gFilteredInput & DPAD_LEFT)
    return NEW_DPAD_LEFT;
  if (gFilteredInput & DPAD_RIGHT)
    return NEW_DPAD_RIGHT;
  return 0;
}

__attribute__((section(".text6_803E880")))
void ShowTradeOfferConfirmationScreen (void) {
  unsigned stopProcessing;
  SetupTradeOfferScreen();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch (ProcessTradeOfferSelectionInputNoRepeat()) {
      case NEW_DPAD_UP:
        MoveTradeOfferCursorUp(1);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferRowsAfterCursorMove();
        break;
      case NEW_DPAD_DOWN:
        MoveTradeOfferCursorDown(1);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferRowsAfterCursorMove();
        break;
      case NEW_DPAD_UP | REPEAT_R_BUTTON:
        MoveTradeOfferCursorUp(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferRowsAfterCursorMove();
        break;
      case NEW_DPAD_DOWN | REPEAT_R_BUTTON:
        MoveTradeOfferCursorDown(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferRowsAfterCursorMove();
        break;
      case NEW_A_BUTTON:
        if (gTradeState.offerQty[((u32 (*)(u8))GetTradeOfferCardIdAtCursorOffset)(2)]) {
          RunTradeOfferCardSubmenu();
          CloseTradeOfferSubmenuGraphics();
          if (!HasNoTradeOfferCards())
            break;
          stopProcessing = 1;
        }
        else {
          PlayMusic(SFX_FORBIDDEN);
          WaitForVBlank();
        }
        break;
      case NEW_B_BUTTON:
        stopProcessing = 1;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case NEW_L_BUTTON:
        CycleTradeOfferDisplayMode();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferDisplayModeRows();
        break;
      case NEW_START_BUTTON:
        SelectTradeOfferSortMode();
        RedrawTradeOfferRowsAfterSortMenu();
        break;
      case NEW_SELECT_BUTTON:
        SetNextTradeOfferSortMode();
        ResortTradeOfferCardList();
        ResetTradeOfferCursor();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferRowsAfterCursorMove();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

__attribute__((section(".text6_803D888")))
void LoadTradeOfferHeaderText (void) {
  u8 *base;

  CpuFill16(0, base = (void *)0x02004400, 32);
  CopyStringTilesToVRAMBuffer(base + 0x20, (const u8 *)gRomPtr_40, 0x901);
  CpuFill16(0x5000, base + 0x3000, 0x800);
  DrawTradeOfferSortModeLabel();
}

__attribute__((section(".text6_803D8E4")))
void LoadTradeOfferBackgroundTiles (void) {
  u32 i;
  LZ77UnCompWram(gTitleTilesetC, gBgVram.cbb0);
  for (i = 0; i < 20; i++)
    CpuCopy16(gTitleBgRowsH[i], gBgVram.cbb0 + 0x7800 + i * 64, 60);
  CpuSet(gTitlePaletteE, gPaletteBuffer, 0x40);
}


__attribute__((section(".text6_8039FD8")))
void LoadTradeTrunkSortMenuHeader (void) {
  u32 i;
  u32 off;
  void *dst;
  const void *src;
  u8 *base;

  CpuFill16(0, base = (void *)0x02008400, 32);
  CopyStringTilesToVRAMBuffer(base + 0x20, (const u8 *)0x080DDB6C, 0x901);
  base += 0x1920;
  CopyStringTilesToVRAMBuffer(base, (const u8 *)0x080DDDD8, 0x901);
  i = 0;
  off = 0;
  do {
    src = gTrunkTileRows;
    src = (void *)(off + (u32)src);
    dst = (void *)(i << 6);
    dst = (void *)((u32)dst + 0x0200BC00);
    CpuSet(src, dst, 0x1E);
    off += 0x3C;
  } while (++i <= 0x13);
}

extern u16 gTitleBgRowsK[][30];
__attribute__((section(".text6_803A04C")))
void LoadTradeOneOfKindMessageText (void) {
  u32 i;
  u32 off;
  void *dst;
  const void *src;
  u8 *base;

  CpuFill16(0, base = (void *)0x02008400, 32);
  CopyStringTilesToVRAMBuffer(base + 0x20, (const u8 *)gRomPtr_35, 0x901);
  i = 0;
  off = 0;
  do {
    src = gTitleBgRowsK;
    src = (void *)(off + (u32)src);
    dst = (void *)(i << 6);
    dst = (void *)((u32)dst + 0x0200BC00);
    CpuSet(src, dst, 0x1E);
    off += 0x3C;
  } while (++i <= 0x13);
}

__attribute__((section(".text6_803BE04")))
void LoadTradeReceivedBackgroundTiles (void) {
  u32 i;
  u32 off;
  void *dst;
  const void *src;
  LZ77UnCompWram((void *)0x08A396EC, (void *)0x02000400);
  i = 0;
  off = 0;
  do {
    src = gTitleBlobA;
    src = (void *)(off + (u32)src);
    dst = (void *)(i << 6);
    dst = (void *)((u32)dst + 0x02007C00);
    CpuSet(src, dst, 0x1E);
    off += 0x3C;
  } while (++i <= 0x13);
  CpuSet((void *)0x08A3C184, (void *)gPaletteBuffer, 0x40);
}

__attribute__((section(".text6_803BE78")))
void HideTradeReceivedHighlightedCardOam (void) {
  u16 *oam = gOamBuffer + 20;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803BF98")))
void SetTradeReceivedBlending (void) {
  gBLDCNT = 0xF2;
  gBLDALPHA = 0x10;
  gBLDY = 4;
}

__attribute__((section(".text6_803D97C")))
void HideTradeOfferScrollbarWindowOam (void) {
  u16 *oam = gOamBuffer + 44;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803DA78")))
void SetTradeOfferBlending (void) {
  gBLDCNT = 0xF2;
  gBLDALPHA = 0x10;
  gBLDY = 4;
}

__attribute__((section(".text6_after_803E7CC")))
void ShowTradeReceivedCardDetail (void) {
  PlayMusic(SFX_SELECT);
  SetCardInfo(((u32 (*)(u8))GetTradeReceivedCardIdAtCursorOffset)(2));
  ShowCardDetailView();
  RestoreTradeReceivedScreenAfterDetail();
}

asm(".section .text6_after_803E7CC\n\t.byte 0, 0\n");

__attribute__((section(".text6_803E870")))
void ExitTradeReceivedSubmenu (void) {
  PlayMusic(SFX_SELECT);
  WaitForVBlank();
}

__attribute__((section(".text6_803ED68")))
u32 ExitTradeOfferSubmenu (void) {
  PlayMusic(SFX_CANCEL);
  return 1;
}

__attribute__((section(".text6_803ED04")))
u8 ReturnAllTradeOfferCopiesToTrunk (void) {
  u8 result = 0;
  u16 idx = GetTradeOfferCardIdAtCursorOffset(2);
  u8 temp = gTradeState.offerQty[idx];
  if (!WouldUnderflowTradeOfferQty(idx, temp)) {
    RemoveTradeOfferQty(idx, temp);
    AddTradeTrunkQty(idx, temp);
    if (!gTradeState.offerQty[idx]) {
      RemoveTradeOfferCardAtCursor();
      DecreaseTradeOfferCardCount(1);
      SkipTradeOfferCursorToNonZeroQtyCard();
      result = 1;
    }
  }
  PlayMusic(SFX_SELECT);
  RedrawTradeOfferRowsAfterCursorMove();
  return result;
}



asm(".section .text6_803ED68\n\t.byte 0, 0\n");

__attribute__((section(".text6_803A5A8")))
void SetTradeTrunkSortModeBlending (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803A568")))
void SetTradeTrunkBlending (void) {
  gBLDCNT = 0xF2;
  gBLDALPHA = 0x10;
  gBLDY = 4;
}

__attribute__((section(".text6_803A5C8")))
void SetTradeTrunkWindowRegs (void) {
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x18;
  REG_WIN1H = 0x4D4;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x183F;
}

__attribute__((section(".text6_803BFB8")))
void SetTradeReceivedSubmenuBlending (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803DA98")))
void SetTradeOfferSubmenuBlending (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803DAD8")))
void SetTradeOfferWindowRegs (void) {
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x18;
  REG_WIN1H = 0x4D4;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x183F;
}

extern u8 gTitleTilesetB[];
extern u16 gTitleBgRowsF[][30];
extern u16 gTitlePaletteD[];
extern u8 gTitleTilesetA[];
extern u16 gTitleBgRowsE[][30];
extern u16 gTitleBgRowsD[][30];
extern u16 gTitleBgRowsC[][30];
extern u16 gTitleBgRowsB[][30];
extern u16 gTitleBgRowsA[][30];
extern u16 gTitlePaletteC[];
extern u8 gTitleSpriteTilesB[];
extern u16 gTitlePaletteB[];
extern u16 gTradeBlendAlpha[];
void DrawTradeMainMenuItems (void);

__attribute__((section(".text6_803DB1C")))
void LoadTradeMainMenuScreen(void) {
  u32 i;
  u16 *oamBuff = gOamBuffer;
  for (i = 0; i < 32; i++) {
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x100;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x100;
  }
  gBG0VOFS = 0;
  gBG0HOFS = 0;
  gBG1VOFS = 0;
  gBG1HOFS = 0;
  gBG2VOFS = 0;
  gBG2HOFS = 0;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  gBLDCNT = 0x8D8;
  gBLDALPHA = gTradeBlendAlpha[0];
  gBLDY = 0;
  LZ77UnCompWram(gTitleTilesetB, gBgVram.cbb0);
  for (i = 0; i < 20; i++)
    CpuCopy16(gTitleBgRowsF[i], gBgVram.cbb0 + 0xF800 + i * 64, 60);
  CpuSet(gTitlePaletteD, gPaletteBuffer, 0x40);
  LZ77UnCompWram(gTitleTilesetA, gBgVram.cbb0 + 0x8000);
  for (i = 0; i < 20; i++) {
    CpuCopy16(gTitleBgRowsE[i], gBgVram.cbb0 + 0xF000 + i * 64, 60);
    CpuCopy16(gTitleBgRowsD[i], gBgVram.cbb0 + 0xE800 + i * 64, 60);
    CpuCopy16(gTitleBgRowsC[i], gBgVram.cbb0 + 0xE000 + i * 64, 60);
    CpuCopy16(gTitleBgRowsB[i], gBgVram.cbb0 + 0xD800 + i * 64, 60);
    CpuCopy16(gTitleBgRowsA[i], gBgVram.cbb0 + 0xD000 + i * 64, 60);
  }
  CpuSet(gTitlePaletteC, gPaletteBuffer + 0x50, 0x10);
  CopySpriteTilesToObjCharBuffer(0, gTitleSpriteTilesB, 0x100);
  CpuSet(gTitlePaletteB, gPaletteBuffer + 0x100, 0x50);
  DrawTradeMainMenuItems();
  DisableDisplay();
  LoadPalettes();
  LoadVRAM();
  LoadBgOffsets();
  LoadBlendingRegs();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  REG_BG3CNT = 0x1F03;
  REG_DISPCNT = 0x1800;
}

struct TradeOamData {
  u16 attr0;
  u16 attr1;
  u16 attr2;
};

struct TradeOamFrame {
  u8 duration;
  u8 filler1[3];
  struct TradeOamData *oamData;
};

__attribute__((section(".text6_803DFE8")))
void ShowTradeNoCardsMessage (void) {
  u32 *oam = (u32 *)gOamBuffer;
  struct TradeOamData *temp = ((struct TradeOamFrame *)gTradeAnimTable[15])->oamData;
  u32 *ptr;
  *oam = ((temp->attr1 << 16) | temp->attr0) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = temp->attr2 & 0xFFFFF3FF;
  *oam |= 0x800;
  oam++;
  ptr = oam + gTradeState.mainMenuCursor * 4;
  *ptr &= 0xFFFFF3FF;
  ptr += 2;
  *ptr |= 0xC00;
  gBLDCNT |= 0x400;
  gBLDY = 4;
  REG_BG2CNT = 0x1A0A;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG2_ON;
}

__attribute__((section(".text6_803E254")))
void UpdateTradeMessageBlendAlpha (void) {
  gBLDALPHA = gTradeBlendAlphaSteps[gTradeState.blendStepIndex];
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
}

__attribute__((section(".text6_803E290")))
void SetTradeMainMenuSelectedItemOamFlags (void) {
  u32 *oam = (u32 *)gOamBuffer + 2;
  oam += gTradeState.mainMenuCursor * 4;
  *oam |= 0xC00;
  oam += 2;
  *oam |= 0xC00;
}

__attribute__((section(".text6_803E2C0")))
void ClearTradeMainMenuSelectedItemOamFirstFlag (void) {
  u32 *oam = (u32 *)gOamBuffer + 2;
  oam += gTradeState.mainMenuCursor * 4;
  *oam &= 0xFFFFF3FF;
  oam += 2;
  *oam |= 0xC00;
}

__attribute__((section(".text6_803E2F4")))
void LoadTradeMessageOamAnimation (u8 arg0) {
  u32 *oam = (u32 *)gOamBuffer;
  struct TradeOamData *temp = ((struct TradeOamFrame *)gTradeAnimTable[arg0])->oamData;
  *oam = ((temp->attr1 << 16) | temp->attr0) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = temp->attr2 & 0xFFFFF3FF;
  *oam |= 0x800;
}

__attribute__((section(".text6_803E35C")))
void ShowTradeSendingMessage (void) {
  u16 *oam = gOamBuffer;
  u32 *ptr;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam++ = 0x100;
  ptr = (u32 *)((u8 *)oam + (gTradeState.mainMenuCursor << 4));
  *ptr &= 0xFFFFF3FF;
  ptr += 2;
  *ptr |= 0xC00;
  gBLDCNT |= 0x400;
  gBLDY = 4;
  REG_BG2CNT = 0x1E0A;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG2_ON;
}

void SetTradeOfferSubmenuCursorOam (void);
void CopyTradeOfferSubmenuCursorOamToWindow (void);

extern u16 gTradeOfferOamYTableB[];
extern u16 gTradeOfferOamXTableB[];

__attribute__((section(".text6_803D04C")))
void SetTradeOfferSubmenuCursorOam (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 48);
  oam->y = gTradeOfferOamYTableB[gTradeState.offerCursor];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = gTradeOfferOamXTableB[gTradeState.offerCursor];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 1;
  oam->tileNum = 0x89;
  oam->priority = 0;
  oam->paletteNum = 11;
  oam->affineParam = 0;
}

__attribute__((section(".text6_803D43C")))
void SetupTradeOfferSubmenuScreen (void) {
  LoadTradeOfferSubmenuLabels();
  HideTradeOfferScrollbarWindowOam();
  SetTradeOfferSubmenuCursorOam();
  CopyTradeOfferSubmenuCursorOamToWindow();
  SetTradeOfferSubmenuBlending();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT |= DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803D490")))
void RedrawTradeOfferSubmenuCursor (void) {
  SetTradeOfferSubmenuCursorOam();
  CopyTradeOfferSubmenuCursorOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}
u16 ProcessTradeOfferSubmenuInputWithRepeat (void);
extern u8 (*gTradeOfferCursorFuncs[])(void);

__attribute__((section(".text6_803E96C")))
void RunTradeOfferCardSubmenu (void) {
  unsigned stopProcessing;
  ResetTradeOfferMenuCursor();
  PlayMusic(SFX_SELECT);
  SetupTradeOfferSubmenuScreen();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch (ProcessTradeOfferSubmenuInputWithRepeat()) {
      case NEW_DPAD_UP:
        MoveUpInTradeOfferMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferSubmenuCursor();
        break;
      case NEW_DPAD_DOWN:
        MoveDownInTradeOfferMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferSubmenuCursor();
        break;
      case NEW_DPAD_LEFT:
        MoveLeftInTradeOfferMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferSubmenuCursor();
        break;
      case NEW_DPAD_RIGHT:
        MoveRightInTradeOfferMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferSubmenuCursor();
        break;
      case NEW_A_BUTTON:
        if (gTradeOfferCursorFuncs[gTradeState.offerCursor]() == 1)
          stopProcessing = 1;
        break;
      case NEW_B_BUTTON:
        stopProcessing = 1;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case NEW_L_BUTTON:
        CycleTradeOfferDisplayMode();
        PlayMusic(SFX_MOVE_CURSOR);
        RedrawTradeOfferDisplayModeRows();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

__attribute__((section(".text6_803BFD8")))
void SetTradeReceivedSortModeBlending (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803BFF8")))
void SetTradeReceivedWindowRegs (void) {
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x18;
  REG_WIN1H = 0x04D4;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x183F;
}

extern u16 gTradeTrunkOamYTableB[];
extern u16 gTradeTrunkOamXTableB[];

__attribute__((section(".text6_80399C4")))
void SetTradeQtyMenuCursorOam (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 12;
  oam->y = gTradeTrunkOamYTableB[gTradeState.trunkSortModeCursor];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = gTradeTrunkOamXTableB[gTradeState.trunkSortModeCursor];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 1;
  oam->tileNum = 0x89;
  oam->priority = 0;
  oam->paletteNum = 0xB;
  oam->affineParam = 0;
}

__attribute__((section(".text6_803A448")))
void HideTradeTrunkHighlightedCardOam (void) {
  u16 *oam = &gOamBuffer[5 * 4];
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803A424")))
void CopyTradeTrunkScrollbarOamToWindow (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 40);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}


__attribute__((section(".text6_803A46C")))
void HideTradeTrunkScrollbarWindowOam (void) {
  u16 *oam = &gOamBuffer[11 * 4];
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}


__attribute__((section(".text6_803A4B4")))
void HideTradeQtyMenuCursorOam (void) {
  u16 *oam = gOamBuffer + 0x30;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803A490")))
void CopyTradeQtyMenuCursorOamToWindow (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803A4D8")))
void HideTradeQtyMenuCursorWindowOam (void) {
  u16 *oamBuff = gOamBuffer + 52;
  *oamBuff++ = 0x200;
  *oamBuff++ = 0;
  *oamBuff++ = 0;
  *oamBuff++ = 0x100;
}

__attribute__((section(".text6_803A4FC")))
void CopyTradeTrunkSortModeCursorOamToWindow (void) {
  struct OamData *src = (struct OamData *)gOamBuffer + 12;
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803BE54")))
void CopyTradeReceivedScrollbarOamToWindow (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 10;
  struct OamData *dst = oam + 1;
  dst[0] = oam[0];
  dst->objMode = ST_OAM_OBJ_WINDOW;
}

__attribute__((section(".text6_803BE9C")))
void HideTradeReceivedScrollbarWindowOam (void) {
  u16 *oam = &gOamBuffer[11 * 4];
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803D9A0")))
void CopyTradeOfferSubmenuCursorOamToWindow (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803D934")))
void CopyTradeOfferScrollbarOamToWindow (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 40);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803D958")))
void HideTradeOfferHighlightedCardOam (void) {
  u16 *oam = &gOamBuffer[5 * 4];
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803D9C4")))
void HideTradeOfferSubmenuCursorOam (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803BEC0")))
void CopyTradeReceivedSubmenuCursorOamToWindow (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803BF2C")))
void CopyTradeReceivedSortModeCursorOamToWindow (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803DA0C")))
void CopyTradeOfferSortModeCursorOamToWindow (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803D9E8")))
void HideTradeOfferSubmenuCursorWindowOam (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

extern u16 gTradeOamYTableC[];
extern u16 gTradeOamXTableC[];
extern u16 gTradeTileIdsD[];

__attribute__((section(".text6_803B31C")))
void SetupTradeReceivedMiniCardOam (void) {
  u32 i;
  void *src = (void *)gRomPtr_51;
  void *dst = (void *)0x02011500;
  void *pal;
  void *src2;
  struct OamData *oam;
  CpuSet(src, dst, 0x10);
  CpuSet((u8 *)src + 0x20, (u8 *)dst + 0x400, 0x10);
  CpuSet((void *)gRomPtr_52, pal = (void *)0x02000340, 0x10);
  src2 = (void *)gRomPtr_53;
  CpuSet(src2, (u8 *)dst + 0x20, 0x20);
  CpuSet((u8 *)src2 + 0x40, (u8 *)dst + 0x420, 0x20);
  CpuSet((void *)gRomPtr_54, (u8 *)pal + 0x20, 0x10);
  CopyMiniCardPalette((u16 *)((u8 *)pal - 0x140));
  for (i = 0; i <= 4; i++) {
    oam = (struct OamData *)gOamBuffer + i;
    oam->y = gTradeOamYTableC[i];
    oam->affineMode = 0;
    oam->objMode = 0;
    oam->mosaic = 0;
    oam->bpp = 1;
    oam->shape = 0;
    oam->x = gTradeOamXTableC[i];
    oam->pad = 0;
    oam->hflip = 0;
    oam->vflip = 0;
    oam->size = 2;
    oam->tileNum = gTradeTileIdsD[i];
    oam->priority = 3;
    oam->paletteNum = 0;
    oam->affineParam = 0;
  }
}

__attribute__((section(".text6_803B468")))
void SetTradeReceivedScrollbarOam (void) {
  struct OamData *oam;
  u16 val = gTradeState.receivedCursorPos ? (u16)(gTradeState.receivedCursorPos * 0x76 / (gTradeState.receivedCardCount - 1) + 0x18) : 0x18;
  oam = (struct OamData *)gOamBuffer + 10;
  oam->y = val;
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 2;
  oam->x = 510;
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 0;
  oam->tileNum = 0x88;
  oam->priority = 0;
  oam->paletteNum = 0xA;
  oam->affineParam = 0;
}

__attribute__((section(".text6_803B510")))
void SetTradeReceivedHighlightedCardOam (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 5;
  oam->y = gTradeOamYTableC[2];
  oam->affineMode = 0;
  oam->objMode = 2;
  oam->mosaic = 0;
  oam->bpp = 1;
  oam->shape = 0;
  oam->x = gTradeOamXTableC[2];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 2;
  oam->tileNum = gTradeTileIdsD[2];
  oam->priority = 0;
  oam->paletteNum = 0;
  oam->affineParam = 0;
}

extern u16 gTradeQtyOamYTable[];
extern u16 gTradeQtyOamXTable[];

__attribute__((section(".text6_803B66C")))
void SetTradeReceivedSortModeCursorOam (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 12;
  oam->y = gTradeQtyOamYTable[gTradeState.receivedQtyCursor];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = gTradeQtyOamXTable[gTradeState.receivedQtyCursor];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 1;
  oam->tileNum = 0x89;
  oam->priority = 0;
  oam->paletteNum = 0xB;
  oam->affineParam = 0;
}

__attribute__((section(".text6_803CEF8")))
void SetTradeOfferScrollbarOam (void) {
  struct OamData *oam;
  u16 temp;
  if (gTradeState.offerCursorPos != 0)
    temp = (u16)(gTradeState.offerCursorPos * 118 / (gTradeState.offerCardCount - 1) + 0x18);
  else
    temp = 0x18;
  oam = (struct OamData *)(gOamBuffer + 40);
  oam->y = temp;
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 2;
  oam->x = 0x1FE;
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 0;
  oam->tileNum = 0x88;
  oam->priority = 0;
  oam->paletteNum = 10;
  oam->affineParam = 0;
}

extern u16 gTradeOfferOamYTable[];
extern u16 gTradeOfferOamXTable[];

__attribute__((section(".text6_803D0F8")))
void SetTradeOfferSortModeCursorOam (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 48);
  oam->y = gTradeOfferOamYTable[gTradeState.offerCursor];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = gTradeOfferOamXTable[gTradeState.offerCursor];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 1;
  oam->tileNum = 0x89;
  oam->priority = 0;
  oam->paletteNum = 11;
  oam->affineParam = 0;
}

extern u16 gTradeOamYTable[];
extern u16 gTradeOamXTable[];
extern u16 gTradeTileIdsE[];

__attribute__((section(".text6_803CFA0")))
void SetTradeOfferHighlightedCardOam (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 20);
  oam->y = gTradeOamYTable[2];
  oam->affineMode = 0;
  oam->objMode = 2;
  oam->mosaic = 0;
  oam->bpp = 1;
  oam->shape = 0;
  oam->x = gTradeOamXTable[2];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 2;
  oam->tileNum = gTradeTileIdsE[2];
  oam->priority = 0;
  oam->paletteNum = 0;
  oam->affineParam = 0;
}

__attribute__((section(".text6_8039870")))
void SetTradeTrunkScrollbarOam (void) {
  struct OamData *oam;
  u16 temp;
  if (gTradeState.trunkCursorPos != 0)
    temp = (u16)(gTradeState.trunkCursorPos * 118 / (gTradeState.trunkCardListCount - 1) + 0x18);
  else
    temp = 0x18;
  oam = (struct OamData *)(gOamBuffer + 40);
  oam->y = temp;
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 2;
  oam->x = 0x1FE;
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 0;
  oam->tileNum = 0x88;
  oam->priority = 0;
  oam->paletteNum = 10;
  oam->affineParam = 0;
}

extern u16 gTradeOamYTableB[];
extern u16 gTradeOamXTableB[];

__attribute__((section(".text6_after_8039870")))
void SetTradeTrunkHighlightedCardOam (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 20);
  oam->y = gTradeOamYTableB[2];
  oam->affineMode = 0;
  oam->objMode = 2;
  oam->mosaic = 0;
  oam->bpp = 1;
  oam->shape = 0;
  oam->x = gTradeOamXTableB[2];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 2;
  oam->tileNum = gTradeMiniCardTileIds[2];
  oam->priority = 0;
  oam->paletteNum = 0;
  oam->affineParam = 0;
}

extern u16 gTradeBlendAlpha[];
extern u8 gTradeAnimFrameIndices[];

struct TradeOamFrameWords {
  u8 duration;
  u8 filler1[3];
  u16 *oamWords;
};

__attribute__((section(".text6_803DD68")))
void DrawTradeMainMenuItems (void) {
  u32 *oam = (u32 *)gOamBuffer + 2;
  u32 i = 0;
  struct TradeState *g = &gTradeState;
  for (; i <= 3; i++) {
    if (gTradeState.mainMenuCursor == i) {
      u16 *src = ((struct TradeOamFrameWords *)gTradeAnimTable[gTradeAnimFrameIndices[i + 4]])->oamWords;
      u32 v400;
      *oam = ((src[1] << 16) | src[0]) & 0xFFFFF3FF;
      v400 = 0x400;
      *oam |= v400;
      oam++;
      *oam = src[2] & 0xFFFFF3FF;
      do { do { *oam |= 0xC00; } while (0); } while (0);
      oam++;
      *oam = ((src[5] << 16) | src[4]) & 0xFFFFF3FF;
      *oam |= v400;
      oam++;
      *oam = src[6] & 0xFFFFF3FF;
      *oam |= 0xC00;
      oam++;
    } else {
      u16 *src = ((struct TradeOamFrameWords *)gTradeAnimTable[gTradeAnimFrameIndices[i]])->oamWords;
      *oam = (src[1] << 16) | src[0];
      *oam &= 0xFFFFF3FF;
      oam++;
      *oam = src[2] & 0xFFFFF3FF;
      do { do { *oam |= 0xC00; } while (0); } while (0);
      oam++;
      *oam = (src[5] << 16) | src[4];
      *oam &= 0xFFFFF3FF;
      oam++;
      *oam = src[6] & 0xFFFFF3FF;
      *oam |= 0xC00;
      oam++;
    }
  }
  {
    u32 temp = g->mainMenuCursor;
    u16 *src;
    temp = gTradeMainMenuCursorTiles[temp];
    src = ((struct TradeOamFrameWords *)gTradeAnimTable[temp])[g->mainMenuAnimFrame].oamWords;
    *oam = (src[1] << 16) | src[0];
    oam++;
    *oam = (((struct TradeOamFrameWords *)gTradeAnimTable[temp])[g->mainMenuAnimFrame].oamWords[2] & 0xFFFFF3FF) | 0xC00;
  }
}

__attribute__((section(".text6_after_803E094")))
void FadeTradeMenuPalettesToBlack (void) {
  unsigned short i, j;
  for (i = 0; i < 16; i++) {
    for (j = 0; j < 512; j++) {
      struct PlttData *pltt = (struct PlttData*)&gPaletteBuffer[j];
      if (pltt->r > 1)
        pltt->r -= 2;
      else
        pltt->r = 0;
      if (pltt->g > 1)
        pltt->g -= 2;
      else
        pltt->g = 0;
      if (pltt->b > 1)
        pltt->b -= 2;
      else
        pltt->b = 0;
    }
    SetVBlankCallback(LoadPalettes);
    WaitForVBlank();
  }
}

__attribute__((section(".text6_803E214")))
void UpdateTradeMainMenuBlendAndItems (void) {
  gBLDALPHA = gTradeBlendAlpha[gTradeState.blendStepIndex];
  DrawTradeMainMenuItems();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
}

__attribute__((section(".text6_8039E44")))
void RedrawTradeQtyMenuCursor (void) {
  SetTradeQtyMenuCursorOam();
  CopyTradeQtyMenuCursorOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

__attribute__((section(".text6_8039E60")))
void RestoreTradeQtyMenuScreenAfterDetail (void) {
  LoadTradeTrunkScreenGraphics();
  LoadTradeQtyMenuLabels();
  SetTradeQtyMenuCursorOam();
  CopyTradeQtyMenuCursorOamToWindow();
  SetTradeQtyMenuBlending();
  DisableDisplay();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadVRAM();
  LoadBgOffsets();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_BG1CNT = 0x1F0D;
  REG_BG2CNT = 0x0E06;
  REG_BG3CNT = 0x0F03;
  SetTradeTrunkWindowRegs();
  REG_DISPCNT = 0xFF00;
}

__attribute__((section(".text6_8039B24")))
void SetupTradeTrunkSelectionScreen (void) {
  LoadTradeTrunkScreenGraphics();
  CopyTradeTrunkScrollbarOamToWindow();
  DisableDisplay();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadVRAM();
  LoadBgOffsets();
  LoadBlendingRegs();
  REG_BG1CNT = 0x1F0D;
  REG_BG2CNT = 0x0E06;
  REG_BG3CNT = 0x0F03;
  SetTradeTrunkWindowRegs();
  REG_DISPCNT = 0xFE00;
}

__attribute__((section(".text6_8039D68")))
void RedrawTradeTrunkSelectedCardQuantities (void) {
  SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(2));
  DrawTradeTrunkCardTrunkQty(2);
  DrawTradeTrunkCardOfferQty(2);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock3();
}

__attribute__((section(".text6_8039D9C")))
void CloseTradeQtyMenuGraphics (void) {
  HideTradeQtyMenuCursorOam();
  HideTradeQtyMenuCursorWindowOam();
  CopyTradeTrunkScrollbarOamToWindow();
  gBLDY = 4;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= 0xFEFF;
}

__attribute__((section(".text6_8039DDC")))
void SetupTradeQtyMenuScreen (void) {
  LoadTradeQtyMenuLabels();
  SetTradeTrunkHighlightedCardOam();
  HideTradeTrunkScrollbarWindowOam();
  SetTradeQtyMenuCursorOam();
  CopyTradeQtyMenuCursorOamToWindow();
  SetTradeQtyMenuBlending();
  REG_DISPCNT &= 0xFEFF;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT |= DISPCNT_BG0_ON | DISPCNT_WIN1_ON;
}

extern const u8 gTradeTextTilesC[];
extern const u8 gTradeTextTilesB[];

__attribute__((section(".text6_803D5B8")))
void LoadTradeOfferSortMenuHeader (void) {
  u32 i;
  u8 *ptr;
  CpuFill16(0, gBgVram.cbb0 + 0x8000, 32);
  ptr = gBgVram.cbb0 + 0x8000;
  CopyStringTilesToVRAMBuffer(ptr + 0x20, gTradeTextTilesC, 0x901);
  CopyStringTilesToVRAMBuffer(ptr + 0x1920, gTradeTextTilesB, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(gTrunkTileRows[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
}

__attribute__((section(".text6_8038F1C")))
void LoadTradeTrunkCardIcons (void) {
  u8 i;
  u8 j;
  u16 tile;
  u16 *dest;
  u32 idx;
  CpuFill16(0, gBgVram.cbb0 + 0xC000, 32);
  CopyStarTile(gBgVram.cbb0 + 0xC020);
  CopySwordTile(gBgVram.cbb0 + 0xC040);
  CopyShieldTile(gBgVram.cbb0 + 0xC060);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC0E0, gStringTilesGfx, 0x1801);
  for (i = 0; i < 12; i++)
    CpuCopy16(gAttributeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xC220 + i * 128, 128);
  for (i = 0; i < 21; i++)
    CpuCopy16(gTypeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xC820 + i * 128, 128);
  for (i = 0; i < 3; i++)
    CpuCopy16(gTypeIconTiles[i + 21][gLanguage], gBgVram.cbb0 + 0xD2A0 + i * 256, 256);
  CopyCardIconPalette((u8 *)gPaletteBuffer + 0xA0);
  CpuFill16(0x5000, gBgVram.cbb0 + 0xF800, 0x800);
  for (i = 0; i < 5; i++) {
    tile = gTradeTileIdsB[i];
    dest = &((u16 *)&gBgVram)[gTradeDestIndexB[i] + (idx = (gTradeDestIndexA[i] << 5) + 0x7C00)];
    for (j = 0; j < 7; j++) {
      dest[0] = (tile & 0x3FF) | 0x5000;
      dest[1] = ((tile + 1) & 0x3FF) | 0x5000;
      dest[32] = ((tile + 2) & 0x3FF) | 0x5000;
      dest[33] = ((tile + 3) & 0x3FF) | 0x5000;
      tile += 4;
      dest += 2;
    }
  }
  DrawTradeTrunkCardRows();
}

__attribute__((section(".text6_803D6F8")))
void ScrollTradeOfferRowsUp (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + (gTradeTileIds[1] << 5);
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  SetCardInfo((u16)GetTradeOfferCardIdAtCursorOffset(4));
  DrawTradeOfferCardName(4);
}

extern u8 gTradeQxTableB[];
extern u8 gTradeOffsetTableE[];

__attribute__((section(".text6_803AA14")))
void DrawTradeReceivedCardId (u8 arg0) {
  u16 *p;
  const u8 *qx;
  u32 off;
  /* Forming qx before off is load-bearing: it materialises the x-table address first, as in retail. */
  qx = gTradeQxTableB + arg0;
  off = (gTradeOffsetTableE[arg0] << 5) + 0x7C00;
  p = (u16 *)(gBgVram.cbb0 + ((off + *qx) << 1));
  if (gTradeState.receivedQty[gCardInfo.id]) {
    ConvertU16ToDigitBuffer(gCardInfo.id, DIGIT_FLAG_ALIGN_LEFT);
    *p++ = (gDigitBufferU16[0] + 7) | 0x5000;
    *p++ = (gDigitBufferU16[1] + 7) | 0x5000;
    p[0] = (gDigitBufferU16[2] + 7) | 0x5000;
    p[1] = (gDigitBufferU16[3] + 7) | 0x5000;
  } else {
    *p++ = 0x5000;
    *p++ = 0x5000;
    p[0] = 0x5000;
    p[1] = 0x5000;
  }
}

__attribute__((section(".text6_803AAB0")))
void DrawTradeReceivedCardName (u8 arg0) {
  u8 buffer[44];
  u8 i = 0;
  u8 j = 0;
  const u8 *name = GetCurrentLanguageString(gCardInfo.name);

  if (gTradeState.receivedQty[gCardInfo.id] && *name && *name != '$') {
    for (;;) {
      if ((s8)name[i] < 0) {
        buffer[i] = name[i];
        i++;
      }
      buffer[i] = name[i];
      i++;
      j++;
      if (j > 0x13)
        goto end;
      if (name[i] && name[i] != '$')
        continue;
      break;
    }
  }
  while (j <= 0x13) {
    buffer[i] = ' ';
    i++;
    j++;
  }
end:
  buffer[i] = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC000 + (gTradeTileIdsC[arg0] << 5), buffer, 0x901);
}

__attribute__((section(".text6_803E094")))
void ShowTradeNoOfferCardsMessage (void) {
  u32 *oam = (u32 *)gOamBuffer;
  u16 *src = *(u16 **)((u8 *)gTradeAnimTable[14] + 4);
  u32 *p;
  *oam = ((src[1] << 16) | src[0]) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = src[2] & 0xFFFFF3FF;
  *oam |= 0x800;
  oam++;
  p = (u32 *)((u8 *)oam + (gTradeState.mainMenuCursor << 4));
  *p &= 0xFFFFF3FF;
  p += 2;
  *p |= 0xC00;
  gBLDCNT |= 0x400;
  gBLDY = 4;
  REG_BG2CNT = 0x1B0A;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG2_ON;
}

struct TradeMessageEntry {
  u8 duration;
  u8 filler1;
  u8 filler2[2];
  u16 *oamWords;
};

__attribute__((section(".text6_803DE90")))
void ShowTradeFailedMessage (void) {
  struct TradeMessageEntry *entry;
  u16 *src;
  u32 *oam = (u32 *)gOamBuffer;
  u32 *temp;
  entry = (struct TradeMessageEntry *)gTradeAnimTable[12];
  src = entry->oamWords;
  *oam = ((src[1] << 16) | src[0]) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = src[2] & 0xFFFFF3FF;
  *oam |= 0x800;
  oam++;
  temp = oam + gTradeState.mainMenuCursor * 4;
  *temp &= 0xFFFFF3FF;
  temp += 2;
  *temp |= 0xC00;
  gBLDCNT |= 0x400;
  gBLDY = 4;
  REG_BG2CNT = 0x1D0A;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG2_ON;
}

__attribute__((section(".text6_803DF3C")))
void ShowTradeSucceededMessage (void) {
  u32 *oam = (u32 *)gOamBuffer;
  struct TradeOamData *src = (struct TradeOamData *)((struct TradeMessageEntry *)gTradeAnimTable[13])->oamWords;
  u32 *ptr;
  *oam = ((src->attr1 << 16) | src->attr0) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = src->attr2 & 0xFFFFF3FF;
  *oam |= 0x800;
  oam++;
  ptr = (u32 *)((u8 *)oam + (gTradeState.mainMenuCursor << 4));
  *ptr &= 0xFFFFF3FF;
  ptr += 2;
  *ptr |= 0xC00;
  gBLDCNT |= 0x400;
  gBLDY = 4;
  REG_BG2CNT = 0x1C0A;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG2_ON;
}

extern u16 gTradeOamYTable[];
extern u16 gTradeOamXTable[];
extern u16 gTradeTileIdsE[];

__attribute__((section(".text6_803D7F8")))
void DrawTradeOfferCardMiniCardImage (u8 arg0) {
  u8 *dest = gBgVram.cbb0 + 0x10000 + gTradeTileIdsE[arg0] * 32;
  u8 flag = gTradeState.offerQty[gCardInfo.id];
  if (flag) {
    CopyMiniCardTiles(dest, gCardInfo.id);
  } else {
    CpuFill16(flag, dest, 0x100);
    dest += 0x400;
    CpuFill16(flag, dest, 0x100);
    dest += 0x400;
    CpuFill16(flag, dest, 0x100);
    dest += 0x400;
    CpuFill16(flag, dest, 0x100);
  }
}

__attribute__((section(".text6_803CDAC")))
void SetupTradeOfferMiniCardOam (void) {
  u8 *src;
  u8 *dst;
  u8 *src3;
  u8 *dst2;
  u8 *src2;
  u32 i;
  struct OamData *oam;
  src = (void *)gRomPtr_45;
  dst = (void *)0x02011500;
  CpuSet(src, dst, 0x10);
  CpuSet(src + 0x20, dst + 0x400, 0x10);
  src3 = (void *)gRomPtr_46;
  dst2 = (void *)0x02000340;
  CpuSet(src3, dst2, 0x10);
  src2 = (void *)gRomPtr_47;
  CpuSet(src2, dst + 0x20, 0x20);
  CpuSet(src2 + 0x40, dst + 0x420, 0x20);
  CpuSet((void *)gRomPtr_48, dst2 + 0x20, 0x10);
  CopyMiniCardPalette((void *)(dst2 - 0x140));
  i = 0;
  do {
    oam = &((struct OamData *)gOamBuffer)[i];
    oam->y = gTradeOamYTable[i];
    oam->affineMode = 0;
    oam->objMode = 0;
    oam->mosaic = 0;
    oam->bpp = 1;
    oam->shape = 0;
    oam->x = gTradeOamXTable[i];
    oam->pad = 0;
    oam->hflip = 0;
    oam->vflip = 0;
    oam->size = 2;
    oam->tileNum = gTradeTileIdsE[i];
    oam->priority = 3;
    oam->paletteNum = 0;
    oam->affineParam = 0;
  } while (++i <= 4);
}

extern u8 gTradeColTable[];
extern u8 gTradeRowTable[];
extern const u8 gTradeTextTilesE[];

__attribute__((section(".text6_803ACC4")))
void DrawTradeReceivedCardAtkDef (u8 arg0) {
  u16 *ptr;
  CopySwordTile(gBgVram.cbb0 + 0xC040);
  CopyShieldTile(gBgVram.cbb0 + 0xC060);
  if (gTradeState.receivedQty[gCardInfo.id]) {
    u32 offset;
    u8 col;
    u8 row;
    ConvertU16ToDigitBuffer(gCardInfo.atk, 0);
    col = gTradeColTable[arg0];
    row = gTradeRowTable[arg0];
    offset = (row << 5) + 0x7C00;
    ptr = &((u16 *)gBgVram.cbb0)[col + offset];
    *ptr = 0x5002;
    ptr++;
    *ptr = gDigitBufferU16[0] + 7 | 0x2000;
    ptr++;
    *ptr = gDigitBufferU16[1] + 7 | 0x2000;
    ptr++;
    *ptr = gDigitBufferU16[2] + 7 | 0x2000;
    ptr++;
    *ptr = gDigitBufferU16[3] + 7 | 0x2000;
    ptr[1] = gDigitBufferU16[4] + 7 | 0x2000;
    ConvertU16ToDigitBuffer(gCardInfo.def, 0);
    ptr = &((u16 *)gBgVram.cbb0)[col + 0x7C00 + ((row + 1) << 5)];
    *ptr = 0x5003;
    ptr++;
    *ptr = gDigitBufferU16[0] + 7 | 0x1000;
    ptr++;
    *ptr = gDigitBufferU16[1] + 7 | 0x1000;
    ptr++;
    *ptr = gDigitBufferU16[2] + 7 | 0x1000;
    ptr++;
    *ptr = gDigitBufferU16[3] + 7 | 0x1000;
    ptr[1] = gDigitBufferU16[4] + 7 | 0x1000;
  } else {
    u32 offset;
    u8 col;
    u8 row;
    col = gTradeColTable[arg0];
    row = gTradeRowTable[arg0];
    offset = (row << 5) + 0x7C00;
    ptr = &((u16 *)gBgVram.cbb0)[col + offset];
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
    ptr = &((u16 *)gBgVram.cbb0)[col + 0x7C00 + ((row + 1) << 5)];
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
  }
}

extern unsigned short *gTypeIconPalettes[];
extern unsigned short *gAttributeIconPalettes[];

__attribute__((section(".text6_803AE50")))
void DrawTradeReceivedCardTypeAttribute (u8 arg0) {
  u16 *dest;
  const u8 *qx;
  u32 off;
  struct CardInfo *card;
  u8 palIndex;
  u16 tile;
  u16 attrTile;
  qx = gTradeColTable + arg0;
  off = (gTradeRowTable[arg0] << 5) + 0x7C00;
  dest = (u16 *)(gBgVram.cbb0 + ((off + *qx) << 1));
  if (gTradeState.receivedQty[gCardInfo.id] != 0) {
    card = &gCardInfo;
    if ((u8)(card->type - 0x15) <= 2) {
      tile = (card->type << 3) - 0x13;
      palIndex = arg0 + 6;
      dest[0] = 0x5000;
      dest[1] = 0x5000;
      dest[2] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[3] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[4] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[5] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[32] = 0x5000;
      dest[33] = 0x5000;
      dest[34] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[35] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[36] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[37] = (palIndex << 12) | (tile & 0x3FF);
      CpuSet(gTypeIconPalettes[card->type], gPaletteBuffer + palIndex * 16, 0x10);
    } else {
      u8 pal2Index;
      tile = (card->type << 2) + 0x41;
      palIndex = arg0 + 6;
      attrTile = (card->attribute << 2) + 0x11;
      pal2Index = arg0 + 11;
      dest[0] = 0x5000;
      dest[1] = 0x5000;
      dest[2] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[3] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[4] = (pal2Index << 12) | ((attrTile++) & 0x3FF);
      dest[5] = (pal2Index << 12) | ((attrTile++) & 0x3FF);
      dest[32] = 0x5000;
      dest[33] = 0x5000;
      dest[34] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[35] = (palIndex << 12) | (tile & 0x3FF);
      dest[36] = (pal2Index << 12) | ((attrTile++) & 0x3FF);
      dest[37] = (pal2Index << 12) | (attrTile & 0x3FF);
      CpuSet(gTypeIconPalettes[card->type], gPaletteBuffer + palIndex * 16, 0x10);
      CpuSet(gAttributeIconPalettes[card->attribute], gPaletteBuffer + pal2Index * 16, 0x10);
    }
  } else {
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest += 27;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest[1] = 0x5000;
  }
}

__attribute__((section(".text6_803B0E4")))
void DrawTradeReceivedCardCost (u8 arg0) {
  struct CardInfo *card;
  u8 *buf;
  u8 *base;
  u8 x;
  u8 y;
  u32 offset;
  u16 *ptr;
  u32 t;
  buf = gBgVram.cbb0 + 0xC040;
  CopyStringTilesToVRAMBuffer(buf, gTradeTextTilesE, 0x801);
  x = gTradeColTable[arg0];
  y = gTradeRowTable[arg0];
  t = y << 5;
  t += 0x7C00;
  offset = x + t;
  offset <<= 1;
  base = buf - 0xC040;
  ptr = (u16 *)(base + offset);
  if (gTradeState.receivedQty[gCardInfo.id]) {
    *ptr++ = 0x5000;
    { int n = 2;
      /* pre-increment: the ++n dance is emitted before the folded (++n - 1)
         value, matching retail's constant order (3 in r2 before 2 in r0) */
      *ptr++ = 0x5000 | (++n - 1);
      *ptr++ = 0x5000 | (++n - 1);
      *ptr++ = 0x5000 | (++n - 1);
      *ptr++ = 0x5000 | (++n - 1);
      *ptr = 0x5000 | (++n - 1);
      ptr[1] = 0x5000; }
    ConvertU16ToDigitBuffer(gCardInfo.cost, 0);
    t = y << 5;
    t += 0x7C20;
    offset = x + t;
    ptr = (u16 *)(base + (offset << 1));
    *ptr = 0x5000;
    ptr++;
    *ptr = gDigitBufferU16[0] + 7 | 0x5000;
    ptr++;
    *ptr = gDigitBufferU16[1] + 7 | 0x5000;
    ptr++;
    *ptr = gDigitBufferU16[2] + 7 | 0x5000;
    ptr++;
    *ptr = gDigitBufferU16[3] + 7 | 0x5000;
    ptr[1] = gDigitBufferU16[4] + 7 | 0x5000;
  } else {
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr += 27;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
  }
}

__attribute__((section(".text6_803B21C")))
void DrawTradeReceivedCardBlankInfoTiles (u8 arg0) {
  u16 tile = gTradeTileIdsC[arg0] + 0x1C;
  u32 offset;
  u16 *ptr;
  u8 i;
  const u8 *col = &gTradeColTable[arg0];
  offset = (gTradeRowTable[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  i = 0;
  do {
    *ptr = (tile & 0x3FF) | 0x5000;
    ptr[1] = ((tile + 1) & 0x3FF) | 0x5000;
    ptr[32] = ((tile + 2) & 0x3FF) | 0x5000;
    ptr[33] = ((tile + 3) & 0x3FF) | 0x5000;
    tile += 4;
    ptr += 2;
    i++;
  } while (i <= 2);
}

extern u16 gTradeSortModeTiles[];

__attribute__((section(".text6_803B2A8")))
void DrawTradeReceivedSortModeLabel (void) {
  u16 *dest = (u16 *)(gBgVram.cbb1 + 0x3038);
  *dest = (gTradeSortModeTiles[gTradeState.receivedSortMode] & 0x3FF) | 0x5000;
  dest++;
  *dest = ((gTradeSortModeTiles[gTradeState.receivedSortMode] + 1) & 0x3FF) | 0x5000;
  dest += 31;
  *dest = ((gTradeSortModeTiles[gTradeState.receivedSortMode] + 2) & 0x3FF) | 0x5000;
  dest[1] = ((gTradeSortModeTiles[gTradeState.receivedSortMode] + 3) & 0x3FF) | 0x5000;
}

__attribute__((section(".text6_803EBD4")))
u16 ProcessTradeOfferSubmenuInputWithRepeat (void) {
  UpdateFilteredInput_WithRepeat();
  if (gNewButtons & A_BUTTON)
    return NEW_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    return NEW_B_BUTTON;
  if (gNewButtons & L_BUTTON)
    return NEW_L_BUTTON;
  if (gNewButtons & START_BUTTON)
    return NEW_START_BUTTON;
  if (gFilteredInput & DPAD_UP)
    return NEW_DPAD_UP;
  if (gFilteredInput & DPAD_DOWN)
    return NEW_DPAD_DOWN;
  if (gFilteredInput & DPAD_LEFT)
    return NEW_DPAD_LEFT;
  if (gFilteredInput & DPAD_RIGHT)
    return NEW_DPAD_RIGHT;
  return 0;
}


asm(".section .text6_803EBD4\n\t.byte 0, 0\n");

__attribute__((section(".text6_803BF08")))
void HideTradeReceivedSubmenuCursorWindowOam (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803BEE4")))
void HideTradeReceivedSubmenuCursorOam (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803912C")))
void DrawTradeTrunkCardName (u8 arg0) {
  u8 buffer[44];
  u8 i = 0;
  u8 j = 0;
  const u8 *name = GetCurrentLanguageString(gCardInfo.name);

  if (*name && *name != '$') {
    for (;;) {
      if ((s8)name[i] < 0) {
        buffer[i] = name[i];
        i++;
      }
      buffer[i] = name[i];
      i++;
      j++;
      if (j > 0x13)
        goto end;
      if (name[i] && name[i] != '$')
        continue;
      break;
    }
  }
  while (j <= 0x13) {
    buffer[i] = ' ';
    i++;
    j++;
  }
end:
  buffer[i] = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC000 + (gTradeTileIdsB[arg0] << 5), buffer, 0x901);
}

__attribute__((section(".text6_80391F8")))
void DrawTradeTrunkCardAtkDef (u8 arg0) {
  u32 offset;
  u16 *ptr;
  u32 x;
  u32 y;
  u8 *tile;
  u32 t;
  tile = gBgVram.cbb0 + 0xC040;
  CopySwordTile(tile);
  CopyShieldTile(tile + 0x20);
  ConvertU16ToDigitBuffer(gCardInfo.atk, DIGIT_FLAG_NONE);
  x = gTradeXTable[arg0];
  y = gTradeYTable[arg0];
  t = y << 5;
  t += 0x7C00;
  offset = x + t;
  offset <<= 1;
  tile -= 0xC040;
  ptr = (u16 *)(tile + offset);
  *ptr = 0x5002;
  ptr++;
  *ptr = gDigitBufferU16[0] + 7 | 0x2000;
  ptr++;
  *ptr = gDigitBufferU16[1] + 7 | 0x2000;
  ptr++;
  *ptr = gDigitBufferU16[2] + 7 | 0x2000;
  ptr++;
  *ptr = gDigitBufferU16[3] + 7 | 0x2000;
  ptr[1] = gDigitBufferU16[4] + 7 | 0x2000;
  ConvertU16ToDigitBuffer(gCardInfo.def, DIGIT_FLAG_NONE);
  y++;
  y <<= 5;
  y += 0x7C00;
  x += y;
  ptr = (u16 *)(tile + (x << 1));
  *ptr = 0x5003;
  ptr++;
  *ptr = gDigitBufferU16[0] + 7 | 0x1000;
  ptr++;
  *ptr = gDigitBufferU16[1] + 7 | 0x1000;
  ptr++;
  *ptr = gDigitBufferU16[2] + 7 | 0x1000;
  ptr++;
  *ptr = gDigitBufferU16[3] + 7 | 0x1000;
  ptr[1] = gDigitBufferU16[4] + 7 | 0x1000;
}

extern u8 gTradeColTableL[];
extern u8 gTradeOffsetTableL[];

__attribute__((section(".text6_803A1EC")))
void DrawTradeTrunkCardLevelStars (u8 arg0) {
  u32 offset;
  u16 *ptr;
  u8 i;
  const u8 *col = &gTradeColTableL[arg0];
  offset = (gTradeOffsetTableL[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  i = 0;
  for (; i <= 11 && i < gCardInfo.level; i++)
    *ptr-- = 0x5001;
  for (; i < 12; i++)
    *ptr-- = 0x5000;
}

extern const u8 gTradeTextTilesD[];

__attribute__((section(".text6_803BDA8")))
void LoadTradeReceivedHeaderText (void) {
  CpuFill16(0, gBgVram.cbb1, 0x20);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb1 + 0x20, gTradeTextTilesD, 0x901);
  CpuFill16(0x5000, gBgVram.cbb1 + 0x3000, 0x800);
  DrawTradeReceivedSortModeLabel();
}

__attribute__((section(".text6_803A60C")))
void LoadTradeReceivedScreenGraphics (void) {
  u16* oamBuff = gOamBuffer;
  u32 i = 0;
  u16* bg0v = &gBG0VOFS;
  u16* bg0h = &gBG0HOFS;
  u16* bg1v = &gBG1VOFS;
  u16* bg1h = &gBG1HOFS;
  u16* bg2v = &gBG2VOFS;
  u16* bg2h = &gBG2HOFS;
  u16* bg3v = &gBG3VOFS;
  u16* bg3h = &gBG3HOFS;
  for (; i < 32; i++) {
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x100;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x200;
    *oamBuff++ = 0;
    *oamBuff++ = 0;
    *oamBuff++ = 0x100;
  }
  *bg0v = 0;
  *bg0h = 0;
  *bg1v = 0;
  *bg1h = 0;
  *bg2v = 0x1FD;
  *bg2h = 4;
  *bg3v = 0;
  *bg3h = 0;
  LoadTradeReceivedCardIcons();
  LoadTradeReceivedHeaderText();
  LoadTradeReceivedBackgroundTiles();
  SetupTradeReceivedMiniCardOam();
  SetTradeReceivedHighlightedCardOam();
  SetTradeReceivedScrollbarOam();
  SetTradeReceivedBlending();
}

extern u8 gTradeXTable[];
extern u8 gTradeYTable[];
extern unsigned short *gTypeIconPalettes[];
extern unsigned short *gAttributeIconPalettes[];

__attribute__((section(".text6_8039308")))
void DrawTradeTrunkCardTypeAttribute (u8 arg0) {
  u16 *dest;
  const u8 *qx;
  u32 off;
  struct CardInfo *card;
  u8 palIndex;
  u16 tile;
  u16 attrTile;
  qx = gTradeXTable + arg0;
  off = (gTradeYTable[arg0] << 5) + 0x7C00;
  dest = (u16 *)(gBgVram.cbb0 + ((off + *qx) << 1));
  card = &gCardInfo;
  if ((u8)(card->type - 0x15) <= 2) {
    tile = (card->type << 3) - 0x13;
    palIndex = arg0 + 6;
    dest[0] = 0x5000;
    dest[1] = 0x5000;
    dest[2] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[3] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[4] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[5] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[32] = 0x5000;
    dest[33] = 0x5000;
    dest[34] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[35] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[36] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[37] = (palIndex << 12) | (tile & 0x3FF);
    CpuSet(gTypeIconPalettes[card->type], gPaletteBuffer + palIndex * 16, 0x10);
  } else {
    u8 pal2Index;
    tile = (card->type << 2) + 0x41;
    palIndex = arg0 + 6;
    attrTile = (card->attribute << 2) + 0x11;
    pal2Index = arg0 + 11;
    dest[0] = 0x5000;
    dest[1] = 0x5000;
    dest[2] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[3] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[4] = (pal2Index << 12) | ((attrTile++) & 0x3FF);
    dest[5] = (pal2Index << 12) | ((attrTile++) & 0x3FF);
    dest[32] = 0x5000;
    dest[33] = 0x5000;
    dest[34] = (palIndex << 12) | ((tile++) & 0x3FF);
    dest[35] = (palIndex << 12) | (tile & 0x3FF);
    dest[36] = (pal2Index << 12) | ((attrTile++) & 0x3FF);
    dest[37] = (pal2Index << 12) | (attrTile & 0x3FF);
    CpuSet(gTypeIconPalettes[card->type], gPaletteBuffer + palIndex * 16, 0x10);
    CpuSet(gAttributeIconPalettes[card->attribute], gPaletteBuffer + pal2Index * 16, 0x10);
  }
}

__attribute__((section(".text6_8039624")))
void DrawTradeTrunkCardBlankInfoTiles (u8 arg0) {
  u32 offset;
  u16 *ptr;
  u8 i;
  u16 tile;
  const u8 *col;
  tile = gTradeTileIdsB[arg0] + 0x1C;
  col = &gTradeXTable[arg0];
  offset = (gTradeYTable[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  i = 0;
  do {
    ptr[0] = (tile & 0x3FF) | 0x5000;
    ptr[1] = ((tile + 1) & 0x3FF) | 0x5000;
    ptr[32] = ((tile + 2) & 0x3FF) | 0x5000;
    ptr[33] = ((tile + 3) & 0x3FF) | 0x5000;
    tile += 4;
    ptr += 2;
  } while (++i <= 2);
}

extern u8 gTradeColTableI[];
extern u8 gTradeOffsetTableI[];
__attribute__((section(".text6_803C4A4")))
void DrawTradeOfferCardId (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &gTradeColTableI[arg0];
  offset = (gTradeOffsetTableI[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (gTradeState.offerQty[gCardInfo.id]) {
    ConvertU16ToDigitBuffer(gCardInfo.id, 1);
    *ptr++ = gDigitBufferU16[0] + 7 | 0x5000;
    *ptr++ = gDigitBufferU16[1] + 7 | 0x5000;
    ptr[0] = gDigitBufferU16[2] + 7 | 0x5000;
    ptr[1] = gDigitBufferU16[3] + 7 | 0x5000;
  } else {
    *ptr++ = 0x5000;
    *ptr++ = 0x5000;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
  }
}

__attribute__((section(".text6_803C540")))
void DrawTradeOfferCardName (u8 arg0) {
  u8 buffer[44];
  u8 i = 0;
  u8 j = 0;
  const u8 *name = GetCurrentLanguageString(gCardInfo.name);

  if (gTradeState.offerQty[gCardInfo.id] && *name && *name != '$') {
    for (;;) {
      if ((s8)name[i] < 0) {
        buffer[i] = name[i];
        i++;
      }
      buffer[i] = name[i];
      i++;
      j++;
      if (j > 0x13)
        goto end;
      if (name[i] && name[i] != '$')
        continue;
      break;
    }
  }
  while (j <= 0x13) {
    buffer[i] = ' ';
    i++;
    j++;
  }
end:
  buffer[i] = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC000 + (gTradeTileIds[arg0] << 5), buffer, 0x901);
}

extern u8 gTradeColTableE[];
extern u8 gTradeOffsetTableF[];
__attribute__((section(".text6_803C6BC")))
void DrawTradeOfferCardQty (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &gTradeColTableE[arg0];
  offset = (gTradeOffsetTableF[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (gTradeState.offerQty[gCardInfo.id]) {
    ConvertU16ToDigitBuffer(gTradeState.offerQty[((u32 (*)(u8))GetTradeOfferCardIdAtCursorOffset)(arg0)], 0);
    *ptr = gDigitBufferU16[2] + 7 | 0x5000;
    ptr++;
    *ptr = gDigitBufferU16[3] + 7 | 0x5000;
    ptr[1] = gDigitBufferU16[4] + 7 | 0x5000;
  } else {
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
  }
}

__attribute__((section(".text6_803ECA0")))
u32 ReturnOneTradeOfferCopyToTrunk (void) {
  u32 ret = 0;
  u16 temp = GetTradeOfferCardIdAtCursorOffset(2);
  if (!WouldUnderflowTradeOfferQty(temp, 1)) {
    RemoveTradeOfferQty(temp, 1);
    AddTradeTrunkQty(temp, 1);
    if (!gTradeState.offerQty[temp]) {
      RemoveTradeOfferCardAtCursor();
      DecreaseTradeOfferCardCount(1);
      SkipTradeOfferCursorToNonZeroQtyCard();
      ret = 1;
    }
  }
  PlayMusic(SFX_SELECT);
  RedrawTradeOfferRowsAfterSubmenuAction();
  return ret;
}

void LoadTradeOfferScreenGraphics (void);

__attribute__((section(".text6_803D4AC")))
void RestoreTradeOfferScreenAfterDetail (void) {
  LoadTradeOfferScreenGraphics();
  LoadTradeOfferSubmenuLabels();
  SetTradeOfferSubmenuCursorOam();
  CopyTradeOfferSubmenuCursorOamToWindow();
  SetTradeOfferSubmenuBlending();
  DisableDisplay();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadVRAM();
  LoadBgOffsets();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_BG1CNT = 0x1F0D;
  REG_BG2CNT = 0x0E06;
  REG_BG3CNT = 0x0F03;
  SetTradeOfferWindowRegs();
  REG_DISPCNT = 0xFF00;
}

__attribute__((section(".text6_803EC58")))
u8 ShowTradeOfferCardDetail (void) {
  PlayMusic(SFX_SELECT);
  SetCardInfo(((u32 (*)(u8))GetTradeOfferCardIdAtCursorOffset)(2));
  ShowCardDetailView();
  RestoreTradeOfferScreenAfterDetail();
  return 0;
}

extern unsigned short *gTypeIconPalettes[];
extern unsigned short *gAttributeIconPalettes[];

__attribute__((section(".text6_803C754")))
void DrawTradeOfferCardAtkDef (u8 arg0) {
  u16 *ptr;
  CopySwordTile(gBgVram.cbb0 + 0xC040);
  CopyShieldTile(gBgVram.cbb0 + 0xC060);
  if (gTradeState.offerQty[gCardInfo.id]) {
    u32 offset;
    u8 col;
    u8 row;
    ConvertU16ToDigitBuffer(gCardInfo.atk, 0);
    col = gTradeColOffsets[arg0];
    row = gTradeRowOffsets[arg0];
    offset = (row << 5) + 0x7C00;
    ptr = &((u16 *)gBgVram.cbb0)[col + offset];
    *ptr = 0x5002;
    ptr++;
    *ptr = gDigitBufferU16[0] + 7 | 0x2000;
    ptr++;
    *ptr = gDigitBufferU16[1] + 7 | 0x2000;
    ptr++;
    *ptr = gDigitBufferU16[2] + 7 | 0x2000;
    ptr++;
    *ptr = gDigitBufferU16[3] + 7 | 0x2000;
    ptr[1] = gDigitBufferU16[4] + 7 | 0x2000;
    ConvertU16ToDigitBuffer(gCardInfo.def, 0);
    ptr = &((u16 *)gBgVram.cbb0)[col + 0x7C00 + ((row + 1) << 5)];
    *ptr = 0x5003;
    ptr++;
    *ptr = gDigitBufferU16[0] + 7 | 0x1000;
    ptr++;
    *ptr = gDigitBufferU16[1] + 7 | 0x1000;
    ptr++;
    *ptr = gDigitBufferU16[2] + 7 | 0x1000;
    ptr++;
    *ptr = gDigitBufferU16[3] + 7 | 0x1000;
    ptr[1] = gDigitBufferU16[4] + 7 | 0x1000;
  } else {
    u32 offset;
    u8 col;
    u8 row;
    col = gTradeColOffsets[arg0];
    row = gTradeRowOffsets[arg0];
    offset = (row << 5) + 0x7C00;
    ptr = &((u16 *)gBgVram.cbb0)[col + offset];
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
    ptr = &((u16 *)gBgVram.cbb0)[col + 0x7C00 + ((row + 1) << 5)];
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
  }
}

__attribute__((section(".text6_803C8E0")))
void DrawTradeOfferCardTypeAttribute (u8 arg0) {
  u16 *dest;
  const u8 *qx;
  u32 off;
  struct CardInfo *card;
  u8 palIndex;
  u16 tile;
  u16 attrTile;
  qx = gTradeColOffsets + arg0;
  off = (gTradeRowOffsets[arg0] << 5) + 0x7C00;
  dest = (u16 *)(gBgVram.cbb0 + ((off + *qx) << 1));
  if (gTradeState.offerQty[gCardInfo.id] != 0) {
    card = &gCardInfo;
    if ((u8)(card->type - 0x15) <= 2) {
      tile = (card->type << 3) - 0x13;
      palIndex = arg0 + 6;
      dest[0] = 0x5000;
      dest[1] = 0x5000;
      dest[2] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[3] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[4] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[5] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[32] = 0x5000;
      dest[33] = 0x5000;
      dest[34] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[35] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[36] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[37] = (palIndex << 12) | (tile & 0x3FF);
      CpuSet(gTypeIconPalettes[card->type], gPaletteBuffer + palIndex * 16, 0x10);
    } else {
      u8 pal2Index;
      tile = (card->type << 2) + 0x41;
      palIndex = arg0 + 6;
      attrTile = (card->attribute << 2) + 0x11;
      pal2Index = arg0 + 11;
      dest[0] = 0x5000;
      dest[1] = 0x5000;
      dest[2] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[3] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[4] = (pal2Index << 12) | ((attrTile++) & 0x3FF);
      dest[5] = (pal2Index << 12) | ((attrTile++) & 0x3FF);
      dest[32] = 0x5000;
      dest[33] = 0x5000;
      dest[34] = (palIndex << 12) | ((tile++) & 0x3FF);
      dest[35] = (palIndex << 12) | (tile & 0x3FF);
      dest[36] = (pal2Index << 12) | ((attrTile++) & 0x3FF);
      dest[37] = (pal2Index << 12) | (attrTile & 0x3FF);
      CpuSet(gTypeIconPalettes[card->type], gPaletteBuffer + palIndex * 16, 0x10);
      CpuSet(gAttributeIconPalettes[card->attribute], gPaletteBuffer + pal2Index * 16, 0x10);
    }
  } else {
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest += 27;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest++;
    *dest = 0x5000;
    dest[1] = 0x5000;
  }
}

__attribute__((section(".text6_8039F64")))
void ShowTradeOneOfKindForbiddenScreen (void) {
  LoadTradeOneOfKindMessageText();
  HideTradeTrunkScrollbarWindowOam();
  HideTradeTrunkHighlightedCardOam();
  HideTradeQtyMenuCursorOam();
  HideTradeQtyMenuCursorWindowOam();
  SetTradeTrunkSortModeBlending();
  REG_DISPCNT &= 0xFEFF;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT &= ~DISPCNT_WIN1_ON;
  REG_DISPCNT |= DISPCNT_BG0_ON;
}

extern u16 gTradeTrunkSortTiles[];

__attribute__((section(".text6_80396B0")))
void DrawTradeTrunkSortModeLabel (void) {
  u16 *ptr = (u16 *)(gBgVram.cbb1 + 0x3038);
  *ptr = (gTradeTrunkSortTiles[gTradeState.trunkSortMode] & 0x3FF) | 0x5000;
  ptr++;
  *ptr = ((gTradeTrunkSortTiles[gTradeState.trunkSortMode] + 1) & 0x3FF) | 0x5000;
  ptr += 31;
  *ptr = ((gTradeTrunkSortTiles[gTradeState.trunkSortMode] + 2) & 0x3FF) | 0x5000;
  ptr[1] = ((gTradeTrunkSortTiles[gTradeState.trunkSortMode] + 3) & 0x3FF) | 0x5000;
}

__attribute__((section(".text6_803A17C")))
void ScrollTradeTrunkRowsUp (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + (gTradeTileIdsB[1] << 5);
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(4));
  DrawTradeTrunkCardName(4);
}

__attribute__((section(".text6_803E3FC")))
void HideTradeMessageScreen (void) {
  u16 *oam = gOamBuffer;
  u32 *ptr;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam++ = 0x100;
  ptr = (u32 *)oam + gTradeState.mainMenuCursor * 4;
  *ptr |= 0xC00;
  ptr += 2;
  *ptr |= 0xC00;
  gBLDCNT &= 0xFBFF;
  gBLDY = 0;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  REG_DISPCNT &= 0xFBFF;
  LoadBlendingRegs();
}

extern u16 gTradeOamYTableB[];
extern u16 gTradeOamXTableB[];

__attribute__((section(".text6_8039724")))
void SetupTradeTrunkMiniCardOam (void) {
  u32 i;
  void *src = (void *)gRomPtr_41;
  void *dst = (void *)0x02011500;
  void *pal;
  void *src2;
  struct OamData *oam;
  CpuSet(src, dst, 0x10);
  CpuSet((u8 *)src + 0x20, (u8 *)dst + 0x400, 0x10);
  CpuSet((void *)gRomPtr_42, pal = (void *)0x02000340, 0x10);
  src2 = (void *)gRomPtr_43;
  CpuSet(src2, (u8 *)dst + 0x20, 0x20);
  CpuSet((u8 *)src2 + 0x40, (u8 *)dst + 0x420, 0x20);
  CpuSet((void *)gRomPtr_44, (u8 *)pal + 0x20, 0x10);
  CopyMiniCardPalette((u16 *)((u8 *)pal - 0x140));
  for (i = 0; i <= 4; i++) {
    oam = (struct OamData *)gOamBuffer + i;
    oam->y = gTradeOamYTableB[i];
    oam->affineMode = 0;
    oam->objMode = 0;
    oam->mosaic = 0;
    oam->bpp = 1;
    oam->shape = 0;
    oam->x = gTradeOamXTableB[i];
    oam->pad = 0;
    oam->hflip = 0;
    oam->vflip = 0;
    oam->size = 2;
    oam->tileNum = gTradeMiniCardTileIds[i];
    oam->priority = 3;
    oam->paletteNum = 0;
    oam->affineParam = 0;
  }
}

extern u16 gTradeTrunkOamYTable[];
extern u16 gTradeTrunkOamXTable[];

__attribute__((section(".text6_8039A74")))
void SetTradeTrunkSortModeCursorOam (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 0x30);
  oam->y = gTradeTrunkOamYTable[gTradeState.trunkSortModeCursor];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = gTradeTrunkOamXTable[gTradeState.trunkSortModeCursor];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 1;
  oam->tileNum = 0x89;
  oam->priority = 0;
  oam->paletteNum = 0xB;
  oam->affineParam = 0;
}

extern u16 gTradeQtyOamYTableB[];
extern u16 gTradeQtyOamXTableB[];

__attribute__((section(".text6_803B5BC")))
void SetTradeReceivedSubmenuCursorOam (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 12;
  oam->y = gTradeQtyOamYTableB[gTradeState.receivedQtyCursor];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = gTradeQtyOamXTableB[gTradeState.receivedQtyCursor];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 1;
  oam->tileNum = 0x89;
  oam->priority = 0;
  oam->paletteNum = 0xB;
  oam->affineParam = 0;
}

__attribute__((section(".text6_8039534")))
void DrawTradeTrunkCardCost (u8 arg0) {
  u32 offset;
  u32 offset2;
  u16 *ptr;
  u8 col;
  u8 row;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC040, (const u8 *)gRomPtr_36, 0x801);
  col = gTradeXTable[arg0];
  row = gTradeYTable[arg0];
  offset = (row << 5) + 0x7C00;
  ptr = (u16 *)(gBgVram.cbb0 + ((col + offset) << 1));
  *ptr++ = 0x5000;
  { int n = 2;
    /* pre-increment: the ++n dance is emitted before the folded (++n - 1)
       value, matching retail's constant order (3 in r2 before 2 in r0) */
    *ptr++ = 0x5000 | (++n - 1);
    *ptr++ = 0x5000 | (++n - 1);
    *ptr++ = 0x5000 | (++n - 1);
    *ptr++ = 0x5000 | (++n - 1);
    *ptr = 0x5000 | (++n - 1);
    ptr[1] = 0x5000; }
  ConvertU16ToDigitBuffer(gCardInfo.cost, 0);
  offset2 = ((row + 1) << 5) + 0x7C00;
  ptr = (u16 *)(gBgVram.cbb0 + ((col + offset2) << 1));
  *ptr++ = 0x5000;
  *ptr++ = gDigitBufferU16[0] + 7 | 0x5000;
  *ptr++ = gDigitBufferU16[1] + 7 | 0x5000;
  *ptr++ = gDigitBufferU16[2] + 7 | 0x5000;
  *ptr = gDigitBufferU16[3] + 7 | 0x5000;
  ptr[1] = gDigitBufferU16[4] + 7 | 0x5000;
}

__attribute__((section(".text_803A520")))
void HideTradeTrunkSortModeCursorOam (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text_803A544")))
void HideTradeTrunkSortModeCursorWindowOam (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text_803BF50")))
void HideTradeReceivedSortModeCursorOam (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803BF74")))
void HideTradeReceivedSortModeCursorWindowOam (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803D3A0")))
static void RedrawTradeOfferSelectedCardQty (void) {
  SetCardInfo(GetTradeOfferCardIdAtCursorOffset(2));
  DrawTradeOfferCardQty(2);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock3();
}
asm(".align 2, 0");

__attribute__((section(".text_803DA30")))
void HideTradeOfferSortModeCursorOam (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803DA54")))
void HideTradeOfferSortModeCursorWindowOam (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803DAB8")))
void SetTradeOfferSortModeBlending (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}
asm(".align 2, 0");

__attribute__((section(".text_803E338")))
void HideTradeMainMenuFirstOam (void) {
  u16 *oam = gOamBuffer;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803EC78")))
static int PlayTradeOfferForbiddenSfxUnusedA (void) {
  PlayMusic(57);
  WaitForVBlank();
  return 0;
}
asm(".align 2, 0");

__attribute__((section(".text_803EC8C")))
static int PlayTradeOfferForbiddenSfxUnusedB (void) {
  PlayMusic(57);
  WaitForVBlank();
  return 0;
}
asm(".align 2, 0");

// similar already-matched function (99%): DrawTradeReceivedCardQty in src/trade_menu.c
extern u8 gTradeColTableC[];
extern u8 gTradeOffsetTableB[];
__attribute__((section(".text_803AB94")))
void DrawTradeReceivedCardTrunkQty (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &gTradeColTableC[arg0];
  offset = (gTradeOffsetTableB[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (gTradeState.receivedQty[gCardInfo.id] != 0) {
    ConvertU16ToDigitBuffer(gTradeState.trunkQty[((u32 (*)(u8))GetTradeReceivedCardIdAtCursorOffset)(arg0)], 1);
    *ptr = gDigitBufferU16[0] + 7 | 0x5000;
    ptr++;
    *ptr = gDigitBufferU16[1] + 7 | 0x5000;
    ptr[1] = gDigitBufferU16[2] + 7 | 0x5000;
  } else {
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
  }
}
asm(".align 2, 0");

extern void (*gTradeCursorHandlersC[])(u8);
__attribute__((section(".text_803B820")))
void RedrawTradeReceivedRowsAfterCursorUp (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersC;
  u8* ptr = &gTradeCursorStateC;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(i));
    funcTable[*ptr](i);
    DrawTradeReceivedCardId(i);
    DrawTradeReceivedCardLevelStars(i);
    DrawTradeReceivedCardQty(i);
    funcTable[*ptr](i);
    DrawTradeReceivedCardMiniCardImage(i);
  }
  ScrollTradeReceivedRowsDown();
  SetTradeReceivedScrollbarOam();
  CopyTradeReceivedScrollbarOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
asm(".align 2, 0");

extern void (*gTradeCursorHandlersC[])(u8);
__attribute__((section(".text_803B8A8")))
void RedrawTradeReceivedRowsAfterCursorDown (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersC;
  u8* ptr = &gTradeCursorStateC;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(i));
    DrawTradeReceivedCardId(i);
    DrawTradeReceivedCardLevelStars(i);
    DrawTradeReceivedCardQty(i);
    funcTable[*ptr](i);
    DrawTradeReceivedCardMiniCardImage(i);
  }
  ScrollTradeReceivedRowsUp();
  SetTradeReceivedScrollbarOam();
  CopyTradeReceivedScrollbarOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
asm(".align 2, 0");

// twin of DrawTradeReceivedCardTrunkQty (same shape, different table addresses)
extern u8 gTradeColTableF[];
extern u8 gTradeOffsetTableG[];
__attribute__((section(".text_803C624")))
void DrawTradeOfferCardTrunkQty (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &gTradeColTableF[arg0];
  offset = (gTradeOffsetTableG[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (gTradeState.offerQty[gCardInfo.id] != 0) {
    ConvertU16ToDigitBuffer(gTradeState.trunkQty[((u32 (*)(u8))GetTradeOfferCardIdAtCursorOffset)(arg0)], 1);
    *ptr = gDigitBufferU16[0] + 7 | 0x5000;
    ptr++;
    *ptr = gDigitBufferU16[1] + 7 | 0x5000;
    ptr[1] = gDigitBufferU16[2] + 7 | 0x5000;
  } else {
    *ptr = 0x5000;
    ptr++;
    *ptr = 0x5000;
    ptr[1] = 0x5000;
  }
}
asm(".align 2, 0");

extern void (*gTradeCursorHandlersB[])(u8);
__attribute__((section(".text_803D2A8")))
void RedrawTradeOfferRowsAfterCursorUp (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersB;
  u8* ptr = &gTradeCursorStateB;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeOfferCardIdAtCursorOffset(i));
    DrawTradeOfferCardId(i);
    DrawTradeOfferCardLevelStars(i);
    DrawTradeOfferCardQty(i);
    funcTable[*ptr](i);
    DrawTradeOfferCardMiniCardImage(i);
  }
  ScrollTradeOfferRowsDown();
  SetTradeOfferScrollbarOam();
  CopyTradeOfferScrollbarOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
asm(".align 2, 0");

extern void (*gTradeCursorHandlersB[])(u8);
__attribute__((section(".text_803D324")))
void RedrawTradeOfferRowsAfterCursorDown (void) {
  u8 i = 0;
  void (**funcTable)(u8) = gTradeCursorHandlersB;
  u8* ptr = &gTradeCursorStateB;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeOfferCardIdAtCursorOffset(i));
    DrawTradeOfferCardId(i);
    DrawTradeOfferCardLevelStars(i);
    DrawTradeOfferCardQty(i);
    funcTable[*ptr](i);
    DrawTradeOfferCardMiniCardImage(i);
  }
  ScrollTradeOfferRowsUp();
  SetTradeOfferScrollbarOam();
  CopyTradeOfferScrollbarOamToWindow();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
asm(".align 2, 0");

int WaitForLinkSerialTransferComplete (void);
void SendLinkWordAndStartTransfer (void);
void LatchLinkRecvWordsFromSerialRegister (void);

/* Link handshake step (mode 0): send the two bytes of gLinkState.dataChecksum
 * back with mode bits, expecting the 0x190D..0x1913 reply sequence.
 * Retries three times; on final failure sets status = 8.  The mask/z
 * locals and the do-while(0) wrappers are load-bearing for register
 * allocation: mask and z are rematerialised at each use (movs #0xFF /
 * movs #0), which keeps the &= in place and the |= z from folding.
 * saved/lo are u16 (dataChecksum is a u16) and the 0x2800 or truncates to
 * u16 (sendWord is a u16); load-bearing too -- the HImode conversion
 * makes the mode constant reload from its callee-saved pseudo
 * (mov r1, sl) instead of reusing the materialising register. */
__attribute__((section(".text4_8031880")))
void SendLinkHandshakeMode0 (void) {
  int i; struct LinkState *g; u8 *status; int ok = 1;
  u16 saved; u16 lo; u32 sendLo; u32 sendHi; u32 hi;
  u32 z;
  u32 mask;
  gLinkState.protocolStage = 10;
  saved = gLinkState.dataChecksum;
  i = 3;
  g = &gLinkState;
  lo = saved & 0xFF;
  lo |= 0x2700;
  mask = 0xFF;
  do { do { do { do { do { do { do { do { do { do { do { do { sendLo = lo; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); do { do { do { do { sendLo |= z; } while (0); } while (0); } while (0); } while (0);
  z = 0;
  do {
    g->sendWord = sendLo;
    WaitForVBlank();
    SendLinkWordAndStartTransfer();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        if (g->recvWord2 == 0x190D) {
          hi = saved >> 8;
          sendHi = hi;
          sendHi &= mask;
          sendHi = (u16)(sendHi | 0x2800);
          sendHi |= z;
          g->sendWord = sendHi;
          WaitForVBlank();
          SendLinkWordAndStartTransfer();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (*status == 0) {
              if (g->recvWord2 == 0x1910) {
                g->sendWord = sendLo;
                WaitForVBlank();
                SendLinkWordAndStartTransfer();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (*status == 0) {
                    if (g->recvWord2 == 0x190E) {
                      g->sendWord = sendHi;
                      WaitForVBlank();
                      SendLinkWordAndStartTransfer();
                      if (WaitForLinkSerialTransferComplete() == 0) {
                        LatchLinkRecvWordsFromSerialRegister();
                        if (*status == 0) {
                          if (g->recvWord2 == 0x1911) {
                            g->sendWord = lo;
                            WaitForVBlank();
                            SendLinkWordAndStartTransfer();
                            if (WaitForLinkSerialTransferComplete() == 0) {
                              LatchLinkRecvWordsFromSerialRegister();
                              if (*status == 0) {
                                if (g->recvWord2 == 0x190F) {
                                  do { do { do { do { do { do { do { do { g->sendWord = (hi & mask) | 0x2800; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                                  WaitForVBlank();
                                  SendLinkWordAndStartTransfer();
                                  if (WaitForLinkSerialTransferComplete() == 0) {
                                    LatchLinkRecvWordsFromSerialRegister();
                                    if (*status == 0) {
                                      if (g->recvWord2 == 0x1912) {
                                        g->sendWord = 0x2913;
                                        WaitForVBlank();
                                        SendLinkWordAndStartTransfer();
                                        if (WaitForLinkSerialTransferComplete() == 0) {
                                          LatchLinkRecvWordsFromSerialRegister();
                                          if (*status == 0) {
                                            if (g->recvWord2 == 0x1913) return;
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
  if (ok) gLinkState.status = 8;
}

u32 CheckLinkChecksumWordsMatch (void);

/* Link handshake step (mode 0xB): send 0x290D and expect the
 * 0x290D..0x2913 reply sequence, assembling the received bytes into
 * handshakeRecvWord1/handshakeRecvWord2/handshakeRecvWord3 along the way.  Retries three times; on final
 * failure sets status = 9.  The m/mask locals, hi2 = 0 and the
 * identical-arm test on hi2 at the end are load-bearing for register
 * allocation / constant rematerialisation: m is a long-lived 0xFF
 * local whose use at the first packet is rematerialised in place
 * (movs #0xFF) rather than CSE-merged with the second packet's
 * literal, and the identical-arm test keeps hi2 (zeroed at the
 * fourth packet) live to the end so the zeroing survives as
 * movs #0 / mov r8 while the test itself is cross-jumped away
 * after reload. */
__attribute__((section(".text4_8031C24")))
void ReceiveLinkHandshakeModeB (void) {
  int i;
  int ok = 1;
  struct LinkState *g;
  u8 *status;
  int recv;
  int hi1;
  int hi2;
  int hi3;
  int hi4;
  u32 m;

  gLinkState.protocolStage = 0xB;
  i = 3;
  g = &gLinkState;
  m = 0xFF;
  do {
    g->sendWord = 0x290D;
    WaitForVBlank();
    SendLinkWordAndStartTransfer();
    if (WaitForLinkSerialTransferComplete() == 0) {
      LatchLinkRecvWordsFromSerialRegister();
      status = &g->status;
      if (*status == 0) {
        recv = g->recvWord2;
        hi1 = recv & 0xFF00;
        if (hi1 == 0xB8 << 5) {
          g->handshakeRecvWord1 = recv & m;
          g->sendWord = 0x2910;
          WaitForVBlank();
          SendLinkWordAndStartTransfer();
          if (WaitForLinkSerialTransferComplete() == 0) {
            LatchLinkRecvWordsFromSerialRegister();
            if (*status == 0) {
              recv = g->recvWord2;
              hi2 = recv & 0xFF00;
              if (hi2 == 0xC0 << 5) {
                g->handshakeRecvWord1 = (recv & 0xFF) << 8 | g->handshakeRecvWord1;
                g->sendWord = 0x290E;
                WaitForVBlank();
                SendLinkWordAndStartTransfer();
                if (WaitForLinkSerialTransferComplete() == 0) {
                  LatchLinkRecvWordsFromSerialRegister();
                  if (*status == 0) {
                    recv = g->recvWord2;
                    hi3 = recv & 0xFF00;
                    if (hi3 == hi1) {
                      u16 mask;
                      /* Load-bearing nesting: raises mask's allocation
                         priority above status (r9 vs sl in retail). */
                      do { do { do { do { do { do { mask = 0xFF; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                      g->handshakeRecvWord2 = recv & mask;
                      g->sendWord = 0x2911;
                      WaitForVBlank();
                      SendLinkWordAndStartTransfer();
                      if (WaitForLinkSerialTransferComplete() == 0) {
                        LatchLinkRecvWordsFromSerialRegister();
                        if (*status == 0) {
                          recv = g->recvWord2;
                          hi4 = recv & 0xFF00;
                          if (hi4 == hi2) {
                            /* In-place form at this packet only: retail
                               keeps the combine result in recv (r1). */
                            recv &= mask;
                            recv <<= 8;
                            recv |= g->handshakeRecvWord2;
                            /* Load-bearing: the wrapped zeroing of hi2
                               (kept live by the identical-arm test at
                               the end) materialises as retail's
                               movs #0 / mov r8 pair before the store. */
                            do { do { hi2 = 0; } while (0); } while (0);
                            g->handshakeRecvWord2 = recv;
                            g->sendWord = 0x290F;
                            WaitForVBlank();
                            SendLinkWordAndStartTransfer();
                            if (WaitForLinkSerialTransferComplete() == 0) {
                              LatchLinkRecvWordsFromSerialRegister();
                              if (*status == 0) {
                                recv = g->recvWord2;
                                if ((recv & 0xFF00) == hi3) {
                                  g->handshakeRecvWord3 = recv & mask;
                                  g->sendWord = 0x2912;
                                  WaitForVBlank();
                                  SendLinkWordAndStartTransfer();
                                  if (WaitForLinkSerialTransferComplete() == 0) {
                                    LatchLinkRecvWordsFromSerialRegister();
                                    if (*status == 0) {
                                      recv = g->recvWord2;
                                      if ((recv & 0xFF00) == hi4) {
                                        g->handshakeRecvWord3 = (recv & mask) << 8 | g->handshakeRecvWord3;
                                        if (CheckLinkChecksumWordsMatch() == 0) {
                                          g->sendWord = 0x2913;
                                          WaitForVBlank();
                                          SendLinkWordAndStartTransfer();
                                          if (WaitForLinkSerialTransferComplete() == 0) {
                                            LatchLinkRecvWordsFromSerialRegister();
                                            if (*status == 0 && g->recvWord2 == 0x1913)
                                              return;
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    /* Load-bearing nesting (40 deep here, vs 16 in neighbouring
       matched combo functions with fewer live variables): raises i's
       allocation priority so it takes r4 as in retail. */
    do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { i--; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
  } while (i != 0);
  if (ok)
    gLinkState.status = 9;
  /* Identical-arm test: keeps hi2 live for allocation; the arms are
     cross-jumped away after reload (see the 0x080303D8 entry in the lessons). */
  if (hi2 != ok) return; else return;
}
