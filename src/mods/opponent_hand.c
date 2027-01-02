#include "global.h"
#include "mods.h"
#include "mod_settings.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "mini_card.h"
#include "ui_mods.h"
#include "expanded_card_hand.h"

#if MOD_OPPONENT_HAND_SCROLL

/* The player's hand row lends its tiles while the board shows the top row. */
#define BORROWED_TILES   (PLAYER_HAND_ROW * MAX_ZONES_IN_ROW)
#define PLAYER_HAND_ROW  4
#define HAND_SCREEN_Y    0x20
#define FIELD_OAM_FIRST  102
/* OAM entries 4-8; their affine halfwords belong to the duel's matrices. */
#define HAND_OAM_FIRST   4

extern struct MiniCardOam {
  u32 position;
  u16 tile;
} gOamBuffer[];
extern u16 gMiniCardTileOffsets[];

void LoadObjVRAM(void);
void WaitForVBlank(void);
void UpdateBoardCursorOam(void);
void FlushDuelBoardGfx(void);
void LoadOam(void);

/* Column 0 is on the left, where the opponent's last card sits. */
struct DuelCard *OpponentHandCard(u32 column) {
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND)) {
    u8 count = ExpandedHand_Count(DUEL_OPPONENT);

    if (count > MAX_ZONES_IN_ROW && column < count)
      return ExpandedHand_GetFixed(DUEL_OPPONENT, count - 1 - column);
  }
#endif
  return gTurnHands[INACTIVE_DUELIST][MAX_ZONES_IN_ROW - 1 - column];
}

struct DuelCard *CardAtCursor(u32 row, u32 column) {
  if (row == OPPONENT_HAND_ROW)
    return OpponentHandCard(column);
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND) && row == PLAYER_HAND_ROW)
    return ExpandedHand_GetPlayerHandZone(column);
#endif
  return gFixedZones[row][column];
}

#if MOD_EXPANDED_CARD_HAND
static void DrawOpponentHandExpanded(void) {
  u8 count = ExpandedHand_Count(DUEL_OPPONENT);
  u8 cols = count > MAX_ZONES_IN_ROW ? count : MAX_ZONES_IN_ROW;
  u8 blank = ExpandedHand_UsesBlankOverlapLayout(DUEL_OPPONENT);
  u8 hideStats = ExpandedHand_ShouldHideHandAtkDef(DUEL_OPPONENT);
  u32 column;

  for (column = 0; column < cols; column++) {
    struct DuelCard *card = OpponentHandCard(column);
    u8 handCol = count > MAX_ZONES_IN_ROW ? count - 1 - column
                                          : MAX_ZONES_IN_ROW - 1 - column;
    u32 offset;
    u8 *tiles;
    struct MiniCardOam *oam = &gOamBuffer[HAND_OAM_FIRST + column];
    s32 x = ExpandedHand_GetScreenX(handCol, DUEL_OPPONENT);
    s32 y = HAND_SCREEN_Y - gBG2VOFS;

    if (column < MAX_ZONES_IN_ROW) {
      offset = gMiniCardTileOffsets[BORROWED_TILES + column];
      tiles = gBgVram.cbb0 + 0x10000 + offset * 32;
      gOamBuffer[FIELD_OAM_FIRST + BORROWED_TILES + column].position = 0x200;
      gOamBuffer[FIELD_OAM_FIRST + BORROWED_TILES + column].tile = 0;
    } else {
      offset = ExpandedHand_ExtraTileIndex() + (column - MAX_ZONES_IN_ROW) * 128;
      tiles = gBgVram.cbb0 + 0x10000 + offset * 32;
    }
    if (card->id == CARD_NONE) {
      oam->position = 0x200;
      oam->tile = 0;
      continue;
    }
    if (blank) {
      ExpandedHand_ComposeGreyArtTile(tiles);
    } else if (column < MAX_ZONES_IN_ROW) {
      if (card->isFaceUp) {
        CopyMiniCardTiles(tiles, card->id);
        CopyFieldMiniCardAttributeIconTile(tiles, card->id);
        CopyFieldMiniCardNumTributesTile(tiles, card->id);
        if (!hideStats) {
          CopyMiniCardAtkOverlayTiles(tiles, card);
          CopyMiniCardDefOverlayTiles(tiles, card);
        }
      } else {
        CopyFaceDownCardTiles(tiles);
      }
    } else {
      ExpandedHand_ComposeCardTile(tiles, card, TRUE);
    }
    oam->position = (y & 0xFF) | ((x << 16) & 0x01FF0000) | 0x86002100;
    oam->tile = (offset & 0x3FF) | 0x800;
  }
  LoadObjVRAM();
}
#endif

