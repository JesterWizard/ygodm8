#include "global.h"

extern const unsigned char gRomPtr_24[];
extern const unsigned char gRomPtr_25[];
extern const unsigned char gRomPtr_26[];
extern const unsigned char gRomPtr_27[];
extern const unsigned char gRomPtr_28[];
extern const unsigned char gRomPtr_29[];

//TODO: rename file to game_menu.c?

struct GameMenuData {
  unsigned char action;
  unsigned char cursorState;
  unsigned char textAnimationState;
  unsigned char textAnimationCounter;
  unsigned char cursorAnimationState;
  unsigned char cursorAnimationCounter;
};
extern struct GameMenuData sGameMenuData;

static u16 ProcessInput (void); //ProcessInput, ProcessKeyInput?
static void UpdateGameMenuIdleFrame (struct GameMenuData* menuData);
static void HandleInputUp (struct GameMenuData* menuData);
static void HandleInputDown (struct GameMenuData* menuData);
static void HandleInputA (struct GameMenuData* menuData);
static void ConfirmMainGameMenuSelection (struct GameMenuData* menuData);
static void ConfirmNewGamePlusSelection (struct GameMenuData* menuData);
static void ConfirmDifficultySelection (struct GameMenuData* menuData);
static void HandleInputB (struct GameMenuData* menuData);
static void AdvanceMainGameMenuCursorAnimation (struct GameMenuData* menuData);
static void InitActionAndCursor (struct GameMenuData* menuData);
static void UpdateCursorOnInputUp (struct GameMenuData* menuData);
static void UpdateCursorOnInputDown (struct GameMenuData* menuData);
static void UpdateNewGamePlusCursorOnInputUp (struct GameMenuData* menuData);
static void UpdateNewGamePlusCursorOnInputDown (struct GameMenuData* menuData);
static void InitTextAnimationData (struct GameMenuData* menuData);
static void UpdateMainGameMenuTextAnimation (struct GameMenuData* menuData);
static void UpdateGameSubMenuTextAnimation (struct GameMenuData* menuData);
static void InitCursorAnimationData (struct GameMenuData* menuData);
static void UpdateDifficultyCursorOnInputUpAction6 (struct GameMenuData* menuData);
static void UpdateDifficultyCursorOnInputDownAction6 (struct GameMenuData* menuData);
static void UpdateDifficultyCursorOnInputUpAction7 (struct GameMenuData* menuData);
static void UpdateDifficultyCursorOnInputDownAction7 (struct GameMenuData* menuData);



void InitGameMenuDisplay (struct GameMenuData* menuData);
void FadeToBlack (void);

void UpdateFilteredInput_WithRepeat (void);
void DrawMainGameMenuScreen (struct GameMenuData* menuData);
void CopyGameMenuOptionOamEntries (struct GameMenuData* menuData);
void DrawSelectedGameMenuCursorOam (struct GameMenuData* menuData);
void CopyNewGamePlusCursorOamEntries (struct GameMenuData* menuData);
void UpdateGameSubMenuBlendRegs (struct GameMenuData* menuData);
void DrawNewGamePlusGameMenuScreen (struct GameMenuData* menuData);
void DrawDifficultyGameMenuScreenAction6 (struct GameMenuData* menuData);
void CopyDifficultyMenuCursorOamEntries (struct GameMenuData* menuData);
void UpdateGameSubMenuBlendRegs (struct GameMenuData* menuData);
void DrawDifficultyGameMenuScreenAction7 (struct GameMenuData* menuData);
void WaitForVBlank (void);
void WriteByteThroughPointer (u8 *, u8);
void HideNewGamePlusMenuCursorOamEntries (); //takes a u8 *?
void HideDifficultyMenuCursorOamEntries (); //takes a u8 *?

extern u8 gGodCardRemovalFlag[]; //change type?
extern u16 gNewButtons;
extern u16 gFilteredInput;

struct OamStuff {
  u16 attr0;
  u16 attr1;
  u16 attr2;
  u16 attr3;
};

