#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "casino.h"

extern u8* gStringTilePtrs;
extern u8 gScriptNameBuffer[];
extern u8 gScriptNameBackup[];
extern u8* gRandomTextPtrs[];
extern u8* gRandomTextPtrsC[];
extern u8* gRandomTextPtrsB[];
extern u8* gRandomTextPtrsG[];
extern u8* gRandomTextPtrsF[];
extern u8* gRandomTextPtrsE[];
extern u8* gRandomTextPtrsD[];

extern s8 gBlendPairsB[]; // pairs
extern s8 gBlendPairsA[]; // pairs

extern s8 gPaletteIndexListB[];
extern s8 gPaletteIndexListA[];
extern s8 gPaletteIndexListG[];


u16 RandRangeU16 (u16, u16);
void RestoreLfsrState (void);
void LfsrNextByte (void);
int RandRangeU8 (u8, u8);
void WaitMultipleVBlanks (int);


void SavePaletteBufferToSharedMemory (void);
void RestorePaletteBufferFromSharedMemory (void);
void CopyOverworldEntityPalettesToBuffer (void);
void CopyTextboxFontPaletteToBuffer (void);

void CardShopBuyMain (void);
void CardShopSellMain (void);
void CardPasswordMain (void);
void CreditsMain (void);


/*
void CmdSetPastLifeRandomCardName (struct ScriptCtx* script) {
  const unsigned char* name;
  u32 temp;
  int i, ip;
  int r7, r6, r3;
  int sb;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);
  SetCardInfo(RandRangeU16(1, 800));
  name = gCardInfo.name;
  name = GetCurrentLanguageString(name);
  for (i = 0; i < 112; i++) {
    gScriptNameBuffer[i] = 0;
    gScriptNameBackup[i] = 0;
  }

  r7 = 0, r6 = 0, r3 = 0;
  while (name[r6] && name[r6] != '$') {
    if (name[r6] > 127) {
      gScriptNameBuffer[r6] = name[r6];
      r6++;
    }
    else if (name[r6] == ' ' && r3 <= 27) {
      r7 = r6;
      sb = r3;
    }
    gScriptNameBuffer[r6] = name[r6];
    r6++;
    r3++;
  }

  if (r3 >= 27) {
    gScriptNameBuffer[r7] = '\0';
    r6 = r7 + 1;
    strcpy(gScriptNameBuffer, gScriptNameBackup);
    for (; sb <= 27; r7++, sb++)
      gScriptNameBackup[r7] = ' ';
    strcpy(gScriptNameBackup + r7, gScriptNameBuffer + r6);
  }
  else
    strcpy(gScriptNameBackup, gScriptNameBuffer);

  for (i = 0, ip = 0; ip < 80 && gScriptNameBackup[ip]; i++, ip++) {
    if (gScriptNameBackup[i] > 127) {
      script->textBuffer[i] = gScriptNameBackup[i];
      i++;
    }
    script->textBuffer[i] = gScriptNameBackup[i];
  }
  script->textBuffer[i] = '\0';
  script->glyphIndex = 0;
  script->textState = 0;
  RestoreLfsrState();
}*/

