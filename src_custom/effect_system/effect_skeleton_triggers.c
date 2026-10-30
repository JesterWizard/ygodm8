#include "global.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_events.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "imperial_order.h"

/* Trigger guards for trigger entries in tools/effect_scripts_manifest.json (generator templates).
 * Every guard is an EffectCheckFn. Rows are turn-relative (gTurnZones[ACTIVE_* / INACTIVE_*]).
 * The owner is ctx->effect->cardId. A guard that finds the owner sets ctx->zone so that
 * ResolveController (effect.c) picks the owner's duelist, and EffectOp_RunScript uses that zone.
 */

/* Face-up zone holding cardId on one turn row, or NULL. *skip counts the matches to pass first: 0 returns the first
 * match; each match passed decrements it. Per-copy turn rows (EFFECT_FLAG_PER_COPY) pass copyIndex this way. */
static struct DuelCard *FaceUpZoneOnRow(u16 cardId, u8 turnRow, u8 *skip)
{
  u8 col;
  struct DuelCard *zone;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    zone = gTurnZones[turnRow][col];
    if (zone == NULL || zone->id != cardId || !EffectZone_IsFaceUpForEffects(zone))
      continue;
    if (*skip == 0)
      return zone;
    (*skip)--;
  }
  return NULL;
}

/* The copyIndex-th (0-based) face-up owner on one side: the monster row is counted first, then the backrow. Copy 0 is
 * the zone the single-owner lookup returned before per-copy rows existed. */
static struct DuelCard *FaceUpOwnerOnSide(u16 cardId, u8 monsterRow, u8 backRow, u8 copyIndex)
{
  u8 skip = copyIndex;
  struct DuelCard *zone = FaceUpZoneOnRow(cardId, monsterRow, &skip);

  if (zone == NULL)
    zone = FaceUpZoneOnRow(cardId, backRow, &skip);
  return zone;
}

/* Field row (turn row 0..3) holding zone, or FALSE. */
static u8 FieldRowOfZone(const struct DuelCard *zone, u8 *outRow)
{
  u8 row;
  u8 col;

  for (row = INACTIVE_DUELIST_BACKROW; row <= ACTIVE_DUELIST_BACKROW; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      if (gTurnZones[row][col] == zone) {
        *outRow = row;
        return TRUE;
      }
    }
  }
  return FALSE;
}

/* Trigger on the owner's own event: the event card is the owner, sitting in its zone. */
u8 EffectCond_SkelSelfEvent(struct EffectCtx *ctx)
{
  u16 owner = ctx->effect->cardId;

  if (owner == CARD_NONE || ctx->event == NULL)
    return FALSE;
  if (ctx->event->cardId != owner)
    return FALSE;
  if (ctx->event->zone == NULL || ctx->event->zone->id != owner)
    return FALSE;
  return TRUE;
}

/* ON_SUMMON: as SelfEvent, and the summoned card must be face-up. A face-down Set does not fire its
 * summon effect (the summon emit sites also run for Sets). */
u8 EffectCond_SkelSelfSummoned(struct EffectCtx *ctx)
{
  if (!EffectCond_SkelSelfEvent(ctx))
    return FALSE;
  return EffectZone_IsFaceUpForEffects(ctx->event->zone) ? TRUE : FALSE;
}

/* ON_TURN_STANDBY after WhoseTurn switched: the owner must belong to the duelist whose turn starts. An
 * Imperial Order on the field negates a Spell's effects, so its turn trigger does not run either. */
u8 EffectCond_SkelStandby(struct EffectCtx *ctx)
{
  struct DuelCard *zone = FaceUpOwnerOnSide(ctx->effect->cardId, ACTIVE_DUELIST_MONSTER_ROW,
                                            ACTIVE_DUELIST_BACKROW, ctx->copyIndex);

  if (zone == NULL || IsImperialOrderNegatingSpell(ctx->effect->cardId))
    return FALSE;
  ctx->zone = zone;
  return TRUE;
}

/* ON_TURN_STANDBY: the owner must belong to the duelist whose turn just ended (and not be negated, as above). */
u8 EffectCond_SkelEndPhase(struct EffectCtx *ctx)
{
  struct DuelCard *zone = FaceUpOwnerOnSide(ctx->effect->cardId, INACTIVE_DUELIST_MONSTER_ROW,
                                            INACTIVE_DUELIST_BACKROW, ctx->copyIndex);

  if (zone == NULL || IsImperialOrderNegatingSpell(ctx->effect->cardId))
    return FALSE;
  ctx->zone = zone;
  return TRUE;
}

/* ON_CARD_ACTIVATE (spell / trap): the owner must be face-up on the duelist who did not activate. */
u8 EffectCond_SkelOppActivate(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  struct DuelCard *zone;
  u8 activatorIsActive = TRUE;
  u8 row;

  if (ev == NULL)
    return FALSE;
  if (!(ev->flags & (EFFECT_EVENT_ACTIVATE_SPELL | EFFECT_EVENT_ACTIVATE_TRAP)))
    return FALSE;

  /* Activator: the duelist whose field row holds the activating card (assume the turn duelist). */
  if (ev->zone != NULL && FieldRowOfZone(ev->zone, &row))
    activatorIsActive = (row == ACTIVE_DUELIST_MONSTER_ROW || row == ACTIVE_DUELIST_BACKROW);

  if (activatorIsActive)
    zone = FaceUpOwnerOnSide(ctx->effect->cardId, INACTIVE_DUELIST_MONSTER_ROW,
                             INACTIVE_DUELIST_BACKROW, 0);
  else
    zone = FaceUpOwnerOnSide(ctx->effect->cardId, ACTIVE_DUELIST_MONSTER_ROW,
                             ACTIVE_DUELIST_BACKROW, 0);

  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return TRUE;
}

/* PERMANENT (permanent scan): the scanned zone must be the owner, face-up, on a field row. */
u8 EffectCond_SkelPermanent(struct EffectCtx *ctx)
{
  u8 row = gActiveEffect.turnRow;
  u8 col = gActiveEffect.col;
  struct DuelCard *zone;

  /* Turn rows 0..3 are the field; 4 is the hand and 6 / 7 the graveyards. */
  if (row > ACTIVE_DUELIST_BACKROW || col >= MAX_ZONES_IN_ROW)
    return FALSE;

  zone = gTurnZones[row][col];
  if (zone == NULL || zone->id != ctx->effect->cardId || !EffectZone_IsFaceUpForEffects(zone))
    return FALSE;

  ctx->zone = zone;
  return TRUE;
}

/* ACTIVATE / IGNITION: the script gate passes and every targeting step can find a target. */
u8 EffectCond_SkeletonGate(struct EffectCtx *ctx)
{
  const struct EffectScript *script;
  struct EffectRunCtx run;
  u8 i;

  if (!EffectCond_ScriptGate(ctx))
    return FALSE;
  if (!Effect_ScriptRunFor(ctx, &script, &run))
    return FALSE;

  for (i = 0; i < script->stepCount; i++) {
    if (script->steps[i].op == EFFECT_SCRIPT_END)
      break;
    if (!EffectSkeleton_StepHasTarget(&script->steps[i], &run))
      return FALSE;
  }
  return TRUE;
}
