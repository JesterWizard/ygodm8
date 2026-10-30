#include "global.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "duel.h"
#include "effect.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "alluring_mirror_split.h"
#include "amazoness_call.h"
#include "amazoness_village.h"
#include "amazoness_fighting_spirit.h"
#include "all_out_attacks.h"
#include "ancient_gear_castle.h"
#include "ancient_gear_tank.h"
#include "arcane_barrier.h"
#include "aroma_garden.h"
#include "aroma_gardening.h"
#include "backfire.h"
#include "celestial_sword_eatos.h"
#include "clock_tower_prison.h"
#include "colosseum_cage_of_the_gladiator_beasts.h"
#include "dark_city_at_midnight.h"
#include "dark_magical_circle.h"
#include "dark_magician_circle.h"
#include "elemental_hero_inferno.h"
#include "geartown.h"
#include "morphtronic_map.h"
#include "morphtronic_monitron.h"
#include "harpies_hunting_ground.h"
#include "pandemonium.h"
#include "skyscraper.h"
#include "soul_levy.h"
#include "supreme_kings_castle.h"
#include "thumbs_down.h"
#include "linked_revive_trap.h"
#include "shining_sarcophagus.h"

/* Build-time Effect registry (tools/generate_effect_scripts.py):
 *   sEffectRegistry[]     every struct Effect row, sorted by cardId
 *   sEffectEventRows[]    TRIGGER/CONTINUOUS row indices, grouped by event
 *   sEffectEventStart[]   prefix offsets into sEffectEventRows
 *   EFFECT_REGISTRY_KIND_MASK, EFFECT_REGISTRY_COUNT
 * The rows live in ROM as const data; no runtime index is built. */
#include "../generated/effect_registry.inc"

/* Hand-authored operations referenced by "effects" rows in the manifest. */
enum DuelActionResult EffectOp_DamageCalcAtkBoosts(struct EffectCtx *ctx)
{
  (void)ctx;
  ApplyElementalHeroInfernoBattleAtkBoost();
  ApplySkyscraperBattleAtkBoost();
  ApplySupremeKingsCastleBattleAtkBoost();
  ApplyAmazonessFightingSpiritBattleAtkBoost();
  return DUEL_ACTION_OK;
}

enum DuelActionResult EffectOp_ClearAmazonessCallMultiAttack(struct EffectCtx *ctx)
{
  (void)ctx;
  ClearAmazonessCallMultiAttackState();
  return DUEL_ACTION_OK;
}

/* Script for the row: direct index when the generator attached one, else cardId+kind search. */
static const struct EffectScript *ScriptForCtx(struct EffectCtx *ctx)
{
  if (ctx->effect != NULL && ctx->effect->scriptIndex != EFFECT_SCRIPT_INDEX_NONE)
    return EffectScript_GetByIndex(ctx->effect->scriptIndex);
  return EffectScript_Find(ctx->cardId, ctx->kind);
}

u8 EffectCond_ScriptGate(struct EffectCtx *ctx)
{
  const struct EffectScript *script;

  if (ctx == NULL || ctx->cardId == CARD_NONE)
    return FALSE;

  script = ScriptForCtx(ctx);
  if (script == NULL)
    return FALSE;

  if (script->canActivate != NULL && !script->canActivate())
    return FALSE;

  return TRUE;
}

/* Turn row of a gActiveEffect scan: the active duelist's rows and hand/graveyard own by ACTIVE. */
static u8 ActiveEffectRowController(u8 turnRow)
{
  switch (turnRow) {
  case ACTIVE_DUELIST_MONSTER_ROW:
  case ACTIVE_DUELIST_BACKROW:
  case ACTIVE_DUELIST_HAND:
  case 6: /* gActiveEffect: active duelist graveyard */
    return ACTIVE_DUELIST;
  default:
    return INACTIVE_DUELIST;
  }
}

/* Field row (turn row 0..3) holding zone, in the monster / backrow of either duelist. */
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

