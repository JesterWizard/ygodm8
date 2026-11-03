#include "global.h"
#include "common-chax.h"
#include "celestial_sword_eatos.h"
#include "constants/card_ids.h"
#include "dynamic_equip.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_skeleton.h"
#include "reptilanne_rage.h"
#include "spell_effects.h"

void UpdateDuelGfxExceptField(void);

static struct DynamicEquipLink *FindDynamicEquipForSpellZone(const struct DuelCard *zone);
static struct DynamicEquipLink *FindDynamicEquipForTargetZone(const struct DuelCard *zone);

static u8 IsMonsterCard(u16 cardId)
{
  return GetTypeGroup(cardId) == TYPE_GROUP_MONSTER;
}

static u8 GetFixedRowForZone(const struct DuelCard *zone, u8 *outCol)
{
  u8 row;

  if (Duel_FindFixedZone((struct DuelCard *)zone, &row, outCol))
    return row;

  return DYNAMIC_EQUIP_COORD_INVALID;
}

static u8 GetFixedCoordsForZone(const struct DuelCard *zone, u8 *outRow, u8 *outCol)
{
  u8 col;
  u8 row = GetFixedRowForZone(zone, &col);

  *outRow = row;
  *outCol = col;
  return row != DYNAMIC_EQUIP_COORD_INVALID;
}

static struct DuelCard *GetZoneFromFixedCoords(u8 row, u8 col)
{
  if (row == DYNAMIC_EQUIP_COORD_INVALID || col >= MAX_ZONES_IN_ROW)
    return NULL;

  return gFixedZones[row][col];
}

u8 GetDuelistForZone(const struct DuelCard *zone)
{
  u8 col;
  u8 fixedRow = GetFixedRowForZone(zone, &col);

  if (fixedRow == DYNAMIC_EQUIP_COORD_INVALID)
    return 0xFF;

  if (fixedRow == OPPONENT_BACKROW || fixedRow == OPPONENT_MONSTER_ROW)
    return DUEL_OPPONENT;

  return DUEL_PLAYER;
}

/* Stages of a linked Equip Spell: its sEffectEquipRows row (every Equip Spell has one). 0 for a card without a row. */
static u8 CountStagesForSpell(u16 spellId)
{
  const struct EffectEquipRow *equip = Effect_EquipRowOfCard(spellId);

  if (equip != NULL)
    return equip->stages;
  return 0;
}

static void ClearDynamicEquipLink(struct DynamicEquipLink *link)
{
  link->active = FALSE;
  link->spellFixedRow = DYNAMIC_EQUIP_COORD_INVALID;
  link->spellFixedCol = DYNAMIC_EQUIP_COORD_INVALID;
  link->targetFixedRow = DYNAMIC_EQUIP_COORD_INVALID;
  link->targetFixedCol = DYNAMIC_EQUIP_COORD_INVALID;
  link->spellId = CARD_NONE;
  link->appliedStages = 0;
}

/* PG30: the fixed duelist that controls the link's Spell (its Spell row is one of the two backrows). */
static u8 LinkSpellFixedDuelist(const struct DynamicEquipLink *link)
{
  return link->spellFixedRow == PLAYER_BACKROW ? DUEL_PLAYER : DUEL_OPPONENT;
}

static void DiscardDynamicEquipLink(struct DynamicEquipLink *link)
{
  struct DuelCard *spellZone = GetZoneFromFixedCoords(link->spellFixedRow, link->spellFixedCol);
  u16 spellId = link->spellId;

  EffectEvent_EmitEquipLeave(spellId, spellZone, LinkSpellFixedDuelist(link));
  RemoveDynamicEquipStages(link);
  ClearDynamicEquipLink(link);

  if (spellZone != NULL && spellZone->id == spellId)
    ClearZone(spellZone);
}

void DynamicEquip_DiscardLinkForSpellZone(const struct DuelCard *zone)
{
  struct DynamicEquipLink *link = FindDynamicEquipForSpellZone(zone);

  if (link != NULL)
    DiscardDynamicEquipLink(link);
}

void DynamicEquip_DiscardLinkForTargetZone(struct DuelCard *zone)
{
  struct DynamicEquipLink *link = FindDynamicEquipForTargetZone(zone);

  if (link != NULL)
    DiscardDynamicEquipLink(link);
}

void ResetDynamicEquips(void)
{
  u8 i;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++)
    ClearDynamicEquipLink(&gDynamicEquipLinks[i]);
}

void ApplyDynamicEquipStages(struct DuelCard *targetZone, u8 stages)
{
  while (stages--)
    IncrementPermStage(targetZone);
}

