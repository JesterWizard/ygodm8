#include "global.h"
#include "mods.h"
#include "mod_settings.h"

extern const signed short sin_cos_table[]; //TODO: move to header

// unused after initialization?
signed short gSinCosScaled[/*ARRAY_COUNT(sin_cos_table)*/228];

static void InitCredits (void);
static void RefreshCreditsDisplayOnVBlank (void);
static void SetCreditsBackgroundControl (unsigned char);
void ReshefVisionMain (void);
static void InitReshefVisionGraphics (void);
static void LoadReshefVisionFlameSpriteGraphics (void);
static void ApplyReshefVisionFlamePaletteFade (void);
static void ApplyReshefVisionMainPaletteFade (void);
static void ApplyReshefVisionObjectPalette2Fade (void);
static void AdvanceReshefVisionAffineZoom (void);
static void ProcessReshefVisionBackgroundSlideshow (void);
static void LoadReshefVisionBackgroundSlide (unsigned char);
static void UpdateReshefVisionOam (void);
static void UpdateReshefVisionBg2AffineMatrix (void);
static void UpdateReshefVisionSpriteAffineMatrix (void);
static void SetupReshefVisionDisplayOnVBlank (void);
void RunFullIntroCutscene (void);
void RunBurningReshef1Cutscene (void);
void RunGodCardsTurnToStoneCutscene (void);
void RunBurningReshef2AndSolChevalskyCutscene (void);
void RunMillenniumItemsScatterCutscene (void);
void RunPegasusBeforeCreditsCutscene (void);
void RunIntroSegmentsThreeFourFiveCutscene (void);
static void ProcessBurningReshef1Scene (void);
static void ProcessGodCardsTurnToStoneScene (void);
static void ProcessBurningReshef2AndSolChevalskyScene (void);
static void ProcessMillenniumItemsScatterScene (void);
static void ProcessPegasusBeforeCreditsScene (void);
static void InitCommonIntroCutsceneGraphics (void);
static void InitGodCardsTurnToStoneGraphics (void);
static void InitBurningReshef2AndSolChevalskyGraphics (void);
static void InitMillenniumItemsScatterGraphics (void);
static void InitPegasusBeforeCreditsGraphics (void);
static void UpdateBurningReshef1BackgroundAnimation (void);
static void UpdateBurningReshef2BackgroundAnimation (void);
static void UpdateMillenniumItemsScatterBackgroundAnimation (void);
static void LoadBurningReshefBackground2Frame (unsigned char);
static void LoadBurningReshefBackground3Frame (unsigned char);
static void LoadMillenniumItemsScatterBackgroundFrame (unsigned char);
static void LoadBurningReshef1SpriteGraphics (void);
static void LoadBurningReshef2SpriteGraphics (void);
static void LoadMillenniumItemsScatterSpriteGraphics (void);
static void UpdateGodCardsTurnToStoneOam (void);
void WriteMillenniumItemsScatterOamAffineDouble (void);
void WriteMillenniumItemsScatterOamAffineErase (void);
void UpdateIntroCutsceneAffineMatrices (void);
void ApplyStoredIntroSpritePaletteFade (void);
void ApplyIntroCutsceneSecondaryPaletteFade (void);
void ApplyIntroCutsceneFinalPaletteFade (void);
void ShiftMillenniumItemsScatterPalette (void);
void SetupCommonIntroDisplayOnVBlank (void);
void SetupGodCardsTurnToStoneDisplayOnVBlank (void);
void SetupBurningReshef2AndPegasusDisplayOnVBlank (void);
void SetupMillenniumItemsScatterDisplayOnVBlank (void);
void ClearIntroCutsceneSharedMemory (void);
void LoadGodCardsTurnToStoneSpriteGraphics (void);
void CopyCutsceneOamEntries15 (void);
void CopyCutsceneOamEntries39 (void);
void RefreshMillenniumItemsScatterOam (void);




void FadeOutAllMusic (u16);
void UpdateButtonRepeatState (void);



extern const unsigned short gRomTileRows_002[][30];
extern const unsigned short gRomPalette_001[];



// these belong in a different file since they're near the end of all .rodata
extern const u16 gRomTileRows_015[][45];
extern const u16 gRomTileRows_016[][45];
extern const u16 gRomTileRows_017[][45];
extern const u16 gRomTileRows_018[][45];
extern const u16 gRomTileRows_019[][15];
extern const u16 gRomTileRows_020[][15];
extern const u16 gRomTileRows_021[][15];
extern const u32 gRomLz_004[];
extern const u32 gLzTilesI[];
extern const u32 gLzTilesH[];
extern const u32 gRomLz_005[];
extern const unsigned short gRomPalette_009[];
extern const unsigned char gFireFlameTiles[]; // fire/flames tiles
extern const unsigned char gRomSpriteTiles_001[];
extern const unsigned char gRomSpriteTiles_002[];
extern const unsigned short gPalette48Colors[]; // 48 colors total; third palette (16 colors) is a duplicate of the first


extern const u32 gLzTilesC[];
extern const u32 gLzTilesG[];


extern const u32 gLzTilesB[];
extern const u32 gLzTilesF[];


extern const u16 gPaletteBlockG[];
extern const u16 gRomPalette_010[];



extern const u32 gRomLz_006[];
extern const u32 gRomLz_007[];
extern const u32 gLzTilesA[];
extern const u32 gLzTilesE[];
extern const u32 gLzTilesD[];
extern const unsigned char gRomSpriteTiles_003[];
extern const unsigned char gRomSpriteTiles_004[];
extern const unsigned char gRomSpriteTiles_008[];
extern const unsigned char gRomSpriteTiles_005[];
extern const unsigned char gRomSpriteTiles_006[];
extern const unsigned char gRomSpriteTiles_007[];

extern const u16 gPaletteBlockF[];
extern const u16 gTrunkTileRowsD[][30];
extern const u16 gRomTileRows_022[][30];


extern const u16 gTrunkTileRowsC[][30];
extern const u16 gRomTileRows_023[][30];
extern const u16 gRomTileRows_024[][30];
extern const u16 gRomTileRows_025[][30];
extern const u16 gRomTileRows_026[][30];
extern const u16 gTrunkTileRowsB[][30];
extern const u16 gRomTileRows_027[][30];
extern const u16 gRomTileRows_028[][30];



extern const u32* CONST_DATA gCutsceneLzTilesC[];
extern const u32* CONST_DATA gCutsceneLzTilesB[];
extern const u32* CONST_DATA gCutsceneLzTilesA[];

extern u16 (*gCutsceneTileRowsC[])[30];
extern u16 (*gCutsceneTileRowsB[])[30];
extern u16 (*gCutsceneTileRowsA[])[30];


struct Credits {
  u32 state;
  u16 frameCounter;
  u16 stateTimer;
  u16 pageIndex;
  u8 blendWeight;
};

extern struct Credits* gCreditsData;
struct OamFrameHolder {
  u8 duration;
  u8 filler1[3];
  struct Oam123 {
    u16 attr0;
    u16 attr1;
    u16 attr2;
  }* sprites;
};

extern struct OamFrameHolder * const gCutsceneOamFramesA[];
extern struct OamFrameHolder * const gCutsceneOamFramesB;
extern struct OamFrameHolder * const gCutsceneOamFramesC[];
extern struct {
  u32 filler0;
  u16 (*oamEntries)[4];
} *gCutsceneHolder;
extern u16 (*gCreditsTilemaps[])[30];
extern const u8 gCreditsPageTable[][2];
extern u8 gSharedMem[];
void bzero (void*, unsigned);
s16 fix_inverse (s16);
s16 fix_mul (s16, s16);
extern u16 gOamBuffer[];
extern u16 gCreditsPalette[];
void ClearGraphicsBuffers (void);
extern u32 gCreditsTileset[];
void WaitForHBlank (void);



struct ReshefVisionState {
  u32 state;
  u32 subState;
  u16 slideTimer;
  u8 animTimer;
  u8 animFrame;
  u8 fillerC[2];
  s8 paletteRed[16];
  s8 paletteGreen[16];
  s8 paletteBlue[16];
  u8 fadeLevel;
  u8 mainPaletteFade;
  u8 objectPaletteFade;
  u8 angle;
  u8 flameScrollX;
  u8 filler43;
  u16 zoomPhase;
  u16 zoomStep;
  u8 particleX[14];
  u8 particleY[14];
  u8 particleVelX[14];
  u8 particleVelY[14];
  u16 frameCounter;
  u16 scaleX;
  u16 scaleY;
} extern * gCutsceneZoomState;
struct IntroCutsceneState {
  u32 state;
  u32 altSubState;
  u8 subState;
  u8 filler9;
  u16 frameCounter;
  u16 layerFlags[3];
  u16 stepCounter;
  u8 bgFrameIndex;
  u8 filler15;
  u16 paletteCache[16];
  s8 paletteRed[96];
  s8 paletteGreen[96];
  s8 paletteBlue[96];
  u8 fadeLevel1;
  u8 fadeLevel2;
  u8 fadeInLevel;
  u8 filler159;
  u16 yScrollOffsets[24];
  u8 xScrollOffsets[24];
  u8 staggerCounter1;
  u8 staggerCounter2;
  u8 staggerCounter3;
  u8 filler1A5;
  u16 scrollStep;
  u8 angleAccum;
  u8 filler1A9;
  u16 oamWordCache[9][3];
  u8 filler1E0[6];
  u8 grayscaleDone[3];
  u8 filler1E9;
  u16 affineScaleX[3];
  u16 mainScaleX;
  u16 affineScaleY[3];
  u16 mainScaleY;
  u8 filler1FA[2];
  u16 dispatcherFrameCounter;
  u8 isDone;
} extern * gCutsceneSpriteState;


enum CutsceneIds {
  RESHEF_VISION,                      //
  BURNING_RESHEF_2_AND_SOL_CHEVALSKY, // intro segment 4
  CREDITS_CUTSCENE,                   //
  BURNING_RESHEF_1,                   // intro segment 1
  GOD_CARDS_TURN_TO_STONE,            // intro segment 2
  MILLENNIUM_ITEMS_SCATTER,           // intro segment 3
  INTRO_SEGMENTS_3_4_5,               // 3, 4, 5 consecutively?
  PEGASUS_BEFORE_CREDITS,             // no flames, just his face
  INTRO_CUTSCENE,                     // full intro: 3, 4, 5, 1 consecutively
};

void CreditsMain (void) {
  InitCredits();
  while (1) {
    switch (gCreditsData->state) {
      case 0:
        if (++gCreditsData->stateTimer > 60) {
          gCreditsData->blendWeight = 0;
          gBLDALPHA = (16 - gCreditsData->blendWeight) << 8 | gCreditsData->blendWeight;
          LoadBlendingRegs();
          gCreditsData->stateTimer = 0;
          gCreditsData->state = 1;
        }
        break;
      case 1:
        gBG0VOFS = 448;
        LoadBgOffsets();
        gCreditsData->state = 2;
        break;
      case 2:
        if (gCreditsData->frameCounter % 2 == 0) {
          gBG0VOFS++;
          gBG1VOFS++;
          LoadBgOffsets();
        }
        if (gCreditsData->blendWeight < 16 && gCreditsData->frameCounter % 8 == 0) {
          gCreditsData->blendWeight++;
          gBLDALPHA = (16 - gCreditsData->blendWeight) << 8 | gCreditsData->blendWeight;
          LoadBlendingRegs();
        }
        if (gBG0VOFS % 512 == 0) {
          if (gCreditsData->pageIndex < 16)
            gCreditsData->pageIndex++;
          else
            gCreditsData->pageIndex = 0;
          if (gCreditsData->pageIndex < 15) {
            u8 i;
            CpuFastFill(0, gBgVram.sbb1E, 0x800);
            for (i = 0; i < gCreditsPageTable[gCreditsData->pageIndex][1]; i++)
              CpuCopy16(gCreditsTilemaps[gCreditsData->pageIndex][i], &gBgVram.sbb1E[gCreditsPageTable[gCreditsData->pageIndex][0] + i], 62);
            switch (gCreditsData->pageIndex) {
              case 10:
                SetCreditsBackgroundControl(2);
                break;
              case 12:
                SetCreditsBackgroundControl(0);
                break;
            }
          }
          LoadBgVRAM();
          gBG0VOFS = 0;
          gCreditsData->state = 3;
        }
        break;
      case 3:
        LoadBgOffsets();
        if (++gCreditsData->stateTimer > 270) {
          if (gCreditsData->pageIndex < 16) {
            gCreditsData->state = 4;
            gBG1VOFS = 448;
            LoadBgOffsets();
          }
          else
            gCreditsData->state = 9;
          gCreditsData->stateTimer = 0;
        }
        break;
      case 4:
        if (gCreditsData->frameCounter % 2 == 0) {
          gBG0VOFS++;
          gBG1VOFS++;
          LoadBgOffsets();
        }
        if (gCreditsData->blendWeight != 0 && gCreditsData->frameCounter % 8 == 0) {
          gCreditsData->blendWeight--;
          gBLDALPHA = (16 - gCreditsData->blendWeight) << 8 | gCreditsData->blendWeight;
          LoadBlendingRegs();
        }
        if (gBG1VOFS % 512 == 0) {
          u8 i;
          if (gCreditsData->pageIndex < 16)
            gCreditsData->pageIndex++;
          else
            gCreditsData->pageIndex = 0;
          CpuFastFill(0, gBgVram.sbb1F, 0x800);
          for (i = 0; i < gCreditsPageTable[gCreditsData->pageIndex][1]; i++)
            CpuCopy16(gCreditsTilemaps[gCreditsData->pageIndex][i], &gBgVram.sbb1F[gCreditsPageTable[gCreditsData->pageIndex][0] + i], 62);
          switch (gCreditsData->pageIndex) {
            case 10:
              SetCreditsBackgroundControl(1);
              break;
            case 12:
              SetCreditsBackgroundControl(0);
              break;
          }
          LoadBgVRAM();
          gBG1VOFS = 0;
          gCreditsData->state = 7;
        }
        break;
      case 7:
        LoadBgOffsets();
        if (++gCreditsData->stateTimer > 270) {
          if (gCreditsData->pageIndex < 16) {
            gBG0VOFS = 448;
            LoadBgOffsets();
            gCreditsData->state = 8;
          }
          else
            gCreditsData->state = 9;
          gCreditsData->stateTimer = 0;
        }
        break;
      case 8:
        if (gCreditsData->frameCounter % 2 == 0) {
          gBG0VOFS++;
          gBG1VOFS++;
          LoadBgOffsets();
        }
        if (gCreditsData->blendWeight < 16 && gCreditsData->frameCounter % 8 == 0) {
          gCreditsData->blendWeight++;
          gBLDALPHA = (16 - gCreditsData->blendWeight) << 8 | gCreditsData->blendWeight;
          LoadBlendingRegs();
        }
        if (gBG0VOFS % 512 == 0) {
          if (gCreditsData->pageIndex < 16)
            gCreditsData->pageIndex++;
          else
            gCreditsData->pageIndex = 0;
          {
            u8 i;
            CpuFastFill(0, gBgVram.sbb1E, 0x800);
            for (i = 0; i < gCreditsPageTable[gCreditsData->pageIndex][1]; i++)
              CpuCopy16(gCreditsTilemaps[gCreditsData->pageIndex][i], &gBgVram.sbb1E[gCreditsPageTable[gCreditsData->pageIndex][0] + i], 62);
            switch (gCreditsData->pageIndex) {
              case 10:
                SetCreditsBackgroundControl(2);
                break;
              case 12:
                SetCreditsBackgroundControl(0);
                break;
            }
            LoadBgVRAM();
            gBG0VOFS = 0;
            gCreditsData->state = 3;
          }
        }
        break;
      case 9:
        break;
      default:
        gCreditsData->state = 0;
        break;
    }
    WaitForVBlank();
    gCreditsData->frameCounter++;
  }
}

