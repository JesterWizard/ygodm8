#include "global.h"
#include "mods.h"
#include "ui_mods.h"

//TODO: rename file something similar to big card gfx copy

void CopyCardBorder (void);
static void CopyStarIcons (void);


extern u16* gTileBufferA; //TODO: fix type?
extern u16* gTileBufferB; //TODO: fix type?
extern u16 gTileBufferRows[][10]; //TODO: fix type?
extern u16* gTileBufferC; //TODO: fix type?
extern u32* gCardGfxTableC[]; //TODO: fix type?
extern u32* gCardGfxTableD[]; //TODO: fix type?
extern u32* gCardGfxTableA[][NUM_LANGUAGES]; //TODO: fix type?
extern u32* gCardGfxTableB[][NUM_LANGUAGES]; //TODO: fix type?
extern u8* gCardColorTileB;
extern u8* gCardColorTileA[];
extern u8 gTileBufferSource[];
extern u8 gDigitSourceB[];

extern u32 gLzDataA[]; //TODO: fix type? 2d array?
extern u32 gDigitSourceA[]; //fix type?
extern u32 gLzDataA[]; //fix type?
extern const u8* gCharWidthTable[];

void ConvertU16ToDigitBuffer(u16, u8);

extern u8 gDigitBufferU16[];
extern u8 gDigitBufferB[]; //TODO: fix type?
extern u8 gDigitBufferA[]; //TODO: fix type?
extern u8 gDigitMergedBuffer[]; //TODO: fix type?

extern const unsigned char *gCardArts[];
extern const unsigned short *gCardArtPalettes[];


static void CopyCardArtDataToBuffers (void) {
  u8 i;
  u8 ok = 0x48;
  HuffUnCompAndBlockDeltaDecode((void *)gCardArts[gCardInfo.id], gTileBufferA + 32);
  CpuFill16(0, gTileBufferA, 64); //clear first tile
#if MOD_BIG_CARD_ART_PALETTE_EXTENSION
  CpuCopy32(gCardArtPalettes[gCardInfo.id], gTileBufferB,
            CardUsesExtendedBigCardPalette(gCardInfo.id) ? 224 : 128);
#else
  CpuCopy32(gCardArtPalettes[gCardInfo.id], gTileBufferB, 128);
#endif
  *gTileBufferB = 0;
  for (i = 0; i < 10; i++)
    CpuCopy32(gTileBufferRows[i], gTileBufferC + (10 * i + ok + i * 4), 20);
#if MOD_BIG_CARD_ART_PALETTE_EXTENSION
  /* The wide copy overwrites bank 4, where the frame palette was put
     by CopyCardBorder before this copy; put it back. */
  if (CardUsesExtendedBigCardPalette(gCardInfo.id))
    CpuCopy32(gCardColorTileA[gCardInfo.color], gTileBufferB + 0x40, 40);
#endif
}

static void CopyAttributeIcon (void) {
  if (gCardInfo.attribute == ATTRIBUTE_NONE)
    return;
  CpuCopy16(gCardGfxTableC[gCardInfo.attribute], gTileBufferB + 0x56, 14);
  CpuCopy32(gCardGfxTableA[gCardInfo.attribute][gLanguage], gTileBufferA + 0x1900, 128);
  CpuCopy32(gCardGfxTableA[gCardInfo.attribute][gLanguage] + 32, gTileBufferA + 0x1A00, 128);
}

static void CopyTypeIcon (void) {
  u8 type;
  u8 sb;
  if (gCardInfo.type == TYPE_NONE)
    return;
  CpuCopy16(gCardGfxTableD[gCardInfo.type], gTileBufferB + 0x5D, 22);
  //TODO
  /*
  sb = 2;
  if (gCardInfo.type == 21 || gCardInfo.type == 22 || gCardInfo.type == 23)
    sb = 4;
  */
  type = gCardInfo.type - 21; //create a define and set it to TYPE_SPELL?
  sb = 2;
  if (type < 3)
    sb = 4;
  CpuCopy32(gCardGfxTableB[gCardInfo.type][gLanguage], gTileBufferA + 0x18C0, sb * 64);
  CpuCopy32(gCardGfxTableB[gCardInfo.type][gLanguage] + sb * 16, gTileBufferA + 0x19C0, sb * 64);
}

static void CopyAtkDigits (void) {
  u8 i;
  ConvertU16ToDigitBuffer(gCardInfo.atk, DIGIT_FLAG_NONE);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gDigitBufferU16[i] != DIGIT_TERMINATOR) {
      CpuCopy32(&gLzDataA[(gDigitBufferU16[i] + 2) * 16], gDigitBufferB, 64);
      CpuCopy32(gTileBufferA + (i + 0x72) * 32, gDigitBufferA, 64);
      MergeTileBuffers();
      CpuCopy32(gDigitMergedBuffer, gTileBufferA + (i + 0x72) * 32, 64);
    }
    else if (i == 0 && gDigitBufferU16[4] != DIGIT_TERMINATOR) {
      CpuCopy32(gDigitSourceA, gDigitBufferB, 64);
      CpuCopy32(gTileBufferA + 0xE40, gDigitBufferA, 64);
      MergeTileBuffers();
      CpuCopy32(gDigitMergedBuffer, gTileBufferA + 0xE40, 64);
    }
  }
}

