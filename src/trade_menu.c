#include "global.h"

unsigned char g2023E7B; //cursor state: select, confirm, start, exit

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

struct Unk2022EC0 {
  u8 unk0[801];
  u8 unk321[801];
  u8 unk642[801];
  u8 filler963;
  u16 unk964[NUM_TRUE_CARDS]; // sorted trunk
  u16 unkFA4;
  u16 unkFA6;
  u8 unkFA8;
  u8 unkFA9;
  u8 unkFAA;
  u8 fillerFAB;
  u16 unkFAC;
  u16 unkFAE;
  u8 unkFB0;
  u8 unkFB1;
  u8 unkFB2;
  u8 fillerFB3;
  u16 unkFB4;
  u16 unkFB6;
  u8 unkFB8;
  u8 unkFB9;
  u8 unkFBA;
  u8 unkFBB;
  u8 unkFBC;
  u8 unkFBD;
  u8 unkFBE;
  u8 unkFBF;
} extern g2022EC0;

struct SortableEntry {
  u16 cardId;
  u64 sortKey;
};

extern struct SortableEntry *gSortableEntries;


extern u8 g2023E68;
extern void (*g8E0CDF0[])(void); // TradeMenu funcs (input: cursor state)
extern void (*g8E0CE00[])(void);
extern void (*g8E0CE18[])(void);
extern void (*g8E0CE40[])(void);
extern void (*g8E0CE68[])(void);
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;
extern u16 gPressedButtons;
extern u16 gFilteredInput;

void sub_8039F40 (void);
void sub_80389B4 (void);
void sub_8038BA0 (void);
void sub_803DB1C (void);

void sub_8038A84 (void);
void sub_8038AC4 (void);
void sub_8038958 (void);
void sub_803E214 (void);
void sub_8038AA4 (void);


void sub_8038AF8 (void);
void sub_803DFE8 (void);
void sub_803E254 (void);
void sub_803E3FC (void);

void sub_8038290 (void);
u32 sub_80383A0 (void);
void sub_803E094 (void);
void sub_803E880 (void);
void sub_803B9D4 (void);
void sub_803E35C (void);
void sub_8038860 (void);
void sub_803276C (void);
void sub_8030EF0 (void);
void sub_803E140 (void);
void IncreaseDeckCapacity (u32);
void sub_8038B50 (void);
void SaveGame (void);
void sub_803DF3C (void);


void sub_803E488 (void);
void sub_803DE90 (void);
void sub_8039B24 (void);
void sub_8039C68 (void);
void sub_8039CE8 (void);
void sub_8039BDC (void);
u32 GetTradeTrunkCardIdAtCursorOffset (unsigned);
u32 sub_80384BC (u16, u8);
void sub_8038574 (u16, u8);
void sub_8039D68 (void);
void sub_80384FC (u16, u8);
void sub_8039F64 (void);
void sub_8038CE0 (void);
void sub_8039D9C (void);

void sub_8039B88 (void);
void sub_8039DDC (void);
void AddTradeTrunkQty (u16, u8);
void sub_8039E44 (void);
void sub_8039EDC (void);

void UpdateFilteredInput_NoRepeat (void);
void UpdateFilteredInput_WithRepeat (void);
void sub_8039E60 (void);
void sub_80399C4 (void);
void sub_8034E1C (void);
void sub_8034A8C (void);
u16 GetTradeReceivedCardIdAtCursorOffset (u8);
u16 sub_80383E4 (u8);
void SetCardInfo(); //TODO
extern u8 gCardTypes[];
extern u8 gCardAttributes[];
extern u8 gCardLevels[];
extern u8 gCardMonsterEffects[];
extern u8 gUnk8094CC3[];
extern u32 gCardCosts[];
extern u16 g80D0444[][801];
extern u8 g80DD6F0[];
extern u8 g80DD6F5[];
extern u8 g80DD6FE[];
extern u8 g80DD708[];
extern u16 g80DD73A[];
extern u8 g80DD744[];
extern u8 g80DD74A[];
extern u8 g80DD750[];
extern u8 g80DD756[];
extern u8 g80DD774[];
extern u8 g80DD77F[];
extern u8 g80DD78A[];
extern u8 g80DD795[];
extern u8 g80DD6FA[];
extern u8 g80DD92E[];
extern u8 g80DD938[];
extern u8 g80DD974[];
extern u8 g80DD976[];
extern u8 g80DD978[];
extern u8 g80DD97A[];
extern u8 g80DD984[];
extern u8 g80DD98F[];
extern u8 g80DD99A[];
extern u8 g80DD9A5[];
extern u8 g80DD92A[];
extern u8 g80DD816[];
extern u8 g80DD820[];
extern u8 g80DD85C[];
extern u8 g80DD862[];
extern u8 g80DD868[];
extern u8 g80DD86E[];
extern u8 g80DD88C[];
extern u8 g80DD897[];
extern u8 g80DD8A2[];
extern u8 g80DD8AD[];
extern u8 g80DD812[];
extern u8 g80DD670[];
extern u8 g80DD674[];
extern u8 g80DD678[];
extern u16 g80DD698[];

