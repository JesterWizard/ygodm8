#include "global.h"
#include "debug_tools.h"
#include "mods.h"
#include "mod_settings.h"
#include "debug_menu.h"
#include "mods_audio.h"
#include "duel_mods.h"

enum DuelTextboxToken {
  MODE_TEXT, // normal text, no token
  MODE_WAIT_INPUT,
  MODE_CARD_NAME,
  MODE_3, // unused?
  MODE_PLAYER_NAME,
  MODE_CARD_DESCRIPTION, // description isn't needed for duel textboxes, maybe something else?
  MODE_CLEAR_TEXTBOX_AND_ADVANCE,
};


extern const unsigned char gFieldArenaTiles[];
extern const unsigned char gFieldForestTiles[];
extern const unsigned char gFieldWastelandTiles[];
extern const unsigned char gFieldMountainTiles[];
extern const unsigned char gFieldSogenTiles[];
extern const unsigned char gFieldUmiTiles[];
extern const unsigned char gFieldYamiTiles[];

//TODO: 1D array also works (as with any other tilemap)
extern const unsigned short gFieldArenaTilemap[][31];
extern const unsigned short gFieldForestTilemap[][31];
extern const unsigned short gFieldWastelandTilemap[][31];
extern const unsigned short gFieldMountainTilemap[][31];
extern const unsigned short gFieldSogenTilemap[][31];
extern const unsigned short gFieldUmiTilemap[][31];
extern const unsigned short gFieldYamiTilemap[][31];

extern const unsigned short gFieldArenaPalette[];
extern const unsigned short gFieldForestPalette[];
extern const unsigned short gFieldWastelandPalette[];
extern const unsigned short gFieldMountainPalette[];
extern const unsigned short gFieldSogenPalette[];
extern const unsigned short gFieldUmiPalette[];
extern const unsigned short gFieldYamiPalette[];

static const unsigned char* CONST_DATA gFieldTilePtrs[] = {
  gFieldArenaTiles,
  gFieldForestTiles,
  gFieldWastelandTiles,
  gFieldMountainTiles,
  gFieldSogenTiles,
  gFieldUmiTiles,
  gFieldYamiTiles
};

static const unsigned short (* CONST_DATA gFieldTileMapPtrs[])[31] = {
  gFieldArenaTilemap,
  gFieldForestTilemap,
  gFieldWastelandTilemap,
  gFieldMountainTilemap,
  gFieldSogenTilemap,
  gFieldUmiTilemap,
  gFieldYamiTilemap
};

static const unsigned short * CONST_DATA gFieldPalettePtrs[] = {
  gFieldArenaPalette,
  gFieldForestPalette,
  gFieldWastelandPalette,
  gFieldMountainPalette,
  gFieldSogenPalette,
  gFieldUmiPalette,
  gFieldYamiPalette
};

static CONST_DATA unsigned char gBlankTextTiles[] = _("　　　　　　　　");

// all spaces. empty duel text box before displaying actual text.
static CONST_DATA unsigned char gText_Spaces[] = _(
  "                            "
  "                            "
  "                            "
  "                             "
);

static CONST_DATA unsigned char sText_Digits[] = __("0123456789");

static CONST_DATA unsigned char gText_OneTribute[] = __(
  "{ENG}"
    "A single tribute is\n"
    "required."
  "{FRE}"
    "Un seul tribut\n"
    "est nécessaire."
  "{GER}"
    "Ein Tribut muss\n"
    "gezahlt werden."
  "{ITA}"
    "Occorre un singolo\n"
    "tributo."
  "{SPA}"
    "Se necesita un solo\n"
    "tributo."
  "{JAP}"
    "生けにえが1体必要です"
  "{TEXT_END}"
  "\p"
);

static CONST_DATA unsigned char gText_TwoTributes[] = _(
  "{ENG}"
    "Two tributes are\n"
    "required."
  "{FRE}"
    "Deux tributs sont\n"
    "nécessaires."
  "{GER}"
    "Zwei Tribute müssen\n"
    "gezahlt werden."
  "{ITA}"
    "Occorrono due\n"
    "tributi."
  "{SPA}"
    "Se necesitan dos tributos."
  "{JAP}"
    "生けにえが2体必要です"
  "{TEXT_END}"
  "\p"
);

