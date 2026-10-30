#include "global.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* Spell Counters for skeleton entries (SK_ADD_COUNTER / SK_REMOVE_COUNTER).
 *
 * Counters are stored per fixed monster zone in gEffectZoneCounters (EWRAM). Lookups go through the
 * fixed rows, so a zone pointer from gTurnZones and from gFixedZones is the same object. Only the two
 * monster rows hold counters. The ops (effect_skeleton_ops.c) pair each counter with its perm stage;
 * this file only counts.
 */

#define COUNTER_ROW_PLAYER 0
#define COUNTER_ROW_OPPONENT 1

/* Storage slot and fixed column of a monster zone. FALSE for NULL and for any other zone. */
static u8 CounterSlot(const struct DuelCard *zone, u8 *outSlot, u8 *outCol)
{
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gFixedZones[PLAYER_MONSTER_ROW][col] == zone) {
      *outSlot = COUNTER_ROW_PLAYER;
      *outCol = col;
      return TRUE;
    }
    if (gFixedZones[OPPONENT_MONSTER_ROW][col] == zone) {
      *outSlot = COUNTER_ROW_OPPONENT;
      *outCol = col;
      return TRUE;
    }
  }
  return FALSE;
}

u8 EffectCounters_Get(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE)
    return 0;
  if (!CounterSlot(zone, &slot, &col))
    return 0;
  return gEffectZoneCounters[slot][col];
}

void EffectCounters_Add(struct DuelCard *zone, u8 n, u8 max)
{
  u8 slot;
  u8 col;
  u16 total;

  if (n == 0 || zone == NULL || zone->id == CARD_NONE)
    return;
  if (!CounterSlot(zone, &slot, &col))
    return;

  total = (u16)gEffectZoneCounters[slot][col] + n;
  if (max != 0 && total > max)
    total = max;
  if (total > 0xFF)
    total = 0xFF;
  gEffectZoneCounters[slot][col] = (u8)total;
}

u8 EffectCounters_Remove(struct DuelCard *zone, u8 n)
{
  u8 slot;
  u8 col;

  if (n == 0)
    return TRUE;
  if (!CounterSlot(zone, &slot, &col))
    return FALSE;
  if (gEffectZoneCounters[slot][col] < n)
    return FALSE;

  gEffectZoneCounters[slot][col] -= n;
  return TRUE;
}

void EffectCounters_ResetZone(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (!CounterSlot(zone, &slot, &col))
    return;
  gEffectZoneCounters[slot][col] = 0;
}

void EffectCounters_ResetAll(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < 2; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      gEffectZoneCounters[slot][col] = 0;
  }
}
