#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "title_mods.h"

#define OPTION_NEW_GAME 0
#define OPTION_CONTINUE 1

// TODO: this struct is likely used elsewhere too, or at least the substruct.
const struct Unk8E0CD80{
  unsigned char groupFlags;
  unsigned char spriteCount; // number of hardware sprites (subsprites) that make up meta-sprite?
  unsigned char filler2[2];
  struct {unsigned short a, b, c;} * subSprites;
} extern * gTitleSpriteGroups[];

static unsigned char TryStartNewGame (void);
static void FadeOutTitleScreen (void);
static void CopyGfxAndInitGfxRegs (void);
void ClearTitleScreenGraphics (void);
unsigned char TitleScreenChooseOption (void);
unsigned char TitleScreenNewGameOnly (void);
void CopySpriteTilesAndPalette (void);
void ClearTitleScreenOamBuffer (void);
void VBlankCbInitGfxRegs (void);
static unsigned char SwitchOption (unsigned char);
static unsigned char SwitchToOptionContinue (void);
static unsigned short ProcessInput (void);
static void CopyBgGfx (void);
static void UpdateTitleScreenBlendCycle (void);
static void BuildTitleScreenNewGameOnlyOam (void);
static void BuildTitleScreenContinueOptionOam (void);
static void BuildTitleScreenNewGameOptionOam (void);
static void ClearTitleScreenGraphicsBuffers (void);
static void AppendTitleMetaSpriteOamEntries (unsigned char, const struct Unk8E0CD80*, unsigned short*); //TODO change oam type?
static void SetArrowTilemapToYes (void);
static void SetArrowTilemapToNo (void);
static void VBlankCbTitleScreen (void);
static void VBlankCbOptionSwitch (void);
static void VBlankCbNoInput (void);
static void VBlankCbTitleScreenExit (void);
static void VBlankCbTryStartNewGame (void);
static void VBlankCbTryStartNewGameEnd (void);
static void LoadVramAndOam (void);
static void LoadTitleScreenOam (void);

void UpdateFilteredInput_NoRepeat (void);
unsigned char EvaluateSaveCopyStatus (void);
void RepairOrFormatSaveData (unsigned char);
void EraseSaveDataForNewGame (void);
void LoadFirstSaveCopyFromSram (void);

unsigned char LfsrNextByte (void);
void ClearGraphicsBuffers (void);
extern unsigned short gNewButtons;
extern unsigned* gTitleSpriteTiles;
extern unsigned char gText_ReplaceSaveData[];// = "〉No  Yes Saving will  replace the  saved data.               Is that okay?");
                                               
extern unsigned short (*gTitleTileRows)[][30];
extern unsigned* gTitlePalette;
union {
  u8 a[0x4000];
  u16 b[0x2000];
} extern gVr;

extern u16 gOamBuffer[];
struct {
  unsigned short scrollIndex;
  unsigned short scrollPhase;
}extern * gTitleScrollPos;
extern unsigned short gTitleBldAlphaTable[];
extern unsigned char* gTitleTilesEnglish; // array of 1 element? only english is present? (NEW GAME sprite tiles)
extern unsigned short* gTitlePaletteNewGame; // ^ (NEW GAME sprite palette) 

unsigned char TitleScreenChooseOption (void) {
  unsigned char option = OPTION_CONTINUE;
  unsigned keepProcessing;
  unsigned short newButton;
  CopyGfxAndInitGfxRegs();
  BuildTitleScreenContinueOptionOam();
  LoadVramAndOam();
  SetVBlankCallback(VBlankCbTitleScreen);
  PlayMusic(MUSIC_TITLE_SCREEN);
  WaitForVBlank();
  keepProcessing = 1;
  while (keepProcessing == 1) {
    LfsrNextByte();
    newButton = ProcessInput();
    if (newButton == A_BUTTON) {
      if (option != OPTION_NEW_GAME || !TryStartNewGame()) {
        keepProcessing = 0;
        FadeOutMusic(1);
      }
    }
    else if (newButton == B_BUTTON) {
      PlayMusic(SFX_MOVE_CURSOR);
      option = SwitchToOptionContinue();
      LoadTitleScreenOam();
      SetVBlankCallback(VBlankCbOptionSwitch);
      WaitForVBlank();
    }
    else if (newButton == SELECT_BUTTON) {
      PlayMusic(SFX_MOVE_CURSOR);
      option = SwitchOption(option);
      LoadTitleScreenOam();
      SetVBlankCallback(VBlankCbOptionSwitch);
      WaitForVBlank();
    }
    else {
#if MOD_TITLE_VIDEO
      if (MOD_ON(TITLE_VIDEO))
        TickTitleVideoTimer();
#endif
      UpdateTitleScreenBlendCycle();
      SetVBlankCallback(VBlankCbNoInput);
      WaitForVBlank();
    }
  }
  UpdateTitleScreenBlendCycle();
  SetVBlankCallback(VBlankCbNoInput);
  WaitForVBlank();
  PlayMusic(SFX_TITLE_SCREEN_SELECT);
  FadeOutTitleScreen();
  return option;
}

