#include "global.h"

extern const unsigned char gSceneTileset0[];
extern const unsigned char gSceneTileset1[];
extern const unsigned char gSceneTileset2[];
extern const unsigned char gSceneTileset3[];
extern const unsigned char gSceneTileset4[];
extern const unsigned char gSceneTileset5[];

extern const unsigned short gSceneTilemap0[];
extern const unsigned short gSceneTilemap1[];
extern const unsigned short gSceneTilemap2[];
extern const unsigned short gSceneTilemap3[];
extern const unsigned short gSceneTilemap4[];
extern const unsigned short gSceneTilemap5[];

extern const unsigned short gScenePalette0[];
extern const unsigned short gScenePalette1[];
extern const unsigned short gScenePalette2[];
extern const unsigned short gScenePalette3[];
extern const unsigned short gScenePalette4[];
extern const unsigned short gScenePalette5[];

//TODO: convert this into a 2d array somehow?
static CONST_DATA signed short gAnimTripleTable[] = {
  0, -46, 2,
  0, -41, 2,
  0, -36, 2,
  0, -34, 2,
  0, -32, 2,
  0, -30, 2,
  0, -28, 2,
  0, -26, 2,
  0, -25, 2,
  0, -24, 2,
  0, -23, 2,
  0, -22, 2,
  0, -21, 2,
  0, -20, 2,
  0, -19, 2,
  0, -18, 2,
  0, -17, 2,
  0, -16, 80,
  0, -15, 2,
  0, -14, 2,
  0, -13, 2,
  0, -12, 2,
  0, -11, 2,
  0, -10, 2,
  0, -9, 2,
  0, -8, 2,
  0, -7, 2,
  0, -6, 2,
  0, -4, 2,
  0, -2, 2,
  0, 0, 2,
  0, 2, 2,
  0, 4, 2,
  0, 9, 2,
  0, 14, 2,
  0, 0, -1
};
//same exact data ^
static CONST_DATA signed short gAnimTripleTableH[][3] = {
  0, -46, 2,
  0, -41, 2,
  0, -36, 2,
  0, -34, 2,
  0, -32, 2,
  0, -30, 2,
  0, -28, 2,
  0, -26, 2,
  0, -25, 2,
  0, -24, 2,
  0, -23, 2,
  0, -22, 2,
  0, -21, 2,
  0, -20, 2,
  0, -19, 2,
  0, -18, 2,
  0, -17, 2,
  0, -16, 80,
  0, -15, 2,
  0, -14, 2,
  0, -13, 2,
  0, -12, 2,
  0, -11, 2,
  0, -10, 2,
  0, -9, 2,
  0, -8, 2,
  0, -7, 2,
  0, -6, 2,
  0, -4, 2,
  0, -2, 2,
  0, 0, 2,
  0, 2, 2,
  0, 4, 2,
  0, 9, 2,
  0, 14, 2,
  0, 0, -1
};
//same exact data ^
static CONST_DATA signed short gAnimTripleTableG[][3] = {
  0, -46, 2,
  0, -41, 2,
  0, -36, 2,
  0, -34, 2,
  0, -32, 2,
  0, -30, 2,
  0, -28, 2,
  0, -26, 2,
  0, -25, 2,
  0, -24, 2,
  0, -23, 2,
  0, -22, 2,
  0, -21, 2,
  0, -20, 2,
  0, -19, 2,
  0, -18, 2,
  0, -17, 2,
  0, -16, 80,
  0, -15, 2,
  0, -14, 2,
  0, -13, 2,
  0, -12, 2,
  0, -11, 2,
  0, -10, 2,
  0, -9, 2,
  0, -8, 2,
  0, -7, 2,
  0, -6, 2,
  0, -4, 2,
  0, -2, 2,
  0, 0, 2,
  0, 2, 2,
  0, 4, 2,
  0, 9, 2,
  0, 14, 2,
  0, 0, -1
};

static CONST_DATA signed short gAnimTripleTableF[][3] = {
  {240, 0, 2},
  {120, 0, 2},
  {60, 0, 2},
  {30, 0, 2},
  {15, 0, 2},
  {8, 0, 2},
  {6, 0, 2},
  {4, 0, 2},
  {2, 0, 2},
  {1, 0, 2},
  {0, 0, 50},
  {-1, 0, 2},
  {-2, 0, 2},
  {-4, 0, 2},
  {-6, 0, 2},
  {-8, 0, 2},
  {-15, 0, 2},
  {-30, 0, 2},
  {-60, 0, 2},
  {-120, 0, 2},
  {-240, 0, 2},
  {0, 0, -1}
};

static CONST_DATA signed short gAnimTripleTableE[][3] = {
  {-240, 0, 2},
  {-120, 0, 2},
  {-60, 0, 2},
  {-30, 0, 2},
  {-15, 0, 2},
  {-8, 0, 2},
  {-6, 0, 2},
  {-4, 0, 2},
  {-2, 0, 2},
  {-1, 0, 2},
  {0, 0, 50},
  {1, 0, 2},
  {2, 0, 2},
  {4, 0, 2},
  {6, 0, 2},
  {8, 0, 2},
  {15, 0, 2},
  {30, 0, 2},
  {60, 0, 2},
  {120, 0, 2},
  {240, 0, 2},
  {0, 0, -1}
};

