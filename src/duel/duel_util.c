#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "expanded_card_hand.h"
#include "custom_decks.h"
#include "emu_shot_config.h"

void InitCardsForDuelDeck (unsigned char, unsigned short*);

int HighestAtkMonInRow (struct DuelCard** zonePtr) {
  unsigned char zoneIndex = 0;
  signed char i;
  int highestAtk = -1;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if ((*zonePtr)->id == CARD_NONE) {
      zonePtr++;
      continue;
    }
    gStatMod.card = (*zonePtr)->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(*zonePtr);
    SetFinalStat(&gStatMod);
    if (gCardInfo.atk > highestAtk) {
      highestAtk = gCardInfo.atk;
      zoneIndex = i;
    }
    zonePtr++;
  }
  return (signed char)zoneIndex;
}

int HighestAtkMonInRowExceptGodCards (struct DuelCard** zonePtr) {
  unsigned char zoneIndex = 0;
  signed char i;
  int highestAtk = -1;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if ((*zonePtr)->id == CARD_NONE) {
      zonePtr++;
      continue;
    }
    if (IsGodCard((*zonePtr)->id) == 1) {
      zonePtr++;
      continue;
    }
    gStatMod.card = (*zonePtr)->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(*zonePtr);
    SetFinalStat(&gStatMod);
    if (gCardInfo.atk > highestAtk) {
      highestAtk = gCardInfo.atk;
      zoneIndex = i;
    }
    zonePtr++;
  }
  return (signed char)zoneIndex;
}

int HighestAtkUnlockedMonInRow (struct DuelCard** zonePtr) {
  unsigned char zoneIndex = 0;
  signed char i;
  int highestAtk = -1;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if ((*zonePtr)->id == CARD_NONE) {
      zonePtr++;
      continue;
    }
    if (IsCardLocked(*zonePtr) == TRUE) {
      zonePtr++;
      continue;
    }
    gStatMod.card = (*zonePtr)->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(*zonePtr);
    SetFinalStat(&gStatMod);
    if (gCardInfo.atk > highestAtk) {
      highestAtk = gCardInfo.atk;
      zoneIndex = i;
    }
    zonePtr++;
  }
  return (signed char)zoneIndex;
}

int HighestAtkFaceUpMonInRow (struct DuelCard** zonePtr) {
  unsigned char zoneIndex = 0;
  signed char i;
  int highestAtk = -1;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if ((*zonePtr)->id == CARD_NONE) {
      zonePtr++;
      continue;
    }
    if (!IsCardFaceUp(*zonePtr)) {
      zonePtr++;
      continue;
    }
    gStatMod.card = (*zonePtr)->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(*zonePtr);
    SetFinalStat(&gStatMod);
    if (gCardInfo.atk > highestAtk) {
      highestAtk = gCardInfo.atk;
      zoneIndex = i;
    }
    zonePtr++;
  }
  return (signed char)zoneIndex;
}

int HighestAtkMonOfTypeInRow (struct DuelCard** zonePtr, unsigned char type) {
  unsigned char zoneIndex = 0;
  signed char i;
  int highestAtk = -1;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if ((*zonePtr)->id == CARD_NONE) {
      zonePtr++;
      continue;
    }
    gStatMod.card = (*zonePtr)->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(*zonePtr);
    SetFinalStat(&gStatMod);
    if (gCardInfo.type != type) {
      zonePtr++;
      continue;
    }
    if (gCardInfo.atk > highestAtk) {
      highestAtk = gCardInfo.atk;
      zoneIndex = i;
    }
    zonePtr++;
  }
  return (signed char)zoneIndex;
}

// unused
unsigned char NumFaceUpHigherAtkMonsInRow (unsigned char turnRow, unsigned short atk) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[turnRow][i]->id == CARD_NONE || !gTurnZones[turnRow][i]->isFaceUp)
      continue;
    gStatMod.card = gTurnZones[turnRow][i]->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(gTurnZones[turnRow][i]);
    SetFinalStat(&gStatMod);
    if (gCardInfo.atk >= atk)
      count++;
  }
  return count;
}

// unused
unsigned char GetNumFaceUpLockedCardsInRow (unsigned char turnRow) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[turnRow][i]->id != CARD_NONE && gTurnZones[turnRow][i]->isFaceUp)
      if (gTurnZones[turnRow][i]->isLocked)
        count++;
  return count;
}

