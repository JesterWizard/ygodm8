#include "global.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect_skeleton.h"

void UpdateDuelGfxExceptField(void);
extern u8 gAiSimInBatch;

/* SK_TAKE_CONTROL until END_OF_TURN: the monsters taken for this turn only. Each slot holds the fixed cell the monster sits in
 * (row and column), its card id, and the fixed duelist whose side it goes back to. The slots are read at the turn
 * boundary after the End Phase, next to the delayed destroys (TryActivatingTurnEffects__Replacement, turn_effect_hooks.c), so a
 * monster returns at the end of the turn it was taken. A slot is not written in the AI batch simulation (the simulation restores
 * the duel, and a slot would survive it). */

u16 gEffectControlReturnIds[EFFECT_CONTROL_RETURN_SLOTS];
u16 gEffectControlReturnCells[EFFECT_CONTROL_RETURN_SLOTS];
u8 gEffectControlReturnOwners[EFFECT_CONTROL_RETURN_SLOTS];

/* PG25: a monster taken by an END_OF_TURN SK_TAKE_CONTROL with "direct_attack". The mark is the EFFECT_CONTROL_DIRECT_BIT of its return
 * slot (gEffectControlReturnOwners), found by its card id and fixed cell. willChangeSides is NOT used: the vanilla ReturnMonstersToOwner
 * (src/duel/return_monster.c) returns every willChangeSides monster at the turn boundary, so a second return flag would move the monster
 * twice. Only this skeleton return (EffectSkeleton_RunControlReturns) gives the monster back. */
u8 EffectSkeleton_TakenMonsterAttacksDirectly(const struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;
  u8 slot;
  u16 cell;

  if (zone == NULL || zone->id == CARD_NONE || !Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &fixedCol))
    return FALSE;
  cell = (u16)(fixedRow | (fixedCol << 8));
  for (slot = 0; slot < EFFECT_CONTROL_RETURN_SLOTS; slot++) {
    if (gEffectControlReturnIds[slot] == zone->id && gEffectControlReturnCells[slot] == cell
        && (gEffectControlReturnOwners[slot] & EFFECT_CONTROL_DIRECT_BIT) != 0)
      return TRUE;
  }
  return FALSE;
}

u8 EffectSkeleton_ControlReturnHasSlot(void)
{
  u8 slot;

  for (slot = 0; slot < EFFECT_CONTROL_RETURN_SLOTS; slot++) {
    if (gEffectControlReturnIds[slot] == CARD_NONE)
      return TRUE;
  }
  return FALSE;
}

/* Records one taken monster at its new fixed cell. FALSE when every slot is in use (the monster is then not recorded, and the
 * caller must not take it). */
u8 EffectSkeleton_RecordControlReturn(u8 fixedRow, u8 fixedCol, u16 cardId, u8 ownerFixed)
{
  u8 slot;

  if (cardId == CARD_NONE || fixedRow >= 5 || fixedCol >= MAX_ZONES_IN_ROW)
    return FALSE;

  for (slot = 0; slot < EFFECT_CONTROL_RETURN_SLOTS; slot++) {
    if (gEffectControlReturnIds[slot] != CARD_NONE)
      continue;
    gEffectControlReturnIds[slot] = cardId;
    gEffectControlReturnCells[slot] = (u16)(fixedRow | (fixedCol << 8));
    gEffectControlReturnOwners[slot] = ownerFixed;
    return TRUE;
  }
  return FALSE;
}

void EffectSkeleton_ResetControlReturns(void)
{
  u8 slot;

  for (slot = 0; slot < EFFECT_CONTROL_RETURN_SLOTS; slot++) {
    gEffectControlReturnIds[slot] = CARD_NONE;
    gEffectControlReturnCells[slot] = 0;
    gEffectControlReturnOwners[slot] = 0;
  }
}

/* End of the turn: each slot whose cell still holds its card goes back to the side it came from. A full row sends the monster to
 * that duelist's graveyard (the same send the engine uses for a monster with no field to return to). The slot is cleared before
 * the move, so a return never runs twice. */
void EffectSkeleton_RunControlReturns(void)
{
  u8 slot;
  u8 changed = FALSE;

  for (slot = 0; slot < EFFECT_CONTROL_RETURN_SLOTS; slot++) {
    u16 cardId = gEffectControlReturnIds[slot];
    u8 fixedRow = (u8)(gEffectControlReturnCells[slot] & 0xFF);
    u8 fixedCol = (u8)(gEffectControlReturnCells[slot] >> 8);
    u8 ownerTurn;
    struct DuelCard *zone;

    if (cardId == CARD_NONE)
      continue;

    gEffectControlReturnIds[slot] = CARD_NONE;
    if (fixedRow >= 5 || fixedCol >= MAX_ZONES_IN_ROW)
      continue;

    zone = gFixedZones[fixedRow][fixedCol];
    if (zone == NULL || zone->id != cardId)
      continue;

    ownerTurn = Duel_TurnDuelistForFixedDuelist(gEffectControlReturnOwners[slot] & ~EFFECT_CONTROL_DIRECT_BIT);
    if (Duel_TakeControlZone(zone, ownerTurn) == NULL) {
      ClearZoneAndSendMonToGraveyard(zone, ownerTurn);
      Duel_NotifyFixedMonsterRowChanged(fixedRow);
    }
    changed = TRUE;
    if (IsDuelOver() == TRUE)
      break;
  }

  if (changed && !gAiSimInBatch)
    UpdateDuelGfxExceptField();
}

/* PG26 (Monster Recovery's "owned by you"): TRUE when the card is not the opponent's. willChangeSides marks a card the vanilla game
 * returns to its owner; a control-return slot (SK_TAKE_CONTROL END_OF_TURN) marks a monster taken from the other side. A hand card has
 * no slot, so only willChangeSides applies to it. */
u8 EffectSkeleton_ZoneOwnedBySelf(const struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;
  u8 slot;
  u16 cell;

  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (zone->willChangeSides)
    return FALSE;
  if (!Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &fixedCol))
    return TRUE;
  cell = (u16)(fixedRow | (fixedCol << 8));
  for (slot = 0; slot < EFFECT_CONTROL_RETURN_SLOTS; slot++) {
    if (gEffectControlReturnIds[slot] == zone->id && gEffectControlReturnCells[slot] == cell)
      return FALSE;
  }
  return TRUE;
}