/* Turn-relative duelist for an absolute duelist (DUEL_PLAYER / DUEL_OPPONENT, as ev->controller). */
static u8 TurnDuelistOfFixed(u8 fixedDuelist)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[fixedDuelist])
    return ACTIVE_DUELIST;
  return INACTIVE_DUELIST;
}

/* Backrow zone (either duelist's): the zone a trap resolves from. */
static u8 IsBackrowZone(const struct DuelCard *zone)
{
  u8 row;

  if (!FieldRowOfZone(zone, &row))
    return FALSE;
  return row == INACTIVE_DUELIST_BACKROW || row == ACTIVE_DUELIST_BACKROW;
}

/* The attacker a battle-damage event names (TRAP_ON_DIRECT_DAMAGE_TAKEN): its dealing monster. Other events keep the
 * attack window's origin (gTrapEffectData), which the ATTACKER steps read when attackerFromEvent is FALSE. */
static void SetRunAttackerFromEvent(struct EffectRunCtx *run, const struct EffectCtx *ctx)
{
  run->attacker = NULL;
  run->attackerFromEvent = FALSE;
  if (ctx->event != NULL && ctx->event->type == EFFECT_EVENT_ON_BATTLE_DAMAGE) {
    run->attacker = ctx->event->zone;
    run->attackerFromEvent = TRUE;
  }
}

/* The event's payload for "target": "EVENT" and who EVENT_CONTROLLER (effect_skeleton.h). The duelist is turn-relative, or
 * 0xFF when the event names none (an event with no fixed controller). No event: NULL, CARD_NONE and 0xFF. */
static void SetRunEvent(struct EffectRunCtx *run, const struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  run->eventZone = NULL;
  run->eventCardId = CARD_NONE;
  run->eventDuelist = 0xFF;
  if (ev == NULL)
    return;
  run->eventZone = ev->zone;
  run->eventCardId = ev->cardId;
  if (ev->controller <= DUEL_OPPONENT)
    run->eventDuelist = TurnDuelistOfFixed(ev->controller);
}

/* Duelist (turn-relative) who controls the card that owns ctx, and its zone when known.
 * Traps resolve on the opponent's turn, so their controller is INACTIVE. */
static u8 ResolveController(struct EffectCtx *ctx, struct DuelCard **outZone)
{
  u8 controller = ACTIVE_DUELIST;
  struct DuelCard *zone = NULL;
  u8 row;

  switch (ctx->kind) {
  case EFFECT_KIND_SPELL:
    controller = ACTIVE_DUELIST;
    zone = gTurnZones[gSpellEffectData.row1][gSpellEffectData.col1];
    break;
  case EFFECT_KIND_TRAP:
    /* The trap being resolved sits in the inactive duelist's backrow (see trap_effects_hooks.c). */
    controller = INACTIVE_DUELIST;
    if (gTrapEffectData.trapZoneCol < MAX_ZONES_IN_ROW)
      zone = gTurnZones[INACTIVE_DUELIST_BACKROW][gTrapEffectData.trapZoneCol];
    break;
  case EFFECT_KIND_ACTIVATED:
    controller = ACTIVE_DUELIST;
    zone = gFixedZones[gMonEffect.row][gMonEffect.zone];
    break;
  case EFFECT_KIND_PERMANENT:
  case EFFECT_KIND_TURN:
    controller = ActiveEffectRowController(gActiveEffect.turnRow);
    if (gActiveEffect.turnRow <= ACTIVE_DUELIST_HAND && gActiveEffect.col < MAX_ZONES_IN_ROW)
      zone = gTurnZones[gActiveEffect.turnRow][gActiveEffect.col];
    else if (gActiveEffect.turnRow == 5 && gActiveEffect.col < MAX_ZONES_IN_ROW)
      zone = gTurnHands[INACTIVE_DUELIST][gActiveEffect.col];
    break;
  default:
    break;
  }

  /* Zone carried by the context wins: an event's zone or a trigger guard's owner zone. Its field
   * row decides the duelist. Off the field (e.g. a graveyard zone) the event's absolute controller
   * is used instead, so event rows never fall back to the gActiveEffect turn row. */
  if (ctx->zone != NULL) {
    zone = ctx->zone;
    if (FieldRowOfZone(zone, &row))
      controller = ActiveEffectRowController(row);
    else if (ctx->event != NULL && ctx->event->controller <= DUEL_OPPONENT)
      controller = TurnDuelistOfFixed(ctx->event->controller);
  } else if (ctx->event != NULL && ctx->event->controller <= DUEL_OPPONENT) {
    controller = TurnDuelistOfFixed(ctx->event->controller);
  }

  *outZone = zone;
  return controller;
}