unsigned long GetTotalAtkAndDefInRow (unsigned char turnRow) {
  unsigned long total = 0;
  unsigned char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (GetTypeGroup(gTurnZones[turnRow][i]->id) != TYPE_GROUP_MONSTER)
      continue;
    gStatMod.card = gTurnZones[turnRow][i]->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(gTurnZones[turnRow][i]);
    SetFinalStat(&gStatMod);
    total = total + gCardInfo.atk + gCardInfo.def;
  }
  return total;
}

unsigned long GetTotalFaceUpAtkAndDefInRow (unsigned char turnRow) {
  unsigned long total = 0;
  unsigned char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (GetTypeGroup(gTurnZones[turnRow][i]->id) != 1 || !gTurnZones[turnRow][i]->isFaceUp)
      continue;
    gStatMod.card = gTurnZones[turnRow][i]->id;
    gStatMod.field = gDuel.field;
    gStatMod.stage = GetFinalStage(gTurnZones[turnRow][i]);
    SetFinalStat(&gStatMod);
    total = total + gCardInfo.atk + gCardInfo.def;
  }
  return total;
}

int NumCardMatchesInRow (struct DuelCard** zonePtr, unsigned short cardId) {
  signed char count = 0;
  unsigned char i;
#if MOD_EXPANDED_CARD_HAND
  struct DuelCard **rowStart = zonePtr;
#endif
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if ((*zonePtr++)->id == cardId)
      count++;
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND))
    count += ExpandedHand_CountMatchingInRow(rowStart, cardId);
#endif
  return count;
}

// kinda hacky logic?
// The fn seems at first to count the non-god cards in a row, but it does this by pretending god cards are empty zones.
// So if you pass cardId=0 (empty zone), as the code does at 0x8043538, now the god cards DO get counted.
// Basically, it only counts non-god card matches if you pass a card id, but it INCLUDES god cards as matches if you ask for an empty zone.
int NumCardMatchesInRowExcludingGodCards (struct DuelCard** zonePtr, unsigned short cardId) {
  signed char count = 0;
  unsigned char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    unsigned short currentCardId = (*zonePtr++)->id;
    if (IsGodCard(currentCardId) == TRUE)
      currentCardId = CARD_NONE;
    if (currentCardId == cardId)
      count++;
  }
  return count;
}

int FirstNonEmptyZoneInRow (struct DuelCard** zonePtr) {
  signed char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if ((*zonePtr++)->id != CARD_NONE)
      return i;
  return 0;
}

int LastNonEmptyZoneInRow (struct DuelCard** zonePtr) {
  signed char i;
  for (i = 4; i >= 0; i--)
    if ((*zonePtr--)->id != CARD_NONE)
      return i;
  return 4;
}

// first card in row except god cards
// unused
// bug?: it increments the zone pointer before calling IsGodCard
int FirstNonEmptyZoneInRowExceptGodCards (struct DuelCard** zonePtr) {
  signed char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if ((*zonePtr++)->id != CARD_NONE && IsGodCard((*zonePtr++)->id) != 1)
      return i;
  return 0;
}

// last card in row except god cards
// unused
// bug?: it decrements the zone pointer before calling IsGodCard
int LastNonEmptyZoneInRowExceptGodCards (struct DuelCard** zonePtr) {
  signed char i;
  for (i = 4; i >= 0; i--)
    if ((*zonePtr--)->id != CARD_NONE && IsGodCard((*zonePtr++)->id) != 1)
      return i;
  return 4;
}

int NumEmptyZonesInRow (struct DuelCard** zonePtr) {
  return (signed char)NumCardMatchesInRow(zonePtr, CARD_NONE);
}

int NumEmptyZonesAndGodCardsInRow (struct DuelCard** zonePtr) {
  return (signed char)NumCardMatchesInRowExcludingGodCards(zonePtr, CARD_NONE);
}

int NumUnlockedCardsInRow (struct DuelCard** zonePtr) {
  unsigned char i;
  signed char count = 0;
  for (i = 0; i < 5; zonePtr++, i++)
    if ((*zonePtr)->id != CARD_NONE && !(*zonePtr)->isLocked)
      count++;
  return count;
}

