#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_atk_def_swap.h"
#include "effect_skeleton.h"
#include "god_card.h"
#include "mini_card.h"

/* PG29 (Weapon Change, SK_SWAP_ATK_DEF). The swap state is per board cell: gEffectAtkDefSwapUntil[cell] is the fixed duelist
 * whose End Phase ends the swap, or 0xFF when the cell is not swapped (asm/ram_map_ewram.s, AI-backed by ai_sim_effect_backup.c).
 * The cell is the position in gDuel.board, as the monster's zone is (a monster that leaves clears its cell). The ATK/DEF
 * switch is made in the stat pipeline (card_hooks.c, after the stat deltas, as the legacy Weapon Change did). */

#define ATK_DEF_SWAP_CELLS 20
#define ATK_DEF_SWAP_NONE 0xFF

extern u8 gEffectAtkDefSwapUntil[ATK_DEF_SWAP_CELLS];

static u16 BoardCellOf(const struct DuelCard *zone)
{
  const struct DuelCard *base = &gDuel.board[0][0];

  if (zone == NULL || zone < base || zone >= base + ATK_DEF_SWAP_CELLS)
    return 0xFFFF;

  return (u16)(zone - base);
}

void EffectAtkDefSwap_ResetDuel(void)
{
  u8 i;

  for (i = 0; i < ATK_DEF_SWAP_CELLS; i++)
    gEffectAtkDefSwapUntil[i] = ATK_DEF_SWAP_NONE;
}

void EffectAtkDefSwap_Mark(struct DuelCard *zone, u8 untilFixed)
{
  u16 cell = BoardCellOf(zone);

  if (cell >= ATK_DEF_SWAP_CELLS || untilFixed > DUEL_OPPONENT)
    return;

  gEffectAtkDefSwapUntil[cell] = untilFixed;
  RefreshFieldMonsterStatOverlays();
}

void EffectAtkDefSwap_ApplyToCardInfo(const struct DuelCard *zone)
{
  u16 cell = BoardCellOf(zone);
  u16 atk;

  if (cell >= ATK_DEF_SWAP_CELLS || gEffectAtkDefSwapUntil[cell] == ATK_DEF_SWAP_NONE)
    return;

  atk = gCardInfo.atk;
  gCardInfo.atk = gCardInfo.def;
  gCardInfo.def = atk;
}

void EffectAtkDefSwap_OnEndPhase(u8 endedFixed)
{
  u8 i;
  u8 cleared = FALSE;

  for (i = 0; i < ATK_DEF_SWAP_CELLS; i++) {
    if (gEffectAtkDefSwapUntil[i] == endedFixed) {
      gEffectAtkDefSwapUntil[i] = ATK_DEF_SWAP_NONE;
      cleared = TRUE;
    }
  }
  if (cleared)
    Duel_RefreshMonsterStatOverlays();
}

void EffectAtkDefSwap_OnZoneCleared(const struct DuelCard *zone)
{
  u16 cell = BoardCellOf(zone);

  if (cell < ATK_DEF_SWAP_CELLS)
    gEffectAtkDefSwapUntil[cell] = ATK_DEF_SWAP_NONE;
}

/* The automatic target (the AI, a hidden text) of SK_SWAP_ATK_DEF: the first monster of the controller's own monster row, in fixed
 * column order, that the filter matches (not a god, spell-targetable), as the legacy Weapon Change chose it. The fixed row is read
 * here (not in the skeleton ops, which work on the turn rows). */
struct DuelCard *EffectAtkDefSwap_AutoTarget(u16 filter, const struct EffectRunCtx *run)
{
  u8 fixedRow = gTurnDuelistBattleState[run->controller] == &gDuel.duelistbattleState[DUEL_PLAYER]
      ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;
  struct DuelCard *zone;
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gFixedZones[fixedRow][col];
    if (zone == NULL || zone->id == CARD_NONE || IsGodCard(zone->id))
      continue;
    if (!Duel_SpellMayTargetMonsterZone(zone))
      continue;
    if (EffectFilter_MatchCard(filter, zone->id, zone, run))
      return zone;
  }
  return NULL;
}
