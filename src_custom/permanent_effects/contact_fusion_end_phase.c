#include "global.h"
#include "common-chax.h"
#include "configs/runtime.h"
#include "constants/card_ids.h"
#include "contact_fusion_end_phase.h"
#include "duel_helpers.h"
#include "dynamic_equip.h"
#include "effect_events.h"
#include "instant_neo_space.h"

void ClearZone(struct DuelCard *zone);
void ExtraDeck_AddCard(u16 cardId);
void UpdateDuelGfxExceptField(void);

static const char sNeosName[] APPEND_RODATA = "Neos";

/* The Neos Fusions that return to the Extra Deck at the End Phase are the Contact Fusions whose approved text has the End Phase
 * return clause (Air, Aqua, Chaos, Cosmo, Dark, Flare, Glow, Grand, Magma, Nebula, Storm). The Neos Fusions below have a Neos
 * name but no End Phase return in their text, so they stay on the field. */
static const u16 sNoEndPhaseReturnNeosFusions[] APPEND_RODATA = {
  ELEMENTAL_HERO_BRAVE_NEOS,
  ELEMENTAL_HERO_NEOS_KLUGER,
  ELEMENTAL_HERO_SHINING_NEOS_WINGMAN,
  EVIL_HERO_NEOS_LORD,
  ARMED_NEOS,
  ELEMENTAL_HERO_MARINE_NEOS,
};

static u8 IsContactFusionNeos(u16 cardId)
{
  u8 i;

  if (cardId == CARD_NONE || cardId == ELEMENTAL_HERO_NEOS)
    return FALSE;
  for (i = 0; i < ARRAY_COUNT(sNoEndPhaseReturnNeosFusions); i++) {
    if (cardId == sNoEndPhaseReturnNeosFusions[i])
      return FALSE;
  }

  if (GetTypeGroup(cardId) != TYPE_GROUP_MONSTER)
    return FALSE;

  SetCardInfo(cardId);
  if (gCardInfo.color != FUSION_CARD)
    return FALSE;

  return Duel_CardNameContains(cardId, sNeosName);
}

static u8 ShouldKeepOnField(const struct DuelCard *zone)
{
  if (InstantNeoSpace_PreventsEndPhaseExtraDeckReturn(zone))
    return TRUE;
  return FALSE;
}

static void ReturnZoneToExtraDeck(struct DuelCard *zone)
{
  u16 cardId;

  if (zone == NULL || zone->id == CARD_NONE)
    return;

  cardId = zone->id;
  EffectEvent_ClearZoneNoSend(zone);
  NotifyDynamicEquipFieldChanged();
  EffectEvent_EmitSimple(EFFECT_EVENT_ON_LEAVE_FIELD, cardId, NULL);
  EffectEvent_EmitSimple(EFFECT_EVENT_ON_FIELD_CHANGE, CARD_NONE, NULL);

  if (gRuntimeConfig.enable_extra_deck)
    ExtraDeck_AddCard(cardId);
}

void TryReturnContactFusionsAtEndPhase(void)
{
  u8 fixed;
  u8 col;
  u8 returned = FALSE;

  for (fixed = DUEL_PLAYER; fixed <= DUEL_OPPONENT; fixed++) {
    u8 row = Duel_FixedMonsterRowForDuelist(fixed);

    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      struct DuelCard *zone = gFixedZones[row][col];

      if (zone == NULL || !IsContactFusionNeos(zone->id))
        continue;
      if (ShouldKeepOnField(zone))
        continue;

      Duel_ShowEffectTextTyped(zone->id, 8);
      if (IsDuelOver() == TRUE)
        return;

      ReturnZoneToExtraDeck(zone);
      returned = TRUE;
      if (IsDuelOver() == TRUE)
        return;
    }
  }

  if (returned)
    UpdateDuelGfxExceptField();
}