extern struct OamStuff gOam[];
struct SpriteAnimGroup {
  u8 duration;
  u8 spriteCount;
  struct OamStuff *sprites;
};
unsigned char LfsrNextByte (void);
void LinkDuelMenu (void);
void TradeMenuMain (void);
extern u8 gTabTableB[];
extern u8 gTabTableA[];
extern u8 gGameMenuIndexB[];
extern u8 gGameMenuTextNextB[];
extern u8 gGameMenuTextNextA[];
extern u8 gGameMenuCursorNextJ[];
extern u8 gGameMenuCursorNextI[];
extern u8 gGameMenuCursorNextH[];
extern u8 gGameMenuCursorNextG[];
extern u8 gGameMenuCursorNextF[];
extern u8 gGameMenuCursorNextE[];
extern u8 gGameMenuCursorNextD[];
extern u8 gGameMenuCursorNextC[];
extern u8 gGameMenuCursorNextB[];
extern u8 gGameMenuCursorNextA[];
extern struct SpriteAnimGroup *gSpriteAnimGroupTable[];

void GameMenuMain (void) {
  PlayMusic(MUSIC_DECK_ADJUSTMENT_MENU);
  InitActionAndCursor(&sGameMenuData);
  InitTextAnimationData(&sGameMenuData);
  InitCursorAnimationData(&sGameMenuData);
  InitGameMenuDisplay(&sGameMenuData);
  while (1) {
    LfsrNextByte();
    if (sGameMenuData.action == 1)
      break;
    if (sGameMenuData.action == 3) {
      FadeToBlack();
      LinkDuelMenu();
      PlayMusic(MUSIC_DECK_ADJUSTMENT_MENU);
      sGameMenuData.action = 0;
      InitTextAnimationData(&sGameMenuData);
      InitCursorAnimationData(&sGameMenuData);
      InitGameMenuDisplay(&sGameMenuData);
    }
    if (sGameMenuData.action == 4) {
      FadeToBlack();
      TradeMenuMain();
      PlayMusic(MUSIC_DECK_ADJUSTMENT_MENU);
      sGameMenuData.action = 0;
      InitTextAnimationData(&sGameMenuData);
      InitCursorAnimationData(&sGameMenuData);
      InitGameMenuDisplay(&sGameMenuData);
    }
    switch (ProcessInput()) {
      case 0x40:
        HandleInputUp(&sGameMenuData);
        break;
      case 0x80:
        HandleInputDown(&sGameMenuData);
        break;
      case 0x1:
        HandleInputA(&sGameMenuData);
        break;
      case 0x2:
        HandleInputB(&sGameMenuData);
        break;
      default:
        UpdateGameMenuIdleFrame(&sGameMenuData);
        break;
    }
  }
  FadeOutMusic(1);
  FadeToBlack();
}

