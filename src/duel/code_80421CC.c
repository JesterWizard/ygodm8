#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "ui_mods.h"
#if MOD_OPPONENT_HAND_SCROLL
#define CURSOR_CARD CardAtCursor(gDuelCursor.currentY, gDuelCursor.currentX)
#else
#define CURSOR_CARD gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]
#endif
#include "card_anim.h"
#include "graveyard.h"

//TODO: rename to something other than B menu
enum B_MenuOption {
  B_MENU_DETAILS,
  B_MENU_TURN_END,
  B_MENU_DISCARD,
#if MOD_SURRENDER
  B_MENU_SURRENDER, /* the free bottom right place */
#elif MOD_CARD_ANIMATIONS
  B_MENU_ANIM_SPEED, /* the free bottom right place */
#endif
};

/* One of the two takes the bottom right place. With both, Surrender does and
   the animation speed, or off, changes with R. */
#define B_MENU_FOURTH (MOD_SURRENDER || MOD_CARD_ANIMATIONS)
#if MOD_SURRENDER
#define B_MENU_BOTTOM_RIGHT B_MENU_SURRENDER
#elif MOD_CARD_ANIMATIONS
#define B_MENU_BOTTOM_RIGHT B_MENU_ANIM_SPEED
#endif

enum MonsterAction {
  MONSTER_ACTION_ATTACK,
  MONSTER_ACTION_DEFEND,
  MONSTER_ACTION_TRIBUTE,
  MONSTER_ACTION_EFFECT
};

extern unsigned short gDuelBgRowsC[][30];
extern unsigned short gDuelBgRowsB[][30];
extern unsigned short gDuelBgRowsA[][30];
extern unsigned short gFixedTileGfx[];
extern unsigned char gTrunkTileIndexTable[];


static CONST_DATA unsigned char gText_Deckcards[] = _(
  "{ENG}"
    "0123456789　ＬＰDeckcards "
  "{FRE}"
    "0123456789　ＬＰDeckcartes"
  "{GER}"
    "0123456789　ＬＰDeckKarten"
  "{ITA}"
    "0123456789　ＬＰDeckcarte "
  "{SPA}"
    "0123456789　ＬＰDeckcartas"
  "{JAP}"
    "0123456789　ＬＰデッキのこりまい"
);

static CONST_DATA unsigned char gText_DetailsTurnEndDiscard[] = _(
  "{ENG}"
    "Details   Turn end  Discard   "
  "{FRE}"
    "Détails   FinDuTour Défausser "
  "{GER}"
    "Details   Zug-Ende  Ablegen   "
  "{ITA}"
    "Dettagli  Fine TurnoScarta    "
  "{SPA}"
    "Detalles  Fin turno Desechar  "
  "{JAP}"
    "ディテール" "ターン終わり" "すてる"
);

static CONST_DATA unsigned short gTileClearOffsetsB[] = {
  0xE844, 0xE8C4, 0xE85C,
#if B_MENU_FOURTH
  0xE8DC,
#endif
};

static CONST_DATA enum B_MenuOption gNextUpB_MenuOption[] = {
  [B_MENU_DETAILS] = B_MENU_DETAILS,
  [B_MENU_TURN_END] = B_MENU_DETAILS,
  [B_MENU_DISCARD] = B_MENU_DISCARD,
#if B_MENU_FOURTH
  [B_MENU_BOTTOM_RIGHT] = B_MENU_DISCARD,
#endif
};

static CONST_DATA enum B_MenuOption gNextDownB_MenuOption[] = {
  [B_MENU_DETAILS] = B_MENU_TURN_END,
  [B_MENU_TURN_END] = B_MENU_TURN_END,
#if B_MENU_FOURTH
  [B_MENU_DISCARD] = B_MENU_BOTTOM_RIGHT,
  [B_MENU_BOTTOM_RIGHT] = B_MENU_BOTTOM_RIGHT
#else
  [B_MENU_DISCARD] = B_MENU_TURN_END
#endif
};

