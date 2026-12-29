#include "global.h"
#include "ui_mods.h"
#include "mods.h"
#include "mod_settings.h"

static CONST_DATA unsigned char gTrapTextA[] = _(
  "{ENG}"
    "{CARD_1}\n"
    "was the trap.\p"
    "But, it had no effect on\n"
    "{CARD_2}."
  "{FRE}"
    "{CARD_1}\n"
    "était le piège.\p"
    "Mais le piège n'a eu aucun\n"
    "effet sur\n"
    "{CARD_2}."
  "{GER}"
    "{CARD_1}\n"
    "war die Falle.\p"
    "Aber sie hatte keine\n"
    "Wirkung auf\n"
    "{CARD_2}."
  "{ITA}"
    "{CARD_1}\n"
    "era la trappola.\p"
    "Ma non ha avuto\n"
    "effetto su\n"
    "{CARD_2}."
  "{SPA}"
    "{CARD_1}\n"
    "era la trampa.\p"
    "Pero no tiene ningún\n"
    "efecto en\n"
    "{CARD_2}."
  "{JAP}"
    "トラップは、{CARD_1}だった\p"
    "しかし{CARD_2}には効かなかった"
  "{TEXT_END}"
  "\p"
);
static CONST_DATA unsigned char * CONST_DATA gText_TrapHadNoEffect = gTrapTextA;
static CONST_DATA unsigned char gBoardActionTable[][5] = {
  {0, 2, 2, 2, 2},
  {1, 0, 2, 2, 2},
  {1, 1, 0, 2, 2},
  {1, 1, 1, 0, 2},
  {1, 1, 1, 1, 0}
};
static CONST_DATA unsigned char gBg2OffsetThresholdsB[] = {76, 92, 92, 92, 138,
#if MOD_OPPONENT_HAND_SCROLL
  OPPONENT_HAND_VOFS,
#endif
};
static CONST_DATA signed short gBg2OffsetThresholds[] = {76, 92, 92, 92, 138};
static CONST_DATA unsigned char gDigitCharStrings[] = _("0123456789　");
static CONST_DATA unsigned char gText_Facedown[] = _(
  "{ENG}"
    "    facedown"
  "{FRE}"
    " face cachée"
  "{GER}"
    "    verdeckt"
  "{ITA}"
    "     coperta"
  "{SPA}"
    " hacia abajo"
  "{JAP}"
    "ふせ"
  "{TEXT_END}"
);
static CONST_DATA unsigned char gStringTilesB[] = _(
  "{ENG}"
    "            "
  "{FRE}"
    "            "
  "{GER}"
    "            "
  "{ITA}"
    "            "
  "{SPA}"
    "            "
  "{JAP}"
    "　　"
  "{TEXT_END}"
);


extern u8* gCardTextPtrTable[];





extern u8 gDuelBackgroundRow;

void InitTextboxDisplay (void);
void RunTextRenderTask (struct DuelTextbox*);
void UpdateDuelGfxExceptField (void);
void WaitForVBlank (void);
void FlushDuelBoardGfx (void);
void UpdateBoardCursorOam (void);
u32 CanPlayerSeeCard (u8 y, u8 x);
void DisplayCardNameInInfoBar (void);
void DisplayCardLevelInInfoBar (void);
void DisplayCardAtkDefInInfoBar (void);
void DisplayCardAttrTypeInInfoBar (void);
void DisplayCardFacedownIndicatorInInfoBar (void);
void CopySwordTile (void*);
void CopyShieldTile (void*);
void CopyStarTile (void*);
void CopyAttributeIconTiles (u8, u8*);
void CopyAttributeIconPal (u8, u16*);
void CopyTypeIconTiles (u8, u8*);
void CopyTypeIconPal (u8, u16*);
u32 CanOpponentSeeCard (u8, u8);
void UpdateBMenuHighlight(u8);


void DisplayDuelTextStringWithCards (u8* textPtr, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
  struct DuelTextbox textbox;
  textbox.textCursor = 0;
  textbox.tileCursor = 0;
  textbox.mode = 0;
  textbox.textBuffer = textPtr;
  textbox.blinkFrameCounter = 0;
  textbox.glyphOffset = 0;
  textbox.cardArg1 = arg1;
  textbox.cardArg2 = arg2;
  textbox.cardArg3 = arg3;
  textbox.cardArg4 = arg4;
  InitTextboxDisplay();
  RunTextRenderTask(&textbox);
  UpdateDuelGfxExceptField();
}

void ShowCardEffectTextForCard (u16 arg0, u16 arg1) {
  struct DuelTextbox textbox;
  u8* temp = gCardTextPtrTable[arg0];
  textbox.textCursor = 0;
  textbox.tileCursor = 0;
  textbox.mode = 0;
  textbox.textBuffer = temp;
  textbox.blinkFrameCounter = 0;
  textbox.glyphOffset = 0;
  textbox.cardArg1 = arg0;
  textbox.cardArg2 = arg1;
  textbox.cardArg3 = 0;
  textbox.cardArg4 = 0;
  InitTextboxDisplay();
  RunTextRenderTask(&textbox);
  UpdateDuelGfxExceptField();
}