static unsigned short ProcessInput (void) {
  UpdateFilteredInput_WithRepeat();
  if (gNewButtons & A_BUTTON)
    return REPEAT_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    return REPEAT_B_BUTTON;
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

static void UpdateGameMenuIdleFrame (struct GameMenuData* menuData) {
  switch (menuData->action) {
    case 0: //MENU_MAIN
      UpdateMainGameMenuTextAnimation(&sGameMenuData);
      AdvanceMainGameMenuCursorAnimation(&sGameMenuData);
      DrawMainGameMenuScreen(&sGameMenuData);
      break;
    case 2: //MENU_NEW_GAME_PLUS
      UpdateGameSubMenuTextAnimation(&sGameMenuData);
      DrawNewGamePlusGameMenuScreen(menuData);
      break;
    case 6: //MENU_DIFFICULTY_MODE
      UpdateGameSubMenuTextAnimation(&sGameMenuData);
      DrawDifficultyGameMenuScreenAction6(menuData);
      break;
    case 7: //MENU_DIFFICULTY_MODE
      UpdateGameSubMenuTextAnimation(&sGameMenuData);
      DrawDifficultyGameMenuScreenAction7(menuData);
      break;
    default:
      WaitForVBlank();
      break;
  }
}

static void HandleInputUp (struct GameMenuData* menuData) {
  switch (menuData->action) {
    case 0:
      UpdateCursorOnInputUp(menuData);
      UpdateMainGameMenuTextAnimation(menuData);
      AdvanceMainGameMenuCursorAnimation(&sGameMenuData);
      PlayMusic(SFX_MOVE_CURSOR);
      DrawMainGameMenuScreen(menuData);
      break;
    case 2:
      UpdateNewGamePlusCursorOnInputUp(menuData);
      PlayMusic(SFX_MOVE_CURSOR);
      DrawNewGamePlusGameMenuScreen(menuData);
      break;
    case 6:
      UpdateDifficultyCursorOnInputUpAction6(menuData);
      PlayMusic(SFX_MOVE_CURSOR);
      DrawDifficultyGameMenuScreenAction6(menuData);
      break;
    case 7:
      UpdateDifficultyCursorOnInputUpAction7(menuData);
      PlayMusic(SFX_MOVE_CURSOR);
      DrawDifficultyGameMenuScreenAction7(menuData);
      break;
    default:
      WaitForVBlank();
      break;
  }
}

static void HandleInputDown (struct GameMenuData* menuData) {
  switch (menuData->action) {
    case 0:
      UpdateCursorOnInputDown(menuData);
      UpdateMainGameMenuTextAnimation(menuData);
      AdvanceMainGameMenuCursorAnimation(&sGameMenuData);
      PlayMusic(SFX_MOVE_CURSOR);
      DrawMainGameMenuScreen(menuData);
      break;
    case 2:
      UpdateNewGamePlusCursorOnInputDown(menuData);
      PlayMusic(SFX_MOVE_CURSOR);
      DrawNewGamePlusGameMenuScreen(menuData);
      break;
    case 6:
      UpdateDifficultyCursorOnInputDownAction6(menuData);
      PlayMusic(SFX_MOVE_CURSOR);
      DrawDifficultyGameMenuScreenAction6(menuData);
      break;
    case 7:
      UpdateDifficultyCursorOnInputDownAction7(menuData);
      PlayMusic(SFX_MOVE_CURSOR);
      DrawDifficultyGameMenuScreenAction7(menuData);
      break;
    default:
      WaitForVBlank();
    break;
  }
}

static void HandleInputA (struct GameMenuData* menuData) {
  switch (menuData->action) {
    case 0:
      ConfirmMainGameMenuSelection(menuData);
      break;
    case 2:
      ConfirmNewGamePlusSelection(menuData);
      break;
    case 6:
    case 7:
      ConfirmDifficultySelection(menuData);
      break;
    default:
      WaitForVBlank();
      break;
  }
}

static void ConfirmMainGameMenuSelection (struct GameMenuData* menuData) {
  switch (menuData->cursorState) {
    case 1:
      menuData->action = 1;
      PlayMusic(SFX_SELECT);
      WaitForVBlank();
      break;
    case 2:
      menuData->action = 3;
      PlayMusic(SFX_SELECT);
      WaitForVBlank();
      break;
    case 3:
      menuData->action = 4;
      PlayMusic(SFX_SELECT);
      WaitForVBlank();
      break;
    case 0:
    default:
      WaitForVBlank();
      break;
  }
}

static void ConfirmNewGamePlusSelection (struct GameMenuData* menuData) {
  switch (menuData->cursorState) {
    default:
      WaitForVBlank();
      break;
    case 0:
      WriteByteThroughPointer(gGodCardRemovalFlag, 1);
      RemoveGodCardsFromDeckAndTrunk();
      menuData->action = 1;
      PlayMusic(SFX_SELECT);
      WaitForVBlank();
      break;
    case 1:
      menuData->action = 0;
      menuData->cursorState = 0;
      PlayMusic(SFX_CANCEL);
      HideNewGamePlusMenuCursorOamEntries();
      break;
  }
}

static void ConfirmDifficultySelection (struct GameMenuData* menuData) {
  switch (menuData->cursorState) {
    case 0:
      WriteByteThroughPointer(gGodCardRemovalFlag, 1);
      menuData->action = 1;
      PlayMusic(SFX_SELECT);
      WaitForVBlank();
      break;
    case 1:
      WriteByteThroughPointer(gGodCardRemovalFlag, 2);
      menuData->action = 1;
      PlayMusic(SFX_SELECT);
      WaitForVBlank();
      break;
    case 2:
      WriteByteThroughPointer(gGodCardRemovalFlag, 3);
      menuData->action = 1;
      PlayMusic(SFX_SELECT);
      WaitForVBlank();
      break;
    default:
      WaitForVBlank();
      break;
  }
}

static void HandleInputB (struct GameMenuData* menuData) {
  switch (menuData->action) {
    case 6:
    case 7:
      menuData->action = 0;
      menuData->cursorState = 0;
      InitTextAnimationData(menuData);
      PlayMusic(SFX_CANCEL);
      HideDifficultyMenuCursorOamEntries();
      break;
    case 2:
      menuData->action = 0;
      menuData->cursorState = 0;
      InitTextAnimationData(menuData);
      PlayMusic(SFX_CANCEL);
      HideNewGamePlusMenuCursorOamEntries();
      break;
    default:
      WaitForVBlank();
      break;
  }
}

static void AdvanceMainGameMenuCursorAnimation (struct GameMenuData* menuData) {
  if (!menuData->cursorAnimationCounter) {
    u8 temp = gGameMenuIndexB[menuData->cursorState];
    menuData->cursorAnimationState++;
    if (!gSpriteAnimGroupTable[temp][menuData->cursorAnimationState].duration)
      menuData->cursorAnimationState = 0;
    if (!menuData->cursorAnimationCounter) {
      menuData->cursorAnimationCounter = gSpriteAnimGroupTable[gGameMenuIndexB[menuData->cursorState]][menuData->cursorAnimationState].duration;
      return;
    }
  }
  menuData->cursorAnimationCounter--;
}

static void InitActionAndCursor (struct GameMenuData* menuData) {
  menuData->action = 0;
  menuData->cursorState = 1;
}

static void UpdateCursorOnInputUp (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextJ[menuData->cursorState]; //sCursorStateOnInputUp
}

static void UpdateCursorOnInputDown (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextI[menuData->cursorState];
}

static void UpdateNewGamePlusCursorOnInputUp (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextH[menuData->cursorState];
}

static void UpdateNewGamePlusCursorOnInputDown (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextG[menuData->cursorState];
}

static void InitTextAnimationData (struct GameMenuData* menuData) {
  menuData->textAnimationState = 0;
  menuData->textAnimationCounter = 3;
}

static void UpdateGameMenuTextAnimationCounterOnly (struct GameMenuData* menuData) {
  if (!menuData->textAnimationCounter)
    menuData->textAnimationCounter = 3;
  else
    menuData->textAnimationCounter--;
}

static void UpdateMainGameMenuTextAnimation (struct GameMenuData* menuData) {
  if (!menuData->textAnimationCounter) {
    menuData->textAnimationState = gGameMenuTextNextB[menuData->textAnimationState];
    menuData->textAnimationCounter = 3;
  }
  else
    menuData->textAnimationCounter--;
}

static void UpdateGameSubMenuTextAnimation (struct GameMenuData* menuData) {
  if (!menuData->textAnimationCounter) {
    menuData->textAnimationState = gGameMenuTextNextA[menuData->textAnimationState];
    menuData->textAnimationCounter = 3;
  }
  else
    menuData->textAnimationCounter--;
}

static void InitCursorAnimationData (struct GameMenuData* menuData) {
  u8 temp = gGameMenuIndexB[menuData->cursorState];
  menuData->cursorAnimationState = 0;
  menuData->cursorAnimationCounter = gSpriteAnimGroupTable[temp]->duration;
}

static void UpdateGameMenuCursorAnimationCounterOnly (struct GameMenuData* menuData) {
  if (!menuData->cursorAnimationCounter) {
    u8 temp = gGameMenuIndexB[menuData->cursorState];
    menuData->cursorAnimationCounter = gSpriteAnimGroupTable[temp][menuData->cursorAnimationState].duration;
  }
  else
    menuData->cursorAnimationCounter--;
}

static void UpdateGameMenuCursorOnInputUpAction5 (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextF[menuData->cursorState];
}

static void UpdateGameMenuCursorOnInputDownAction5 (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextE[menuData->cursorState];
}

static void UpdateDifficultyCursorOnInputUpAction6 (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextD[menuData->cursorState];
}

static void UpdateDifficultyCursorOnInputDownAction6 (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextC[menuData->cursorState];
}

static void UpdateDifficultyCursorOnInputUpAction7 (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextB[menuData->cursorState];
}

static void UpdateDifficultyCursorOnInputDownAction7 (struct GameMenuData* menuData) {
  menuData->cursorState = gGameMenuCursorNextA[menuData->cursorState];
}
/* CopyGameMenuOptionOamEntries lives in src/code_8024B94.c (split TU). */

extern u8 gDataBlockC[];
extern u8 gDataBlockB[];
extern u8 gDataBlockA[];

// Placed in its own section so it lands at 0x08025170 between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld).
__attribute__((section(".text_8025170")))
void LoadGameMenuIwramStripTilesAndPalette(struct GameMenuData *menuData) {
  unsigned i;
  int offset;
  u8 *dst1;
  u8 *dst2;
  u8 *base;
  u8 *src;
  LZ77UnCompWram((void *)gRomPtr_26, base = (void *)0x02008400);
  i = 0;
  do { dst1 = base + 0x6800; } while (0); // load-bearing: raises dst1's alloc priority so it takes r5, dst2 r6, as retail
  dst2 = base + 0x7000;
  offset = 0;
  do {
    src = gDataBlockB;
    src += offset;
    CpuSet(src, dst2, 0x1e);
    src = gDataBlockA;
    src += offset;
    CpuSet(src, dst1, 0x1e);
    dst1 += 0x40;
    dst2 += 0x40;
    offset += 0x3c;
  } while (++i <= 0x13);
  CpuSet((void *)gRomPtr_27, (void *)0x020000A0, 0x10);
}

// Placed in its own section so it lands at 0x080251D8 between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld). The p/d
// temp forms are load-bearing: they keep agbcc from strength-reducing
// the dst into a pointer giv and reversing the loop.
__attribute__((section(".text_80251D8")))
void LoadGameMenuBgStripTilesAndPalette (struct GameMenuData *menuData) {
  unsigned i;
  int offset;
  u8 *p;
  u32 d;
  LZ77UnCompWram((void *)gRomPtr_24, gBgVram.cbb0);
  i = 0;
  offset = 0;
  do {
    p = gDataBlockC;
    p += offset;
    d = i << 6;
    d += 0x0200FC00;
    CpuSet(p, (void *)d, 0x1e);
    offset += 0x3c;
  } while (++i <= 0x13);
  CpuSet((void *)gRomPtr_25, gPaletteBuffer, 0x40);
}

extern u8 *gTitleDataPtrA;

// Placed in its own section so it lands at 0x08025228 between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld).
__attribute__((section(".text_8025228")))
void LoadGameMenuSecondaryBgTiles(struct GameMenuData *menuData) {
  LZ77UnCompWram((void *)gRomPtr_28, gTitleDataPtrA);
  CopySpriteTilesToObjCharBuffer(0, gTitleDataPtrA, 0x100);
  CpuSet((void *)gRomPtr_29, (void *)0x02000200, 0x50);
}

// Placed in its own section so it lands at 0x08025260 between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld).
__attribute__((section(".text_8025260")))
void WriteGameMenuSpriteOamEntriesWithPriorities(struct SpriteAnimGroup *entry, u32 *dest, struct GameMenuData *menuData, u8 second, u8 first) {
  u32 i;
  for (i = 0; i < entry->spriteCount; i++) {
    *dest = ((entry->sprites[i].attr1 << 16) | entry->sprites[i].attr0) & 0xFFFFF3FF;
    *dest++ = *dest | ((first << 10) & 0xC00);
    *dest = entry->sprites[i].attr2 & 0xFFFFF3FF;
    *dest++ = *dest | ((second << 10) & 0xC00);
  }
}

// Placed in its own section so it lands at 0x080252B8 between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld).
__attribute__((section(".text_80252B8")))
void HideGameMenuSpriteOamEntries (struct SpriteAnimGroup *entry, u32 *dest, struct GameMenuData *menuData) {
  u32 i;
  for (i = 0; i < entry->spriteCount; i++) {
    *dest++ = 0x200;
    *dest++ = 0x01000000;
  }
}

/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following asm function
   with a Thumb NOP (c0 46) instead. */
asm(".section .text_80252B8\n\t.byte 0, 0\n");

extern u16 gOamBuffer[];

// Placed in its own section so it lands at 0x080252DC between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld).
__attribute__((section(".text_80252DC")))
void InitGameMenuOamBufferHiddenEntries(struct GameMenuData *menuData) {
  u16 *oam = gOamBuffer;
  unsigned i = 0;
  do {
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
  } while (++i <= 0x1f);
}

// Placed in its own section so it lands at 0x08025340 between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld).
__attribute__((section(".text_8025340")))
void DrawSelectedGameMenuCursorOam(struct GameMenuData *menuData) {
  u8 index = gGameMenuIndexB[menuData->cursorState];
  struct SpriteAnimGroup **table = gSpriteAnimGroupTable;
  struct SpriteAnimGroup **slot = &table[index];
  // The integer-plus form is load-bearing: it gives retail's offset-first add.
  struct SpriteAnimGroup *temp = (struct SpriteAnimGroup *)(menuData->cursorAnimationState * sizeof(struct SpriteAnimGroup) + (u32)*slot);
  u32 *oam = (u32 *)(gOamBuffer + 4);
  u32 i;
  for (i = 0; i < temp->spriteCount; i++) {
    // The do-while(0) body and redundant postinc store are load-bearing:
    // they raise i's alloc priority and keep retail's double store.
    do {
      *oam = ((temp->sprites[i].attr1 << 16) | temp->sprites[i].attr0) & 0xFFFFF3FF;
      *oam++ = *oam;
      *oam = temp->sprites[i].attr2 & 0xFFFFF3FF;
      *oam |= 0xC00;
      oam++;
    } while (0);
  }
}

// Placed in its own section so it lands at 0x080253A4 between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld).
__attribute__((section(".text_80253A4")))
void ResetGameMenuBgScrollOffsets(struct GameMenuData *menuData) {
  gBG0VOFS = 0;
  gBG0HOFS = 0;
  gBG1VOFS = 0;
  gBG1HOFS = 0;
  gBG2VOFS = 0;
  gBG2HOFS = 0;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
}

extern u8 gTextBlendIndexTable[];
extern u16 gTextBlendAlphaTable[];

__attribute__((section(".text_80253E8")))
void InitGameMenuBlendRegs (struct GameMenuData *menuData) {
  gBLDCNT = 0x8D8;
  gBLDALPHA = gTextBlendAlphaTable[gTextBlendIndexTable[menuData->textAnimationState]];
  gBLDY = 0;
}

__attribute__((section(".text_8025424")))
void UpdateGameMenuBlendRegs (struct GameMenuData *menuData) {
  gBLDCNT = 0x8D8;
  gBLDALPHA = gTextBlendAlphaTable[gTextBlendIndexTable[menuData->textAnimationState]];
  gBLDY = 0;
}

__attribute__((section(".text_8025460")))
void UpdateGameSubMenuBlendRegs (struct GameMenuData *menuData) {
  gBLDCNT = 0xCD8;
  gBLDALPHA = gTextBlendAlphaTable[gTextBlendIndexTable[menuData->textAnimationState]];
  gBLDY = 4;
}

__attribute__((section(".text_8024F6C")))
void DrawNewGamePlusGameMenuScreen (struct GameMenuData *menuData) {
  CopyNewGamePlusCursorOamEntries(menuData);
  UpdateGameSubMenuBlendRegs(menuData);
  REG_BG2CNT = 0x1E0A;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG2_ON;
}

/* Retail pads to the next function with bx lr; 00 00. */
asm(".section .text_8024F6C\n\t.byte 0x70, 0x47, 0, 0\n");

__attribute__((section(".text_8024F40")))
void DrawMainGameMenuScreen (struct GameMenuData *menuData) {
  CopyGameMenuOptionOamEntries(menuData);
  DrawSelectedGameMenuCursorOam(menuData);
  UpdateGameMenuBlendRegs(menuData);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
}

// Placed in its own section so it lands at 0x08025000 between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld).
__attribute__((section(".text_8025000")))
void DrawDifficultyGameMenuScreenAction7 (struct GameMenuData *menuData) {
  CopyDifficultyMenuCursorOamEntries(menuData);
  UpdateGameSubMenuBlendRegs(menuData);
  REG_BG2CNT = 0x1D0A;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG2_ON;
}

__attribute__((section(".text_8024FB8")))
void DrawDifficultyGameMenuScreenAction6 (struct GameMenuData *menuData) {
  CopyDifficultyMenuCursorOamEntries(menuData);
  UpdateGameSubMenuBlendRegs(menuData);
  REG_BG2CNT = 0x1D0A;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG2_ON;
}

extern u8 gGameMenuIndexA[];

__attribute__((section(".text_8025108")))
void HideDifficultyMenuCursorOamEntries(struct GameMenuData *menuData) {
  u32 *dest = (u32 *)(gOamBuffer + 8);
  struct SpriteAnimGroup **tbl = gSpriteAnimGroupTable;
  struct SpriteAnimGroup **entry = &tbl[gGameMenuIndexA[0]];
  ((void (*)(struct SpriteAnimGroup *, u32 *, struct GameMenuData *))HideGameMenuSpriteOamEntries)(*entry, dest, menuData);
  dest -= 4;
  ((void (*)(struct SpriteAnimGroup *, u32 *, struct GameMenuData *))HideGameMenuSpriteOamEntries)(*entry, dest, menuData);
  UpdateGameMenuBlendRegs(menuData);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= 0xFBFF;
}

extern u8 gGameMenuIndexC[];

__attribute__((section(".text_8025048")))
void HideNewGamePlusMenuCursorOamEntries (struct GameMenuData *menuData) {
  u32 *dest = (u32 *)(gOamBuffer + 8);
  struct SpriteAnimGroup **table = gSpriteAnimGroupTable;
  u8 temp = gGameMenuIndexC[0];
  HideGameMenuSpriteOamEntries(table[temp], dest, menuData);
  dest -= 4;
  HideGameMenuSpriteOamEntries(table[temp], dest, menuData);
  UpdateGameMenuBlendRegs(menuData);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= 0xFBFF;
}

// Placed in its own section so it lands at 0x08024ECC between the
// still-asm helpers in asm/main_menu.s (see ldscript.ld).
__attribute__((section(".text_8024ECC")))
void InitGameMenuDisplay (struct GameMenuData *menuData) {
  LoadGameMenuIwramStripTilesAndPalette(menuData);
  LoadGameMenuBgStripTilesAndPalette(menuData);
  LoadGameMenuSecondaryBgTiles(menuData);
  InitGameMenuOamBufferHiddenEntries(menuData);
  CopyGameMenuOptionOamEntries(menuData);
  DrawSelectedGameMenuCursorOam(menuData);
  ResetGameMenuBgScrollOffsets(menuData);
  InitGameMenuBlendRegs(menuData);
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

__attribute__((section(".text_8025168")))
void EmptyFunc_8025168(void) {}
asm(".align 2, 0");

__attribute__((section(".text_802516C")))
void EmptyFunc_802516C(void) {}
asm(".align 2, 0");

__attribute__((section(".text_80250A8")))
void HideDifficultyMenuCursorOamEntriesUnused (struct GameMenuData *menuData) {
  u32 *dest = (u32 *)(gOamBuffer + 8);
  struct SpriteAnimGroup **tbl = gSpriteAnimGroupTable;
  struct SpriteAnimGroup **entry = &tbl[gGameMenuIndexA[0]];
  HideGameMenuSpriteOamEntries(*entry, dest, menuData);
  dest -= 4;
  HideGameMenuSpriteOamEntries(*entry, dest, menuData);
  UpdateGameMenuBlendRegs(menuData);
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= 0xFBFF;
}
asm(".align 2, 0");
