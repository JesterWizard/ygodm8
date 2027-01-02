#include "global.h"
#include "mods.h"
#include "mod_settings.h"

#include "card_anim.h"
#include "expanded_card_hand.h"
#define SHOW_SCANNER (!gHideEffectText && !MOD_ON(NO_VISUAL_SCANNER))

static unsigned char CheckForMothEvolution (u16);

enum MothEvolution {
  MOTH_EVO_PETIT_MOTH,
  MOTH_EVO_LARVAE_MOTH,
  MOTH_EVO_COCOON_OF_EVOLUTION,
  MOTH_EVO_GREAT_MOTH,
  NUM_MOTH_EVO
};

extern CONST_DATA unsigned short sMothsAbleToEvolve[NUM_MOTH_EVO];

extern CONST_DATA unsigned short sNextMothEvolution[NUM_MOTH_EVO];

extern void (*sPermanentEffects[]) (void);
extern unsigned char (*gPermanentEffectRetHandlersB[]) (void);
extern unsigned char gSavedFlags;
extern u16 gBgOffsetTableB[];
extern u16 gBgOffsetTableA[];
void ShowEffectCursorAtCoords (u8 *arg);
void HideSweepingCursorSpritesAndLoadOam (void);
void HideBoardCursorOam (void);
void InitializeSweepingCursorGfx (void);
void ResetTempStagesForAllCards (void);
void HideSweepingCursorAndRestoreBoardCursor (void);
void UpdateDuelGfxExceptField (void);

__attribute__((section(".text3_802AAF0")))
void DrawEffectCursorCorners (u8 *arg) {
  struct OamData *oam;
  u8 x;
  u8 y;
  x = gBgOffsetTableB[arg[1] * 5 + arg[0]];
  y = gBgOffsetTableA[arg[1]] - (u8)gBG2VOFS;
  oam = (struct OamData *)0x02018710;
  oam->y = y + 0xF3;
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = x - 16;
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 0;
  oam->size = 2;
  oam->tileNum = 0x184;
  oam->priority = 2;
  oam->paletteNum = 10;
  oam++;
  oam->y = y + 0xF3;
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = x + 17;
  oam->pad = 0;
  oam->hflip = 1;
  oam->vflip = 0;
  oam->size = 2;
  oam->tileNum = 0x184;
  oam->priority = 2;
  oam->paletteNum = 10;
  oam++;
  oam->y = y + 14;
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = x - 16;
  oam->pad = 0;
  oam->hflip = 0;
  oam->vflip = 1;
  oam->size = 2;
  oam->tileNum = 0x184;
  oam->priority = 2;
  oam->paletteNum = 10;
  oam++;
  oam->y = y + 14;
  oam->affineMode = 0;
  oam->objMode = 0;
  oam->mosaic = 0;
  oam->bpp = 0;
  oam->shape = 0;
  oam->x = x + 17;
  oam->pad = 0;
  oam->hflip = 1;
  oam->vflip = 1;
  oam->size = 2;
  oam->tileNum = 0x184;
  oam->priority = 2;
  oam->paletteNum = 10;
}

__attribute__((section(".text3_802ACC0")))
void ShowActiveEffectCursor (void) {
  struct Unk2021DE0 *p = &gActiveEffect;
  union Local {
    struct Cursor { u8 x; u8 y; u8 filler2; u8 filler3; } c;
    u32 w;
  } local;
  if (p->turn == 0) {
    switch ((s32)p->turnRow) {
    case 0:
    case 1: {
      u8 v = (u8)(4 - gActiveEffect.col);
      u32 rv;
      local.w = (local.w & 0xFFFFFF00) | v;
      rv = ((volatile u8 *)p)[2] << 8;
      local.w = (local.w & 0xFFFF00FF) | rv;
      ShowEffectCursorAtCoords((u8 *)&local);
      return;
    }
    case 2:
    case 3:
    case 4:
      local.c.x = gActiveEffect.col;
      local.c.y = gActiveEffect.turnRow;
      ShowEffectCursorAtCoords((u8 *)&local);
      return;
    }
  } else if (p->turn == 1) {
    switch (p->turnRow) {
    case 0:
      local.c.x = gActiveEffect.col;
      local.c.y = 3;
      ShowEffectCursorAtCoords((u8 *)&local);
      break;
    case 1:
      local.c.x = gActiveEffect.col;
      local.c.y = 2;
      ShowEffectCursorAtCoords((u8 *)&local);
      break;
    case 2:
      local.c.x = 4 - gActiveEffect.col;
      local.c.y = 1;
      ShowEffectCursorAtCoords((u8 *)&local);
      break;
    case 3:
      local.c.x = 4 - gActiveEffect.col;
      local.c.y = 0;
      ShowEffectCursorAtCoords((u8 *)&local);
      break;
    case 4:
      break;
    case 5:
      local.c.x = gActiveEffect.col;
      local.c.y = 4;
      ShowEffectCursorAtCoords((u8 *)&local);
      break;
    }
  }
}


__attribute__((section(".text3_802ADCC")))
void ShowEffectCursorAtCoords (u8 *arg) {
  HideBoardCursorOam();
  DrawEffectCursorCorners(arg);
  SetVBlankCallback(LoadOam);
  LoadCharblock4();
  WaitForVBlank();
}

void TryEvolveMothCards (void) {
  unsigned char unused[12];
  unsigned char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    enum MothEvolution mothEvo = CheckForMothEvolution(gTurnZones[2][i]->id);
    if (mothEvo < NUM_MOTH_EVO) {
      gTurnZones[2][i]->id = sNextMothEvolution[mothEvo];
      ResetCardEffectTextData();
      SetCardEffectTextType(10);
      gCardEffectTextData.textId = DUEL_TEXT_TRANSFORMED_INTO;
      gCardEffectTextData.cardId = sMothsAbleToEvolve[mothEvo];
      gCardEffectTextData.cardId2 = sNextMothEvolution[mothEvo];
      ActivateCardEffectText();
    }
  }
}

static enum MothEvolution CheckForMothEvolution (u16 cardId) {
  enum MothEvolution mothEvo;
  for (mothEvo = 0; mothEvo < NUM_MOTH_EVO; mothEvo++)
    if (cardId == sMothsAbleToEvolve[mothEvo])
      break;
  return mothEvo;
}

static void SetSavedFlagBits (unsigned char arg0) {
  gSavedFlags |= arg0 & 63;
}

static unsigned char CountSavedFlagBits (void) {
  unsigned char temp = gSavedFlags;
  unsigned char r3 = 0, r2 = 0;
  for (; r2 < 6; temp >>= 1, r2++)
    if (temp & 1)
      r3++;
  return r3;
}

void InitSavedFlagBits (void) {
  gSavedFlags = 1;
}





//split

static void TryActivatingPermanentEffect (void);
static unsigned CheckPermanentEffectActivation (void);
static void CheckBoardForPermanentEffects__Replacement (void);

static void CheckBoardForPermanentEffects (void) {
  unsigned char i;
  gActiveEffect.turnRow = 4;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnHands[ACTIVE_DUELIST][gActiveEffect.col]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckPermanentEffectActivation() == 1) {
      StopSongByNumber(0x177);
      TryActivatingPermanentEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(0x177);
      return;
    }
  }

  gActiveEffect.turnRow = 5;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnHands[INACTIVE_DUELIST][gActiveEffect.col]->id;
    if (SHOW_SCANNER)
      HideSweepingCursorSpritesAndLoadOam();
    if (CheckPermanentEffectActivation() == 1) {
      StopSongByNumber(0x177);
      TryActivatingPermanentEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(0x177);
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
  if (CheckPermanentEffectActivation() == 1) {
    StopSongByNumber(0x177);
    TryActivatingPermanentEffect();
    if (SHOW_SCANNER)
      PlayMusic(MUSIC_375);
  }
  if (IsDuelOver() == 1) {
    StopSongByNumber(0x177);
    return;
  }

  gActiveEffect.turnRow = 7;
  gActiveEffect.col = 0;
  gActiveEffect.cardId = gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard;
  if (SHOW_SCANNER)
    HideSweepingCursorSpritesAndLoadOam();
  if (CheckPermanentEffectActivation() == 1) {
    StopSongByNumber(0x177);
    TryActivatingPermanentEffect();
    PlayMusic(MUSIC_375);
  }
  if (IsDuelOver() == 1) {
    StopSongByNumber(0x177);
    return;
  }

  gActiveEffect.turnRow = 2;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckPermanentEffectActivation() == 1) {
      StopSongByNumber(0x177);
      TryActivatingPermanentEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(0x177);
      return;
    }
  }

  gActiveEffect.turnRow = 1;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckPermanentEffectActivation() == 1) {
      StopSongByNumber(0x177);
      TryActivatingPermanentEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(0x177);
      return;
    }
  }

  gActiveEffect.turnRow = 3;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckPermanentEffectActivation() == 1) {
      StopSongByNumber(0x177);
      TryActivatingPermanentEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(0x177);
      return;
    }
  }

  gActiveEffect.turnRow = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    gActiveEffect.col = i;
    gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
    if (SHOW_SCANNER)
      ShowActiveEffectCursor();
    if (CheckPermanentEffectActivation() == 1) {
      StopSongByNumber(0x177);
      TryActivatingPermanentEffect();
      if (SHOW_SCANNER)
        PlayMusic(MUSIC_375);
    }
    if (IsDuelOver() == 1) {
      StopSongByNumber(0x177);
      return;
    }
  }
  StopSongByNumber(0x177);
}