void CmdSetPastLifeRandomCardName (struct ScriptCtx* script) {
  const unsigned char* name;
  u32 temp;
  int i;
  int ip;
  int r7;
  int r6;
  int r3;
  int sb;
  unsigned char *a;
  unsigned char *b;
  int dstIdx;
  int srcIdx;
  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);
  SetCardInfo(RandRangeU16(1, 800));
  name = gCardInfo.name;
  name = GetCurrentLanguageString(name);
  for (i = 0; i < 112; i++) {
    b = &gScriptNameBuffer[i];
    a = &gScriptNameBackup[i];
    *a = 0;
    *b = 0;
  }
  ip = 26;
  r7 = 0, r6 = 0, r3 = 0, dstIdx = 0, srcIdx = 0;
  while (name[srcIdx] && name[srcIdx] != '$') {
    if (name[srcIdx] > 127) {
      gScriptNameBuffer[dstIdx] = name[srcIdx];
      dstIdx++;
      r6++;
      srcIdx++;
    }
    else if (name[srcIdx] == ' ' && r3 <= 27) {
      r7 = r6;
      sb = r3;
    }
    gScriptNameBuffer[dstIdx] = name[srcIdx];
    dstIdx++;
    r6++;
    srcIdx++;
    r3++;
  }
  if (r3 > ip) {
    gScriptNameBuffer[r7] = '\0';
    r6 = r7 + 1;
    strcpy(gScriptNameBackup, gScriptNameBuffer);
    r3 = sb;
    for (; r3 <= 27; r7++, r3++) gScriptNameBackup[r7] = ' ';
    strcpy(gScriptNameBackup + r7, gScriptNameBuffer + r6);
  }
  else
    strcpy(gScriptNameBackup, gScriptNameBuffer);
  i = 0;
  ip = 0;
  for (; ip < 80 && gScriptNameBackup[i]; i++, ip++) {
    if (gScriptNameBackup[i] > 127) {
      script->textBuffer[i] = gScriptNameBackup[i];
      i++;
    }
    script->textBuffer[i] = gScriptNameBackup[i];
  }
  script->textBuffer[i] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetPastLifeRandomPlace (struct ScriptCtx* script) {
  u32 temp;
  const unsigned char* text;
  int r4, r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);
  LfsrNextByte();
  text = GetCurrentLanguageString(gRandomTextPtrs[RandRangeU8(0, 3)]);

  for (r4 = 0, r5 = 0; r5 < 80 && text[r4] && text[r4] != '$'; r4++, r5++) {
    if (text[r4] > 127) {
      script->textBuffer[r4] = text[r4];
      r4++;
    }
    script->textBuffer[r4] = text[r4];
  }
  script->textBuffer[r4] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetPastLifeRandomPersonName (struct ScriptCtx* script) {
  u32 temp;
  const unsigned char* text;
  int r4, r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);
  LfsrNextByte();
  LfsrNextByte();
  text = GetCurrentLanguageString(gRandomTextPtrsC[RandRangeU8(0, 8)]);

  for (r4 = 0, r5 = 0; r5 < 80 && text[r4] && text[r4] != '$'; r4++, r5++) {
    if (text[r4] > 127) {
      script->textBuffer[r4] = text[r4];
      r4++;
    }
    script->textBuffer[r4] = text[r4];
  }
  script->textBuffer[r4] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetPastLifeRandomActivity (struct ScriptCtx* script) {
  u32 temp;
  const unsigned char* text;
  int r1, r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);

  for (r5 = 0; r5 < 3; r5++)
    LfsrNextByte();

  text = GetCurrentLanguageString(gRandomTextPtrsB[RandRangeU8(0, 5)]);

  for (r5 = 0, r1 = 0; r1 < 80 && text[r5] && text[r5] != '$'; r5++, r1++) {
    if (text[r5] > 127) {
      script->textBuffer[r5] = text[r5];
      r5++;
    }
    script->textBuffer[r5] = text[r5];
  }
  script->textBuffer[r5] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetPartnerFirstInitial (struct ScriptCtx* script) {
  u32 temp;
  u8* text;
  int r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);

  for (r5 = 0; r5 < 4; r5++)
    LfsrNextByte();

  text = gRandomTextPtrsG[RandRangeU8(0, 20)];

  for (r5 = 0; r5 < 80 && text[r5]; r5 +=2) {
    script->textBuffer[r5] = text[r5];
    script->textBuffer[r5 + 1] = text[r5 + 1];
  }
  script->textBuffer[r5] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetPartnerSecondInitial (struct ScriptCtx* script) {
  u32 temp;
  u8* text;
  int r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);

  for (r5 = 0; r5 < 5; r5++)
    LfsrNextByte();

  text = gRandomTextPtrsF[RandRangeU8(0, 20)];

  for (r5 = 0; r5< 80 && text[r5]; r5 +=2) {
    script->textBuffer[r5] = text[r5];
    script->textBuffer[r5 + 1] = text[r5 + 1];
  }
  script->textBuffer[r5] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetFutureRandomTimePhrase (struct ScriptCtx* script) {
  u32 temp;
  const unsigned char* text;
  int r1, r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);

  for (r5 = 0; r5 < 6; r5++)
    LfsrNextByte();

  text = GetCurrentLanguageString(gRandomTextPtrsE[RandRangeU8(0, 5)]);

  for (r5 = 0, r1 = 0; r1 < 80 && text[r5] && text[r5] != '$'; r5++, r1++) {
    if (text[r5] > 127) {
      script->textBuffer[r5] = text[r5];
      r5++;
    }
    script->textBuffer[r5] = text[r5];
  }
  script->textBuffer[r5] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetFutureDuelOpponent (struct ScriptCtx* script) {
  u32 temp;
  const unsigned char* text;
  int r1, r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);

  for (r5 = 0; r5 < 7; r5++)
    LfsrNextByte();

  text = GetCurrentLanguageString(gRandomTextPtrsD[RandRangeU8(0, 5)]);

  for (r5 = 0, r1 = 0; r1 < 80 && text[r5] && text[r5] != '$'; r5++, r1++) {
    if (text[r5] > 127) {
      script->textBuffer[r5] = text[r5];
      r5++;
    }
    script->textBuffer[r5] = text[r5];
  }
  script->textBuffer[r5] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetPartnerRandomPlace (struct ScriptCtx* script) {
  u32 temp;
  const unsigned char* text;
  int r1, r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);

  for (r5 = 0; r5 < 8; r5++)
    LfsrNextByte();

  text = GetCurrentLanguageString(gRandomTextPtrs[RandRangeU8(0, 3)]);

  for (r5 = 0, r1 = 0; r1 < 80 && text[r5] && text[r5] != '$'; r5++, r1++) {
    if (text[r5] > 127) {
      script->textBuffer[r5] = text[r5];
      r5++;
    }
    script->textBuffer[r5] = text[r5];
  }
  script->textBuffer[r5] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetPartnerRandomActivity (struct ScriptCtx* script) {
  u32 temp;
  const unsigned char* text;
  int r1, r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);

  for (r5 = 0; r5 < 9; r5++)
    LfsrNextByte();

  text = GetCurrentLanguageString(gRandomTextPtrsB[RandRangeU8(0, 5)]);

  for (r5 = 0, r1 = 0; r1 < 80 && text[r5] && text[r5] != '$'; r5++, r1++) {
    if (text[r5] > 127) {
      script->textBuffer[r5] = text[r5];
      r5++;
    }
    script->textBuffer[r5] = text[r5];
  }
  script->textBuffer[r5] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetFutureRandomCardName (struct ScriptCtx* script) {
  const unsigned char* name;
  u32 temp;
  int i;
  int ip;
  int r7;
  int r6;
  int r3;
  int sb;
  unsigned char *a;
  unsigned char *b;
  int dstIdx;
  int srcIdx;
  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);
  for (i = 0; i < 10; i++)
    LfsrNextByte();
  SetCardInfo(RandRangeU16(1, 800));
  name = gCardInfo.name;
  name = GetCurrentLanguageString(name);
  for (i = 0; i < 112; i++) {
    b = &gScriptNameBuffer[i];
    a = &gScriptNameBackup[i];
    *a = 0;
    *b = 0;
  }
  ip = 26;
  r7 = 0, r6 = 0, r3 = 0, dstIdx = 0, srcIdx = 0;
  while (name[srcIdx] && name[srcIdx] != '$') {
    if (name[srcIdx] > 127) {
      gScriptNameBuffer[dstIdx] = name[srcIdx];
      dstIdx++;
      r6++;
      srcIdx++;
    }
    else if (name[srcIdx] == ' ' && r3 <= 27) {
      r7 = r6;
      sb = r3;
    }
    gScriptNameBuffer[dstIdx] = name[srcIdx];
    dstIdx++;
    r6++;
    srcIdx++;
    r3++;
  }
  if (r3 > ip) {
    gScriptNameBuffer[r7] = '\0';
    r6 = r7 + 1;
    strcpy(gScriptNameBackup, gScriptNameBuffer);
    r3 = sb;
    for (; r3 <= 27; r7++, r3++) gScriptNameBackup[r7] = ' ';
    strcpy(gScriptNameBackup + r7, gScriptNameBuffer + r6);
  }
  else
    strcpy(gScriptNameBackup, gScriptNameBuffer);
  i = 0;
  ip = 0;
  for (; ip < 80 && gScriptNameBackup[i]; i++, ip++) {
    if (gScriptNameBackup[i] > 127) {
      script->textBuffer[i] = gScriptNameBackup[i];
      i++;
    }
    script->textBuffer[i] = gScriptNameBackup[i];
  }
  script->textBuffer[i] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetFutureTrainingRandomPlace (struct ScriptCtx* script) {
  u32 temp;
  const unsigned char* text;
  int r1, r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);

  for (r5 = 0; r5 < 11; r5++)
    LfsrNextByte();

  text = GetCurrentLanguageString(gRandomTextPtrs[RandRangeU8(0, 3)]);

  for (r5 = 0, r1 = 0; r1 < 80 && text[r5] && text[r5] != '$'; r5++, r1++) {
    if (text[r5] > 127) {
      script->textBuffer[r5] = text[r5];
      r5++;
    }
    script->textBuffer[r5] = text[r5];
  }
  script->textBuffer[r5] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdSetFutureTrainingPartnerName (struct ScriptCtx* script) {
  u32 temp;
  const unsigned char* text;
  int r1, r5;

  temp = gStringTilePtrs[0] << 24;
  temp |= gStringTilePtrs[1] << 16;
  temp |= gStringTilePtrs[2] << 8;
  temp |= gStringTilePtrs[3];
  SaveLfsrState(temp);

  for (r5 = 0; r5 < 12; r5++)
    LfsrNextByte();

  text = GetCurrentLanguageString(gRandomTextPtrsC[RandRangeU8(0, 8)]);

  for (r5 = 0, r1 = 0; r1 < 80 && text[r5] && text[r5] != '$'; r5++, r1++) {
    if (text[r5] > 127) {
      script->textBuffer[r5] = text[r5];
      r5++;
    }
    script->textBuffer[r5] = text[r5];
  }
  script->textBuffer[r5] = '\0';
  script->glyphIndex = 0;
  script->textState = 2;
  RestoreLfsrState();
}

