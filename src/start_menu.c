#include "global.h"
#include "debug_tools.h"
#include "mods.h"
#include "mod_settings.h"
#include "ui_mods.h"

#if MOD_MULTIPLE_DECKS
static void DecksMenuInit (void);
static void DecksMenuMain (void);
#endif


static void LoadStartMenuGraphics (void);
static void ReloadStartMenuGraphics (void);
static void VBlankCbStartMenuDisplay (void);
static void VBlankCbStartMenuLoading (void);
static void UpdateCursorPosition (u8);
static void DisplayCostMessage (void);
static void DisplayIncompleteDeckMessage (void);
static void ApplyBlendAndWaitForButtonPress (void);
static void InitStartMenuData (void);

extern unsigned char gStartMenuBgTiles[]; //(also status menu tiles; only the palette is updated)
extern unsigned char gStartMenuCursorTiles[];
extern unsigned short gStartMenuBgPalette[];
extern unsigned short gStartMenuCursorPalette[];
extern unsigned short gRomPalette_005[]; //text palette
extern unsigned short gRomTileRows_003[][30]; // bg tilemap
extern unsigned short gRomTileRows_004[][30];
extern unsigned short gRomTileRows_005[][30];
extern unsigned short gRomTileRows_006[][30];
extern unsigned char gText_DeckMustHave40Cards[];
extern unsigned char gText_CardCostTotal[];
extern unsigned char sText_Status[];
extern unsigned char sText_Trunk[];
extern unsigned char sText_Deck[];

extern u16 gOamBuffer[];

void InitTrunkData (void);
void InitDeckData (void);
void StatusMenu (void);
void TrunkMenuMain (void);
bool8 IsPlayerDeckFull (void);
bool32 IsCostWithinCapacity (void);
u32 IsPlayerDeckNonempty (void);
extern u16 gNewButtons;
void ClearGraphicsBuffers (void);

static void StartMenuMain (void) {
  u8 cursorState = 0;
#if MOD_MULTIPLE_DECKS
  if (MOD_ON(MULTIPLE_DECKS)) {
    DecksMenuMain();
    return;
  }
#endif
  while (1) {
    if (gNewButtons & B_BUTTON) {
      if (!IsPlayerDeckFull()) {
        PlayMusic(SFX_FORBIDDEN);
        DisplayIncompleteDeckMessage();
        ReloadStartMenuGraphics();
      }
      else if (IsCostWithinCapacity()) {
        if (IsPlayerDeckFull() != TRUE || IsCostWithinCapacity() != TRUE)
          goto here;
        else
          break;
      }
      else {
        PlayMusic(SFX_FORBIDDEN);
        DisplayCostMessage();
        ReloadStartMenuGraphics();
      }
    }
    here:
    if (gNewButtons & DPAD_UP && cursorState != 0) {
      PlayMusic(SFX_MOVE_CURSOR);
      cursorState--;
    }
    if (gNewButtons & DPAD_DOWN && cursorState < 2) {
      PlayMusic(SFX_MOVE_CURSOR);
      cursorState++;
    }
    switch (cursorState) {
      case 0:
        if (gNewButtons & A_BUTTON) {
          PlayMusic(SFX_SELECT);
          StatusMenu();
          ReloadStartMenuGraphics();
        }
        break;
      case 1:
        if (gNewButtons & A_BUTTON) {
          PlayMusic(SFX_SELECT);
          TrunkMenuMain();
          LoadStartMenuGraphics();
        }
        break;
      case 2:
        if (gNewButtons & A_BUTTON) {
          if (IsPlayerDeckNonempty() == 1) {
            PlayMusic(SFX_SELECT);
            DeckMenuMain();
            LoadStartMenuGraphics();
          }
          else
            PlayMusic(SFX_FORBIDDEN);
        }
        break;
    }
    UpdateCursorPosition(cursorState);
    LoadOam();
    WaitForVBlank();
  }
  PlayMusic(SFX_CANCEL);
  DisableDisplay();
}

static void LoadStartMenuCursorAndTextGraphics (void) {
  u8 i;
  LZ77UnCompWram(gStartMenuCursorTiles, gBgVram.cbb4);
  for (i = 0; i < 20; i++)
    DmaCopy16(3, gRomTileRows_004[i], gBgVram.sbb1F[i], 60);
  for (i = 0; i < 20; i++)
    DmaCopy16(3, gRomTileRows_005[i], gBgVram.sbb1D[i], 60);
  for (i = 0; i < 20; i++)
    DmaCopy16(3, gRomTileRows_006[i], gBgVram.sbb1C[i], 60);
  CpuCopy16(gStartMenuBgPalette, gPaletteBuffer, 32);
  CpuCopy16(gStartMenuCursorPalette, gPaletteBuffer + 256, 32);
#if MOD_DEBUG_MENU
  ApplyMenuCursor();
#endif
  CopyStringTilesToVRAMBuffer(&gBgVram.cbb2[32], gText_DeckMustHave40Cards, 0x901);
  CopyStringTilesToVRAMBuffer(&gBgVram.cbb2[0x1020], gText_CardCostTotal, 0x901);
  CopyStringTilesToVRAMBuffer(&gBgVram.cbb2[0x5020], sText_Status, 0x901);
  CopyStringTilesToVRAMBuffer(&gBgVram.cbb2[0x52A0], sText_Trunk, 0x901);
  CopyStringTilesToVRAMBuffer(&gBgVram.cbb2[0x5520], sText_Deck, 0x901);
}