#if MOD_CARD_ANIMATIONS
/* The back row Jinzo destroys Traps in: the opponent's from its side. */
static u8 JinzoTrapRow (void) {
  return gActiveEffect.turnRow == 1 ? 3 : 0;
}

static void DestroyJinzoTraps (void) {
  unsigned char i;
  u8 row = JinzoTrapRow();

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    SetCardInfo(gTurnZones[row][i]->id);
    if (gCardInfo.trapEffect)
      ClearZoneAndSendMonToGraveyard(gTurnZones[row][i],
                                     row == 3 ? ACTIVE_DUELIST : INACTIVE_DUELIST);
  }
}

/* Says whether an animation took care of the whole effect. */
static u8 AnimateJinzo (void) {
  struct DuelCard *traps[MAX_ZONES_IN_ROW];
  struct DuelCard *jinzo = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col];
  unsigned char i;
  u8 count = 0;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    SetCardInfo(gTurnZones[JinzoTrapRow()][i]->id);
    if (gCardInfo.trapEffect)
      traps[count++] = gTurnZones[JinzoTrapRow()][i];
  }
  FlipCardFaceUp(jinzo);
  return PlayCardAnimation(JINZO, jinzo, traps, count, DestroyJinzoTraps);
}

#endif
void Jinzo (void) {
  unsigned char i;
#if MOD_CARD_ANIMATIONS
  if ((gActiveEffect.turnRow == 1 || gActiveEffect.turnRow == 2) && AnimateJinzo())
    return;
#endif
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      SetCardInfo(gTurnZones[3][i]->id);
      if (gCardInfo.trapEffect)
        ClearZoneAndSendMonToGraveyard(gTurnZones[3][i], ACTIVE_DUELIST);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = JINZO;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      SetCardInfo(gTurnZones[0][i]->id);
      if (gCardInfo.trapEffect)
        ClearZoneAndSendMonToGraveyard(gTurnZones[0][i], INACTIVE_DUELIST);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = JINZO;
      ActivateCardEffectText();
    }
  }
}

void SliferTheSkyDragon (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnHands[INACTIVE_DUELIST][i]->id == CARD_NONE)
        continue;
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnHands[ACTIVE_DUELIST][i]->id == CARD_NONE)
        continue;
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

#if MOD_CARD_ANIMATIONS
/* The animation plays when the jar is first turned face up; from then on the
   effect applies without a word. */
void DragonCaptureJar (void);

static u8 AnimateCaptureJar (void) {
  struct DuelCard *targets[MAX_ZONES_IN_ROW];
  struct DuelCard *jar = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col];
  unsigned char row = gActiveEffect.turnRow == 0 ? 2 : 1;
  unsigned char i;
  u8 count = 0;

  if (!CardAnim_Has(DRAGON_CAPTURE_JAR))
    return FALSE;
  SetCardEffectTextType(0);
  if (IsCardFaceUp(jar))
    return FALSE;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    SetCardInfo(gTurnZones[row][i]->id);
    /* those already defending have nowhere to turn */
    if (gTurnZones[row][i]->id != CARD_NONE && gCardInfo.type == TYPE_DRAGON &&
        !gTurnZones[row][i]->isDefending)
      targets[count++] = gTurnZones[row][i];
  }
  FlipCardFaceUp(jar);
  return PlayCardAnimation(DRAGON_CAPTURE_JAR, jar, targets, count, DragonCaptureJar);
}

