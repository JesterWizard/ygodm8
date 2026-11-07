#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect_mark_target.h"

/* PG32 (Mask of Dispel). See include/effect_mark_target.h for the storage. Only backrow zones hold a mark. */

#define MARK_CELL_NONE 0

static u8 MarkRowIndex(u8 fixedRow)
{
  return fixedRow == PLAYER_BACKROW ? 1 : 0;
}

static u8 IsMarkBackrow(u8 fixedRow, u8 col)
{
  return (fixedRow == OPPONENT_BACKROW || fixedRow == PLAYER_BACKROW) && col < MAX_ZONES_IN_ROW;
}

/* The mark slot of a backrow zone; FALSE when the zone is not on a backrow. */
static u8 MarkSlotOf(const struct DuelCard *source, u8 *rowIndex, u8 *col)
{
  u8 fixedRow;
  u8 fixedCol;

  if (source == NULL || !Duel_FindFixedZone((struct DuelCard *)source, &fixedRow, &fixedCol))
    return FALSE;
  if (!IsMarkBackrow(fixedRow, fixedCol))
    return FALSE;
  *rowIndex = MarkRowIndex(fixedRow);
  *col = fixedCol;
  return TRUE;
}

void EffectMarkTarget_Set(const struct DuelCard *source, const struct DuelCard *target)
{
  u8 rowIndex;
  u8 col;
  u8 targetRow;
  u8 targetCol;

  if (!MarkSlotOf(source, &rowIndex, &col))
    return;
  if (target == NULL || !Duel_FindFixedZone((struct DuelCard *)target, &targetRow, &targetCol)
      || !IsMarkBackrow(targetRow, targetCol)) {
    gEffectMarkCell[rowIndex][col] = MARK_CELL_NONE;
    gEffectMarkCardId[rowIndex][col] = CARD_NONE;
    return;
  }
  gEffectMarkCell[rowIndex][col] = (u8)((((targetRow & 0xF) << 4) | (targetCol & 0xF)) + 1);
  gEffectMarkCardId[rowIndex][col] = target->id;
}

static u8 MarkedCellOf(const struct DuelCard *source, u8 *fixedRow, u8 *fixedCol)
{
  u8 rowIndex;
  u8 col;
  u8 cell;

  if (!MarkSlotOf(source, &rowIndex, &col))
    return FALSE;
  cell = gEffectMarkCell[rowIndex][col];
  if (cell == MARK_CELL_NONE)
    return FALSE;
  cell = (u8)(cell - 1);
  *fixedRow = cell >> 4;
  *fixedCol = cell & 0xF;
  return IsMarkBackrow(*fixedRow, *fixedCol);
}

u8 EffectMarkTarget_ControllerOf(const struct DuelCard *source, u8 *fixedDuelist)
{
  u8 fixedRow;
  u8 fixedCol;

  if (!MarkedCellOf(source, &fixedRow, &fixedCol))
    return FALSE;
  *fixedDuelist = fixedRow == PLAYER_BACKROW ? DUEL_PLAYER : DUEL_OPPONENT;
  return TRUE;
}

u8 EffectMarkTarget_Gone(const struct DuelCard *source)
{
  u8 rowIndex;
  u8 col;
  u8 fixedRow;
  u8 fixedCol;
  struct DuelCard *target;

  if (!MarkSlotOf(source, &rowIndex, &col))
    return FALSE;
  if (!MarkedCellOf(source, &fixedRow, &fixedCol))
    return FALSE;
  target = gFixedZones[fixedRow][fixedCol];
  return target == NULL || target->id != gEffectMarkCardId[rowIndex][col];
}

void EffectMarkTarget_OnZoneLeave(const struct DuelCard *zone)
{
  u8 rowIndex;
  u8 col;

  if (!MarkSlotOf(zone, &rowIndex, &col))
    return;
  gEffectMarkCell[rowIndex][col] = MARK_CELL_NONE;
  gEffectMarkCardId[rowIndex][col] = CARD_NONE;
}

void EffectMarkTarget_ResetDuelState(void)
{
  u8 row;
  u8 col;

  for (row = 0; row < 2; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      gEffectMarkCell[row][col] = MARK_CELL_NONE;
      gEffectMarkCardId[row][col] = CARD_NONE;
    }
  }
}
