#include "global.h"
#include "mods.h"
#include "mod_settings.h"

extern const unsigned char gRomPtr_01[];

#define SHOP_BOARD_NUM_ROWS 5 
#define SHOP_BOARD_NUM_COLS 7
#define SHOP_MAX_CARD_QTY 250

#define SHOP_CONFIRM_MENU_OPTION_BUY 0
#define SHOP_CONFIRM_MENU_OPTION_SELL 0
#define SHOP_CONFIRM_MENU_OPTION_DETAILS 1
#define SHOP_CONFIRM_MENU_OPTION_EXIT 2
#define SHOP_SORT_MODE_MENU_OPTION_EXIT 10

struct CardShopState {
  unsigned short* boardCardPtrs[SHOP_BOARD_NUM_ROWS][SHOP_BOARD_NUM_COLS];
  unsigned short boardCards[SHOP_BOARD_NUM_ROWS][SHOP_BOARD_NUM_COLS];
  unsigned short sortedCards[806]; //805 is divisible by 35 (7x5 which are the slot dimensions of the card shop board)
  s16 firstVisibleRow; // this is always at least one row higher than the cursor can reach
  s16 numRows; // 800/7~=114.2, hence 115 total rows to fit all 800 cards (indexed at 0-114)
  s8 cursorColumn;
  s8 cursorRow;
  u8 scrollPhase; // usually set to 4 -- maybe the row offset that the screen moves down at or something?
  u8 currentSortMode; // 0-9?
  u8 selectedMenuOption; // 0 = buy/sell, 1 = details, 2 = exit; also used for selecting sort mode via "Start" press (10 = exit)
} extern sCardShop;

static int ProcessInput (void);
static void ToggleSortModeInBuyShop (void);
static void FadeToBlack (void);
static void GoOneRowUpInBuyShop (void);
static void GoOneRowDownInBuyShop (void);
static void GoOneColLeftInBuyShop (void);
static void GoOneColRightInBuyShop (void);
static void GoTenRowsUpInBuyShop (void);
static void GoTenRowsDownInBuyShop (void);
static unsigned char IsSelectedCardUnbuyable (void);

static void ToggleSortModeInSellShop (void);
static void GoOneRowUpInSellShop (void);
static void GoOneRowDownInSellShop (void);
static void GoOneColLeftInSellShop (void);
static void GoOneColRightInSellShop (void);
static void GoTenRowsUpInSellShop (void);
static void GoTenRowsDownInSellShop (void);
static unsigned char IsSelectedCardUnsellable (void);
static void OpenConfirmSellMenu (void);
static void TryMoveUpInConfirmSellMenu (void);
static void TryMoveDownInConfirmSellMenu (void);
static void SelectOptionInConfirmSellMenu (void);
static void MoveCursorLeftInSellShop (void);
static void MoveCursorRightInSellShop (void);
void RefreshRowInSellShop (int);
static void SetNextSortModeInSellShop (void);
static void InitSellShop (void);
static void MoveCursorUpInSellShop (void);
static void MoveCursorDownInSellShop (void);
void RefreshAllRowsInSellShop (void);
void RemoveCardQtyFromPlayerInShop (u16, u8);
static unsigned PlayerInShopHasSpaceForCardQty (u16, u8);
unsigned PlayerInShopHasAtLeastCardQty (u16, u8);
static void UpdatePlayerShopSellResults (void);
static void OpenSortSelectMenuInSellShop (void);
static void SelectSortModeInSellShop (void);
static void MoveCursorUpInSortSelectSellMenu (void);
static void MoveCursorDownInSortSelectSellMenu (void);
static void MoveCursorLeftInSortSelectSellMenu (void);
static void MoveCursorRightInSortSelectSellMenu (void);
static void CancelSellShopSortModeMenu (void);

static void OpenConfirmBuyMenu (void);
static void TryMoveUpInConfirmBuyMenu (void);
static void TryMoveDownInConfirmBuyMenu (void);
static void SelectOptionInConfirmBuyMenu (void);
static unsigned char ShopHasSpaceForCardQty2 (u16, u8);
static unsigned char ShopHasAtLeastQtyOfCard2 (u16, u8);
static void MoveCursorLeftInBuyShop (void);
static void MoveCursorRightInBuyShop (void);
static void RefreshRowInBuyShop (int);
static void SetNextSortModeInBuyShop (void);
static void InitBuyShop (void);
static void UpdatePlayerShopBuyResults (void);
static void MoveCursorUpInBuyShop (void);
static void MoveCursorDownInBuyShop (void);
static void ScrollShopBoardUpTenRows (void);
static void ScrollShopBoardDownTenRows (void);
int GetShopPhysicalBoardRow (int);
static void AddAmountToFirstVisibleRow (s16);
static s16 SafeRowWrapAround (int);
static void UpdateShopBoardRowPointers (void);
static void RefreshAllRowsInBuyShop (void);
static void DecrementShopBoardScrollPhase (void);
static void IncrementShopBoardScrollPhase (void);
static void ResetShopBoardScrollPhase (void);
static void SetCursorToNextUpOptionInShopConfirmBuySellMenu (void);
static void SetCursorToNextDownOptionInShopConfirmBuySellMenu (void);
static void ResetSelectedShopMenuOption (void);
static void SetCursorToNextUpOptionInShopSortModeMenu (void);
static void SetCursorToNextDownOptionInShopSortModeMenu (void);
static void SetCursorToNextLeftOptionInShopSortModeMenu (void);
static void SetCursorToNextRightOptionInShopSortModeMenu (void);
void AddCardQtyToShop (u16, u8);
static void RemoveCardQtyFromShop (u16, u8);
unsigned char ShopHasSpaceForCardQty (u16, u8);
static unsigned ShopHasAtLeastQtyOfCard (u16, u8);
static void CopyShopBg0Tilemaps (void);
void ShowOneOfAKindCardCannotBeSoldMessage (void);
static void LoadShopInfoPanelGfx (void);
void DrawShopMoney (void);
static void LoadShopSpriteGfx (void);
static void UpdateShopBoardCursorSpritePos (void);
static void SetBgDimEffectLow (void);
static void SetBgDimEffectMed (void);
static void CopyConfirmBuyMenuString (void);
static void CopyConfirmSellMenuString (void);
static void HideConfirmBuySellMenuCursorSprite (void);
void RestoreConfirmSellMenu (void);
static void DrawShopSortModeIndicator (u8);
static void DrawSelectedCardInfoInBuyShop (u16);
void DrawSelectedCardInfoInSellShop (u16);
static void CopySelectedCardAttributeAndTypeIcons (void);
static void LoadShopBoardGfx (void);
static void DrawAllShopBoardRows (void);
void DrawShopBoardRow (int);
#if MOD_SHOP_PACKS
extern u8 gShopPackView;
static void DrawPackRow (int);
#endif
static void CopyAttributeIconTile (u8*, u16);
static void CopyNumTributesTile (u8*, u16);
static void CopyShopCardAtkTiles (u8*, u16);
static void CopyShopCardDefTiles (u8*, u16);
static void UpdateShopBg2ScrollOffset (void);
static void LoadShopBg3TilemapAndTileset (void);
static void UpdateShopBoardCursorBgSpritePos (void);
static void UpdateConfirmBuyMenuCursorSpritePos (void);
static void UpdateConfirmBuyMenuCursorBgSpritePos (void);
static void UpdateConfirmBuySellMenuCursorSpritePos (void);
static void UpdateConfirmBuySellMenuCursorBgSpritePos (void);
static void UpdateShopScrollbarSpritePos (void);
static void CopyShopSortSelectMenuString (void);
static void OpenSortSelectMenuInBuyShop (void);
static void SelectSortModeInBuyShop (void);
static void MoveUpInBuyShopSortModeMenu (void);
static void MoveDownInBuyShopSortModeMenu (void);
static void MoveLeftInBuyShopSortModeMenu (void);
static void MoveRightInBuyShopSortModeMenu (void);
static void CancelBuyShopSortModeMenu (void);
static void SetupShopMainDisplayVBlankCallback (void);
static void LoadShopOamAfterInitVBlankCallback (void);
static void LoadShopOamAfterDetailsVBlankCallback (void);
static void LoadShopOamAfterCursorMoveVBlankCallback (void);
static void LoadShopOamAfterScrollVBlankCallback (void);
void EnableConfirmBuySellBg0VBlankCallback (void);
static void DisableConfirmBuySellBg0VBlankCallback (void);
static void EnableShopSortSelectBg0VBlankCallback (void);
static void LoadShopOamInSortSelectVBlankCallback (void);
static void DisableShopSortSelectBg0AfterSelectVBlankCallback (void);
static void DisableShopSortSelectBg0AfterCancelVBlankCallback (void);
static void EmptyFunc_803075C (void);
static void LoadShopMainScreenGfx (void);
static void RestoreShopMainScreenGfx (void);
static void UploadShopBoardRowToVram (int);
static void UploadShopBoardRowAfterDownMoveToVram (int);
static void UploadAllShopBoardRowsToVram (void);
static void UploadShopConfirmMenuGfxToVram (void);
void UploadShopBoardRowAndConfirmMenuToVram (int);
static void UploadShopSortSelectMenuGfxToVram (void);
static void UploadShopSortSelectMenuTilemapToVram (void);
static void UploadAllShopBoardRowsAndSortMenuToVram (void);
static void UploadShopTilemapAfterSortCancelToVram (void);


extern u8 gCardSortModeTableB[];
extern u8 gStartingShopCards[];
extern u8 gCardShopScrollTable[][5];
extern u8 gCardShopScrollPhaseNextB[];
extern u8 gCardShopScrollPhaseNextA[];
extern u8 gCardSortModeTable[];
extern u8 gNextUpShopConfirmBuySellMenuOption[];
extern u8 gNextDownShopConfirmBuySellMenuOption[];
extern u8 gNextUpShopSortModeOption[];
extern u8 gNextDownShopSortModeOption[];
extern u8 gNextLeftShopSortModeOption[];
extern u8 gNextRightShopSortModeOption[];
extern u16 gCardShopBgRowsE[][30];
extern u16 gCardShopBgRowsD[][30];
extern u16 gCardShopBgRowsC[][30];
extern u16 gCardShopSbbRows[][30];
extern u16 gCardShopBgRowsB[][30];
extern u16 gCardShopBgRowsA[][30];
extern u8 gCardShopRawBlock[];
extern u32 gCardShopLzTiles[];
extern u16 gCardShopPaletteD[];
extern u16 gCardShopSbbRowsB[][30];
extern u16 gCardShopTileRowsD[][16];
extern u16 gCardShopPaletteC[];
extern u16 gCardShopTileRowsC[][32];
extern u16 gCardShopPaletteB[];
extern u16 gCardShopTileRowsB[][64];
extern u16 gCardShopPaletteA[];
extern u16 gCardShopTileRowsA[][64];
extern u8 gCardShopTextTilesI[];
extern u8 gCbb3TileIds[];
extern u8 gCardShopTextTilesH[];
extern u8 gCardShopTextTilesG[];
extern u8 gCardShopTextTilesF[];
extern u8 gCardShopTextTilesE[];
extern u8 gCardShopTextTilesD[];
extern u8 gCardShopTextTilesC[];
extern u8 gCardShopTextTilesB[];
extern u8 gCardShopTextTilesA[];
extern u16 gCardShopCursorYTable[]; //cursor to sprite Y coordinate
extern u16 gCardShopCursorXTable[]; //cursor to sprite X coordinate
extern u8 gCardShopRowOffsets[][2]; //u16?
extern u16 gCardShopOamXTable[];
extern u8 gCardShopMenuOffsetsB[][2]; //u16?
extern u16 gCardShopMenuTileB[];
extern u16 gCardShopMenuTileA[];
extern u8 gCardShopMenuOffsets[][2]; //u16?


//1d array?
extern u8 gTributeTileGfx[][64]; //numTribute tiles?
extern u8 gDigitTileGfxB[][64]; //atk digits most significant
extern u8 gAtkDigitTileGfx[][64]; //atk digits least significant
extern u8 gDigitTileGfxAlt[][64]; //defense digits most significant
extern u8 gDigitTileGfx[][64]; //defense digits least significant




extern u16 gOamBuffer[];
extern u16 gRepeatedOrNewButtons;
extern u16 gNewButtons;
extern u8 gShopTempCardQty[];
extern u8 gShopCardQty[];
extern u8 gPlayerTempCardQty[];


extern u8 gTrunkCardQty[];
void CopyStarTile (void*);
void CopySwordTile (void*);
void CopyShieldTile (void*);

int GetNumRequiredTributes (u16);
void SetTileInTileMapBuffer(u8, u8, u16, u16);
u16 GetTileFromTileMapBuffer(u8, u8, u16);
extern u8 gTrunkTileIndexTable[];
void CopyCardIconPalette (void * dest);
int GetDeckCardQty (u16);
void ScalePriceToQty (void);
extern void* gMiniIconAttributeTiles[];
void SortCardsAccordingToContext (void);
void CopyAttributeIconTiles (u8 attribute, void * dest);
void CopyAttributeIconPal (u8 attribute, void * dest);
void CopyTypeIconTiles (u8 type, void * dest);
void CopyTypeIconPal (u8 type, void * dest);
extern u8 gDigitBufferU64[];
extern unsigned long long gMoney;

#if MOD_SHOP_PACKS
#include "mods/pack_shop.inc"
#endif