static CONST_DATA signed short gAnimTripleTableD[][3] = {
  {0, 0, 60},
  {0, 0, -1}
};

static CONST_DATA signed short gAnimTripleTableC[][3] = {
  {240, 0, 2},
  {120, 0, 2},
  {60, 0, 2},
  {30, 0, 2},
  {15, 0, 2},
  {8, 0, 2},
  {6, 0, 2},
  {4, 0, 2},
  {2, 0, 2},
  {1, 0, 2},
  {0, 0, 50},
  {-1, 0, 2},
  {-2, 0, 2},
  {-4, 0, 2},
  {-6, 0, 2},
  {-8, 0, 2},
  {-15, 0, 2},
  {-30, 0, 2},
  {-60, 0, 2},
  {-120, 0, 2},
  {-240, 0, 2},
  {0, 0, -1}
};

static CONST_DATA signed short gAnimTripleTableB[][3] = {
  {240, 0, 2},
  {120, 0, 2},
  {60, 0, 2},
  {30, 0, 2},
  {15, 0, 2},
  {8, 0, 2},
  {6, 0, 2},
  {4, 0, 2},
  {2, 0, 2},
  {1, 0, 2},
  {0, 0, 50},
  {-1, 0, 2},
  {-2, 0, 2},
  {-4, 0, 2},
  {-6, 0, 2},
  {-8, 0, 2},
  {-15, 0, 2},
  {-30, 0, 2},
  {-60, 0, 2},
  {-120, 0, 2},
  {-240, 0, 2},
  {-300, 0, 2},
  {0, 0, -1}
};

//TODO: use effect id enum
static CONST_DATA signed short (* CONST_DATA gEffectFrameSequence[])[3] = {
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  gAnimTripleTableH,
  (signed short(*)[3])gAnimTripleTable,
  gAnimTripleTableG,
  (signed short(*)[3])gAnimTripleTable,
  gAnimTripleTableF,
  (signed short(*)[3])gAnimTripleTable,
  gAnimTripleTableE,
  gAnimTripleTableD,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  gAnimTripleTableC,
  (signed short(*)[3])gAnimTripleTable,
  gAnimTripleTableB,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable,
  (signed short(*)[3])gAnimTripleTable
};

static CONST_DATA unsigned char gEffectParamTable[] = {0, 9, 18, 0, 0};
static CONST_DATA signed char gEffectBlendListA[] = {16, 16, 12, 9, 6, 3, 0, -1};
static CONST_DATA signed char gEffectBlendListB[] = {0, 2, 4, 6, 8, 10, 14, 16, -1};
static CONST_DATA signed char gPaletteIndexListF[] = {0, 2, 4, 6, 8, 10, 12, 14, 16, -1};
static CONST_DATA unsigned char gBlendListD[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 4, 6, 8, 10, 14, 16, 16};
static CONST_DATA unsigned char gDarkenIndexRamp[] = {0, 1, 2, 3, 4, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6};
static CONST_DATA unsigned char gBldAlphaTable[] = {
16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1,
0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13,
14, 15, 16, 16
};
static CONST_DATA signed char gPaletteIndexListE[] = {
16, 16, 16, 16, 16, 14, 14, 14, 14, 14, 10, 10, 10, 10, 10, 8,
8, 8, 8, 8, 6, 6, 6, 6, 6, 4, 4, 4, 4, 4, 2, 2,
2, 2, 2, 0, 0, 0, 0, 0, -1, 0
};
static CONST_DATA signed short gEffectTileFlags[] = {
-1, 336, -1, 335, -1, 337, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, 349, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1
};
static CONST_DATA signed char gEffectSwapFrameTable[] = {
-1, -1, -1, -1, -1, -1, -1, 14, 13, 14, -1, -1, 26, -1, 14, -1,
14, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 13, -1, 12, 14,
-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
};
static CONST_DATA unsigned char gEffectDarkenListA[] = {
0, 1, 2, 3, 4, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
6, 6, 6, 6, 6, 6
};
static CONST_DATA signed char gEffectDarkenListB[] = {
5, 4, 3, 2, 1, 0, -1, 0, 2, 4, 6, 8, 10, 12, 14, 16,
-1
};
static CONST_DATA signed char gEffectStepTable[] = {
2, 2, 1, 1, 0, 0, 0, 0, 0, 0, -1
};
static CONST_DATA signed char gEffectDarkenListD[] = {
0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
16, -1
};
static CONST_DATA signed char gEffectDarkenListC[] = {
16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1,
0, -1
};
static CONST_DATA signed char gEffectFlagList[] = {
1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0,
0, 0, 0, 0, 0, 1, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8,
9, 10, 11, 12, 13, 14, 15, 16, 16, 16, 16
};
static CONST_DATA signed char gPaletteIndexListD[] = {
0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
16, -1
};

static CONST_DATA signed char gPaletteIndexListC[] = {16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, -1, 0};