#endif
void DragonCaptureJar (void) {
  unsigned char i;
#if MOD_CARD_ANIMATIONS
  if ((gActiveEffect.turnRow == 0 || gActiveEffect.turnRow == 3) && AnimateCaptureJar())
    return;
#endif
  if (gActiveEffect.turnRow == 0) {
    FlipCardFaceUp(gTurnZones[0][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      // Inferred bug: IsGodCard checks the spell/trap row, therefore slifer is locked too
      if (IsCardLocked(gTurnZones[0][i]) == 1 || IsGodCard(gTurnZones[0][i]->id) == 1)
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_DRAGON)
        LockCard(gTurnZones[2][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = DRAGON_CAPTURE_JAR;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 3) {
    FlipCardFaceUp(gTurnZones[3][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      // Inferred bug: IsGodCard checks the spell/trap row, therefore slifer is locked too
      if (IsCardLocked(gTurnZones[2][i]) == 1 || IsGodCard(gTurnZones[3][i]->id) == 1)
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_DRAGON)
        LockCard(gTurnZones[1][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = DRAGON_CAPTURE_JAR;
      ActivateCardEffectText();
    }
  }
}

void PumpkingTheKingOfGhosts (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == ARMORED_ZOMBIE)
        IncrementTempStage(gTurnZones[1][i]);
      else if (gTurnZones[1][i]->id == DRAGON_ZOMBIE)
        IncrementTempStage(gTurnZones[1][i]);
      else if (gTurnZones[1][i]->id == CLOWN_ZOMBIE)
        IncrementTempStage(gTurnZones[1][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == ARMORED_ZOMBIE)
        IncrementTempStage(gTurnZones[2][i]);
      else if (gTurnZones[2][i]->id == DRAGON_ZOMBIE)
        IncrementTempStage(gTurnZones[2][i]);
      else if (gTurnZones[2][i]->id == CLOWN_ZOMBIE)
        IncrementTempStage(gTurnZones[2][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

// effect HarpieLady or CyberHarpie
void ActivateHarpieLady (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == HARPIES_PET_DRAGON)
        IncrementTempStage(gTurnZones[1][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == HARPIES_PET_DRAGON)
        IncrementTempStage(gTurnZones[2][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void HarpieLadySisters (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == HARPIES_PET_DRAGON) {
        IncrementTempStage(gTurnZones[1][i]);
        IncrementTempStage(gTurnZones[1][i]);
      }
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == HARPIES_PET_DRAGON) {
        IncrementTempStage(gTurnZones[2][i]);
        IncrementTempStage(gTurnZones[2][i]);
      }
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void MysticalElf (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == BLUE_EYES_WHITE_DRAGON)
        IncrementTempStage(gTurnZones[1][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == BLUE_EYES_WHITE_DRAGON)
        IncrementTempStage(gTurnZones[2][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

void DungeonTamer (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == DUNGEON_WORM)
        IncrementTempStage(gTurnZones[1][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == DUNGEON_WORM)
        IncrementTempStage(gTurnZones[2][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void MammothGraveyard (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id != CARD_NONE)
        DecrementTempStage(gTurnZones[2][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id != CARD_NONE)
        DecrementTempStage(gTurnZones[1][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

// effect: DarkMagicianGirl or ToonDarkMagicianGirl
void ActivateDarkMagicianGirl (void) {
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == DARK_MAGICIAN)
      IncrementTempStage(gTurnZones[1][gActiveEffect.col]);
    else if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == MAGICIAN_OF_BLACK_CHAOS)
      IncrementTempStage(gTurnZones[1][gActiveEffect.col]);
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == DARK_MAGICIAN)
      IncrementTempStage(gTurnZones[1][gActiveEffect.col]);
    else if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == MAGICIAN_OF_BLACK_CHAOS)
      IncrementTempStage(gTurnZones[1][gActiveEffect.col]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == DARK_MAGICIAN)
      IncrementTempStage(gTurnZones[2][gActiveEffect.col]);
    else if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == MAGICIAN_OF_BLACK_CHAOS)
      IncrementTempStage(gTurnZones[2][gActiveEffect.col]);
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == DARK_MAGICIAN)
      IncrementTempStage(gTurnZones[2][gActiveEffect.col]);
    else if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == MAGICIAN_OF_BLACK_CHAOS)
      IncrementTempStage(gTurnZones[2][gActiveEffect.col]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

void WodanTheResidentOfTheForest (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[1][i]))
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_PLANT)
        IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[2][i]))
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_PLANT)
        IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void SwampBattleguard (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id != CARD_NONE)
        if (gTurnZones[1][i]->id == LAVA_BATTLEGUARD)
          IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id != CARD_NONE)
        if (gTurnZones[2][i]->id == LAVA_BATTLEGUARD)
          IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void LavaBattleguard (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id != CARD_NONE)
        if (gTurnZones[1][i]->id == SWAMP_BATTLEGUARD)
          IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id != CARD_NONE)
        if (gTurnZones[2][i]->id == SWAMP_BATTLEGUARD)
          IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void MWarrior1 (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id != CARD_NONE)
        if (gTurnZones[1][i]->id == M_WARRIOR_2)
          IncrementTempStage(gTurnZones[1][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id != CARD_NONE)
        if (gTurnZones[2][i]->id == M_WARRIOR_2)
          IncrementTempStage(gTurnZones[2][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void MWarrior2 (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id != CARD_NONE)
        if (gTurnZones[1][i]->id == M_WARRIOR_1)
          IncrementTempStage(gTurnZones[1][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id != CARD_NONE)
        if (gTurnZones[2][i]->id == M_WARRIOR_1)
          IncrementTempStage(gTurnZones[2][i]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void LabyrinthTank (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id != CARD_NONE && IsCardFaceUp(gTurnZones[1][i]))
        if (gTurnZones[1][i]->id == LABYRINTH_WALL)
          IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id != CARD_NONE && IsCardFaceUp(gTurnZones[2][i]))
        if (gTurnZones[2][i]->id == LABYRINTH_WALL)
          IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

#if MOD_CARD_ANIMATIONS
/* One field boost: a stage up for monsters of one attribute, down for the
   other's. */
static void BoostField (u8 raised, u8 lowered) {
  unsigned char row;
  unsigned char i;

  for (row = 1; row <= 2; row++)
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[row][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[row][i]->id);
      if (gCardInfo.attribute == lowered)
        DecrementTempStage(gTurnZones[row][i]);
      else if (gCardInfo.attribute == raised)
        IncrementTempStage(gTurnZones[row][i]);
    }
}

static void ApplyHoshiningen (void) {
  BoostField(ATTRIBUTE_LIGHT, ATTRIBUTE_SHADOW);
}

static void ApplyWitchsApprentice (void) {
  BoostField(ATTRIBUTE_SHADOW, ATTRIBUTE_LIGHT);
}

/* Hoshiningen and Witch's Apprentice are worked out again after every move. The
   animation plays when the card is first turned face up; after that they apply
   without a word. Says FALSE where there is no animation (a link duel, the AI
   trying moves out, or animations turned off). */
static u8 AnimateFieldBoost (void (*apply) (void)) {
  struct DuelCard *targets[CARD_ANIM_TARGETS];
  struct DuelCard *card = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col];
  unsigned char row;
  unsigned char i;
  u8 count = 0;

  if (!CardAnim_Has(card->id))
    return FALSE;
  if (IsCardFaceUp(card)) {
    apply();
    return TRUE;
  }
  /* only LIGHT and SHADOW monsters change, and the animation mustn't give away
     the other player's face-down ones */
  for (row = 1; row <= 2; row++)
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      struct DuelCard *zone = gTurnZones[row][i];

      if (zone->id == CARD_NONE || (gTurnZones[row] != gFixedZones[2] && !IsCardFaceUp(zone)))
        continue;
      SetCardInfo(zone->id);
      if (gCardInfo.attribute == ATTRIBUTE_LIGHT || gCardInfo.attribute == ATTRIBUTE_SHADOW)
        targets[count++] = zone;
    }
  FlipCardFaceUp(card);
  return PlayCardAnimation(card->id, card, targets, count, apply);
}

#endif
void Hoshiningen (void) {
  unsigned char i;
  if (gActiveEffect.turnRow != 1 && gActiveEffect.turnRow != 2)
    return;
#if MOD_CARD_ANIMATIONS
  if (AnimateFieldBoost(ApplyHoshiningen))
    return;
#endif
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[1][i]->id == CARD_NONE)
      continue;
    SetCardInfo(gTurnZones[1][i]->id);
    if (gCardInfo.attribute == ATTRIBUTE_SHADOW)
      DecrementTempStage(gTurnZones[1][i]);
    else if (gCardInfo.attribute == ATTRIBUTE_LIGHT)
      IncrementTempStage(gTurnZones[1][i]);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[2][i]->id == CARD_NONE)
      continue;
    SetCardInfo(gTurnZones[2][i]->id);
    if (gCardInfo.attribute == ATTRIBUTE_SHADOW)
      DecrementTempStage(gTurnZones[2][i]);
    else if (gCardInfo.attribute == ATTRIBUTE_LIGHT)
      IncrementTempStage(gTurnZones[2][i]);
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
    ActivateCardEffectText();
  }
}

void WitchsApprentice (void) {
  unsigned char i;
  if (gActiveEffect.turnRow != 1 && gActiveEffect.turnRow != 2)
    return;
#if MOD_CARD_ANIMATIONS
  if (AnimateFieldBoost(ApplyWitchsApprentice))
    return;
#endif
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[1][i]->id == CARD_NONE)
      continue;
    SetCardInfo(gTurnZones[1][i]->id);
    if (gCardInfo.attribute == ATTRIBUTE_SHADOW)
      IncrementTempStage(gTurnZones[1][i]);
    else if (gCardInfo.attribute == ATTRIBUTE_LIGHT)
      DecrementTempStage(gTurnZones[1][i]);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[2][i]->id == CARD_NONE)
      continue;
    SetCardInfo(gTurnZones[2][i]->id);
    if (gCardInfo.attribute == ATTRIBUTE_SHADOW)
      IncrementTempStage(gTurnZones[2][i]);
    else if (gCardInfo.attribute == ATTRIBUTE_LIGHT)
      DecrementTempStage(gTurnZones[2][i]);
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
    ActivateCardEffectText();
  }
}

void InsectQueen (void) {
  unsigned char i;
  if (gActiveEffect.turnRow != 1 && gActiveEffect.turnRow != 2)
    return;
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[1][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[1][i]))
      continue;
    SetCardInfo(gTurnZones[1][i]->id);
    if (gCardInfo.type == TYPE_INSECT)
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[2][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[2][i]))
      continue;
    SetCardInfo(gTurnZones[2][i]->id);
    if (gCardInfo.type == TYPE_INSECT)
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
    ActivateCardEffectText();
  }
}

// power up for each face-up dragon on opponent field/gy
void BusterBlader (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[2][i]))
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_DRAGON)
        IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    SetCardInfo(gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard);
    if (gCardInfo.type == TYPE_DRAGON)
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[1][i]))
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_DRAGON)
        IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    SetCardInfo(gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard);
    if (gCardInfo.type == TYPE_DRAGON)
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

// power up for each face-up dragon on own field
void MasterOfDragonSoldier (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[1][i]))
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_DRAGON)
        IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
      if (gTurnZones[2][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[2][i]))
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_DRAGON)
        IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

// effect: necross? nyan nyan?
void ActivateThunderNyanNyanDestroySelf (void) {
  if (gActiveEffect.turnRow == 1) {
    ClearZoneAndSendMonToGraveyard(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col], INACTIVE_DUELIST);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    ClearZoneAndSendMonToGraveyard(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col], ACTIVE_DUELIST);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

void MessengerOfPeace_LockMonsters (void) {
  unsigned char i;
  if (gActiveEffect.turnRow && gActiveEffect.turnRow != 3)
    return;
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[1][i]->id == CARD_NONE)
      continue;
    gStatMod.card = gTurnZones[1][i]->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(gTurnZones[1][i]);
    SetFinalStat(&gStatMod);
    if (gCardInfo.atk >= 1500)
      LockCard(gTurnZones[1][i]);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[2][i]->id == CARD_NONE)
      continue;
    gStatMod.card = gTurnZones[2][i]->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(gTurnZones[2][i]);
    SetFinalStat(&gStatMod);
    if (gCardInfo.atk >= 1500)
      LockCard(gTurnZones[2][i]);
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
    ActivateCardEffectText();
  }
}

