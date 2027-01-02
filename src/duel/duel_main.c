#include "global.h"
#include "debug_tools.h"
#include "mods.h"
#include "mod_settings.h"
#include "mods_audio.h"
#include "ui_mods.h"
#include "expanded_card_hand.h"
#include "mods.h"
#include "duel_mods.h"

extern const unsigned char gRomPtr_55[];
extern const unsigned char gRomPtr_56[];

struct TurnVoice {
  u16 duelistId;
  u16 soundId;
};

static void InitIngameDuel (void);
static void OpponentTurnTextAndVoice (void);
static void TryPlayingMyTurnVoice (void);
static bool8 DoesDuelistHaveTurnVoice (struct TurnVoice*);
static void DuelEnd (void);
static void FadeToBlack (void);
#if MOD_DUEL_RETRY
u16 LfsrNextWord(void);
#endif
static void InitDuelMetaData (void);
static void LoadOamAndEnableMosaic (void);
static void ReloadPalettesOnVBlank (void);
static void EmptyFunc_8021CDC (void);
static unsigned char IsDuelMainEntryEnabled (void);
static void StartPlayerLinkTurn (void);
static void StartOpponentLinkTurn (void);
static void PrepareLinkDuelHandshake (void);
static void InitLinkDuel (void);
static void OnLinkDuelEnd (void);
static void HandleLinkDuelResult (void);
static void InitLinkDuelData (void);
static void InitDuelistsAndBoard (void);
static void SetLinkDuelOutcomeFlag (void);
static void FadeToBlackAfterLinkDuel (void);
#if MOD_MOVE_CURSOR_TO_HAND_ON_DRAW
void AdjustBackgroundForCursorRowChange (unsigned char arg0, unsigned char arg1);
#endif



extern struct Duelist* gDuelistTable[];
extern struct TurnVoice gTurnVoices[];
extern u32 gOamBuffer[];
extern unsigned char gRitualEffectTable[];
void UpdateDuelGfxExceptField(void);
u32 AdjustBackgroundBeforeTurnStart(unsigned char);
void UpdateBoardCursorOam(void);
void WaitForVBlank(void);
void FlushDuelBoardGfx(void);

void UnblockTurnSummoning(unsigned char);
void UpdateDuelZonePtrs(unsigned char);
void CheckWinConditionExodia();    //implicit declaration shenanigans
void TryEvolveMothCards(void);
void PlayerTurnMain(void);
void AI_Main(void);
void FlipAtkPosCardsFaceUp(unsigned char);
void SwitchTurn(void);
void DecrementSorlTurns(unsigned char);
void UnlockCardsInRow(unsigned char);
void SetDuelType(unsigned char);
void ClearDuelDecks(void);
void InitDuelDeck(unsigned char, u16);
void ShuffleDuelDeck(unsigned char);
void InitBoard(void);
void InitDuelDisplay();
void SetVBlankCallback(void (*)(void));
void LoadPalettes(void);
void HandleOutcome(void);




void LoadOam(void);

void OverworldLoadGraphics(void);
void FadeOutAllMusic(u16);





void DuelMain (void) {
  struct DuelText duelText;
  MosaicEffect();
  InitIngameDuel();
#if MOD_DUEL_RETRY
retry:
#endif
  while (1) {
    unsigned char turn = WhoseTurn();
#if MOD_BOARD_HUD
    if (gDuelTurnNumber < 999)
      gDuelTurnNumber++;
#endif
    UpdateDuelGfxExceptField();
    if (turn == DUEL_PLAYER)
      AdjustBackgroundBeforeTurnStart(gDuelCursor.currentY);
    else
      AdjustBackgroundBeforeTurnStart(1);
    UpdateAllFieldMiniCardOamPositions();
    UpdateBoardCursorOam();
    WaitForVBlank();
    FlushDuelBoardGfx();
    ResetDuelTextData(&duelText);
    if (turn == DUEL_PLAYER) {
      duelText.textId = DUEL_TEXT_PLAYER_TURN;
      DisplayDuelText(&duelText);
    }
    else
      OpponentTurnTextAndVoice();
    UnblockTurnSummoning(ACTIVE_DUELIST);
    ResetNumTributes();
    UpdateDuelZonePtrs(turn);
#if MOD_DEBUG_MENU
    RulesetTurnStart();
    if (!PuzzleSkipsDraw(turn))
#endif
    if (NumEmptyZonesInRow(gTurnZones[4]) > 0) {
      TryDrawingCard(turn);
      if (IsDuelOver() == TRUE)
        break;
      PlayMusic(SFX_DRAW_CARD);
#if MOD_MOVE_CURSOR_TO_HAND_ON_DRAW
      if (turn == DUEL_PLAYER && MOD_ON(MOVE_CURSOR_TO_HAND_ON_DRAW)) {
        unsigned char oldY = gDuelCursor.currentY;
        gDuelCursor.currentY = PLAYER_HAND;
        gDuelCursor.destY = PLAYER_HAND;
        gDuelCursor.currentX = 0;
        gDuelCursor.destX = 0;
        AdjustBackgroundForCursorRowChange(oldY, PLAYER_HAND);
      }
#endif
    }
    UpdateDuelGfxExceptField();
    CheckWinConditionExodia(turn);
    if (IsDuelOver() == TRUE)
      break;
    TryDisplaySorlTurnsRemainingText();
    TryEvolveMothCards();
#if MOD_DEBUG_MENU
    if (turn == DUEL_PLAYER)
      PuzzleTurnStart();
#endif
    if (turn == DUEL_PLAYER)
      PlayerTurnMain();
    else
      AI_Main();
#if MOD_DEBUG_MENU
    if (turn == DUEL_OPPONENT)
      RulesetTurnEnd();
    else if (IsDuelOver() != TRUE && PuzzleTurnEnd())
      continue;
#endif
    if (IsDuelOver() == TRUE)
      break;
    ReturnMonstersToOwner();
#if MOD_EXPANDED_CARD_HAND
    ExpandedHand_EnforceSizeLimit(turn);
#endif
    FlipAtkPosCardsFaceUp(2);
    EndFirstTurnAttackBan();
    SwitchTurn();
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->defenseBlocked)
      gTurnDuelistBattleState[ACTIVE_DUELIST]->defenseBlocked = 0;
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->sorlTurns)
      DecrementSorlTurns(ACTIVE_DUELIST);
    UnlockCardsInRow(ACTIVE_DUELIST_MONSTER_ROW);
    UnlockCardsInRow(ACTIVE_DUELIST_HAND);
  }
#if MOD_DUEL_RETRY
  if ((MOD_ON(DUEL_RETRY) || IsTimedDuel()) && gDuelistStatus[DUEL_OPPONENT] != DUELIST_STATUS_DEFEAT) {
    bool8 replay;

    gDuelData.winner = DUEL_WINNER_OPPONENT;
    replay = OfferDuelRetry();
    if (!replay && gAnte != CARD_NONE)
      RemoveCardQtyFromTrunk(gAnte, 1);
    if (!replay)
      FadeOutMusic(2);
    FadeToBlack();
    if (!replay)
      return;
    LfsrNextWord(); /* a new shuffle */
    InitIngameDuel();
    goto retry;
  }
#endif
  DuelEnd();
}

static void InitIngameDuel (void) {
  unsigned char i;
  SetDuelType(0);
  InitDuelMetaData();
  gDuelData.duelist = *gDuelistTable[gDuelData.opponent];
  gDuelData.winner = DUEL_WINNER_OPPONENT;
  gDuelData.numRewardCards = 1;
  gDuelData.duelMusic = gDuelistTable[gDuelData.opponent]->duelMusic;
  gDuelData.winMusic = gDuelistTable[gDuelData.opponent]->winMusic;
  gDuelData.lossMusic = gDuelistTable[gDuelData.opponent]->lossMusic;
  ClearDuelDecks();
  InitDuelDeck(DUEL_PLAYER, 0);
  InitDuelDeck(DUEL_OPPONENT, gDuelData.opponent);
  for (i = 0; i < 2; i++)
    ShuffleDuelDeck(i);
  if (!RandRangeU8(0, 1))
    gWhoseTurn = DUEL_PLAYER;
  else
    gWhoseTurn = DUEL_OPPONENT;
  InitBoard();
  InitDuelLifePoints();
  InitDuelistStatus();
#if MOD_BOARD_HUD
  gDuelTurnNumber = 0;
#endif
#if MOD_DEBUG_MENU
  SetUpPuzzleDuel();
#endif
  gHideEffectText = 0;
  InitDuelDisplay();
  PlayMusic(gDuelData.duelMusic);
}

//FadeToBlackAfterDuel
static void FadeToBlack (void) {
  u16 i, j;
  struct PlttData* pltt;
  for (i = 0; i < 32; i++) {
    for (j = 0; j < 512; j++) {
      pltt = (struct PlttData*)&gPaletteBuffer[j];
      if (pltt->r) pltt->r--;
      if (pltt->g) pltt->g--;
      if (pltt->b) pltt->b--;
    }
    SetVBlankCallback(LoadPalettes);
    WaitForVBlank();
  }
}

// might also involve waiting for player input?
void DisplayDuelText (struct DuelText* arg0) {
  if (arg0->textId != 0xFF)
    DisplayDuelTextStringWithCards(gDuelTextStrings[arg0->textId], arg0->cardId, arg0->cardId2, arg0->rewardAmount, 0);
}

void ResetDuelTextData (struct DuelText* arg0) {
  arg0->cardId = 0;
  arg0->cardId2 = 0;
  arg0->rewardAmount = 0;
  arg0->cardId3 = 0;
  arg0->textId = 0xFF;
}

static void OpponentTurnTextAndVoice (void) {
#if MOD_CUSTOM_VOICES
  const u8 *line = ModTurnText();

  if (!TryModTurnVoice())
#endif
  TryPlayingMyTurnVoice();
#if MOD_VOICE_PORTRAITS
  if (MOD_ON(VOICE_PORTRAITS))
    ShowVoicePortrait();
#endif
#if MOD_CUSTOM_VOICES
  if (line != NULL)
    DisplayDuelTextStringWithCards((u8 *)line, 0, 0, 0, 0);
  else
#endif
  DisplayDuelTextStringWithCards(gMyTurnStrings[gDuelData.opponent], 0, 0, 0, 0);
}

static void TryPlayingMyTurnVoice (void) {
  struct TurnVoice turnVoice;
  turnVoice.duelistId = gDuelData.duelist.id;
  if (DoesDuelistHaveTurnVoice(&turnVoice))
    PlayMusic(turnVoice.soundId);
}

static bool8 DoesDuelistHaveTurnVoice (struct TurnVoice* turnVoice) {
  unsigned char i;
  for (i = 0; gTurnVoices[i].duelistId; i++)
    if (gTurnVoices[i].duelistId == turnVoice->duelistId) {
      turnVoice->soundId = gTurnVoices[i].soundId;
      return 1;
    }
  turnVoice->soundId = 0;
  return FALSE;
}