void DisplayTrapHadNoEffectText (u16 arg0, u16 arg1) {
  struct DuelTextbox textbox;
  u8* temp = gText_TrapHadNoEffect;
  textbox.textCursor = 0;
  textbox.tileCursor = 0;
  textbox.mode = 0;
  textbox.textBuffer = temp;
  textbox.blinkFrameCounter = 0;
  textbox.glyphOffset = 0;
  textbox.cardArg1 = arg0;
  textbox.cardArg2 = arg1;
  textbox.cardArg3 = 0;
  textbox.cardArg4 = 0;
  InitTextboxDisplay();
  RunTextRenderTask(&textbox);
  UpdateDuelGfxExceptField();
}

void RedrawDuelGfxExceptField (void) {
  UpdateDuelGfxExceptField();
}

u32 AdjustBackgroundBeforeTurnStart (u8 arg0) {
  return gBG2VOFS = gBg2OffsetThresholdsB[arg0];
}

void DecreaseBg2VofsToCursorRow (u8 arg0) {
  while (!MOD_ON(NO_VISUAL_SCANNER) && gBG2VOFS > gBg2OffsetThresholds[arg0] + 256) {
    gBG2VOFS -= 256;
    UpdateAllFieldMiniCardOamPositions();
    WaitForVBlank();
    FlushDuelBoardGfx();
  }
  gBG2VOFS = gBg2OffsetThresholds[arg0];
  UpdateAllFieldMiniCardOamPositions();
  UpdateBoardCursorOam();
  WaitForVBlank();
  FlushDuelBoardGfx();
}

void IncreaseBg2VofsToCursorRow (u8 arg0) {
  while (!MOD_ON(NO_VISUAL_SCANNER) && gBG2VOFS < gBg2OffsetThresholds[arg0] - 256) {
    gBG2VOFS += 256;
    UpdateAllFieldMiniCardOamPositions();
    WaitForVBlank();
    FlushDuelBoardGfx();
  }
  gBG2VOFS = gBg2OffsetThresholds[arg0];
  UpdateAllFieldMiniCardOamPositions();
  UpdateBoardCursorOam();
  WaitForVBlank();
  FlushDuelBoardGfx();
}

void ResetBackgroundRowToHandRow (void) {
  gDuelBackgroundRow = 4;
}

void AdjustBackgroundForCursorRowChange (u8 arg0, u8 arg1) {
  gDuelBackgroundRow = arg1;
#if MOD_OPPONENT_HAND_SCROLL /* the table stops at the player's hand */
  if (arg0 == OPPONENT_HAND_ROW || arg1 == OPPONENT_HAND_ROW) {
    ScrollForOpponentHand(arg0, arg1);
    return;
  }
#endif
  switch (gBoardActionTable[arg0][arg1]) {
    case 0:
      UpdateBoardCursorOam();
      WaitForVBlank();
      FlushDuelBoardGfx();
      break;
    case 1:
      DecreaseBg2VofsToCursorRow(arg1);
      break;
    case 2:
      IncreaseBg2VofsToCursorRow(arg1);
      break;
  }
}

// LYN_REPLACEMENT(DecreaseBg2VofsToCursorRow)
// void DecreaseBg2VofsToCursorRow__Replacement (u8 arg0) {
//   if (gRuntimeConfig.turn_off_visual_scanner == TRUE) {
//     gBG2VOFS = gBg2OffsetThresholds[arg0];
//     UpdateAllFieldMiniCardOamPositions();
//     UpdateBoardCursorOam();
//     WaitForVBlank();
//     FlushDuelBoardGfx();
//     return;
//   }

//   while (gBG2VOFS > gBg2OffsetThresholds[arg0] + 256) {
//     gBG2VOFS -= 256;
//     UpdateAllFieldMiniCardOamPositions();
//     WaitForVBlank();
//     FlushDuelBoardGfx();
//   }
//   gBG2VOFS = gBg2OffsetThresholds[arg0];
//   UpdateAllFieldMiniCardOamPositions();
//   UpdateBoardCursorOam();
//   WaitForVBlank();
//   FlushDuelBoardGfx();
// }

// LYN_REPLACEMENT(IncreaseBg2VofsToCursorRow)
// void IncreaseBg2VofsToCursorRow__Replacement (u8 arg0) {
//   if (gRuntimeConfig.turn_off_visual_scanner == TRUE) {
//     gBG2VOFS = gBg2OffsetThresholds[arg0];
//     UpdateAllFieldMiniCardOamPositions();
//     UpdateBoardCursorOam();
//     WaitForVBlank();
//     FlushDuelBoardGfx();
//     return;
//   }

