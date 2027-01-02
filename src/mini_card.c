#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "ui_mods.h"
#include "expanded_card_hand.h"
extern const unsigned char gFacedownCardTiles[]; //facedown card tiles
extern const unsigned char gCardLockIconTile[]; //card lock tile (E symbol)
extern const unsigned char gMiniCardPalette[]; //mini-card palette
extern const unsigned char gTributeTileGfx[][64]; //numTribute tiles
extern const unsigned char gFaceDownIconTile[]; //face down icon (R symbol)
extern const unsigned char gDigitTileGfxB[][64];
extern const unsigned char gAtkDigitTileGfx[]; 
extern const unsigned char gDigitTileGfxAlt[][64];
extern const unsigned char gDigitTileGfx[][64];
extern const unsigned char gStageDigitTiles[]; //stage digits?
extern const unsigned char gMinusSignTile[]; //minus sign (combine with digits?)

extern unsigned char* gMiniIconAttributeTiles[]; //attribute mini-icons
extern u16 gMiniCardTileOffsets[];
extern s16 gSpriteOffsetTable5[][5];
extern s16 gBg2OffsetTable[];
extern unsigned char* gCardBorderTilePtrs[]; // card-border tile pointers (index is card color)
extern unsigned char* gCardGfxPtrTable[];


extern struct O {unsigned long a; unsigned short b;} gOamBuffer[];

static void SetMiniCardOamOrientationBits (struct O*, unsigned char, unsigned char);
void CopyMiniCardLockTile (unsigned char*);
static void CopyMiniCardStageDigitTile (unsigned char*, signed char);
void CopyMiniCardFaceDownIconTile (unsigned char*);
static void CopyFieldMiniCardRitualTributesTile (unsigned char*, unsigned short);

extern unsigned char gSharedMem[];


static void DrawAllFieldMiniCards (void) {
  unsigned char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gFixedZones[0][i]->isFaceUp)
      CopyMiniCardTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i] * 32, gFixedZones[0][i]->id);
    else
      CopyFaceDownCardTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i] * 32);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gFixedZones[1][i]->isFaceUp) {
      CopyMiniCardTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 5] * 32, gFixedZones[1][i]->id);
      CopyFieldMiniCardNumTributesTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 5] * 32, gFixedZones[1][i]->id);
      CopyFieldMiniCardAttributeIconTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 5] * 32, gFixedZones[1][i]->id);
      CopyMiniCardStageDigitTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 5] * 32, GetFinalStage(gFixedZones[1][i]));
      CopyMiniCardAtkOverlayTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 5] * 32, gFixedZones[1][i]);
      CopyMiniCardDefOverlayTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 5] * 32, gFixedZones[1][i]);
    }
    else
      CopyFaceDownCardTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 5] * 32);
    if (gFixedZones[1][i]->isLocked)
      CopyMiniCardLockTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 5] * 32);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    CopyMiniCardTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 10] * 32, gFixedZones[2][i]->id);
    if (gFixedZones[2][i]->isLocked)
      CopyMiniCardLockTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 10] * 32);
    CopyFieldMiniCardAttributeIconTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 10] * 32, gFixedZones[2][i]->id);
    CopyFieldMiniCardNumTributesTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 10] * 32, gFixedZones[2][i]->id);
    CopyMiniCardStageDigitTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 10] * 32, GetFinalStage(gFixedZones[2][i]));
    CopyMiniCardAtkOverlayTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 10] * 32, gFixedZones[2][i]);
    CopyMiniCardDefOverlayTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 10] * 32, gFixedZones[2][i]);
    if (!gFixedZones[2][i]->isFaceUp)
      CopyMiniCardFaceDownIconTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 10] * 32);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    CopyMiniCardTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 15] * 32, gFixedZones[3][i]->id);
    CopyFieldMiniCardRitualTributesTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 15] * 32, gFixedZones[3][i]->id);
    if (!gFixedZones[3][i]->isFaceUp)
      CopyMiniCardFaceDownIconTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 15] * 32);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    CopyMiniCardTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 20] * 32, gFixedZones[4][i]->id);
    CopyFieldMiniCardAttributeIconTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 20] * 32, gFixedZones[4][i]->id);
    CopyFieldMiniCardNumTributesTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 20] * 32, gFixedZones[4][i]->id);
