#include "global.h"

static struct {
  unsigned char showCard : 1;
  unsigned char b : 1;
  unsigned char destroyCard : 1;
  unsigned char showAttack : 1;
  unsigned char showDefense : 1;
  unsigned char showAttribute : 1;
  unsigned char showLifePoints : 1;
  unsigned char h : 1;
} sCardFlags[2]; //TODO: rename to something like sSideFlags?

static void ClearCardFlags (void);
static void InitCardFlags (void);
static void SetCardStats (unsigned char, unsigned char);
static void InitMonsterAttackDisplay (void);
static void VBlankCbDisableDisplay (void);
static void EnableMonsterAttackBackgroundsInVBlank (void);
static void PlayCardDestructionForSide (unsigned char);
static void DestroyOpponentCardWithFlames (void);
static void DestroyPlayerCardWithFlames (void);
static unsigned char IsDestructionExplosionActive (unsigned, unsigned);
static void SetFlameExplosionBlendAlpha (unsigned);
static void EnableObjectsForCardDestructionInVBlank (void);
static void LoadOamAndBlendingForOpponentDestruction (void);
static void LoadOamAndBlendingForPlayerDestruction (void);
static void DisableObjectsAfterCardDestruction (void);
static void LoadObjVRAMForCardDestruction (void);
static void LoadPalettesForOpponentDestructionFrame (void);
static void LoadPalettesForPlayerDestructionFrame (void);
static void PlayTargetedMonsterSlashOnSide (unsigned char);
static unsigned char IsTargetedSlashAnimationPlaying (void);
static void EmptyFunc_801C730 (void);
static void EnableObjectsForTargetedSlashInVBlank (void);
static void LoadOamAndBgOffsetsForTargetedSlash (void);
static void DisableObjectsAndResetBgOffsetsAfterTargetedSlash (void);
static void LoadObjVRAMForTargetedSlash (void);
static void PlayLifePointDropAnimationForSide (unsigned char);
static void WriteLifePointDigitsToOamForSide (unsigned char);
static void InitLifePointCounterForSide (unsigned char);
static void DecreaseDisplayedLifePointsBy72 (void);
static void EnableObjectsForLifePointDisplayInVBlank (void);
static void LoadObjVRAMAndBlendingForLifePoints (void);
static void LoadOamForLifePointCounterUpdate (void);
static void DisableObjectsAfterLifePointDisplay (void);
static void PlayDirectMonsterSlashOnSide (unsigned char);
static unsigned char IsDirectSlashAnimationPlaying (void);
static void EmptyFunc_801CE68 (void);
static void LoadObjVRAMForDirectSlash (void);
static void EnableObjectsForDirectSlashInVBlank (void);
static void LoadOamForDirectSlashFrame (void);
static void VBlankCbDisableObjects (void);

// are all 3 of these the same struct?
struct FlameAnimFrame {
  unsigned char duration;
  unsigned char filler[3];
  struct FlameOamFrame {
    unsigned char filler0[4];
    unsigned short attr2;
  }* frames;
} extern gFlameAnimFrames[];
extern unsigned char gCycleTableA[];
struct TargetedSlashFrame {
  unsigned char filler0;
  unsigned char spriteCount;
  unsigned char filler[2];
  unsigned oamData; //ptr type
} extern gDirectSlashFramesB[];
struct DirectSlashFrame {
  unsigned char duration;
  unsigned char spriteCount;
  unsigned char filler[2];
  unsigned oamData; // ptr type
} extern gDirectSlashFramesA[];

extern const unsigned char sFlameTiles[]; //0x080B0E74
extern const unsigned short sFlamePalette[]; //0x080B1E74
extern u32 gFlameLfsrSeeds[]; //LFSR seeds for the flame animation
void SaveLfsrState (u32);
void RestoreLfsrState (void);
u8 LfsrNextByte (void);
extern const unsigned char gSpriteTilesB[];
extern const unsigned char gSpriteTilesA[];
extern const unsigned short gSpecialPalette[]; //palette
extern const unsigned char gSpriteTilesC[];
extern const unsigned short gSpecialPaletteC[]; //palette
extern const unsigned short gDirectSlashPaletteTable[][4];
extern const unsigned char gLifePointDigitTiles[]; //life point digits tiles
extern const unsigned short gSpecialPaletteB[]; //palette


struct FlameParticleOffset {
  signed char dx;
  signed char dy;
  unsigned char filler[2];
};
struct FlameParticleGroup {
  unsigned short baseX;
  unsigned short baseY;
  struct FlameParticleOffset offsets[5];
  unsigned char animFrame;
  unsigned char animTimer;
  unsigned char startDelay;
  unsigned char phaseTimer;
  unsigned char lifeCounter;
  unsigned char useUpperOam;
  unsigned char hflipFlag;
  unsigned char filler1F;
} extern *gFlameParticles; //gSharedMem = 2018800
struct TargetedSlashState {
  unsigned char tickCounter;
  unsigned char frameIndex;
} extern *gTargetedSlashState; //gSharedMem = 2018800


struct OAMTemplate {
  unsigned short attr0;
  unsigned short attr1;
  unsigned short attr2;
  unsigned short filler;
};

struct OamEntryBits {
  unsigned char attr0Lo;
  unsigned char attr0A : 2;
  unsigned char attr0Size : 2;
  unsigned char attr0B : 4;
  unsigned short attr1Low : 9;
  unsigned short attr1Mid : 1;
  unsigned short attr1Size : 2;
  unsigned short attr1High : 4;
  unsigned short attr2Low : 10;
  unsigned short attr2Size : 2;
  unsigned short attr2High : 4;
};

