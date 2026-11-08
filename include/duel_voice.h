#ifndef GUARD_DUEL_VOICE_H
#define GUARD_DUEL_VOICE_H

#include "gba/types.h"

/* Show dialogue portrait (top-left) for the next duel textbox. PORTRAIT_NONE skips.
 * Always clears OAM 0-3 (cursor / leftover overworld portrait ghost at y=48) and
 * OAM 102 (only mini-card that shares portrait OBJ VRAM). Other mini-cards stay.
 * hideBoardSprites: unused (kept for call-site compat). */
void Duel_ShowPortraitForTextbox(u8 portraitId, u8 hideBoardSprites);
/* Re-place portrait OAM without reloading gfx (same speaker across textbox pages). */
void Duel_PlacePortraitForTextbox(u8 portraitId, u8 hideBoardSprites);

/* Generic expression indices: same meaning for every vanilla portrait.
 * PORTRAIT_EXPR_AUTO = chosen by the duel stage (see duel_voice_hooks.c). */
#define PORTRAIT_EXPR_NEUTRAL 0
#define PORTRAIT_EXPR_HAPPY 1
#define PORTRAIT_EXPR_ANGRY 2
#define PORTRAIT_EXPR_SAD 3
#define PORTRAIT_EXPR_DEFEATED 4
#define PORTRAIT_EXPR_TEETH_GRITTED 5
#define PORTRAIT_EXPR_SURPRISED 6
#define PORTRAIT_EXPR_SWEATDROP 7
#define PORTRAIT_EXPR_POSSESSED 8
#define PORTRAIT_EXPR_EYES_CLOSED 9
#define PORTRAIT_EXPR_AUTO 0xFF

/* Like Duel_ShowPortraitForTextbox, but uses `expression` when the portrait has it
 * (else neutral). */
void Duel_ShowPortraitExpressionForTextbox(u8 portraitId, u8 expression, u8 hideBoardSprites);
/* TRUE if the portrait has its own image for `expression` (neutral is always TRUE). */
u8 Duel_PortraitHasExpression(u8 portraitId, u8 expression);

/* Restore duel BGM volume after a ducked custom voice clip ends. */
void UpdateDuelBgmVoiceDuck(void);

#endif // GUARD_DUEL_VOICE_H
