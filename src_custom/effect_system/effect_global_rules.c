#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_global_rules.h"
#include "effect_skeleton.h"
#include "a_legendary_ocean.h"
#include "custom_field_spell.h"
#include "constants/custom_field_spells.h"

/* PG5 global RULE flags: the readers and the per-turn state of the five flags that a face-up card on the field gives
 * (NO_ATTACK_ON_SUMMON_TURN, OPP_NO_TRAPS_IN_BATTLE_PHASE, OPP_DRAW_ONLY_IN_DRAW_PHASE, NO_TRIBUTES,
 * ONE_ATTACK_PER_BATTLE_PHASE). The check sites ask the flag; the per-turn state lives here, not in the card files. */

/* PG43 (Imperial Order, NEGATE_SPELL_EFFECTS): TRUE while a face-up card on either side has the flag (its own RULE row, its
 * "while" holds). It reads the card rows, not the zone readers, so the rule readers below may call it without recursing
 * (Effect_ZoneHasRule and the bindings call back into the negation check). The Spell checks outside this file call
 * Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS), which gives the same answer. */
static u8 NegateSpellsRowHasCard(u8 fixedRow)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *zone = gFixedZones[fixedRow][col];

    if (zone == NULL || zone->id == CARD_NONE || !EffectZone_IsFaceUpForEffects(zone))
      continue;
    if (Effect_CardHasRule(zone->id, EFFECT_RULE_NEGATE_SPELL_EFFECTS))
      return TRUE;
  }
  return FALSE;
}

u8 Effect_SpellNegationOnField(void)
{
  return NegateSpellsRowHasCard(OPPONENT_BACKROW) || NegateSpellsRowHasCard(PLAYER_BACKROW)
      || NegateSpellsRowHasCard(OPPONENT_MONSTER_ROW) || NegateSpellsRowHasCard(PLAYER_MONSTER_ROW);
}

/* A face-up Spell that Imperial Order negates gives no rule (the same negation the legacy card checks applied). */
static u8 GlobalRuleSourceCounts(const struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (GetTypeGroup(zone->id) == TYPE_GROUP_SPELL && Effect_SpellNegationOnField())
    return FALSE;
  return TRUE;
}

/* TRUE if a face-up card in one fixed row has the rule (the first one found decides). */
static u8 RowHasGlobalRule(u8 fixedRow, u64 rule)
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

/* PG12: a Field Spell is not on a zone (its activation sets gActiveCustomFieldSpellId and it goes to the Graveyard), so the
 * zone readers cannot see it. Each Field Spell that carries RULE flags is a case here (custom id -> card id); the active one
 * counts as a source for the both-players readers (Effect_GlobalRuleActive, Effect_GlobalRuleParam*). The card's own RULE
 * row decides the flags and the param (Effect_CardHasRule, Effect_CardRuleParam). A switch, not a table: agbcc drops
 * const data outside .text. */
static u16 ActiveFieldSpellRuleCard(void)
{
  switch (gActiveCustomFieldSpellId) {
  case CUSTOM_FIELD_SPELL_SANCTUARY_IN_THE_SKY:
    return THE_SANCTUARY_IN_THE_SKY;
  case CUSTOM_FIELD_SPELL_DIVINE_SANCTUARY:
    return DIVINE_SANCTUARY;
  default:
    return CARD_NONE;
  }
}

/* TRUE if the active Field Spell gives the rule (not negated by Imperial Order, like a face-up Spell). */
static u8 FieldSpellGivesGlobalRule(u64 rule)
{
  u16 cardId = ActiveFieldSpellRuleCard();

  if (cardId == CARD_NONE)
    return FALSE;
  if (GetTypeGroup(cardId) == TYPE_GROUP_SPELL && Effect_SpellNegationOnField())
    return FALSE;
  return Effect_CardHasRule(cardId, rule);
}