// Rex, Mako, Weevil unused graphics; (the other 3 were most likely meant to be Mai, Bonz, Espa)
static const unsigned char * CONST_DATA gSceneTilesets[] = { //tilesets
  gSceneTileset0,
  gSceneTileset1,
  gSceneTileset2,
  gSceneTileset3,
  gSceneTileset4,
  gSceneTileset5
};
static const unsigned short * CONST_DATA gSceneTilemaps[] = {//tilemaps
  gSceneTilemap0,
  gSceneTilemap1,
  gSceneTilemap2,
  gSceneTilemap3,
  gSceneTilemap4,
  gSceneTilemap5
};
static const unsigned short * CONST_DATA gScenePalettes[] = {//palettes
  gScenePalette0,
  gScenePalette1,
  gScenePalette2,
  gScenePalette3,
  gScenePalette4,
  gScenePalette5
};
static CONST_DATA unsigned char gTilesetOffsets[] = {//tileset cbb offset
  0,
  0,
  0,
  0,
  0,
  0
};
static CONST_DATA unsigned short gTilemapOffsets[] = {//tilemap sbb offset
  0x7C00,
  0x7C00,
  0x7C00,
  0x7C00,
  0x7C00,
  0x7C00
};
static CONST_DATA unsigned char gDarkenPaletteOffsets[] = {//palette offset
  16,
  16,
  16,
  16,
  16,
  16
};

//TODO: use effect id enum and effect type enum
extern CONST_DATA unsigned char gEffectTypeTable[];/* = {

};
*/

extern unsigned char* gEffectTileTable[];
extern unsigned short* gEffectPaletteTable[];


extern struct EffectFrame {
  unsigned char duration; //numFrames?
  unsigned char spriteCount; //numSprites?
  struct EffectOamEntry {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 attr3;
  } * sprites;
} ** gEffectFrameTable[];

struct GfxEffect {
  unsigned char effectId; //effectId; TODO: use enum
  unsigned char groupIndex;
  unsigned short xOffset;
  signed short yOffset;
  unsigned char mode:2;
};



void WaitMultipleVBlanks (int);
void WriteEffectFrameOam (struct GfxEffect* arg0, u32 arg1, u32 arg2);

extern unsigned char gSharedMem[];
extern struct OamData gOamBuffer[];

void ShiftEffectPaletteBands (u16 arg0) {
  unsigned char i, j;

  for (i = 23; i < 26; i++) {
    int temp = gEffectParamTable[i - 23] + 29;
    unsigned char offset = temp - arg0 % 29;

    if (offset >= 29)
      offset -= 29;
    for (j = 0; j < 16; j++)
      gPaletteBuffer[i * 16 + j] = 0;
    if (arg0 <= gEffectParamTable[i - 23])
      continue;
    for (j = 1; j < 16; j++) {
      if (offset + j > 14)
        if (offset + j < 31) {
          *(gPaletteBuffer - 14 + (i * 16 + offset + j)) = ((u16 *)gSharedMem)[i * 16 + j];
        }
    }
  }
}

inline u32 ComputeEffectSpriteScreenXInline (struct GfxEffect* arg0, u16 arg1) {
  u16 ret = 448;
  int temp = arg1 + arg0->xOffset;

  if (temp >= 448)
    ret = temp & 511;
  if (temp <= 240)
    ret = temp & 511;
  return ret;
}

inline u16 ComputeEffectSpriteScreenYInline (struct GfxEffect* arg0, s16 arg1) {
  u16 ret = 192;
  if (arg1 + arg0->yOffset >= 192)
    ret = arg1 + arg0->yOffset & 0xFF;
  if (arg1 + arg0->yOffset <= 160)
    ret = arg1 + arg0->yOffset & 0xFF;
  return ret;
}

inline void SavePaletteBufferToSharedMemory (void) {
  CpuCopy16(gPaletteBuffer, gSharedMem, 0x400);
}

inline void RestorePaletteBufferFromSharedMemory (void) {
  CpuCopy16(gSharedMem, gPaletteBuffer, 0x400);
}

inline void SaveOamBufferToSharedMemory (void) {
  CpuCopy16(gOamBuffer, gSharedMem + 0x400, 0x400);
}

inline void RestoreOamBufferFromSharedMemory (void) {
  CpuCopy16(gSharedMem + 0x400, gOamBuffer, 0x400);
}

inline void FadeEffectPaletteInFromWhite (void) {
  u32 i;
  for (i = 0; gEffectBlendListA[i] >= 0; i++) {
    RestorePaletteBufferFromSharedMemory();
    BlendPaletteRangeToWhite(gPaletteBuffer, 0, 0x1FF, gEffectBlendListA[i]);
    WaitForVBlank();
    LoadPalettes();
  }
}

inline void FadeBackgroundPaletteToWhiteForEffect (void) {
  u32 i;
  for (i = 0; gEffectBlendListB[i] >= 0; i++) {
    RestorePaletteBufferFromSharedMemory();
    BlendPaletteRangeToWhite(gPaletteBuffer, 0, 0x16F, gEffectBlendListB[i]);
    BlendPaletteRangeToWhite(gPaletteBuffer, 0x1C0, 0x1FF, gEffectBlendListB[i]);
    WaitForVBlank();
    LoadPalettes();
  }
}

inline void FadeInEffectAlphaBlend (u32 unsued, unsigned char arg0) {
  u32 i;
  for (i = 0; gPaletteIndexListF[i] >= 0; i++) {
    gBLDALPHA = gPaletteIndexListF[i] << 8 | 0x10;
    WaitForVBlank();
    LoadBlendingRegs();
    WaitMultipleVBlanks(arg0);
  }
}