extern const struct Unk8E00880 {
  unsigned char filler0[4];
  struct OAMTemplate* oam;
} * CONST_DATA gOamTemplatePtrTable[];
// struct OAMTemplate?
struct LifePointCounterState {
  unsigned short displayedLifePoints;
  unsigned short initialLifePoints;
  unsigned short targetLifePoints;
} extern *gLifePointCounter; //gSharedMem = 2018800

struct DirectSlashState {
  unsigned short xBase;
  unsigned short slashX;
  unsigned char yOffset;
  unsigned char slashY;
  unsigned char tickCounter;
  unsigned char frameIndex;
  unsigned char paletteFrame;
} extern *gDirectSlashState; //gSharedMem = 2018800





extern unsigned char gSharedMem[];
extern unsigned short gOamBuffer[];


// MonsterAttackScreenMain
void RunMonsterAttackScreen (void) {
  unsigned char i;
  if (!gBattleResultData.resultCode)
    return;
  ClearCbb0Buffer();
  ClearCbb1Buffer();
  ClearCbb3Buffer();
  ClearCardFlags();
  InitCardFlags();
  SetCardStats(1, 0);
  if (sCardFlags[0].showCard)
    CopyCardGfxForAttackScreen(1);
  SetCardStats(0, 1);
  if (sCardFlags[1].showCard)
    CopyCardGfxForAttackScreen(0);
  SetVBlankCallback(VBlankCbDisableDisplay);
  WaitForVBlank();
  InitMonsterAttackDisplay();
  SetVBlankCallback(EnableMonsterAttackBackgroundsInVBlank);
  WaitForVBlank();
  for (i = 0; i < 15; i++)
    WaitForVBlank();
  if (sCardFlags[1].b || sCardFlags[1].destroyCard) {
    if (sCardFlags[1].b) {
      if (sCardFlags[1].h)
        PlayDirectMonsterSlashOnSide(1); //direct attack slash on opponent side
      else
        PlayTargetedMonsterSlashOnSide(1); //targeted attack slash on opponent side
      for (i = 0; i < 6; i++)
        WaitForVBlank();
    }
    if (sCardFlags[1].destroyCard)
      PlayCardDestructionForSide(1);
    if (sCardFlags[1].showLifePoints)
      PlayLifePointDropAnimationForSide(1);
    if (sCardFlags[1].b || sCardFlags[1].destroyCard) {
      if (sCardFlags[0].b || sCardFlags[0].destroyCard)
        for (i = 0; i < 30; i++)
          WaitForVBlank();
      else {
        goto a;
      }
    }
  }
  if (sCardFlags[0].b || sCardFlags[0].destroyCard) {
    if (sCardFlags[0].b) {
      if (sCardFlags[0].h)
        PlayDirectMonsterSlashOnSide(0);
      else
        PlayTargetedMonsterSlashOnSide(0);
      for (i = 0; i < 6; i++)
        WaitForVBlank();
    }
    if (sCardFlags[0].destroyCard)
      PlayCardDestructionForSide(0);
    if (sCardFlags[0].showLifePoints)
      PlayLifePointDropAnimationForSide(0);
  }
  a:
  if (gBattleResultData.resultCode == 5 || gBattleResultData.resultCode == 8)
    for (i = 0; i < 30; i++)
      WaitForVBlank();
}

static void ClearCardFlags (void) {
  unsigned char i;
  for (i = 0; i < 2; i++) {
    sCardFlags[i].showCard = 0;
    sCardFlags[i].b = 0;
    sCardFlags[i].destroyCard = 0;
    sCardFlags[i].showAttack = 0;
    sCardFlags[i].showDefense = 0;
    sCardFlags[i].showAttribute = 0;
    sCardFlags[i].showLifePoints = 0;
    sCardFlags[i].h = 0;
  }
}