void CardShopBuyMain (void) {
  unsigned short cardId;
  unsigned keepProcessing;
  FadeToBlack();
  InitBuyShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  CopyShopBg0Tilemaps();
  LoadShopInfoPanelGfx();
  DrawSelectedCardInfoInBuyShop(cardId);
  LoadShopBoardGfx();
  LoadShopBg3TilemapAndTileset();
  LoadShopSpriteGfx();
  UpdateShopBg2ScrollOffset();
  SetVBlankCallback(SetupShopMainDisplayVBlankCallback);
  WaitForVBlank();
  SetBgDimEffectLow();
  SetVBlankCallback(LoadShopOamAfterInitVBlankCallback);
  WaitForVBlank();
  LoadShopMainScreenGfx();
  keepProcessing = 1;
#if MOD_SHOP_PACKS
  InitPackShop();
#endif
  while (keepProcessing) {
#if MOD_SHOP_PACKS
    if (MOD_ON(SHOP_PACKS) && ProcessPackShop((unsigned short)ProcessInput()))
      continue;
#endif
    switch ((unsigned short)ProcessInput()) {
      case REPEAT_DPAD_UP:
        GoOneRowUpInBuyShop();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_DOWN:
        GoOneRowDownInBuyShop();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_LEFT:
        GoOneColLeftInBuyShop();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_RIGHT:
        GoOneColRightInBuyShop();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_UP | REPEAT_R_BUTTON:
        GoTenRowsUpInBuyShop();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_DOWN | REPEAT_R_BUTTON:
        GoTenRowsDownInBuyShop();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case NEW_A_BUTTON:
        if (!IsSelectedCardUnbuyable())
          OpenConfirmBuyMenu();
        else {
          PlayMusic(0x39);
          WaitForVBlank();
        }
        break;
      case NEW_B_BUTTON:
        keepProcessing = 0;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case NEW_START_BUTTON:
        OpenSortSelectMenuInBuyShop();
        break;
      case NEW_SELECT_BUTTON:
        ToggleSortModeInBuyShop();
        PlayMusic(SFX_SELECT);
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
  UpdatePlayerShopBuyResults();
  FadeToBlack();
}

static int ProcessInput (void) {
  unsigned short buttons = 0;
  if (gRepeatedOrNewButtons & DPAD_LEFT)
    buttons = REPEAT_DPAD_LEFT;
  if (gRepeatedOrNewButtons & DPAD_RIGHT)
    buttons = REPEAT_DPAD_RIGHT;
  if (gRepeatedOrNewButtons & DPAD_UP) {
    unsigned rButtonPressed = gRepeatedOrNewButtons & R_BUTTON;
    buttons = REPEAT_DPAD_UP;
    if (rButtonPressed)
      buttons = REPEAT_DPAD_UP | REPEAT_R_BUTTON;
  }
  if (gRepeatedOrNewButtons & DPAD_DOWN) {
    unsigned rButtonPressed = gRepeatedOrNewButtons & R_BUTTON;
    buttons = REPEAT_DPAD_DOWN;
    if (rButtonPressed)
      buttons = REPEAT_DPAD_DOWN | REPEAT_R_BUTTON;
  }
  if (gNewButtons & A_BUTTON)
    buttons = NEW_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    buttons = NEW_B_BUTTON;
  if (gNewButtons & SELECT_BUTTON)
    buttons = NEW_SELECT_BUTTON;
  if (gNewButtons & START_BUTTON)
    buttons = NEW_START_BUTTON;
  return buttons;
}

static void ToggleSortModeInBuyShop (void) {
  unsigned short cardId;
  SetNextSortModeInBuyShop();
  UpdateShopBoardRowPointers();
  RefreshAllRowsInBuyShop();

  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawShopSortModeIndicator(sCardShop.currentSortMode);
  DrawSelectedCardInfoInBuyShop(cardId);
  DrawAllShopBoardRows();
  UpdateShopBg2ScrollOffset();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterScrollVBlankCallback);
  WaitForVBlank();
  UploadAllShopBoardRowsToVram();
}

static void FadeToBlack (void) {
  u16 i, j;
  for (i = 0; i < 32; i++) {
    for (j = 0; j < 512; j++) {
      struct PlttData *pltt = (struct PlttData*)&gPaletteBuffer[j];
      if (pltt->r)
        pltt->r--;
      if (pltt->g)
        pltt->g--;
      if (pltt->b)
        pltt->b--;
    }
    SetVBlankCallback(LoadPalettes);
    WaitForVBlank();
  }
}

static void GoOneRowUpInBuyShop (void) {
  unsigned short cardId;
  MoveCursorUpInBuyShop();

  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInBuyShop(cardId);
  UpdateShopBoardCursorSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterCursorMoveVBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowToVram(GetShopPhysicalBoardRow(0));
}

static void GoOneRowDownInBuyShop (void) {
  unsigned short cardId;
  MoveCursorDownInBuyShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInBuyShop(cardId);
  UpdateShopBoardCursorSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterCursorMoveVBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowAfterDownMoveToVram(GetShopPhysicalBoardRow(4));
}

static void GoOneColLeftInBuyShop (void) {
  unsigned short cardId;
  MoveCursorLeftInBuyShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInBuyShop(cardId);
  UpdateShopBoardCursorSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterCursorMoveVBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowToVram(GetShopPhysicalBoardRow(0));
}

static void GoOneColRightInBuyShop (void) {
  unsigned short cardId;
  MoveCursorRightInBuyShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInBuyShop(cardId);
  UpdateShopBoardCursorSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterCursorMoveVBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowToVram(GetShopPhysicalBoardRow(4));
}

static void GoTenRowsUpInBuyShop (void) {
  unsigned short cardId;
  ScrollShopBoardUpTenRows();
  UpdateShopBoardRowPointers();
  RefreshAllRowsInBuyShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInBuyShop(cardId);
  DrawAllShopBoardRows();
  UpdateShopBg2ScrollOffset();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterScrollVBlankCallback);
  WaitForVBlank();
  UploadAllShopBoardRowsToVram();
}

static void GoTenRowsDownInBuyShop (void) {
  unsigned short cardId;
  ScrollShopBoardDownTenRows();
  UpdateShopBoardRowPointers();
  RefreshAllRowsInBuyShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInBuyShop(cardId);
  DrawAllShopBoardRows();
  UpdateShopBg2ScrollOffset();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterScrollVBlankCallback);
  WaitForVBlank();
  UploadAllShopBoardRowsToVram();
}

static unsigned char IsSelectedCardUnbuyable (void) {
  u16 cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  if (cardId != CARD_NONE && IsGodCard(cardId) != 1)
    return 0;
  return 1;
}

/*split?
  ProcessInput returns an int here, while in the Buy function
  it returned a u16. this suggests that it might be declared implicitly,
  and therefore this would belong in a different file
*/
void CardShopSellMain (void) {
  unsigned short cardId;
  unsigned keepProcessing;
  FadeToBlack();
  InitSellShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  CopyShopBg0Tilemaps();
  LoadShopInfoPanelGfx();
  DrawSelectedCardInfoInSellShop(cardId);
  LoadShopBoardGfx();
  LoadShopBg3TilemapAndTileset();
  LoadShopSpriteGfx();
  UpdateShopBg2ScrollOffset();
  SetVBlankCallback(SetupShopMainDisplayVBlankCallback);
  WaitForVBlank();
  SetBgDimEffectLow();
  SetVBlankCallback(LoadShopOamAfterInitVBlankCallback);
  WaitForVBlank();
  LoadShopMainScreenGfx();
  keepProcessing = 1;
  while (keepProcessing) {
    switch (ProcessInput()) {
      case REPEAT_DPAD_UP:
        GoOneRowUpInSellShop();
        break;
      case REPEAT_DPAD_DOWN:
        GoOneRowDownInSellShop();
        break;
      case REPEAT_DPAD_LEFT:
        GoOneColLeftInSellShop();
        break;
      case REPEAT_DPAD_RIGHT:
        GoOneColRightInSellShop();
        break;
      case REPEAT_DPAD_UP | REPEAT_R_BUTTON:
        GoTenRowsUpInSellShop();
        break;
      case REPEAT_DPAD_DOWN | REPEAT_R_BUTTON:
        GoTenRowsDownInSellShop();
        break;
      case L_BUTTON:
        WaitForVBlank();
        break;
      case NEW_A_BUTTON:
        if (!IsSelectedCardUnsellable())
          OpenConfirmSellMenu();
        else {
          PlayMusic(0x39);
          WaitForVBlank();
        }
        break;
      case NEW_B_BUTTON: // exit sell menu altoogether
        keepProcessing = 0;
        PlayMusic(SFX_CANCEL);
        WaitForVBlank();
        break;
      case NEW_START_BUTTON:
        OpenSortSelectMenuInSellShop();
        break;
      case NEW_SELECT_BUTTON:
        ToggleSortModeInSellShop();
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
  UpdatePlayerShopSellResults();
  FadeToBlack();
}

static void ToggleSortModeInSellShop (void) {
  unsigned short cardId;
  SetNextSortModeInSellShop();
  UpdateShopBoardRowPointers();
  RefreshAllRowsInSellShop();

  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawShopSortModeIndicator(sCardShop.currentSortMode);
  DrawSelectedCardInfoInSellShop(cardId);
  DrawAllShopBoardRows();
  UpdateShopBg2ScrollOffset();
  UpdateShopScrollbarSpritePos();
  PlayMusic(SFX_SELECT);
  SetVBlankCallback(LoadShopOamAfterScrollVBlankCallback);
  WaitForVBlank();
  UploadAllShopBoardRowsToVram();
}

static void GoOneRowUpInSellShop (void) {
  unsigned short cardId;
  MoveCursorUpInSellShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInSellShop(cardId);
  UpdateShopBoardCursorSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterCursorMoveVBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowToVram(GetShopPhysicalBoardRow(0));
  PlayMusic(SFX_MOVE_CURSOR);
}

static void GoOneRowDownInSellShop (void) {
  unsigned short cardId;
  MoveCursorDownInSellShop();

  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInSellShop(cardId);
  UpdateShopBoardCursorSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterCursorMoveVBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowAfterDownMoveToVram(GetShopPhysicalBoardRow(4));
  PlayMusic(SFX_MOVE_CURSOR);
}

static void GoOneColLeftInSellShop (void) {
  unsigned short cardId;
  MoveCursorLeftInSellShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInSellShop(cardId);
  UpdateShopBoardCursorSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterCursorMoveVBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowToVram(GetShopPhysicalBoardRow(0));
  PlayMusic(SFX_MOVE_CURSOR);
}

static void GoOneColRightInSellShop (void) {
  unsigned short cardId;
  MoveCursorRightInSellShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInSellShop(cardId);
  UpdateShopBoardCursorSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterCursorMoveVBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowToVram(GetShopPhysicalBoardRow(4));
  PlayMusic(SFX_MOVE_CURSOR);
}

static void GoTenRowsUpInSellShop (void) {
  unsigned short cardId;
  ScrollShopBoardUpTenRows();
  UpdateShopBoardRowPointers();
  RefreshAllRowsInSellShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInSellShop(cardId);
  DrawAllShopBoardRows();
  UpdateShopBg2ScrollOffset();
  UpdateShopScrollbarSpritePos();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadShopOamAfterScrollVBlankCallback);
  WaitForVBlank();
  UploadAllShopBoardRowsToVram();
}

static void GoTenRowsDownInSellShop (void) {
  unsigned short cardId;
  ScrollShopBoardDownTenRows();
  UpdateShopBoardRowPointers();
  RefreshAllRowsInSellShop();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  DrawSelectedCardInfoInSellShop(cardId);
  DrawAllShopBoardRows();
  UpdateShopBg2ScrollOffset();
  UpdateShopScrollbarSpritePos();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadShopOamAfterScrollVBlankCallback);
  WaitForVBlank();
  UploadAllShopBoardRowsToVram();
}

static unsigned char IsSelectedCardUnsellable (void) {
  u16 cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  if (cardId != CARD_NONE && IsGodCard(cardId) != 1)
    return 0;
  return 1;
}

