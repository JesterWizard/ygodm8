/* Duels with a board of their own: the old mods' timed duels, which are puzzles
 * against the clock, and their tutorials. */
#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "constants/card_ids.h"
#include "debug_tools.h"
#include "duel_mods.h"
#include "duel_textbox.h"
#include "graveyard.h"
#include "overworld.h"
#include "ui_mods.h"

#if MOD_DEBUG_MENU

#define BOARD_ROWS 4
#define GRAVEYARD_CARDS 40
#define FRAMES_PER_SECOND 60

struct PuzzleCard {
  u16 id;
  u8 isFaceUp;
  u8 isDefending;
  s8 stage;
};

struct PuzzleLayout {
  struct PuzzleCard board[BOARD_ROWS][MAX_ZONES_IN_ROW];
  struct PuzzleCard hands[2][MAX_ZONES_IN_ROW];
  u16 graveyards[2][GRAVEYARD_CARDS]; /* the top one last */
  u16 playerLp;
  u16 opponentLp;
  u8 field;
};

struct TimedDuel {
  const char *name;
  const struct PuzzleLayout *layout;
  u8 opponent;
  u16 reward;
  u16 seconds;
  u16 turns; /* if not 0, this many turns in a row instead of the clock */
};

struct TutorialLine {
  u8 portrait;
  const char *text;
};

struct Tutorial {
  const char *title;
  const struct PuzzleLayout *layout;
  u8 opponent;
  u8 firstTurn;
  u16 winOnSummon;
  const struct TutorialLine *intro;
  const struct TutorialLine *outro;
};

#include "puzzle_duel_data.inc"

enum {
  KIND_NONE,
  KIND_TIMED,
  KIND_TUTORIAL
};

struct PuzzleDuel {
  u8 kind;
  u8 index;
  u8 introShown;
  u8 clockChanged;
  u16 frames;
  u16 left; /* seconds or turns */
  u8 clock[8];
};

extern struct PuzzleDuel gPuzzleDuel;
typedef char TimedDuelsFitTheirFlags[ARRAY_COUNT(sTimedDuels) <= 32 ? 1 : -1];

void DuelMain(void);
void ClearZone(struct DuelCard *zone);
void DeclareLoser(unsigned char duelist);
unsigned char IsDuelOver(void);
void UnlockCardsInRow(unsigned char row);
void UpdateDuelGfxExceptField(void);
void AddCardQtyToTrunk(unsigned cardId, unsigned quantity);
void ShowCardDetailView(void);

static const struct TimedDuel *Timed(void) {
  return &sTimedDuels[gPuzzleDuel.index];
}

static const struct Tutorial *CurrentTutorial(void) {
  return &sTutorials[gPuzzleDuel.index];
}

bool32 IsPuzzleDuel(void) {
  return gPuzzleDuel.kind != KIND_NONE;
}

bool32 IsTimedDuel(void) {
  return gPuzzleDuel.kind == KIND_TIMED;
}

/* ---- The menu ---- */

u32 TimedDuelCount(void) {
  return ARRAY_COUNT(sTimedDuels);
}

const char *TimedDuelName(u32 index) {
  return sTimedDuels[index].name;
}

u32 TimedDuelSeconds(u32 index) {
  return sTimedDuels[index].seconds;
}

bool32 IsTimedDuelDone(u32 index) {
  return (gTimedDuelsDone[index / 8] >> (index % 8)) & 1;
}

u32 TutorialCount(void) {
  return ARRAY_COUNT(sTutorials);
}

const char *TutorialTitle(u32 index) {
  return sTutorials[index].title;
}

static void Run(u32 kind, u32 index, u32 opponent) {
  gPuzzleDuel.kind = kind;
  gPuzzleDuel.index = index;
  gDuelData.opponent = opponent;
  gAnte = CARD_NONE;
  DuelMain();
  gPuzzleDuel.kind = KIND_NONE;
}

void RunTimedDuel(u32 index) {
  Run(KIND_TIMED, index, sTimedDuels[index].opponent);
}

void RunTutorial(u32 index) {
  u8 animations = gModSettings[SETTING_SUMMON_ANIMATIONS];

  gModSettings[SETTING_SUMMON_ANIMATIONS] = TRUE;
  Run(KIND_TUTORIAL, index, sTutorials[index].opponent);
  gModSettings[SETTING_SUMMON_ANIMATIONS] = animations;
}

/* ---- The board ---- */

static void SetCard(struct DuelCard *zone, const struct PuzzleCard *card) {
  ClearZone(zone);
  zone->id = card->id;
  zone->isFaceUp = card->isFaceUp;
  zone->isDefending = card->isDefending;
  zone->permStage = card->stage;
}

static void SetGraveyard(u32 duelist, const u16 *cards) {
  u16 *top = &gDuel.duelistbattleState[duelist].graveyard;
  u32 i;

  for (i = 0; i < GRAVEYARD_CARDS && cards[i] != CARD_NONE; i++) {
#if MOD_EXPANDED_GRAVEYARD
    AddToGraveyardHistory(top, cards[i]);
#endif
    *top = cards[i];
  }
}

static void SetClock(void) {
  u32 left = gPuzzleDuel.left;
  u8 *text = gPuzzleDuel.clock;

  if (Timed()->turns == 0) {
    *text++ = '0' + left / 600 % 10;
    *text++ = '0' + left / 60 % 10;
    *text++ = ':';
    left %= 60;
  }
  *text++ = '0' + left / 10 % 10;
  *text++ = '0' + left % 10;
  *text = '\0';
  gPuzzleDuel.clockChanged = TRUE;
}

