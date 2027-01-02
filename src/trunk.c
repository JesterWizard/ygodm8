#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "ui_mods.h"

#if MOD_HIDE_UNOWNED_TRUNK
/* Cards with none in trunk or deck are hidden from the trunk list */
static unsigned short sTrunkVisibleCount = NUM_TRUE_CARDS;

static unsigned short TrunkListCount (void) {
  if (MOD_ON(HIDE_UNOWNED_TRUNK) && sTrunkVisibleCount != 0)
    return sTrunkVisibleCount;
  return NUM_TRUE_CARDS;
}

static void CompactTrunkListToOwned (void) {
  unsigned short read;
  unsigned short write;

  write = 0;
  for (read = 0; read < NUM_TRUE_CARDS; read++) {
    unsigned short cardId = gTrunkMenu.cards[read];
    if (gTotalCardQty[cardId] != 0)
      gTrunkMenu.cards[write++] = cardId;
  }
  sTrunkVisibleCount = write;
}
#define TRUNK_LIST_COUNT TrunkListCount()
#else
#define TRUNK_LIST_COUNT NUM_TRUE_CARDS
#endif

// Extra spaces used so that all languages (except Japanese) use the same tilemap?
static const unsigned char gStringTilesF[] = _(
  "{ENG}"
    "Details   "
    "Move to Deck        "
    "Return to Trunk     "
  "{FRE}"
    "Détails   "
    "Mettre dans le Deck "
    "Remettre dans coffre"
  "{GER}"
    "Details   "
    "In das Deck         "
    "Zurück zu Stamm     "
  "{ITA}"
    "Dettagli  "
    "Vai a Deck          "
    "Torna a Tronco      "
  "{SPA}"
    "Detalles  "
    "Mover a la Deck     "
    "Devolver al tronco  "
  "{JAP}"
    "ディテール     "
    "デッキへ送る　       "
    "かばんへもどす"
);

//static const unsigned char sFiller_809091F = 0; //TODO: 4byte align other strings?

static const unsigned char gStringTilesE[] = __(
  "{ENG}"
    "Reorder       "
    "No.   Name      "
    "ATK   DEF       "
    "Type  Summon    "
    "Qty.    Cost    "
    "Stars     "
    "Exit    Effect    "
  "{FRE}"
    "Réorganiser   "
    "N°    Nom       "
    "ATK   DEF       "
    "Type  Invoquer  "
    "Qté     Coût    "
    "Étoiles   "
    "Quitter Effect    "
  "{GER}"
    "Nachbestellen "
    "Nr.   Name      "
    "AGR   VTG       "
    "Typ   Rufen     "
    "Menge   Kosten  "
    "Sterne    "
    "Beenden Effect    "
  "{ITA}"
    "Riordina      "
    "N°    Nome      "
    "ATT   DIF       "
    "Tipo  Evoca     "
    "Quant.  Costo   "
    "Stelle    "
    "Esci    Effect    "
  "{SPA}"
    "Reorganizar   "
    "NúmeroNombre    "
    "ATAQUEDEFENDER  "
    "Tipo  Llamar    "
    "CantidadCoste   "
    "Estrellas "
    "Salir   Effect    "
  "{JAP}"
    "ならび順変こう"
    "番号" "名前"
    "攻げき力　" "守備力"
    "種族" "召喚魔族　"
    "枚数　" "コスト"
    "星"
    "もどる" "効果　"
);

static const unsigned char gSlashSymbolTiles[] = __("／");

//static const unsigned char sFiller_8090B97 = 0;

static const unsigned char gStringTilesD[] = __(
  "{ENG}"
    "No" "NM" "AT" "DF" "TY" "SU" "QT" "CS" "ST" "EF"
  "{FRE}"
    "N°" "NM" "AT" "DF" "TY" "IN" "QT" "CT" "ET" "EF"
  "{GER}"
    "Nr" "NM" "AG" "DF" "TY" "RF" "MG" "KS" "ST" "EF"
  "{ITA}"
    "N°" "NM" "AT" "DF" "TI" "EV" "QT" "CS" "ST" "EF"
  "{SPA}"
    "Nú" "NO" "AT" "DE" "TI" "LL" "CA" "CO" "ES" "EF"
  "{JAP}"
    "№" "名" "攻" "守" "族" "召" "枚" "コ" "星" "効"
);

static const unsigned char gStringTilesC[] = __(
  "{ENG}"
    "Cost "
  "{FRE}"
    "Coût "
  "{GER}"
    "Kost."
  "{ITA}"
    "Costo"
  "{SPA}"
    "Coste"
  "{JAP}"
    "コスト"
);

//static const unsigned char sFiller_8090C4D[3] = {0};

static const unsigned char gDigitStringsC[] = __("0123456789");

//TODO: use enums
static CONST_DATA unsigned char gNextUpOptionInTrunkSubmenu[] = {0, 0, 1};
static CONST_DATA unsigned char gNextDownOptionInTrunkSubmenu[] = {1, 2, 2};
static CONST_DATA unsigned char gRomData_004[] = {72, 88, 104}; //cursor y coords
static CONST_DATA unsigned char gRomData_005[] = {56, 56, 56}; //cursor x coords


