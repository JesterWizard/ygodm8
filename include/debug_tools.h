#ifndef GUARD_DEBUG_TOOLS_H
#define GUARD_DEBUG_TOOLS_H

/*
 * The debug menu's tools that reach into the game (MOD_DEBUG_MENU).
 * Each has its own file in src/mods/.
 */
#include "duel.h"

struct Script;

/* ---- ruleset.c: Duel > Ruleset ---- */

enum Ruleset {
  RULESET_DEFAULT,
  RULESET_DUELIST_KINGDOM,
  RULESET_COUNT
};

#define DUELIST_KINGDOM_LP 2000

extern u8 gRuleset;

/* Never TRUE in a link duel, where the other side can't know. */
bool32 IsDuelistKingdom(void);
bool32 RulesetAllowsAttack(void);
bool32 RulesetAllowsDirectAttack(void);
/* An attack has been declared and wasn't stopped by a trap. */
void RulesetAttackMade(void);
void RulesetTurnStart(void);
/* A duelist who ends their turn with no monster loses. */
void RulesetTurnEnd(void);

/* ---- menu_cursor.c: Viewers > Cursor ---- */

enum MenuCursor {
  MENU_CURSOR_ORIGINAL,
  MENU_CURSOR_EYE,
  MENU_CURSOR_KURIBOH,
  MENU_CURSOR_PUZZLE,
  MENU_CURSOR_COUNT
};

#define MENU_CURSOR_SIZE 16

extern u8 gMenuCursor;

/* Puts a cursor's four tiles at dest, for OBJ tiles in rows of 32. */
void CopyMenuCursorTiles(u32 cursor, u8 *dest);
void CopyMenuCursorPalette(u32 cursor, u16 *dest);
/* Over the retail cursor, which the start menu has just loaded. */
void ApplyMenuCursor(void);

/* ---- match_setter.c: World > Match Setter ---- */

#define MATCH_SETTER_NONE 0

struct MatchEntry {
  const char *name;
  struct Script *scriptA;
  struct Script *scriptR;
  u8 sprite;
};

/* The chosen entry, from 1, until power off. */
extern u8 gMatchSetter;

extern const struct MatchEntry gMatchEntries[];
extern const u32 gMatchEntryCount;

/* The map's own objects are set up: adds the chosen duelist to the yard. */
void SpawnMatchDuelist(void);
/* The choice changed while the map is on screen. */
void RefreshMatchDuelist(void);

/* ---- deck_presets.c: Duel > Deck Presets ---- */

#define DECK_SIZE            40
#define DECK_PRESET_ORIGINAL 0

struct DeckBackup {
  u8 preset; /* the one in use, from 1; 0 if the deck is the player's own */
  u16 cards[DECK_SIZE];
};

extern struct DeckBackup gDeckBackup;

u32 DeckPresetCount(void);
const char *DeckPresetName(u32 preset);
void UseDeckPreset(u32 preset);

/* ---- puzzle_duel.c: Duel > Timed Duels and Duel > Mechanics ---- */

u32 TimedDuelCount(void);
const char *TimedDuelName(u32 index);
u32 TimedDuelSeconds(u32 index);
bool32 IsTimedDuelDone(u32 index);
void RunTimedDuel(u32 index);

u32 TutorialCount(void);
const char *TutorialTitle(u32 index);
void RunTutorial(u32 index);

/* A bit for each timed duel won. Kept with the save. */
extern u8 gTimedDuelsDone[4];

/* The hooks. They do nothing in any other duel. */
bool32 IsPuzzleDuel(void);
bool32 IsTimedDuel(void);
void SetUpPuzzleDuel(void);        /* after the usual board */
void PuzzleTurnStart(void);        /* the player's turn, before the draw */
bool32 PuzzleSkipsDraw(u32 turn);
/* TRUE if the player goes again instead of the opponent. */
bool32 PuzzleTurnEnd(void);
void PuzzleTick(void);             /* once a frame */
void PuzzleSummoned(u16 cardId);
void PuzzleWon(void);              /* in place of the usual rewards */
/* "1:05" for the board, or NULL if there is no clock. */
const u8 *PuzzleClock(void);
/* TRUE once each time the clock changes. */
bool32 PuzzleClockChanged(void);

#endif
