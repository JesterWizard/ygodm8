#include "global.h"

unsigned char gPlayerName[19]; //TODO: use define for array size

static void InitNamingScreenState (void);
static void ProcessNamingKeyboardInput (void);
static void ScrollNamingScreenText (void);
static void RedrawNamingScreenText (void);
static void DeleteLastNameChar (void);



void bzero (void*, unsigned);
char *strncpy(char * s1, const char * s2, unsigned n);
u32 strlen(const char*);
extern const char* g8DF8030[];
extern u8 gSharedMem[];

extern u32 gUnk_807A9EC[];
void ClearGraphicsBuffers (void);
void NamingScreenVBlankCallback (void);
void RedrawNamingScreen (void);
void DrawNamingScreenTopOam (void);
void DrawNamingScreenModeIcons (void);
void DrawNamingScreenScrollIndicators (void);
void DrawNamingScreenCursors (void);
void UpdateNamingScreenModeIconAnimation (void);
void UpdateNamingScreenAffineMatrices (void);
void FadeOutNamingScreen (void);
extern u16 gRepeatedOrNewButtons;
extern u16 gNewButtons;
extern u16 gUnk_8081640[][30];
extern u16 gUnk_8081F10[];
extern u16 gUnk_8081440[];
extern u16 gUnk_8081AF0[];
extern u32 gUnk_807F2F0[];

extern struct NamingScreenState {
  s8 cursorX;
  s8 cursorY;
  u8 nameIndex;
  u8 inputMode;
  u8 zoomDirection;
  u8 animTimer;
  u8 animFrame;
  u8 scrollAnimTimer;
  u8 scrollAnimFrame;
  u8 finishedFlag;
  u16 savedCursorX;
  u16 savedCursorY;
  u16 nameGlyphs[9];
  u16 prevGlyphs[9];
  u16 keyboardMode;
  struct {
    u16 glyph;
    u16 unused;
  } textBuffer[7][11];
  u8 filler168[2];
  u16 textScrollOffset;
  u16 scaleX;
  u16 scaleY;
  u16 angle;
} * gUnk_8DF8114;