int NumCardsOfTypeInRow (struct DuelCard** zonePtr, unsigned char type) {
  unsigned char i;
  signed char count = 0;
  for (i = 0; i < 5; zonePtr++, i++)
    if ((*zonePtr)->id != CARD_NONE) {
      SetCardInfo((*zonePtr)->id);
      if (gCardInfo.type == type)
        count++;
    }
  return count;
}

signed char FirstEmptyZoneInRow (struct DuelCard** zonePtr) {
  unsigned char i;
#if MOD_EXPANDED_CARD_HAND
  struct DuelCard **rowStart = zonePtr;
#endif
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if ((*zonePtr++)->id == CARD_NONE)
      return i;
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND)) {
    signed char extra = ExpandedHand_FirstEmptyExtra(rowStart);
    if (extra >= 0)
      return HAND_SLOT_FIRST_EXTRA + extra;
  }
#endif
  return 0;
}

signed char LastEmptyZoneInRow (struct DuelCard** zonePtr) {
  unsigned char i;
  for (i = 5; i != 0; i--)
    if ((*zonePtr--)->id == CARD_NONE)
      return i - 1;
  return 0;
}

signed char GetFirstNonEmptyMonZoneId (struct DuelCard** zonePtr) {
  signed char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (GetTypeGroup((*zonePtr++)->id) == TYPE_GROUP_MONSTER)
      return i;
  return 0;
}

signed char GetLastNonEmptyMonZoneId (struct DuelCard** zonePtr) {
  signed char i;
  for (i = 4; i >= 0; i--)
    if (GetTypeGroup((*zonePtr--)->id) == TYPE_GROUP_MONSTER)
      return i;
  return 4;
}

unsigned RowHasCardMatch (struct DuelCard** zonePtr, unsigned short cardId) {
  signed char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if ((*zonePtr++)->id == cardId)
      return 1;
  return 0;
}

s32 GetFirstCardMatchZoneId (struct DuelCard** zonePtr, unsigned short cardId) {
  signed char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if ((*zonePtr++)->id == cardId)
      return i;
  return 0;
}

s32 GetLastCardMatchZoneId (struct DuelCard** zonePtr, unsigned short cardId) {
  signed char i;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if ((*zonePtr--)->id == cardId)
      return i;
  return 0;
}

unsigned ZoneHasUnlockedMonsterCard (struct DuelCard* zone) {
  return zone->id != CARD_NONE && GetTypeGroup(zone->id) == TYPE_GROUP_MONSTER && !zone->isLocked;
}

//TODO: (name is greater than 31 chars, should be fine since all we have to do is make sure the first 31 chars don't match any other func name)
//ZoneHasUnlockedFaceDownEffectMonster 
unsigned ZoneHasUnlockedFaceDownEffectMonster (struct DuelCard* zone) {
  unsigned ret = 0;
  if (zone->id != CARD_NONE) {
    SetCardInfo(zone->id);
    if (gCardInfo.monsterEffect /*!= MONSTER_EFFECT_NONE*/ && !zone->isLocked)
      if (!zone->isFaceUp)
        ret = 1;
  }
  return ret;
}

unsigned ZoneHasTrapCard (struct DuelCard* zone) {
  return zone->id != CARD_NONE && GetTypeGroup(zone->id) == TYPE_GROUP_TRAP;
}

unsigned ZoneHasEquipSpell (struct DuelCard* zone) {
  return GetTypeGroup(zone->id) == TYPE_GROUP_SPELL && GetSpellType(zone->id) == SPELL_TYPE_EQUIP;
}

//TODO: normal as in non-equip and non-ritual; can it be continous such as Jam breeding machine?
unsigned ZoneHasNormalSpell (struct DuelCard* zone) {
  return GetTypeGroup(zone->id) == TYPE_GROUP_SPELL && GetSpellType(zone->id) == SPELL_TYPE_NORMAL;
}

//TODO: ZoneHasRitualSpell instead? Also TYPE_GROUP_RITUAL_SPELL?
unsigned ZoneHasRitualCard (struct DuelCard* zone) {
  return zone->id != CARD_NONE && GetTypeGroup(zone->id) == TYPE_GROUP_RITUAL;
}

int GetNumCardsInRow (unsigned char turnRow) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[turnRow][i]->id != CARD_NONE)
      count++;
  return count;
}

unsigned GetNumFaceUpCardsInRow (unsigned char turnRow) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[turnRow][i]->id != CARD_NONE && gTurnZones[turnRow][i]->isFaceUp)
      count++;
  return count;
}