void LavaGolem_Summon (void) {
  u32 i;
  unsigned char j, zone;
  if (gActiveEffect.turnRow != 4)
    return;
  for (i = 0, j = 0; j < 5 && i < 2; j++) {
    u16 cardId = gTurnZones[1][j]->id;
    if (cardId != CARD_NONE && IsGodCard(cardId) != 1 && cardId != LAVA_GOLEM) {
      ClearZoneAndSendMonToGraveyard(gTurnZones[1][j], INACTIVE_DUELIST);
      i++;
    }
  }
  zone = FirstEmptyZoneInRow(gTurnZones[1]);
  CopyCard(gTurnZones[1][zone], gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  ClearZone(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  FlipCardFaceUp(gTurnZones[1][zone]);
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void DarkJeroid (void) {
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    DecrementTempStage(gTurnZones[2][(unsigned char)HighestAtkMonInRow(gTurnZones[2])]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    DecrementTempStage(gTurnZones[1][(unsigned char)HighestAtkMonInRow(gTurnZones[1])]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

void BladeKnight (void) {
  if (gActiveEffect.turnRow == 1) {
    if (NumEmptyZonesInRow(gTurnHands[INACTIVE_DUELIST]) < 4)
      return;
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) < 4)
      return;
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

void DarkPaladin (void) {
  unsigned char i;
  if (gActiveEffect.turnRow != 1 && gActiveEffect.turnRow != 2)
    return;
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    SetCardInfo(gTurnZones[1][i]->id);
    if (gCardInfo.type == TYPE_DRAGON)
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    SetCardInfo(gTurnZones[2][i]->id);
    if (gCardInfo.type == TYPE_DRAGON)
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  }
  SetCardInfo(gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard);
  if (gCardInfo.type == TYPE_DRAGON)
    IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  SetCardInfo(gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard);
  if (gCardInfo.type == TYPE_DRAGON)
    IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void TheWingedDragonOfRaPhoenixMode_Resurrect (void) {
  unsigned char emptyZone;
  if (gActiveEffect.turnRow == 7) {
    if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard != THE_WINGED_DRAGON_OF_RA_PHOENIX_MODE)
      return;
    if (!NumEmptyZonesInRow(gTurnZones[1]))
      return;
    GetGraveCardAndClearGrave(INACTIVE_DUELIST);
    emptyZone = FirstEmptyZoneInRow(gTurnZones[1]);
    gTurnZones[1][emptyZone]->id = THE_WINGED_DRAGON_OF_RA_BATTLE_MODE;
    gTurnZones[1][emptyZone]->isLocked = FALSE;
    gTurnZones[1][emptyZone]->isDefending = FALSE;
    gTurnZones[1][emptyZone]->reservedFlag2 = FALSE;
    gTurnZones[1][emptyZone]->specialSummon = 2;
    gTurnZones[1][emptyZone]->willChangeSides = FALSE;
    FlipCardFaceDown(gTurnZones[1][emptyZone]);
    ResetPermStage(gTurnZones[1][emptyZone]);
    ResetTempStage(gTurnZones[1][emptyZone]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 6) {
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard != THE_WINGED_DRAGON_OF_RA_PHOENIX_MODE)
      return;
    if (!NumEmptyZonesInRow(gTurnZones[2]))
      return;
    GetGraveCardAndClearGrave(ACTIVE_DUELIST);
    emptyZone = FirstEmptyZoneInRow(gTurnZones[2]);
    gTurnZones[2][emptyZone]->id = THE_WINGED_DRAGON_OF_RA_BATTLE_MODE;
    gTurnZones[2][emptyZone]->isLocked = FALSE;
    gTurnZones[2][emptyZone]->isDefending = FALSE;
    gTurnZones[2][emptyZone]->reservedFlag2 = FALSE;
    gTurnZones[2][emptyZone]->specialSummon = 2;
    gTurnZones[2][emptyZone]->willChangeSides = FALSE;
    FlipCardFaceDown(gTurnZones[2][emptyZone]);
    ResetPermStage(gTurnZones[2][emptyZone]);
    ResetTempStage(gTurnZones[2][emptyZone]);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

void MachineKing (void) {
  unsigned char i;
  if (gActiveEffect.turnRow != 1 && gActiveEffect.turnRow != 2)
    return;
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[1][i]->id == CARD_NONE)
      continue;
    SetCardInfo(gTurnZones[1][i]->id);
    if (gCardInfo.type == TYPE_MACHINE)
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[2][i]->id == CARD_NONE)
      continue;
    SetCardInfo(gTurnZones[2][i]->id);
    if (gCardInfo.type == TYPE_MACHINE)
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
    ActivateCardEffectText();
  }
}

void PerfectMachineKing (void) {
  unsigned char i;
  if (gActiveEffect.turnRow != 1 && gActiveEffect.turnRow != 2)
    return;
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[1][i]->id == CARD_NONE)
      continue;
    SetCardInfo(gTurnZones[1][i]->id);
    if (gCardInfo.type == TYPE_MACHINE) {
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[2][i]->id == CARD_NONE)
      continue;
    SetCardInfo(gTurnZones[2][i]->id);
    if (gCardInfo.type == TYPE_MACHINE) {
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
      IncrementTempStage(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
    }
  }
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
    ActivateCardEffectText();
  }
}

void CommandAngel (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_FAIRY) {
        IncrementTempStage(gTurnZones[1][i]);
      }
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_FAIRY) {
        IncrementTempStage(gTurnZones[2][i]);
      }
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void NightmarePenguin (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    FlipCardFaceUp(gTurnZones[1][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_SEA_DRAGON || gCardInfo.type == TYPE_REPTILE ||
        gCardInfo.type == TYPE_AQUA || gCardInfo.type == TYPE_FISH)
        {
          IncrementTempStage(gTurnZones[1][i]);
        }

    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    FlipCardFaceUp(gTurnZones[2][gActiveEffect.col]);
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_SEA_DRAGON || gCardInfo.type == TYPE_REPTILE ||
        gCardInfo.type == TYPE_AQUA || gCardInfo.type == TYPE_FISH)
        {
          IncrementTempStage(gTurnZones[2][i]);
        }

    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]->id;
      ActivateCardEffectText();
    }
  }
}

void DarkFlareKnight (void) {
  struct DuelCard* zone;
  u16 graveyard;
  if (gActiveEffect.turnRow == 7) {
    graveyard = gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard;
    if (graveyard != DARK_FLARE_KNIGHT)
      return;
    if (NumEmptyZonesInRow(gTurnZones[1]) > 0) {
      GetGraveCardAndClearGrave(INACTIVE_DUELIST);
      zone = gTurnZones[1][(unsigned char)FirstEmptyZoneInRow(gTurnZones[1])];
      zone->id = MIRAGE_KNIGHT;
      ResetPermStage(zone);
      ResetTempStage(zone);
      zone->specialSummon = 0;
      UnlockCard(zone);
      zone->isDefending = FALSE;
      zone->reservedFlag2 = FALSE;
      zone->reservedFlag3 = FALSE;
      FlipCardFaceUp(zone);
      zone->willChangeSides = FALSE;
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = graveyard;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 6) {
    graveyard = gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard;
    if (graveyard != DARK_FLARE_KNIGHT)
      return;
    if (NumEmptyZonesInRow(gTurnZones[2]) > 0) {
      GetGraveCardAndClearGrave(ACTIVE_DUELIST);
      zone = gTurnZones[2][(unsigned char)FirstEmptyZoneInRow(gTurnZones[2])];
      zone->id = MIRAGE_KNIGHT;
      ResetPermStage(zone);
      ResetTempStage(zone);
      zone->specialSummon = 0;
      UnlockCard(zone);
      zone->isDefending = FALSE;
      zone->reservedFlag2 = FALSE;
      zone->reservedFlag3 = FALSE;
      FlipCardFaceUp(zone);
      zone->willChangeSides = FALSE;
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = graveyard;
      ActivateCardEffectText();
    }
  }
}

void ExodiaNecross_DestroySelf (void) {
  if (gActiveEffect.turnRow == 1) {
    if (!GetExodiaFlag(gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard))
      ClearZoneAndSendMonToGraveyard(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col], INACTIVE_DUELIST);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    if (!GetExodiaFlag(gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard))
      ClearZoneAndSendMonToGraveyard(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col], ACTIVE_DUELIST);
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

void EffectSpiritMessage_DestroySelf (void) {
  unsigned char i;
  struct DuelCard* zone;
  if (gActiveEffect.turnRow == 0) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      u16 id;
      zone = gTurnZones[0][i];
      id = zone->id;
      if (id != CARD_NONE && GetFINAL_Flag(id) & (FLAG_I | FLAG_N | FLAG_A | FLAG_L))
        ClearZoneAndSendMonToGraveyard(zone, INACTIVE_DUELIST);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
  else if (gActiveEffect.turnRow == 3) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      zone = gTurnZones[3][i];
      if (zone->id != CARD_NONE && GetFINAL_Flag(zone->id) & (FLAG_I | FLAG_N | FLAG_A | FLAG_L))
        ClearZoneAndSendMonToGraveyard(zone, ACTIVE_DUELIST);
    }
    if (!gHideEffectText) {
      gCardEffectTextData.cardId = gActiveEffect.cardId;
      ActivateCardEffectText();
    }
  }
}