static void OpenConfirmSellMenu (void) {
  unsigned keepProcessing;
  unsigned short cardId;
  ResetSelectedShopMenuOption();
  SetBgDimEffectMed();
  CopyConfirmSellMenuString();
  UpdateConfirmBuyMenuCursorSpritePos();
  UpdateConfirmBuyMenuCursorBgSpritePos();
  UploadShopConfirmMenuGfxToVram();
  SetVBlankCallback(EnableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
  PlayMusic(SFX_SELECT);
  keepProcessing = 1;
  while (keepProcessing) {
    switch (ProcessInput()) {
      case REPEAT_DPAD_UP:
        TryMoveUpInConfirmSellMenu();
        break;
      case REPEAT_DPAD_DOWN:
        TryMoveDownInConfirmSellMenu();
        break;
      case NEW_A_BUTTON:
        SelectOptionInConfirmSellMenu();
        if (sCardShop.selectedMenuOption == SHOP_CONFIRM_MENU_OPTION_EXIT)
          keepProcessing = 0;
        if (*sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn] == CARD_NONE) // impossible? can't sell last copy of card
          keepProcessing = 0;
        break;
      case NEW_B_BUTTON: // cancel confirm menu
        PlayMusic(SFX_CANCEL);
        keepProcessing = 0;
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
  SetBgDimEffectLow();
  DrawShopMoney();
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  DrawSelectedCardInfoInSellShop(cardId);
  HideConfirmBuySellMenuCursorSprite();
  UpdateShopBoardCursorBgSpritePos();
  SetVBlankCallback(DisableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
}

void TrySellCard (void) {
  unsigned short cardId;
  unsigned long long money;

  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  if (PlayerInShopHasAtLeastCardQty(cardId, MOD_ON(SELL_LAST_COPY) ? 1 : 2) == 1) {
    money = gShopSelectedCard.sellPrice;
    RemoveCardQtyFromPlayerInShop(cardId, 1);
    AddMoney(money);
    AddCardQtyToShop(cardId, 1);
    PlayMusic(SFX_SELECT);
  }
  else { // can't sell
    PlayMusic(0x39);
    ShowOneOfAKindCardCannotBeSoldMessage();
    while (!(gNewButtons & (A_BUTTON | B_BUTTON)))
      WaitForVBlank();
    PlayMusic(SFX_CANCEL);
    RestoreConfirmSellMenu();
  }
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  RefreshAllRowsInSellShop();
  RefreshRowInSellShop(sCardShop.cursorRow);
  DrawShopBoardRow(sCardShop.cursorRow);
  DrawShopMoney();
  DrawSelectedCardInfoInSellShop(*sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn]);
  SetVBlankCallback(EnableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowAndConfirmMenuToVram(GetShopPhysicalBoardRow(sCardShop.cursorRow));
}

static void SelectDetailsInConfirmSellMenu (void) {
  unsigned short cardId;
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  SetCardInfo(cardId);
  PlayMusic(SFX_SELECT);
  ShowCardDetailView();
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  SetBgDimEffectMed();
  CopyShopBg0Tilemaps();
  LoadShopInfoPanelGfx();
  DrawSelectedCardInfoInSellShop(cardId);
  LoadShopBoardGfx();
  LoadShopBg3TilemapAndTileset();
  LoadShopSpriteGfx();
  UpdateShopBg2ScrollOffset();
  UpdateShopBoardCursorSpritePos();
  CopyConfirmSellMenuString();
  UpdateConfirmBuyMenuCursorSpritePos();
  UpdateConfirmBuyMenuCursorBgSpritePos();
  SetVBlankCallback(SetupShopMainDisplayVBlankCallback);
  WaitForVBlank();
  SetVBlankCallback(LoadShopOamAfterDetailsVBlankCallback);
  WaitForVBlank();
  RestoreShopMainScreenGfx();
}

static void TryMoveUpInConfirmSellMenu (void) {
  SetCursorToNextUpOptionInShopConfirmBuySellMenu();
  UpdateConfirmBuyMenuCursorSpritePos();
  UpdateConfirmBuyMenuCursorBgSpritePos();
  SetVBlankCallback(EnableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
  PlayMusic(SFX_MOVE_CURSOR);
}

static void TryMoveDownInConfirmSellMenu (void) {
  SetCursorToNextDownOptionInShopConfirmBuySellMenu();
  UpdateConfirmBuyMenuCursorSpritePos();
  UpdateConfirmBuyMenuCursorBgSpritePos();
  SetVBlankCallback(EnableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
  PlayMusic(SFX_MOVE_CURSOR);
}

static void SelectOptionInConfirmSellMenu (void) {
  switch (sCardShop.selectedMenuOption) {
    case SHOP_CONFIRM_MENU_OPTION_SELL:
      TrySellCard();
      break;
    case SHOP_CONFIRM_MENU_OPTION_DETAILS:
      SelectDetailsInConfirmSellMenu();
      break;
    default: // Exit Confirm Menu
      PlayMusic(SFX_SELECT);
      WaitForVBlank();
      break;
  }
}

static void MoveCursorLeftInSellShop (void) {
  if (sCardShop.cursorColumn >= 1) {
    sCardShop.cursorColumn--;
    return;
  }
  if (sCardShop.cursorRow >= 2)
    sCardShop.cursorRow--;
  else {
    AddAmountToFirstVisibleRow(-1);
    DecrementShopBoardScrollPhase();
    UpdateShopBoardRowPointers();
    RefreshRowInSellShop(0);
    DrawShopBoardRow(0);
    UpdateShopBg2ScrollOffset();
  }
  sCardShop.cursorColumn = 6;
}

static void MoveCursorRightInSellShop (void) {
  if (sCardShop.cursorColumn <= 5) {
    sCardShop.cursorColumn++;
    return;
  }
  if (sCardShop.cursorRow <= 2)
    sCardShop.cursorRow++;
  else {
    AddAmountToFirstVisibleRow(1);
    IncrementShopBoardScrollPhase();
    UpdateShopBoardRowPointers();
    RefreshRowInSellShop(4);
    DrawShopBoardRow(4);
    UpdateShopBg2ScrollOffset();
  }
  sCardShop.cursorColumn = 0;
}

void RefreshRowInSellShop (int row) {
  u8 col;
  u8 row_u8 = row;
  s16 temp = SafeRowWrapAround(sCardShop.firstVisibleRow + row_u8);
  for (col = 0; col < SHOP_BOARD_NUM_COLS; col++) {
    u16 cardId = sCardShop.sortedCards[temp * SHOP_BOARD_NUM_COLS + col + 1];
    if (cardId != CARD_NONE)
      if (!gPlayerTempCardQty[cardId])
        *sCardShop.boardCardPtrs[row_u8][col] = CARD_NONE;
      else
        *sCardShop.boardCardPtrs[row_u8][col] = cardId;
    else
      *sCardShop.boardCardPtrs[row_u8][col] = cardId;
  }
}

static void SetNextSortModeInSellShop (void) {
  u8 temp;
  if (++sCardShop.currentSortMode > 9)
    sCardShop.currentSortMode = 0;
  // this part could be a macro or (static) inline func
  // ApplySellShopSortMode
  temp = sCardShop.currentSortMode;
  gCardSortContext.cards = sCardShop.sortedCards + 1;
  gCardSortContext.cardCount = NUM_TRUE_CARDS;
  gCardSortContext.sortMode = gCardSortModeTableB[temp];
  SortCardsAccordingToContext();
  ResetShopBoardScrollPhase();
  sCardShop.firstVisibleRow = 114;
}

static void InitSellShop (void) {
  u16 i;
  u8 ii;
  for (i = 0; i < 806; i++)
    sCardShop.sortedCards[i] = CARD_NONE;
  for (i = 0; i < NUM_CARDS; i++) {
    gShopTempCardQty[i] = gShopCardQty[i];
    gPlayerTempCardQty[i] = gTrunkCardQty[i];
  }
  sCardShop.selectedMenuOption = 0;
  sCardShop.firstVisibleRow = 114;
  sCardShop.numRows = 115;
  sCardShop.scrollPhase = 4;
  sCardShop.currentSortMode = 0;
  sCardShop.cursorColumn = 0;
  sCardShop.cursorRow = 1;
  sCardShop.sortedCards[0] = CARD_NONE;
  for (i = 1; i < NUM_CARDS; i++)
    sCardShop.sortedCards[i] = i;

  // ApplySellShopSortMode
  gCardSortContext.cards = sCardShop.sortedCards + 1;
  gCardSortContext.cardCount = NUM_TRUE_CARDS;
  gCardSortContext.sortMode = gCardSortModeTableB[0];
  SortCardsAccordingToContext();
  ResetShopBoardScrollPhase();
  sCardShop.firstVisibleRow = 114;
  // ApplySellShopSortMode end

  UpdateShopBoardRowPointers();
  //RefreshAllRowsInSellShop
  for (ii = 0; ii < 5; ii++)
    RefreshRowInSellShop(ii);
}

// functions below inline?

static void MoveCursorUpInSellShop (void) {
  if (sCardShop.cursorRow >= 2) {
    sCardShop.cursorRow--;
    return;
  }
  AddAmountToFirstVisibleRow(-1);
  DecrementShopBoardScrollPhase();
  UpdateShopBoardRowPointers();
  RefreshRowInSellShop(0);
  DrawShopBoardRow(0);
  UpdateShopBg2ScrollOffset();
}

static void MoveCursorDownInSellShop (void) {
  if (sCardShop.cursorRow <= 2) {
    sCardShop.cursorRow++;
    return;
  }
  AddAmountToFirstVisibleRow(1);
  IncrementShopBoardScrollPhase();
  UpdateShopBoardRowPointers();
  RefreshRowInSellShop(4);
  DrawShopBoardRow(4);
  UpdateShopBg2ScrollOffset();
}

void RefreshAllRowsInSellShop (void) {
  u8 i;
  for (i = 0; i < 5; i++)
    RefreshRowInSellShop(i);
}

static void ApplySellShopSortMode (u8 sortOption) {
  gCardSortContext.cards = sCardShop.sortedCards + 1;
  gCardSortContext.cardCount = NUM_TRUE_CARDS;
  gCardSortContext.sortMode = gCardSortModeTableB[sortOption];
  SortCardsAccordingToContext();
  ResetShopBoardScrollPhase();
  sCardShop.firstVisibleRow = 114;
}

static void AddCardQtyToPlayerInShop (u16 cardId, u8 qty) {
  if (!cardId)
    return;
  if (!(u8)PlayerInShopHasSpaceForCardQty(cardId, qty))
    gPlayerTempCardQty[cardId] = SHOP_MAX_CARD_QTY;
  else
    gPlayerTempCardQty[cardId] += qty;
}

void RemoveCardQtyFromPlayerInShop (u16 cardId, u8 qty) {
  if (cardId == CARD_NONE)
    return;
  if (!(u8)PlayerInShopHasAtLeastCardQty(cardId, qty))
    gPlayerTempCardQty[cardId] = 0;
  else
    gPlayerTempCardQty[cardId] -= qty;
}

static unsigned PlayerInShopHasSpaceForCardQty (u16 cardId, u8 qty) {
  if (qty > SHOP_MAX_CARD_QTY - gPlayerTempCardQty[cardId])
    return 0;
  return 1;
}

unsigned PlayerInShopHasAtLeastCardQty (u16 cardId, u8 qty) {
  if (qty > gPlayerTempCardQty[cardId])
    return 0;
  return 1;
}

static void UpdatePlayerShopSellResults (void) {
  unsigned short cardId;
  for (cardId = 0; cardId < NUM_CARDS; cardId++) {
    gShopCardQty[cardId] = gShopTempCardQty[cardId];
    gTrunkCardQty[cardId] = gPlayerTempCardQty[cardId];
  }
}

static void OpenSortSelectMenuInSellShop (void) {
  unsigned keepProcessing;
  sCardShop.selectedMenuOption = sCardShop.currentSortMode;
  SetBgDimEffectMed();
  CopyShopSortSelectMenuString();
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  UploadShopSortSelectMenuGfxToVram();
  SetVBlankCallback(EnableShopSortSelectBg0VBlankCallback);
  WaitForVBlank();
  PlayMusic(SFX_SELECT);
  keepProcessing = 1;
  while (keepProcessing) {
    switch (ProcessInput()) {
      case REPEAT_DPAD_UP:
        MoveCursorUpInSortSelectSellMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_DOWN:
        MoveCursorDownInSortSelectSellMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_LEFT:
        MoveCursorLeftInSortSelectSellMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_RIGHT:
        MoveCursorRightInSortSelectSellMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case NEW_A_BUTTON:
        if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT) { // cancel sort-select menu
          CancelSellShopSortModeMenu();
          PlayMusic(SFX_SELECT);
        }
        else {
          sCardShop.currentSortMode = sCardShop.selectedMenuOption;
          SelectSortModeInSellShop();
        }
        return;
      case NEW_B_BUTTON:
      case NEW_START_BUTTON:
        CancelSellShopSortModeMenu();
        PlayMusic(SFX_CANCEL);
        return;
      default:
        WaitForVBlank();
        break;
    }
  }
}

static void SelectSortModeInSellShop (void) {
  unsigned short cardId;
  sCardShop.currentSortMode = sCardShop.selectedMenuOption;
  ApplySellShopSortMode(sCardShop.currentSortMode);
  UpdateShopBoardRowPointers();
  RefreshAllRowsInSellShop();

  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  PlayMusic(SFX_SELECT);
  SetBgDimEffectLow();
  DrawShopSortModeIndicator(sCardShop.currentSortMode);
  DrawSelectedCardInfoInSellShop(cardId);
  DrawAllShopBoardRows();
  UpdateShopBg2ScrollOffset();
  UpdateShopScrollbarSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  HideConfirmBuySellMenuCursorSprite();
  SetVBlankCallback(DisableShopSortSelectBg0AfterSelectVBlankCallback);
  WaitForVBlank();
  UploadAllShopBoardRowsAndSortMenuToVram();
}

static void MoveCursorUpInSortSelectSellMenu (void) {
  SetCursorToNextUpOptionInShopSortModeMenu();
  if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT)
    DrawShopSortModeIndicator(sCardShop.currentSortMode);
  else
    DrawShopSortModeIndicator(sCardShop.selectedMenuOption);
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  SetVBlankCallback(LoadShopOamInSortSelectVBlankCallback);
  WaitForVBlank();
  UploadShopSortSelectMenuTilemapToVram();
}

static void MoveCursorDownInSortSelectSellMenu (void) {
  SetCursorToNextDownOptionInShopSortModeMenu();
  if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT)
    DrawShopSortModeIndicator(sCardShop.currentSortMode);
  else
    DrawShopSortModeIndicator(sCardShop.selectedMenuOption);
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  SetVBlankCallback(LoadShopOamInSortSelectVBlankCallback);
  WaitForVBlank();
  UploadShopSortSelectMenuTilemapToVram();
}

static void MoveCursorLeftInSortSelectSellMenu (void) {
  SetCursorToNextLeftOptionInShopSortModeMenu();
  if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT)
    DrawShopSortModeIndicator(sCardShop.currentSortMode);
  else
    DrawShopSortModeIndicator(sCardShop.selectedMenuOption);
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  SetVBlankCallback(LoadShopOamInSortSelectVBlankCallback);
  WaitForVBlank();
  UploadShopSortSelectMenuTilemapToVram();
}

static void MoveCursorRightInSortSelectSellMenu (void) {
  SetCursorToNextRightOptionInShopSortModeMenu();
  if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT)
    DrawShopSortModeIndicator(sCardShop.currentSortMode);
  else
    DrawShopSortModeIndicator(sCardShop.selectedMenuOption);
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  SetVBlankCallback(LoadShopOamInSortSelectVBlankCallback);
  WaitForVBlank();
  UploadShopSortSelectMenuTilemapToVram();
}

static void CancelSellShopSortModeMenu (void) {
  DrawShopSortModeIndicator(sCardShop.currentSortMode);
  UpdateShopBoardCursorBgSpritePos();
  SetBgDimEffectLow();
  HideConfirmBuySellMenuCursorSprite();
  SetVBlankCallback(DisableShopSortSelectBg0AfterCancelVBlankCallback);
  WaitForVBlank();
  UploadShopTilemapAfterSortCancelToVram();
}