static void InitCardFlags (void) {
  switch (gBattleResultData.resultCode) {
    case 0:
      break;
    case 1:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].showAttack = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].b = 1;
      sCardFlags[1].destroyCard = 1;
      sCardFlags[1].showAttack = 1;
      sCardFlags[1].showLifePoints = 1;
      break;
    case 2:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].b = 1;
      sCardFlags[0].destroyCard = 1;
      sCardFlags[0].showAttack = 1;
      sCardFlags[0].showLifePoints = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].b = 1;
      sCardFlags[1].destroyCard = 1;
      sCardFlags[1].showAttack = 1;
      sCardFlags[1].showLifePoints = 1;
      break;
    case 3:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].b = 1;
      sCardFlags[0].destroyCard = 1;
      sCardFlags[0].showAttack = 1;
      sCardFlags[0].showLifePoints = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].showAttack = 1;
      break;
    case 4:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].showAttack = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].b = 1;
      sCardFlags[1].destroyCard = 1;
      sCardFlags[1].showDefense = 1;
      sCardFlags[1].showLifePoints = 1;
      break;
    case 5:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].showAttack = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].showDefense = 1;
      break;
    case 6:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].b = 1;
      sCardFlags[0].showAttack = 1;
      sCardFlags[0].showLifePoints = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].showDefense = 1;
      break;
    case 7:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].showDefense = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].b = 1;
      sCardFlags[1].showAttack = 1;
      sCardFlags[1].showLifePoints = 1;
      break;
    case 8:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].showDefense = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].showAttack = 1;
      break;
    case 9:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].b = 1;
      sCardFlags[0].destroyCard = 1;
      sCardFlags[0].showDefense = 1;
      sCardFlags[0].showLifePoints = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].showAttack = 1;
      break;
    case 10:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].showAttack = 1;
      sCardFlags[1].b = 1;
      sCardFlags[1].showLifePoints = 1;
      sCardFlags[1].h = 1;
      break;
    case 11:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].showAttack = 1;
      break;
    case 12:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].b = 1;
      sCardFlags[0].destroyCard = 1;
      sCardFlags[0].showAttack = 1;
      sCardFlags[0].showLifePoints = 1;
      sCardFlags[0].h = 1;
      break;
    case 13:
      sCardFlags[1].showCard = 1;
      sCardFlags[1].b = 1;
      sCardFlags[1].destroyCard = 1;
      sCardFlags[1].showAttack = 1;
      sCardFlags[1].showLifePoints = 1;
      sCardFlags[1].h = 1;
      break;
    case 14:
      sCardFlags[1].showCard = 1;
      sCardFlags[1].showAttack = 1;
      break;
    case 15:
      sCardFlags[0].b = 1;
      sCardFlags[0].showLifePoints = 1;
      sCardFlags[0].h = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].showAttack = 1;
      break;
    case 16:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].showAttribute = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].b = 1;
      sCardFlags[1].destroyCard = 1;
      sCardFlags[1].showAttribute = 1;
      sCardFlags[1].showLifePoints = 1;
      break;
    case 17:
      sCardFlags[0].showCard = 1;
      sCardFlags[0].b = 1;
      sCardFlags[0].destroyCard = 1;
      sCardFlags[0].showAttribute = 1;
      sCardFlags[0].showLifePoints = 1;
      sCardFlags[1].showCard = 1;
      sCardFlags[1].showAttribute = 1;
      break;
  }
}

//TODO: rename arg1 to something like whoseCard
static void SetCardStats (unsigned char arg0_unused, unsigned char arg1) {
  SetCardInfo(gBattleResultData.duelists[arg1].cardId);
  if (sCardFlags[arg1].showAttack)
    gCardInfo.atk = gBattleResultData.duelists[arg1].cardAttack;
  else
    gCardInfo.atk = 0xFFFF;
  if (sCardFlags[arg1].showDefense)
    gCardInfo.def = gBattleResultData.duelists[arg1].cardDefense;
  else
    gCardInfo.def = 0xFFFF;
  gCardInfo.type = TYPE_NONE;
  if (!sCardFlags[arg1].showAttribute)
    gCardInfo.attribute = ATTRIBUTE_NONE;
}

static void InitMonsterAttackDisplay (void) {
  unsigned i;
  LoadCharblock0();
  LoadCharblock1();
  LoadCharblock3();
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  LoadOam();
  gBG2VOFS = 4;
  gBG2HOFS = 508;
  gBG3VOFS = 4;
  gBG3HOFS = 4;
  LoadBgOffsets();
  gBLDCNT = 0;
  gBLDALPHA = 0;
  gBLDY = 0;
  LoadBlendingRegs();
}

void RunMonsterAttackScreenWithLinkText (void) {
  struct DuelText duelText;
  if (gDuelType == DUEL_TYPE_LINK) {
    ResetLinkDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_LINKING;
    DisplayLinkingDuelText(&duelText);
    gLinkSendState = 4;
    DispatchLinkDuelSendHandler();
    do {
      ExchangeLinkDuelPacketWithChecksum();
    } while (gLinkSyncByte);
  }
  RunMonsterAttackScreen();
}

static void VBlankCbDisableDisplay (void) {
  DisableDisplay();
}

static void EnableMonsterAttackBackgroundsInVBlank (void) {
  LoadPalettes();
  REG_BG2CNT = 0x1E81;
  REG_BG3CNT = 0x1F86;
  REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_BG3_ON;
}

static void FadeExplosionPaletteForDestroyedSide (unsigned char arg0, unsigned arg1) {
  unsigned char i;
  unsigned char sl = 0;
  unsigned char temp1;
  unsigned char temp2;
  if (arg0 == 1)
    sl = 128;
  for (temp1 = 2, i = 0, temp2 = 2; i < 128; i++) {
    struct PlttData *pltt = (struct PlttData*)&gPaletteBuffer[i + sl];
    if (pltt->r > temp2)
      pltt->r -= temp1;
    else
      pltt->r = 0;
    if (pltt->g > temp2)
      pltt->g -= temp1;
    else
      pltt->g = 0;
    if (pltt->b > temp2)
      pltt->b -= temp1;
    else
      pltt->b = 0;
  }
}

static void UpdateFlameAnimationState (unsigned arg0) {
  unsigned short i;
  for (i = 0; i < 12; i++) {
    unsigned r = arg0 % 3;
    if (gFlameParticles[i].startDelay)
      gFlameParticles[i].startDelay--;
    else if (gFlameParticles[i].lifeCounter)
      if (gFlameParticles[i].phaseTimer)
        gFlameParticles[i].phaseTimer--;
      else if (!r)
        if (gFlameParticles[i].useUpperOam != 1)
          gFlameParticles[i].useUpperOam = 1;
        else
          goto a;
      else if (gFlameParticles[i].useUpperOam == 1)
        a:
          gFlameParticles[i].lifeCounter--;
  }
  for (i = 0; i < 12; i++) {
    if (!gFlameParticles[i].lifeCounter || gFlameParticles[i].startDelay)
      continue;
    gFlameParticles[i].animTimer++;
    if (gFlameParticles[i].animTimer < gFlameAnimFrames[gFlameParticles[i].animFrame].duration)
      continue;
    gFlameParticles[i].animTimer = 0;
    if ((gFlameAnimFrames[gFlameParticles[i].animFrame].frames->attr2 & 0x3ff) == (gFlameAnimFrames[gFlameParticles[i].animFrame + 1].frames->attr2 & 0x3ff))
      gFlameParticles[i].animFrame = 0;
    else
      gFlameParticles[i].animFrame++;
  }
}
extern u16 gOamBuffer[];