void DrawOpponentHand(void) {
  u32 column;
#if MOD_EXPANDED_CARD_HAND
  if (MOD_ON(EXPANDED_CARD_HAND)) {
    DrawOpponentHandExpanded();
    return;
  }
#endif

  for (column = 0; column < MAX_ZONES_IN_ROW; column++) {
    struct DuelCard *card = OpponentHandCard(column);
    u32 offset = gMiniCardTileOffsets[BORROWED_TILES + column];
    u8 *tiles = gBgVram.cbb0 + 0x10000 + offset * 32;
    struct MiniCardOam *oam = &gOamBuffer[HAND_OAM_FIRST + column];
    s32 x = GetFieldCardXCoord(column, PLAYER_HAND_ROW);
    s32 y = HAND_SCREEN_Y - gBG2VOFS;

    /* The player's own hand would wrap round to the top of the screen. */
    gOamBuffer[FIELD_OAM_FIRST + BORROWED_TILES + column].position = 0x200;
    gOamBuffer[FIELD_OAM_FIRST + BORROWED_TILES + column].tile = 0;

    if (card->id == CARD_NONE) {
      oam->position = 0x200;
      oam->tile = 0;
      continue;
    }
    if (card->isFaceUp) {
      CopyMiniCardTiles(tiles, card->id);
      CopyFieldMiniCardAttributeIconTile(tiles, card->id);
      CopyFieldMiniCardNumTributesTile(tiles, card->id);
      CopyMiniCardAtkOverlayTiles(tiles, card);
      CopyMiniCardDefOverlayTiles(tiles, card);
    }
    else
      CopyFaceDownCardTiles(tiles);
    /* 8bpp affine with matrix 3, as the opponent's back row. */
    oam->position = (y & 0xFF) | ((x << 16) & 0x01FF0000) | 0x86002100;
    oam->tile = (offset & 0x3FF) | 0x800;
  }
  LoadObjVRAM();
}

/* Moves the board between the opponent's hand and another row. */
void ScrollForOpponentHand(u32 from, u32 to) {
  if (from == to) {
    UpdateBoardCursorOam();
    WaitForVBlank();
    FlushDuelBoardGfx();
    return;
  }
  if (to == OPPONENT_HAND_ROW) {
    gBG2VOFS = OPPONENT_HAND_VOFS;
    UpdateAllFieldMiniCardOamPositions();
  }
  else {
    u32 column;

    for (column = 0; column < MAX_ZONES_IN_ROW; column++) {
      gOamBuffer[HAND_OAM_FIRST + column].position = 0x200;
      gOamBuffer[HAND_OAM_FIRST + column].tile = 0;
    }
#if MOD_EXPANDED_CARD_HAND
    for (column = MAX_ZONES_IN_ROW; column < MAX_HAND_CARDS; column++) {
      gOamBuffer[HAND_OAM_FIRST + column].position = 0x200;
      gOamBuffer[HAND_OAM_FIRST + column].tile = 0;
    }
#endif
    gBG2VOFS = to == 4 ? 138 : to == 0 ? 76 : 92;
    RefreshAllFieldMiniCardsAndOam();
    LoadObjVRAM();
  }
  UpdateBoardCursorOam();
  WaitForVBlank();
  FlushDuelBoardGfx();
}

#endif