static void CopyDefDigits (void) {
  u8 i;
  ConvertU16ToDigitBuffer(gCardInfo.def, DIGIT_FLAG_NONE);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gDigitBufferU16[i] != DIGIT_TERMINATOR) {
      CpuCopy32(&gLzDataA[(gDigitBufferU16[i] + 2) * 16], gDigitBufferB, 64);
      CpuCopy32(gTileBufferA + (i + 0x77) * 32, gDigitBufferA, 64);
      MergeTileBuffers();
      CpuCopy32(gDigitMergedBuffer, gTileBufferA + (i + 0x77) * 32, 64);
    }
    else if (i == 0 && gDigitBufferU16[4] != DIGIT_TERMINATOR) {
      CpuCopy32(gLzDataA, gDigitBufferB, 64);
      CpuCopy32(gTileBufferA + 0xEE0, gDigitBufferA, 64);
      MergeTileBuffers();
      CpuCopy32(gDigitMergedBuffer, gTileBufferA + 0xEE0, 64);
    }
  }
}

static void CopyCardName (void) {
  u8 pos;
  bool32 abbreviate;
  u32 buffer[16];
  const unsigned char* name;
  if (gLanguage == ENGLISH && (gCardInfo.id == BLACK_LUSTER_SOLDIER || gCardInfo.id == BLACK_LUSTER_RITUAL))
    abbreviate = TRUE;
  else
    abbreviate = FALSE;
  name = gCardInfo.name;
  name = GetCurrentLanguageString(name);
  pos = 0;
  while (pos < 10 && *name && *name != 0x24) {
    u16 r1;
    if (abbreviate && pos == 1) {
      r1 = gCharWidthTable[14][1];
      r1 <<= 8;
      r1 |= gCharWidthTable[14][0];
      name += 4;
    }
    else if (*name <= 127) {
      r1 = gCharWidthTable[*name - 32][1];
      r1 <<= 8;
      r1 |= gCharWidthTable[*name - 32][0];
      name++;
    }
    else {
      r1 = name[1] << 8 | name[0];
      name += 2;
    }
    CopyCharTilesToVRAMBuffer(buffer, r1, 0x44A);
    CpuFill32(0, gDigitBufferB, 64);
    CpuCopy32(buffer, gDigitBufferB + 40, 24);
    CpuCopy32(gTileBufferA + (pos * 2 + 133) * 32, gDigitBufferA, 64);
    MergeTileBuffers();
    CpuCopy32(gDigitMergedBuffer, gTileBufferA + (pos * 2 + 133) * 32, 64);

    CpuFill32(0, gDigitBufferB, 64);
    CpuCopy32(&buffer[6], gDigitBufferB, 40);
    CpuCopy32(gTileBufferA + (pos * 2 + 134) * 32, gDigitBufferA, 64);
    MergeTileBuffers();
    CpuCopy32(gDigitMergedBuffer, gTileBufferA + (pos * 2 + 134) * 32, 64);
    pos++;
  }
}

//TODO: rename to CopyCardGraphics (BigCardGraphics?)
void PrintCard (void) {
  CopyCardBorder();
  CopyCardArtDataToBuffers();
  CopyAttributeIcon();
  CopyTypeIcon();
  CopyStarIcons();
  CopyAtkDigits();
  CopyDefDigits();
  CopyCardName();
}

void CopyCardBorder (void) {
  u16 i;
  CpuCopy16(gTileBufferSource, gTileBufferC, 532);
  for (i = 0; i < 266; i++)
    gTileBufferC[i] += 101;
  CpuCopy32(gCardColorTileB, gTileBufferA + 0xCA0, 0x2000);
  CpuCopy32(gCardColorTileA[gCardInfo.color], gTileBufferB + 0x40, 40); // Palette
}

static void CopyStarIcons (void) {
  u8 numStars = gCardInfo.level;
  if (!numStars)
    return;
  if (numStars > 12)
    numStars = 12;
  CpuCopy32(gDigitSourceB, gDigitBufferB, 64);
  for (; numStars; numStars--) {
    CpuCopy32(gTileBufferA + (114 - numStars) * 32, gDigitBufferA, 64);
    MergeTileBuffers();
    CpuCopy32(gDigitMergedBuffer, gTileBufferA + (114 - numStars) * 32, 64);
  }
}