// Flame particles: 12 groups of 5 sprites. Groups with useUpperOam set use OAM
// entries 60 and up.
static void WriteFlameParticlesToOam (void) {
  unsigned char i, j, index;
  u32 attr; // inline assignment keeps the constant grouped with the x term
  CpuFill16(0, gOamBuffer, 0x400);
  index = 0;
  for (i = 0; i < 12; i++)
    for (j = 0; j < 5; index++, j++) {
      if (gFlameParticles[i].lifeCounter && !gFlameParticles[i].startDelay) {
        if (gFlameParticles[i].useUpperOam) {
          *(u32 *)&gOamBuffer[(index + 60) * 4] = ((gFlameParticles[i].offsets[j].dy + gFlameParticles[i].baseY) & 0xFF)
              | (attr = (((gFlameParticles[i].offsets[j].dx + gFlameParticles[i].baseX) & 0x1FF) << 16) | 0xC0008400)
              | ((gFlameParticles[i].hflipFlag & 1) << 28);
          *(u32 *)&gOamBuffer[(index + 60) * 4 + 2] = gFlameAnimFrames[gFlameParticles[i].animFrame].frames->attr2;
        }
        else {
          *(u32 *)&gOamBuffer[index * 4] = ((gFlameParticles[i].offsets[j].dy + gFlameParticles[i].baseY) & 0xFF)
              | (attr = (((gFlameParticles[i].offsets[j].dx + gFlameParticles[i].baseX) & 0x1FF) << 16) | 0xC0008000)
              | ((gFlameParticles[i].hflipFlag & 1) << 28);
          *(u32 *)&gOamBuffer[index * 4 + 2] = gFlameAnimFrames[gFlameParticles[i].animFrame].frames->attr2;
        }
      }
      else {
        gOamBuffer[index * 4] = 0xA0;
        gOamBuffer[index * 4 + 1] = 0xF0;
        gOamBuffer[index * 4 + 2] = 0xC00;
        gOamBuffer[index * 4 + 3] = 0;
      }
    }
}

//display flames (DoFlamesAnimation)
// The flame prototypes differ from rng.c: modulo here is signed.
#define LfsrNextByte() ((int (*)(void))LfsrNextByte)()
static void InitFlameParticleGroupsForSide (unsigned char arg0) {
  unsigned short i, j;
  int x, y; // top-left of the first flame group
  u8 r;
  r = RandRangeU8(0, 3);
  SaveLfsrState(gFlameLfsrSeeds[r]);
  gBLDCNT = 0x2C10;
  if (!arg0) {
    x = 4;
    y = 94;
  }
  else {
    x = 122;
    y = 94;
  }
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  CpuCopy16(sFlamePalette, gPaletteBuffer + 256, 32);
  CopySpriteTilesToObjCharBuffer(0, sFlameTiles, 0x80);
  for (i = 0; i < 3; i++)
    for (j = 0; j < 4; j++) {
      gFlameParticles[i * 4 + j].baseX = x + i * 40;
      if (y - j * 112 / 3 < 0)
        gFlameParticles[i * 4 + j].baseY = y - (j * 112 / 3 - 256);
      else
        gFlameParticles[i * 4 + j].baseY = y - j * 112 / 3;
      gFlameParticles[i * 4 + j].animFrame = 0;
      gFlameParticles[i * 4 + j].animTimer = 0;
      gFlameParticles[i * 4 + j].phaseTimer = 4;
      if (j == 0)
        gFlameParticles[i * 4 + j].startDelay += LfsrNextByte() % 4;
      else
        gFlameParticles[i * 4 + j].startDelay += gFlameParticles[i * 4 + j - 1].startDelay + LfsrNextByte() % 2 + 1;
      gFlameParticles[i * 4 + j].lifeCounter = 3;
      gFlameParticles[i * 4 + j].useUpperOam = 0;
      gFlameParticles[i * 4 + j].hflipFlag = LfsrNextByte() % 2;
    }
  for (i = 0; i < 12; i++)
    for (j = 0; j < 5; j++) {
      gFlameParticles[i].offsets[j].dx = 16 - LfsrNextByte() % 32;
      gFlameParticles[i].offsets[j].dy = 20 - LfsrNextByte() % 40;
    }
  RestoreLfsrState();
}
#undef LfsrNextByte