static unsigned char TryStartNewGame (void) {
  unsigned char choseNo = 1;
  unsigned keepProcessing;
  PlayMusic(SFX_CODE_ENTRY_SUCCESS);
  SetVBlankCallback(VBlankCbTryStartNewGame);
  WaitForVBlank();
  SetArrowTilemapToNo();
  LoadCharblock3();
  keepProcessing = 1;
  while (keepProcessing == 1) {
    switch (ProcessInput()) {
      case NEW_B_BUTTON:
        choseNo = 1;
        keepProcessing = 0;
        break;
      case NEW_A_BUTTON:
        keepProcessing = 0;
        break;
      case NEW_DPAD_UP:
        choseNo = 1;
        SetArrowTilemapToNo();
        PlayMusic(SFX_MOVE_CURSOR);
        WaitForVBlank();
        LoadCharblock3();
        break;
      case NEW_DPAD_DOWN:
        choseNo = 0;
        SetArrowTilemapToYes();
        PlayMusic(SFX_MOVE_CURSOR);
        WaitForVBlank();
        LoadCharblock3();
        break;
      default:
        WaitForVBlank();
        LoadCharblock3();
        break;
    }
  }
  if (choseNo == 1)
    PlayMusic(SFX_CANCEL);
  SetVBlankCallback(VBlankCbTryStartNewGameEnd);
  WaitForVBlank();
  return choseNo;
}

static void FadeOutTitleScreen (void) {
  unsigned short r7 = gBLDALPHA & 0x1F;
  unsigned short r4 = (gBLDALPHA & 0x1F00) >> 8;
  unsigned short r6 = 0;
  unsigned char r5 = 0;
  while (r6 < 16) {
    if (!r5) {
      if (r7)
        r7--;
      if (r4)
        r4--;
      gBLDALPHA = ((r4 << 8) & 0x1F00) | (r7 & 0x1F);
      gBLDY = r6 & 0x1F;
      r6++;
    }
    if (r5 < 3)
      r5++;
    else
      r5 = 0;
    SetVBlankCallback(VBlankCbNoInput);
    WaitForVBlank();
  }
}

void TitleScreenMain (void) {
  unsigned char option;
  if (!EvaluateSaveCopyStatus())
    option = TitleScreenNewGameOnly();
  else
    option = TitleScreenChooseOption();
  if (option == OPTION_NEW_GAME) {
    EraseSaveDataForNewGame();
    ClearTitleScreenGraphics();
  }
  else {
    RepairOrFormatSaveData(EvaluateSaveCopyStatus());
    LoadFirstSaveCopyFromSram();
    ClearTitleScreenGraphics();
    GameMenuMain();
  }
}

static void CopyGfxAndInitGfxRegs (void) {
  CopyBgGfx();
#if MOD_CUSTOM_TITLE
  if (MOD_ON(CUSTOM_TITLE))
    LoadCustomTitleBackground();
#endif
#if MOD_TITLE_VIDEO
  ResetTitleVideoTimer();
#endif
  CopySpriteTilesAndPalette();
  ClearTitleScreenOamBuffer();
  SetVBlankCallback(VBlankCbInitGfxRegs);
  WaitForVBlank();
}

void ClearTitleScreenGraphics (void) {
  ClearTitleScreenGraphicsBuffers();
  SetVBlankCallback(VBlankCbTitleScreenExit);
  WaitForVBlank();
}

unsigned char TitleScreenNewGameOnly (void) {
  CopyGfxAndInitGfxRegs();
  BuildTitleScreenNewGameOnlyOam();
  LoadVramAndOam();
  SetVBlankCallback(VBlankCbTitleScreen);
  PlayMusic(MUSIC_TITLE_SCREEN);
  WaitForVBlank();
  while (1) {
    LfsrNextByte();
    if (ProcessInput() == 1)
      break;
#if MOD_TITLE_VIDEO
    if (MOD_ON(TITLE_VIDEO))
      TickTitleVideoTimer();
#endif
    UpdateTitleScreenBlendCycle();
    SetVBlankCallback(VBlankCbNoInput);
    WaitForVBlank();
  }
  FadeOutMusic(1);
  UpdateTitleScreenBlendCycle();
  SetVBlankCallback(VBlankCbNoInput);
  WaitForVBlank();
  PlayMusic(SFX_TITLE_SCREEN_SELECT);
  FadeOutTitleScreen();
  return OPTION_NEW_GAME;
}

