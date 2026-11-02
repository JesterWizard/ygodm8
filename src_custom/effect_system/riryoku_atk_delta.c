#include "global.h"
#include "common-chax.h"
#include "riryoku.h"
#include "duel_helpers.h"

/* Per-board-cell ATK store (gRiryokuAtkDelta, asm/ram_map_ewram.s) used by the six cards that call AddRiryokuAtkDelta
 * (Forbidden Chalice, Forbidden Lance, Forbidden Dress, Reptilianne Rage, Graceful Dice, Elemental HERO Terra Firma). It is
 * cleared at the End Phase (ClearAllRiryokuAtkDeltas) and with the cell (ClearRiryokuAtkDeltaForZone).
 * Riryoku itself no longer uses it: its halving is the UNTIL_EOT store of SK_STAT_COPY (effect_stat_delta.c). */

static u16 GetDuelBoardCellIndex(const struct DuelCard *zone)
{
  const struct DuelCard *base = &gDuel.board[0][0];

  if (zone < base || zone >= base + MAX_DUEL_BOARD_CELLS)
    return 0xFFFF;

  return (u16)(zone - base);
}

static s16 *GetRiryokuAtkDeltaPtr(const struct DuelCard *zone)
{
  u16 index = GetDuelBoardCellIndex(zone);

  if (index >= MAX_DUEL_BOARD_CELLS)
    return NULL;

  return &gRiryokuAtkDelta[index];
}

void ClearRiryokuAtkDeltaForZone(const struct DuelCard *zone)
{
  s16 *delta = GetRiryokuAtkDeltaPtr(zone);

  if (delta != NULL)
    *delta = 0;
}

void ClearAllRiryokuAtkDeltas(void)
{
  u16 i;

  for (i = 0; i < MAX_DUEL_BOARD_CELLS; i++)
    gRiryokuAtkDelta[i] = 0;
}

void AddRiryokuAtkDelta(struct DuelCard *zone, s16 amount)
{
  s16 *delta = GetRiryokuAtkDeltaPtr(zone);
  s32 updated;

  if (delta == NULL || amount == 0)
    return;

  updated = (s32)(*delta) + (s32)amount;
  if (updated > 0x7FFF)
    updated = 0x7FFF;
  else if (updated < -0x8000)
    updated = -0x8000;

  *delta = (s16)updated;
}

void ApplyRiryokuAtkDeltaToCardInfo(const struct DuelCard *zone)
{
  const s16 *delta = GetRiryokuAtkDeltaPtr(zone);
  s32 atk;

  if (delta == NULL || *delta == 0)
    return;

  atk = (s32)gCardInfo.atk + (s32)(*delta);
  if (atk <= 0)
    gCardInfo.atk = 0;
  else
    gCardInfo.atk = Duel_ClampStat((u32)atk);
}