#if MOD_EXPANDED_CARD_HAND
    if (!ExpandedHand_ShouldHideHandAtkDef(DUEL_PLAYER)) {
#endif
    CopyMiniCardAtkOverlayTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 20] * 32, gFixedZones[4][i]);
    CopyMiniCardDefOverlayTiles(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 20] * 32, gFixedZones[4][i]);
#if MOD_EXPANDED_CARD_HAND
    }
#endif
    if (gFixedZones[4][i]->isLocked)
      CopyMiniCardLockTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 20] * 32);
    if (!gFixedZones[4][i]->isFaceUp)
      CopyMiniCardFaceDownIconTile(gBgVram.cbb0 + 0x10000 + gMiniCardTileOffsets[i + 20] * 32);
  }
}
//24x24 pixels
/*
static void CopyMiniCardArtIntoStridedBorderTiles (unsigned char* dest, unsigned char* r7, unsigned char* src) {
  unsigned i, j, r8 = 0, ip;
  unsigned char* r4;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i < 6; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    r4 = r7 + i * 8 + r8;
    for (j = 0; j < 4; j++) {
      *dest = *r4;
      dest++;
      src++;
      r4++;
    }
  }

  ip = 0;
  r8 = 64;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i < 6; i++) {
    r4 = r7 + i * 8 + ip + 4;
    for (j = 4; j < 8; j++) {
      *dest = *r4;
      dest++;
      src++;
      r4++;
    }
    r4 = r7 + i * 8 + r8;
    for (j = 0; j < 4; j++) {
      *dest = *r4;
      dest++;
      src++;
      r4++;
    }
  }

  ip = 64;
  r8 = 128;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i < 6; i++) {
    r4 = r7 + i * 8 + ip + 4;
    for (j = 4; j < 8; j++) {
      *dest = *r4;
      dest++;
      src++;
      r4++;
    }
    r4 = r7 + i * 8 + r8;
    for (j = 0; j < 4; j++) {
      *dest = *r4;
      dest++;
      src++;
      r4++;
    }
  }
}*/