/* LAST CARD at the start of a run: an ON_BATTLE_DESTROYS run starts with the battle loser (the event's param, owned by
 * the event's fixed duelist, the loser's side). Other runs start with no last card. A run with no storage (last NULL, the
 * target gate) keeps none. */
static void SetRunLastCard(struct EffectRunCtx *run, const struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  if (run->last == NULL)
    return;
  EffectLastCard_Clear(run->last);
  if (ev != NULL && ev->type == EFFECT_EVENT_ON_BATTLE_DESTROYS && ev->param != CARD_NONE)
    EffectLastCard_Set(run->last, ev->param, ev->flags);
}

u8 Effect_ScriptRunFor(struct EffectCtx *ctx, const struct EffectScript **outScript,
                       struct EffectRunCtx *run)
{
  const struct EffectScript *script;
  struct DuelCard *zone = NULL;

  if (ctx == NULL || outScript == NULL || run == NULL)
    return FALSE;

  script = ScriptForCtx(ctx);
  if (script == NULL)
    return FALSE;

  run->controller = ResolveController(ctx, &zone);
  run->cardId = script->cardId;
  run->source = zone;
  run->last = NULL;
  run->prior = NULL;
  SetRunAttackerFromEvent(run, ctx);
  SetRunEvent(run, ctx);
  *outScript = script;
  return TRUE;
}

enum DuelActionResult EffectOp_RunScript(struct EffectCtx *ctx)
{
  const struct EffectScript *script;
  struct DuelCard *zone = NULL;
  struct EffectRunCtx run;
  struct EffectLastCard last;
  struct EffectPriorCount prior;
  u8 cancelled = FALSE;

  if (ctx == NULL)
    return DUEL_ACTION_INVALID;

  script = ScriptForCtx(ctx);
  if (script == NULL)
    return DUEL_ACTION_INVALID;

  run.controller = ResolveController(ctx, &zone);
  run.cardId = script->cardId;
  run.source = zone;
  run.last = &last;
  EffectPriorCount_Clear(&prior);
  run.prior = &prior;
  SetRunAttackerFromEvent(&run, ctx);
  SetRunEvent(&run, ctx);
  SetRunLastCard(&run, ctx);

  /* A skeleton Trap that resolves from its backrow is turned face-up first, so the player sees it. A stays_on_field
   * trap then stays face-up (Duel_ActivateContinuousZone); any other is flipped here and sent to the graveyard by
   * the SK_DESTROY_SELF the generator adds. Only the trap's own activation row gets here (the gate and OPT have
   * passed), so a refused trap stays Set. */
  if (ctx->kind == EFFECT_KIND_TRAP && ctx->effect != NULL && zone != NULL && IsBackrowZone(zone)
      && !EffectZone_IsFaceUpForEffects(zone)) {
    if (ctx->effect->flags & EFFECT_FLAG_STAYS_ON_FIELD)
      Duel_ActivateContinuousZone(zone);
    else
      FlipCardFaceUp(zone);
  }

  if (!EffectScript_RunAsCancellable(script, &run, &cancelled))
    return DUEL_ACTION_INVALID;
  if (cancelled)
    return DUEL_ACTION_CANCELLED;

  return IsDuelOver() == TRUE ? DUEL_ACTION_DUEL_OVER : DUEL_ACTION_OK;
}