static void PlayCardDestructionForSide (unsigned char arg0) {
  CpuFill16(0, gSharedMem, 0x4314);
  if (!arg0)
    DestroyPlayerCardWithFlames();
  else if (arg0 == 1)
    DestroyOpponentCardWithFlames();
}
//destroy opponent card
static void DestroyOpponentCardWithFlames (void) {
  unsigned short r5 = 0, r4;
  InitFlameParticleGroupsForSide(1); //display flames
  SetVBlankCallback(EnableObjectsForCardDestructionInVBlank);
  WaitForVBlank();
  LoadObjVRAMForCardDestruction();
  r4 = 1;
  PlayMusic(SFX_ATTACK_EXPLOSION_2);
  do {
    if (!r5) {
      UpdateFlameAnimationState(r4);
      FadeExplosionPaletteForDestroyedSide(1, r4);
      WriteFlameParticlesToOam();
      SetFlameExplosionBlendAlpha(r4);
    }
    SetVBlankCallback(LoadOamAndBlendingForOpponentDestruction);
    WaitForVBlank();
    LoadPalettesForOpponentDestructionFrame();
    r5++;
    if (r5 > 2) {
      r5 = 0;
      r4++;
    }
  } while (IsDestructionExplosionActive(r4, 1));
  SetVBlankCallback(DisableObjectsAfterCardDestruction);
  WaitForVBlank();
}
//destroy player card
static void DestroyPlayerCardWithFlames (void) {
  unsigned short r5 = 0, r4;
  InitFlameParticleGroupsForSide(0);
  SetVBlankCallback(EnableObjectsForCardDestructionInVBlank);
  WaitForVBlank();
  LoadObjVRAMForCardDestruction();
  r4 = 1;
  PlayMusic(SFX_ATTACK_EXPLOSION_2);
  do {
    // runs every 3 frames
    if (!r5) {
      UpdateFlameAnimationState(r4);
      FadeExplosionPaletteForDestroyedSide(0, r4);
      WriteFlameParticlesToOam();
      SetFlameExplosionBlendAlpha(r4);
    }
    SetVBlankCallback(LoadOamAndBlendingForPlayerDestruction);
    WaitForVBlank();
    LoadPalettesForPlayerDestructionFrame();
    r5++;
    if (r5 > 2) {
      r5 = 0;
      r4++;
    }
  } while (IsDestructionExplosionActive(r4, 0));
  SetVBlankCallback(DisableObjectsAfterCardDestruction);
  WaitForVBlank();
}

static unsigned char IsDestructionExplosionActive (unsigned arg0, unsigned unused) {
  unsigned char ret = 0;
  if (arg0 < 18)
    ret = 1;
  return ret;
}

static void SetFlameExplosionBlendAlpha (unsigned arg0) {
  unsigned char r2 = gCycleTableA[arg0 % 3];
  unsigned short temp = 16 - r2;
  unsigned char temp2 = r2;
  gBLDALPHA = (temp % 32) | (temp2 % 32) << 8; //TODO: use & instead?
}

static void EnableObjectsForCardDestructionInVBlank (void) {
  LoadOam();
  LoadPalettes();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_OBJ_ON;
}

static void LoadOamAndBlendingForOpponentDestruction (void) {
  LoadOam();
  LoadBlendingRegs();
}

static void LoadOamAndBlendingForPlayerDestruction (void) {
  LoadOam();
  LoadBlendingRegs();
}

static void DisableObjectsAfterCardDestruction (void) {
  REG_DISPCNT &= ~DISPCNT_OBJ_ON;
}

static void LoadObjVRAMForCardDestruction (void) {
  LoadObjVRAM();
}

static void LoadPalettesForOpponentDestructionFrame (void) {
  LoadPalettes();
}

static void LoadPalettesForPlayerDestructionFrame (void) {
  LoadPalettes();
}

static void WriteTargetedSlashOamForSide (unsigned char arg0) {
  unsigned short i;
  unsigned char xOff;
  unsigned char yOff;
  unsigned char *oamBytes;
  struct OamEntryBits *oamBits;
  if (!arg0) {
    xOff = 4;
    yOff = 4;
  }
  else {
    xOff = 124;
    yOff = 4;
  }
  for (i = 0; i <= 0x14; i++) {
    oamBytes = (unsigned char *)&gOamBuffer[i * 4];
    if (i < gDirectSlashFramesB[gTargetedSlashState->frameIndex].spriteCount) {
      gOamBuffer[i * 4] = ((struct OAMTemplate *)gDirectSlashFramesB[gTargetedSlashState->frameIndex].oamData)[i].attr0;
      gOamBuffer[i * 4 + 1] = ((struct OAMTemplate *)gDirectSlashFramesB[gTargetedSlashState->frameIndex].oamData)[i].attr1;
      gOamBuffer[i * 4 + 2] = ((struct OAMTemplate *)gDirectSlashFramesB[gTargetedSlashState->frameIndex].oamData)[i].attr2;
      oamBytes[0] += yOff;
      oamBits = (struct OamEntryBits *)oamBytes;
      oamBits->attr1Low = oamBits->attr1Low + xOff;
      oamBits->attr0Size = 1;
    }
    else {
      gOamBuffer[i * 4] = 0xA0;
      gOamBuffer[i * 4 + 1] = 0xF0;
      gOamBuffer[i * 4 + 2] = 0xC00;
      gOamBuffer[i * 4 + 3] = 0;
    }
  }
}