void NamingScreenMain (void) {
  u16 i;
  ClearGraphicsBuffers();
  InitNamingScreenState();
  PlayMusic(MUSIC_NAMING_SCREEN);
  LZ77UnCompWram(gUnk_807A9EC, gBgVram.cbb0);
  CpuCopy16(gUnk_8081440, gPaletteBuffer, 512);
  for (i = 0; i < 20; i++)
    CpuCopy16(gUnk_8081640[i], gBgVram.cbb0 + 0xF000 + i * 64, 60);
  CpuCopy16(gUnk_8081F10, gBgVram.cbb0 + 0xF800, 1216);
  CpuCopy16(gUnk_8081AF0, gPaletteBuffer + 256, 512);
  LZ77UnCompWram(gUnk_807F2F0, gBgVram.cbb0 + 0x10000);
  CopyZeroTerminatedStringTilesToVRAMBuffer((u32*)(gBgVram.cbb0 + 0x8020), (u8*)gUnk_8DF8114->nameGlyphs, 0x901);
  RedrawNamingScreenText();
  SetVBlankCallback(NamingScreenVBlankCallback);
  WaitForVBlank();
  RedrawNamingScreen();

  while (1) {
    if (gNewButtons & START_BUTTON) {
      if (gUnk_8DF8114->keyboardMode != 5) {
        PlayMusic(SFX_MOVE_CURSOR);
        gUnk_8DF8114->keyboardMode = 5;
      }
      else if (gUnk_8DF8114->nameGlyphs[0] != 0x4081) {
        PlayMusic(SFX_SELECT);
        gUnk_8DF8114->finishedFlag = 1;
        DrawNamingScreenTopOam();
        return;
      }
      else
        PlayMusic(SFX_FORBIDDEN);
      gUnk_8DF8114->textScrollOffset = 0;
    }
    if (gNewButtons & A_BUTTON && gUnk_8DF8114->keyboardMode == 5) {
      if (gUnk_8DF8114->nameGlyphs[0] != 0x4081) {
        PlayMusic(SFX_SELECT);
        gUnk_8DF8114->finishedFlag = 1;
        DrawNamingScreenTopOam();
        return;
      }
      else
        PlayMusic(SFX_FORBIDDEN);
    }
    if (gRepeatedOrNewButtons & R_BUTTON) {
      if (gUnk_8DF8114->nameIndex < 8) {
        PlayMusic(SFX_MOVE_CURSOR);
        gUnk_8DF8114->nameIndex++;
      }
    }
    else if (gRepeatedOrNewButtons & L_BUTTON && gUnk_8DF8114->nameIndex) {
      PlayMusic(SFX_MOVE_CURSOR);
      gUnk_8DF8114->nameIndex--;
    }
    switch (gUnk_8DF8114->inputMode) {
      case 0:
        ScrollNamingScreenText();
        ProcessNamingKeyboardInput();
        break;
      case 1:
        if (gNewButtons & A_BUTTON) {
          if (gUnk_8DF8114->keyboardMode != 5)
            PlayMusic(SFX_SELECT);
          gUnk_8DF8114->cursorX = 0;
          gUnk_8DF8114->cursorY = 0;
          gUnk_8DF8114->inputMode = 0;
        }
        if (gNewButtons & B_BUTTON) {
          if (gUnk_8DF8114->keyboardMode == 5) {
            PlayMusic(SFX_CANCEL);
            gUnk_8DF8114->keyboardMode = 3;
            gUnk_8DF8114->cursorX = 0;
            gUnk_8DF8114->cursorY = 0;
            gUnk_8DF8114->inputMode = 0;
            gUnk_8DF8114->textScrollOffset = 0;
            RedrawNamingScreenText();
          }
          else {
            PlayMusic(SFX_SELECT);
            gUnk_8DF8114->cursorX = 0;
            gUnk_8DF8114->cursorY = 0;
            gUnk_8DF8114->inputMode = 0;
          }
        }
        if (gRepeatedOrNewButtons & DPAD_LEFT) {
          gUnk_8DF8114->inputMode = 0;
          gUnk_8DF8114->cursorX = 10;
          gUnk_8DF8114->keyboardMode = 3;
        }
        else if (gRepeatedOrNewButtons & DPAD_RIGHT) {
          gUnk_8DF8114->inputMode = 0;
          gUnk_8DF8114->cursorX = 0;
          gUnk_8DF8114->keyboardMode = 3;
        }
        break;
    }
    if (gUnk_8DF8114->keyboardMode == 5)
      gUnk_8DF8114->inputMode = 1;
    DrawNamingScreenModeIcons();
    DrawNamingScreenTopOam();
    DrawNamingScreenScrollIndicators();
    DrawNamingScreenCursors();
    UpdateNamingScreenModeIconAnimation();
    UpdateNamingScreenAffineMatrices();
    switch (gUnk_8DF8114->zoomDirection) {
      case 0:
        gUnk_8DF8114->scaleX += 16;
        gUnk_8DF8114->scaleY += 16;
        if (gUnk_8DF8114->scaleX == 512)
          gUnk_8DF8114->zoomDirection = 1;
        break;
      case 1:
        gUnk_8DF8114->scaleX -= 16;
        gUnk_8DF8114->scaleY -= 16;
        if (gUnk_8DF8114->scaleX == 320)
          gUnk_8DF8114->zoomDirection = 0;
        break;
      default:
        gUnk_8DF8114->zoomDirection = 0;
        break;
    }
    LoadOam();
    WaitForVBlank();
  }
}