void RemoveDynamicEquipStages(struct DynamicEquipLink *link)
{
  struct DuelCard *targetZone;
  u8 stages;
  u8 restoreByIncrement;

  targetZone = GetZoneFromFixedCoords(link->targetFixedRow, link->targetFixedCol);

  if (targetZone == NULL || link->appliedStages == 0)
    return;

  restoreByIncrement = (link->spellId == UNSTABLE_EVOLUTION && (link->appliedStages & 0x80));
  stages = link->appliedStages & 0x7F;

  while (stages--) {
    if (restoreByIncrement)
      IncrementPermStage(targetZone);
    else
      DecrementPermStage(targetZone);
  }

  link->appliedStages = 0;
}

static struct DynamicEquipLink *FindInactiveDynamicEquipSlot(void)
{
  u8 i;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    if (!gDynamicEquipLinks[i].active)
      return &gDynamicEquipLinks[i];
  }

  return NULL;
}

static struct DynamicEquipLink *FindDynamicEquipSlot(void)
{
  u8 i;
  struct DynamicEquipLink *slot = FindInactiveDynamicEquipSlot();

  if (slot != NULL)
    return slot;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    struct DuelCard *spellZone = GetZoneFromFixedCoords(
        gDynamicEquipLinks[i].spellFixedRow, gDynamicEquipLinks[i].spellFixedCol);

    if (!gDynamicEquipLinks[i].active || !IsActiveDynamicEquipSpellZone(spellZone)) {
      RemoveDynamicEquipStages(&gDynamicEquipLinks[i]);
      ClearDynamicEquipLink(&gDynamicEquipLinks[i]);
      return &gDynamicEquipLinks[i];
    }
  }

  RemoveDynamicEquipStages(&gDynamicEquipLinks[0]);
  ClearDynamicEquipLink(&gDynamicEquipLinks[0]);
  return &gDynamicEquipLinks[0];
}

u8 RegisterDynamicEquip(struct DuelCard *spellZone, struct DuelCard *targetZone, u16 spellId, u8 stages)
{
  struct DynamicEquipLink *link = FindDynamicEquipSlot();
  u8 spellRow;
  u8 spellCol;
  u8 targetRow;
  u8 targetCol;

  if (link == NULL
      || !GetFixedCoordsForZone(spellZone, &spellRow, &spellCol)
      || !GetFixedCoordsForZone(targetZone, &targetRow, &targetCol))
    return FALSE;

  link->active = TRUE;
  link->spellFixedRow = spellRow;
  link->spellFixedCol = spellCol;
  link->targetFixedRow = targetRow;
  link->targetFixedCol = targetCol;
  link->spellId = spellId;
  link->appliedStages = stages;
  EffectEvent_EmitEquip(spellId, spellZone, GetDuelistForZone(spellZone));
  return TRUE;
}

static struct DynamicEquipLink *FindDynamicEquipForSpellCoords(u8 row, u8 col)
{
  u8 i;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    if (gDynamicEquipLinks[i].active
        && gDynamicEquipLinks[i].spellFixedRow == row
        && gDynamicEquipLinks[i].spellFixedCol == col)
      return &gDynamicEquipLinks[i];
  }

  return NULL;
}

static struct DynamicEquipLink *FindDynamicEquipForTargetCoords(u8 row, u8 col)
{
  u8 i;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    if (gDynamicEquipLinks[i].active
        && gDynamicEquipLinks[i].targetFixedRow == row
        && gDynamicEquipLinks[i].targetFixedCol == col)
      return &gDynamicEquipLinks[i];
  }

  return NULL;
}

static struct DynamicEquipLink *FindDynamicEquipForSpellZone(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (!GetFixedCoordsForZone(zone, &row, &col))
    return NULL;

  return FindDynamicEquipForSpellCoords(row, col);
}

/* The monster the active link of spellZone equips (a monster cell), or NULL when the Spell has no link. Read by
 * SK_STAT_DELTA with EQUIPPED (effect_skeleton_ops.c). */
struct DuelCard *DynamicEquip_TargetOfSpellZone(const struct DuelCard *spellZone)
{
  struct DynamicEquipLink *link;

  if (spellZone == NULL || spellZone->id == CARD_NONE)
    return NULL;
  link = FindDynamicEquipForSpellZone(spellZone);
  if (link == NULL || link->spellId != spellZone->id)
    return NULL;
  return GetZoneFromFixedCoords(link->targetFixedRow, link->targetFixedCol);
}

static struct DynamicEquipLink *FindDynamicEquipForTargetZone(const struct DuelCard *zone)
{
  u8 row;
  u8 col;

  if (!GetFixedCoordsForZone(zone, &row, &col))
    return NULL;

  return FindDynamicEquipForTargetCoords(row, col);
}