static CONST_DATA unsigned char gText_ThreeTributes[] = _(
  "{ENG}"
    "Three tributes are\n"
    "required."
  "{FRE}"
    "Trois tributs sont\n"
    "nécessaires."
  "{GER}"
    "Drei Tribute müssen\n"
    "gezahlt werden."
  "{ITA}"
    "Occorrono tre\n"
    "tributi."
  "{SPA}"
    "Se necesitan tres tributos."
  "{JAP}"
    "生けにえが3体必要です"
  "{TEXT_END}"
  "\p"
);

static CONST_DATA unsigned char * CONST_DATA gText_NumTributesRequired[] = {
  gText_OneTribute,
  gText_TwoTributes,
  gText_ThreeTributes
};


extern u16 gNewButtons;
extern struct OamData gOamBuffer[];
extern unsigned char gCardNameWorkingBuffer[]; // working buffer for handling layout and wrap
extern unsigned char gCardNameRenderBuffer[]; // final render buffer for glyph blitting loop
extern const s16 sin_cos_table[];

extern u16 gDuelTextboxTiles[][30];


void InitTextboxDisplay (void);
void RunTextRenderTask (struct DuelTextbox*);
static void ClearTextboxAndAdvance (struct DuelTextbox*);


s16 fix_mul (s16, s16);
s16 fix_inverse (s16);

// must be declared as either int or u32 to match the assignments in UpdateAllDuelGfxAndField:
// gBG2VOFS = AdjustBackgroundBeforeTurnStart(gDuelCursor.currentY);
// gBG2VOFS = AdjustBackgroundBeforeTurnStart(1);
// (most likely due to implicit declarations?)
u32 AdjustBackgroundBeforeTurnStart (unsigned char);


void InitBg1InfoBarGfx (void);
void DisplayCardInfoBar (void);
void CopyBoardCursorGfxToBuffers (void);
void ResetBackgroundRowToHandRow (void);
void InitDuelCursor (void);
void UpdateAllDuelGfx (void);
void LoadAllDuelGfxBuffers (void);
/*
gFieldTilePtrs:
080DFDC4 gFieldArenaTiles
080E169C gFieldForestTiles
080E436C gFieldWastelandTiles
080E616C gFieldMountainTiles
080E7D58 gFieldSogenTiles
080E95A0 gFieldUmiTiles
080EAEBC gFieldYamiTiles

gFieldTileMapPtrs:
080EC6C4 gFieldArenaTilemap
080ECFF8 gFieldForestTilemap
080ED92C gFieldWastelandTilemap
080EE260 gFieldMountainTilemap
080EEB94 gFieldSogenTilemap
080EF4C8 gFieldUmiTilemap
080EFDFC gFieldYamiTilemap

gFieldPalettePtrs
080F0730 gFieldArenaPalette
080F0790 gFieldForestPalette
080F07F0 gFieldWastelandPalette
080F0850 gFieldMountainPalette
080F08B0 gFieldSogenPalette
080F0910 gFieldUmiPalette
080F0970 gFieldYamiPalette
*/