static void InitNamingScreenState (void) {
  u8 i;
  bzero(gSharedMem, 0x4314);
  strncpy((u8*)gUnk_8DF8114->nameGlyphs, gPlayerName, 19);
  for (i = 0; i < 8; i++)
    if (!gUnk_8DF8114->nameGlyphs[i]) {
      gUnk_8DF8114->nameGlyphs[i] = 0x4081;
    }
  gUnk_8DF8114->nameGlyphs[8] = 0;
  gUnk_8DF8114->scaleX = 256;
  gUnk_8DF8114->scaleY = 256;
  gUnk_8DF8114->keyboardMode = 3;
}
static void InsertSelectedCharIntoName (void) {
  u16 i;
  if (gUnk_8DF8114->keyboardMode == 5)
    return;
  gUnk_8DF8114->prevGlyphs[gUnk_8DF8114->nameIndex] = gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex];
  gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] = (&gUnk_8DF8114->textBuffer[0][gUnk_8DF8114->cursorX] + gUnk_8DF8114->cursorY * 11)->glyph;
  if (gUnk_8DF8114->nameIndex) {
    if (gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] == 0x4A81) {
      gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] = gUnk_8DF8114->prevGlyphs[gUnk_8DF8114->nameIndex];
      gUnk_8DF8114->nameIndex--;
      switch (gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex]) {
        case 0x4A83:
        case 0x4C83:
        case 0x4E83:
        case 0x5083:
        case 0x5281:
        case 0x5283:
        case 0x5481:
        case 0x5483:
        case 0x5683:
        case 0x5883:
        case 0x5A83:
        case 0x5C83:
        case 0x5E83:
        case 0x6083:
        case 0x6383:
        case 0x6583:
        case 0x6783:
        case 0x6E83:
        case 0x7183:
        case 0x7483:
        case 0x7783:
        case 0x7A83:
        case 0xA982:
        case 0xAB82:
        case 0xAD82:
        case 0xAF82:
        case 0xB182:
        case 0xB382:
        case 0xB582:
        case 0xB782:
        case 0xB982:
        case 0xBB82:
        case 0xBD82:
        case 0xBF82:
        case 0xC282:
        case 0xC482:
        case 0xC682:
        case 0xCD82:
        case 0xD082:
        case 0xD382:
        case 0xD682:
        case 0xD982:
          gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] += 256;
          break;
        case 0x4583:
          gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] = 0x9483;
          break;
        default:
          gUnk_8DF8114->nameIndex++;
          gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] = 0x4A81;
          break;
      }
    }
    else if (gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] == 0x4B81) {
      gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] = gUnk_8DF8114->prevGlyphs[gUnk_8DF8114->nameIndex];
      gUnk_8DF8114->nameIndex--;
      switch (gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex]) {
        case 0x6E83:
        case 0x7183:
        case 0x7483:
        case 0x7783:
        case 0x7A83:
        case 0xCD82:
        case 0xD082:
        case 0xD382:
        case 0xD682:
        case 0xD982:
          gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] += 512;
          break;
        default:
          gUnk_8DF8114->nameIndex++;
          gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] = 0x4B81;
          break;
      }
    }
    else if (gUnk_8DF8114->nameIndex > 7) {
      gUnk_8DF8114->nameIndex = 7;
      gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] = gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex + 1];
    }
  }
  for (i = 0; i < 8; i++) {
    if (i % 2)
      CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x8000 + (i / 2 * 4 + 2) * 32, gUnk_8DF8114->nameGlyphs[i], 0x901);
    else
      CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x8000 + (i / 2 * 4 + 1) * 32, gUnk_8DF8114->nameGlyphs[i], 0x901);
  }
  LoadCharblock2();
  if (gUnk_8DF8114->nameIndex <= 7)
    gUnk_8DF8114->nameIndex++;
  if (gUnk_8DF8114->nameIndex == 8)
    gUnk_8DF8114->keyboardMode = 5;
}


