#include "global.h"
#include "common-chax.h"
#include "ai_spell_targets.h"
#include "card.h"
#include "constants/card_ids.h"
#include "constants/spell_effects.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect.h"
#include "monster_reborn.h"

static u8 TurnBackrowHasAnyCard(u8 turnBackrowRow)
{
  return NumEmptyZonesInRow(gTurnZones[turnBackrowRow]) != MAX_ZONES_IN_ROW;
}

static u8 FieldHasDestroyableSpellTrapBoardState(void)
{
  return NumEmptyZonesAndGodCardsInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW])
             == MAX_ZONES_IN_ROW
      && (NumEmptyZonesAndGodCardsInRow(gTurnZones[INACTIVE_DUELIST_MONSTER_ROW])
              != MAX_ZONES_IN_ROW
          || TurnBackrowHasAnyCard(INACTIVE_DUELIST_BACKROW)
          || TurnBackrowHasAnyCard(ACTIVE_DUELIST_BACKROW));
}

/* TRAP_MANUAL_ACTIVATE: a face-down Trap in zone the AI may activate from its backrow, as it would a Set Spell.
 * Read-only: Effect_QueryManualTrap only runs the OPT and gate checks of the manual rows. */
u8 AiIsManualTrapReady(struct DuelCard *zone)
{
  u16 id = zone->id;

  if (id == CARD_NONE)
    return FALSE;
  if (GetTypeGroup(id) != TYPE_GROUP_TRAP)
    return FALSE;
  if (!Effect_HasManualTrap(id))
    return FALSE;
  if (zone->isFaceUp != FALSE)
    return FALSE;
  if (Duel_IsCardActivationBlocked(id))
    return FALSE;

  return Effect_QueryManualTrap(id, zone) == EFFECT_SHOULD_YES;
}

/* PG31 (Wave-Motion Cannon): a Spell with a SPELL_IGNITION row is offered from its zone only when its own gate passes (the
 * charged zone's ignition row; a zero counter is no target). Effect_QueryShouldActivateAt is the same gate the player's A press
 * uses, so the AI cannot pick an activation the activation path refuses. Other Spells keep the vanilla target check. */
u8 AiSpellZoneCanActivate(struct DuelCard *zone)
{
  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  /* PG32: a face-up Spell in a backrow zone is already activated (a Set Spell is face-down until it activates). Only a
   * SPELL_IGNITION row (a second activation of the same card) is offered from a face-up zone; any other face-up Spell (a
   * stays_on_field Continuous Spell such as Morale Boost) would be re-offered every turn, and its activation does nothing. */
  if (zone->isFaceUp != FALSE && !Effect_HasSpellIgnition(zone->id))
    return FALSE;
  if (Effect_HasSpellIgnition(zone->id))
    return Effect_QueryShouldActivateAt(zone->id, EFFECT_KIND_SPELL, zone) == EFFECT_SHOULD_YES;
  return AiNormalSpellHasActivationTargets(zone->id);
}

/* Zone form of the activation targets: a manual Trap uses its gate, a Spell uses AiNormalSpellHasActivationTargets.
 * A Trap that is not a manual Trap is never an activation target here. */
u8 AiActivateZoneHasTargets(struct DuelCard *zone)
{
  if (zone->id == CARD_NONE)
    return FALSE;
  if (GetTypeGroup(zone->id) == TYPE_GROUP_TRAP)
    return AiIsManualTrapReady(zone);
  return AiSpellZoneCanActivate(zone);
}

/* Match vanilla AI target checks for board-wipe normals (see src/duel/ai.c). */
u8 AiNormalSpellHasActivationTargets(u16 cardId)
{
  if (cardId == CARD_NONE)
    return FALSE;

  if (Duel_IsCardActivationBlocked(cardId))
    return FALSE;

  SetCardInfo(cardId);

  switch (gCardInfo.spellEffect) {
  case SPELL_EFFECT_RAIGEKI:
    return NumEmptyZonesAndGodCardsInRow(gTurnZones[INACTIVE_DUELIST_MONSTER_ROW])
        != MAX_ZONES_IN_ROW;
  case SPELL_EFFECT_DARK_HOLE:
    return NumEmptyZonesAndGodCardsInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW])
            == MAX_ZONES_IN_ROW
        && NumEmptyZonesAndGodCardsInRow(gTurnZones[INACTIVE_DUELIST_MONSTER_ROW])
            != MAX_ZONES_IN_ROW;
  case SPELL_EFFECT_HEAVY_STORM:
    return NumEmptyZonesAndGodCardsInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW])
            == MAX_ZONES_IN_ROW
        && FieldHasDestroyableSpellTrapBoardState();
  case SPELL_EFFECT_HARPIES_FEATHER_DUSTER:
    return TurnBackrowHasAnyCard(INACTIVE_DUELIST_BACKROW);
  case SPELL_EFFECT_CHANGE_OF_HEART:
  case SPELL_EFFECT_BRAIN_CONTROL:
    return NumEmptyZonesInRow(gTurnZones[ACTIVE_DUELIST_MONSTER_ROW]) > 0
        && NumEmptyZonesAndGodCardsInRow(gTurnZones[INACTIVE_DUELIST_MONSTER_ROW])
            != MAX_ZONES_IN_ROW;
  case SPELL_EFFECT_MONSTER_REBORN:
    return CanActivateMonsterReborn();
  case SPELL_EFFECT_SPELLBINDING_CIRCLE:
  case SPELL_EFFECT_SHADOW_SPELL:
    /* Vanilla before: disable when inactive monster row empty. */
    return NumEmptyZonesInRow(gTurnZones[INACTIVE_DUELIST_MONSTER_ROW])
        != MAX_ZONES_IN_ROW;
  case SPELL_EFFECT_DARK_PIERCING_LIGHT: {
    u8 col;

    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      struct DuelCard *zone = gTurnZones[INACTIVE_DUELIST_MONSTER_ROW][col];

      if (zone->id != CARD_NONE && !zone->isFaceUp)
        return TRUE;
    }
    return FALSE;
  }
  default:
    return TRUE;
  }
}