void TryActivatingPermanentEffects (void) {
  gActiveEffect.turn = WhoseTurn();
  if (SHOW_SCANNER) {
    HideBoardCursorOam();
    InitializeSweepingCursorGfx();
  }
  ResetTempStagesForAllCards();
  if (!gHideEffectText)
    UpdateDuelGfxExceptField();
  CheckBoardForPermanentEffects();
  if (SHOW_SCANNER)
    HideSweepingCursorAndRestoreBoardCursor();
}

// static void CheckBoardForPermanentEffects__Replacement (void) {
//   unsigned char i;

//   gActiveEffect.turnRow = 4;
//   for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
//     gActiveEffect.col = i;
//     gActiveEffect.cardId = gTurnHands[ACTIVE_DUELIST][gActiveEffect.col]->id;
//     if (CheckPermanentEffectActivation() == 1) {
//       StopSongByNumber(0x177);
//       TryActivatingPermanentEffect();
//       if (!gHideEffectText)
//         PlayMusic(MUSIC_375);
//     }
//     if (IsDuelOver() == 1) {
//       StopSongByNumber(0x177);
//       return;
//     }
//   }

//   gActiveEffect.turnRow = 5;
//   for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
//     gActiveEffect.col = i;
//     gActiveEffect.cardId = gTurnHands[INACTIVE_DUELIST][gActiveEffect.col]->id;
//     if (CheckPermanentEffectActivation() == 1) {
//       StopSongByNumber(0x177);
//       TryActivatingPermanentEffect();
//       if (!gHideEffectText)
//         PlayMusic(MUSIC_375);
//     }
//     if (IsDuelOver() == 1) {
//       StopSongByNumber(0x177);
//       return;
//     }
//   }
//   if (!gHideEffectText)
//     PlayMusic(MUSIC_375);

//   gActiveEffect.turnRow = 6;
//   gActiveEffect.col = 0;
//   gActiveEffect.cardId = gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard;
//   if (CheckPermanentEffectActivation() == 1) {
//     StopSongByNumber(0x177);
//     TryActivatingPermanentEffect();
//     if (!gHideEffectText)
//       PlayMusic(MUSIC_375);
//   }
//   if (IsDuelOver() == 1) {
//     StopSongByNumber(0x177);
//     return;
//   }

//   gActiveEffect.turnRow = 7;
//   gActiveEffect.col = 0;
//   gActiveEffect.cardId = gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard;
//   if (CheckPermanentEffectActivation() == 1) {
//     StopSongByNumber(0x177);
//     TryActivatingPermanentEffect();
//     PlayMusic(MUSIC_375);
//   }
//   if (IsDuelOver() == 1) {
//     StopSongByNumber(0x177);
//     return;
//   }

//   gActiveEffect.turnRow = 2;
//   for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
//     gActiveEffect.col = i;
//     gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
//     if (CheckPermanentEffectActivation() == 1) {
//       StopSongByNumber(0x177);
//       TryActivatingPermanentEffect();
//       if (!gHideEffectText)
//         PlayMusic(MUSIC_375);
//     }
//     if (IsDuelOver() == 1) {
//       StopSongByNumber(0x177);
//       return;
//     }
//   }

//   gActiveEffect.turnRow = 1;
//   for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
//     gActiveEffect.col = i;
//     gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
//     if (CheckPermanentEffectActivation() == 1) {
//       StopSongByNumber(0x177);
//       TryActivatingPermanentEffect();
//       if (!gHideEffectText)
//         PlayMusic(MUSIC_375);
//     }
//     if (IsDuelOver() == 1) {
//       StopSongByNumber(0x177);
//       return;
//     }
//   }

//   gActiveEffect.turnRow = 3;
//   for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
//     gActiveEffect.col = i;
//     gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
//     if (CheckPermanentEffectActivation() == 1) {
//       StopSongByNumber(0x177);
//       TryActivatingPermanentEffect();
//       if (!gHideEffectText)
//         PlayMusic(MUSIC_375);
//     }
//     if (IsDuelOver() == 1) {
//       StopSongByNumber(0x177);
//       return;
//     }
//   }

//   gActiveEffect.turnRow = 0;
//   for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
//     gActiveEffect.col = i;
//     gActiveEffect.cardId = gTurnZones[gActiveEffect.turnRow][i]->id;
//     if (CheckPermanentEffectActivation() == 1) {
//       StopSongByNumber(0x177);
//       TryActivatingPermanentEffect();
//       if (!gHideEffectText)
//         PlayMusic(MUSIC_375);
//     }
//     if (IsDuelOver() == 1) {
//       StopSongByNumber(0x177);
//       return;
//     }
//   }
//   StopSongByNumber(0x177);
// }

// LYN_REPLACEMENT(TryActivatingPermanentEffects)
// void TryActivatingPermanentEffects__Replacement (void) {
//   gActiveEffect.turn = WhoseTurn();
//   if (!gHideEffectText && !gRuntimeConfig.turn_off_visual_scanner) {
//     HideBoardCursorOam();
//     InitializeSweepingCursorGfx();
//   }
//   ResetTempStagesForAllCards();
//   if (!gHideEffectText)
//     UpdateDuelGfxExceptField();
//   if (gRuntimeConfig.turn_off_visual_scanner)
//     CheckBoardForPermanentEffects__Replacement();
//   else
//     CheckBoardForPermanentEffects();
//   if (!gHideEffectText)
//     HideSweepingCursorAndRestoreBoardCursor();
// }

static void TryActivatingPermanentEffect (void) {
  ResetCardEffectTextData();
  SetCardEffectTextType(8);
  SetCardInfo(gActiveEffect.cardId);
  sPermanentEffects[gCardInfo.permanentEffectId]();
}

void ActivateNoPermanentEffect (void) {
}

void ActivateCastleOfDarkIllusions (void) {
}

void ActivateCyberHarpie (void) {
  ActivateHarpieLady();
}

void ActivateToonDarkMagicianGirl (void) {
  ActivateDarkMagicianGirl();
}

void ActivateDestinyBoard (void) {
}

void ActivateHelpoemer (void) {
}

void JamBreedingMachine_BlockSummoning (void) {
  if (gActiveEffect.turnRow != 3)
    return;
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  BlockTurnSummoning(ACTIVE_DUELIST);
  LockMonsterCardsInRow(4);
  FlipCardFaceUp(gTurnZones[gActiveEffect.turnRow][gActiveEffect.col]);
  if (!gHideEffectText) {
    gCardEffectTextData.cardId = gActiveEffect.cardId;
    ActivateCardEffectText();
  }
}

void ActivateViserDes (void) {
}

void ActivateNewdoria (void) {
}

void ActivateBerserkDragon (void) {
}

void ActivateMirageKnight (void) {
}

void ActivateVampireLord (void) {
}

void ActivateDifferentDimensionDragon (void) {
}

void ActivateSpiritMessageNDestroySelf (void) {
  EffectSpiritMessage_DestroySelf();
}

void ActivateSpiritMessageADestroySelf (void) {
  EffectSpiritMessage_DestroySelf();
}

void ActivateSpiritMessageLDestroySelf (void) {
  EffectSpiritMessage_DestroySelf();
}

void ActivateSatelliteCannon (void) {
}

void EmptyFunc_8029968 (void) {
}

void EmptyFunc_802996C (void) {
}

void EmptyFunc_8029970 (void) {
}