static void ProcessNamingKeyboardInput (void) {
  if (gRepeatedOrNewButtons & DPAD_UP) {
    PlayMusic(SFX_MOVE_CURSOR);
    if (gUnk_8DF8114->cursorY == 7)
      gUnk_8DF8114->cursorY = 6;
    else if (gUnk_8DF8114->cursorY > 0)
      gUnk_8DF8114->cursorY--;
    else if (!gUnk_8DF8114->textScrollOffset && gUnk_8DF8114->textScrollOffset + 154 >= strlen(g8DF8030[gUnk_8DF8114->keyboardMode]) / 2)
      gUnk_8DF8114->cursorY = 6;
  }
  if (gRepeatedOrNewButtons & DPAD_DOWN) {
    PlayMusic(SFX_MOVE_CURSOR);
    if (gUnk_8DF8114->cursorY == -1)
      gUnk_8DF8114->cursorY = 0;
    else if (gUnk_8DF8114->cursorY < 6)
      gUnk_8DF8114->cursorY++;
    else if (!gUnk_8DF8114->textScrollOffset && gUnk_8DF8114->textScrollOffset + 154 >= strlen(g8DF8030[gUnk_8DF8114->keyboardMode]) / 2)
      gUnk_8DF8114->cursorY = 0;
  }
  if (gRepeatedOrNewButtons & DPAD_LEFT) {
    PlayMusic(SFX_MOVE_CURSOR);
    if (gUnk_8DF8114->cursorX > 0) {
      if (gUnk_8DF8114->keyboardMode < 3 && gUnk_8DF8114->cursorX == 6)
        gUnk_8DF8114->cursorX -= 2;
      else
        gUnk_8DF8114->cursorX--;
    }
    else {
      gUnk_8DF8114->cursorX = 10;
      gUnk_8DF8114->inputMode = 1;
      gUnk_8DF8114->keyboardMode = 5;
    }
  }
  if (gRepeatedOrNewButtons & DPAD_RIGHT) {
    PlayMusic(SFX_MOVE_CURSOR);
    if (gUnk_8DF8114->cursorX < 10) {
      if (gUnk_8DF8114->keyboardMode < 3 && gUnk_8DF8114->cursorX == 4)
        gUnk_8DF8114->cursorX += 2;
      else
        gUnk_8DF8114->cursorX++;
    }
    else {
      gUnk_8DF8114->cursorX = 0;
      gUnk_8DF8114->inputMode = 1;
      gUnk_8DF8114->keyboardMode = 5;
    }
  }
  if (gRepeatedOrNewButtons & A_BUTTON) {
    PlayMusic(SFX_SELECT);
    if (gUnk_8DF8114->keyboardMode == 2) {
      if ((&gUnk_8DF8114->textBuffer[0][gUnk_8DF8114->cursorX] + gUnk_8DF8114->cursorY * 11)->glyph != 0x4081) {
        gUnk_8DF8114->keyboardMode = gUnk_8DF8114->cursorX + 6 + gUnk_8DF8114->cursorY * 11;
        gUnk_8DF8114->savedCursorX = gUnk_8DF8114->cursorX;
        gUnk_8DF8114->savedCursorY = gUnk_8DF8114->cursorY;
        gUnk_8DF8114->cursorX = 0;
        gUnk_8DF8114->cursorY = 0;
        gUnk_8DF8114->textScrollOffset = 0;
      }
      else {
        InsertSelectedCharIntoName();
      }
      RedrawNamingScreenText();
    }
    else {
      InsertSelectedCharIntoName();
      if (gUnk_8DF8114->keyboardMode > 5) {
        gUnk_8DF8114->keyboardMode = 2;
        gUnk_8DF8114->cursorX = gUnk_8DF8114->savedCursorX;
        gUnk_8DF8114->cursorY = gUnk_8DF8114->savedCursorY;
        gUnk_8DF8114->textScrollOffset = 0;
        RedrawNamingScreenText();
      }
    }
  }
  if (gRepeatedOrNewButtons & B_BUTTON) {
    if (gUnk_8DF8114->keyboardMode > 5) {
      gUnk_8DF8114->keyboardMode = 2;
      gUnk_8DF8114->cursorX = gUnk_8DF8114->savedCursorX;
      gUnk_8DF8114->cursorY = gUnk_8DF8114->savedCursorY;
      gUnk_8DF8114->textScrollOffset = 0;
      RedrawNamingScreenText();
    }
    else
      DeleteLastNameChar();
  }
}


static void ScrollNamingScreenText (void) {
  if (strlen(g8DF8030[gUnk_8DF8114->keyboardMode]) <= 154 * 2)
    return;
  if (gRepeatedOrNewButtons & DPAD_UP && !gUnk_8DF8114->cursorY) {
    if (gUnk_8DF8114->textScrollOffset > 11)
      gUnk_8DF8114->textScrollOffset -= 11;
    else
      gUnk_8DF8114->textScrollOffset = 0;
  }
  if (gRepeatedOrNewButtons & DPAD_DOWN && gUnk_8DF8114->cursorY == 6) {
    if (gUnk_8DF8114->textScrollOffset + 165 < strlen(g8DF8030[gUnk_8DF8114->keyboardMode]) / 2)
      gUnk_8DF8114->textScrollOffset += 11;
    else
      gUnk_8DF8114->textScrollOffset = strlen(g8DF8030[gUnk_8DF8114->keyboardMode]) / 2 - 154;
  }
  if (gRepeatedOrNewButtons & 0xC0)
    RedrawNamingScreenText();
}