u8 Effect_GlobalRuleActive(u64 rule)
{
  return RowHasGlobalRule(OPPONENT_BACKROW, rule) || RowHasGlobalRule(OPPONENT_MONSTER_ROW, rule)
      || RowHasGlobalRule(PLAYER_MONSTER_ROW, rule) || RowHasGlobalRule(PLAYER_BACKROW, rule)
      || FieldSpellGivesGlobalRule(rule);
}

/* PG12 param readers. A zone source counts as in the global readers (face-up, its "while" holds, not negated); the value
 * is the card's RULE param. wantMatch: param == value; otherwise param != value. */
static u8 ZoneParamHit(const struct DuelCard *zone, u64 rule, u16 value, u8 wantMatch)
{
  u16 param;

  if (!GlobalRuleSourceCounts(zone) || !Effect_ZoneHasRule(zone, rule))
    return FALSE;
  param = Effect_CardRuleParam(zone->id);
  return wantMatch ? (param == value) : (param != value);
}

static u8 RowParamHit(u8 fixedRow, u64 rule, u16 value, u8 wantMatch)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    if (ZoneParamHit(gFixedZones[fixedRow][col], rule, value, wantMatch))
      return TRUE;
  }
  return FALSE;
}

static u8 FieldSpellParamHit(u64 rule, u16 value, u8 wantMatch)
{
  u16 cardId = ActiveFieldSpellRuleCard();
  u16 param;

  if (!FieldSpellGivesGlobalRule(rule))
    return FALSE;
  param = Effect_CardRuleParam(cardId);
  return wantMatch ? (param == value) : (param != value);
}

u8 Effect_GlobalRuleParamMatch(u64 rule, u16 value)
{
  return RowParamHit(OPPONENT_BACKROW, rule, value, TRUE) || RowParamHit(OPPONENT_MONSTER_ROW, rule, value, TRUE)
      || RowParamHit(PLAYER_MONSTER_ROW, rule, value, TRUE) || RowParamHit(PLAYER_BACKROW, rule, value, TRUE)
      || FieldSpellParamHit(rule, value, TRUE);
}

u8 Effect_GlobalRuleParamMismatch(u64 rule, u16 value)
{
  return RowParamHit(OPPONENT_BACKROW, rule, value, FALSE) || RowParamHit(OPPONENT_MONSTER_ROW, rule, value, FALSE)
      || RowParamHit(PLAYER_MONSTER_ROW, rule, value, FALSE) || RowParamHit(PLAYER_BACKROW, rule, value, FALSE)
      || FieldSpellParamHit(rule, value, FALSE);
}

/* PG16 param sums: the cost rules (ATTACK_COST_LP, HAND_PLAY_COST_LP) charge param per source, so the sources add up. */
static u16 ZoneParamForSum(const struct DuelCard *zone, u64 rule)
{
  if (!GlobalRuleSourceCounts(zone) || !Effect_ZoneHasRule(zone, rule))
    return 0;
  return Effect_CardRuleParam(zone->id);
}

static u16 RowParamSum(u8 fixedRow, u64 rule)
{
  u8 col;
  u16 sum = 0;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++)
    sum += ZoneParamForSum(gFixedZones[fixedRow][col], rule);
  return sum;
}

static u16 RowParamMax(u8 fixedRow, u64 rule)
{
  u8 col;
  u16 best = 0;
  u16 param;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    param = ZoneParamForSum(gFixedZones[fixedRow][col], rule);
    if (param > best)
      best = param;
  }
  return best;
}

u16 Effect_GlobalRuleParamSum(u64 rule)
{
  u16 cardId = ActiveFieldSpellRuleCard();
  u16 sum = RowParamSum(OPPONENT_BACKROW, rule) + RowParamSum(OPPONENT_MONSTER_ROW, rule)
          + RowParamSum(PLAYER_MONSTER_ROW, rule) + RowParamSum(PLAYER_BACKROW, rule);

  if (FieldSpellGivesGlobalRule(rule))
    sum += Effect_CardRuleParam(cardId);
  return sum;
}

