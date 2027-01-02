#include "global.h"
#include "debug_tools.h"
#include "mods.h"
#include "mod_settings.h"
#include "ui_mods.h"
#include "expanded_card_hand.h"
#include "summon_animations.h"

static CONST_DATA signed char gCardXTable[] = {
  [BOARD_CURSOR_TOP_LEFT] = - 17,
  [BOARD_CURSOR_TOP_RIGHT] = 17,
  [BOARD_CURSOR_BOTTOM_LEFT] = - 17,
  [BOARD_CURSOR_BOTTOM_RIGHT] = 17
};

static CONST_DATA signed char gCardScrollYTable[] = {
  [BOARD_CURSOR_TOP_LEFT] = -16,
  [BOARD_CURSOR_TOP_RIGHT] = -16,
  [BOARD_CURSOR_BOTTOM_LEFT] = 16,
  [BOARD_CURSOR_BOTTOM_RIGHT] = 16
};

static CONST_DATA unsigned char gDuelCursorPhaseNext[] = {1, 1, 0, 0};

// opponent hand field graphics (R button screen)
static const unsigned char* CONST_DATA gFieldTilesets[] = {
  [FIELD_ARENA] = gFieldArenaTileset,
  [FIELD_FOREST] = gFieldForestTileset,
  [FIELD_WASTELAND] = gFieldWastelandTileset,
  [FIELD_MOUNTAIN] = gFieldMountainTileset,
  [FIELD_SOGEN] = gFieldSogenTileset,
  [FIELD_UMI] = gFieldUmiTileset,
  [FIELD_YAMI] = gFieldYamiTileset
};

static const unsigned short (* CONST_DATA gFieldTilemaps[])[31] = {
  [FIELD_ARENA] = gFieldArenaTilemapRows,
  [FIELD_FOREST] = gFieldForestTilemapRows,
  [FIELD_WASTELAND] = gFieldWastelandTilemapRows,
  [FIELD_MOUNTAIN] = gFieldMountainTilemapRows,
  [FIELD_SOGEN] = gFieldSogenTilemapRows,
  [FIELD_UMI] = gFieldUmiTilemapRows,
  [FIELD_YAMI] = gFieldYamiTilemapRows
};

static const unsigned short * CONST_DATA gFieldPalettes[] = {
  [FIELD_ARENA] = gFieldArenaBoardPalette,
  [FIELD_FOREST] = gFieldForestBoardPalette,
  [FIELD_WASTELAND] = gFieldWastelandBoardPalette,
  [FIELD_MOUNTAIN] = gFieldMountainBoardPalette,
  [FIELD_SOGEN] = gFieldSogenBoardPalette,
  [FIELD_UMI] = gFieldUmiBoardPalette,
  [FIELD_YAMI] = gFieldYamiBoardPalette
};


void ClearCbb4AndCbb5Buffers (void);
void LoadOpponentHandFieldGfx (void);
void LoadOpponentHandCharblocksAndPalettes (void);
void RunOpponentHandVBlankCallback (void);


void MirrorDuelCursorCoordinates (void) {
  gDuelCursor.currentX = 4 - gDuelCursor.currentX;
  switch (gDuelCursor.currentY) {
    case 0:
      gDuelCursor.currentY = 3;
      break;
    case 1:
      gDuelCursor.currentY = 2;
      break;
    case 2:
      gDuelCursor.currentY = 1;
      break;
    case 3:
      gDuelCursor.currentY = 0;
      break;
  }

  gDuelCursor.destX = 4 - gDuelCursor.destX;
  switch (gDuelCursor.destY) {
    case 0:
      gDuelCursor.destY = 3;
      break;
    case 1:
      gDuelCursor.destY = 2;
      break;
    case 2:
      gDuelCursor.destY = 1;
      break;
    case 3:
      gDuelCursor.destY = 0;
      break;
  }
}
//TODO: BoardMoveCursorUp? MoveBoardCursorUp?
void MoveCursorUp (void) {
  PlayMusic(SFX_MOVE_CURSOR);
#if MOD_OPPONENT_HAND_SCROLL
  if (gDuelCursor.currentY == OPPONENT_HAND_ROW)
    return;
  /* Not while a card is being placed, or against another player. */
  if (MOD_ON(OPPONENT_HAND_SCROLL) && gDuelCursor.currentY == 0 && gDuelCursor.state == 0 && gDuelType == DUEL_TYPE_INGAME) {
    gDuelCursor.currentY = OPPONENT_HAND_ROW;
#if MOD_EXPANDED_CARD_HAND
    ExpandedHand_ClampCursorX();
#endif
    return;
  }
#endif
  if (gDuelCursor.currentY == 0)
    gDuelCursor.currentY++;
  gDuelCursor.currentY--;
#if MOD_EXPANDED_CARD_HAND
  ExpandedHand_ClampCursorX();
#endif
}