static void DuelEnd (void) {
  if (gDuelistStatus[DUEL_OPPONENT] == DUELIST_STATUS_DEFEAT)
    gDuelData.winner = DUEL_WINNER_PLAYER;
  else
    gDuelData.winner = DUEL_WINNER_OPPONENT;
  HandleOutcome();
  FadeOutMusic(2);
  FadeToBlack();
}

static void InitDuelMetaData (void) {
  unsigned char i;
  gDuelData.moneyReward = 0;
  gDuelData.duelMusic = 0;
  for (i = 0; i < 10; i++)
    gDuelData.rewardCards[i] = 0;
  gDuelData.capacityYield = 0;
  gDuelData.numRewardCards = 0;
  gDuelData.winner = DUEL_WINNER_OPPONENT;
  gDuelData.duelistLevelUpPending = 0;
  gDuelData.isDuelOver = 1;
  gDuelData.duelist = *gDuelistTable[0]; //dummy duelist?
}

void MosaicEffect (void) {
  u16 i, j;
  struct PlttData* pltt;
  u16 mos;

  for (i = 0; i < 128; i++)
    gOamBuffer[i * 2] |= 0x1000;

  SetVBlankCallback(LoadOamAndEnableMosaic);
  WaitForVBlank();

  for (i = 0; i < 32; i++) {
    for (j = 0; j < 512; j++) {
      pltt = (struct PlttData*)&gPaletteBuffer[j];
      if (pltt->r)
        pltt->r--;
      if (pltt->g)
        pltt->g--;
      if (pltt->b)
        pltt->b--;
    }
    SetVBlankCallback(ReloadPalettesOnVBlank);
    WaitForVBlank();
    EmptyFunc_8021CDC();
    mos = (i >> 1);
    REG_MOSAIC = (mos & 0xF) << 8 | (mos & 0xF);
  }
}

static void LoadOamAndEnableMosaic (void) {
  LoadOam();
  REG_MOSAIC = 0; //TODO
  REG_BG0CNT |= BGCNT_MOSAIC;
  REG_BG1CNT |= BGCNT_MOSAIC;
  REG_BG2CNT |= BGCNT_MOSAIC;
  REG_BG3CNT |= BGCNT_MOSAIC;
}

static void ReloadPalettesOnVBlank (void) {
  LoadPalettes();
}

static void EmptyFunc_8021CDC (void) {
}

static void TryRunDuelMainAndReloadOverworldIfEnabled (void) { //unused
  if (IsDuelMainEntryEnabled() == 1) {
    DuelMain();
    OverworldLoadGraphics();
  }
}

static unsigned char IsDuelMainEntryEnabled (void) {
  return 0;
}

unsigned char GetRitualNumTributes (unsigned short id) {
  SetCardInfo(id);
  return gRitualEffectTable[gCardInfo.ritualEffect];
}




//file split?
struct LinkDuelMenuState {
  int deckCapacity;  //TODO: long type?
  u32 deckCost;
  unsigned char deckSize;
  unsigned char menuAction;
  unsigned char selectedMenuItem;
  unsigned char blinkPhase;
  unsigned char blinkTimer;
  unsigned char animFrame;
  unsigned char animTimer;
};

extern unsigned char gLinkRecvState;
extern struct LinkDuelMenuState gLinkDuelMenuData;
extern u32 gLinkDuelExpectedDeckCapacity;
extern unsigned char gLinkDuelFlags[];
extern u16 gNewButtons;


void ExchangeLinkDuelPacketWithChecksum(void);
void DispatchReceivedLinkDuelPacketHandler(void);
void RunMonsterAttackScreen(void);
void UpdateAllDuelGfx(void);
void RedrawDuelGfxExceptField(void);
void InitLinkSerialHardware(void);

void ExchangeLinkDuelDecks(void);
void DecideLinkDuelFirstTurnByCoinFlip(void);



s32 GetCardsDrawn(unsigned char);
void IncreaseDeckCapacity(u32);
void SaveGame(void);
void InitCardsForDuelDeck(unsigned char, u16*);
void SetWhoseTurnToPlayer(void);

void LinkDuelMain (void) {
  unsigned char turn;
  struct DuelText duelText;
  PrepareLinkDuelHandshake();
  if (gLinkState.status)
    return;
  FadeOutAllMusic(2);
  PlayMusic(SFX_TRANSITION_OVERWORLD_TO_ANTE);
  MosaicEffect();
  InitLinkDuel();
  while (1) {
    turn = WhoseTurn();
    UpdateDuelGfxExceptField();
    ResetLinkDuelTextData(&duelText);
    if (turn == DUEL_PLAYER) {
      duelText.textId = DUEL_TEXT_PLAYER_TURN;
      DisplayLinkDuelText(&duelText);
    }
    else {
      duelText.textId = DUEL_TEXT_OPPONENT_LINK_TURN;
      DisplayLinkDuelText(&duelText);
    }
    WaitForLinkSync();
    UnblockTurnSummoning(ACTIVE_DUELIST);
    ResetNumTributes();
    UpdateDuelZonePtrs(turn);
    if (turn == DUEL_PLAYER)
      StartPlayerLinkTurn();
    else
      StartOpponentLinkTurn();
    if (IsDuelOver() == TRUE)
      break;
    ReturnMonstersToOwner();
    FlipAtkPosCardsFaceUp(2);
    EndFirstTurnAttackBan();
    SwitchTurn();
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->defenseBlocked)
      gTurnDuelistBattleState[ACTIVE_DUELIST]->defenseBlocked = FALSE;
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->sorlTurns)
      DecrementSorlTurns(ACTIVE_DUELIST);
    UnlockCardsInRow(ACTIVE_DUELIST_MONSTER_ROW);
    UnlockCardsInRow(ACTIVE_DUELIST_HAND);
    if (gLinkState.status)
      break;
  }
  OnLinkDuelEnd();
}

static void StartPlayerLinkTurn (void) {
  struct DuelText duelText;
  gLinkState.turnFlag = 0;
  if (NumEmptyZonesInRow(gTurnZones[4]) > 0) {
    TryDrawingCard(DUEL_PLAYER);
    if (IsDuelOver() == TRUE) {
      gLinkSendState = 3;
      DispatchLinkDuelSendHandler();
      ResetLinkDuelTextData(&duelText);
      duelText.textId = DUEL_TEXT_LINKING;
      DisplayLinkingDuelText(&duelText);
      do {
        ExchangeLinkDuelPacketWithChecksum();
      } while (gLinkState.status);
      return;
    }
    else
      PlayMusic(SFX_DRAW_CARD);
  }
  UpdateDuelGfxExceptField();
  CheckWinConditionExodia();
  if (IsDuelOver() == TRUE)
    return;
  TryDisplaySorlTurnsRemainingText();
  TryEvolveMothCards();
  PlayerTurnMain();
  if (IsDuelOver() == TRUE)
    return;
  gLinkSendState = 3;
  DispatchLinkDuelSendHandler();
  ResetLinkDuelTextData(&duelText);
  duelText.textId = DUEL_TEXT_LINKING;
  DisplayLinkingDuelText(&duelText);
  do {
    ExchangeLinkDuelPacketWithChecksum();
  } while (gLinkSyncByte);
}

static void StartOpponentLinkTurn (void) {
  struct DuelText duelText; //unused
  struct DuelCursor curPos = gDuelCursor;
  bool32 r4 = 0;

  gLinkState.turnFlag = 1;
  while (1) {
    do {
      ExchangeLinkDuelPacketWithChecksum();
    } while (gLinkState.status);
    DispatchReceivedLinkDuelPacketHandler();
    switch (gLinkRecvState) {
    case 3:
      r4 = 1;
      break;
    case 4:
      RunMonsterAttackScreen();
      UpdateAllDuelGfx();
      WaitForLinkSync();
      break;
    case 5:
      SetDuelFieldGfx(gDuel.field);
      DispatchCardEffectText();
      break;
    }
    if (IsDuelOver() == TRUE)
      r4 = 1;
    if (r4 == 1)
      break;
  }
  gDuelCursor = curPos;
  AdjustBackgroundBeforeTurnStart(gDuelCursor.currentY);
}

static void WaitForLinkSyncWithPeriodicTextRedisplay(void)
{
    struct DuelText duelText;
    s32 count;
    u8 *flag;

    if (gDuelType != DUEL_TYPE_LINK)
        return;
    ResetLinkDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_LINKING;
    DisplayLinkingDuelText(&duelText);
    count = 30;
    flag = &gLinkSyncByte;
    for (;;)
    {
        StartZeroLengthLinkTransfer();
        if (!*flag)
            break;
        count--;
        if (count == 0)
        {
            ResetLinkDuelTextData(&duelText);
            duelText.textId = 25;
            DisplayLinkDuelText(&duelText);
            ResetLinkDuelTextData(&duelText);
            duelText.textId = DUEL_TEXT_LINKING;
            DisplayLinkingDuelText(&duelText);
            count = 30;
        }
    }
    if (WhoseTurn() == DUEL_PLAYER)
        RedrawDuelGfxExceptField();
}

static void PrepareLinkDuelHandshake (void) {
  SetDuelType(6);
  InitLinkSerialHardware();
  InitLinkDuelData();
  ExchangeLinkDuelDecks();
  if (!gLinkState.status)
    if (gLinkDuelMenuData.deckCapacity != gLinkDuelExpectedDeckCapacity)
      gLinkState.status = 0xFE;
    else
      DecideLinkDuelFirstTurnByCoinFlip();
}

static void InitLinkDuel (void) {
  InitDuelistsAndBoard();
  InitDuelDisplay();
  PlayMusic(gDuelData.duelMusic);
  UpdateDuelGfxExceptField();
  gHideEffectText = 0;
}

static void OnLinkDuelEnd (void) {
  SetLinkDuelOutcomeFlag();
  HandleLinkDuelResult();
  FadeOutMusic(1);
  FadeToBlackAfterLinkDuel();
}

void WaitForLinkSync (void) {
  struct DuelText duelText;
  if (gDuelType != DUEL_TYPE_LINK)
    return;
  ResetLinkDuelTextData(&duelText);
  duelText.textId = DUEL_TEXT_LINKING;
  DisplayLinkingDuelText(&duelText);
  do {
    StartZeroLengthLinkTransfer();
  } while (gLinkSyncByte);
  if (WhoseTurn() == DUEL_PLAYER)
    RedrawDuelGfxExceptField();
}

static void LinkDuelWin (void) {
  struct DuelText duelText;
  IncreaseDeckCapacity(gDuelData.capacityYield);
  SaveGame();
  FadeOutMusic(4);
  if (gDuelLifePoints[DUEL_OPPONENT] == 0) {
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_OPPONENT_OUT_OF_LP;
    DisplayDuelText(&duelText);
  }
  else if (NumCardsInDeck(1) < GetCardsDrawn(1)) {
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_OPPONENT_DECK_OUT;
    DisplayDuelText(&duelText);
  }
  if (gDuelData.isDuelOver) {
    PlayMusic(gDuelData.winMusic);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_DUEL_VICTORY;
    DisplayDuelText(&duelText);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_CAPACITY_INCREASED;
    duelText.rewardAmount = gDuelData.capacityYield;
    DisplayDuelText(&duelText);
  }
}

