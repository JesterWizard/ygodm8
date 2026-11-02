#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_global_rules.h"
#include "imperial_order.h"

/* PG5 global RULE flags: the readers and the per-turn state of the five flags that a face-up card on the field gives
 * (NO_ATTACK_ON_SUMMON_TURN, OPP_NO_TRAPS_IN_BATTLE_PHASE, OPP_DRAW_ONLY_IN_DRAW_PHASE, NO_TRIBUTES,
 * ONE_ATTACK_PER_BATTLE_PHASE). The check sites ask the flag; the per-turn state lives here, not in the card files. */

/* A face-up Spell that Imperial Order negates gives no rule (the same negation the legacy card checks applied). */
static u8 GlobalRuleSourceCounts(const struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (GetTypeGroup(zone->id) == TYPE_GROUP_SPELL && IsImperialOrderNegatingSpell(zone->id))
    return FALSE;
  return TRUE;
}

/* TRUE if a face-up card in one fixed row has the rule (the first one found decides). */
static u8 RowHasGlobalRule(u8 fixedRow, u32 rule)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *zone = gFixedZones[fixedRow][col];

    if (!GlobalRuleSourceCounts(zone))
      continue;
    if (Effect_ZoneHasRule(zone, rule))
      return TRUE;
  }
  return FALSE;
}

u8 Effect_GlobalRuleActive(u32 rule)
{
  return RowHasGlobalRule(OPPONENT_BACKROW, rule) || RowHasGlobalRule(OPPONENT_MONSTER_ROW, rule)
      || RowHasGlobalRule(PLAYER_MONSTER_ROW, rule) || RowHasGlobalRule(PLAYER_BACKROW, rule);
}

/* PG9: the rule belongs to the duelist whose side holds the card (Spell Economics helps only its controller). */
u8 Effect_GlobalRuleOfDuelist(u32 rule, u8 fixedDuelist)
{
  if (fixedDuelist == DUEL_PLAYER)
    return RowHasGlobalRule(PLAYER_BACKROW, rule) || RowHasGlobalRule(PLAYER_MONSTER_ROW, rule);
  if (fixedDuelist == DUEL_OPPONENT)
    return RowHasGlobalRule(OPPONENT_BACKROW, rule) || RowHasGlobalRule(OPPONENT_MONSTER_ROW, rule);
  return FALSE;
}

/* The rule restricts the victim: its owner is the other duelist (the victim's opponent). */
u8 Effect_GlobalRuleAgainstDuelist(u32 rule, u8 victimFixedDuelist)
{
  if (victimFixedDuelist == DUEL_PLAYER)
    return RowHasGlobalRule(OPPONENT_BACKROW, rule) || RowHasGlobalRule(OPPONENT_MONSTER_ROW, rule);
  if (victimFixedDuelist == DUEL_OPPONENT)
    return RowHasGlobalRule(PLAYER_MONSTER_ROW, rule) || RowHasGlobalRule(PLAYER_BACKROW, rule);
  return FALSE;
}

/* ---- NO_ATTACK_ON_SUMMON_TURN: a monster placed or flipped this turn is marked; the mark is per fixed monster cell. ----
 * The marks are set only while the flag is active (a monster summoned before the card came up is not marked), and they
 * follow the monster when it moves zone (NoAttackOnSummonTurn_TransferZoneMark). Cleared at turn setup. */

static u8 *MaskForMonsterRow(u8 fixedRow)
{
  if (fixedRow == OPPONENT_MONSTER_ROW)
    return &gNoAttackOnSummonTurnMaskOpponentRow;
  if (fixedRow == PLAYER_MONSTER_ROW)
    return &gNoAttackOnSummonTurnMaskPlayerRow;
  return NULL;
}

static u8 MaskBitForFixedCol(u8 fixedCol)
{
  if (fixedCol >= MAX_ZONES_IN_ROW)
    return 0;
  return (u8)(1 << fixedCol);
}

void NoAttackOnSummonTurn_ClearAllMarks(void)
{
  gNoAttackOnSummonTurnMaskOpponentRow = 0;
  gNoAttackOnSummonTurnMaskPlayerRow = 0;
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

static u8 ZoneWasSummonedThisTurn(struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;

  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return FALSE;

  return MarkIsSetAtFixedMonsterZone(fixedRow, fixedCol);
}

u8 NoAttackOnSummonTurn_CanMonsterAttack(const struct DuelCard *zone)
{
  if (!Effect_GlobalRuleActive(EFFECT_RULE_NO_ATTACK_ON_SUMMON_TURN))
    return TRUE;

  if (zone == NULL || zone->id == CARD_NONE)
    return TRUE;

  return !ZoneWasSummonedThisTurn((struct DuelCard *)zone);
}

void NoAttackOnSummonTurn_ClearZoneMark(struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (zone == NULL || zone->id == CARD_NONE)
    return;

  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return;

  ClearMarkAtFixedMonsterZone(fixedRow, fixedCol);
}

void NoAttackOnSummonTurn_TransferZoneMark(struct DuelCard *dst, struct DuelCard *src)
{
  u8 srcRow;
  u8 srcCol;
  u8 dstRow;
  u8 dstCol;

  if (dst == NULL || src == NULL)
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

static void MarkZoneIfRuleActive(struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (!Effect_GlobalRuleActive(EFFECT_RULE_NO_ATTACK_ON_SUMMON_TURN))
    return;

  if (zone == NULL || zone->id == CARD_NONE)
    return;

  if (GetTypeGroup(zone->id) != TYPE_GROUP_MONSTER)
    return;

  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return;

  SetMarkAtFixedMonsterZone(fixedRow, fixedCol);
}

void NoAttackOnSummonTurn_OnMonsterPlacement(struct DuelCard *zone)
{
  MarkZoneIfRuleActive(zone);
}

void NoAttackOnSummonTurn_OnFlipSummon(struct DuelCard *zone)
{
  MarkZoneIfRuleActive(zone);
}

/* ---- ONE_ATTACK_PER_BATTLE_PHASE: the attack-used flag of the turn (set after an attack, cleared at turn setup). ---- */

u8 OneAttackPerTurn_CanAttack(void)
{
  if (!Effect_GlobalRuleActive(EFFECT_RULE_ONE_ATTACK_PER_BATTLE_PHASE))
    return TRUE;

  return !gOneAttackPerTurnUsed;
}

void OneAttackPerTurn_MarkUsed(void)
{
  if (Effect_GlobalRuleActive(EFFECT_RULE_ONE_ATTACK_PER_BATTLE_PHASE))
    gOneAttackPerTurnUsed = TRUE;
}

void OneAttackPerTurn_ResetTurn(void)
{
  gOneAttackPerTurnUsed = FALSE;
}