//TODO: rename to TrunkMenuEtc... (TrunkMenuHandlePress?)
static void PressUpInTrunkMenu (void);
static void PressRUpInTrunkMenu (void);
static void PressDownInTrunkMenu (void);
static void PressRDownInTrunkMenu (void);
static void PressRightInTrunkMenu (void);
static void PressLeftInTrunkMenu (void);
static void PressBInTrunkMenu (void);
static void PressLInTrunkMenu (void);
static void PressSelectInTrunkMenu (void);
static void InitTrunkMenu (void);
static void Trunk_A_Submenu (void);
static void MoveCursorUpInTrunkSubmenu (void);
static void MoveCursorDownInTrunkSubmenu (void);
static void SelectDetailsInTrunkSubmenu (void);
static void SelectAddToDeckInTrunkSubmenu (void);
static void SelectRemoveFromDeckInTrunkSubmenu (void);
static void SetCursorOam (void);
void ClearCursorOam (void);
static void TrunkSubmenuVBlankCallback (void);


void TrunkMenuDefaultSort (void);
void LoadTrunkCharblocks234PalettesAndOam (void);


void WaitForVBlank(void);
unsigned short GetNthCardOnScreen(unsigned char);
void GoUpOnePosition(void);
void GoDownOnePosition(void);
void GoUpFiftyPositions(void);
void GoDownFiftyPositions(void);
void ToggleTrunkDisplayMode(void);
void ToggleSortMode(void);
void ApplyNewSortMode(unsigned char);
void QuitTrunkMenu(void);

u32 GetDuelistLevel(void);
void SetCardInfo(unsigned short id);
unsigned char GetPlayerDeckSize(void);
unsigned char TryRemoveCardFromDeck(unsigned short id);
void RemoveAllCopiesOfCardFromDeck(unsigned short id);
void RemoveOneCopyOfCardFromDeck(unsigned short);
void AddCardToDeck(unsigned short);
unsigned char GetDeckCardQty(unsigned short);


unsigned char IsCardWithinDeckQuantityLimit(unsigned short id);

void SortCardsAccordingToContext(void); // sort the cards referenced by gCardSortContext according to its sortMode

extern unsigned short gPressedButtons;
extern unsigned char gTotalCardQty[];
extern unsigned char gTrunkCardQty[];

extern struct CardInfo gCardInfo;


extern const unsigned char gStarterTrunk[];
extern unsigned char gTrunkSortModeMap[];
extern unsigned short gCardIdList[];

extern unsigned char gStarTile[];
extern unsigned char gSwordTile[];
extern unsigned char gShieldTile[];
extern unsigned short gTrunkCharPalette[]; //trunk character palette?
extern unsigned short *gAttributeIconPalettes[];
extern unsigned short *gTypeIconPalettes[];
extern unsigned char *gTypeIconTiles[][NUM_LANGUAGES];
extern unsigned char *gAttributeIconTiles[][NUM_LANGUAGES];



extern unsigned char *gTypeIconTileBuffer;
extern unsigned short *gTypeIconPaletteBuffer;


extern unsigned short gOamBuffer[];
void RunTrunkTask (unsigned char);
void RefreshTrunkMenuDisplay (unsigned char);
void SetTrunkMenuVBlankCallbackForMode (unsigned char);
void LoadTrunkCharblocks2And3 (void);

void SetCardInfoWithWarning (unsigned short* id);
void LoadVRAMForTrunkMenu (void);
void CopyTrunkSubmenuBgGfx (void);

void SetVBlankCallback (void (*)(void));
void LoadCharblock1 (void);

void RunPlayerDeckTask (unsigned char);


extern unsigned short gRepeatedOrNewButtons;
extern unsigned short gNewButtons;
extern unsigned short gFilteredInput;

void UpdateFilteredInput_NoRepeat (void);
int TrunkProcessInput (void);




void EmptyFunc_800ABA4 (void);
void SortingMenuMain (void);

void ReloadTrunkCharblocksAfterSortToggle (void);
void EmptyFunc_800ABE0 (void);

