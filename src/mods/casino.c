/* The casino's screen, its stakes and its two games. */
#include "global.h"
#include "mods.h"
#include "casino.h"
#include "ante.h"
#include "card.h"
#include "duel.h"
#include "gfx_reg_buffers.h"
#include "list_screen.h"
#include "mini_card.h"
#include "money.h"
#include "overworld.h"
#include "text.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"

#if MOD_CASINO

extern u16 gRomPalette_005[];
extern struct OamData gOamBuffer[];
extern u8 gCardLevels[];
extern u8 gCardTypes[];

u16 RandRangeU16(u16, u16);
void CopyCharTilesToVRAMBuffer(void *, u16, u16);
void ClearGraphicsBuffers(void);
void LoadPalettes(void);
void LoadOam(void);
void DisableDisplay(void);
void SetVBlankCallback(void (*)(void));
void WaitForVBlank(void);

#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

/* ---- Screen ------------------------------------------------------------- */

#define COLS        30
#define LINES       10 /* lines of text, two tile rows each */
#define LINE_TILES  (COLS * 2)
#define OAM_ENTRIES 128

#define PAL_WHITE 15
#define PAL_GOLD  14
#define PAL_GREY  13
#define CURSOR_PAL 11 /* above the mini card colours */
#define FELT_COLOR 0x10C2 /* dark green */

#define CARD_SLOTS 16
#define CARD_OAM   8 /* 0 is the cursor */
#define CARD_OAM_PRIZE 24
/* Two cards share a 0x1000 window of the 2D sheet, as field cards do. */
#define CARD_TILE(slot) (0x28 + (slot) / 2 * 0x80 + (slot) % 2 * 8)

struct CasinoScreen {
  u16 dirtyLines;
  u16 dirtyCards;
  u16 held;
  u8 opening;
  u8 paletteChanged;
};

extern struct CasinoScreen gCasinoScreen;
#define sScreen gCasinoScreen

static void ShowFrame(void) {
  u32 i;
  u32 j;

  LoadOam();
  for (i = 0; i < LINES; i++) {
    if (sScreen.dirtyLines & (1 << i)) {
      u32 first = (1 + i * LINE_TILES) * 32;

      CpuFastCopy(gBgVram.cbb1 + first, (void *)(BG_CHAR_ADDR(1) + first), LINE_TILES * 32);
      CpuCopy16(gBgVram.sbb1F[i * 2], (void *)(BG_SCREEN_ADDR(31) + i * 128), 128);
    }
  }
  sScreen.dirtyLines = 0;
  for (i = 0; i < CARD_SLOTS; i++) {
    if (sScreen.dirtyCards & (1 << i))
      for (j = 0; j < 4; j++) {
        u32 offset = CARD_TILE(i) * 32 + j * 0x400;

        CpuFastCopy(gBgVram.cbb4 + offset, (void *)(BG_CHAR_ADDR(4) + offset), 0x100);
      }
  }
  sScreen.dirtyCards = 0;
  if (sScreen.paletteChanged) {
    LoadPalettes();
    sScreen.paletteChanged = FALSE;
  }
  if (sScreen.opening) {
    REG_BG0CNT = 1 << 2 | 31 << 8;
    REG_BG0HOFS = 0;
    REG_BG0VOFS = 0;
    REG_BLDCNT = 0;
    REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_OBJ_ON;
    sScreen.opening = FALSE;
  }
}

static void Frame(void) {
  SetVBlankCallback(ShowFrame);
  WaitForVBlank();
}

static void Delay(u32 frames) {
  while (frames--)
    Frame();
}

/* The buttons that went down since the last call. */
static u16 NewButtons(void) {
  u16 held = ~REG_KEYINPUT & 0x3FF;
  u16 pressed = held & ~sScreen.held;

  sScreen.held = held;
  return pressed;
}

static u16 WaitForButton(u16 buttons) {
  u16 pressed;

  do {
    Frame();
    pressed = NewButtons() & buttons;
  } while (!pressed);
  return pressed;
}