inline void ClearEffectOamSlots1To81 (void) {
  unsigned char i;
  for (i = 1; i < 82; i++)
    HideOamSprite(gOamBuffer + i);
}

inline void ClearEffectOamSlots82To96 (void) {
  unsigned char i;
  for (i = 82; i < 97; i++)
    HideOamSprite(gOamBuffer + i);
}

inline void ClearAndUploadEffectOam (void) {
  ClearEffectOamSlots1To81();
  WaitForVBlank();
  LoadOam();
}

//sp  = arg1 * 2
//sp4 = r7 = arg2 * 8
//r8 = i
// WriteEffectFrameOam only matches when OAM is written as a halfword array inside a struct,
// with attr0 assigned inside the store and `next` set in both arms of the if.
struct OamBufferHalfwords { u16 h[512]; };

#define ELEM gEffectFrameTable[arg0->effectId][arg1][arg2]
#define OAM_H (((struct OamBufferHalfwords *)gOamBuffer)->h)
void WriteEffectFrameOam (struct GfxEffect* arg0, u32 arg1, u32 arg2) {
  int i, next;
  int attr0;

  for (i = 1; i <= 66; i++)
    HideOamSprite(gOamBuffer + i);
  for (i = 0; i < ELEM.spriteCount; i = next) {
    OAM_H[(ELEM.spriteCount - i) * 4] = ComputeEffectSpriteScreenYInline(arg0, ELEM.sprites[i].attr0 & 0xFF)
                                 | (attr0 = ELEM.sprites[i].attr0 & 0xFF00);
    if (arg0->mode != 1)
      next = i + 1;
    else {
      next = i + 1;
      OAM_H[(ELEM.spriteCount - next + 1) * 4] |= 0x400;
    }
    if (arg0->mode == 2 && i == ELEM.spriteCount - 1)
      OAM_H[4] |= 0x800;
    OAM_H[(ELEM.spriteCount - next + 1) * 4 + 1] = ComputeEffectSpriteScreenXInline(arg0, ELEM.sprites[i].attr1 & 0x1FF)
                                            | (ELEM.sprites[i].attr1 & 0xFE00);
    OAM_H[(ELEM.spriteCount - next + 1) * 4 + 2] = ELEM.sprites[i].attr2;
  }
}
#undef OAM_H
#undef ELEM

// overworld effect sprite tiles and pal (obtaining god cards etc.)
void LoadEffectTilesAndPalette (struct GfxEffect* arg0) {
  int i, j;
  unsigned char* src;
  unsigned char* dest;

  LZ77UnCompWram(gEffectTileTable[arg0->effectId], gSharedMem + 0x400);

  src = gSharedMem + 0x400;
  dest = gBgVram.cbb5;
  for (i = 0; i < 16; dest += 0x200, i++)
    for (j = 0; j < 512; j++)
      *dest++ = *src++;

  src = gSharedMem + 0x2400;
  dest = gBgVram.cbb5 + 0x200;
  for (i = 0; i < 12; dest += 0x200, i++)
    for (j = 0; j < 512; j++)
      *dest++ = *src++;

  CpuCopy16(gEffectPaletteTable[arg0->effectId], gPaletteBuffer + 0x170, 0xA0);
  if (CheckFlag(0xF3))
    ConvertPaletteRangeToTintedGrayscale(gPaletteBuffer, 0x170, 0x1BF);
  WaitForVBlank();
  LoadEffectCharblock5PalettesAndBlending(); // load tiles, palette and blending regs
}


// LoadEffectTilesAndPalette doesn't match if this function is put above it
inline void PlayEffectFrameSequence (struct GfxEffect* arg0, u32 arg1) {
  int i, j;
  for (i = 0; gEffectFrameTable[arg0->effectId][arg1][i].duration; i++) {
    WriteEffectFrameOam(arg0, arg1, i);
    for (j = 0; j < gEffectFrameTable[arg0->effectId][arg1][i].duration; j++) {
      WaitForVBlank();
      LoadOam();
    }
  }
}

inline void PlayAllEffectFrameGroups (struct GfxEffect* arg0) {
  int i;
  for (i = 0; gEffectFrameTable[arg0->effectId][i]; i++) {
    PlayEffectFrameSequence(arg0, i);
  }
}

inline void EnableEffectOamSemiTransparency (void) {
  int i;

  gOamBuffer[0].objMode = 1;
  // UB and BUG: array access out of bounds
  for (i = 112; i < 128; i++) {
    if (i > 127) break;
    gOamBuffer[i * 4].objMode = 1;
  }
}

inline void DisableEffectOamSemiTransparency (void) {
  int i;

  gOamBuffer[0].objMode = 0;
  // UB and BUG: array access out of bounds
  for (i = 112; i < 128; i++) {
    if (i > 127) break;
    gOamBuffer[i * 4].objMode = 0;
  }
}