static void LinkDuelLoss (void) {
  struct DuelText duelText;
  IncreaseDeckCapacity(5);
  SaveGame();
  FadeOutMusic(4);
  if (gDuelLifePoints[DUEL_PLAYER] == 0) {
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_PLAYER_OUT_OF_LP;
    DisplayDuelText(&duelText);
  }
  else if (NumCardsInDeck(0) < GetCardsDrawn(0)) {
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_PLAYER_DECK_OUT;
    DisplayDuelText(&duelText);
  }
  if (gDuelData.isDuelOver) {
    PlayMusic(gDuelData.lossMusic);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_DUEL_LOSS;
    DisplayDuelText(&duelText);
    ResetDuelTextData(&duelText);
    duelText.textId = DUEL_TEXT_CAPACITY_INCREASED;
    duelText.rewardAmount = 5;
    DisplayDuelText(&duelText);
  }
}

static void HandleLinkDuelResult (void) {
  if (gDuelData.winner == DUEL_WINNER_PLAYER)
    LinkDuelWin();
  else
    LinkDuelLoss();
}

static void InitLinkDuelData (void) {
  u32 i;

  for (i = 0; i < 9; i++)
    gLinkDuelFlags[i] = 0;

  for (i = 0; i < 10; i++)
    gDuelData.rewardCards[i] = 0;

  gDuelData.moneyReward = 0;
  gDuelData.opponent = 0;
  gDuelData.ante = gAnte;
  gDuelData.capacityYield = 10;
  gDuelData.numRewardCards = 0;
  gDuelData.winner = DUEL_WINNER_OPPONENT;
  gDuelData.duelistLevelUpPending = 0;
  gDuelData.isDuelOver = 1;
  gDuelData.duelist = *gDuelistTable[0];
  gDuelData.duelMusic = 500;
  gDuelData.winMusic = 43;
  gDuelData.lossMusic = 44;
  ClearDuelDecks();
  InitCardsForDuelDeck(DUEL_PLAYER, gDeckMenu.cards);
  ShuffleDuelDeck(0);
  SetWhoseTurnToPlayer();
}

static void InitDuelistsAndBoard (void) {
  InitDuelistStatus();
  SetDuelLifePoints(DUEL_PLAYER, gDuelData.duelist.playerLp);
  SetDuelLifePoints(DUEL_OPPONENT, gDuelData.duelist.lifePoints);
  InitBoard();
}

static void SetLinkDuelOutcomeFlag (void) {
  if (gDuelistStatus[DUEL_OPPONENT] == DUELIST_STATUS_DEFEAT)
    gDuelData.winner = DUEL_WINNER_PLAYER;
  else
    gDuelData.winner = DUEL_WINNER_OPPONENT;
}

static void FadeToBlackAfterLinkDuel (void) {
  u16 i, j;
  struct PlttData* pltt;

  for (i = 0; i < 32; i++) {
    for (j = 0; j < 512; j++) {
      pltt = (struct PlttData*)&gPaletteBuffer[j];
      if (pltt->r)
        pltt->r--;
      if (pltt->g)
        pltt->g--;
      if (pltt->b)
        pltt->b--;
    }
    SetVBlankCallback(LoadPalettes);
    WaitForVBlank();
  }
}




//split?
static unsigned short ProcessInput(void);
static void RefreshLinkDuelMenuForCurrentState (void);
static void MoveLinkDuelMenuCursorUp (void);
static void MoveLinkDuelMenuCursorDown (void);
static void DecreaseLinkDuelMenuDeckCapacityBy100 (void);
static void IncreaseLinkDuelMenuDeckCapacityBy100 (void);
static void DecreaseLinkDuelMenuDeckCapacityBy1000 (void);
static void IncreaseLinkDuelMenuDeckCapacityBy1000 (void);
static void HandleLinkDuelMenuPressA (void);
static void ConfirmLinkDuelMenuSelection (void);
static void HandleLinkDuelMenuPressB (void);
static void MaximizeLinkDuelMenuDeckCapacity (void);


void InitTrunkData(void);
void InitDeckData(void);
void ResetLinkDuelMenuData(void);
void LinkDuelInitDeckCapacity(int);
void InitializeLinkDuelMenuGraphics(void);
unsigned char LfsrNextByte(void);
bool8 IsPlayerDeckFull(void);
s32 IsCostWithinCapacity(void);
void SetLinkDuelMenuAction(unsigned char);
void ResetLinkDuelMenuBlinkCounter(void);
void ShowLinkDuelMenuCostExceedsDeckCapacityMessage(void);
void ShowLinkDuelMenuDeckNotFullMessage(void);
void TrunkMenuMain(void);
void SetLinkDuelMenuCursor(unsigned char);
u32 IsPlayerDeckNonempty(void);

u32 GetPlayerDeckCost(void);
void ShowLinkDuelMenuCostExceedsSelectedCapacityMessage(void);
void RedrawLinkDuelMenuForLinkDuelStart(void);
void ShowLinkDuelMenuCapacityMismatchMessage(void);
void ShowLinkDuelMenuLinkFailureMessage(void);



void FadeOutLinkDuelMenu(void);
void TickLinkDuelMenuBlinkTimer(void);
extern u16 gPressedButtons;
extern u16 gRepeatedOrNewButtons;



void UpdateFilteredInput_WithRepeat(void);
void AdvanceLinkDuelMenuBlinkPhase(void);
void UpdateLinkDuelMenuSelectedItemAnimation(void);
void RedrawLinkDuelMenuMain(void);
void AdvanceLinkDuelMenuMessageBlinkPhase(void);
void MoveLinkDuelMenuCursorToPreviousOption(void);
void MoveLinkDuelMenuCursorToNextOption(void);
void DecreaseLinkDuelMenuDeckCapacity(unsigned);
void IncreaseLinkDuelMenuDeckCapacity(unsigned);

void DismissLinkDuelMenuMessageAndRedrawMain(void);
void LinkDuelSetDeckCapacity(int);

//Link Duel Menu?

void LinkDuelMenu (void) {
  PlayMusic(MUSIC_DECK_ADJUSTMENT_MENU);
  InitTrunkData();
  InitDeckData();
  ResetLinkDuelMenuData();
  LinkDuelInitDeckCapacity(gLinkDuelMenuData.deckCost);
  InitializeLinkDuelMenuGraphics();
  while (1) {
    LfsrNextByte();
    if (gLinkDuelMenuData.menuAction == 1) { //ACTION_EXIT
      if (IsPlayerDeckFull() != 1) {
        SetLinkDuelMenuAction(5);
        ResetLinkDuelMenuBlinkCounter();
        PlayMusic(SFX_FORBIDDEN);
        ShowLinkDuelMenuDeckNotFullMessage();
      }
      else if (IsCostWithinCapacity() != 1) {
        SetLinkDuelMenuAction(7);
        ResetLinkDuelMenuBlinkCounter();
        PlayMusic(SFX_FORBIDDEN);
        ShowLinkDuelMenuCostExceedsDeckCapacityMessage();
      }
      else
        break;
    }
    else if (gLinkDuelMenuData.menuAction == 2) { //ACTION_OPEN_TRUNK
      PlayMusic(SFX_SELECT);
      TrunkMenuMain();
      SetLinkDuelMenuAction(0);
      ResetLinkDuelMenuData();
      SetLinkDuelMenuCursor(0);
      InitializeLinkDuelMenuGraphics();
    }
    else if (gLinkDuelMenuData.menuAction == 3)
      if (IsPlayerDeckNonempty() != 1) {
        SetLinkDuelMenuAction(0);
        PlayMusic(SFX_FORBIDDEN);
        RefreshLinkDuelMenuForCurrentState();
      }
      else {
        PlayMusic(SFX_SELECT);
        DeckMenuMain();
        SetLinkDuelMenuAction(0);
        ResetLinkDuelMenuData();
        SetLinkDuelMenuCursor(1);
        InitializeLinkDuelMenuGraphics();
      }
    else if (gLinkDuelMenuData.menuAction == 4)
      if (IsPlayerDeckFull() != 1) {
        SetLinkDuelMenuAction(5);
        ResetLinkDuelMenuBlinkCounter();
        PlayMusic(SFX_FORBIDDEN);
        ShowLinkDuelMenuDeckNotFullMessage();
      }
      else if (IsCostWithinCapacity() != 1) {
        SetLinkDuelMenuAction(7);
        ResetLinkDuelMenuBlinkCounter();
        PlayMusic(SFX_FORBIDDEN);
        ShowLinkDuelMenuCostExceedsDeckCapacityMessage();
      }
      else if (GetPlayerDeckCost() > gLinkDuelMenuData.deckCapacity) {
        SetLinkDuelMenuAction(6);
        ResetLinkDuelMenuBlinkCounter();
        PlayMusic(SFX_FORBIDDEN);
        ShowLinkDuelMenuCostExceedsSelectedCapacityMessage();
      }
      else {
        RedrawLinkDuelMenuForLinkDuelStart();
        LinkDuelMain();
        PlayMusic(MUSIC_DECK_ADJUSTMENT_MENU);
        if (gLinkState.status == 0xFE) {
          SetLinkDuelMenuAction(8);
          ResetLinkDuelMenuBlinkCounter();
          PlayMusic(SFX_FORBIDDEN);
          ShowLinkDuelMenuCapacityMismatchMessage();
        }
        else if (gLinkState.status) {
          SetLinkDuelMenuAction(9);
          ResetLinkDuelMenuBlinkCounter();
          PlayMusic(SFX_FORBIDDEN);
          ShowLinkDuelMenuLinkFailureMessage();
        }
        else {
          SetLinkDuelMenuAction(0);
          InitTrunkData();
          InitDeckData();
          ResetLinkDuelMenuData();
          SetLinkDuelMenuCursor(3);
          InitializeLinkDuelMenuGraphics();
        }
      }
    else
      switch (ProcessInput()) {
        case 0x40:
          MoveLinkDuelMenuCursorUp();
          break;
        case 0x80:
          MoveLinkDuelMenuCursorDown();
          break;
        case 0x20:
          DecreaseLinkDuelMenuDeckCapacityBy100();
          break;
        case 0x10:
          IncreaseLinkDuelMenuDeckCapacityBy100();
          break;
        case 0x120:     //R and RIGHT
          DecreaseLinkDuelMenuDeckCapacityBy1000();
          break;
        case 0x110:
          IncreaseLinkDuelMenuDeckCapacityBy1000();
          break;
        case 1:
          HandleLinkDuelMenuPressA();
          break;
        case 2:
          HandleLinkDuelMenuPressB();
          break;
        case 4:
        case 8:
          MaximizeLinkDuelMenuDeckCapacity();
          break;
        default:
          RefreshLinkDuelMenuForCurrentState();
          break;
      }
  }
  SaveGame();
  PlayMusic(SFX_SELECT);
  FadeOutLinkDuelMenu();
}