void MoveCursorDown (void) {
  PlayMusic(SFX_MOVE_CURSOR);
#if MOD_OPPONENT_HAND_SCROLL
  if (gDuelCursor.currentY == OPPONENT_HAND_ROW) {
    gDuelCursor.currentY = 0;
#if MOD_EXPANDED_CARD_HAND
    ExpandedHand_ClampCursorX();
#endif
    return;
  }
#endif
  if (++gDuelCursor.currentY > 4)
    gDuelCursor.currentY--;
#if MOD_EXPANDED_CARD_HAND
  ExpandedHand_ClampCursorX();
#endif
}

void MoveCursorRight (void) {
  PlayMusic(SFX_MOVE_CURSOR);
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND)) {
    if (++gDuelCursor.currentX > ExpandedHand_CursorMaxX(gDuelCursor.currentY))
      gDuelCursor.currentX = 0;
    return;
  }
#endif
  if (++gDuelCursor.currentX == 5)
    gDuelCursor.currentX = 0;
}

void MoveCursorLeft (void) {
  PlayMusic(SFX_MOVE_CURSOR);
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND)) {
    if (gDuelCursor.currentX == 0)
      gDuelCursor.currentX = ExpandedHand_CursorMaxX(gDuelCursor.currentY) + 1;
    gDuelCursor.currentX--;
    return;
  }
#endif
  if (gDuelCursor.currentX == 0)
    gDuelCursor.currentX = 5;
  gDuelCursor.currentX--;
}

unsigned short GetBoardCursorCornerXCoord (enum CursorCorner corner) {
  return GetFieldCardXCoord(gDuelCursor.currentX, gDuelCursor.currentY) + gCardXTable[corner];
}
unsigned char GetBoardCursorCornerYCoord (enum CursorCorner corner) {
  return GetFieldCardScrolledYCoord(gDuelCursor.currentX, gDuelCursor.currentY) + gCardScrollYTable[corner];
}

// TODO/UB?: doesn't return a value; only way to match? (might be UB only if return value is used?)
int InitDuelCursor (void) {
  gDuelCursor.state = 0;
  gDuelCursor.currentX = 0;
  gDuelCursor.currentY = 4;
  gDuelCursor.destX = 0;
  gDuelCursor.destY = 4;
}

u32 CanPlayerSeeCard (unsigned char y, unsigned char x) {
  switch (y) {
#if MOD_OPPONENT_HAND_SCROLL
    case OPPONENT_HAND_ROW:
#if MOD_EXPANDED_CARD_HAND
      if (MOD_ON(EXPANDED_CARD_HAND)) {
        struct DuelCard *card = OpponentHandCard(x);
        return card != NULL && card->id != CARD_NONE && card->isFaceUp;
      }
#endif
      return OpponentHandCard(x)->id != CARD_NONE && OpponentHandCard(x)->isFaceUp;
#endif
    case 0:
    case 1:
      return !!gFixedZones[y][x]->isFaceUp;
    case 2:
    case 3:
    case 4:
      return 1;
  }
}

u32 CanOpponentSeeCard (unsigned char y, unsigned char x) {
#if MOD_OPPONENT_HAND_SCROLL
  if (y == OPPONENT_HAND_ROW)
    return 1;
#endif
  if (gFixedZones[y][x]->id == CARD_NONE)
    return 1;
  switch (y) {
    case 0:
    case 1:
    case 4:
      return 1;
    case 2:
    case 3:
      return !!gFixedZones[y][x]->isFaceUp;
  }
}