void SetUpPuzzleDuel(void) {
  const struct PuzzleLayout *layout;
  u32 row, i;

  if (!IsPuzzleDuel())
    return;
  layout = IsTimedDuel() ? Timed()->layout : CurrentTutorial()->layout;
  gWhoseTurn = DUEL_PLAYER;
  gDuel.field = layout->field;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    for (row = 0; row < BOARD_ROWS; row++)
      SetCard(&gDuel.board[row][i], &layout->board[row][i]);
    for (row = 0; row < 2; row++)
      SetCard(&gDuel.hands[row][i], &layout->hands[row][i]);
  }
  SetGraveyard(DUEL_PLAYER, layout->graveyards[DUEL_PLAYER]);
  SetGraveyard(DUEL_OPPONENT, layout->graveyards[DUEL_OPPONENT]);
  gDuelLifePoints[DUEL_PLAYER] = layout->playerLp;
  gDuelLifePoints[DUEL_OPPONENT] = layout->opponentLp;

  gPuzzleDuel.introShown = FALSE;
  gPuzzleDuel.frames = 0;
  if (IsTimedDuel()) {
    gDuelistStatus[DUEL_PLAYER] = DUELIST_STATUS_CAN_ATTACK;
    gPuzzleDuel.left = Timed()->turns != 0 ? Timed()->turns : Timed()->seconds;
    SetClock();
  } else if (CurrentTutorial()->firstTurn > 1) {
    gDuelistStatus[DUEL_PLAYER] = DUELIST_STATUS_CAN_ATTACK;
    gDuelistStatus[DUEL_OPPONENT] = DUELIST_STATUS_CAN_ATTACK;
#if MOD_BOARD_HUD
    gDuelTurnNumber = CurrentTutorial()->firstTurn - 1;
#endif
  }
}

/* ---- During the duel ---- */

static void ShowLines(const struct TutorialLine *line) {
  for (; line->text != NULL; line++) {
#if MOD_VOICE_PORTRAITS
    ShowDuelPortrait(line->portrait);
#endif
    DisplayDuelTextStringWithCards((u8 *)line->text, 0, 0, 0, 0);
  }
}

void PuzzleTurnStart(void) {
  if (gPuzzleDuel.kind != KIND_TUTORIAL || gPuzzleDuel.introShown)
    return;
  gPuzzleDuel.introShown = TRUE;
  ShowLines(CurrentTutorial()->intro);
}

bool32 PuzzleSkipsDraw(u32 turn) {
  return IsPuzzleDuel() && turn == DUEL_PLAYER;
}

bool32 PuzzleTurnEnd(void) {
  if (!IsTimedDuel())
    return FALSE;
  if (Timed()->turns != 0 && --gPuzzleDuel.left != 0) {
    SetClock();
    UnlockCardsInRow(ACTIVE_DUELIST_MONSTER_ROW);
    UnlockCardsInRow(ACTIVE_DUELIST_HAND);
    return TRUE;
  }
  DeclareLoser(DUEL_PLAYER);
  return FALSE;
}

void PuzzleTick(void) {
  if (!IsTimedDuel() || Timed()->turns != 0 || gPuzzleDuel.left == 0 || IsDuelOver() == TRUE)
    return;
  if (++gPuzzleDuel.frames < FRAMES_PER_SECOND)
    return;
  gPuzzleDuel.frames = 0;
  gPuzzleDuel.left--;
  SetClock();
  if (gPuzzleDuel.left == 0)
    DeclareLoser(DUEL_PLAYER);
}

const u8 *PuzzleClock(void) {
  return IsTimedDuel() ? gPuzzleDuel.clock : NULL;
}

bool32 PuzzleClockChanged(void) {
  bool32 changed = IsTimedDuel() && gPuzzleDuel.clockChanged;

  gPuzzleDuel.clockChanged = FALSE;
  return changed;
}

void PuzzleSummoned(u16 cardId) {
  if (gPuzzleDuel.kind != KIND_TUTORIAL || cardId == CARD_NONE
      || cardId != CurrentTutorial()->winOnSummon)
    return;
  UpdateDuelGfxExceptField();
  ShowLines(CurrentTutorial()->outro);
  DeclareLoser(DUEL_OPPONENT);
}

void PuzzleWon(void) {
  struct DuelText duelText;
  u16 reward;

  if (!IsTimedDuel()) {
    if (CurrentTutorial()->winOnSummon == CARD_NONE)
      ShowLines(CurrentTutorial()->outro);
    return;
  }
  reward = Timed()->reward;
  gTimedDuelsDone[gPuzzleDuel.index / 8] |= 1 << (gPuzzleDuel.index % 8);
  AddCardQtyToTrunk(reward, 1);
  FadeOutMusic(4);
  PlayMusic(gDuelData.winMusic);
  ResetDuelTextData(&duelText);
  duelText.textId = DUEL_TEXT_DUEL_VICTORY;
  DisplayDuelText(&duelText);
  ResetDuelTextData(&duelText);
  duelText.textId = DUEL_TEXT_CARD_OBTAINED;
  duelText.cardId = reward;
  DisplayDuelText(&duelText);
  SetCardInfo(reward);
  ShowCardDetailView();
}

#endif