static unsigned short ProcessInput (void) {
  UpdateFilteredInput_WithRepeat();
  if (gNewButtons & A_BUTTON)
    return NEW_A_BUTTON;
  if (gNewButtons & B_BUTTON)
    return NEW_B_BUTTON;
  if (gNewButtons & SELECT_BUTTON)
    return NEW_SELECT_BUTTON;
  if (gNewButtons & START_BUTTON)
    return NEW_START_BUTTON;
  if (gRepeatedOrNewButtons & DPAD_UP)
    return REPEAT_DPAD_UP;
  if (gRepeatedOrNewButtons & DPAD_DOWN)
    return REPEAT_DPAD_DOWN;
  if ((gRepeatedOrNewButtons & DPAD_LEFT) && (gPressedButtons & R_BUTTON))
    return REPEAT_DPAD_LEFT | REPEAT_R_BUTTON;
  if ((gRepeatedOrNewButtons & DPAD_RIGHT) && (gPressedButtons & R_BUTTON))
    return REPEAT_DPAD_RIGHT | REPEAT_R_BUTTON;
  if (gRepeatedOrNewButtons & DPAD_LEFT)
    return REPEAT_DPAD_LEFT;
  if (gRepeatedOrNewButtons & DPAD_RIGHT)
    return REPEAT_DPAD_RIGHT;
  return 0;
}

static void RefreshLinkDuelMenuForCurrentState (void) {
  switch (gLinkDuelMenuData.menuAction) {
    case 0:
      AdvanceLinkDuelMenuBlinkPhase();
      UpdateLinkDuelMenuSelectedItemAnimation();
      RedrawLinkDuelMenuMain();
      break;
    case 5:
      AdvanceLinkDuelMenuMessageBlinkPhase();
      ShowLinkDuelMenuDeckNotFullMessage();
      break;
    case 6:
      AdvanceLinkDuelMenuMessageBlinkPhase();
      ShowLinkDuelMenuCostExceedsSelectedCapacityMessage();
      break;
    case 7:
      AdvanceLinkDuelMenuMessageBlinkPhase();
      ShowLinkDuelMenuCostExceedsDeckCapacityMessage();
      break;
    case 8:
      AdvanceLinkDuelMenuMessageBlinkPhase();
      ShowLinkDuelMenuCapacityMismatchMessage();
      break;
    case 9:
      AdvanceLinkDuelMenuMessageBlinkPhase();
      ShowLinkDuelMenuLinkFailureMessage();
      break;
    default:
      WaitForVBlank();
      break;
  }
}

static void MoveLinkDuelMenuCursorUp (void) {
  if (gLinkDuelMenuData.menuAction == 0) {
    MoveLinkDuelMenuCursorToPreviousOption();
    AdvanceLinkDuelMenuBlinkPhase();
    UpdateLinkDuelMenuSelectedItemAnimation();
    PlayMusic(SFX_MOVE_CURSOR);
    RedrawLinkDuelMenuMain();
  }
  else
    WaitForVBlank();
}

static void MoveLinkDuelMenuCursorDown (void) {
  if (gLinkDuelMenuData.menuAction == 0) {
    MoveLinkDuelMenuCursorToNextOption();
    AdvanceLinkDuelMenuBlinkPhase();
    UpdateLinkDuelMenuSelectedItemAnimation();
    PlayMusic(SFX_MOVE_CURSOR);
    RedrawLinkDuelMenuMain();
  }
  else
    WaitForVBlank();
}

static void DecreaseLinkDuelMenuDeckCapacityBy100 (void) {
  if (gLinkDuelMenuData.menuAction == 0) {
    DecreaseLinkDuelMenuDeckCapacity(100);
    AdvanceLinkDuelMenuBlinkPhase();
    UpdateLinkDuelMenuSelectedItemAnimation();
    PlayMusic(SFX_MOVE_CURSOR);
    RedrawLinkDuelMenuMain();
  }
  else
    WaitForVBlank();
}

static void IncreaseLinkDuelMenuDeckCapacityBy100 (void) {
  if (gLinkDuelMenuData.menuAction == 0) {
    IncreaseLinkDuelMenuDeckCapacity(100);
    AdvanceLinkDuelMenuBlinkPhase();
    UpdateLinkDuelMenuSelectedItemAnimation();
    PlayMusic(SFX_MOVE_CURSOR);
    RedrawLinkDuelMenuMain();
  }
  else
    WaitForVBlank();
}

static void DecreaseLinkDuelMenuDeckCapacityBy1000 (void) {
  if (gLinkDuelMenuData.menuAction == 0) {
    DecreaseLinkDuelMenuDeckCapacity(1000);
    AdvanceLinkDuelMenuBlinkPhase();
    UpdateLinkDuelMenuSelectedItemAnimation();
    PlayMusic(SFX_MOVE_CURSOR);
    RedrawLinkDuelMenuMain();
  }
  else
    WaitForVBlank();
}

static void IncreaseLinkDuelMenuDeckCapacityBy1000 (void) {
  if (gLinkDuelMenuData.menuAction == 0) {
    IncreaseLinkDuelMenuDeckCapacity(1000);
    AdvanceLinkDuelMenuBlinkPhase();
    UpdateLinkDuelMenuSelectedItemAnimation();
    PlayMusic(SFX_MOVE_CURSOR);
    RedrawLinkDuelMenuMain();
  }
  else
    WaitForVBlank();
}

static void HandleLinkDuelMenuPressA (void) {
  switch (gLinkDuelMenuData.menuAction) {
    case 0:
      ConfirmLinkDuelMenuSelection();
      break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      SetLinkDuelMenuAction(0);
      ResetLinkDuelMenuBlinkCounter();
      PlayMusic(SFX_CANCEL);
      DismissLinkDuelMenuMessageAndRedrawMain();
      break;
    default:
      WaitForVBlank();
  }
}

static void ConfirmLinkDuelMenuSelection (void) {
  switch (gLinkDuelMenuData.selectedMenuItem) {
    case 0:
      SetLinkDuelMenuAction(2);
      AdvanceLinkDuelMenuBlinkPhase();
      RedrawLinkDuelMenuMain();
      break;
    case 1:
      SetLinkDuelMenuAction(3);
      AdvanceLinkDuelMenuBlinkPhase();
      RedrawLinkDuelMenuMain();
      break;
    case 2:
      LinkDuelInitDeckCapacity(gLinkDuelMenuData.deckCost);
      AdvanceLinkDuelMenuBlinkPhase();
      PlayMusic(SFX_SELECT);
      RedrawLinkDuelMenuMain();
      break;
    case 3:
      SetLinkDuelMenuAction(4);
      AdvanceLinkDuelMenuBlinkPhase();
      RedrawLinkDuelMenuMain();
      break;
    case 4:
      SetLinkDuelMenuAction(1);
      AdvanceLinkDuelMenuBlinkPhase();
      RedrawLinkDuelMenuMain();
      break;
    default:
      WaitForVBlank();
  }
}

static void HandleLinkDuelMenuPressB (void) {
  switch (gLinkDuelMenuData.menuAction) {
    case 0:
      SetLinkDuelMenuCursor(4);
      AdvanceLinkDuelMenuBlinkPhase();
      UpdateLinkDuelMenuSelectedItemAnimation();
      PlayMusic(SFX_CANCEL);
      RedrawLinkDuelMenuMain();
      break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      SetLinkDuelMenuAction(0);
      ResetLinkDuelMenuBlinkCounter();
      PlayMusic(SFX_CANCEL);
      DismissLinkDuelMenuMessageAndRedrawMain();
      break;
    default:
      WaitForVBlank();
  }
}

static void MaximizeLinkDuelMenuDeckCapacity (void) {
  if (gLinkDuelMenuData.menuAction == 0) {
    LinkDuelSetDeckCapacity(65000);
    AdvanceLinkDuelMenuBlinkPhase();
    PlayMusic(SFX_SELECT);
    RedrawLinkDuelMenuMain();
  }
  else
    WaitForVBlank();
}

struct SpriteAnimEntry {
  unsigned char duration;
  unsigned char spriteCount;
  unsigned char filler2[2];
  struct SpriteOamEntry {u16 attr0; u16 attr1; u16 attr2; u16 attr3;} * sprites;
};

extern unsigned char gLinkDuelItemAnimIndex[];
extern struct SpriteAnimEntry (*gSpriteAnimEntryTable[]);

void UpdateLinkDuelMenuSelectedItemAnimation(void) {
  if (gLinkDuelMenuData.animTimer == 0) {
    unsigned char temp = gLinkDuelItemAnimIndex[gLinkDuelMenuData.selectedMenuItem];
    gLinkDuelMenuData.animFrame++;
    if (gSpriteAnimEntryTable[temp][gLinkDuelMenuData.animFrame].duration == 0)
      gLinkDuelMenuData.animFrame = 0;
  }
  if (gLinkDuelMenuData.animTimer == 0) {
    unsigned char temp = gLinkDuelItemAnimIndex[gLinkDuelMenuData.selectedMenuItem];
    gLinkDuelMenuData.animTimer = gSpriteAnimEntryTable[temp][gLinkDuelMenuData.animFrame].duration;
  }
  else
    gLinkDuelMenuData.animTimer--;
}

unsigned char GetPlayerDeckSize(void);

void ResetLinkDuelMenuData(void) {
  unsigned char temp;

  gLinkDuelMenuData.deckCost = GetPlayerDeckCost();
  gLinkDuelMenuData.deckSize = GetPlayerDeckSize();
  gLinkDuelMenuData.selectedMenuItem = 0;
  gLinkDuelMenuData.menuAction = 0;
  gLinkDuelMenuData.blinkPhase = 0;
  gLinkDuelMenuData.blinkTimer = 0;
  temp = gLinkDuelItemAnimIndex[0];
  gLinkDuelMenuData.animFrame = 0;
  gLinkDuelMenuData.animTimer = gSpriteAnimEntryTable[temp][0].duration;
}

extern unsigned char gLinkDuelMenuNextA[];
extern unsigned char gLinkDuelMenuNextB[];
extern unsigned char gLinkDuelBlinkNextA[];
extern unsigned char gLinkDuelItemAnimIndex[];
extern unsigned char gLinkDuelBlinkNextB[];

void MoveLinkDuelMenuCursorToPreviousOption(void) {
  gLinkDuelMenuData.selectedMenuItem = gLinkDuelMenuNextA[gLinkDuelMenuData.selectedMenuItem];
}

void MoveLinkDuelMenuCursorToNextOption(void) {
  gLinkDuelMenuData.selectedMenuItem = gLinkDuelMenuNextB[gLinkDuelMenuData.selectedMenuItem];
}

void SetLinkDuelMenuCursor(unsigned char arg0) {
  gLinkDuelMenuData.selectedMenuItem = arg0;
}

void ResetLinkDuelMenuBlinkCounter(void) {
  gLinkDuelMenuData.blinkPhase = 0;
  gLinkDuelMenuData.blinkTimer = 0;
}

unsigned char GetLinkDuelMenuBlinkPhase(void) {
  return gLinkDuelMenuData.blinkPhase;
}

void AdvanceLinkDuelMenuBlinkPhase(void) {
  if (gLinkDuelMenuData.blinkTimer == 0)
    gLinkDuelMenuData.blinkPhase = gLinkDuelBlinkNextA[gLinkDuelMenuData.blinkPhase];
  TickLinkDuelMenuBlinkTimer();
}