void ResetCursorDestToCurrentPos (void) {
  gDuelCursor.destX = gDuelCursor.currentX;
  gDuelCursor.destY = gDuelCursor.currentY;
}

void SetCursorToCardDest (void) {
  gDuelCursor.currentX = gDuelCursor.destX;
  gDuelCursor.currentY = gDuelCursor.destY;
}

void ResetCursorPhaseToZero (void) {
  gDuelCursor.phase = 0;
}

void MapCursorPhaseThroughTable (void) {
  gDuelCursor.phase = gDuelCursorPhaseNext[gDuelCursor.phase];
}

void SetCursorToDestForBattleResultCodes (unsigned char arg0) {
  switch (arg0) {
    case 0:
      break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 16:
    case 17:
      gDuelCursor.currentY = gDuelCursor.destY;
      gDuelCursor.currentX = gDuelCursor.destX;
      break;
  }
}

void MonsterActionMenu (void);
void HandlePlayerBackrowAction (void);
void DisplayNumRequiredTributesTextbox (unsigned char);
void SelectHandCardForPlacement (void);
void SelectZone (struct DuelCard *zone);
void CopySelectedCardToZone (struct DuelCard *zone);
void DisplayCardInfoBar (void);
void AdjustBackgroundForCursorRowChange (unsigned char, unsigned char);
void CheckWinConditionExodia (void);
u32 HandlePlayerMonsterAction (void);
void InitiateMonsterAttack (void);
void UpdateDuelGfxExceptField (void);
void RunMonsterAttackScreenWithLinkText (void);
void UpdateAllDuelGfx (void);
void ActivateTrapEffect ();
s8 GetLastNonEmptyMonZoneId (struct DuelCard** zonePtr);
s8 GetFirstNonEmptyMonZoneId (struct DuelCard** zonePtr);
void PlaceSelectedCardAtCursor (void);
u16 PollOpponentHandExitButtons(void);
void BMenuMain (void);
void InitOpponentHandScreen (void);

extern u16 gNewButtons;

void HandleAButtonDefaultAction (void) {
  switch (gDuelCursor.currentY) {
    case 2:
      if (gFixedZones[2][gDuelCursor.currentX]->id != CARD_NONE && !gFixedZones[2][gDuelCursor.currentX]->isLocked) {
        PlayMusic(SFX_SELECT);
        MonsterActionMenu();
      }
      else {
        PlayMusic(SFX_FORBIDDEN);
        WaitForVBlank();
      }
      break;
    case 3:
      if (gFixedZones[3][gDuelCursor.currentX]->id == CARD_NONE) {
        PlayMusic(SFX_FORBIDDEN);
        WaitForVBlank();
      }
      else {
        unsigned char numTributes = GetRitualNumRequiredTributes(gFixedZones[3][gDuelCursor.currentX]->id);
        if (!numTributes)
          HandlePlayerBackrowAction();
        else {
          PlayMusic(SFX_FORBIDDEN);
          DisplayNumRequiredTributesTextbox(numTributes);
        }
      }
      break;
    case 4:
#if MOD_EXPANDED_CARD_HAND
      if (MOD_ON(EXPANDED_CARD_HAND)) {
        struct DuelCard *handCard = ExpandedHand_GetPlayerHandZone(gDuelCursor.currentX);

        if (handCard == NULL || handCard->id == CARD_NONE || handCard->isLocked) {
          PlayMusic(SFX_FORBIDDEN);
          WaitForVBlank();
        }
        else {
          unsigned char numTributes = GetMonsterNumRequiredTributes(handCard->id);
          if (numTributes) {
            PlayMusic(SFX_FORBIDDEN);
            DisplayNumRequiredTributesTextbox(numTributes);
          }
          else {
            PlayMusic(SFX_SELECT);
            SelectHandCardForPlacement();
          }
        }
        break;
      }
#endif
      if (gFixedZones[4][gDuelCursor.currentX]->id == CARD_NONE || gFixedZones[4][gDuelCursor.currentX]->isLocked) {
        PlayMusic(SFX_FORBIDDEN);
        WaitForVBlank();
      }
      else {
        unsigned char numTributes = GetMonsterNumRequiredTributes(gFixedZones[4][gDuelCursor.currentX]->id);
        if (numTributes) {
          PlayMusic(SFX_FORBIDDEN);
          DisplayNumRequiredTributesTextbox(numTributes);
        }
        else {
          PlayMusic(SFX_SELECT);
          SelectHandCardForPlacement();
        }
      }
      break;
    default:
      PlayMusic(SFX_FORBIDDEN);
      WaitForVBlank();
  }
}