/* One OPT mark per script entry (rows from one entry share scriptIndex); hand-written rows keep the card id. */
static u16 EffectOptKey(const struct Effect *e)
{
  return (e->scriptIndex != EFFECT_SCRIPT_INDEX_NONE) ? (u16)(0x8000 | e->scriptIndex) : e->cardId;
}

static u8 EffectPassesCondition(const struct Effect *e, struct EffectCtx *ctx)
{
  if (e->flags & EFFECT_FLAG_OPT) {
    if (EffectOpt_IsUsed(EffectOptKey(e)))
      return FALSE;
  }

  if (e->condition != NULL && !e->condition(ctx))
    return FALSE;

  return TRUE;
}

static enum DuelActionResult EffectRunPipeline(const struct Effect *e, struct EffectCtx *ctx)
{
  enum DuelActionResult result;

  if (!EffectPassesCondition(e, ctx))
    return DUEL_ACTION_BLOCKED;

  if (e->cost != NULL && !e->cost(ctx))
    return DUEL_ACTION_BLOCKED;

  if (e->target != NULL && !e->target(ctx))
    return DUEL_ACTION_NO_TARGET;

  if (e->operation == NULL)
    return DUEL_ACTION_INVALID;

  result = e->operation(ctx);

  if ((e->flags & EFFECT_FLAG_OPT) && result == DUEL_ACTION_OK)
    EffectOpt_MarkUsed(EffectOptKey(e));

  return result;
}

static void InitCtxActivate(struct EffectCtx *ctx, u16 cardId, u8 kind, const struct Effect *e)
{
  ctx->cardId = cardId;
  ctx->kind = kind;
  ctx->type = e->type;
  ctx->code = e->code;
  ctx->event = NULL;
  ctx->zone = NULL;
  ctx->effect = e;
  ctx->copyIndex = 0;
}

static void InitCtxEvent(struct EffectCtx *ctx, const struct Effect *e, const struct EffectEvent *ev)
{
  ctx->cardId = e->cardId != CARD_NONE ? e->cardId : (ev != NULL ? ev->cardId : CARD_NONE);
  ctx->kind = e->kind;
  ctx->type = e->type;
  ctx->code = e->code;
  ctx->event = ev;
  ctx->zone = ev != NULL ? ev->zone : NULL;
  ctx->effect = e;
  ctx->copyIndex = 0;
}

/* Lookups run on the build-time tables above: no RAM index, no lazy init. */
static u8 KindHasEffects(u8 kind)
{
  return kind < 8 && (EFFECT_REGISTRY_KIND_MASK & (1u << kind)) != 0;
}

/* First index with cardId >= needle (sEffectRegistry is sorted by cardId at build time). */
static u16 CardIndexLowerBound(u16 cardId)
{
  u16 lo = 0;
  u16 hi = EFFECT_REGISTRY_COUNT;

  while (lo < hi) {
    u16 mid = (u16)((lo + hi) / 2);

    if (sEffectRegistry[mid].cardId < cardId)
      lo = (u16)(mid + 1);
    else
      hi = mid;
  }
  return lo;
}

u8 Effect_HasCard(u16 cardId)
{
  u16 i;

  if (cardId == CARD_NONE)
    return FALSE;

  i = CardIndexLowerBound(cardId);
  return i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId;
}

u8 Effect_HasCardKind(u16 cardId, u8 kind)
{
  u16 i;

  if (cardId == CARD_NONE || !KindHasEffects(kind))
    return FALSE;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    if (sEffectRegistry[i].kind == kind)
      return TRUE;
  }
  return FALSE;
}

