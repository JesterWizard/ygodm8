#include "global.h"
#include "mods.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "mini_card.h"
#include "ui_mods.h"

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
  return gTurnHands[INACTIVE_DUELIST][MAX_ZONES_IN_ROW - 1 - column];
}

struct DuelCard *CardAtCursor(u32 row, u32 column) {
  if (row == OPPONENT_HAND_ROW)
    return OpponentHandCard(column);
  return gFixedZones[row][column];
}

void DrawOpponentHand(void) {
  u32 column;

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
    gBG2VOFS = to == 4 ? 138 : to == 0 ? 76 : 92;
    RefreshAllFieldMiniCardsAndOam();
    LoadObjVRAM();
  }
  UpdateBoardCursorOam();
  WaitForVBlank();
  FlushDuelBoardGfx();
}

#endif
