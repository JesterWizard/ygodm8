#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "card_anim.h"

#define SHOW_SCANNER (!gHideEffectText && !MOD_ON(NO_VISUAL_SCANNER))

void CopySweepingCursorTilesAndPalette (void);
void HideSweepingCursorSprites (void* arg);
void ResetTempStagesForAllCards (void);
void HideBoardCursorOam (void);
void UpdateBoardCursorOam (void);



extern void (*gPermanentEffectHandlers[]) (void);
extern unsigned char (*gPermanentEffectRetHandlers[]) (void);

extern unsigned char* gCardAttributeStrings[];
extern u32* gCardGfxLookup[];
extern unsigned char gSweepingCursorTiles[];/*sweeping cursor tiles*/
extern struct OamData gOamBuffer[];

void CopyTilesToVram2D (unsigned char* dest, unsigned char* src);
void CopySweepingCursorPalette (void);

__attribute__((section(".text3_802ADF4")))
void HideSweepingCursorSpritesAndLoadOam (void) {
  u16* oam = (u16*)(gOamBuffer + 98);
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

__attribute__((section(".text3_802AE44")))
void HideSweepingCursorAndRestoreBoardCursor (void) {
  u16* oam = (u16*)(gOamBuffer + 98);
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  UpdateBoardCursorOam();
  SetVBlankCallback(LoadOam);
  WaitForVBlank();
}

void CopySweepingCursorTilesAndPalette (void) {
  CopyTilesToVram2D(gBgVram.cbb4 + 0x3080, gSweepingCursorTiles);
  CopySweepingCursorPalette(); //copy palette
}

__attribute__((section(".text3_802ADA4")))
void InitializeSweepingCursorGfx (void) {
  struct Cursor { u8 x; u8 y; u8 filler2; u8 filler3; } cursor;
  cursor.x = 0;
  cursor.y = 0;
  CopySweepingCursorTilesAndPalette();
  HideSweepingCursorSprites(&cursor);
}

void HideSweepingCursorSprites (void* arg) {
  u16* oam = (u16*)(gOamBuffer + 98);
  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
  oam++;

  *oam++ = 0x200;
  *oam++ = 0;
  *oam++ = 0;
}

static void TryActivatingTurnEffect (void);
static unsigned CheckTurnEffectCondition (void);

static void CheckBoardForTurnEffects (void) {
  unsigned char i;
  gActiveEffect.turnRow = 4;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnHands[ACTIVE_DUELIST][gActiveEffect.col]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckTurnEffectCondition() == 1) {
      StopSongByNumber(375);
      TryActivatingTurnEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(375);
      return;
    }
  }
  gActiveEffect.turnRow = 5;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnHands[INACTIVE_DUELIST][gActiveEffect.col]->id;
    if (SHOW_SCANNER)
      HideSweepingCursorSpritesAndLoadOam();
    if (CheckTurnEffectCondition() == 1) {
      StopSongByNumber(375);
      TryActivatingTurnEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(375);
      return;
    }
  }
  if (SHOW_SCANNER)
    PlayMusic(MUSIC_375);
  gActiveEffect.turnRow = 6;
  gActiveEffect.col = 0;
  gActiveEffect.cardId = gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard;
  if (SHOW_SCANNER)
    HideSweepingCursorSpritesAndLoadOam();
  if (CheckTurnEffectCondition() == 1) {
    StopSongByNumber(375);
    TryActivatingTurnEffect();
    if (SHOW_SCANNER)
      PlayMusic(MUSIC_375);
  }
  if (IsDuelOver() == 1) {
    StopSongByNumber(375);
    return;
  }
  gActiveEffect.turnRow = 7;
  gActiveEffect.col = 0;
  gActiveEffect.cardId = gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard;
  if (SHOW_SCANNER)
    HideSweepingCursorSpritesAndLoadOam();
  if (CheckTurnEffectCondition() == 1) {
    StopSongByNumber(375);
    TryActivatingTurnEffect();
    if (SHOW_SCANNER)
      PlayMusic(MUSIC_375);
  }
  if (IsDuelOver() == 1) {
    StopSongByNumber(375);
    return;
  }

  gActiveEffect.turnRow = 2;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckTurnEffectCondition() == 1) {
      StopSongByNumber(375);
      TryActivatingTurnEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(375);
      return;
    }
  }

  gActiveEffect.turnRow = 1;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckTurnEffectCondition() == 1) {
      StopSongByNumber(375);
      TryActivatingTurnEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(375);
      return;
    }
  }

  gActiveEffect.turnRow = 3;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckTurnEffectCondition() == 1) {
      StopSongByNumber(375);
      TryActivatingTurnEffect();
      CheckWinConditionFINAL();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(375);
      return;
    }
  }

  gActiveEffect.turnRow = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckTurnEffectCondition() == 1) {
      StopSongByNumber(375);
      TryActivatingTurnEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(375);
      return;
    }
  }
  StopSongByNumber(375);
}

#if MOD_CARD_ANIMATIONS
/* As the jar in permanent_effect.c: animated as the castle turns face up, and
   silent after that. */
