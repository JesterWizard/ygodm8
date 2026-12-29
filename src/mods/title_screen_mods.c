/* Custom title background and the intro video that plays when the title screen
 * is left alone. Ported from the old mods. */
#include "global.h"
#include "mods.h"
#include "gfx_reg_buffers.h"
#include "title_mods.h"

#if MOD_CUSTOM_TITLE

/* 240x160, 256 colours: graphics/mods/title_screen.png. */
static const u32 sTitleTiles[] = INCBIN_U32("graphics/mods/title_screen.8bpp.lz");
static const u16 sTitlePalette[] = INCBIN_U16("graphics/mods/title_screen.gbapal");

/* Pure white in the custom palette, for the save prompt's text. */
#define PROMPT_TEXT_COLOR 0x17

void LZ77UnCompWram(const void *src, void *dest);

/* Replaces the picture the retail loader just put up; the save prompt stays. */
void LoadCustomTitleBackground(void) {
  u8 *prompt = gBgVram.cbb0 + 0xC000;
  u32 row;
  u32 column;
  u32 i;

  LZ77UnCompWram(sTitleTiles, gBgVram.cbb0);
  for (row = 0; row < 20; row++)
    for (column = 0; column < 30; column++)
      gBgVram.sbb1F[row][column] = row * 30 + column;
  for (i = 0; i < 0x2000; i++)
    if (prompt[i] == 0xFF)
      prompt[i] = PROMPT_TEXT_COLOR;
  CpuCopy16(sTitlePalette, gPaletteBuffer, 512);
}

#endif

#if MOD_TITLE_VIDEO

#define IDLE_FRAMES (5 * 60)

extern u16 gTitleIdleFrames;
extern const u8 gIntroVideoPlayer[];

void ResetTitleVideoTimer(void) {
  gTitleIdleFrames = 0;
}

/* The player is a program of its own: it takes over the machine and ends by
 * restarting the game, so this does not return. */
static void PlayTitleVideo(void) {
  *(vu16 *)0x04000208 = 0; /* IME */
  *(vu16 *)0x04000200 = 0; /* IE */
  *(vu32 *)0x03007FFC = 0;
  REG_DISPCNT = DISPCNT_FORCED_BLANK;
  CpuFill16(0, (void *)PLTT, 0x400);
  asm("bx %0" :: "r"(gIntroVideoPlayer));
}

void TickTitleVideoTimer(void) {
  if (gIntroVideoPlayed)
    return;
  if (~REG_KEYINPUT & (A_BUTTON | B_BUTTON | SELECT_BUTTON | START_BUTTON
                       | DPAD_UP | DPAD_DOWN | DPAD_LEFT | DPAD_RIGHT | L_BUTTON | R_BUTTON)) {
    gTitleIdleFrames = 0;
    return;
  }
  if (++gTitleIdleFrames >= IDLE_FRAMES)
    PlayTitleVideo();
}

#endif