unsigned GetNumFaceDownCardsInRow (unsigned char turnRow) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[turnRow][i]->id != CARD_NONE && !gTurnZones[turnRow][i]->isFaceUp)
      count++;
  return count;
}

unsigned GetNumMonstersInRow (unsigned char turnRow) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    SetCardInfo(gTurnZones[turnRow][i]->id);
    if (gCardInfo.spellEffect == 2)
      count++;
  }
  return count;
}

unsigned GetNumCardsDefendingInRow (unsigned char turnRow) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++)
    if (gTurnZones[turnRow][i]->id != CARD_NONE && gTurnZones[turnRow][i]->isDefending)
      count++;
  return count;
}

int NumMatchingTypeInRow (unsigned char turnRow, unsigned char type) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[turnRow][i]->id == CARD_NONE)
      continue;
    SetCardInfo(gTurnZones[turnRow][i]->id);
    if (gCardInfo.type == type)
      count++;
  }
  return count;
}

unsigned NumFaceUpMatchingTypeInRow (unsigned char turnRow, unsigned char type) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[turnRow][i]->id == CARD_NONE || !gTurnZones[turnRow][i]->isFaceUp)
      continue;
    SetCardInfo(gTurnZones[turnRow][i]->id);
    if (gCardInfo.type == type)
      count++;
  }
  return count;
}

unsigned NumFaceUpMatchingAttributeInRow (unsigned char turnRow, unsigned char attribute) {
  unsigned char i, count = 0;
#if MOD_DISABLE_ELEMENT_SYSTEM
  if (MOD_ON(DISABLE_ELEMENT_SYSTEM))
    return 0;
#endif
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[turnRow][i]->id == CARD_NONE || !gTurnZones[turnRow][i]->isFaceUp)
      continue;
    SetCardInfo(gTurnZones[turnRow][i]->id);
    if (gCardInfo.attribute == attribute)
      count++;
  }
  return count;
}

unsigned GetNumCardsUnlockedInRow (unsigned char turnRow) {
  unsigned char i, count = 0;
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gTurnZones[turnRow][i]->id != CARD_NONE && !gTurnZones[turnRow][i]->isLocked)
      count++;
  }
  return count;
}



// split?--------------------------
static CONST_DATA unsigned char s8E0D94C[] = __("＞");
static CONST_DATA unsigned char s8E0D950[] = __("　");

void InitTextboxDisplay (void);
void RedrawDuelGfxExceptField (void);

struct DebugCardChoice {
  unsigned short tileOffset;
  unsigned short cardId;
};


// called by unused function?
extern u16 gNewButtons;
extern u16 gRepeatedOrNewButtons;
void FlushDuelTextboxTiles (void);

void DebugChooseCard (struct DebugCardChoice* arg0) {
  int i;
  int j;
  while (1) {
    for (i = 0; i <= 3; i++) {
      SetCardInfo(arg0->cardId + i - 1);
      arg0->tileOffset = i * 14 + 1;
      for (j = 0; j <= 12 && gCardInfo.name[j * 2]; j++) {
        CopyCharTilesToVRAMBuffer((void *)(0x02008CA0 + ((arg0->tileOffset + j) << 7)), gCardInfo.name[j * 2 + 1] << 8 | gCardInfo.name[j * 2], 0x101);
      }
      for (; j <= 12; j++) {
        CopyCharTilesToVRAMBuffer((void *)(0x02008CA0 + ((arg0->tileOffset + j) << 7)), s8E0D950[1] << 8 | s8E0D950[0], 0x101);
      }
    }
    CopyCharTilesToVRAMBuffer((void *)0x020093A0, s8E0D94C[1] << 8 | s8E0D94C[0], 0x101);
    WaitForVBlank();
    FlushDuelTextboxTiles();
    if (gRepeatedOrNewButtons & DPAD_UP) {
      if (arg0->cardId == 1)
        arg0->cardId = 901;
      arg0->cardId--;
    }
    if (gRepeatedOrNewButtons & DPAD_DOWN) {
      if (arg0->cardId == 900)
        arg0->cardId = 0;
      arg0->cardId++;
    }
    if (gNewButtons & A_BUTTON) {
      WaitForVBlank();
      return;
    }
  }
}
//Debug_
void DebugPlaceCardAtCursor (struct DebugCardChoice* arg0) {
  gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]->id = arg0->cardId;
  gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]->isFaceUp = 1;
  gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]->isLocked = 0;
  gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]->isDefending = 0;
  gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]->reservedFlag2 = 0;
  gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]->specialSummon = 0;
  ResetPermStage(gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]);
  ResetTempStage(gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]);
  gTurnZones[gDuelCursor.currentY][gDuelCursor.currentX]->willChangeSides = 0;
}