static CONST_DATA enum B_MenuOption gNextRightB_MenuOption[] = {
  [B_MENU_DETAILS] = B_MENU_DISCARD,
#if B_MENU_FOURTH
  [B_MENU_TURN_END] = B_MENU_BOTTOM_RIGHT,
  [B_MENU_BOTTOM_RIGHT] = B_MENU_BOTTOM_RIGHT,
#else
  [B_MENU_TURN_END] = B_MENU_DISCARD,
#endif
  [B_MENU_DISCARD] = B_MENU_DISCARD
};

static CONST_DATA enum B_MenuOption gNextLeftB_MenuOption[] = {
  [B_MENU_DETAILS] = B_MENU_DETAILS,
  [B_MENU_TURN_END] = B_MENU_TURN_END,
  [B_MENU_DISCARD] = B_MENU_DETAILS,
#if B_MENU_FOURTH
  [B_MENU_BOTTOM_RIGHT] = B_MENU_TURN_END,
#endif
};

static CONST_DATA unsigned char gText_AttackDefendTributeEffect[] = __(
  "{ENG}"
    "Attack  Defend  Tribute     Effect      "
  "{FRE}"
    "Attaque Défense Tribut      Effet       "
  "{GER}"
    "Angriff Verteid.Tribut      Effekt      "
  "{ITA}"
    "Attacca Difendi Tributo     Effetto     "
  "{SPA}"
    "Atacar  DefenderTributo     Efecto      "
  "{JAP}"
    "こうげき" "守備　" "生けにえ" "効果　"
);

static CONST_DATA unsigned short gTileClearOffsetsA[] = {0xE8C4, 0xE944, 0xE8D8, 0xE958};

static CONST_DATA enum MonsterAction gNextUpMonsterAction[] = {
  [MONSTER_ACTION_ATTACK] = MONSTER_ACTION_ATTACK,
  [MONSTER_ACTION_DEFEND] = MONSTER_ACTION_ATTACK,
  [MONSTER_ACTION_TRIBUTE] = MONSTER_ACTION_TRIBUTE,
  [MONSTER_ACTION_EFFECT] = MONSTER_ACTION_TRIBUTE
};

static CONST_DATA enum MonsterAction gNextDownMonsterAction[] = {
  [MONSTER_ACTION_ATTACK] = MONSTER_ACTION_DEFEND,
  [MONSTER_ACTION_DEFEND] = MONSTER_ACTION_DEFEND,
  [MONSTER_ACTION_TRIBUTE] = MONSTER_ACTION_EFFECT,
  [MONSTER_ACTION_EFFECT] = MONSTER_ACTION_EFFECT
};

static CONST_DATA enum MonsterAction gNextRightMonsterAction[] = {
  [MONSTER_ACTION_ATTACK] = MONSTER_ACTION_TRIBUTE,
  [MONSTER_ACTION_DEFEND] = MONSTER_ACTION_EFFECT,
  [MONSTER_ACTION_TRIBUTE] = MONSTER_ACTION_TRIBUTE,
  [MONSTER_ACTION_EFFECT] = MONSTER_ACTION_EFFECT
};

static CONST_DATA enum MonsterAction gNextLeftMonsterAction[] = {
  [MONSTER_ACTION_ATTACK] = MONSTER_ACTION_ATTACK,
  [MONSTER_ACTION_DEFEND] = MONSTER_ACTION_DEFEND,
  [MONSTER_ACTION_TRIBUTE] = MONSTER_ACTION_ATTACK,
  [MONSTER_ACTION_EFFECT] = MONSTER_ACTION_DEFEND
};

static CONST_DATA unsigned char gDigitCharStringsB[] = __("0123456789　"); //digits for L Button screen (atk/def stat screen)

