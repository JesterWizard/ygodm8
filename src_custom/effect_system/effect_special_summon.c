#include "global.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

/* Special Summon marks for skeleton filters ("special_summoned"). One byte per fixed monster cell in gEffectSpecialSummoned
 * (EWRAM). The mark is written where a monster is placed (InitMonsterZone, the hand placement in code_8043EF4_hooks.c, and
 * the copy of a control switch) and cleared where the cell is cleared (ClearZone) and at duel start (InitBoard). Lookups go
 * through the fixed rows, so a zone pointer from gTurnZones and from gFixedZones is the same object.
 */

#define SPECIAL_ROW_PLAYER 0
#define SPECIAL_ROW_OPPONENT 1

/* Storage slot and fixed column of a monster zone. FALSE for NULL and for any other zone. */
static u8 SpecialSummonSlot(const struct DuelCard *zone, u8 *outSlot, u8 *outCol)
{
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gFixedZones[PLAYER_MONSTER_ROW][col] == zone) {
      *outSlot = SPECIAL_ROW_PLAYER;
      *outCol = col;
      return TRUE;
    }
    if (gFixedZones[OPPONENT_MONSTER_ROW][col] == zone) {
      *outSlot = SPECIAL_ROW_OPPONENT;
      *outCol = col;
      return TRUE;
    }
  }
  return FALSE;
}

u8 EffectSpecialSummon_Get(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (!SpecialSummonSlot(zone, &slot, &col))
    return FALSE;
  return gEffectSpecialSummoned[slot][col] != FALSE;
}

void EffectSpecialSummon_Set(const struct DuelCard *zone, u8 special)
{
  u8 slot;
  u8 col;

  if (!SpecialSummonSlot(zone, &slot, &col))
    return;
  gEffectSpecialSummoned[slot][col] = special ? TRUE : FALSE;
}

void EffectSpecialSummon_ResetAll(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < 2; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      gEffectSpecialSummoned[slot][col] = FALSE;
  }
}