void CopyMiniCardArtIntoStridedBorderTiles (unsigned char* dest, unsigned char* art, unsigned char* src) {
  unsigned i, j, b0 = 0, b1, b2, a, o1, o2, o1b, o2b;
  unsigned char *q0, *q1, *q2, *q3, *q4, *q5, *q6, *q7, *q8, *q9, *q10, *q11, *q12, *q13, *q14, *q15, *q16, *q17, *q18, *q19, *q20, *q21, *q22, *q23, *q24, *q25, *q26, *q27, *q28, *q29;
  unsigned t0, t1, t2, t3, t4, t5, t6, t7;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  a = 0;
  b0 = 0x40;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  a = 0x40;
  b0 = 0x80;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  a = 0x80;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  dest += 0x300;
  i = 6;
  o1 = 0x30;
  for (; i <= 7; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[o1 + j];
      dest++;
      src++;
    }
    o1 = o1 + j - j;
    o1 += 8;
  }
  i = 0;
  o1b = 0xc0;
  for (; i <= 5; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[o1b + j];
      dest++;
      src++;
    }
    o1b = o1b + j - j;
    o1b += 8;
  }
  b0 = 0x40;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q0 = art + b0 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q0;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  b0 = 0x100;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      q1 = art + 0xc0 + i * 8 + 4+ j - 4;
      *dest = *q1;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  b1 = 0x80;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q2 = art + 0x40 + i * 8 + 4+ j - 4;
      *dest = *q2;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b1 + j];
      dest++;
      src++;
    }
  }
  b1 = 0x140;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      q3 = art + b1 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q3;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b1 + j];
      dest++;
      src++;
    }
  }
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q4 = art + 0x80 + i * 8 + 4+ j - 4;
      *dest = *q4;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[0x140 + i * 8 + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  dest += 0x300;
  i = 6;
  o2 = 0xf0;
  for (; i <= 7; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[o2 + j];
      dest++;
      src++;
    }
    o2 = o2 + j - j;
    o2 += 8;
  }
  i = 0;
  o2b = 0x180;
  for (; i <= 5; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[o2b + j];
      dest++;
      src++;
    }
    o2b = o2b + j - j;
    o2b += 8;
  }
  b1 = 0x100;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q5 = art + 0xc0 + i * 8 + 4+ j - 4;
      *dest = *q5;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b1 + j];
      dest++;
      src++;
    }
  }
  b1 = 0x1c0;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      q6 = art + b1 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q6;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b1 + j];
      dest++;
      src++;
    }
  }
  b2 = 0x140;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q7 = art + b2 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q7;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  b2 = 0x200;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      q8 = art + b2 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q8;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[0x140 + i * 8 + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[0x200 + i * 8 + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  dest += 0x300;
  b2 = 0x180;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  for (j = 0; j < 48; j++)
    *dest++ = *src++;
  a = 0x180;
  b2 = 0x1c0;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  for (j = 0; j < 48; j++)
    *dest++ = *src++;
  a = 0x1c0;
  b2 = 0x200;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  for (j = 0; j < 48; j++)
    *dest++ = *src++;
  a = 0x200;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  for (j = 0; j < 48; j++)
    *dest++ = *src++;
}


static void CopyShopCardBorderTiles (unsigned char* dest, unsigned char* art, unsigned char* src) {
  unsigned i, j, b0 = 0, b1, b2, a, o1, o2, o1b, o2b;
  unsigned char *q0, *q1, *q2, *q3, *q4, *q5, *q6, *q7, *q8, *q9, *q10, *q11, *q12, *q13, *q14, *q15, *q16, *q17, *q18, *q19, *q20, *q21, *q22, *q23, *q24, *q25, *q26, *q27, *q28, *q29;
  unsigned t0, t1, t2, t3, t4, t5, t6, t7;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  a = 0;
  b0 = 0x40;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  a = 0x40;
  b0 = 0x80;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  a = 0x80;
  for (j = 0; j < 16; j++)
    *dest++ = *src++;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  i = 6;
  o1 = 0x30;
  for (; i <= 7; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[o1 + j];
      dest++;
      src++;
    }
    o1 = o1 + j - j;
    o1 += 8;
  }
  i = 0;
  o1b = 0xc0;
  for (; i <= 5; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[o1b + j];
      dest++;
      src++;
    }
    o1b = o1b + j - j;
    o1b += 8;
  }
  b0 = 0x40;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q0 = art + b0 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q0;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  b0 = 0x100;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      q1 = art + 0xc0 + i * 8 + 4+ j - 4;
      *dest = *q1;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b0 + j];
      dest++;
      src++;
    }
  }
  b1 = 0x80;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q2 = art + 0x40 + i * 8 + 4+ j - 4;
      *dest = *q2;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b1 + j];
      dest++;
      src++;
    }
  }
  b1 = 0x140;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      q3 = art + b1 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q3;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b1 + j];
      dest++;
      src++;
    }
  }
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q4 = art + 0x80 + i * 8 + 4+ j - 4;
      *dest = *q4;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[0x140 + i * 8 + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  i = 6;
  o2 = 0xf0;
  for (; i <= 7; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[o2 + j];
      dest++;
      src++;
    }
    o2 = o2 + j - j;
    o2 += 8;
  }
  i = 0;
  o2b = 0x180;
  for (; i <= 5; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[o2b + j];
      dest++;
      src++;
    }
    o2b = o2b + j - j;
    o2b += 8;
  }
  b1 = 0x100;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q5 = art + 0xc0 + i * 8 + 4+ j - 4;
      *dest = *q5;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b1 + j];
      dest++;
      src++;
    }
  }
  b1 = 0x1c0;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      q6 = art + b1 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q6;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b1 + j];
      dest++;
      src++;
    }
  }
  b2 = 0x140;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      q7 = art + b2 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q7;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  b2 = 0x200;
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      q8 = art + b2 + (i * 8 - 64) + 4+ j - 4;
      *dest = *q8;
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[0x140 + i * 8 + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  for (i = 0; i <= 5; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[0x200 + i * 8 + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  b2 = 0x180;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++)
      *dest++ = *src++;
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  for (j = 0; j < 48; j++)
    *dest++ = *src++;
  a = 0x180;
  b2 = 0x1c0;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  for (j = 0; j < 48; j++)
    *dest++ = *src++;
  a = 0x1c0;
  b2 = 0x200;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++) {
      *dest = art[i * 8 + b2 + j];
      dest++;
      src++;
    }
  }
  for (j = 0; j < 48; j++)
    *dest++ = *src++;
  a = 0x200;
  for (i = 6; i <= 7; i++) {
    for (j = 4; j < 8; j++) {
      *dest = art[i * 8 + a + j];
      dest++;
      src++;
    }
    for (j = 0; j < 4; j++)
      *dest++ = *src++;
  }
  for (j = 0; j < 48; j++)
    *dest++ = *src++;
}
// same as CopyShopCardAtkTiles except for arg0 + 0x800, and stat mod
void CopyMiniCardAtkOverlayTiles (unsigned char* arg0, struct DuelCard* arg1) {
  gStatMod.card = arg1->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(arg1);
  SetFinalStat(&gStatMod);
  if (gCardInfo.spellEffect != 2 /*TODO: SPELL_EFFECT_NONE_MONSTER*/)
    return;
  if (gCardInfo.atk / 100 > 99)
    ConvertU16ToDigitBuffer(99, DIGIT_FLAG_NONE);
  else
    ConvertU16ToDigitBuffer(gCardInfo.atk / 100, DIGIT_FLAG_NONE);
  arg0 += 0x800;
  CpuCopy16(gAtkDigitTileGfx + gDigitBufferU16[3] * 64, arg0, 0x40);
  arg0 += 0x40;
  CpuCopy16(gDigitTileGfxB[gDigitBufferU16[4]], arg0, 0x40);
}