/* The castle's effect without the new field graphics, which would show before
   the animation has begun. */
static void ApplyCastle (void) {
  struct DuelCard **row = gTurnZones[gActiveEffect.turnRow];
  unsigned char i;

  gDuel.field = FIELD_YAMI;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (row[i]->id != CARD_NONE)
      FlipCardFaceDown(row[i]);
  FlipCardFaceUp(row[gActiveEffect.col]);
}

static u8 AnimateCastle (void) {
  struct DuelCard *targets[MAX_ZONES_IN_ROW];
  struct DuelCard *castle = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col];
  unsigned char i;
  u8 count = 0;

  if (!CardAnim_Has(CASTLE_OF_DARK_ILLUSIONS))
    return FALSE;
  SetCardEffectTextType(0);
  if (IsCardFaceUp(castle))
    return FALSE;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[gActiveEffect.turnRow][i] != castle)
      targets[count++] = gTurnZones[gActiveEffect.turnRow][i];
  FlipCardFaceUp(castle);
  PlayCardAnimation(CASTLE_OF_DARK_ILLUSIONS, castle, targets, count,
                    ApplyCastle);
  SetDuelFieldGfx(gDuel.field);
  return TRUE;
}

#endif
void EffectCastleOfDarkIllusions (void) {
  unsigned char i;
#if MOD_CARD_ANIMATIONS
  if ((gActiveEffect.turnRow == 1 || gActiveEffect.turnRow == 2) && AnimateCastle())
    return;
#endif

  gDuel.field = FIELD_YAMI;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      if (gTurnZones[1][i]->id != CARD_NONE)
        FlipCardFaceDown(gTurnZones[1][i]);

    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    if (!gHideEffectText) {
      SetDuelFieldGfx(gDuel.field);
      gCardEffectTextData.cardId = CASTLE_OF_DARK_ILLUSIONS;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++)
      if (gTurnZones[2][i]->id != CARD_NONE)
        FlipCardFaceDown(gTurnZones[2][i]);

    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    if (!gHideEffectText) {
      SetDuelFieldGfx(gDuel.field);
      gCardEffectTextData.cardId = CASTLE_OF_DARK_ILLUSIONS;
      ActivateCardEffectText();
    }
  }
}