// 228-byte retail region between WriteTargetedSlashOamForSide and AdvanceTargetedSlashAnimationFrame (was the
// .byte trailer of WriteTargetedSlashOamForSide's old NAKED body); kept verbatim so the
// following functions stay at their retail addresses.
asm(".byte 0x0, 0x0, 0xf0, 0xb5, 0x57, 0x46, 0x4e, 0x46, 0x45, 0x46, 0xe0, 0xb4, 0x0, 0x6, 0x19, 0x49, 0x88, 0x46\n\
.byte 0x4, 0x22, 0xa, 0x80, 0x18, 0x4b, 0x9a, 0x46, 0xfe, 0x23, 0x5b, 0x0, 0x19, 0x1c, 0x53, 0x46\n\
.byte 0x19, 0x80, 0x16, 0x4f, 0x3a, 0x80, 0x16, 0x49, 0x89, 0x46, 0xa, 0x80, 0x0, 0x28, 0x2d, 0xd1\n\
.byte 0x39, 0xf0, 0x7a, 0xfe, 0x13, 0x4e, 0x14, 0x4d, 0x29, 0x68, 0x49, 0x78, 0x89, 0x19, 0xc, 0x78\n\
.byte 0x61, 0x0, 0x1, 0x31, 0x3e, 0xf0, 0x6e, 0xfd, 0x24, 0x1a, 0x43, 0x46, 0x1b, 0x88, 0xe4, 0x18\n\
.byte 0x40, 0x46, 0x4, 0x80, 0x39, 0xf0, 0x68, 0xfe, 0x29, 0x68, 0x49, 0x78, 0x89, 0x19, 0xc, 0x78\n\
.byte 0x61, 0x0, 0x1, 0x31, 0x3e, 0xf0, 0x5e, 0xfd, 0x24, 0x1a, 0x51, 0x46, 0x9, 0x88, 0x64, 0x18\n\
.byte 0x53, 0x46, 0x2a, 0xe0, 0xc, 0x42, 0x2, 0x2, 0x4c, 0x42, 0x2, 0x2, 0x18, 0x42, 0x2, 0x2\n\
.byte 0x4, 0x42, 0x2, 0x2, 0x18, 0x8, 0xe0, 0x8, 0x1c, 0x8, 0xe0, 0x8, 0x39, 0xf0, 0x4c, 0xfe\n\
.byte 0x12, 0x4e, 0x13, 0x4d, 0x29, 0x68, 0x49, 0x78, 0x89, 0x19, 0xc, 0x78, 0x61, 0x0, 0x1, 0x31\n\
.byte 0x3e, 0xf0, 0x40, 0xfd, 0x24, 0x1a, 0x38, 0x88, 0x24, 0x18, 0x3c, 0x80, 0x39, 0xf0, 0x3c, 0xfe\n\
.byte 0x29, 0x68, 0x49, 0x78, 0x89, 0x19, 0xc, 0x78, 0x61, 0x0, 0x1, 0x31, 0x3e, 0xf0, 0x32, 0xfd\n\
.byte 0x24, 0x1a, 0x49, 0x46, 0x9, 0x88, 0x64, 0x18, 0x4b, 0x46, 0x1c, 0x80, 0x38, 0xbc, 0x98, 0x46\n\
.byte 0xa1, 0x46, 0xaa, 0x46, 0xf0, 0xbc, 0x1, 0xbc, 0x0, 0x47, 0x0, 0x0, 0x18, 0x8, 0xe0, 0x8\n\
.byte 0x1c, 0x8, 0xe0, 0x8");

static void AdvanceTargetedSlashAnimationFrame (void) {
  gTargetedSlashState->tickCounter++;
  if (gTargetedSlashState->tickCounter < 2)
    return;
  gTargetedSlashState->tickCounter = 0;
  gTargetedSlashState->frameIndex++;
  if (gDirectSlashFramesB[gTargetedSlashState->frameIndex - 1].oamData == gDirectSlashFramesB[gTargetedSlashState->frameIndex].oamData)
    gTargetedSlashState->frameIndex = 0;
}

static void InitTargetedSlashGraphics (unsigned char arg0) {
  unsigned short i;
  CpuCopy16(gSpecialPalette, gPaletteBuffer + 256, 32);
  CopySpriteTilesToObjCharBuffer(0, gSpriteTilesB, 256);
  CopySpriteTilesToObjCharBuffer(1, gSpriteTilesA, 80);
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  gBLDCNT = 0x2C10;
  gBLDALPHA = 0x80E;
  gBLDY = 0;
  gTargetedSlashState->tickCounter = 0;
  gTargetedSlashState->frameIndex = 0;
}

static void PlayTargetedMonsterSlashOnSide (unsigned char arg0) {
  InitTargetedSlashGraphics(arg0);
  SetVBlankCallback(EnableObjectsForTargetedSlashInVBlank);
  WaitForVBlank();
  LoadObjVRAMForTargetedSlash();
  PlayMusic(SFX_ATTACK_EXPLOSION_1);
  do {
    WriteTargetedSlashOamForSide(arg0);
    SetVBlankCallback(LoadOamAndBgOffsetsForTargetedSlash);
    WaitForVBlank();
    AdvanceTargetedSlashAnimationFrame();
  } while (IsTargetedSlashAnimationPlaying());
  EmptyFunc_801C730();
  SetVBlankCallback(DisableObjectsAndResetBgOffsetsAfterTargetedSlash);
  WaitForVBlank();
}

static unsigned char IsTargetedSlashAnimationPlaying (void) {
  return gTargetedSlashState->tickCounter || gTargetedSlashState->frameIndex;
}

static void EmptyFunc_801C730 (void) {
}

static void EnableObjectsForTargetedSlashInVBlank (void) {
  LoadOam();
  LoadPalettes();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_OBJ_ON;
}

static void LoadOamAndBgOffsetsForTargetedSlash (void) {
  LoadOam();
  LoadBgOffsets();
}

static void DisableObjectsAndResetBgOffsetsAfterTargetedSlash (void) {
  REG_DISPCNT &= ~DISPCNT_OBJ_ON;
  gBG2VOFS = 4;
  gBG2HOFS = 508;
  gBG3VOFS = 4;
  gBG3HOFS = 4;
  LoadBgOffsets();
}

static void LoadObjVRAMForTargetedSlash (void) {
  LoadObjVRAM();
}