void CopyMiniCardDefOverlayTiles (unsigned char* arg0, struct DuelCard* arg1) {
  gStatMod.card = arg1->id;
  gStatMod.field = gDuel.field;
  gStatMod.stage = GetFinalStage(arg1);
  SetFinalStat(&gStatMod);
  if (gCardInfo.spellEffect != 2 /*TODO: SPELL_EFFECT_NONE_MONSTER*/)
    return;
  if (gCardInfo.def / 100 > 99)
    ConvertU16ToDigitBuffer(99, DIGIT_FLAG_NONE);
  else
    ConvertU16ToDigitBuffer(gCardInfo.def / 100, DIGIT_FLAG_NONE);
  arg0 += 0x880;
  CpuCopy16(gDigitTileGfx[gDigitBufferU16[3]], arg0, 0x40);
  arg0 += 0x40;
  CpuCopy16(gDigitTileGfxAlt[gDigitBufferU16[4]], arg0, 0x40);
}

void CopyMiniCardTiles (void* arg0, unsigned short cardId) {
  SetCardInfo(cardId);
  LZ77UnCompWram(gCardGfxPtrTable[cardId], gSharedMem);
  CopyMiniCardArtIntoStridedBorderTiles(arg0, gSharedMem, gCardBorderTilePtrs[gCardInfo.color]);
}

