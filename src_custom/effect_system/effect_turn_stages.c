#include "global.h"
#include "constants/card_ids.h"
#include "ai_sim.h"
#include "duel.h"
#include "effect_skeleton.h"

/* TURN stages for skeleton entries (SK_STAGE mode TURN and SELF_TURN): a boost that lasts until the End Phase.
 *
 * ResetTempStagesForAllCards clears every tempStage at each permanent scan, so a one-shot TEMP stage would vanish at
 * once. The TURN modes record their stages here, per fixed monster cell, and EffectTurnStages_Reapply adds them back as
 * TEMP stages right after that reset. The table is cleared at every turn boundary (EffectEvent_OnTurnBoundary) and at
 * duel start (InitBoard). A cell's entry is also cleared when its monster leaves (ClearZone).
 *
 * Storage: gEffectTurnStageIds / gEffectTurnStageAmounts in EWRAM (asm/ram_map_ewram.s). Index 0 = PLAYER_MONSTER_ROW,
 * 1 = OPPONENT_MONSTER_ROW, column = fixed column. CARD_NONE in gEffectTurnStageIds = empty.
 *
 * The AI batch simulation restores the duel state after each candidate action, but not this table. So during the
 * simulation nothing is recorded, cleared or dropped here; a reapply only adds the stages it already holds.
 */

#define TURN_ROW_PLAYER 0
#define TURN_ROW_OPPONENT 1

/* Storage slot and fixed column of a monster zone. FALSE for NULL and for any other zone. */
static u8 TurnStageSlot(const struct DuelCard *zone, u8 *outSlot, u8 *outCol)
{
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gFixedZones[PLAYER_MONSTER_ROW][col] == zone) {
      *outSlot = TURN_ROW_PLAYER;
      *outCol = col;
      return TRUE;
    }
    if (gFixedZones[OPPONENT_MONSTER_ROW][col] == zone) {
      *outSlot = TURN_ROW_OPPONENT;
      *outCol = col;
      return TRUE;
    }
  }
  return FALSE;
}

/* Adds delta to a stage count and clamps it to the tempStage range (s8). */
static s8 ClampStages(s32 value)
{
  if (value > 127)
    return 127;
  if (value < -128)
    return -128;
  return (s8)value;
}

static void ClearEntry(u8 slot, u8 col)
{
  gEffectTurnStageIds[slot][col] = CARD_NONE;
  gEffectTurnStageAmounts[slot][col] = 0;
}

void EffectTurnStages_Add(const struct DuelCard *zone, s32 delta)
{
  u8 slot;
  u8 col;
  s32 total;

  if (gAiSimInBatch || delta == 0 || zone == NULL || zone->id == CARD_NONE)
    return;
  if (!TurnStageSlot(zone, &slot, &col))
    return;

  if (gEffectTurnStageIds[slot][col] != zone->id) {
    gEffectTurnStageIds[slot][col] = zone->id;
    gEffectTurnStageAmounts[slot][col] = 0;
  }
  total = (s32)gEffectTurnStageAmounts[slot][col] + delta;
  if (total == 0) {
    ClearEntry(slot, col);
    return;
  }
  gEffectTurnStageAmounts[slot][col] = ClampStages(total);
}

void EffectTurnStages_Reapply(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < 2; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      u16 cardId = gEffectTurnStageIds[slot][col];
      struct DuelCard *zone;
      u8 row = slot == TURN_ROW_PLAYER ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;

      if (cardId == CARD_NONE)
        continue;

      zone = gFixedZones[row][col];
      if (zone != NULL && zone->id == cardId && EffectZone_IsFaceUpForEffects(zone)) {
        zone->tempStage = ClampStages((s32)zone->tempStage + gEffectTurnStageAmounts[slot][col]);
      } else if (!gAiSimInBatch) {
        ClearEntry(slot, col);
      }
    }
  }
}

void EffectTurnStages_OnZoneLeave(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (gAiSimInBatch)
    return;
  if (!TurnStageSlot(zone, &slot, &col))
    return;
  ClearEntry(slot, col);
}

void EffectTurnStages_ResetAll(void)
{
  u8 slot;
  u8 col;

  if (gAiSimInBatch)
    return;
  for (slot = 0; slot < 2; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      ClearEntry(slot, col);
  }
}