void SelectHandCardForPlacement (void) {
#if MOD_EXPANDED_CARD_HAND
  struct DuelCard *selectedZone = MOD_ON(EXPANDED_CARD_HAND)
      && gDuelCursor.currentY == PLAYER_HAND
      ? ExpandedHand_GetPlayerHandZone(gDuelCursor.currentX)
      : gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX];
  u16 id = selectedZone->id;
  SelectZone(selectedZone);
#else
  u16 id = gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->id;
  SelectZone(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);
#endif
  gDuelCursor.state = 1;
  ResetCursorDestToCurrentPos();
  switch (GetTypeGroup(id)) {
    case TYPE_GROUP_MONSTER:
      gDuelCursor.currentX = FirstEmptyZoneInRow(gFixedZones[2]);
      gDuelCursor.currentY = 2;
      break;
    case TYPE_GROUP_SPELL:
    case TYPE_GROUP_TRAP:
    case TYPE_GROUP_RITUAL:
      gDuelCursor.currentX = FirstEmptyZoneInRow(gFixedZones[3]);
      gDuelCursor.currentY = 3;
      break;
    default:
      break;
  }
  DisplayCardInfoBar();
  AdjustBackgroundForCursorRowChange(gDuelCursor.destY, gDuelCursor.currentY);
}

void MonsterActionMenu (void) {
  switch (HandlePlayerMonsterAction()) {
    case 1:
      InitiateMonsterAttack();
      break;
    case 2:
      if (!gTurnDuelistBattleState[ACTIVE_DUELIST]->defenseBlocked) {
        PlayMusic(SFX_SELECT);
        gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending = 1;
        gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isLocked = 1;
      }
      else {
        PlayMusic(SFX_FORBIDDEN);
        gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending = 0;
      }
      UpdateDuelGfxExceptField();
      TryActivatingPermanentEffects();
      break;
    case 3:
      PlayMusic(SFX_TRIBUTE);
      IncrementNumTributes();
      ClearZoneAndSendMonToGraveyard2(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX], 0);
      UpdateDuelGfxExceptField();
      TryActivatingPermanentEffects();
      break;
    case 4:
      if (gTurnDuelistBattleState[ACTIVE_DUELIST]->defenseBlocked)
        gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending = 0;
      if (!gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isFaceUp) {
        SetCardInfo(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->id);
        if (gCardInfo.monsterEffect == /*MONSTER_EFFECT_NONE*/ 0) {
          FAILED:
          PlayMusic(SFX_FORBIDDEN);
          UpdateDuelGfxExceptField();
        }
        else {
          gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending = 0;
          gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isFaceUp = 1;
          gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isLocked = 1;
          gMonEffect.id = gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->id;
          gMonEffect.row = gDuelCursor.currentY;
          gMonEffect.zone = gDuelCursor.currentX;
          ActivateMonsterEffect();
          if (gTurnDuelistBattleState[ACTIVE_DUELIST]->summoningBlocked)
            LockMonsterCardsInRow(4);
          UpdateDuelGfxExceptField();
          CheckWinConditionExodia();
          if (IsDuelOver() != 1)
            TryActivatingPermanentEffects();
        }
      }
      else
        goto FAILED;
      break;
    case 5:
      if (gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending)
        if (gTurnDuelistBattleState[ACTIVE_DUELIST]->defenseBlocked)
          gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending = 0;
      UpdateDuelGfxExceptField();
      break;
  }
}


