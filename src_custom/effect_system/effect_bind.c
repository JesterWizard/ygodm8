#include "global.h"
#include "constants/card_ids.h"
#include "card.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_skeleton.h"
#include "imperial_order.h"

/* Target-bound rules (SK_BIND). A binder is a continuous spell on a backrow zone, or a TRAP_ON_ATTACK trap row whose
 * bind is EFFECT_BIND_UNTIL_END_OF_TURN (it lasts after the trap leaves, until the turn boundary clears it). A binder
 * binds one monster (the target) and the target gets the binder's rule bits through Effect_ZoneHasRule. Slots are indexed by
 * the binder's fixed backrow (0 = PLAYER_BACKROW, 1 = OPPONENT_BACKROW) and its column. Nothing is stored
 * for the target's zone itself: a binding is found from the target's fixed coordinates, so it works for a
 * face-down monster as well. Allocated in asm/ram_map_ewram.s (gEffectBindings).
 */

#define BIND_BACKROWS 2
#define BIND_NO_ROW 0xFF

struct EffectBinding {
  u16 binderId;  /* card id of the binder when bound; CARD_NONE = empty slot */
  u16 targetId;  /* card id of the target when bound */
  u64 rules;     /* EFFECT_RULE_* mask the target gets */
  u8 targetRow;  /* fixed monster row of the target (BIND_NO_ROW if none) */
  u8 targetCol;
  u8 flags;      /* EFFECT_BIND_* */
  u8 unused;
};

extern struct EffectBinding gEffectBindings[BIND_BACKROWS][MAX_ZONES_IN_ROW];

static u8 BinderSlotRow(u8 fixedRow)
{
  return fixedRow == PLAYER_BACKROW ? 0 : 1;
}

static u8 IsBackrowFixedRow(u8 fixedRow)
{
  return fixedRow == PLAYER_BACKROW || fixedRow == OPPONENT_BACKROW;
}

static void ClearSlot(u8 slotRow, u8 col)
{
  struct EffectBinding *slot = &gEffectBindings[slotRow][col];

  slot->binderId = CARD_NONE;
  slot->targetId = CARD_NONE;
  slot->rules = 0;
  slot->targetRow = BIND_NO_ROW;
  slot->targetCol = 0;
  slot->flags = 0;
}

/* The binder's zone (fixed row / column of a slot) when it still holds the binder's card id face-up. */
static const struct DuelCard *BinderZoneOfSlot(u8 slotRow, u8 col)
{
  u8 fixedRow = slotRow == 0 ? PLAYER_BACKROW : OPPONENT_BACKROW;

  return gFixedZones[fixedRow][col];
}

/* A binding is active while binder and target are both still in their recorded zones. An END_OF_TURN binding needs only
 * the target (its binder may have resolved and gone), until the turn boundary clears it. */
static u8 SlotIsActive(u8 slotRow, u8 col)
{
  const struct EffectBinding *slot = &gEffectBindings[slotRow][col];
  const struct DuelCard *binder;
  const struct DuelCard *target;

  if (slot->binderId == CARD_NONE || slot->targetRow == BIND_NO_ROW)
    return FALSE;

  if (!(slot->flags & EFFECT_BIND_UNTIL_END_OF_TURN)) {
    binder = BinderZoneOfSlot(slotRow, col);
    if (binder == NULL || binder->id != slot->binderId)
      return FALSE;
    if (!EffectZone_IsFaceUpForEffects(binder))
      return FALSE;
    if (IsImperialOrderNegatingSpell(slot->binderId))
      return FALSE;
  }

  target = gFixedZones[slot->targetRow][slot->targetCol];
  return target != NULL && target->id == slot->targetId && target->id != CARD_NONE;
}