/* The rows of the side that the rule restricts (the opposite side of victimFixedDuelist); the same rows as AgainstDuelist. */
u16 Effect_GlobalRuleMaxParamAgainst(u64 rule, u8 victimFixedDuelist)
{
  u16 best = 0;
  u16 param;

  if (victimFixedDuelist == DUEL_PLAYER) {
    param = RowParamMax(OPPONENT_BACKROW, rule);
    if (param > best)
      best = param;
    param = RowParamMax(OPPONENT_MONSTER_ROW, rule);
    if (param > best)
      best = param;
  } else if (victimFixedDuelist == DUEL_OPPONENT) {
    param = RowParamMax(PLAYER_MONSTER_ROW, rule);
    if (param > best)
      best = param;
    param = RowParamMax(PLAYER_BACKROW, rule);
    if (param > best)
      best = param;
  }
  return best;
}

u8 Effect_SpecialSummonBlockedByAttribute(u16 cardId)
{
  struct CardInfo saved;
  u8 blocked;

  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  if (!Effect_GlobalRuleActive(EFFECT_RULE_SS_ONLY_ATTRIBUTE))
    return FALSE;

  /* SetCardInfo fills the shared gCardInfo; the summon code reads it after this check, so keep the caller's copy. */
  saved = gCardInfo;
  SetCardInfo(cardId);
  blocked = Effect_GlobalRuleParamMismatch(EFFECT_RULE_SS_ONLY_ATTRIBUTE, gCardInfo.attribute);
  gCardInfo = saved;
  return blocked;
}

/* INF16: the largest param over the face-up sources (zones of both sides, then the active Field Spell). */
u16 Effect_GlobalRuleMaxParam(u64 rule)
{
  u16 cardId = ActiveFieldSpellRuleCard();
  u16 best = RowParamMax(OPPONENT_BACKROW, rule);
  u16 param;

  param = RowParamMax(OPPONENT_MONSTER_ROW, rule);
  if (param > best)
    best = param;
  param = RowParamMax(PLAYER_MONSTER_ROW, rule);
  if (param > best)
    best = param;
  param = RowParamMax(PLAYER_BACKROW, rule);
  if (param > best)
    best = param;
  if (FieldSpellGivesGlobalRule(rule)) {
    param = Effect_CardRuleParam(cardId);
    if (param > best)
      best = param;
  }
  return best;
}

/* INF16 (Power Filter): a monster whose printed ATK is at or below the largest source param cannot be Special Summoned,
 * by either player. An ATK of 0xFFFF (no printed value) is never blocked, as the legacy Power Filter. */