void InitiateMonsterAttack (void) {
  unsigned char turn = WhoseTurn();
#if MOD_DEBUG_MENU
  if (!RulesetAllowsAttack()
      || (!RulesetAllowsDirectAttack() && NumEmptyZonesInRow(gTurnZones[1]) == MAX_ZONES_IN_ROW)) {
    PlayMusic(SFX_FORBIDDEN);
    gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isLocked = 1;
    UpdateDuelGfxExceptField();
    return;
  }
#endif
  if (GetDuelistStatus(turn) == DUELIST_STATUS_CANNOT_ATTACK || gTurnDuelistBattleState[ACTIVE_DUELIST]->sorlTurns) { // attacking forbidden
    PlayMusic(SFX_FORBIDDEN);
    gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isLocked = 1;
    UpdateDuelGfxExceptField();
  }
  else if (NumEmptyZonesInRow(gTurnZones[1]) == MAX_ZONES_IN_ROW) { // Direct Attack
    gTrapEffectData.originRow = gDuelCursor.currentY;
    gTrapEffectData.originCol = gDuelCursor.currentX;
    gTrapEffectData.originCardId = gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->id;
    if (IsTrapTriggered() != 1) {
      PlayMusic(SFX_SELECT);
      gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending = 0;
      gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isFaceUp = 1;
      gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isLocked = 1;
      SetAttackActionDirectAttack(gDuelCursor.currentX);
      HandleAtkAndLifePointsAction();
      CheckGraveyardAndLoserFlags();
      gDuelCursor.state = 0;
      RunMonsterAttackScreenWithLinkText();
      UpdateAllDuelGfx();
      WaitForLinkSync();
    }
    else {
      PlayMusic(SFX_ATTACK_REBUFFED);
      ActivateTrapEffect();
      gDuelCursor.state = 0;
    }
    TryActivatingPermanentEffects();
  }
  else {
    PlayMusic(SFX_SELECT);
    SelectZone(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);
    gDuelCursor.state = 4;
    ResetCursorDestToCurrentPos();
    gDuelCursor.currentX = GetLastNonEmptyMonZoneId(&gFixedZones[1][4]);
    gDuelCursor.currentY = 1;
    DisplayCardInfoBar();
    AdjustBackgroundForCursorRowChange(gDuelCursor.destY, gDuelCursor.currentY);
    UpdateDuelGfxExceptField();
  }
}

void HandlePlayerBackrowAction (void) {
  u16 id = gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->id;
  SelectZone(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);
  ResetCursorDestToCurrentPos();
  switch (GetSpellType(id)) {
    case SPELL_TYPE_NORMAL: // immediate effect
      gDuelCursor.state = 0;
      gSpellEffectData.id = id;
      gSpellEffectData.row1 = gDuelCursor.currentY;
      gSpellEffectData.col1 = gDuelCursor.currentX;
      ActivateSpellEffect();
      if (gTurnDuelistBattleState[ACTIVE_DUELIST]->summoningBlocked)
        LockMonsterCardsInRow(4);
      UpdateDuelGfxExceptField();
      CheckWinConditionExodia();
      if (IsDuelOver() != TRUE)
        TryActivatingPermanentEffects();
      break;
    case SPELL_TYPE_EQUIP: // need to select a valid monster target after "activating"
      PlayMusic(SFX_SELECT);
      gDuelCursor.state = 2;
      gDuelCursor.currentX = GetFirstNonEmptyMonZoneId(gFixedZones[2]);
      gDuelCursor.currentY = 2;
      break;
    case SPELL_TYPE_INVALID: // any backrow that can't be activated manually
      PlayMusic(SFX_FORBIDDEN);
      gDuelCursor.state = 0;
      break;
  }
  DisplayCardInfoBar();
  AdjustBackgroundForCursorRowChange(gDuelCursor.destY, gDuelCursor.currentY);
}