static void InitBMenu (unsigned char);
static void UpdateBMenuHighlight (unsigned char);
static void InitMonsterActionMenu (unsigned char);
#if MOD_CARD_ANIMATIONS
static void DrawAnimSpeed (void);
#endif
static void UpdateMonsterActionMenuHighlight (unsigned char);
#if MOD_SURRENDER
static void DrawSurrenderLabel (void);
#endif


extern u16 gRepeatedOrNewButtons;
extern u16 gPressedButtons;
extern unsigned char gIsPlayerTurnOver;






void FlushDuelCardDetailGfx (void);
void FlushDuelTextboxTiles (void);
u32 CanPlayerSeeCard (unsigned char y, unsigned char x);

extern u16 gNewButtons;
void UpdateAllDuelGfx (void);
void UpdateDuelGfxExceptField (void);



extern unsigned char gText_Deckcards[];

u16 GetTileFromTileMapBuffer(unsigned char, unsigned char, u16);
void SetTileInTileMapBuffer(unsigned char, unsigned char, u16, u16);
s32 GetCardsDrawn(unsigned char);





void BMenuMain (void) {
  enum B_MenuOption cursorState = B_MENU_DETAILS;
  InitBMenu(0);
  while (1) {
    if (gRepeatedOrNewButtons & DPAD_UP) {
      PlayMusic(SFX_MOVE_CURSOR);
      cursorState = gNextUpB_MenuOption[cursorState];
      UpdateBMenuHighlight(cursorState);
#if MOD_SURRENDER
      DrawSurrenderLabel();
#endif
      WaitForVBlank();
      FlushDuelTextboxTiles();
    }
    else if (gRepeatedOrNewButtons & DPAD_DOWN) {
      PlayMusic(SFX_MOVE_CURSOR);
      cursorState = gNextDownB_MenuOption[cursorState];
      UpdateBMenuHighlight(cursorState);
#if MOD_SURRENDER
      DrawSurrenderLabel();
#endif
      WaitForVBlank();
      FlushDuelTextboxTiles();
    }
    else if (gRepeatedOrNewButtons & DPAD_RIGHT) {
      PlayMusic(SFX_MOVE_CURSOR);
      cursorState = gNextRightB_MenuOption[cursorState];
      UpdateBMenuHighlight(cursorState);
#if MOD_SURRENDER
      DrawSurrenderLabel();
#endif
      WaitForVBlank();
      FlushDuelTextboxTiles();
    }
    else if (gRepeatedOrNewButtons & DPAD_LEFT) {
      PlayMusic(SFX_MOVE_CURSOR);
      cursorState = gNextLeftB_MenuOption[cursorState];
      UpdateBMenuHighlight(cursorState);
#if MOD_SURRENDER
      DrawSurrenderLabel();
#endif
      WaitForVBlank();
      FlushDuelTextboxTiles();
    }
#if MOD_CARD_ANIMATIONS && MOD_SURRENDER
    else if (gNewButtons & R_BUTTON ||
             (gNewButtons & A_BUTTON && cursorState == B_MENU_SURRENDER && !MOD_ON(SURRENDER))) {
      /* shows the speed in the bottom right place until the cursor moves */
      PlayMusic(SFX_SELECT);
      CardAnim_NextSpeed();
      DrawAnimSpeed();
      WaitForVBlank();
      FlushDuelTextboxTiles();
    }
#elif MOD_CARD_ANIMATIONS
    else if ((gNewButtons & A_BUTTON) && cursorState == B_MENU_ANIM_SPEED) {
      /* the menu stays open so the new speed can be read */
      PlayMusic(SFX_SELECT);
      CardAnim_NextSpeed();
      DrawAnimSpeed();
      WaitForVBlank();
      FlushDuelTextboxTiles();
    }
#endif
    else if (gNewButtons & A_BUTTON) {
      switch (cursorState) {
        case B_MENU_DETAILS:
          if (CanPlayerSeeCard(gDuelCursor.currentY, gDuelCursor.currentX) == 1
          && GetTypeGroup(CURSOR_CARD->id)) {
            PlayMusic(SFX_SELECT);
            gStatMod.card = CURSOR_CARD->id;
            gStatMod.field = gDuel.field;
            gStatMod.stage = GetFinalStage(CURSOR_CARD);
            SetFinalStat(&gStatMod);
            ShowCardDetailView();
            UpdateAllDuelGfx();
          }
          else {
            PlayMusic(SFX_FORBIDDEN);
            UpdateDuelGfxExceptField();
          }
          return;
        case B_MENU_TURN_END:
          PlayMusic(SFX_SELECT);
#if MOD_OPPONENT_HAND_SCROLL /* the next turn starts on the field */
          if (gDuelCursor.currentY == OPPONENT_HAND_ROW) {
            gDuelCursor.currentY = gDuelCursor.destY = 0;
            gBG2VOFS = 76;
          }
#endif
          gIsPlayerTurnOver = 1;
          UpdateDuelGfxExceptField();
          return;
        case B_MENU_DISCARD:
          if (gDuelCursor.currentY > 1 &&
#if MOD_OPPONENT_HAND_SCROLL
              gDuelCursor.currentY != OPPONENT_HAND_ROW &&
#endif
              gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->id != CARD_NONE &&
              !gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX]->willChangeSides)
            {
              PlayMusic(SFX_DISCARD);
              ClearZoneAndSendMonToGraveyard2(gFixedZones[gDuelCursor.currentY][gDuelCursor.currentX], 0);
              UpdateDuelGfxExceptField();
              TryActivatingPermanentEffects();
            }
          else {
            PlayMusic(SFX_FORBIDDEN);
            UpdateDuelGfxExceptField();
          }
          return;
#if MOD_SURRENDER
        case B_MENU_SURRENDER:
          if (gDuelType == DUEL_TYPE_LINK) {
            PlayMusic(SFX_FORBIDDEN);
            UpdateDuelGfxExceptField();
            return;
          }
          PlayMusic(SFX_SELECT);
          DeclareLoser(DUEL_PLAYER);
          UpdateDuelGfxExceptField();
          return;
#endif
      }
      break;
    }
#if MOD_EXPANDED_GRAVEYARD
    else if (gNewButtons & (SELECT_BUTTON | START_BUTTON)) {
      if (ShowGraveyard(gNewButtons & SELECT_BUTTON ? DUEL_PLAYER : DUEL_OPPONENT)) {
        UpdateAllDuelGfx();
        return;
      }
      PlayMusic(SFX_FORBIDDEN);
      WaitForVBlank();
    }
#endif
    else if (gNewButtons & B_BUTTON) {
      PlayMusic(SFX_CANCEL);
      break;
    }
    else
      WaitForVBlank();
  }
  UpdateDuelGfxExceptField();
}