static void OpenConfirmBuyMenu (void) {
  unsigned keepProcessing;
  ResetSelectedShopMenuOption();
  SetBgDimEffectMed();
  CopyConfirmBuyMenuString();
  UpdateConfirmBuyMenuCursorSpritePos();
  UpdateConfirmBuyMenuCursorBgSpritePos();
  UploadShopConfirmMenuGfxToVram();
  SetVBlankCallback(EnableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
  PlayMusic(SFX_SELECT);
  keepProcessing = 1;
  while (keepProcessing) {
    switch (ProcessInput()) {
      case REPEAT_DPAD_UP:
        TryMoveUpInConfirmBuyMenu();
        break;
      case REPEAT_DPAD_DOWN:
        TryMoveDownInConfirmBuyMenu();
        break;
      case NEW_A_BUTTON:
        SelectOptionInConfirmBuyMenu();
        if (sCardShop.selectedMenuOption == SHOP_CONFIRM_MENU_OPTION_EXIT)
          keepProcessing = 0;
        if (*sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn] == CARD_NONE) // if bought last card, auto-exit confirm menu
          keepProcessing = 0;
        break;
      case NEW_B_BUTTON: // cancel confirm menu
        PlayMusic(SFX_CANCEL);
        keepProcessing = 0;
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
  SetBgDimEffectLow();
  DrawShopMoney();
  DrawSelectedCardInfoInBuyShop(*sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn]);
  HideConfirmBuySellMenuCursorSprite();
  UpdateShopBoardCursorBgSpritePos();
  SetVBlankCallback(DisableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
}

static void TryBuyCard (void) {
  unsigned short cardId;
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];

  if (ShopHasAtLeastQtyOfCard(cardId, 1) == 1) {
    if (PlayerInShopHasSpaceForCardQty(cardId, 1) == 1) {
      unsigned long long temp = gShopSelectedCard.buyPrice;
      if (CanAfford(temp) == 1) {
        RemoveCardQtyFromShop(cardId, 1);
        RemoveMoney(temp);
        AddCardQtyToPlayerInShop(cardId, 1);
        PlayMusic(SFX_SELECT);
      }
      else
        PlayMusic(0x39);
    }
    else
      PlayMusic(0x39);
  }
  else
    PlayMusic(0x39);

  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  RefreshAllRowsInBuyShop();
  RefreshRowInBuyShop(sCardShop.cursorRow);
  DrawShopBoardRow(sCardShop.cursorRow);
  DrawShopMoney();
  DrawSelectedCardInfoInBuyShop(*sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn]);
  SetVBlankCallback(EnableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
  UploadShopBoardRowAndConfirmMenuToVram(GetShopPhysicalBoardRow(sCardShop.cursorRow));
}

static void SelectDetailsInConfirmBuyMenu (void) {
  unsigned short cardId;
  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  SetCardInfo(cardId);
  PlayMusic(SFX_SELECT);
  ShowCardDetailView();
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  SetBgDimEffectMed();
  CopyShopBg0Tilemaps();
  LoadShopInfoPanelGfx();
  DrawSelectedCardInfoInBuyShop(cardId);
  LoadShopBoardGfx();
  LoadShopBg3TilemapAndTileset();
  LoadShopSpriteGfx();
  UpdateShopBg2ScrollOffset();
  UpdateShopBoardCursorSpritePos();
  CopyConfirmBuyMenuString();
  UpdateConfirmBuyMenuCursorSpritePos();
  UpdateConfirmBuyMenuCursorBgSpritePos();
  SetVBlankCallback(SetupShopMainDisplayVBlankCallback);
  WaitForVBlank();
  SetVBlankCallback(LoadShopOamAfterDetailsVBlankCallback);
  WaitForVBlank();
  RestoreShopMainScreenGfx();
}

static void TryMoveUpInConfirmBuyMenu (void) {
  SetCursorToNextUpOptionInShopConfirmBuySellMenu();
  UpdateConfirmBuyMenuCursorSpritePos();
  UpdateConfirmBuyMenuCursorBgSpritePos();
  SetVBlankCallback(EnableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
  PlayMusic(SFX_MOVE_CURSOR);
}

static void TryMoveDownInConfirmBuyMenu (void) {
  SetCursorToNextDownOptionInShopConfirmBuySellMenu();
  UpdateConfirmBuyMenuCursorSpritePos();
  UpdateConfirmBuyMenuCursorBgSpritePos();
  SetVBlankCallback(EnableConfirmBuySellBg0VBlankCallback);
  WaitForVBlank();
  PlayMusic(SFX_MOVE_CURSOR);
}

static void SelectOptionInConfirmBuyMenu (void) {
  switch (sCardShop.selectedMenuOption) {
    case 0: // Buy
      TryBuyCard();
      break;
    case 1: // Details
      SelectDetailsInConfirmBuyMenu();
      break;
    default: // Exit
      PlayMusic(SFX_SELECT);
      WaitForVBlank();
      break;
  }
}

void AddCardQtyToShop2 (unsigned short cardId, unsigned char qty) {
  // this could be calling an inline func
  if ((u16)(cardId - 1) >= 800)
    return;
  if (ShopHasSpaceForCardQty2(cardId, qty) == 1)
    gShopCardQty[cardId] += qty;
  else
    gShopCardQty[cardId] = SHOP_MAX_CARD_QTY;
}

// unused?
static void RemoveCardQtyFromShop2 (u16 cardId, u8 qty) {
  // this could be calling an inline func
  if ((u16)(cardId - 1) >= 800)
    return;
  if (ShopHasAtLeastQtyOfCard2(cardId, qty) == 1)
    gShopCardQty[cardId] -= qty;
  else
    gShopCardQty[cardId] = 0;
}

static unsigned char ShopHasSpaceForCardQty2 (u16 cardId, u8 qty) {
  if (qty > SHOP_MAX_CARD_QTY - gShopCardQty[cardId])
    return 0;
  return 1;
}

static unsigned char ShopHasAtLeastQtyOfCard2 (u16 cardId, u8 qty) {
  if (qty > gShopCardQty[cardId])
    return 0;
  return 1;
}

void InitNewGameShopCards (void) {
  unsigned short cardId;
  for (cardId = 0; cardId < NUM_CARDS; cardId++)
#if MOD_START_SHOP_ONE_COPY
    gShopCardQty[cardId] = MOD_ON(START_SHOP_ONE_COPY) ? 1 : gStartingShopCards[cardId];
#else
    gShopCardQty[cardId] = gStartingShopCards[cardId];
#endif
}

static void MoveCursorLeftInBuyShop (void) {
  if (sCardShop.cursorColumn >= 1) {
    sCardShop.cursorColumn--;
    return;
  }
  if (sCardShop.cursorRow >= 2)
    sCardShop.cursorRow--;
  else {
    AddAmountToFirstVisibleRow(-1);
    DecrementShopBoardScrollPhase();
    UpdateShopBoardRowPointers();
    RefreshRowInBuyShop(0);
    DrawShopBoardRow(0);
    UpdateShopBg2ScrollOffset();
  }
  sCardShop.cursorColumn = 6;
}

static void MoveCursorRightInBuyShop (void) {
  if (sCardShop.cursorColumn <= 5) {
    sCardShop.cursorColumn++;
    return;
  }
  if (sCardShop.cursorRow <= 2)
    sCardShop.cursorRow++;
  else {
    AddAmountToFirstVisibleRow(1);
    IncrementShopBoardScrollPhase();
    UpdateShopBoardRowPointers();
    RefreshRowInBuyShop(4);
    DrawShopBoardRow(4);
    UpdateShopBg2ScrollOffset();
  }
  sCardShop.cursorColumn = 0;
}

static inline s16 SafeRowWrapAroundInline (s16 row) {
  if (row < 0)
    row += sCardShop.numRows;
  else if (row >= sCardShop.numRows)
    row -= sCardShop.numRows;
  return row;
}

static void RefreshRowInBuyShop (int arg0) {
  u8 arg0_u8 = arg0;
  s16 temp = sCardShop.firstVisibleRow + arg0_u8;
  u8 i;
  temp = SafeRowWrapAroundInline(temp);
  for (i = 0; i < SHOP_BOARD_NUM_COLS; i++) {
    u16 cardId = sCardShop.sortedCards[temp * SHOP_BOARD_NUM_COLS + i + 1];
    if (cardId)
      if (!gShopTempCardQty[cardId])
        *sCardShop.boardCardPtrs[arg0_u8][i] = CARD_NONE;
      else
        *sCardShop.boardCardPtrs[arg0_u8][i] = cardId;
    else
      *sCardShop.boardCardPtrs[arg0_u8][i] = cardId;
  }
}

static void SetNextSortModeInBuyShop (void) {
  u8 temp;
  if (++sCardShop.currentSortMode > 9)
    sCardShop.currentSortMode = 0;
  // this part could be a macro or (static) inline func
  // ApplyBuyShopSortMode
  temp = sCardShop.currentSortMode;
  gCardSortContext.cards = sCardShop.sortedCards + 1;
  gCardSortContext.cardCount = NUM_TRUE_CARDS;
  gCardSortContext.sortMode = gCardSortModeTable[temp];
  SortCardsAccordingToContext();
  //ResetShopBoardScrollPhase();
  sCardShop.scrollPhase = 4;
  sCardShop.firstVisibleRow = 114;
}

static inline void UpdateShopBoardRowPointersInline (void) {
  u8 i, j;
  for (i = 0; i < 5; i++) {
    // GetShopPhysicalBoardRow inline?
    u8 temp = gCardShopScrollTable[sCardShop.scrollPhase][i];
    for (j = 0; j < 7; j++)
      sCardShop.boardCardPtrs[i][j] = &sCardShop.boardCards[temp][j];
  }
}

static void InitBuyShop (void) {
  u16 i;
  u8 ii;
  for (i = 0; i < 806; i++)
    sCardShop.sortedCards[i] = 0;
  for (i = 0; i < NUM_CARDS; i++) {
    gShopTempCardQty[i] = gShopCardQty[i];
    gPlayerTempCardQty[i] = gTrunkCardQty[i];
  }
  sCardShop.selectedMenuOption = 0;
  sCardShop.firstVisibleRow = 114;
  sCardShop.numRows = 115;
  sCardShop.scrollPhase = 4;
  sCardShop.currentSortMode = 0;
  sCardShop.cursorColumn = 0;
  sCardShop.cursorRow = 1;
  sCardShop.sortedCards[0] = 0;
  for (i = 1; i < NUM_CARDS; i++)
    sCardShop.sortedCards[i] = i;

  // ApplyBuyShopSortMode
  gCardSortContext.cards = sCardShop.sortedCards + 1;
  gCardSortContext.cardCount = NUM_TRUE_CARDS;
  gCardSortContext.sortMode = gCardSortModeTable[0];
  SortCardsAccordingToContext();
  //ResetShopBoardScrollPhase();
  sCardShop.scrollPhase = 4;
  sCardShop.firstVisibleRow = 114;
  // ApplyBuyShopSortMode end

  UpdateShopBoardRowPointersInline();

  //RefreshAllRowsInBuyShop
  for (ii = 0; ii < 5; ii++)
    RefreshRowInBuyShop(ii);
}

static void UpdatePlayerShopBuyResults (void) {
  unsigned short cardId;
  for (cardId = 0; cardId < NUM_CARDS; cardId++) {
    gShopCardQty[cardId] = gShopTempCardQty[cardId];
    gTrunkCardQty[cardId] = gPlayerTempCardQty[cardId];
  }
}

static void MoveCursorUpInBuyShop (void) {
  if (sCardShop.cursorRow > 1) {
    sCardShop.cursorRow--;
    return;
  }
  else {
    AddAmountToFirstVisibleRow(-1);
    DecrementShopBoardScrollPhase();
    UpdateShopBoardRowPointers();
    RefreshRowInBuyShop(0);
    DrawShopBoardRow(0);
    UpdateShopBg2ScrollOffset();
  }
}

static void MoveCursorDownInBuyShop (void) {
  if (sCardShop.cursorRow <= 2) {
    sCardShop.cursorRow++;
    return;
  }
  else {
    AddAmountToFirstVisibleRow(1);
    IncrementShopBoardScrollPhase();
    UpdateShopBoardRowPointers();
    RefreshRowInBuyShop(4);
    DrawShopBoardRow(4);
    UpdateShopBg2ScrollOffset();
  }
}

static void ScrollShopBoardUpTenRows (void) {
  AddAmountToFirstVisibleRow(-10);
  ResetShopBoardScrollPhase();
}

static void ScrollShopBoardDownTenRows (void) {
  AddAmountToFirstVisibleRow(10);
  ResetShopBoardScrollPhase();
}

int GetShopPhysicalBoardRow (int arg0) {
  u8 arg0_u8 = arg0;
  return gCardShopScrollTable[sCardShop.scrollPhase][arg0_u8];
}

static void AddAmountToFirstVisibleRow (s16 amt) {
  sCardShop.firstVisibleRow = SafeRowWrapAround((s16)(sCardShop.firstVisibleRow + amt));
}

static s16 SafeRowWrapAround (int row) {
  s16 row_s16 = row;
  if (row_s16 < 0)
    row_s16 += sCardShop.numRows;
  else if (row_s16 >= sCardShop.numRows)
    row_s16 -= sCardShop.numRows;
  return row_s16;
}

static void UpdateShopBoardRowPointers (void) {
  u8 i, j;
  for (i = 0; i < 5; i++) {
    // GetShopPhysicalBoardRow inline?
    u8 temp = gCardShopScrollTable[sCardShop.scrollPhase][i];
    for (j = 0; j < 7; j++)
      sCardShop.boardCardPtrs[i][j] = &sCardShop.boardCards[temp][j];
  }
}

static void RefreshAllRowsInBuyShop (void) {
  u8 i;
  for (i = 0; i < 5; i++)
    RefreshRowInBuyShop(i);
}

static void DecrementShopBoardScrollPhase (void) {
  sCardShop.scrollPhase = gCardShopScrollPhaseNextB[sCardShop.scrollPhase];
}

static void IncrementShopBoardScrollPhase (void) {
  sCardShop.scrollPhase = gCardShopScrollPhaseNextA[sCardShop.scrollPhase];
}

static void ResetShopBoardScrollPhase (void) {
  sCardShop.scrollPhase = 4;
}

static void ApplyBuyShopSortMode (u8 arg0) {
  gCardSortContext.cards = sCardShop.sortedCards + 1;
  gCardSortContext.cardCount = NUM_TRUE_CARDS;
  gCardSortContext.sortMode = gCardSortModeTable[arg0];
  SortCardsAccordingToContext();
  //ResetShopBoardScrollPhase();
  sCardShop.scrollPhase = 4;
  sCardShop.firstVisibleRow = 114;
}

static void SetCursorToNextUpOptionInShopConfirmBuySellMenu (void) {
  sCardShop.selectedMenuOption = gNextUpShopConfirmBuySellMenuOption[sCardShop.selectedMenuOption];
}

static void SetCursorToNextDownOptionInShopConfirmBuySellMenu (void) {
  sCardShop.selectedMenuOption = gNextDownShopConfirmBuySellMenuOption[sCardShop.selectedMenuOption];
}

static void ResetSelectedShopMenuOption (void) {
  sCardShop.selectedMenuOption = 0;
}

static void SetCursorToNextUpOptionInShopSortModeMenu (void) {
  sCardShop.selectedMenuOption = gNextUpShopSortModeOption[sCardShop.selectedMenuOption];
}

static void SetCursorToNextDownOptionInShopSortModeMenu (void) {
  sCardShop.selectedMenuOption = gNextDownShopSortModeOption[sCardShop.selectedMenuOption];
}

static void SetCursorToNextLeftOptionInShopSortModeMenu (void) {
  sCardShop.selectedMenuOption = gNextLeftShopSortModeOption[sCardShop.selectedMenuOption];
}

static void SetCursorToNextRightOptionInShopSortModeMenu (void) {
  sCardShop.selectedMenuOption = gNextRightShopSortModeOption[sCardShop.selectedMenuOption];
}

void AddCardQtyToShop (u16 cardId, u8 qty) {
  if (cardId == CARD_NONE)
    return;
  if (!ShopHasSpaceForCardQty(cardId, qty))
    gShopTempCardQty[cardId] = SHOP_MAX_CARD_QTY;
  else
    gShopTempCardQty[cardId] += qty;
}

static void RemoveCardQtyFromShop (u16 cardId, u8 qty) {
  if (cardId == CARD_NONE)
    return;
  if (!(u8)ShopHasAtLeastQtyOfCard(cardId, qty))
    gShopTempCardQty[cardId] = 0;
  else
    gShopTempCardQty[cardId] -= qty;
}

unsigned char ShopHasSpaceForCardQty (u16 cardId, u8 qty) {
  if (qty > SHOP_MAX_CARD_QTY - gShopTempCardQty[cardId])
    return 0;
  return 1;
}

static unsigned ShopHasAtLeastQtyOfCard (u16 cardId, u8 qty) {
  if (qty > gShopTempCardQty[cardId])
    return 0;
  return 1;
}

static void CopyShopBg0Tilemaps (void) {
  u8 i;
  gBG0VOFS = 0;
  gBG0HOFS = 0;
  for (i = 0; i < 20; i++)
    CpuCopy16(gCardShopBgRowsE[i], ((struct Sbb*)&gBgVram)->sbb14[i], 60);
  for (i = 0; i < 20; i++)
    CpuCopy16(gCardShopBgRowsD[i], ((struct Sbb*)&gBgVram)->sbb15[i], 60);
  for (i = 0; i < 20; i++)
    CpuCopy16(gCardShopBgRowsC[i], ((struct Sbb*)&gBgVram)->sbb16[i], 60);
}
/*
extern struct OamData gOamBuffer[];

void ShowOneOfAKindCardCannotBeSoldMessage (void) {
  u16* oam = (u16*)gOamBuffer;
  u32 i = 0;

  oam[4 * 4] = 0xA0;
  oam[4 * 4 + 1] = 0xF0;
  oam[4 * 4 + 2] = 0xC00;
  oam[4 * 4 + 3] = 0;

  oam[5 * 4] = 0xA0;
  oam[5 * 4 + 1] = 0xF0;
  oam[5 * 4 + 2] = 0xC00;
  oam[5 * 4 + 3] = 0;

  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x1000, gCardShopTextTilesG, 0x901);

  for (i = 0; i < 20; i++)
    CpuCopy16(gCardShopSbbRows[i], ((struct Sbb*)&gBgVram)->sbb16[i], 60);

  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
  LoadCharblock3();
  REG_BG0CNT = 0x160C;
  REG_DISPCNT |= DISPCNT_BG0_ON;
}*/

void ShowOneOfAKindCardCannotBeSoldMessage (void) {
  u32 i;
  gOamBuffer[16] = 160;
  gOamBuffer[17] = 240;
  gOamBuffer[18] = 0xC00;
  gOamBuffer[19] = 0;
  gOamBuffer[20] = 160;
  gOamBuffer[21] = 240;
  gOamBuffer[22] = 0xC00;
  gOamBuffer[23] = 0;
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x1000, (const u8 *)gRomPtr_01, 0x901);
  for (i = 0; i < 20; i++)
    CpuSet(gCardShopSbbRows[i], ((struct Cbb*)&gBgVram)->cbb2 + 0x3000 + (i << 6), 30);
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
  LoadCharblock3();
  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(22);
  REG_DISPCNT |= DISPCNT_BG0_ON;
}

static void DrawShopMoneyOnBg0 (void) {
  u16* ptr;
  u8 i;
  ConvertU64ToDigitBuffer(gMoney, DIGIT_FLAG_NONE);

  ptr = ((struct Sbb*)&gBgVram)->sbb14[12] + 27;
  for (i = 0; i < 16 && gDigitBufferU64[18 - i] != DIGIT_TERMINATOR; i++) {
    *ptr &= 0xF000;
    *ptr |= gDigitBufferU64[18 - i] + 0x195;
    ptr--;
  }

  // cast to BgScData?
  *ptr-- &= 0xF000;
  *ptr &= 0xF000;
  *ptr-- |= 0x194;
  *ptr &= 0xF000;
  *ptr-- |= 0x193;
  *ptr &= 0xF000;
  *ptr-- |= 0x192;
  *ptr &= 0xF000;
  *ptr-- |= 0x191;
  *ptr &= 0xF000;
  *ptr-- |= 0x190;
  *ptr &= 0xF000;
  *ptr-- |= 0x18F;

  for (i += 7; i < 20; i++)
    *ptr-- &= 0xF000;
}

static void DrawShopBuyPriceOnBg0 (void) {
  u16* ptr;
  u8 i;
  ConvertU64ToDigitBuffer(gShopSelectedCard.buyPrice, DIGIT_FLAG_NONE);

  ptr = ((struct Sbb*)&gBgVram)->sbb14[2] + 27;
  for (i = 0; i < 16 && gDigitBufferU64[18 - i] != DIGIT_TERMINATOR; i++) {
    *ptr &= 0xF000;
    *ptr |= gDigitBufferU64[18 - i] + 0x195;
    ptr--;
  }

  *ptr-- &= 0xF000;
  *ptr &= 0xF000;
  *ptr-- |= 0x18E;
  *ptr &= 0xF000;
  *ptr-- |= 0x18D;
  *ptr &= 0xF000;
  *ptr-- |= 0x18C;
  *ptr &= 0xF000;
  *ptr-- |= 0x18B;
  *ptr &= 0xF000;
  *ptr-- |= 0x18A;
  *ptr &= 0xF000;
  *ptr-- |= 0x189;

  for (i += 7; i < 20; i++)
    *ptr-- &= 0xF000;
}

// same as above, except for gShopHoveredCard.sellPrice
static void DrawShopSellPriceOnBg0 (void) {
  u16* ptr;
  u8 i;
  ConvertU64ToDigitBuffer(gShopSelectedCard.sellPrice, DIGIT_FLAG_NONE);

  ptr = ((struct Sbb*)&gBgVram)->sbb14[2] + 27;
  for (i = 0; i < 16 && gDigitBufferU64[18 - i] != DIGIT_TERMINATOR; i++) {
    *ptr &= 0xF000;
    *ptr |= gDigitBufferU64[18 - i] + 0x195;
    ptr--;
  }

  *ptr-- &= 0xF000;
  *ptr &= 0xF000;
  *ptr-- |= 0x18E;
  *ptr &= 0xF000;
  *ptr-- |= 0x18D;
  *ptr &= 0xF000;
  *ptr-- |= 0x18C;
  *ptr &= 0xF000;
  *ptr-- |= 0x18B;
  *ptr &= 0xF000;
  *ptr-- |= 0x18A;
  *ptr &= 0xF000;
  *ptr-- |= 0x189;

  for (i += 7; i < 20; i++)
    *ptr-- &= 0xF000;
}

static void DrawShopMoneyAfterBuyOnBg0 (void) {
  u32 r8;
  unsigned long long diff;
  u16* ptr;
  u8 i;
  unsigned long long cost, money;
  money = gMoney;
  cost = gShopSelectedCard.buyPrice;

  if (cost > money) {
    r8 = 1;
    diff = cost - money;
  }
  else {
    r8 = 0;
    diff = money - cost;
  }
  ConvertU64ToDigitBuffer(diff, DIGIT_FLAG_NONE);

  ptr = ((struct Sbb*)&gBgVram)->sbb14[4] + 27;
  for (i = 0; i < 16 && gDigitBufferU64[18 - i] != DIGIT_TERMINATOR; i++) {
    *ptr &= 0xF000;
    *ptr |= gDigitBufferU64[18 - i] + 0x195;
    ptr--;
  }
  if (r8 == 1) {
    *ptr &= 0xF000;
    *ptr-- |= 0x181;
    i++;
  }

  *ptr-- &= 0xF000;
  *ptr &= 0xF000;
  *ptr-- |= 0x188;
  *ptr &= 0xF000;
  *ptr-- |= 0x187;
  *ptr &= 0xF000;
  *ptr-- |= 0x186;
  *ptr &= 0xF000;
  *ptr-- |= 0x185;
  *ptr &= 0xF000;
  *ptr-- |= 0x184;
  *ptr &= 0xF000;
  *ptr-- |= 0x183;

  for (i += 7; i < 21; i++)
    *ptr-- &= 0xF000;
}

static void DrawShopMoneyAfterSellOnBg0 (void) {
  unsigned long long temp = gShopSelectedCard.sellPrice;
  unsigned long long temp2;
  u32 r0 = 0;
  u8 i;
  u16* ptr;

  if (DoesNotExceedMoneyLimit(temp) == 1)
    temp2 = gMoney + temp;
  else
    temp2 = 9999999999999;
  ConvertU64ToDigitBuffer(temp2, DIGIT_FLAG_NONE);


  ptr = ((struct Sbb*)&gBgVram)->sbb14[4] + 27;
  for (i = 0; i < 16 && gDigitBufferU64[18 - i] != DIGIT_TERMINATOR; i++) {
    *ptr &= 0xF000;
    *ptr |= gDigitBufferU64[18 - i] + 0x195;
    ptr--;
  }
  if (r0 == 1) {
    *ptr &= 0xF000;
    *ptr-- |= 0x181;
    i++;
  }

  *ptr-- &= 0xF000;
  *ptr &= 0xF000;
  *ptr-- |= 0x188;
  *ptr &= 0xF000;
  *ptr-- |= 0x187;
  *ptr &= 0xF000;
  *ptr-- |= 0x186;
  *ptr &= 0xF000;
  *ptr-- |= 0x185;
  *ptr &= 0xF000;
  *ptr-- |= 0x184;
  *ptr &= 0xF000;
  *ptr-- |= 0x183;

  for (i += 7; i < 21; i++)
    *ptr-- &= 0xF000;
}

static void LoadShopInfoPanelGfx (void) {
  u8 i;
  u16 r7;

  gBG1VOFS = 3;
  gBG1HOFS = 0;
  CopyStarTile(((struct Cbb*)&gBgVram)->cbb3 + 0x3400);
  CopySwordTile(((struct Cbb*)&gBgVram)->cbb3 + 0x3420);
  CopyShieldTile(((struct Cbb*)&gBgVram)->cbb3 + 0x3440);
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x2780, gCardShopTextTilesF, 0x801); // Cost
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x2800, gCardShopTextTilesE, 0x801);
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x2B00, gCardShopTextTilesD, 0x901);
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x3000, gCardShopTextTilesC, 0x801);
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x32A0, gCardShopTextTilesB, 0x1801);
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x3460, gCardShopTextTilesA, 0x801);

  for (i = 0; i < 20; i++)
    CpuCopy16(gCardShopBgRowsB[i], gBgVram.sbb1F[i], 60);

  r7 = GetTileFromTileMapBuffer(0, 0, 0xF800);
  for (i = 0; i < 6; i++)
    SetTileInTileMapBuffer(i + 24, 1, 0xF800, (i + 419) | r7);

  r7 = GetTileFromTileMapBuffer(20, 18, 0xF800) & 0xFC00;
  for (i = 0; i < 2; i++) {
    SetTileInTileMapBuffer(i + 20, 18, 0xF800, (gTrunkTileIndexTable[i] + 425) | r7);
    SetTileInTileMapBuffer(i + 20, 19, 0xF800, (gTrunkTileIndexTable[i] + 427) | r7);
  }

  r7 = GetTileFromTileMapBuffer(22, 18, 0xF800) & 0xFC00;
  for (i = 0; i < 2; i++) {
    SetTileInTileMapBuffer(i + 22, 18, 0xF800, (gTrunkTileIndexTable[i] + 429) | r7);
    SetTileInTileMapBuffer(i + 22, 19, 0xF800, (gTrunkTileIndexTable[i] + 431) | r7);
  }

  CopyCardIconPalette(&gPaletteBuffer[0xA0]);
  DrawShopMoney();
  DrawShopSortModeIndicator(sCardShop.currentSortMode);
}