void TradeMenuMain (void) {
  unsigned stopProcessing;
  void (**funcTable) (void);
  PlayMusic(MUSIC_DECK_ADJUSTMENT_MENU);
  sub_80389B4();
  sub_8038BA0();
  sub_803DB1C();
  stopProcessing = 0;
  funcTable = g8E0CDF0;
  while (stopProcessing != 1) {
    switch (ProcessInput()) {
      case REPEAT_DPAD_UP:
        sub_8038A84();
        sub_8038AC4();
        sub_8038958();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803E214();
        break;
      case REPEAT_DPAD_DOWN:
        sub_8038AA4();
        sub_8038AC4();
        sub_8038958();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803E214();
        break;
      case NEW_A_BUTTON:
        funcTable[g2023E7B]();
        if (g2023E7B == 3)
          stopProcessing = 1;
        break;
      case NEW_B_BUTTON:
        g2023E7B = 3;
        sub_8038AC4();
        sub_8038958();
        PlayMusic(SFX_CANCEL);
        sub_803E214();
        break;
      default:
        sub_8038AC4();
        sub_8038958();
        sub_803E214();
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
    sub_8038AF8();
    sub_803DFE8();
    while (1) {
      unsigned short buttons = ProcessInput();
      if (buttons == NEW_A_BUTTON || buttons == NEW_B_BUTTON)
        break;
      sub_8038AC4();
      sub_803E254();
    }
    sub_803E3FC();
  }
  else {
    PlayMusic(SFX_SELECT);
    RunTradeCardSelectionLoop();
    sub_8038AF8();
    sub_8038BA0();
    sub_803DB1C();
  }
}

static void ConfirmCardsToBeTraded (void) {
  sub_8038290();
  if (sub_80383A0()) {
    sub_8038AF8();
    PlayMusic(SFX_FORBIDDEN);
    sub_803E094();
    while (1) {
      unsigned short buttons = ProcessInput();
      if (buttons == NEW_A_BUTTON || buttons == NEW_B_BUTTON)
        break;
      sub_8038AC4();
      sub_803E254();
    }
    PlayMusic(SFX_CANCEL);
    sub_803E3FC();
  }
  else {
    PlayMusic(SFX_SELECT);
    sub_803E880();
    sub_8038AF8();
    sub_8038BA0();
    sub_803DB1C();
  }
}

// TryStartTrade
static void TryStartTrade (void) {
  sub_8038AF8();
  PlayMusic(SFX_SELECT);
  sub_803E35C();
  sub_8038860();
  sub_803276C();
  sub_8030EF0();
  if (!g3000C38.unk34)
    TradeSucceeded();
  else
    TradeFailed();
}

static void ExitTradeMenu (void) {
  PlayMusic(SFX_SELECT);
  sub_803E214();
  sub_803E140();
}

static void TradeSucceeded (void) {
  sub_8038B50();
  IncreaseDeckCapacity(2);
  SaveGame();
  sub_8038AF8();
  PlayMusic(SFX_SELECT);
  sub_803DF3C();
  while (1) {
    unsigned short buttons = ProcessInput();
    if (buttons == NEW_A_BUTTON || buttons == NEW_B_BUTTON)
      break;
    sub_8038AC4();
    sub_803E254();
  }
  BuildTradeReceivedCardList();
  if (!HasNoReceivedCards()) {
    PlayMusic(SFX_SELECT);
    sub_803E488();
    sub_80389B4();
    sub_803DB1C();
  }
  else {
    sub_80389B4();
    PlayMusic(SFX_CANCEL);
    sub_803E3FC();
  }
}

static void TradeFailed (void) {
  sub_8038AF8();
  PlayMusic(SFX_FORBIDDEN);
  sub_803DE90();
  while (1) {
    unsigned short buttons = ProcessInput();
    if (buttons == NEW_A_BUTTON || buttons == NEW_B_BUTTON)
      break;
    sub_8038AC4();
    sub_803E254();
  }
  sub_8038AF8();
  PlayMusic(SFX_CANCEL);
  sub_803E3FC();
}

static void RunTradeCardSelectionLoop (void) {
  unsigned stopProcessing;
  sub_8039B24();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    unsigned short temp2;
    switch (ProcessTradeSelectionInputNoRepeat()) {
      case NEW_DPAD_UP:
        MoveTradeTrunkCursorUp(1);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039C68();
        break;
      case NEW_DPAD_DOWN:
        MoveTradeTrunkCursorDown(1);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039CE8();
        break;
      case NEW_DPAD_UP | REPEAT_R_BUTTON:
        MoveTradeTrunkCursorUp(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039BDC();
        break;
      case NEW_DPAD_DOWN | REPEAT_R_BUTTON:
        MoveTradeTrunkCursorDown(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039BDC();
        break;
      case NEW_DPAD_LEFT:
          temp2 = GetTradeTrunkCardIdAtCursorOffset(2);
          if (!sub_80384BC(temp2, 1)) {
            sub_8038574(temp2, 1);
            AddTradeTrunkQty(temp2, 1);
            goto a;
          }
          else {
            PlayMusic(SFX_FORBIDDEN);
            sub_8039D68();
            while (gPressedButtons & DPAD_LEFT)
              WaitForVBlank();
          }
        
        break;
      case NEW_DPAD_RIGHT:
          temp2 = GetTradeTrunkCardIdAtCursorOffset(2);
          if (GetTradeTrunkQty(temp2) > 1) {
            RemoveTradeTrunkQty(temp2, 1);
            sub_80384FC(temp2, 1);
            a:
            PlayMusic(SFX_MOVE_CURSOR);
            sub_8039D68();
          }
          else {
            PlayMusic(SFX_FORBIDDEN);
            sub_8039F64();
            while (gPressedButtons & DPAD_RIGHT)
              WaitForVBlank();
            sub_8038CE0();
          }
        
        break;
      case NEW_A_BUTTON:
        AdjustTradeCardQtyMenu();
        sub_8039D9C();
        break;
      case NEW_B_BUTTON:
        stopProcessing = 1;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case NEW_L_BUTTON:
        CycleTradeTrunkDisplayMode();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039B88();
        break;
      case NEW_START_BUTTON:
        SelectTradeTrunkSortMode();
        sub_8038CE0();
        break;
      case NEW_SELECT_BUTTON:
        SetNextTradeTrunkSortMode();
        ResortTradeTrunkCardList();
        ResetTradeTrunkCursor();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039BDC();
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
  sub_8039DDC();
  keepProcessing = 0;
  while (keepProcessing != 1) {
    switch (ProcessTradeSubmenuInputWithRepeat()) {
      case REPEAT_DPAD_UP:
        MoveUpInTradeQtyMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039E44();
        break;
      case REPEAT_DPAD_DOWN:
        MoveDownInTradeQtyMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039E44();
        break;
      case REPEAT_DPAD_LEFT:
        MoveLeftInTradeQtyMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039E44();
        break;
      case REPEAT_DPAD_RIGHT:
        MoveRightInTradeQtyMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039E44();
        break;
      case NEW_A_BUTTON:
        g8E0CE00[g2023E68]();
        if (g2023E68 == 3)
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
        sub_8039B88();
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
  g2022EC0.unkFA8 = g2022EC0.unkFAA;
  r6 = g2022EC0.unkFAA;
  PlayMusic(SFX_SELECT);
  sub_8039EDC();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch (ProcessTradeSubmenuInputWithRepeat()) {
      case REPEAT_DPAD_UP:
        MoveUpInTradeTrunkSortModeMenu();
        switch (g2022EC0.unkFA8) {
          case 10:
            g2022EC0.unkFAA = r6;
            break;
          default:
            g2022EC0.unkFAA = g2022EC0.unkFA8;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039F40();
        break;
      case REPEAT_DPAD_DOWN:
        MoveDownInTradeTrunkSortModeMenu();
        switch (g2022EC0.unkFA8) {
          case 10:
            g2022EC0.unkFAA = r6;
            break;
          default:
            g2022EC0.unkFAA = g2022EC0.unkFA8;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039F40();
        break;
      case REPEAT_DPAD_LEFT:
        MoveLeftInTradeTrunkSortModeMenu();
        switch (g2022EC0.unkFA8) {
          case 10:
            g2022EC0.unkFAA = r6;
            break;
          default:
            g2022EC0.unkFAA = g2022EC0.unkFA8;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039F40();
        break;
      case REPEAT_DPAD_RIGHT:
        MoveRightInTradeTrunkSortModeMenu();
        switch (g2022EC0.unkFA8) {
          case 10:
            g2022EC0.unkFAA = r6;
            break;
          default:
            g2022EC0.unkFAA = g2022EC0.unkFA8;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_8039F40();
        break;
      case NEW_A_BUTTON:
       switch (g2022EC0.unkFA8) {
          case 10:
            g2022EC0.unkFAA = r6;
            break;
          default:
            g2022EC0.unkFAA = g2022EC0.unkFA8;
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
        g2022EC0.unkFAA = r6;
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
  sub_8039E60();
}

static void TransferOneTrunkCopyToTradeOffer (void) {
  u16 r4 = GetTradeTrunkCardIdAtCursorOffset(2);
  if (GetTradeTrunkQty(r4) < 2) {
    PlayMusic(SFX_FORBIDDEN);
    sub_8039F64();
    while (!(gNewButtons & (A_BUTTON | B_BUTTON)))
      WaitForVBlank();
    PlayMusic(SFX_CANCEL);
    sub_8039DDC();
  }
  else {
    RemoveTradeTrunkQty(r4, 1);
    sub_80384FC(r4, 1);
    PlayMusic(SFX_SELECT);
    sub_8039D68();
  }
}

static void TransferAllButOneTrunkCopiesToTradeOffer (void) {
  u16 r5 = GetTradeTrunkCardIdAtCursorOffset(2);
  u8 temp = GetTradeTrunkQty(r5);
  if (temp < 2) {
    PlayMusic(SFX_FORBIDDEN);
    sub_8039F64();
    while (!(gNewButtons & (A_BUTTON | B_BUTTON)))
      WaitForVBlank();
    PlayMusic(SFX_CANCEL);
    sub_8039DDC();
  }
  else {
    temp--;
    RemoveTradeTrunkQty(r5, temp);
    sub_80384FC(r5, temp);
    PlayMusic(SFX_SELECT);
    sub_8039D68();
  }
}

static void TransferOneTradeOfferCopyToTrunk (void) {
  u16 r4 = GetTradeTrunkCardIdAtCursorOffset(2);
  if (!sub_80384BC(r4, 1)) {
    sub_8038574(r4, 1);
    AddTradeTrunkQty(r4, 1);
    PlayMusic(SFX_SELECT);
    sub_8039D68();
  }
  else {
    PlayMusic(SFX_FORBIDDEN);
    sub_8039D68();
  }
}

static void TransferAllTradeOfferCopiesToTrunk (void) {
  u16 r5 = GetTradeTrunkCardIdAtCursorOffset(2);
  u8 temp = g2022EC0.unk321[r5];
  if (temp) {
    sub_8038574(r5, temp);
    AddTradeTrunkQty(r5, temp);
    PlayMusic(SFX_SELECT);
    sub_8039D68();
  }
  else {
    PlayMusic(SFX_FORBIDDEN);
    sub_8039D68();
  }
}

static void CancelTradeCardQtyMenu (void) {
  PlayMusic(SFX_CANCEL);
  WaitForVBlank();
}

static void BuildTradeTrunkSortKeysByCardId (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r1 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r1;
    gSortableEntries[i].sortKey = 800 - r1;
    if (g2022EC0.unk0[r1] || g2022EC0.unk321[r1])
      gSortableEntries[i].sortKey += 800;
  }
}

static void BuildTradeTrunkSortKeysByTotalQty (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r3 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r3;
    temp = (g2022EC0.unk0[r3] + g2022EC0.unk321[r3]) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r3;
  }
}

static void BuildTradeTrunkSortKeysByAtk (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = (gCardAtks[r4] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk0[r4] || g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

static void BuildTradeTrunkSortKeysByDef (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = (gCardDefs[r4] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk0[r4] || g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

static void BuildTradeTrunkSortKeysByType (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = (23 - gCardTypes[r4]) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk0[r4] || g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x4B00;
  }
}

static void BuildTradeTrunkSortKeysByAttribute (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = (256 - gCardAttributes[r4] & 0xFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk0[r4] || g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x32000;
  }
}

static void BuildTradeTrunkSortKeysByName (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - g80D0444[gLanguage][r4];
    if (g2022EC0.unk0[r4] || g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x320;
  }
}

static void BuildTradeTrunkSortKeysByLevel (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardLevels[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk0[r4] || g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x28A0;
  }
}

static void BuildTradeTrunkSortKeysByCost (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u32 temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardCosts[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk0[r4] || g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x03200000;
  }
}

static void BuildTradeTrunkSortKeysByEffect (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - r4;
    if (gCardMonsterEffects[r4] || gUnk8094CC3[r4])
      gSortableEntries[i].sortKey += 0x320;
    if (g2022EC0.unk0[r4] || g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x640;
  }
}

static void BuildTradeTrunkCardList (void) {
  u32 i, ii;
  g2022EC0.unkFA4 = 0;
  for (i = 0; i < 800; i++) {
    g2022EC0.unk964[i] = i + 1;
    g2022EC0.unkFA4++;
  }
  sub_8034E1C();
  gCardSortContext.cardCount = 800;
  g8E0CE18[g2022EC0.unkFAA]();
  sub_8034A8C();
  for (ii = 0; ii < gCardSortContext.cardCount; ii++)
    g2022EC0.unk964[ii] = gSortableEntries[ii].cardId;
}

static void ResetTradeQtyMenuCursor (void) {
  g2022EC0.unkFA8 = 0;
}

static u32 HasNoCardsToTrade (void) {
  u32 ret = 1;
  u16 i;
  for (i = 1; i < 801; i++)
    if (g2022EC0.unk0[i] || g2022EC0.unk321[i]) {
      ret = 0;
      break;
    }
  return ret;
}

u32 GetTradeTrunkCardIdAtCursorOffset (unsigned arg0) {
  unsigned char arg0_u8 = arg0;
  int temp = arg0_u8 + g2022EC0.unkFA6 - 2;
  if (temp < 0)
    temp = arg0_u8 + g2022EC0.unkFA6 + 798;
  if (temp >= 800)
    temp -= 800;
  return g2022EC0.unk964[(u16)temp];
}

static void MoveTradeTrunkCursorDown (u16 arg0) {
  int temp = g2022EC0.unkFA6 + arg0;
  if (temp >= 800)
    temp -= 800;
  g2022EC0.unkFA6 = temp;
}

static void MoveTradeTrunkCursorUp (u16 arg0) {
  int temp = g2022EC0.unkFA6 - arg0;
  if (temp < 0)
    temp += 800;
  g2022EC0.unkFA6 = temp;
}

static void ResetTradeTrunkCursor (void) {
  g2022EC0.unkFA6 = 0;
}

//TODO
static inline u8 sub_8036CE8_inline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (g2022EC0.unk0[arg0] > 250 - arg1)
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
  if (g2022EC0.unk0[arg0] > 250 - arg1)
    return 1;
  return 0;
}

static inline u8 sub_8036D24_inline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (g2022EC0.unk0[arg0] < arg1)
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
  if (g2022EC0.unk0[arg0] < arg1)
    return 1;
  return 0;
}

void AddTradeTrunkQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!sub_8036CE8_inline(arg0, arg1))
    g2022EC0.unk0[arg0] += arg1;
  else
    g2022EC0.unk0[arg0] = 250;
}

static void RemoveTradeTrunkQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!sub_8036D24_inline(arg0, arg1))
    g2022EC0.unk0[arg0] -= arg1;
  else
    g2022EC0.unk0[arg0] = 0;
}

static int GetTradeTrunkQty (u16 arg0) {
  return g2022EC0.unk0[arg0];
}

static void SetNextTradeTrunkSortMode (void) {
  g2022EC0.unkFAA = g80DD6FE[g2022EC0.unkFAA];
}

static void SetPreviousTradeTrunkSortMode (void) {
  g2022EC0.unkFAA = g80DD708[g2022EC0.unkFAA];
}

static void ResortTradeTrunkCardList (void) {
  u32 i;
  sub_8034E1C();
  gCardSortContext.cardCount = 800;
  g8E0CE18[g2022EC0.unkFAA]();
  sub_8034A8C();
  for (i = 0; i < gCardSortContext.cardCount; i++)
    g2022EC0.unk964[i] = gSortableEntries[i].cardId;
}

static void MoveUpInTradeQtyMenu (void) {
  g2022EC0.unkFA8 = g80DD744[g2022EC0.unkFA8];
}

static void MoveDownInTradeQtyMenu (void) {
  g2022EC0.unkFA8 = g80DD74A[g2022EC0.unkFA8];
}

static void MoveLeftInTradeQtyMenu (void) {
  g2022EC0.unkFA8 = g80DD750[g2022EC0.unkFA8];
}

static void MoveRightInTradeQtyMenu (void) {
  g2022EC0.unkFA8 = g80DD756[g2022EC0.unkFA8];
}

static void MoveUpInTradeTrunkSortModeMenu (void) {
  g2022EC0.unkFA8 = g80DD774[g2022EC0.unkFA8];
}

static void MoveDownInTradeTrunkSortModeMenu (void) {
  g2022EC0.unkFA8 = g80DD77F[g2022EC0.unkFA8];
}

static void MoveLeftInTradeTrunkSortModeMenu (void) {
  g2022EC0.unkFA8 = g80DD78A[g2022EC0.unkFA8];
}

static void MoveRightInTradeTrunkSortModeMenu (void) {
  g2022EC0.unkFA8 = g80DD795[g2022EC0.unkFA8];
}

static void CycleTradeTrunkDisplayMode (void) {
  g2022EC0.unkFA9 = g80DD6FA[g2022EC0.unkFA9];
}

void MoveTradeReceivedCursorDown (u16 arg0) {
  int test = g2022EC0.unkFB6 + 1;
  if (test < g2022EC0.unkFB4) {
    test = g2022EC0.unkFB6 + arg0;
    if (test < g2022EC0.unkFB4)
      g2022EC0.unkFB6 = test;
    else
      g2022EC0.unkFB6 = g2022EC0.unkFB4 - 1;
  }
  else
    g2022EC0.unkFB6 = 0;
}

static inline void sub_80377D4_inline (u16 arg0) {
  if (g2022EC0.unkFB6)
    if (g2022EC0.unkFB6 < arg0)
      g2022EC0.unkFB6 = 0;
    else
      g2022EC0.unkFB6 -= arg0;
  else
    g2022EC0.unkFB6 = g2022EC0.unkFB4 - 1;
}

static void SkipTradeReceivedCursorToNonZeroQtyCard (void) {
  if ((u8)HasNoReceivedCards())
    return;
  while (1) {
    u16 temp = GetTradeReceivedCardIdAtCursorOffset(2);
    if (g2022EC0.unk642[temp])
      break;
    sub_80377D4_inline(1);
  }
}

static void BuildTradeReceivedSortKeysByCardId (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r1 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r1;
    gSortableEntries[i].sortKey = 800 - r1;
    if (g2022EC0.unk642[r1])
      gSortableEntries[i].sortKey += 800;
  }
}

static void BuildTradeReceivedSortKeysByAtk (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r2 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r2;
    temp = (gCardAtks[r2] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r2;
    if (g2022EC0.unk642[r2])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

static void BuildTradeReceivedSortKeysByDef (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r2 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r2;
    temp = (gCardDefs[r2] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r2;
    if (g2022EC0.unk642[r2])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

static void BuildTradeReceivedSortKeysByType (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = (23 - gCardTypes[r4]) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk642[r4])
      gSortableEntries[i].sortKey += 0x4B00;
  }
}

static void BuildTradeReceivedSortKeysByAttribute (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = (256 - gCardAttributes[r4] & 0xFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk642[r4])
      gSortableEntries[i].sortKey += 0x32000;
  }
}

static void BuildTradeReceivedSortKeysByName (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - g80D0444[gLanguage][r4];
    if (g2022EC0.unk642[r4])
      gSortableEntries[i].sortKey += 0x320;
  }
}

static void BuildTradeReceivedSortKeysByLevel (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardLevels[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk642[r4])
      gSortableEntries[i].sortKey += 0x28A0;
  }
}

static void BuildTradeReceivedSortKeysByCost (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u32 temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardCosts[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk642[r4])
      gSortableEntries[i].sortKey += 0x03200000;
  }
}

static void BuildTradeReceivedSortKeysByEffect (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - r4;
    if (gCardMonsterEffects[r4] || gUnk8094CC3[r4])
      gSortableEntries[i].sortKey += 0x320;
    if (g2022EC0.unk642[r4])
      gSortableEntries[i].sortKey += 0x640;
  }
}

static void BuildTradeReceivedCardList (void) {
  u32 i, ii;
  g2022EC0.unkFB4 = 0;
  for (i = 0; i < 800; i++) {
    g2022EC0.unk964[i] = i + 1;
    if (g2022EC0.unk642[i + 1])
      g2022EC0.unkFB4++;
  }
  sub_8034E1C();
  gCardSortContext.cardCount = 800;
  g8E0CE40[g2022EC0.unkFBA]();
  sub_8034A8C();
  for (ii = 0; ii < gCardSortContext.cardCount; ii++)
    g2022EC0.unk964[ii] = gSortableEntries[ii].cardId;
}

void ResetTradeReceivedMenuCursor (void) {
  g2022EC0.unkFB8 = 0;
}

static u32 HasNoReceivedCards (void) {
  u32 ret = 1;
  u16 i;
  for (i = 1; i < 801; i++)
    if (g2022EC0.unk642[i]) {
      ret = 0;
      break;
    }
  return ret;
}

u16 GetTradeReceivedCardIdAtCursorOffset (u8 arg0) {
  int temp = arg0 + g2022EC0.unkFB6 - 2;
  if (temp < 0)
    return 0;
  if (temp >= 800)
    return 0;
  return g2022EC0.unk964[temp];
}

void MoveTradeReceivedCursorUp (u16 arg0) {
  if (g2022EC0.unkFB6)
    if (g2022EC0.unkFB6 < arg0)
      g2022EC0.unkFB6 = 0;
    else
      g2022EC0.unkFB6 -= arg0;
  else
    g2022EC0.unkFB6 = g2022EC0.unkFB4 - 1;
}

void ResetTradeReceivedCursor (void) {
  g2022EC0.unkFB6 = 0;
}

u8 WouldExceedTradeReceivedQtyLimit (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (g2022EC0.unk642[arg0] > 250 - arg1)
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
  if (g2022EC0.unk642[arg0] < arg1)
    return 1;
  return 0;
}

static inline u8 sub_8037828_inline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (g2022EC0.unk642[arg0] > 250 - arg1)
    return 1;
  return 0;
}

static inline u8 sub_803786C_inline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (g2022EC0.unk642[arg0] < arg1)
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
  if (!sub_8037828_inline(arg0_u16, arg1_u16))
    g2022EC0.unk642[arg0_u16] += arg1_u16;
  else
    g2022EC0.unk642[arg0_u16] = 250;
}

static void RemoveTradeReceivedQty (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!sub_803786C_inline(arg0, arg1))
    g2022EC0.unk642[arg0] -= arg1;
  else
    g2022EC0.unk642[arg0] = 0;
}

void SetNextTradeReceivedSortMode (void) {
  g2022EC0.unkFBA = g80DD92E[g2022EC0.unkFBA];
}

void SetPreviousTradeReceivedSortMode (void) {
  g2022EC0.unkFBA = g80DD938[g2022EC0.unkFBA];
}

void ResortTradeReceivedCardList (void) {
  u32 i;
  sub_8034E1C();
  gCardSortContext.cardCount = 800;
  g8E0CE40[g2022EC0.unkFBA]();
  sub_8034A8C();
  for (i = 0; i < gCardSortContext.cardCount; i++)
    g2022EC0.unk964[i] = gSortableEntries[i].cardId;
}

void BuildTradeReceivedSortKeysByQty (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r3 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r3;
    temp = g2022EC0.unk642[r3] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r3;
  }
}

void MoveUpInTradeReceivedMenu (void) {
  g2022EC0.unkFB8 = g80DD974[g2022EC0.unkFB8];
}

void MoveDownInTradeReceivedMenu (void) {
  g2022EC0.unkFB8 = g80DD976[g2022EC0.unkFB8];
}

void MoveLeftInTradeReceivedMenu (void) {
  g2022EC0.unkFB8 = g80DD978[g2022EC0.unkFB8];
}

void MoveRightInTradeReceivedMenu (void) {
  g2022EC0.unkFB8 = g80DD97A[g2022EC0.unkFB8];
}

void MoveUpInTradeReceivedSortModeMenu (void) {
  g2022EC0.unkFB8 = g80DD984[g2022EC0.unkFB8];
}

void MoveDownInTradeReceivedSortModeMenu (void) {
  g2022EC0.unkFB8 = g80DD98F[g2022EC0.unkFB8];
}

void MoveLeftInTradeReceivedSortModeMenu (void) {
  g2022EC0.unkFB8 = g80DD99A[g2022EC0.unkFB8];
}

void MoveRightInTradeReceivedSortModeMenu (void) {
  g2022EC0.unkFB8 = g80DD9A5[g2022EC0.unkFB8];
}

void CycleTradeReceivedDisplayMode (void) {
  g2022EC0.unkFB9 = g80DD92A[g2022EC0.unkFB9];
}

void MoveTradeOfferCursorDown (u16 arg0) {
  int test = g2022EC0.unkFAE + 1;
  if (test < g2022EC0.unkFAC) {
    test = g2022EC0.unkFAE + arg0;
    if (test < g2022EC0.unkFAC)
      g2022EC0.unkFAE = test;
    else
      g2022EC0.unkFAE = g2022EC0.unkFAC - 1;
  }
  else
    g2022EC0.unkFAE = 0;
}

static inline void sub_8038424_inline (u16 arg0) {
  if (g2022EC0.unkFAE)
    if (g2022EC0.unkFAE < arg0)
      g2022EC0.unkFAE = 0;
    else
      g2022EC0.unkFAE -= arg0;
  else
    g2022EC0.unkFAE = g2022EC0.unkFAC - 1;
}

void SkipTradeOfferCursorToNonZeroQtyCard (void) {
  if ((u8)sub_80383A0())
    return;
  while (1) {
    u16 temp = sub_80383E4(2);
    if (g2022EC0.unk321[temp])
      break;
    sub_8038424_inline(1);
  }
}

void BuildTradeOfferSortKeysByCardId (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r1 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r1;
    gSortableEntries[i].sortKey = 800 - r1;
    if (g2022EC0.unk321[r1])
      gSortableEntries[i].sortKey += 800;
  }
}

void BuildTradeOfferSortKeysByAtk (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r2 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r2;
    temp = (gCardAtks[r2] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r2;
    if (g2022EC0.unk321[r2])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

void BuildTradeOfferSortKeysByDef (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r2 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r2;
    temp = (gCardDefs[r2] + 1 & 0xFFFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r2;
    if (g2022EC0.unk321[r2])
      gSortableEntries[i].sortKey += 0x031FFCE0;
  }
}

void BuildTradeOfferSortKeysByType (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = (23 - gCardTypes[r4]) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x4B00;
  }
}

void BuildTradeOfferSortKeysByAttribute (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = (256 - gCardAttributes[r4] & 0xFF) * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x32000;
  }
}

void BuildTradeOfferSortKeysByName (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - g80D0444[gLanguage][r4];
    if (g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x320;
  }
}