static void RedrawNamingScreenText (void) {
  if (!gUnk_8DF8114->textScrollOffset
    && gUnk_8DF8114->textScrollOffset + 154 > strlen(g8DF8030[gUnk_8DF8114->keyboardMode]) / 2
    && gUnk_8DF8114->keyboardMode != 5)
      bzero(gBgVram.cbb0 + 0x8620, 0x4D00);
  strncpy((u8*)gUnk_8DF8114->textBuffer, g8DF8030[gUnk_8DF8114->keyboardMode] + gUnk_8DF8114->textScrollOffset * 2, 308);
  CopyZeroTerminatedStringTilesToVRAMBuffer((u32*)(gBgVram.cbb0 + 0x8620), (u8*)gUnk_8DF8114->textBuffer, 0x901);
  LoadCharblock2();
}

static void DeleteLastNameChar (void) {
  if (gUnk_8DF8114->keyboardMode == 5)
    return;
  if (gUnk_8DF8114->nameIndex) {
    PlayMusic(SFX_CANCEL);
    gUnk_8DF8114->nameIndex--;
  }
  gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex] = 0x4081;
  if (gUnk_8DF8114->nameIndex & 1) // % 2 doesn't match; it reloads gUnk_8DF8114->unk2
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x8000 + (gUnk_8DF8114->nameIndex / 2 * 4 + 2) * 32, gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex], 0x901);
  else
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x8000 + (gUnk_8DF8114->nameIndex / 2 * 4 + 1) * 32, gUnk_8DF8114->nameGlyphs[gUnk_8DF8114->nameIndex], 0x901);
  LoadCharblock2();
}

struct NamingSpriteGroup {
  u8 duration;
  u8 spriteCount;
  u8 filler2[2];
  struct OamTriple {
    u16 attr0;
    u16 attr1;
    u16 attr2;
  }* sprites;
} extern * gUnk_8DF7FD4[];

extern u16 gOamBuffer[];

__attribute__((section(".text_8006B40")))
void DrawNamingScreenTopOam (void) {
  u16 ip;
  u16 j;
  u16 i;

  ip = 10;
  if (gUnk_8DF8114->finishedFlag == 1) {
    for (j = 0; j < gUnk_8DF7FD4[11]->spriteCount; j++, ip++) {
      ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[11]->sprites[j].attr0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[11]->sprites[j].attr1;
      ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[11]->sprites[j].attr2 | 0x400;
    }
    LoadOam();
    gUnk_8DF8114->nameGlyphs[8] = 0;
    for (i = 7; gUnk_8DF8114->nameGlyphs[i] == 0x4081 || gUnk_8DF8114->nameGlyphs[i] == 0; i--)
      gUnk_8DF8114->nameGlyphs[i] = 0;
    strncpy((char *)gPlayerName, (char *)gUnk_8DF8114->nameGlyphs, 19);
    FadeOutNamingScreen();
  } else {
    for (j = 0; j < gUnk_8DF7FD4[10]->spriteCount; j++, ip++) {
      ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[10]->sprites[j].attr0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[10]->sprites[j].attr1;
      ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[10]->sprites[j].attr2 | 0x400;
    }
  }
}
/*
void DrawNamingScreenModeIcons (void) {
  u16 ip = 0;
  if (gUnk_8DF8114->unk32 == 5) {
    u16 i, j;
    for (i = 0; i < 5; i++) {
      for (j = 0; j < gUnk_8DF7FD4[i]->unk1; j++, ip++) {
        gOamBuffer[ip][0] = gUnk_8DF7FD4[i]->sprites[j].unk0;
        gOamBuffer[ip][1] = gUnk_8DF7FD4[i]->sprites[j].unk2;
        gOamBuffer[ip][2] = gUnk_8DF7FD4[i]->sprites[j].unk4 | 0x400;
      }
    }
  }
  else if (gUnk_8DF8114->unk32 < 5) {
    u16 i, j;
    for (i = 0; i < 5; i++) {
      for (j = 0; j < gUnk_8DF7FD4[i]->unk1; j++, ip++) {
        gOamBuffer[ip][0] = gUnk_8DF7FD4[i]->sprites[j].unk0;
        gOamBuffer[ip][1] = gUnk_8DF7FD4[i]->sprites[j].unk2;
        gOamBuffer[ip][2] = gUnk_8DF7FD4[i]->sprites[j].unk4 | 0x400;
      }
    }
  }
  else {
    u16 i, j;
    for (i = 0; i < 5; i++) {
      for (j = 0; j < gUnk_8DF7FD4[i]->unk1; j++, ip++) {
        gOamBuffer[ip][0] = gUnk_8DF7FD4[i]->sprites[j].unk0;
        gOamBuffer[ip][1] = gUnk_8DF7FD4[i]->sprites[j].unk2;
        gOamBuffer[ip][2] = gUnk_8DF7FD4[i]->sprites[j].unk4 | 0x400;
      }
    }
  }
}
*/