u8 Effect_TryActivate(u16 cardId, u8 kind)
{
  u16 i;
  u8 found = FALSE;
  u8 cancelled = FALSE;
  struct EffectCtx ctx;

  if (cardId == CARD_NONE)
    return EFFECT_DISPATCH_LEGACY;
  if (!KindHasEffects(kind))
    return EFFECT_DISPATCH_LEGACY;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];
    enum DuelActionResult result;

    if (e->kind != kind)
      continue;
    if (e->type != EFFECT_TYPE_ACTIVATE || e->code != EFFECT_CODE_ACTIVATE)
      continue;

    found = TRUE;
    InitCtxActivate(&ctx, cardId, kind, e);
    result = EffectRunPipeline(e, &ctx);
    if (result == DUEL_ACTION_CANCELLED)
      cancelled = TRUE;
    if (result == DUEL_ACTION_BLOCKED && !gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
  }

  if (!found)
    return EFFECT_DISPATCH_LEGACY;
  return cancelled ? EFFECT_DISPATCH_CANCELLED : EFFECT_DISPATCH_HANDLED;
}

u8 Effect_QueryShouldActivate(u16 cardId, u8 kind)
{
  u16 i;
  struct EffectCtx ctx;
  u8 found = FALSE;

  if (cardId == CARD_NONE)
    return EFFECT_SHOULD_NO;
  if (!KindHasEffects(kind))
    return EFFECT_SHOULD_LEGACY;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];

    if (e->kind != kind)
      continue;
    if (e->type != EFFECT_TYPE_ACTIVATE)
      continue;

    found = TRUE;
    InitCtxActivate(&ctx, cardId, kind, e);
    if (!EffectPassesCondition(e, &ctx))
      return EFFECT_SHOULD_NO;
  }

  return found ? EFFECT_SHOULD_YES : EFFECT_SHOULD_LEGACY;
}

/* A per-copy row (ON_STANDBY / ON_END_PHASE of a card that can be on the field more than once, as the legacy
 * Nightmare Wheel loop did): copy k is the k-th face-up copy on the side. The condition decides whether copy k
 * exists, and it is run here explicitly, so an OPT mark or any other result of the body cannot end the loop early.
 * The loop stops at the first copy whose condition fails. OPT is checked once before the loop and marked once after
 * it, when at least one copy's operation ran. */
static void RunPerCopyRow(const struct Effect *e, const struct EffectEvent *ev)
{
  struct EffectCtx ctx;
  u8 copy;
  u8 ran = FALSE;

  if ((e->flags & EFFECT_FLAG_OPT) && EffectOpt_IsUsed(EffectOptKey(e)))
    return;

  for (copy = 0; copy < EFFECT_PER_COPY_MAX; copy++) {
    InitCtxEvent(&ctx, e, ev);
    ctx.copyIndex = copy;
    if (e->condition == NULL || !e->condition(&ctx))
      break;
    if (e->cost != NULL && !e->cost(&ctx))
      continue;
    if (e->target != NULL && !e->target(&ctx))
      continue;
    if (e->operation != NULL && e->operation(&ctx) == DUEL_ACTION_OK)
      ran = TRUE;
    if (IsDuelOver() == TRUE)
      break;
  }

  if (ran && (e->flags & EFFECT_FLAG_OPT))
    EffectOpt_MarkUsed(EffectOptKey(e));
}

void Effect_DispatchEvent(const struct EffectEvent *ev)
{
  u16 i;
  struct EffectCtx ctx;

  if (ev == NULL || ev->type >= EFFECT_EVENT_COUNT)
    return;

  for (i = sEffectEventStart[ev->type]; i < sEffectEventStart[ev->type + 1]; i++) {
    const struct Effect *e = &sEffectRegistry[sEffectEventRows[i]];

    if (e->flags & EFFECT_FLAG_PER_COPY) {
      RunPerCopyRow(e, ev);
      continue;
    }
    InitCtxEvent(&ctx, e, ev);
    EffectRunPipeline(e, &ctx);
  }
}

u8 Effect_GetCategory(u16 cardId)
{
  u16 i;

  if (cardId == CARD_NONE)
    return EFFECT_META_NONE;

  i = CardIndexLowerBound(cardId);
  if (i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId)
    return sEffectRegistry[i].category;

  return EFFECT_META_NONE;
}