void CopyMiniCardPalette (unsigned short* dest) {
  CpuCopy16(gMiniCardPalette, dest, 320); //copy mini-card palette to buffer
}

void CopyShopMiniCardTiles (unsigned char* arg0, unsigned short cardId) {
  SetCardInfo(cardId);
  LZ77UnCompWram(gCardGfxPtrTable[cardId], gSharedMem);
  CopyShopCardBorderTiles(arg0, gSharedMem, gCardBorderTilePtrs[gCardInfo.color]);
}

//CopyFaceDownCardTiles (uses same palette as mini-card)
void CopyFaceDownCardTiles (unsigned char* arg0) {
  unsigned i, j;
  for (i = 0; i < 4; i++) {
    for (j = 0; j < 256; j++) { //copy 4 tiles in one row
      *arg0 = gFacedownCardTiles[i * 256 + j];
      arg0++;
    }
    arg0 += 0x300;
  }
}

void SetFieldMiniCardOam (unsigned char arg0, unsigned char arg1) {
  struct O *p;
  unsigned long attr;
  int y = GetFieldCardScrolledYCoord(arg0, arg1);
  int x = GetFieldCardXCoord(arg0, arg1);
  int idx, pos;
  idx = arg1 * 5 + arg0;
  p = gOamBuffer + 102 + idx;
  attr = (y & 0xFF);
  attr |= ((x << 16) & 0x1FF0000);
  attr |= 0x80002100;
  p->a = attr;
  *(unsigned short *)((unsigned char *)(gOamBuffer + 102) + 4 + idx * 8) = (gMiniCardTileOffsets[idx] & 0x3FF) | 0x800;
  pos = idx + 102;
  SetMiniCardOamOrientationBits(&gOamBuffer[pos], arg0, arg1);
}

static void SetMiniCardOamOrientationBits (struct O* arg0, unsigned char arg1, unsigned char arg2) {
  switch (arg2) {
    case 0:
      arg0->a |= 0x6000000;
      break;
    case 1:
      if (!gFixedZones[1][arg1]->isDefending)
        arg0->a |= 0x6000000;
      else
        arg0->a |= 0x8000000;
      break;
    case 2:
      if (gFixedZones[2][arg1]->isDefending)
        arg0->a |= 0x4000000;
      else
        arg0->a |= 0x2000000;
      break;
    default:
      arg0->a |= 0x2000000;
  }
}

// unused?
static void CopyMiniCardPaletteToPaletteBufferOffset256 (void) {
  CpuCopy16(gMiniCardPalette, gPaletteBuffer + 256, 320);
}

int GetFieldCardXCoord (unsigned char arg0, unsigned char arg1) {
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND) && (arg1 == PLAYER_HAND || arg1 == OPPONENT_HAND_ROW))
    return ExpandedHand_GetScreenX(arg0, arg1 == OPPONENT_HAND_ROW ? DUEL_OPPONENT : DUEL_PLAYER);
#endif
#if MOD_OPPONENT_HAND_SCROLL
  if (arg1 == OPPONENT_HAND_ROW)
    arg1 = 4;
#endif
  return gSpriteOffsetTable5[arg1][arg0];
}

int GetFieldCardScrolledYCoord (unsigned char arg0_unused, unsigned char arg1) {
#if MOD_OPPONENT_HAND_SCROLL
  if (arg1 == OPPONENT_HAND_ROW)
    return (signed short)(0x20 - gBG2VOFS);
#endif
  return (signed short)(gBg2OffsetTable[arg1] - gBG2VOFS);
}

void CopyMiniCardLockTile (unsigned char* arg0) {
  arg0 += 0xCC0;
  CpuCopy16(gCardLockIconTile, arg0, 64);
}