u8 Effect_SpecialSummonBlockedByAtkMax(u16 cardId)
{
  struct CardInfo saved;
  u16 limit;
  u8 blocked;

  if (cardId == CARD_NONE || GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  if (!Effect_GlobalRuleActive(EFFECT_RULE_SS_BLOCK_ATK_MAX))
    return FALSE;

  limit = Effect_GlobalRuleMaxParam(EFFECT_RULE_SS_BLOCK_ATK_MAX);
  saved = gCardInfo;
  SetCardInfo(cardId);
  blocked = gCardInfo.atk != 0xFFFF && gCardInfo.atk <= limit;
  gCardInfo = saved;
  return blocked;
}

/* PG9: the rule belongs to the duelist whose side holds the card (Spell Economics helps only its controller). */
u8 Effect_GlobalRuleOfDuelist(u64 rule, u8 fixedDuelist)
{
  if (fixedDuelist == DUEL_PLAYER)
    return RowHasGlobalRule(PLAYER_BACKROW, rule) || RowHasGlobalRule(PLAYER_MONSTER_ROW, rule);
  if (fixedDuelist == DUEL_OPPONENT)
    return RowHasGlobalRule(OPPONENT_BACKROW, rule) || RowHasGlobalRule(OPPONENT_MONSTER_ROW, rule);
  return FALSE;
}

/* The rule restricts the victim: its owner is the other duelist (the victim's opponent). */
/* PG30 (Tornado Wall). */
u8 EffectUmi_OnField(void)
{
  if (gDuel.field == FIELD_UMI || IsLegendaryOceanActive())
    return TRUE;

  return Duel_FindBackrowCard(DUEL_PLAYER, UMI, TRUE) != NULL
      || Duel_FindBackrowCard(DUEL_OPPONENT, UMI, TRUE) != NULL
      || Duel_FindBackrowCard(DUEL_PLAYER, A_LEGENDARY_OCEAN, TRUE) != NULL
      || Duel_FindBackrowCard(DUEL_OPPONENT, A_LEGENDARY_OCEAN, TRUE) != NULL;
}

u8 Effect_ControllerTakesNoBattleDamage(u8 fixedDuelist)
{
  if (fixedDuelist == DUEL_PLAYER)
    return RowHasGlobalRule(PLAYER_BACKROW, EFFECT_RULE_NO_BATTLE_DAMAGE_TO_CONTROLLER)
        || RowHasGlobalRule(PLAYER_MONSTER_ROW, EFFECT_RULE_NO_BATTLE_DAMAGE_TO_CONTROLLER);
  if (fixedDuelist == DUEL_OPPONENT)
    return RowHasGlobalRule(OPPONENT_BACKROW, EFFECT_RULE_NO_BATTLE_DAMAGE_TO_CONTROLLER)
        || RowHasGlobalRule(OPPONENT_MONSTER_ROW, EFFECT_RULE_NO_BATTLE_DAMAGE_TO_CONTROLLER);
  return FALSE;
}

u8 Effect_GlobalRuleAgainstDuelist(u64 rule, u8 victimFixedDuelist)
{
  if (victimFixedDuelist == DUEL_PLAYER)
    return RowHasGlobalRule(OPPONENT_BACKROW, rule) || RowHasGlobalRule(OPPONENT_MONSTER_ROW, rule);
  if (victimFixedDuelist == DUEL_OPPONENT)
    return RowHasGlobalRule(PLAYER_MONSTER_ROW, rule) || RowHasGlobalRule(PLAYER_BACKROW, rule);
  return FALSE;
}

/* PG32 (Kaiser Colosseum, OPP_MONSTER_CAP_BY_MINE): the controller of the first face-up backrow card with the rule in one backrow
 * (the opponent's backrow first, then the player's, columns in order: the order the legacy card used). */
static u8 MonsterCapControllerAt(u8 fixedRow, u8 *controller)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *zone = gFixedZones[fixedRow][col];

    if (!GlobalRuleSourceCounts(zone))
      continue;
    if (Effect_ZoneHasRule(zone, EFFECT_RULE_OPP_MONSTER_CAP_BY_MINE)) {
      *controller = fixedRow == OPPONENT_BACKROW ? DUEL_OPPONENT : DUEL_PLAYER;
      return TRUE;
    }
  }
  return FALSE;
}

/* PG32 (Kaiser Colosseum): TRUE when a monster may be placed in fixedMonsterRow. While the rule's controller has 1 or more monsters,
 * the opponent may not place a monster that would make its monster count exceed the controller's. The controller's own placements
 * and the cards already on the field are not checked (the placement sites ask this before they place). */