u8 EffectBind_Record(struct DuelCard *binder, struct DuelCard *target, u64 rules, u8 flags)
{
  u8 binderRow;
  u8 binderCol;
  u8 targetRow;
  u8 targetCol;
  struct EffectBinding *slot;

  if (binder == NULL || target == NULL || binder->id == CARD_NONE || target->id == CARD_NONE)
    return FALSE;
  if (!Duel_FindFixedZone(binder, &binderRow, &binderCol) || !IsBackrowFixedRow(binderRow))
    return FALSE;
  if (!Duel_FindFixedMonsterZone(target, &targetRow, &targetCol))
    return FALSE;

  slot = &gEffectBindings[BinderSlotRow(binderRow)][binderCol];
  slot->binderId = binder->id;
  slot->targetId = target->id;
  slot->rules = rules;
  slot->targetRow = targetRow;
  slot->targetCol = targetCol;
  slot->flags = flags;
  return TRUE;
}

u8 EffectBind_ZoneHasRule(const struct DuelCard *zone, u64 rule)
{
  u8 fixedRow;
  u8 fixedCol;
  u8 slotRow;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE || rule == 0)
    return FALSE;
  if (!Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &fixedCol))
    return FALSE;

  for (slotRow = 0; slotRow < BIND_BACKROWS; slotRow++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      const struct EffectBinding *slot = &gEffectBindings[slotRow][col];

      if (!(slot->rules & rule))
        continue;
      if (slot->targetRow != fixedRow || slot->targetCol != fixedCol)
        continue;
      if (SlotIsActive(slotRow, col))
        return TRUE;
    }
  }
  return FALSE;
}

void Effect_OnZoneLeave(struct DuelCard *zone)
{
  u8 fixedRow;
  u8 fixedCol;
  u8 slotRow;
  u8 col;

  if (zone == NULL || zone->id == CARD_NONE)
    return;

  /* The binder itself leaves: its binding ends (an END_OF_TURN binding lasts to the turn boundary). */
  if (Duel_FindFixedZone(zone, &fixedRow, &fixedCol) && IsBackrowFixedRow(fixedRow)) {
    slotRow = BinderSlotRow(fixedRow);
    if (gEffectBindings[slotRow][fixedCol].binderId == zone->id
        && !(gEffectBindings[slotRow][fixedCol].flags & EFFECT_BIND_UNTIL_END_OF_TURN))
      ClearSlot(slotRow, fixedCol);
  }

  /* The target leaves: its bindings end, and a binder with EFFECT_BIND_DESTROY_SELF goes too. */
  if (!Duel_FindFixedMonsterZone(zone, &fixedRow, &fixedCol))
    return;

  for (slotRow = 0; slotRow < BIND_BACKROWS; slotRow++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      struct EffectBinding *slot = &gEffectBindings[slotRow][col];
      struct DuelCard *binder;
      u16 binderId;
      u8 destroyBinder;
      u8 binderOwner;

      if (slot->binderId == CARD_NONE)
        continue;
      if (slot->targetRow != fixedRow || slot->targetCol != fixedCol)
        continue;

      destroyBinder = (slot->flags & EFFECT_BIND_DESTROY_SELF) != 0;
      binderId = slot->binderId;
      /* Duel_DestroyZone takes a turn-relative duelist: the binder's owner is the active one when it is their turn. */
      binderOwner = (slotRow == 0 ? DUEL_PLAYER : DUEL_OPPONENT) == WhoseTurn() ? ACTIVE_DUELIST : INACTIVE_DUELIST;
      binder = gFixedZones[slotRow == 0 ? PLAYER_BACKROW : OPPONENT_BACKROW][col];
      ClearSlot(slotRow, col);

      /* Like the other per-card leave hooks, the binder is not destroyed while the AI simulation runs. */
      if (destroyBinder && !gHideEffectText && binder != NULL && binder->id == binderId)
        Duel_DestroyZone(binder, binderOwner, TRUE);
    }
  }
}

/* Turn boundary: the END_OF_TURN bindings end. */
void EffectBind_OnTurnBoundary(void)
{
  u8 slotRow;
  u8 col;

  for (slotRow = 0; slotRow < BIND_BACKROWS; slotRow++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gEffectBindings[slotRow][col].flags & EFFECT_BIND_UNTIL_END_OF_TURN)
        ClearSlot(slotRow, col);
    }
  }
}

void EffectBind_ResetAll(void)
{
  u8 slotRow;
  u8 col;

  for (slotRow = 0; slotRow < BIND_BACKROWS; slotRow++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++)
      ClearSlot(slotRow, col);
  }
}