void DrawShopMoney (void) {
  u16* ptr;
  u8 i;
  ConvertU64ToDigitBuffer(gMoney, DIGIT_FLAG_NONE);

  ptr = gBgVram.sbb1F[1] + 23;
  for (i = 0; i < 16 && gDigitBufferU64[18 - i] != DIGIT_TERMINATOR; i++) {
    *ptr &= 0xF000;
    *ptr |= gDigitBufferU64[18 - i] + 0x195;
    ptr--;
  }

  // cast to BgScData?
  *ptr-- &= 0xF000;
  *ptr &= 0xF000;
  *ptr-- |= 0x194;
  *ptr &= 0xF000;
  *ptr-- |= 0x193;
  *ptr &= 0xF000;
  *ptr-- |= 0x192;
  *ptr &= 0xF000;
  *ptr-- |= 0x191;
  *ptr &= 0xF000;
  *ptr-- |= 0x190;
  *ptr &= 0xF000;
  *ptr-- |= 0x18F;

  for (i += 7; i < 20; i++)
    *ptr-- &= 0xF000;
}

static void DrawShopBuyPrice (void) {
  u16* ptr = gBgVram.sbb1F[2] + 29;
  u8 i = 0;
  u8 j;

  if (gCardInfo.id != CARD_NONE) {
    *ptr &= 0xF000;
    *ptr-- |= 0x1A8;
    *ptr-- |= 0x1A7;
    *ptr-- |= 0x1A6;
    *ptr-- |= 0x1A5;
    *ptr-- |= 0x1A4;
    *ptr-- |= 0x1A3;

    i = 6;
    ConvertU64ToDigitBuffer(gShopSelectedCard.buyPrice, DIGIT_FLAG_NONE);
    for (j = 0; j < 16 && gDigitBufferU64[18 - j] != DIGIT_TERMINATOR; j++, i++) {
      *ptr &= 0xF000;
      *ptr |= gDigitBufferU64[18 - j] + 0x195;
      ptr--;
    }

    *ptr-- &= 0xF000;
    *ptr &= 0xF000;
    *ptr-- |= 0x18E;
    *ptr &= 0xF000;
    *ptr-- |= 0x18D;
    *ptr &= 0xF000;
    *ptr-- |= 0x18C;
    *ptr &= 0xF000;
    *ptr-- |= 0x18B;
    *ptr &= 0xF000;
    *ptr-- |= 0x18A;
    *ptr &= 0xF000;
    *ptr-- |= 0x189;
    i += 7;
  }

  for (; i < 23; i++)
    *ptr-- &= 0xF000;
}

