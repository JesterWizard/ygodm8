#include "global.h"

extern const signed short sin_cos_table[]; //TODO: move to header

// unused after initialization?
signed short g2020C00[/*ARRAY_COUNT(sin_cos_table)*/228];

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



extern const unsigned short gUnk_8063FC0[][30];
extern const unsigned short gUnk_8064038[];



// these belong in a different file since they're near the end of all .rodata
extern const u16 gUnk_8A44F5C[][45];
extern const u16 gUnk_8A44F9C[][45];
extern const u16 gUnk_8A453EE[][45];
extern const u16 gUnk_8A4542E[][45];
extern const u16 gUnk_8A45880[][15];
extern const u16 gUnk_8A45AD8[][15];
extern const u16 gUnk_8A45C5E[][15];
extern const u32 gUnk_8A45DE4[];
extern const u32 gUnk_8A47010[];
extern const u32 gUnk_8A481C8[];
extern const u32 gUnk_8A492D8[];
extern const unsigned short gUnk_8A4A430[];
extern const unsigned char gUnk_8A4A490[]; // fire/flames tiles
extern const unsigned char gUnk_8A4E490[];
extern const unsigned char gUnk_8A50490[];
extern const unsigned short gUnk_8A52490[]; // 48 colors total; third palette (16 colors) is a duplicate of the first


extern const u32 gUnk_8A52618[];
extern const u32 gUnk_8A536F4[];


extern const u32 gUnk_8A5E54C[];
extern const u32 gUnk_8A5F8E8[];


extern const u16 gUnk_8AA6358[];
extern const u16 gUnk_8AA6558[];



extern const u32 gUnk_8A6F6F4[];
extern const u32 gUnk_8A71A60[];
extern const u32 gUnk_8A72DFC[];
extern const u32 gUnk_8A75548[];
extern const u32 gUnk_8A950D4[];
extern const unsigned char gUnk_8A96358[];
extern const unsigned char gUnk_8A98358[];
extern const unsigned char gUnk_8AA4358[];
extern const unsigned char gUnk_8A9A358[];
extern const unsigned char gUnk_8A9C358[];
extern const unsigned char gUnk_8A9E358[];

extern const u16 gUnk_8AA6758[];
extern const u16 gUnk_8AA6958[][30];
extern const u16 gUnk_8AA6C64[][30];


extern const u16 gUnk_8AA8DE8[][30];
extern const u16 gUnk_8AA90F4[][30];
extern const u16 gUnk_8AAB278[][30];
extern const u16 gUnk_8AAB9F8[][30];
extern const u16 gUnk_8AABD04[][30];
extern const u16 gUnk_8AAC010[][30];
extern const u16 gUnk_8AAC394[][30];
extern const u16 gUnk_8AADBF4[][30];



extern const u32* CONST_DATA gUnk_8FA3A4C[];
extern const u32* CONST_DATA gUnk_8FA3A80[];
extern const u32* CONST_DATA gUnk_8FA3AB4[];

extern u16 (*gUnk_8FA3ADC[])[30];
extern u16 (*gUnk_8FA3B10[])[30];
extern u16 (*gUnk_8FA3B44[])[30];


struct Credits {
  u32 state;
  u16 frameCounter;
  u16 unk6;
  u16 unk8;
  u8 blendWeight;
};

extern struct Credits* gCreditsData;
struct UnkFA3630 {
  u8 unk0;
  u8 unk1[3];
  struct Oam123 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
  }* unk4;
};

extern struct UnkFA3630 * const gUnk_8FA3630[];
extern struct UnkFA3630 * const gUnk_8FA3770;
extern struct UnkFA3630 * const gUnk_8FA37E8[];
extern struct {
  u32 unk0;
  u16 (*unk4)[4];
} *gUnk_8FA3A44;
extern u16 (*gCreditsTilemaps[])[30];
extern const u8 g8063FA0[][2];
extern u8 gSharedMem[];
void bzero (void*, unsigned);
s16 fix_inverse (s16);
s16 fix_mul (s16, s16);
extern u16 gOamBuffer[];
extern u16 gCreditsPalette[];
void ClearGraphicsBuffers (void);
extern u32 gCreditsTileset[];
void WaitForHBlank (void);



