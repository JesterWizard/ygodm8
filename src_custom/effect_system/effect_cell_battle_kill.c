#include "global.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_cell_battle_kill.h"

/* PG37 "battle killed this turn" marks (while self_battle_killed_this_turn: Armed Dragon LV5, Horus LV4). One byte per fixed
 * monster cell in gEffectCellBattleKill (EWRAM, asm/ram_map_ewram.s): TRUE while the monster in that cell destroyed a monster
 * by battle this turn. Set by EffectEvent_EmitBattleDestroys (the winner survived; the event's zone is the winner). Cleared
 * right after the turn-standby event, which runs the End Phase rows of the turn that ended first, and at duel start. */

#define CELL_KILL_ROW_PLAYER 0
#define CELL_KILL_ROW_OPPONENT 1

/* Storage slot and fixed column of a monster zone. FALSE for NULL and for any other zone. */
static u8 CellKillSlot(const struct DuelCard *zone, u8 *outSlot, u8 *outCol)
{
  u8 col;

  if (zone == NULL)
    return FALSE;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (gFixedZones[PLAYER_MONSTER_ROW][col] == zone) {
      *outSlot = CELL_KILL_ROW_PLAYER;
      *outCol = col;
      return TRUE;
    }
    if (gFixedZones[OPPONENT_MONSTER_ROW][col] == zone) {
      *outSlot = CELL_KILL_ROW_OPPONENT;
      *outCol = col;
      return TRUE;
    }
  }
  return FALSE;
}

u8 EffectCellBattleKill_Get(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (!CellKillSlot(zone, &slot, &col))
    return FALSE;
  return gEffectCellBattleKill[slot][col] != FALSE;
}

void EffectCellBattleKill_Set(const struct DuelCard *zone)
{
  u8 slot;
  u8 col;

  if (!CellKillSlot(zone, &slot, &col))
    return;
  gEffectCellBattleKill[slot][col] = TRUE;
}

void EffectCellBattleKill_ResetAll(void)
{
  u8 slot;
  u8 col;

  for (slot = 0; slot < 2; slot++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      gEffectCellBattleKill[slot][col] = FALSE;
  }
}