static void OpenScreen(void) {
  u32 i;

  SetVBlankCallback(DisableDisplay);
  WaitForVBlank();
  ClearGraphicsBuffers();
  for (i = 0; i < OAM_ENTRIES; i++)
    HideOamSprite(&gOamBuffer[i]);
  CpuFill32(0, gBgVram.cbb1, (1 + LINES * LINE_TILES) * 32);
  CpuFill32(0, gBgVram.sbb1F, LINES * 2 * 64);
  CpuFill32(0, gBgVram.cbb4, 0x8000);

  gPaletteBuffer[0] = FELT_COLOR; /* a plain table, so the text is easy to read */
  CpuCopy16(gRomPalette_005, gPaletteBuffer + PAL_WHITE * 16, 32);
  CpuCopy16(gRomPalette_005, gPaletteBuffer + PAL_GOLD * 16, 32);
  CpuCopy16(gRomPalette_005, gPaletteBuffer + PAL_GREY * 16, 32);
  gPaletteBuffer[PAL_GOLD * 16 + 1] = 0x031F;
  gPaletteBuffer[PAL_GREY * 16 + 1] = 0x39CE;
  CopyMiniCardPalette(gPaletteBuffer + 256);
  CpuCopy16(gListCursorPalette, gPaletteBuffer + 256 + CURSOR_PAL * 16, 16);

  CpuCopy16(gListCursorTiles, gBgVram.cbb4, 64);
  CpuCopy16(gListCursorTiles + 64, gBgVram.cbb4 + 32 * 32, 64);
  CpuCopy16(gBgVram.cbb4, (void *)BG_CHAR_ADDR(4), 0x8000);
  CpuCopy16(gBgVram.cbb1, (void *)BG_CHAR_ADDR(1), (1 + LINES * LINE_TILES) * 32);
  CpuCopy16(gBgVram.sbb1F, (void *)BG_SCREEN_ADDR(31), LINES * 2 * 64);

  sScreen.dirtyLines = 0;
  sScreen.dirtyCards = 0;
  sScreen.held = ~REG_KEYINPUT & 0x3FF;
  sScreen.opening = TRUE;
  sScreen.paletteChanged = TRUE;
}

static void CloseScreen(void) {
  SetVBlankCallback(DisableDisplay);
  WaitForVBlank();
}

/* ---- Text --------------------------------------------------------------- */

static void ClearLine(u32 line) {
  CpuFill32(0, gBgVram.cbb1 + (1 + line * LINE_TILES) * 32, LINE_TILES * 32);
  CpuFill16(0, gBgVram.sbb1F[line * 2], 128);
  sScreen.dirtyLines |= 1 << line;
}

static void ClearText(void) {
  u32 i;

  for (i = 0; i < LINES; i++)
    ClearLine(i);
}

/* Writes text from a column of a line; it ends at a NUL or a "$". */
static void Print(u32 line, u32 col, const u8 *text, u32 palette) {
  for (; *text != 0 && *text != '$' && col < COLS; col++) {
    u32 tile = 1 + line * LINE_TILES + col * 2;
    u16 glyph;

    if (*text <= 127) {
      glyph = gCharWidthTable[*text - ' '][1] << 8 | gCharWidthTable[*text - ' '][0];
      text++;
    } else {
      glyph = text[1] << 8 | text[0];
      text += 2;
    }
    /* The glyph's lower half goes two tiles on, so build it apart. */
    {
      u32 buffer[24];

      CpuFill32(0, buffer, sizeof(buffer));
      CopyCharTilesToVRAMBuffer(buffer, glyph, 0x901);
      CpuCopy32(buffer, gBgVram.cbb1 + tile * 32, 32);
      CpuCopy32(buffer + 16, gBgVram.cbb1 + (tile + 1) * 32, 32);
    }
    gBgVram.sbb1F[line * 2][col] = palette << 12 | tile;
    gBgVram.sbb1F[line * 2 + 1][col] = palette << 12 | (tile + 1);
  }
  sScreen.dirtyLines |= 1 << line;
}