// todo: replace with affine struct
static void InitDuelOamAffineParams (void) {
  unsigned char i;
  for (i = 0; i < 128; i++)
    HideOamSprite(gOamBuffer + i);

  gOamBuffer[0].affineParam = fix_mul(sin_cos_table[64], fix_inverse(256));
  gOamBuffer[1].affineParam = fix_mul(sin_cos_table[0], fix_inverse(256));
  gOamBuffer[2].affineParam = fix_mul(-sin_cos_table[0], fix_inverse(256));
  gOamBuffer[3].affineParam = fix_mul(sin_cos_table[64], fix_inverse(256));

  gOamBuffer[4].affineParam = fix_mul(sin_cos_table[64], fix_inverse(256));
  gOamBuffer[5].affineParam = fix_mul(sin_cos_table[0], fix_inverse(256));
  gOamBuffer[6].affineParam = fix_mul(-sin_cos_table[0], fix_inverse(256));
  gOamBuffer[7].affineParam = fix_mul(sin_cos_table[64], fix_inverse(256));

  gOamBuffer[8].affineParam = fix_mul(sin_cos_table[128], fix_inverse(256));
  gOamBuffer[9].affineParam = fix_mul(sin_cos_table[64], fix_inverse(256));
  gOamBuffer[10].affineParam = fix_mul(-sin_cos_table[64], fix_inverse(256));
  gOamBuffer[11].affineParam = fix_mul(sin_cos_table[128], fix_inverse(256));
  gOamBuffer[8].affineParam = 0;
  gOamBuffer[9].affineParam = 256; //1.0 fixed point
  gOamBuffer[10].affineParam = -257;
  gOamBuffer[11].affineParam = 0;

  gOamBuffer[12].affineParam = fix_mul(sin_cos_table[0xC0], fix_inverse(256));
  gOamBuffer[13].affineParam = fix_mul(sin_cos_table[128], fix_inverse(256));
  gOamBuffer[14].affineParam = fix_mul(-sin_cos_table[128], fix_inverse(256));
  gOamBuffer[15].affineParam = fix_mul(sin_cos_table[0xC0], fix_inverse(256));
  gOamBuffer[12].affineParam = 0xFF00;
  gOamBuffer[13].affineParam = 0;
  gOamBuffer[14].affineParam = 0;
  gOamBuffer[15].affineParam = -257;

  gOamBuffer[16].affineParam = fix_mul(sin_cos_table[256], fix_inverse(256));
  gOamBuffer[17].affineParam = fix_mul(sin_cos_table[0xC0], fix_inverse(256));
  gOamBuffer[18].affineParam = fix_mul(-sin_cos_table[0xC0], fix_inverse(256));
  gOamBuffer[19].affineParam = fix_mul(sin_cos_table[256], fix_inverse(256));
}

void UpdateAllDuelGfxAndField (void) {
  unsigned char i, field;
  WaitForVBlank();
  DisableDisplay();
  field = gDuel.field;
  REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(27) | BGCNT_TXT256x512;
  HuffUnComp(gFieldTilePtrs[field], gBgVram.cbb0);
  CpuCopy16(gFieldPalettePtrs[field], gPaletteBuffer, 96);

  // copying 64 bytes from 62 byte array? (LoadOpponentHandFieldGfx does it right i think)
  // this results in the last tile-column of the background being made up of tiles meant for the next row.
  // however the last column is never seen on screen
  // copies past array (2D array) by copying 40 rows (there are only 38 rows)
  // is this UB?
  // TODO: i < 38; pass size of 62 to CpuCopy16
  for (i = 0; i < 40; i++)
    CpuCopy16(gFieldTileMapPtrs[field][i], gBgVram.cbb0 + 0xD800 + i * 64, 64);
  gBG2HOFS = 4;
  gBG2VOFS = AdjustBackgroundBeforeTurnStart(gDuelCursor.currentY);
  gBG2VOFS = AdjustBackgroundBeforeTurnStart(1);
  InitBg1InfoBarGfx();
  DisplayCardInfoBar();
  InitDuelOamAffineParams();
  RefreshAllFieldMiniCardsAndOam();
  CopyBoardCursorGfxToBuffers();
  WaitForVBlank();
  LoadVRAM();
  LoadBgOffsets();
  LoadOam();
  LoadPalettes();
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
  REG_BLDCNT = 0xD4;
  REG_BLDY = 10;
}

void FlushDuelBoardGfx (void) {
  LoadOam();
  LoadBgOffsets();
  CpuCopy32(gBgVram.cbb0 + 0x8040, (unsigned char*)BG_VRAM + 0x8040, 0x740);
  CpuCopy16(gPaletteBuffer + 0x50, (u16*)PLTT + 0x50, 0x40);
}

// flush textbox tiles to VRAM?
void FlushDuelTextboxTiles (void) {
  CpuCopy32(gBgVram.cbb0 + 0x87A0, (unsigned char*)BG_VRAM + 0x87A0, 0x1D00);
  CpuCopy32(gBgVram.cbb0 + 0xE800, (unsigned char*)BG_VRAM + 0xE800, 0x480);
#if MOD_DEBUG_MENU
  if (PuzzleClockChanged())
    DrawPuzzleClock();
#endif
}

void FlushDuelCardDetailGfx (void) {
  LoadBgOffsets();
  CpuCopy32(gBgVram.cbb0 + 0x87A0, (unsigned char*)BG_VRAM + 0x87A0, 0x160);
  CpuCopy32(gBgVram.cbb0 + 0xF000, (unsigned char*)BG_VRAM + 0xF000, 0x1000);
}

