#include "global.h"
#include "common-chax.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_stat_delta.h"

/* Signed ATK / DEF changes of skeleton entries (SK_STAT_DELTA). See effect_stat_delta.h for the stores.
 *
 * Index 0 = PLAYER_MONSTER_ROW, 1 = OPPONENT_MONSTER_ROW, column = fixed column (as effect_atk_scale.c). Every add is clamped to
 * the s16 range. The AI batch simulation restores these through ai_sim_effect_backup.c. */

#define STAT_DELTA_ROW_COUNT 2

/* Storage slot and fixed column of a monster zone. FALSE for NULL and for any other zone. */
static u8 StatDeltaCellOf(const struct DuelCard *zone, u8 *outSlot, u8 *outCol)
{
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gFixedZones[PLAYER_MONSTER_ROW][col] == zone) {
      *outSlot = 0;
      *outCol = col;
      return TRUE;
    }
    if (gFixedZones[OPPONENT_MONSTER_ROW][col] == zone) {
      *outSlot = 1;
      *outCol = col;
      return TRUE;
    }
  }
  return FALSE;
}

/* Adds delta to one s16 cell, clamped to the s16 range. */
static void AddS16Clamped(s16 *cell, s32 delta)
{
  s32 updated = (s32)*cell + delta;

  if (updated > 0x7FFF)
    updated = 0x7FFF;
  else if (updated < -0x8000)
    updated = -0x8000;
  *cell = (s16)updated;
}

u8 EffectStatDelta_IsMonsterCell(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  return StatDeltaCellOf(zone, &slot, &col);
}

void EffectStatDelta_AddScan(struct DuelCard *zone, s32 atkDelta, s32 defDelta)
{
  u8 slot;
  u8 col;

  if (!StatDeltaCellOf(zone, &slot, &col))
    return;
  if (atkDelta != 0)
    AddS16Clamped(&gEffectScanAtkDelta[slot][col], atkDelta);
  if (defDelta != 0)
    AddS16Clamped(&gEffectScanDefDelta[slot][col], defDelta);
}

void EffectStatDelta_AddLastingDef(struct DuelCard *zone, s32 defDelta)
{
  u8 slot;
  u8 col;

  if (defDelta == 0 || !StatDeltaCellOf(zone, &slot, &col))
    return;
  AddS16Clamped(&gEffectLastingDefDelta[slot][col], defDelta);
}

void EffectStatDelta_AddEot(struct DuelCard *zone, s32 atkDelta, s32 defDelta)
{
  u8 slot;
  u8 col;

  if (!StatDeltaCellOf(zone, &slot, &col))
    return;
  if (atkDelta != 0)
    AddS16Clamped(&gEffectEotAtkDelta[slot][col], atkDelta);
  if (defDelta != 0)
    AddS16Clamped(&gEffectEotDefDelta[slot][col], defDelta);
}

void EffectStatDelta_AddOppEnd(struct DuelCard *zone, s32 atkDelta, s32 defDelta)
{
  u8 slot;
  u8 col;

  if (!StatDeltaCellOf(zone, &slot, &col))
    return;
  if (atkDelta != 0)
    AddS16Clamped(&gEffectOppEndAtkDelta[slot][col], atkDelta);
  if (defDelta != 0)
    AddS16Clamped(&gEffectOppEndDefDelta[slot][col], defDelta);
}

/* Slot 0 is the player's row and slot 1 the AI's, the same index as the fixed duelist (DUEL_PLAYER 0, DUEL_OPPONENT 1). A cell
 * controlled by the duelist that just ended its turn keeps its change: it ends at the other duelist's End Phase. */
void EffectStatDelta_OnEndPhase(u8 endedFixed)
{
  u8 slot;
  u8 col;
  u8 cleared = FALSE;

  for (slot = 0; slot < STAT_DELTA_ROW_COUNT; slot++) {
    if (slot == endedFixed)
      continue;
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gEffectOppEndAtkDelta[slot][col] != 0 || gEffectOppEndDefDelta[slot][col] != 0)
        cleared = TRUE;
      gEffectOppEndAtkDelta[slot][col] = 0;
      gEffectOppEndDefDelta[slot][col] = 0;
    }
  }
  if (cleared)
    Duel_RefreshMonsterStatOverlays();
}

void EffectStatDelta_ClearEot(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < STAT_DELTA_ROW_COUNT; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      gEffectEotAtkDelta[slot][col] = 0;
      gEffectEotDefDelta[slot][col] = 0;
    }
  }
}

void EffectStatDelta_ResetScan(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < STAT_DELTA_ROW_COUNT; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      gEffectScanAtkDelta[slot][col] = 0;
      gEffectScanDefDelta[slot][col] = 0;
    }
  }
}

void EffectStatDelta_OnZoneCleared(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (!StatDeltaCellOf(zone, &slot, &col))
    return;
  gEffectScanAtkDelta[slot][col] = 0;
  gEffectScanDefDelta[slot][col] = 0;
  gEffectLastingDefDelta[slot][col] = 0;
  gEffectEotAtkDelta[slot][col] = 0;
  gEffectEotDefDelta[slot][col] = 0;
  gEffectOppEndAtkDelta[slot][col] = 0;
  gEffectOppEndDefDelta[slot][col] = 0;
}

void EffectStatDelta_ResetAll(void)
{
  EffectStatDelta_ResetScan();
  EffectStatDelta_ClearEot();
  {
    u8 slot;
    u8 col;

    for (slot = 0; slot < STAT_DELTA_ROW_COUNT; slot++) {
      for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
        gEffectLastingDefDelta[slot][col] = 0;
        gEffectOppEndAtkDelta[slot][col] = 0;
        gEffectOppEndDefDelta[slot][col] = 0;
      }
    }
  }
}

/* One stat: adds delta, floored at 0 and clamped by Duel_ClampStat (the same rule as ApplyEffectAtkScaleToCardInfo). */
static void ApplyDeltaToStat(u16 *stat, s32 delta)
{
  s32 value;

  if (delta == 0)
    return;
  value = (s32)*stat + delta;
  if (value <= 0)
    *stat = 0;
  else
    *stat = Duel_ClampStat((u32)value);
}

void ApplyEffectStatDeltasToCardInfo(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (!StatDeltaCellOf(zone, &slot, &col))
    return;
  ApplyDeltaToStat(&gCardInfo.atk, (s32)gEffectScanAtkDelta[slot][col] + (s32)gEffectEotAtkDelta[slot][col]
                                       + (s32)gEffectOppEndAtkDelta[slot][col]);
  ApplyDeltaToStat(&gCardInfo.def, (s32)gEffectScanDefDelta[slot][col] + (s32)gEffectLastingDefDelta[slot][col]
                                       + (s32)gEffectEotDefDelta[slot][col] + (s32)gEffectOppEndDefDelta[slot][col]);
}