// obtaining god card (glowing orb animation)
void PlayGodCardObtainingGlowingOrbEffect (struct GfxEffect* arg0) {
  int i, j, k;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 1;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0); //load effect gfx (tiles, palette, blending reg)
  SavePaletteBufferToSharedMemory(); //copy palette buffer to shared memory
  for (i = 0; gEffectFrameTable[arg0->effectId][i]; i++) {
    for (j = 0; gEffectFrameTable[arg0->effectId][i][j].duration; j++) {
      WriteEffectFrameOam(arg0, i, j);
      RestorePaletteBufferFromSharedMemory(); //copy shared memory to palette buffer
      DarkenPaletteRange(gPaletteBuffer, 0, 0x16F, gDarkenIndexRamp[j]);
      DarkenPaletteRange(gPaletteBuffer, 0x1C0, 0x1FF, gDarkenIndexRamp[j]);
      BlendPaletteRangeToWhite(gPaletteBuffer, 0, 0x1FF, gBlendListD[j]);
      for (k = 0; k < gEffectFrameTable[arg0->effectId][i][j].duration; k++) {
        WaitForVBlank();
        LoadOam();
        LoadPalettes();
      }
    }
  }
  ClearAndUploadEffectOam();
}
//big god monster appearance
void PlayBigGodMonsterAppearanceEffect (struct GfxEffect* arg0) {
  int i, k;

  arg0->mode = 1;
  gBLDCNT = 0x2F00;
  gBLDALPHA = gBldAlphaTable[0] << 8 | 0x10;
  LoadEffectTilesAndPalette(arg0);
  i = 0;
  if (gEffectTileFlags[arg0->effectId] != -1)
    PlayMusic(gEffectTileFlags[arg0->effectId]);
  for (; gAnimTripleTable[i + 2] != - 1; i += 3) {
    arg0->xOffset = gAnimTripleTable[i];
    arg0->yOffset = gAnimTripleTable[i + 1];
    PlayEffectFrameSequence(arg0, arg0->groupIndex);
    gBLDALPHA = gBldAlphaTable[i / 3] << 8 | 0x10;
    for (k = gAnimTripleTable[i + 2]; k > 0; k--) {
      WaitForVBlank();
      LoadBlendingRegs();
    }
  }
  ClearAndUploadEffectOam();

  for (i = 0; gPaletteIndexListE[i] >= 0; i++) {
    RestorePaletteBufferFromSharedMemory();
    BlendPaletteRangeToWhite(gPaletteBuffer, 0, 0x1FF, gPaletteIndexListE[i]);
    WaitForVBlank();
    LoadPalettes();
  }
}

void PlayHorizontallySlidingFullArtEffect (struct GfxEffect* arg0) {
  int i, j;

  arg0->mode = 0;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0);
  for (i = 0; gEffectFrameSequence[arg0->effectId][i][2] != - 1; i++) {
    arg0->xOffset = gEffectFrameSequence[arg0->effectId][i][0];
    arg0->yOffset = gEffectFrameSequence[arg0->effectId][i][1];
    PlayAllEffectFrameGroups(arg0);
    if (gEffectSwapFrameTable[arg0->effectId] == i)
      PlayMusic(MUSIC_334);
    for (j = gEffectFrameSequence[arg0->effectId][i][2]; j > 0; j--)
      WaitForVBlank();
  }
}

void DisplayStaticEffectSpritesOnce (struct GfxEffect* arg0) {
  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 0;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0);
  PlayAllEffectFrameGroups(arg0);
}

void PlayVerticalSlideEffectFrames (struct GfxEffect* arg0) {
  int i, j;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 0;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0);
  for (i = 0; gEffectFrameTable[arg0->effectId][arg0->groupIndex][i].duration; i++) {
    ClearEffectOamSlots1To81();
    WriteEffectFrameOam(arg0, arg0->groupIndex, i);
    if (gEffectSwapFrameTable[arg0->effectId] == i)
      PlayMusic(MUSIC_334);
    for (j = 0; j < gEffectFrameTable[arg0->effectId][arg0->groupIndex][i].duration; j++) {
      WaitForVBlank();
      LoadOam();
    }
  }
  ClearAndUploadEffectOam();
}

void PlayMonsterAttackEffect (struct GfxEffect* arg0) {
  int i, j;
  unsigned char ii;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 0;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0);
  SavePaletteBufferToSharedMemory();
  for (i = 0; gEffectFrameTable[arg0->effectId][arg0->groupIndex][i].duration; i++) {
    WriteEffectFrameOam(arg0, arg0->groupIndex, i);
    if (gEffectSwapFrameTable[arg0->effectId] == i)
      PlayMusic(MUSIC_334);
    if (gEffectDarkenListA[i] < 6) {
      RestorePaletteBufferFromSharedMemory();
      DarkenPaletteRange(gPaletteBuffer, 0, 0x16F, gEffectDarkenListA[i]);
      DarkenPaletteRange(gPaletteBuffer, 0x1C0, 0x1FF, gEffectDarkenListA[i]);
    }
    WaitForVBlank();
    LoadOam();
    LoadPalettes();
    j = 1;
    while (gEffectFrameTable[arg0->effectId][arg0->groupIndex][i].duration > j++)
      WaitForVBlank();
  }
  for (i = 0; gEffectDarkenListB[i] >= 0; i++) {
    RestorePaletteBufferFromSharedMemory();
    DarkenPaletteRange(gPaletteBuffer, 0, 0x16F, gEffectDarkenListB[i]);
    DarkenPaletteRange(gPaletteBuffer, 0x1C0, 0x1FF, gEffectDarkenListB[i]);
    WaitForVBlank();
    LoadPalettes();
  }
  ClearAndUploadEffectOam();
}