void InitDuelDisplay (void) {
  ResetBackgroundRowToHandRow();
  REG_DISPCNT = 0;
  InitDuelCursor();
  UpdateAllDuelGfx();
  SetVBlankCallback(LoadBgOffsets);
}

void UpdateAllDuelGfx (void) {
  WaitForVBlank();
  DisableDisplay();
  SetDuelFieldGfx(gDuel.field);
  //below this is same as UpdateDuelGfxExceptField
  InitBg1InfoBarGfx();
  DisplayCardInfoBar();
  InitDuelOamAffineParams();
  RefreshAllFieldMiniCardsAndOam();
  CopyBoardCursorGfxToBuffers();
  WaitForVBlank();
  LoadAllDuelGfxBuffers();
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
  REG_BLDCNT = 0xD4;
  REG_BLDY = 10;
}

void UpdateDuelGfxExceptField (void) {
#if MOD_CUSTOM_VOICES
  UpdateModVoiceDuck();
#endif
  InitBg1InfoBarGfx(); // init bg1 for b button menu and card details at the bottom
  DisplayCardInfoBar();
  InitDuelOamAffineParams();
  RefreshAllFieldMiniCardsAndOam();
  CopyBoardCursorGfxToBuffers();
  WaitForVBlank();
  LoadAllDuelGfxBuffers();
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
  REG_BLDCNT = 0xD4;
  REG_BLDY = 10;
}

void SetDuelFieldGfx (unsigned char field) {
  unsigned char i;
  REG_BG2CNT = 0x9B02;
  HuffUnComp(gFieldTilePtrs[field], gBgVram.cbb0);
  CpuCopy16(gFieldPalettePtrs[field], gPaletteBuffer, 96);
  // copying 64 bytes from 62 byte array? (see UpdateAllDuelGfxAndField comment)
  // TODO: i < 38; pass size of 62 to CpuCopy16
  for (i = 0; i < 40; i++)
    CpuCopy16(gFieldTileMapPtrs[field][i], gBgVram.cbb0 + 0xD800 + i * 64, 64);
  gBG2HOFS = 4;
  gBG2VOFS = AdjustBackgroundBeforeTurnStart(gDuelCursor.currentY);
}

void LoadAllDuelGfxBuffers (void) {
  LoadVRAM();
  LoadBgOffsets();
  LoadOam();
  LoadPalettes();
#if MOD_BOARD_HUD
  if (MOD_ON(BOARD_HUD))
    DrawDuelBoardHud();
#endif
#if MOD_BGM_TEMPO_THRESHOLD != 0
  UpdateDuelBgmTempoForLifePoints();
#endif
#if MOD_DEBUG_MENU
  if (IsTimedDuel())
    DrawPuzzleClock();
#endif
}

void HideOamSprite (struct OamData* oam) {
  oam->y = 192;
  oam->x = 448;
  oam->shape = 0;
  oam->size = 0;
  oam->tileNum = 0;
  oam->priority = 3;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->affineMode = 0;
}

void DisplayNumRequiredTributesTextbox (unsigned char numTributes) {
  struct DuelTextbox textbox;
  unsigned char* string = gText_NumTributesRequired[numTributes - 1];
  textbox.textCursor = 0;
  textbox.tileCursor = 0;
  textbox.mode = 0;
  textbox.textBuffer = string;
  textbox.blinkFrameCounter = 0;
  textbox.glyphOffset = 0;
  textbox.cardArg1 = 0;
  textbox.cardArg2 = 0;
  textbox.cardArg3 = 0;
  textbox.cardArg4 = 0;
  InitTextboxDisplay();
  RunTextRenderTask(&textbox);
  UpdateDuelGfxExceptField();
}