static void InitCredits (void) {
  u8 i;
  bzero(gSharedMem, 0x4314);
  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();
  PlayMusic(MUSIC_CREDITS);
  CpuCopy16(gCreditsPalette, gPaletteBuffer, 0x200);
  LZ77UnCompWram(gCreditsTileset, gBgVram.cbb0);
  CpuFastCopy(gBgVram.cbb0, gBgVram.cbb0 + 0x8000, 32);
  CpuFastFill(0, gBgVram.cbb0 + 0xF000, 0x800);
  CpuFastFill(0, gBgVram.cbb0 + 0xF800, 0x800);
  for (i = 0; i < gCreditsPageTable[0][1]; i++)
    CpuCopy16(gCreditsTilemaps[0][i], &gBgVram.sbb1F[gCreditsPageTable[0][0] + i], 62);
  LoadBgVRAM();
  LoadPalettes();
  SetVBlankCallback(RefreshCreditsDisplayOnVBlank);
  WaitForVBlank();
}

static void RefreshCreditsDisplayOnVBlank (void) {
  u16 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  REG_BG0CNT = 0x1F00;
  REG_BG1CNT = 0x1E01;
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_BG1_ON;
  gBG0HOFS = 0;
  gBG0VOFS = 0x1C0;
  gBG1HOFS = 0;
  gBG1VOFS = 0;
  LoadBgOffsets();
  gBLDCNT = 0x241;
  gBLDALPHA = 0;
  LoadBlendingRegs();
}

static void SetCreditsBackgroundControl (unsigned char arg0) {
  switch (arg0) {
    case 1:
      REG_BG0CNT = 0x1F08;
      REG_BG1CNT = 0x1E01;
      break;
    case 2:
      REG_BG0CNT = 0x1F00;
      REG_BG1CNT = 0x1E09;
      break;
    default:
      REG_BG0CNT = 0x1F00;
      REG_BG1CNT = 0x1E01;
      break;
  }
}

void StartCutscene (u8 cutscene) {
  switch (cutscene) {
    case RESHEF_VISION:
      ReshefVisionMain();
      break;
    case BURNING_RESHEF_2_AND_SOL_CHEVALSKY:
      RunBurningReshef2AndSolChevalskyCutscene();
      break;
    case CREDITS_CUTSCENE:
      CreditsMain();
      break;
    case BURNING_RESHEF_1:
      RunBurningReshef1Cutscene();
      break;
    case GOD_CARDS_TURN_TO_STONE:
      RunGodCardsTurnToStoneCutscene();
      break;
    case MILLENNIUM_ITEMS_SCATTER:
      RunMillenniumItemsScatterCutscene();
      break;
    case INTRO_SEGMENTS_3_4_5:
      RunIntroSegmentsThreeFourFiveCutscene();
      break;
    case PEGASUS_BEFORE_CREDITS:
      RunPegasusBeforeCreditsCutscene();
      break;
    case INTRO_CUTSCENE:
#if MOD_SKIP_OPENING
      if (MOD_ON(SKIP_OPENING))
        SetFlag(0x8); // the new-game script then goes straight to free roam
      else
#endif
      RunFullIntroCutscene();
      break;
  }
  REG_DISPCNT = 0;
}

// Yugi reshef vision
void ReshefVisionMain (void) {
  u8 i;
  s16 r5;
  u8 r6 = 16, r7 = 16;
  PlayMusic(MUSIC_600);
  PlayMusic(MUSIC_353);
  InitReshefVisionGraphics();
  while (1) {
    switch (gCutsceneZoomState->subState) {
      case 0:
        gCutsceneZoomState->fadeLevel = 128;
        ApplyReshefVisionFlamePaletteFade();
        LoadPalettes();
        r5 = 0;
        gCutsceneZoomState->subState++;
        break;
      case 1:
        if (r5 % 3 == 0) {
          if (gCutsceneZoomState->fadeLevel)
            gCutsceneZoomState->fadeLevel -= 2;
          ApplyReshefVisionFlamePaletteFade();
          LoadPalettes();
        }
        r5++;
        if (!gCutsceneZoomState->fadeLevel) {
          r5 = 0;
          gCutsceneZoomState->subState++;
        }
        break;
      case 2:
        AdvanceReshefVisionAffineZoom();
        if (!(r5 & 0x10)) {
          if (gCutsceneZoomState->fadeLevel < 128)
            gCutsceneZoomState->fadeLevel += 2;
          ApplyReshefVisionFlamePaletteFade();
        }
        else {
          if (gCutsceneZoomState->fadeLevel)
            gCutsceneZoomState->fadeLevel -= 2;
          ApplyReshefVisionFlamePaletteFade();
        }
        LoadPalettes();
        if (gCutsceneZoomState->scaleX == 256)
          gCutsceneZoomState->subState++;
        r5++;
        break;
      case 3:
        ProcessReshefVisionBackgroundSlideshow();
        if (gCutsceneZoomState->fadeLevel < 128)
          gCutsceneZoomState->fadeLevel += 2;
        if (gCutsceneZoomState->state == 5) {
          gCutsceneZoomState->subState++;
          r5 = 0;
        }
        ApplyReshefVisionFlamePaletteFade();
        LoadPalettes();
        break;
      case 4:
        if (gCutsceneZoomState->fadeLevel < 128)
          gCutsceneZoomState->fadeLevel += 2;
        ApplyReshefVisionFlamePaletteFade();
        LoadPalettes();
        if (r5 > 60) {
          gCutsceneZoomState->subState++;
          r5 = 0;
        }
        r5++;
        break;
      case 5:
        if (r5 % 4 == 0) {
          gCutsceneZoomState->mainPaletteFade++;
          ApplyReshefVisionMainPaletteFade();
          LoadPalettes();
        }
        r5++;
        if (gCutsceneZoomState->mainPaletteFade > 47) {
          FadeOutAllMusic(8);
          gCutsceneZoomState->subState++;
          r5 = 0;
        }
        break;
      case 6:
         if (r5 % 4 == 0) {
          gCutsceneZoomState->objectPaletteFade++;
          ApplyReshefVisionObjectPalette2Fade();
          LoadPalettes();
        }
        r5++;
        if (gCutsceneZoomState->objectPaletteFade > 47) {
          gCutsceneZoomState->subState++;
          r5 = 0;
        }
        break;
      case 7:
        break;
    }
    for (i = 0; i < 14; i++) {
      gCutsceneZoomState->particleX[i] -= gCutsceneZoomState->particleVelX[i];
      gCutsceneZoomState->particleY[i] -= gCutsceneZoomState->particleVelY[i];
    }
    gCutsceneZoomState->angle++;
    UpdateReshefVisionSpriteAffineMatrix();
    UpdateReshefVisionOam();
    LoadOam();
    if (gCutsceneZoomState->frameCounter % 9 == 0 && gCutsceneZoomState->flameScrollX)
      gCutsceneZoomState->flameScrollX--;
    if (gCutsceneZoomState->frameCounter % 8 == 0 && gBG0HOFS)
      gBG0HOFS--;
    if (gCutsceneZoomState->subState == 7)
      break;
    LoadBgOffsets();
    gBLDALPHA = r7 << 8 | r6;
    LoadBlendingRegs();
    UpdateButtonRepeatState();
    gCutsceneZoomState->frameCounter++;
    SetVBlankCallback(LoadAffineRegs);
    WaitForVBlank();
  }
}

static void InitReshefVisionState (void) {
  u8 i;
  gCutsceneZoomState->subState = 0;
  gCutsceneZoomState->state = 0;
  gCutsceneZoomState->frameCounter = 0;
  gCutsceneZoomState->animTimer = 0;
  gCutsceneZoomState->animFrame = 0;
  gCutsceneZoomState->flameScrollX = 64;
  gCutsceneZoomState->mainPaletteFade = 0;
  gCutsceneZoomState->objectPaletteFade = 0;
  gCutsceneZoomState->zoomPhase = 0xFF4C;
  gCutsceneZoomState->zoomStep = 0;
  gCutsceneZoomState->angle = 0;
  gCutsceneZoomState->scaleX = 128;
  gCutsceneZoomState->scaleY = 128;
  for (i = 0; i < 14; i++) {
    gCutsceneZoomState->particleX[i] = RandRangeU8(0, 240);
    gCutsceneZoomState->particleY[i] = RandRangeU8(0, 160);
    gCutsceneZoomState->particleVelX[i] = RandRangeU8(1, 4);
    gCutsceneZoomState->particleVelY[i] = RandRangeU8(1, 4);
  }
}

static void InitReshefVisionGraphics (void) {
  u8 i;
  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();
  InitReshefVisionState();
  for (i = 0; i < ARRAY_COUNT(gSinCosScaled); i++)
    gSinCosScaled[i] = sin_cos_table[i] / 4;
  LZ77UnCompWram(gLzTilesI, gBgVram.cbb0);
  LZ77UnCompWram(gLzTilesH, gBgVram.cbb0 + 0x4000);
  LZ77UnCompWram(gRomLz_004, gBgVram.cbb0 + 0x8000);
  for (i = 0; i < 20; i++)
    DmaCopy16(3, gRomTileRows_019[i], &gBgVram.cbb0[0x3800 + i * 32], 30);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gRomTileRows_020[i], &gBgVram.cbb0[0x7800 + (i + 2) * 32], 30);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gRomTileRows_015[i], &gBgVram.cbb0[0xE000 + (i + 2) * 64], 64);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gRomTileRows_016[i], &gBgVram.cbb0[0xE800 + (i + 2) * 64], 26);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gRomTileRows_017[i], &gBgVram.cbb0[0xF000 + (i + 2) * 64], 64);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gRomTileRows_018[i], &gBgVram.cbb0[0xF800 + (i + 2) * 64], 26);
  for (i = 0; i < 2; i++)
    DmaCopy16(3, gRomTileRows_002[i], &gBgVram.cbb0[0xF000 + (i + 17) * 64], 60);
  CpuCopy16(gRomPalette_009, gPaletteBuffer, 96);
  CpuCopy16(gRomPalette_001, gPaletteBuffer + 0xF0, 32);
  UpdateReshefVisionBg2AffineMatrix();
  SetVBlankCallback(SetupReshefVisionDisplayOnVBlank);
  LoadReshefVisionFlameSpriteGraphics();
  LoadOam();
  LoadVRAM();
  LoadPalettes();
  LoadAffineRegs();
  WaitForVBlank();
}

//unused?
static void ApplyReshefVisionHBlankScroll (void) {
  u8 i = 0;
  REG_IE |= 2;
  REG_DISPSTAT |= 0x10;
  while (1) {
    u8 vcount = *(vu8 *)REG_ADDR_VCOUNT;
    u32 temp = vcount + gCutsceneZoomState->frameCounter * 2;
    REG_BG1HOFS = sin_cos_table[temp % 256] * (8 - i / 25) / 256;
    WaitForHBlank();
    if (vcount == 200)
      break;
    i++;
  }
  REG_IE &= 0xFFFD;
  REG_DISPSTAT &= 0xFFEF;
}