static void PrintCentred(u32 line, const u8 *text, u32 palette) {
  u32 length = 0;

  while (text[length] != 0 && text[length] != '$' && length < COLS)
    length++;
  Print(line, (COLS - length) / 2, text, palette);
}

/* "label: number", starting at a column. */
static void PrintNumber(u32 line, u32 col, const char *label, u32 number, u32 palette) {
  u8 text[COLS + 1];
  u8 digits[10];
  u32 length = 0;
  u32 count = 0;

  while (*label != 0 && length < COLS - 10)
    text[length++] = *label++;
  do {
    digits[count++] = '0' + number % 10;
    number /= 10;
  } while (number != 0);
  while (count != 0)
    text[length++] = digits[--count];
  text[length] = 0;
  Print(line, col, text, palette);
}

/* ---- Cards and cursor --------------------------------------------------- */

static void ComposeCard(u32 slot, u16 cardId) {
  u8 *dest = gBgVram.cbb4 + CARD_TILE(slot) * 32;
  u32 row;

  for (row = 0; row < 4; row++)
    CpuFill16(0, dest + row * 0x400, 0x100);
  if (cardId == CARD_NONE)
    CopyFaceDownCardTiles(dest);
  else
    CopyMiniCardTiles(dest, cardId);
  sScreen.dirtyCards |= 1 << slot;
}

static void PutCard(u32 index, u32 slot, u32 x, u32 y) {
  u16 *oam = (u16 *)&gOamBuffer[CARD_OAM + index];

  oam[0] = y | 0x2000;
  oam[1] = x | 0x8000;
  oam[2] = CARD_TILE(slot) | 2 << 10;
}

static void HideCard(u32 index) {
  HideOamSprite(&gOamBuffer[CARD_OAM + index]);
}

static void PutCursor(u32 x, u32 y) {
  u16 *oam = (u16 *)&gOamBuffer[0];

  oam[0] = y;
  oam[1] = x | 0x4000;
  oam[2] = CURSOR_PAL << 12;
}

static void HideCursor(void) {
  HideOamSprite(&gOamBuffer[0]);
}

/* ---- Stakes ------------------------------------------------------------- */

#define STAKE_ANTE   3
#define STAKE_COUNT  4

enum CasinoOutcome { CASINO_LOSE, CASINO_PUSH, CASINO_WIN };

struct CasinoStake {
  u16 amount; /* Domino, or 0 for an ante */
  u16 card;   /* the ante */
};

static const u16 sStakeAmounts[STAKE_ANTE] = {100, 1000, 10000};

/* Stand-ins until the pools are balanced: a low-level ante wins from the
 * second one. */
static const u16 sPrizes[2][5] = {
  {BLUE_EYES_WHITE_DRAGON, DARK_MAGICIAN, RED_EYES_B_DRAGON, SUMMONED_SKULL,
   GAIA_THE_FIERCE_KNIGHT},
  {SKULL_SERVANT, MYSTICAL_ELF, BEAVER_WARRIOR, CURSE_OF_DRAGON, GIANT_SOLDIER_OF_STONE},
};

static void DrawStakeMenu(u32 cursor) {
  u32 i;

  PrintCentred(1, (const u8 *)"Choose your stake", PAL_GOLD);
  for (i = 0; i < STAKE_ANTE; i++)
    PrintNumber(3 + i, 9, "Domino ", sStakeAmounts[i],
                CanAfford(sStakeAmounts[i]) ? PAL_WHITE : PAL_GREY);
  Print(3 + STAKE_ANTE, 9, (const u8 *)"Ante a card", PAL_WHITE);
  PutCursor(48, 48 + cursor * 16);
}