static void DrawShopSellPrice (void) {
  u16* ptr = gBgVram.sbb1F[2] + 29;
  u8 i = 0;
  u8 j;

  if (gCardInfo.id != CARD_NONE) {
    *ptr &= 0xF000;
    *ptr-- |= 0x1A8;
    *ptr-- |= 0x1A7;
    *ptr-- |= 0x1A6;
    *ptr-- |= 0x1A5;
    *ptr-- |= 0x1A4;
    *ptr-- |= 0x1A3;

    i = 6;
    ConvertU64ToDigitBuffer(gShopSelectedCard.sellPrice, DIGIT_FLAG_NONE);
    for (j = 0; j < 16 && gDigitBufferU64[18 - j] != DIGIT_TERMINATOR; j++, i++) {
      *ptr &= 0xF000;
      *ptr |= gDigitBufferU64[18 - j] + 0x195;
      ptr--;
    }

    *ptr-- &= 0xF000;
    *ptr &= 0xF000;
    *ptr-- |= 0x14B;
    *ptr &= 0xF000;
    *ptr-- |= 0x14A;
    *ptr &= 0xF000;
    *ptr-- |= 0x149;
    *ptr &= 0xF000;
    *ptr-- |= 0x148;
    *ptr &= 0xF000;
    *ptr-- |= 0x147;
    *ptr &= 0xF000;
    *ptr-- |= 0x146;
    i += 7;
  }

  for (; i < 23; i++)
    *ptr-- &= 0xF000;
}

// print money left if player were to buy the currently selected card
static void DrawShopMoneyAfterBuy (void) {
  u32 r8;
  unsigned long long diff;
  u8 paletteBank;
  u16* ptr = gBgVram.sbb1F[3] + 29;
  u8 i = 0;
  u8 j;

  if (gCardInfo.id != CARD_NONE) {
    if (gShopSelectedCard.buyPrice > gMoney) {
      r8 = 1;
      paletteBank = 14; // red
      diff = gShopSelectedCard.buyPrice - gMoney;
    }
    else {
      r8 = 0;
      paletteBank = 13;
      diff = gMoney - gShopSelectedCard.buyPrice;
    }
    *ptr-- = paletteBank << 12 | 0x1A8;
    *ptr-- = paletteBank << 12 | 0x1A7;
    *ptr-- = paletteBank << 12 | 0x1A6;
    *ptr-- = paletteBank << 12 | 0x1A5;
    *ptr-- = paletteBank << 12 | 0x1A4;
    *ptr-- = paletteBank << 12 | 0x1A3;

    i += 6;
    ConvertU64ToDigitBuffer(diff, DIGIT_FLAG_NONE);
    for (j = 0; j < 16 && gDigitBufferU64[18 - j] != DIGIT_TERMINATOR; j++, i++) {
      *ptr = paletteBank << 12 | gDigitBufferU64[18 - j] + 0x195;
      ptr--;
    }

    if (r8 == 1) { // minus sign
      *ptr-- = paletteBank << 12 | 0x181;
      i++;
    }

    *ptr-- &= 0xF000;
    *ptr-- = paletteBank << 12 | 0x188;
    *ptr-- = paletteBank << 12 | 0x187;
    *ptr-- = paletteBank << 12 | 0x186;
    *ptr-- = paletteBank << 12 | 0x185;
    *ptr-- = paletteBank << 12 | 0x184;
    *ptr-- = paletteBank << 12 | 0x183;
    i += 7;
  }

  for (; i < 24; i++)
    *ptr-- &= 0xF000;
}

static void DrawShopMoneyAfterSell (void) {
  u32 r8 = 0;
  unsigned long long temp;
  u8 paletteBank;
  u16* ptr = gBgVram.sbb1F[3] + 29;
  u8 i = 0;
  u8 j;

  if (gCardInfo.id != CARD_NONE) {
    if (DoesNotExceedMoneyLimit(gShopSelectedCard.sellPrice) == 1)
      temp = gMoney + gShopSelectedCard.sellPrice;
    else
      temp = 9999999999999;

    *ptr = *ptr & 0xF000 | 0x1A8;
    *ptr-- |= 0x1A8;
    *ptr-- |= 0x1A7;
    *ptr-- |= 0x1A6;
    *ptr-- |= 0x1A5;
    *ptr-- |= 0x1A4;
    *ptr-- |= 0x1A3;

    i += 6;
    ConvertU64ToDigitBuffer(temp, DIGIT_FLAG_NONE);

    for (j = 0; j < 16 && gDigitBufferU64[18 - j] != DIGIT_TERMINATOR; j++, i++) {
      *ptr = *ptr & 0xF000;
      *ptr |= gDigitBufferU64[18 - j] + 0x195;
      ptr--;
    }

    // never set to 1, only initialized to 0
    if (r8 == 1) {
      *ptr = *ptr & 0xF000 | 0x181;
      ptr--;
      i++;
    }

    *ptr-- &= 0xF000;
    *ptr &= 0xF000;
    *ptr-- |= 0x188;
    *ptr &= 0xF000;
    *ptr-- |= 0x187;
    *ptr &= 0xF000;
    *ptr-- |= 0x186;
    *ptr &= 0xF000;
    *ptr-- |= 0x185;
    *ptr &= 0xF000;
    *ptr-- |= 0x184;
    *ptr &= 0xF000;
    *ptr-- |= 0x183;
    i += 7;
  }

  for (; i < 24; i++)
    *ptr-- &= 0xF000;
}

/*
static void DrawShopBuyPriceLeftAligned (void) {
  u16* ptr = gBgVram.sbb1F[19] + 1;
  u8 i = 0;

  if (gCardInfo.id != CARD_NONE) {
    ConvertU64ToDigitBuffer(gShopHoveredCard.buyPrice, DIGIT_FLAG_ALIGN_LEFT);
    for (i = 0; i < 16 && gDigitBufferU64[i] != DIGIT_TERMINATOR; i++) {
      *ptr = 0xFFFFD000 | gDigitBufferU64[i] + 0x195; // problematic part
      ptr++
    }
    *ptr++ = 0xD183;
    *ptr++ = 0xD184;
    i += 2;
  }
  for (; i < 18; i++)
    *ptr++ &= 0xF000;
}
*/

static void DrawShopBuyPriceLeftAligned (void) {
  u16 *ptr = (u16 *)0x20100C2;
  u8 i = 0;
  if (gCardInfo.id != 0) {
    ConvertU64ToDigitBuffer(gShopSelectedCard.buyPrice, DIGIT_FLAG_ALIGN_LEFT);
    for (; i < 16 && gDigitBufferU64[i] != DIGIT_TERMINATOR; i++)
      *ptr++ = (gDigitBufferU64[i] + 0x195) | -0x3000;
    *ptr++ = 0xD183;
    *ptr++ = 0xD184;
    i += 2;
  }
  for (; i < 18; i++)
    *ptr++ &= 0xF000;
}

static void DrawShopSellPriceLeftAligned (void) {
  u16 *ptr = (u16 *)0x20100C2;
  u8 i = 0;
  if (gCardInfo.id != 0) {
    ConvertU64ToDigitBuffer(gShopSelectedCard.sellPrice, DIGIT_FLAG_ALIGN_LEFT);
    while (i <= 15 && gDigitBufferU64[i] != DIGIT_TERMINATOR) {
      *ptr++ = -0x3000 | (gDigitBufferU64[i] + 0x195);
      i++;
    }
    *ptr++ = 0xD183;
    *ptr++ = 0xD184;
    i += 2;
  }
  for (; i < 18; i++)
    *ptr++ &= 0xF000;
}

static void DrawShopCardShopQty (void) {
  u16 *ptr = (u16 *)0x2010040;
  u8 i = 0;
  u8 j;
  if (gCardInfo.id != 0) {
    *ptr++ = 0xD152;
    *ptr++ = 0xD153;
    *ptr++ = 0xD154;
    *ptr++ = 0xD155;
    *ptr++ = 0xD156;
    *ptr++ = 0xD157;
    *ptr++ = 0xD182;
    i = 7;
    ConvertU16ToDigitBuffer(gShopTempCardQty[gCardInfo.id], DIGIT_FLAG_ALIGN_LEFT);
    j = 0;
    while (j <= 2 && gDigitBufferU16[j] != DIGIT_TERMINATOR) {
      *ptr++ = (gDigitBufferU16[j] + 0x195) | -0x3000;
      j++;
      i++;
    }
  }
  for (; i < 10; i++)
    *ptr++ &= 0xF000;
}

static void DrawShopCardAtkDef (void) {
  u16 *ptr = (u16 *)0x020100BA;
  u16 *ptr2;
  u8 i = 0;
  if (gCardInfo.atk != 0xFFFF) {
    ConvertU16ToDigitBuffer(gCardInfo.atk, DIGIT_FLAG_NONE);
    *ptr = (gDigitBufferU16[4] + 0x195) | -0x3000;
    ptr--;
    *ptr = (gDigitBufferU16[3] + 0x195) | -0x3000;
    ptr--;
    *ptr = (gDigitBufferU16[2] + 0x195) | -0x3000;
    ptr--;
    *ptr = (gDigitBufferU16[1] + 0x195) | -0x3000;
    ptr--;
    if (gDigitBufferU16[0] == DIGIT_TERMINATOR) {
      *ptr = 0xA1A1;
      ptr--;
      *ptr &= 0xF000;
      ptr--;
    } else {
      *ptr = (gDigitBufferU16[0] + 0x195) | -0x3000;
      ptr--;
      *ptr = 0xA1A1;
      ptr--;
    }
    i += 6;
  }
  ptr2 = (u16 *)0x020100FA;
  for (; i <= 5; i++) {
    *ptr &= 0xF000;
    ptr--;
  }
  /* The two do-while(0) wrappers below are load-bearing for register allocation. */
  do { ptr = ptr2; } while (0);
  i = 0;
  do {
    if (gCardInfo.def != 0xFFFF) {
      ConvertU16ToDigitBuffer(gCardInfo.def, DIGIT_FLAG_NONE);
      *ptr = (gDigitBufferU16[4] + 0x195) | -0x3000;
      ptr--;
      *ptr = (gDigitBufferU16[3] + 0x195) | -0x3000;
      ptr--;
      *ptr = (gDigitBufferU16[2] + 0x195) | -0x3000;
      ptr--;
      *ptr = (gDigitBufferU16[1] + 0x195) | -0x3000;
      ptr--;
      if (gDigitBufferU16[0] == DIGIT_TERMINATOR) {
        *ptr = 0xA1A2;
        ptr--;
        *ptr &= 0xF000;
        ptr--;
      } else {
        *ptr = (gDigitBufferU16[0] + 0x195) | -0x3000;
        ptr--;
        *ptr = 0xA1A2;
        ptr--;
      }
      i += 6;
    }
  } while (0);
  for (; i <= 5; i++) {
    *ptr &= 0xF000;
    ptr--;
  }
}

static void DrawShopCardLevel (void) {
  u16* ptr = gBgVram.sbb1F[17] + 20;
  if (!gCardInfo.level) {
    *ptr++ &= 0xF000;
    *ptr++ &= 0xF000;
    *ptr &= 0xF000;
  }
  else {
    ConvertU16ToDigitBuffer(gCardInfo.level, DIGIT_FLAG_ALIGN_LEFT);
    *ptr++ = 0xA1A0;
    *ptr &= 0xF000;
    *ptr++ |= gDigitBufferU16[0] + 0x195;
    *ptr &= 0xF000;
    *ptr |= gDigitBufferU16[1] + 0x195;
  }
}

static void DrawShopCardName (void) {
  u8 r4;
  u16 r5;
  u16 i;
  u8 buffer[32];

  CpuFill16(0, gBgVram.sbb1E[24] + 16, 0x1E0);

  r4 = 0;
  i = GetCurrentLanguageStringOffset(gCardInfo.name);
  r5 = 0;
  while (r5 < 15 && gCardInfo.name[i] && gCardInfo.name[i] != '$') {
    if (gCardInfo.name[i] > 127) {
      buffer[r4] = gCardInfo.name[i];
      r4++;
      i++;
    }
    buffer[r4] = gCardInfo.name[i];
    r4++;
    i++;
    r5++;
  }
  for (; r5 < 16; r4++, r5++)
    buffer[r4] = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.sbb1E[24] + 16, buffer, 0x801);
}

static void DrawShopCardId (void) {
  u16* ptr = gBgVram.sbb1F[19] + 1;
  u8 i;

  if (!gCardInfo.id) {
    for (i = 0; i < 4; i++) {
      *ptr = *ptr & 0xF000 | 0x19F;
      ptr++;
    }
  }
  else {
    ConvertU16ToDigitBuffer(gCardInfo.id, DIGIT_FLAG_ALIGN_LEFT);
    for (i = 0; i < 4; i++) {
      *ptr &= 0xF000;
      *ptr++ |= gDigitBufferU16[i] + 0x195;
    }
  }
}