void EffectDestinyBoard_turn_effect (void) {
  unsigned char zone;
  unsigned short flags;

  if (gActiveEffect.turnRow != 3 || NumEmptyZonesInRow(gTurnZones[3]) >= 5)
    return;
  zone = FirstEmptyZoneInRow(gTurnZones[3]);
  flags = GetFINAL_Flags();
  if (!(flags & FLAG_F))
    return;

  if (!(flags & FLAG_I))
    gTurnZones[3][zone]->id = SPIRIT_MESSAGE_I;
  else if (!(flags & FLAG_N))
    gTurnZones[3][zone]->id = SPIRIT_MESSAGE_N;
  else if (!(flags & FLAG_A))
    gTurnZones[3][zone]->id = SPIRIT_MESSAGE_A;
  else if (!(flags & FLAG_L))
    gTurnZones[3][zone]->id = SPIRIT_MESSAGE_L;
  else
    return;

  for (zone = 0; zone < 5; zone++) {
    struct DuelCard* ptr = gTurnZones[3][zone];
    if (GetFINAL_Flag(ptr->id))
      FlipCardFaceUp(ptr);
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void EffectJamBreedingMachine (void) {
  if (gActiveEffect.turnRow != 3)
    return;
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  if (NumEmptyZonesInRow(gTurnZones[2]) > 0) {
    unsigned char zone = FirstEmptyZoneInRow(gTurnZones[2]);
    gTurnZones[2][zone]->id = CHANGE_SLIME;
    gTurnZones[2][zone]->isDefending = FALSE;
    FlipCardFaceUp(gTurnZones[2][zone]);
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
    ActivateCardEffectText();
  }
}

void EffectMirageKnight (void) {
  struct DuelCard* ptr;

  if (gActiveEffect.turnRow != 1)
    return;

  ptr = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col];
  ptr->id = DARK_MAGICIAN;
  ResetPermStage(ptr);
  ResetTempStage(ptr);
  ptr->specialSummon = 0;
  UnlockCard(ptr);
  ptr->isDefending = FALSE;
  ptr->reservedFlag2 = 0;
  ptr->reservedFlag3 = 0;
  FlipCardFaceUp(ptr);
  ptr->willChangeSides = 0;

  if (NumEmptyZonesInRow(gTurnZones[1]) > 0) {
    ptr = gTurnZones[1][(unsigned char)FirstEmptyZoneInRow(gTurnZones[1])];
    ptr->id = FLAME_SWORDSMAN;
    ResetPermStage(ptr);
    ResetTempStage(ptr);
    ptr->specialSummon = 0;
    UnlockCard(ptr);
    ptr->isDefending = FALSE;
    ptr->reservedFlag2 = 0;
    ptr->reservedFlag3 = 0;
    FlipCardFaceUp(ptr);
    ptr->willChangeSides = 0;
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = MIRAGE_KNIGHT;
    ActivateCardEffectText();
  }
}

void EffectVampireLord (void) {
  u16 temp;
  struct DuelCard* ptr;

  if (gActiveEffect.turnRow != 6 || gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard != gActiveEffect.cardId)
    return;
  if (!NumEmptyZonesInRow(gTurnZones[2]))
    return;
  temp = GetGraveCardAndClearGrave(ACTIVE_DUELIST);
  ptr = gTurnZones[2][(unsigned char)FirstEmptyZoneInRow(gTurnZones[2])];
  ptr->id = temp;
  ResetPermStage(ptr);
  ResetTempStage(ptr);
  ptr->specialSummon = 0;
  UnlockCard(ptr);
  ptr->isDefending = FALSE;
  ptr->reservedFlag2 = 0;
  ptr->reservedFlag3 = 0;
  FlipCardFaceUp(ptr);
  ptr->willChangeSides = 0;
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void EffectDifferentDimensionDragon (void) {
  u16 temp;
  struct DuelCard* ptr;

  if (gActiveEffect.turnRow != 6 || gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard != gActiveEffect.cardId)
    return;
  if (!NumEmptyZonesInRow(gTurnZones[2]))
    return;
  temp = GetGraveCardAndClearGrave(ACTIVE_DUELIST);
  ptr = gTurnZones[2][(unsigned char)FirstEmptyZoneInRow(gTurnZones[2])];
  ptr->id = temp;
  ResetPermStage(ptr);
  ResetTempStage(ptr);
  ptr->specialSummon = 0;
  UnlockCard(ptr);
  ptr->isDefending = FALSE;
  ptr->reservedFlag2 = 0;
  ptr->reservedFlag3 = 0;
  FlipCardFaceUp(ptr);
  ptr->willChangeSides = 0;
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void TryActivatingTurnEffects (void) {
  gActiveEffect.turn = WhoseTurn();
  if (SHOW_SCANNER) {
    HideBoardCursorOam(); //clear oam stuff?
    InitializeSweepingCursorGfx(); //Init sweeping cursor gfx
  }
  ResetTempStagesForAllCards();
  CheckBoardForTurnEffects();
}

static void TryActivatingTurnEffect (void) {
  ResetCardEffectTextData();
  SetCardEffectTextType(9);
  SetCardInfo(gActiveEffect.cardId);
  gPermanentEffectHandlers[gCardInfo.permanentEffectId]();
}

void EffectNone (void) {
}

void EffectJinzo (void) {
}

void EffectSliferTheSkyDragon (void) {
}

void EffectDragonCaptureJar_turn_effect (void) {
}

void EffectPumpkingTheKingOfGhosts (void) {
}

void Effect_HARPIE_LADY (void) {
}

void EffectHARPIE_LADY_SISTERS (void) {
}

void EffectCYBER_HARPIE (void) {
}

void EffectMYSTICAL_ELF (void) {
}

void EffectMONSTER_TAMER (void) {
}

void EffectMAMMOTH_GRAVEYARD (void) {
}

void EffectDARK_MAGICIAN_GIRL (void) {
}

void EffectTOON_DARK_MAGICIAN_GIRL (void) {
}

void EffectWODAN_THE_RESIDENT_OF_THE_FOREST (void) {
}

void EffectSWAMP_BATTLEGUARD (void) {
}

void EffectLAVA_BATTLEGUARD (void) {
}

void EffectM_WARRIOR_1 (void) {
}

void EffectM_WARRIOR_2 (void) {
}

void EffectLABYRINTH_TANK (void) {
}

void EffectHOSHININGEN (void) {
}

void EffectWITCHS_APPRENTICE (void) {
}

void EffectINSECT_QUEEN (void) {
}

void EffectBUSTER_BLADER (void) {
}

void EffectMASTER_OF_DRAGON_SOLDIER (void) {
}

void EffectTHUNDER_NYAN_NYAN (void) {
}

//TODO: remove the subtractlifepoints part since it can be deduced from the fact that it's
//in turn_effect.c (same with lava golem)
void EffectMessengerOfPeace_SubtractLifePoints (void) {
  if (gActiveEffect.turnRow != 3)
    return;
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  if (gActiveEffect.turn == ACTIVE_DUELIST) {
    SetPlayerLifePointsToSubtract(1000);
    HandleAtkAndLifePointsAction();
    CheckLoserFlags();
  }
  else {
    SetOpponentLifePointsToSubtract(1000);
    HandleAtkAndLifePointsAction();
    CheckLoserFlags();
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void EffectHelpoemer (void) {
  if (gActiveEffect.turnRow != 7 || NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) == MAX_ZONES_IN_ROW)
    return;
  ClearZoneAndSendMonToGraveyard(gTurnHands[ACTIVE_DUELIST][(unsigned char)FirstNonEmptyZoneInRow(gTurnHands[ACTIVE_DUELIST])], ACTIVE_DUELIST);
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void EffectLavaGolem_SubtractLifePoints (void) {
  if (gActiveEffect.turnRow != 2)
    return;
  FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
  if (gActiveEffect.turn == ACTIVE_DUELIST) {
    SetPlayerLifePointsToSubtract(700);
    HandleAtkAndLifePointsAction();
    CheckLoserFlags();
  }
  else {
    SetOpponentLifePointsToSubtract(700);
    HandleAtkAndLifePointsAction();
    CheckLoserFlags();
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void EffectDARK_JEROID (void) {
}

void EffectBLADE_KNIGHT (void) {
}

void EffectDARK_PALADIN (void) {
}

void EffectViserDes (void) {
  if (gActiveEffect.turnRow != 2 || NumEmptyZonesInRow(gTurnZones[1]) == MAX_ZONES_IN_ROW)
    return;
  FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
  DecrementPermStage(gTurnZones[1][(unsigned char)HighestAtkMonInRow(gTurnZones[1])]);
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void EffectTHE_WINGED_DRAGON_OF_RA_PHOENIX_MODE (void) {
}

void EffectNewdoria (void) {
  if (gActiveEffect.turnRow != 6 || NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) == MAX_ZONES_IN_ROW)
    return;
  ClearZoneAndSendMonToGraveyard(gTurnZones[1][(unsigned char)HighestAtkMonInRowExceptGodCards(gTurnZones[1])], INACTIVE_DUELIST);
  GetGraveCardAndClearGrave(ACTIVE_DUELIST);
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void EffectMACHINE_KING (void) {
}

void EffectPERFECT_MACHINE_KING (void) {
}

void EffectCOMMAND_ANGEL (void) {
}

void EffectNIGHTMARE_PENGUIN (void) {
}

void EffectBerserkDragon (void) {
  if (gActiveEffect.turnRow != 1)
    return;
  FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
  DecrementPermStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
    ActivateCardEffectText();
  }
}

void EffectDARK_FLARE_KNIGHT (void) {
}

void EffectExodiaNecross_PowerUp (void) {
  struct DuelCard* ptr;
  if (gActiveEffect.turnRow != 2)
    return;
  ptr = gTurnZones[2][gActiveEffect.col];
  FlipCardFaceUp(ptr);
  IncrementPermStage(ptr);
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void EffectSPIRIT_MESSAGE_I (void) {
}

void EffectSPIRIT_MESSAGE_N (void) {
}

void EffectSPIRIT_MESSAGE_A (void) {
}

void EffectSPIRIT_MESSAGE_L (void) {
}

void EffectSatelliteCannon (void) {
  struct DuelCard* ptr;
  int i;

  if (gActiveEffect.turnRow != 2)
    return;
  ptr = gTurnZones[2][gActiveEffect.col];
  FlipCardFaceUp(ptr);

  for (i = 2; i && GetFinalStage(ptr) <= 5; i--)
    IncrementPermStage(ptr);

  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void EmptyFunc_802BAB4 (void) {
}

void EmptyFunc_802BAB8 (void) {
}

void EmptyFunc_802BABC (void) {
}

void EmptyFunc_802BAC0 (void) {
}

void EmptyFunc_802BAC4 (void) {
}

void EmptyFunc_802BAC8 (void) {
}

void EmptyFunc_802BACC (void) {
}

void EmptyFunc_802BAD0 (void) {
}

void EmptyFunc_802BAD4 (void) {
}

void EmptyFunc_802BAD8 (void) {
}

void EmptyFunc_802BADC (void) {
}

void EmptyFunc_802BAE0 (void) {
}

void EmptyFunc_802BAE4 (void) {
}

void EmptyFunc_802BAE8 (void) {
}

void EmptyFunc_802BAEC (void) {
}

void EmptyFunc_802BAF0 (void) {
}

void EmptyFunc_802BAF4 (void) {
}

void EmptyFunc_802BAF8 (void) {
}

void EmptyFunc_802BAFC (void) {
}

void EmptyFunc_802BB00 (void) {
}

void EmptyFunc_802BB04 (void) {
}

void EmptyFunc_802BB08 (void) {
}

void EmptyFunc_802BB0C (void) {
}

void EmptyFunc_802BB10 (void) {
}

void EmptyFunc_802BB14 (void) {
}

void EmptyFunc_802BB18 (void) {
}

void EmptyFunc_802BB1C (void) {
}

void EmptyFunc_802BB20 (void) {
}

unsigned char ConditionCastleOfDarkIllusions (void) {
  u32 ret = 0;
  unsigned char i;

  if (gActiveEffect.turnRow == 1) {
    if (gDuel.field != FIELD_YAMI)
      ret = 1;
    else if (gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[1], CASTLE_OF_DARK_ILLUSIONS))
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        if (gTurnZones[1][i]->id == CARD_NONE)
          continue;
        if (i == gActiveEffect.col)
          continue;
        if (IsCardFaceUp(gTurnZones[1][i]) != 1)
          continue;
        ret = 1;
        break;
      }
  }
  else if (gActiveEffect.turnRow == 2) {
    if (gDuel.field != FIELD_YAMI)
      ret = 1;
    else if (gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[2], CASTLE_OF_DARK_ILLUSIONS))
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        if (gTurnZones[2][i]->id == CARD_NONE)
          continue;
        if (i == gActiveEffect.col)
          continue;
        if (IsCardFaceUp(gTurnZones[2][i]) != 1)
          continue;
        ret = 1;
        break;
      }
  }
  return ret;
}

static unsigned CheckTurnEffectCondition (void) {
  SetCardInfo(gActiveEffect.cardId);
  return gPermanentEffectRetHandlers[gCardInfo.permanentEffectId]();
}

unsigned char ConditionEffectNone (void) {
  return 0;
}

unsigned char ConditionJinzo_turn_effect (void) {
  return 0;
}

unsigned char ConditionSliferTheSkyDragon_turn_effect (void) {
  return 0;
}

unsigned char ConditionDRAGON_CAPTURE_JAR (void) {
  return 0;
}

unsigned char ConditionPUMPKING_THE_KING_OF_GHOSTS (void) {
  return 0;
}

unsigned char ConditionHARPIE_LADY (void) {
  return 0;
}

unsigned char ConditionHARPIE_LADY_SISTERS (void) {
  return 0;
}

unsigned char ConditionCYBER_HARPIE (void) {
  return 0;
}

unsigned char ConditionMYSTICAL_ELF (void) {
  return 0;
}

unsigned char ConditionMONSTER_TAMER (void) {
  return 0;
}

unsigned char ConditionMAMMOTH_GRAVEYARD (void) {
  return 0;
}

unsigned char ConditionDARK_MAGICIAN_GIRL (void) {
  return 0;
}

unsigned char ConditionTOON_DARK_MAGICIAN_GIRL (void) {
  return 0;
}

unsigned char ConditionWODAN_THE_RESIDENT_OF_THE_FOREST (void) {
  return 0;
}

unsigned char ConditionSWAMP_BATTLEGUARD (void) {
  return 0;
}

unsigned char ConditionLAVA_BATTLEGUARD (void) {
  return 0;
}

unsigned char ConditionM_WARRIOR_1 (void) {
  return 0;
}

unsigned char ConditionM_WARRIOR_2 (void) {
  return 0;
}

unsigned char ConditionLABYRINTH_TANK (void) {
  return 0;
}

unsigned char ConditionHOSHININGEN (void) {
  return 0;
}

unsigned char ConditionWITCHS_APPRENTICE (void) {
  return 0;
}

unsigned char ConditionINSECT_QUEEN (void) {
  return 0;
}

unsigned char ConditionBUSTER_BLADER (void) {
  return 0;
}

unsigned char ConditionMASTER_OF_DRAGON_SOLDIER (void) {
  return 0;
}

unsigned char ConditionTHUNDER_NYAN_NYAN (void) {
  return 0;
}

unsigned char ConditionMESSENGER_OF_PEACE (void) {
  unsigned char ret = 0;
  if (gActiveEffect.turnRow == 3 &&
      gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[3], gActiveEffect.cardId))
    ret = 1;
  return ret;
}

unsigned char ConditionDestinyBoard_NewLetter (void) {
  unsigned char ret = 0;
  if (gActiveEffect.turnRow == 3 &&
      gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[3], DESTINY_BOARD) &&
      NumEmptyZonesInRow(gTurnZones[3]) > 0)
    ret = 1;
  return ret;
}

unsigned char ConditionHelpoemer (void) {
  return gActiveEffect.turnRow == 7 && NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) <= 2;
}

unsigned char ConditionLAVA_GOLEM (void) {
  return gActiveEffect.turnRow == 2;
}

unsigned char ConditionDARK_JEROID (void) {
  return 0;
}

unsigned char ConditionBLADE_KNIGHT (void) {
  return 0;
}

unsigned char ConditionDARK_PALADIN (void) {
  return 0;
}

unsigned char ConditionJamBreedingMachine_Summon (void) {
  if (gActiveEffect.turnRow == 3 &&
      NumEmptyZonesInRow(gTurnZones[2]) != 0 &&
      gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[3], JAM_BREEDING_MACHINE))
    return 1;
  return 0;
}

unsigned char ConditionViserDes (void) {
  if (gActiveEffect.turnRow == 2 && NumEmptyZonesInRow(gTurnZones[1]) < MAX_ZONES_IN_ROW)
    return 1;
  return 0;
}

unsigned char ConditionTHE_WINGED_DRAGON_OF_RA_PHOENIX_MODE (void) {
  return 0;
}

unsigned char ConditionNewdoria (void) {
  if (gActiveEffect.turnRow == 6 && NumEmptyZonesAndGodCardsInRow(gTurnZones[1]) != MAX_ZONES_IN_ROW)
    return 1;
  return 0;
}

unsigned char ConditionMACHINE_KING (void) {
  return 0;
}

unsigned char ConditionPERFECT_MACHINE_KING (void) {
  return 0;
}

unsigned char ConditionCOMMAND_ANGEL (void) {
  return 0;
}

unsigned char ConditionNIGHTMARE_PENGUIN (void) {
  return 0;
}

unsigned char ConditionBERSERK_DRAGON (void) {
  if (gActiveEffect.turnRow == 1)
    return 1;
  return 0;
}

unsigned char ConditionMIRAGE_KNIGHT (void) {
  if (gActiveEffect.turnRow == 1)
    return 1;
  return 0;
}

unsigned char ConditionDARK_FLARE_KNIGHT (void) {
  return 0;
}

unsigned char ConditionVAMPIRE_LORD (void) {
  if (gActiveEffect.turnRow == 6 &&
      gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == gActiveEffect.cardId &&
      NumEmptyZonesInRow(gTurnZones[2]) > 0)
    return 1;
  return 0;
}

unsigned char ConditionDIFFERENT_DIMENSION_DRAGON (void) {
  if (gActiveEffect.turnRow == 6 &&
      gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == gActiveEffect.cardId &&
      NumEmptyZonesInRow(gTurnZones[2]) > 0)
    return 1;
  return 0;
}

unsigned char ConditionExodiaNecross_PowerUp (void) {
  if (gActiveEffect.turnRow == 2 && GetExodiaFlag(gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard))
    return 1;
  return 0;
}

unsigned char ConditionSPIRIT_MESSAGE_I (void) {
  return 0;
}

unsigned char ConditionSPIRIT_MESSAGE_N (void) {
  return 0;
}

unsigned char ConditionSPIRIT_MESSAGE_A (void) {
  return 0;
}

unsigned char ConditionSPIRIT_MESSAGE_L (void) {
  return 0;
}

unsigned char ConditionSatelliteCannon (void) {
  if (gActiveEffect.turnRow == 2 && GetFinalStage(gTurnZones[2][gActiveEffect.col]) <= 5)
    return 1;
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot52 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot53 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot54 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot55 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot56 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot57 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot58 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot59 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot60 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot61 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot62 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot63 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot64 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot65 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot66 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot67 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot68 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot69 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot70 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot71 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot72 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot73 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot74 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot75 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot76 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot77 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot78 (void) {
  return 0;
}

unsigned char ReturnFalseForUnusedTurnEffectConditionSlot79 (void) {
  return 0;
}
/*
static void (*gPermanentEffectHandlers[]) (void) = {
  [PERMANENT_EFFECT_NONE] = EffectNone,
  [PERMANENT_EFFECT_JINZO] = EffectJinzo,
  [PERMANENT_EFFECT_SLIFER_THE_SKY_DRAGON] = EffectSliferTheSkyDragon,
  [PERMANENT_EFFECT_DRAGON_CAPTURE_JAR] = EffectDragonCaptureJar_turn_effect,
  [PERMANENT_EFFECT_CASTLE_OF_DARK_ILLUSIONS] = EffectCastleOfDarkIllusions,
  [PERMANENT_EFFECT_PUMPKING_THE_KING_OF_GHOSTS] = EffectPumpkingTheKingOfGhosts,
  [PERMANENT_EFFECT_HARPIE_LADY] = Effect_HARPIE_LADY,
  [PERMANENT_EFFECT_HARPIE_LADY_SISTERS] = EffectHARPIE_LADY_SISTERS,
  [PERMANENT_EFFECT_CYBER_HARPIE] = EffectCYBER_HARPIE,
  [PERMANENT_EFFECT_MYSTICAL_ELF] = EffectMYSTICAL_ELF,
  [PERMANENT_EFFECT_MONSTER_TAMER] = EffectMONSTER_TAMER,
  [PERMANENT_EFFECT_MAMMOTH_GRAVEYARD] = EffectMAMMOTH_GRAVEYARD,
  [PERMANENT_EFFECT_DARK_MAGICIAN_GIRL] = EffectDARK_MAGICIAN_GIRL,
  [PERMANENT_EFFECT_TOON_DARK_MAGICIAN_GIRL] = EffectTOON_DARK_MAGICIAN_GIRL,
  [PERMANENT_EFFECT_WODAN_THE_RESIDENT_OF_THE_FOREST] = EffectWODAN_THE_RESIDENT_OF_THE_FOREST,
  [PERMANENT_EFFECT_SWAMP_BATTLEGUARD] = EffectSWAMP_BATTLEGUARD,
  [PERMANENT_EFFECT_LAVA_BATTLEGUARD] = EffectLAVA_BATTLEGUARD,
  [PERMANENT_EFFECT_M_WARRIOR_1] = EffectM_WARRIOR_1,
  [PERMANENT_EFFECT_M_WARRIOR_2] = EffectM_WARRIOR_2,
  [PERMANENT_EFFECT_LABYRINTH_TANK] = EffectLABYRINTH_TANK,
  [PERMANENT_EFFECT_HOSHININGEN] = EffectHOSHININGEN,
  [PERMANENT_EFFECT_WITCHS_APPRENTICE] = EffectWITCHS_APPRENTICE,
  [PERMANENT_EFFECT_INSECT_QUEEN] = EffectINSECT_QUEEN,
  [PERMANENT_EFFECT_BUSTER_BLADER] = EffectBUSTER_BLADER,
  [PERMANENT_EFFECT_MASTER_OF_DRAGON_SOLDIER] = EffectMASTER_OF_DRAGON_SOLDIER,
  [PERMANENT_EFFECT_THUNDER_NYAN_NYAN] = EffectTHUNDER_NYAN_NYAN,
  [PERMANENT_EFFECT_MESSENGER_OF_PEACE] = EffectMessengerOfPeace_SubtractLifePoints,
  [PERMANENT_EFFECT_DESTINY_BOARD] = EffectDestinyBoard_turn_effect,
  [PERMANENT_EFFECT_HELPOEMER] = EffectHelpoemer,
  [PERMANENT_EFFECT_LAVA_GOLEM] = EffectLavaGolem_SubtractLifePoints,
  [PERMANENT_EFFECT_DARK_JEROID] = EffectDARK_JEROID,
  [PERMANENT_EFFECT_BLADE_KNIGHT] = EffectBLADE_KNIGHT,
  [PERMANENT_EFFECT_DARK_PALADIN] = EffectDARK_PALADIN,
  [PERMANENT_EFFECT_JAM_BREEDING_MACHINE] = EffectJamBreedingMachine,
  [PERMANENT_EFFECT_VISER_DES] = EffectViserDes,
  [PERMANENT_EFFECT_THE_WINGED_DRAGON_OF_RA_PHOENIX_MODE] = EffectTHE_WINGED_DRAGON_OF_RA_PHOENIX_MODE,
  [PERMANENT_EFFECT_NEWDORIA] = EffectNewdoria,
  [PERMANENT_EFFECT_MACHINE_KING] = EffectMACHINE_KING,
  [PERMANENT_EFFECT_PERFECT_MACHINE_KING] = EffectPERFECT_MACHINE_KING,
  [PERMANENT_EFFECT_COMMAND_ANGEL] = EffectCOMMAND_ANGEL,
  [PERMANENT_EFFECT_NIGHTMARE_PENGUIN] = EffectNIGHTMARE_PENGUIN,
  [PERMANENT_EFFECT_BERSERK_DRAGON] = EffectBerserkDragon,
  [PERMANENT_EFFECT_MIRAGE_KNIGHT] = EffectMirageKnight,
  [PERMANENT_EFFECT_DARK_FLARE_KNIGHT] = EffectDARK_FLARE_KNIGHT,
  [PERMANENT_EFFECT_VAMPIRE_LORD] = EffectVampireLord,
  [PERMANENT_EFFECT_DIFFERENT_DIMENSION_DRAGON] = EffectDifferentDimensionDragon,
  [PERMANENT_EFFECT_EXODIA_NECROSS] = EffectExodiaNecross_PowerUp,
  [PERMANENT_EFFECT_SPIRIT_MESSAGE_I] = EffectSPIRIT_MESSAGE_I,
  [PERMANENT_EFFECT_SPIRIT_MESSAGE_N] = EffectSPIRIT_MESSAGE_N,
  [PERMANENT_EFFECT_SPIRIT_MESSAGE_A] = EffectSPIRIT_MESSAGE_A,
  [PERMANENT_EFFECT_SPIRIT_MESSAGE_L] = EffectSPIRIT_MESSAGE_L,
  [PERMANENT_EFFECT_SATELLITE_CANNON] = EffectSatelliteCannon
};

static unsigned char (*gPermanentEffectRetHandlers[]) (void) = {
  [PERMANENT_EFFECT_NONE] = ConditionEffectNone,
  [PERMANENT_EFFECT_JINZO] = ConditionJINZO,
  [PERMANENT_EFFECT_SLIFER_THE_SKY_DRAGON] = ConditionSLIFER_THE_SKY_DRAGON,
  [PERMANENT_EFFECT_DRAGON_CAPTURE_JAR] = ConditionDRAGON_CAPTURE_JAR,
  [PERMANENT_EFFECT_CASTLE_OF_DARK_ILLUSIONS] = ConditionCASTLE_OF_DARK_ILLUSIONS,
  [PERMANENT_EFFECT_PUMPKING_THE_KING_OF_GHOSTS] = ConditionPUMPKING_THE_KING_OF_GHOSTS,
  [PERMANENT_EFFECT_HARPIE_LADY] = ConditionHARPIE_LADY,
  [PERMANENT_EFFECT_HARPIE_LADY_SISTERS] = ConditionHARPIE_LADY_SISTERS,
  [PERMANENT_EFFECT_CYBER_HARPIE] = ConditionCYBER_HARPIE,
  [PERMANENT_EFFECT_MYSTICAL_ELF] = ConditionMYSTICAL_ELF,
  [PERMANENT_EFFECT_MONSTER_TAMER] = ConditionMONSTER_TAMER,
  [PERMANENT_EFFECT_MAMMOTH_GRAVEYARD] = ConditionMAMMOTH_GRAVEYARD,
  [PERMANENT_EFFECT_DARK_MAGICIAN_GIRL] = ConditionDARK_MAGICIAN_GIRL,
  [PERMANENT_EFFECT_TOON_DARK_MAGICIAN_GIRL] = ConditionTOON_DARK_MAGICIAN_GIRL,
  [PERMANENT_EFFECT_WODAN_THE_RESIDENT_OF_THE_FOREST] = ConditionWODAN_THE_RESIDENT_OF_THE_FOREST,
  [PERMANENT_EFFECT_SWAMP_BATTLEGUARD] = ConditionSWAMP_BATTLEGUARD,
  [PERMANENT_EFFECT_LAVA_BATTLEGUARD] = ConditionLAVA_BATTLEGUARD,
  [PERMANENT_EFFECT_M_WARRIOR_1] = ConditionM_WARRIOR_1,
  [PERMANENT_EFFECT_M_WARRIOR_2] = ConditionM_WARRIOR_2,
  [PERMANENT_EFFECT_LABYRINTH_TANK] = ConditionLABYRINTH_TANK,
  [PERMANENT_EFFECT_HOSHININGEN] = ConditionHOSHININGEN,
  [PERMANENT_EFFECT_WITCHS_APPRENTICE] = ConditionWITCHS_APPRENTICE,
  [PERMANENT_EFFECT_INSECT_QUEEN] = ConditionINSECT_QUEEN,
  [PERMANENT_EFFECT_BUSTER_BLADER] = ConditionBUSTER_BLADER,
  [PERMANENT_EFFECT_MASTER_OF_DRAGON_SOLDIER] = ConditionMASTER_OF_DRAGON_SOLDIER,
  [PERMANENT_EFFECT_THUNDER_NYAN_NYAN] = ConditionTHUNDER_NYAN_NYAN,
  [PERMANENT_EFFECT_MESSENGER_OF_PEACE] = ConditionMESSENGER_OF_PEACE,
  [PERMANENT_EFFECT_DESTINY_BOARD] = ConditionDESTINY_BOARD,
  [PERMANENT_EFFECT_HELPOEMER] = ConditionHELPOEMER,
  [PERMANENT_EFFECT_LAVA_GOLEM] = ConditionLAVA_GOLEM,
  [PERMANENT_EFFECT_DARK_JEROID] = ConditionDARK_JEROID,
  [PERMANENT_EFFECT_BLADE_KNIGHT] = ConditionBLADE_KNIGHT,
  [PERMANENT_EFFECT_DARK_PALADIN] = ConditionDARK_PALADIN,
  [PERMANENT_EFFECT_JAM_BREEDING_MACHINE] = ConditionJAM_BREEDING_MACHINE,
  [PERMANENT_EFFECT_VISER_DES] = ConditionVISER_DES,
  [PERMANENT_EFFECT_THE_WINGED_DRAGON_OF_RA_PHOENIX_MODE] = ConditionTHE_WINGED_DRAGON_OF_RA_PHOENIX_MODE,
  [PERMANENT_EFFECT_NEWDORIA] = ConditionNEWDORIA,
  [PERMANENT_EFFECT_MACHINE_KING] = ConditionMACHINE_KING,
  [PERMANENT_EFFECT_PERFECT_MACHINE_KING] = ConditionPERFECT_MACHINE_KING,
  [PERMANENT_EFFECT_COMMAND_ANGEL] = ConditionCOMMAND_ANGEL,
  [PERMANENT_EFFECT_NIGHTMARE_PENGUIN] = ConditionNIGHTMARE_PENGUIN,
  [PERMANENT_EFFECT_BERSERK_DRAGON] = ConditionBERSERK_DRAGON,
  [PERMANENT_EFFECT_MIRAGE_KNIGHT] = ConditionMIRAGE_KNIGHT,
  [PERMANENT_EFFECT_DARK_FLARE_KNIGHT] = ConditionDARK_FLARE_KNIGHT,
  [PERMANENT_EFFECT_VAMPIRE_LORD] = ConditionVAMPIRE_LORD,
  [PERMANENT_EFFECT_DIFFERENT_DIMENSION_DRAGON] = ConditionDIFFERENT_DIMENSION_DRAGON,
  [PERMANENT_EFFECT_EXODIA_NECROSS] = ConditionEXODIA_NECROSS,
  [PERMANENT_EFFECT_SPIRIT_MESSAGE_I] = ConditionSPIRIT_MESSAGE_I,
  [PERMANENT_EFFECT_SPIRIT_MESSAGE_N] = ConditionSPIRIT_MESSAGE_N,
  [PERMANENT_EFFECT_SPIRIT_MESSAGE_A] = ConditionSPIRIT_MESSAGE_A,
  [PERMANENT_EFFECT_SPIRIT_MESSAGE_L] = ConditionSPIRIT_MESSAGE_L,
  [PERMANENT_EFFECT_SATELLITE_CANNON] = ConditionSATELLITE_CANNON
};
*/


// split? 
unsigned char* GetCardAttributeString (unsigned char attribute) {
  return gCardAttributeStrings[attribute];
}

//unused?
static u32* GetJapaneseCardAttributeString (unsigned char arg0) {
  return gCardGfxLookup[arg0];
}