void EmptyFunc_8029974 (void) {
}

void EmptyFunc_8029978 (void) {
}

void EmptyFunc_802997C (void) {
}

void EmptyFunc_8029980 (void) {
}

void EmptyFunc_8029984 (void) {
}

void EmptyFunc_8029988 (void) {
}

void EmptyFunc_802998C (void) {
}

void EmptyFunc_8029990 (void) {
}

void EmptyFunc_8029994 (void) {
}

void EmptyFunc_8029998 (void) {
}

void EmptyFunc_802999C (void) {
}

void EmptyFunc_80299A0 (void) {
}

void EmptyFunc_80299A4 (void) {
}

void EmptyFunc_80299A8 (void) {
}

void EmptyFunc_80299AC (void) {
}

void EmptyFunc_80299B0 (void) {
}

void EmptyFunc_80299B4 (void) {
}

void EmptyFunc_80299B8 (void) {
}

void EmptyFunc_80299BC (void) {
}

void EmptyFunc_80299C0 (void) {
}

void EmptyFunc_80299C4 (void) {
}

void EmptyFunc_80299C8 (void) {
}

void EmptyFunc_80299CC (void) {
}

void EmptyFunc_80299D0 (void) {
}

void EmptyFunc_80299D4 (void) {
}

unsigned char ConditionJinzo (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    if (gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[1], JINZO))
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        if (gTurnZones[3][i]->id == CARD_NONE)
          continue;
        SetCardInfo(gTurnZones[3][i]->id);
        if (gCardInfo.trapEffect) {
          ret = 1;
          break;
        }
      }
  }
  else if (gActiveEffect.turnRow == 2) {
    if (gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[2], JINZO))
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        if (gTurnZones[0][i]->id == CARD_NONE)
          continue;
        SetCardInfo(gTurnZones[0][i]->id);
        if (gCardInfo.trapEffect) {
          ret = 1;
          break;
        }
      }
  }
  return ret;
}

unsigned char ConditionPumpkingTheKingOfGhosts (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == ARMORED_ZOMBIE) {
        ret = 1;
        break;
      }
      else if (gTurnZones[1][i]->id == DRAGON_ZOMBIE) {
        ret = 1;
        break;
      }
      else if (gTurnZones[1][i]->id == CLOWN_ZOMBIE) {
        ret = 1;
        break;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == ARMORED_ZOMBIE) {
        ret = 1;
        break;
      }
      else if (gTurnZones[2][i]->id == DRAGON_ZOMBIE) {
        ret = 1;
        break;
      }
      else if (gTurnZones[2][i]->id == CLOWN_ZOMBIE) {
        ret = 1;
        break;
      }
    }
  }
  return ret;
}

unsigned char ConditionWodanTheResidentOfTheForest (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[1][i]))
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_PLANT) {
        ret = 1;
        break;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[2][i]))
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_PLANT) {
        ret = 1;
        break;
      }
    }
  }
  return ret;
}

unsigned char ConditionSwampBattleguard (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      if (gTurnZones[1][i]->id == LAVA_BATTLEGUARD) {
        ret = 1;
        break;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE)
        continue;
      if (gTurnZones[2][i]->id == LAVA_BATTLEGUARD) {
        ret = 1;
        break;
      }
    }
  }
  return ret;
}

unsigned char ConditionLavaBattleguard (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      if (gTurnZones[1][i]->id == SWAMP_BATTLEGUARD) {
        ret = 1;
        break;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE)
        continue;
      if (gTurnZones[2][i]->id == SWAMP_BATTLEGUARD) {
        ret = 1;
        break;
      }
    }
  }
  return ret;
}

unsigned char ConditionMWarrior1 (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      if (gTurnZones[1][i]->id == M_WARRIOR_2) {
        ret = 1;
        break;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE)
        continue;
      if (gTurnZones[2][i]->id == M_WARRIOR_2) {
        ret = 1;
        break;
      }
    }
  }
  return ret;
}

unsigned char ConditionMWarrior2 (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      if (gTurnZones[1][i]->id == M_WARRIOR_1) {
        ret = 1;
        break;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE)
        continue;
      if (gTurnZones[2][i]->id == M_WARRIOR_1) {
        ret = 1;
        break;
      }
    }
  }
  return ret;
}

unsigned char ConditionLabyrinthTank (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[1][i]))
        continue;
      if (gTurnZones[1][i]->id == LABYRINTH_WALL) {
        ret = 1;
        break;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[2][i]))
        continue;
      if (gTurnZones[2][i]->id == LABYRINTH_WALL) {
        ret = 1;
        break;
      }
    }
  }
  return ret;
}

// condition: WitchsApprentice or Hoshiningen
unsigned char CheckHoshiningenLightOrShadowMonsterPresent (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1 || gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.attribute == ATTRIBUTE_SHADOW) {
        ret = 1;
        break;
      }
      if (gCardInfo.attribute == ATTRIBUTE_LIGHT) {
        ret = 1;
        break;
      }
    }
    if (!ret) {
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        if (gTurnZones[2][i]->id == CARD_NONE)
          continue;
        SetCardInfo(gTurnZones[2][i]->id);
        if (gCardInfo.attribute == ATTRIBUTE_SHADOW) {
          ret = 1;
          break;
        }
        if (gCardInfo.attribute == ATTRIBUTE_LIGHT) {
          ret = 1;
          break;
        }
      }
    }
  }
  return ret;
}

// condition: WitchsApprentice or Hoshiningen
unsigned char CheckWitchsApprenticeLightOrShadowMonsterPresent (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1 || gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.attribute == ATTRIBUTE_SHADOW) {
        ret = 1;
        break;
      }
      if (gCardInfo.attribute == ATTRIBUTE_LIGHT) {
        ret = 1;
        break;
      }
    }
    if (!ret) {
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        if (gTurnZones[2][i]->id == CARD_NONE)
          continue;
        SetCardInfo(gTurnZones[2][i]->id);
        if (gCardInfo.attribute == ATTRIBUTE_SHADOW) {
          ret = 1;
          break;
        }
        if (gCardInfo.attribute == ATTRIBUTE_LIGHT) {
          ret = 1;
          break;
        }
      }
    }
  }
  return ret;
}

unsigned char ConditionBusterBlader (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[2][i]))
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_DRAGON) {
        ret = 1;
        break;
      }
    }
    if (!ret) {
      SetCardInfo(gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard);
      if (gCardInfo.type == TYPE_DRAGON)
        ret = 1;
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE || !IsCardFaceUp(gTurnZones[1][i]))
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_DRAGON) {
        ret = 1;
        break;
      }
    }
    if (!ret) {
      SetCardInfo(gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard);
      if (gCardInfo.type == TYPE_DRAGON)
        ret = 1;
    }
  }
  return ret;
}

unsigned char ConditionThunderNyanNyan (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.attribute != ATTRIBUTE_LIGHT) {
        ret = 1;
        break;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.attribute != ATTRIBUTE_LIGHT) {
        ret = 1;
        break;
      }
    }
  }
  return ret;
}

unsigned char ConditionMessengerOfPeace_LockMonsters (void) {
  u32 ret = 0;
  unsigned char i;
  if (gActiveEffect.turnRow == 0) {
    if (gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[0], gActiveEffect.cardId)) {
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        if (gTurnZones[1][i]->id == CARD_NONE || IsCardLocked(gTurnZones[1][i]) == 1)
          continue;
        gStatMod.card = gTurnZones[1][i]->id;
        gStatMod.field = gDuel.field;
        gStatMod.stage = GetFinalStage(gTurnZones[1][i]);
        SetFinalStat(&gStatMod);
        if (gCardInfo.atk >= 1500) {
          ret = 1;
          break;
        }
      }
      if (!ret) {
        for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
          if (gTurnZones[2][i]->id == CARD_NONE || IsCardLocked(gTurnZones[2][i]) == 1)
            continue;
          gStatMod.card = gTurnZones[2][i]->id;
          gStatMod.field = gDuel.field;
          gStatMod.stage = GetFinalStage(gTurnZones[2][i]);
          SetFinalStat(&gStatMod);
          if (gCardInfo.atk >= 1500) {
            ret = 1;
            break;
          }
        }
      }
    }
  }
  else if (gActiveEffect.turnRow == 3) {
    if (gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[3], gActiveEffect.cardId)) {
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        if (gTurnZones[1][i]->id == CARD_NONE || IsCardLocked(gTurnZones[1][i]) == 1)
          continue;
        gStatMod.card = gTurnZones[1][i]->id;
        gStatMod.field = gDuel.field;
        gStatMod.stage = GetFinalStage(gTurnZones[1][i]);
        SetFinalStat(&gStatMod);
        if (gCardInfo.atk >= 1500) {
          ret = 1;
          break;
        }
      }
      if (!ret) {
        for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
          if (gTurnZones[2][i]->id == CARD_NONE || IsCardLocked(gTurnZones[2][i]) == 1)
            continue;
          gStatMod.card = gTurnZones[2][i]->id;
          gStatMod.field = gDuel.field;
          gStatMod.stage = GetFinalStage(gTurnZones[2][i]);
          SetFinalStat(&gStatMod);
          if (gCardInfo.atk >= 1500) {
            ret = 1;
            break;
          }
        }
      }
    }
  }
  return ret;
}