void AdvanceLinkDuelMenuMessageBlinkPhase(void) {
  if (gLinkDuelMenuData.blinkTimer == 0)
    gLinkDuelMenuData.blinkPhase = gLinkDuelBlinkNextB[gLinkDuelMenuData.blinkPhase];
  TickLinkDuelMenuBlinkTimer();
}

void TickLinkDuelMenuBlinkTimer(void) {
  if (gLinkDuelMenuData.blinkTimer == 0)
    gLinkDuelMenuData.blinkTimer = 3;
  else
    gLinkDuelMenuData.blinkTimer--;
}

void ResetLinkDuelMenuItemAnimation(void) {
  unsigned char temp = gLinkDuelItemAnimIndex[gLinkDuelMenuData.selectedMenuItem];
  gLinkDuelMenuData.animFrame = 0;
  gLinkDuelMenuData.animTimer = gSpriteAnimEntryTable[temp][0].duration;
}

void RefreshLinkDuelMenuItemAnimationTimer(void) {
  if (gLinkDuelMenuData.animTimer == 0) {
    unsigned char temp = gLinkDuelItemAnimIndex[gLinkDuelMenuData.selectedMenuItem];
    gLinkDuelMenuData.animTimer = gSpriteAnimEntryTable[temp][gLinkDuelMenuData.animFrame].duration;
  }
  else
     gLinkDuelMenuData.animTimer--;
}

void SetLinkDuelMenuAction (unsigned char arg0) {
  gLinkDuelMenuData.menuAction = arg0;
}

//unused?
static unsigned char GetLinkDuelMenuAction (void) {
  return gLinkDuelMenuData.menuAction;
}

//unused?
static void SetLinkDuelMenuDeckCapacityToMinimum (void) {
  gLinkDuelMenuData.deckCapacity = 100;
}

//TODO: param name: capacityToAdd?
void IncreaseLinkDuelMenuDeckCapacity (unsigned capacity) {
  if (gLinkDuelMenuData.deckCapacity == 65000)
    gLinkDuelMenuData.deckCapacity = 100;
  else {
    gLinkDuelMenuData.deckCapacity += capacity;
    if (gLinkDuelMenuData.deckCapacity > 65000)
      gLinkDuelMenuData.deckCapacity = 65000;
  }
}

//TODO: param name: capacityToRemove?
void DecreaseLinkDuelMenuDeckCapacity (unsigned capacity) {
  if (gLinkDuelMenuData.deckCapacity == 100)
    gLinkDuelMenuData.deckCapacity = 65000;
  else {
    gLinkDuelMenuData.deckCapacity -= capacity;
    if (gLinkDuelMenuData.deckCapacity < 100)
      gLinkDuelMenuData.deckCapacity = 100;
  }
}

void LinkDuelSetDeckCapacity (int capacity) {
  if (capacity > 65000)
    capacity = 65000;
  else if (capacity < 100)
    capacity = 100;
  gLinkDuelMenuData.deckCapacity = capacity;
}

//TODO: replace numbers with MAX_CAPACITY and MIN_CAPACITY?
void LinkDuelInitDeckCapacity (int deckCost) {
  if (deckCost > 65000)
    return;
  gLinkDuelMenuData.deckCapacity = 100;
  if (deckCost <= 100)
    return;
  do {
    if (gLinkDuelMenuData.deckCapacity == 65000)
      gLinkDuelMenuData.deckCapacity = 100;
    else {
      gLinkDuelMenuData.deckCapacity += 100;
      if (gLinkDuelMenuData.deckCapacity > 65000)
        gLinkDuelMenuData.deckCapacity = 65000;
    }
  } while (deckCost > gLinkDuelMenuData.deckCapacity);
}

extern u32 gCbb0TilesD[];
extern u16 gBgFillTileF[];
extern u16 gBgFillTileE[];
extern u16 gBgFillTileD[];
extern u16 gBgFillTileC[];
extern u16 gBgFillTileB[];
extern u16 gBgFillTileA[];

extern u16 gSbb1ERows12D[][12];
extern u16 gSbb1ARows26D[][26];
extern u16 gSbb18Rows8D[][8];

extern u16 gSbb1DRows28D[][28];
extern u16 gSbb1CRows26D[][26];
extern u16 gSbb1BRows24D[][24];


extern u32 gCbb0TilesC[];
extern u16 gSbb1ERows12C[][12];
extern u16 gSbb1ARows26C[][26];
extern u16 gSbb18Rows8C[][8];
extern u16 gSbb1DRows28C[][28];
extern u16 gSbb1CRows26C[][26];
extern u16 gSbb1BRows24C[][24];


extern u32 gCbb0TilesB[];
extern u16 gSbb1ERows12B[][12];
extern u16 gSbb1ARows26B[][26];
extern u16 gSbb18Rows8B[][8];
extern u16 gSbb1DRows28B[][28];
extern u16 gSbb1CRows26B[][26];
extern u16 gSbb1BRows24B[][24];

extern u32 gCbb0TilesA[];
extern u16 gSbb1ERows12A[][12];
extern u16 gSbb1ARows26A[][26];
extern u16 gSbb18Rows8A[][8];
extern u16 gSbb1DRows28A[][28];
extern u16 gSbb1CRows26A[][26];
extern u16 gSbb1BRows24A[][24];

extern u32 gCbb0TilesE[];

extern u16 gPaletteRowFixed80[];
extern unsigned char gC18BC[];
extern unsigned char gLinkDuelSpriteGroupIndices[];

// Destinations are row-0 tilemap pointers plus (row+i)*32 tiles; plain [row+i][col] indexing changes giv allocation and no longer matches.
void LoadLinkDuelMenuLocalizedGraphics (void) {
  u32 i;
  switch (gLanguage) {
    case 1:
      LZ77UnCompWram(gCbb0TilesD, gBgVram.cbb0 + 0x8000);
      CpuFastFill(gBgFillTileF[0] & 0xF000, gBgVram.cbb0 + 0xF000, 0x800);
      CpuFastFill(gBgFillTileE[0] & 0xF000, gBgVram.cbb0 + 0xE800, 0x800);
      CpuFastFill(gBgFillTileD[0] & 0xF000, gBgVram.cbb0 + 0xE000, 0x800);
      CpuFastFill(gBgFillTileC[0] & 0xF000, gBgVram.cbb0 + 0xD800, 0x800);
      CpuFastFill(gBgFillTileB[0] & 0xF000, gBgVram.cbb0 + 0xD000, 0x800);
      CpuFastFill(gBgFillTileA[0] & 0xF000, gBgVram.cbb0 + 0xC000, 0x800);
      for (i = 0; i < 4; i++) {
        CpuCopy16(gSbb1ERows12D[i], &gBgVram.sbb1E[0][9] + (8 + i) * 32, 24);
        CpuCopy16(gSbb1ARows26D[i], &gBgVram.sbb1A[0][2] + (8 + i) * 32, 52);
        CpuCopy16(gSbb18Rows8D[i], &gBgVram.sbb18[0][11] + (8 + i) * 32, 16);
      }
      for (i = 0; i < 6; i++) {
        CpuCopy16(gSbb1DRows28D[i], &gBgVram.sbb1D[0][1] + (7 + i) * 32, 56);
        CpuCopy16(gSbb1CRows26D[i], &gBgVram.sbb1C[0][2] + (7 + i) * 32, 52);
        CpuCopy16(gSbb1BRows24D[i], &gBgVram.sbb1B[0][3] + (7 + i) * 32, 48);
      }
      break;
    case 2:
      LZ77UnCompWram(gCbb0TilesC, gBgVram.cbb0 + 0x8000);
      CpuFastFill(gBgFillTileF[0] & 0xF000, gBgVram.cbb0 + 0xF000, 0x800);
      CpuFastFill(gBgFillTileE[0] & 0xF000, gBgVram.cbb0 + 0xE800, 0x800);
      CpuFastFill(gBgFillTileD[0] & 0xF000, gBgVram.cbb0 + 0xE000, 0x800);
      CpuFastFill(gBgFillTileC[0] & 0xF000, gBgVram.cbb0 + 0xD800, 0x800);
      CpuFastFill(gBgFillTileB[0] & 0xF000, gBgVram.cbb0 + 0xD000, 0x800);
      CpuFastFill(gBgFillTileA[0] & 0xF000, gBgVram.cbb0 + 0xC000, 0x800);
      for (i = 0; i < 4; i++) {
        CpuCopy16(gSbb1ERows12C[i], &gBgVram.sbb1E[0][9] + (8 + i) * 32, 24);
        CpuCopy16(gSbb1ARows26C[i], &gBgVram.sbb1A[0][2] + (8 + i) * 32, 52);
        CpuCopy16(gSbb18Rows8C[i], &gBgVram.sbb18[0][11] + (8 + i) * 32, 16);
      }
      for (i = 0; i < 6; i++) {
        CpuCopy16(gSbb1DRows28C[i], &gBgVram.sbb1D[0][1] + (7 + i) * 32, 56);
        CpuCopy16(gSbb1CRows26C[i], &gBgVram.sbb1C[0][2] + (7 + i) * 32, 52);
        CpuCopy16(gSbb1BRows24C[i], &gBgVram.sbb1B[0][3] + (7 + i) * 32, 48);
      }
      break;
    case 3:
      LZ77UnCompWram(gCbb0TilesB, gBgVram.cbb0 + 0x8000);
      CpuFastFill(gBgFillTileF[0] & 0xF000, gBgVram.cbb0 + 0xF000, 0x800);
      CpuFastFill(gBgFillTileE[0] & 0xF000, gBgVram.cbb0 + 0xE800, 0x800);
      CpuFastFill(gBgFillTileD[0] & 0xF000, gBgVram.cbb0 + 0xE000, 0x800);
      CpuFastFill(gBgFillTileC[0] & 0xF000, gBgVram.cbb0 + 0xD800, 0x800);
      CpuFastFill(gBgFillTileB[0] & 0xF000, gBgVram.cbb0 + 0xD000, 0x800);
      CpuFastFill(gBgFillTileA[0] & 0xF000, gBgVram.cbb0 + 0xC000, 0x800);
      for (i = 0; i < 4; i++) {
        CpuCopy16(gSbb1ERows12B[i], &gBgVram.sbb1E[0][9] + (8 + i) * 32, 24);
        CpuCopy16(gSbb1ARows26B[i], &gBgVram.sbb1A[0][2] + (8 + i) * 32, 52);
        CpuCopy16(gSbb18Rows8B[i], &gBgVram.sbb18[0][11] + (8 + i) * 32, 16);
      }
      for (i = 0; i < 6; i++) {
        CpuCopy16(gSbb1DRows28B[i], &gBgVram.sbb1D[0][1] + (7 + i) * 32, 56);
        CpuCopy16(gSbb1CRows26B[i], &gBgVram.sbb1C[0][2] + (7 + i) * 32, 52);
        CpuCopy16(gSbb1BRows24B[i], &gBgVram.sbb1B[0][3] + (7 + i) * 32, 48);
      }
      break;
    case 4:
      LZ77UnCompWram(gCbb0TilesA, gBgVram.cbb0 + 0x8000);
      CpuFastFill(gBgFillTileF[0] & 0xF000, gBgVram.cbb0 + 0xF000, 0x800);
      CpuFastFill(gBgFillTileE[0] & 0xF000, gBgVram.cbb0 + 0xE800, 0x800);
      CpuFastFill(gBgFillTileD[0] & 0xF000, gBgVram.cbb0 + 0xE000, 0x800);
      CpuFastFill(gBgFillTileC[0] & 0xF000, gBgVram.cbb0 + 0xD800, 0x800);
      CpuFastFill(gBgFillTileB[0] & 0xF000, gBgVram.cbb0 + 0xD000, 0x800);
      CpuFastFill(gBgFillTileA[0] & 0xF000, gBgVram.cbb0 + 0xC000, 0x800);
      for (i = 0; i < 4; i++) {
        CpuCopy16(gSbb1ERows12A[i], &gBgVram.sbb1E[0][9] + (8 + i) * 32, 24);
        CpuCopy16(gSbb1ARows26A[i], &gBgVram.sbb1A[0][2] + (8 + i) * 32, 52);
        CpuCopy16(gSbb18Rows8A[i], &gBgVram.sbb18[0][11] + (8 + i) * 32, 16);
      }
      for (i = 0; i < 6; i++) {
        CpuCopy16(gSbb1DRows28A[i], &gBgVram.sbb1D[0][1] + (7 + i) * 32, 56);
        CpuCopy16(gSbb1CRows26A[i], &gBgVram.sbb1C[0][2] + (7 + i) * 32, 52);
        CpuCopy16(gSbb1BRows24A[i], &gBgVram.sbb1B[0][3] + (7 + i) * 32, 48);
      }
      break;
    default:
      LZ77UnCompWram(gCbb0TilesE, gBgVram.cbb0 + 0x8000);
      CpuFastFill(gBgFillTileF[0], gBgVram.cbb0 + 0xF000, 0x800);
      CpuFastFill(gBgFillTileE[0], gBgVram.cbb0 + 0xE800, 0x800);
      CpuFastFill(gBgFillTileD[0], gBgVram.cbb0 + 0xE000, 0x800);
      CpuFastFill(gBgFillTileC[0], gBgVram.cbb0 + 0xD800, 0x800);
      CpuFastFill(gBgFillTileB[0], gBgVram.cbb0 + 0xD000, 0x800);
      CpuFastFill(gBgFillTileA[0], gBgVram.cbb0 + 0xC000, 0x800);
      for (i = 0; i < 4; i++) {
        CpuCopy16(gBgFillTileF + i * 30, &gBgVram.sbb1E[0][0] + (8 + i) * 32, 60);
        CpuCopy16(gBgFillTileB + i * 30, &gBgVram.sbb1A[0][0] + (8 + i) * 32, 60);
        CpuCopy16(gBgFillTileA + i * 30, &gBgVram.sbb18[0][0] + (8 + i) * 32, 60);
      }
      for (i = 0; i < 6; i++) {
        CpuCopy16(gBgFillTileE + i * 30, &gBgVram.sbb1D[0][0] + (7 + i) * 32, 60);
        CpuCopy16(gBgFillTileD + i * 30, &gBgVram.sbb1C[0][0] + (7 + i) * 32, 60);
        CpuCopy16(gBgFillTileC + i * 30, &gBgVram.sbb1B[0][0] + (7 + i) * 32, 60);
      }
      break;
  }
  CpuCopy16(gPaletteRowFixed80, gPaletteBuffer + 80, 32);
}

