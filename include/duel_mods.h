#ifndef GUARD_DUEL_MODS_H
#define GUARD_DUEL_MODS_H

/* The duel mods in src/mods/. The retail build never calls these. */

/* The current turn, from 1. Shown by MOD_BOARD_HUD. */
extern u16 gDuelTurnNumber;

void DrawDuelBoardHud(void);
/* A timed duel's, in place of the turn number. */
void DrawPuzzleClock(void);

/* Shows the loss messages and asks whether to replay the duel. */
bool8 OfferDuelRetry(void);

#endif // GUARD_DUEL_MODS_H
