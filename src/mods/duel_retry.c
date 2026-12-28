#include "global.h"
#include "mods.h"
#include "duel.h"
#include "duel_textbox.h"
#include "duel_mods.h"
#include "constants/music_ids.h"

#if MOD_DUEL_RETRY

/* Cursor tiles at the start of the second and third textbox lines. */
#define CURSOR_ON   0x7281
#define CURSOR_OFF  0x4081
#define LINE_TILES  28

void InitTextboxDisplay(void);
void RunTextRenderTask(struct DuelTextbox *);
void FlushDuelTextboxTiles(void);
void WaitForVBlank(void);
void CopyCharTilesToVRAMBuffer(void *, u16, u16);
s32 GetCardsDrawn(unsigned char);

extern u16 gNewButtons;

static const u8 sText_Retry[] = "Retry duel?#0  Yes#0  No";

static void ShowLossMessages(void) {
  struct DuelText duelText;

  if (!gDuelLifePoints[DUEL_PLAYER]) {
    FadeOutMusic(4);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_PLAYER_OUT_OF_LP;
    DisplayDuelText(&duelText);
  }
  else if (NumCardsInDeck(0) < GetCardsDrawn(0)) {
    FadeOutMusic(4);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_PLAYER_DECK_OUT;
    DisplayDuelText(&duelText);
  }
  if (gDuelData.isDuelOver) {
    PlayMusic(gDuelData.lossMusic);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_DUEL_LOSS;
    DisplayDuelText(&duelText);
  }
}

static void DrawCursor(u32 line, u16 tile) {
  CopyCharTilesToVRAMBuffer(gBgVram.cbb0 + 0x88A0 + line * LINE_TILES / 2 * 128, tile, 0x101);
}

static void DrawChoice(u32 choice) {
  DrawCursor(1, choice == 0 ? CURSOR_ON : CURSOR_OFF);
  DrawCursor(2, choice == 1 ? CURSOR_ON : CURSOR_OFF);
  WaitForVBlank();
  FlushDuelTextboxTiles();
}

bool8 OfferDuelRetry(void) {
  struct DuelTextbox textbox;
  u32 choice = 0;

  ShowLossMessages();
  textbox.textCursor = 0;
  textbox.tileCursor = 0;
  textbox.mode = 0;
  textbox.textBuffer = (u8 *)sText_Retry;
  textbox.blinkFrameCounter = 0;
  textbox.glyphOffset = 0;
  textbox.cardArg1 = 0;
  textbox.cardArg2 = 0;
  textbox.cardArg3 = 0;
  textbox.cardArg4 = 0;
  InitTextboxDisplay();
  RunTextRenderTask(&textbox);
  DrawChoice(choice);

  while (1) {
    if ((gNewButtons & (DPAD_UP | DPAD_DOWN))) {
      choice ^= 1;
      PlayMusic(SFX_MOVE_CURSOR);
      DrawChoice(choice);
    }
    else if (gNewButtons & A_BUTTON) {
      PlayMusic(SFX_SELECT);
      return choice == 0;
    }
    else if (gNewButtons & B_BUTTON) {
      PlayMusic(SFX_CANCEL);
      return FALSE;
    }
    else
      WaitForVBlank();
  }
}

#endif