void sub_8038070 (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    int temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardLevels[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x28A0;
  }
}

void sub_8038118 (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u32 temp;
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    temp = gCardCosts[r4] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r4;
    if (g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x03200000;
  }
}

void sub_80381C0 (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r4 = g2022EC0.unk964[i];
    gSortableEntries[i].cardId = r4;
    gSortableEntries[i].sortKey = 800 - r4;
    if (gCardMonsterEffects[r4] || gUnk8094CC3[r4])
      gSortableEntries[i].sortKey += 0x320;
    if (g2022EC0.unk321[r4])
      gSortableEntries[i].sortKey += 0x640;
  }
}

void sub_8038290 (void) {
  u32 i, ii;
  g2022EC0.unkFAC = 0;
  for (i = 0; i < 800; i++) {
    g2022EC0.unk964[i] = i + 1;
    if (g2022EC0.unk321[i + 1])
      g2022EC0.unkFAC++;
  }
  sub_8034E1C();
  gCardSortContext.cardCount = 800;
  g8E0CE68[g2022EC0.unkFB2]();
  sub_8034A8C();
  for (ii = 0; ii < gCardSortContext.cardCount; ii++)
    g2022EC0.unk964[ii] = gSortableEntries[ii].cardId;
}

void sub_8038330 (void) {
  g2022EC0.unkFB0 = 0;
}

void sub_8038344 (void) {
  u16 unkFAE = g2022EC0.unkFAE;
  for (; unkFAE < g2022EC0.unkFAC - 1; unkFAE++)
    g2022EC0.unk964[unkFAE] = g2022EC0.unk964[unkFAE + 1];
  g2022EC0.unk964[unkFAE] = 0; // CARD_NONE
}

u32 sub_80383A0 (void) {
  u32 ret = 1;
  u16 i;
  for (i = 1; i < 801; i++)
    if (g2022EC0.unk321[i]) {
      ret = 0;
      break;
    }
  return ret;
}

u16 sub_80383E4 (u8 arg0) {
  int temp = g2022EC0.unkFAE + arg0 - 2;
  if (temp < 0)
    return 0;
  if (temp >= g2022EC0.unkFAC)
    return 0;
  return g2022EC0.unk964[temp];
}

void sub_8038424 (u16 arg0) {
  if (g2022EC0.unkFAE)
    if (g2022EC0.unkFAE < arg0)
      g2022EC0.unkFAE = 0;
    else
      g2022EC0.unkFAE -= arg0;
  else
    g2022EC0.unkFAE = g2022EC0.unkFAC - 1;
}

void sub_8038464 (void) {
  g2022EC0.unkFAE = 0;
}

u8 sub_8038478 (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (g2022EC0.unk321[arg0] > 250 - arg1)
    return 1;
  return 0;
}

u32 sub_80384BC (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (g2022EC0.unk321[arg0] < arg1)
    return 1;
  return 0;
}

static inline u8 sub_8038478_inline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (g2022EC0.unk321[arg0] > 250 - arg1)
    return 1;
  return 0;
}

static inline u8 sub_80384BC_inline (u16 arg0, u8 arg1) {
  if (!arg0)
    return 1;
  if (arg0 > 800)
    return 1;
  if (arg1 > 250)
    return 1;
  if (g2022EC0.unk321[arg0] < arg1)
    return 1;
  return 0;
}

void sub_80384FC (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!sub_8038478_inline(arg0, arg1))
    g2022EC0.unk321[arg0] += arg1;
  else
    g2022EC0.unk321[arg0] = 250;
}

void sub_8038574 (u16 arg0, u8 arg1) {
  if (!arg0)
    return;
  if (arg0 > 800)
    return;
  if (!sub_80384BC_inline(arg0, arg1))
    g2022EC0.unk321[arg0] -= arg1;
  else
    g2022EC0.unk321[arg0] = 0;
}

void sub_80385E8 (u16 arg0) {
  if (800 - g2022EC0.unkFAC < arg0)
    g2022EC0.unkFAC = 800;
  else
    g2022EC0.unkFAC += arg0;
}

void sub_8038618 (u16 arg0) {
  if (g2022EC0.unkFAC < arg0)
    g2022EC0.unkFAC = 0;
  else
    g2022EC0.unkFAC -= arg0;
}

void sub_803863C (void) {
  g2022EC0.unkFB2 = g80DD816[g2022EC0.unkFB2];
}

void sub_803865C (void) {
  g2022EC0.unkFB2 = g80DD820[g2022EC0.unkFB2];
}

void sub_803867C (void) {
  u32 i;
  sub_8034E1C();
  gCardSortContext.cardCount = 800;
  g8E0CE68[g2022EC0.unkFB2]();
  sub_8034A8C();
  for (i = 0; i < gCardSortContext.cardCount; i++)
    g2022EC0.unk964[i] = gSortableEntries[i].cardId;
}

void sub_80386E4 (void) {
  u32 i;
  for (i = 0; i < gCardSortContext.cardCount; i++) {
    u16 r3 = g2022EC0.unk964[i];
    int temp;
    gSortableEntries[i].cardId = r3;
    temp = g2022EC0.unk321[r3] * 800 + 800;
    gSortableEntries[i].sortKey = temp - r3;
  }
}

void sub_8038760 (void) {
  g2022EC0.unkFB0 = g80DD85C[g2022EC0.unkFB0];
}

void sub_803877C (void) {
  g2022EC0.unkFB0 = g80DD862[g2022EC0.unkFB0];
}

void sub_8038798 (void) {
  g2022EC0.unkFB0 = g80DD868[g2022EC0.unkFB0];
}

void sub_80387B4 (void) {
  g2022EC0.unkFB0 = g80DD86E[g2022EC0.unkFB0];
}

void sub_80387D0 (void) {
  g2022EC0.unkFB0 = g80DD88C[g2022EC0.unkFB0];
}

void sub_80387EC (void) {
  g2022EC0.unkFB0 = g80DD897[g2022EC0.unkFB0];
}

void sub_8038808 (void) {
  g2022EC0.unkFB0 = g80DD8A2[g2022EC0.unkFB0];
}

void sub_8038824 (void) {
  g2022EC0.unkFB0 = g80DD8AD[g2022EC0.unkFB0];
}

void sub_8038840 (void) {
  g2022EC0.unkFB1 = g80DD812[g2022EC0.unkFB1];
}

extern u8 g3000C78[];
extern u8 g3001078[];

extern u8 g20231E1[];
extern u8 gTrunkCardQty[];

extern u8 g80DD668[]; // {'Y', 'U', 'G', 'I', 'O', 'H'};
extern u8 g80DD6B0[];

struct Unk8FA3558 {
  u8 unk0;
  u8 filler4[4];
} extern *g8FA3558[];

u16 sub_8032644 (u8*, u32);
void sub_80325D4 (void);
void sub_8038B1C (void);
void sub_8038B3C (void);

void sub_8038860 (void) {
  u32 i;
  //TODO: use initializer
  u8 arr[6]; //sizeof g80DD668
  memcpy(arr, g80DD668, 6); //sizeof arr
  sub_80325D4();
  g3000C78[0] = 0;
  for (i = 1; i < 801; i++)
    g3000C78[i] = g20231E1[i];
  g3000C78[801 + 0] = arr[0];
  g3000C78[801 + 1] = arr[1];
  g3000C78[801 + 2] = arr[2];
  g3000C78[801 + 3] = arr[3];
  g3000C78[801 + 4] = arr[4];
  g3000C78[801 + 5] = arr[5];
  g3000C38.unkC = g3000C78;
  g3000C38.unk10 = g3001078;
  g3000C38.unk0 = 807;
  g3000C38.unk28 = sub_8032644(g3000C78, 807);
}

void sub_8038908 (void) {
  if (!g2022EC0.unkFBF) {
    u8 temp = g80DD6B0[g2022EC0.unkFBB];
    g2022EC0.unkFBF = g8FA3558[temp][g2022EC0.unkFBE].unk0;
  }
  else
    g2022EC0.unkFBF--;
}

void sub_8038958 (void) {
  if (!g2022EC0.unkFBF) {
    u8 temp = g80DD6B0[g2022EC0.unkFBB];
    g2022EC0.unkFBE++;
    if (!g8FA3558[temp][g2022EC0.unkFBE].unk0)
      g2022EC0.unkFBE = 0;
  }
  sub_8038908();
}

void sub_80389B4 (void) {
  u32 i;
  for (i = 0; i < 801; i++) {
    g2022EC0.unk0[i] = gTrunkCardQty[i];
    g2022EC0.unk321[i] = 0;
    g2022EC0.unk642[i] = 0;
  }
  g2022EC0.unk0[0] = 0;
  g2022EC0.unkFA4 = 0;
  g2022EC0.unkFA6 = 0;
  g2022EC0.unkFA8 = 0;
  g2022EC0.unkFA9 = 0;
  g2022EC0.unkFAA = 0;
  g2022EC0.unkFAC = 0;
  g2022EC0.unkFAE = 0;
  g2022EC0.unkFB0 = 0;
  g2022EC0.unkFB1 = 0;
  g2022EC0.unkFB2 = 0;
  g2022EC0.unkFB4 = 0;
  g2022EC0.unkFB6 = 0;
  g2022EC0.unkFB8 = 0;
  g2022EC0.unkFB9 = 0;
  g2022EC0.unkFBA = 0;
  g2022EC0.unkFBB = 0;
  g2022EC0.unkFBC = 0;
  g2022EC0.unkFBD = 3;
}

void sub_8038A84 (void) {
  g2022EC0.unkFBB = g80DD670[g2022EC0.unkFBB];
}

void sub_8038AA4 (void) {
  g2022EC0.unkFBB = g80DD674[g2022EC0.unkFBB];
}

void sub_8038AC4 (void) {
  if (!g2022EC0.unkFBD)
    g2022EC0.unkFBC = g80DD678[g2022EC0.unkFBC];
  sub_8038B1C();
}

void sub_8038AF8 (void) {
  g2022EC0.unkFBC = g80DD678[0];
  sub_8038B3C();
}

void sub_8038B1C (void) {
  if (g2022EC0.unkFBD)
    g2022EC0.unkFBD--;
  else
    g2022EC0.unkFBD = 3;
}

void sub_8038B3C (void) {
  g2022EC0.unkFBD = 3;
}

void sub_8038B50 (void) {
  u32 i;
  for (i = 1; i < 801; i++) {
    AddTradeReceivedQty(i, g3001078[i]);
    RemoveCardQtyFromTrunk(i, g2022EC0.unk321[i]);
    AddCardQtyToTrunk(i, g2022EC0.unk642[i]);
  }
}

void sub_8038BA0 (void) {
  u8 temp = g80DD6B0[g2022EC0.unkFBB];
  g2022EC0.unkFBE = 0;
  g2022EC0.unkFBF = g8FA3558[temp][g2022EC0.unkFBE].unk0;
}

void sub_8038BE0 (void) {
  g2022EC0.unkFBB = 3;
}

extern u16 gOamBuffer[];
void sub_8038F1C(void);
void sub_803A378(void);
void sub_803A3D4(void);
void sub_8039724(void);
void sub_8039918(void);
void sub_8039870(void);
void sub_803A568(void);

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

void sub_8038BF4 (void) {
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
  sub_8038F1C();
  sub_803A378();
  sub_803A3D4();
  sub_8039724();
  sub_8039918();
  sub_8039870();
  sub_803A568();
}