static void DrawShopTrunkCardQty (void) {
  u16* ptr = gBgVram.sbb1F[17] + 10;
  u8 i = 0, j;

  if (gCardInfo.id != CARD_NONE) {
    *ptr &= 0xF000;
    *ptr++ |= 0x14C;
    *ptr &= 0xF000;
    *ptr++ |= 0x14D;
    *ptr &= 0xF000;
    *ptr++ |= 0x14E;
    *ptr &= 0xF000;
    *ptr++ |= 0x14F;
    *ptr &= 0xF000;
    *ptr++ |= 0x150;
    *ptr &= 0xF000;
    *ptr++ |= 0x151;
    *ptr &= 0xF000;
    *ptr++ |= 0x182;
    i = 7;
    ConvertU16ToDigitBuffer(gPlayerTempCardQty[gCardInfo.id], DIGIT_FLAG_ALIGN_LEFT);
    for (j = 0; j < 3 && gDigitBufferU16[j] != DIGIT_TERMINATOR; j++, i++) {
      *ptr &= 0xF000;
      *ptr++ |= gDigitBufferU16[j] + 0x195;
    }
  }
  for (; i < 10; i++)
    *ptr++ &= 0xF000;
}

static void DrawShopDeckCardQty (void) {
  u16* ptr = gBgVram.sbb1F[18] + 10;
  u8 i = 0, j;

  if (gCardInfo.id != CARD_NONE) {
    *ptr &= 0xF000;
    *ptr++ |= 0x140;
    *ptr &= 0xF000;
    *ptr++ |= 0x141;
    *ptr &= 0xF000;
    *ptr++ |= 0x142;
    *ptr &= 0xF000;
    *ptr++ |= 0x143;
    *ptr &= 0xF000;
    *ptr++ |= 0x144;
    *ptr &= 0xF000;
    *ptr++ |= 0x145;
    *ptr &= 0xF000;
    *ptr++ |= 0x182;
    i = 7;
    ConvertU16ToDigitBuffer(GetDeckCardQty(gCardInfo.id), DIGIT_FLAG_ALIGN_LEFT);
    for (j = 0; j < 3 && gDigitBufferU16[j] != DIGIT_TERMINATOR; j++, i++) {
      *ptr &= 0xF000;
      *ptr++ |= gDigitBufferU16[j] + 0x195;
    }
  }
  for (; i < 10; i++)
    *ptr++ &= 0xF000;
}

static void DrawShopCardCost (void) {
  u16* ptr = gBgVram.sbb1F[17] + 29;
  u8 i = 0;

  if (gCardInfo.id != CARD_NONE) {
    for (i = 0; i < 5 && gDigitBufferU16[5 - i] != DIGIT_TERMINATOR; i++) {
      ConvertU16ToDigitBuffer(gCardInfo.cost, DIGIT_FLAG_NONE);
      *ptr &= 0xF000;
      *ptr |= gDigitBufferU16[4 - i] + 0x195;
      ptr--;
    }
    for (; i < 4; i++)
      *ptr-- &= 0xF000;

    ptr++;
    *ptr &= 0xF000;
    *ptr-- |= 0x13F;
    *ptr &= 0xF000;
    *ptr-- |= 0x13E;
    *ptr &= 0xF000;
    *ptr-- |= 0x13D;
    *ptr &= 0xF000;
    *ptr |= 0x13C;

  }
  else
    for (; i < 7; i++)
      *ptr-- &= 0xF000;
}

static void LoadShopSpriteGfx (void) {
  u8 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  for (i = 0; i < 4; i++)
    CpuCopy16(gCardShopTileRowsB[i], gBgVram.cbb4 + i * 0x400, 0x80);

  CpuCopy16(gCardShopPaletteA, gPaletteBuffer + 256 + 128, 0x20);
  UpdateShopBoardCursorSpritePos();

  for (i = 0; i < 4; i++)
    CpuCopy16(gCardShopTileRowsA[i], gBgVram.cbb4 + 0x80 + i * 0x400, 0x80);
  UpdateShopBoardCursorBgSpritePos();

  for (i = 0; i < 2; i++)
    CpuCopy16(gCardShopTileRowsC[i], gBgVram.cbb4 + 0x100 + i * 0x400, 0x40);
  CpuCopy16(gCardShopPaletteB, gPaletteBuffer + 256 + 144, 0x20);

  for (i = 0; i < 2; i++)
    CpuCopy16(gCardShopTileRowsD[i], gBgVram.cbb4 + 0x900 + i * 0x400, 0x20);
  CpuCopy16(gCardShopPaletteC, gPaletteBuffer + 256 + 160, 0x20);
  UpdateShopScrollbarSpritePos();
}

static void UpdateShopBoardCursorSpritePos (void) {
  u32 *oam = (u32 *)gOamBuffer;
  oam[0] = ((gCardShopCursorXTable[sCardShop.cursorColumn] << 16) & 0x01FF0000)
         | (gCardShopCursorYTable[sCardShop.cursorRow] & 0xFF)
         | 0x80000000;
  oam[1] = 0x8800;
  oam[2] = (((gCardShopCursorXTable[sCardShop.cursorColumn] + 0x1E) << 16) & 0x01FF0000)
         | (gCardShopCursorYTable[sCardShop.cursorRow] & 0xFF)
         | 0x90000000;
  oam[3] = 0x8800;
  oam[4] = ((gCardShopCursorXTable[sCardShop.cursorColumn] << 16) & 0x01FF0000)
         | ((gCardShopCursorYTable[sCardShop.cursorRow] + 0x1E) & 0xFF)
         | 0xA0000000;
  oam[5] = 0x8800;
  oam[6] = (((gCardShopCursorXTable[sCardShop.cursorColumn] + 0x1E) << 16) & 0x01FF0000)
         | ((gCardShopCursorYTable[sCardShop.cursorRow] + 0x1E) & 0xFF)
         | 0xB0000000;
  oam[7] = 0x8800;
}

// bg effect of all non-selected cards in shop grid
static void SetBgDimEffectLow (void) {
  gBLDCNT = 0xCC;
  gBLDALPHA = 0;
  gBLDY = 4;
}

// bg effect of comfirm/sort-mode shop menus
static void SetBgDimEffectMed (void) {
  gBLDCNT = 0xDC;
  gBLDALPHA = 0;
  gBLDY = 8;
}

static void CopyConfirmBuyMenuString (void) {
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x1000, gCardShopTextTilesI, 0x901);
}

static void CopyConfirmSellMenuString (void) {
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x1000, gCbb3TileIds, 0x901);
}

static void HideConfirmBuySellMenuCursorSprite (void) {
  gOamBuffer[20] = 0xA0;
  gOamBuffer[21] = 0xF0;
  gOamBuffer[22] = 0xC00;
  gOamBuffer[23] = 0;
}

void RestoreConfirmSellMenu (void) {
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x1000, gCbb3TileIds, 0x901);
  UpdateConfirmBuyMenuCursorSpritePos();
  UpdateConfirmBuyMenuCursorBgSpritePos();
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock2();
  LoadCharblock3();
  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(20);
  REG_DISPCNT |= DISPCNT_BG0_ON;
}


static void DrawShopSortModeIndicator (u8 arg0) {
  u16* ptr = gBgVram.sbb1F[1] + 2;
  *ptr = *ptr & 0xF000 | (arg0 << 2) + 344;
  ptr++;
  *ptr = *ptr & 0xF000 | (arg0 << 2) + 345;
  ptr = gBgVram.sbb1F[2] + 2;
  *ptr = *ptr & 0xF000 | (arg0 << 2) + 346;
  ptr++;
  *ptr = *ptr & 0xF000 | (arg0 << 2) + 347;
}

static void DrawSelectedCardInfoInBuyShop (u16 cardId) {
  SetCardInfo(cardId);
  DrawShopCardId();
  DrawShopCardName();
  CopySelectedCardAttributeAndTypeIcons();
  DrawShopCardLevel();
  DrawShopCardAtkDef();
  DrawShopCardShopQty();
  DrawShopTrunkCardQty();
  DrawShopBuyPrice();
  DrawShopMoneyAfterBuy();
  DrawShopDeckCardQty();
  DrawShopCardCost();
}

void DrawSelectedCardInfoInSellShop (u16 cardId) {
  SetCardInfo(cardId);
  DrawShopCardId();
  DrawShopCardName();
  CopySelectedCardAttributeAndTypeIcons();
  DrawShopCardLevel();
  DrawShopCardAtkDef();
  DrawShopCardShopQty();
  DrawShopTrunkCardQty();
  DrawShopSellPrice();
  DrawShopMoneyAfterSell();
  DrawShopDeckCardQty();
  DrawShopCardCost();
}

static void CopySelectedCardAttributeAndTypeIcons (void) {
  CopyAttributeIconTiles(gCardInfo.attribute, ((struct Cbb*)&gBgVram)->cbb3 + 0x35A0);
  CopyAttributeIconPal(gCardInfo.attribute, gPaletteBuffer + 0xC0);
  CopyTypeIconTiles(gCardInfo.type, ((struct Cbb*)&gBgVram)->cbb3 + 0x3520);
  CopyTypeIconPal(gCardInfo.type, gPaletteBuffer + 0xB0);
}

static void LoadShopBoardGfx (void) {
  u8 i;
  UpdateShopBg2ScrollOffset();
  CpuFill16(0, gBgVram.cbb0, 64);
  DrawAllShopBoardRows();
  CopyMiniCardPalette(gPaletteBuffer);
  gPaletteBuffer[0] = 0;
  for (i = 0; i < 36; i++)
    CpuCopy16(gCardShopBgRowsA[i], gBgVram.cbb0 + 0x12 * 0x800 + i * 64, 60);
}

static void DrawAllShopBoardRows (void) {
  u8 i;
  for (i = 0; i < 5; i++)
    DrawShopBoardRow(i);
}

void DrawShopBoardRow (int arg0) {
  u8 i;
  u8 r7 = GetShopPhysicalBoardRow((u8)arg0);
  u8* r5 = &gBgVram.cbb0[0x40 + r7 * 0x1C00];

#if MOD_SHOP_PACKS
  if (gShopPackView) {
    DrawPackRow(arg0);
    return;
  }
#endif
  for (i = 0; i < 7; r5 += 0x400, i++) {
    u16 cardId = sCardShop.boardCards[r7][i];
    if (cardId == CARD_NONE)
      CpuCopy16(gCardShopRawBlock, r5, 0x400);
    else {
      CopyShopMiniCardTiles(r5, cardId);
      CopyNumTributesTile(r5, cardId);
      CopyAttributeIconTile(r5, cardId);
      CopyShopCardAtkTiles(r5, cardId);
      CopyShopCardDefTiles(r5, cardId);
    }
  }
}
// almost same as CopyFieldMiniCardAttributeIconTile
static void CopyAttributeIconTile (u8* arg0, u16 cardId) {
  arg0 += 0xC0;
  SetCardInfo(cardId);
  if (gCardInfo.attribute != ATTRIBUTE_NONE)
    CpuCopy16(gMiniIconAttributeTiles[gCardInfo.attribute], arg0, 64);
}

//almost same as CopyFieldMiniCardNumTributesTile
static void CopyNumTributesTile (u8* arg0, u16 cardId) {
  u8 numTributes = GetNumRequiredTributes(cardId);
  if (numTributes)
    CpuCopy16(gTributeTileGfx[numTributes], arg0, 64);
}

//same as CopyMiniCardAtkOverlayTiles except for arg0 + 0x200, and stat mod
static void CopyShopCardAtkTiles (u8* arg0, u16 cardId) {
  SetCardInfo(cardId);
  if (gCardInfo.spellEffect != 2)
    return;
  if (gCardInfo.atk / 100 > 99)
    ConvertU16ToDigitBuffer(99, DIGIT_FLAG_NONE);
  else
    ConvertU16ToDigitBuffer(gCardInfo.atk / 100, DIGIT_FLAG_NONE);
  arg0 += 0x200;
  CpuCopy16(gAtkDigitTileGfx[gDigitBufferU16[3]], arg0, 0x40);
  arg0 += 0x40;
  CpuCopy16(gDigitTileGfxB[gDigitBufferU16[4]], arg0, 0x40);
}

static void CopyShopCardDefTiles (u8* arg0, u16 cardId) {
  SetCardInfo(cardId);
  if (gCardInfo.spellEffect != 2)
    return;
  if (gCardInfo.def / 100 > 99)
    ConvertU16ToDigitBuffer(99, DIGIT_FLAG_NONE);
  else
    ConvertU16ToDigitBuffer(gCardInfo.def / 100, DIGIT_FLAG_NONE);
  arg0 += 0x280;
  CpuCopy16(gDigitTileGfx[gDigitBufferU16[3]], arg0, 0x40);
  arg0 += 0x40;
  CpuCopy16(gDigitTileGfxAlt[gDigitBufferU16[4]], arg0, 0x40);
}

static void UpdateShopBg2ScrollOffset (void) {
  gBG2VOFS = sCardShop.scrollPhase * 32;
  gBG2HOFS = 0;
}

static void LoadShopBg3TilemapAndTileset (void) {
  u8 i;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LZ77UnCompWram(gCardShopLzTiles, ((struct Cbb*)&gBgVram)->cbb3);
  CpuCopy16(gCardShopPaletteD, gPaletteBuffer + 0xD0, 0x60);
  for (i = 0; i < 20; i++)
    CpuCopy16(gCardShopSbbRowsB[i], ((struct Sbb*)&gBgVram)->sbb17[i], 60);
}

static void UpdateShopBoardCursorBgSpritePos (void) {
  u32* oam = (u32*)gOamBuffer + 8;
  u32 r1 = gCardShopOamXTable[sCardShop.cursorColumn] << 16;
  r1 &= 0x01FF0000;
  r1 |= gCardShopRowOffsets[sCardShop.cursorRow][0];
  r1 |= 0x80000800;
  oam[0] = r1;
  oam[1] = 0x804;
}

static void UpdateConfirmBuyMenuCursorSpritePos (void) {
  u32* oam = (u32*)gOamBuffer + 10;
  u32 r1 = gCardShopMenuTileB[sCardShop.selectedMenuOption] << 16;
  r1 &= 0x01FF0000;
  r1 |= gCardShopMenuOffsetsB[sCardShop.selectedMenuOption][0];
  r1 |= 0x40000000;
  oam[0] = r1;
  oam[1] = 0x9408;
}

