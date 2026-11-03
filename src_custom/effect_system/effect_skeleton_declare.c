#include "global.h"
#include "common-chax.h"
#include "constants/music_ids.h"
#include "duel.h"
#include "effect_skeleton.h"

/* PG28 (Reasoning): the Level declaration for SK_DECLARE_LEVEL. The picker is the legacy Reasoning's, moved here unchanged:
 * Left / Right cycle the Level 1..12 (it starts at 4), A confirms. */

#define DECLARE_LEVEL_MIN 1
#define DECLARE_LEVEL_MAX 12
#define DECLARE_LEVEL_START 4

void InitButtonMaps(void);
void UpdateFilteredInput_WithRepeat(void);
void WaitForVBlank(void);

extern u16 gNewButtons;
extern u16 gPressedButtons;

static void WaitForNoButtonsHeld(void)
{
  while (gPressedButtons & ANY_BUTTON)
    WaitForVBlank();
}

/* The human declares: the cursor picker (Left / Right, A confirms). */
u8 EffectDeclare_PlayerLevel(void)
{
  u8 level = DECLARE_LEVEL_START;

  InitButtonMaps();
  WaitForNoButtonsHeld();
  InitButtonMaps();

  for (;;) {
    UpdateFilteredInput_WithRepeat();

    if (gNewButtons & DPAD_LEFT) {
      PlayMusic(SFX_SELECT);
      if (level <= DECLARE_LEVEL_MIN)
        level = DECLARE_LEVEL_MAX;
      else
        level--;
    } else if (gNewButtons & DPAD_RIGHT) {
      PlayMusic(SFX_SELECT);
      if (level >= DECLARE_LEVEL_MAX)
        level = DECLARE_LEVEL_MIN;
      else
        level++;
    } else if (gNewButtons & A_BUTTON) {
      PlayMusic(SFX_SELECT);
      return level;
    }

    WaitForVBlank();
  }
}

/* The AI (or a hidden text) declares a random Level, as the legacy Reasoning did. */
u8 EffectDeclare_RandomLevel(void)
{
  return (u8)RandRangeU8(DECLARE_LEVEL_MIN, DECLARE_LEVEL_MAX);
}
