/* The buy shop's pack view (old mods' shop card packs), included by
 * src/card_shop.c. R swaps the single cards for packs; A buys one, adds five
 * random cards from it to the trunk and shows them.
 *
 * A pack is two board rows tall, so the view is its own short, wrapping board. */
#define PACK_ROWS          3
#define PACK_LIST_ROWS     (PACK_ROWS * 2)
#define PACK_HALF_BYTES    0x400
#define PACK_PULLS         5
#define PACK_DECK_SIZE     40
#define PACK_ERROR_SOUND   0x39

#include "pack_shop.h"

static void DrawShopBuyPrice(void);
static void DrawShopMoneyAfterBuy(void);
static void AddCardQtyToPlayerInShop(u16 cardId, u8 qty);
u16 RandRangeU16(u16 min, u16 max);
extern u16 gPressedButtons;
void DeckMenuMainReadOnly(void);
void InitDeckData(void);
void InitTrunkData(void);
void ClearGraphicsBuffers(void);
void LoadVRAM(void);
void DisableDisplay(void);

extern u8 gShopPackView;
extern u8 gShopPackStock[];
/* Where the single-card view was. */
extern struct {
  s16 firstVisibleRow;
  s8 cursorColumn;
  s8 cursorRow;
} gShopPackSavedCursor;

static s16 PackListRow(s16 row) {
  return SafeRowWrapAround(sCardShop.firstVisibleRow + row);
}

static u32 SelectedPack(void) {
  return PackListRow(sCardShop.cursorRow) / 2 * SHOP_BOARD_NUM_COLS
       + sCardShop.cursorColumn;
}

static void DrawPackRow(int displayRow) {
  u8 *dest = &gBgVram.cbb0[0x40 + (u8)GetShopPhysicalBoardRow((u8)displayRow) * 0x1C00];
  s16 listRow = PackListRow((u8)displayRow);
  u32 column;

  for (column = 0; column < SHOP_BOARD_NUM_COLS; column++, dest += PACK_HALF_BYTES) {
    u32 pack = listRow / 2 * SHOP_BOARD_NUM_COLS + column;

    if (pack < NUM_CARD_PACKS)
      CpuCopy16(gCardPacks[pack].art + (listRow & 1) * PACK_HALF_BYTES, dest, PACK_HALF_BYTES);
    else
      CpuCopy16(gCardShopRawBlock, dest, PACK_HALF_BYTES);
  }
}

/* "Domino" after the money, which the panel's tilemap does not include. */
static void DrawMoneySuffix(void) {
  u32 i;

  for (i = 0; i < 6; i++)
    gBgVram.sbb1F[1][24 + i] = 0xD000 | (0x1A3 + i);
}

/* The top panel: money, price, money left and stock; the pack's name below. */
static void DrawPackInfo(void) {
  u32 pack = SelectedPack();
  u16 *ptr;
  u8 buffer[16];
  u32 length;
  u32 i;
  u32 j;

  for (i = 0; i < 4; i++)
    CpuCopy16(gCardShopBgRowsB[i], gBgVram.sbb1F[i], 60);
  for (i = 17; i < 20; i++)
    for (j = 0; j < 30; j++)
      gBgVram.sbb1F[i][j] = 0xD000;
  gBgVram.sbb1F[1][2] = 0xD000;
  gBgVram.sbb1F[1][3] = 0xD000;
  gBgVram.sbb1F[2][2] = 0xD000;
  gBgVram.sbb1F[2][3] = 0xD000;
  CpuFill16(0, gBgVram.sbb1E[24] + 16, 0x1E0);
  CpuFill16(0, ((struct Cbb *)&gBgVram)->cbb3 + 0x3520, 0x100);

  if (pack >= NUM_CARD_PACKS) {
    DrawShopMoney();
    return;
  }

  gShopSelectedCard.buyPrice = gCardPacks[pack].price;
  SetCardInfo(1); /* the price rows are only drawn for a real card */
  DrawShopMoney();
  DrawMoneySuffix();
  DrawShopBuyPrice();
  DrawShopMoneyAfterBuy();

  /* "Shop/<stock>", after the money so clearing it cannot erase this. */
  ptr = &gBgVram.sbb1F[1][1];
  for (i = 0; i < 6; i++)
    *ptr++ = 0xD152 + i;
  *ptr++ = 0xD182;
  ConvertU16ToDigitBuffer(gShopPackStock[pack], DIGIT_FLAG_ALIGN_LEFT);
  for (j = 0; j < 3 && gDigitBufferU16[j] != DIGIT_TERMINATOR; j++)
    *ptr++ = 0xD000 | (gDigitBufferU16[j] + 0x195);

  for (length = 0; length < 15 && gCardPacks[pack].name[length]; length++)
    buffer[length] = gCardPacks[pack].name[length];
  for (i = length; i < 16; i++)
    buffer[i] = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.sbb1E[24] + 16, buffer, 0x801);
  for (i = 0; i < length; i++)
    gBgVram.sbb1F[19][(30 - length) / 2 + i] = 0xD000 | (0x1B1 + i);
}