union N {
  unsigned char a[0x4000];
  u16 b[0x2000];
}extern gVr;

static void InitBMenu (unsigned char arg0) {
  u16 cardsLeft;
  unsigned char i, nameCount, drawn;
  u16 highlightTile, tileBase;
  const unsigned char* name;
  unsigned char buffer[44];
  for (i = 0; i < 18; i++)
    CpuCopy32(gDuelBgRowsC[i], gBgVram.cbb0 + 0xE800 + i * 64, 64);
  CpuCopy16(gFixedTileGfx, gBgVram.cbb0 + 0x87A0, 128);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8820, gText_Deckcards, 0x801);
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x8B00, gText_DetailsTurnEndDiscard, 0x901);

  highlightTile = GetTileFromTileMapBuffer(0, 0, 0xE800);
  tileBase = GetTileFromTileMapBuffer(20, 1, 0xE800) & 0xFF00;

  for (i = 0; i < 4; i++) {
    SetTileInTileMapBuffer(i + 4, 6, 0xE800, i + 78 | tileBase);
    SetTileInTileMapBuffer(i + 4, 12, 0xE800, i + 78 | tileBase);
  }
  SetTileInTileMapBuffer(8, 6, 0xE800, highlightTile);
  SetTileInTileMapBuffer(8, 12, 0xE800, highlightTile);
  for (i = 0; i < 6; i++) {
    SetTileInTileMapBuffer(i + 11, 6, 0xE800, i + 82 | tileBase);
    SetTileInTileMapBuffer(i + 11, 12, 0xE800, i + 82 | tileBase);
  }
  for (i = 0; i < 10; i++) {
    SetTileInTileMapBuffer(i + 5, 1, 0xE800, gTrunkTileIndexTable[i] + 88 | tileBase);
    SetTileInTileMapBuffer(i + 5, 2, 0xE800, gTrunkTileIndexTable[i] + 90 | tileBase);
    SetTileInTileMapBuffer(i + 5, 3, 0xE800, gTrunkTileIndexTable[i] + 108 | tileBase);
    SetTileInTileMapBuffer(i + 5, 4, 0xE800, gTrunkTileIndexTable[i] + 110 | tileBase);
  }
  for (i = 0; i < 2; i++) {
    SetTileInTileMapBuffer(i + 15, 3, 0xE800, highlightTile);
    SetTileInTileMapBuffer(i + 15, 4, 0xE800, highlightTile);
  }
  for (i = 0; i < 10; i++) {
    SetTileInTileMapBuffer(i + 17, 1, 0xE800, gTrunkTileIndexTable[i] + 128 | tileBase);
    SetTileInTileMapBuffer(i + 17, 2, 0xE800, gTrunkTileIndexTable[i] + 130 | tileBase);
  }
  for (i = 0; i < 20; i++) {
    SetTileInTileMapBuffer(i + 5, 9, 0xE800, gTrunkTileIndexTable[i] + 148 | tileBase);
    SetTileInTileMapBuffer(i + 5, 10, 0xE800, gTrunkTileIndexTable[i] + 150 | tileBase);
    SetTileInTileMapBuffer(i + 5, 15, 0xE800, gTrunkTileIndexTable[i] + 188 | tileBase);
    SetTileInTileMapBuffer(i + 5, 16, 0xE800, gTrunkTileIndexTable[i] + 190 | tileBase);
  }

  SetCardInfo(gDuel.duelistbattleState[ACTIVE_DUELIST].graveyard);
  i = 0;
  nameCount = 0;
  name = GetCurrentLanguageString(gCardInfo.name);
  while (nameCount < 20 && *name && *name != '$') {
    u8 temp = *name;
    if (temp > 127) {
      buffer[i] = temp;
      i++;
      name++;
    }
    buffer[i] = *name;
    i++;
    name++;
    nameCount++;
  }
  for (; nameCount < 20; nameCount++) {
    buffer[i] = 129;
    buffer[i + 1] = 64;
    i += 2;
  }
  buffer[i] = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x9780, buffer, 0x901);

  SetCardInfo(gDuel.duelistbattleState[INACTIVE_DUELIST].graveyard);
  i = 0, nameCount = 0, name = GetCurrentLanguageString(gCardInfo.name);
  while (nameCount < 20 && *name && *name != '$') {
    u8 temp = *name;
    if (temp > 127) {
      buffer[i] = temp;
      i++;
      name++;
    }
    buffer[i] = *name;
    i++;
    name++;
    nameCount++;
  }
  for (; nameCount < 20; nameCount++) {
    buffer[i] = 129;
    buffer[i + 1] = 64;
    i += 2;
  }
  buffer[i] = 0;
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x9280, buffer, 0x901);

  // Write the digit tiles through the VRAM buffer viewed as u16s.
  ConvertU16ToDigitBuffer(gDuelLifePoints[DUEL_PLAYER], DIGIT_FLAG_NONE);
  for (i = 0; i < 5; i++) {
    ((union N*)&gBgVram)->b[0x75AC - i] = gDigitBufferU16[4 - i] + 65 | 0x3000;
  }
  ConvertU16ToDigitBuffer(gDuelLifePoints[DUEL_OPPONENT], DIGIT_FLAG_NONE);
  for (i = 0; i < 5; i++) {
    ((union N*)&gBgVram)->b[0x74EC - i] = gDigitBufferU16[4 - i] + 65 | 0x3000;
  }
  drawn = GetCardsDrawn(0);
  cardsLeft = (unsigned char)NumCardsInDeck(0);
  if (cardsLeft >= drawn)
    cardsLeft -= drawn;
  else
    cardsLeft = 0;
  ConvertU16ToDigitBuffer(cardsLeft, DIGIT_FLAG_NONE);

  for (i = 0; i < 2; i++)
    ((union N*)&gBgVram)->b[0x758A - i] = gDigitBufferU16[4 - i] + 65 | 0x3000;

  drawn = GetCardsDrawn(1);
  cardsLeft = (unsigned char)NumCardsInDeck(1);
  if (cardsLeft >= drawn)
    cardsLeft -= drawn;
  else
    cardsLeft = 0;
  ConvertU16ToDigitBuffer(cardsLeft, DIGIT_FLAG_NONE);
  for (i = 0; i < 2; i++)
    ((union N*)&gBgVram)->b[0x74CA - i] = gDigitBufferU16[4 - i] + 65 | 0x3000;