static void LoadReshefVisionFlameSpriteGraphics (void) {
  u8 i;
  CopySpriteTilesToObjCharBuffer(0, gFireFlameTiles, 0x100);
  CopySpriteTilesToObjCharBuffer(2, gRomSpriteTiles_001, 0x100);
  CopySpriteTilesToObjCharBuffer(3, gRomSpriteTiles_002, 0x100);
  CpuCopy16(gPalette48Colors, gPaletteBuffer + 256, 96);
  for (i = 0; i < 16; i++) {
    // this goes into obj pal, make the 0x02000000 palette buffer a unified array
    // for both palettes
    gCutsceneZoomState->paletteRed[i] = gPaletteBuffer[272 + i] & 0x1F;
    gCutsceneZoomState->paletteGreen[i] = (gPaletteBuffer[272 + i] & (0x1F << 5)) >> 5;
    gCutsceneZoomState->paletteBlue[i] = (gPaletteBuffer[272 + i] & (0x1F << 10)) >> 10;
  }
}

static void ApplyReshefVisionFlamePaletteFade (void) {
  u8 i;
  if (gCutsceneZoomState->fadeLevel > 191)
    gCutsceneZoomState->fadeLevel = 0;
  else if (gCutsceneZoomState->fadeLevel > 128)
    gCutsceneZoomState->fadeLevel = 128;
  for (i = 0; i < 16; i++) {
    // macro?
    gPaletteBuffer[272 + i] =
      gCutsceneZoomState->paletteRed[i] - gCutsceneZoomState->paletteRed[i] * gCutsceneZoomState->fadeLevel / 128
    | gCutsceneZoomState->paletteGreen[i] - gCutsceneZoomState->paletteGreen[i] * gCutsceneZoomState->fadeLevel / 128 << 5
    | gCutsceneZoomState->paletteBlue[i] - gCutsceneZoomState->paletteBlue[i] * gCutsceneZoomState->fadeLevel / 128 << 10;
  }
}

static void ApplyReshefVisionMainPaletteFade (void) {
  u8 i;
  if (gCutsceneZoomState->mainPaletteFade > 191)
    gCutsceneZoomState->mainPaletteFade = 0;
  else if (gCutsceneZoomState->mainPaletteFade > 128)
    gCutsceneZoomState->mainPaletteFade = 128;
  for (i = 0; i < 48; i++) {
    // macro?
    int temp = gPaletteBuffer[i] & 0x1F;
    int temp2 = (gPaletteBuffer[i] & (0x1F << 5)) >> 5;
    int temp3 = (gPaletteBuffer[i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[i] =
      temp - temp * gCutsceneZoomState->mainPaletteFade / 128
    | (temp2 - temp2 * gCutsceneZoomState->mainPaletteFade / 128) << 5
    | (temp3 - temp3 * gCutsceneZoomState->mainPaletteFade / 128) << 10;
  }
  for (i = 0; i < 16; i++) {
    // macro?
    int temp = gPaletteBuffer[256 + i] & 0x1F;
    int temp2 = (gPaletteBuffer[256 + i] & (0x1F << 5)) >> 5;
    int temp3 = (gPaletteBuffer[256 + i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[256 + i] =
      temp - temp * gCutsceneZoomState->mainPaletteFade / 128
    | (temp2 - temp2 * gCutsceneZoomState->mainPaletteFade / 128) << 5
    | (temp3 - temp3 * gCutsceneZoomState->mainPaletteFade / 128) << 10;
  }
}

static void ApplyReshefVisionObjectPalette2Fade (void) {
  u8 i;
  if (gCutsceneZoomState->objectPaletteFade > 191)
    gCutsceneZoomState->objectPaletteFade = 0;
  else if (gCutsceneZoomState->objectPaletteFade > 128)
    gCutsceneZoomState->objectPaletteFade = 128;
  for (i = 0; i < 16; i++) {
    // macro?
    u16 temp = gPaletteBuffer[288 + i] & 0x1F;
    u16 temp2 = (gPaletteBuffer[288 + i] & (0x1F << 5)) >> 5;
    u16 temp3 = (gPaletteBuffer[288 + i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[288 + i] =
      temp - temp * gCutsceneZoomState->objectPaletteFade / 128
    | (temp2 - temp2 * gCutsceneZoomState->objectPaletteFade / 128) << 5
    | (temp3 - temp3 * gCutsceneZoomState->objectPaletteFade / 128) << 10;
  }
}

static void AdvanceReshefVisionAffineZoom (void) {
  if (gCutsceneZoomState->frameCounter % 2 == 0 && gCutsceneZoomState->zoomPhase < 0xFFF0)
    gCutsceneZoomState->zoomPhase++;
  if (gCutsceneZoomState->zoomPhase > 0xFFE8) {
    if (gCutsceneZoomState->scaleX < 256) {
      gCutsceneZoomState->scaleX += gCutsceneZoomState->zoomStep;
      gCutsceneZoomState->scaleY += gCutsceneZoomState->zoomStep;
      gCutsceneZoomState->zoomStep++;
    }
    else {
      gCutsceneZoomState->scaleX = 256;
      gCutsceneZoomState->scaleY = 256;
    }
  }
  UpdateReshefVisionBg2AffineMatrix();
}

static void ProcessReshefVisionBackgroundSlideshow (void) {
  switch (gCutsceneZoomState->state) {
    case 0:
      LoadReshefVisionBackgroundSlide(0);
      gCutsceneZoomState->slideTimer = 0;
      gCutsceneZoomState->state++;
      break;
    case 2:
      LoadReshefVisionBackgroundSlide(1);
      gCutsceneZoomState->slideTimer = 0;
      gCutsceneZoomState->state++;
      break;
    case 1:
    case 3:
      gCutsceneZoomState->slideTimer++;
      if (gCutsceneZoomState->slideTimer % 4 == 0)
        gCutsceneZoomState->state++;
      break;
    case 4:
      LoadReshefVisionBackgroundSlide(2);
      gCutsceneZoomState->slideTimer = 0;
      gCutsceneZoomState->state++;
      break;
    case 5:
      break;
  }
}

static void LoadReshefVisionBackgroundSlide (unsigned char arg0) {
  u8 i;
  switch (arg0) {
    case 0:
    case 2:
      REG_BG2CNT = 0x4781;
      LZ77UnCompWram(gLzTilesH, gBgVram.cbb0 + 0x4000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gRomTileRows_020[i], &gBgVram.cbb0[0x7800 + (i + 2) * 32], 30);
      LoadCharblock1();
      break;
    case 1:
      REG_BG2CNT = 0x4F85;
      LZ77UnCompWram(gRomLz_005, gBgVram.cbb0);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gRomTileRows_021[i], &gBgVram.cbb0[0x3800 + (i + 2) * 32], 30);
      LoadCharblock0();
      break;
    case 3:
      REG_BG2CNT = 0x4F85;
      LZ77UnCompWram(gLzTilesI, gBgVram.cbb0);
      for (i = 0; i < 20; i++)
        DmaCopy16(3, gRomTileRows_019[i], &gBgVram.cbb0[0x3800 + i * 32], 30);
      LoadCharblock0();
      break;
  }
}

// OAM is written through gOamBuffer + n: indexing the array directly compiles differently.
static void UpdateReshefVisionOam (void) {
  u8 i, j;
  if (gCutsceneZoomState->animTimer == gCutsceneOamFramesA[0][gCutsceneZoomState->animFrame].duration) {
    gCutsceneZoomState->animTimer = 0;
    gCutsceneZoomState->animFrame++;
  }
  else
    gCutsceneZoomState->animTimer++;
  if (gCutsceneOamFramesA[0][gCutsceneZoomState->animFrame].duration == 0)
    gCutsceneZoomState->animFrame = 0;
  for (i = 0; i < 3; i++)
    for (j = 0; j < 4; j++) {
      *(gOamBuffer + j * 4 + i * 16) = (gCutsceneOamFramesA[0][gCutsceneZoomState->animFrame].sprites[i].attr0 & 0xFF00) | ((gCutsceneOamFramesA[0][gCutsceneZoomState->animFrame].sprites[i].attr0 + 80) & 0xFF);
      *(gOamBuffer + j * 4 + i * 16 + 1) = (gCutsceneOamFramesA[0][gCutsceneZoomState->animFrame].sprites[i].attr1 & 0xFE00) | ((gCutsceneOamFramesA[0][gCutsceneZoomState->animFrame].sprites[i].attr1 + j * 64) & 0x1FF);
      *(gOamBuffer + j * 4 + i * 16 + 2) = gCutsceneOamFramesA[0][gCutsceneZoomState->animFrame].sprites[i].attr2 | 0x800;
    }
  for (j = 0; j < 39; j++) {
    *(gOamBuffer + (j + 12) * 4) = (gCutsceneOamFramesB->sprites[j].attr0 & 0xFF00) | ((gCutsceneOamFramesB->sprites[j].attr0 + gCutsceneZoomState->flameScrollX) & 0xFF);
    *(gOamBuffer + (j + 12) * 4 + 1) = gCutsceneOamFramesB->sprites[j].attr1;
    *(gOamBuffer + (j + 12) * 4 + 2) = gCutsceneOamFramesB->sprites[j].attr2 | 0xC10;
  }
  for (j = 0; j < 14; j++) {
    *(gOamBuffer + (j + 51) * 4) = (gCutsceneOamFramesC[j]->sprites->attr0 & 0xFF00) | gCutsceneZoomState->particleY[j] | 0x300;
    *(gOamBuffer + (j + 51) * 4 + 1) = (gCutsceneOamFramesC[j]->sprites->attr1 & 0xFE00) | gCutsceneZoomState->particleX[j];
    *(gOamBuffer + (j + 51) * 4 + 2) = gCutsceneOamFramesC[j]->sprites->attr2;
  }
}
// The eighty/zero locals are load-bearing: they make the compiler
// materialize -80 once (zero - eighty) and reuse it for both muls.
static void UpdateReshefVisionBg2AffineMatrix (void) {
  s32 eighty, neg80, zero;
  s16 center;
  u16 pa, pb, pc, pd;
  s32 x, y, t;
  u16 xH, yH;
  eighty = 80;
  zero = 0;
  center = gCutsceneZoomState->zoomPhase;
  pa = fix_mul(sin_cos_table[64], fix_inverse(gCutsceneZoomState->scaleX));
  pb = fix_mul(sin_cos_table[0], fix_inverse(gCutsceneZoomState->scaleX));
  pc = fix_mul(-sin_cos_table[0], fix_inverse(gCutsceneZoomState->scaleY));
  pd = fix_mul(sin_cos_table[64], fix_inverse(gCutsceneZoomState->scaleY));
  t = (center - 120) * pa;
  neg80 = zero - eighty;
  x = t + pb * neg80 + 30720;
  xH = (x >> 16) & 0xFFF;
  y = pc * (center - 120) + pd * neg80 + (eighty << 8);
  yH = (y >> 16) & 0xFFF;
  REG_IME = 0;
  gBG2X_L = x;
  gBG2X_H = xH;
  gBG2Y_L = y;
  gBG2Y_H = yH;
  gBG2PA = pa;
  gBG2PB = pb;
  gBG2PC = pc;
  gBG2PD = pd;
  REG_IME = 1;
}

static void UpdateReshefVisionSpriteAffineMatrix (void)
{
    u16 t1, t2, t3;
    s16 t4;
    s16 a;
    u16 *p;
    a = sin_cos_table[gCutsceneZoomState->angle + 64];
    t1 = fix_mul(a, fix_inverse(256));
    a = sin_cos_table[gCutsceneZoomState->angle];
    t2 = fix_mul(a, fix_inverse(256));
    a = -sin_cos_table[gCutsceneZoomState->angle];
    t3 = fix_mul(a, fix_inverse(256));
    t4 = fix_mul(sin_cos_table[gCutsceneZoomState->angle + 64], fix_inverse(256));
    p = gOamBuffer + 3;
    p[0] = t1;
    p[4] = t2;
    p[8] = t3;
    p[12] = t4;
}

static void SetupReshefVisionDisplayOnVBlank (void) {
  u16 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  REG_BG0CNT = 0x5C0A;
  REG_BG1CNT = 0x5E0B;
  REG_BG2CNT = 0x4781;
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_DISPCNT = DISPCNT_MODE_1 | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x1078;
  *((vu8*)REG_ADDR_WININ) = 0x3F;
  *((vu8*)REG_ADDR_WINOUT) = 2;
  // The do-while wrappers are load-bearing: their loop-depth ref
  // weighting raises the gBG0HOFS/gBG0VOFS address pseudos' global-alloc
  // priority (refs 2->3) so they take r7/ip ahead of the gBG1 pair,
  // matching retail. (Converting UpdateReshefVisionBg2AffineMatrix to C shifted the TU-global
  // *.LC constant numbering, which permuted GCSE PRE's reaching-reg
  // numbering for these hoisted address loads; the weighting restores
  // the retail allocation order regardless of pseudo numbers.)
  do { gBG0HOFS = 0x78; } while (0);
  do { gBG0VOFS = 0; } while (0);
  gBG1HOFS = 0;
  gBG1VOFS = 0;
  LoadBgOffsets();
  gBLDCNT = 0x3F50;
  gBLDALPHA = 0x1010;
  LoadBlendingRegs();
}

void RunFullIntroCutscene (void) {
  InitCommonIntroCutsceneGraphics();
  gCutsceneSpriteState->state = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (gCutsceneSpriteState->state) {
      case 0:
        gCutsceneSpriteState->state = 1;
        break;
      case 1:
        ProcessBurningReshef1Scene();
        break;
      case 2:
        ProcessGodCardsTurnToStoneScene();
        break;
      case 3:
        ProcessMillenniumItemsScatterScene();
        break;
      case 4:
        ProcessBurningReshef2AndSolChevalskyScene();
        break;
      case 5:
        gCutsceneSpriteState->isDone = 1;
        break;
      default:
        gCutsceneSpriteState->state = 0;
        break;
    }
    if (gCutsceneSpriteState->isDone == 1)
      break;
    gCutsceneSpriteState->dispatcherFrameCounter++;
    WaitForVBlank();
  }
}

void RunBurningReshef1Cutscene (void) {
  InitCommonIntroCutsceneGraphics();
  gCutsceneSpriteState->state = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (gCutsceneSpriteState->state) {
      case 0:
        gCutsceneSpriteState->state = 1;
        break;
      case 1:
        ProcessBurningReshef1Scene();
        break;
      case 2:
        gCutsceneSpriteState->state = 5;
        break;
      case 5:
        gCutsceneSpriteState->isDone = 1;
        break;
      default:
        gCutsceneSpriteState->state = 0;
        break;
    }
    if (gCutsceneSpriteState->isDone == 1)
      break;
    gCutsceneSpriteState->dispatcherFrameCounter++;
    WaitForVBlank();
  }
}

void RunGodCardsTurnToStoneCutscene (void) {
  InitCommonIntroCutsceneGraphics();
  gCutsceneSpriteState->state = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (gCutsceneSpriteState->state) {
      case 0:
        gCutsceneSpriteState->state = 1;
        break;
      case 1:
        ProcessGodCardsTurnToStoneScene();
        break;
      case 2:
        gCutsceneSpriteState->state = 5;
        break;
      case 5:
        gCutsceneSpriteState->isDone = 1;
        break;
      default:
        gCutsceneSpriteState->state = 0;
        break;
    }
    if (gCutsceneSpriteState->isDone == 1)
      break;
    gCutsceneSpriteState->dispatcherFrameCounter++;
    WaitForVBlank();
  }
}

void RunBurningReshef2AndSolChevalskyCutscene (void) {
  InitCommonIntroCutsceneGraphics();
  gCutsceneSpriteState->state = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (gCutsceneSpriteState->state) {
      case 0:
        gCutsceneSpriteState->state = 1;
        break;
      case 1:
        ProcessBurningReshef2AndSolChevalskyScene();
        break;
      case 2:
        gCutsceneSpriteState->state = 5;
        break;
      case 5:
        gCutsceneSpriteState->isDone = 1;
        break;
      default:
        gCutsceneSpriteState->state = 0;
        break;
    }
    if (gCutsceneSpriteState->isDone == 1)
      break;
    gCutsceneSpriteState->dispatcherFrameCounter++;
    WaitForVBlank();
  }
}

void RunMillenniumItemsScatterCutscene (void) {
  InitCommonIntroCutsceneGraphics();
  gCutsceneSpriteState->state = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (gCutsceneSpriteState->state) {
      case 0:
        gCutsceneSpriteState->state = 1;
        break;
      case 1:
        ProcessMillenniumItemsScatterScene();
        break;
      case 2:
        gCutsceneSpriteState->state = 5;
        break;
      case 5:
        gCutsceneSpriteState->isDone = 1;
        break;
      default:
        gCutsceneSpriteState->state = 0;
        break;
    }
    if (gCutsceneSpriteState->isDone == 1)
      break;
    gCutsceneSpriteState->dispatcherFrameCounter++;
    WaitForVBlank();
  }
}