/* The cursor's corners and the undimmed window behind it, both two rows tall. */
static void UpdatePackCursorSprites(void) {
  u32 *oam = (u32 *)gOamBuffer;
  u32 x = gCardShopCursorXTable[sCardShop.cursorColumn];
  u32 top = gCardShopCursorYTable[sCardShop.cursorRow] & 0xFF;
  u32 bottom = (gCardShopCursorYTable[sCardShop.cursorRow + 1] + 0x1E) & 0xFF;
  u32 windowX = gCardShopOamXTable[sCardShop.cursorColumn];
  u32 windowY = gCardShopRowOffsets[sCardShop.cursorRow][0];

  oam[0] = ((x << 16) & 0x01FF0000) | top | 0x80000000;
  oam[2] = (((x + 0x1E) << 16) & 0x01FF0000) | top | 0x90000000;
  oam[4] = ((x << 16) & 0x01FF0000) | bottom | 0xA0000000;
  oam[6] = (((x + 0x1E) << 16) & 0x01FF0000) | bottom | 0xB0000000;
  oam[1] = oam[3] = oam[5] = oam[7] = 0x8800;

  oam[8] = ((windowX << 16) & 0x01FF0000) | windowY | 0x80000800;
  oam[10] = ((windowX << 16) & 0x01FF0000) | ((windowY + 32) & 0xFF) | 0x80000800;
  oam[9] = oam[11] = 0x804;
}

static void RefreshPackScreen(void) {
  u32 i;

  for (i = 0; i < SHOP_BOARD_NUM_ROWS; i++)
    RefreshRowInBuyShop(i);
  DrawPackInfo();
  DrawAllShopBoardRows();
  UpdateShopBg2ScrollOffset();
  UpdatePackCursorSprites();
  UpdateShopScrollbarSpritePos();
  SetVBlankCallback(LoadShopOamAfterScrollVBlankCallback);
  WaitForVBlank();
  UploadAllShopBoardRowsToVram();
  REG_WINOUT = 0x1E3F; /* BG1 in the object window: the name shows over it */
}

static void TogglePackView(void) {
  gShopPackView ^= 1;
  if (gShopPackView) {
    gShopPackSavedCursor.firstVisibleRow = sCardShop.firstVisibleRow;
    gShopPackSavedCursor.cursorColumn = sCardShop.cursorColumn;
    gShopPackSavedCursor.cursorRow = sCardShop.cursorRow;
    sCardShop.numRows = PACK_LIST_ROWS;
    sCardShop.firstVisibleRow = PACK_LIST_ROWS - 1;
    sCardShop.cursorColumn = 0;
    sCardShop.cursorRow = 1;
    RefreshPackScreen();
  } else {
    u32 i;

    sCardShop.numRows = 115;
    sCardShop.firstVisibleRow = gShopPackSavedCursor.firstVisibleRow;
    sCardShop.cursorColumn = gShopPackSavedCursor.cursorColumn;
    sCardShop.cursorRow = gShopPackSavedCursor.cursorRow;
    gShopSelectedCard.cardId = *sCardShop.boardCardPtrs[1][0];
    REG_WINOUT = 0x1C3F;
    for (i = 0; i < SHOP_BOARD_NUM_ROWS; i++)
      RefreshRowInBuyShop(i);
    for (i = 0; i < 20; i++)
      CpuCopy16(gCardShopBgRowsB[i], gBgVram.sbb1F[i], 60);
    DrawShopSortModeIndicator(sCardShop.currentSortMode);
    DrawShopMoney();
    DrawMoneySuffix();
    {
      u16 cardId = *sCardShop.boardCardPtrs[sCardShop.cursorRow][sCardShop.cursorColumn];

      gShopSelectedCard.cardId = cardId;
      gShopSelectedCard.shopQty = gShopTempCardQty[cardId];
      ScalePriceToQty();
      DrawSelectedCardInfoInBuyShop(cardId);
    }
    DrawAllShopBoardRows();
    UpdateShopBg2ScrollOffset();
    UpdateShopBoardCursorSpritePos();
    UpdateShopBoardCursorBgSpritePos();
    ((u32 *)gOamBuffer)[10] = 0xA0;
    UpdateShopScrollbarSpritePos();
    SetVBlankCallback(LoadShopOamAfterScrollVBlankCallback);
    WaitForVBlank();
    UploadAllShopBoardRowsToVram();
  }
}