extern u8 g80DD6B4[];
extern u8 g80DD6B9[];
__attribute__((section(".text6_80390B8")))
void sub_80390B8 (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &g80DD6B4[arg0];
  offset = (g80DD6B9[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  ConvertU16ToDigitBuffer(gCardInfo.id, 1);
  *ptr++ = gDigitBufferU16[0] + 7 | 0x5000;
  *ptr++ = gDigitBufferU16[1] + 7 | 0x5000;
  ptr[0] = gDigitBufferU16[2] + 7 | 0x5000;
  ptr[1] = gDigitBufferU16[3] + 7 | 0x5000;
}
void sub_803912C (u8);
void sub_803A1EC (u8);
extern u8 g80DD6DC[];
extern u8 g80DD6E1[];
__attribute__((section(".text6_803A264")))
void sub_803A264 (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &g80DD6DC[arg0];
  offset = (g80DD6E1[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  ConvertU16ToDigitBuffer(g2022EC0.unk0[GetTradeTrunkCardIdAtCursorOffset(arg0)], 1);
  *ptr = gDigitBufferU16[0] + 7 | 0x5000;
  ptr++;
  *ptr = gDigitBufferU16[1] + 7 | 0x5000;
  ptr[1] = gDigitBufferU16[2] + 7 | 0x5000;
}
void sub_803A2D4 (u8);
extern u8 g80DD6E6[];
extern u8 g80DD6EB[];
__attribute__((section(".text6_803A2D4")))
void sub_803A2D4 (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &g80DD6E6[arg0];
  offset = (g80DD6EB[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  ConvertU16ToDigitBuffer(g2022EC0.unk321[GetTradeTrunkCardIdAtCursorOffset(arg0)], 0);
  *ptr = gDigitBufferU16[2] + 7 | 0x5000;
  ptr++;
  *ptr = gDigitBufferU16[3] + 7 | 0x5000;
  ptr[1] = gDigitBufferU16[4] + 7 | 0x5000;
}

__attribute__((section(".text6_803A34C")))
void sub_803A34C (u8 arg0) {
  sub_80573D0(gBgVram.cbb4 + g80DD73A[arg0] * 32, gCardInfo.id);
}

void sub_80396B0 (void);
__attribute__((section(".text6_803A378")))
void sub_803A378 (void) {
  u8 *base;
  CpuFill16(0, base = (void *)0x02004400, 32);
  CopyStringTilesToVRAMBuffer(base + 0x20, (const u8 *)0x080DDF7C, 0x901);
  CpuFill16(0x5000, base + 0x3000, 0x800);
  sub_80396B0();
}

void sub_803C308 (void);
void sub_803D888 (void);
void sub_803D8E4 (void);
void sub_803CDAC (void);
void sub_803CFA0 (void);
void sub_803CEF8 (void);
void sub_803DA78 (void);

// Placed here (not next to its twin sub_8038BF4) so agbcc allocates the BG
// address registers in retail order; next to the twin it swaps gBG0VOFS/gBG0HOFS.
__attribute__((section(".text6_803C03C")))
void sub_803C03C(void) {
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
  sub_803C308();
  sub_803D888();
  sub_803D8E4();
  sub_803CDAC();
  sub_803CFA0();
  sub_803CEF8();
  sub_803DA78();
}

extern u16 g80DD96A[];
__attribute__((section(".text6_803BD18")))
void sub_803BD18 (u8 arg0) {
  u8 *dest = gBgVram.cbb4 + g80DD96A[arg0] * 32;
  u8 val = g2022EC0.unk642[gCardInfo.id];
  if (val != 0) {
    sub_80573D0(dest, gCardInfo.id);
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

void sub_803A4B4 (void);
void sub_803A4D8 (void);
void sub_803A424 (void);
void sub_803A17C (void);
void sub_80396B0 (void);
void sub_8039A74 (void);
void sub_803A4FC (void);
extern u8 g2023E69;
extern void (*g8E0CE90[])(u8);
extern u8 g2023E79;
extern void (*g8E0CEA0[])(u8);
void sub_803AA14 (u8);
void sub_803AAB0 (u8);

extern u8 g80DD902[];
extern u8 g80DD907[];

__attribute__((section(".text6_803BC88")))
void sub_803BC88 (u8 arg0) {
  u32 offset;
  u16 *ptr;
  u8 i;
  const u8 *col = &g80DD902[arg0];
  offset = (g80DD907[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  i = 0;
  if (g2022EC0.unk642[gCardInfo.id]) {
    for (; i <= 11 && i < gCardInfo.level; i++)
      *ptr-- = 0x5001;
  }
  for (; i <= 11; i++)
    *ptr-- = 0x5000;
}

extern u8 g80DD7EA[];
extern u8 g80DD7EF[];

__attribute__((section(".text6_803D768")))
void sub_803D768 (u8 arg0) {
  u32 offset;
  u16 *ptr;
  u8 i;
  const u8 *col = &g80DD7EA[arg0];
  offset = (g80DD7EF[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  i = 0;
  if (g2022EC0.unk321[gCardInfo.id]) {
    for (; i <= 11 && i < gCardInfo.level; i++)
      *ptr-- = 0x5001;
  }
  for (; i <= 11; i++)
    *ptr-- = 0x5000;
}

extern u8 g80DD916[];
extern u8 g80DD91B[];
__attribute__((section(".text6_803AC2C")))
void sub_803AC2C (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &g80DD916[arg0];
  offset = (g80DD91B[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (g2022EC0.unk642[gCardInfo.id]) {
    ConvertU16ToDigitBuffer(g2022EC0.unk642[((u32 (*)(u8))GetTradeReceivedCardIdAtCursorOffset)(arg0)], 0);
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

void sub_803BD18 (u8);
void sub_803BEE4 (void);
void sub_803BF08 (void);
void sub_803B468 (void);
void sub_803BE54 (void);
void sub_803B510 (void);
void sub_803B2A8 (void);
extern u8 g2023E71;
extern void (*g8E0CEB0[])(u8);
extern void (*g8E0CEC0[])(void);
u16 sub_803E6F8 (void);
void sub_803B71C (void);
void sub_803A60C (void);
void sub_803BFF8 (void);
void sub_803E56C (void);
void sub_803BE9C (void);
void sub_803BFB8 (void);
void sub_803B5BC (void);
void sub_803BEC0 (void);
void sub_803B9B8 (void);
u16 sub_803E7CC (void);
void sub_803B924 (void);
void sub_803B780 (void);
void sub_803B7EC (void);
void sub_803E62C (void);
void sub_803BA50 (void);
void sub_803B66C (void);
void sub_803BF2C (void);
void sub_803BAB4 (void);
void sub_803D9C4 (void);
void sub_803D9E8 (void);
void sub_803CEF8 (void);
void sub_803D934 (void);
void sub_803CFA0 (void);
void sub_803CD38 (void);
void sub_803D0F8 (void);
void sub_803DA0C (void);
void sub_803D5B8 (void);
void sub_803D97C (void);
void sub_803D958 (void);
void sub_803C4A4 (u8);
void sub_803C540 (u8);
void sub_803D768 (u8);
void sub_803C6BC (u8);
void sub_803D7F8 (u8);
void CopyStarTile(void*);
void CopySwordTile(void*);
void CopyShieldTile(void*);


extern u16 g8A31F24[][30];
extern u8 g8A32D34[];
extern u8 g8A3BCD4[];
extern u8 g8A3617C[];
extern u16 g8A3875C[][30];
extern u16 g8A38C0C[];
extern u16 g8A351EC[][30];
extern u16 g8A3569C[];
extern const u8 g80DD9DC[];
extern const u8 g80DDF34[];
extern u16 g8A38D8C[][30];
extern const u8 g80DE004[];
extern const u8 g80DE194[];
extern const u8 g80DE400[];
extern u16 g8A323D4[][30];
u16 sub_08007FEC (u8, u8, u16);
void sub_800800C(u8, u8, u16, u16);
void CopyCardIconPalette (void * dest);
extern const u8 g80DE4C4[];
extern u8 g8DF811C[];
extern u8 *gAttributeIconTiles[][NUM_LANGUAGES];
void sub_803BB4C (void);
extern u16 g80DD8F8[];
extern u8 g80DD8EE[];
extern u8 g80DD8F3[];
void sub_803A0AC (void);
extern u16 g80DD6C8[];
extern u8 g80DD6BE[];
extern u8 g80DD6C3[];

__attribute__((section(".text6_803A10C")))
void sub_803A10C (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + g80DD6C8[3] * 32;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(0));
  sub_803912C(0);
}

void sub_8038CE0 (void) {
  u32 i = 0;
  void (**funcTable)(u8) = g8E0CE90;
  u8* ptr = &g2023E69;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    sub_80390B8(i);
    sub_803912C(i);
    sub_803A1EC(i);
    sub_803A264(i);
    sub_803A2D4(i);
    funcTable[*ptr](i);
    sub_803A34C(i);
  }
  sub_803A4B4();
	sub_803A4D8();
	sub_8039870();
	sub_803A424();
	sub_8039918();
	sub_80396B0();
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
void sub_8039BDC (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CE90;
  u8 *ptr = &g2023E69;
  do {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    sub_80390B8(i);
    sub_803912C(i);
    sub_803A1EC(i);
    sub_803A264(i);
    sub_803A2D4(i);
    funcTable[*ptr](i);
    sub_803A34C(i);
  } while (++i <= 4);
  sub_8039870();
  sub_803A424();
  sub_80396B0();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock1();
  LoadCharblock3();
  LoadCharblock4();
}

void sub_8039FD8 (void);
void sub_803A46C (void);
void sub_803A448 (void);
void sub_803A5A8 (void);

__attribute__((section(".text6_8039EDC")))
void sub_8039EDC (void) {
  sub_8039FD8();
  sub_803A46C();
  sub_803A448();
  sub_8039A74();
  sub_803A4FC();
  sub_803A5A8();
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
void sub_8039F40 (void) {
  sub_80396B0();
  sub_8039A74();
  sub_803A4FC();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock1();
}

__attribute__((section(".text6_8039C68")))
void sub_8039C68 (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CE90;
  u8* ptr = &g2023E69;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    sub_80390B8(i);
    sub_803A1EC(i);
    sub_803A264(i);
    sub_803A2D4(i);
    funcTable[*ptr](i);
    sub_803A34C(i);
  }
  sub_803A10C();
  sub_8039870();
  sub_803A424();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}

__attribute__((section(".text6_803A3D4")))
void sub_803A3D4 (void) {
  u32 i;
  LZ77UnCompWram(g8A32D34, gBgVram.cbb0);
  for (i = 0; i < 20; i++)
    CpuCopy16(g8A351EC[i], gBgVram.cbb0 + 0x7800 + i * 64, 60);
  CpuCopy16(g8A3569C, gPaletteBuffer, 128);
}

__attribute__((section(".text6_803A588")))
void sub_803A588 (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803A6F8")))
void sub_803A6F8 (void) {
  u32 i = 0;
  void (**funcTable)(u8) = g8E0CEA0;
  u8 *ptr = &g2023E79;
  for (; i < 5; i++) {
    SetCardInfo((u16)((u16 (*)(u32))GetTradeReceivedCardIdAtCursorOffset)(i));
    sub_803AA14(i);
    sub_803AAB0(i);
    sub_803BC88(i);
    sub_803AC2C(i);
    funcTable[*ptr](i);
    sub_803BD18(i);
  }
  sub_803BEE4();
  sub_803BF08();
  sub_803B468();
  sub_803BE54();
  sub_803B510();
  sub_803B2A8();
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
void sub_803A7B4 (void) {
  u32 i;
  u16 r7;
  CpuFill16(0, gBgVram.cbb0 + 0x8000, 32);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8020, g80DE004, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(g8A38D8C[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
  r7 = sub_08007FEC(4, 3, 0xB800) & 0xFF00;
  for (i = 0; i < 10; i++) {
    sub_800800C(i + 4, 15, 0xB800, (g8DF811C[i] + 61) | r7);
    sub_800800C(i + 4, 16, 0xB800, (g8DF811C[i] + 63) | r7);
  }
}

extern u8 *gTypeIconTiles[][NUM_LANGUAGES];

__attribute__((section(".text6_803A878")))
void sub_803A878 (void) {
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
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC0E0, g80DE4C4, 0x1801);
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
    tile = g80DD8F8[i];
    /* Forming qx before off is load-bearing: it materialises the x-table address first, as in retail. */
    qx = g80DD8EE + i;
    off = (g80DD8F3[i] << 5) + 0x7C00;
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
  sub_803BB4C();
}

__attribute__((section(".text6_803B71C")))
void sub_803B71C (void) {
  sub_803A60C();
  sub_803BE54();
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
  sub_803BFF8();
  REG_DISPCNT = 0xFE00;
}

__attribute__((section(".text6_803B780")))
void sub_803B780 (void) {
  u8 i = 0;
  struct Unk2022EC0 *g = &g2022EC0;
  void (**funcTable)(u8) = g8E0CEA0;
  u8 *ptr = &g->unkFB9;
  u16 temp;
  do {
    u8 *unk642;
    temp = GetTradeReceivedCardIdAtCursorOffset(i);
    unk642 = g->unk642;
    if (*(u8 *)((u32)temp + (u32)unk642)) {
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
void sub_803B7EC (void) {
  sub_803BB4C();
  sub_803B468();
  sub_803BE54();
  sub_803B2A8();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock1();
  LoadCharblock3();
  LoadCharblock4();
}

__attribute__((section(".text6_803B924")))
void sub_803B924 (void) {
  sub_803BEE4();
  sub_803BF08();
  sub_803BE54();
  gBLDY = 4;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803B964")))
void sub_803B964 (void) {
  sub_803A7B4();
  sub_803BE9C();
  sub_803B5BC();
  sub_803BEC0();
  sub_803BFB8();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT |= DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803B9B8")))
void sub_803B9B8 (void) {
  sub_803B5BC();
  sub_803BEC0();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

__attribute__((section(".text6_803B9D4")))
void sub_803B9D4 (void) {
  sub_803A60C();
  sub_803A7B4();
  sub_803B5BC();
  sub_803BEC0();
  sub_803BFB8();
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
  sub_803BFF8();
  REG_DISPCNT = 0xFF00;
}

void sub_803BAD8 (void);
void sub_803BE78 (void);
void sub_803BFD8 (void);

__attribute__((section(".text6_803BA50")))
void sub_803BA50 (void) {
  sub_803BAD8();
  sub_803BE9C();
  sub_803BE78();
  sub_803B66C();
  sub_803BF2C();
  sub_803BFD8();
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
void sub_803BAB4 (void) {
  sub_803B2A8();
  sub_803B66C();
  sub_803BF2C();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock1();
}

__attribute__((section(".text6_803BAD8")))
void sub_803BAD8 (void) {
  u32 i;
  CpuFill16(0, gBgVram.cbb0 + 0x8000, 32);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8020, g80DE194, 0x901);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x9920, g80DE400, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(g8A323D4[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
}

__attribute__((section(".text6_803BB4C")))
void sub_803BB4C (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CEA0;
  u8* ptr = &g2023E79;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(i));
    sub_803AA14(i);
    sub_803AAB0(i);
    sub_803BC88(i);
    sub_803AC2C(i);
    funcTable[*ptr](i);
    sub_803BD18(i);
  }
}

__attribute__((section(".text6_803BC18")))
void sub_803BC18 (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + (g80DD8F8[1] << 5);
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(4));
  sub_803AAB0(4);
}

__attribute__((section(".text6_803BBA8")))
void sub_803BBA8 (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + g80DD8F8[3] * 32;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(0));
  sub_803AAB0(0);
}

__attribute__((section(".text6_803C128")))
void sub_803C128 (void) {
  u32 i = 0;
  void (**funcTable)(u8) = g8E0CEB0;
  u8 *ptr = &g2023E71;
  for (; i < 5; i++) {
    SetCardInfo((u16)((u16 (*)(u32))sub_80383E4)(i));
    sub_803C4A4(i);
    sub_803C540(i);
    sub_803D768(i);
    sub_803C6BC(i);
    funcTable[*ptr](i);
    sub_803D7F8(i);
  }
  sub_803D9C4();
  sub_803D9E8();
  sub_803CEF8();
  sub_803D934();
  sub_803CFA0();
  sub_803CD38();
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

extern u16 g8A3581C[][30];

__attribute__((section(".text6_803C1E4")))
void sub_803C1E4 (void) {
  u32 i;
  u8 *base;
  u16 r7;

  CpuFill16(0, base = (void *)0x02008400, 32);
  CopyStringTilesToVRAMBuffer(base + 0x20, (const u8 *)0x080DE594, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(g8A3581C[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
  r7 = sub_08007FEC(4, 3, 0xB800) & 0xFF00;
  for (i = 0; i < 10; i++) {
    sub_800800C(i + 4, 5, 0xB800, (g8DF811C[i] + 21) | r7);
    sub_800800C(i + 4, 6, 0xB800, (g8DF811C[i] + 23) | r7);
    sub_800800C(i + 4, 15, 0xB800, (g8DF811C[i] + 61) | r7);
    sub_800800C(i + 4, 16, 0xB800, (g8DF811C[i] + 63) | r7);
  }
  for (i = 0; i < 14; i++) {
    sub_800800C(i + 16, 5, 0xB800, (g8DF811C[i] + 81) | r7);
    sub_800800C(i + 16, 6, 0xB800, (g8DF811C[i] + 83) | r7);
  }
}

extern u8 *gTypeIconTiles[][NUM_LANGUAGES];
extern u8 g80DD7D6[];
extern u8 g80DD7DB[];
extern u16 g80DD7E0[];
void sub_803D62C (void);

__attribute__((section(".text6_803C308")))
void sub_803C308 (void) {
  u8 i;
  u8 *ptr;
  CpuFill16(0, gBgVram.cbb0 + 0xC000, 32);
  ptr = gBgVram.cbb0 + 0xC000;
  CopyStarTile(ptr + 0x20);
  CopySwordTile(ptr + 0x40);
  CopyShieldTile(ptr + 0x60);
  CopyStringTilesToVRAMBuffer(ptr + 0xE0, (const u8 *)0x080DEA54, 0x1801);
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
      u16 tile = g80DD7E0[i];
      u16 col = g80DD7D6[i];
      u32 rowOff = (g80DD7DB[i] << 5) + 0x7C00;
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
  sub_803D62C();
}

extern u8 g80DD808[];
extern u8 g80DD80D[];

__attribute__((section(".text6_803CCAC")))
void sub_803CCAC (u8 arg0) {
  u16 tile;
  u16 *dest;
  const u8 *qx;
  u32 off;
  u8 i;
  tile = g80DD7E0[arg0] + 0x1C;
  /* Forming qx before off is load-bearing: it materialises the x-table address first, as in retail. */
  qx = g80DD808 + arg0;
  off = (g80DD80D[arg0] << 5) + 0x7C00;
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

extern u16 g80DD82A[];

__attribute__((section(".text6_after_803CCAC")))
void sub_803CD38 (void) {
  u16 *dest = (u16 *)0x02007438;
  *dest = (g80DD82A[g2022EC0.unkFB2] & 0x3FF) | 0x5000;
  dest++;
  *dest = ((g80DD82A[g2022EC0.unkFB2] + 1) & 0x3FF) | 0x5000;
  dest += 31;
  *dest = ((g80DD82A[g2022EC0.unkFB2] + 2) & 0x3FF) | 0x5000;
  dest[1] = ((g80DD82A[g2022EC0.unkFB2] + 3) & 0x3FF) | 0x5000;
}

__attribute__((section(".text6_after_8039C68_803E488")))
void sub_803E488 (void) {
  unsigned stopProcessing;
  u8 *unk642;
  sub_803B71C();
  stopProcessing = 0;
  unk642 = g2022EC0.unk642;
  while (stopProcessing != 1) {
    switch ((u16)sub_803E6F8()) {
      case 0x40:
        MoveTradeReceivedCursorUp(1);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803B7EC();
        break;
      case 0x80:
        MoveTradeReceivedCursorDown(1);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803B7EC();
        break;
      case 0x140:
        MoveTradeReceivedCursorUp(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803B7EC();
        break;
      case 0x180:
        MoveTradeReceivedCursorDown(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803B7EC();
        break;
      case 1:
        /* Cast to a u32-returning call: retail adds the return value
           to the base with no u16 zero-extension. */
        if (*(u8 *)(((u32 (*)(u8))GetTradeReceivedCardIdAtCursorOffset)(2) + (u32)unk642)) {
          sub_803E56C();
          sub_803B924();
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
        sub_803B780();
        break;
      case 8:
        sub_803E62C();
        sub_803A6F8();
        break;
      case 4:
        SetNextTradeReceivedSortMode();
        ResortTradeReceivedCardList();
        ResetTradeReceivedCursor();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803B7EC();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

asm(".section .text6_after_8039C68_803E488\n\t.byte 0, 0\n");

__attribute__((section(".text6_after_803E488_803E56C")))
void sub_803E56C (void) {
  unsigned stopProcessing;
  u8 *ptr;
  ResetTradeReceivedMenuCursor();
  PlayMusic(SFX_SELECT);
  sub_803B964();
  stopProcessing = 0;
  ptr = &g2022EC0.unkFB8;
  while (stopProcessing != 1) {
    switch ((u16)sub_803E7CC()) {
      case 0x40:
        MoveUpInTradeReceivedMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803B9B8();
        break;
      case 0x80:
        MoveDownInTradeReceivedMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803B9B8();
        break;
      case 0x20:
        MoveLeftInTradeReceivedMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803B9B8();
        break;
      case 0x10:
        MoveRightInTradeReceivedMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803B9B8();
        break;
      case 1:
        g8E0CEC0[*ptr]();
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
        sub_803B780();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

__attribute__((section(".text6_after_803E488_803E7CC")))
u16 sub_803E7CC (void) {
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
u16 sub_803E6F8 (void) {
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
void sub_803E62C (void) {
  u8 r6;
  unsigned stopProcessing;
  g2022EC0.unkFB8 = g2022EC0.unkFBA;
  r6 = g2022EC0.unkFBA;
  PlayMusic(SFX_SELECT);
  sub_803BA50();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch ((u16)sub_803E7CC()) {
      case REPEAT_DPAD_UP:
        MoveUpInTradeReceivedSortModeMenu();
        switch (g2022EC0.unkFB8) {
          case 10:
            g2022EC0.unkFBA = r6;
            break;
          default:
            g2022EC0.unkFBA = g2022EC0.unkFB8;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803BAB4();
        break;
      case REPEAT_DPAD_DOWN:
        MoveDownInTradeReceivedSortModeMenu();
        switch (g2022EC0.unkFB8) {
          case 10:
            g2022EC0.unkFBA = r6;
            break;
          default:
            g2022EC0.unkFBA = g2022EC0.unkFB8;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803BAB4();
        break;
      case REPEAT_DPAD_LEFT:
        MoveLeftInTradeReceivedSortModeMenu();
        switch (g2022EC0.unkFB8) {
          case 10:
            g2022EC0.unkFBA = r6;
            break;
          default:
            g2022EC0.unkFBA = g2022EC0.unkFB8;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803BAB4();
        break;
      case REPEAT_DPAD_RIGHT:
        MoveRightInTradeReceivedSortModeMenu();
        switch (g2022EC0.unkFB8) {
          case 10:
            g2022EC0.unkFBA = r6;
            break;
          default:
            g2022EC0.unkFBA = g2022EC0.unkFB8;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803BAB4();
        break;
      case NEW_A_BUTTON:
        switch (g2022EC0.unkFB8) {
          case 10:
            g2022EC0.unkFBA = r6;
            break;
          default:
            g2022EC0.unkFBA = g2022EC0.unkFB8;
        }
        ResortTradeReceivedCardList();
        ResetTradeReceivedCursor();
        PlayMusic(SFX_SELECT);
        WaitForVBlank();
        stopProcessing = 1;
        break;
      case NEW_B_BUTTON:
      case NEW_START_BUTTON:
        g2022EC0.unkFBA = r6;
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

void sub_8038DA0 (void) {
  u16 r7;
  u32 i;
  CpuFill16(0, gBgVram.cbb0 + 0x8000, 32);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8020, g80DD9DC, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(g8A31F24[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
  r7 = sub_08007FEC(4, 3, 0xB800) & 0xFF00;
  for (i = 0; i < 10; i++) {
    sub_800800C(i + 4, 5, 0xB800, (g8DF811C[i] + 21) | r7);
    sub_800800C(i + 4, 6, 0xB800, (g8DF811C[i] + 23) | r7);
    sub_800800C(i + 4, 7, 0xB800, (g8DF811C[i] + 41) | r7);
    sub_800800C(i + 4, 8, 0xB800, (g8DF811C[i] + 43) | r7);
    sub_800800C(i + 4, 15, 0xB800, (g8DF811C[i] + 61) | r7);
    sub_800800C(i + 4, 16, 0xB800, (g8DF811C[i] + 63) | r7);
  }
  for (i = 0; i < 14; i++) {
    sub_800800C(i + 16, 5, 0xB800, (g8DF811C[i] + 81) | r7);
    sub_800800C(i + 16, 6, 0xB800, (g8DF811C[i] + 83) | r7);
  }
  for (i = 0; i < 12; i++) {
    sub_800800C(i + 16, 7, 0xB800, (g8DF811C[i] + 109) | r7);
    sub_800800C(i + 16, 8, 0xB800, (g8DF811C[i] + 111) | r7);
  }
}

// In .text6c so this lands at 0x08039CE8 between asm/code3.o(.text6) and (.text6b);
// trade_menu.o(.text) itself is linked before .text6 (see ldscript.ld).
__attribute__((section(".text6c"))) void sub_8039CE8 (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CE90;
  u8* ptr = &g2023E69;
  do {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    sub_80390B8(i);
    sub_803A1EC(i);
    sub_803A264(i);
    sub_803A2D4(i);
    funcTable[*ptr](i);
    sub_803A34C(i);
    i++;
  } while (i <= 4);
  sub_803A17C();
  sub_8039870();
  sub_803A424();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
__attribute__((section(".text6a"))) void sub_803A0AC (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CE90;
  u8 *ptr = &g2023E69;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    sub_80390B8(i);
    sub_803912C(i);
    sub_803A1EC(i);
    sub_803A264(i);
    sub_803A2D4(i);
    funcTable[*ptr](i);
    sub_803A34C(i);
  }
}
/*
void sub_8038F1C (void) {
  u8 i, j;
  CpuFill16(0, gBgVram.cbb0 + 0xC000, 32);
  CopyStarTile(gBgVram.cbb0 + 0xC020);
  CopySwordTile(gBgVram.cbb0 + 0xC040);
  CopyShieldTile(gBgVram.cbb0 + 0xC060);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC0E0, g80DDF34, 0x1801);
  for (i = 0; i < 2; i++)
    CpuCopy16(gAttributeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xD2A0 + i * 256, 256);
  CopyCardIconPalette(gPaletteBuffer + 0xA0);
  CpuFill16(0x5000, gBgVram.cbb0 + 0xF7A6, 0x800);
  for (i = 0; i < 5; i++) {
    u16 r3 = g80DD6C8[i];
    for (j = 0; j < 7; j++) {
      
    }
    
  }
  sub_803A0AC();
}
*/

__attribute__((section(".text6_803D208")))
void sub_803D208 (void) {
  u8 i = 0;
  struct Unk2022EC0 *data = &g2022EC0;
  void (**funcTable)(u8) = g8E0CEB0;
  u8 *ptr = &data->unkFB1;
  do {
    u16 idx = sub_80383E4(i);
    u8 *tbl = data->unk321;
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
void sub_803D62C (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CEB0;
  u8 *ptr = &g2023E71;
  do {
    SetCardInfo((u16)sub_80383E4(i));
    sub_803C4A4(i);
    sub_803C540(i);
    sub_803D768(i);
    sub_803C6BC(i);
    funcTable[*ptr](i);
    sub_803D7F8(i);
  } while (++i <= 4);
}

extern u16 g80DD7E0[];

__attribute__((section(".text6_803D688")))
void sub_803D688 (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + g80DD7E0[3] * 32;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  ptr -= 0x500;
  CpuSet(ptr, ptr + 0x500, 0x280);
  SetCardInfo((u16)sub_80383E4(0));
  sub_803C540(0);
}

__attribute__((section(".text6_803D274")))
void sub_803D274 (void) {
  sub_803D62C();
  sub_803CEF8();
  sub_803D934();
  sub_803CD38();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock1();
  LoadCharblock3();
  LoadCharblock4();
}

__attribute__((section(".text6_803D3CC")))
void sub_803D3CC (void) {
  sub_803D9C4();
  sub_803D9E8();
  sub_803D934();
  gBLDY = 4;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803D40C")))
void sub_803D40C (void) {
  sub_803D62C();
  sub_803CEF8();
  sub_803CD38();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock1();
  LoadCharblock3();
  LoadCharblock4();
}

__attribute__((section(".text6_803D528")))
void sub_803D528 (void) {
  sub_803D5B8();
  sub_803D97C();
  sub_803D958();
  sub_803D0F8();
  sub_803DA0C();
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
void sub_803D594 (void) {
  sub_803CD38();
  sub_803D0F8();
  sub_803DA0C();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock1();
}

__attribute__((section(".text6")))
void sub_8039B88 (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CE90;
  u8 *ptr = &g2023E69;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(i));
    funcTable[*ptr](i);
  }
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
}

void sub_803C03C (void);
void sub_803DAD8 (void);

__attribute__((section(".text6_803D1A4")))
void sub_803D1A4 (void) {
  sub_803C03C();
  sub_803D934();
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
  sub_803DAD8();
  REG_DISPCNT = 0xFE00;
}
u16 sub_803EBD4 (void);

__attribute__((section(".text6_803EA34")))
void sub_803EA34 (void) {
  u8 r6;
  unsigned stopProcessing;
  g2022EC0.unkFB0 = g2022EC0.unkFB2;
  r6 = g2022EC0.unkFB2;
  PlayMusic(SFX_SELECT);
  sub_803D528();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch (sub_803EBD4()) {
      case NEW_DPAD_UP:
        sub_80387D0();
        switch (g2022EC0.unkFB0) {
          case 10:
            g2022EC0.unkFB2 = r6;
            break;
          default:
            g2022EC0.unkFB2 = g2022EC0.unkFB0;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D594();
        break;
      case NEW_DPAD_DOWN:
        sub_80387EC();
        switch (g2022EC0.unkFB0) {
          case 10:
            g2022EC0.unkFB2 = r6;
            break;
          default:
            g2022EC0.unkFB2 = g2022EC0.unkFB0;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D594();
        break;
      case NEW_DPAD_LEFT:
        sub_8038808();
        switch (g2022EC0.unkFB0) {
          case 10:
            g2022EC0.unkFB2 = r6;
            break;
          default:
            g2022EC0.unkFB2 = g2022EC0.unkFB0;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D594();
        break;
      case NEW_DPAD_RIGHT:
        sub_8038824();
        switch (g2022EC0.unkFB0) {
          case 10:
            g2022EC0.unkFB2 = r6;
            break;
          default:
            g2022EC0.unkFB2 = g2022EC0.unkFB0;
        }
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D594();
        break;
      case NEW_A_BUTTON:
        switch (g2022EC0.unkFB0) {
          case 10:
            g2022EC0.unkFB2 = r6;
            break;
          default:
            g2022EC0.unkFB2 = g2022EC0.unkFB0;
        }
        sub_803867C();
        sub_8038464();
        PlayMusic(SFX_SELECT);
        WaitForVBlank();
        stopProcessing = 1;
        break;
      case NEW_B_BUTTON:
      case NEW_START_BUTTON:
        g2022EC0.unkFB2 = r6;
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

void sub_803E96C (void);
void sub_803C128 (void);

__attribute__((section(".text6_803EB00")))
u16 sub_803EB00 (void) {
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
void sub_803E880 (void) {
  unsigned stopProcessing;
  sub_803D1A4();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch (sub_803EB00()) {
      case NEW_DPAD_UP:
        sub_8038424(1);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D274();
        break;
      case NEW_DPAD_DOWN:
        MoveTradeOfferCursorDown(1);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D274();
        break;
      case NEW_DPAD_UP | REPEAT_R_BUTTON:
        sub_8038424(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D274();
        break;
      case NEW_DPAD_DOWN | REPEAT_R_BUTTON:
        MoveTradeOfferCursorDown(0x32);
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D274();
        break;
      case NEW_A_BUTTON:
        if (g2022EC0.unk321[((u32 (*)(u8))sub_80383E4)(2)]) {
          sub_803E96C();
          sub_803D3CC();
          if (!sub_80383A0())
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
        sub_8038840();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D208();
        break;
      case NEW_START_BUTTON:
        sub_803EA34();
        sub_803C128();
        break;
      case NEW_SELECT_BUTTON:
        sub_803863C();
        sub_803867C();
        sub_8038464();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D274();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

__attribute__((section(".text6_803D888")))
void sub_803D888 (void) {
  u8 *base;

  CpuFill16(0, base = (void *)0x02004400, 32);
  CopyStringTilesToVRAMBuffer(base + 0x20, (const u8 *)0x080DEA9C, 0x901);
  CpuFill16(0x5000, base + 0x3000, 0x800);
  sub_803CD38();
}

__attribute__((section(".text6_803D8E4")))
void sub_803D8E4 (void) {
  u32 i;
  LZ77UnCompWram(g8A3617C, gBgVram.cbb0);
  for (i = 0; i < 20; i++)
    CpuCopy16(g8A3875C[i], gBgVram.cbb0 + 0x7800 + i * 64, 60);
  CpuSet(g8A38C0C, gPaletteBuffer, 0x40);
}


__attribute__((section(".text6_8039FD8")))
void sub_8039FD8 (void) {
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
    src = g8A323D4;
    src = (void *)(off + (u32)src);
    dst = (void *)(i << 6);
    dst = (void *)((u32)dst + 0x0200BC00);
    CpuSet(src, dst, 0x1E);
    off += 0x3C;
  } while (++i <= 0x13);
}

extern u16 g8A32884[][30];
__attribute__((section(".text6_803A04C")))
void sub_803A04C (void) {
  u32 i;
  u32 off;
  void *dst;
  const void *src;
  u8 *base;

  CpuFill16(0, base = (void *)0x02008400, 32);
  CopyStringTilesToVRAMBuffer(base + 0x20, (const u8 *)0x080DDE9C, 0x901);
  i = 0;
  off = 0;
  do {
    src = g8A32884;
    src = (void *)(off + (u32)src);
    dst = (void *)(i << 6);
    dst = (void *)((u32)dst + 0x0200BC00);
    CpuSet(src, dst, 0x1E);
    off += 0x3C;
  } while (++i <= 0x13);
}

__attribute__((section(".text6_803BE04")))
void sub_803BE04 (void) {
  u32 i;
  u32 off;
  void *dst;
  const void *src;
  LZ77UnCompWram((void *)0x08A396EC, (void *)0x02000400);
  i = 0;
  off = 0;
  do {
    src = g8A3BCD4;
    src = (void *)(off + (u32)src);
    dst = (void *)(i << 6);
    dst = (void *)((u32)dst + 0x02007C00);
    CpuSet(src, dst, 0x1E);
    off += 0x3C;
  } while (++i <= 0x13);
  CpuSet((void *)0x08A3C184, (void *)gPaletteBuffer, 0x40);
}

__attribute__((section(".text6_803BE78")))
void sub_803BE78 (void) {
  u16 *oam = gOamBuffer + 20;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803BF98")))
void sub_803BF98 (void) {
  gBLDCNT = 0xF2;
  gBLDALPHA = 0x10;
  gBLDY = 4;
}

__attribute__((section(".text6_803D97C")))
void sub_803D97C (void) {
  u16 *oam = gOamBuffer + 44;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803DA78")))
void sub_803DA78 (void) {
  gBLDCNT = 0xF2;
  gBLDALPHA = 0x10;
  gBLDY = 4;
}

__attribute__((section(".text6_after_803E7CC")))
void sub_803E850 (void) {
  PlayMusic(SFX_SELECT);
  SetCardInfo(((u32 (*)(u8))GetTradeReceivedCardIdAtCursorOffset)(2));
  ShowCardDetailView();
  sub_803B9D4();
}

asm(".section .text6_after_803E7CC\n\t.byte 0, 0\n");

__attribute__((section(".text6_803E870")))
void sub_803E870 (void) {
  PlayMusic(SFX_SELECT);
  WaitForVBlank();
}

__attribute__((section(".text6_803ED68")))
u32 sub_803ED68 (void) {
  PlayMusic(SFX_CANCEL);
  return 1;
}

__attribute__((section(".text6_803ED04")))
u8 sub_803ED04 (void) {
  u8 result = 0;
  u16 idx = sub_80383E4(2);
  u8 temp = g2022EC0.unk321[idx];
  if (!sub_80384BC(idx, temp)) {
    sub_8038574(idx, temp);
    AddTradeTrunkQty(idx, temp);
    if (!g2022EC0.unk321[idx]) {
      sub_8038344();
      sub_8038618(1);
      SkipTradeOfferCursorToNonZeroQtyCard();
      result = 1;
    }
  }
  PlayMusic(SFX_SELECT);
  sub_803D274();
  return result;
}



asm(".section .text6_803ED68\n\t.byte 0, 0\n");

__attribute__((section(".text6_803A5A8")))
void sub_803A5A8 (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803A568")))
void sub_803A568 (void) {
  gBLDCNT = 0xF2;
  gBLDALPHA = 0x10;
  gBLDY = 4;
}

__attribute__((section(".text6_803A5C8")))
void sub_803A5C8 (void) {
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x18;
  REG_WIN1H = 0x4D4;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x183F;
}

__attribute__((section(".text6_803BFB8")))
void sub_803BFB8 (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803DA98")))
void sub_803DA98 (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803DAD8")))
void sub_803DAD8 (void) {
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x18;
  REG_WIN1H = 0x4D4;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x183F;
}

extern u8 g8A3C304[];
extern u16 g8A40430[][30];
extern u16 g8A408E0[];
extern u8 g8A40960[];
extern u16 g8A4145C[][30];
extern u16 g8A4190C[][30];
extern u16 g8A41DBC[][30];
extern u16 g8A4226C[][30];
extern u16 g8A4271C[][30];
extern u16 g8A42BCC[];
extern u8 g8A42BEC[];
extern u16 g8A44BEC[];
extern u16 g80DD688[];
void sub_803DD68 (void);

__attribute__((section(".text6_803DB1C")))
void sub_803DB1C(void) {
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
  gBLDALPHA = g80DD688[0];
  gBLDY = 0;
  LZ77UnCompWram(g8A3C304, gBgVram.cbb0);
  for (i = 0; i < 20; i++)
    CpuCopy16(g8A40430[i], gBgVram.cbb0 + 0xF800 + i * 64, 60);
  CpuSet(g8A408E0, gPaletteBuffer, 0x40);
  LZ77UnCompWram(g8A40960, gBgVram.cbb0 + 0x8000);
  for (i = 0; i < 20; i++) {
    CpuCopy16(g8A4145C[i], gBgVram.cbb0 + 0xF000 + i * 64, 60);
    CpuCopy16(g8A4190C[i], gBgVram.cbb0 + 0xE800 + i * 64, 60);
    CpuCopy16(g8A41DBC[i], gBgVram.cbb0 + 0xE000 + i * 64, 60);
    CpuCopy16(g8A4226C[i], gBgVram.cbb0 + 0xD800 + i * 64, 60);
    CpuCopy16(g8A4271C[i], gBgVram.cbb0 + 0xD000 + i * 64, 60);
  }
  CpuSet(g8A42BCC, gPaletteBuffer + 0x50, 0x10);
  CopySpriteTilesToObjCharBuffer(0, g8A42BEC, 0x100);
  CpuSet(g8A44BEC, gPaletteBuffer + 0x100, 0x50);
  sub_803DD68();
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

struct Unk8FA3558OamData {
  u16 unk0;
  u16 unk2;
  u16 unk4;
};

struct Unk8FA3558Frame {
  u8 unk0;
  u8 filler1[3];
  struct Unk8FA3558OamData *unk4;
};

__attribute__((section(".text6_803DFE8")))
void sub_803DFE8 (void) {
  u32 *oam = (u32 *)gOamBuffer;
  struct Unk8FA3558OamData *temp = ((struct Unk8FA3558Frame *)g8FA3558[15])->unk4;
  u32 *ptr;
  *oam = ((temp->unk2 << 16) | temp->unk0) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = temp->unk4 & 0xFFFFF3FF;
  *oam |= 0x800;
  oam++;
  ptr = oam + g2022EC0.unkFBB * 4;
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
void sub_803E254 (void) {
  gBLDALPHA = g80DD698[g2022EC0.unkFBC];
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
}

__attribute__((section(".text6_803E290")))
void sub_803E290 (void) {
  u32 *oam = (u32 *)gOamBuffer + 2;
  oam += g2022EC0.unkFBB * 4;
  *oam |= 0xC00;
  oam += 2;
  *oam |= 0xC00;
}

__attribute__((section(".text6_803E2C0")))
void sub_803E2C0 (void) {
  u32 *oam = (u32 *)gOamBuffer + 2;
  oam += g2022EC0.unkFBB * 4;
  *oam &= 0xFFFFF3FF;
  oam += 2;
  *oam |= 0xC00;
}

__attribute__((section(".text6_803E2F4")))
void sub_803E2F4 (u8 arg0) {
  u32 *oam = (u32 *)gOamBuffer;
  struct Unk8FA3558OamData *temp = ((struct Unk8FA3558Frame *)g8FA3558[arg0])->unk4;
  *oam = ((temp->unk2 << 16) | temp->unk0) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = temp->unk4 & 0xFFFFF3FF;
  *oam |= 0x800;
}

__attribute__((section(".text6_803E35C")))
void sub_803E35C (void) {
  u16 *oam = gOamBuffer;
  u32 *ptr;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam++ = 0x100;
  ptr = (u32 *)((u8 *)oam + (g2022EC0.unkFBB << 4));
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

void sub_803D04C (void);
void sub_803D9A0 (void);

extern u16 g80DD874[];
extern u16 g80DD880[];

__attribute__((section(".text6_803D04C")))
void sub_803D04C (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 48);
  oam->y = g80DD874[g2022EC0.unkFB0];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = g80DD880[g2022EC0.unkFB0];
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
void sub_803D43C (void) {
  sub_803C1E4();
  sub_803D97C();
  sub_803D04C();
  sub_803D9A0();
  sub_803DA98();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT |= DISPCNT_BG0_ON;
}

__attribute__((section(".text6_803D490")))
void sub_803D490 (void) {
  sub_803D04C();
  sub_803D9A0();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}
u16 sub_803EBD4 (void);
extern u8 (*g8E0CEC8[])(void);

__attribute__((section(".text6_803E96C")))
void sub_803E96C (void) {
  unsigned stopProcessing;
  sub_8038330();
  PlayMusic(SFX_SELECT);
  sub_803D43C();
  stopProcessing = 0;
  while (stopProcessing != 1) {
    switch (sub_803EBD4()) {
      case NEW_DPAD_UP:
        sub_8038760();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D490();
        break;
      case NEW_DPAD_DOWN:
        sub_803877C();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D490();
        break;
      case NEW_DPAD_LEFT:
        sub_8038798();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D490();
        break;
      case NEW_DPAD_RIGHT:
        sub_80387B4();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D490();
        break;
      case NEW_A_BUTTON:
        if (g8E0CEC8[g2022EC0.unkFB0]() == 1)
          stopProcessing = 1;
        break;
      case NEW_B_BUTTON:
        stopProcessing = 1;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case NEW_L_BUTTON:
        sub_8038840();
        PlayMusic(SFX_MOVE_CURSOR);
        sub_803D208();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
}

__attribute__((section(".text6_803BFD8")))
void sub_803BFD8 (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}

__attribute__((section(".text6_803BFF8")))
void sub_803BFF8 (void) {
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x18;
  REG_WIN1H = 0x04D4;
  REG_WIN1V = 0x486F;
  REG_WININ = 0x1E0E;
  REG_WINOUT = 0x183F;
}

extern u16 g80DD75C[];
extern u16 g80DD768[];

__attribute__((section(".text6_80399C4")))
void sub_80399C4 (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 12;
  oam->y = g80DD75C[g2022EC0.unkFA8];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = g80DD768[g2022EC0.unkFA8];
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
void sub_803A448 (void) {
  u16 *oam = &gOamBuffer[5 * 4];
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803A424")))
void sub_803A424 (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 40);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}


__attribute__((section(".text6_803A46C")))
void sub_803A46C (void) {
  u16 *oam = &gOamBuffer[11 * 4];
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}


__attribute__((section(".text6_803A4B4")))
void sub_803A4B4 (void) {
  u16 *oam = gOamBuffer + 0x30;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803A490")))
void sub_803A490 (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803A4D8")))
void sub_803A4D8 (void) {
  u16 *oamBuff = gOamBuffer + 52;
  *oamBuff++ = 0x200;
  *oamBuff++ = 0;
  *oamBuff++ = 0;
  *oamBuff++ = 0x100;
}

__attribute__((section(".text6_803A4FC")))
void sub_803A4FC (void) {
  struct OamData *src = (struct OamData *)gOamBuffer + 12;
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803BE54")))
void sub_803BE54 (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 10;
  struct OamData *dst = oam + 1;
  dst[0] = oam[0];
  dst->objMode = ST_OAM_OBJ_WINDOW;
}

__attribute__((section(".text6_803BE9C")))
void sub_803BE9C (void) {
  u16 *oam = &gOamBuffer[11 * 4];
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803D9A0")))
void sub_803D9A0 (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803D934")))
void sub_803D934 (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 40);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803D958")))
void sub_803D958 (void) {
  u16 *oam = &gOamBuffer[5 * 4];
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803D9C4")))
void sub_803D9C4 (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803BEC0")))
void sub_803BEC0 (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803BF2C")))
void sub_803BF2C (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803DA0C")))
void sub_803DA0C (void) {
  struct OamData *src = (struct OamData *)(gOamBuffer + 48);
  struct OamData *dst = src + 1;
  *dst = *src;
  dst->objMode = 2;
}

__attribute__((section(".text6_803D9E8")))
void sub_803D9E8 (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

extern u16 g80DD956[];
extern u16 g80DD960[];
extern u16 g80DD96A[];

__attribute__((section(".text6_803B31C")))
void sub_803B31C (void) {
  u32 i;
  void *src = (void *)0x08A3C204;
  void *dst = (void *)0x02011500;
  void *pal;
  void *src2;
  struct OamData *oam;
  CpuSet(src, dst, 0x10);
  CpuSet((u8 *)src + 0x20, (u8 *)dst + 0x400, 0x10);
  CpuSet((void *)0x08A3C244, pal = (void *)0x02000340, 0x10);
  src2 = (void *)0x08A3C264;
  CpuSet(src2, (u8 *)dst + 0x20, 0x20);
  CpuSet((u8 *)src2 + 0x40, (u8 *)dst + 0x420, 0x20);
  CpuSet((void *)0x08A3C2E4, (u8 *)pal + 0x20, 0x10);
  CopyMiniCardPalette((u16 *)((u8 *)pal - 0x140));
  for (i = 0; i <= 4; i++) {
    oam = (struct OamData *)gOamBuffer + i;
    oam->y = g80DD956[i];
    oam->affineMode = 0;
    oam->objMode = 0;
    oam->mosaic = 0;
    oam->bpp = 1;
    oam->shape = 0;
    oam->x = g80DD960[i];
    oam->pad = 0;
    oam->hflip = 0;
    oam->vflip = 0;
    oam->size = 2;
    oam->tileNum = g80DD96A[i];
    oam->priority = 3;
    oam->paletteNum = 0;
    oam->affineParam = 0;
  }
}

__attribute__((section(".text6_803B468")))
void sub_803B468 (void) {
  struct OamData *oam;
  u16 val = g2022EC0.unkFB6 ? (u16)(g2022EC0.unkFB6 * 0x76 / (g2022EC0.unkFB4 - 1) + 0x18) : 0x18;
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
void sub_803B510 (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 5;
  oam->y = g80DD956[2];
  oam->affineMode = 0;
  oam->objMode = 2;
  oam->mosaic = 0;
  oam->bpp = 1;
  oam->shape = 0;
  oam->x = g80DD960[2];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 2;
  oam->tileNum = g80DD96A[2];
  oam->priority = 0;
  oam->paletteNum = 0;
  oam->affineParam = 0;
}

extern u16 g80DD9B0[];
extern u16 g80DD9C6[];

__attribute__((section(".text6_803B66C")))
void sub_803B66C (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 12;
  oam->y = g80DD9B0[g2022EC0.unkFB8];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = g80DD9C6[g2022EC0.unkFB8];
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
void sub_803CEF8 (void) {
  struct OamData *oam;
  u16 temp;
  if (g2022EC0.unkFAE != 0)
    temp = (u16)(g2022EC0.unkFAE * 118 / (g2022EC0.unkFAC - 1) + 0x18);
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

extern u16 g80DD8B8[];
extern u16 g80DD8CE[];

__attribute__((section(".text6_803D0F8")))
void sub_803D0F8 (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 48);
  oam->y = g80DD8B8[g2022EC0.unkFB0];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = g80DD8CE[g2022EC0.unkFB0];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 1;
  oam->tileNum = 0x89;
  oam->priority = 0;
  oam->paletteNum = 11;
  oam->affineParam = 0;
}

extern u16 g80DD83E[];
extern u16 g80DD848[];
extern u16 g80DD852[];

__attribute__((section(".text6_803CFA0")))
void sub_803CFA0 (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 20);
  oam->y = g80DD83E[2];
  oam->affineMode = 0;
  oam->objMode = 2;
  oam->mosaic = 0;
  oam->bpp = 1;
  oam->shape = 0;
  oam->x = g80DD848[2];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 2;
  oam->tileNum = g80DD852[2];
  oam->priority = 0;
  oam->paletteNum = 0;
  oam->affineParam = 0;
}

__attribute__((section(".text6_8039870")))
void sub_8039870 (void) {
  struct OamData *oam;
  u16 temp;
  if (g2022EC0.unkFA6 != 0)
    temp = (u16)(g2022EC0.unkFA6 * 118 / (g2022EC0.unkFA4 - 1) + 0x18);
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

extern u16 g80DD726[];
extern u16 g80DD730[];

__attribute__((section(".text6_after_8039870")))
void sub_8039918 (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 20);
  oam->y = g80DD726[2];
  oam->affineMode = 0;
  oam->objMode = 2;
  oam->mosaic = 0;
  oam->bpp = 1;
  oam->shape = 0;
  oam->x = g80DD730[2];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 2;
  oam->tileNum = g80DD73A[2];
  oam->priority = 0;
  oam->paletteNum = 0;
  oam->affineParam = 0;
}

extern u16 g80DD688[];
extern u8 g80DD6A8[];

struct Unk8FA3558Frame80 {
  u8 unk0;
  u8 filler1[3];
  u16 *unk4;
};

__attribute__((section(".text6_803DD68")))
void sub_803DD68 (void) {
  u32 *oam = (u32 *)gOamBuffer + 2;
  u32 i = 0;
  struct Unk2022EC0 *g = &g2022EC0;
  for (; i <= 3; i++) {
    if (g2022EC0.unkFBB == i) {
      u16 *src = ((struct Unk8FA3558Frame80 *)g8FA3558[g80DD6A8[i + 4]])->unk4;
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
      u16 *src = ((struct Unk8FA3558Frame80 *)g8FA3558[g80DD6A8[i]])->unk4;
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
    u32 temp = g->unkFBB;
    u16 *src;
    temp = g80DD6B0[temp];
    src = ((struct Unk8FA3558Frame80 *)g8FA3558[temp])[g->unkFBE].unk4;
    *oam = (src[1] << 16) | src[0];
    oam++;
    *oam = (((struct Unk8FA3558Frame80 *)g8FA3558[temp])[g->unkFBE].unk4[2] & 0xFFFFF3FF) | 0xC00;
  }
}

__attribute__((section(".text6_after_803E094")))
void sub_803E140 (void) {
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
void sub_803E214 (void) {
  gBLDALPHA = g80DD688[g2022EC0.unkFBC];
  sub_803DD68();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
}

__attribute__((section(".text6_8039E44")))
void sub_8039E44 (void) {
  sub_80399C4();
  sub_803A490();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

__attribute__((section(".text6_8039E60")))
void sub_8039E60 (void) {
  sub_8038BF4();
  sub_8038DA0();
  sub_80399C4();
  sub_803A490();
  sub_803A588();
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
  sub_803A5C8();
  REG_DISPCNT = 0xFF00;
}

__attribute__((section(".text6_8039B24")))
void sub_8039B24 (void) {
  sub_8038BF4();
  sub_803A424();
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
  sub_803A5C8();
  REG_DISPCNT = 0xFE00;
}

__attribute__((section(".text6_8039D68")))
void sub_8039D68 (void) {
  SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(2));
  sub_803A264(2);
  sub_803A2D4(2);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock3();
}

__attribute__((section(".text6_8039D9C")))
void sub_8039D9C (void) {
  sub_803A4B4();
  sub_803A4D8();
  sub_803A424();
  gBLDY = 4;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= 0xFEFF;
}

__attribute__((section(".text6_8039DDC")))
void sub_8039DDC (void) {
  sub_8038DA0();
  sub_8039918();
  sub_803A46C();
  sub_80399C4();
  sub_803A490();
  sub_803A588();
  REG_DISPCNT &= 0xFEFF;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock2();
  LoadBlendingRegs();
  REG_BG0CNT = 0x1708;
  REG_DISPCNT |= DISPCNT_BG0_ON | DISPCNT_WIN1_ON;
}

extern const u8 g80DE724[];
extern const u8 g80DE990[];

__attribute__((section(".text6_803D5B8")))
void sub_803D5B8 (void) {
  u32 i;
  u8 *ptr;
  CpuFill16(0, gBgVram.cbb0 + 0x8000, 32);
  ptr = gBgVram.cbb0 + 0x8000;
  CopyStringTilesToVRAMBuffer(ptr + 0x20, g80DE724, 0x901);
  CopyStringTilesToVRAMBuffer(ptr + 0x1920, g80DE990, 0x901);
  for (i = 0; i < 20; i++)
    CpuCopy16(g8A323D4[i], gBgVram.cbb0 + 0xB800 + i * 64, 60);
}

__attribute__((section(".text6_8038F1C")))
void sub_8038F1C (void) {
  u8 i;
  u8 j;
  u16 tile;
  u16 *dest;
  u32 idx;
  CpuFill16(0, gBgVram.cbb0 + 0xC000, 32);
  CopyStarTile(gBgVram.cbb0 + 0xC020);
  CopySwordTile(gBgVram.cbb0 + 0xC040);
  CopyShieldTile(gBgVram.cbb0 + 0xC060);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC0E0, g80DDF34, 0x1801);
  for (i = 0; i < 12; i++)
    CpuCopy16(gAttributeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xC220 + i * 128, 128);
  for (i = 0; i < 21; i++)
    CpuCopy16(gTypeIconTiles[i][gLanguage], gBgVram.cbb0 + 0xC820 + i * 128, 128);
  for (i = 0; i < 3; i++)
    CpuCopy16(gTypeIconTiles[i + 21][gLanguage], gBgVram.cbb0 + 0xD2A0 + i * 256, 256);
  CopyCardIconPalette((u8 *)gPaletteBuffer + 0xA0);
  CpuFill16(0x5000, gBgVram.cbb0 + 0xF800, 0x800);
  for (i = 0; i < 5; i++) {
    tile = g80DD6C8[i];
    dest = &((u16 *)&gBgVram)[g80DD6BE[i] + (idx = (g80DD6C3[i] << 5) + 0x7C00)];
    for (j = 0; j < 7; j++) {
      dest[0] = (tile & 0x3FF) | 0x5000;
      dest[1] = ((tile + 1) & 0x3FF) | 0x5000;
      dest[32] = ((tile + 2) & 0x3FF) | 0x5000;
      dest[33] = ((tile + 3) & 0x3FF) | 0x5000;
      tile += 4;
      dest += 2;
    }
  }
  sub_803A0AC();
}

__attribute__((section(".text6_803D6F8")))
void sub_803D6F8 (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + (g80DD7E0[1] << 5);
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  SetCardInfo((u16)sub_80383E4(4));
  sub_803C540(4);
}

extern u8 g80DD8E4[];
extern u8 g80DD8E9[];

__attribute__((section(".text6_803AA14")))
void sub_803AA14 (u8 arg0) {
  u16 *p;
  const u8 *qx;
  u32 off;
  /* Forming qx before off is load-bearing: it materialises the x-table address first, as in retail. */
  qx = g80DD8E4 + arg0;
  off = (g80DD8E9[arg0] << 5) + 0x7C00;
  p = (u16 *)(gBgVram.cbb0 + ((off + *qx) << 1));
  if (g2022EC0.unk642[gCardInfo.id]) {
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
void sub_803AAB0 (u8 arg0) {
  u8 buffer[44];
  u8 i = 0;
  u8 j = 0;
  const u8 *name = GetCurrentLanguageString(gCardInfo.name);

  if (g2022EC0.unk642[gCardInfo.id] && *name && *name != '$') {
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
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC000 + (g80DD8F8[arg0] << 5), buffer, 0x901);
}

__attribute__((section(".text6_803E094")))
void sub_803E094 (void) {
  u32 *oam = (u32 *)gOamBuffer;
  u16 *src = *(u16 **)((u8 *)g8FA3558[14] + 4);
  u32 *p;
  *oam = ((src[1] << 16) | src[0]) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = src[2] & 0xFFFFF3FF;
  *oam |= 0x800;
  oam++;
  p = (u32 *)((u8 *)oam + (g2022EC0.unkFBB << 4));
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

struct Unk8FA3558Entry {
  u8 unk0;
  u8 unk1;
  u8 filler2[2];
  u16 *unk4;
};

__attribute__((section(".text6_803DE90")))
void sub_803DE90 (void) {
  struct Unk8FA3558Entry *entry;
  u16 *src;
  u32 *oam = (u32 *)gOamBuffer;
  u32 *temp;
  entry = (struct Unk8FA3558Entry *)g8FA3558[12];
  src = entry->unk4;
  *oam = ((src[1] << 16) | src[0]) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = src[2] & 0xFFFFF3FF;
  *oam |= 0x800;
  oam++;
  temp = oam + g2022EC0.unkFBB * 4;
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
void sub_803DF3C (void) {
  u32 *oam = (u32 *)gOamBuffer;
  struct Unk8FA3558OamData *src = (struct Unk8FA3558OamData *)((struct Unk8FA3558Entry *)g8FA3558[13])->unk4;
  u32 *ptr;
  *oam = ((src->unk2 << 16) | src->unk0) & 0xFFFFF3FF;
  *oam |= 0x400;
  oam++;
  *oam = src->unk4 & 0xFFFFF3FF;
  *oam |= 0x800;
  oam++;
  ptr = (u32 *)((u8 *)oam + (g2022EC0.unkFBB << 4));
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

extern u16 g80DD83E[];
extern u16 g80DD848[];
extern u16 g80DD852[];

__attribute__((section(".text6_803D7F8")))
void sub_803D7F8 (u8 arg0) {
  u8 *dest = gBgVram.cbb0 + 0x10000 + g80DD852[arg0] * 32;
  u8 flag = g2022EC0.unk321[gCardInfo.id];
  if (flag) {
    sub_80573D0(dest, gCardInfo.id);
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
void sub_803CDAC (void) {
  u8 *src;
  u8 *dst;
  u8 *src3;
  u8 *dst2;
  u8 *src2;
  u32 i;
  struct OamData *oam;
  src = (void *)0x08A38C8C;
  dst = (void *)0x02011500;
  CpuSet(src, dst, 0x10);
  CpuSet(src + 0x20, dst + 0x400, 0x10);
  src3 = (void *)0x08A38CCC;
  dst2 = (void *)0x02000340;
  CpuSet(src3, dst2, 0x10);
  src2 = (void *)0x08A38CEC;
  CpuSet(src2, dst + 0x20, 0x20);
  CpuSet(src2 + 0x40, dst + 0x420, 0x20);
  CpuSet((void *)0x08A38D6C, dst2 + 0x20, 0x10);
  CopyMiniCardPalette((void *)(dst2 - 0x140));
  i = 0;
  do {
    oam = &((struct OamData *)gOamBuffer)[i];
    oam->y = g80DD83E[i];
    oam->affineMode = 0;
    oam->objMode = 0;
    oam->mosaic = 0;
    oam->bpp = 1;
    oam->shape = 0;
    oam->x = g80DD848[i];
    oam->pad = 0;
    oam->hflip = 0;
    oam->vflip = 0;
    oam->size = 2;
    oam->tileNum = g80DD852[i];
    oam->priority = 3;
    oam->paletteNum = 0;
    oam->affineParam = 0;
  } while (++i <= 4);
}

extern u8 g80DD920[];
extern u8 g80DD925[];
extern const u8 g80DE4DC[];

__attribute__((section(".text6_803ACC4")))
void sub_803ACC4 (u8 arg0) {
  u16 *ptr;
  CopySwordTile(gBgVram.cbb0 + 0xC040);
  CopyShieldTile(gBgVram.cbb0 + 0xC060);
  if (g2022EC0.unk642[gCardInfo.id]) {
    u32 offset;
    u8 col;
    u8 row;
    ConvertU16ToDigitBuffer(gCardInfo.atk, 0);
    col = g80DD920[arg0];
    row = g80DD925[arg0];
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
    col = g80DD920[arg0];
    row = g80DD925[arg0];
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
void sub_803AE50 (u8 arg0) {
  u16 *dest;
  const u8 *qx;
  u32 off;
  struct CardInfo *card;
  u8 palIndex;
  u16 tile;
  u16 attrTile;
  qx = g80DD920 + arg0;
  off = (g80DD925[arg0] << 5) + 0x7C00;
  dest = (u16 *)(gBgVram.cbb0 + ((off + *qx) << 1));
  if (g2022EC0.unk642[gCardInfo.id] != 0) {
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
void sub_803B0E4 (u8 arg0) {
  struct CardInfo *card;
  u8 *buf;
  u8 *base;
  u8 x;
  u8 y;
  u32 offset;
  u16 *ptr;
  u32 t;
  buf = gBgVram.cbb0 + 0xC040;
  CopyStringTilesToVRAMBuffer(buf, g80DE4DC, 0x801);
  x = g80DD920[arg0];
  y = g80DD925[arg0];
  t = y << 5;
  t += 0x7C00;
  offset = x + t;
  offset <<= 1;
  base = buf - 0xC040;
  ptr = (u16 *)(base + offset);
  if (g2022EC0.unk642[gCardInfo.id]) {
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
void sub_803B21C (u8 arg0) {
  u16 tile = g80DD8F8[arg0] + 0x1C;
  u32 offset;
  u16 *ptr;
  u8 i;
  const u8 *col = &g80DD920[arg0];
  offset = (g80DD925[arg0] << 5) + 0x7C00;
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

extern u16 g80DD942[];

__attribute__((section(".text6_803B2A8")))
void sub_803B2A8 (void) {
  u16 *dest = (u16 *)(gBgVram.cbb1 + 0x3038);
  *dest = (g80DD942[g2022EC0.unkFBA] & 0x3FF) | 0x5000;
  dest++;
  *dest = ((g80DD942[g2022EC0.unkFBA] + 1) & 0x3FF) | 0x5000;
  dest += 31;
  *dest = ((g80DD942[g2022EC0.unkFBA] + 2) & 0x3FF) | 0x5000;
  dest[1] = ((g80DD942[g2022EC0.unkFBA] + 3) & 0x3FF) | 0x5000;
}

__attribute__((section(".text6_803EBD4")))
u16 sub_803EBD4 (void) {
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
void sub_803BF08 (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803BEE4")))
void sub_803BEE4 (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text6_803912C")))
void sub_803912C (u8 arg0) {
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
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC000 + (g80DD6C8[arg0] << 5), buffer, 0x901);
}

__attribute__((section(".text6_80391F8")))
void sub_80391F8 (u8 arg0) {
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
  x = g80DD6F0[arg0];
  y = g80DD6F5[arg0];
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

extern u8 g80DD6D2[];
extern u8 g80DD6D7[];

__attribute__((section(".text6_803A1EC")))
void sub_803A1EC (u8 arg0) {
  u32 offset;
  u16 *ptr;
  u8 i;
  const u8 *col = &g80DD6D2[arg0];
  offset = (g80DD6D7[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  i = 0;
  for (; i <= 11 && i < gCardInfo.level; i++)
    *ptr-- = 0x5001;
  for (; i < 12; i++)
    *ptr-- = 0x5000;
}

extern const u8 g80DE50C[];

__attribute__((section(".text6_803BDA8")))
void sub_803BDA8 (void) {
  CpuFill16(0, gBgVram.cbb1, 0x20);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb1 + 0x20, g80DE50C, 0x901);
  CpuFill16(0x5000, gBgVram.cbb1 + 0x3000, 0x800);
  sub_803B2A8();
}

__attribute__((section(".text6_803A60C")))
void sub_803A60C (void) {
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
  sub_803A878();
  sub_803BDA8();
  sub_803BE04();
  sub_803B31C();
  sub_803B510();
  sub_803B468();
  sub_803BF98();
}

extern u8 g80DD6F0[];
extern u8 g80DD6F5[];
extern unsigned short *gTypeIconPalettes[];
extern unsigned short *gAttributeIconPalettes[];

__attribute__((section(".text6_8039308")))
void sub_8039308 (u8 arg0) {
  u16 *dest;
  const u8 *qx;
  u32 off;
  struct CardInfo *card;
  u8 palIndex;
  u16 tile;
  u16 attrTile;
  qx = g80DD6F0 + arg0;
  off = (g80DD6F5[arg0] << 5) + 0x7C00;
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
void sub_8039624 (u8 arg0) {
  u32 offset;
  u16 *ptr;
  u8 i;
  u16 tile;
  const u8 *col;
  tile = g80DD6C8[arg0] + 0x1C;
  col = &g80DD6F0[arg0];
  offset = (g80DD6F5[arg0] << 5) + 0x7C00;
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

extern u8 g80DD7CC[];
extern u8 g80DD7D1[];
__attribute__((section(".text6_803C4A4")))
void sub_803C4A4 (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &g80DD7CC[arg0];
  offset = (g80DD7D1[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (g2022EC0.unk321[gCardInfo.id]) {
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
void sub_803C540 (u8 arg0) {
  u8 buffer[44];
  u8 i = 0;
  u8 j = 0;
  const u8 *name = GetCurrentLanguageString(gCardInfo.name);

  if (g2022EC0.unk321[gCardInfo.id] && *name && *name != '$') {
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
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC000 + (g80DD7E0[arg0] << 5), buffer, 0x901);
}

extern u8 g80DD7FE[];
extern u8 g80DD803[];
__attribute__((section(".text6_803C6BC")))
void sub_803C6BC (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &g80DD7FE[arg0];
  offset = (g80DD803[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (g2022EC0.unk321[gCardInfo.id]) {
    ConvertU16ToDigitBuffer(g2022EC0.unk321[((u32 (*)(u8))sub_80383E4)(arg0)], 0);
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
u32 sub_803ECA0 (void) {
  u32 ret = 0;
  u16 temp = sub_80383E4(2);
  if (!sub_80384BC(temp, 1)) {
    sub_8038574(temp, 1);
    AddTradeTrunkQty(temp, 1);
    if (!g2022EC0.unk321[temp]) {
      sub_8038344();
      sub_8038618(1);
      SkipTradeOfferCursorToNonZeroQtyCard();
      ret = 1;
    }
  }
  PlayMusic(SFX_SELECT);
  sub_803D40C();
  return ret;
}

void sub_803C03C (void);

__attribute__((section(".text6_803D4AC")))
void sub_803D4AC (void) {
  sub_803C03C();
  sub_803C1E4();
  sub_803D04C();
  sub_803D9A0();
  sub_803DA98();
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
  sub_803DAD8();
  REG_DISPCNT = 0xFF00;
}

__attribute__((section(".text6_803EC58")))
u8 sub_803EC58 (void) {
  PlayMusic(SFX_SELECT);
  SetCardInfo(((u32 (*)(u8))sub_80383E4)(2));
  ShowCardDetailView();
  sub_803D4AC();
  return 0;
}

extern unsigned short *gTypeIconPalettes[];
extern unsigned short *gAttributeIconPalettes[];

__attribute__((section(".text6_803C754")))
void sub_803C754 (u8 arg0) {
  u16 *ptr;
  CopySwordTile(gBgVram.cbb0 + 0xC040);
  CopyShieldTile(gBgVram.cbb0 + 0xC060);
  if (g2022EC0.unk321[gCardInfo.id]) {
    u32 offset;
    u8 col;
    u8 row;
    ConvertU16ToDigitBuffer(gCardInfo.atk, 0);
    col = g80DD808[arg0];
    row = g80DD80D[arg0];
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
    col = g80DD808[arg0];
    row = g80DD80D[arg0];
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
void sub_803C8E0 (u8 arg0) {
  u16 *dest;
  const u8 *qx;
  u32 off;
  struct CardInfo *card;
  u8 palIndex;
  u16 tile;
  u16 attrTile;
  qx = g80DD808 + arg0;
  off = (g80DD80D[arg0] << 5) + 0x7C00;
  dest = (u16 *)(gBgVram.cbb0 + ((off + *qx) << 1));
  if (g2022EC0.unk321[gCardInfo.id] != 0) {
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
void sub_8039F64 (void) {
  sub_803A04C();
  sub_803A46C();
  sub_803A448();
  sub_803A4B4();
  sub_803A4D8();
  sub_803A5A8();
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

extern u16 g80DD712[];

__attribute__((section(".text6_80396B0")))
void sub_80396B0 (void) {
  u16 *ptr = (u16 *)(gBgVram.cbb1 + 0x3038);
  *ptr = (g80DD712[g2022EC0.unkFAA] & 0x3FF) | 0x5000;
  ptr++;
  *ptr = ((g80DD712[g2022EC0.unkFAA] + 1) & 0x3FF) | 0x5000;
  ptr += 31;
  *ptr = ((g80DD712[g2022EC0.unkFAA] + 2) & 0x3FF) | 0x5000;
  ptr[1] = ((g80DD712[g2022EC0.unkFAA] + 3) & 0x3FF) | 0x5000;
}

__attribute__((section(".text6_803A17C")))
void sub_803A17C (void) {
  u8 *ptr = gBgVram.cbb0 + 0xC000 + (g80DD6C8[1] << 5);
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  ptr += 0x500;
  CpuSet(ptr, ptr - 0x500, 0x280);
  SetCardInfo((u16)GetTradeTrunkCardIdAtCursorOffset(4));
  sub_803912C(4);
}

__attribute__((section(".text6_803E3FC")))
void sub_803E3FC (void) {
  u16 *oam = gOamBuffer;
  u32 *ptr;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam++ = 0x100;
  ptr = (u32 *)oam + g2022EC0.unkFBB * 4;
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

extern u16 g80DD726[];
extern u16 g80DD730[];

__attribute__((section(".text6_8039724")))
void sub_8039724 (void) {
  u32 i;
  void *src = (void *)0x08A3571C;
  void *dst = (void *)0x02011500;
  void *pal;
  void *src2;
  struct OamData *oam;
  CpuSet(src, dst, 0x10);
  CpuSet((u8 *)src + 0x20, (u8 *)dst + 0x400, 0x10);
  CpuSet((void *)0x08A3575C, pal = (void *)0x02000340, 0x10);
  src2 = (void *)0x08A3577C;
  CpuSet(src2, (u8 *)dst + 0x20, 0x20);
  CpuSet((u8 *)src2 + 0x40, (u8 *)dst + 0x420, 0x20);
  CpuSet((void *)0x08A357FC, (u8 *)pal + 0x20, 0x10);
  CopyMiniCardPalette((u16 *)((u8 *)pal - 0x140));
  for (i = 0; i <= 4; i++) {
    oam = (struct OamData *)gOamBuffer + i;
    oam->y = g80DD726[i];
    oam->affineMode = 0;
    oam->objMode = 0;
    oam->mosaic = 0;
    oam->bpp = 1;
    oam->shape = 0;
    oam->x = g80DD730[i];
    oam->pad = 0;
    oam->hflip = 0;
    oam->vflip = 0;
    oam->size = 2;
    oam->tileNum = g80DD73A[i];
    oam->priority = 3;
    oam->paletteNum = 0;
    oam->affineParam = 0;
  }
}

extern u16 g80DD7A0[];
extern u16 g80DD7B6[];

__attribute__((section(".text6_8039A74")))
void sub_8039A74 (void) {
  struct OamData *oam = (struct OamData *)(gOamBuffer + 0x30);
  oam->y = g80DD7A0[g2022EC0.unkFA8];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = g80DD7B6[g2022EC0.unkFA8];
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 1;
  oam->tileNum = 0x89;
  oam->priority = 0;
  oam->paletteNum = 0xB;
  oam->affineParam = 0;
}

extern u16 g80DD97C[];
extern u16 g80DD980[];

__attribute__((section(".text6_803B5BC")))
void sub_803B5BC (void) {
  struct OamData *oam = (struct OamData *)gOamBuffer + 12;
  oam->y = g80DD97C[g2022EC0.unkFB8];
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = g80DD980[g2022EC0.unkFB8];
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
void sub_8039534 (u8 arg0) {
  u32 offset;
  u32 offset2;
  u16 *ptr;
  u8 col;
  u8 row;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0xC040, (const u8 *)0x080DDF4C, 0x801);
  col = g80DD6F0[arg0];
  row = g80DD6F5[arg0];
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
void sub_803A520 (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text_803A544")))
void sub_803A544 (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}

__attribute__((section(".text_803BF50")))
void sub_803BF50 (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803BF74")))
void sub_803BF74 (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803D3A0")))
static void sub_803D3A0 (void) {
  SetCardInfo(sub_80383E4(2));
  sub_803C6BC(2);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock3();
}
asm(".align 2, 0");

__attribute__((section(".text_803DA30")))
void sub_803DA30 (void) {
  u16 *oam = gOamBuffer + 48;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803DA54")))
void sub_803DA54 (void) {
  u16 *oam = gOamBuffer + 52;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803DAB8")))
void sub_803DAB8 (void) {
  gBLDCNT = 0xFA;
  gBLDALPHA = 0x10;
  gBLDY = 8;
}
asm(".align 2, 0");

__attribute__((section(".text_803E338")))
void sub_803E338 (void) {
  u16 *oam = gOamBuffer;
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  *oam = 0x100;
}
asm(".align 2, 0");

__attribute__((section(".text_803EC78")))
static int sub_803EC78 (void) {
  PlayMusic(57);
  WaitForVBlank();
  return 0;
}
asm(".align 2, 0");

__attribute__((section(".text_803EC8C")))
static int sub_803EC8C (void) {
  PlayMusic(57);
  WaitForVBlank();
  return 0;
}
asm(".align 2, 0");

// similar already-matched function (99%): sub_803AC2C in src/trade_menu.c
extern u8 g80DD90C[];
extern u8 g80DD911[];
__attribute__((section(".text_803AB94")))
void sub_803AB94 (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &g80DD90C[arg0];
  offset = (g80DD911[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (g2022EC0.unk642[gCardInfo.id] != 0) {
    ConvertU16ToDigitBuffer(g2022EC0.unk0[((u32 (*)(u8))GetTradeReceivedCardIdAtCursorOffset)(arg0)], 1);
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

extern void (*g8E0CEA0[])(u8);
__attribute__((section(".text_803B820")))
void sub_803B820 (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CEA0;
  u8* ptr = &g2023E79;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(i));
    funcTable[*ptr](i);
    sub_803AA14(i);
    sub_803BC88(i);
    sub_803AC2C(i);
    funcTable[*ptr](i);
    sub_803BD18(i);
  }
  sub_803BBA8();
  sub_803B468();
  sub_803BE54();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
asm(".align 2, 0");

extern void (*g8E0CEA0[])(u8);
__attribute__((section(".text_803B8A8")))
void sub_803B8A8 (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CEA0;
  u8* ptr = &g2023E79;
  for (; i < 5; i++) {
    SetCardInfo((u16)GetTradeReceivedCardIdAtCursorOffset(i));
    sub_803AA14(i);
    sub_803BC88(i);
    sub_803AC2C(i);
    funcTable[*ptr](i);
    sub_803BD18(i);
  }
  sub_803BC18();
  sub_803B468();
  sub_803BE54();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
asm(".align 2, 0");

// twin of sub_803AB94 (same shape, different table addresses)
extern u8 g80DD7F4[];
extern u8 g80DD7F9[];
__attribute__((section(".text_803C624")))
void sub_803C624 (u8 arg0) {
  u32 offset;
  u16 *ptr;
  const u8 *col = &g80DD7F4[arg0];
  offset = (g80DD7F9[arg0] << 5) + 0x7C00;
  offset += *col;
  ptr = (u16 *)(gBgVram.cbb0 + (offset << 1));
  if (g2022EC0.unk321[gCardInfo.id] != 0) {
    ConvertU16ToDigitBuffer(g2022EC0.unk0[((u32 (*)(u8))sub_80383E4)(arg0)], 1);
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

extern void (*g8E0CEB0[])(u8);
__attribute__((section(".text_803D2A8")))
void sub_803D2A8 (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CEB0;
  u8* ptr = &g2023E71;
  for (; i < 5; i++) {
    SetCardInfo((u16)sub_80383E4(i));
    sub_803C4A4(i);
    sub_803D768(i);
    sub_803C6BC(i);
    funcTable[*ptr](i);
    sub_803D7F8(i);
  }
  sub_803D688();
  sub_803CEF8();
  sub_803D934();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
asm(".align 2, 0");

extern void (*g8E0CEB0[])(u8);
__attribute__((section(".text_803D324")))
void sub_803D324 (void) {
  u8 i = 0;
  void (**funcTable)(u8) = g8E0CEB0;
  u8* ptr = &g2023E71;
  for (; i < 5; i++) {
    SetCardInfo((u16)sub_80383E4(i));
    sub_803C4A4(i);
    sub_803D768(i);
    sub_803C6BC(i);
    funcTable[*ptr](i);
    sub_803D7F8(i);
  }
  sub_803D6F8();
  sub_803CEF8();
  sub_803D934();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadPalettes();
  LoadCharblock3();
  LoadCharblock4();
}
asm(".align 2, 0");

int sub_8030DDC (void);
void sub_80327FC (void);
void sub_8032830 (void);

/* Link handshake step (mode 0): send the two bytes of g3000C38.unk28
 * back with mode bits, expecting the 0x190D..0x1913 reply sequence.
 * Retries three times; on final failure sets unk34 = 8.  The mask/z
 * locals and the do-while(0) wrappers are load-bearing for register
 * allocation: mask and z are rematerialised at each use (movs #0xFF /
 * movs #0), which keeps the &= in place and the |= z from folding.
 * saved/lo are u16 (unk28 is a u16) and the 0x2800 or truncates to
 * u16 (unk24 is a u16); load-bearing too -- the HImode conversion
 * makes the mode constant reload from its callee-saved pseudo
 * (mov r1, sl) instead of reusing the materialising register. */
__attribute__((section(".text4_8031880")))
void SendLinkHandshakeMode0 (void) {
  int i; struct Unk3000C38 *g; u8 *status; int ok = 1;
  u16 saved; u16 lo; u32 sendLo; u32 sendHi; u32 hi;
  u32 z;
  u32 mask;
  g3000C38.unk33 = 10;
  saved = g3000C38.unk28;
  i = 3;
  g = &g3000C38;
  lo = saved & 0xFF;
  lo |= 0x2700;
  mask = 0xFF;
  do { do { do { do { do { do { do { do { do { do { do { do { sendLo = lo; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); do { do { do { do { sendLo |= z; } while (0); } while (0); } while (0); } while (0);
  z = 0;
  do {
    g->unk24 = sendLo;
    WaitForVBlank();
    sub_80327FC();
    if (sub_8030DDC() == 0) {
      sub_8032830();
      status = &g->unk34;
      if (*status == 0) {
        if (g->unk1E == 0x190D) {
          hi = saved >> 8;
          sendHi = hi;
          sendHi &= mask;
          sendHi = (u16)(sendHi | 0x2800);
          sendHi |= z;
          g->unk24 = sendHi;
          WaitForVBlank();
          sub_80327FC();
          if (sub_8030DDC() == 0) {
            sub_8032830();
            if (*status == 0) {
              if (g->unk1E == 0x1910) {
                g->unk24 = sendLo;
                WaitForVBlank();
                sub_80327FC();
                if (sub_8030DDC() == 0) {
                  sub_8032830();
                  if (*status == 0) {
                    if (g->unk1E == 0x190E) {
                      g->unk24 = sendHi;
                      WaitForVBlank();
                      sub_80327FC();
                      if (sub_8030DDC() == 0) {
                        sub_8032830();
                        if (*status == 0) {
                          if (g->unk1E == 0x1911) {
                            g->unk24 = lo;
                            WaitForVBlank();
                            sub_80327FC();
                            if (sub_8030DDC() == 0) {
                              sub_8032830();
                              if (*status == 0) {
                                if (g->unk1E == 0x190F) {
                                  do { do { do { do { do { do { do { do { g->unk24 = (hi & mask) | 0x2800; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                                  WaitForVBlank();
                                  sub_80327FC();
                                  if (sub_8030DDC() == 0) {
                                    sub_8032830();
                                    if (*status == 0) {
                                      if (g->unk1E == 0x1912) {
                                        g->unk24 = 0x2913;
                                        WaitForVBlank();
                                        sub_80327FC();
                                        if (sub_8030DDC() == 0) {
                                          sub_8032830();
                                          if (*status == 0) {
                                            if (g->unk1E == 0x1913) return;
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
  if (ok) g3000C38.unk34 = 8;
}

u32 sub_8032660 (void);

/* Link handshake step (mode 0xB): send 0x290D and expect the
 * 0x290D..0x2913 reply sequence, assembling the received bytes into
 * unk2A/unk2C/unk2E along the way.  Retries three times; on final
 * failure sets unk34 = 9.  The m/mask locals, hi2 = 0 and the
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
  struct Unk3000C38 *g;
  u8 *status;
  int recv;
  int hi1;
  int hi2;
  int hi3;
  int hi4;
  u32 m;

  g3000C38.unk33 = 0xB;
  i = 3;
  g = &g3000C38;
  m = 0xFF;
  do {
    g->unk24 = 0x290D;
    WaitForVBlank();
    sub_80327FC();
    if (sub_8030DDC() == 0) {
      sub_8032830();
      status = &g->unk34;
      if (*status == 0) {
        recv = g->unk1E;
        hi1 = recv & 0xFF00;
        if (hi1 == 0xB8 << 5) {
          g->unk2A = recv & m;
          g->unk24 = 0x2910;
          WaitForVBlank();
          sub_80327FC();
          if (sub_8030DDC() == 0) {
            sub_8032830();
            if (*status == 0) {
              recv = g->unk1E;
              hi2 = recv & 0xFF00;
              if (hi2 == 0xC0 << 5) {
                g->unk2A = (recv & 0xFF) << 8 | g->unk2A;
                g->unk24 = 0x290E;
                WaitForVBlank();
                sub_80327FC();
                if (sub_8030DDC() == 0) {
                  sub_8032830();
                  if (*status == 0) {
                    recv = g->unk1E;
                    hi3 = recv & 0xFF00;
                    if (hi3 == hi1) {
                      u16 mask;
                      /* Load-bearing nesting: raises mask's allocation
                         priority above status (r9 vs sl in retail). */
                      do { do { do { do { do { do { mask = 0xFF; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                      g->unk2C = recv & mask;
                      g->unk24 = 0x2911;
                      WaitForVBlank();
                      sub_80327FC();
                      if (sub_8030DDC() == 0) {
                        sub_8032830();
                        if (*status == 0) {
                          recv = g->unk1E;
                          hi4 = recv & 0xFF00;
                          if (hi4 == hi2) {
                            /* In-place form at this packet only: retail
                               keeps the combine result in recv (r1). */
                            recv &= mask;
                            recv <<= 8;
                            recv |= g->unk2C;
                            /* Load-bearing: the wrapped zeroing of hi2
                               (kept live by the identical-arm test at
                               the end) materialises as retail's
                               movs #0 / mov r8 pair before the store. */
                            do { do { hi2 = 0; } while (0); } while (0);
                            g->unk2C = recv;
                            g->unk24 = 0x290F;
                            WaitForVBlank();
                            sub_80327FC();
                            if (sub_8030DDC() == 0) {
                              sub_8032830();
                              if (*status == 0) {
                                recv = g->unk1E;
                                if ((recv & 0xFF00) == hi3) {
                                  g->unk2E = recv & mask;
                                  g->unk24 = 0x2912;
                                  WaitForVBlank();
                                  sub_80327FC();
                                  if (sub_8030DDC() == 0) {
                                    sub_8032830();
                                    if (*status == 0) {
                                      recv = g->unk1E;
                                      if ((recv & 0xFF00) == hi4) {
                                        g->unk2E = (recv & mask) << 8 | g->unk2E;
                                        if (sub_8032660() == 0) {
                                          g->unk24 = 0x2913;
                                          WaitForVBlank();
                                          sub_80327FC();
                                          if (sub_8030DDC() == 0) {
                                            sub_8032830();
                                            if (*status == 0 && g->unk1E == 0x1913)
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
    g3000C38.unk34 = 9;
  /* Identical-arm test: keeps hi2 live for allocation; the arms are
     cross-jumped away after reload (see sub_080303D8 in the lessons). */
  if (hi2 != ok) return; else return;
}