static void PlayLifePointDropAnimationForSide (unsigned char arg0) {
  unsigned short i;
  InitLifePointCounterForSide(arg0);
  SetVBlankCallback(EnableObjectsForLifePointDisplayInVBlank);
  WaitForVBlank();
  LoadObjVRAMAndBlendingForLifePoints();
  WriteLifePointDigitsToOamForSide(arg0);
  SetVBlankCallback(LoadOamForLifePointCounterUpdate);
  for (i = 0; i < 15; i++)
    WaitForVBlank();
  if (gLifePointCounter->initialLifePoints > gLifePointCounter->targetLifePoints) {
    for (i = 0; i < 10000 && gLifePointCounter->displayedLifePoints > gLifePointCounter->targetLifePoints; i++) {
      DecreaseDisplayedLifePointsBy72(); // subtracts 72 lifepoints every frame
      WriteLifePointDigitsToOamForSide(arg0);
      SetVBlankCallback(LoadOamForLifePointCounterUpdate);
      WaitForVBlank();
      if (i % 2 == 0)
        PlayMusic(SFX_LP_DROP_BLIP); // play sfx (individual blips) every 2 frames
    }
    for (i = 0; i < 30; i++)
      WaitForVBlank();
  }
  SetVBlankCallback(DisableObjectsAfterLifePointDisplay);
  WaitForVBlank();
}

static void WriteLifePointDigitsToOamForSide (unsigned char arg0) {
  unsigned short i;
  unsigned char temp;
  if (!arg0)
    arg0 = 4;
  else
    arg0 = 124;
  temp = 0x3C;
  ConvertU16ToDigitBuffer(gLifePointCounter->displayedLifePoints, DIGIT_FLAG_NONE);
  for (i = 0; i < 7; i++) {
    if (i < 2) {
      gOamBuffer[i * 4] = gOamTemplatePtrTable[i + 10]->oam->attr0 | temp;
      gOamBuffer[i * 4 + 1] = gOamTemplatePtrTable[i + 10]->oam->attr1 | arg0;
      gOamBuffer[i * 4 + 2] = gOamTemplatePtrTable[i + 10]->oam->attr2;
    }
    else if (gDigitBufferU16[i - 2] != 10) {
      gOamBuffer[i * 4] = gOamTemplatePtrTable[gDigitBufferU16[i - 2]]->oam->attr0 | temp;
      gOamBuffer[i * 4 + 1] = gOamTemplatePtrTable[gDigitBufferU16[i - 2]]->oam->attr1 | arg0;
      gOamBuffer[i * 4 + 2] = gOamTemplatePtrTable[gDigitBufferU16[i - 2]]->oam->attr2;
    }
    else {
      gOamBuffer[i * 4] = 0xA0;
      gOamBuffer[i * 4 + 1] = 0xF0;
      gOamBuffer[i * 4 + 2] = 0xC00;
      gOamBuffer[i * 4 + 3] = 0;
    }
    arg0 += 16;
  }
}

static void InitLifePointCounterForSide (unsigned char arg0) {
  unsigned short i;
  CpuCopy32(gSpecialPaletteB, gPaletteBuffer + 256, 32);
  CopySpriteTilesToObjCharBuffer(0, gLifePointDigitTiles, 256);
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  if (arg0 == 1) {
    gLifePointCounter->displayedLifePoints = gBattleResultData.duelists[1].initialLifePoints; //currentLifePoints =?
    gLifePointCounter->initialLifePoints = gBattleResultData.duelists[1].initialLifePoints; //initialLifePoints =?
    gLifePointCounter->targetLifePoints = gBattleResultData.duelists[1].lifePointsAfterDamage;
  }
  else {
    gLifePointCounter->displayedLifePoints = gBattleResultData.duelists[0].initialLifePoints;
    gLifePointCounter->initialLifePoints = gBattleResultData.duelists[0].initialLifePoints;
    gLifePointCounter->targetLifePoints = gBattleResultData.duelists[0].lifePointsAfterDamage;
  }
  gBLDCNT = 0;
  gBLDALPHA = 0;
  gBLDY = 0;
}

// subtracts 72 lifepoints
static void DecreaseDisplayedLifePointsBy72 (void) {
  if (gLifePointCounter->displayedLifePoints - gLifePointCounter->targetLifePoints > 72)
    gLifePointCounter->displayedLifePoints -= 72;
  else
    gLifePointCounter->displayedLifePoints = gLifePointCounter->targetLifePoints;
}

static void EnableObjectsForLifePointDisplayInVBlank (void) {
  LoadOam();
  LoadPalettes();
  REG_DISPCNT |= DISPCNT_OBJ_ON;
}

static void LoadObjVRAMAndBlendingForLifePoints (void) {
  LoadObjVRAM();
  LoadBlendingRegs();
}

static void LoadOamForLifePointCounterUpdate (void) {
  LoadOam();
}

static void DisableObjectsAfterLifePointDisplay (void) {
  REG_DISPCNT &= ~DISPCNT_OBJ_ON;
}

static void AdvanceDirectSlashAnimationFrame (void) {
  unsigned char i;
  if (!gDirectSlashState->tickCounter)
    gDirectSlashState->tickCounter++;
  else {
    gDirectSlashState->tickCounter = 0;
    gDirectSlashState->frameIndex++;
  }
  gDirectSlashState->paletteFrame++;
  for (i = 0; i < 4; i++)
    gOamBuffer[i * 4 + 3] = gDirectSlashPaletteTable[gDirectSlashState->paletteFrame][i];
}