void RunPegasusBeforeCreditsCutscene (void) {
  PlayMusic(SOUND_NONE);
  InitCommonIntroCutsceneGraphics();
  gCutsceneSpriteState->state = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (gCutsceneSpriteState->state) {
      case 0:
        gCutsceneSpriteState->state = 1;
        break;
      case 1:
        ProcessPegasusBeforeCreditsScene();
        break;
      case 2:
        gCutsceneSpriteState->state = 5;
        break;
      case 5:
        gCutsceneSpriteState->isDone = 1;
        break;
      default:
        gCutsceneSpriteState->state = 0;
        break;
    }
    if (gCutsceneSpriteState->isDone == 1)
      break;
    gCutsceneSpriteState->dispatcherFrameCounter++;
    WaitForVBlank();
  }
}

void RunIntroSegmentsThreeFourFiveCutscene (void) {
  InitCommonIntroCutsceneGraphics();
  gCutsceneSpriteState->state = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (gCutsceneSpriteState->state) {
      case 0:
        gCutsceneSpriteState->state = 1;
        break;
      case 1:
        ProcessBurningReshef1Scene();
        break;
      case 2:
        ProcessGodCardsTurnToStoneScene();
        break;
      case 3:
        ProcessMillenniumItemsScatterScene();
        break;
      case 4:
        gCutsceneSpriteState->state = 5;
        break;
      case 5:
        gCutsceneSpriteState->isDone = 1;
        break;
      default:
        gCutsceneSpriteState->state = 0;
        break;
    }
    if (gCutsceneSpriteState->isDone == 1)
      break;
    gCutsceneSpriteState->dispatcherFrameCounter++;
    WaitForVBlank();
  }
}

static void ProcessBurningReshef1Scene (void) {
  int r7 = 2;
  int r6 = 1;
  int r8 = 1;

  switch (gCutsceneSpriteState->subState) {
    case 0:
      PlayMusic(SFX_NEW_GAME_INTRO_CUTSCENE_1);
      InitCommonIntroCutsceneGraphics();
      gCutsceneSpriteState->fadeLevel1 = 128;
      gCutsceneSpriteState->fadeInLevel = 0;
      LoadBurningReshef1SpriteGraphics();
      CopyCutsceneOamEntries15();
      ApplyStoredIntroSpritePaletteFade();
      LoadOam();
      LoadPalettes();
      LoadVRAM();
      gCutsceneSpriteState->frameCounter = 0;
      gCutsceneSpriteState->subState++;
      break;
    case 1:
      gCutsceneSpriteState->frameCounter++;
      gBLDALPHA = gCutsceneSpriteState->frameCounter / r7;
      LoadBlendingRegs();
      if (gCutsceneSpriteState->frameCounter / r7 >= 16) {
        gCutsceneSpriteState->subState++;
        gBLDCNT = 0x3F54;
        gBLDALPHA = 0x1000;
        LoadBlendingRegs();
        REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_WIN0_ON;
      }
      break;
    case 2:
      if (++gCutsceneSpriteState->frameCounter >= 60) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 3:
      gCutsceneSpriteState->frameCounter++;
      gBLDALPHA = gCutsceneSpriteState->frameCounter / r6 | 0x1000;
      LoadBlendingRegs();
      if (gCutsceneSpriteState->frameCounter / r6 >= 16)
        gCutsceneSpriteState->subState++;
      break;
    case 4:
      if (++gCutsceneSpriteState->frameCounter >= 30) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 5:
      gCutsceneSpriteState->frameCounter++;
      gBLDALPHA = (16 - gCutsceneSpriteState->frameCounter / r8) << 8 | 0x10;
      LoadBlendingRegs();
      if (gCutsceneSpriteState->frameCounter / r8 >= 16) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
        REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
        gBLDALPHA = 0x1010;
        LoadBlendingRegs();
      }
      break;
    case 6:
      gCutsceneSpriteState->fadeLevel1 -= 4;
      ApplyStoredIntroSpritePaletteFade();
      LoadPalettes();
      if (!gCutsceneSpriteState->fadeLevel1) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 7:
      if (gCutsceneSpriteState->frameCounter > 10) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      gCutsceneSpriteState->frameCounter++;
      break;
    case 8:
      gCutsceneSpriteState->fadeInLevel += 2;
      ApplyIntroCutsceneFinalPaletteFade();
      LoadPalettes();
      if (gCutsceneSpriteState->fadeInLevel >= 128) {
        gCutsceneSpriteState->state++;
        gCutsceneSpriteState->subState = 0;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
  }
  UpdateBurningReshef1BackgroundAnimation();
}

static void ProcessGodCardsTurnToStoneScene (void) {
  u8 i;
  u16 temp;
  switch (gCutsceneSpriteState->subState) {
    case 0:
      PlayMusic(MUSIC_355);
      InitGodCardsTurnToStoneGraphics();
      gCutsceneSpriteState->frameCounter = 0;
      gCutsceneSpriteState->subState++;
      break;
    case 1:
      gCutsceneSpriteState->frameCounter++;
      gBLDY = 16 - gCutsceneSpriteState->frameCounter / 2;
      LoadBlendingRegs();
      gBG3VOFS -= 20;
      LoadBgOffsets();
      UpdateGodCardsTurnToStoneOam();
      LoadOam();
      if (gCutsceneSpriteState->frameCounter / 2 >= 16) {
        REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
        gBLDCNT = 0x3F40;
        gBLDALPHA = 0x808;
        LoadBlendingRegs();
        for (i = 0; i < 3; i++)
          gCutsceneSpriteState->layerFlags[i] = 1;
        gCutsceneSpriteState->frameCounter = 0;
        gCutsceneSpriteState->subState++;
      }
      break;
    case 2:
      if (gCutsceneSpriteState->xScrollOffsets[0] > 48) {
        gBG1VOFS += 4;
        gCutsceneSpriteState->xScrollOffsets[0] -= 4;
        gCutsceneSpriteState->xScrollOffsets[1] -= 4;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 24) {
        gBG1VOFS += 2;
        gCutsceneSpriteState->xScrollOffsets[0] -= 2;
        gCutsceneSpriteState->xScrollOffsets[1] -= 2;
        gBG2VOFS += 4;
        gCutsceneSpriteState->xScrollOffsets[2] -= 4;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 12) {
        gBG1VOFS++;
        gCutsceneSpriteState->xScrollOffsets[0]--;
        gCutsceneSpriteState->xScrollOffsets[1]--;
        gBG2VOFS += 2;
        gCutsceneSpriteState->xScrollOffsets[2] -= 2;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 6) {
        if (gCutsceneSpriteState->frameCounter % 2 == 0) {
          gBG1VOFS++;
          gCutsceneSpriteState->xScrollOffsets[0]--;
          gCutsceneSpriteState->xScrollOffsets[1]--;
        }
        gBG2VOFS++;
        gCutsceneSpriteState->xScrollOffsets[2]--;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0]) {
        if (gCutsceneSpriteState->frameCounter % 4 == 0) {
          gBG1VOFS++;
          gCutsceneSpriteState->xScrollOffsets[0]--;
          gCutsceneSpriteState->xScrollOffsets[1]--;
        }
        if (gCutsceneSpriteState->frameCounter % 2 == 0) {
          gBG2VOFS++;
          gCutsceneSpriteState->xScrollOffsets[2]--;
        }
      }
      else if (gCutsceneSpriteState->frameCounter % 4 == 0) {
        gBG2VOFS++;
        gCutsceneSpriteState->xScrollOffsets[2]--;
      }
      //_0800232E

      gBG3VOFS += gCutsceneSpriteState->frameCounter / 30 - 20;
      LoadBgOffsets();
      UpdateGodCardsTurnToStoneOam();
      LoadOam();
      gCutsceneSpriteState->frameCounter++;
      if (!gCutsceneSpriteState->xScrollOffsets[2]) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 3:
      if (++gCutsceneSpriteState->frameCounter <= 16) {
        gBLDCNT = 0x3FC8;
        gBLDY = gCutsceneSpriteState->frameCounter;
        LoadBlendingRegs();
      }
      else {
        REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
        gBLDCNT = 0x3FBF;
        gBLDY = 0;
        LoadBlendingRegs();
        gCutsceneSpriteState->frameCounter = 0;
        gCutsceneSpriteState->subState++;
      }
      UpdateGodCardsTurnToStoneOam();
      LoadOam();
      break;
    case 4:
      if (gCutsceneSpriteState->frameCounter <= 16) {
        gBLDCNT = 0x3FBF;
        gBLDY = gCutsceneSpriteState->frameCounter;
        LoadBlendingRegs();
        gCutsceneSpriteState->frameCounter++;
      }
      else if (gCutsceneSpriteState->frameCounter == 17) {
        for (i = 0; i < 96; i++) {
          //rgb macro?
          gPaletteBuffer[48 + i] = ((gCutsceneSpriteState->paletteRed[i] * 77 +
                                gCutsceneSpriteState->paletteGreen[i] * 151 +
                                gCutsceneSpriteState->paletteBlue[i] * 28) / 256) |
                              ((gCutsceneSpriteState->paletteRed[i] * 77 +
                                gCutsceneSpriteState->paletteGreen[i] * 151 +
                                gCutsceneSpriteState->paletteBlue[i] * 28) / 256) << 5 |
                              ((gCutsceneSpriteState->paletteRed[i] * 77 +
                                gCutsceneSpriteState->paletteGreen[i] * 151 +
                                gCutsceneSpriteState->paletteBlue[i] * 28) / 256) << 10;

        }
        gCutsceneSpriteState->grayscaleDone[0] = 1;
        gCutsceneSpriteState->grayscaleDone[1] = 1;
        gCutsceneSpriteState->grayscaleDone[2] = 1;
        LoadPalettes();
        gCutsceneSpriteState->frameCounter++;
      }
      else if (gCutsceneSpriteState->frameCounter <= 34) {
        gBLDCNT = 0x3FBF;
        gBLDY = 34 - gCutsceneSpriteState->frameCounter;
        LoadBlendingRegs();
        gCutsceneSpriteState->frameCounter++;
      }
      else {
        gCutsceneSpriteState->frameCounter = 0;
        gCutsceneSpriteState->subState++;
        gBLDCNT = 0x3F40;
        gBLDY = 16;
        LoadBlendingRegs();
        REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
      }
      UpdateGodCardsTurnToStoneOam();
      UpdateIntroCutsceneAffineMatrices();
      LoadOam();
      break;
    case 5:
      gCutsceneSpriteState->frameCounter++;
      gCutsceneSpriteState->affineScaleX[0] += 4;
      gCutsceneSpriteState->affineScaleY[0] += 4;
      gCutsceneSpriteState->affineScaleX[1] += 4;
      gCutsceneSpriteState->affineScaleY[1] += 4;
      gCutsceneSpriteState->affineScaleX[2] += 4;
      gCutsceneSpriteState->affineScaleY[2] += 4;
      gCutsceneSpriteState->yScrollOffsets[0]--;
      gCutsceneSpriteState->yScrollOffsets[1]++;
      gCutsceneSpriteState->xScrollOffsets[2]--;
      if (gCutsceneSpriteState->frameCounter / 5 <= 16) {
        gBLDCNT = 0x3F50;
        gBLDALPHA = (16 - gCutsceneSpriteState->frameCounter / 5) | (gCutsceneSpriteState->frameCounter / 5 << 8);
        LoadBlendingRegs();
      }
      else {
        gCutsceneSpriteState->grayscaleDone[0] = 3;
        gCutsceneSpriteState->grayscaleDone[1] = 3;
        gCutsceneSpriteState->grayscaleDone[2] = 3;
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
        gBLDCNT = 0x3FC8;
        gBLDALPHA = 0x808;
        gBLDY = 16;
        LoadBlendingRegs();
        REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_WIN0_ON;
      }
      UpdateGodCardsTurnToStoneOam();
      UpdateIntroCutsceneAffineMatrices();
      LoadOam();
      break;
    case 6:
      if (gCutsceneSpriteState->frameCounter <= 16) {
        gBLDCNT = 0x3FC8;
        gBLDY = 16 - gCutsceneSpriteState->frameCounter;
        LoadBlendingRegs();
      }
      gBG3VOFS += gCutsceneSpriteState->frameCounter / 10 + 1;
      temp = gBG1VOFS - 1;
      if (temp >= 250) {
        if (gCutsceneSpriteState->frameCounter % 4 == 0)
          gBG1VOFS--;
      }
      else if (gBG1VOFS >= 245) {
        if (gCutsceneSpriteState->frameCounter % 2 == 0)
          gBG1VOFS--;
        if (gCutsceneSpriteState->frameCounter % 4 == 0)
          gBG2VOFS--;
      }
      else if (gBG1VOFS > 232) {
        gBG1VOFS--;
        if (gCutsceneSpriteState->frameCounter % 2 == 0)
          gBG2VOFS--;
      }
      else if (gBG1VOFS > 208) {
        gBG1VOFS -= 2;
        gBG2VOFS--;
      }
      else if (gBG1VOFS > 160) {
        gBG1VOFS -= 4;
        gBG2VOFS -= 2;
      }
      else {
        gBG2VOFS -= 4;
      }
      LoadBgOffsets();
      UpdateGodCardsTurnToStoneOam();
      UpdateIntroCutsceneAffineMatrices();
      LoadOam();
      gCutsceneSpriteState->frameCounter++;
      if (gBG2VOFS <= 160) {
        gCutsceneSpriteState->oamWordCache[0][0] = gCutsceneSpriteState->frameCounter;
        gCutsceneSpriteState->frameCounter = 0;
        gCutsceneSpriteState->subState++;
      }
      break;
    case 7:
      gCutsceneSpriteState->oamWordCache[0][0]++;
      gBG3VOFS += gCutsceneSpriteState->oamWordCache[0][0] / 10 + 1;
      LoadBgOffsets();
      if (gCutsceneSpriteState->frameCounter <= 16) {
        gBLDCNT = 0x3FFF;
        gBLDY = gCutsceneSpriteState->frameCounter;
        LoadBlendingRegs();
        gCutsceneSpriteState->frameCounter++;
      }
      else {
        gCutsceneSpriteState->state++;
        gCutsceneSpriteState->subState = 0;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
  }
  gCutsceneSpriteState->scrollStep = 24;
  gCutsceneSpriteState->angleAccum += 10;
}

