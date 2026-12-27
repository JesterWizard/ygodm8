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
static void sub_801BB7C (void);
static void VBlankCbDisableDisplay (void);
static void sub_801BC58 (void);
static void sub_801C1DC (unsigned char);
static void sub_801C218 (void);
static void sub_801C2A0 (void);
static unsigned char sub_801C328 (unsigned, unsigned);
static void sub_801C334 (unsigned);
static void sub_801C368 (void);
static void sub_801C38C (void);
static void sub_801C39C (void);
static void sub_801C3AC (void);
static void sub_801C3C0 (void);
static void sub_801C3CC (void);
static void sub_801C3D8 (void);
static void sub_801C6BC (unsigned char);
static unsigned char sub_801C71C (void);
static void sub_0801C730 (void);
static void sub_801C734 (void);
static void sub_801C758 (void);
static void sub_801C768 (void);
static void sub_801C7AC (void);
static void sub_801C7B8 (unsigned char);
static void sub_801C870 (unsigned char);
static void sub_801C98C (unsigned char);
static void sub_801CA50 (void);
static void sub_801CA70 (void);
static void sub_801CA90 (void);
static void sub_801CAA0 (void);
static void sub_801CAAC (void);
static void sub_801CDEC (unsigned char);
static unsigned char sub_801CE44 (void);
static void sub_0801CE68 (void);
static void sub_801CE6C (void);
static void sub_801CE78 (void);
static void sub_801CE9C (void);
static void VBlankCbDisableObjects (void);

// are all 3 of these the same struct?
struct UnkB0D2 {
  unsigned char unk0;
  unsigned char filler[3];
  struct Unk4 {
    unsigned char filler0[4];
    unsigned short unk4;
  }* unk4;
} extern g80B0D20[];
extern unsigned char g80B0D50[];
struct Unk80B0D54 {
  unsigned char filler0;
  unsigned char unk1;
  unsigned char filler[2];
  unsigned unk4; //ptr type
} extern g80B0D54[];
struct Unk80B0E44 {
  unsigned char unk0;
  unsigned char unk1;
  unsigned char filler[2];
  unsigned unk4; // ptr type
} extern g80B0E44[];

extern const unsigned char sFlameTiles[]; //0x080B0E74
extern const unsigned short sFlamePalette[]; //0x080B1E74
extern u32 g8E00620[]; //LFSR seeds for the flame animation
void SaveLfsrState (u32);
void RestoreLfsrState (void);
u8 LfsrNextByte (void);
extern const unsigned char g80B1E94[];
extern const unsigned char g80B3E94[];
extern const unsigned short g80B4894[]; //palette
extern const unsigned char g80B48B4[];
extern const unsigned short g80B68B4[]; //palette
extern const unsigned short g80B68D4[][4];
extern const unsigned char g80B6954[]; //life point digits tiles
extern const unsigned short g80B8954[]; //palette


struct UnkE0061CSub {
  signed char unk0;
  signed char unk1;
  unsigned char filler[2];
};
struct UnkE0061C {
  unsigned short unk0;
  unsigned short unk2;
  struct UnkE0061CSub unk4[5];
  unsigned char unk18;
  unsigned char unk19;
  unsigned char unk1A;
  unsigned char unk1B;
  unsigned char unk1C;
  unsigned char unk1D;
  unsigned char unk1E;
  unsigned char filler1F;
} extern *gE0061C; //gSharedMem = 2018800
struct UnkE0081C {
  unsigned char unk0;
  unsigned char unk1;
} extern *gE0081C; //gSharedMem = 2018800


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
} * CONST_DATA gE00880[];
// struct OAMTemplate?
struct UnkE008B4 {
  unsigned short unk0;
  unsigned short unk2;
  unsigned short unk4;
} extern *gE008B4; //gSharedMem = 2018800

struct Unk8E00AA0 {
  unsigned short unk0;
  unsigned short unk2;
  unsigned char unk4;
  unsigned char unk5;
  unsigned char unk6;
  unsigned char unk7;
  unsigned char unk8;
} extern *g8E00AA0; //gSharedMem = 2018800





extern unsigned char gSharedMem[];
extern unsigned short gOamBuffer[];