// processes control tokens from raw text (followed by a #)
// e.g. "$0#5% you saw it too%#0didn't you?#1..."
void RenderNextTextToken (struct DuelTextbox* textbox) {
  switch (textbox->textBuffer[textbox->textCursor]) {
    case '#':
      textbox->textCursor++;
      switch (textbox->textBuffer[textbox->textCursor]) {
        case '0': // line break
          textbox->textCursor++;
          if (textbox->tileCursor % 28)
            textbox->tileCursor = (textbox->tileCursor / 28 + 1) * 28;
          if (textbox->tileCursor > 84)
            textbox->tileCursor = 84;
          break;
        case '1':
          textbox->mode = MODE_WAIT_INPUT;
          break;
        case '2':
          textbox->mode = MODE_CARD_NAME;
          textbox->textCursor++;
          textbox->glyphOffset = 0;
          textbox->cardId = textbox->cardArg1;
          break;
        case '3':
          textbox->mode = MODE_CARD_NAME;
          textbox->textCursor++;
          textbox->glyphOffset = 0;
          textbox->cardId = textbox->cardArg2;
          break;
        case '4':
          textbox->mode = MODE_CLEAR_TEXTBOX_AND_ADVANCE;
          break;
        case '5':
          textbox->glyphOffset = 0;
          textbox->mode = MODE_PLAYER_NAME;
          textbox->textCursor++;
          break;
        case '6':
          textbox->glyphOffset = 0;
          textbox->mode = MODE_CARD_DESCRIPTION;
          textbox->cardId = textbox->cardArg3;
          textbox->textCursor++;
          break;
        case '7':
          textbox->glyphOffset = 0;
          textbox->mode = MODE_CARD_DESCRIPTION;
          textbox->cardId = textbox->cardArg4;
          textbox->textCursor++;
          break;
        case '8':
          {
            u32 i;
            for (i = textbox->textBuffer[textbox->textCursor + 1]; i; i--)
              WaitForVBlank();
          }
          textbox->textCursor += 2;
          break;
      }
      break;
    case '$':
      textbox->textCursor += GetCurrentLanguageStringOffset(textbox->textBuffer + textbox->textCursor);
      break;
    default:
      //macroize this? (basically the same code is in script.c)
      {
        u16 r3;
        if (textbox->textBuffer[textbox->textCursor] & 0x80) {
          r3 = textbox->textBuffer[textbox->textCursor + 1] << 8;
          r3 |= textbox->textBuffer[textbox->textCursor];
          textbox->textCursor += 2;
        }
        else switch (textbox->textBuffer[textbox->textCursor]) {
          case ' ': case '!': case '"': case '%': case '\'':
            case ',': case '-': case '.': case ':': case ';': case '?':
            case 'A' ... 'Z': case 'a' ... 'z':
                r3 = gCharWidthTable[textbox->textBuffer[textbox->textCursor] - ' '][1];
                r3 <<= 8;
                r3 |= gCharWidthTable[textbox->textBuffer[textbox->textCursor] - ' '][0];
                textbox->textCursor++;
                break;
            default:
                r3 = gCharWidthTable[0][1];
                r3 <<= 8;
                r3 |= gCharWidthTable[0][0];
                textbox->textCursor++;
                break;
        }
        if (textbox->tileCursor % 2)
          CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88C0 + textbox->tileCursor / 2 * 128, r3, 0x101);
        else
          CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0 + textbox->tileCursor / 2 * 128, r3, 0x101);
        textbox->tileCursor++;
      }
      break;
  }
}

//waiting for player to press A, B, or R to close text box.
void WaitForTextboxAdvanceInput (struct DuelTextbox* textbox) {
#if MOD_DEBUG_MENU
  if (gAiBothSides && gDuelType != DUEL_TYPE_LINK) {
    textbox->textCursor++;
    textbox->tileCursor = 0;
    textbox->blinkFrameCounter = 0;
    textbox->mode = 0;
    CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0, gText_Spaces, 0x101);
    return;
  }
#endif
  if (gNewButtons & (A_BUTTON | B_BUTTON | R_BUTTON)) {
    PlayMusic(SFX_DIALOGUE);
    textbox->textCursor++;
    textbox->tileCursor = 0;
    textbox->blinkFrameCounter = 0;
    textbox->mode = 0;
    CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0, gText_Spaces, 0x101);
  }
  else {
    switch (textbox->blinkFrameCounter++) {
      case 0:
        if (textbox->tileCursor % 2)
          CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88C0 + textbox->tileCursor / 2 * 128, 0xA081, 0x101);
        else
          CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0 + textbox->tileCursor / 2 * 128, 0xA081, 0x101);
        break;
      case 15:
        if (textbox->tileCursor % 2)
          CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88C0 + textbox->tileCursor / 2 * 128, 0x4081, 0x101);
        else
          CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0 + textbox->tileCursor / 2 * 128, 0x4081, 0x101);
        break;
      case 29:
        textbox->blinkFrameCounter = 0;
        break;
    }
  }
}