void CmdShowReshefBackground (struct ScriptCtx* script) {
  int i;

  gOverworld.background = OVERWORLD_BACKGROUND_RESHEF;
  HidePortrait();
  OverworldSetRegDispcnt();
  REG_BLDCNT = 0xC7;
  for (i = 0; i <= 16; i++) {
    REG_BLDY = i;
    WaitMultipleVBlanks(8);
  }
  WaitMultipleVBlanks(10);
  REG_BLDY = 16;
  WaitForVBlank();
  LZ77UnCompWram(gBgTilesB, gBgVram.cbb0);
  CpuCopy16(gBgPaletteB, gPaletteBuffer + 16, 0x1E0);
  CpuCopy16(gBgTilemapD, gBgVram.sbb1F, 0x800);
  CpuCopy16(gBgTilemapC, gBgVram.sbb1E, 0x800);
  WaitForVBlank();
  UploadOverworldGraphicsBuffers();

  for (i = 16; i >= 0; i--) {
    REG_BLDY = i;
    WaitMultipleVBlanks(8);
  }
  WaitMultipleVBlanks(100);
  REG_BLDY = 0;
  WaitForVBlank();
}

void CmdShowGoemonImpactBackground (struct ScriptCtx* script) {
  int i;

  gOverworld.background = OVERWORLD_BACKGROUND_GOEMON_IMPACT;
  HidePortrait();
  OverworldSetRegDispcnt();
  REG_BLDCNT = 0xC7;
  for (i = 0; i <= 16; i++) {
    REG_BLDY = i;
    WaitMultipleVBlanks(8);
  }
  WaitMultipleVBlanks(10);
  REG_BLDY = 16;
  WaitForVBlank();
  LZ77UnCompWram(gBgTilesA, gBgVram.cbb0);
  CpuCopy16(gBgPaletteA, gPaletteBuffer + 16, 0x1E0);
  CpuCopy16(gBgTilemapB, gBgVram.sbb1F, 0x800);
  CpuCopy16(gBgTilemapA, gBgVram.sbb1E, 0x800);
  WaitForVBlank();
  UploadOverworldGraphicsBuffers();

  for (i = 16; i >= 0; i--) {
    REG_BLDY = i;
    WaitMultipleVBlanks(8);
  }
  WaitMultipleVBlanks(100);
  REG_BLDY = 0;
  WaitForVBlank();
}