static void ShowShopScreen(void) {
  FadeToBlack();
  CopyShopBg0Tilemaps();
  LoadShopInfoPanelGfx();
  LoadShopBoardGfx();
  LoadShopBg3TilemapAndTileset();
  LoadShopSpriteGfx();
  UpdateShopBg2ScrollOffset();
  DrawPackInfo();
  UpdatePackCursorSprites();
  SetVBlankCallback(SetupShopMainDisplayVBlankCallback);
  WaitForVBlank();
  SetBgDimEffectLow();
  SetVBlankCallback(LoadShopOamAfterInitVBlankCallback);
  WaitForVBlank();
  LoadShopMainScreenGfx();
  REG_WINOUT = 0x1E3F;
}

/* The pulled cards on the deck screen, look but don't touch. */
static void ShowPulledCards(const u16 *cards) {
  u8 saved[sizeof(gDeckMenu)];
  u32 i;

  FadeToBlack();
  for (i = 0; i < sizeof(gDeckMenu); i++)
    saved[i] = ((u8 *)&gDeckMenu)[i];
  for (i = 0; i < PACK_DECK_SIZE; i++)
    gDeckMenu.cards[i] = i < PACK_PULLS ? cards[i] : CARD_NONE;
  InitDeckData();
  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  InitTrunkData();
  DisableDisplay();
  DeckMenuMainReadOnly();
  DisableDisplay();
  for (i = 0; i < sizeof(gDeckMenu); i++)
    ((u8 *)&gDeckMenu)[i] = saved[i];
  InitDeckData();
  ShowShopScreen();
}

static void TryBuyPack(void) {
  u32 pack = SelectedPack();
  u16 cards[PACK_PULLS];
  u32 i;

  if (pack >= NUM_CARD_PACKS || gShopPackStock[pack] == 0
      || CanAfford(gCardPacks[pack].price) != 1) {
    PlayMusic(PACK_ERROR_SOUND);
    WaitForVBlank();
    return;
  }
  for (i = 0; i < PACK_PULLS; i++) {
    cards[i] = gCardPacks[pack].cards[RandRangeU16(0, gCardPacks[pack].numCards - 1)];
    if (PlayerInShopHasSpaceForCardQty(cards[i], PACK_PULLS) != 1) {
      PlayMusic(PACK_ERROR_SOUND);
      WaitForVBlank();
      return;
    }
  }
  RemoveMoney(gCardPacks[pack].price);
  gShopPackStock[pack]--;
  for (i = 0; i < PACK_PULLS; i++)
    AddCardQtyToPlayerInShop(cards[i], 1);
  PlayMusic(SFX_SELECT);
  ShowPulledCards(cards);
}

static void InitPackShop(void) {
  u32 i;

  gShopPackView = 0;
  for (i = 0; i < NUM_CARD_PACKS; i++)
    gShopPackStock[i] = gCardPacks[i].stock;
}

/* Handles one frame of the buy shop while it concerns packs. */
static bool8 ProcessPackShop(int input) {
  if (gNewButtons & R_BUTTON
      && !(gPressedButtons & (DPAD_UP | DPAD_DOWN | DPAD_LEFT | DPAD_RIGHT))) {
    TogglePackView();
    PlayMusic(SFX_SELECT);
    WaitForVBlank();
    return TRUE;
  }
  if (!gShopPackView)
    return FALSE;

  switch (input) {
    case REPEAT_DPAD_UP:
    case REPEAT_DPAD_UP | REPEAT_R_BUTTON:
      MoveCursorUpInBuyShop();
      MoveCursorUpInBuyShop();
      break;
    case REPEAT_DPAD_DOWN:
    case REPEAT_DPAD_DOWN | REPEAT_R_BUTTON:
      MoveCursorDownInBuyShop();
      MoveCursorDownInBuyShop();
      break;
    case REPEAT_DPAD_LEFT:
      if (sCardShop.cursorColumn > 0)
        sCardShop.cursorColumn--;
      else
        sCardShop.cursorColumn = SHOP_BOARD_NUM_COLS - 1;
      break;
    case REPEAT_DPAD_RIGHT:
      if (sCardShop.cursorColumn < SHOP_BOARD_NUM_COLS - 1)
        sCardShop.cursorColumn++;
      else
        sCardShop.cursorColumn = 0;
      break;
    case NEW_A_BUTTON:
      TryBuyPack();
      return TRUE;
    case NEW_B_BUTTON:
      TogglePackView();
      PlayMusic(SFX_CANCEL);
      WaitForVBlank();
      return TRUE;
    default:
      WaitForVBlank();
      return TRUE;
  }
  PlayMusic(SFX_MOVE_CURSOR);
  RefreshPackScreen();
  return TRUE;
}