// equip spells (and Elegant Egotist, Metalmorph, etc.) must target a monster to activate
void TrySelectSpellTarget (void) {
  if (gDuelCursor.currentY != 2) {
    PlayMusic(SFX_FORBIDDEN);
    WaitForVBlank();
  }
  else if (gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->id == CARD_NONE) {
    PlayMusic(SFX_FORBIDDEN);
    WaitForVBlank();
  }
  else if (gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isLocked) {
    PlayMusic(SFX_FORBIDDEN);
    WaitForVBlank();
  }
  else {
    SetCardInfo(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->id);
    if (GetTypeGroup(gCardInfo.id) == TYPE_GROUP_MONSTER) {
      gSpellEffectData.id = gFixedZones[gDuelCursor.destY][gDuelCursor.destX]->id;
      gSpellEffectData.row2 = gDuelCursor.destY;
      gSpellEffectData.col2 = gDuelCursor.destX;
      gSpellEffectData.row1 = gDuelCursor.currentY;
      gSpellEffectData.col1 = gDuelCursor.currentX;
      ActivateSpellEffect();
    }
    gDuelCursor.state = 0;
    ResetCursorDestToCurrentPos();
    UpdateDuelGfxExceptField();
    TryActivatingPermanentEffects();
  }
}

void TryAttackWithMonster (void) {
  if (gDuelCursor.currentY != 1) {
    PlayMusic(SFX_FORBIDDEN);
    WaitForVBlank();
  }
  else if (gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->id == CARD_NONE) {
    PlayMusic(SFX_FORBIDDEN);
    WaitForVBlank();
  }
  else {
    gTrapEffectData.originRow = gDuelCursor.destY;
    gTrapEffectData.originCol = gDuelCursor.destX;
    gTrapEffectData.originCardId = gFixedZones[gDuelCursor.destY][gDuelCursor.destX]->id;
    if (IsTrapTriggered() != 1) {
      PlayMusic(SFX_SELECT);
      gFixedZones[gDuelCursor.destY][gDuelCursor.destX]->isDefending = 0;
      gFixedZones[gDuelCursor.destY][gDuelCursor.destX]->isFaceUp = 1;
      gFixedZones[gDuelCursor.destY][gDuelCursor.destX]->isLocked = 1;
      gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->isFaceUp = 1;
      SetAttackAction(gDuelCursor.destX, gDuelCursor.currentX);
#if MOD_DEBUG_MENU
      RulesetAttackMade();
#endif
      HandleAtkAndLifePointsAction();
      CheckGraveyardAndLoserFlags();
      gDuelCursor.state = 0;
      SetCursorToCardDest();
      RunMonsterAttackScreenWithLinkText();
      UpdateAllDuelGfx();
      WaitForLinkSync();
    }
    else {
      ActivateTrapEffect();
      gDuelCursor.state = 0;
      SetCursorToCardDest();
      UpdateDuelGfxExceptField();
    }
    TryActivatingPermanentEffects();
  }
}

static void TryPlaceSelectedCardOnField (void) {
  SetCardInfo(gFixedZones[gDuelCursor.destY][gDuelCursor.destX]->id);
  switch (GetTypeGroup(gCardInfo.id)) {
    case TYPE_GROUP_SPELL:
    case TYPE_GROUP_TRAP:
    case TYPE_GROUP_RITUAL:
      if (gDuelCursor.currentY == 3) {
        PlayMusic(SFX_PLACE_CARD);
        PlaceSelectedCardAtCursor();
        CheckWinConditionFINAL();
        TryActivatingPermanentEffects();
      }
      else {
        PlayMusic(SFX_FORBIDDEN);
        WaitForVBlank();
      }
      break;
    default: // monster card
      if (gDuelCursor.currentY != 2) {
        PlayMusic(SFX_FORBIDDEN);
        WaitForVBlank();
      }
      else {
        PlayMusic(SFX_PLACE_CARD);
        BlockTurnSummoning(ACTIVE_DUELIST);
        LockMonsterCardsInRow(4);
        ResetNumTributes();
        PlaceSelectedCardAtCursor();
        TryActivatingPermanentEffects();
      }
  }
}