void LoadLinkDuelMenuStringTilesAndPalette (void) {
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x6000, gC18BC, 0x1801);
  CpuFill16(0, gBgVram.cbb0 + 0xC800, 0x800);
  gPaletteBuffer[0xE0] = 0;
  gPaletteBuffer[0xE1] = 0x7FFF;
  gPaletteBuffer[0xE2] = 0;
  gPaletteBuffer[0xF0] = 0;
  gPaletteBuffer[0xF1] = 0x1F;
  gPaletteBuffer[0xF2] = 0;
}

extern u8 gCbb0TilesF[];
extern u16 gSbb1FRowsG[][30];
extern u16 gPaletteBlockD[];

__attribute__((section(".textsub80238C4")))
void FadeOutLinkDuelMenu (void) {
  unsigned short i, j;
  for (i = 0; i < 16; i++) {
    for (j = 0; j < 512; j++) {
      struct PlttData *pltt = (struct PlttData*)&gPaletteBuffer[j];
      if (pltt->r > 1)
        pltt->r -= 2;
      else
        pltt->r = 0;
      if (pltt->g > 1)
        pltt->g -= 2;
      else
        pltt->g = 0;
      if (pltt->b > 1)
        pltt->b -= 2;
      else
        pltt->b = 0;
    }
    SetVBlankCallback(LoadPalettes);
    WaitForVBlank();
  }
}

__attribute__((section(".textsub8023DD8")))
void LoadLinkDuelMenuBackgroundTilemapAndPalette (void) {
  u32 i;
  LZ77UnCompWram(gCbb0TilesF, gBgVram.cbb0);
  for (i = 0; i < 20; i++) {
    CpuCopy16(gSbb1FRowsG[i], gBgVram.sbb1F[i], 60);
  }
  CpuCopy16(gPaletteBlockD, gPaletteBuffer, 128);
}

extern u8 *gTitleDataPtrB;

__attribute__((section(".textsub8023E28")))
void LoadLinkDuelMenuSpriteTilesAndPalette(void) {
  LZ77UnCompWram((void *)gRomPtr_55, gTitleDataPtrB);
  CopySpriteTilesToObjCharBuffer(0, gTitleDataPtrB, 0x100);
  CpuSet((void *)gRomPtr_56, (void *)0x02000200, 0x50);
}

// Placed in its own section so it lands at 0x08023E60 between the
// still-asm helpers in asm/code3.s (see ldscript.ld).
__attribute__((section(".textsub8023E60")))
void WriteSpriteEntryToOamWithPriorities(struct SpriteAnimEntry *entry, u32 *dest, u8 second, u8 first) {
  u32 i;
  for (i = 0; i < entry->spriteCount; i++) {
    *dest = ((entry->sprites[i].attr1 << 16) | entry->sprites[i].attr0) & 0xFFFFF3FF;
    *dest++ = *dest | ((first << 10) & 0xC00);
    *dest = entry->sprites[i].attr2 & 0xFFFFF3FF;
    *dest++ = *dest | ((second << 10) & 0xC00);
  }
}

__attribute__((section(".textsub8023EB8")))
void WriteHiddenOamEntriesForSpriteEntry (struct SpriteAnimEntry* arg0, unsigned long* arg1) {
  unsigned i;
  for (i = 0; i < arg0->spriteCount; i++) {
    *arg1++ = 0x200;
    *arg1++ = 0x1000000;
  }
}

/* Retail pads this 34-byte function to the next 4-byte boundary with
   0x0000 rather than the assembler's default Thumb nop padding. */
__attribute__((section(".textsub8023EB8")))
const u16 Padding8023EB8 = 0;

__attribute__((section(".textsub8023EDC")))
void FillOamBufferWithHiddenEntries (void) {
  unsigned i;
  unsigned long* ptr = (unsigned long*)gOamBuffer;
  for (i = 0; i < 128; i++) {
    *ptr++ = 0x200;
    *ptr++ = 0x1000000;
  }
}

__attribute__((section(".textsub8023720")))
void WriteLinkDuelMenuSelectedItemSprite (void) {
  unsigned char temp = gLinkDuelItemAnimIndex[gLinkDuelMenuData.selectedMenuItem];
  struct SpriteAnimEntry **gptr = gSpriteAnimEntryTable;
  struct SpriteAnimEntry **tbl = &gptr[temp];
  /* The entry address is formed as a byte offset added to *tbl (rather
     than &gSpriteAnimEntryTable[temp][animFrame]) so the scaled index is the first operand
     of the final add, as in retail. */
  struct SpriteAnimEntry *animEntry = (struct SpriteAnimEntry *)((gLinkDuelMenuData.animFrame << 3) + (unsigned)(u8 *)*tbl);
  u32 *oam = gOamBuffer + 2;
  unsigned i;
  u32 v;
  for (i = 0; i < animEntry->spriteCount; i++) {
    v = ((animEntry->sprites[i].attr1 << 16) | animEntry->sprites[i].attr0) & 0xFFFFF3FF;
    *oam = v;
    /* The duplicate store is load-bearing for byte-matching: it keeps
       retail's str + stmia pair for this slot. */
    *oam = v;
    oam++;
    *oam = animEntry->sprites[i].attr2 & 0xFFFFF3FF;
    *oam |= 0xC00;
    oam++;
  }
}

__attribute__((section(".textsub802382C")))
void WriteLinkDuelMenuFixedSpritesMessageDisplay (void) {
  u32 *oam;
  u32 *oam2;
  u32 *start;
  u32 *nextOam;
  struct SpriteAnimEntry **gptr;
  struct SpriteAnimEntry **tbl;
  struct SpriteAnimEntry *temp;
  unsigned i;
  start = gOamBuffer + 6;
  tbl = gSpriteAnimEntryTable;
  temp = tbl[16];
  /* The intermediate nextOam assignments are load-bearing for
     byte-matching: they keep the oam copy from start (and the oam2
     computation from oam) from being folded away, matching retail's
     register allocation (gptr in r8, oam2 in ip). */
  nextOam = start + 2;
  oam = start;
  i = 0;
  gptr = tbl;
  nextOam = oam + 2;
  oam2 = nextOam;
  {
    u32 v;
    for (i = 0; i < temp->spriteCount; i++) {
      v = ((temp->sprites[i].attr1 << 16) | temp->sprites[i].attr0) & 0xFFFFF3FF;
      *oam = v;
      *oam = v;
      oam++;
      *oam = temp->sprites[i].attr2 & 0xFFFFF3FF;
      *oam |= 0xC00;
      oam++;
    }
  }
  temp = gptr[17];
  oam = oam2;
  {
    u32 v;
    for (i = 0; i < temp->spriteCount; i++) {
      v = ((temp->sprites[i].attr1 << 16) | temp->sprites[i].attr0) & 0xFFFFF3FF;
      *oam = v;
      *oam = v;
      oam++;
      *oam = temp->sprites[i].attr2 & 0xFFFFF3FF;
      *oam |= 0xC00;
      oam++;
    }
  }
}

__attribute__((section(".textsub8023788")))
void WriteLinkDuelMenuFixedSpritesMainDisplay(void){
  struct SpriteAnimEntry *src;
  u32 *oam;
  unsigned i;
  u32 *p;
  struct SpriteAnimEntry **tbl;
  p = gOamBuffer + 6;
  if (p) {
    p = gOamBuffer + 6;
    src = gSpriteAnimEntryTable[16];
  } else {
    p = (u32 *)((char *)gOamBuffer + 24);
    src = gSpriteAnimEntryTable[16];
  }
  oam = p;
  i = 0;
  tbl = gSpriteAnimEntryTable;
  for (; i < src->spriteCount; i++) {
    { u32 t = ((src->sprites[i].attr1 << 16) | src->sprites[i].attr0) & 0xFFFFF3FF; *oam = t; *oam = t; *oam = t; }
    { u32 f = 0x400; *oam |= f; } oam++;
    { u32 w = src->sprites[i].attr2 & 0xFFFFF3FF; *oam = w; *oam = w; }
    *oam |= 0xC00; oam++;
  }
  src = tbl[17];
  oam = p + 2;
  for (i = 0; i < src->spriteCount; i++) {
    { u32 t = ((src->sprites[i].attr1 << 16) | src->sprites[i].attr0) & 0xFFFFF3FF; *oam = t; *oam = t; *oam = t; }
    { u32 f = 0x400; *oam |= f; } oam++;
    { u32 w = src->sprites[i].attr2 & 0xFFFFF3FF; *oam = w; *oam = w; }
    *oam |= 0xC00; oam++;
  }
}