static unsigned char SwitchOption (unsigned char option) {
  if (option == OPTION_CONTINUE) {
    option = OPTION_NEW_GAME;
    BuildTitleScreenNewGameOptionOam();
  }
  else {
    option = OPTION_CONTINUE;
    BuildTitleScreenContinueOptionOam();
  }
  return option;
}

static unsigned char SwitchToOptionContinue (void) {
  BuildTitleScreenContinueOptionOam();
  return OPTION_CONTINUE;
}

static unsigned short ProcessInput (void) {
  unsigned char i;
  unsigned short mask;
  unsigned short ret = 0;
  UpdateFilteredInput_NoRepeat();
  mask = 1;
  if (gNewButtons & ANY_BUTTON) {
    for (i = 0; i < NUM_BUTTONS; i++) {
      if (gNewButtons & mask)
        ret = mask;
      mask <<= 1;
    }
  }
  return ret;
}

static void CopyBgGfx (void) {
  unsigned i;
  unsigned char* lang = &gLanguage; //TODO: fakematch?
  LZ77UnCompWram(gTitleSpriteTiles, gVr.b);
  CopyStringTilesToVRAMBuffer(gVr.a + 0xC000, gText_ReplaceSaveData, 0x4FF);
  switch (*lang) {
    case 1:
      for (i = 0; i < 20; i++)
        CpuCopy32((*gTitleTileRows)[i], gVr.a + 0xF800 + i * 64, 60);
      break;
    case 2:
      for (i = 0; i < 20; i++)
        CpuCopy32((*gTitleTileRows)[i], gVr.a + 0xF800 + i * 64, 60);
      break;
    case 3:
      for (i = 0; i < 20; i++)
        CpuCopy32((*gTitleTileRows)[i], gVr.a + 0xF800 + i * 64, 60);
      break;
    case 4:
      for (i = 0; i < 20; i++)
        CpuCopy32((*gTitleTileRows)[i], gVr.a + 0xF800 + i * 64, 60);
      break;
    default:
      for (i = 0; i < 20; i++)
        CpuCopy32((*gTitleTileRows)[i], gVr.a + 0xF800 + i * 64, 60);
      break;
  }
  for (i = 0; i < 20; i++)
    CpuFill32(0, gVr.a + 0xF000 + i * 64, 60);
  for (i = 0; i < 4; i++) {
    gVr.b[0x796E + i] = i + 2; //No
    gVr.b[0x798E + i] = i + 6; //Yes
  }
  for (i = 0; i < 13; i++) {
    gVr.b[0x78A9 + i] = i + 10;
    gVr.b[0x78C9 + i] = i + 23;
    gVr.b[0x78E9 + i] = i + 36;
    gVr.b[0x7909 + i] = i + 49;
    gVr.b[0x7929 + i] = i + 62;
  }
  switch (gLanguage) {
    case 1:
      CpuCopy32(gTitlePalette, gPaletteBuffer, 512);
      break;
    case 2:
      CpuCopy32(gTitlePalette, gPaletteBuffer, 512);
      break;
    case 3:
      CpuCopy32(gTitlePalette, gPaletteBuffer, 512);
      break;
    case 4:
      CpuCopy32(gTitlePalette, gPaletteBuffer, 512);
      break;
    default:
      CpuCopy32(gTitlePalette, gPaletteBuffer, 512);
      break;
  }
}

void ClearTitleScreenOamBuffer (void) {
  unsigned i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  gTitleScrollPos->scrollIndex = 0;
  gTitleScrollPos->scrollPhase = 0;
}

static void UpdateTitleScreenBlendCycle (void) {
  if (!gTitleScrollPos->scrollPhase) {
    if (gTitleScrollPos->scrollIndex > 29)
      gTitleScrollPos->scrollIndex = 0;
    gBLDALPHA = (gTitleBldAlphaTable[gTitleScrollPos->scrollIndex] & 0xF) | 0x1000;
    gTitleScrollPos->scrollPhase = 0;
    gTitleScrollPos->scrollIndex++;
  }
  else
    gTitleScrollPos->scrollPhase++;
}

static void BuildTitleScreenNewGameOnlyOam (void) {
  unsigned i;
  unsigned short* oam = gOamBuffer;
  unsigned char r4 = gTitleSpriteGroups[0]->spriteCount;
  AppendTitleMetaSpriteOamEntries(r4, gTitleSpriteGroups[0], oam);
  for (i = 0; i < r4; i++)
    oam += 4;
  r4 = gTitleSpriteGroups[4]->spriteCount;
  AppendTitleMetaSpriteOamEntries(r4, gTitleSpriteGroups[4], oam);
  *(unsigned long*)oam |= 0x400;
}

