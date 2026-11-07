#include "global.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* SK_DESTROY_AT_END_PHASE: monsters recorded when the step resolves and destroyed at the end phase.
 *
 * Slots are fixed-row (index 0 = PLAYER_MONSTER_ROW, 1 = OPPONENT_MONSTER_ROW) and hold the card id
 * that was in each column. The end-phase destroy only acts on a zone that still holds that id. This
 * file is the one skeleton file that reads gFixedZones; effect_skeleton_ops.c stays controller-relative.
 */

#define DELAYED_DESTROY_ROWS 2

/* Records the zones of one fixed duelist that match filter. */
enum DuelActionResult EffectSkeleton_RecordDelayedDestroy(u8 fixedDuelist, u16 filter,
                                                          const struct EffectRunCtx *run)
{
  u8 fixedRow = fixedDuelist == DUEL_PLAYER ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;
  u8 slot = fixedDuelist == DUEL_PLAYER ? 0 : 1;
  u16 recorded = 0;
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gFixedZones[fixedRow][col];

    if (zone->id == CARD_NONE)
      continue;
    if (EffectSkeleton_SpellSkipsZone(zone, run))
      continue;
    if (!EffectFilter_MatchCard(filter, zone->id, zone, run))
      continue;
    gEffectDelayedDestroyIds[slot][col] = zone->id;
    recorded++;
  }

  return recorded > 0 ? DUEL_ACTION_OK : DUEL_ACTION_NO_TARGET;
}

/* Records one fixed monster cell (SK_ATK_SCALE destroy_at_end_phase): the card it holds now. The zone is found in the fixed rows, so
 * the record is the exact cell the step changed. */
u8 EffectSkeleton_RecordDelayedDestroyZone(const struct DuelCard *zone)
{
  u8 slot;
  u8 row;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  for (slot = 0; slot < DELAYED_DESTROY_ROWS; slot++) {
    row = slot == 0 ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gFixedZones[row][col] != zone)
        continue;
      gEffectDelayedDestroyIds[slot][col] = zone->id;
      return TRUE;
    }
  }
  return FALSE;
}

/* INF3: a monster cell that is cleared (the monster left the field) drops its End Phase record, so an identical card that enters the
 * cell later is not destroyed by the old record. Matches the cell by pointer (any record in that cell is for the card that left). */
void EffectSkeleton_ClearDelayedDestroyZone(const struct DuelCard *zone)
{
  u8 slot;
  u8 row;
  u8 col;

  if (zone == NULL)
    return;
  for (slot = 0; slot < DELAYED_DESTROY_ROWS; slot++) {
    row = slot == 0 ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gFixedZones[row][col] == zone)
        gEffectDelayedDestroyIds[slot][col] = CARD_NONE;
    }
  }
}

void EffectSkeleton_ResetDelayedDestroys(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < DELAYED_DESTROY_ROWS; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      gEffectDelayedDestroyIds[slot][col] = CARD_NONE;
  }
}

/* End phase: destroys each recorded zone that still holds the recorded card (player row first),
 * then clears every slot. A zone that is empty, or holds another card now, is skipped. */
void EffectSkeleton_RunDelayedDestroys(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < DELAYED_DESTROY_ROWS; slot++) {
    u8 fixedDuelist = slot == 0 ? DUEL_PLAYER : DUEL_OPPONENT;
    u8 fixedRow = slot == 0 ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;

    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      u16 cardId = gEffectDelayedDestroyIds[slot][col];
      struct DuelCard *zone;

      if (cardId == CARD_NONE)
        continue;
      zone = gFixedZones[fixedRow][col];
      if (zone->id == cardId)
        Duel_DestroyZone(zone, fixedDuelist, FALSE);
    }
  }

  EffectSkeleton_ResetDelayedDestroys();
}

/* ---- PG40 (Magical Scientist): the End Phase return records (gEffectEndPhaseReturnIds) -------------------------------------------
 * A monster that SK_SPECIAL_SUMMON return_to_extra_at_end put out is recorded by its cell. The record lasts while that monster stays
 * in the cell: ClearZone drops it when the monster leaves, and the End Phase returns the monster to its owner's Extra Deck (the
 * player's) and clears every record. While recorded the monster cannot attack the opponent directly
 * (Duel_CanMonsterDeclareAttackWithCachedRestrictions). The record is one cell, so it is found through gFixedZones. */

static u8 FindFixedCellOf(const struct DuelCard *zone, u8 *outSlot, u8 *outCol)
{
  u8 slot;
  u8 col;

  if (zone == NULL)
    return FALSE;
  for (slot = 0; slot < DELAYED_DESTROY_ROWS; slot++) {
    u8 row = slot == 0 ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;

    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gFixedZones[row][col] == zone) {
        *outSlot = slot;
        *outCol = col;
        return TRUE;
      }
    }
  }
  return FALSE;
}

void EffectSkeleton_RecordEndPhaseReturn(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !FindFixedCellOf(zone, &slot, &col))
    return;
  gEffectEndPhaseReturnIds[slot][col] = zone->id;
}

u8 EffectSkeleton_EndPhaseReturnHolds(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || !FindFixedCellOf(zone, &slot, &col))
    return FALSE;
  return gEffectEndPhaseReturnIds[slot][col] == zone->id;
}

void EffectSkeleton_ForgetEndPhaseReturn(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (!FindFixedCellOf(zone, &slot, &col))
    return;
  gEffectEndPhaseReturnIds[slot][col] = CARD_NONE;
}

void EffectSkeleton_ResetEndPhaseReturns(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < DELAYED_DESTROY_ROWS; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      gEffectEndPhaseReturnIds[slot][col] = CARD_NONE;
  }
}

/* End Phase: each recorded monster still in its cell (the same card) goes back to its owner's Extra Deck, as the De-Fusion return
 * does (EffectSkeleton_ReturnMonsterToExtraDeck). Every record is then cleared. */
void EffectSkeleton_RunEndPhaseReturns(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < DELAYED_DESTROY_ROWS; slot++) {
    u8 row = slot == 0 ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;

    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      u16 cardId = gEffectEndPhaseReturnIds[slot][col];
      struct DuelCard *zone;

      if (cardId == CARD_NONE)
        continue;
      zone = gFixedZones[row][col];
      if (zone != NULL && zone->id == cardId)
        EffectSkeleton_ReturnMonsterToExtraDeck(zone);
      gEffectEndPhaseReturnIds[slot][col] = CARD_NONE;
    }
  }
}