static void UpdateConfirmBuyMenuCursorBgSpritePos (void) {
  u32* oam = (u32*)gOamBuffer + 8;
  u32 r1 = gCardShopMenuTileB[sCardShop.selectedMenuOption] << 16;
  r1 &= 0x01FF0000;
  r1 |= gCardShopMenuOffsetsB[sCardShop.selectedMenuOption][0];
  r1 |= 0x40000800;
  oam[0] = r1;
  oam[1] = 0x408;
}

static void UpdateConfirmBuySellMenuCursorSpritePos (void) {
  u32* oam = (u32*)gOamBuffer + 10;
  u32 r1 = gCardShopMenuTileA[sCardShop.selectedMenuOption] << 16;
  r1 &= 0x01FF0000;
  r1 |= gCardShopMenuOffsets[sCardShop.selectedMenuOption][0];
  r1 |= 0x40000000;
  oam[0] = r1;
  oam[1] = 0x9408;
}

static void UpdateConfirmBuySellMenuCursorBgSpritePos (void) {
  u32* oam = (u32*)gOamBuffer + 8;
  u32 r1 = gCardShopMenuTileA[sCardShop.selectedMenuOption] << 16;
  r1 &= 0x01FF0000;
  r1 |= gCardShopMenuOffsets[sCardShop.selectedMenuOption][0];
  r1 |= 0x40000800;
  oam[0] = r1;
  oam[1] = 0x408;
}

// see this for oam access clues
static void UpdateShopScrollbarSpritePos (void) {
  u32* oam;
  u8 r0 = SafeRowWrapAround(sCardShop.firstVisibleRow + sCardShop.cursorRow) * 127 / sCardShop.numRows + 1;
  oam = (u32*)gOamBuffer + 12;
  oam[0] = r0 | 0x8000;
  oam[1] = 0xAC48;
}

static void CopyShopSortSelectMenuString (void) {
  CopyStringTilesToVRAMBuffer(((struct Cbb*)&gBgVram)->cbb3 + 0x1000, gCardShopTextTilesH, 0x901);
}

static void OpenSortSelectMenuInBuyShop (void) {
  unsigned keepProcessing;
  sCardShop.selectedMenuOption = sCardShop.currentSortMode;
  SetBgDimEffectMed();
  CopyShopSortSelectMenuString();
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  UploadShopSortSelectMenuGfxToVram();
  SetVBlankCallback(EnableShopSortSelectBg0VBlankCallback);
  WaitForVBlank();
  PlayMusic(SFX_SELECT);
  keepProcessing = 1;
  while (keepProcessing) {
    switch (ProcessInput()) {
      case REPEAT_DPAD_UP:
        MoveUpInBuyShopSortModeMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_DOWN:
        MoveDownInBuyShopSortModeMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_LEFT:
        MoveLeftInBuyShopSortModeMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case REPEAT_DPAD_RIGHT:
        MoveRightInBuyShopSortModeMenu();
        PlayMusic(SFX_MOVE_CURSOR);
        break;
      case NEW_A_BUTTON:
        if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT) {
          CancelBuyShopSortModeMenu();
          PlayMusic(SFX_SELECT);
        }
        else {
          sCardShop.currentSortMode = sCardShop.selectedMenuOption;
          SelectSortModeInBuyShop();
        }
        return;
      case NEW_B_BUTTON:
      case NEW_START_BUTTON:
        CancelBuyShopSortModeMenu();
        PlayMusic(SFX_CANCEL);
        return;
      default:
        WaitForVBlank();
        break;
    }
  }
}

static void SelectSortModeInBuyShop (void) {
  unsigned short cardId;
  sCardShop.currentSortMode = sCardShop.selectedMenuOption;
  ApplyBuyShopSortMode(sCardShop.currentSortMode);
  UpdateShopBoardRowPointers();
  RefreshAllRowsInBuyShop();

  cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];
  gShopSelectedCard.cardId = cardId;
  gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
  ScalePriceToQty();
  PlayMusic(SFX_SELECT);
  SetBgDimEffectLow();
  DrawShopSortModeIndicator(sCardShop.currentSortMode);
  DrawSelectedCardInfoInBuyShop(cardId);
  DrawAllShopBoardRows();
  UpdateShopBg2ScrollOffset();
  UpdateShopScrollbarSpritePos();
  UpdateShopBoardCursorBgSpritePos();
  HideConfirmBuySellMenuCursorSprite();
  SetVBlankCallback(DisableShopSortSelectBg0AfterSelectVBlankCallback);
  WaitForVBlank();
  UploadAllShopBoardRowsAndSortMenuToVram();
}

static void MoveUpInBuyShopSortModeMenu (void) {
  SetCursorToNextUpOptionInShopSortModeMenu();
  if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT)
    DrawShopSortModeIndicator(sCardShop.currentSortMode);
  else
    DrawShopSortModeIndicator(sCardShop.selectedMenuOption);
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  SetVBlankCallback(LoadShopOamInSortSelectVBlankCallback);
  WaitForVBlank();
  UploadShopSortSelectMenuTilemapToVram();
}

static void MoveDownInBuyShopSortModeMenu (void) {
  SetCursorToNextDownOptionInShopSortModeMenu();
  if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT)
    DrawShopSortModeIndicator(sCardShop.currentSortMode);
  else
    DrawShopSortModeIndicator(sCardShop.selectedMenuOption);
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  SetVBlankCallback(LoadShopOamInSortSelectVBlankCallback);
  WaitForVBlank();
  UploadShopSortSelectMenuTilemapToVram();
}

static void MoveLeftInBuyShopSortModeMenu (void) {
  SetCursorToNextLeftOptionInShopSortModeMenu();
  if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT)
    DrawShopSortModeIndicator(sCardShop.currentSortMode);
  else
    DrawShopSortModeIndicator(sCardShop.selectedMenuOption);
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  SetVBlankCallback(LoadShopOamInSortSelectVBlankCallback);
  WaitForVBlank();
  UploadShopSortSelectMenuTilemapToVram();
}

static void MoveRightInBuyShopSortModeMenu (void) {
  SetCursorToNextRightOptionInShopSortModeMenu();
  if (sCardShop.selectedMenuOption == SHOP_SORT_MODE_MENU_OPTION_EXIT)
    DrawShopSortModeIndicator(sCardShop.currentSortMode);
  else
    DrawShopSortModeIndicator(sCardShop.selectedMenuOption);
  UpdateConfirmBuySellMenuCursorSpritePos();
  UpdateConfirmBuySellMenuCursorBgSpritePos();
  SetVBlankCallback(LoadShopOamInSortSelectVBlankCallback);
  WaitForVBlank();
  UploadShopSortSelectMenuTilemapToVram();
}

static void CancelBuyShopSortModeMenu (void) {
  DrawShopSortModeIndicator(sCardShop.currentSortMode);
  UpdateShopBoardCursorBgSpritePos();
  SetBgDimEffectLow();
  HideConfirmBuySellMenuCursorSprite();
  SetVBlankCallback(DisableShopSortSelectBg0AfterCancelVBlankCallback);
  WaitForVBlank();
  UploadShopTilemapAfterSortCancelToVram();
}

static void SetupShopMainDisplayVBlankCallback (void) {
  DisableDisplay();
  REG_BG1CNT = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(31);
  REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_256COLOR | BGCNT_SCREENBASE(18) | BGCNT_TXT256x512;
  REG_BG3CNT = 0x170F;
  REG_WINOUT = 0x1C3F;
  LoadBgOffsets();
  LoadBlendingRegs();
}

static void LoadShopOamAfterInitVBlankCallback (void) {
  LoadOam();
}

static void LoadShopOamAfterDetailsVBlankCallback (void) {
  LoadOam();
}

//unused?
static void LoadShopOamUnusedVBlankCallback (void) {
  LoadOam();
}

static void LoadShopOamAfterCursorMoveVBlankCallback (void) {
  LoadOam();
}

static void LoadShopOamAfterScrollVBlankCallback (void) {
  LoadOam();
}

void EnableConfirmBuySellBg0VBlankCallback (void) {
  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(20);
  REG_DISPCNT |= DISPCNT_BG0_ON;
  LoadOam();
  LoadBlendingRegs();
}

static void DisableConfirmBuySellBg0VBlankCallback (void) {
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  LoadOam();
  LoadBlendingRegs();
}

static void EnableShopSortSelectBg0VBlankCallback (void) {
  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(21);
  REG_DISPCNT |= DISPCNT_BG0_ON;
  LoadOam();
  LoadBlendingRegs();
}

static void LoadShopOamInSortSelectVBlankCallback (void) {
  LoadOam();
}

static void DisableShopSortSelectBg0AfterSelectVBlankCallback (void) {
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  LoadOam();
  LoadBlendingRegs();
}

static void DisableShopSortSelectBg0AfterCancelVBlankCallback (void) {
  REG_DISPCNT &= ~DISPCNT_BG0_ON;
  LoadOam();
  LoadBlendingRegs();
}

static void EmptyFunc_803075C (void) {
}

static void LoadShopMainScreenGfx (void) {
  LoadVRAM();
  LoadPalettes();
  LoadBlendingRegs();
  LoadBgOffsets();
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_OBJWIN_ON;
}

static void RestoreShopMainScreenGfx (void) {
  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_16COLOR | BGCNT_SCREENBASE(20);
  LoadVRAM();
  LoadPalettes();
  LoadBlendingRegs();
  LoadBgOffsets();
  REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_OBJWIN_ON;
}

static void UploadShopPaletteAndTilemapToVram (void) {
  CpuCopy16(gPaletteBuffer + 0xB0, (u16*)(PLTT + 0x160), 0x40);
  CpuCopy16(gBgVram.cbb0 + 0xF520, (u8*)(BG_VRAM + 0xF520), 0x1C00);
}

static void UploadShopBoardRowToVram (int arg0) {
  u8 arg0_u8 = arg0;
  u32 r1 = arg0_u8 * 0x1C00;
  CpuCopy16(gBgVram.cbb0 + 0x40 + r1, (u8*)BG_VRAM + 0x40 + r1, 0x1C00);
  CpuCopy16(gPaletteBuffer + 0xB0, (u16*)PLTT + 0xB0, 0x40);
  CpuCopy16(gBgVram.cbb0 + 0xF520, (u8*)BG_VRAM + 0xF520, 0x1C00);
  LoadBgOffsets();
}

static void UploadShopBoardRowAfterDownMoveToVram (int arg0) {
  u8 arg0_u8 = arg0;
  u32 r1;
  LoadBgOffsets();
  r1 = arg0_u8 * 0x1C00;
  CpuCopy16(gBgVram.cbb0 + 0x40 + r1, (u8*)BG_VRAM + 0x40 + r1, 0x1C00);
  CpuCopy16(gPaletteBuffer + 0xB0, (u16*)PLTT + 0xB0, 0x40);
  CpuCopy16(gBgVram.cbb0 + 0xF520, (u8*)BG_VRAM + 0xF520, 0x1C00);
}

static void UploadAllShopBoardRowsToVram (void) {
  LoadBgOffsets();
  CpuCopy16(gBgVram.cbb0 + 0x7040, (u8*)BG_VRAM + 0x7040, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0x40, (u8*)BG_VRAM + 0x40, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0x1C40, (u8*)BG_VRAM + 0x1C40, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0x3840, (u8*)BG_VRAM + 0x3840, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0x5440, (u8*)BG_VRAM + 0x5440, 0x1C00);
  CpuCopy16(gPaletteBuffer + 0xB0, (u16*)PLTT + 0xB0, 0x40);
  CpuCopy16(gBgVram.cbb0 + 0xF520, (u8*)BG_VRAM + 0xF520, 0x1C00);
}

static void UploadShopConfirmMenuGfxToVram (void) {
  CpuCopy16(gBgVram.cbb0 + 0xD000, (u8*)BG_VRAM + 0xD000, 0x1000);
  CpuCopy16(gBgVram.cbb0 + 0xA000, (u8*)BG_VRAM + 0xA000, 0x800);
}

void UploadShopBoardRowAndConfirmMenuToVram (int arg0) {
  u8 arg0_u8 = arg0;
  u32 r1 = arg0_u8 * 0x1C00;
  CpuCopy16(gBgVram.cbb0 + 0x40 + r1, (u8*)BG_VRAM + 0x40 + r1, 0x1C00);
  CpuCopy16(gPaletteBuffer + 0xB0, (u16*)PLTT + 0xB0, 0x40);
  CpuCopy16(gBgVram.cbb0 + 0xF520, (u8*)BG_VRAM + 0xF520, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0xA000, (u8*)BG_VRAM + 0xA000, 0x800);
}

static void UploadShopSortSelectMenuGfxToVram (void) {
  CpuCopy16(gBgVram.cbb0 + 0xD000, (u8*)BG_VRAM + 0xD000, 0x1800);
  CpuCopy16(gBgVram.cbb0 + 0xA800, (u8*)BG_VRAM + 0xA800, 0x800);
}

static void UploadShopSortSelectMenuTilemapToVram (void) {
  CpuCopy16(gBgVram.cbb0 + 0xA800, (u8*)BG_VRAM + 0xA800, 0x800);
  CpuCopy16(gBgVram.cbb0 + 0xF520, (u8*)BG_VRAM + 0xF520, 0x1C00);
}

static void UploadAllShopBoardRowsAndSortMenuToVram (void) {
  LoadBgOffsets();
  CpuCopy16(gBgVram.cbb0 + 0x7040, (u8*)BG_VRAM + 0x7040, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0x40, (u8*)BG_VRAM + 0x40, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0x1C40, (u8*)BG_VRAM + 0x1C40, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0x3840, (u8*)BG_VRAM + 0x3840, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0x5440, (u8*)BG_VRAM + 0x5440, 0x1C00);
  CpuCopy16(gPaletteBuffer + 0xB0, (u16*)PLTT + 0xB0, 0x40);
  CpuCopy16(gBgVram.cbb0 + 0xF520, (u8*)BG_VRAM + 0xF520, 0x1C00);
  CpuCopy16(gBgVram.cbb0 + 0xA800, (u8*)BG_VRAM + 0xA800, 0x800);
}

static void UploadShopTilemapAfterSortCancelToVram (void) {
  CpuCopy16(gBgVram.cbb0 + 0xF520, (u8*)BG_VRAM + 0xF520, 0x1C00);
}