// Placed in its own section so it lands at 0x080074CC between the
// still-asm helpers in asm/naming_screen.s (see ldscript.ld).
__attribute__((section(".text_80074CC")))
void NamingScreenVBlankCallback (void) {
  u16 i;
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  REG_BG1CNT = 0x1F09;
  REG_BG2CNT = 0x1E02;
  REG_IME = 1;
  REG_IE = 1;
  REG_DISPSTAT = 8;
  REG_DISPCNT = 0x1600;
  gBLDCNT = 0x610;
  gBLDALPHA = 0xC0A;
  LoadBlendingRegs();
  gBG1HOFS = 0;
  gBG1VOFS = 0;
  gBG2HOFS = 0;
  gBG2VOFS = 0;
  LoadBgOffsets();
}

__attribute__((section(".text_8006E84")))
void DrawNamingScreenCursors (void) {
  u16 ip = 23;
  u16 j;
  u32 big;
  u32 d;
  u32 eight;
  if (gUnk_8DF8114->inputMode == 0) {
    for (j = 0; j < gUnk_8DF7FD4[14]->spriteCount; j++, ip++) {
      ((u32 *)gOamBuffer)[ip * 2] = gUnk_8DF7FD4[14]->sprites[j].attr0 | 0x300
        | ((((gUnk_8DF8114->cursorX << 4) + 3) << 16) & 0x01FF0000)
        | (((gUnk_8DF8114->cursorY << 4) + 0x1F) & 0xFF)
        | ((u32)gUnk_8DF7FD4[14]->sprites[j].attr1 << 16);
      ((u16 *)gOamBuffer)[ip * 4 + 2] = gUnk_8DF7FD4[14]->sprites[j].attr2;
    }
  } else {
    for (j = 0; j < gUnk_8DF7FD4[14]->spriteCount; j++, ip++) {
      ((u16 *)gOamBuffer)[ip * 4] = 0xA0;
      ((u16 *)gOamBuffer)[ip * 4 + 1] = 0xF0;
      ((u16 *)gOamBuffer)[ip * 4 + 2] = 0xC00;
    }
  }
  if (gUnk_8DF8114->nameIndex <= 7) {
    for (j = 0; j < gUnk_8DF7FD4[21]->spriteCount; j++, ip++) {
      ((u32 *)gOamBuffer)[ip * 2] = gUnk_8DF7FD4[21]->sprites[j].attr0 | 0x8400
        | ((((gUnk_8DF8114->nameIndex << 19) + 0x400000) & 0x01FF0000) | (big = 0x2000000))
        | ((d = (((u32)gUnk_8DF7FD4[21]->sprites[j].attr1 & 0x3FFF) << 16)) | (eight = 8));
      ((u16 *)gOamBuffer)[ip * 4 + 2] = gUnk_8DF7FD4[21]->sprites[j].attr2 | 0x400;
    }
  } else {
    for (j = 0; j < gUnk_8DF7FD4[21]->spriteCount; j++, ip++) {
      ((u16 *)gOamBuffer)[ip * 4] = 0xA0;
      ((u16 *)gOamBuffer)[ip * 4 + 1] = 0xF0;
      ((u16 *)gOamBuffer)[ip * 4 + 2] = 0xC00;
    }
  }
}