void TrunkMenuMain (void) {
  unsigned keepProcessing = 1;
  InitTrunkMenu();
  while (keepProcessing) {
    switch ((unsigned short)TrunkProcessInput()) {
      case REPEAT_DPAD_UP:
        PressUpInTrunkMenu();
        LoadTrunkCharblocks234PalettesAndOam();
        SetTrunkMenuVBlankCallbackForMode(4);
        break;
      case REPEAT_DPAD_UP | REPEAT_R_BUTTON:
        PressRUpInTrunkMenu();
        LoadTrunkCharblocks234PalettesAndOam();
        SetTrunkMenuVBlankCallbackForMode(4);
        break;
      case REPEAT_DPAD_DOWN:
        PressDownInTrunkMenu();
        LoadTrunkCharblocks234PalettesAndOam();
        SetTrunkMenuVBlankCallbackForMode(4);
        break;
      case REPEAT_DPAD_DOWN | REPEAT_R_BUTTON:
        PressRDownInTrunkMenu();
        LoadTrunkCharblocks234PalettesAndOam();
        SetTrunkMenuVBlankCallbackForMode(4);
        break;
      case REPEAT_DPAD_RIGHT:
        PressRightInTrunkMenu();
        LoadTrunkCharblocks2And3();
        SetTrunkMenuVBlankCallbackForMode(6);
        break;
      case REPEAT_DPAD_LEFT:
        PressLeftInTrunkMenu();
        LoadTrunkCharblocks2And3();
        SetTrunkMenuVBlankCallbackForMode(6);
        break;
      case NEW_L_BUTTON:
        PressLInTrunkMenu();
        LoadTrunkCharblocks234PalettesAndOam();
        SetTrunkMenuVBlankCallbackForMode(4);
        break;
      case NEW_A_BUTTON:
        Trunk_A_Submenu();
        SetTrunkMenuVBlankCallbackForMode(7);
        break;
      case NEW_B_BUTTON:
        PressBInTrunkMenu();
        keepProcessing = 0;
        EmptyFunc_800ABA4();
        SetTrunkMenuVBlankCallbackForMode(2);
        break;
      case NEW_START_BUTTON:
        SortingMenuMain();
        RefreshTrunkMenuDisplay(8);
        SetTrunkMenuVBlankCallbackForMode(8);
        break;
      case NEW_SELECT_BUTTON:
        PressSelectInTrunkMenu();
        SetTrunkMenuVBlankCallbackForMode(9);
        ReloadTrunkCharblocksAfterSortToggle();
        break;
      case 0: // no action?
      default:
        RefreshTrunkMenuDisplay(5);
        EmptyFunc_800ABE0();
        SetTrunkMenuVBlankCallbackForMode(5);
        break;
    }
  }
}

int TrunkProcessInput (void) {
  unsigned char i;
  unsigned short mask;
  unsigned short ret = 0;
  UpdateFilteredInput_NoRepeat();
  mask = 1;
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
    ret = REPEAT_DPAD_UP | REPEAT_R_BUTTON;
  if (gFilteredInput & DPAD_DOWN && gPressedButtons & R_BUTTON)
    ret = REPEAT_DPAD_DOWN | REPEAT_R_BUTTON;
  return ret;
}

int TrunkSubmenuProcessInput (void) {
  unsigned char i;
  unsigned short ret = 0;
  unsigned short mask = 1;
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
    ret = REPEAT_DPAD_UP | REPEAT_R_BUTTON;
  if (gRepeatedOrNewButtons & DPAD_DOWN && gPressedButtons & R_BUTTON)
    ret = REPEAT_DPAD_DOWN | REPEAT_R_BUTTON;
  return ret;
}

static void PressUpInTrunkMenu (void) {
  RunTrunkTask(3);
  RefreshTrunkMenuDisplay(3);
}

static void PressRUpInTrunkMenu (void) {
  RunTrunkTask(5);
  RefreshTrunkMenuDisplay(3);
}

static void PressDownInTrunkMenu (void) {
  RunTrunkTask(2);
  RefreshTrunkMenuDisplay(3);
}

static void PressRDownInTrunkMenu (void) {
  RunTrunkTask(4);
  RefreshTrunkMenuDisplay(3);
}

static void PressRightInTrunkMenu (void) {
  RunTrunkTask(7);
  RefreshTrunkMenuDisplay(3);
}

static void PressLeftInTrunkMenu (void) {
  RunTrunkTask(8);
  RefreshTrunkMenuDisplay(3);
}

static void PressBInTrunkMenu (void) {
  RunTrunkTask(9);
  RefreshTrunkMenuDisplay(1);
  RunPlayerDeckTask(8);
  PlayMusic(SFX_CANCEL);
}

static void PressLInTrunkMenu (void) {
  RunTrunkTask(6);
  RefreshTrunkMenuDisplay(4);
}

static void PressSelectInTrunkMenu (void) {
  RunTrunkTask(10);
  RefreshTrunkMenuDisplay(7);
}

static void InitTrunkMenu (void) {
  TrunkMenuDefaultSort();
  RefreshTrunkMenuDisplay(0);
  RefreshTrunkMenuDisplay(2);
  SetTrunkMenuVBlankCallbackForMode(1);
  LoadVRAMForTrunkMenu();
  SetTrunkMenuVBlankCallbackForMode(3);
}

static void Trunk_A_Submenu (void) {
  unsigned keepProcessing;
  gTrunkMenu.cursorState = TRUNK_CURSOR_DETAILS;
  CopyTrunkSubmenuBgGfx();
  SetCursorOam();
  LoadCharblock1();
  SetVBlankCallback(TrunkSubmenuVBlankCallback);
  WaitForVBlank();
  PlayMusic(SFX_SELECT);
  keepProcessing = 1;
  while (keepProcessing) {
    switch (TrunkSubmenuProcessInput()) {
      case NEW_B_BUTTON:
        keepProcessing = 0;
        break;
      case REPEAT_DPAD_UP:
        MoveCursorUpInTrunkSubmenu();
        break;
      case REPEAT_DPAD_DOWN:
        MoveCursorDownInTrunkSubmenu();
        break;
      case NEW_A_BUTTON:
        switch (gTrunkMenu.cursorState) {
          case TRUNK_CURSOR_DETAILS:
            SelectDetailsInTrunkSubmenu();
            break;
          case TRUNK_CURSOR_MOVE_TO_DECK:
            SelectAddToDeckInTrunkSubmenu();
            break;
          case TRUNK_CURSOR_MOVE_TO_TRUNK:
            SelectRemoveFromDeckInTrunkSubmenu();
            break;
        }
        break;
      default:
        WaitForVBlank();
        break;
    }
  }
  PlayMusic(SFX_CANCEL);
  ClearCursorOam();
}