__attribute__((section(".textsub8023EF8")))
void WriteLinkDuelMenuMessageSprite (unsigned char arg0) {
  struct SpriteAnimEntry *temp = gSpriteAnimEntryTable[arg0];
  u32 *oam = gOamBuffer + 4;
  unsigned i;
  for (i = 0; i < temp->spriteCount; i++) {
    *oam = ((temp->sprites[i].attr1 << 16) | temp->sprites[i].attr0) & 0xFFFFF3FF;
    *oam |= 0x400;
    oam++;
    *oam = temp->sprites[i].attr2 & 0xFFFFF3FF;
    *oam |= 0x400;
    oam++;
  }
}

__attribute__((section(".textsub8023F4C")))
void ResetBackgroundScrollOffsets(void) {
  gBG0VOFS = 0;
  gBG0HOFS = 0;
  gBG1VOFS = 0;
  gBG1HOFS = 0;
  gBG2VOFS = 0;
  gBG2HOFS = 0;
  gBG3VOFS = 0;
  gBG3HOFS = 0;
}

extern u8 gBlendPhaseIndices[];
extern u16 gBlendAlphaTable[];

__attribute__((section(".textsub8023FD4")))
void UpdateLinkDuelMenuMainBlending (void) {
  gBLDCNT = 0xCD8;
  gBLDALPHA = gBlendAlphaTable[gBlendPhaseIndices[gLinkDuelMenuData.blinkPhase]];
  gBLDY = 0;
}

__attribute__((section(".textsub80240BC")))
void ResetLinkDuelTextData (struct DuelText* arg0) {
  arg0->cardId = 0;
  arg0->cardId2 = 0;
  arg0->rewardAmount = 0;
  arg0->cardId3 = 0;
  arg0->textId = 0xFF;
}

extern u8 gLinkSendBuffer[];
extern u8 gLinkRecvBuffer[];
void InitializeLinkTransferState(void);
u16 ComputeLinkDataChecksum(u8*, u32);
void ExchangeLinkDataTryingBothFlows(void);

struct Unk80C18D8Entry {
  u8 *data;
  u32 size;
};
extern struct Unk80C18D8Entry gLinkPacketTableE[];

struct Unk80C1910Entry {
  u8 *ptr;
  u32 len;
};
extern struct Unk80C1910Entry gLinkPacketTableD[];

__attribute__((section(".textsub80240CC")))
void ExchangeLinkDuelDecks(void)
{
  u8 *dst;
  u8 *src;
  u32 len;
  s32 i;
  InitializeLinkTransferState();
  dst = gLinkSendBuffer;
  for (i = 0; gLinkPacketTableE[i].data != 0; i++) {
    src = gLinkPacketTableE[i].data;
    len = gLinkPacketTableE[i].size;
    while (len != 0) {
      *dst++ = *src++;
      len--;
    }
  }
  gLinkState.sendBufferBase = gLinkSendBuffer;
  gLinkState.recvBufferBase = gLinkRecvBuffer;
  gLinkState.transferWordLimit = 0x67;
  gLinkState.dataChecksum = ComputeLinkDataChecksum(gLinkSendBuffer, 0x67);
  ExchangeLinkDataTryingBothFlows();
  if (gLinkState.status == 0) {
    src = gLinkRecvBuffer;
    for (i = 0; gLinkPacketTableD[i].ptr != 0; i++) {
      dst = gLinkPacketTableD[i].ptr;
      len = gLinkPacketTableD[i].len;
      while (len != 0) {
        *dst++ = *src++;
        len--;
      }
    }
  }
}

extern u8 gLinkHeaderBytes[];

__attribute__((section(".textsub802417C")))
void DecideLinkDuelFirstTurnByCoinFlip(void)
{
  InitializeLinkTransferState();
  gLinkSendBuffer[0] = RandRangeU8(0, 1);
  gLinkSendBuffer[1] = gLinkHeaderBytes[0];
  gLinkSendBuffer[2] = gLinkHeaderBytes[1];
  gLinkSendBuffer[3] = gLinkHeaderBytes[2];
  gLinkSendBuffer[4] = gLinkHeaderBytes[3];
  gLinkSendBuffer[5] = gLinkHeaderBytes[4];
  gLinkSendBuffer[6] = gLinkHeaderBytes[5];
  gLinkState.sendBufferBase = gLinkSendBuffer;
  gLinkState.recvBufferBase = gLinkRecvBuffer;
  gLinkState.transferWordLimit = 7;
  gLinkState.dataChecksum = ComputeLinkDataChecksum(gLinkSendBuffer, 7);
  ExchangeLinkDataTryingBothFlows();
  if (gLinkState.status == 0) {
    if (gLinkSendBuffer[0] == gLinkRecvBuffer[0]) {
      if (gLinkState.handshakeMode == 0)
        gWhoseTurn = 0;
      else
        gWhoseTurn = 1;
    } else {
      if (gLinkState.handshakeMode == 0)
        gWhoseTurn = 1;
      else
        gWhoseTurn = 0;
    }
  }
}

__attribute__((section(".textsub802421C")))
void SetLinkDuelFirstTurnFromLinkRole(void)
{
  InitializeLinkTransferState();
  gLinkSendBuffer[0] = RandRangeU8(0, 1);
  gLinkSendBuffer[1] = gLinkHeaderBytes[0];
  gLinkSendBuffer[2] = gLinkHeaderBytes[1];
  gLinkSendBuffer[3] = gLinkHeaderBytes[2];
  gLinkSendBuffer[4] = gLinkHeaderBytes[3];
  gLinkSendBuffer[5] = gLinkHeaderBytes[4];
  gLinkSendBuffer[6] = gLinkHeaderBytes[5];
  gLinkState.sendBufferBase = gLinkSendBuffer;
  gLinkState.recvBufferBase = gLinkRecvBuffer;
  gLinkState.transferWordLimit = 7;
  gLinkState.dataChecksum = ComputeLinkDataChecksum(gLinkSendBuffer, 7);
  ExchangeLinkDataTryingBothFlows();
  if (gLinkState.status == 0) {
    if (gLinkState.handshakeMode == 0)
      gWhoseTurn = 0;
    else
      gWhoseTurn = 1;
  }
}

__attribute__((section(".textsub802421C")))
void SetLinkDuelFirstTurnFromOppositeLinkRole(void)
{
  InitializeLinkTransferState();
  gLinkSendBuffer[0] = RandRangeU8(0, 1);
  gLinkSendBuffer[1] = gLinkHeaderBytes[0];
  gLinkSendBuffer[2] = gLinkHeaderBytes[1];
  gLinkSendBuffer[3] = gLinkHeaderBytes[2];
  gLinkSendBuffer[4] = gLinkHeaderBytes[3];
  gLinkSendBuffer[5] = gLinkHeaderBytes[4];
  gLinkSendBuffer[6] = gLinkHeaderBytes[5];
  gLinkState.sendBufferBase = gLinkSendBuffer;
  gLinkState.recvBufferBase = gLinkRecvBuffer;
  gLinkState.transferWordLimit = 7;
  gLinkState.dataChecksum = ComputeLinkDataChecksum(gLinkSendBuffer, 7);
  ExchangeLinkDataTryingBothFlows();
  if (gLinkState.status == 0) {
    if (gLinkState.handshakeMode == 0)
      gWhoseTurn = 1;
    else
      gWhoseTurn = 0;
  }
}

/*
//sl = gSpriteAnimEntryTable
//r7 = gLinkDuelSpriteGroupIndices[i]

struct OamTemp {
  unsigned long attr01, attr23;
} gOamBufferr[128];
void WriteLinkDuelMenuOptionSpritesMainDisplay (void) {
  unsigned i, j;
  for (i = 0; i < 7; i++) {
    if (i == gLinkDuelMenuData.selectedMenuItem) {
      for (j = 0; j < gSpriteAnimEntryTable[gLinkDuelSpriteGroupIndices[i]][0].spriteCount; j++) {

      }

    }
    else {

    }
  }
}

void WriteLinkDuelMenuMessageSprite (unsigned char arg0) {
  unsigned i;
  for (i = 0; i < gSpriteAnimEntryTable[arg0].spriteCount; i++) {
    gOamBuffer[2 * 2 + 
  }
}
*/

__attribute__((section(".textsub8023F90")))
void InitializeLinkDuelMenuMainBlending (void) {
  gBLDCNT = 0xCD8;
  gBLDALPHA = gBlendAlphaTable[gBlendPhaseIndices[gLinkDuelMenuData.blinkPhase]];
  gBLDY = 0;
}

extern u8 gLinkDuelBlendIndex[];
extern u16 gLinkDuelBlendAlpha[];

extern unsigned char gLinkDuelSpriteGroupIndices[];
extern unsigned char gLinkDuelItemIndexTable[];

__attribute__((section(".textsub8023544")))
void WriteLinkDuelMenuOptionSpritesMainDisplay(void)
{
  unsigned char *idxArrB;
  unsigned char *idxArrA;
  u16 alt = 0xC00;
  u32 *oam = gOamBuffer + 20;
  unsigned i;
  unsigned char idx;
  for (i = 0; i < 7; i++) {
    idxArrB = gLinkDuelSpriteGroupIndices;
    idxArrA = gLinkDuelItemIndexTable;
    if (i == gLinkDuelMenuData.selectedMenuItem) {
      struct SpriteAnimEntry *temp;
      u32 *dst;
      unsigned j;
      idx = idxArrB[i];
      temp = gSpriteAnimEntryTable[idx];
      dst = oam;
      for (j = 0; j < temp->spriteCount; j++) {
        *dst = ((temp->sprites[j].attr1 << 16) | temp->sprites[j].attr0) & 0xFFFFF3FF;
        *dst |= 0x400;
        dst++;
        *dst = temp->sprites[j].attr2 & 0xFFFFF3FF;
        *dst |= alt;
        dst++;
      }
    } else {
      struct SpriteAnimEntry *temp;
      u32 *dst;
      unsigned j;
      u32 v;
      idx = idxArrA[i];
      temp = gSpriteAnimEntryTable[idx];
      dst = oam;
      for (j = 0; j < temp->spriteCount; j++) {
        v = ((temp->sprites[j].attr1 << 16) | temp->sprites[j].attr0) & 0xFFFFF3FF;
        *dst = v;
        *dst = v;
        dst++;
        *dst = temp->sprites[j].attr2 & 0xFFFFF3FF;
        *dst |= 0xC00;
        dst++;
      }
    }
    oam += gSpriteAnimEntryTable[idx]->spriteCount * 2;
  }
}