inline void CmdFadeOutAndIn (void) {
  int i, j;
  HidePortraitWindow();
  OverworldSetRegDispcnt();
  REG_BLDCNT = 0x9F;
  for (i = 0; i <= 16; i++) {
    REG_BLDY = i;
    for (j = 1; j != -1; j--)
      WaitForVBlank();
  }
  for (i = 0; i < 10; i++)
    WaitForVBlank();
  for (i = 16; i >= 0; i -= 4) {
    REG_BLDY = i;
    WaitForVBlank();
  }
  REG_BLDY = 0;
  WaitForVBlank();
}

inline void CmdFlashScreen (void) {
  int i;
  HidePortrait();
  REG_DISPCNT = DISPCNT_BG_ALL_ON | DISPCNT_OBJ_ON;
  REG_BLDCNT = 0x9F;
  REG_BLDY = 16;
  for (i = 0; i < 2; i++)
    WaitForVBlank();
  REG_BLDY = 0;
  for (i = 0; i < 30; i++)
    WaitForVBlank();
  REG_BLDY = 16;
  for (i = 0; i < 2; i++)
    WaitForVBlank();
  REG_BLDY = 0;
  for (i = 0; i < 8; i++)
    WaitForVBlank();
  REG_BLDY = 16;
  for (i = 0; i < 2; i++)
    WaitForVBlank();
  REG_BLDY = 0;
  WaitForVBlank();
}