void RenderNextCardNameChar (struct DuelTextbox* textbox) {
  u32 r8;
  u16 r3;
  u16 r5;
  u16 r4;
  u16 r2;
  u16 sb;
  if (!textbox->glyphOffset) {
    SetCardInfo(textbox->cardId);
    r8 = 25;
    if (gLanguage == GERMAN) {
      if (textbox->cardId == MACHINE_CONVERSION_FACTORY)
        r8 = 26;
      if (textbox->cardId == MAN_EATING_TREASURE_CHEST)
        r8 = 27;
    }
    for (r3 = 0; r3 < 112; r3++)
      gCardNameWorkingBuffer[r3] = gCardNameRenderBuffer[r3] = 0;
    r3 = GetCurrentLanguageStringOffset(gCardInfo.name);
    r5 = 0;
    r4 = 0;
    r2 = 0;
    while (gCardInfo.name[r3] && gCardInfo.name[r3] != '$') {
      if (gCardInfo.name[r3] > 127) {
        gCardNameWorkingBuffer[r4] = gCardInfo.name[r3];
        r4++;
        r3++;
      }
      else if (gCardInfo.name[r3] == ' ' && r2 < 28) {
        r5 = r4;
        sb = r2;
      }
      gCardNameWorkingBuffer[r4] = gCardInfo.name[r3];
      r4++;
      r3++;
      r2++;
    }
    if (r2 > r8) {
      gCardNameWorkingBuffer[r5] = 0;
      r4 = r5 + 1;
      strcpy(gCardNameRenderBuffer, gCardNameWorkingBuffer);
      for (r2 = sb; r2 < 28; r2++) {
        gCardNameRenderBuffer[r5] = ' ';
        r5++;
      }
      strcpy(gCardNameRenderBuffer + r5, gCardNameWorkingBuffer + r4);
    }
    else {
      strcpy(gCardNameRenderBuffer, gCardNameWorkingBuffer);
    }
  }
  if (gCardNameRenderBuffer[textbox->glyphOffset] <= 127) {
    r3 = gCharWidthTable[gCardNameRenderBuffer[textbox->glyphOffset] - ' '][1];
    r3 <<= 8;
    r3 |= gCharWidthTable[gCardNameRenderBuffer[textbox->glyphOffset] - ' '][0];
    textbox->glyphOffset++;
  }
  else {
    r3 = gCardNameRenderBuffer[textbox->glyphOffset + 1];
    r3 <<= 8;
    r3 |= gCardNameRenderBuffer[textbox->glyphOffset];
    textbox->glyphOffset += 2;
  }
  if (textbox->tileCursor % 2)
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88C0 + textbox->tileCursor / 2 * 128, r3, 0x101);
  else
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0 + textbox->tileCursor / 2 * 128, r3, 0x101);
  textbox->tileCursor++;
  if (!gCardNameRenderBuffer[textbox->glyphOffset])
    textbox->mode = 0;
}

void RenderNextPlayerNameChar (struct DuelTextbox* textbox) {
  u16 r3;
  if (gPlayerName[textbox->glyphOffset] <= 127) {
    r3 = gCharWidthTable[gPlayerName[textbox->glyphOffset] - ' '][1];
    r3 <<= 8;
    r3 |= gCharWidthTable[gPlayerName[textbox->glyphOffset] - ' '][0];
    textbox->glyphOffset++;
  }
  else {
    r3 = gPlayerName[textbox->glyphOffset + 1];
    r3 <<= 8;
    r3 |= gPlayerName[textbox->glyphOffset];
    textbox->glyphOffset += 2;
  }
  if (textbox->tileCursor % 2)
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88C0 + textbox->tileCursor / 2 * 128, r3, 0x101);
  else
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0 + textbox->tileCursor / 2 * 128, r3, 0x101);
  textbox->tileCursor++;
  if (!gPlayerName[textbox->glyphOffset])
    textbox->mode = 0;
}