static void InitDirectSlashGraphicsForSide (unsigned char arg0) {
  unsigned short i;
  if (!arg0) {
    gDirectSlashState->xBase = 0;
    gDirectSlashState->yOffset = 4;
    gDirectSlashState->slashX = 508;
    gDirectSlashState->slashY = 12;
  }
  else {
    gDirectSlashState->xBase = 124;
    gDirectSlashState->yOffset = 4;
    gDirectSlashState->slashX = 116;
    gDirectSlashState->slashY = 12;
  }
  gDirectSlashState->tickCounter = 0;
  gDirectSlashState->frameIndex = 0;
  gDirectSlashState->paletteFrame = 0;
  CpuCopy16(gSpecialPalette, gPaletteBuffer + 256, 32);
  CpuCopy16(gSpecialPaletteC, gPaletteBuffer + 256 + 16, 32);
  CopySpriteTilesToObjCharBuffer(0, gSpriteTilesB, 256);
  CopySpriteTilesToObjCharBuffer(1, gSpriteTilesA, 80);
  CopySpriteTilesToObjCharBuffer(2, gSpriteTilesC, 256);
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  for (i = 0; i < 4; i++)
    gOamBuffer[i * 4 + 3] = gDirectSlashPaletteTable[0][i];
  gBLDCNT = 0x2C10;
  gBLDALPHA = 0x80E;
  gBLDY = 0;
}

static void WriteDirectSlashOamFrame (void) {
  unsigned char index;
  unsigned char *entry;
  unsigned char *oamBytes;
  struct OamEntryBits *oamBits;
  int m;
  signed char m2;
  int m3;
  int mv;
  int w;
  int m4;
  int m15;
  int mc0v;
  entry = (unsigned char *)gOamBuffer;
  for (index = 0; index < 128; index++) {
    if (index < gDirectSlashFramesA[gDirectSlashState->frameIndex].spriteCount) {
      oamBytes = (unsigned char *)&gOamBuffer[index * 4];
      ((struct OAMTemplate *)oamBytes)->attr0 = ((struct OAMTemplate *)gDirectSlashFramesA[gDirectSlashState->frameIndex].oamData)[index].attr0;
      gOamBuffer[index * 4 + 1] = ((struct OAMTemplate *)gDirectSlashFramesA[gDirectSlashState->frameIndex].oamData)[index].attr1;
      gOamBuffer[index * 4 + 2] = ((struct OAMTemplate *)gDirectSlashFramesA[gDirectSlashState->frameIndex].oamData)[index].attr2;
      entry[0] += gDirectSlashState->yOffset;
      oamBits = (struct OamEntryBits *)entry;
      oamBits->attr1Low = oamBits->attr1Low + gDirectSlashState->xBase;
      oamBits->attr0Size = 1;
      { oamBits->attr2Size = 1; }
    }
    else if (index == gDirectSlashFramesA[gDirectSlashState->frameIndex].spriteCount) {
      oamBits = (struct OamEntryBits *)entry;
      entry[0] = gDirectSlashState->slashY;
      m = entry[1];
      m |= 3;
      m &= -13;
      m |= 4;
      m &= -17;
      m &= -33;
      m &= 0x3F;
      entry[1] = m;
      { int v = gDirectSlashState->slashX; oamBits->attr1Low = v; }
      mc0v = 0xC0;
      m2 = (signed char)((signed char)entry[3] & (m15 = -15));
      m2 &= -17;
      m2 &= -33;
      m2 |= mc0v;
      entry[3] = m2;
      oamBits->attr2Low = 0;
      ((unsigned short *)entry)[2] |= 0x10;
      m3 = entry[5];
      if ((m3 & 0xC) == 0) {
        m3 = (m3 & -13) | 4;
        entry[5] = m3;
      }
      else {
        m4 = -13;
        do { m4 = m4 & m3; } while (0);
        entry[5] = m4;
      }
      mv = entry[5] & 0xF;
      mv |= 0x10;
      entry[5] = mv;
    }
    else {
      gOamBuffer[index * 4] = 0xA0;
      gOamBuffer[index * 4 + 1] = 0xF0;
      gOamBuffer[index * 4 + 2] = 0xC00;
    }
    entry += 8;
  }
}

static void PlayDirectMonsterSlashOnSide (unsigned char arg0) {
  InitDirectSlashGraphicsForSide(arg0);
  SetVBlankCallback(EnableObjectsForDirectSlashInVBlank);
  WaitForVBlank();
  LoadObjVRAMForDirectSlash();
  PlayMusic(SFX_ATTACK_SUCCESSFUL);
  do {
    WriteDirectSlashOamFrame();
    SetVBlankCallback(LoadOamForDirectSlashFrame);
    WaitForVBlank();
    AdvanceDirectSlashAnimationFrame();
  } while (IsDirectSlashAnimationPlaying());
  EmptyFunc_801CE68();
  SetVBlankCallback(VBlankCbDisableObjects);
  WaitForVBlank();
}

static unsigned char IsDirectSlashAnimationPlaying (void) {
  if (!gDirectSlashFramesA[gDirectSlashState->frameIndex].duration)
    return 0;
  return 1;
}

static void EmptyFunc_801CE68 (void) {
}

static void LoadObjVRAMForDirectSlash (void) {
  LoadObjVRAM();
}

static void EnableObjectsForDirectSlashInVBlank (void) {
  LoadOam();
  LoadPalettes();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_OBJ_ON;
}

static void LoadOamForDirectSlashFrame (void) {
  LoadOam();
}

static void VBlankCbDisableObjects (void) {
  REG_DISPCNT &= ~DISPCNT_OBJ_ON;
}