inline void CmdPulseScreenBrightness (void) {
  int i, j;
  HidePortraitWindow();
  OverworldSetRegDispcnt();
  REG_BLDCNT = 0x82;
  for (i = 0; gBlendPairsB[i] != -1; i += 2) {
    REG_BLDY = gBlendPairsB[i];
    j = gBlendPairsB[i + 1];
    while (--j != -1)
      WaitForVBlank();
  }
  REG_BLDY = 0;
  WaitForVBlank();
}

inline void CmdPulseThenFadeOutScreenBrightness (void) {
  int i;
  HidePortraitWindow();
  OverworldSetRegDispcnt();
  REG_BLDCNT = 0x82;
  for (i = 0; gBlendPairsA[i] != -1; i += 2) {
    REG_BLDY = gBlendPairsA[i];
    WaitMultipleVBlanks(gBlendPairsA[i + 1]);
  }

  REG_BLDCNT = 0xBF;

  for (i = 0; i <= 16; i++) {
    REG_BLDY = i;
    WaitMultipleVBlanks(4);
  }
  WaitMultipleVBlanks(10);
  REG_BLDY = 0;
  WaitForVBlank();
}

inline void CmdFadeInFromWhitePalette (struct ScriptCtx* script) {
  int i;
  HidePortraitWindow();
  OverworldSetRegDispcnt();
  CopyAllOverworldPalettesToBuffer();
  SavePaletteBufferToSharedMemory();

  for (i = 0; gPaletteIndexListB[i] != -1; i++) {
    RestorePaletteBufferFromSharedMemory();
    BlendPaletteRangeToWhite(gPaletteBuffer, 0, 0x1FF, gPaletteIndexListB[i]);
    WaitForVBlank();
    LoadPalettes();
  }
  script->portraitShown = 0;
}

inline void CmdPaletteFadeInFromWhiteDarkening (struct ScriptCtx* script) {
  int i;
  HidePortraitWindow();
  OverworldSetRegDispcnt();
  CopyOverworldEntityPalettesToBuffer();
  CopyTextboxFontPaletteToBuffer();
  SavePaletteBufferToSharedMemory();

  for (i = 0; gPaletteIndexListA[i] != -1; i++) {
    RestorePaletteBufferFromSharedMemory();
    BlendPaletteRangeToWhite(gPaletteBuffer, 0x100, 0x1FF, gPaletteIndexListA[i]);
    DarkenPaletteRange(gPaletteBuffer, 0x10, 0xFF, gPaletteIndexListG[i]);
    WaitForVBlank();
    LoadPalettes();
  }
  script->portraitShown = 0;
}

