#include "global.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "zone_marks.h"

/* Per-board-cell marker bits (see include/zone_marks.h for the owner table). */

extern u32 gAiSimSavedZoneMarks[ZONE_MARK_ROWS][MAX_ZONES_IN_ROW];
extern u8 gAiSimSavedZoneMarkCols[ZONE_MARK_ROWS][MAX_ZONES_IN_ROW];

static u8 ZoneMarkCell(const struct DuelCard *zone, u8 *outRow, u8 *outCol)
{
  u8 row;
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (row = OPPONENT_BACKROW; row <= PLAYER_BACKROW; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gFixedZones[row][col] == zone) {
        *outRow = row;
        *outCol = col;
        return TRUE;
      }
    }
  }
  return FALSE;
}

static u8 IsMonsterRow(u8 row)
{
  return row == OPPONENT_MONSTER_ROW || row == PLAYER_MONSTER_ROW;
}

u32 ZoneMarks_GetRaw(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (!ZoneMarkCell(zone, &row, &col))
    return 0;
  return gZoneMarks[row][col];
}

u8 ZoneMarks_GetColsRaw(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (!ZoneMarkCell(zone, &row, &col))
    return 0;
  return gZoneMarkCols[row][col];
}

u32 ZoneMarks_Get(const struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE)
    return 0;
  return ZoneMarks_GetRaw(zone);
}

u8 ZoneMarks_Has(const struct DuelCard *zone, u32 mask)
{
  return (ZoneMarks_Get(zone) & mask) != 0;
}

void ZoneMarks_Set(const struct DuelCard *zone, u32 mask)
{
  u8 row;
  u8 col;

  if (ZoneMarkCell(zone, &row, &col))
    gZoneMarks[row][col] |= mask;
}

void ZoneMarks_Clear(const struct DuelCard *zone, u32 mask)
{
  u8 row;
  u8 col;

  if (ZoneMarkCell(zone, &row, &col))
    gZoneMarks[row][col] &= ~mask;
}

void ZoneMarks_ClearEverywhere(u32 mask)
{
  u8 row;
  u8 col;

  for (row = 0; row < ZONE_MARK_ROWS; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      gZoneMarks[row][col] &= ~mask;
  }
}

void ZoneMarks_Put(const struct DuelCard *zone, u32 marks, u8 cols)
{
  u8 row;
  u8 col;

  if (!ZoneMarkCell(zone, &row, &col))
    return;
  gZoneMarks[row][col] = marks;
  gZoneMarkCols[row][col] = cols;
}

void ZoneMarks_ResetZone(const struct DuelCard *zone)
{
  ZoneMarks_Put(zone, 0, 0);
}

void ZoneMarks_ResetAll(void)
{
  u8 row;
  u8 col;

  for (row = 0; row < ZONE_MARK_ROWS; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      gZoneMarks[row][col] = 0;
      gZoneMarkCols[row][col] = 0;
    }
  }
}

u8 ZoneMarks_GetCols(const struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE)
    return 0;
  return ZoneMarks_GetColsRaw(zone);
}

void ZoneMarks_AddCols(const struct DuelCard *zone, u8 cols)
{
  u8 row;
  u8 col;

  if (ZoneMarkCell(zone, &row, &col))
    gZoneMarkCols[row][col] |= cols;
}

static void Negate(struct DuelCard *zone, u32 lifetime)
{
  u8 row;
  u8 col;

  if (!ZoneMarkCell(zone, &row, &col))
    return;
  gZoneMarks[row][col] |= lifetime;
  /* Spell/Trap unk4 holds counters and links, so only monster cells get the unk4 bit. */
  if (IsMonsterRow(row))
    zone->unk4 |= DUEL_UNK4_EFFECTS_NEGATED;
}

void ZoneMarks_NegateUntilTurnEnd(struct DuelCard *zone)
{
  Negate(zone, ZONE_MARK_NEGATED_UNTIL_TURN_END);
}

void ZoneMarks_NegatePermanently(struct DuelCard *zone)
{
  Negate(zone, ZONE_MARK_NEGATED_PERMANENT);
}

u8 ZoneMarks_IsNegated(const struct DuelCard *zone)
{
  if (ZoneMarks_Has(zone, ZONE_MARK_NEGATED_UNTIL_TURN_END | ZONE_MARK_NEGATED_PERMANENT))
    return TRUE;
  return zone != NULL && zone->id != CARD_NONE && (zone->unk4 & DUEL_UNK4_EFFECTS_NEGATED) != 0;
}

void ZoneMarks_ClearTurnNegations(void)
{
  u8 row;
  u8 col;

  for (row = 0; row < ZONE_MARK_ROWS; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      struct DuelCard *zone = gFixedZones[row][col];
      u32 marks = gZoneMarks[row][col];

      if ((marks & ZONE_MARK_NEGATED_UNTIL_TURN_END) == 0)
        continue;
      gZoneMarks[row][col] = marks & ~ZONE_MARK_NEGATED_UNTIL_TURN_END;
      if (zone != NULL && IsMonsterRow(row) && (marks & ZONE_MARK_NEGATED_PERMANENT) == 0)
        zone->unk4 &= (u8)~DUEL_UNK4_EFFECTS_NEGATED;
    }
  }
}

void ZoneMarks_SaveForAiSim(void)
{
  u8 row;
  u8 col;

  for (row = 0; row < ZONE_MARK_ROWS; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      gAiSimSavedZoneMarks[row][col] = gZoneMarks[row][col];
      gAiSimSavedZoneMarkCols[row][col] = gZoneMarkCols[row][col];
    }
  }
}

void ZoneMarks_RestoreForAiSim(void)
{
  u8 row;
  u8 col;

  for (row = 0; row < ZONE_MARK_ROWS; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      gZoneMarks[row][col] = gAiSimSavedZoneMarks[row][col];
      gZoneMarkCols[row][col] = gAiSimSavedZoneMarkCols[row][col];
    }
  }
}
