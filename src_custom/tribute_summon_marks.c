#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "summon_tribute.h"
#include "tribute_summon_marks.h"

/* The Tribute-Summoned mark (PG36 moved it out of trap_effects/blast_held_by_a_tribute.c, which the Blast Trap no longer
 * needs): one bit per fixed monster zone, set when a monster is Tribute Summoned this turn, cleared at the turn boundary
 * (TributeMark_ClearAll, code_803F02C_hooks.c). Read by TributeMark_WasTributeSummoned (evil_hero_infernal_prodigy.c) and by
 * the Blast Trap's window row (attacker_tribute_summoned, EFFECT_FLAG_ATTACKER_TRIBUTE, effect.c). */

static u8 *MaskForMonsterRow(u8 fixedRow)
{
  if (fixedRow == OPPONENT_MONSTER_ROW)
    return &gTributeSummonedMonsterMaskOpponentRow;
  if (fixedRow == PLAYER_MONSTER_ROW)
    return &gTributeSummonedMonsterMaskPlayerRow;
  return NULL;
}

static u8 MaskBitForFixedCol(u8 fixedCol)
{
  if (fixedCol >= MAX_ZONES_IN_ROW)
    return 0;
  return (u8)(1 << fixedCol);
}

void TributeMark_ClearAll(void)
{
  gTributeSummonedMonsterMaskOpponentRow = 0;
  gTributeSummonedMonsterMaskPlayerRow = 0;
}

static void SetMarkAtFixedMonsterZone(u8 fixedRow, u8 fixedCol)
{
  u8 *mask = MaskForMonsterRow(fixedRow);
  u8 bit = MaskBitForFixedCol(fixedCol);

  if (mask != NULL && bit != 0)
    *mask |= bit;
}

static void ClearMarkAtFixedMonsterZone(u8 fixedRow, u8 fixedCol)
{
  u8 *mask = MaskForMonsterRow(fixedRow);
  u8 bit = MaskBitForFixedCol(fixedCol);

  if (mask != NULL && bit != 0)
    *mask &= (u8)~bit;
}

static u8 MarkIsSetAtFixedMonsterZone(u8 fixedRow, u8 fixedCol)
{
  u8 *mask = MaskForMonsterRow(fixedRow);

  if (mask == NULL)
    return FALSE;

  return (*mask & MaskBitForFixedCol(fixedCol)) != 0;
}

void TributeMark_ClearZone(struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (zone == NULL || zone->id == CARD_NONE)
    return;

  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return;

  ClearMarkAtFixedMonsterZone(fixedRow, fixedCol);
}

void TributeMark_TransferZone(struct DuelCard *dst, struct DuelCard *src)
{
  u8 srcRow;
  u8 srcCol;
  u8 dstRow;
  u8 dstCol;

  if (src == NULL || dst == NULL)
    return;

  if (!Duel_FindFixedMonsterZone(src, &srcRow, &srcCol))
    return;
  if (!Duel_FindFixedMonsterZone(dst, &dstRow, &dstCol))
    return;

  if (!MarkIsSetAtFixedMonsterZone(srcRow, srcCol))
    return;

  ClearMarkAtFixedMonsterZone(srcRow, srcCol);
  SetMarkAtFixedMonsterZone(dstRow, dstCol);
}

void TributeMark_OnMonsterPlacement(struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (zone == NULL || zone->id == CARD_NONE)
    return;

  if (GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER)
    return;

  if (GetPendingSummonTributeCount() == 0)
    return;

  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return;

  SetMarkAtFixedMonsterZone(fixedRow, fixedCol);
}

void TributeMark_MarkTributeSummonedMonster(u16 cardId)
{
  u8 col;
  struct DuelCard *zone;

  if (cardId == CARD_NONE || GetPendingSummonTributeCount() == 0)
    return;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gTurnZones[ACTIVE_DUELIST_MONSTER_ROW][col];
    if (zone->id != cardId)
      continue;

    {
      u8 fixedRow;
      u8 fixedCol;

      if (Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
        SetMarkAtFixedMonsterZone(fixedRow, fixedCol);
    }
    return;
  }
}

u8 TributeMark_WasTributeSummoned(struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;

  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return FALSE;

  return MarkIsSetAtFixedMonsterZone(fixedRow, fixedCol);
}

u8 TributeMark_AttackerIsTributeSummoned(void)
{
  struct DuelCard *attacker;

  if (GetTypeGroup(gTrapEffectData.originCardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  attacker = gTurnZones[gTrapEffectData.originRow][gTrapEffectData.originCol];
  if (attacker == NULL || attacker->id != gTrapEffectData.originCardId)
    return FALSE;

  return TributeMark_WasTributeSummoned(attacker);
}