#if B_MENU_FOURTH
  for (i = 0; i < 10; i++) {
    SetTileInTileMapBuffer(i + 17, 3, 0xE800, gTrunkTileIndexTable[i] + 228 | tileBase);
    SetTileInTileMapBuffer(i + 17, 4, 0xE800, gTrunkTileIndexTable[i] + 230 | tileBase);
  }
#if MOD_SURRENDER
  DrawSurrenderLabel();
#else
  DrawAnimSpeed();
#endif
#endif
  UpdateBMenuHighlight(arg0);
  WaitForVBlank();
  FlushDuelTextboxTiles();
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
  REG_WIN1H = 0xF0;
  REG_WIN1V = 0x98;
  (*(vu8 *)(REG_BASE + 0x49)) = 0x36;
  REG_BLDY = 7;
  REG_WINOUT = 31;
}

#if MOD_CARD_ANIMATIONS
/* this file's .rodata is discarded, hence CONST_DATA */
static CONST_DATA unsigned char sAnimSpeedLabels[4][11] = {"Anim x1   ", "Anim x1.5 ", "Anim x2   ", "Anim off  "};

static void DrawAnimSpeed (void) {
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x9C80, sAnimSpeedLabels[CardAnim_Enabled() ? CardAnim_Speed() : 3], 0x901);
}