__attribute__((section(".textsub8024018")))
void ApplyLinkDuelMenuMessageBlending(void) {
  gBLDCNT = 0xEDC;
  gBLDALPHA = gLinkDuelBlendAlpha[gLinkDuelBlendIndex[gLinkDuelMenuData.blinkPhase]];
  gBLDY = 4;
}

__attribute__((section(".textsub802405C")))
void DisplayLinkDuelText (struct DuelText* arg0) {
  if (arg0->textId != 0xFF)
    DisplayDuelTextStringWithCards(gDuelTextStrings[arg0->textId], arg0->cardId, arg0->cardId2, arg0->rewardAmount, 0);
}

void DisplayLinkDuelTextboxText(u8*, u16, u16, u16, u16);

__attribute__((section(".textsub802408C")))
void DisplayLinkingDuelText (struct DuelText* arg0) {
  if (arg0->textId != 0xFF)
    DisplayLinkDuelTextboxText(gDuelTextStrings[arg0->textId], arg0->cardId, arg0->cardId2, arg0->rewardAmount, 0);
}

__attribute__((section(".textsub8023634")))
void WriteLinkDuelMenuOptionSpritesMessageDisplay(void) {
  u32 *oam2 = gOamBuffer + 20;
  u32 i;
  for (i = 0; i <= 6; i++) {
    unsigned char idx;
    struct SpriteAnimEntry *entry;
    u32 *oam;
    u32 j;
    if (i == gLinkDuelMenuData.selectedMenuItem) {
      idx = ((unsigned char *)0x080C184B)[i];
      entry = gSpriteAnimEntryTable[idx];
      oam = oam2;
      for (j = 0; j < entry->spriteCount; j++) {
        *oam = *oam = ((entry->sprites[j].attr1 << 16) | entry->sprites[j].attr0) & 0xFFFFF3FF;
        oam++;
        *oam = entry->sprites[j].attr2 & 0xFFFFF3FF;
        *oam |= 0xC00;
        oam++;
      }
    } else {
      idx = ((unsigned char *)0x080C1844)[i];
      entry = gSpriteAnimEntryTable[idx];
      oam = oam2;
      for (j = 0; j < entry->spriteCount; j++) {
        *oam = *oam = ((entry->sprites[j].attr1 << 16) | entry->sprites[j].attr0) & 0xFFFFF3FF;
        oam++;
        *oam = entry->sprites[j].attr2 & 0xFFFFF3FF;
        *oam |= 0xC00;
        oam++;
      }
    }
    oam2 += gSpriteAnimEntryTable[idx]->spriteCount * 2;
  }
}

void WriteLinkDuelMenuFixedSpritesMessageDisplay(void);

void WriteLinkDuelMenuOptionSpritesMainDisplay(void);
void WriteLinkDuelMenuFixedSpritesMainDisplay(void);
void WriteLinkDuelMenuSelectedItemSprite(void);
void WriteLinkDuelMenuNumbers(void);

__attribute__((section(".textsub8023998")))
void InitializeLinkDuelMenuGraphics(void) {
  LoadLinkDuelMenuLocalizedGraphics();
  LoadLinkDuelMenuStringTilesAndPalette();
  LoadLinkDuelMenuBackgroundTilemapAndPalette();
  LoadLinkDuelMenuSpriteTilesAndPalette();
  FillOamBufferWithHiddenEntries();
  ResetBackgroundScrollOffsets();
  InitializeLinkDuelMenuMainBlending();
  WriteLinkDuelMenuNumbers();
  WriteLinkDuelMenuSelectedItemSprite();
  WriteLinkDuelMenuOptionSpritesMainDisplay();
  WriteLinkDuelMenuFixedSpritesMainDisplay();
  DisableDisplay();
  LoadPalettes();
  LoadVRAM();
  LoadBgOffsets();
  LoadBlendingRegs();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  REG_BG2CNT = 0x1902;
  REG_BG3CNT = 0x1F03;
  REG_DISPCNT = 0x1C00;
}

__attribute__((section(".textsub8023A14")))
void RedrawLinkDuelMenuMain(void) {
  WriteLinkDuelMenuNumbers();
  WriteLinkDuelMenuSelectedItemSprite();
  WriteLinkDuelMenuOptionSpritesMainDisplay();
  WriteLinkDuelMenuFixedSpritesMainDisplay();
  UpdateLinkDuelMenuMainBlending();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadCharblock3();
  LoadBlendingRegs();
}

__attribute__((section(".textsub8023A44")))
void DismissLinkDuelMenuMessageAndRedrawMain(void) {
  unsigned long *oam;
  WriteLinkDuelMenuOptionSpritesMainDisplay();
  WriteLinkDuelMenuFixedSpritesMainDisplay();
  oam = (unsigned long *)(gOamBuffer + 4);
  WriteHiddenOamEntriesForSpriteEntry(gSpriteAnimEntryTable[18], oam);
  oam -= 4;
  WriteHiddenOamEntriesForSpriteEntry(gSpriteAnimEntryTable[18], oam);
  UpdateLinkDuelMenuMainBlending();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT &= 0xFDFF;
}

__attribute__((section(".textsub8023AE4")))
void ShowLinkDuelMenuCostExceedsDeckCapacityMessage(void) {
  WriteLinkDuelMenuOptionSpritesMessageDisplay();
  WriteLinkDuelMenuFixedSpritesMessageDisplay();
  WriteLinkDuelMenuMessageSprite(0x14);
  ApplyLinkDuelMenuMessageBlending();
  REG_BG1CNT = 0x1C09;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG1_ON;
}

__attribute__((section(".textsub8023A98")))
void ShowLinkDuelMenuDeckNotFullMessage(void) {
  WriteLinkDuelMenuOptionSpritesMessageDisplay();
  WriteLinkDuelMenuFixedSpritesMessageDisplay();
  WriteLinkDuelMenuMessageSprite(0x16);
  ApplyLinkDuelMenuMessageBlending();
  REG_BG1CNT = 0x1A09;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG1_ON;
}

__attribute__((section(".textsub8023B30")))
void ShowLinkDuelMenuCostExceedsSelectedCapacityMessage(void) {
  WriteLinkDuelMenuOptionSpritesMessageDisplay();
  WriteLinkDuelMenuFixedSpritesMessageDisplay();
  WriteLinkDuelMenuMessageSprite(0x13);
  ApplyLinkDuelMenuMessageBlending();
  REG_BG1CNT = 0x1D09;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG1_ON;
}

__attribute__((section(".textsub8023C14")))
void RedrawLinkDuelMenuForLinkDuelStart(void) {
  WriteLinkDuelMenuOptionSpritesMessageDisplay();
  WriteLinkDuelMenuFixedSpritesMessageDisplay();
  ApplyLinkDuelMenuMessageBlending();
  REG_BG1CNT = 0x1809;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG1_ON;
}

__attribute__((section(".textsub8023CC0")))
void WriteLinkDuelMenuDeckSizeDigits(unsigned char arg0, unsigned char arg1) {
  u16 *dst;

  ConvertU16ToDigitBuffer(arg0, 0);
  dst = (u16 *)0x0200CE30;
  *dst++ = (arg1 << 12) | gDigitBufferU16[3] + 0x301;
  *dst++ = (arg1 << 12) | gDigitBufferU16[4] + 0x301;
  *dst++ = 0xE30C;
  *dst++ = 0xE305;
  *dst = 0xE301;
}
void WriteLinkDuelMenuDeckCostDigits(u32 arg0, u8 arg1);
void WriteLinkDuelMenuSelectedCapacityDigits(int arg0, u8 arg1);
unsigned GetDeckCapacity(void);

__attribute__((section(".textsub8023C58")))
void WriteLinkDuelMenuNumbers(void) {
  if (gLinkDuelMenuData.deckSize == 0x28) {
    WriteLinkDuelMenuDeckSizeDigits(gLinkDuelMenuData.deckSize, 0xE);
  } else {
    WriteLinkDuelMenuDeckSizeDigits(gLinkDuelMenuData.deckSize, 0xF);
  }
  if (gLinkDuelMenuData.deckCapacity >= gLinkDuelMenuData.deckCost) {
    WriteLinkDuelMenuSelectedCapacityDigits(gLinkDuelMenuData.deckCapacity, 0xE);
  } else {
    WriteLinkDuelMenuSelectedCapacityDigits(gLinkDuelMenuData.deckCapacity, 0xF);
  }
  if (GetDeckCapacity() >= gLinkDuelMenuData.deckCost) {
    WriteLinkDuelMenuDeckCostDigits(gLinkDuelMenuData.deckCost, 0xE);
  } else {
    WriteLinkDuelMenuDeckCostDigits(gLinkDuelMenuData.deckCost, 0xF);
  }
}

__attribute__((section(".textsub8023D20")))
void WriteLinkDuelMenuDeckCostDigits(u32 arg0, u8 arg1) {
  u16 *dst;

  ConvertU16ToDigitBuffer((u16)arg0, 0);
  dst = (u16 *)0x0200CF70;
  *dst++ = (arg1 << 12) | gDigitBufferU16[0] + 0x301;
  *dst++ = (arg1 << 12) | gDigitBufferU16[1] + 0x301;
  *dst++ = (arg1 << 12) | gDigitBufferU16[2] + 0x301;
  *dst++ = (arg1 << 12) | gDigitBufferU16[3] + 0x301;
  *dst++ = (arg1 << 12) | gDigitBufferU16[4] + 0x301;
}

__attribute__((section(".textsub8023D7C")))
void WriteLinkDuelMenuSelectedCapacityDigits (int arg0, u8 arg1) {
  u16 *p;
  int pal;
  ConvertU16ToDigitBuffer(arg0, 0);
  p = (u16 *)0x0200CEF0;
  pal = arg1 << 12;
  *p++ = gDigitBufferU16[0] + 0x301 | pal;
  *p++ = gDigitBufferU16[1] + 0x301 | pal;
  *p++ = gDigitBufferU16[2] + 0x301 | pal;
  *p++ = gDigitBufferU16[3] + 0x301 | pal;
  *p = pal | (gDigitBufferU16[4] + 0x301);
}

__attribute__((section(".textsub8023BC8")))
void ShowLinkDuelMenuLinkFailureMessage(void) {
  WriteLinkDuelMenuOptionSpritesMessageDisplay();
  WriteLinkDuelMenuFixedSpritesMessageDisplay();
  WriteLinkDuelMenuMessageSprite(0x12);
  ApplyLinkDuelMenuMessageBlending();
  REG_BG1CNT = 0x1E09;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG1_ON;
}

__attribute__((section(".textsub8023B7C")))
void ShowLinkDuelMenuCapacityMismatchMessage(void) {
  WriteLinkDuelMenuOptionSpritesMessageDisplay();
  WriteLinkDuelMenuFixedSpritesMessageDisplay();
  WriteLinkDuelMenuMessageSprite(0x15);
  ApplyLinkDuelMenuMessageBlending();
  REG_BG1CNT = 0x1B09;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
  LoadBlendingRegs();
  REG_DISPCNT |= DISPCNT_BG1_ON;
}