/* FALSE if the player walks away. Leaves the screen open if they don't. */
static bool32 ChooseStake(struct CasinoStake *stake) {
  u32 cursor = 0;

  OpenScreen();
  DrawStakeMenu(cursor);
  while (TRUE) {
    u16 pressed = WaitForButton(A_BUTTON | B_BUTTON | DPAD_UP | DPAD_DOWN);

    if (pressed & B_BUTTON) {
      PlayMusic(SFX_CANCEL);
      CloseScreen();
      return FALSE;
    }
    if ((pressed & DPAD_UP) && cursor > 0) {
      PlayMusic(SFX_MOVE_CURSOR);
      PutCursor(48, 48 + --cursor * 16);
    }
    if ((pressed & DPAD_DOWN) && cursor < STAKE_COUNT - 1) {
      PlayMusic(SFX_MOVE_CURSOR);
      PutCursor(48, 48 + ++cursor * 16);
    }
    if (!(pressed & A_BUTTON))
      continue;
    if (cursor == STAKE_ANTE) {
      CloseScreen();
      gAnte = CARD_NONE;
      DuelTrunkMenu();
      stake->amount = 0;
      stake->card = gAnte;
      OpenScreen();
      if (gAnte != CARD_NONE)
        return TRUE;
      DrawStakeMenu(cursor);
      continue;
    }
    if (!CanAfford(sStakeAmounts[cursor])) {
      PlayMusic(SFX_FORBIDDEN);
      continue;
    }
    PlayMusic(SFX_SELECT);
    RemoveMoney(sStakeAmounts[cursor]);
    stake->amount = sStakeAmounts[cursor];
    stake->card = CARD_NONE;
    return TRUE;
  }
}

/* Pays out and says what happened, under the game's final position. */
static void Settle(const struct CasinoStake *stake, enum CasinoOutcome outcome, u32 line) {
  static const char *const sVerdicts[] = {"Dealer wins", "Draw", "Player wins"};
  u16 card = stake->card;

  HideCursor();
  ClearLine(line);
  ClearLine(line + 1);
  ClearLine(line + 2);
  PrintCentred(line, (const u8 *)sVerdicts[outcome], PAL_GOLD);
  if (stake->amount != 0) {
    if (outcome == CASINO_WIN) {
      AddMoney(stake->amount * 2);
      PrintNumber(line + 1, 8, "Won Domino ", stake->amount, PAL_WHITE);
    } else if (outcome == CASINO_LOSE) {
      PrintNumber(line + 1, 8, "Lost Domino ", stake->amount, PAL_WHITE);
    } else {
      AddMoney(stake->amount);
    }
  } else if (outcome != CASINO_PUSH) {
    if (outcome == CASINO_WIN) {
      card = sPrizes[!IsNormalAnte(card)][RandRangeU16(0, ARRAY_LEN(sPrizes[0]) - 1)];
      AddCardQtyToTrunk(card, 1);
    } else {
      RemoveCardQtyFromTrunk(card, 1);
    }
    SetCardInfo(card);
    PrintCentred(line + 1, (const u8 *)(outcome == CASINO_WIN ? "You won" : "You lost"), PAL_WHITE);
    PrintCentred(line + 2, GetCurrentLanguageString(gCardInfo.name), PAL_WHITE);
    ComposeCard(CARD_SLOTS - 1, card);
    PutCard(CARD_OAM_PRIZE, CARD_SLOTS - 1, 8, line * 16 + 8);
  }
  Delay(30);
  WaitForButton(A_BUTTON | B_BUTTON);
  PlayMusic(SFX_SELECT);
  CloseScreen();
}

/* ---- Blackjack ---------------------------------------------------------- */

#define BJ_CARDS   6 /* a seventh card can't be taken */
#define BJ_X       48
#define BJ_DEALER_Y 24
#define BJ_PLAYER_Y 112
#define BJ_LEVELS  11 /* the level 11 monster is the Ace */
#define BJ_PAUSE   45

struct BjHand {
  u16 cards[BJ_CARDS];
  u8 count;
};