u8 Effect_OppMonsterCapAllows(u8 fixedMonsterRow)
{
  u8 controller;
  u8 placingDuelist;
  u8 controllerCount;
  u8 placingCount;

  if (!Duel_IsFixedMonsterRow(fixedMonsterRow))
    return TRUE;
  if (!MonsterCapControllerAt(OPPONENT_BACKROW, &controller) && !MonsterCapControllerAt(PLAYER_BACKROW, &controller))
    return TRUE;

  placingDuelist = Duel_FixedDuelistForMonsterRow(fixedMonsterRow);
  if (placingDuelist == controller)
    return TRUE;

  controllerCount = Duel_CountMonstersOnFixedRow(Duel_FixedMonsterRowForDuelist(controller));
  if (controllerCount == 0)
    return TRUE;

  placingCount = Duel_CountMonstersOnFixedRow(fixedMonsterRow);
  return placingCount + 1 <= controllerCount;
}

/* ---- NO_ATTACK_ON_SUMMON_TURN: a monster placed or flipped this turn is marked; the mark is per fixed monster cell. ----
 * The marks are set only while the flag is active (a monster summoned before the card came up is not marked), and they
 * follow the monster when it moves zone (NoAttackOnSummonTurn_TransferZoneMark). Cleared at turn setup. */

static void SetSummonedOrFlippedAt(u8 fixedRow, u8 fixedCol);
static void ClearSummonedOrFlippedAt(u8 fixedRow, u8 fixedCol);
static u8 SummonedOrFlippedIsSetAt(u8 fixedRow, u8 fixedCol);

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
  ClearSummonedOrFlippedAt(fixedRow, fixedCol);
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

  if (SummonedOrFlippedIsSetAt(srcRow, srcCol)) {
    ClearSummonedOrFlippedAt(srcRow, srcCol);
    SetSummonedOrFlippedAt(dstRow, dstCol);
  }

  if (!MarkIsSetAtFixedMonsterZone(srcRow, srcCol))
    return;

  ClearMarkAtFixedMonsterZone(srcRow, srcCol);
  SetMarkAtFixedMonsterZone(dstRow, dstCol);
}

/* PG24: the summoned-or-flipped mark (see effect_global_rules.h). Unlike the NO_ATTACK_ON_SUMMON_TURN marks it is set for every
 * face-up monster, whatever rule is active. */
static u8 *SummonedOrFlippedMaskForRow(u8 fixedRow)
{
  if (fixedRow == OPPONENT_MONSTER_ROW)
    return &gSummonedOrFlippedMaskOpponentRow;
  if (fixedRow == PLAYER_MONSTER_ROW)
    return &gSummonedOrFlippedMaskPlayerRow;
  return NULL;
}

static void SetSummonedOrFlippedAt(u8 fixedRow, u8 fixedCol)
{
  u8 *mask = SummonedOrFlippedMaskForRow(fixedRow);

  if (mask != NULL && MaskBitForFixedCol(fixedCol) != 0)
    *mask |= MaskBitForFixedCol(fixedCol);
}

static void ClearSummonedOrFlippedAt(u8 fixedRow, u8 fixedCol)
{
  u8 *mask = SummonedOrFlippedMaskForRow(fixedRow);

  if (mask != NULL && MaskBitForFixedCol(fixedCol) != 0)
    *mask &= (u8)~MaskBitForFixedCol(fixedCol);
}

static u8 SummonedOrFlippedIsSetAt(u8 fixedRow, u8 fixedCol)
{
  u8 *mask = SummonedOrFlippedMaskForRow(fixedRow);

  return mask != NULL && (*mask & MaskBitForFixedCol(fixedCol)) != 0;
}

void EffectMark_SummonedOrFlipped(struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (zone == NULL || zone->id == CARD_NONE)
    return;
  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return;
  SetSummonedOrFlippedAt(fixedRow, fixedCol);
}

u8 EffectMark_IsSummonedOrFlipped(const struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (!Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &fixedCol))
    return FALSE;
  return SummonedOrFlippedIsSetAt(fixedRow, fixedCol);
}

void EffectMark_ClearSummonedOrFlippedAfterEndPhase(void)
{
  gSummonedOrFlippedMaskOpponentRow = 0;
  gSummonedOrFlippedMaskPlayerRow = 0;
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