static u8 RecalculateDynamicEquip(struct DynamicEquipLink *link)
{
  struct DuelCard *spellZone;
  struct DuelCard *targetZone;
  u8 duelist;
  u8 newStages;
  s8 delta;
  u8 i;

  if (!link->active)
    return FALSE;

  if (link->spellId == H_HEATED_HEART
      || link->spellId == UNSTABLE_EVOLUTION)
    return FALSE;

  spellZone = GetZoneFromFixedCoords(link->spellFixedRow, link->spellFixedCol);
  targetZone = GetZoneFromFixedCoords(link->targetFixedRow, link->targetFixedCol);

  if (spellZone == NULL || targetZone == NULL
      || !IsActiveDynamicEquipSpellZone(spellZone)
      || spellZone->id != link->spellId
      || targetZone->id == CARD_NONE
      || !IsMonsterCard(targetZone->id)) {
    DiscardDynamicEquipLink(link);
    return TRUE;
  }

  duelist = GetDuelistForZone(spellZone);
  if (duelist == 0xFF) {
    DiscardDynamicEquipLink(link);
    return TRUE;
  }

  newStages = CountStagesForSpell(link->spellId);
  delta = newStages - link->appliedStages;

  if (delta == 0)
    return FALSE;

  if (delta > 0) {
    for (i = 0; i < delta; i++)
      IncrementPermStage(targetZone);
  } else {
    for (i = 0; i < -delta; i++)
      DecrementPermStage(targetZone);
  }

  link->appliedStages = newStages;
  return TRUE;
}

void RecalculateAllDynamicEquips(void)
{
  u8 i;
  u8 changed = FALSE;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    if (RecalculateDynamicEquip(&gDynamicEquipLinks[i]))
      changed = TRUE;
  }

  if (changed)
    NotifyDynamicEquipFieldChanged();
}

s8 GetDynamicEquipStageDelta(const struct DuelCard *zone)
{
  u8 i;
  u8 row;
  u8 col;
  s8 delta = 0;

  if (!GetFixedCoordsForZone(zone, &row, &col))
    return 0;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    struct DynamicEquipLink *link = &gDynamicEquipLinks[i];
    struct DuelCard *spellZone;
    u8 duelist;
    u8 liveStages;

    if (!link->active)
      continue;

    if (link->spellId == H_HEATED_HEART || link->spellId == UNSTABLE_EVOLUTION)
      continue;

    if (link->targetFixedRow != row || link->targetFixedCol != col)
      continue;

    spellZone = GetZoneFromFixedCoords(link->spellFixedRow, link->spellFixedCol);
    if (!IsActiveDynamicEquipSpellZone(spellZone))
      continue;

    duelist = GetDuelistForZone(spellZone);
    if (duelist == 0xFF)
      continue;

    liveStages = CountStagesForSpell(link->spellId);
    delta += liveStages - link->appliedStages;
  }

  return delta;
}

u8 HasActiveDynamicEquips(void)
{
  u8 i;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    if (gDynamicEquipLinks[i].active)
      return TRUE;
  }

  return FALSE;
}

u8 IsActiveDynamicEquipSpellZone(const struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;

  /* SK_EQUIP Spells (the generated sEffectEquipRows) are equip Spells too: the same face-up and not-negated test. */
  if (Effect_EquipRowOfCard(zone->id) != NULL)
    return zone->isFaceUp == TRUE && zone->isLocked == TRUE && !(GetTypeGroup(zone->id) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS));

  switch (zone->id) {
    case H_HEATED_HEART:
    case AMAZONESS_HEIRLOOM:
    case ANCIENT_GEAR_FIST:
    case CELESTIAL_SWORD_EATOS:
    case GLADIATOR_BEAST_BATTLE_HALBERD:
    case GLADIATOR_BEASTS_BATTLE_ARCHFIEND_SHIELD:
    case INSTANT_NEO_SPACE:
    case MOLTING_ESCAPE:
    case MORPHTRONIC_CORD:
    case MORPHTRONIC_ENGINE:
    case MORPHTRONIC_REPAIR_UNIT:
    case NEPHE_SHADDOLL_FUSION:
    case REPTILANNE_RAGE:
    case UNSTABLE_EVOLUTION:
      return zone->isFaceUp == TRUE && zone->isLocked == TRUE
          && !(GetTypeGroup(zone->id) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS));
    default:
      return FALSE;
  }
}

/* SK_EQUIP rules (Effect_ZoneHasRule, effect.c): the rule bits of the equip row of each active link to this monster, while
 * its Spell is an active equip. Walks the five links only. */