/* A monster of a level picked at random, so every rank is as likely as any. */
static u16 RandomRankCard(void) {
  while (TRUE) {
    u32 level = RandRangeU16(1, BJ_LEVELS);
    u32 count = 0;
    u32 pick;
    u32 i;

    for (i = 1; i < NUM_TRUE_CARDS; i++)
      if (gCardLevels[i] == level && gCardTypes[i] >= TYPE_DRAGON && gCardTypes[i] <= TYPE_PLANT)
        count++;
    if (count == 0)
      continue;
    pick = RandRangeU16(0, count - 1);
    for (i = 1; i < NUM_TRUE_CARDS; i++)
      if (gCardLevels[i] == level && gCardTypes[i] >= TYPE_DRAGON && gCardTypes[i] <= TYPE_PLANT
          && pick-- == 0)
        return i;
  }
}

static u32 HandTotal(const struct BjHand *hand, u32 count) {
  u32 total = 0;
  u32 aces = 0;
  u32 i;

  for (i = 0; i < count; i++) {
    u32 level = gCardLevels[hand->cards[i]];

    total += level;
    if (level == BJ_LEVELS)
      aces++;
  }
  while (total > 21 && aces != 0) {
    total -= 10;
    aces--;
  }
  return total;
}

static void Deal(struct BjHand *hand, u32 first, u32 y) {
  u32 i = hand->count++;

  hand->cards[i] = RandomRankCard();
  ComposeCard(first + i, hand->cards[i]);
  PutCard(first + i - 1, first + i, BJ_X + i * 32, y);
}

/* Slot 0 is the card back; the dealer has slots 1-6, the player 7-12. */
#define BJ_DEALER_SLOT 1
#define BJ_PLAYER_SLOT (BJ_DEALER_SLOT + BJ_CARDS)

static void DrawTotals(const struct BjHand *player, const struct BjHand *dealer, bool32 reveal,
                       bool32 playerTurn) {
  ClearLine(0);
  PrintNumber(0, 1, "You: ", HandTotal(player, player->count), playerTurn ? PAL_GOLD : PAL_WHITE);
  PrintNumber(0, 19, "Dealer: ", HandTotal(dealer, reveal ? dealer->count : 1),
              playerTurn ? PAL_WHITE : PAL_GOLD);
}

void CasinoBlackjack(void) {
  struct CasinoStake stake;
  struct BjHand player;
  struct BjHand dealer;
  enum CasinoOutcome outcome;
  u32 cursor = 0;
  u32 total;
  bool32 stood = FALSE;

  if (!ChooseStake(&stake))
    return;

  ClearText();
  HideCursor();
  ComposeCard(0, CARD_NONE);
  player.count = 0;
  dealer.count = 0;
  Deal(&player, BJ_PLAYER_SLOT, BJ_PLAYER_Y);
  Deal(&dealer, BJ_DEALER_SLOT, BJ_DEALER_Y);
  Deal(&player, BJ_PLAYER_SLOT, BJ_PLAYER_Y);
  Deal(&dealer, BJ_DEALER_SLOT, BJ_DEALER_Y);
  PutCard(BJ_DEALER_SLOT, 0, BJ_X + 32, BJ_DEALER_Y); /* the hole card */
  DrawTotals(&player, &dealer, FALSE, TRUE);

  /* A natural ends the game at once. */
  if (HandTotal(&player, 2) != 21 && HandTotal(&dealer, 2) != 21) {
    Print(4, 3, (const u8 *)"Hit", PAL_WHITE);
    Print(5, 3, (const u8 *)"Stand", PAL_WHITE);
    PutCursor(4, 64);
    while (!stood && HandTotal(&player, player.count) <= 21) {
      u16 pressed = WaitForButton(A_BUTTON | DPAD_UP | DPAD_DOWN);

      if (pressed & (DPAD_UP | DPAD_DOWN)) {
        cursor = !(pressed & DPAD_UP);
        PlayMusic(SFX_MOVE_CURSOR);
        PutCursor(4, 64 + cursor * 16);
      } else if (cursor == 1) {
        PlayMusic(SFX_SELECT);
        stood = TRUE;
      } else if (player.count < BJ_CARDS) {
        PlayMusic(SFX_SELECT);
        Deal(&player, BJ_PLAYER_SLOT, BJ_PLAYER_Y);
        DrawTotals(&player, &dealer, FALSE, TRUE);
      } else {
        PlayMusic(SFX_FORBIDDEN);
      }
    }
    ClearLine(4);
    ClearLine(5);
    HideCursor();
  }

  PutCard(BJ_DEALER_SLOT, BJ_DEALER_SLOT + 1, BJ_X + 32, BJ_DEALER_Y);
  DrawTotals(&player, &dealer, TRUE, FALSE);
  Delay(BJ_PAUSE);
  total = HandTotal(&player, player.count);
  if (stood) {
    while (HandTotal(&dealer, dealer.count) < 17 && dealer.count < BJ_CARDS) {
      Deal(&dealer, BJ_DEALER_SLOT, BJ_DEALER_Y);
      DrawTotals(&player, &dealer, TRUE, FALSE);
      Delay(BJ_PAUSE);
    }
  }
  if (total > 21)
    outcome = CASINO_LOSE;
  else if (HandTotal(&dealer, dealer.count) > 21 || total > HandTotal(&dealer, dealer.count))
    outcome = CASINO_WIN;
  else if (total < HandTotal(&dealer, dealer.count))
    outcome = CASINO_LOSE;
  else
    outcome = CASINO_PUSH;
  Settle(&stake, outcome, 4);
}