static void MoveCursorUpInTrunkSubmenu (void) {
  gTrunkMenu.cursorState = gNextUpOptionInTrunkSubmenu[gTrunkMenu.cursorState];
  SetCursorOam();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

static void MoveCursorDownInTrunkSubmenu (void) {
  gTrunkMenu.cursorState = gNextDownOptionInTrunkSubmenu[gTrunkMenu.cursorState];
  SetCursorOam();
  PlayMusic(SFX_MOVE_CURSOR);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

static void SelectDetailsInTrunkSubmenu (void) {
  gStatMod.card = GetNthCardOnScreen(2);
  gStatMod.field = FIELD_ARENA;
  gStatMod.stage = 0;
  SetCardInfoWithWarning(&gStatMod.card);
  PlayMusic(SFX_SELECT);
#if MOD_CARD_DETAIL_NAV
  gCardDetailNav = CARD_NAV_TRUNK;
#endif
  ShowCardDetailView();
#if MOD_CARD_DETAIL_NAV
  gCardDetailNav = CARD_NAV_NONE;
#endif
  RefreshTrunkMenuDisplay(0);
  RefreshTrunkMenuDisplay(2);
  SetTrunkMenuVBlankCallbackForMode(1);
  LoadVRAMForTrunkMenu();
  CopyTrunkSubmenuBgGfx();
  SetCursorOam();
  SetVBlankCallback(TrunkSubmenuVBlankCallback);
  WaitForVBlank();
  LoadCharblock1();
}

static void SelectAddToDeckInTrunkSubmenu (void) {
  RunTrunkTask(7);
  RefreshTrunkMenuDisplay(3);
  LoadTrunkCharblocks2And3();
  SetTrunkMenuVBlankCallbackForMode(6);
}

static void SelectRemoveFromDeckInTrunkSubmenu (void) {
  RunTrunkTask(8);
  RefreshTrunkMenuDisplay(3);
  LoadTrunkCharblocks2And3();
  SetTrunkMenuVBlankCallbackForMode(6);
}

static void SetCursorOam (void) {
  u32 *oam = (u32*)&gOamBuffer[6 * 4]; //todo
  oam[0] = gRomData_004[gTrunkMenu.cursorState] |
           gRomData_005[gTrunkMenu.cursorState] << 16 |
           0x40000000; //sprite size bits
  oam[1] = 0xC120;
  oam[2] = gRomData_004[gTrunkMenu.cursorState] |
           gRomData_005[gTrunkMenu.cursorState] << 16 |
           0x40000800;
  oam[3] = 0x120;
}

void ClearCursorOam (void) {
  u32 *oam = (u32*)&gOamBuffer[6 * 4]; //todo
  oam[0] = 0;
  oam[1] = 0;
  oam[2] = 0;
  oam[3] = 0;
}

static void TrunkSubmenuVBlankCallback (void) {
  LoadPalettes();
  LoadOam();
  REG_DISPCNT = DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_OBJWIN_ON;
  REG_BLDALPHA = 6;
  REG_BLDY = 10;
  REG_BLDCNT |= 8;
}



//split?
void CopyTypeIconTiles (unsigned char type, void * dest) {
  //unsigned char temp = type + 235; (decomp_note)
  if (type == 21 || type == 22 || type == 23) {
    CpuCopy16(gTypeIconTiles[type][gLanguage], dest, 0x40);
    CpuCopy16(gTypeIconTiles[type][gLanguage] + 0x80, dest + 0x40, 0x40);
    CpuCopy16(gTypeIconTiles[type][gLanguage] + 0x40, gTypeIconTileBuffer, 0x40);
    CpuCopy16(gTypeIconTiles[type][gLanguage] + 0xC0, gTypeIconTileBuffer + 0x40, 0x40);
  }
  else
    CpuCopy16(gTypeIconTiles[type][gLanguage], dest, 0x80);
}

void CopyTypeIconPal (unsigned char type, void * palDest) {
  //unsigned char temp = type - 21; (decomp_note)
  if (type == 21 || type == 22 || type == 23)
    CpuCopy16(gTypeIconPalettes[type], gTypeIconPaletteBuffer, 32);
  CpuCopy16(gTypeIconPalettes[type], palDest, 32);
}

void CopyAttributeIconTiles (unsigned char attribute, void * dest) {
  gTypeIconTileBuffer = dest;
  CpuCopy16(gAttributeIconTiles[attribute][gLanguage], dest, 0x80);
}

void CopyAttributeIconPal (unsigned char attribute, void * palDest) {
  gTypeIconPaletteBuffer = palDest;
  CpuCopy16(gAttributeIconPalettes[attribute], palDest, 32);
}

void CopyStarTile (void * dest) {
  CpuCopy16(gStarTile, dest, 32);
}

void CopyCardIconPalette (void * dest) {
  CpuCopy16(gTrunkCharPalette, dest, 32);
}

void CopySwordTile (void * dest) {
  CpuCopy16(gSwordTile, dest, 32);
}

void CopyShieldTile (void * dest) {
  CpuCopy16(gShieldTile, dest, 32);
}

extern unsigned long long gMoney;

//unused. debug function
void DebugHalveMoneyAddTrunkCards(void)
{
    int i;
    SetMoney(gMoney / 2);
    i = 0;
    while (gCardIdList[i] != CARD_NONE) {
        if (gCardIdList[i] >= 801) {
            i++;
            continue;
        }
        {
            int quantity = 1;
            if (quantity > TRUNK_CARD_LIMIT - gTrunkCardQty[gCardIdList[i]])
                gTrunkCardQty[gCardIdList[i]] = TRUNK_CARD_LIMIT;
            else
                gTrunkCardQty[gCardIdList[i]]++;
        }
        i++;
    }
}

void InitTrunkCards(void)
{
    u32 id;

    for (id = 0; id < NUM_CARDS; id++)
        gTrunkCardQty[id] = gStarterTrunk[id];
#if MOD_THREE_COPIES
    for (id = 1; id < NUM_CARDS && MOD_ON(THREE_COPIES); id++)
        gTrunkCardQty[id] = 3;
#endif
}

#if MOD_DECK_TO_TRUNK
extern unsigned short gStarterDeck[];

void AddStarterDeckToTrunk(void)
{
    u32 i;

    for (i = 0; i < 40; i++)
        if (gStarterDeck[i] != CARD_NONE)
            AddCardQtyToTrunk(gStarterDeck[i], 1);
}
#endif

void AddCardQtyToTrunk (unsigned cardId, unsigned quantity)
{
    unsigned short id = cardId;
    unsigned char qty = quantity;
    if (qty > TRUNK_CARD_LIMIT - gTrunkCardQty[id])
        gTrunkCardQty[id] = TRUNK_CARD_LIMIT;
    else
        gTrunkCardQty[id] += qty;
}

void RemoveCardQtyFromTrunk (unsigned cardId, unsigned quantity)
{
    unsigned short id = cardId;
    unsigned char qty = quantity;
    if (qty > gTrunkCardQty[id])
        gTrunkCardQty[id] = 0;
    else
        gTrunkCardQty[id] -= qty;
}

unsigned char ExceedsTrunkCardLimit (unsigned short id, unsigned char qty)
{
    if (qty > TRUNK_CARD_LIMIT - gTrunkCardQty[id])
        return 0;
    return 1;
}

unsigned char HasTrunkCardQty (unsigned short id, unsigned char qty) {
  if (qty > gTrunkCardQty[id])
    return 0;
  return 1;
}

void SetTrunkCardQty(unsigned short id, unsigned char qty)
{
    gTrunkCardQty[id] = qty;
}

unsigned char GetTrunkCardQty(unsigned short id)
{
    return gTrunkCardQty[id];
}

/*
static inline void RemoveCardFromTrunkOrDeckInline (unsigned short id, unsigned char arg1) {
  if (gTrunkCardQty[id])
    if (gTrunkCardQty[id] < arg1)
      gTrunkCardQty[id] = 0;
    else
      gTrunkCardQty[id]--;
  else if (GetDeckCardQty(id))
    RemoveOneCopyOfCardFromDeck(id);
}

void RemoveCardFromTrunkOrDeck (unsigned short id) {
  RemoveCardFromTrunkOrDeckInline(id, 1);
}*/

void RemoveCardFromTrunkOrDeck(unsigned id)
{
    unsigned short cardId = id;
    unsigned char quantity = 1;
    if (gTrunkCardQty[cardId]) {
        if (gTrunkCardQty[cardId] < quantity)
            // The do-while wrappers are load-bearing for register allocation
            // (they give the &gTrunkCardQty[cardId] address enough weight to
            // take r1, leaving the quantity copy in r2).
            do { gTrunkCardQty[cardId] = 0; } while (0);
        else
            do { gTrunkCardQty[cardId]--; } while (0);
    }
    else if (GetDeckCardQty(cardId))
        RemoveOneCopyOfCardFromDeck(cardId);
}

void RemoveCardFromDeckAndTrunk (unsigned short id) {
  gTrunkCardQty[id] = 0;
  RemoveAllCopiesOfCardFromDeck(id);
}

//leftover debug function
static void SetTrunkCardsTo50 (void) {
  unsigned cardId;
  gTrunkCardQty[0] = 0;
  for (cardId = 1; cardId < NUM_CARDS; cardId++)
    gTrunkCardQty[cardId] = 50;
}

static void TryAddSelectedCardToDeck (void) {
  unsigned isCardRejected = 0;
  unsigned short cardId = GetNthCardOnScreen(2);
  if (gTrunkCardQty[cardId] && GetPlayerDeckSize() < DECK_SIZE && IsCardWithinDeckQuantityLimit(cardId) == 1) {
    SetCardInfo(cardId);
    if (GetDuelistLevel() < gCardInfo.cost)
      isCardRejected = 1;
  }
  else
    isCardRejected = 1;
  if (isCardRejected == 1) {
    PlayMusic(SFX_FORBIDDEN);
    while (gPressedButtons & DPAD_RIGHT)
      WaitForVBlank();
  }
  else {
    gTrunkCardQty[cardId]--;
    AddCardToDeck(cardId);
    PlayMusic(SFX_SELECT);
  }
}

void TryRemoveSelectedCardFromDeck (void) {
  unsigned removalFailed = FALSE;
  unsigned short id = GetNthCardOnScreen(2);
  if (GetDeckCardQty(id) == 0 || TryRemoveCardFromDeck(id) != 1)
    removalFailed = TRUE;
  if (removalFailed == TRUE) {
    PlayMusic(SFX_FORBIDDEN);
    while (gPressedButtons & DPAD_LEFT)
      WaitForVBlank();
  }
  else {
    if (gTrunkCardQty[id] < TRUNK_CARD_LIMIT)
      gTrunkCardQty[id]++;
    else
      gTrunkCardQty[id] = TRUNK_CARD_LIMIT;
    PlayMusic(SFX_SELECT);
  }
}

void InitTrunkData (void) {
  unsigned short cardId;
#if MOD_CUSTOM_CARDS
  CustomCards_SeedTrunk();
#endif
  gTrunkMenu.currentPos = 0;
  gTrunkMenu.displayMode = 1;
  gTrunkMenu.sortMode = CARD_SORT_NUMBER;
  for (cardId = 0; cardId < NUM_CARDS; cardId++)
    gTotalCardQty[cardId] = gTrunkCardQty[cardId] + GetDeckCardQty(cardId);
  for (cardId = 0; cardId < NUM_TRUE_CARDS; cardId++)
    gTrunkMenu.cards[cardId] = cardId + 1;
#if MOD_HIDE_UNOWNED_TRUNK
  if (MOD_ON(HIDE_UNOWNED_TRUNK))
    CompactTrunkListToOwned();
  else
    sTrunkVisibleCount = NUM_TRUE_CARDS;
#endif
}

void RunTrunkTask (unsigned char task)
{
    switch (task)
    {
    case 0:
        InitTrunkCards();
        break;
    case 1:
        InitTrunkData();
        break;
    case 3:
        GoUpOnePosition();
        break;
    case 2:
        GoDownOnePosition();
        break;
    case 4:
        GoDownFiftyPositions();
        break;
    case 5:
        GoUpFiftyPositions();
        break;
    case 6:
        ToggleTrunkDisplayMode();
        break;
    case 7:
        TryAddSelectedCardToDeck();
        break;
    case 8:
        TryRemoveSelectedCardFromDeck();
        break;
    case 10:
        ToggleSortMode();
        break;
    case 9:
        QuitTrunkMenu();
        break;
    }
}

unsigned char GetTrunkMenuDisplayMode (void) {
  return gTrunkMenu.displayMode;
}

// 5 cards are visible at a time, with the middle/selected card being at n=2
unsigned short GetNthCardOnScreen (unsigned char n) {
  signed short wrappedIndex = gTrunkMenu.currentPos + n - 2;
  if (wrappedIndex >= TRUNK_LIST_COUNT)
    wrappedIndex -= TRUNK_LIST_COUNT;
  else if (wrappedIndex < 0)
    wrappedIndex += TRUNK_LIST_COUNT;
  return gTrunkMenu.cards[wrappedIndex];
}

unsigned char GetTrunkCardQuantity (unsigned short cardId) {
  return gTrunkCardQty[cardId];
}

//unused?
static unsigned char GetCurrentSortMode (void) {
  return gTrunkMenu.sortMode;
}

void SetTrunkScrollbarPosition (void) {
  gTrunkMenuSnapshot.currentPos = gTrunkMenu.currentPos;
  gTrunkMenuSnapshot.lastValidIndex = TRUNK_LIST_COUNT - 1;
}

void AddCardToTrunk (unsigned short cardId) {
  if (gTrunkCardQty[cardId] < TRUNK_CARD_LIMIT)
    gTrunkCardQty[cardId]++;
  else
    gTrunkCardQty[cardId] = TRUNK_CARD_LIMIT;
}

void TrunkMenuDefaultSort (void)
{
  gCardSortContext.cards = gTrunkMenu.cards;
  gCardSortContext.cardCount = TRUNK_LIST_COUNT;
  gCardSortContext.sortMode = gTrunkSortModeMap[gTrunkMenu.sortMode];
  SortCardsAccordingToContext();
}

void GoUpOnePosition (void) {
  if (--gTrunkMenu.currentPos < 0)
    gTrunkMenu.currentPos += TRUNK_LIST_COUNT;
  PlayMusic(SFX_MOVE_CURSOR);
}

void GoDownOnePosition (void) {
  if (++gTrunkMenu.currentPos > TRUNK_LIST_COUNT - 1)
    gTrunkMenu.currentPos -= TRUNK_LIST_COUNT;
  PlayMusic(SFX_MOVE_CURSOR);
}

void GoUpFiftyPositions (void) {
  gTrunkMenu.currentPos -= 50;
  if (gTrunkMenu.currentPos < 0)
    gTrunkMenu.currentPos += TRUNK_LIST_COUNT;
  PlayMusic(SFX_MOVE_CURSOR);
}

void GoDownFiftyPositions (void) {
  gTrunkMenu.currentPos += 50;
  if (gTrunkMenu.currentPos > TRUNK_LIST_COUNT - 1)
    gTrunkMenu.currentPos -= TRUNK_LIST_COUNT;
  PlayMusic(SFX_MOVE_CURSOR);
}

void ToggleTrunkDisplayMode (void) {
  if (++gTrunkMenu.displayMode > 3)
    gTrunkMenu.displayMode = 0;
  PlayMusic(SFX_MOVE_CURSOR);
}

void ToggleSortMode(void)
{
    if (++gTrunkMenu.sortMode >= CARD_SORT_EXIT)
      gTrunkMenu.sortMode = CARD_SORT_NUMBER;
    ApplyNewSortMode(gTrunkMenu.sortMode);
    PlayMusic(SFX_MOVE_CURSOR);
}

void ApplyNewSortMode(unsigned char val)
{
    gCardSortContext.cards = gTrunkMenu.cards;
    gCardSortContext.cardCount = TRUNK_LIST_COUNT;
    gCardSortContext.sortMode = gTrunkSortModeMap[val];
    SortCardsAccordingToContext();
    gTrunkMenu.currentPos = 0;
}

void QuitTrunkMenu(void){
}

extern unsigned char gTrunkMenuTileset[]; //TODO: rename; also used in Deck menu
extern unsigned char gTrunkMenuBgPalette[]; //TODO: rename; also used in Deck menu
extern unsigned char gTrunkTileGfxFrench[]; //french trunk tiles (top left corner "Trunk)
extern unsigned char gTrunkTileGfxGerman[]; //german
extern unsigned char gTrunkTileGfxItalianSpanish[]; //italian and spanish
extern unsigned short gTrunkMenuBgTilemap[][30];

// Same exact function as CopyDuelTrunkMenuBgGfx (in duel_trunk_menu)
// regular trunk menu copy background gfx data to vram and pal buffer
void CopyTrunkMenuBgGfx (void)
{
    unsigned char i;

    LZ77UnCompWram(gTrunkMenuTileset, gBgVram.cbb0);

    switch (gLanguage)
    {
    case FRENCH:
        CpuFastCopy(gTrunkTileGfxFrench, gBgVram.cbb0, 0x120);
        CpuFastCopy(&gTrunkTileGfxFrench[32*9], &gBgVram.cbb0[32*30], 0x120);
        CpuFastCopy(&gTrunkTileGfxFrench[32*18], &gBgVram.cbb0[32*60], 0x120);
        CpuFastCopy(&gTrunkTileGfxFrench[32*27], &gBgVram.cbb0[32*10], 0x140);
        break;
    case GERMAN:
        CpuFastCopy(gTrunkTileGfxGerman, gBgVram.cbb0, 0x120);
        CpuFastCopy(&gTrunkTileGfxGerman[32*9], &gBgVram.cbb0[32*30], 0x120);
        CpuFastCopy(&gTrunkTileGfxGerman[32*18], &gBgVram.cbb0[32*60], 0x120);
        CpuFastCopy(&gTrunkTileGfxGerman[32*27], &gBgVram.cbb0[32*10], 0x140);
        break;
    case ITALIAN:
        CpuFastCopy(gTrunkTileGfxItalianSpanish, gBgVram.cbb0, 0x120);
        CpuFastCopy(&gTrunkTileGfxItalianSpanish[32*9], &gBgVram.cbb0[32*30], 0x120);
        CpuFastCopy(&gTrunkTileGfxItalianSpanish[32*18], &gBgVram.cbb0[32*60], 0x120);
        CpuFastCopy(&gTrunkTileGfxItalianSpanish[32*27], &gBgVram.cbb0[32*10], 0x140);
        break;
    case SPANISH:
        CpuFastCopy(gTrunkTileGfxItalianSpanish, gBgVram.cbb0, 0x120);
        CpuFastCopy(&gTrunkTileGfxItalianSpanish[32*9], &gBgVram.cbb0[32*30], 0x120);
        CpuFastCopy(&gTrunkTileGfxItalianSpanish[32*18], &gBgVram.cbb0[32*60], 0x120);
        CpuFastCopy(&gTrunkTileGfxItalianSpanish[32*37], &gBgVram.cbb0[32*10], 0x140);
        break;
    }

    for (i = 0; i < 20; i++)
        CpuCopy32(gTrunkMenuBgTilemap[i], &((struct Sbb*)&gBgVram)->sbb7[i], 60);

    CpuCopy32(gTrunkMenuBgPalette, gPaletteBuffer, 0x80);
    CpuFill16(0, gBgVram.sbb18, 32);
}

extern unsigned short gAMenuTilemap[][30]; //A menu tilemap (Details/Move To Deck/Return To Trunk)
extern unsigned char gTrunkTileIndexTable[];


unsigned short GetTileFromTileMapBuffer(unsigned char, unsigned char, unsigned short);
void SetTileInTileMapBuffer(unsigned char, unsigned char, unsigned short, unsigned short);



void CopyTrunkSubmenuBgGfx (void) {
  unsigned char i;
  unsigned short r7;
  for (i = 0; i < 20; i++)
    CpuCopy32(gAMenuTilemap[i],  &(((struct Sbb*)&gBgVram)->sbbF[i]), 60);
  CpuFill16(0, gBgVram.cbb1, 32);
  r7 = GetTileFromTileMapBuffer(9, 9, 0x7800) & 0xFF00;
  for (i = 0; i < 20; i++) {
    SetTileInTileMapBuffer(i + 9, 11, 0x7800, gTrunkTileIndexTable[i] + 21 | r7);
    SetTileInTileMapBuffer(i + 9, 12, 0x7800, gTrunkTileIndexTable[i] + 23 | r7);
    SetTileInTileMapBuffer(i + 9, 13, 0x7800, gTrunkTileIndexTable[i] + 61 | r7);
    SetTileInTileMapBuffer(i + 9, 14, 0x7800, gTrunkTileIndexTable[i] + 63 | r7);
  }
  CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32], gStringTilesF, 0x900);
}