void PlayBlueEyesUltimateFusionEffect (struct GfxEffect* arg0) {
  int i, j, k;
  int sb;
  unsigned char ii;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 0;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0);
  SavePaletteBufferToSharedMemory();
  sb = 0;
  for (i = 0; gEffectFrameTable[arg0->effectId][i]; i++) {
    for (j = 0; gEffectFrameTable[arg0->effectId][i][j].duration; j++) {
      WriteEffectFrameOam(arg0, i, j);
      for (k = 0; k < gEffectFrameTable[arg0->effectId][i][j].duration; k++) {
        RestorePaletteBufferFromSharedMemory();
        if (j > 9) {
          sb += 2;
          if (sb > 16)
            sb = 16;
          BlendPaletteRangeToWhite(gPaletteBuffer, 0, 0x1FF, sb);
        }
        WaitForVBlank();
        LoadOam();
        LoadPalettes();
      }
    }
  }
  ClearAndUploadEffectOam();
  FadeEffectPaletteInFromWhite();
}

void PlayExplosionEffect (struct GfxEffect* arg0) {
  int i, j, k;
  int sl;
  unsigned char ii;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 0;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0);
  SavePaletteBufferToSharedMemory();

  for (i = 0, sl = 0; gEffectFrameTable[arg0->effectId][i]; i++) {
    for (j = 0; gEffectFrameTable[arg0->effectId][i][j].duration; j++) {
      WriteEffectFrameOam(arg0, i, j);
      RestorePaletteBufferFromSharedMemory();
      DarkenPaletteRange(gPaletteBuffer, 0, 0x16F, gEffectDarkenListA[j]);
      DarkenPaletteRange(gPaletteBuffer, 0x1C0, 0x1FF, gEffectDarkenListA[j]);
      if (j > 10) {
        sl += 3;
        if (sl > 16)
          sl = 16;
        BlendPaletteRangeToWhite(gPaletteBuffer, 0, 0x1FF, sl);
      }
      for (k = 0; k < gEffectFrameTable[arg0->effectId][i][j].duration; k++) {
        WaitForVBlank();
        LoadOam();
        LoadPalettes();
      }
    }
  }
  ClearAndUploadEffectOam();
  FadeEffectPaletteInFromWhite();
}

void PlayReshefPossessionEffect (struct GfxEffect* arg0) {
  int i, r5, r4;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 2;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0);
  SavePaletteBufferToSharedMemory();
  SaveOamBufferToSharedMemory();
  ClearEffectOamSlots82To96();
  WaitForVBlank();
  LoadOam();
  for (i = 0; gEffectDarkenListD[i] >= 0; i++) {
    DarkenPaletteRange(gPaletteBuffer, 1, 0x19F, gEffectDarkenListD[i]);
    DarkenPaletteRange(gPaletteBuffer, 0x1C0, 0x1FF, gEffectDarkenListD[i]);
    gPaletteBuffer[0] = 0xFFFF;
    WaitForVBlank();
    LoadPalettes();
  }
  REG_WINOUT = 0x3F;
  REG_DISPCNT = DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON | DISPCNT_OBJWIN_ON;
  WriteEffectFrameOam(arg0, 0, 0);
  WaitForVBlank();
  LoadOam();
  for (i = 0; gEffectFrameTable[arg0->effectId][i]; i++) {
    for (r5 = 0; gEffectStepTable[r5 / 29] >= 0; r5++) {
      ShiftEffectPaletteBands(r5);
      for (r4 = 0; r4 <= gEffectStepTable[r5 / 29]; r4++) {
        WaitForVBlank();
        LoadPalettes();
        LoadOam();
      }
    }
  }
  RestoreOamBufferFromSharedMemory();
  ClearAndUploadEffectOam();
  REG_DISPCNT = DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
  for (i = 0; gEffectDarkenListC[i] >= 0; i++) {
    RestorePaletteBufferFromSharedMemory();
    DarkenPaletteRange(gPaletteBuffer, 0, 0x16F, gEffectDarkenListC[i]);
    DarkenPaletteRange(gPaletteBuffer, 0x1C0, 0x1FF, gEffectDarkenListC[i]);
    WaitForVBlank();
    LoadPalettes();
  }
}

void PlaySliferAttackEffect (struct GfxEffect* arg0) {
  int i, j, k;
  unsigned char jj;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 0;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0);
  SavePaletteBufferToSharedMemory();
  for (i = 0; gEffectFrameTable[arg0->effectId][i]; i++) {
    for (j = 0; gEffectFrameTable[arg0->effectId][i][j].duration; j++) {
      WriteEffectFrameOam(arg0, i, j);
      RestorePaletteBufferFromSharedMemory();
      DarkenPaletteRange(gPaletteBuffer, 0, 0x13F, gEffectDarkenListA[j]);
      DarkenPaletteRange(gPaletteBuffer, 0x150, 0x16F, gEffectDarkenListA[j]);
      DarkenPaletteRange(gPaletteBuffer, 0x1C0, 0x1FF, gEffectDarkenListA[j]);
      for (k = 0; k < gEffectFrameTable[arg0->effectId][i][j].duration; k++) {
        WaitForVBlank();
        LoadOam();
        LoadPalettes();
      }
    }
  }
  for (i = 0; gEffectDarkenListB[i] >= 0; i++) {
    RestorePaletteBufferFromSharedMemory();
    DarkenPaletteRange(gPaletteBuffer, 0, 0x13F, gEffectDarkenListB[i]);
    DarkenPaletteRange(gPaletteBuffer, 0x150, 0x16F, gEffectDarkenListB[i]);
    DarkenPaletteRange(gPaletteBuffer, 0x1C0, 0x1FF, gEffectDarkenListB[i]);
    WaitForVBlank();
    LoadPalettes();
  }
  ClearAndUploadEffectOam();
}