/* ---- Concentration ------------------------------------------------------ */

#define CONC_COLS  5
#define CONC_ROWS  4
#define CONC_CELLS (CONC_COLS * CONC_ROWS)
#define CONC_PAIRS (CONC_CELLS / 2)

struct ConcBoard {
  u16 cards[CONC_CELLS];
  u8 pairs[CONC_CELLS]; /* which pair lies here; its number is its tile slot */
  u8 taken[CONC_CELLS];
  u8 seen[CONC_CELLS];  /* cards the opponent remembers */
  u8 score[2];          /* the player's, the opponent's */
};

static u32 CellX(u32 cell) {
  return 16 + cell % CONC_COLS * 44;
}

static u32 CellY(u32 cell) {
  return 28 + cell / CONC_COLS * 32;
}

static void DealBoard(struct ConcBoard *board) {
  u32 i;
  u32 j;

  CpuFill16(0, board, sizeof(*board));
  for (i = 0; i < CONC_PAIRS; i++) {
    u32 card;

    do {
      card = RandomRankCard();
      for (j = 0; j < i && board->cards[j * 2] != card; j++)
        ;
    } while (j < i);
    board->cards[i * 2] = board->cards[i * 2 + 1] = card;
    board->pairs[i * 2] = board->pairs[i * 2 + 1] = i;
    ComposeCard(1 + i, card);
    Frame(); /* a few cards a frame is all the blank can take */
  }
  ComposeCard(0, CARD_NONE);
  for (i = CONC_CELLS - 1; i > 0; i--) {
    u16 card;
    u8 pair;

    j = RandRangeU16(0, i);
    card = board->cards[i];
    pair = board->pairs[i];
    board->cards[i] = board->cards[j];
    board->pairs[i] = board->pairs[j];
    board->cards[j] = card;
    board->pairs[j] = pair;
  }
  for (i = 0; i < CONC_CELLS; i++)
    PutCard(i, 0, CellX(i), CellY(i));
}

static void DrawScores(const struct ConcBoard *board, u32 turn) {
  ClearLine(0);
  PrintNumber(0, 1, "You: ", board->score[0], turn == 0 ? PAL_GOLD : PAL_WHITE);
  PrintNumber(0, 17, "Opponent: ", board->score[1], turn == 1 ? PAL_GOLD : PAL_WHITE);
}

static void Reveal(struct ConcBoard *board, u32 cell) {
  board->seen[cell] = TRUE;
  PutCard(cell, 1 + board->pairs[cell], CellX(cell), CellY(cell));
  PlayMusic(SFX_FLIP_FACE_UP);
}