void PlaceSelectedCardAtCursor (void) {
#if MOD_SUMMON_ANIMATIONS
  u16 summoned = CARD_NONE;

  if (gDuelCursor.destY == PLAYER_HAND && gDuelType != DUEL_TYPE_LINK)
#if MOD_EXPANDED_CARD_HAND
    summoned = MOD_ON(EXPANDED_CARD_HAND)
        ? ExpandedHand_GetPlayerHandZone(gDuelCursor.destX)->id
        : gFixedZones[gDuelCursor.destY][gDuelCursor.destX]->id;
#else
    summoned = gFixedZones[gDuelCursor.destY][gDuelCursor.destX]->id;
#endif
#endif
  ClearZone(gFixedZones[gDuelCursor.destY][gDuelCursor.destX]);
  CopySelectedCardToZone(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]);
  gDuelCursor.state = 0;
  ResetCursorDestToCurrentPos();
  UpdateDuelGfxExceptField();
#if MOD_SUMMON_ANIMATIONS
  if (MOD_ON(SUMMON_ANIMATIONS))
    PlaySummonAnimation(summoned);
#if MOD_DEBUG_MENU
  PuzzleSummoned(summoned);
#endif
#endif
}

void OpenBMenu (void) {
  PlayMusic(SFX_SELECT);
  BMenuMain();
}

void CancelHandCardSelection (void) {
  unsigned char currY;
  PlayMusic(SFX_CANCEL);
  currY = gDuelCursor.currentY;
  gDuelCursor.state = 0;
  SetCursorToCardDest();
  DisplayCardInfoBar();
  AdjustBackgroundForCursorRowChange(currY, gDuelCursor.currentY);
}

void CancelEquipSpellSelection (void) {
  unsigned char currY;
  PlayMusic(SFX_CANCEL);
  currY = gDuelCursor.currentY;
  gDuelCursor.state = 0;
  SetCursorToCardDest();
  DisplayCardInfoBar();
  AdjustBackgroundForCursorRowChange(currY, gDuelCursor.currentY);
}

void CancelAttackTargetSelection (void) {
  unsigned char currY;
  PlayMusic(SFX_CANCEL);
  currY = gDuelCursor.currentY;
  gDuelCursor.state = 0;
  SetCursorToCardDest();
  DisplayCardInfoBar();
  AdjustBackgroundForCursorRowChange(currY, gDuelCursor.currentY);
}

void HandleAButtonAction (void) {
  switch (gDuelCursor.state) {
    case 0:
      HandleAButtonDefaultAction();
      break;
    case 1: //HAND_CARD_SELECTED
      TryPlaceSelectedCardOnField();
      break;
    case 2: //EQUIP_SPELL_SELECTED
      TrySelectSpellTarget();
      break;
    case 4:
      TryAttackWithMonster();
      break;
  }
}

void HandleBButtonAction (void) {
  switch (gDuelCursor.state) {
    case 0:
      OpenBMenu();
      break;
    case 1:
      CancelHandCardSelection();
      break;
    case 2:
      CancelEquipSpellSelection();
      break;
    case 4:
      CancelAttackTargetSelection();
      break;
  }
}

void ShowOpponentHandScreen (void) {
  unsigned char r4;
  PlayMusic(SFX_SELECT);
  InitOpponentHandScreen();
  r4 = 1;
  while (r4) {
    switch (PollOpponentHandExitButtons()) {
      case 2:
        r4 = 0;
        break;
      case 0:
      case 1:
        break;
      case 0x100:
        r4 = 0;
        break;
    }
    WaitForVBlank();
  }
  PlayMusic(SFX_CANCEL);
}

u16 PollOpponentHandExitButtons (void) {
  if (gNewButtons & R_BUTTON)
    return 0x100;
  if (gNewButtons & B_BUTTON)
    return 2;
  return 0;
}

extern u16 gOamBuffer[];