void RenderNextCardDescChar (struct DuelTextbox* textbox) {
  if (!textbox->glyphOffset) {
    ConvertU16ToDigitBuffer(textbox->cardId, DIGIT_FLAG_NONE);
    while (gDigitBufferU16[textbox->glyphOffset] == DIGIT_TERMINATOR)
      textbox->glyphOffset++;
  }
  if (textbox->tileCursor % 2) {
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88C0 + textbox->tileCursor / 2 * 128,
                sText_Digits[gDigitBufferU16[textbox->glyphOffset] * 2 + 1] << 8 | sText_Digits[gDigitBufferU16[textbox->glyphOffset] * 2],
                0x101);
  }
  else {
    CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0 + textbox->tileCursor / 2 * 128,
                sText_Digits[gDigitBufferU16[textbox->glyphOffset] * 2 + 1] << 8 | sText_Digits[gDigitBufferU16[textbox->glyphOffset] * 2],
                0x101);
  }
  textbox->tileCursor++;
  if (++textbox->glyphOffset == 5)
    textbox->mode = 0;
}

//TODO: rename InitTextboxDisplay to be the same
static inline void InitTextboxDisplay_inline (void) {
  unsigned char i;
  // copying 4 bytes past source buffer gDuelTextboxTiles?
  for (i = 0; i < 18; i++)
    CpuCopy32(gDuelTextboxTiles[i], gBgVram.cbb0 + 0xE800 + i * 64, 64);

  /*This is tile data for duel textbox border; it's all spaces so nothing appears*/
  /*It appears that they considered having such a border at one point*/
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x87A0, gBlankTextTiles, 0x801);

  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0, gText_Spaces, 0x101); //empty text box
  WaitForVBlank();
  FlushDuelTextboxTiles();
  REG_WINOUT = 30;
  REG_WIN1H = 0x3ED;
  REG_WIN1V = 0x438D;
  WaitForVBlank();
  *(vu8*)(0x4000049) = 54;
  REG_BLDY = 7;
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
}

static inline void RunTextRenderTask_inline (struct DuelTextbox* textbox) {
  while (textbox->textBuffer[textbox->textCursor]) {
    switch (textbox->mode) {
      case MODE_TEXT:
        RenderNextTextToken(textbox);
        break;
      case MODE_WAIT_INPUT:
        WaitForTextboxAdvanceInput(textbox);
        break;
      case MODE_CLEAR_TEXTBOX_AND_ADVANCE:
        ClearTextboxAndAdvance(textbox);
        break;
      case MODE_CARD_NAME:
        RenderNextCardNameChar(textbox);
        break;
      case MODE_PLAYER_NAME:
        RenderNextPlayerNameChar(textbox);
        break;
      case MODE_CARD_DESCRIPTION:
        RenderNextCardDescChar(textbox);
        break;
    }
    WaitForVBlank();
    FlushDuelTextboxTiles();
  }
}

void DisplayLinkDuelTextboxText (unsigned char* arg0, u16 arg1, u16 arg2, u16 arg3, u16 arg4) {
  struct DuelTextbox textbox;
  textbox.textCursor = 0;
  textbox.tileCursor = 0;
  textbox.mode = 0;
  textbox.textBuffer = arg0;
  textbox.blinkFrameCounter = 0;
  textbox.glyphOffset = 0;
  textbox.cardArg1 = arg1;
  textbox.cardArg2 = arg2;
  textbox.cardArg3 = arg3;
  textbox.cardArg4 = arg4;
  InitTextboxDisplay_inline();
  RunTextRenderTask_inline(&textbox);
}

void InitTextboxDisplay (void) {
  unsigned char i;
  // copying 4 bytes past source buffer gDuelTextboxTiles?
  for (i = 0; i < 18; i++)
    CpuCopy32(gDuelTextboxTiles[i], gBgVram.cbb0 + 0xE800 + i * 64, 64);

  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x87A0, gBlankTextTiles, 0x801);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0, gText_Spaces, 0x101); //empty text box
  WaitForVBlank();
  FlushDuelTextboxTiles();
  REG_WINOUT = 30;
  REG_WIN1H = 0x3ED;
  REG_WIN1V = 0x438D;
  WaitForVBlank();
  *(vu8*)(0x4000049) = 54;
  REG_BLDY = 7;
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
}

void RunTextRenderTask (struct DuelTextbox* textbox) {
  RunTextRenderTask_inline(textbox);
}

static void ClearTextboxAndAdvance (struct DuelTextbox* textbox) {
  textbox->textCursor++;
  textbox->tileCursor = 0;
  textbox->blinkFrameCounter = 0;
  textbox->mode = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0, gText_Spaces, 0x101);
}
