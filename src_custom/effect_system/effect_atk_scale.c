#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_atk_scale.h"
#include "effect_skeleton.h"

/* ATK scale for skeleton entries (SK_ATK_SCALE). See effect_atk_scale.h for the storage and what each part is for.
 *
 * A change lasts while its monster stays on its cell: ClearZone clears the cell (EffectAtkScale_OnZoneCleared). A change
 * made by an attack trap (the ATTACKER form) also ends when that trap leaves the field, and the trap's leaving undoes it.
 *
 * Index 0 = PLAYER_MONSTER_ROW, 1 = OPPONENT_MONSTER_ROW, column = fixed column. The AI batch simulation restores the duel
 * state after each candidate action, but not these tables (as effect_turn_stages.c). */

#define ATK_SCALE_ROW_PLAYER 0
#define ATK_SCALE_ROW_OPPONENT 1

/* Storage slot and fixed column of a monster zone. FALSE for NULL and for any other zone. */
static u8 MonsterCellOf(const struct DuelCard *zone, u8 *outSlot, u8 *outCol)
{
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gFixedZones[PLAYER_MONSTER_ROW][col] == zone) {
      *outSlot = ATK_SCALE_ROW_PLAYER;
      *outCol = col;
      return TRUE;
    }
    if (gFixedZones[OPPONENT_MONSTER_ROW][col] == zone) {
      *outSlot = ATK_SCALE_ROW_OPPONENT;
      *outCol = col;
      return TRUE;
    }
  }
  return FALSE;
}

/* Adds delta to one cell's change, clamped to the s16 range. */
static void AddCellDelta(u8 slot, u8 col, s32 delta)
{
  s32 updated = (s32)gEffectAtkScaleDelta[slot][col] + delta;

  if (updated > 0x7FFF)
    updated = 0x7FFF;
  else if (updated < -0x8000)
    updated = -0x8000;
  gEffectAtkScaleDelta[slot][col] = (s16)updated;
}

static void ClearCellRecord(u8 slot, u8 col)
{
  gEffectAtkTrapIds[slot][col] = CARD_NONE;
  gEffectAtkTrapAmounts[slot][col] = 0;
  gEffectAtkBattleOnly[slot][col] = 0;
}

void EffectAtkScale_AddDelta(struct DuelCard *zone, s32 delta)
{
  u8 slot;
  u8 col;

  if (delta == 0 || !MonsterCellOf(zone, &slot, &col))
    return;
  AddCellDelta(slot, col, delta);
}

u8 EffectAtkScale_TrapHasScaled(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (!MonsterCellOf(zone, &slot, &col))
    return FALSE;
  return gEffectAtkTrapIds[slot][col] != CARD_NONE;
}

void EffectAtkScale_RecordTrapDelta(struct DuelCard *zone, u16 sourceId, s32 delta)
{
  u8 slot;
  u8 col;

  if (sourceId == CARD_NONE || !MonsterCellOf(zone, &slot, &col))
    return;
  if (delta == 0)
    return;

  AddCellDelta(slot, col, delta);
  gEffectAtkTrapIds[slot][col] = sourceId;
  gEffectAtkTrapAmounts[slot][col] = (s16)delta;
  gEffectAtkBattleOnly[slot][col] = 0;
}

void EffectAtkScale_RecordBattleZero(struct DuelCard *zone, u16 sourceId)
{
  u8 slot;
  u8 col;
  s32 change;

  if (sourceId == CARD_NONE || !MonsterCellOf(zone, &slot, &col))
    return;
  change = -(s32)Duel_GetZoneFinalAtk(zone);
  if (change == 0)
    return;
  AddCellDelta(slot, col, change);
  gEffectAtkTrapIds[slot][col] = sourceId;
  gEffectAtkTrapAmounts[slot][col] = (s16)change;
  gEffectAtkBattleOnly[slot][col] = 1;
}

void EffectAtkScale_EndBattle(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < 2; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (!gEffectAtkBattleOnly[slot][col])
        continue;
      AddCellDelta(slot, col, -(s32)gEffectAtkTrapAmounts[slot][col]);
      ClearCellRecord(slot, col);
    }
  }
}

void ApplyEffectAtkScaleToCardInfo(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;
  s32 atk;

  if (!MonsterCellOf(zone, &slot, &col))
    return;
  if (gEffectAtkScaleDelta[slot][col] == 0)
    return;

  atk = (s32)gCardInfo.atk + (s32)gEffectAtkScaleDelta[slot][col];
  if (atk <= 0)
    gCardInfo.atk = 0;
  else
    gCardInfo.atk = Duel_ClampStat((u32)atk);
}

void EffectAtkScale_OnZoneCleared(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;
  u8 row;

  if (zone == NULL)
    return;

  if (MonsterCellOf(zone, &slot, &col)) {
    gEffectAtkScaleDelta[slot][col] = 0;
    ClearCellRecord(slot, col);
    return;
  }

  /* Not a monster cell: a card leaving that is the attack trap of a record undoes the change it made. */
  if (zone->id == CARD_NONE)
    return;
  for (row = ATK_SCALE_ROW_PLAYER; row <= ATK_SCALE_ROW_OPPONENT; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gEffectAtkTrapIds[row][col] != zone->id)
        continue;
      AddCellDelta(row, col, -(s32)gEffectAtkTrapAmounts[row][col]);
      ClearCellRecord(row, col);
    }
  }
}

void EffectAtkScale_ResetAll(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < 2; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      gEffectAtkScaleDelta[slot][col] = 0;
      ClearCellRecord(slot, col);
    }
  }
}