// MasterOfDragonSoldier should only power up for each dragon on the own field, not graveyards or opponent field.
// But then again, MasterOfDragonSoldier effect always triggers since it itself is a dragon, so the rest of the condition is irrelevant.
// With that said, not sure if this is actually the Condition fn, or if its unused.
unsigned char ConditionMasterOfDragonSoldier (void) {
  u32 count;
  unsigned char i;
  if (gActiveEffect.turnRow != 1 && gActiveEffect.turnRow != 2)
    return 0;
  count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    SetCardInfo(gTurnZones[1][i]->id);
    if (gCardInfo.type == TYPE_DRAGON)
      count++;
  }
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    SetCardInfo(gTurnZones[2][i]->id);
    if (gCardInfo.type == TYPE_DRAGON)
      count++;
  }
  SetCardInfo(gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard);
  if (gCardInfo.type == TYPE_DRAGON)
    count++;
  SetCardInfo(gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard);
  if (gCardInfo.type == TYPE_DRAGON)
    count++;
  if (!count)
    return 0;
  return 1;
}

unsigned char ConditionTheWingedDragonOfRaPhoenixMode_Resurrect (void) {
  if (gActiveEffect.turnRow == 7) {
    if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard != THE_WINGED_DRAGON_OF_RA_PHOENIX_MODE)
      return 0;
    if (NumEmptyZonesInRow(gTurnZones[1]))
      return 1;
  }
  else if (gActiveEffect.turnRow == 6) {
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard != THE_WINGED_DRAGON_OF_RA_PHOENIX_MODE)
      return 0;
    if (NumEmptyZonesInRow(gTurnZones[2]))
      return 1;
  }
  return 0;
}

unsigned char ConditionCommandAngel (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_FAIRY) {
        return 1;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_FAIRY) {
        return 1;
      }
    }
  }
  return 0;
}

unsigned char ConditionNightmarePenguin (void) {
  unsigned char i;
  if (gActiveEffect.turnRow == 1) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[1][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[1][i]->id);
      if (gCardInfo.type == TYPE_SEA_DRAGON || gCardInfo.type == TYPE_REPTILE ||
          gCardInfo.type == TYPE_AQUA || gCardInfo.type == TYPE_FISH) {
        return 1;
      }
    }
  }
  else if (gActiveEffect.turnRow == 2) {
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      if (gTurnZones[2][i]->id == CARD_NONE)
        continue;
      SetCardInfo(gTurnZones[2][i]->id);
      if (gCardInfo.type == TYPE_SEA_DRAGON || gCardInfo.type == TYPE_REPTILE ||
          gCardInfo.type == TYPE_AQUA || gCardInfo.type == TYPE_FISH) {
        return 1;
      }
    }
  }
  return 0;
}

// Check whether to activate a permanent effect
unsigned CheckPermanentEffectActivation (void) {
  SetCardInfo(gActiveEffect.cardId);
  return gPermanentEffectRetHandlersB[gCardInfo.permanentEffectId]();
}

unsigned char CheckNoPermanentEffect (void) {
  return 0;
}

/* --Bug--
   Intended behavior:
   Slifer's effect is not supposed to activate if the player doesn't have any cards in hand.
   However, because cardId is uninitialzed, instead of checking for
   CARD_NONE, NumCardMatchesInRow checks for whatever value is in register r1 at the time.
   There is no power boost if no cards are in hand, it's just that
   the permanent effect wouldn't trigger and therefore Slifer would remain
   face down if it was already face down.
   The fix would be to pass in CARD_NONE (i.e 0) to NumCardMatchesInRow.
*/
unsigned char ConditionSliferTheSkyDragon (void) {
  u32 ret = 0;
  u16 cardId; // UB, uninitialzed variable is used
  // NOTE: it could also be the case that NumCardMatchesInRow
  // was implicitly declared and called with only 1 argument
  // but best to keep the UB local to this function
  if (gActiveEffect.turnRow == 1) {
    if (NumCardMatchesInRow(gTurnHands[INACTIVE_DUELIST], cardId) < MAX_ZONES_IN_ROW)
      ret = 1;
  }
  else if (gActiveEffect.turnRow == 2)
    if (NumCardMatchesInRow(gTurnHands[ACTIVE_DUELIST], cardId) < MAX_ZONES_IN_ROW)
      ret = 1;
  return ret;
}

unsigned char ConditionDragonCaptureJar (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 0) {
    if (gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[0], DRAGON_CAPTURE_JAR)) {
      unsigned char i;
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        if (IsCardLocked(gTurnZones[2][i]) == 1)
          continue;
        SetCardInfo(gTurnZones[2][i]->id);
        if (gCardInfo.type == TYPE_DRAGON) {
          ret = 1;
          break;
        }
      }
    }
  }
  return ret;
}

unsigned char CheckCastleOfDarkIllusions (void) {
  return 0;
}

// condition: HarpieLady, CyberHarpie, or HarpieLadySisters
unsigned char CheckHarpieLadyHarpyPetDragonPresent (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1 && NumCardMatchesInRow(gTurnZones[1], HARPIES_PET_DRAGON) > 0)
    ret = 1;
  if (gActiveEffect.turnRow == 2 && NumCardMatchesInRow(gTurnZones[2], HARPIES_PET_DRAGON) > 0)
    ret = 1;
  return ret;
}

// condition: HarpieLady, CyberHarpie, or HarpieLadySisters
unsigned char CheckHarpieLadySistersHarpyPetDragonPresent (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1 && NumCardMatchesInRow(gTurnZones[1], HARPIES_PET_DRAGON) > 0)
    ret = 1;
  if (gActiveEffect.turnRow == 2 && NumCardMatchesInRow(gTurnZones[2], HARPIES_PET_DRAGON) > 0)
    ret = 1;
  return ret;
}

// condition: HarpieLady, CyberHarpie, or HarpieLadySisters
unsigned char CheckCyberHarpieHarpyPetDragonPresent (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1 && NumCardMatchesInRow(gTurnZones[1], HARPIES_PET_DRAGON) > 0)
    ret = 1;
  if (gActiveEffect.turnRow == 2 && NumCardMatchesInRow(gTurnZones[2], HARPIES_PET_DRAGON) > 0)
    ret = 1;
  return ret;
}

unsigned char ConditionMysticalElf (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1) {
    if (NumCardMatchesInRow(gTurnZones[1], BLUE_EYES_WHITE_DRAGON) > 0)
      ret = 1;
  }
  else if (gActiveEffect.turnRow == 2)
    if (NumCardMatchesInRow(gTurnZones[2], BLUE_EYES_WHITE_DRAGON) > 0)
      ret = 1;
  return ret;
}

unsigned char ConditionMonsterTamer (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1) {
    if (NumCardMatchesInRow(gTurnZones[1], DUNGEON_WORM) > 0)
      ret = 1;
  }
  if (gActiveEffect.turnRow == 2)
    if (NumCardMatchesInRow(gTurnZones[2], DUNGEON_WORM) > 0)
      ret = 1;
  return ret;
}

unsigned char CheckMammothGraveyardOpponentMonsterPresent (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1) {
    if (NumEmptyZonesInRow(gTurnZones[2]) < MAX_ZONES_IN_ROW)
      ret = 1;
  }
  else if (gActiveEffect.turnRow == 2)
    if (NumEmptyZonesInRow(gTurnZones[1]) < MAX_ZONES_IN_ROW)
      ret = 1;
  return ret;
}