void RenderOpponentHandCardsToVram (void) {
  const unsigned char arr[] = {0x10, 0x3C, 0x68, 0x94, 0xC0};
  unsigned char i;
  unsigned char *ptr;
  u16 cardId;
  struct OamData *oam;
  for (i = 0; i < 5; i++) {
    cardId = gTurnHands[INACTIVE_DUELIST][4 - i]->id;
    if (cardId == CARD_NONE)
      continue;
    ptr = &gBgVram.cbb0[(i % 4 * 256) | ((i / 4 << 12) + (0x10 << 12))];
    if (gTurnHands[INACTIVE_DUELIST][4 - i]->isFaceUp) {
      CopyMiniCardTiles(ptr, cardId);
      CopyFieldMiniCardAttributeIconTile(ptr, cardId);
      CopyFieldMiniCardNumTributesTile(ptr, cardId);
      CopyMiniCardAtkOverlayTiles(ptr, gTurnHands[INACTIVE_DUELIST][4 - i]);
      CopyMiniCardDefOverlayTiles(ptr, gTurnHands[INACTIVE_DUELIST][4 - i]);
    }
    else {
      CopyFaceDownCardTiles(ptr);
    }
  }
  CopyMiniCardPalette(gPaletteBuffer + 256);
  for (i = 0; i < 128; i++) {
    gOamBuffer[i * 4] = 0xA0;
    gOamBuffer[i * 4 + 1] = 0xF0;
    gOamBuffer[i * 4 + 2] = 0xC00;
    gOamBuffer[i * 4 + 3] = 0;
  }
  for (i = 0; i < 5; i++) {
    ((struct OamData *)gOamBuffer)[i].y = 0x18;
    ((struct OamData *)gOamBuffer)[i].affineMode = 1;
    ((struct OamData *)gOamBuffer)[i].bpp = 1;
    ((struct OamData *)gOamBuffer)[i].x = arr[i];
    ((struct OamData *)gOamBuffer)[i].size = 2;
    ((struct OamData *)gOamBuffer)[i].tileNum = i % 4 * 8 + i / 4 * 128;
    ((struct OamData *)gOamBuffer)[i].affineParam = 0;
  }
  // Materializing the pointer here (rather than above) matches retail's
  // addressing for these four stores (immediate offsets from the base).
  oam = (struct OamData *)gOamBuffer;
  oam[0].affineParam = 0xFF00;
  oam[1].affineParam = 0;
  oam[2].affineParam = 0;
  oam[3].affineParam = -257;
}

void InitOpponentHandScreen (void) {
  ClearCbb4AndCbb5Buffers();
  LoadOpponentHandFieldGfx();
  RenderOpponentHandCardsToVram();
  SetVBlankCallback(DisableDisplay);
  WaitForVBlank();
  LoadOpponentHandCharblocksAndPalettes();
  SetVBlankCallback(RunOpponentHandVBlankCallback);
  WaitForVBlank();
}

void LoadOpponentHandFieldGfx (void) {
  unsigned char i;
  HuffUnComp(gFieldTilesets[gDuel.field], gBgVram.cbb0);
  for (i = 0; i < 20; i++)
    CpuCopy16(gFieldTilemaps[gDuel.field][i], gBgVram.cbb0 + 0xF800 + i * 64, 62);
  CpuCopy16(gFieldPalettes[gDuel.field], gPaletteBuffer, 96);
}

void LoadOpponentHandCharblocksAndPalettes (void) {
  LoadCharblock0();
  LoadCharblock3();
  LoadCharblock4();
  LoadCharblock5();
  LoadPalettes();
}

void RunOpponentHandVBlankCallback (void) {
  LoadOam();
  gBG0HOFS = 0;
  gBG0VOFS = 0;
  gBG1HOFS = 0;
  gBG1VOFS = 0;
  gBG2HOFS = 0;
  gBG2VOFS = 0;
  gBG3HOFS = 4;
  gBG3VOFS = 0;
  gBLDCNT = 0;
  gBLDALPHA = 0;
  gBLDY = 0;
  LoadBgOffsets();
  LoadBlendingRegs();
  REG_BG3CNT = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(31);
  REG_DISPCNT = DISPCNT_BG3_ON | DISPCNT_OBJ_ON;
}