//   while (gBG2VOFS < gBg2OffsetThresholds[arg0] - 256) {
//     gBG2VOFS += 256;
//     UpdateAllFieldMiniCardOamPositions();
//     WaitForVBlank();
//     FlushDuelBoardGfx();
//   }
//   gBG2VOFS = gBg2OffsetThresholds[arg0];
//   UpdateAllFieldMiniCardOamPositions();
//   UpdateBoardCursorOam();
//   WaitForVBlank();
//   FlushDuelBoardGfx();
// }

#if MOD_OPPONENT_HAND_SCROLL
#define CURSOR_CARD CardAtCursor(gDuelCursor.currentY, gDuelCursor.currentX)
#else
#define CURSOR_CARD gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]
#endif
void DisplayCardInfoBar (void) {
  if (CanPlayerSeeCard(gDuelCursor.currentY, gDuelCursor.currentX) == 1) {
    gStatMod.card = CURSOR_CARD->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(CURSOR_CARD);
    SetFinalStat(&gStatMod);
  }
  else {
    SetCardInfo(CARD_NONE);
  }
  DisplayCardNameInInfoBar();
  DisplayCardLevelInInfoBar();
  DisplayCardAtkDefInInfoBar();
  DisplayCardAttrTypeInInfoBar();
  DisplayCardFacedownIndicatorInInfoBar();
}

void DisplayCardNameInInfoBar (void) {
  u8 buffer[32];
  u8 i, r3;
  const unsigned char* name;
  for (i = 0; i < 15; i++)
    CpuCopy16(gBgVram.cbb0 + 0x8000, gBgVram.cbb0 + 0x81E0 + i * 32, 32);
  name = GetCurrentLanguageString(gCardInfo.name);
  i = 0;
  r3 = 0;
  // r3 < (32 - 1) / 2
  // if all characters are special, the buffer can hold 15 of them
  // 1 byte is reserved for the null terminator
  while (r3 < 15 && *name && *name != '$') {
    u8 temp = *name;
    if (temp > 127) {
      buffer[i] = temp;
      i++;
      name++;
    }
    buffer[i] = *name;
    i++;
    name++;
    r3++;
  }
  buffer[i] = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x81E0, buffer, 0x801);
}

void DisplayCardAtkDefInInfoBar (void) {
  u8 i = 0;
  ConvertU16ToDigitBuffer(gCardInfo.atk, DIGIT_FLAG_NONE);
  if (gCardInfo.atk != 0xFFFF && gDigitBufferU16[0] == DIGIT_TERMINATOR) {
    i = 1;
    CopySwordTile(gBgVram.cbb0 + 0x83C0);
  }
  // UB: pointer (gDigitCharStrings) converted from unsigned char* to unsigned short*
  // There's a possibility that text data was defined in assembly files, and the symbols externed in C
  for (; i < MAX_U16_DIGITS; i++) {
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x83C0 + i * 32, ((u16*)gDigitCharStrings)[gDigitBufferU16[i]], 0x801);
  }
  i = 0;
  ConvertU16ToDigitBuffer(gCardInfo.def, DIGIT_FLAG_NONE);
  if (gCardInfo.def != 0xFFFF && gDigitBufferU16[0] == DIGIT_TERMINATOR) {
    i = 1;
    CopyShieldTile(gBgVram.cbb0 + 0x8460);
  }
  for (; i < MAX_U16_DIGITS; i++)
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x8460 + i * 32, ((u16*)gDigitCharStrings)[gDigitBufferU16[i]], 0x801);
}

void DisplayCardLevelInInfoBar (void) {
  if (gCardInfo.level) {
    u8 i;
    CopyStarTile(gBgVram.cbb0 + 0x8040);
    ConvertU16ToDigitBuffer(gCardInfo.level, DIGIT_FLAG_ALIGN_LEFT);
    for (i = 0; i < 2; i++)
      CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x8040 + (i + 1) * 32, ((u16*)gDigitCharStrings)[gDigitBufferU16[i]], 0x801);
  }
  else {
    CpuCopy16(gBgVram.cbb0 + 0x8000, gBgVram.cbb0 + 0x8040, 32);
    CpuCopy16(gBgVram.cbb0 + 0x8000, gBgVram.cbb0 + 0x8060, 32);
    CpuCopy16(gBgVram.cbb0 + 0x8000, gBgVram.cbb0 + 0x8080, 32);
  }
}

void DisplayCardAttrTypeInInfoBar (void) {
  CopyAttributeIconTiles(gCardInfo.attribute, gBgVram.cbb0 + 0x8580);
  CopyAttributeIconPal(gCardInfo.attribute, gPaletteBuffer + 96);
  CopyTypeIconTiles(gCardInfo.type, gBgVram.cbb0 + 0x8500);
  CopyTypeIconPal(gCardInfo.type, gPaletteBuffer + 80);
}

void DisplayCardFacedownIndicatorInInfoBar (void) {
  if (!CanOpponentSeeCard(gDuelCursor.currentY, gDuelCursor.currentX))
    CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8600, gText_Facedown, 0x801);
  else
    CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8600, gStringTilesB, 0x801);
}