extern unsigned short gSortMenuTilemap[][30]; //sort menu tilemap


void CopySortingMenuBgGfx(void)
{
    unsigned char i;
    unsigned short r8, sb;

    for (i = 0; i < 20; i++)
        CpuCopy32(gSortMenuTilemap[i], &(((struct Sbb*)&gBgVram)->sbbF[i])/*fix*/, 60);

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
    CopyStringTilesToVRAMBuffer(&gBgVram.cbb1[32]/*fix*/, gStringTilesE, 0x900);
}

union {
  unsigned char a[0x4000]; //2d array?
  unsigned short b[0x2000]; //3d array?
}extern gVr;
unsigned GetDeckCapacity(void);

void DrawTrunkMenuHeader (void) {
  unsigned char i;
  CpuFill16(0, gVr.a + 0x8000, 32);
  CpuFill16(0, gVr.b + 0x5C00, 0x800);
  CopyStringTilesToVRAMBuffer(gVr.a + 0x8020, gSlashSymbolTiles, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.a + 0x8040, gStringTilesD, 0x901);
  gVr.b[0x5C2F] = 0x5001;
  ConvertU16ToDigitBuffer(GetDeckCapacity(), DIGIT_FLAG_NONE);
  for (i = 0; i < 5; i++)
    gVr.b[0x5C30 + i] = gDigitBufferU16[i] + 0x5209;
  gVr.b[0x5C38] = 0x5001;
  gVr.b[0x5C39] = 0x520D;
  gVr.b[0x5C3A] = 0x5209;
}


