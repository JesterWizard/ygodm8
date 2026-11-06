#include "global.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "effect_cell_gb.h"

/* GB1 per-cell marks (include/effect_cell_gb.h). A cell is found through the fixed monster rows, so a zone pointer from
 * gTurnZones and from gFixedZones is the same object (as effect_special_summon.c does). A zone that is not a fixed monster
 * cell (a Spell & Trap zone, a hand slot, NULL) has no mark and reads FALSE. */

static u8 GbCellOf(const struct DuelCard *zone, u8 *outRow, u8 *outCol)
{
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gFixedZones[PLAYER_MONSTER_ROW][col] == zone) {
      *outRow = 0;
      *outCol = col;
      return TRUE;
    }
    if (gFixedZones[OPPONENT_MONSTER_ROW][col] == zone) {
      *outRow = 1;
      *outCol = col;
      return TRUE;
    }
  }
  return FALSE;
}

void EffectCellGb_OnPlace(const struct DuelCard *zone, u8 summonByGb)
{
  u8 row;
  u8 col;

  if (!GbCellOf(zone, &row, &col))
    return;
  gEffectCellGbMarks[row][col] = summonByGb ? EFFECT_CELL_GB_SUMMONED_BY_GB : 0;
}

void EffectCellGb_OnZoneCleared(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (!GbCellOf(zone, &row, &col))
    return;
  gEffectCellGbMarks[row][col] = 0;
}

void EffectCellGb_SetBattled(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !GbCellOf(zone, &row, &col))
    return;
  gEffectCellGbMarks[row][col] |= EFFECT_CELL_GB_BATTLED;
}

void EffectCellGb_GrantExtraAttack(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !GbCellOf(zone, &row, &col))
    return;
  gEffectCellGbMarks[row][col] |= EFFECT_CELL_EXTRA_ATTACK;
}

u8 EffectCellGb_ExtraAttackGranted(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !GbCellOf(zone, &row, &col))
    return FALSE;
  return (gEffectCellGbMarks[row][col] & EFFECT_CELL_EXTRA_ATTACK) != 0;
}

void EffectCellGb_ClearBattled(void)
{
  u8 row;
  u8 col;

  for (row = 0; row < 2; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      gEffectCellGbMarks[row][col] &= (u8)~EFFECT_CELL_GB_BATTLED;
  }
}

void EffectCellGb_ResetAll(void)
{
  u8 row;
  u8 col;

  for (row = 0; row < 2; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      gEffectCellGbMarks[row][col] = 0;
  }
}

u8 EffectCellGb_SummonedByGb(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !GbCellOf(zone, &row, &col))
    return FALSE;
  return (gEffectCellGbMarks[row][col] & EFFECT_CELL_GB_SUMMONED_BY_GB) != 0;
}

u8 EffectCellGb_MarksOf(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !GbCellOf(zone, &row, &col))
    return 0;
  return gEffectCellGbMarks[row][col];
}

void EffectCellGb_SetMarks(const struct DuelCard *zone, u8 marks)
{
  u8 row;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !GbCellOf(zone, &row, &col))
    return;
  gEffectCellGbMarks[row][col] = marks & (EFFECT_CELL_GB_SUMMONED_BY_GB | EFFECT_CELL_GB_BATTLED | EFFECT_CELL_EXTRA_ATTACK);
}

u8 EffectCellGb_Battled(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !GbCellOf(zone, &row, &col))
    return FALSE;
  return (gEffectCellGbMarks[row][col] & EFFECT_CELL_GB_BATTLED) != 0;
}
