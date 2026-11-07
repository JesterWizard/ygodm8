#include "global.h"
#include "common-chax.h"
#include "constants/music_ids.h"
#include "duel.h"
#include "duel_textbox.h"
#include "duel_prompt.h"
#include "ai_sim.h"

void sub_8041B38(void);
void sub_8041014(void);
void RunTextRenderTask(struct DuelTextbox *);

extern u16 gNewButtons;

/* Tile values of the option cursor: selected / blank (written at the start of an option's line). */
#define DUEL_PROMPT_TILE_SELECTED 0x7281
#define DUEL_PROMPT_TILE_BLANK 0x4081
/* Tile cursor distance between two textbox lines (line n starts at DUEL_PROMPT_LINE_TILES * n). */
#define DUEL_PROMPT_LINE_TILES 28

static void WriteDuelTextboxTile(u16 tileCursor, u16 tile)
{
  if (tileCursor % 2)
    sub_8020968(gBgVram.cbb0 + 0x88C0 + tileCursor / 2 * 128, tile, 0x101);
  else
    sub_8020968(gBgVram.cbb0 + 0x88A0 + tileCursor / 2 * 128, tile, 0x101);
}

/* Number of textbox lines in text: one more than its "#0" line breaks. */
static u8 PromptLineCount(const u8 *text)
{
  u8 lines = 1;
  u16 i;

  for (i = 0; text[i] != 0; i++) {
    if (text[i] == '#' && text[i + 1] == '0')
      lines++;
  }
  return lines;
}

/* Highlights the option at line (lines - 2) when selected is 0, else the one at line (lines - 1). */
static void HighlightPromptOption(u8 lines, u8 selected)
{
  WriteDuelTextboxTile((u16)((lines - 2) * DUEL_PROMPT_LINE_TILES),
                       selected == 0 ? DUEL_PROMPT_TILE_SELECTED : DUEL_PROMPT_TILE_BLANK);
  WriteDuelTextboxTile((u16)((lines - 1) * DUEL_PROMPT_LINE_TILES),
                       selected == 1 ? DUEL_PROMPT_TILE_SELECTED : DUEL_PROMPT_TILE_BLANK);
}

static void RestoreDuelPromptTextboxDisplay(void)
{
  REG_WINOUT = 30;
  REG_WIN1H = 0x3ED;
  REG_WIN1V = 0x438D;
  *(vu8 *)(REG_BASE + 0x49) = 54;
  REG_BLDY = 7;
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
}

/* Renders text in the duel textbox. cardId goes to textbox.unk14, which the "#2" token reads (duel_textbox.c). */
static void ShowDuelPromptText(const u8 *text, u16 cardId)
{
  struct DuelTextbox textbox;

  textbox.textCursor = 0;
  textbox.tileCursor = 0;
  textbox.mode = 0;
  textbox.textBuffer = (u8 *)text;
  textbox.blinkFrameCounter = 0;
  textbox.glyphOffset = 0;
  textbox.unk14 = cardId;
  textbox.unk16 = 0;
  textbox.unk18 = 0;
  textbox.unk1A = 0;

  sub_8041B38();
  RunTextRenderTask(&textbox);
  RestoreDuelPromptTextboxDisplay();
  sub_8041014();
}

/* TRUE when a choice is the real player's: the controller is DUEL_PLAYER and no AI simulation is running. Every simulation
 * (AiSimulateAllCandidateActions, which AiResimulateAllActions also calls, and its single-candidate runs inside it) runs
 * with gAiSimInBatch set. gHideEffectText is not a test here: the permanent scan hides text for a real duel too
 * (turn_off_visual_scanner), and a hidden real decision still has to be asked. */
u8 Duel_IsRealPlayerDecision(u8 controllerFixed)
{
  return controllerFixed == DUEL_PLAYER && !gAiSimInBatch;
}

void Duel_EnsureVBlankInterruptEnabled(void)
{
  /* ponytail: Defensive re-enable of the VBlank IRQ before WaitForVBlank polls.
   * The WaitForVBlank loop (0x8008234-0x800823C) spins on a software flag that
   * the VBlank ISR sets via sub_8008208.  If the VBlank interrupt enable (IE bit 0)
   * got lost between matches — e.g. the ISR never restored it because a callback
   * or m4aSoundVSync() hung — the flag never fires and we black-screen forever.
   * Upgrade: if per-match IRQ routing is ever configurable, stash & restore the
   * full IE value instead of blindly setting bit 0. */
  REG_IME = 0;
  REG_IE |= 1;
  REG_IME = 1;
}

u8 Duel_PromptTwoOption(const u8 *text, u16 cardId, u8 defaultSecond)
{
  u8 lines;
  u8 selected = 0;
  u8 keepProcessing = TRUE;
  u8 answer = 0;

  if (gHideEffectText)
    return defaultSecond ? 1 : 0;

  lines = PromptLineCount(text);
  ShowDuelPromptText(text, cardId);
  HighlightPromptOption(lines, selected);
  sub_8041014();

  while (keepProcessing) {
    if (gNewButtons & (DPAD_UP | DPAD_LEFT) && selected == 1) {
      selected = 0;
      PlayMusic(SFX_MOVE_CURSOR);
      HighlightPromptOption(lines, selected);
    }
    if (gNewButtons & (DPAD_DOWN | DPAD_RIGHT) && selected == 0) {
      selected = 1;
      PlayMusic(SFX_MOVE_CURSOR);
      HighlightPromptOption(lines, selected);
    }
    if (gNewButtons & A_BUTTON) {
      answer = selected;
      PlayMusic(SFX_SELECT);
      keepProcessing = FALSE;
    }
    if (gNewButtons & B_BUTTON) {
      answer = 1;
      PlayMusic(SFX_CANCEL);
      keepProcessing = FALSE;
    }

    Duel_EnsureVBlankInterruptEnabled();
    RestoreDuelPromptTextboxDisplay();
    WaitForVBlank();
    sub_8041014();
  }

  return answer;
}