extern unsigned short gTrunkBgRowsA[][30];
extern unsigned short gTrunkPalette2[];

// same as LoadDuelTrunkMenuIcons?
void LoadTrunkMenuIcons (void) {
  unsigned char i, r4, r7;
  int tileTmp;
  CpuCopy32(gTrunkCharPalette, gPaletteBuffer + 0x50, 32);
  CpuCopy32(gTrunkPalette2, gPaletteBuffer + 0x40, 32);
  CpuCopy32(gStarTile, gVr.a + 0xC020, 32);
  CpuCopy32(gSwordTile, gVr.a + 0xC040, 32);
  CpuCopy32(gShieldTile, gVr.a + 0xC060, 32);
  CopyStringTilesToVRAMBuffer(gVr.a + 0xC080, gStringTilesC, 0x801);
  CopyStringTilesToVRAMBuffer(gVr.a + 0xC120, gDigitStringsC, 0x1801);
  for (i = 0; i < 12; i++)
    CpuCopy32(gAttributeIconTiles[i][gLanguage], gVr.a + 0xC000 + (i * 4 + 19) * 32, 128);
  for (r4 = 0, i = 0; i < 24; i++) {
    if (i == 21 || i == 22 || i == 23) {
      CpuCopy32(gTypeIconTiles[i][gLanguage], gVr.a + 0xC000 + (r4 + 67) * 32, 256);
      r4 += 8;
    }
    else {
      CpuCopy32(gTypeIconTiles[i][gLanguage], gVr.a + 0xC000 + (r4 + 67) * 32, 128);
      r4 += 4;
    }
  }
  for (i = 0; i < 20; i++)
    CpuCopy32(gTrunkBgRowsA[i], gVr.b + 0x7C00 + i * 32, 60);
  {
    unsigned int relPlus3, relPlus4;
    for (r7 = 0; r7 < 5; r7++) {
      for (i = 0; i < 7; i++) {
        unsigned char rel = 0;
        if (r7 > 1) {
          rel = 2;
          if (r7 == 2)
            rel = 1;
        }
        gVr.b[(0x7C02 + i * 2) + (r7 * 3 + (relPlus3 = rel + 3)) * 32] = i * 4 + 0x50F8 + r7 * 40;
        gVr.b[(0x7C03 + i * 2) + (r7 * 3 + relPlus3) * 32] = i * 4 + (tileTmp = r7 * 40 + 0x50F8) + 1;
        gVr.b[(0x7C02 + i * 2) + (r7 * 3 + (relPlus4 = rel + 4)) * 32] = i * 4 + tileTmp + 2;
        gVr.b[(0x7C03 + i * 2) + (r7 * 3 + relPlus4) * 32] = i * 4 + tileTmp + 3;
      }
    }
  }
  CopyMiniCardPalette(gPaletteBuffer + 256);
}


unsigned short GetDuelTrunkCardQtyTileAttribute (unsigned short);
unsigned short GetPlayerDeckCost (void);
void UpdateListScrollbarThumbOam (void);
unsigned short GetDeckCostValidityPaletteBank(void);
unsigned short GetDeckSizeCompletenessPaletteBank(void);