__attribute__((section(".text_8007068")))
void UpdateNamingScreenModeIconAnimation (void) {
  struct NamingScreenState *s;
  struct NamingScreenState *t;
  struct NamingScreenState *h;
  struct NamingSpriteGroup **tbl;
  u16 idx;
  u16 tmp;
  u16 ip;
  u16 j;
  ip = 25;
  for (j = 0; j <= 8; j++, ip++) {
    ((u16 (*)[4])gOamBuffer)[ip][0] = 0xA0;
    ((u16 (*)[4])gOamBuffer)[ip][1] = 0xF0;
    ((u16 (*)[4])gOamBuffer)[ip][2] = 0xC00;
  }
  ip = 25;
  h = gUnk_8DF8114;
  if (h->inputMode == 1) {
    if (h->keyboardMode <= 5) {
      if (h->animTimer == gUnk_8DF7FD4[h->keyboardMode + 15][h->animFrame].duration) {
        h->animTimer = 0;
        gUnk_8DF8114->animFrame++;
      } else {
        gUnk_8DF8114->animTimer++;
      }
      if (gUnk_8DF7FD4[gUnk_8DF8114->keyboardMode + 15][gUnk_8DF8114->animFrame].duration == 0)
        gUnk_8DF8114->animFrame = 0;
      j = 0;
      if (j < gUnk_8DF7FD4[gUnk_8DF8114->keyboardMode + 15][gUnk_8DF8114->animFrame].spriteCount) {
      do {
        ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[(s = gUnk_8DF8114)->keyboardMode + 15][s->animFrame].sprites[j].attr0;
        ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[s->keyboardMode + 15][s->animFrame].sprites[j].attr1;
        ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[s->keyboardMode + 15][s->animFrame].sprites[j].attr2;
        j++; ip++;
      } while (j < gUnk_8DF7FD4[s->keyboardMode + 15][s->animFrame].spriteCount);
      }
    } else {
      /* The do-while(0) nesting depths below are load-bearing: they add
         loop-depth ref weighting for tbl/idx so global allocation assigns
         tbl=r2, idx=r3, h=r4 as in retail. The idx guards and the
         tmp restore keep idx from being constant-folded into the table
         address (tbl+68) and kill the CSEd address across the join, so
         both uses recompute idx*4 from the idx register. */
      do { do { do { do { do { do { do { do { do { do { do { do { do { tbl = gUnk_8DF7FD4; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
      do { do { do { do { do { do { do { do { do { do { idx = 17; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
      do { do { if (idx == 18) idx = j;
      if (idx == 19) idx = j; } while (0); } while (0);
      if (h->animTimer == tbl[idx][h->animFrame].duration) {
        h->animTimer = 0;
        gUnk_8DF8114->animFrame++;
      } else {
        gUnk_8DF8114->animTimer++;
      }
      tmp = idx; idx = j; idx = tmp;
      if (tbl[idx][(t = gUnk_8DF8114)->animFrame].duration == 0)
        t->animFrame = 0;
      j = 0;
      if (j < tbl[idx][gUnk_8DF8114->animFrame].spriteCount) {
      do {
        ((u16 (*)[4])gOamBuffer)[ip][0] = tbl[idx][(t = gUnk_8DF8114)->animFrame].sprites[j].attr0;
        ((u16 (*)[4])gOamBuffer)[ip][1] = tbl[idx][t->animFrame].sprites[j].attr1;
        ((u16 (*)[4])gOamBuffer)[ip][2] = tbl[idx][t->animFrame].sprites[j].attr2;
        j++; ip++;
      } while (j < tbl[idx][t->animFrame].spriteCount);
      }
    }
  }
}

__attribute__((section(".text_80072A8")))
void FadeOutNamingScreen (void) {
  u16 i;
  u16 timer = 6;
  u16 step = timer;
  gBLDCNT = 0x6D6;
  gBLDALPHA = 0xC0A;
  gBLDY = 0;
  gUnk_8DF8114->nameIndex = 8;
  DrawNamingScreenCursors();
  LoadOam();
  for (i = 0; i <= 0x1D; i++)
    WaitForVBlank();
  FadeOutMusic(8);
  for (i = 0; i < step * 25; i++) {
    if (gBLDY <= 0xF) {
      if (timer != 0)
        timer--;
      else {
        gBLDY++;
        LoadBlendingRegs();
        timer = step;
      }
    }
    WaitForVBlank();
  }
}

/* Retail pads this function to the next 4-byte boundary with 0x0000
   rather than the assembler's default Thumb nop padding. */
__attribute__((section(".text_80072A8")))
const u16 Padding80072A8 = 0;

extern const s16 sin_cos_table[];
s16 fix_mul (s16, s16);
s16 fix_inverse (s16);

__attribute__((section(".text_8007350")))
void UpdateNamingScreenAffineMatrices (void) {
  u16 *oam;
  u16 a = fix_mul(sin_cos_table[gUnk_8DF8114->angle + 64], fix_inverse((s16)gUnk_8DF8114->scaleX));
  u16 b = fix_mul(sin_cos_table[gUnk_8DF8114->angle], fix_inverse((s16)gUnk_8DF8114->scaleX));
  u16 c = fix_mul(-sin_cos_table[gUnk_8DF8114->angle], fix_inverse((s16)gUnk_8DF8114->scaleY));
  u16 d = fix_mul(sin_cos_table[gUnk_8DF8114->angle + 64], fix_inverse((s16)gUnk_8DF8114->scaleY));
  oam = (u16 *)((u8 *)gOamBuffer + 6);
  oam[0] = a;
  oam[4] = b;
  oam[8] = c;
  oam[12] = d;
  {
    u16 e = fix_mul(sin_cos_table[64], fix_inverse(320));
    u16 f = fix_mul(sin_cos_table[0], fix_inverse(320));
    u16 g = fix_mul(-sin_cos_table[0], fix_inverse(320));
    u16 h = fix_mul(sin_cos_table[64], fix_inverse(320));
    oam[16] = e;
    oam[20] = f;
    oam[24] = g;
    oam[28] = h;
  }
}

// Placed in its own section so it lands at 0x080075B0 after the
// still-asm helpers in asm/naming_screen.s (see ldscript.ld).
__attribute__((section(".text_80075B0")))
void RedrawNamingScreen (void) {
  DrawNamingScreenModeIcons();
  DrawNamingScreenTopOam();
  DrawNamingScreenScrollIndicators();
  DrawNamingScreenCursors();
  UpdateNamingScreenModeIconAnimation();
  UpdateNamingScreenAffineMatrices();
  LoadOam();
  LoadVRAM();
  LoadPalettes();
}

/* Retail pads this function to the next 4-byte boundary with 0x0000
   rather than the assembler's default Thumb nop padding. */
__attribute__((section(".text_80075B0")))
const u16 Padding80075B0 = 0;

void DrawNamingScreenModeIcons (void) {
  u16 ip;
  u16 i;
  u16 j;
  ip = 0;
  if (gUnk_8DF8114->keyboardMode == 5) {
    for (i = 0; i < 5; i++) {
      for (j = 0; j < gUnk_8DF7FD4[i]->spriteCount; j++, ip++) {
        ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[i]->sprites[j].attr0;
        ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[i]->sprites[j].attr1;
        ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[i]->sprites[j].attr2 | 0x400;
      }
    }
  } else if (gUnk_8DF8114->keyboardMode < 5) {
    for (i = 0; i < 5; i++) {
      for (j = 0; j < gUnk_8DF7FD4[i]->spriteCount; j++, ip++) {
        ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[i]->sprites[j].attr0;
        ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[i]->sprites[j].attr1;
        ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[i]->sprites[j].attr2 | 0x400;
      }
    }
  } else {
    for (i = 0; i < 5; i++) {
      if (i != 2) {
        for (j = 0; j < gUnk_8DF7FD4[i]->spriteCount; j++, ip++) {
          ((u16 (*)[4])gOamBuffer)[ip][0] = gUnk_8DF7FD4[i]->sprites[j].attr0;
          ((u16 (*)[4])gOamBuffer)[ip][1] = gUnk_8DF7FD4[i]->sprites[j].attr1;
          ((u16 (*)[4])gOamBuffer)[ip][2] = gUnk_8DF7FD4[i]->sprites[j].attr2 | 0x400;
        }
      }
    }
    for (j = 0; j < gUnk_8DF7FD4[7]->spriteCount; j++, ip++) {
      u16 *d0 = &((u16 (*)[4])gOamBuffer)[ip][0];
      struct OamTriple *p = (struct OamTriple *)((u32)(j * sizeof(struct OamTriple)) + (u32)gUnk_8DF7FD4[7]->sprites);
      *d0 = p->attr0;
      ((u16 (*)[4])gOamBuffer)[ip][1] = p->attr1;
      ((u16 (*)[4])gOamBuffer)[ip][2] = p->attr2 | 0x400;
    }
  }
}

__attribute__((section(".text_800759C")))
void ClearPlayerName (void) {
  bzero(gPlayerName, 19);
}
asm(".align 2, 0");