void PlayGodsAttackReshefWhiteFadeEffect (struct GfxEffect* arg0) {
  int sb;
  int i, j, k;
  unsigned char jj;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 0;
  gBLDCNT = 0;
  LoadEffectTilesAndPalette(arg0);
  SavePaletteBufferToSharedMemory();
  sb = 0;
  for (i = 0; gEffectFrameTable[arg0->effectId][i]; i++) {
    for (j = 0; gEffectFrameTable[arg0->effectId][i][j].duration; j++) {
      WriteEffectFrameOam(arg0, i, j);
      for (k = 0; k < gEffectFrameTable[arg0->effectId][i][j].duration; k++) {
        RestorePaletteBufferFromSharedMemory();
        if (j > 3) {
          sb++;
          if (sb > 16)
            sb = 16;
          BlendPaletteRangeToWhite(gPaletteBuffer, 0, 0x1FF, sb);
        }
        WaitForVBlank();
        LoadOam();
        LoadPalettes();
      }
    }
  }
  ClearAndUploadEffectOam();
}

void PlaySparkleFloatsUpEffect (struct GfxEffect* arg0) {
  int r8;
  int i, j, k;
  unsigned char jj;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 0;
  gBLDCNT = 0xBF;
  gBLDY = 0;
  LoadEffectTilesAndPalette(arg0);
  SavePaletteBufferToSharedMemory();
  r8 = 0;
  for (j = 0; gEffectFrameTable[arg0->effectId][arg0->groupIndex][j].duration; j++) {
    WriteEffectFrameOam(arg0, arg0->groupIndex, j);
    for (k = 0; k < gEffectFrameTable[arg0->effectId][arg0->groupIndex][j].duration; k++) {
      gBLDY = 0;
      if (k == 0 && gEffectFlagList[j] == 1) {
        gBLDY = 8;
        WaitForVBlank();
        LoadBlendingRegs();
        LoadOam();
        LoadPalettes();
        RestorePaletteBufferFromSharedMemory();
        DarkenPaletteRange(gPaletteBuffer, 0, 0x16F, gEffectDarkenListA[j]);
        DarkenPaletteRange(gPaletteBuffer, 0x1C0, 0x1FF, gEffectDarkenListA[j]);
      }
      else if (gEffectFlagList[j] > 2) {
        r8 += 2;
        if (r8 > 16)
          r8 = 16;
        gBLDY = r8;
        WaitForVBlank();
        LoadBlendingRegs();
        LoadOam();
        LoadPalettes();
      }
      else {
        WaitForVBlank();
        LoadBlendingRegs();
        LoadOam();
        LoadPalettes();
      }
    }
  }
  ClearAndUploadEffectOam();
  for (j = 0; gEffectBlendListA[j] >= 0; j++) {
    RestorePaletteBufferFromSharedMemory();
    BlendPaletteRangeToWhite(gPaletteBuffer, 0, 0x1FF, gEffectBlendListA[j]);
    WaitForVBlank();
    LoadPalettes();
  }
}

void PlayUnusedDuelistArtSlideshow (struct GfxEffect* arg0) {
  int i;
  unsigned char jj;

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 0;
  gBLDCNT = 0;
  SavePaletteBufferToSharedMemory();

  for (i = 0; gPaletteIndexListD[i] >= 0; i++) {
    RestorePaletteBufferFromSharedMemory();
    DarkenPaletteRange(gPaletteBuffer, 0, 0x1FF, gPaletteIndexListD[i]);
    WaitForVBlank();
    LoadPalettes();
  }
  for (i = 0; i < 6; i++) {
    LZ77UnCompWram(gSceneTilesets[i], gBgVram.cbb0 + gTilesetOffsets[i]);
    CpuCopy16(gSceneTilemaps[i], gBgVram.cbb0 + gTilemapOffsets[i] * 2, 0x800); /*use u16 ptr arithmetic instead*/
    CpuCopy16(gScenePalettes[i], gPaletteBuffer + gDarkenPaletteOffsets[i], 0x1E0);
    WaitForVBlank();
    UploadOverworldGraphicsBuffers();
    WaitMultipleVBlanks(0x80);
  }
  for (i = 0; gPaletteIndexListC[i] >= 0; i++) {
    RestorePaletteBufferFromSharedMemory();
    DarkenPaletteRange(gPaletteBuffer, 0, 0x1FF, gPaletteIndexListC[i]);
    WaitForVBlank();
    LoadPalettes();
  }
}