/* Takes a matched pair, or turns both back over. */
static void Resolve(struct ConcBoard *board, u32 first, u32 second, u32 turn) {
  Delay(45);
  if (board->cards[first] == board->cards[second]) {
    board->taken[first] = board->taken[second] = TRUE;
    board->score[turn]++;
    HideCard(first);
    HideCard(second);
    PlayMusic(SFX_SELECT);
  } else {
    PutCard(first, 0, CellX(first), CellY(first));
    PutCard(second, 0, CellX(second), CellY(second));
    PlayMusic(SFX_CANCEL);
  }
}

static u32 RandomCell(const struct ConcBoard *board, u32 avoid) {
  u32 cell;

  do {
    cell = RandRangeU16(0, CONC_CELLS - 1);
  } while (board->taken[cell] || cell == avoid);
  return cell;
}

/* The other place a card the opponent has seen lies, or CONC_CELLS. */
static u32 RememberedMatch(const struct ConcBoard *board, u32 cell) {
  u32 i;

  for (i = 0; i < CONC_CELLS; i++)
    if (i != cell && !board->taken[i] && board->seen[i] && board->cards[i] == board->cards[cell])
      break;
  return i;
}

static void OpponentTurn(struct ConcBoard *board) {
  u32 first;
  u32 second;

  Delay(20);
  /* A pair it knows of both halves of comes first. */
  for (first = 0; first < CONC_CELLS; first++)
    if (!board->taken[first] && board->seen[first]
        && RememberedMatch(board, first) < CONC_CELLS)
      break;
  if (first == CONC_CELLS)
    first = RandomCell(board, CONC_CELLS);
  Reveal(board, first);
  Delay(20);
  second = RememberedMatch(board, first);
  if (second == CONC_CELLS)
    second = RandomCell(board, first);
  Reveal(board, second);
  Resolve(board, first, second, 1);
}

/* The next card left on the table in a direction, staying put if none. */
static u32 MoveCursor(const struct ConcBoard *board, u32 cell, u16 pressed) {
  s32 step = pressed & DPAD_LEFT ? -1 : pressed & DPAD_RIGHT ? 1
             : pressed & DPAD_UP ? -CONC_COLS : CONC_COLS;
  s32 next;

  for (next = cell + step; next >= 0 && next < CONC_CELLS; next += step)
    if (!board->taken[next])
      return next;
  return cell;
}

void CasinoConcentration(void) {
  struct CasinoStake stake;
  struct ConcBoard board;
  u32 cursor = 0;
  u32 first = CONC_CELLS;

  if (!ChooseStake(&stake))
    return;

  ClearText();
  HideCursor();
  DealBoard(&board);
  DrawScores(&board, 0);
  while (board.score[0] + board.score[1] < CONC_PAIRS) {
    u16 pressed;

    PutCursor(CellX(cursor), CellY(cursor));
    pressed = WaitForButton(A_BUTTON | DPAD_UP | DPAD_DOWN | DPAD_LEFT | DPAD_RIGHT);
    if (!(pressed & A_BUTTON)) {
      cursor = MoveCursor(&board, cursor, pressed);
      PlayMusic(SFX_MOVE_CURSOR);
      continue;
    }
    if (board.taken[cursor] || cursor == first)
      continue;
    Reveal(&board, cursor);
    if (first == CONC_CELLS) {
      first = cursor;
      continue;
    }
    HideCursor();
    Resolve(&board, first, cursor, 0);
    first = CONC_CELLS;
    DrawScores(&board, 1);
    if (board.score[0] + board.score[1] < CONC_PAIRS) {
      OpponentTurn(&board);
      DrawScores(&board, 0);
    }
    /* Put the cursor back on a card that is still there. */
    while (board.taken[cursor] && board.score[0] + board.score[1] < CONC_PAIRS)
      cursor = (cursor + 1) % CONC_CELLS;
  }
  DrawScores(&board, board.score[0] >= board.score[1] ? 0 : 1);
  Settle(&stake,
         board.score[0] > board.score[1] ? CASINO_WIN
         : board.score[0] < board.score[1] ? CASINO_LOSE
         : CASINO_PUSH,
         4);
}

#endif