void InitDuelTextboxDisplay (void) {
  InitTextboxDisplay();
}

void EmptyFunc_8043CB8 (void) {}

//debug menu that lets you place any card anywhere on the board
void DebugCardPlacementMenu (void) {
  struct DebugCardChoice temp = {1, 1};
  InitTextboxDisplay();
  DebugChooseCard(&temp);
  DebugPlaceCardAtCursor(&temp);
  RedrawDuelGfxExceptField();
}

inline unsigned short DrawTopDeckCard (unsigned char turn) {
  unsigned short cardDrawn;
  if ((unsigned char)NumCardsInDeck(turn) < gDuelDecks[turn].cardsDrawn)
    return CARD_NONE;
  cardDrawn = gDuelDecks[turn].cards[gDuelDecks[turn].cardsDrawn];
  gDuelDecks[turn].cardsDrawn++;
  return cardDrawn;
}

void TryDrawingCard (unsigned turn) {
  unsigned char i;
  unsigned short cardDrawn;
  unsigned char turn_u8 = turn;
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND) && ExpandedHand_TryDrawCard(turn))
    return;
#endif
  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (gDuel.hands[turn_u8][i].id != CARD_NONE)
      continue;
    cardDrawn = DrawTopDeckCard(turn_u8);
    if (cardDrawn != CARD_NONE)
      gDuel.hands[turn_u8][i].id = cardDrawn;
    else
      DeclareLoser(turn_u8); // deck out
    break;
  }
}

void ShuffleDuelDeck (unsigned char arg0) {
  unsigned char temp = NumCardsInDeck(arg0);
  int i;
  if (!temp)
    return;
  for (i = 0; i < 200; i++) {
    unsigned char temp3 = RandRangeU8(0, temp - 1);
    unsigned char temp4 = RandRangeU8(0, temp - 1);
    unsigned short temp2 = gDuelDecks[arg0].cards[temp3];
    gDuelDecks[arg0].cards[temp3] = gDuelDecks[arg0].cards[temp4];
    gDuelDecks[arg0].cards[temp4] = temp2;
  }
}

void ClearDuelDecks (void) {
  int i;
  for (i = 0; i < 2; i++) {
    int j;
    gDuelDecks[i].cardsDrawn = 0;
    for (j = 0; j < 41; j++)
      gDuelDecks[i].cards[j] = CARD_NONE;
  }
}

void InitDuelDeck (unsigned char duelist, unsigned char duelistId) {
  if (!duelistId) {
#if MOD_EMU_SHOT_CONFIG
    if (EmuShotEnabled() && gEmuShotConfigRom.deckCard != CARD_NONE) {
      unsigned short deck[40];
      unsigned i;

      for (i = 0; i < 40; i++)
        deck[i] = gEmuShotConfigRom.deckCard;
      InitCardsForDuelDeck(duelist, deck);
      return;
    }
#endif
    InitCardsForDuelDeck(duelist, gDeckMenu.cards); // player deck
  }
  else {
#if MOD_CUSTOM_DECKS
    if (MOD_ON(CUSTOM_DECKS) && CustomDecks_IsPendingCardShopDuel()) {
      const unsigned short *deck = CustomDecks_GetPendingCardShopDuelDeck();

      if (deck != NULL) {
        InitCardsForDuelDeck(duelist, (unsigned short *)deck);
        return;
      }
    }
#endif
    InitCardsForDuelDeck(duelist, gDuelData.duelist.deck);
  }
}

void InitCardsForDuelDeck (unsigned char duelist, unsigned short* deck) {
  unsigned i;
  for (i = 0; i < 40; i++)
    gDuelDecks[duelist].cards[i] = *deck++;
}

int NumCardsInDeck (unsigned char duelist) {
  unsigned char i = 0;
  while (gDuelDecks[duelist].cards[i] != CARD_NONE)
    i++;
  return i;
}

int GetCardsDrawn (unsigned char duelist) {
  return gDuelDecks[duelist].cardsDrawn;
}