static void ProcessBurningReshef2AndSolChevalskyScene (void) {
  int r6 = 1;
  switch (gCutsceneSpriteState->subState) {
    case 0:
      PlayMusic(MUSIC_357);
      InitBurningReshef2AndSolChevalskyGraphics();
      gCutsceneSpriteState->fadeLevel1 = 128;
      gCutsceneSpriteState->fadeLevel2 = 128;
      gCutsceneSpriteState->fadeInLevel = 0;
      LoadBurningReshef2SpriteGraphics();
      CopyCutsceneOamEntries39();
      ApplyStoredIntroSpritePaletteFade();
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadOam();
      LoadPalettes();
      LoadVRAM();
      gCutsceneSpriteState->subState++;
      gCutsceneSpriteState->frameCounter = 0;
      break;
    case 1:
      gCutsceneSpriteState->frameCounter++;
      gBLDALPHA = gCutsceneSpriteState->frameCounter / r6 | 0x1000;
      LoadBlendingRegs();
      if (gCutsceneSpriteState->frameCounter / r6 >= 16) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 2:
      if (++gCutsceneSpriteState->frameCounter >= 30) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
        REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
      }
      break;
    case 3:
      gCutsceneSpriteState->fadeLevel1 -= 4;
      ApplyStoredIntroSpritePaletteFade();
      LoadPalettes();
      if (!gCutsceneSpriteState->fadeLevel1) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 4:
      gCutsceneSpriteState->fadeLevel1 += 4;
      ApplyStoredIntroSpritePaletteFade();
      LoadPalettes();
      if (gCutsceneSpriteState->fadeLevel1 >= 128) {
        REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_WIN0_ON;
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 5:
      gCutsceneSpriteState->fadeLevel2--;
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadPalettes();
      if (!gCutsceneSpriteState->fadeLevel2) {
        FadeOutAllMusic(8);
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 6:
      gCutsceneSpriteState->fadeInLevel += 2;
      ApplyIntroCutsceneFinalPaletteFade();
      LoadPalettes();
      if (gCutsceneSpriteState->fadeInLevel >= 128) {
        gCutsceneSpriteState->state++;
        gCutsceneSpriteState->subState = 0;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
  }
  UpdateBurningReshef2BackgroundAnimation();
}

static void ProcessMillenniumItemsScatterScene (void) {
  switch (gCutsceneSpriteState->subState) {
    case 0:
      PlayMusic(SFX_NEW_GAME_INTRO_CUTSCENE_2);
      InitMillenniumItemsScatterGraphics();
      gCutsceneSpriteState->subState++;
      gCutsceneSpriteState->frameCounter = 0;
      break;
    case 1:
      gCutsceneSpriteState->frameCounter++;
      gBLDCNT = 0x3FD8;
      gBLDY = 16 - gCutsceneSpriteState->frameCounter;
      LoadBlendingRegs();
      if (gCutsceneSpriteState->xScrollOffsets[0] > 48) {
        gCutsceneSpriteState->xScrollOffsets[0] -= 3;
        gBG3VOFS += 3;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 24) {
        gCutsceneSpriteState->xScrollOffsets[0] -= 2;
        gBG3VOFS += 2;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 12) {
        gCutsceneSpriteState->xScrollOffsets[0]--;
        gBG3VOFS++;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 6) {
        if (gCutsceneSpriteState->frameCounter % 2 == 0) {
          gCutsceneSpriteState->xScrollOffsets[0]--;
          gBG3VOFS++;
        }
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 3) {
        if (gCutsceneSpriteState->frameCounter % 4 == 0) {
          gCutsceneSpriteState->xScrollOffsets[0]--;
          gBG3VOFS++;
        }
      }
      else if (gCutsceneSpriteState->frameCounter % 8 == 0) {
        gCutsceneSpriteState->xScrollOffsets[0]--;
        gBG3VOFS++;
      }
      RefreshMillenniumItemsScatterOam();
      LoadOam();
      LoadBgOffsets();
      if (gCutsceneSpriteState->frameCounter == 16) {
        gCutsceneSpriteState->subState++;
        gBLDCNT = 0x3F50;
        gBLDALPHA = 0x1010;
        LoadBlendingRegs();
      }
      break;
    case 2:
      gCutsceneSpriteState->frameCounter++;
      if (gCutsceneSpriteState->xScrollOffsets[0] > 48) {
        gCutsceneSpriteState->xScrollOffsets[0] -= 3;
        gBG3VOFS += 3;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 24) {
        gCutsceneSpriteState->xScrollOffsets[0] -= 2;
        gBG3VOFS += 2;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 12) {
        gCutsceneSpriteState->xScrollOffsets[0]--;
        gBG3VOFS++;
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 6) {
        if (gCutsceneSpriteState->frameCounter % 2 == 0) {
          gCutsceneSpriteState->xScrollOffsets[0]--;
          gBG3VOFS++;
        }
      }
      else if (gCutsceneSpriteState->xScrollOffsets[0] > 3) {
        if (gCutsceneSpriteState->frameCounter % 4 == 0) {
          gCutsceneSpriteState->xScrollOffsets[0]--;
          gBG3VOFS++;
        }
      }
      else if (gCutsceneSpriteState->frameCounter % 8 == 0) {
        gCutsceneSpriteState->xScrollOffsets[0]--;
        gBG3VOFS++;
      }
      RefreshMillenniumItemsScatterOam();
      LoadOam();
      LoadBgOffsets();
      if (!gCutsceneSpriteState->xScrollOffsets[0]) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
        gBLDCNT = 0x3FBF;
        gBLDY = 16;
        LoadBlendingRegs();
      }
      break;
    case 3:
      gCutsceneSpriteState->frameCounter++;
      UpdateMillenniumItemsScatterBackgroundAnimation();
      gBLDCNT = 0x3FBF;
      gBLDY = 16 - gCutsceneSpriteState->frameCounter * 2;
      LoadBlendingRegs();
      if (gCutsceneSpriteState->frameCounter >= 8) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
        WriteMillenniumItemsScatterOamAffineErase();
        LoadOam();
      }
      break;
    case 4:
      gCutsceneSpriteState->frameCounter++;
      UpdateMillenniumItemsScatterBackgroundAnimation();
      ShiftMillenniumItemsScatterPalette();
      LoadPalettes();
      if (gCutsceneSpriteState->frameCounter >= 10) {
        gCutsceneSpriteState->subState++;
        WriteMillenniumItemsScatterOamAffineErase();
        LoadOam();
      }
      break;
    case 5:
      gCutsceneSpriteState->frameCounter++;
      ShiftMillenniumItemsScatterPalette();
      LoadPalettes();
      if (gCutsceneSpriteState->frameCounter >= 32) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
        gBLDCNT = 0x3FFF;
        gBLDY = 0;
        LoadBlendingRegs();
        WriteMillenniumItemsScatterOamAffineDouble();
        LoadOam();
      }
      break;
    case 6:
      if (gCutsceneSpriteState->frameCounter >= 30) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      gCutsceneSpriteState->frameCounter++;
      break;
    case 7:
      gCutsceneSpriteState->frameCounter++;
      gBLDCNT = 0x3FFF;
      gBLDY = gCutsceneSpriteState->frameCounter / 4;
      LoadBlendingRegs();
      if (gCutsceneSpriteState->frameCounter >= 64) {
        gCutsceneSpriteState->state++;
        gCutsceneSpriteState->subState = 0;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
  }
}