void FadeBackgroundToWhiteAndPlayEffectFrame (struct GfxEffect* arg0) {
  ClearAndUploadEffectOam();

  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 1;
  gBLDCNT = 0x2F00;
  gBLDALPHA = 0x10;
  LoadEffectTilesAndPalette(arg0);
  SavePaletteBufferToSharedMemory();
  FadeBackgroundPaletteToWhiteForEffect();

  WriteEffectFrameOam(arg0, arg0->groupIndex, 0);
  WaitForVBlank();
  LoadOam();
  WaitMultipleVBlanks(8);
  FadeInEffectAlphaBlend(0, 0);
  ClearAndUploadEffectOam();
}

void PlayRaTransformToPhoenixEffectFrame (struct GfxEffect* arg0) {
  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 1;
  gBLDCNT = 0x2F00;
  gBLDALPHA = 0x10;
  LoadEffectTilesAndPalette(arg0);
  WriteEffectFrameOam(arg0, arg0->groupIndex, 0);
  WaitForVBlank();
  LoadOam();
  WaitMultipleVBlanks(8);
  FadeInEffectAlphaBlend(0, 0);
  ClearAndUploadEffectOam();
}

void PlayEffectFrameWithSlowBlendFade (struct GfxEffect* arg0) {
  arg0->xOffset = 0;
  arg0->yOffset = 0;
  arg0->mode = 1;
  gBLDCNT = 0x2F00;
  gBLDALPHA = 0x10;
  LoadEffectTilesAndPalette(arg0);
  WriteEffectFrameOam(arg0, arg0->groupIndex, 0);
  WaitForVBlank();
  LoadOam();
  WaitMultipleVBlanks(32);
  FadeInEffectAlphaBlend(0, 1);
  ClearAndUploadEffectOam();
  FadeEffectPaletteInFromWhite();
}

void RunScriptGfxEffect (struct ScriptCtx* scriptCtx, unsigned char effect) {
  struct GfxEffect localEffect;
  localEffect.effectId = effect;
  switch (gEffectTypeTable[localEffect.effectId]) { //effect type?
    case 1: // obtaining/reviving/unlocking god card (glowing orb animation + big god monster appearance)
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      PlayGodCardObtainingGlowingOrbEffect(&localEffect); //glowing orb animation
      localEffect.effectId = effect + 1; // (advance to second scene?)
      localEffect.groupIndex = 0;
      PlayBigGodMonsterAppearanceEffect(&localEffect); //big god monster appearance
      break;
    case 2: // mokuba helicopter?
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      DisplayStaticEffectSpritesOnce(&localEffect);
      break;
    case 3: //slide horizontally?
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      PlayHorizontallySlidingFullArtEffect(&localEffect);
      break;
    case 4: //slide vertically?
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      localEffect.groupIndex = 0;
      PlayVerticalSlideEffectFrames(&localEffect);
      break;
    case 5: //monster attack?
      scriptCtx->portraitShown = 0;
      localEffect.groupIndex = 0;
      HidePortraitWindow(scriptCtx);
      PlayMonsterAttackEffect(&localEffect);
      break;
    case 6:
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      PlaySliferAttackEffect(&localEffect);
      break;
    case 7:
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      PlayReshefPossessionEffect(&localEffect);
      break;
    case 8:
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      PlayExplosionEffect(&localEffect);
      break;
    case 9:
      scriptCtx->portraitShown = 0;
      localEffect.groupIndex = 0;
      HidePortraitWindow(scriptCtx);
      PlaySparkleFloatsUpEffect(&localEffect);
      break;
    case 10:
      scriptCtx->portraitShown = 0;
      localEffect.effectId = 4;
      HidePortraitWindow(scriptCtx);
      PlayGodCardObtainingGlowingOrbEffect(&localEffect);
      localEffect.effectId = 41;
      localEffect.groupIndex = 0;
      PlayBigGodMonsterAppearanceEffect(&localEffect);
      break;
    case 11: //fusion
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      PlayBlueEyesUltimateFusionEffect(&localEffect);
      break;
    case 12:
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      PlayGodsAttackReshefWhiteFadeEffect(&localEffect);
      break;
    case 13:
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      PlayUnusedDuelistArtSlideshow(&localEffect);
      break;
    case 14: // exodia attack
      scriptCtx->portraitShown = 0;
      localEffect.groupIndex = 1;
      HidePortraitWindow(scriptCtx);
      PlayMonsterAttackEffect(&localEffect);
      break;
    case 15:
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      localEffect.groupIndex = 1;
      FadeBackgroundToWhiteAndPlayEffectFrame(&localEffect);
      localEffect.effectId = 45;
      localEffect.groupIndex = 0;
      PlayRaTransformToPhoenixEffectFrame(&localEffect);
      localEffect.effectId = 46;
      localEffect.groupIndex = 1;
      PlayEffectFrameWithSlowBlendFade(&localEffect);
      break;
    case 16:
      scriptCtx->portraitShown = 0;
      localEffect.groupIndex = 2;
      HidePortraitWindow(scriptCtx);
      PlayMonsterAttackEffect(&localEffect);
      break;
    case 17:
      scriptCtx->portraitShown = 0;
      HidePortraitWindow(scriptCtx);
      localEffect.groupIndex = 1;
      FadeBackgroundToWhiteAndPlayEffectFrame(&localEffect);
      localEffect.effectId = 22;
      localEffect.groupIndex = 0;
      PlayEffectFrameWithSlowBlendFade(&localEffect);
      break;
  }
}