void CmdSpecialCommand (u8 arg0, struct ScriptCtx* script) {
  switch (arg0) {
    case 0:
      CmdFadeOutAndIn();
      break;
    case 1:
      CmdFlashScreen();
      break;
    case 2:
      CmdSetPastLifeRandomCardName(script);
      break;
    case 3:
      CmdSetPastLifeRandomPlace(script);
      break;
    case 4:
      CmdSetPastLifeRandomPersonName(script);
      break;
    case 5:
      CmdSetPastLifeRandomActivity(script);
      break;
    case 6:
      CmdSetPartnerFirstInitial(script);
      break;
    case 7:
      CmdSetPartnerSecondInitial(script);
      break;
    case 8:
      CmdSetFutureRandomTimePhrase(script);
      break;
    case 9:
      CmdSetFutureDuelOpponent(script);
      break;
    case 10:
      CmdSetPartnerRandomPlace(script);
      break;
    case 11:
      CmdSetPartnerRandomActivity(script);
      break;
    case 12:
      CmdSetFutureRandomCardName(script);
      break;
    case 13:
      CmdSetFutureTrainingRandomPlace(script);
      break;
    case 14:
      CmdSetFutureTrainingPartnerName(script);
      break;
    case 15:
      StartCutscene(0); // RESHEF_VISION
      break;
    case 16:
      StartCutscene(1); // BURNING_RESHEF_2_AND_SOL_CHEVALSKY
      break;
    case 17:
      CardShopBuyMain();
      OverworldLoadGraphics();
      ShowPortraitWindow();
      break;
    case 18:
      CardShopSellMain();
      OverworldLoadGraphics();
      ShowPortraitWindow();
      break;
    case 19:
      CardPasswordMain();
      OverworldLoadGraphics();
      break;
    case 20:
      CreditsMain();
      break;
    case 21:
      CmdPulseScreenBrightness();
      break;
    case 22:
      CmdShowReshefBackground(script);
      break;
    case 23:
      CmdShowGoemonImpactBackground(script);
      break;
    case 24:
      CmdPulseThenFadeOutScreenBrightness();
      break;
    case 25:
      CmdFadeInFromWhitePalette(script);
      break;
    case 32:
      CmdPaletteFadeInFromWhiteDarkening(script);
      break;
    case 33:
      StartCutscene(8); // INTRO_CUTSCENE
      break;
    case 34:
      StartCutscene(7); // PEGASUS_BEFORE_CREDITS
      break;
    case 35:
#if MOD_PASSWORD_FEEDBACK /* charged on a correct password instead */
      if (!MOD_ON(PASSWORD_FEEDBACK))
#endif
      RemoveMoney(1000); // password terminal activation?
      break;
#if MOD_CASINO
    case CASINO_SPECIAL_BLACKJACK:
    case CASINO_SPECIAL_CONCENTRATION:
      if (!MOD_ON(CASINO))
        break;
      PlayMusic(SFX_TRANSITION_OVERWORLD_TO_ANTE);
      MosaicEffect();
      if (arg0 == CASINO_SPECIAL_BLACKJACK)
        CasinoBlackjack();
      else
        CasinoConcentration();
      OverworldLoadGraphics();
      PlayOverworldMusic();
      break;
#endif
  }
}

// split?
inline void EmptyFunc_80551B4 (void) {

}

// split?

extern u16* gShakePatternA[];
extern u16* gShakePatternB[];
extern int gShakeCountA[];
extern int gShakeCountB[];

inline void UpdateScreenShakeBackgroundOffsets (void) {
  int r5 = -1;
  u16 r8, r2;

  switch (gOverworld.map.id) {
    case LOCATION_PEGASUS_ISLAND_CABLE_CAR_INSIDE:
      if (CheckFlag(0xf6)) {
        r5 = 0;
        if (!CheckFlag(0xb4))
          r5 = 2;
      }
      break;
    case LOCATION_DUEL_EXPRESS_CARRIAGE_RIGHT:
    case LOCATION_DUEL_EXPRESS_CARRIAGE_MIDDLE:
    case LOCATION_DUEL_EXPRESS_CARRIAGE_LEFT:
      if (CheckFlag(0xf7))
        r5 = 1;
      break;
    case LOCATION_PEGASUS_CASTLE_OUTSIDE:
    case LOCATION_PEGASUS_CASTLE_HALLWAY:
    case LOCATION_PEGASUS_CASTLE_LEFT_ROOM:
    case LOCATION_PEGASUS_CASTLE_RIGHT_ROOM:
    case LOCATION_PEGASUS_CASTLE_DUEL_ROOM:
    case LOCATION_PEGASUS_CASTLE_RESHEF_TABLET_ROOM:
      if (CheckFlag(0xf7))
        r5 = 3;
      break;
  }
  if (r5 == -1)
    return;

  if (r5 == 0) {
    if (gOverworld.shakeFrameCounter >= 0xFFFF)
      gOverworld.shakeFrameCounter = -1;
    gOverworld.shakeFrameCounter++;
    if ((gOverworld.shakeFrameCounter % 4) == 0)
      gBG3HOFS += 0xFFFF;
    if ((gOverworld.shakeFrameCounter % 16) == 0)
      gBG3VOFS += 0xFFFF;
  }
  if (r5 == 2) {
    if (gOverworld.shakeFrameCounter <= 0)
      gOverworld.shakeFrameCounter = 0xFFFF;
    gOverworld.shakeFrameCounter--;
    if ((gOverworld.shakeFrameCounter % 4) == 0)
      gBG3HOFS++;
    if ((gOverworld.shakeFrameCounter % 16) == 0)
      gBG3VOFS++;
  }
  if (gOverworld.shakePatternIndex >= 0xFFFF)
    gOverworld.shakePatternIndex = -1;
  gOverworld.shakePatternIndex++;
  r8 = gShakePatternA[r5][gOverworld.shakePatternIndex % gShakeCountA[r5]];
  gOverworld.shakeOffsetX = r8;
  r2 = gShakePatternB[r5][gOverworld.shakePatternIndex % gShakeCountB[r5]];
  gOverworld.shakeOffsetY = r2;
  gBG2VOFS = -r2;
  gBG2HOFS = 8 - r8;
  gBG1VOFS = -r2;
  gBG1HOFS = 8 - r8;
}

