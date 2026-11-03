#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_skeleton.h"
#include "effect_zone_lock.h"

/* PG32 (Ground Collapse). See include/effect_zone_lock.h for the storage. */

#define ZONE_LOCK_NONE 0

static u8 CellValue(u8 fixedRow, u8 col)
{
  return (u8)((((fixedRow & 0xF) << 4) | (col & 0xF)) + 1);
}

static u8 IsLockBackrow(u8 fixedRow, u8 col)
{
  return (fixedRow == OPPONENT_BACKROW || fixedRow == PLAYER_BACKROW) && col < MAX_ZONES_IN_ROW;
}

static u8 IsLockMonsterRow(u8 fixedRow, u8 col)
{
  return (fixedRow == OPPONENT_MONSTER_ROW || fixedRow == PLAYER_MONSTER_ROW) && col < MAX_ZONES_IN_ROW;
}

/* The lock slot of a backrow zone (FALSE when the zone is not on a backrow). */
static u8 LockSlotOf(const struct DuelCard *source, u8 *rowIndex, u8 *col)
{
  u8 fixedRow;
  u8 fixedCol;

  if (source == NULL || !Duel_FindFixedZone((struct DuelCard *)source, &fixedRow, &fixedCol))
    return FALSE;
  if (!IsLockBackrow(fixedRow, fixedCol))
    return FALSE;
  *rowIndex = fixedRow == PLAYER_BACKROW ? 1 : 0;
  *col = fixedCol;
  return TRUE;
}

/* TRUE when a face-up Ground Collapse on backrow backrowRow holds the cell want. */
static u8 LockedOnBackrow(u8 backrowRow, u8 want)
{
  u8 backrowCol;
  u8 k;
  u8 index = backrowRow == PLAYER_BACKROW ? 1 : 0;
  const struct DuelCard *spell;

  for (backrowCol = 0; backrowCol < MAX_ZONES_IN_ROW; backrowCol++) {
    spell = gFixedZones[backrowRow][backrowCol];
    if (spell == NULL || spell->id != GROUND_COLLAPSE || !EffectZone_IsFaceUpForEffects(spell))
      continue;
    for (k = 0; k < 2; k++) {
      if (gEffectZoneLockCells[index][backrowCol][k] == want)
        return TRUE;
    }
  }
  return FALSE;
}

u8 Effect_ZoneLocked(u8 fixedRow, u8 col)
{
  u8 want;

  if (!IsLockMonsterRow(fixedRow, col))
    return FALSE;
  want = CellValue(fixedRow, col);
  return LockedOnBackrow(OPPONENT_BACKROW, want) || LockedOnBackrow(PLAYER_BACKROW, want);
}

s8 EffectZoneLock_FirstEmptyUnlockedTurnCol(u8 turnRow)
{
  u8 col;
  u8 fixedRow;
  u8 fixedCol;
  struct DuelCard *zone;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gTurnZones[turnRow][col];
    if (zone == NULL || zone->id != CARD_NONE)
      continue;
    if (!Duel_FindFixedZone(zone, &fixedRow, &fixedCol))
      continue;
    if (Effect_ZoneLocked(fixedRow, fixedCol))
      continue;
    return (s8)col;
  }
  return -1;
}

static u8 StoreCell(u8 rowIndex, u8 col, u8 slot, const struct DuelCard *target)
{
  u8 targetRow;
  u8 targetCol;

  if (target == NULL || !Duel_FindFixedZone((struct DuelCard *)target, &targetRow, &targetCol)
      || !IsLockMonsterRow(targetRow, targetCol))
    return FALSE;
  gEffectZoneLockCells[rowIndex][col][slot] = CellValue(targetRow, targetCol);
  return TRUE;
}

void EffectZoneLock_Set(const struct DuelCard *source, const struct DuelCard *first, const struct DuelCard *second)
{
  u8 rowIndex;
  u8 col;
  u8 k;

  if (!LockSlotOf(source, &rowIndex, &col))
    return;
  for (k = 0; k < 2; k++)
    gEffectZoneLockCells[rowIndex][col][k] = ZONE_LOCK_NONE;
  if (!StoreCell(rowIndex, col, 0, first) || !StoreCell(rowIndex, col, 1, second)) {
    for (k = 0; k < 2; k++)
      gEffectZoneLockCells[rowIndex][col][k] = ZONE_LOCK_NONE;
  }
}

void EffectZoneLock_OnZoneLeave(const struct DuelCard *zone)
{
  u8 rowIndex;
  u8 col;
  u8 k;

  if (!LockSlotOf(zone, &rowIndex, &col))
    return;
  for (k = 0; k < 2; k++)
    gEffectZoneLockCells[rowIndex][col][k] = ZONE_LOCK_NONE;
}

void EffectZoneLock_ResetDuelState(void)
{
  u8 row;
  u8 col;
  u8 k;

  for (row = 0; row < 2; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      for (k = 0; k < 2; k++)
        gEffectZoneLockCells[row][col][k] = ZONE_LOCK_NONE;
    }
  }
}

/* The empty Main Monster Zones of both sides, the opponent's row first, columns in order (the
 * order the legacy card's automatic choice used). Returns the count. */
u8 EffectZoneLock_CollectEmptyMonsterZones(struct DuelCard **candidates)
{
  u8 row;
  u8 col;
  u8 n = 0;
  struct DuelCard *zone;

  for (row = OPPONENT_MONSTER_ROW; row <= PLAYER_MONSTER_ROW; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      zone = gFixedZones[row][col];
      if (zone == NULL || zone->id != CARD_NONE)
        continue;
      if (n < EFFECT_SKEL_PICK_MAX)
        candidates[n++] = zone;
    }
  }
  return n;
}