static void LoadStartMenuGfxRegs (void) {
  u16 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  REG_BG0CNT = 0x1C09;
  REG_BG1CNT = 0x1D09;
  REG_BG2CNT = 0x1F0E;
  REG_BG3CNT = 0x1E03;
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_DISPCNT = 0x3C00;
  // The do-while wrappers are load-bearing: their loop-depth ref
  // weighting raises the wrapped BG*OFS address pseudos' global-alloc
  // priority so they take r7/ip/r8/r9/sl ahead of gBG3HOFS and the
  // gBG1 pair, matching retail (same idiom as in cutscene.c).
  do { gBG2HOFS = 0xFFB0; } while (0);
  do { gBG2VOFS = 0xFFC8; } while (0);
  gBG3HOFS = 0;
  do { gBG3VOFS = 0; } while (0);
  do { gBG0HOFS = 0; } while (0);
  do { gBG0VOFS = 0; } while (0);
  gBG1HOFS = 0;
  gBG1VOFS = 0;
  LoadBgOffsets();
  REG_WIN0H = 0x38B8;
  REG_WIN0V = 0x2878;
  gBLDCNT = 0xE8;
  gBLDY = 8;
  LoadBlendingRegs();
}

void InitStartMenu (void) {
  FadeOutMusic(1);
  InitStartMenuData();
  PlayMusic(MUSIC_DECK_ADJUSTMENT_MENU);
  StartMenuMain();
  FadeOutMusic(1);
}

void InitStartMenuFromScript (void) {
  InitStartMenuData();
  StartMenuMain();
}

static void LoadStartMenuGraphics (void) {
  u8 i;
  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();
  LZ77UnCompWram(gStartMenuBgTiles, gBgVram.cbb0);
  LoadStartMenuCursorAndTextGraphics();
  for (i = 0; i < 20; i++)
    DmaCopy16(3, gRomTileRows_003[i], gBgVram.sbb1E[i], 60);
  CpuCopy16(gRomPalette_005, &gPaletteBuffer[0xF0], 32);
  SetVBlankCallback(VBlankCbStartMenuDisplay);
  LoadBgVRAM();
  LoadCharblock4();
  LoadPalettes();
  WaitForVBlank();
}

static void ReloadStartMenuGraphics (void) {
  CpuCopy16(gStartMenuBgPalette, gPaletteBuffer, 32);
  CpuCopy16(gStartMenuCursorPalette, gPaletteBuffer + 256, 32);
  LoadStartMenuCursorAndTextGraphics();
  SetVBlankCallback(VBlankCbStartMenuLoading);
  LoadCharblock4();
  LoadCharblock3();
  LoadPalettes();
  SetVBlankCallback(VBlankCbStartMenuDisplay);
  WaitForVBlank();
}

static void VBlankCbStartMenuDisplay (void) {
  *((vu8*)REG_ADDR_WININ) = 0x3C;
  *((vu8*)REG_ADDR_WINOUT) = 8;
  LoadStartMenuGfxRegs();
}

static void VBlankCbStartMenuLoading (void) {
  LoadStartMenuGfxRegs();
}

static void UpdateCursorPosition (u8 cursorPos) {
  u32 *oam = (u32*)&gOamBuffer;
  oam[0] = (cursorPos << 4) + 56 | 0x40400000;
  oam[1] = 0x800;
}

static void DisplayCostMessage (void) {
  REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;
  LoadBgOffsets();
  ApplyBlendAndWaitForButtonPress();
}

static void DisplayIncompleteDeckMessage (void) {
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;
  LoadBgOffsets();
  ApplyBlendAndWaitForButtonPress();
}

static void ApplyBlendAndWaitForButtonPress (void) {
  gBLDCNT = 0xFC;
  gBLDY = 8;
  LoadBlendingRegs();
  WaitForVBlank();
  while (!(gNewButtons & ANY_BUTTON))
    WaitForVBlank();
  WaitForVBlank();
}

static void InitStartMenuData (void) {
#if MOD_MULTIPLE_DECKS
  if (MOD_ON(MULTIPLE_DECKS)) {
    DecksMenuInit();
    return;
  }
#endif
  LoadStartMenuGraphics();
  InitTrunkData();
  InitDeckData();
}

#if MOD_ANTE_VIEWER
/* The start menu's window setup, for the ante list drawn over its background. */
void StartMenuWindowsVBlank (void) {
  VBlankCbStartMenuDisplay();
}
#endif

#if MOD_MULTIPLE_DECKS
#include "mods/start_menu_decks.inc"
#endif