static void ProcessPegasusBeforeCreditsScene (void) {
  int r6 = 1;
  switch (gCutsceneSpriteState->subState) {
    case 0:
      InitPegasusBeforeCreditsGraphics();
      gCutsceneSpriteState->fadeLevel1 = 128;
      gCutsceneSpriteState->fadeLevel2 = 128;
      gCutsceneSpriteState->fadeInLevel = 0;
      LoadBurningReshef2SpriteGraphics();
      CopyCutsceneOamEntries39();
      ApplyStoredIntroSpritePaletteFade();
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadOam();
      LoadPalettes();
      LoadVRAM();
      gCutsceneSpriteState->subState++;
      gCutsceneSpriteState->frameCounter = 0;
      break;
    case 1:
      gCutsceneSpriteState->frameCounter++;
      gBLDALPHA = gCutsceneSpriteState->frameCounter / r6 | 0x1000;
      LoadBlendingRegs();
      if (gCutsceneSpriteState->frameCounter / r6 >= 16) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 2:
      if (++gCutsceneSpriteState->frameCounter >= 30) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
        REG_DISPCNT = DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
      }
      break;
    case 3:
      gCutsceneSpriteState->fadeLevel2--;
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadPalettes();
      if (!gCutsceneSpriteState->fadeLevel2) {
        FadeOutAllMusic(8);
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 4:
      if (++gCutsceneSpriteState->frameCounter >= 120) {
        gCutsceneSpriteState->subState++;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
    case 5:
      gCutsceneSpriteState->fadeLevel2++;
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadPalettes();
      if (gCutsceneSpriteState->fadeLevel2 >= 128) {
        gCutsceneSpriteState->state++;
        gCutsceneSpriteState->subState = 0;
        gCutsceneSpriteState->frameCounter = 0;
      }
      break;
  }
}

static void InitCommonIntroCutsceneGraphics (void) {
  u8 ii;
  u16 i;
  u32 temp;

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();

  temp = gCutsceneSpriteState->state;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  gCutsceneSpriteState->state = temp;

  LZ77UnCompWram(gLzTilesC, gBgVram.cbb0);
  LZ77UnCompWram(gLzTilesG, gBgVram.cbb0 + 0x4000);
  LZ77UnCompWram(gLzTilesB, gBgVram.cbb0 + 0x8000);
  LZ77UnCompWram(gLzTilesF, gBgVram.cbb0 + 0xC000);

  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gTrunkTileRowsD[ii], &gBgVram.cbb0[0x3800 + (ii + 2) * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gRomTileRows_022[ii], &gBgVram.cbb0[0x7800 + (ii + 2) * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gTrunkTileRowsC[ii], &gBgVram.cbb0[0xB800 + (ii + 2) * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gRomTileRows_023[ii], &gBgVram.cbb0[0xF800 + (ii + 2) * 64], 60);

  SetVBlankCallback(SetupCommonIntroDisplayOnVBlank);
  LoadVRAM();
  CpuCopy16(gPaletteBlockG, gPaletteBuffer, 512);
  LoadPalettes();
  WaitForVBlank();
}

static void InitGodCardsTurnToStoneGraphics (void) {
  u8 ii;
  u16 i;
  u32 temp;

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();

  temp = gCutsceneSpriteState->state;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  gCutsceneSpriteState->state = temp;

  gCutsceneSpriteState->yScrollOffsets[0] = 0;
  gCutsceneSpriteState->yScrollOffsets[1] = 0;
  gCutsceneSpriteState->yScrollOffsets[2] = 0;
  gCutsceneSpriteState->xScrollOffsets[0] = 96;
  gCutsceneSpriteState->xScrollOffsets[1] = 96;
  gCutsceneSpriteState->xScrollOffsets[2] = 96;
  gCutsceneSpriteState->staggerCounter1 = 0;
  gCutsceneSpriteState->staggerCounter2 = 0;
  gCutsceneSpriteState->staggerCounter3 = 0;
  gCutsceneSpriteState->fadeLevel1 = 128;
  for (ii = 0; ii < 3; ii++) {
    gCutsceneSpriteState->affineScaleX[ii] = 256;
    gCutsceneSpriteState->affineScaleY[ii] = 256;
  }
  gCutsceneSpriteState->mainScaleX = 256;
  gCutsceneSpriteState->mainScaleY = 256;
  LZ77UnCompWram(gRomLz_006, gBgVram.cbb0);
  LZ77UnCompWram(gRomLz_007, gBgVram.cbb0 + 0x8000);

  for (ii = 0; ii < 32; ii++)
    DmaCopy16(3, gRomTileRows_024[ii], &gBgVram.cbb0[0x6000 + ii * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gRomTileRows_025[ii], &gBgVram.cbb0[0xA000 + (ii + 2) * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gRomTileRows_026[ii], &gBgVram.cbb0[0xA800 + (ii + 2) * 64], 60);
  SetVBlankCallback(SetupGodCardsTurnToStoneDisplayOnVBlank);
  UpdateGodCardsTurnToStoneOam();
  LoadGodCardsTurnToStoneSpriteGraphics();
  UpdateIntroCutsceneAffineMatrices();
  LoadOam();
  LoadVRAM();
  CpuCopy16(gPaletteBlockG, gPaletteBuffer, 512);
  LoadPalettes();

  for (ii = 0; ii < 96; ii++) {
    gCutsceneSpriteState->paletteRed[ii] = gPaletteBuffer[0x30 + ii] & 0x1F;
    gCutsceneSpriteState->paletteGreen[ii] = (gPaletteBuffer[0x30 + ii] & (0x1F << 5)) >> 5;
    gCutsceneSpriteState->paletteBlue[ii] = (gPaletteBuffer[0x30 + ii] & (0x1F << 10)) >> 10;
  }
  WaitForVBlank();
}

static void InitBurningReshef2AndSolChevalskyGraphics (void) {
  u8 ii;
  u16 i;
  u32 temp;

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();

  temp = gCutsceneSpriteState->state;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  gCutsceneSpriteState->state = temp;

  gCutsceneSpriteState->yScrollOffsets[0] = 32;
  gCutsceneSpriteState->yScrollOffsets[1] = 160;
  gCutsceneSpriteState->yScrollOffsets[2] = 96;
  gCutsceneSpriteState->xScrollOffsets[0] = 144;
  gCutsceneSpriteState->xScrollOffsets[1] = 144;
  gCutsceneSpriteState->xScrollOffsets[2] = 144;
  gCutsceneSpriteState->staggerCounter1 = 48;
  gCutsceneSpriteState->staggerCounter2 = 96;
  gCutsceneSpriteState->staggerCounter3 = 144;
  gCutsceneSpriteState->fadeLevel1 = 128;

  for (ii = 0; ii < 3; ii++) {
    gCutsceneSpriteState->affineScaleX[ii] = 512;
    gCutsceneSpriteState->affineScaleY[ii] = 256;
  }
  gCutsceneSpriteState->mainScaleX = 256;
  gCutsceneSpriteState->mainScaleY = 256;
  LZ77UnCompWram(gLzTilesD, gBgVram.cbb0 + 0x8000);
  for (ii = 0; ii < 20; ii++)
    DmaCopy16(3, gRomTileRows_028[ii], &gBgVram.cbb0[0xF800 + ii * 64], 60);

  SetVBlankCallback(SetupBurningReshef2AndPegasusDisplayOnVBlank);
  LoadVRAM();
  CpuCopy16(gPaletteBlockG, gPaletteBuffer, 512);

  for (ii = 0; ii < 16; ii++) {
    gCutsceneSpriteState->paletteRed[ii + 0x20] = gPaletteBuffer[0x90 + ii] & 0x1F;
    gCutsceneSpriteState->paletteGreen[ii + 0x20] = (gPaletteBuffer[0x90 + ii] & (0x1F << 5)) >> 5;
    gCutsceneSpriteState->paletteBlue[ii + 0x20] = (gPaletteBuffer[0x90 + ii] & (0x1F << 10)) >> 10;
  }
  LoadPalettes();
  WaitForVBlank();
}

static void InitMillenniumItemsScatterGraphics (void) {
  u8 ii;
  u16 i;
  u32 temp;

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();

  temp = gCutsceneSpriteState->state;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  gCutsceneSpriteState->state = temp;

  LZ77UnCompWram(gLzTilesA, gBgVram.cbb0);
  LZ77UnCompWram(gLzTilesE, gBgVram.cbb0 + 0x8000);

  for (ii = 0; ii < 15; ii++)
    DmaCopy16(3, gTrunkTileRowsB[ii], &gBgVram.cbb0[0x7800 + ii * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gRomTileRows_027[ii], &gBgVram.cbb0[0xF800 + (ii + 2) * 64], 60);

  SetVBlankCallback(SetupMillenniumItemsScatterDisplayOnVBlank);
  gCutsceneSpriteState->xScrollOffsets[0] = 96;
  LoadMillenniumItemsScatterSpriteGraphics();
  RefreshMillenniumItemsScatterOam();
  LoadOam();
  LoadVRAM();
  CpuCopy16(gRomPalette_010, gPaletteBuffer, 512);
  LoadPalettes();
  WaitForVBlank();
}

static void InitPegasusBeforeCreditsGraphics (void) {
  u8 ii;
  u16 i;
  u32 temp;

  ClearGraphicsBuffers();
  LoadOam();
  LoadPalettes();
  LoadVRAM();
  DisableDisplay();

  temp = gCutsceneSpriteState->state;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  gCutsceneSpriteState->state = temp;

  gCutsceneSpriteState->yScrollOffsets[0] = 32;
  gCutsceneSpriteState->yScrollOffsets[1] = 160;
  gCutsceneSpriteState->yScrollOffsets[2] = 96;
  gCutsceneSpriteState->xScrollOffsets[0] = 144;
  gCutsceneSpriteState->xScrollOffsets[1] = 144;
  gCutsceneSpriteState->xScrollOffsets[2] = 144;
  gCutsceneSpriteState->staggerCounter1 = 48;
  gCutsceneSpriteState->staggerCounter2 = 96;
  gCutsceneSpriteState->staggerCounter3 = 144;
  gCutsceneSpriteState->fadeLevel1 = 128;

  for (ii = 0; ii < 3; ii++) {
    gCutsceneSpriteState->affineScaleX[ii] = 512;
    gCutsceneSpriteState->affineScaleY[ii] = 256;
  }
  gCutsceneSpriteState->mainScaleX = 256;
  gCutsceneSpriteState->mainScaleY = 256;
  LZ77UnCompWram(gLzTilesD, gBgVram.cbb0 + 0x8000);
  for (ii = 0; ii < 20; ii++)
    DmaCopy16(3, gRomTileRows_028[ii], &gBgVram.cbb0[0xF800 + ii * 64], 60);

  SetVBlankCallback(SetupBurningReshef2AndPegasusDisplayOnVBlank);
  LoadVRAM();
  CpuCopy16(gPaletteBlockG, gPaletteBuffer, 512);

  for (ii = 0; ii < 16; ii++) {
    gCutsceneSpriteState->paletteRed[ii + 0x20] = gPaletteBuffer[0xA0 + ii] & 0x1F;
    gCutsceneSpriteState->paletteGreen[ii + 0x20] = (gPaletteBuffer[0xA0 + ii] & (0x1F << 5)) >> 5;
    gCutsceneSpriteState->paletteBlue[ii + 0x20] = (gPaletteBuffer[0xA0 + ii] & (0x1F << 10)) >> 10;
  }
  LoadPalettes();
  WaitForVBlank();
}

static void UpdateBurningReshef1BackgroundAnimation (void) {
  switch (gCutsceneSpriteState->altSubState) {
    case 0:
      gCutsceneSpriteState->bgFrameIndex = 0;
      LoadBurningReshefBackground2Frame(gCutsceneSpriteState->bgFrameIndex);
      LoadBurningReshefBackground3Frame(gCutsceneSpriteState->bgFrameIndex);
      gCutsceneSpriteState->stepCounter = 0;
      gCutsceneSpriteState->altSubState++;
      break;
    case 1:
      gCutsceneSpriteState->stepCounter++;
      gCutsceneSpriteState->altSubState++;
      break;
    case 2:
      if (gCutsceneSpriteState->bgFrameIndex <= 10)
        gCutsceneSpriteState->bgFrameIndex++;
      else
        gCutsceneSpriteState->bgFrameIndex = 0;
      LoadBurningReshefBackground2Frame(gCutsceneSpriteState->bgFrameIndex);
      LoadBurningReshefBackground3Frame(gCutsceneSpriteState->bgFrameIndex);
      gCutsceneSpriteState->stepCounter = 0;
      gCutsceneSpriteState->altSubState--;
      break;
  }
}

static void UpdateBurningReshef2BackgroundAnimation (void) {
  switch (gCutsceneSpriteState->altSubState) {
    case 0:
      gCutsceneSpriteState->bgFrameIndex = 0;
      LoadBurningReshefBackground2Frame(gCutsceneSpriteState->bgFrameIndex);
      gCutsceneSpriteState->stepCounter = 0;
      gCutsceneSpriteState->altSubState++;
      break;
    case 1:
      gCutsceneSpriteState->stepCounter++;
      gCutsceneSpriteState->altSubState++;
      break;
    case 2:
      if (gCutsceneSpriteState->bgFrameIndex <= 10)
        gCutsceneSpriteState->bgFrameIndex++;
      else
        gCutsceneSpriteState->bgFrameIndex = 0;
      LoadBurningReshefBackground2Frame(gCutsceneSpriteState->bgFrameIndex);
      gCutsceneSpriteState->stepCounter = 0;
      gCutsceneSpriteState->altSubState--;
      break;
  }
  WaitForVBlank();
}

static void UpdateMillenniumItemsScatterBackgroundAnimation (void) {
  switch (gCutsceneSpriteState->altSubState) {
    case 0:
      gCutsceneSpriteState->bgFrameIndex = 0;
      LoadMillenniumItemsScatterBackgroundFrame(gCutsceneSpriteState->bgFrameIndex);
      gCutsceneSpriteState->stepCounter = 0;
      gCutsceneSpriteState->altSubState++;
      break;
    case 1:
      gCutsceneSpriteState->stepCounter++;
      gCutsceneSpriteState->altSubState++;
      break;
    case 2:
      if (gCutsceneSpriteState->bgFrameIndex <= 7)
        gCutsceneSpriteState->bgFrameIndex++;
      else
        gCutsceneSpriteState->bgFrameIndex = 0;
      LoadMillenniumItemsScatterBackgroundFrame(gCutsceneSpriteState->bgFrameIndex);
      gCutsceneSpriteState->stepCounter = 0;
      gCutsceneSpriteState->altSubState--;
      break;
  }
}

static void LoadBurningReshefBackground2Frame (unsigned char arg0) {
  u8 i;
  switch (arg0 % 2) {
    case 0:
      REG_BG2CNT = 0x702;
      LZ77UnCompWram(gCutsceneLzTilesC[arg0 + 1], gBgVram.cbb0 + 0x4000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gCutsceneTileRowsC[arg0 + 1][i], &gBgVram.cbb0[0x7800 + (i + 2) * 64], 60);
      LoadCharblock1();
      break;
    case 1:
      REG_BG2CNT = 0xF06;
      LZ77UnCompWram(gCutsceneLzTilesC[arg0 + 1], gBgVram.cbb0);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gCutsceneTileRowsC[arg0 + 1][i], &gBgVram.cbb0[0x3800 + (i + 2) * 64], 60);
      LoadCharblock0();
      break;
  }
}

static void LoadBurningReshefBackground3Frame (unsigned char arg0) {
  u8 i;
  switch (arg0 % 2) {
    case 0:
      REG_BG3CNT = 0x170B;
      LZ77UnCompWram(gCutsceneLzTilesB[arg0 + 1], gBgVram.cbb0 + 0xC000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gCutsceneTileRowsB[arg0 + 1][i], &gBgVram.cbb0[0xF800 + (i + 2) * 64], 60);
      LoadCharblock3();
      break;
    case 1:
      REG_BG3CNT = 0x1F0F;
      LZ77UnCompWram(gCutsceneLzTilesB[arg0 + 1], gBgVram.cbb0 + 0x8000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gCutsceneTileRowsB[arg0 + 1][i], &gBgVram.cbb0[0xB800 + (i + 2) * 64], 60);
      LoadCharblock2();
      break;
  }
}

static void LoadMillenniumItemsScatterBackgroundFrame (unsigned char arg0) {
  u8 i;
  switch (arg0 % 2) {
    case 0:
      REG_BG3CNT = 0xF83;
      LZ77UnCompWram(gCutsceneLzTilesA[arg0 + 1], gBgVram.cbb0 + 0x8000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gCutsceneTileRowsA[arg0 + 1][i], &gBgVram.cbb0[0xF800 + (i + 2) * 64], 60);
      LoadCharblock2();
      LoadCharblock3();
      break;
    case 1:
      REG_BG3CNT = 0x1F8B;
      LZ77UnCompWram(gCutsceneLzTilesA[arg0 + 1], gBgVram.cbb0);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gCutsceneTileRowsA[arg0 + 1][i], &gBgVram.cbb0[0x7800 + (i + 2) * 64], 60);
      LoadCharblock0();
      LoadCharblock1();
      break;
  }
}

static void LoadBurningReshef1SpriteGraphics (void) {
  u8 i;
  CopySpriteTilesToObjCharBuffer(0, gRomSpriteTiles_003, 0x100);
  CopySpriteTilesToObjCharBuffer(1, gRomSpriteTiles_004, 0x100);
  // UB/Bug: copying past palette buffer
  // happens to land 256 bytes into VRAM buffer
  // probably can't exploit
  CpuCopy16(gPaletteBlockF, gPaletteBuffer + 256, 512);
  for (i = 0; i < 32; i++) {
    gCutsceneSpriteState->paletteRed[i] = gPaletteBuffer[256 + i] & 0x1F;
    gCutsceneSpriteState->paletteGreen[i] = (gPaletteBuffer[256 + i] & (0x1F << 5)) >> 5;
    gCutsceneSpriteState->paletteBlue[i] = (gPaletteBuffer[256 + i] & (0x1F << 10)) >> 10;
  }
}

static void LoadBurningReshef2SpriteGraphics (void) {
  u8 i;
  CopySpriteTilesToObjCharBuffer(0, gRomSpriteTiles_001, 0x100);
  CopySpriteTilesToObjCharBuffer(1, gRomSpriteTiles_002, 0x100);
  // UB/Bug: copying past palette buffer
  // happens to land 256 bytes into VRAM buffer
  // probably can't exploit
  // (maybe not UB, since CpuCopy16 is a builtin gba function)
  CpuCopy16(gPaletteBlockF, gPaletteBuffer + 256, 512);
  for (i = 0; i < 32; i++) {
    gCutsceneSpriteState->paletteRed[i] = gPaletteBuffer[256 + i] & 0x1F;
    gCutsceneSpriteState->paletteGreen[i] = (gPaletteBuffer[256 + i] & (0x1F << 5)) >> 5;
    gCutsceneSpriteState->paletteBlue[i] = (gPaletteBuffer[256 + i] & (0x1F << 10)) >> 10;
  }
}

static void LoadMillenniumItemsScatterSpriteGraphics (void) {
  u8 i;
  CopySpriteTilesToObjCharBuffer(1, gRomSpriteTiles_008, 0x100);
  // UB/Bug: copying past palette buffer
  // happens to land 256 bytes into VRAM buffer
  // probably can't exploit
  CpuCopy16(gPaletteBlockF, gPaletteBuffer + 256, 512);
  for (i = 0; i < 16; i++) {
    gCutsceneSpriteState->paletteCache[i] = gPaletteBuffer[0x160 + i];
    gPaletteBuffer[0x160 + i] = gPaletteBuffer[0x160];
  }
}

extern struct OamFrameHolder *gCutsceneOamListA[], *gCutsceneOamListB[], *gCutsceneOamListC[];
extern struct OamFrameHolder *gCutsceneOamListD[], *gCutsceneOamListE[];

// rng.c returns int; this function was built against a u8-returning prototype
#define RandU8 ((u8 (*)(u8, u8))RandRangeU8)

static void UpdateGodCardsTurnToStoneOam (void) {
  u8 i, j;
  int frame = (u16)(gCutsceneSpriteState->dispatcherFrameCounter % 48) / 8;

  gCutsceneSpriteState->oamWordCache[0][0] = gCutsceneOamListA[0]->sprites->attr0 & 0xFF00 |
                     (gCutsceneOamListA[0]->sprites->attr0 + gCutsceneSpriteState->xScrollOffsets[0] - 16) & 0xFF |
                     0x300;
  gCutsceneSpriteState->oamWordCache[0][1] = gCutsceneOamListA[0]->sprites->attr1 & 0xFE00 |
                     (gCutsceneOamListA[0]->sprites->attr1 + gCutsceneSpriteState->yScrollOffsets[0] - 32) & 0x1FF;
  gCutsceneSpriteState->oamWordCache[0][2] = gCutsceneOamListA[0]->sprites->attr2;

  gCutsceneSpriteState->oamWordCache[3][0] = gCutsceneOamListB[0]->sprites->attr0 & 0xFF00 |
                     (gCutsceneOamListB[0]->sprites->attr0 + gCutsceneSpriteState->xScrollOffsets[1] - 16) & 0xFF |
                     0x300;
  gCutsceneSpriteState->oamWordCache[3][1] = gCutsceneOamListB[0]->sprites->attr1 & 0xFE00 |
                     (gCutsceneOamListB[0]->sprites->attr1 + gCutsceneSpriteState->yScrollOffsets[1] - 32) & 0x1FF |
                     0x600;
  gCutsceneSpriteState->oamWordCache[3][2] = gCutsceneOamListB[0]->sprites->attr2;

  gCutsceneSpriteState->oamWordCache[6][0] = gCutsceneOamListC[0]->sprites->attr0 & 0xFF00 |
                     (gCutsceneOamListC[0]->sprites->attr0 + gCutsceneSpriteState->xScrollOffsets[2] - 16) & 0xFF |
                     0x300;
  gCutsceneSpriteState->oamWordCache[6][1] = gCutsceneOamListC[0]->sprites->attr1 & 0xFE00 |
                     (gCutsceneOamListC[0]->sprites->attr1 + gCutsceneSpriteState->yScrollOffsets[2] - 32) & 0x1FF |
                     0xC00;
  gCutsceneSpriteState->oamWordCache[6][2] = gCutsceneOamListC[0]->sprites->attr2;

  if (gCutsceneSpriteState->dispatcherFrameCounter % 4 == 0) {
    gCutsceneSpriteState->xScrollOffsets[6 + (u16)(gCutsceneSpriteState->dispatcherFrameCounter % 24) / 4] = gCutsceneSpriteState->oamWordCache[0][0] + RandU8(64, 80);
    gCutsceneSpriteState->yScrollOffsets[6 + (u16)(gCutsceneSpriteState->dispatcherFrameCounter % 24) / 4] = (gCutsceneSpriteState->oamWordCache[0][1] & 0x1FF) + RandU8(40, 80);
    gCutsceneSpriteState->xScrollOffsets[12 + (u16)(gCutsceneSpriteState->dispatcherFrameCounter % 24) / 4] = gCutsceneSpriteState->oamWordCache[3][0] + RandU8(64, 80);
    gCutsceneSpriteState->yScrollOffsets[12 + (u16)(gCutsceneSpriteState->dispatcherFrameCounter % 24) / 4] = (gCutsceneSpriteState->oamWordCache[3][1] & 0x1FF) + RandU8(40, 80);
    gCutsceneSpriteState->xScrollOffsets[18 + (u16)(gCutsceneSpriteState->dispatcherFrameCounter % 24) / 4] = gCutsceneSpriteState->oamWordCache[6][0] + RandU8(64, 80);
    gCutsceneSpriteState->yScrollOffsets[18 + (u16)(gCutsceneSpriteState->dispatcherFrameCounter % 24) / 4] = (gCutsceneSpriteState->oamWordCache[6][1] & 0x1FF) + RandU8(40, 80);
  }

  for (i = 0; i < 3; i++) {
    if (!gCutsceneSpriteState->grayscaleDone[i]) {
      for (j = 0; j < 6; j += 2) {
        int n = i * 6 + j;
        (gOamBuffer + 8)[n * 4] = gCutsceneOamListD[0][(frame + n) % 6].sprites->attr0 | gCutsceneSpriteState->xScrollOffsets[n + 6]++;
        (gOamBuffer + 8)[n * 4 + 1] = gCutsceneOamListD[0][(frame + n) % 6].sprites->attr1 | gCutsceneSpriteState->yScrollOffsets[n + 6] & 0x1FF;
        (gOamBuffer + 8)[n * 4 + 2] = gCutsceneOamListD[0][(frame + n) % 6].sprites->attr2 & 0xFC00 |
                                 (gCutsceneOamListD[0][(frame + n) % 6].sprites->attr2 + 0x10) & 0x3FF;
      }
      for (j = 1; j < 6; j += 2) {
        int n = i * 6 + j;
        (gOamBuffer + 8)[n * 4] = gCutsceneOamListE[0][(frame + n) % 6].sprites->attr0 | gCutsceneSpriteState->xScrollOffsets[n + 6]++;
        (gOamBuffer + 8)[n * 4 + 1] = gCutsceneOamListE[0][(frame + n) % 6].sprites->attr1 | gCutsceneSpriteState->yScrollOffsets[n + 6] & 0x1FF;
        (gOamBuffer + 8)[n * 4 + 2] = gCutsceneOamListE[0][(frame + n) % 6].sprites->attr2 & 0xFC00 |
                                 (gCutsceneOamListE[0][(frame + n) % 6].sprites->attr2 + 0x10) & 0x3FF;
      }
    }
    else {
      for (j = 0; j < 6; j++) {
        (gOamBuffer + 8)[(i * 6 + j) * 4] = 0xA0;
        (gOamBuffer + 8)[(i * 6 + j) * 4 + 1] = 0xF0;
        (gOamBuffer + 8)[(i * 6 + j) * 4 + 2] = 0xC00;
      }
    }
  }

  for (j = 0; j < 3; j++) {
    (gOamBuffer + 80)[j * 4] = gCutsceneSpriteState->oamWordCache[j][0];
    (gOamBuffer + 80)[j * 4 + 1] = gCutsceneSpriteState->oamWordCache[j][1];
    (gOamBuffer + 80)[j * 4 + 2] = gCutsceneSpriteState->oamWordCache[j][2];
    (gOamBuffer + 92)[j * 4] = gCutsceneSpriteState->oamWordCache[j + 3][0];
    (gOamBuffer + 92)[j * 4 + 1] = gCutsceneSpriteState->oamWordCache[j + 3][1];
    (gOamBuffer + 92)[j * 4 + 2] = gCutsceneSpriteState->oamWordCache[j + 3][2];
    (gOamBuffer + 104)[j * 4] = gCutsceneSpriteState->oamWordCache[j + 6][0];
    (gOamBuffer + 104)[j * 4 + 1] = gCutsceneSpriteState->oamWordCache[j + 6][1];
    (gOamBuffer + 104)[j * 4 + 2] = gCutsceneSpriteState->oamWordCache[j + 6][2];
  }
}

/*
extern struct {
  u8 filler0[4];
  u32 holderValue;
}* gCutsceneHolder;

void WriteMillenniumItemsScatterOamAffineDouble (void) {
  u8 i;
  for (i = 0; i < 10; i++) {
    gCutsceneHolder->oamEntries
  }
}*/

// Placed in its own section so it lands at 0x08004B44 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004B44")))
void SetupBurningReshef2AndPegasusDisplayOnVBlank (void) {
  u16 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_BG3CNT = 0x1F0B;
  REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_WIN0_ON;
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x1078;
  *((vu8*)REG_ADDR_WININ) = 0x3F;
  *((vu8*)REG_ADDR_WINOUT) = 1;
  gBG2HOFS = 0;
  gBG2VOFS = 0;
  gBG3HOFS = 0;
  gBG3VOFS = 0;
  LoadBgOffsets();
  gBLDCNT = 0x3F4C;
  gBLDALPHA = 0;
  LoadBlendingRegs();
}

// Placed in its own section so it lands at 0x08004C30 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004C30")))
void SetupMillenniumItemsScatterDisplayOnVBlank (void) {
  u16 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_BG3CNT = 0xF83;
  REG_DISPCNT = DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x1078;
  *((vu8*)REG_ADDR_WININ) = 0x3F;
  *((vu8*)REG_ADDR_WINOUT) = 1;
  gBG3HOFS = 0;
  gBG3VOFS = 0xA0;
  LoadBgOffsets();
  gBLDCNT = 0x3FD8;
  gBLDY = 0x10;
  LoadBlendingRegs();
}

// Placed in its own section so it lands at 0x08004CFC between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004CFC")))
void ClearIntroCutsceneSharedMemory (void) {
  u16 i;
  u32 temp;

  temp = gCutsceneSpriteState->state;
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  gCutsceneSpriteState->state = temp;
}

// Placed in its own section so it lands at 0x08004D34 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004D34")))
void LoadGodCardsTurnToStoneSpriteGraphics (void) {
  CopySpriteTilesToObjCharBuffer(0, gRomSpriteTiles_005, 0x100);
  CopySpriteTilesToObjCharBuffer(1, gRomSpriteTiles_006, 0x100);
  CopySpriteTilesToObjCharBuffer(2, gRomSpriteTiles_007, 0x100);
  CpuSet(gPaletteBlockF, (void *)0x02000200, 0x100);
}

// Placed in its own section so it lands at 0x08004E54, after the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text2")))
void RefreshMillenniumItemsScatterOam (void) {
  WriteMillenniumItemsScatterOamAffineDouble();
}

/* Retail pads to the next 4-byte boundary with 00 00; without this the
   linker fills the alignment gap before the following object
   with a Thumb NOP (c0 46) instead. */
asm(".section .text2\n\t.byte 0, 0\n");

// Placed in its own section so it lands at 0x08004894 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004894")))
void ShiftMillenniumItemsScatterPalette (void) {
  u8 i;
  u16 a;
  // The do-while(0) wrapper is load-bearing: its loop-depth ref
  // weighting gives the 367 constant priority over gPaletteBuffer's
  // base for r5/r6, matching retail.
  for (i = 0; i < 15; i++) do {
    gPaletteBuffer[367 - i] = gPaletteBuffer[366 - i];
  } while (0);
  a = gCutsceneSpriteState->frameCounter;
  if ((a & 0x1F) <= 15)
    gPaletteBuffer[352] = gCutsceneSpriteState->paletteCache[0xF & ~a];
  else
    gPaletteBuffer[352] = gCutsceneSpriteState->paletteCache[0];
}

// Placed in its own section so it lands at 0x080045D4 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_80045D4")))
void ApplyStoredIntroSpritePaletteFade (void) {
  u8 i;
  if (gCutsceneSpriteState->fadeLevel1 > 191)
    gCutsceneSpriteState->fadeLevel1 = 0;
  else if (gCutsceneSpriteState->fadeLevel1 > 128)
    gCutsceneSpriteState->fadeLevel1 = 128;
  for (i = 0; i < 32; i++) {
    gPaletteBuffer[256 + i] =
      gCutsceneSpriteState->paletteRed[i] - gCutsceneSpriteState->paletteRed[i] * gCutsceneSpriteState->fadeLevel1 / 128
    | gCutsceneSpriteState->paletteGreen[i] - gCutsceneSpriteState->paletteGreen[i] * gCutsceneSpriteState->fadeLevel1 / 128 << 5
    | gCutsceneSpriteState->paletteBlue[i] - gCutsceneSpriteState->paletteBlue[i] * gCutsceneSpriteState->fadeLevel1 / 128 << 10;
  }
}

// Placed in its own section so it lands at 0x080048F8 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004A18")))
void SetupGodCardsTurnToStoneDisplayOnVBlank (void) {
  u16 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_BG1CNT = 0x140A;
  REG_BG2CNT = 0x150A;
  REG_BG3CNT = 0x0C03;
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_WIN0_ON;
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x1078;
  *((vu8*)REG_ADDR_WININ) = 0x3F;
  *((vu8*)REG_ADDR_WINOUT) = 1;
  gBG0HOFS = 0;
  // The do-while wrappers are load-bearing: their loop-depth ref
  // weighting gives gBG0VOFS's and gBG1HOFS's address pseudos
  // priority for r7 and ip respectively, matching retail. gBG0VOFS
  // needs the extra nesting level (refs 3->4) to stay ahead of
  // gBG1HOFS: converting UpdateReshefVisionBg2AffineMatrix to C shifted the TU-global
  // *.LC constant numbering, which permuted GCSE PRE's reaching-reg
  // numbering for these hoisted address loads so the plain
  // same-depth weighting allocated them in the wrong order.
  do { do {
    gBG0VOFS = 0;
  } while (0); } while (0);
  do {
    gBG1HOFS = 0;
  } while (0);
  gBG1VOFS = 0xA0;
  gBG2HOFS = 0;
  gBG2VOFS = 0xA0;
  gBG3HOFS = 0;
  gBG3VOFS = 0;
  LoadBgOffsets();
  gBLDCNT = 0xFF;
  gBLDY = 0x10;
  LoadBlendingRegs();
}

__attribute__((section(".text_80048F8")))
void SetupCommonIntroDisplayOnVBlank (void) {
  u16 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_BG2CNT = 0x702;
  REG_BG3CNT = 0x170B;
  REG_DISPCNT = DISPCNT_BG3_ON | DISPCNT_WIN0_ON;
  REG_WIN0H = 0xF0;
  REG_WIN0V = 0x1078;
  *((vu8*)REG_ADDR_WININ) = 0x3F;
  *((vu8*)REG_ADDR_WINOUT) = 1;
  gBG0HOFS = 0;
  gBG0VOFS = 0;
  gBG1HOFS = 0;
  gBG1VOFS = 0;
  gBG2HOFS = 0;
  gBG2VOFS = 0;
  gBG3HOFS = 0;
  gBG3VOFS = 0;
  LoadBgOffsets();
  gBLDCNT = 0x3F48;
  gBLDALPHA = 0;
  LoadBlendingRegs();
}

// Placed in its own section so it lands at 0x08004318 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004318")))
void WriteMillenniumItemsScatterOamAffineErase (void) {
  u8 i;
  u16 (*src)[4];
  struct IntroCutsceneState *p;
  i = 0;
  src = gCutsceneHolder->oamEntries;
  for (; i < 10; i++) {
    *(u16 *)((u8 *)gOamBuffer + i * 8) = src[i][0] & 0xFF00 | (src[i][0] + (p = gCutsceneSpriteState)->xScrollOffsets[0]) & 0xFF | 0x400;
    *(u16 *)((u8 *)gOamBuffer + i * 8 + 2) = src[i][1] & 0xFF00 | (src[i][1] + p->yScrollOffsets[0]) & 0x1FF;
    *(u16 *)((u8 *)gOamBuffer + i * 8 + 4) = src[i][2] & 0xFC00 | (src[i][2] + 0x200) & 0x3FF;
  }
}

// Placed in its own section so it lands at 0x080043D0 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_80043D0")))
void UpdateIntroCutsceneAffineMatrices (void) {
  u16 *oam;
  u16 a = fix_mul(sin_cos_table[64], fix_inverse((s16)gCutsceneSpriteState->affineScaleX[0]));
  u16 b = fix_mul(sin_cos_table[0], fix_inverse((s16)gCutsceneSpriteState->affineScaleX[0]));
  u16 c = fix_mul(-sin_cos_table[0], fix_inverse((s16)gCutsceneSpriteState->affineScaleY[0]));
  u16 d = fix_mul(sin_cos_table[64], fix_inverse((s16)gCutsceneSpriteState->affineScaleY[0]));
  oam = (u16 *)((u8 *)gOamBuffer + 6);
  oam[0] = a;
  oam[4] = b;
  oam[8] = c;
  oam[12] = d;
  {
    u16 e = fix_mul(sin_cos_table[64], fix_inverse((s16)gCutsceneSpriteState->affineScaleX[1]));
    u16 f = fix_mul(sin_cos_table[0], fix_inverse((s16)gCutsceneSpriteState->affineScaleX[1]));
    u16 g = fix_mul(-sin_cos_table[0], fix_inverse((s16)gCutsceneSpriteState->affineScaleY[1]));
    u16 h = fix_mul(sin_cos_table[64], fix_inverse((s16)gCutsceneSpriteState->affineScaleY[1]));
    oam[48] = e;
    oam[52] = f;
    oam[56] = g;
    oam[60] = h;
  }
  {
    u16 i = fix_mul(sin_cos_table[64], fix_inverse((s16)gCutsceneSpriteState->affineScaleX[2]));
    u16 j = fix_mul(sin_cos_table[0], fix_inverse((s16)gCutsceneSpriteState->affineScaleX[2]));
    u16 k = fix_mul(-sin_cos_table[0], fix_inverse((s16)gCutsceneSpriteState->affineScaleY[2]));
    u16 l = fix_mul(sin_cos_table[64], fix_inverse((s16)gCutsceneSpriteState->affineScaleY[2]));
    oam[96] = i;
    oam[100] = j;
    oam[104] = k;
    oam[108] = l;
  }
}

// Placed in its own section so it lands at 0x08004678 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004678")))
void ApplyIntroCutsceneSecondaryPaletteFade (void) {
  u8 i;
  if (gCutsceneSpriteState->fadeLevel2 > 191)
    gCutsceneSpriteState->fadeLevel2 = 0;
  else if (gCutsceneSpriteState->fadeLevel2 > 128)
    gCutsceneSpriteState->fadeLevel2 = 128;
  for (i = 0; i < 16; i++) {
    gPaletteBuffer[i + 0x90] =
      gCutsceneSpriteState->paletteRed[i + 0x20] - gCutsceneSpriteState->paletteRed[i + 0x20] * gCutsceneSpriteState->fadeLevel2 / 128
    | gCutsceneSpriteState->paletteGreen[i + 0x20] - gCutsceneSpriteState->paletteGreen[i + 0x20] * gCutsceneSpriteState->fadeLevel2 / 128 << 5
    | gCutsceneSpriteState->paletteBlue[i + 0x20] - gCutsceneSpriteState->paletteBlue[i + 0x20] * gCutsceneSpriteState->fadeLevel2 / 128 << 10;
  }
}

// Placed in its own section so it lands at 0x08004730 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004730")))
void ApplyIntroCutsceneFinalPaletteFade (void) {
  u8 i;
  int temp;
  int temp2;
  int temp3;
  if (gCutsceneSpriteState->fadeInLevel > 191)
    gCutsceneSpriteState->fadeInLevel = 0;
  else if (gCutsceneSpriteState->fadeInLevel > 128)
    gCutsceneSpriteState->fadeInLevel = 128;
  for (i = 0; i < 32; i++) {
    temp = gPaletteBuffer[i] & 0x1F;
    temp2 = (gPaletteBuffer[i] & (0x1F << 5)) >> 5;
    temp3 = (gPaletteBuffer[i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[i] =
      temp - temp * gCutsceneSpriteState->fadeInLevel / 128
    | (temp2 - temp2 * gCutsceneSpriteState->fadeInLevel / 128) << 5
    | (temp3 - temp3 * gCutsceneSpriteState->fadeInLevel / 128) << 10;
  }
  for (i = 0; i < 16; i++) {
    temp = gPaletteBuffer[0x90 + i] & 0x1F;
    temp2 = (gPaletteBuffer[0x90 + i] & (0x1F << 5)) >> 5;
    temp3 = (gPaletteBuffer[0x90 + i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[0x90 + i] =
      temp - temp * gCutsceneSpriteState->fadeInLevel / 128
    | (temp2 - temp2 * gCutsceneSpriteState->fadeInLevel / 128) << 5
    | (temp3 - temp3 * gCutsceneSpriteState->fadeInLevel / 128) << 10;
  }
  for (i = 0; i < 16; i++) {
    temp = gPaletteBuffer[256 + i] & 0x1F;
    temp2 = (gPaletteBuffer[256 + i] & (0x1F << 5)) >> 5;
    temp3 = (gPaletteBuffer[256 + i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[256 + i] =
      temp - temp * gCutsceneSpriteState->fadeInLevel / 128
    | (temp2 - temp2 * gCutsceneSpriteState->fadeInLevel / 128) << 5
    | (temp3 - temp3 * gCutsceneSpriteState->fadeInLevel / 128) << 10;
  }
}

struct Oam123_8 {
  u16 attr0;
  u16 attr1;
  u16 attr2;
  u16 attr3;
};

__attribute__((section(".text_8004260")))
void WriteMillenniumItemsScatterOamAffineDouble (void) {
  u8 i;
  struct Oam123_8* src;
  i = 0;
  src = (struct Oam123_8*)gCutsceneHolder->oamEntries;
  for (; i < 10; i++) {
    gOamBuffer[i * 4] = src[i].attr0 & 0xFF00 | (src[i].attr0 + gCutsceneSpriteState->xScrollOffsets[0]) & 0xFF | 0x600;
    *(u16*)((u8*)gOamBuffer + 2 + i * 8) = src[i].attr1 & 0xFF00 | (src[i].attr1 + gCutsceneSpriteState->yScrollOffsets[0]) & 0x1FF;
    *(u16*)((u8*)gOamBuffer + 4 + i * 8) = src[i].attr2 & 0xFC00 | (src[i].attr2 + 0x200) & 0x3FF;
  }
}