#endif
#if MOD_SURRENDER
/* this file's .rodata is discarded, hence CONST_DATA */
static CONST_DATA unsigned char sSurrenderLabel[] = "Surrender ";

/* With Surrender switched off, the place shows the animation speed. */
static void DrawSurrenderLabel (void) {
#if MOD_CARD_ANIMATIONS
  if (!MOD_ON(SURRENDER)) {
    DrawAnimSpeed();
    return;
  }
#endif
  CopyStringTilesToVRAMBuffer(gBgVram.cbb0 + 0x9C80, sSurrenderLabel, 0x901);
}

#endif
static void UpdateBMenuHighlight (unsigned char arg0) {
  unsigned char i;
  for (i = 0; i < ARRAY_COUNT(gTileClearOffsetsB); i++) {
    if (arg0 != i) {
      gVr.b[gTileClearOffsetsB[i] / 2 + 1] = 0x7000;
      gVr.b[gTileClearOffsetsB[i] / 2 + 2] = 0x7000;
      gVr.b[gTileClearOffsetsB[i] / 2 + 33] = 0x7000;
      gVr.b[gTileClearOffsetsB[i] / 2 + 34] = 0x7000;
    }
    else {
      gVr.b[gTileClearOffsetsB[i] / 2 + 1] = 0x703D;
      gVr.b[gTileClearOffsetsB[i] / 2 + 2] = 0x703E;
      gVr.b[gTileClearOffsetsB[i] / 2 + 33] = 0x703F;
      gVr.b[gTileClearOffsetsB[i] / 2 + 34] = 0x7040;
    }
  }
}