static void CopyMiniCardStageDigitTile (unsigned char* arg0, signed char arg1) {
  s16 absoluteVal = arg1;
  arg0 += 0xC00;
  if (arg1 < 0) {
    CpuCopy16(gMinusSignTile, arg0, 64); //minus sign tile
    arg0 += 0x40;
  }
  absoluteVal = absoluteVal < 0 ? -absoluteVal : absoluteVal; //TODO: use stdlib abs?
  if (absoluteVal <= 0)
    return;
  if (absoluteVal > 9)
    absoluteVal = 10;
  CpuCopy16(gStageDigitTiles + absoluteVal * 64, arg0, 64);
}

void CopyMiniCardFaceDownIconTile (unsigned char* arg0) {
  arg0 += 0xC80;
  CpuCopy16(gFaceDownIconTile, arg0, 64);
}

//almost same as CopyAttributeIconTile
void CopyFieldMiniCardAttributeIconTile (unsigned char* arg0, unsigned short cardId) {
  SetCardInfo(cardId);
  if (gCardInfo.attribute == ATTRIBUTE_NONE)
    return;
  arg0 += 0xC0;
  CpuCopy16(gMiniIconAttributeTiles[gCardInfo.attribute], arg0, 64);
}

//almost same as CopyNumTributesTile
void CopyFieldMiniCardNumTributesTile (unsigned char* arg0, unsigned short cardId) {
  signed char numTributes = GetNumRequiredTributes(cardId);
  if (numTributes > 0)
    CpuCopy16(gTributeTileGfx[numTributes], arg0, 64);
}

static void CopyFieldMiniCardRitualTributesTile (unsigned char* arg0, unsigned short cardId) {
  unsigned char numTributes = GetRitualNumTributes(cardId);
  if (numTributes)
    CpuCopy16(gTributeTileGfx[numTributes], arg0, 64);
}

//unused?
static void UpdateAllFieldMiniCardOamUnused (void) {
  unsigned char i, j;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    for (j = 0; j < 5; j++)
      if (gFixedZones[i][j]->id != CARD_NONE)
        SetFieldMiniCardOam(j, i);
}

int GetFieldCardBaseYCoord (unsigned char arg0_unused, unsigned char arg1) {
  return gBg2OffsetTable[arg1];
}

void RefreshAllFieldMiniCardsAndOam (void) {
  unsigned char i, j;
  DrawAllFieldMiniCards();
  CpuCopy16(gMiniCardPalette, gPaletteBuffer + 256, 320);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    for (j = 0; j < 5; j++)
      if (gFixedZones[i][j]->id != CARD_NONE)
        SetFieldMiniCardOam(j, i);
#if MOD_OPPONENT_HAND_SCROLL
  if (gDuelCursor.currentY == OPPONENT_HAND_ROW)
    DrawOpponentHand();
#endif
#if MOD_EXPANDED_CARD_HAND
  ExpandedHand_MaybeBlankHandTiles();
  ExpandedHand_DrawHandOam();
#endif
}

void UpdateAllFieldMiniCardOamPositions (void) {
  unsigned char i, j;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    for (j = 0; j < 5; j++)
      if (gFixedZones[i][j]->id != CARD_NONE)
        SetFieldMiniCardOam(j, i);
#if MOD_OPPONENT_HAND_SCROLL
  if (gDuelCursor.currentY == OPPONENT_HAND_ROW)
    DrawOpponentHand();
#endif
#if MOD_EXPANDED_CARD_HAND
  ExpandedHand_DrawHandOam();
#endif
}



//new file
void InitAllRAM (void);
void InitGfxRAM (void);
void InitDelayTimer (void);
void InitializeInterruptHandlers (void);

void InitSystemRamAndGfx (void) {
  REG_WAITCNT = 0x45B6;
  InitAllRAM();
  InitGfxRAM();
  InitDelayTimer();
  InitializeInterruptHandlers();
}

void WaitMultipleVBlanks (int arg0) {
  int i;
  for (i = 0; i < arg0; i++)
    WaitForVBlank();
}