struct Unk8DF7590 {
  u32 unk0;
  u32 unk4;
  u16 unk8;
  u8 unkA;
  u8 unkB;
  u8 fillerC[2];
  s8 unkE[16];
  s8 unk1E[16];
  s8 unk2E[16];
  u8 unk3E;
  u8 unk3F;
  u8 unk40;
  u8 unk41;
  u8 unk42;
  u8 filler43;
  u16 unk44;
  u16 unk46;
  u8 unk48[14];
  u8 unk56[14];
  u8 unk64[14];
  u8 unk72[14];
  u16 unk80;
  u16 unk82;
  u16 unk84;
} extern * g8DF7590;
struct Unk8DF7594 {
  u32 unk0;
  u32 unk4;
  u8 unk8;
  u8 filler9;
  u16 unkA;
  u16 unkC[3];
  u16 unk12;
  u8 unk14;
  u8 filler15;
  u16 unk16[16];
  s8 unk36[96];
  s8 unk96[96];
  s8 unkF6[96];
  u8 unk156;
  u8 unk157;
  u8 unk158;
  u8 filler159;
  u16 unk15A[24];
  u8 unk18A[24];
  u8 unk1A2;
  u8 unk1A3;
  u8 unk1A4;
  u8 filler1A5;
  u16 unk1A6;
  u8 unk1A8;
  u8 filler1A9;
  u16 unk1AA[9][3];
  u8 filler1E0[6];
  u8 unk1E6[3];
  u8 filler1E9;
  u16 unk1EA[3];
  u16 unk1F0;
  u16 unk1F2[3];
  u16 unk1F8;
  u8 filler1FA[2];
  u16 unk1FC;
  u8 unk1FE;
} extern * g8DF7594;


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
        if (++gCreditsData->unk6 > 60) {
          gCreditsData->blendWeight = 0;
          gBLDALPHA = (16 - gCreditsData->blendWeight) << 8 | gCreditsData->blendWeight;
          LoadBlendingRegs();
          gCreditsData->unk6 = 0;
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
          if (gCreditsData->unk8 < 16)
            gCreditsData->unk8++;
          else
            gCreditsData->unk8 = 0;
          if (gCreditsData->unk8 < 15) {
            u8 i;
            CpuFastFill(0, gBgVram.sbb1E, 0x800);
            for (i = 0; i < g8063FA0[gCreditsData->unk8][1]; i++)
              CpuCopy16(gCreditsTilemaps[gCreditsData->unk8][i], &gBgVram.sbb1E[g8063FA0[gCreditsData->unk8][0] + i], 62);
            switch (gCreditsData->unk8) {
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
        if (++gCreditsData->unk6 > 270) {
          if (gCreditsData->unk8 < 16) {
            gCreditsData->state = 4;
            gBG1VOFS = 448;
            LoadBgOffsets();
          }
          else
            gCreditsData->state = 9;
          gCreditsData->unk6 = 0;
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
          if (gCreditsData->unk8 < 16)
            gCreditsData->unk8++;
          else
            gCreditsData->unk8 = 0;
          CpuFastFill(0, gBgVram.sbb1F, 0x800);
          for (i = 0; i < g8063FA0[gCreditsData->unk8][1]; i++)
            CpuCopy16(gCreditsTilemaps[gCreditsData->unk8][i], &gBgVram.sbb1F[g8063FA0[gCreditsData->unk8][0] + i], 62);
          switch (gCreditsData->unk8) {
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
        if (++gCreditsData->unk6 > 270) {
          if (gCreditsData->unk8 < 16) {
            gBG0VOFS = 448;
            LoadBgOffsets();
            gCreditsData->state = 8;
          }
          else
            gCreditsData->state = 9;
          gCreditsData->unk6 = 0;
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
          if (gCreditsData->unk8 < 16)
            gCreditsData->unk8++;
          else
            gCreditsData->unk8 = 0;
          {
            u8 i;
            CpuFastFill(0, gBgVram.sbb1E, 0x800);
            for (i = 0; i < g8063FA0[gCreditsData->unk8][1]; i++)
              CpuCopy16(gCreditsTilemaps[gCreditsData->unk8][i], &gBgVram.sbb1E[g8063FA0[gCreditsData->unk8][0] + i], 62);
            switch (gCreditsData->unk8) {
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
  for (i = 0; i < g8063FA0[0][1]; i++)
    CpuCopy16(gCreditsTilemaps[0][i], &gBgVram.sbb1F[g8063FA0[0][0] + i], 62);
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
    switch (g8DF7590->unk4) {
      case 0:
        g8DF7590->unk3E = 128;
        ApplyReshefVisionFlamePaletteFade();
        LoadPalettes();
        r5 = 0;
        g8DF7590->unk4++;
        break;
      case 1:
        if (r5 % 3 == 0) {
          if (g8DF7590->unk3E)
            g8DF7590->unk3E -= 2;
          ApplyReshefVisionFlamePaletteFade();
          LoadPalettes();
        }
        r5++;
        if (!g8DF7590->unk3E) {
          r5 = 0;
          g8DF7590->unk4++;
        }
        break;
      case 2:
        AdvanceReshefVisionAffineZoom();
        if (!(r5 & 0x10)) {
          if (g8DF7590->unk3E < 128)
            g8DF7590->unk3E += 2;
          ApplyReshefVisionFlamePaletteFade();
        }
        else {
          if (g8DF7590->unk3E)
            g8DF7590->unk3E -= 2;
          ApplyReshefVisionFlamePaletteFade();
        }
        LoadPalettes();
        if (g8DF7590->unk82 == 256)
          g8DF7590->unk4++;
        r5++;
        break;
      case 3:
        ProcessReshefVisionBackgroundSlideshow();
        if (g8DF7590->unk3E < 128)
          g8DF7590->unk3E += 2;
        if (g8DF7590->unk0 == 5) {
          g8DF7590->unk4++;
          r5 = 0;
        }
        ApplyReshefVisionFlamePaletteFade();
        LoadPalettes();
        break;
      case 4:
        if (g8DF7590->unk3E < 128)
          g8DF7590->unk3E += 2;
        ApplyReshefVisionFlamePaletteFade();
        LoadPalettes();
        if (r5 > 60) {
          g8DF7590->unk4++;
          r5 = 0;
        }
        r5++;
        break;
      case 5:
        if (r5 % 4 == 0) {
          g8DF7590->unk3F++;
          ApplyReshefVisionMainPaletteFade();
          LoadPalettes();
        }
        r5++;
        if (g8DF7590->unk3F > 47) {
          FadeOutAllMusic(8);
          g8DF7590->unk4++;
          r5 = 0;
        }
        break;
      case 6:
         if (r5 % 4 == 0) {
          g8DF7590->unk40++;
          ApplyReshefVisionObjectPalette2Fade();
          LoadPalettes();
        }
        r5++;
        if (g8DF7590->unk40 > 47) {
          g8DF7590->unk4++;
          r5 = 0;
        }
        break;
      case 7:
        break;
    }
    for (i = 0; i < 14; i++) {
      g8DF7590->unk48[i] -= g8DF7590->unk64[i];
      g8DF7590->unk56[i] -= g8DF7590->unk72[i];
    }
    g8DF7590->unk41++;
    UpdateReshefVisionSpriteAffineMatrix();
    UpdateReshefVisionOam();
    LoadOam();
    if (g8DF7590->unk80 % 9 == 0 && g8DF7590->unk42)
      g8DF7590->unk42--;
    if (g8DF7590->unk80 % 8 == 0 && gBG0HOFS)
      gBG0HOFS--;
    if (g8DF7590->unk4 == 7)
      break;
    LoadBgOffsets();
    gBLDALPHA = r7 << 8 | r6;
    LoadBlendingRegs();
    UpdateButtonRepeatState();
    g8DF7590->unk80++;
    SetVBlankCallback(LoadAffineRegs);
    WaitForVBlank();
  }
}

static void InitReshefVisionState (void) {
  u8 i;
  g8DF7590->unk4 = 0;
  g8DF7590->unk0 = 0;
  g8DF7590->unk80 = 0;
  g8DF7590->unkA = 0;
  g8DF7590->unkB = 0;
  g8DF7590->unk42 = 64;
  g8DF7590->unk3F = 0;
  g8DF7590->unk40 = 0;
  g8DF7590->unk44 = 0xFF4C;
  g8DF7590->unk46 = 0;
  g8DF7590->unk41 = 0;
  g8DF7590->unk82 = 128;
  g8DF7590->unk84 = 128;
  for (i = 0; i < 14; i++) {
    g8DF7590->unk48[i] = RandRangeU8(0, 240);
    g8DF7590->unk56[i] = RandRangeU8(0, 160);
    g8DF7590->unk64[i] = RandRangeU8(1, 4);
    g8DF7590->unk72[i] = RandRangeU8(1, 4);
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
  for (i = 0; i < ARRAY_COUNT(g2020C00); i++)
    g2020C00[i] = sin_cos_table[i] / 4;
  LZ77UnCompWram(gUnk_8A47010, gBgVram.cbb0);
  LZ77UnCompWram(gUnk_8A481C8, gBgVram.cbb0 + 0x4000);
  LZ77UnCompWram(gUnk_8A45DE4, gBgVram.cbb0 + 0x8000);
  for (i = 0; i < 20; i++)
    DmaCopy16(3, gUnk_8A45880[i], &gBgVram.cbb0[0x3800 + i * 32], 30);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gUnk_8A45AD8[i], &gBgVram.cbb0[0x7800 + (i + 2) * 32], 30);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gUnk_8A44F5C[i], &gBgVram.cbb0[0xE000 + (i + 2) * 64], 64);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gUnk_8A44F9C[i], &gBgVram.cbb0[0xE800 + (i + 2) * 64], 26);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gUnk_8A453EE[i], &gBgVram.cbb0[0xF000 + (i + 2) * 64], 64);
  for (i = 0; i < 13; i++)
    DmaCopy16(3, gUnk_8A4542E[i], &gBgVram.cbb0[0xF800 + (i + 2) * 64], 26);
  for (i = 0; i < 2; i++)
    DmaCopy16(3, gUnk_8063FC0[i], &gBgVram.cbb0[0xF000 + (i + 17) * 64], 60);
  CpuCopy16(gUnk_8A4A430, gPaletteBuffer, 96);
  CpuCopy16(gUnk_8064038, gPaletteBuffer + 0xF0, 32);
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
    u32 temp = vcount + g8DF7590->unk80 * 2;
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
  CopySpriteTilesToObjCharBuffer(0, gUnk_8A4A490, 0x100);
  CopySpriteTilesToObjCharBuffer(2, gUnk_8A4E490, 0x100);
  CopySpriteTilesToObjCharBuffer(3, gUnk_8A50490, 0x100);
  CpuCopy16(gUnk_8A52490, gPaletteBuffer + 256, 96);
  for (i = 0; i < 16; i++) {
    // this goes into obj pal, make g02000000 a unified array
    // for both palettes
    g8DF7590->unkE[i] = gPaletteBuffer[272 + i] & 0x1F;
    g8DF7590->unk1E[i] = (gPaletteBuffer[272 + i] & (0x1F << 5)) >> 5;
    g8DF7590->unk2E[i] = (gPaletteBuffer[272 + i] & (0x1F << 10)) >> 10;
  }
}

static void ApplyReshefVisionFlamePaletteFade (void) {
  u8 i;
  if (g8DF7590->unk3E > 191)
    g8DF7590->unk3E = 0;
  else if (g8DF7590->unk3E > 128)
    g8DF7590->unk3E = 128;
  for (i = 0; i < 16; i++) {
    // macro?
    gPaletteBuffer[272 + i] =
      g8DF7590->unkE[i] - g8DF7590->unkE[i] * g8DF7590->unk3E / 128
    | g8DF7590->unk1E[i] - g8DF7590->unk1E[i] * g8DF7590->unk3E / 128 << 5
    | g8DF7590->unk2E[i] - g8DF7590->unk2E[i] * g8DF7590->unk3E / 128 << 10;
  }
}

static void ApplyReshefVisionMainPaletteFade (void) {
  u8 i;
  if (g8DF7590->unk3F > 191)
    g8DF7590->unk3F = 0;
  else if (g8DF7590->unk3F > 128)
    g8DF7590->unk3F = 128;
  for (i = 0; i < 48; i++) {
    // macro?
    int temp = gPaletteBuffer[i] & 0x1F;
    int temp2 = (gPaletteBuffer[i] & (0x1F << 5)) >> 5;
    int temp3 = (gPaletteBuffer[i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[i] =
      temp - temp * g8DF7590->unk3F / 128
    | (temp2 - temp2 * g8DF7590->unk3F / 128) << 5
    | (temp3 - temp3 * g8DF7590->unk3F / 128) << 10;
  }
  for (i = 0; i < 16; i++) {
    // macro?
    int temp = gPaletteBuffer[256 + i] & 0x1F;
    int temp2 = (gPaletteBuffer[256 + i] & (0x1F << 5)) >> 5;
    int temp3 = (gPaletteBuffer[256 + i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[256 + i] =
      temp - temp * g8DF7590->unk3F / 128
    | (temp2 - temp2 * g8DF7590->unk3F / 128) << 5
    | (temp3 - temp3 * g8DF7590->unk3F / 128) << 10;
  }
}

static void ApplyReshefVisionObjectPalette2Fade (void) {
  u8 i;
  if (g8DF7590->unk40 > 191)
    g8DF7590->unk40 = 0;
  else if (g8DF7590->unk40 > 128)
    g8DF7590->unk40 = 128;
  for (i = 0; i < 16; i++) {
    // macro?
    u16 temp = gPaletteBuffer[288 + i] & 0x1F;
    u16 temp2 = (gPaletteBuffer[288 + i] & (0x1F << 5)) >> 5;
    u16 temp3 = (gPaletteBuffer[288 + i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[288 + i] =
      temp - temp * g8DF7590->unk40 / 128
    | (temp2 - temp2 * g8DF7590->unk40 / 128) << 5
    | (temp3 - temp3 * g8DF7590->unk40 / 128) << 10;
  }
}

static void AdvanceReshefVisionAffineZoom (void) {
  if (g8DF7590->unk80 % 2 == 0 && g8DF7590->unk44 < 0xFFF0)
    g8DF7590->unk44++;
  if (g8DF7590->unk44 > 0xFFE8) {
    if (g8DF7590->unk82 < 256) {
      g8DF7590->unk82 += g8DF7590->unk46;
      g8DF7590->unk84 += g8DF7590->unk46;
      g8DF7590->unk46++;
    }
    else {
      g8DF7590->unk82 = 256;
      g8DF7590->unk84 = 256;
    }
  }
  UpdateReshefVisionBg2AffineMatrix();
}

static void ProcessReshefVisionBackgroundSlideshow (void) {
  switch (g8DF7590->unk0) {
    case 0:
      LoadReshefVisionBackgroundSlide(0);
      g8DF7590->unk8 = 0;
      g8DF7590->unk0++;
      break;
    case 2:
      LoadReshefVisionBackgroundSlide(1);
      g8DF7590->unk8 = 0;
      g8DF7590->unk0++;
      break;
    case 1:
    case 3:
      g8DF7590->unk8++;
      if (g8DF7590->unk8 % 4 == 0)
        g8DF7590->unk0++;
      break;
    case 4:
      LoadReshefVisionBackgroundSlide(2);
      g8DF7590->unk8 = 0;
      g8DF7590->unk0++;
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
      LZ77UnCompWram(gUnk_8A481C8, gBgVram.cbb0 + 0x4000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gUnk_8A45AD8[i], &gBgVram.cbb0[0x7800 + (i + 2) * 32], 30);
      LoadCharblock1();
      break;
    case 1:
      REG_BG2CNT = 0x4F85;
      LZ77UnCompWram(gUnk_8A492D8, gBgVram.cbb0);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gUnk_8A45C5E[i], &gBgVram.cbb0[0x3800 + (i + 2) * 32], 30);
      LoadCharblock0();
      break;
    case 3:
      REG_BG2CNT = 0x4F85;
      LZ77UnCompWram(gUnk_8A47010, gBgVram.cbb0);
      for (i = 0; i < 20; i++)
        DmaCopy16(3, gUnk_8A45880[i], &gBgVram.cbb0[0x3800 + i * 32], 30);
      LoadCharblock0();
      break;
  }
}

// OAM is written through gOamBuffer + n: indexing the array directly compiles differently.
static void UpdateReshefVisionOam (void) {
  u8 i, j;
  if (g8DF7590->unkA == gUnk_8FA3630[0][g8DF7590->unkB].unk0) {
    g8DF7590->unkA = 0;
    g8DF7590->unkB++;
  }
  else
    g8DF7590->unkA++;
  if (gUnk_8FA3630[0][g8DF7590->unkB].unk0 == 0)
    g8DF7590->unkB = 0;
  for (i = 0; i < 3; i++)
    for (j = 0; j < 4; j++) {
      *(gOamBuffer + j * 4 + i * 16) = (gUnk_8FA3630[0][g8DF7590->unkB].unk4[i].unk0 & 0xFF00) | ((gUnk_8FA3630[0][g8DF7590->unkB].unk4[i].unk0 + 80) & 0xFF);
      *(gOamBuffer + j * 4 + i * 16 + 1) = (gUnk_8FA3630[0][g8DF7590->unkB].unk4[i].unk2 & 0xFE00) | ((gUnk_8FA3630[0][g8DF7590->unkB].unk4[i].unk2 + j * 64) & 0x1FF);
      *(gOamBuffer + j * 4 + i * 16 + 2) = gUnk_8FA3630[0][g8DF7590->unkB].unk4[i].unk4 | 0x800;
    }
  for (j = 0; j < 39; j++) {
    *(gOamBuffer + (j + 12) * 4) = (gUnk_8FA3770->unk4[j].unk0 & 0xFF00) | ((gUnk_8FA3770->unk4[j].unk0 + g8DF7590->unk42) & 0xFF);
    *(gOamBuffer + (j + 12) * 4 + 1) = gUnk_8FA3770->unk4[j].unk2;
    *(gOamBuffer + (j + 12) * 4 + 2) = gUnk_8FA3770->unk4[j].unk4 | 0xC10;
  }
  for (j = 0; j < 14; j++) {
    *(gOamBuffer + (j + 51) * 4) = (gUnk_8FA37E8[j]->unk4->unk0 & 0xFF00) | g8DF7590->unk56[j] | 0x300;
    *(gOamBuffer + (j + 51) * 4 + 1) = (gUnk_8FA37E8[j]->unk4->unk2 & 0xFE00) | g8DF7590->unk48[j];
    *(gOamBuffer + (j + 51) * 4 + 2) = gUnk_8FA37E8[j]->unk4->unk4;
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
  center = g8DF7590->unk44;
  pa = fix_mul(sin_cos_table[64], fix_inverse(g8DF7590->unk82));
  pb = fix_mul(sin_cos_table[0], fix_inverse(g8DF7590->unk82));
  pc = fix_mul(-sin_cos_table[0], fix_inverse(g8DF7590->unk84));
  pd = fix_mul(sin_cos_table[64], fix_inverse(g8DF7590->unk84));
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
    a = sin_cos_table[g8DF7590->unk41 + 64];
    t1 = fix_mul(a, fix_inverse(256));
    a = sin_cos_table[g8DF7590->unk41];
    t2 = fix_mul(a, fix_inverse(256));
    a = -sin_cos_table[g8DF7590->unk41];
    t3 = fix_mul(a, fix_inverse(256));
    t4 = fix_mul(sin_cos_table[g8DF7590->unk41 + 64], fix_inverse(256));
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
  g8DF7594->unk0 = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (g8DF7594->unk0) {
      case 0:
        g8DF7594->unk0 = 1;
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
        g8DF7594->unk1FE = 1;
        break;
      default:
        g8DF7594->unk0 = 0;
        break;
    }
    if (g8DF7594->unk1FE == 1)
      break;
    g8DF7594->unk1FC++;
    WaitForVBlank();
  }
}

void RunBurningReshef1Cutscene (void) {
  InitCommonIntroCutsceneGraphics();
  g8DF7594->unk0 = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (g8DF7594->unk0) {
      case 0:
        g8DF7594->unk0 = 1;
        break;
      case 1:
        ProcessBurningReshef1Scene();
        break;
      case 2:
        g8DF7594->unk0 = 5;
        break;
      case 5:
        g8DF7594->unk1FE = 1;
        break;
      default:
        g8DF7594->unk0 = 0;
        break;
    }
    if (g8DF7594->unk1FE == 1)
      break;
    g8DF7594->unk1FC++;
    WaitForVBlank();
  }
}

void RunGodCardsTurnToStoneCutscene (void) {
  InitCommonIntroCutsceneGraphics();
  g8DF7594->unk0 = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (g8DF7594->unk0) {
      case 0:
        g8DF7594->unk0 = 1;
        break;
      case 1:
        ProcessGodCardsTurnToStoneScene();
        break;
      case 2:
        g8DF7594->unk0 = 5;
        break;
      case 5:
        g8DF7594->unk1FE = 1;
        break;
      default:
        g8DF7594->unk0 = 0;
        break;
    }
    if (g8DF7594->unk1FE == 1)
      break;
    g8DF7594->unk1FC++;
    WaitForVBlank();
  }
}

void RunBurningReshef2AndSolChevalskyCutscene (void) {
  InitCommonIntroCutsceneGraphics();
  g8DF7594->unk0 = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (g8DF7594->unk0) {
      case 0:
        g8DF7594->unk0 = 1;
        break;
      case 1:
        ProcessBurningReshef2AndSolChevalskyScene();
        break;
      case 2:
        g8DF7594->unk0 = 5;
        break;
      case 5:
        g8DF7594->unk1FE = 1;
        break;
      default:
        g8DF7594->unk0 = 0;
        break;
    }
    if (g8DF7594->unk1FE == 1)
      break;
    g8DF7594->unk1FC++;
    WaitForVBlank();
  }
}

void RunMillenniumItemsScatterCutscene (void) {
  InitCommonIntroCutsceneGraphics();
  g8DF7594->unk0 = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (g8DF7594->unk0) {
      case 0:
        g8DF7594->unk0 = 1;
        break;
      case 1:
        ProcessMillenniumItemsScatterScene();
        break;
      case 2:
        g8DF7594->unk0 = 5;
        break;
      case 5:
        g8DF7594->unk1FE = 1;
        break;
      default:
        g8DF7594->unk0 = 0;
        break;
    }
    if (g8DF7594->unk1FE == 1)
      break;
    g8DF7594->unk1FC++;
    WaitForVBlank();
  }
}

void RunPegasusBeforeCreditsCutscene (void) {
  PlayMusic(SOUND_NONE);
  InitCommonIntroCutsceneGraphics();
  g8DF7594->unk0 = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (g8DF7594->unk0) {
      case 0:
        g8DF7594->unk0 = 1;
        break;
      case 1:
        ProcessPegasusBeforeCreditsScene();
        break;
      case 2:
        g8DF7594->unk0 = 5;
        break;
      case 5:
        g8DF7594->unk1FE = 1;
        break;
      default:
        g8DF7594->unk0 = 0;
        break;
    }
    if (g8DF7594->unk1FE == 1)
      break;
    g8DF7594->unk1FC++;
    WaitForVBlank();
  }
}

void RunIntroSegmentsThreeFourFiveCutscene (void) {
  InitCommonIntroCutsceneGraphics();
  g8DF7594->unk0 = 0;
  while (1) {
    UpdateIntroCutsceneAffineMatrices();
    switch (g8DF7594->unk0) {
      case 0:
        g8DF7594->unk0 = 1;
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
        g8DF7594->unk0 = 5;
        break;
      case 5:
        g8DF7594->unk1FE = 1;
        break;
      default:
        g8DF7594->unk0 = 0;
        break;
    }
    if (g8DF7594->unk1FE == 1)
      break;
    g8DF7594->unk1FC++;
    WaitForVBlank();
  }
}

static void ProcessBurningReshef1Scene (void) {
  int r7 = 2;
  int r6 = 1;
  int r8 = 1;

  switch (g8DF7594->unk8) {
    case 0:
      PlayMusic(SFX_NEW_GAME_INTRO_CUTSCENE_1);
      InitCommonIntroCutsceneGraphics();
      g8DF7594->unk156 = 128;
      g8DF7594->unk158 = 0;
      LoadBurningReshef1SpriteGraphics();
      CopyCutsceneOamEntries15();
      ApplyStoredIntroSpritePaletteFade();
      LoadOam();
      LoadPalettes();
      LoadVRAM();
      g8DF7594->unkA = 0;
      g8DF7594->unk8++;
      break;
    case 1:
      g8DF7594->unkA++;
      gBLDALPHA = g8DF7594->unkA / r7;
      LoadBlendingRegs();
      if (g8DF7594->unkA / r7 >= 16) {
        g8DF7594->unk8++;
        gBLDCNT = 0x3F54;
        gBLDALPHA = 0x1000;
        LoadBlendingRegs();
        REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_WIN0_ON;
      }
      break;
    case 2:
      if (++g8DF7594->unkA >= 60) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 3:
      g8DF7594->unkA++;
      gBLDALPHA = g8DF7594->unkA / r6 | 0x1000;
      LoadBlendingRegs();
      if (g8DF7594->unkA / r6 >= 16)
        g8DF7594->unk8++;
      break;
    case 4:
      if (++g8DF7594->unkA >= 30) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 5:
      g8DF7594->unkA++;
      gBLDALPHA = (16 - g8DF7594->unkA / r8) << 8 | 0x10;
      LoadBlendingRegs();
      if (g8DF7594->unkA / r8 >= 16) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
        REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
        gBLDALPHA = 0x1010;
        LoadBlendingRegs();
      }
      break;
    case 6:
      g8DF7594->unk156 -= 4;
      ApplyStoredIntroSpritePaletteFade();
      LoadPalettes();
      if (!g8DF7594->unk156) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 7:
      if (g8DF7594->unkA > 10) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      g8DF7594->unkA++;
      break;
    case 8:
      g8DF7594->unk158 += 2;
      ApplyIntroCutsceneFinalPaletteFade();
      LoadPalettes();
      if (g8DF7594->unk158 >= 128) {
        g8DF7594->unk0++;
        g8DF7594->unk8 = 0;
        g8DF7594->unkA = 0;
      }
      break;
  }
  UpdateBurningReshef1BackgroundAnimation();
}

static void ProcessGodCardsTurnToStoneScene (void) {
  u8 i;
  u16 temp;
  switch (g8DF7594->unk8) {
    case 0:
      PlayMusic(MUSIC_355);
      InitGodCardsTurnToStoneGraphics();
      g8DF7594->unkA = 0;
      g8DF7594->unk8++;
      break;
    case 1:
      g8DF7594->unkA++;
      gBLDY = 16 - g8DF7594->unkA / 2;
      LoadBlendingRegs();
      gBG3VOFS -= 20;
      LoadBgOffsets();
      UpdateGodCardsTurnToStoneOam();
      LoadOam();
      if (g8DF7594->unkA / 2 >= 16) {
        REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
        gBLDCNT = 0x3F40;
        gBLDALPHA = 0x808;
        LoadBlendingRegs();
        for (i = 0; i < 3; i++)
          g8DF7594->unkC[i] = 1;
        g8DF7594->unkA = 0;
        g8DF7594->unk8++;
      }
      break;
    case 2:
      if (g8DF7594->unk18A[0] > 48) {
        gBG1VOFS += 4;
        g8DF7594->unk18A[0] -= 4;
        g8DF7594->unk18A[1] -= 4;
      }
      else if (g8DF7594->unk18A[0] > 24) {
        gBG1VOFS += 2;
        g8DF7594->unk18A[0] -= 2;
        g8DF7594->unk18A[1] -= 2;
        gBG2VOFS += 4;
        g8DF7594->unk18A[2] -= 4;
      }
      else if (g8DF7594->unk18A[0] > 12) {
        gBG1VOFS++;
        g8DF7594->unk18A[0]--;
        g8DF7594->unk18A[1]--;
        gBG2VOFS += 2;
        g8DF7594->unk18A[2] -= 2;
      }
      else if (g8DF7594->unk18A[0] > 6) {
        if (g8DF7594->unkA % 2 == 0) {
          gBG1VOFS++;
          g8DF7594->unk18A[0]--;
          g8DF7594->unk18A[1]--;
        }
        gBG2VOFS++;
        g8DF7594->unk18A[2]--;
      }
      else if (g8DF7594->unk18A[0]) {
        if (g8DF7594->unkA % 4 == 0) {
          gBG1VOFS++;
          g8DF7594->unk18A[0]--;
          g8DF7594->unk18A[1]--;
        }
        if (g8DF7594->unkA % 2 == 0) {
          gBG2VOFS++;
          g8DF7594->unk18A[2]--;
        }
      }
      else if (g8DF7594->unkA % 4 == 0) {
        gBG2VOFS++;
        g8DF7594->unk18A[2]--;
      }
      //_0800232E

      gBG3VOFS += g8DF7594->unkA / 30 - 20;
      LoadBgOffsets();
      UpdateGodCardsTurnToStoneOam();
      LoadOam();
      g8DF7594->unkA++;
      if (!g8DF7594->unk18A[2]) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 3:
      if (++g8DF7594->unkA <= 16) {
        gBLDCNT = 0x3FC8;
        gBLDY = g8DF7594->unkA;
        LoadBlendingRegs();
      }
      else {
        REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
        gBLDCNT = 0x3FBF;
        gBLDY = 0;
        LoadBlendingRegs();
        g8DF7594->unkA = 0;
        g8DF7594->unk8++;
      }
      UpdateGodCardsTurnToStoneOam();
      LoadOam();
      break;
    case 4:
      if (g8DF7594->unkA <= 16) {
        gBLDCNT = 0x3FBF;
        gBLDY = g8DF7594->unkA;
        LoadBlendingRegs();
        g8DF7594->unkA++;
      }
      else if (g8DF7594->unkA == 17) {
        for (i = 0; i < 96; i++) {
          //rgb macro?
          gPaletteBuffer[48 + i] = ((g8DF7594->unk36[i] * 77 +
                                g8DF7594->unk96[i] * 151 +
                                g8DF7594->unkF6[i] * 28) / 256) |
                              ((g8DF7594->unk36[i] * 77 +
                                g8DF7594->unk96[i] * 151 +
                                g8DF7594->unkF6[i] * 28) / 256) << 5 |
                              ((g8DF7594->unk36[i] * 77 +
                                g8DF7594->unk96[i] * 151 +
                                g8DF7594->unkF6[i] * 28) / 256) << 10;

        }
        g8DF7594->unk1E6[0] = 1;
        g8DF7594->unk1E6[1] = 1;
        g8DF7594->unk1E6[2] = 1;
        LoadPalettes();
        g8DF7594->unkA++;
      }
      else if (g8DF7594->unkA <= 34) {
        gBLDCNT = 0x3FBF;
        gBLDY = 34 - g8DF7594->unkA;
        LoadBlendingRegs();
        g8DF7594->unkA++;
      }
      else {
        g8DF7594->unkA = 0;
        g8DF7594->unk8++;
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
      g8DF7594->unkA++;
      g8DF7594->unk1EA[0] += 4;
      g8DF7594->unk1F2[0] += 4;
      g8DF7594->unk1EA[1] += 4;
      g8DF7594->unk1F2[1] += 4;
      g8DF7594->unk1EA[2] += 4;
      g8DF7594->unk1F2[2] += 4;
      g8DF7594->unk15A[0]--;
      g8DF7594->unk15A[1]++;
      g8DF7594->unk18A[2]--;
      if (g8DF7594->unkA / 5 <= 16) {
        gBLDCNT = 0x3F50;
        gBLDALPHA = (16 - g8DF7594->unkA / 5) | (g8DF7594->unkA / 5 << 8);
        LoadBlendingRegs();
      }
      else {
        g8DF7594->unk1E6[0] = 3;
        g8DF7594->unk1E6[1] = 3;
        g8DF7594->unk1E6[2] = 3;
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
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
      if (g8DF7594->unkA <= 16) {
        gBLDCNT = 0x3FC8;
        gBLDY = 16 - g8DF7594->unkA;
        LoadBlendingRegs();
      }
      gBG3VOFS += g8DF7594->unkA / 10 + 1;
      temp = gBG1VOFS - 1;
      if (temp >= 250) {
        if (g8DF7594->unkA % 4 == 0)
          gBG1VOFS--;
      }
      else if (gBG1VOFS >= 245) {
        if (g8DF7594->unkA % 2 == 0)
          gBG1VOFS--;
        if (g8DF7594->unkA % 4 == 0)
          gBG2VOFS--;
      }
      else if (gBG1VOFS > 232) {
        gBG1VOFS--;
        if (g8DF7594->unkA % 2 == 0)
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
      g8DF7594->unkA++;
      if (gBG2VOFS <= 160) {
        g8DF7594->unk1AA[0][0] = g8DF7594->unkA;
        g8DF7594->unkA = 0;
        g8DF7594->unk8++;
      }
      break;
    case 7:
      g8DF7594->unk1AA[0][0]++;
      gBG3VOFS += g8DF7594->unk1AA[0][0] / 10 + 1;
      LoadBgOffsets();
      if (g8DF7594->unkA <= 16) {
        gBLDCNT = 0x3FFF;
        gBLDY = g8DF7594->unkA;
        LoadBlendingRegs();
        g8DF7594->unkA++;
      }
      else {
        g8DF7594->unk0++;
        g8DF7594->unk8 = 0;
        g8DF7594->unkA = 0;
      }
      break;
  }
  g8DF7594->unk1A6 = 24;
  g8DF7594->unk1A8 += 10;
}

static void ProcessBurningReshef2AndSolChevalskyScene (void) {
  int r6 = 1;
  switch (g8DF7594->unk8) {
    case 0:
      PlayMusic(MUSIC_357);
      InitBurningReshef2AndSolChevalskyGraphics();
      g8DF7594->unk156 = 128;
      g8DF7594->unk157 = 128;
      g8DF7594->unk158 = 0;
      LoadBurningReshef2SpriteGraphics();
      CopyCutsceneOamEntries39();
      ApplyStoredIntroSpritePaletteFade();
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadOam();
      LoadPalettes();
      LoadVRAM();
      g8DF7594->unk8++;
      g8DF7594->unkA = 0;
      break;
    case 1:
      g8DF7594->unkA++;
      gBLDALPHA = g8DF7594->unkA / r6 | 0x1000;
      LoadBlendingRegs();
      if (g8DF7594->unkA / r6 >= 16) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 2:
      if (++g8DF7594->unkA >= 30) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
        REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
      }
      break;
    case 3:
      g8DF7594->unk156 -= 4;
      ApplyStoredIntroSpritePaletteFade();
      LoadPalettes();
      if (!g8DF7594->unk156) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 4:
      g8DF7594->unk156 += 4;
      ApplyStoredIntroSpritePaletteFade();
      LoadPalettes();
      if (g8DF7594->unk156 >= 128) {
        REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_WIN0_ON;
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 5:
      g8DF7594->unk157--;
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadPalettes();
      if (!g8DF7594->unk157) {
        FadeOutAllMusic(8);
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 6:
      g8DF7594->unk158 += 2;
      ApplyIntroCutsceneFinalPaletteFade();
      LoadPalettes();
      if (g8DF7594->unk158 >= 128) {
        g8DF7594->unk0++;
        g8DF7594->unk8 = 0;
        g8DF7594->unkA = 0;
      }
      break;
  }
  UpdateBurningReshef2BackgroundAnimation();
}

static void ProcessMillenniumItemsScatterScene (void) {
  switch (g8DF7594->unk8) {
    case 0:
      PlayMusic(SFX_NEW_GAME_INTRO_CUTSCENE_2);
      InitMillenniumItemsScatterGraphics();
      g8DF7594->unk8++;
      g8DF7594->unkA = 0;
      break;
    case 1:
      g8DF7594->unkA++;
      gBLDCNT = 0x3FD8;
      gBLDY = 16 - g8DF7594->unkA;
      LoadBlendingRegs();
      if (g8DF7594->unk18A[0] > 48) {
        g8DF7594->unk18A[0] -= 3;
        gBG3VOFS += 3;
      }
      else if (g8DF7594->unk18A[0] > 24) {
        g8DF7594->unk18A[0] -= 2;
        gBG3VOFS += 2;
      }
      else if (g8DF7594->unk18A[0] > 12) {
        g8DF7594->unk18A[0]--;
        gBG3VOFS++;
      }
      else if (g8DF7594->unk18A[0] > 6) {
        if (g8DF7594->unkA % 2 == 0) {
          g8DF7594->unk18A[0]--;
          gBG3VOFS++;
        }
      }
      else if (g8DF7594->unk18A[0] > 3) {
        if (g8DF7594->unkA % 4 == 0) {
          g8DF7594->unk18A[0]--;
          gBG3VOFS++;
        }
      }
      else if (g8DF7594->unkA % 8 == 0) {
        g8DF7594->unk18A[0]--;
        gBG3VOFS++;
      }
      RefreshMillenniumItemsScatterOam();
      LoadOam();
      LoadBgOffsets();
      if (g8DF7594->unkA == 16) {
        g8DF7594->unk8++;
        gBLDCNT = 0x3F50;
        gBLDALPHA = 0x1010;
        LoadBlendingRegs();
      }
      break;
    case 2:
      g8DF7594->unkA++;
      if (g8DF7594->unk18A[0] > 48) {
        g8DF7594->unk18A[0] -= 3;
        gBG3VOFS += 3;
      }
      else if (g8DF7594->unk18A[0] > 24) {
        g8DF7594->unk18A[0] -= 2;
        gBG3VOFS += 2;
      }
      else if (g8DF7594->unk18A[0] > 12) {
        g8DF7594->unk18A[0]--;
        gBG3VOFS++;
      }
      else if (g8DF7594->unk18A[0] > 6) {
        if (g8DF7594->unkA % 2 == 0) {
          g8DF7594->unk18A[0]--;
          gBG3VOFS++;
        }
      }
      else if (g8DF7594->unk18A[0] > 3) {
        if (g8DF7594->unkA % 4 == 0) {
          g8DF7594->unk18A[0]--;
          gBG3VOFS++;
        }
      }
      else if (g8DF7594->unkA % 8 == 0) {
        g8DF7594->unk18A[0]--;
        gBG3VOFS++;
      }
      RefreshMillenniumItemsScatterOam();
      LoadOam();
      LoadBgOffsets();
      if (!g8DF7594->unk18A[0]) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
        gBLDCNT = 0x3FBF;
        gBLDY = 16;
        LoadBlendingRegs();
      }
      break;
    case 3:
      g8DF7594->unkA++;
      UpdateMillenniumItemsScatterBackgroundAnimation();
      gBLDCNT = 0x3FBF;
      gBLDY = 16 - g8DF7594->unkA * 2;
      LoadBlendingRegs();
      if (g8DF7594->unkA >= 8) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
        WriteMillenniumItemsScatterOamAffineErase();
        LoadOam();
      }
      break;
    case 4:
      g8DF7594->unkA++;
      UpdateMillenniumItemsScatterBackgroundAnimation();
      ShiftMillenniumItemsScatterPalette();
      LoadPalettes();
      if (g8DF7594->unkA >= 10) {
        g8DF7594->unk8++;
        WriteMillenniumItemsScatterOamAffineErase();
        LoadOam();
      }
      break;
    case 5:
      g8DF7594->unkA++;
      ShiftMillenniumItemsScatterPalette();
      LoadPalettes();
      if (g8DF7594->unkA >= 32) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
        gBLDCNT = 0x3FFF;
        gBLDY = 0;
        LoadBlendingRegs();
        WriteMillenniumItemsScatterOamAffineDouble();
        LoadOam();
      }
      break;
    case 6:
      if (g8DF7594->unkA >= 30) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      g8DF7594->unkA++;
      break;
    case 7:
      g8DF7594->unkA++;
      gBLDCNT = 0x3FFF;
      gBLDY = g8DF7594->unkA / 4;
      LoadBlendingRegs();
      if (g8DF7594->unkA >= 64) {
        g8DF7594->unk0++;
        g8DF7594->unk8 = 0;
        g8DF7594->unkA = 0;
      }
      break;
  }
}

static void ProcessPegasusBeforeCreditsScene (void) {
  int r6 = 1;
  switch (g8DF7594->unk8) {
    case 0:
      InitPegasusBeforeCreditsGraphics();
      g8DF7594->unk156 = 128;
      g8DF7594->unk157 = 128;
      g8DF7594->unk158 = 0;
      LoadBurningReshef2SpriteGraphics();
      CopyCutsceneOamEntries39();
      ApplyStoredIntroSpritePaletteFade();
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadOam();
      LoadPalettes();
      LoadVRAM();
      g8DF7594->unk8++;
      g8DF7594->unkA = 0;
      break;
    case 1:
      g8DF7594->unkA++;
      gBLDALPHA = g8DF7594->unkA / r6 | 0x1000;
      LoadBlendingRegs();
      if (g8DF7594->unkA / r6 >= 16) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 2:
      if (++g8DF7594->unkA >= 30) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
        REG_DISPCNT = DISPCNT_BG3_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
      }
      break;
    case 3:
      g8DF7594->unk157--;
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadPalettes();
      if (!g8DF7594->unk157) {
        FadeOutAllMusic(8);
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 4:
      if (++g8DF7594->unkA >= 120) {
        g8DF7594->unk8++;
        g8DF7594->unkA = 0;
      }
      break;
    case 5:
      g8DF7594->unk157++;
      ApplyIntroCutsceneSecondaryPaletteFade();
      LoadPalettes();
      if (g8DF7594->unk157 >= 128) {
        g8DF7594->unk0++;
        g8DF7594->unk8 = 0;
        g8DF7594->unkA = 0;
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

  temp = g8DF7594->unk0;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  g8DF7594->unk0 = temp;

  LZ77UnCompWram(gUnk_8A52618, gBgVram.cbb0);
  LZ77UnCompWram(gUnk_8A536F4, gBgVram.cbb0 + 0x4000);
  LZ77UnCompWram(gUnk_8A5E54C, gBgVram.cbb0 + 0x8000);
  LZ77UnCompWram(gUnk_8A5F8E8, gBgVram.cbb0 + 0xC000);

  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gUnk_8AA6958[ii], &gBgVram.cbb0[0x3800 + (ii + 2) * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gUnk_8AA6C64[ii], &gBgVram.cbb0[0x7800 + (ii + 2) * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gUnk_8AA8DE8[ii], &gBgVram.cbb0[0xB800 + (ii + 2) * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gUnk_8AA90F4[ii], &gBgVram.cbb0[0xF800 + (ii + 2) * 64], 60);

  SetVBlankCallback(SetupCommonIntroDisplayOnVBlank);
  LoadVRAM();
  CpuCopy16(gUnk_8AA6358, gPaletteBuffer, 512);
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

  temp = g8DF7594->unk0;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  g8DF7594->unk0 = temp;

  g8DF7594->unk15A[0] = 0;
  g8DF7594->unk15A[1] = 0;
  g8DF7594->unk15A[2] = 0;
  g8DF7594->unk18A[0] = 96;
  g8DF7594->unk18A[1] = 96;
  g8DF7594->unk18A[2] = 96;
  g8DF7594->unk1A2 = 0;
  g8DF7594->unk1A3 = 0;
  g8DF7594->unk1A4 = 0;
  g8DF7594->unk156 = 128;
  for (ii = 0; ii < 3; ii++) {
    g8DF7594->unk1EA[ii] = 256;
    g8DF7594->unk1F2[ii] = 256;
  }
  g8DF7594->unk1F0 = 256;
  g8DF7594->unk1F8 = 256;
  LZ77UnCompWram(gUnk_8A6F6F4, gBgVram.cbb0);
  LZ77UnCompWram(gUnk_8A71A60, gBgVram.cbb0 + 0x8000);

  for (ii = 0; ii < 32; ii++)
    DmaCopy16(3, gUnk_8AAB278[ii], &gBgVram.cbb0[0x6000 + ii * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gUnk_8AAB9F8[ii], &gBgVram.cbb0[0xA000 + (ii + 2) * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gUnk_8AABD04[ii], &gBgVram.cbb0[0xA800 + (ii + 2) * 64], 60);
  SetVBlankCallback(SetupGodCardsTurnToStoneDisplayOnVBlank);
  UpdateGodCardsTurnToStoneOam();
  LoadGodCardsTurnToStoneSpriteGraphics();
  UpdateIntroCutsceneAffineMatrices();
  LoadOam();
  LoadVRAM();
  CpuCopy16(gUnk_8AA6358, gPaletteBuffer, 512);
  LoadPalettes();

  for (ii = 0; ii < 96; ii++) {
    g8DF7594->unk36[ii] = gPaletteBuffer[0x30 + ii] & 0x1F;
    g8DF7594->unk96[ii] = (gPaletteBuffer[0x30 + ii] & (0x1F << 5)) >> 5;
    g8DF7594->unkF6[ii] = (gPaletteBuffer[0x30 + ii] & (0x1F << 10)) >> 10;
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

  temp = g8DF7594->unk0;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  g8DF7594->unk0 = temp;

  g8DF7594->unk15A[0] = 32;
  g8DF7594->unk15A[1] = 160;
  g8DF7594->unk15A[2] = 96;
  g8DF7594->unk18A[0] = 144;
  g8DF7594->unk18A[1] = 144;
  g8DF7594->unk18A[2] = 144;
  g8DF7594->unk1A2 = 48;
  g8DF7594->unk1A3 = 96;
  g8DF7594->unk1A4 = 144;
  g8DF7594->unk156 = 128;

  for (ii = 0; ii < 3; ii++) {
    g8DF7594->unk1EA[ii] = 512;
    g8DF7594->unk1F2[ii] = 256;
  }
  g8DF7594->unk1F0 = 256;
  g8DF7594->unk1F8 = 256;
  LZ77UnCompWram(gUnk_8A950D4, gBgVram.cbb0 + 0x8000);
  for (ii = 0; ii < 20; ii++)
    DmaCopy16(3, gUnk_8AADBF4[ii], &gBgVram.cbb0[0xF800 + ii * 64], 60);

  SetVBlankCallback(SetupBurningReshef2AndPegasusDisplayOnVBlank);
  LoadVRAM();
  CpuCopy16(gUnk_8AA6358, gPaletteBuffer, 512);

  for (ii = 0; ii < 16; ii++) {
    g8DF7594->unk36[ii + 0x20] = gPaletteBuffer[0x90 + ii] & 0x1F;
    g8DF7594->unk96[ii + 0x20] = (gPaletteBuffer[0x90 + ii] & (0x1F << 5)) >> 5;
    g8DF7594->unkF6[ii + 0x20] = (gPaletteBuffer[0x90 + ii] & (0x1F << 10)) >> 10;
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

  temp = g8DF7594->unk0;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  g8DF7594->unk0 = temp;

  LZ77UnCompWram(gUnk_8A72DFC, gBgVram.cbb0);
  LZ77UnCompWram(gUnk_8A75548, gBgVram.cbb0 + 0x8000);

  for (ii = 0; ii < 15; ii++)
    DmaCopy16(3, gUnk_8AAC010[ii], &gBgVram.cbb0[0x7800 + ii * 64], 60);
  for (ii = 0; ii < 13; ii++)
    DmaCopy16(3, gUnk_8AAC394[ii], &gBgVram.cbb0[0xF800 + (ii + 2) * 64], 60);

  SetVBlankCallback(SetupMillenniumItemsScatterDisplayOnVBlank);
  g8DF7594->unk18A[0] = 96;
  LoadMillenniumItemsScatterSpriteGraphics();
  RefreshMillenniumItemsScatterOam();
  LoadOam();
  LoadVRAM();
  CpuCopy16(gUnk_8AA6558, gPaletteBuffer, 512);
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

  temp = g8DF7594->unk0;
  // macro for clearing gSharedMem?
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  g8DF7594->unk0 = temp;

  g8DF7594->unk15A[0] = 32;
  g8DF7594->unk15A[1] = 160;
  g8DF7594->unk15A[2] = 96;
  g8DF7594->unk18A[0] = 144;
  g8DF7594->unk18A[1] = 144;
  g8DF7594->unk18A[2] = 144;
  g8DF7594->unk1A2 = 48;
  g8DF7594->unk1A3 = 96;
  g8DF7594->unk1A4 = 144;
  g8DF7594->unk156 = 128;

  for (ii = 0; ii < 3; ii++) {
    g8DF7594->unk1EA[ii] = 512;
    g8DF7594->unk1F2[ii] = 256;
  }
  g8DF7594->unk1F0 = 256;
  g8DF7594->unk1F8 = 256;
  LZ77UnCompWram(gUnk_8A950D4, gBgVram.cbb0 + 0x8000);
  for (ii = 0; ii < 20; ii++)
    DmaCopy16(3, gUnk_8AADBF4[ii], &gBgVram.cbb0[0xF800 + ii * 64], 60);

  SetVBlankCallback(SetupBurningReshef2AndPegasusDisplayOnVBlank);
  LoadVRAM();
  CpuCopy16(gUnk_8AA6358, gPaletteBuffer, 512);

  for (ii = 0; ii < 16; ii++) {
    g8DF7594->unk36[ii + 0x20] = gPaletteBuffer[0xA0 + ii] & 0x1F;
    g8DF7594->unk96[ii + 0x20] = (gPaletteBuffer[0xA0 + ii] & (0x1F << 5)) >> 5;
    g8DF7594->unkF6[ii + 0x20] = (gPaletteBuffer[0xA0 + ii] & (0x1F << 10)) >> 10;
  }
  LoadPalettes();
  WaitForVBlank();
}

static void UpdateBurningReshef1BackgroundAnimation (void) {
  switch (g8DF7594->unk4) {
    case 0:
      g8DF7594->unk14 = 0;
      LoadBurningReshefBackground2Frame(g8DF7594->unk14);
      LoadBurningReshefBackground3Frame(g8DF7594->unk14);
      g8DF7594->unk12 = 0;
      g8DF7594->unk4++;
      break;
    case 1:
      g8DF7594->unk12++;
      g8DF7594->unk4++;
      break;
    case 2:
      if (g8DF7594->unk14 <= 10)
        g8DF7594->unk14++;
      else
        g8DF7594->unk14 = 0;
      LoadBurningReshefBackground2Frame(g8DF7594->unk14);
      LoadBurningReshefBackground3Frame(g8DF7594->unk14);
      g8DF7594->unk12 = 0;
      g8DF7594->unk4--;
      break;
  }
}

static void UpdateBurningReshef2BackgroundAnimation (void) {
  switch (g8DF7594->unk4) {
    case 0:
      g8DF7594->unk14 = 0;
      LoadBurningReshefBackground2Frame(g8DF7594->unk14);
      g8DF7594->unk12 = 0;
      g8DF7594->unk4++;
      break;
    case 1:
      g8DF7594->unk12++;
      g8DF7594->unk4++;
      break;
    case 2:
      if (g8DF7594->unk14 <= 10)
        g8DF7594->unk14++;
      else
        g8DF7594->unk14 = 0;
      LoadBurningReshefBackground2Frame(g8DF7594->unk14);
      g8DF7594->unk12 = 0;
      g8DF7594->unk4--;
      break;
  }
  WaitForVBlank();
}

static void UpdateMillenniumItemsScatterBackgroundAnimation (void) {
  switch (g8DF7594->unk4) {
    case 0:
      g8DF7594->unk14 = 0;
      LoadMillenniumItemsScatterBackgroundFrame(g8DF7594->unk14);
      g8DF7594->unk12 = 0;
      g8DF7594->unk4++;
      break;
    case 1:
      g8DF7594->unk12++;
      g8DF7594->unk4++;
      break;
    case 2:
      if (g8DF7594->unk14 <= 7)
        g8DF7594->unk14++;
      else
        g8DF7594->unk14 = 0;
      LoadMillenniumItemsScatterBackgroundFrame(g8DF7594->unk14);
      g8DF7594->unk12 = 0;
      g8DF7594->unk4--;
      break;
  }
}

static void LoadBurningReshefBackground2Frame (unsigned char arg0) {
  u8 i;
  switch (arg0 % 2) {
    case 0:
      REG_BG2CNT = 0x702;
      LZ77UnCompWram(gUnk_8FA3A4C[arg0 + 1], gBgVram.cbb0 + 0x4000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gUnk_8FA3ADC[arg0 + 1][i], &gBgVram.cbb0[0x7800 + (i + 2) * 64], 60);
      LoadCharblock1();
      break;
    case 1:
      REG_BG2CNT = 0xF06;
      LZ77UnCompWram(gUnk_8FA3A4C[arg0 + 1], gBgVram.cbb0);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gUnk_8FA3ADC[arg0 + 1][i], &gBgVram.cbb0[0x3800 + (i + 2) * 64], 60);
      LoadCharblock0();
      break;
  }
}

static void LoadBurningReshefBackground3Frame (unsigned char arg0) {
  u8 i;
  switch (arg0 % 2) {
    case 0:
      REG_BG3CNT = 0x170B;
      LZ77UnCompWram(gUnk_8FA3A80[arg0 + 1], gBgVram.cbb0 + 0xC000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gUnk_8FA3B10[arg0 + 1][i], &gBgVram.cbb0[0xF800 + (i + 2) * 64], 60);
      LoadCharblock3();
      break;
    case 1:
      REG_BG3CNT = 0x1F0F;
      LZ77UnCompWram(gUnk_8FA3A80[arg0 + 1], gBgVram.cbb0 + 0x8000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gUnk_8FA3B10[arg0 + 1][i], &gBgVram.cbb0[0xB800 + (i + 2) * 64], 60);
      LoadCharblock2();
      break;
  }
}

static void LoadMillenniumItemsScatterBackgroundFrame (unsigned char arg0) {
  u8 i;
  switch (arg0 % 2) {
    case 0:
      REG_BG3CNT = 0xF83;
      LZ77UnCompWram(gUnk_8FA3AB4[arg0 + 1], gBgVram.cbb0 + 0x8000);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gUnk_8FA3B44[arg0 + 1][i], &gBgVram.cbb0[0xF800 + (i + 2) * 64], 60);
      LoadCharblock2();
      LoadCharblock3();
      break;
    case 1:
      REG_BG3CNT = 0x1F8B;
      LZ77UnCompWram(gUnk_8FA3AB4[arg0 + 1], gBgVram.cbb0);
      for (i = 0; i < 13; i++)
        DmaCopy16(3, gUnk_8FA3B44[arg0 + 1][i], &gBgVram.cbb0[0x7800 + (i + 2) * 64], 60);
      LoadCharblock0();
      LoadCharblock1();
      break;
  }
}

static void LoadBurningReshef1SpriteGraphics (void) {
  u8 i;
  CopySpriteTilesToObjCharBuffer(0, gUnk_8A96358, 0x100);
  CopySpriteTilesToObjCharBuffer(1, gUnk_8A98358, 0x100);
  // UB/Bug: copying past palette buffer
  // happens to land 256 bytes into VRAM buffer
  // probably can't exploit
  CpuCopy16(gUnk_8AA6758, gPaletteBuffer + 256, 512);
  for (i = 0; i < 32; i++) {
    g8DF7594->unk36[i] = gPaletteBuffer[256 + i] & 0x1F;
    g8DF7594->unk96[i] = (gPaletteBuffer[256 + i] & (0x1F << 5)) >> 5;
    g8DF7594->unkF6[i] = (gPaletteBuffer[256 + i] & (0x1F << 10)) >> 10;
  }
}

static void LoadBurningReshef2SpriteGraphics (void) {
  u8 i;
  CopySpriteTilesToObjCharBuffer(0, gUnk_8A4E490, 0x100);
  CopySpriteTilesToObjCharBuffer(1, gUnk_8A50490, 0x100);
  // UB/Bug: copying past palette buffer
  // happens to land 256 bytes into VRAM buffer
  // probably can't exploit
  // (maybe not UB, since CpuCopy16 is a builtin gba function)
  CpuCopy16(gUnk_8AA6758, gPaletteBuffer + 256, 512);
  for (i = 0; i < 32; i++) {
    g8DF7594->unk36[i] = gPaletteBuffer[256 + i] & 0x1F;
    g8DF7594->unk96[i] = (gPaletteBuffer[256 + i] & (0x1F << 5)) >> 5;
    g8DF7594->unkF6[i] = (gPaletteBuffer[256 + i] & (0x1F << 10)) >> 10;
  }
}

static void LoadMillenniumItemsScatterSpriteGraphics (void) {
  u8 i;
  CopySpriteTilesToObjCharBuffer(1, gUnk_8AA4358, 0x100);
  // UB/Bug: copying past palette buffer
  // happens to land 256 bytes into VRAM buffer
  // probably can't exploit
  CpuCopy16(gUnk_8AA6758, gPaletteBuffer + 256, 512);
  for (i = 0; i < 16; i++) {
    g8DF7594->unk16[i] = gPaletteBuffer[0x160 + i];
    gPaletteBuffer[0x160 + i] = gPaletteBuffer[0x160];
  }
}

extern struct UnkFA3630 *gUnk_8FA38AC[], *gUnk_8FA38BC[], *gUnk_8FA38CC[];
extern struct UnkFA3630 *gUnk_8FA3904[], *gUnk_8FA3950[];

// rng.c returns int; this function was built against a u8-returning prototype
#define RandU8 ((u8 (*)(u8, u8))RandRangeU8)

static void UpdateGodCardsTurnToStoneOam (void) {
  u8 i, j;
  int frame = (u16)(g8DF7594->unk1FC % 48) / 8;

  g8DF7594->unk1AA[0][0] = gUnk_8FA38AC[0]->unk4->unk0 & 0xFF00 |
                     (gUnk_8FA38AC[0]->unk4->unk0 + g8DF7594->unk18A[0] - 16) & 0xFF |
                     0x300;
  g8DF7594->unk1AA[0][1] = gUnk_8FA38AC[0]->unk4->unk2 & 0xFE00 |
                     (gUnk_8FA38AC[0]->unk4->unk2 + g8DF7594->unk15A[0] - 32) & 0x1FF;
  g8DF7594->unk1AA[0][2] = gUnk_8FA38AC[0]->unk4->unk4;

  g8DF7594->unk1AA[3][0] = gUnk_8FA38BC[0]->unk4->unk0 & 0xFF00 |
                     (gUnk_8FA38BC[0]->unk4->unk0 + g8DF7594->unk18A[1] - 16) & 0xFF |
                     0x300;
  g8DF7594->unk1AA[3][1] = gUnk_8FA38BC[0]->unk4->unk2 & 0xFE00 |
                     (gUnk_8FA38BC[0]->unk4->unk2 + g8DF7594->unk15A[1] - 32) & 0x1FF |
                     0x600;
  g8DF7594->unk1AA[3][2] = gUnk_8FA38BC[0]->unk4->unk4;

  g8DF7594->unk1AA[6][0] = gUnk_8FA38CC[0]->unk4->unk0 & 0xFF00 |
                     (gUnk_8FA38CC[0]->unk4->unk0 + g8DF7594->unk18A[2] - 16) & 0xFF |
                     0x300;
  g8DF7594->unk1AA[6][1] = gUnk_8FA38CC[0]->unk4->unk2 & 0xFE00 |
                     (gUnk_8FA38CC[0]->unk4->unk2 + g8DF7594->unk15A[2] - 32) & 0x1FF |
                     0xC00;
  g8DF7594->unk1AA[6][2] = gUnk_8FA38CC[0]->unk4->unk4;

  if (g8DF7594->unk1FC % 4 == 0) {
    g8DF7594->unk18A[6 + (u16)(g8DF7594->unk1FC % 24) / 4] = g8DF7594->unk1AA[0][0] + RandU8(64, 80);
    g8DF7594->unk15A[6 + (u16)(g8DF7594->unk1FC % 24) / 4] = (g8DF7594->unk1AA[0][1] & 0x1FF) + RandU8(40, 80);
    g8DF7594->unk18A[12 + (u16)(g8DF7594->unk1FC % 24) / 4] = g8DF7594->unk1AA[3][0] + RandU8(64, 80);
    g8DF7594->unk15A[12 + (u16)(g8DF7594->unk1FC % 24) / 4] = (g8DF7594->unk1AA[3][1] & 0x1FF) + RandU8(40, 80);
    g8DF7594->unk18A[18 + (u16)(g8DF7594->unk1FC % 24) / 4] = g8DF7594->unk1AA[6][0] + RandU8(64, 80);
    g8DF7594->unk15A[18 + (u16)(g8DF7594->unk1FC % 24) / 4] = (g8DF7594->unk1AA[6][1] & 0x1FF) + RandU8(40, 80);
  }

  for (i = 0; i < 3; i++) {
    if (!g8DF7594->unk1E6[i]) {
      for (j = 0; j < 6; j += 2) {
        int n = i * 6 + j;
        (gOamBuffer + 8)[n * 4] = gUnk_8FA3904[0][(frame + n) % 6].unk4->unk0 | g8DF7594->unk18A[n + 6]++;
        (gOamBuffer + 8)[n * 4 + 1] = gUnk_8FA3904[0][(frame + n) % 6].unk4->unk2 | g8DF7594->unk15A[n + 6] & 0x1FF;
        (gOamBuffer + 8)[n * 4 + 2] = gUnk_8FA3904[0][(frame + n) % 6].unk4->unk4 & 0xFC00 |
                                 (gUnk_8FA3904[0][(frame + n) % 6].unk4->unk4 + 0x10) & 0x3FF;
      }
      for (j = 1; j < 6; j += 2) {
        int n = i * 6 + j;
        (gOamBuffer + 8)[n * 4] = gUnk_8FA3950[0][(frame + n) % 6].unk4->unk0 | g8DF7594->unk18A[n + 6]++;
        (gOamBuffer + 8)[n * 4 + 1] = gUnk_8FA3950[0][(frame + n) % 6].unk4->unk2 | g8DF7594->unk15A[n + 6] & 0x1FF;
        (gOamBuffer + 8)[n * 4 + 2] = gUnk_8FA3950[0][(frame + n) % 6].unk4->unk4 & 0xFC00 |
                                 (gUnk_8FA3950[0][(frame + n) % 6].unk4->unk4 + 0x10) & 0x3FF;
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
    (gOamBuffer + 80)[j * 4] = g8DF7594->unk1AA[j][0];
    (gOamBuffer + 80)[j * 4 + 1] = g8DF7594->unk1AA[j][1];
    (gOamBuffer + 80)[j * 4 + 2] = g8DF7594->unk1AA[j][2];
    (gOamBuffer + 92)[j * 4] = g8DF7594->unk1AA[j + 3][0];
    (gOamBuffer + 92)[j * 4 + 1] = g8DF7594->unk1AA[j + 3][1];
    (gOamBuffer + 92)[j * 4 + 2] = g8DF7594->unk1AA[j + 3][2];
    (gOamBuffer + 104)[j * 4] = g8DF7594->unk1AA[j + 6][0];
    (gOamBuffer + 104)[j * 4 + 1] = g8DF7594->unk1AA[j + 6][1];
    (gOamBuffer + 104)[j * 4 + 2] = g8DF7594->unk1AA[j + 6][2];
  }
}

/*
extern struct {
  u8 filler0[4];
  u32 unk4;
}* gUnk_8FA3A44;

void WriteMillenniumItemsScatterOamAffineDouble (void) {
  u8 i;
  for (i = 0; i < 10; i++) {
    gUnk_8FA3A44->unk4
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

  temp = g8DF7594->unk0;
  for (i = 0; i < 0x4314; i++)
    gSharedMem[i] = 0;
  g8DF7594->unk0 = temp;
}

// Placed in its own section so it lands at 0x08004D34 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_8004D34")))
void LoadGodCardsTurnToStoneSpriteGraphics (void) {
  CopySpriteTilesToObjCharBuffer(0, gUnk_8A9A358, 0x100);
  CopySpriteTilesToObjCharBuffer(1, gUnk_8A9C358, 0x100);
  CopySpriteTilesToObjCharBuffer(2, gUnk_8A9E358, 0x100);
  CpuSet(gUnk_8AA6758, (void *)0x02000200, 0x100);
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
  a = g8DF7594->unkA;
  if ((a & 0x1F) <= 15)
    gPaletteBuffer[352] = g8DF7594->unk16[0xF & ~a];
  else
    gPaletteBuffer[352] = g8DF7594->unk16[0];
}

// Placed in its own section so it lands at 0x080045D4 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_80045D4")))
void ApplyStoredIntroSpritePaletteFade (void) {
  u8 i;
  if (g8DF7594->unk156 > 191)
    g8DF7594->unk156 = 0;
  else if (g8DF7594->unk156 > 128)
    g8DF7594->unk156 = 128;
  for (i = 0; i < 32; i++) {
    gPaletteBuffer[256 + i] =
      g8DF7594->unk36[i] - g8DF7594->unk36[i] * g8DF7594->unk156 / 128
    | g8DF7594->unk96[i] - g8DF7594->unk96[i] * g8DF7594->unk156 / 128 << 5
    | g8DF7594->unkF6[i] - g8DF7594->unkF6[i] * g8DF7594->unk156 / 128 << 10;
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
  struct Unk8DF7594 *p;
  i = 0;
  src = gUnk_8FA3A44->unk4;
  for (; i < 10; i++) {
    *(u16 *)((u8 *)gOamBuffer + i * 8) = src[i][0] & 0xFF00 | (src[i][0] + (p = g8DF7594)->unk18A[0]) & 0xFF | 0x400;
    *(u16 *)((u8 *)gOamBuffer + i * 8 + 2) = src[i][1] & 0xFF00 | (src[i][1] + p->unk15A[0]) & 0x1FF;
    *(u16 *)((u8 *)gOamBuffer + i * 8 + 4) = src[i][2] & 0xFC00 | (src[i][2] + 0x200) & 0x3FF;
  }
}

// Placed in its own section so it lands at 0x080043D0 between the
// still-asm helpers in asm/cutscenes.s (see ldscript.ld).
__attribute__((section(".text_80043D0")))
void UpdateIntroCutsceneAffineMatrices (void) {
  u16 *oam;
  u16 a = fix_mul(sin_cos_table[64], fix_inverse((s16)g8DF7594->unk1EA[0]));
  u16 b = fix_mul(sin_cos_table[0], fix_inverse((s16)g8DF7594->unk1EA[0]));
  u16 c = fix_mul(-sin_cos_table[0], fix_inverse((s16)g8DF7594->unk1F2[0]));
  u16 d = fix_mul(sin_cos_table[64], fix_inverse((s16)g8DF7594->unk1F2[0]));
  oam = (u16 *)((u8 *)gOamBuffer + 6);
  oam[0] = a;
  oam[4] = b;
  oam[8] = c;
  oam[12] = d;
  {
    u16 e = fix_mul(sin_cos_table[64], fix_inverse((s16)g8DF7594->unk1EA[1]));
    u16 f = fix_mul(sin_cos_table[0], fix_inverse((s16)g8DF7594->unk1EA[1]));
    u16 g = fix_mul(-sin_cos_table[0], fix_inverse((s16)g8DF7594->unk1F2[1]));
    u16 h = fix_mul(sin_cos_table[64], fix_inverse((s16)g8DF7594->unk1F2[1]));
    oam[48] = e;
    oam[52] = f;
    oam[56] = g;
    oam[60] = h;
  }
  {
    u16 i = fix_mul(sin_cos_table[64], fix_inverse((s16)g8DF7594->unk1EA[2]));
    u16 j = fix_mul(sin_cos_table[0], fix_inverse((s16)g8DF7594->unk1EA[2]));
    u16 k = fix_mul(-sin_cos_table[0], fix_inverse((s16)g8DF7594->unk1F2[2]));
    u16 l = fix_mul(sin_cos_table[64], fix_inverse((s16)g8DF7594->unk1F2[2]));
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
  if (g8DF7594->unk157 > 191)
    g8DF7594->unk157 = 0;
  else if (g8DF7594->unk157 > 128)
    g8DF7594->unk157 = 128;
  for (i = 0; i < 16; i++) {
    gPaletteBuffer[i + 0x90] =
      g8DF7594->unk36[i + 0x20] - g8DF7594->unk36[i + 0x20] * g8DF7594->unk157 / 128
    | g8DF7594->unk96[i + 0x20] - g8DF7594->unk96[i + 0x20] * g8DF7594->unk157 / 128 << 5
    | g8DF7594->unkF6[i + 0x20] - g8DF7594->unkF6[i + 0x20] * g8DF7594->unk157 / 128 << 10;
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
  if (g8DF7594->unk158 > 191)
    g8DF7594->unk158 = 0;
  else if (g8DF7594->unk158 > 128)
    g8DF7594->unk158 = 128;
  for (i = 0; i < 32; i++) {
    temp = gPaletteBuffer[i] & 0x1F;
    temp2 = (gPaletteBuffer[i] & (0x1F << 5)) >> 5;
    temp3 = (gPaletteBuffer[i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[i] =
      temp - temp * g8DF7594->unk158 / 128
    | (temp2 - temp2 * g8DF7594->unk158 / 128) << 5
    | (temp3 - temp3 * g8DF7594->unk158 / 128) << 10;
  }
  for (i = 0; i < 16; i++) {
    temp = gPaletteBuffer[0x90 + i] & 0x1F;
    temp2 = (gPaletteBuffer[0x90 + i] & (0x1F << 5)) >> 5;
    temp3 = (gPaletteBuffer[0x90 + i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[0x90 + i] =
      temp - temp * g8DF7594->unk158 / 128
    | (temp2 - temp2 * g8DF7594->unk158 / 128) << 5
    | (temp3 - temp3 * g8DF7594->unk158 / 128) << 10;
  }
  for (i = 0; i < 16; i++) {
    temp = gPaletteBuffer[256 + i] & 0x1F;
    temp2 = (gPaletteBuffer[256 + i] & (0x1F << 5)) >> 5;
    temp3 = (gPaletteBuffer[256 + i] & (0x1F << 10)) >> 10;
    gPaletteBuffer[256 + i] =
      temp - temp * g8DF7594->unk158 / 128
    | (temp2 - temp2 * g8DF7594->unk158 / 128) << 5
    | (temp3 - temp3 * g8DF7594->unk158 / 128) << 10;
  }
}

struct Oam123_8 {
  u16 unk0;
  u16 unk2;
  u16 unk4;
  u16 unk6;
};

__attribute__((section(".text_8004260")))
void WriteMillenniumItemsScatterOamAffineDouble (void) {
  u8 i;
  struct Oam123_8* src;
  i = 0;
  src = (struct Oam123_8*)gUnk_8FA3A44->unk4;
  for (; i < 10; i++) {
    gOamBuffer[i * 4] = src[i].unk0 & 0xFF00 | (src[i].unk0 + g8DF7594->unk18A[0]) & 0xFF | 0x600;
    *(u16*)((u8*)gOamBuffer + 2 + i * 8) = src[i].unk2 & 0xFF00 | (src[i].unk2 + g8DF7594->unk15A[0]) & 0x1FF;
    *(u16*)((u8*)gOamBuffer + 4 + i * 8) = src[i].unk4 & 0xFC00 | (src[i].unk4 + 0x200) & 0x3FF;
  }
}