extern s16 gScriptPositionBuffer[];

extern s16 gOamOffsetTableB[];
extern s16 gOamOffsetTableA[];

void RefreshOverworldSpritesWithoutAnimation (void);

/*
static inline void test (s16* r5, s16* r7, int j) {

    *r5 = gOamOffsetTableB[j];
    *r7 = gOamOffsetTableA[j];
    RefreshOverworldSpritesWithoutAnimation();
    gBG2VOFS = -*r5;
    gBG2HOFS = 8 - *r7;
    gBG1VOFS = -*r5;
    gBG1HOFS = 8 - *r7;

}

inline void CmdShakeScreen (struct ScriptCtx* script, u8 arg1) {
  int i, j;

  script->portraitShown = 0;
  HidePortraitWindow();

  for (i = 0; i != arg1; i++)
    for (j = 0; j < 10; j++)
      test(gScriptPositionBuffer, gScriptPositionBuffer + 1, j);

  gOverworld.shakeOffsetY = 0;
  gOverworld.shakeOffsetX = 0;
  RefreshOverworldSpritesWithoutAnimation();
  gBG2VOFS = -gOverworld.shakeOffsetY;
  gBG2HOFS = 8 - gOverworld.shakeOffsetX;
  gBG1VOFS = -gOverworld.shakeOffsetY;
  gBG1HOFS = 8 - gOverworld.shakeOffsetX;
}*/

inline void CmdShakeScreen (struct ScriptCtx* script, u8 arg1) {
  int i, j;
  s16* vy;
  s16* hx;
  s16 c8;
  script->portraitShown = 0;
  HidePortraitWindow(script);
  for (i = 0; i != arg1; i++) {
    vy = gScriptPositionBuffer;
    hx = vy + 1;
    for (j = 0; j <= 9; j++) {
      u16 *a2 = &gBG1HOFS;
      *vy = gOamOffsetTableB[j];
      *hx = gOamOffsetTableA[j];
      RefreshOverworldSpritesWithoutAnimation();
      c8 = 8;
      gBG2VOFS = -*vy;
      gBG2HOFS = c8 - *hx;
      gBG1VOFS = -*vy;
      *a2 = c8 - *hx;
    }
  }
  gOverworld.shakeOffsetY = 0;
  gOverworld.shakeOffsetX = 0;
  RefreshOverworldSpritesWithoutAnimation();
  gBG2VOFS = -gOverworld.shakeOffsetY;
  gBG2HOFS = 8 - gOverworld.shakeOffsetX;
  gBG1VOFS = -gOverworld.shakeOffsetY;
  gBG1HOFS = 8 - gOverworld.shakeOffsetX;
}

inline void ResetScreenShakeState (void) {
  gOverworld.shakeFrameCounter = 0;
  gOverworld.shakePatternIndex = 0;
  gOverworld.shakeOffsetY = 0;
  gOverworld.shakeOffsetX = 0;
}