// MonsterAttackScreenMain
void sub_801B66C (void) {
  unsigned char i;
  if (!gUnk2023EA0.unk18)
    return;
  ClearCbb0Buffer();
  ClearCbb1Buffer();
  ClearCbb3Buffer();
  ClearCardFlags();
  InitCardFlags();
  SetCardStats(1, 0);
  if (sCardFlags[0].showCard)
    sub_800B288(1);
  SetCardStats(0, 1);
  if (sCardFlags[1].showCard)
    sub_800B288(0);
  SetVBlankCallback(VBlankCbDisableDisplay);
  WaitForVBlank();
  sub_801BB7C();
  SetVBlankCallback(sub_801BC58);
  WaitForVBlank();
  for (i = 0; i < 15; i++)
    WaitForVBlank();
  if (sCardFlags[1].b || sCardFlags[1].destroyCard) {
    if (sCardFlags[1].b) {
      if (sCardFlags[1].h)
        sub_801CDEC(1); //direct attack slash on opponent side
      else
        sub_801C6BC(1); //targeted attack slash on opponent side
      for (i = 0; i < 6; i++)
        WaitForVBlank();
    }
    if (sCardFlags[1].destroyCard)
      sub_801C1DC(1);
    if (sCardFlags[1].showLifePoints)
      sub_801C7B8(1);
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
        sub_801CDEC(0);
      else
        sub_801C6BC(0);
      for (i = 0; i < 6; i++)
        WaitForVBlank();
    }
    if (sCardFlags[0].destroyCard)
      sub_801C1DC(0);
    if (sCardFlags[0].showLifePoints)
      sub_801C7B8(0);
  }
  a:
  if (gUnk2023EA0.unk18 == 5 || gUnk2023EA0.unk18 == 8)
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
  switch (gUnk2023EA0.unk18) {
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
  SetCardInfo(gUnk2023EA0.unk0[arg1].cardId);
  if (sCardFlags[arg1].showAttack)
    gCardInfo.atk = gUnk2023EA0.unk0[arg1].cardAttack;
  else
    gCardInfo.atk = 0xFFFF;
  if (sCardFlags[arg1].showDefense)
    gCardInfo.def = gUnk2023EA0.unk0[arg1].cardDefense;
  else
    gCardInfo.def = 0xFFFF;
  gCardInfo.type = TYPE_NONE;
  if (!sCardFlags[arg1].showAttribute)
    gCardInfo.attribute = ATTRIBUTE_NONE;
}