//unused?
static unsigned ReturnTrueStub80429A0 (void) {
  return 1;
}

unsigned HandlePlayerMonsterAction (void) {
  enum MonsterAction cursorState = MONSTER_ACTION_ATTACK;
  InitMonsterActionMenu(0);
  while (1) {
    while (1) {
      if (gRepeatedOrNewButtons & DPAD_UP) {
        PlayMusic(SFX_MOVE_CURSOR);
        cursorState = gNextUpMonsterAction[cursorState];
      }
      else if (gRepeatedOrNewButtons & DPAD_DOWN) {
        PlayMusic(SFX_MOVE_CURSOR);
        cursorState = gNextDownMonsterAction[cursorState];
      }
      else if (gRepeatedOrNewButtons & DPAD_LEFT) {
        PlayMusic(SFX_MOVE_CURSOR);
        cursorState = gNextLeftMonsterAction[cursorState];
      }
      else if (gRepeatedOrNewButtons & DPAD_RIGHT) {
        PlayMusic(SFX_MOVE_CURSOR);
        cursorState = gNextRightMonsterAction[cursorState];
      }
      else
        break;
      UpdateMonsterActionMenuHighlight(cursorState);
      WaitForVBlank();
      FlushDuelTextboxTiles();
    }
    if (gNewButtons & A_BUTTON) {
      switch (cursorState) {
        case MONSTER_ACTION_ATTACK:
          return 1;
        case 1:
          return 2;
        case 2:
          return 3;
        case 3:
          return 4;
      }
    }
    if (gNewButtons & B_BUTTON) {
      PlayMusic(SFX_CANCEL);
      return 5;
    }
    if (cursorState < 2) {
      if (cursorState == 0)
        gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending = 0;
      else
        gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending = 1;
      SetFieldMiniCardOam(gDuelCursor.currentX, gDuelCursor.currentY);
      SetVBlankCallback(LoadOam);
    }
    WaitForVBlank();
  }
}

static void InitMonsterActionMenu (unsigned char arg0) {
  unsigned char i;
  unsigned short r7;
  for (i = 0; i < 18; i++)
    CpuCopy16(gDuelBgRowsB[i], gVr.a + 0xE800 + i * 64, 64);
  CpuCopy16(gFixedTileGfx, gVr.a + 0x87A0, 128);
  r7 = GetTileFromTileMapBuffer(4, 3, 0xE800) & 0xFF00;
  for (i = 0; i < 8; i++) {
    SetTileInTileMapBuffer(i + 4, 3, 0xE800, (gTrunkTileIndexTable[i] + 65) | r7);
    SetTileInTileMapBuffer(i + 4, 4, 0xE800, (gTrunkTileIndexTable[i] + 67) | r7);
    SetTileInTileMapBuffer(i + 4, 5, 0xE800, (gTrunkTileIndexTable[i] + 81) | r7);
    SetTileInTileMapBuffer(i + 4, 6, 0xE800, (gTrunkTileIndexTable[i] + 83) | r7);
  }
  for (i = 0; i < 12; i++) {
    SetTileInTileMapBuffer(i + 14, 3, 0xE800, (gTrunkTileIndexTable[i] + 97) | r7);
    SetTileInTileMapBuffer(i + 14, 4, 0xE800, (gTrunkTileIndexTable[i] + 99) | r7);
    SetTileInTileMapBuffer(i + 14, 5, 0xE800, (gTrunkTileIndexTable[i] + 121) | r7);
    SetTileInTileMapBuffer(i + 14, 6, 0xE800, (gTrunkTileIndexTable[i] + 123) | r7);
  }
  CopyStringTilesToVRAMBuffer(gVr.a + 0x8820, gText_AttackDefendTributeEffect, 0x901);
  UpdateMonsterActionMenuHighlight(arg0);
  WaitForVBlank();
  REG_WIN1H = 0xCD4;
  REG_WIN1V = 0x143C;
  *(vu8*)(0x4000049) = 54;
  FlushDuelTextboxTiles();
  REG_BLDY = 10;
  REG_WINOUT = 31;
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
}