/* RULE table (sEffectRuleRows, sorted by cardId at build time): binary search as CardIndexLowerBound. */
u16 Effect_CardRules(u16 cardId)
{
  u16 lo = 0;
  u16 hi = EFFECT_RULE_ROW_COUNT;

  if (cardId == CARD_NONE)
    return 0;

  while (lo < hi) {
    u16 mid = (u16)((lo + hi) / 2);

    if (sEffectRuleRows[mid].cardId < cardId)
      lo = (u16)(mid + 1);
    else
      hi = mid;
  }
  if (lo < EFFECT_RULE_ROW_COUNT && sEffectRuleRows[lo].cardId == cardId)
    return sEffectRuleRows[lo].rules;

  return 0;
}

u8 Effect_CardHasRule(u16 cardId, u16 rule)
{
  return (Effect_CardRules(cardId) & rule) != 0;
}

u8 Effect_CardStaysOnField(u16 cardId)
{
  u16 i;

  if (cardId == CARD_NONE)
    return FALSE;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    if (sEffectRegistry[i].flags & EFFECT_FLAG_STAYS_ON_FIELD)
      return TRUE;
  }
  return FALSE;
}

u8 Effect_TrapAttackWindowShouldActivate(u16 cardId)
{
  u16 i;
  struct EffectCtx ctx;

  if (cardId == CARD_NONE)
    return FALSE;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];

    if (e->kind != EFFECT_KIND_TRAP || e->type != EFFECT_TYPE_ACTIVATE)
      continue;
    if (!(e->flags & EFFECT_FLAG_WINDOW_ATTACK) || !(e->flags & EFFECT_FLAG_NEGATES_ATTACK))
      continue;

    InitCtxActivate(&ctx, cardId, EFFECT_KIND_TRAP, e);
    if (EffectPassesCondition(e, &ctx))
      return TRUE;
  }

  return FALSE;
}

u8 Effect_RunTrapAttackPassThrough(u16 cardId)
{
  u16 i;
  u8 ran = FALSE;
  struct EffectCtx ctx;

  if (cardId == CARD_NONE)
    return FALSE;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];

    if (e->kind != EFFECT_KIND_TRAP || e->type != EFFECT_TYPE_ACTIVATE)
      continue;
    if (!(e->flags & EFFECT_FLAG_WINDOW_ATTACK) || (e->flags & EFFECT_FLAG_NEGATES_ATTACK))
      continue;

    InitCtxActivate(&ctx, cardId, EFFECT_KIND_TRAP, e);
    if (EffectRunPipeline(e, &ctx) == DUEL_ACTION_OK)
      ran = TRUE;
  }

  return ran;
}

u8 Effect_ZoneHasRule(const struct DuelCard *zone, u16 rule)
{
  if (EffectBind_ZoneHasRule(zone, rule))
    return TRUE;

  if (!EffectZone_IsFaceUpForEffects(zone))
    return FALSE;

  if (Effect_CardHasRule(zone->id, rule))
    return TRUE;

  /* A face-up Spell or Trap grant (sEffectGrantRows) gives the monster its rules. Walks the grant rows only. */
  return EffectGrant_ZoneHasRule(zone, rule);
}

u8 Effect_GlobalRuleLocks(u16 rule, u16 exceptCardId)
{
  u8 row;
  u8 col;

  for (row = OPPONENT_BACKROW; row <= PLAYER_BACKROW; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      const struct DuelCard *zone = gFixedZones[row][col];

      if (zone == NULL || zone->id == CARD_NONE || zone->id == exceptCardId)
        continue;
      if (!EffectZone_IsFaceUpForEffects(zone))
        continue;
      if (Effect_CardHasRule(zone->id, rule))
        return TRUE;
    }
  }
  return FALSE;
}

u8 Effect_RowHasRule(u8 turnRow, u16 rule)
{
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (Effect_ZoneHasRule(gTurnZones[turnRow][i], rule))
      return TRUE;
  }

  return FALSE;
}