// condition: DarkMagicianGirl or ToonDarkMagicianGirl
unsigned char CheckDarkMagicianGirlGraveyardMagicianPresent (void) {
  u32 ret = 0;
  if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == DARK_MAGICIAN ||
    gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == MAGICIAN_OF_BLACK_CHAOS)
    ret = 1;
  else if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == DARK_MAGICIAN ||
    gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == MAGICIAN_OF_BLACK_CHAOS)
    ret = 1;
  return ret;
}

// condition: DarkMagicianGirl or ToonDarkMagicianGirl
unsigned char CheckToonDarkMagicianGirlGraveyardMagicianPresent (void) {
  u32 ret = 0;
  if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == DARK_MAGICIAN ||
    gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == MAGICIAN_OF_BLACK_CHAOS)
    ret = 1;
  else if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == DARK_MAGICIAN ||
    gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == MAGICIAN_OF_BLACK_CHAOS)
    ret = 1;
  return ret;
}

unsigned char CheckInsectQueenOnMonsterRow (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1 || gActiveEffect.turnRow == 2)
    ret = 1;
  return ret;
}

unsigned char CheckMasterOfDragonSoldierOnMonsterRow (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1)
    ret = 1;
  else if (gActiveEffect.turnRow == 2)
    ret = 1;
  return ret;
}

unsigned char CheckDestinyBoard (void) {
  return 0;
}

unsigned char CheckHelpoemer (void) {
  return 0;
}

unsigned char ConditionLavaGolem_Summon (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 4) {
    unsigned char i;
    u32 count = 0;
    for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
      u16 cardId = gTurnZones[1][i]->id;
      if (cardId != CARD_NONE && IsGodCard(cardId) != 1 && cardId != LAVA_GOLEM)
        count++;
    }
    if (count > 1)
      ret = 1;
  }
  return ret;
}

unsigned char CheckDarkJeroidOpponentMonsterPresent (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1) {
    if (NumEmptyZonesInRow(gTurnZones[2]) < MAX_ZONES_IN_ROW)
      ret = 1;
  }
  else if (gActiveEffect.turnRow == 2)
    if (NumEmptyZonesInRow(gTurnZones[1]) < MAX_ZONES_IN_ROW)
      ret = 1;
  return ret;
}

unsigned char CheckBladeKnightOpponentHandMostlyEmpty (void) {
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND)) {
    if (gActiveEffect.turnRow == 2) {
      if (ExpandedHand_Count(ExpandedHand_FixedDuelistForHandRow(gTurnHands[ACTIVE_DUELIST])) <= 1)
        return 1;
    }
    else if (gActiveEffect.turnRow == 1)
      if (ExpandedHand_Count(ExpandedHand_FixedDuelistForHandRow(gTurnHands[INACTIVE_DUELIST])) <= 1)
        return 1;
    return 0;
  }
#endif
  if (gActiveEffect.turnRow == 2) {
    if (NumEmptyZonesInRow(gTurnHands[ACTIVE_DUELIST]) > 3)
      return 1;
  }
  else if (gActiveEffect.turnRow == 1)
    if (NumEmptyZonesInRow(gTurnHands[INACTIVE_DUELIST]) > 3)
      return 1;
  return 0;
}

unsigned char ConditionJamBreedingMachine_BlockSummoning (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 3) {
    if (gActiveEffect.col == GetFirstCardMatchZoneId(gTurnZones[3], JAM_BREEDING_MACHINE)) {
      unsigned char i;
      for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
        struct DuelCard* zone = gTurnZones[4][i];
        if (zone->id != CARD_NONE && GetTypeGroup(zone->id) == TYPE_GROUP_MONSTER && IsCardLocked(zone) != 1) {
          ret = 1;
          break;
        }
      }
    }
  }
  return ret;
}

unsigned char CheckViserDes (void) {
  return 0;
}

unsigned char CheckNewdoria (void) {
  return 0;
}

unsigned char CheckMachineKingOnMonsterRow (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1 || gActiveEffect.turnRow == 2)
    ret = 1;
  return ret;
}

unsigned char CheckPerfectMachineKingOnMonsterRow (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 1 || gActiveEffect.turnRow == 2)
    ret = 1;
  return ret;
}

unsigned char CheckBerserkDragon (void) {
  return 0;
}

unsigned char CheckMirageKnight (void) {
  return 0;
}

unsigned char ConditionDarkFlareKnight (void) {
  u32 ret = 0;
  if (gActiveEffect.turnRow == 7) {
    if (gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard == DARK_FLARE_KNIGHT && NumEmptyZonesInRow(gTurnZones[1]) > 0)
      return 1;
  }
  else if (gActiveEffect.turnRow == 6)
    if (gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard == DARK_FLARE_KNIGHT && NumEmptyZonesInRow(gTurnZones[2]) > 0)
      return 1;
  return 0;
}

unsigned char CheckVampireLord (void) {
  return 0;
}

unsigned char CheckDifferentDimensionDragon (void) {
  return 0;
}

unsigned char ConditionExodiaNecross_DestroySelf (void) {
  if (gActiveEffect.turnRow == 1) {
    if (!GetExodiaFlag(gTurnDuelistBattleState[INACTIVE_DUELIST]->graveyard))
      return 1;
  }
  else if (gActiveEffect.turnRow == 2 && !GetExodiaFlag(gTurnDuelistBattleState[ACTIVE_DUELIST]->graveyard))
    return 1;
  return 0;
}

unsigned char ConditionSpiritMessage1_DestroySelf (void) {
  if (gActiveEffect.turnRow == 0) {
    if (!NumCardMatchesInRow(gTurnZones[0], DESTINY_BOARD))
      return 1;
  }
  else if (gActiveEffect.turnRow == 3 && !NumCardMatchesInRow(gTurnZones[3], DESTINY_BOARD))
    return 1;
  return 0;
}

unsigned char ConditionSpiritMessage2_DestroySelf (void) {
  if (gActiveEffect.turnRow == 0) {
    if (!NumCardMatchesInRow(gTurnZones[0], DESTINY_BOARD))
      return 1;
  }
  else if (gActiveEffect.turnRow == 3 && !NumCardMatchesInRow(gTurnZones[3], DESTINY_BOARD))
    return 1;
  return 0;
}

unsigned char ConditionSpiritMessage3_DestroySelf (void) {
  if (gActiveEffect.turnRow == 0) {
    if (!NumCardMatchesInRow(gTurnZones[0], DESTINY_BOARD))
      return 1;
  }
  else if (gActiveEffect.turnRow == 3 && !NumCardMatchesInRow(gTurnZones[3], DESTINY_BOARD))
    return 1;
  return 0;
}

unsigned char ConditionSpiritMessage4_DestroySelf (void) {
  if (gActiveEffect.turnRow == 0) {
    if (!NumCardMatchesInRow(gTurnZones[0], DESTINY_BOARD))
      return 1;
  }
  else if (gActiveEffect.turnRow == 3 && !NumCardMatchesInRow(gTurnZones[3], DESTINY_BOARD))
    return 1;
  return 0;
}

unsigned char CheckSatelliteCannon (void) {
  return 0;
}

unsigned char EmptyFunc_802AA80 (void) {
  return 0;
}

unsigned char EmptyFunc_802AA84 (void) {
  return 0;
}

unsigned char EmptyFunc_802AA88 (void) {
  return 0;
}

unsigned char EmptyFunc_802AA8C (void) {
  return 0;
}

unsigned char EmptyFunc_802AA90 (void) {
  return 0;
}

unsigned char EmptyFunc_802AA94 (void) {
  return 0;
}

unsigned char EmptyFunc_802AA98 (void) {
  return 0;
}

unsigned char EmptyFunc_802AA9C (void) {
  return 0;
}

unsigned char EmptyFunc_802AAA0 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAA4 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAA8 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAAC (void) {
  return 0;
}

unsigned char EmptyFunc_802AAB0 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAB4 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAB8 (void) {
  return 0;
}

unsigned char EmptyFunc_802AABC (void) {
  return 0;
}

unsigned char EmptyFunc_802AAC0 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAC4 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAC8 (void) {
  return 0;
}

unsigned char EmptyFunc_802AACC (void) {
  return 0;
}

unsigned char EmptyFunc_802AAD0 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAD4 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAD8 (void) {
  return 0;
}

unsigned char EmptyFunc_802AADC (void) {
  return 0;
}

unsigned char EmptyFunc_802AAE0 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAE4 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAE8 (void) {
  return 0;
}

unsigned char EmptyFunc_802AAEC (void) {
  return 0;
}