static void UpdateMonsterActionMenuHighlight (unsigned char arg0) {
  unsigned char i;
  for (i = 0; i < 4; i++) {
    if (arg0 != i) {
      gVr.b[gTileClearOffsetsA[i] / 2 ] = 0x7000;
      gVr.b[gTileClearOffsetsA[i] / 2 + 1] = 0x7000;
      gVr.b[gTileClearOffsetsA[i] / 2 + 32] = 0x7000;
      gVr.b[gTileClearOffsetsA[i] / 2 + 33] = 0x7000;
    }
    else {
      gVr.b[gTileClearOffsetsA[i] / 2] = 0x703D;
      gVr.b[gTileClearOffsetsA[i] / 2 + 1] = 0x703E;
      gVr.b[gTileClearOffsetsA[i] / 2 + 32] = 0x703F;
      gVr.b[gTileClearOffsetsA[i] / 2 + 33] = 0x7040;
    }
  }
}

static void WriteAtkDefStatsForAllCards (void) {
  unsigned char i, j;
  for (i = 0; i < 64; i++)
    CpuCopy32(gDuelBgRowsA[i], gVr.a + 0xF000 + i * 64, 64);
  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      u16* r4 = gVr.b + ((((((GetFieldCardBaseYCoord(j, i) + 24) * 8) & 0xFC0) + GetFieldCardXCoord(j, i) / 4)) + 0xF000) / 2;
      if (CanPlayerSeeCard(i, j) == 1) {
        gStatMod.card = gFixedZones[i][j]->id;
        gStatMod.field = gDuel.field;
        gStatMod.stage = GetFinalStage(gFixedZones[i][j]);
        SetFinalStat(&gStatMod);
      }
      else
        SetCardInfo(CARD_NONE);
      ConvertU16ToDigitBuffer(gCardInfo.atk, DIGIT_FLAG_NONE);
      *r4++ = gDigitBufferU16[0] + 0x303D;
      *r4++ = gDigitBufferU16[1] + 0x303D;
      *r4++ = gDigitBufferU16[2] + 0x303D;
      *r4++ = gDigitBufferU16[3] + 0x303D;
      *r4 = gDigitBufferU16[4] + 0x303D;
      r4 += 28;
      ConvertU16ToDigitBuffer(gCardInfo.def, DIGIT_FLAG_NONE);
      *r4++ = gDigitBufferU16[0] + 0x303D;
      *r4++ = gDigitBufferU16[1] + 0x303D;
      *r4++ = gDigitBufferU16[2] + 0x303D;
      *r4++ = gDigitBufferU16[3] + 0x303D;
      *r4 = gDigitBufferU16[4] + 0x303D;
    }
  }
}

static void InitAtkDefStatScreen (void) {
  WriteAtkDefStatsForAllCards();
  CopyStringTilesToVRAMBuffer(gVr.a + 0x87A0, gDigitCharStringsB, 0x801);
  REG_BG0CNT = 0x9E08;
  gBG0HOFS = gBG2HOFS;
  gBG0VOFS = gBG2VOFS;
  WaitForVBlank();
  FlushDuelCardDetailGfx();
  REG_DISPCNT = DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
  REG_WIN1H = 0xF0;
  REG_WIN1V = 0x98;
  *(vu8*)(0x4000049) = 53;
  REG_BLDY = 7;
  REG_WINOUT = 0x1E;
}

void ShowAtkDefStatScreenUntilLReleased (void) {
  InitAtkDefStatScreen();
  while (gPressedButtons & L_BUTTON)
    WaitForVBlank();
  REG_DISPCNT = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON;
  WaitForVBlank();
}
