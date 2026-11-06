#ifndef GUARD_TIMED_DUEL_H
#define GUARD_TIMED_DUEL_H

#include "gba/types.h"
#include "constants/duel_fields.h"
#include "duel.h"

#define TIMED_DUEL_PENDING_NONE 0xFF
#define TIMED_DUEL_COMPLETION_BYTES 16
#define TIMED_DUEL_BOARD_ROWS 4
#define TIMED_DUEL_GRAVEYARD_SLOTS 40
#define TIMED_DUEL_DECK_TOP_SLOTS 3
#define TIMED_DUEL_REMOVED_SLOTS 4
#define TIMED_DUEL_EXTRA_SLOTS 4
#define TIMED_DUEL_XYZ_SLOTS 5

struct TimedDuelCardSlot {
  u16 cardId;
  u8 faceUp;
  u8 defending;
  s8 permStage;
};

struct TimedDuelLayout {
  struct TimedDuelCardSlot board[TIMED_DUEL_BOARD_ROWS][MAX_ZONES_IN_ROW];
  struct TimedDuelCardSlot hands[2][MAX_ZONES_IN_ROW];
  u16 graveyard[2][TIMED_DUEL_GRAVEYARD_SLOTS];
  u16 playerLp;
  u16 opponentLp;
  u8 field;
  u16 timerSeconds; /* countdown budget; used when turnNumber == 0; 0 = default 60s */
  u16 turnNumber;   /* 0 = timer mode; else turn-limit mode (HUD shows remaining turns) */
  u16 rewardCardId;
  /* Cards put on top of the player's Deck when the layout is applied (index 0 = top card). CARD_NONE (the zero that
   * a positional initializer leaves) writes nothing. Overwrites the cards of the Deck it lands on; the Deck size is
   * unchanged. Last member, so existing initializers stay valid. */
  u16 playerDeckTop[TIMED_DUEL_DECK_TOP_SLOTS];
  /* The same for the opponent's Deck (index 0 = its top card; the opponent draws the first one in its Draw Phase). PG15 adds it
   * last, so existing initializers stay valid. */
  u16 opponentDeckTop[TIMED_DUEL_DECK_TOP_SLOTS];
  /* PG39: the removed-from-play monsters of each duelist when the layout is applied (index 0 = the first one banished, so the first
   * one Dimension Fusion summons). CARD_NONE writes nothing. Pushed after RemovedFromPlay_Init. Last member, so existing
   * initializers stay valid. */
  u16 removedFromPlay[2][TIMED_DUEL_REMOVED_SLOTS];
  /* PG39: the player's active Extra Deck, written into the first slots that name a card (CARD_NONE writes nothing). The
   * layout does not set the Extra Deck otherwise. Last member. */
  u16 playerExtraDeck[TIMED_DUEL_EXTRA_SLOTS];
  /* B3: the Xyz Materials of each monster cell: [fixed duelist (0 player, 1 opponent)][column][overlay slot, bottom first]. CARD_NONE
   * writes nothing. Set with XyzOverlays_Attach when the layout is applied (after XyzOverlays_InitBoard). Last member. */
  u16 xyzMaterials[2][MAX_ZONES_IN_ROW][TIMED_DUEL_XYZ_SLOTS];
};

struct TimedDuelEntry {
  u8 opponentId;
  const struct TimedDuelLayout *layout;
};

extern u8 gTimedDuelActiveId;
extern u8 gDebugMenuPendingTimedDuelIndex;
extern u8 gTimedDuelCompletionFlags[TIMED_DUEL_COMPLETION_BYTES];
extern u8 gTimedDuelCompletionFlagsFlashPrimary[TIMED_DUEL_COMPLETION_BYTES];
extern u8 gTimedDuelCompletionFlagsFlashBackup[TIMED_DUEL_COMPLETION_BYTES];

u8 TimedDuel_GetCount(void);
const struct TimedDuelEntry *TimedDuel_GetEntry(u8 index);
const struct TimedDuelEntry *TimedDuel_GetActiveEntry(void);
const struct TimedDuelLayout *TimedDuel_GetActiveLayout(void);
void TimedDuel_FormatMenuTitle(u8 index, u8 *out);

u8 TimedDuel_IsActive(void);
u8 TimedDuel_IsCompleted(u8 index);
void TimedDuel_MarkCompleted(u8 index);

void TimedDuel_ApplySetupIfActive(void);
/* Puts layout->playerDeckTop on top of the player's Deck (gDuelDecks), after the decks are built. Shared with the
 * mechanics tutorial layouts (mechanics_tutorial.c). */
void TimedDuel_ApplyPlayerDeckTop(const struct TimedDuelLayout *layout);
void TimedDuel_ApplyRemovedFromPlay(const struct TimedDuelLayout *layout);
void TimedDuel_ApplyPlayerExtraDeck(const struct TimedDuelLayout *layout);
void TimedDuel_ApplyXyzMaterials(const struct TimedDuelLayout *layout);
void TimedDuel_ApplyLifePointsIfActive(void);
u8 TimedDuel_ShouldSkipDrawPhase(u8 turnDuelist);
void TimedDuel_OnPlayerTurnEnded(void);
void TimedDuel_OnVBlank(void);
u8 TimedDuel_UsesTurnLimit(const struct TimedDuelLayout *layout);
u8 TimedDuel_HasTurnsRemaining(void);
u16 TimedDuel_ResolveTimerSeconds(const struct TimedDuelLayout *layout);
u16 TimedDuel_ResolveTurnNumber(const struct TimedDuelLayout *layout);

void TimedDuel_HandleWin(void);
void TimedDuel_OnDuelEnd(void);
void TimedDuel_RunAtIndex(u8 index);

void TimedDuel_LoadFromFlashPrimary(void);
void TimedDuel_LoadFromFlashBackup(void);
void TimedDuel_SaveToFlashPrimary(void);
void TimedDuel_SaveToFlashBackup(void);
void TimedDuel_ResetRuntime(void);
void TimedDuel_ResetOnNewGame(void);

#endif // GUARD_TIMED_DUEL_H