u8 EffectEquip_ZoneHasRule(const struct DuelCard *zone, u64 rule)
{
  u8 row;
  u8 col;
  u8 i;

  if (zone == NULL || zone->id == CARD_NONE || rule == 0)
    return FALSE;
  if (!Duel_FindFixedMonsterZone((struct DuelCard *)zone, &row, &col))
    return FALSE;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    const struct DynamicEquipLink *link = &gDynamicEquipLinks[i];
    const struct EffectEquipRow *equip;

    if (!link->active || link->targetFixedRow != row || link->targetFixedCol != col)
      continue;
    equip = Effect_EquipRowOfCard(link->spellId);
    if (equip == NULL || (equip->rules & rule) == 0)
      continue;
    if (IsActiveDynamicEquipSpellZone(GetZoneFromFixedCoords(link->spellFixedRow, link->spellFixedCol)))
      return TRUE;
  }
  return FALSE;
}

u8 DynamicEquipTargetsMonsterWithSpell(const struct DuelCard *target, u16 spellId)
{
  u8 row;
  u8 col;
  u8 i;

  if (target == NULL || !GetFixedCoordsForZone(target, &row, &col))
    return FALSE;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    struct DynamicEquipLink *link = &gDynamicEquipLinks[i];
    struct DuelCard *spellZone;

    if (!link->active || link->spellId != spellId)
      continue;

    if (link->targetFixedRow != row || link->targetFixedCol != col)
      continue;

    spellZone = GetZoneFromFixedCoords(link->spellFixedRow, link->spellFixedCol);
    if (IsActiveDynamicEquipSpellZone(spellZone))
      return TRUE;
  }

  return FALSE;
}

u8 FieldHasActiveDynamicEquipSpellOnBoard(void)
{
  u8 row;
  u8 col;

  for (row = OPPONENT_BACKROW; row <= PLAYER_BACKROW; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (IsActiveDynamicEquipSpellZone(gFixedZones[row][col]))
        return TRUE;
    }
  }

  return FALSE;
}

void NotifyDynamicEquipFieldChanged(void)
{
  if (!gHideEffectText && FieldHasActiveDynamicEquipSpellOnBoard())
    UpdateDuelGfxExceptField();
}

void OnDynamicEquipZoneAboutToClear(struct DuelCard *zone)
{
  struct DynamicEquipLink *link;

  if (zone != NULL && zone->id == CELESTIAL_SWORD_EATOS)
    ApplyCelestialSwordEatosOnLeave(zone);

  link = FindDynamicEquipForSpellZone(zone);
  if (link != NULL) {
    u8 destroyEquippedMonster = link->spellId == MORPHTRONIC_REPAIR_UNIT;
    u8 reptilanneRageGy = link->spellId == REPTILANNE_RAGE;
    u8 controllerFixed = 0xFF;
    struct DuelCard *targetZone = NULL;

    if (destroyEquippedMonster)
      targetZone = GetZoneFromFixedCoords(link->targetFixedRow, link->targetFixedCol);

    if (reptilanneRageGy) {
      if (link->spellFixedRow == OPPONENT_BACKROW)
        controllerFixed = DUEL_OPPONENT;
      else
        controllerFixed = DUEL_PLAYER;
    }

    EffectEvent_EmitEquipLeave(link->spellId, zone, LinkSpellFixedDuelist(link));
    RemoveDynamicEquipStages(link);
    ClearDynamicEquipLink(link);

    if (reptilanneRageGy)
      ReptilanneRage_OnEquipSentFromField(controllerFixed);

    if (destroyEquippedMonster && targetZone != NULL && targetZone->id != CARD_NONE)
      Duel_DestroyZone(targetZone, ACTIVE_DUELIST, FALSE);
    return;
  }

  link = FindDynamicEquipForTargetZone(zone);
  if (link != NULL) {
    MorphtronicRustyEngine_InflictDestroyBurn(zone);
    DiscardDynamicEquipLink(link);
    return;
  }
}

/* PG42 (Guardian Eatos): the Equip Spell of ownerFixed that is linked to target (an active link whose target cell is target's, and
 * whose Spell zone belongs to ownerFixed). The first link in the table. NULL when there is none, or target is not on a fixed cell. */
struct DuelCard *DynamicEquip_SpellOfTargetFor(const struct DuelCard *target, u8 ownerFixed)
{
  u8 targetRow;
  u8 targetCol;
  u8 i;

  if (target == NULL || ownerFixed > DUEL_OPPONENT)
    return NULL;
  if (!Duel_FindFixedMonsterZone((struct DuelCard *)target, &targetRow, &targetCol))
    return NULL;

  for (i = 0; i < MAX_DYNAMIC_EQUIP_SLOTS; i++) {
    struct DynamicEquipLink *link = &gDynamicEquipLinks[i];
    struct DuelCard *spellZone;

    if (!link->active || link->targetFixedRow != targetRow || link->targetFixedCol != targetCol)
      continue;
    spellZone = gFixedZones[link->spellFixedRow][link->spellFixedCol];
    if (spellZone == NULL || spellZone->id == CARD_NONE)
      continue;
    if (GetDuelistForZone(spellZone) != ownerFixed)
      continue;
    return spellZone;
  }
  return NULL;
}