static void BuildTitleScreenContinueOptionOam (void) {
  unsigned i;
  unsigned short* oam = gOamBuffer;
  unsigned char r4 = gTitleSpriteGroups[2]->spriteCount;
  AppendTitleMetaSpriteOamEntries(r4, gTitleSpriteGroups[2], oam);
  for (i = 0; i < r4; i++)
    oam += 4;
  r4 = gTitleSpriteGroups[1]->spriteCount;
  AppendTitleMetaSpriteOamEntries(r4, gTitleSpriteGroups[1], oam);
  for (i = 0; i < r4; i++)
    oam += 4;
  r4 = gTitleSpriteGroups[5]->spriteCount;
  AppendTitleMetaSpriteOamEntries(r4, gTitleSpriteGroups[5], oam);
  *(unsigned long*)oam |= 0x400;
}

static void BuildTitleScreenNewGameOptionOam (void) {
  unsigned i;
  const struct Unk8E0CD80* spriteGroup = gTitleSpriteGroups[0];
  unsigned short* oam = gOamBuffer;
  unsigned char r4 = spriteGroup->spriteCount;
  AppendTitleMetaSpriteOamEntries(r4, spriteGroup, oam);
  spriteGroup = gTitleSpriteGroups[3];
  for (i = 0; i < r4; i++)
    oam += 4;
  r4 = spriteGroup->spriteCount;
  AppendTitleMetaSpriteOamEntries(r4, spriteGroup, oam);
  for (i = 0; i < r4; i++)
    oam += 4;
  r4 = gTitleSpriteGroups[4]->spriteCount;
  AppendTitleMetaSpriteOamEntries(r4, gTitleSpriteGroups[4], oam);
  *(unsigned long*)oam |= 0x400;
}

void CopySpriteTilesAndPalette (void) {
  CopySpriteTilesToObjCharBuffer(0, gTitleTilesEnglish, 0x100);
  CpuCopy32(gTitlePaletteNewGame, gPaletteBuffer + 256, 96);
}

static void ClearTitleScreenGraphicsBuffers (void) {
  ClearGraphicsBuffers();
}

static void AppendTitleMetaSpriteOamEntries (unsigned char arg0, const struct Unk8E0CD80* arg1, unsigned short* arg2) {
  unsigned i;
  for (i = 0; i < arg0; i++) {
    *arg2++ = arg1->subSprites[i].a;
    *arg2++ = arg1->subSprites[i].b;
    *arg2++ = arg1->subSprites[i].c | 0x400;
    *arg2++ = 0;
  }
}

static void SetArrowTilemapToYes (void) {
  gVr.b[0x796D] = 0;
  gVr.b[0x798D] = 1;
}

static void SetArrowTilemapToNo (void) {
  gVr.b[0x796D] = 1;
  gVr.b[0x798D] = 0;
}

void VBlankCbInitGfxRegs (void) {
  DisableDisplay();
  gBLDCNT = 0x8D8;
  gBLDALPHA = 0x1000;
  gBLDY = 0;
  LoadBlendingRegs();
  REG_WIN0H = 0x40B8;
  REG_WIN0V = 0x2070;
  REG_WININ = 0x3F;
  REG_WINOUT = 0x1F;
  REG_BG0CNT = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(3) | BGCNT_256COLOR | BGCNT_SCREENBASE(30);
  REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_256COLOR | BGCNT_SCREENBASE(31);
  gBG0VOFS = 0;
  gBG0HOFS = 0;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
  LoadBgOffsets();
}

static void VBlankCbTitleScreen (void) {
  LoadPalettes();
  REG_DISPCNT = DISPCNT_BG3_ON | DISPCNT_OBJ_ON;
}

static void VBlankCbOptionSwitch (void) {
  LoadBlendingRegs();
}

static void VBlankCbNoInput (void) {
  LoadBlendingRegs();
}

static void VBlankCbTitleScreenExit (void) {
  LoadPalettes();
}

static void VBlankCbTryStartNewGame (void) {
  REG_DISPCNT |= DISPCNT_BG0_ON | DISPCNT_WIN0_ON;
  gBLDY = 10;
  LoadBlendingRegs();
}

static void VBlankCbTryStartNewGameEnd (void) {
  REG_DISPCNT &= ~(DISPCNT_BG0_ON | DISPCNT_WIN0_ON);
  gBLDY = 0;
  LoadBlendingRegs();
}

static void LoadVramAndOam (void) {
  LoadVRAM();
  LoadOam();
}

static void LoadTitleScreenOam (void) {
  LoadOam();
}