static void sub_801BB7C (void) {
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

void sub_801BC00 (void) {
  struct DuelText duelText;
  if (gDuelType == DUEL_TYPE_LINK) {
    ResetLinkDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_LINKING;
    DisplayLinkingDuelText(&duelText);
    g2021D98 = 4;
    DispatchLinkDuelSendHandler();
    do {
      ExchangeLinkDuelPacketWithChecksum();
    } while (g3000C6C);
  }
  sub_801B66C();
}

static void VBlankCbDisableDisplay (void) {
  DisableDisplay();
}

static void sub_801BC58 (void) {
  LoadPalettes();
  REG_BG2CNT = 0x1E81;
  REG_BG3CNT = 0x1F86;
  REG_DISPCNT = DISPCNT_BG2_ON | DISPCNT_BG3_ON;
}

static void sub_801BC88 (unsigned char arg0, unsigned arg1) {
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

static void sub_801BD50 (unsigned arg0) {
  unsigned short i;
  for (i = 0; i < 12; i++) {
    unsigned r = arg0 % 3;
    if (gE0061C[i].unk1A)
      gE0061C[i].unk1A--;
    else if (gE0061C[i].unk1C)
      if (gE0061C[i].unk1B)
        gE0061C[i].unk1B--;
      else if (!r)
        if (gE0061C[i].unk1D != 1)
          gE0061C[i].unk1D = 1;
        else
          goto a;
      else if (gE0061C[i].unk1D == 1)
        a:
          gE0061C[i].unk1C--;
  }
  for (i = 0; i < 12; i++) {
    if (!gE0061C[i].unk1C || gE0061C[i].unk1A)
      continue;
    gE0061C[i].unk19++;
    if (gE0061C[i].unk19 < g80B0D20[gE0061C[i].unk18].unk0)
      continue;
    gE0061C[i].unk19 = 0;
    if ((g80B0D20[gE0061C[i].unk18].unk4->unk4 & 0x3ff) == (g80B0D20[gE0061C[i].unk18 + 1].unk4->unk4 & 0x3ff))
      gE0061C[i].unk18 = 0;
    else
      gE0061C[i].unk18++;
  }
}
extern u16 gOamBuffer[];

// Flame particles: 12 groups of 5 sprites. Groups with unk1D set use OAM
// entries 60 and up.
static void sub_801BE54 (void) {
  unsigned char i, j, index;
  u32 attr; // inline assignment keeps the constant grouped with the x term
  CpuFill16(0, gOamBuffer, 0x400);
  index = 0;
  for (i = 0; i < 12; i++)
    for (j = 0; j < 5; index++, j++) {
      if (gE0061C[i].unk1C && !gE0061C[i].unk1A) {
        if (gE0061C[i].unk1D) {
          *(u32 *)&gOamBuffer[(index + 60) * 4] = ((gE0061C[i].unk4[j].unk1 + gE0061C[i].unk2) & 0xFF)
              | (attr = (((gE0061C[i].unk4[j].unk0 + gE0061C[i].unk0) & 0x1FF) << 16) | 0xC0008400)
              | ((gE0061C[i].unk1E & 1) << 28);
          *(u32 *)&gOamBuffer[(index + 60) * 4 + 2] = g80B0D20[gE0061C[i].unk18].unk4->unk4;
        }
        else {
          *(u32 *)&gOamBuffer[index * 4] = ((gE0061C[i].unk4[j].unk1 + gE0061C[i].unk2) & 0xFF)
              | (attr = (((gE0061C[i].unk4[j].unk0 + gE0061C[i].unk0) & 0x1FF) << 16) | 0xC0008000)
              | ((gE0061C[i].unk1E & 1) << 28);
          *(u32 *)&gOamBuffer[index * 4 + 2] = g80B0D20[gE0061C[i].unk18].unk4->unk4;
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
static void sub_801BFB0 (unsigned char arg0) {
  unsigned short i, j;
  int x, y; // top-left of the first flame group
  u8 r;
  r = RandRangeU8(0, 3);
  SaveLfsrState(g8E00620[r]);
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
      gE0061C[i * 4 + j].unk0 = x + i * 40;
      if (y - j * 112 / 3 < 0)
        gE0061C[i * 4 + j].unk2 = y - (j * 112 / 3 - 256);
      else
        gE0061C[i * 4 + j].unk2 = y - j * 112 / 3;
      gE0061C[i * 4 + j].unk18 = 0;
      gE0061C[i * 4 + j].unk19 = 0;
      gE0061C[i * 4 + j].unk1B = 4;
      if (j == 0)
        gE0061C[i * 4 + j].unk1A += LfsrNextByte() % 4;
      else
        gE0061C[i * 4 + j].unk1A += gE0061C[i * 4 + j - 1].unk1A + LfsrNextByte() % 2 + 1;
      gE0061C[i * 4 + j].unk1C = 3;
      gE0061C[i * 4 + j].unk1D = 0;
      gE0061C[i * 4 + j].unk1E = LfsrNextByte() % 2;
    }
  for (i = 0; i < 12; i++)
    for (j = 0; j < 5; j++) {
      gE0061C[i].unk4[j].unk0 = 16 - LfsrNextByte() % 32;
      gE0061C[i].unk4[j].unk1 = 20 - LfsrNextByte() % 40;
    }
  RestoreLfsrState();
}
#undef LfsrNextByte

static void sub_801C1DC (unsigned char arg0) {
  CpuFill16(0, gSharedMem, 0x4314);
  if (!arg0)
    sub_801C2A0();
  else if (arg0 == 1)
    sub_801C218();
}
//destroy opponent card
static void sub_801C218 (void) {
  unsigned short r5 = 0, r4;
  sub_801BFB0(1); //display flames
  SetVBlankCallback(sub_801C368);
  WaitForVBlank();
  sub_801C3C0();
  r4 = 1;
  PlayMusic(SFX_ATTACK_EXPLOSION_2);
  do {
    if (!r5) {
      sub_801BD50(r4);
      sub_801BC88(1, r4);
      sub_801BE54();
      sub_801C334(r4);
    }
    SetVBlankCallback(sub_801C38C);
    WaitForVBlank();
    sub_801C3CC();
    r5++;
    if (r5 > 2) {
      r5 = 0;
      r4++;
    }
  } while (sub_801C328(r4, 1));
  SetVBlankCallback(sub_801C3AC);
  WaitForVBlank();
}
//destroy player card
static void sub_801C2A0 (void) {
  unsigned short r5 = 0, r4;
  sub_801BFB0(0);
  SetVBlankCallback(sub_801C368);
  WaitForVBlank();
  sub_801C3C0();
  r4 = 1;
  PlayMusic(SFX_ATTACK_EXPLOSION_2);
  do {
    // runs every 3 frames
    if (!r5) {
      sub_801BD50(r4);
      sub_801BC88(0, r4);
      sub_801BE54();
      sub_801C334(r4);
    }
    SetVBlankCallback(sub_801C39C);
    WaitForVBlank();
    sub_801C3D8();
    r5++;
    if (r5 > 2) {
      r5 = 0;
      r4++;
    }
  } while (sub_801C328(r4, 0));
  SetVBlankCallback(sub_801C3AC);
  WaitForVBlank();
}

static unsigned char sub_801C328 (unsigned arg0, unsigned unused) {
  unsigned char ret = 0;
  if (arg0 < 18)
    ret = 1;
  return ret;
}

static void sub_801C334 (unsigned arg0) {
  unsigned char r2 = g80B0D50[arg0 % 3];
  unsigned short temp = 16 - r2;
  unsigned char temp2 = r2;
  gBLDALPHA = (temp % 32) | (temp2 % 32) << 8; //TODO: use & instead?
}

static void sub_801C368 (void) {
  LoadOam();
  LoadPalettes();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_OBJ_ON;
}

static void sub_801C38C (void) {
  LoadOam();
  LoadBlendingRegs();
}

static void sub_801C39C (void) {
  LoadOam();
  LoadBlendingRegs();
}

static void sub_801C3AC (void) {
  REG_DISPCNT &= ~DISPCNT_OBJ_ON;
}

static void sub_801C3C0 (void) {
  LoadObjVRAM();
}

static void sub_801C3CC (void) {
  LoadPalettes();
}

static void sub_801C3D8 (void) {
  LoadPalettes();
}

static void sub_801C3E4 (unsigned char arg0) {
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
    if (i < g80B0D54[gE0081C->unk1].unk1) {
      gOamBuffer[i * 4] = ((struct OAMTemplate *)g80B0D54[gE0081C->unk1].unk4)[i].attr0;
      gOamBuffer[i * 4 + 1] = ((struct OAMTemplate *)g80B0D54[gE0081C->unk1].unk4)[i].attr1;
      gOamBuffer[i * 4 + 2] = ((struct OAMTemplate *)g80B0D54[gE0081C->unk1].unk4)[i].attr2;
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

// 228-byte retail region between sub_801C3E4 and sub_801C5C4 (was the
// .byte trailer of sub_801C3E4's old NAKED body); kept verbatim so the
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

static void sub_801C5C4 (void) {
  gE0081C->unk0++;
  if (gE0081C->unk0 < 2)
    return;
  gE0081C->unk0 = 0;
  gE0081C->unk1++;
  if (g80B0D54[gE0081C->unk1 - 1].unk4 == g80B0D54[gE0081C->unk1].unk4)
    gE0081C->unk1 = 0;
}

static void sub_801C610 (unsigned char arg0) {
  unsigned short i;
  CpuCopy16(g80B4894, gPaletteBuffer + 256, 32);
  CopySpriteTilesToObjCharBuffer(0, g80B1E94, 256);
  CopySpriteTilesToObjCharBuffer(1, g80B3E94, 80);
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  gBLDCNT = 0x2C10;
  gBLDALPHA = 0x80E;
  gBLDY = 0;
  gE0081C->unk0 = 0;
  gE0081C->unk1 = 0;
}

static void sub_801C6BC (unsigned char arg0) {
  sub_801C610(arg0);
  SetVBlankCallback(sub_801C734);
  WaitForVBlank();
  sub_801C7AC();
  PlayMusic(SFX_ATTACK_EXPLOSION_1);
  do {
    sub_801C3E4(arg0);
    SetVBlankCallback(sub_801C758);
    WaitForVBlank();
    sub_801C5C4();
  } while (sub_801C71C());
  sub_0801C730();
  SetVBlankCallback(sub_801C768);
  WaitForVBlank();
}

static unsigned char sub_801C71C (void) {
  return gE0081C->unk0 || gE0081C->unk1;
}

static void sub_0801C730 (void) {
}

static void sub_801C734 (void) {
  LoadOam();
  LoadPalettes();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_OBJ_ON;
}

static void sub_801C758 (void) {
  LoadOam();
  LoadBgOffsets();
}

static void sub_801C768 (void) {
  REG_DISPCNT &= ~DISPCNT_OBJ_ON;
  gBG2VOFS = 4;
  gBG2HOFS = 508;
  gBG3VOFS = 4;
  gBG3HOFS = 4;
  LoadBgOffsets();
}

static void sub_801C7AC (void) {
  LoadObjVRAM();
}

static void sub_801C7B8 (unsigned char arg0) {
  unsigned short i;
  sub_801C98C(arg0);
  SetVBlankCallback(sub_801CA70);
  WaitForVBlank();
  sub_801CA90();
  sub_801C870(arg0);
  SetVBlankCallback(sub_801CAA0);
  for (i = 0; i < 15; i++)
    WaitForVBlank();
  if (gE008B4->unk2 > gE008B4->unk4) {
    for (i = 0; i < 10000 && gE008B4->unk0 > gE008B4->unk4; i++) {
      sub_801CA50(); // subtracts 72 lifepoints every frame
      sub_801C870(arg0);
      SetVBlankCallback(sub_801CAA0);
      WaitForVBlank();
      if (i % 2 == 0)
        PlayMusic(SFX_LP_DROP_BLIP); // play sfx (individual blips) every 2 frames
    }
    for (i = 0; i < 30; i++)
      WaitForVBlank();
  }
  SetVBlankCallback(sub_801CAAC);
  WaitForVBlank();
}

static void sub_801C870 (unsigned char arg0) {
  unsigned short i;
  unsigned char temp;
  if (!arg0)
    arg0 = 4;
  else
    arg0 = 124;
  temp = 0x3C;
  ConvertU16ToDigitBuffer(gE008B4->unk0, DIGIT_FLAG_NONE);
  for (i = 0; i < 7; i++) {
    if (i < 2) {
      gOamBuffer[i * 4] = gE00880[i + 10]->oam->attr0 | temp;
      gOamBuffer[i * 4 + 1] = gE00880[i + 10]->oam->attr1 | arg0;
      gOamBuffer[i * 4 + 2] = gE00880[i + 10]->oam->attr2;
    }
    else if (gDigitBufferU16[i - 2] != 10) {
      gOamBuffer[i * 4] = gE00880[gDigitBufferU16[i - 2]]->oam->attr0 | temp;
      gOamBuffer[i * 4 + 1] = gE00880[gDigitBufferU16[i - 2]]->oam->attr1 | arg0;
      gOamBuffer[i * 4 + 2] = gE00880[gDigitBufferU16[i - 2]]->oam->attr2;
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

static void sub_801C98C (unsigned char arg0) {
  unsigned short i;
  CpuCopy32(g80B8954, gPaletteBuffer + 256, 32);
  CopySpriteTilesToObjCharBuffer(0, g80B6954, 256);
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  if (arg0 == 1) {
    gE008B4->unk0 = gUnk2023EA0.unk0[1].initialLifePoints; //currentLifePoints =?
    gE008B4->unk2 = gUnk2023EA0.unk0[1].initialLifePoints; //initialLifePoints =?
    gE008B4->unk4 = gUnk2023EA0.unk0[1].lifePointsAfterDamage;
  }
  else {
    gE008B4->unk0 = gUnk2023EA0.unk0[0].initialLifePoints;
    gE008B4->unk2 = gUnk2023EA0.unk0[0].initialLifePoints;
    gE008B4->unk4 = gUnk2023EA0.unk0[0].lifePointsAfterDamage;
  }
  gBLDCNT = 0;
  gBLDALPHA = 0;
  gBLDY = 0;
}

// subtracts 72 lifepoints
static void sub_801CA50 (void) {
  if (gE008B4->unk0 - gE008B4->unk4 > 72)
    gE008B4->unk0 -= 72;
  else
    gE008B4->unk0 = gE008B4->unk4;
}

static void sub_801CA70 (void) {
  LoadOam();
  LoadPalettes();
  REG_DISPCNT |= DISPCNT_OBJ_ON;
}

static void sub_801CA90 (void) {
  LoadObjVRAM();
  LoadBlendingRegs();
}

static void sub_801CAA0 (void) {
  LoadOam();
}

static void sub_801CAAC (void) {
  REG_DISPCNT &= ~DISPCNT_OBJ_ON;
}

static void sub_801CAC0 (void) {
  unsigned char i;
  if (!g8E00AA0->unk6)
    g8E00AA0->unk6++;
  else {
    g8E00AA0->unk6 = 0;
    g8E00AA0->unk7++;
  }
  g8E00AA0->unk8++;
  for (i = 0; i < 4; i++)
    gOamBuffer[i * 4 + 3] = g80B68D4[g8E00AA0->unk8][i];
}

static void sub_801CB24 (unsigned char arg0) {
  unsigned short i;
  if (!arg0) {
    g8E00AA0->unk0 = 0;
    g8E00AA0->unk4 = 4;
    g8E00AA0->unk2 = 508;
    g8E00AA0->unk5 = 12;
  }
  else {
    g8E00AA0->unk0 = 124;
    g8E00AA0->unk4 = 4;
    g8E00AA0->unk2 = 116;
    g8E00AA0->unk5 = 12;
  }
  g8E00AA0->unk6 = 0;
  g8E00AA0->unk7 = 0;
  g8E00AA0->unk8 = 0;
  CpuCopy16(g80B4894, gPaletteBuffer + 256, 32);
  CpuCopy16(g80B68B4, gPaletteBuffer + 256 + 16, 32);
  CopySpriteTilesToObjCharBuffer(0, g80B1E94, 256);
  CopySpriteTilesToObjCharBuffer(1, g80B3E94, 80);
  CopySpriteTilesToObjCharBuffer(2, g80B48B4, 256);
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  for (i = 0; i < 4; i++)
    gOamBuffer[i * 4 + 3] = g80B68D4[0][i];
  gBLDCNT = 0x2C10;
  gBLDALPHA = 0x80E;
  gBLDY = 0;
}

static void sub_801CC50 (void) {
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
    if (index < g80B0E44[g8E00AA0->unk7].unk1) {
      oamBytes = (unsigned char *)&gOamBuffer[index * 4];
      ((struct OAMTemplate *)oamBytes)->attr0 = ((struct OAMTemplate *)g80B0E44[g8E00AA0->unk7].unk4)[index].attr0;
      gOamBuffer[index * 4 + 1] = ((struct OAMTemplate *)g80B0E44[g8E00AA0->unk7].unk4)[index].attr1;
      gOamBuffer[index * 4 + 2] = ((struct OAMTemplate *)g80B0E44[g8E00AA0->unk7].unk4)[index].attr2;
      entry[0] += g8E00AA0->unk4;
      oamBits = (struct OamEntryBits *)entry;
      oamBits->attr1Low = oamBits->attr1Low + g8E00AA0->unk0;
      oamBits->attr0Size = 1;
      { oamBits->attr2Size = 1; }
    }
    else if (index == g80B0E44[g8E00AA0->unk7].unk1) {
      oamBits = (struct OamEntryBits *)entry;
      entry[0] = g8E00AA0->unk5;
      m = entry[1];
      m |= 3;
      m &= -13;
      m |= 4;
      m &= -17;
      m &= -33;
      m &= 0x3F;
      entry[1] = m;
      { int v = g8E00AA0->unk2; oamBits->attr1Low = v; }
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

static void sub_801CDEC (unsigned char arg0) {
  sub_801CB24(arg0);
  SetVBlankCallback(sub_801CE78);
  WaitForVBlank();
  sub_801CE6C();
  PlayMusic(SFX_ATTACK_SUCCESSFUL);
  do {
    sub_801CC50();
    SetVBlankCallback(sub_801CE9C);
    WaitForVBlank();
    sub_801CAC0();
  } while (sub_801CE44());
  sub_0801CE68();
  SetVBlankCallback(VBlankCbDisableObjects);
  WaitForVBlank();
}

static unsigned char sub_801CE44 (void) {
  if (!g80B0E44[g8E00AA0->unk7].unk0)
    return 0;
  return 1;
}

static void sub_0801CE68 (void) {
}

static void sub_801CE6C (void) {
  LoadObjVRAM();
}

static void sub_801CE78 (void) {
  LoadOam();
  LoadPalettes();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_OBJ_ON;
}

static void sub_801CE9C (void) {
  LoadOam();
}

static void VBlankCbDisableObjects (void) {
  REG_DISPCNT &= ~DISPCNT_OBJ_ON;
}
