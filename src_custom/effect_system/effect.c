#include "global.h"
#include "tribute_summon_marks.h"
#include "common-chax.h"
#include "constants/card_ids.h"
#include "constants/music_ids.h"
#include "duel.h"
#include "effect.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "effect_cell_battle_kill.h"
#include "effect_global_rules.h"
#include "effect_optional.h"
#include "effect_once_per_duel.h"
#include "effect_mark_target.h"
#include "effect_global_rules.h"
#include "duel_prompt.h"
#include "expanded_graveyard.h"
#include "expanded_card_hand.h"
#include "alluring_mirror_split.h"
#include "amazoness_village.h"
#include "amazoness_fighting_spirit.h"
#include "all_out_attacks.h"
#include "ancient_gear_castle.h"
#include "arcane_barrier.h"
#include "aroma_garden.h"
#include "aroma_gardening.h"
#include "celestial_sword_eatos.h"
#include "clock_tower_prison.h"
#include "colosseum_cage_of_the_gladiator_beasts.h"
#include "dark_magical_circle.h"
#include "dark_magician_circle.h"
#include "elemental_hero_inferno.h"
#include "geartown.h"
#include "morphtronic_monitron.h"
#include "harpies_hunting_ground.h"
#include "skyscraper.h"
#include "soul_levy.h"
#include "supreme_kings_castle.h"
#include "thumbs_down.h"
#include "linked_revive_trap.h"
#include "effect_cell_gb.h"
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
  run->eventParam = 0;
  run->eventBattled = FALSE;
  run->summonFixed = 0xFF;
  if (ev == NULL)
    return;
  run->eventBattled = ev->type == EFFECT_EVENT_ON_BATTLED;
  if (ev->type == EFFECT_EVENT_ON_SUMMON && ev->cardId == run->cardId && ev->controller <= DUEL_OPPONENT)
    run->summonFixed = ev->controller;
  run->eventParam = ev->param;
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

  /* A Graveyard trigger (GY_STANDBY / GY_END_PHASE): the owner is in a Graveyard, so there is no zone, and the duelist is the
   * fixed one the guard found (the new turn player for a Standby, the player whose turn ended for an End Phase). The
   * event's controller is not used here, so the End Phase side is not mistaken for the Standby side. */
  if (ctx->gyFixed <= DUEL_OPPONENT) {
    *outZone = NULL;
    return TurnDuelistOfFixed(ctx->gyFixed);
  }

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
  /* PG44 (Pandemonium, ON_ANY_SENT_TO_GY): a send's run starts with the sent card (the owner is the event's fixed duelist), so its
   * level_lt_last search reads that card's Level. The run's own card is not the sent card (a card's own send keeps no LAST CARD). */
  if (ev != NULL && ev->type == EFFECT_EVENT_ON_SENT_TO_GY && ev->cardId != CARD_NONE && ev->cardId != run->cardId
      && ev->controller <= DUEL_OPPONENT)
    EffectLastCard_Set(run->last, ev->cardId, ev->controller);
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
  run->die = NULL;
  run->declared = NULL;
  run->picked = NULL;
  run->gyFixed = ctx->gyFixed;
  run->gyIndex = ctx->gyIndex;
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
  u8 dieResult = 0;
  u8 declaredLevel = 0;
  struct DuelCard *pickedZone = NULL;
  u8 cancelled = FALSE;
  u8 lpLatch;
  u8 drawLatch;
  u8 ran;
  u8 savedLpDepth = 0;
  u16 savedLpSource = CARD_NONE;
  u8 savedDrawDepth = 0;
  u16 savedDrawSource = CARD_NONE;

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
  run.die = &dieResult;
  run.declared = &declaredLevel;
  run.picked = &pickedZone;
  run.gyFixed = ctx->gyFixed;
  run.gyIndex = ctx->gyIndex;
  SetRunAttackerFromEvent(&run, ctx);
  SetRunEvent(&run, ctx);
  SetRunLastCard(&run, ctx);

  /* A skeleton Trap that resolves from its backrow is turned face-up first, so the player sees it. A stays_on_field
   * trap then stays face-up (Duel_ActivateContinuousZone); any other is flipped here and sent to the graveyard by
   * the SK_DESTROY_SELF the generator adds. Only the trap's own activation row gets here (the gate and OPT have
   * passed), so a refused trap stays Set. */
  /* PG44: a stays_on_field Spell that resolves from its backrow stays face-up (Duel_ActivateContinuousZone), as the legacy Pandemonium
   * did; a Set Spell otherwise stayed face-down, and its later triggers (the face-up copy guard) never ran. */
  if (ctx->kind == EFFECT_KIND_SPELL && ctx->effect != NULL && (ctx->effect->flags & EFFECT_FLAG_STAYS_ON_FIELD)
      && zone != NULL && IsBackrowZone(zone) && !EffectZone_IsFaceUpForEffects(zone))
    Duel_ActivateContinuousZone(zone);
  if (ctx->kind == EFFECT_KIND_TRAP && ctx->effect != NULL && zone != NULL && IsBackrowZone(zone)
      && !EffectZone_IsFaceUpForEffects(zone)) {
    if (ctx->effect->flags & EFFECT_FLAG_STAYS_ON_FIELD)
      Duel_ActivateContinuousZone(zone);
    else
      FlipCardFaceUp(zone);
  }

  /* A run on an LP event sets the LP latch while its steps run: depth + 1 and this card as the source. Both are saved and
   * restored, so nested runs unwind (see gLpEventDepth). */
  lpLatch = ctx->event != NULL && (ctx->event->type == EFFECT_EVENT_ON_LP_GAIN || ctx->event->type == EFFECT_EVENT_ON_LP_LOSS);
  if (lpLatch) {
    savedLpDepth = gLpEventDepth;
    savedLpSource = gLpEventSourceCard;
    gLpEventDepth = (u8)(savedLpDepth + 1);
    gLpEventSourceCard = script->cardId;
  }
  /* A run on an ON_DRAW event sets the draw latch the same way (gDrawEventDepth, gDrawEventSourceCard). */
  drawLatch = ctx->event != NULL && ctx->event->type == EFFECT_EVENT_ON_DRAW;
  if (drawLatch) {
    savedDrawDepth = gDrawEventDepth;
    savedDrawSource = gDrawEventSourceCard;
    gDrawEventDepth = (u8)(savedDrawDepth + 1);
    gDrawEventSourceCard = script->cardId;
  }
  ran = EffectScript_RunAsCancellable(script, &run, &cancelled);
  if (drawLatch) {
    gDrawEventDepth = savedDrawDepth;
    gDrawEventSourceCard = savedDrawSource;
  }
  if (lpLatch) {
    gLpEventDepth = savedLpDepth;
    gLpEventSourceCard = savedLpSource;
  }
  if (!ran)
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

/* ---- while conditions (manifest "while", sEffectWhileConds) ----------------------------------------------------
 * The owner side of a row: the fixed duelist whose field row holds ownerZone (a monster or backrow zone); when the
 * zone is not on the field, the fixed duelist of ownerController (turn-relative). FALSE if neither gives a side. */
static u8 FixedDuelistOfTurn(u8 turnDuelist)
{
  return turnDuelist == TurnDuelistOfFixed(DUEL_PLAYER) ? DUEL_PLAYER : DUEL_OPPONENT;
}

static u8 WhileOwnerFixedDuelist(const struct DuelCard *ownerZone, u8 ownerController, u8 *outFixed)
{
  u8 row;
  u8 col;

  if (ownerZone != NULL) {
    for (row = OPPONENT_BACKROW; row <= PLAYER_BACKROW; row++) {
      for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
        if (gFixedZones[row][col] == ownerZone) {
          *outFixed = (row == OPPONENT_BACKROW || row == OPPONENT_MONSTER_ROW) ? DUEL_OPPONENT : DUEL_PLAYER;
          return TRUE;
        }
      }
    }
  }
  if (ownerController != ACTIVE_DUELIST && ownerController != INACTIVE_DUELIST)
    return FALSE;
  *outFixed = FixedDuelistOfTurn(ownerController);
  return TRUE;
}

/* INF8 (self_backrow_face_down): the fixed duelist has a face-down card in its Spell & Trap zones (a card that is not face-up).
 * The legacy Elemental HERO Mariner test (CanElementalHeroMarinerAttackDirectly) read the same zones. */
static u8 WhileSelfBackrowFaceDown(u8 fixedDuelist)
{
  u8 row = fixedDuelist == DUEL_PLAYER ? PLAYER_BACKROW : OPPONENT_BACKROW;
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *zone = gFixedZones[row][col];

    if (zone != NULL && zone->id != CARD_NONE && !zone->isFaceUp)
      return TRUE;
  }
  return FALSE;
}

/* INF8 (self_controls_monster): the fixed duelist controls a monster (other than the owner) that matches the filter index.
 * Face-down monsters count (the approved text "you control" and the legacy RowHasGadget). The owner is excluded. */
static u8 WhileSelfControlsMonster(u8 fixedDuelist, const struct DuelCard *ownerZone, u16 filterIndex)
{
  u8 row = fixedDuelist == DUEL_PLAYER ? PLAYER_MONSTER_ROW : OPPONENT_MONSTER_ROW;
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *zone = gFixedZones[row][col];

    if (zone == NULL || zone == ownerZone || zone->id == CARD_NONE)
      continue;
    if (EffectFilter_MatchCard((u8)filterIndex, zone->id, zone, NULL))
      return TRUE;
  }
  return FALSE;
}

/* The owner's backrow of a fixed duelist has no card (a Spell & Trap zone counts a Set card too). */
static u8 WhileBackrowEmpty(u8 fixedDuelist)
{
  u8 row = fixedDuelist == DUEL_PLAYER ? PLAYER_BACKROW : OPPONENT_BACKROW;
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *zone = gFixedZones[row][col];

    if (zone != NULL && zone->id != CARD_NONE)
      return FALSE;
  }
  return TRUE;
}

/* EFFECT_WHILE_SELF_POSITION: the owner is a face-up monster (EffectZone_IsFaceUpForEffects) in the position. */
static u8 WhileSelfPosition(const struct DuelCard *zone, u16 position)
{
  u8 fixedRow;
  u8 col;

  if (position != EFFECT_POS_ATTACK && position != EFFECT_POS_DEFENSE)
    return FALSE;
  if (zone == NULL || zone->id == CARD_NONE)
    return FALSE;
  if (!Duel_FindFixedMonsterZone((struct DuelCard *)zone, &fixedRow, &col))
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  return (position == EFFECT_POS_DEFENSE) == (zone->isDefending != 0);
}

/* EFFECT_WHILE_OPP_ONLY_DEFENSE: the opponent controls a monster, and every card they control is a monster in Defense
 * Position (no card in their Spell & Trap zones). */
static u8 WhileOppOnlyDefense(u8 oppFixed)
{
  u8 row = Duel_FixedMonsterRowForDuelist(oppFixed);
  u8 col;
  u8 count = 0;

  if (!WhileBackrowEmpty(oppFixed))
    return FALSE;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *zone = gFixedZones[row][col];

    if (zone == NULL || zone->id == CARD_NONE)
      continue;
    count++;
    if (!zone->isDefending)
      return FALSE;
  }
  return count > 0;
}

/* EFFECT_WHILE_OPP_ONLY_FACEUP_ATK_MIN: the opponent controls a monster, their Spell & Trap zones are empty, and every
 * monster they control is face-up for effects with a final ATK of at least minAtk. */
static u8 WhileOppOnlyFaceUpAtkMin(u8 oppFixed, u16 minAtk)
{
  u8 row = Duel_FixedMonsterRowForDuelist(oppFixed);
  u8 col;
  u8 count = 0;

  if (!WhileBackrowEmpty(oppFixed))
    return FALSE;
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gFixedZones[row][col];

    if (zone == NULL || zone->id == CARD_NONE)
      continue;
    count++;
    if (!EffectZone_IsFaceUpForEffects(zone) || Duel_GetZoneFinalAtk(zone) < minAtk)
      return FALSE;
  }
  return count > 0;
}

/* EFFECT_WHILE_SELF_HAND_AND_BACKROW_EMPTY: the owner's controller has no card in hand and no card in their Spell & Trap
 * zones. */
static u8 WhileSelfHandAndBackrowEmpty(u8 ownFixed)
{
  if (!WhileBackrowEmpty(ownFixed))
    return FALSE;
  return Duel_CountCardsInHand(gTurnHands[TurnDuelistOfFixed(ownFixed)]) == 0;
}

/* EFFECT_WHILE_NO_OTHER_OWN_TYPE (PG24, Arsenal Bug): no other face-up monster of the owner's side (ownFixed) has type. The
 * owner's own cell is skipped, so a face-down copy of another card of the type is not seen (its type is hidden); the count is
 * the face-up monsters the engine can see. SetCardInfo overwrites gCardInfo, as the other card-data reads in this file do. */
static u8 WhileNoOtherOwnType(u8 ownFixed, const struct DuelCard *ownerZone, u16 type)
{
  u8 row = Duel_FixedMonsterRowForDuelist(ownFixed);
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    const struct DuelCard *zone = gFixedZones[row][col];

    if (zone == NULL || zone == ownerZone || zone->id == CARD_NONE)
      continue;
    if (!EffectZone_IsFaceUpForEffects(zone))
      continue;
    SetCardInfo(zone->id);
    if (gCardInfo.type == type)
      return FALSE;
  }
  return TRUE;
}

/* GB1: the kind of a while-table entry (sEffectWhileConds[condIndex].kind), so a guard can test a row's condition kind. */
u8 Effect_WhileCondIsKind(u8 condIndex, u8 kind)
{
  if (condIndex >= EFFECT_WHILE_COND_COUNT)
    return FALSE;
  return sEffectWhileConds[condIndex].kind == kind;
}

/* B2 (lp_higher / lp_lower): the owner's side (ownFixed) has more (or less) LP than the other duelist. */
static u8 WhileLpCompare(u8 ownFixed, u8 higher)
{
  u8 opp = ownFixed == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER;

  if (higher)
    return gDuelLifePoints[ownFixed] > gDuelLifePoints[opp];
  return gDuelLifePoints[ownFixed] < gDuelLifePoints[opp];
}

u8 Effect_WhileHolds(u8 condIndex, const struct DuelCard *ownerZone, u8 ownerController)
{
  const struct EffectWhileCond *cond;
  u8 ownFixed;

  if (condIndex == EFFECT_WHILE_ALWAYS)
    return TRUE;
  if (condIndex >= EFFECT_WHILE_COND_COUNT)
    return FALSE;

  cond = &sEffectWhileConds[condIndex];
  switch (cond->kind) {
  case EFFECT_WHILE_FIELD:
    return gDuel.field == cond->param;
  case EFFECT_WHILE_FIELD_NOT:
    /* INF9 (Captain Gold): the field is not the named one (vanilla or FIELD_CUSTOM_*; a custom Field Spell sets gDuel.field). */
    return gDuel.field != cond->param;
  case EFFECT_WHILE_OPP_TURN:
    return ownerController != ACTIVE_DUELIST;
  case EFFECT_WHILE_SELF_POSITION:
    return WhileSelfPosition(ownerZone, cond->param);
  case EFFECT_WHILE_SUMMONED_OR_FLIPPED_THIS_TURN:
    return EffectMark_IsSummonedOrFlipped(ownerZone);
  case EFFECT_WHILE_MARKED_GONE:
    /* PG32 (Mask of Dispel): param 0 = the marked card is gone; param 1 = its negation (still in its cell). */
    return EffectMarkTarget_Gone(ownerZone) == (cond->param == 0);
  case EFFECT_WHILE_BATTLE_KILLED_THIS_TURN:
    /* PG37: the owner's cell destroyed a monster by battle this turn (the mark is cleared after the turn-standby event). */
    return EffectCellBattleKill_Get(ownerZone);
  case EFFECT_WHILE_SUMMONED_BY_GB:
    /* GB1: the owner was Special Summoned by the effect of a Gladiator Beast (the legacy TAG_SS mark, PlaceMonsterFromId). */
    return EffectCellGb_SummonedByGb(ownerZone);
  case EFFECT_WHILE_BATTLED_THIS_TURN:
    /* GB1: the owner attacked or was attacked this turn (the legacy battled mark, ClearGladiatorBeastBattledMarks at the turn start). */
    return EffectCellGb_Battled(ownerZone);
  case EFFECT_WHILE_SELF_SPECIAL_SUMMONED:
    /* GB2: the owner's monster was Special Summoned (gEffectSpecialSummoned, set by InitMonsterZone for every special mode). */
    return EffectSpecialSummon_Get(ownerZone);
  case EFFECT_WHILE_SUMMONED_BY_GB_AND_BATTLED:
    /* GB2: both GB marks of the owner's cell (Torax, Secutor): summoned by a Gladiator Beast effect, and battled this turn. */
    return EffectCellGb_SummonedByGb(ownerZone) && EffectCellGb_Battled(ownerZone);
  case EFFECT_WHILE_UMI_ON_FIELD:
    /* PG30: param 0 = Umi is on the field; param 1 = it is not (the Tornado Wall destroy row). */
    return EffectUmi_OnField() == (cond->param == 0);
  case EFFECT_WHILE_OPP_ONLY_DEFENSE:
  case EFFECT_WHILE_OPP_ONLY_FACEUP_ATK_MIN:
  case EFFECT_WHILE_SELF_HAND_AND_BACKROW_EMPTY:
  case EFFECT_WHILE_NO_OTHER_OWN_TYPE:
  case EFFECT_WHILE_LP_HIGHER:
  case EFFECT_WHILE_LP_LOWER:
  case EFFECT_WHILE_SELF_BACKROW_FACE_DOWN:
  case EFFECT_WHILE_SELF_CONTROLS_MONSTER:
  case EFFECT_WHILE_SELF_CONTROLS_NO_MONSTER:
    if (!WhileOwnerFixedDuelist(ownerZone, ownerController, &ownFixed))
      return FALSE;
    break;
  default:
    return FALSE;
  }

  switch (cond->kind) {
  case EFFECT_WHILE_OPP_ONLY_DEFENSE:
    return WhileOppOnlyDefense(ownFixed == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER);
  case EFFECT_WHILE_OPP_ONLY_FACEUP_ATK_MIN:
    return WhileOppOnlyFaceUpAtkMin(ownFixed == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER, cond->param);
  case EFFECT_WHILE_SELF_HAND_AND_BACKROW_EMPTY:
    return WhileSelfHandAndBackrowEmpty(ownFixed);
  case EFFECT_WHILE_NO_OTHER_OWN_TYPE:
    return WhileNoOtherOwnType(ownFixed, ownerZone, cond->param);
  case EFFECT_WHILE_LP_HIGHER:
    return WhileLpCompare(ownFixed, TRUE);
  case EFFECT_WHILE_LP_LOWER:
    return WhileLpCompare(ownFixed, FALSE);
  case EFFECT_WHILE_SELF_BACKROW_FACE_DOWN:
    return WhileSelfBackrowFaceDown(ownFixed);
  case EFFECT_WHILE_SELF_CONTROLS_MONSTER:
    return WhileSelfControlsMonster(ownFixed, ownerZone, cond->param);
  case EFFECT_WHILE_SELF_CONTROLS_NO_MONSTER:
    /* INF9 (Adusted Gold): the owner's side controls no other monster matching the filter (the negation of the kind above). */
    return !WhileSelfControlsMonster(ownFixed, ownerZone, cond->param);
  default:
    return FALSE;
  }
}

/* The turn-relative controller of a zone: the fixed side that holds it (WhileOwnerFixedDuelist, as the grant reader
 * finds a monster's side), turned into the turn duelist. A zone off the field counts as the active duelist's. */
static u8 ZoneTurnController(const struct DuelCard *zone)
{
  u8 fixedDuelist;

  if (!WhileOwnerFixedDuelist(zone, ACTIVE_DUELIST, &fixedDuelist))
    return ACTIVE_DUELIST;
  return TurnDuelistOfFixed(fixedDuelist);
}

/* The first field zone (monster or Spell & Trap, either side) that holds cardId, or NULL. */
static const struct DuelCard *FieldZoneOfCard(u16 cardId)
{
  u8 row;
  u8 col;

  for (row = OPPONENT_BACKROW; row <= PLAYER_BACKROW; row++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      const struct DuelCard *zone = gFixedZones[row][col];

      if (zone != NULL && zone->id == cardId)
        return zone;
    }
  }
  return NULL;
}

/* The "while" of a trigger / ACTIVATE / PERMANENT row (EffectScript.whileCond), checked on every path a row runs
 * (EffectPassesCondition, RunPerCopyRow). Read after the row's condition: a trigger guard sets ctx->zone to the owner
 * (for a per-copy row, the copy that is checked), and ResolveController takes the owner and controller from it. */
static u8 EffectPassesWhile(const struct Effect *e, struct EffectCtx *ctx)
{
  const struct EffectScript *script;
  struct DuelCard *zone = NULL;
  u8 controller;

  if (e->scriptIndex == EFFECT_SCRIPT_INDEX_NONE)
    return TRUE;
  script = EffectScript_GetByIndex(e->scriptIndex);
  if (script == NULL || script->whileCond == EFFECT_WHILE_ALWAYS)
    return TRUE;

  controller = ResolveController(ctx, &zone);
  return Effect_WhileHolds(script->whileCond, zone, controller);
}

/* INF4: Skill Drain (face-up, on a backrow) negates the effects of the face-up monsters on the field. The legacy scope is the
 * monster rows (turn rows 1 and 2, permanent_effect_hooks.c and monster_effect_hooks.c): a monster in the hand or the Graveyard keeps
 * its effects, and so does a Spell or Trap. The owner must be the zone's own card, so an event zone that names a monster does not
 * negate a Spell or Trap row. Skill Drain itself is a Trap, so this never reads its own rows. */
unsigned char IsSkillDrainActiveOnField(void);

/* A monster card: the card data type is below TYPE_SPELL (GetTypeGroup would call SetCardInfo and overwrite gCardInfo mid-stat). */
static u8 IsMonsterCardId(u16 cardId)
{
  return cardId != CARD_NONE && cardId < NUM_TOTAL_CARDS && gCardData_NEW[cardId].type < TYPE_SPELL;
}

static u8 SkillDrainNegatesMonsterZone(const struct DuelCard *zone)
{
  u8 row;

  if (zone == NULL || zone->id == CARD_NONE || !IsMonsterCardId(zone->id))
    return FALSE;
  if (!FieldRowOfZone(zone, &row) || (row != 1 && row != 2))
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  return IsSkillDrainActiveOnField();
}

static u8 SkillDrainNegatesRow(const struct Effect *e, struct EffectCtx *ctx)
{
  struct DuelCard *zone = NULL;

  if (e->kind == EFFECT_KIND_SPELL || e->kind == EFFECT_KIND_TRAP)
    return FALSE;
  if (!IsMonsterCardId(e->cardId))
    return FALSE;

  ResolveController(ctx, &zone);
  if (zone == NULL || zone->id != e->cardId)
    return FALSE;
  return SkillDrainNegatesMonsterZone(zone);
}

static u8 EffectPassesCondition(const struct Effect *e, struct EffectCtx *ctx)
{
  if (e->flags & EFFECT_FLAG_OPT) {
    if (EffectOpt_IsUsed(EffectOptKey(e)))
      return FALSE;
  }

  /* PG38 (Chaos Emperor Dragon): the controller's own NO_ACTIVATIONS timed lock refuses its other cards and effects this turn:
   * Spells, Traps, monster effects and the triggers of its cards. A PERMANENT row (a continuous scan, not an activation) is not
   * refused, and neither is the other duelist's row. */
  if (!(e->kind == EFFECT_KIND_PERMANENT && e->type == EFFECT_TYPE_ACTIVATE)) {
    struct DuelCard *lockZone = NULL;

    if (EffectTimedLocks_HasFor(FixedDuelistOfTurn(ResolveController(ctx, &lockZone)), EFFECT_RULE_NO_ACTIVATIONS))
      return FALSE;
  }

  /* PG31 (once_per_duel): the controller has not run this row before in the Duel. */
  if (e->flags & EFFECT_FLAG_ONCE_PER_DUEL) {
    struct DuelCard *onceZone = NULL;

    if (EffectOncePerDuel_IsUsed(EffectOptKey(e), FixedDuelistOfTurn(ResolveController(ctx, &onceZone))))
      return FALSE;
  }

  /* INF4: Skill Drain negates a face-up monster's effects (every skeleton trigger, not only the permanent scan). */
  if (SkillDrainNegatesRow(e, ctx))
    return FALSE;

  if (e->condition != NULL && !e->condition(ctx))
    return FALSE;

  if (!EffectPassesWhile(e, ctx))
    return FALSE;

  return TRUE;
}

/* EFFECT_FLAG_OPTIONAL (an "optional" trigger row): TRUE if the row may run. The controller decides before the row's cost.
 * The player is asked with the labeled prompt when this is a real decision (Duel_IsRealPlayerDecision: DUEL_PLAYER and no AI
 * simulation). The AI, and anything inside an AI simulation, use EffectOptional_AiAccepts. Rows without the flag always run. */
static u8 EffectOptionalAccepts(const struct Effect *e, struct EffectCtx *ctx)
{
  struct DuelCard *zone = NULL;
  u8 controllerFixed;

  /* PG36: a window row with "prompt" (EFFECT_FLAG_WINDOW_PROMPT, run in the pass-through) is asked the same way. */
  if (!(e->flags & (EFFECT_FLAG_OPTIONAL | EFFECT_FLAG_WINDOW_PROMPT)))
    return TRUE;

  controllerFixed = FixedDuelistOfTurn(ResolveController(ctx, &zone));
  /* PG24 "decider": "EVENT_CONTROLLER" (Spirit of the Pot of Greed): the duelist that activated the Spell decides, not the row's
   * controller. The event's controller is the activator's fixed duelist (EffectEvent_EmitCardActivate). */
  if ((e->flags & EFFECT_FLAG_OPTIONAL_EVENT_DECIDER) && ctx->event != NULL && ctx->event->controller <= DUEL_OPPONENT)
    controllerFixed = ctx->event->controller;
  /* PG38 "decider": "OPP" (Gilasaurus, "your opponent can"): the opponent of the row's controller decides. */
  if (e->flags & EFFECT_FLAG_OPTIONAL_OPP_DECIDER)
    controllerFixed = controllerFixed == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER;
  if (Duel_IsRealPlayerDecision(controllerFixed))
    return EffectOptional_PlayerAccepts(ctx->cardId);
  return EffectOptional_AiAccepts(ScriptForCtx(ctx), controllerFixed);
}

static enum DuelActionResult EffectRunPipelineBody(const struct Effect *e, struct EffectCtx *ctx)
{
  enum DuelActionResult result;
  u8 onceFixed = DUEL_PLAYER;

  if (!EffectPassesCondition(e, ctx))
    return DUEL_ACTION_BLOCKED;

  /* A declined optional row returns DUEL_ACTION_NO_TARGET, not BLOCKED: BLOCKED plays the forbidden sound (Effect_TryActivate),
   * and a decline is not a refusal. Nothing ran and nothing is marked (OPT is marked only on DUEL_ACTION_OK below). The
   * trigger dispatch ignores the result, so the decline is silent. */
  if (!EffectOptionalAccepts(e, ctx))
    return DUEL_ACTION_NO_TARGET;

  if (e->cost != NULL && !e->cost(ctx))
    return DUEL_ACTION_BLOCKED;

  if (e->target != NULL && !e->target(ctx))
    return DUEL_ACTION_NO_TARGET;

  if (e->operation == NULL)
    return DUEL_ACTION_INVALID;

  /* The controller is read before the operation: a Trap that destroys itself (SK_DESTROY_SELF) leaves its zone empty. */
  if (e->flags & EFFECT_FLAG_ONCE_PER_DUEL) {
    struct DuelCard *onceZone = NULL;

    onceFixed = FixedDuelistOfTurn(ResolveController(ctx, &onceZone));
  }

  result = e->operation(ctx);

  if ((e->flags & EFFECT_FLAG_OPT) && result == DUEL_ACTION_OK)
    EffectOpt_MarkUsed(EffectOptKey(e));
  if ((e->flags & EFFECT_FLAG_ONCE_PER_DUEL) && result == DUEL_ACTION_OK)
    EffectOncePerDuel_MarkUsed(EffectOptKey(e), onceFixed);

  return result;
}

/* INF23 (Elemental HERO Wildheart): a Trap row runs (gate, cost, target, operation) with Duel_IsTrapEffectResolving set. */
static enum DuelActionResult EffectRunPipeline(const struct Effect *e, struct EffectCtx *ctx)
{
  enum DuelActionResult result;

  if (ctx->kind != EFFECT_KIND_TRAP)
    return EffectRunPipelineBody(e, ctx);
  Duel_BeginTrapEffectResolve();
  result = EffectRunPipelineBody(e, ctx);
  Duel_EndTrapEffectResolve();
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
  ctx->gyFixed = 0xFF;
  ctx->gyIndex = 0xFF;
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
  ctx->gyFixed = 0xFF;
  ctx->gyIndex = 0xFF;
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

/* PG24: TRUE when cardId has an ON_FLIP row with "flip_summon" (summonMode FLIP_SUMMON_ROW_BIT 0x01, Stealth Bird). The Monster
 * menu's Effect command on its face-down copy is then the player's Flip Summon (monster_effect_hooks.c, case 4), since the
 * card's IGNITION needs it face-up. */
u8 Effect_HasFlipSummonRow(u16 cardId)
{
  u16 i;

  if (cardId == CARD_NONE)
    return FALSE;

  for (i = CardIndexLowerBound(cardId); i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct EffectScript *script = EffectScript_GetByIndex(sEffectRegistry[i].scriptIndex);

    if (sEffectRegistry[i].code == EFFECT_EVENT_ON_FLIP && script != NULL && (script->summonMode & 0x01) != 0)
      return TRUE;
  }
  return FALSE;
}

u8 Effect_HasCardKind(u16 cardId, u8 kind)
{
  u16 i;

  if (cardId == CARD_NONE || !KindHasEffects(kind))
    return FALSE;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    /* A GY_IGNITION or HAND_IGNITION row is a Graveyard or hand effect: it is not a field effect of the card (see
     * EFFECT_CODE_GY_IGNITION and EFFECT_CODE_HAND_IGNITION). */
    if (sEffectRegistry[i].kind == kind && sEffectRegistry[i].code != EFFECT_CODE_GY_IGNITION
        && sEffectRegistry[i].code != EFFECT_CODE_HAND_IGNITION)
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
    if (e->flags & EFFECT_FLAG_MANUAL_TRAP)
      continue; /* run only by Effect_TryActivateManualTrap (TRAP_MANUAL_ACTIVATE) */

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

/* ---- SPELL_IGNITION (PG31, Wave-Motion Cannon) ---------------------------------------------------------------------
 * The rows are the EFFECT_CODE_SPELL_IGNITION rows of kind SPELL. A Spell with one has two activations: the first places it
 * (ActivateSpellEffect makes the zone charged, then the ACTIVATE row runs with no steps); a charged face-up copy is activated
 * again through these rows. Charged = face-up for effects and isLocked (Effect_SpellIgnitionCharged). */

u8 Effect_HasSpellIgnition(u16 cardId)
{
  u16 i;

  if (cardId == CARD_NONE)
    return FALSE;
  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    if (sEffectRegistry[i].kind == EFFECT_KIND_SPELL && sEffectRegistry[i].type == EFFECT_TYPE_ACTIVATE
        && sEffectRegistry[i].code == EFFECT_CODE_SPELL_IGNITION)
      return TRUE;
  }
  return FALSE;
}

u8 Effect_SpellIgnitionCharged(const struct DuelCard *zone)
{
  return zone != NULL && zone->id != CARD_NONE && zone->isLocked && EffectZone_IsFaceUpForEffects(zone);
}

static void InitCtxSpellIgnition(struct EffectCtx *ctx, u16 cardId, const struct Effect *e, struct DuelCard *zone)
{
  InitCtxActivate(ctx, cardId, EFFECT_KIND_SPELL, e);
  ctx->zone = zone;
}

u8 Effect_QuerySpellIgnition(u16 cardId, struct DuelCard *zone)
{
  u16 i;
  struct EffectCtx ctx;
  u8 found = FALSE;

  if (cardId == CARD_NONE)
    return EFFECT_SHOULD_NO;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];

    if (e->kind != EFFECT_KIND_SPELL || e->type != EFFECT_TYPE_ACTIVATE || e->code != EFFECT_CODE_SPELL_IGNITION)
      continue;

    found = TRUE;
    InitCtxSpellIgnition(&ctx, cardId, e, zone);
    if (!EffectPassesCondition(e, &ctx))
      return EFFECT_SHOULD_NO;
  }

  return found ? EFFECT_SHOULD_YES : EFFECT_SHOULD_LEGACY;
}

u8 Effect_TryActivateSpellIgnition(u16 cardId, struct DuelCard *zone)
{
  u16 i;
  u8 ran = FALSE;
  u8 cancelled = FALSE;
  struct EffectCtx ctx;

  if (cardId == CARD_NONE || !Effect_SpellIgnitionCharged(zone))
    return EFFECT_DISPATCH_LEGACY;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];
    enum DuelActionResult result;

    if (e->kind != EFFECT_KIND_SPELL || e->type != EFFECT_TYPE_ACTIVATE || e->code != EFFECT_CODE_SPELL_IGNITION)
      continue;

    InitCtxSpellIgnition(&ctx, cardId, e, zone);
    result = EffectRunPipeline(e, &ctx);
    if (result == DUEL_ACTION_OK || result == DUEL_ACTION_DUEL_OVER)
      ran = TRUE;
    if (result == DUEL_ACTION_CANCELLED)
      cancelled = TRUE;
    if (result == DUEL_ACTION_BLOCKED && !gHideEffectText)
      PlayMusic(SFX_FORBIDDEN);
    if (ran)
      break;
  }

  if (ran)
    return EFFECT_DISPATCH_HANDLED;
  return cancelled ? EFFECT_DISPATCH_CANCELLED : EFFECT_DISPATCH_LEGACY;
}

/* zone (when not NULL) is the card's own zone for the query: a hand slot before a Spell leaves the hand, or the Spell zone it
 * sits in. NULL reads the Spell zone from gSpellEffectData (Effect_QueryShouldActivate), which is stale before the activation
 * sets it. ResolveController takes ctx.zone first, so the gate's source (run->source) is this zone. */
u8 Effect_QueryShouldActivateAt(u16 cardId, u8 kind, struct DuelCard *zone)
{
  u16 i;
  struct EffectCtx ctx;
  u8 found = FALSE;

  if (cardId == CARD_NONE)
    return EFFECT_SHOULD_NO;
  if (!KindHasEffects(kind))
    return EFFECT_SHOULD_LEGACY;
  /* A charged SPELL_IGNITION Spell (PG31) is activated again through its ignition row, not its ACTIVATE row. */
  if (kind == EFFECT_KIND_SPELL && Effect_SpellIgnitionCharged(zone) && Effect_HasSpellIgnition(cardId))
    return Effect_QuerySpellIgnition(cardId, zone);

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];

    if (e->kind != kind)
      continue;
    if (e->type != EFFECT_TYPE_ACTIVATE || e->code != EFFECT_CODE_ACTIVATE)
      continue; /* GY_IGNITION rows: Effect_QueryGyIgnition */
    if (e->flags & EFFECT_FLAG_MANUAL_TRAP)
      continue; /* queried only by Effect_QueryManualTrap */

    found = TRUE;
    InitCtxActivate(&ctx, cardId, kind, e);
    ctx.zone = zone;
    if (!EffectPassesCondition(e, &ctx))
      return EFFECT_SHOULD_NO;
  }

  return found ? EFFECT_SHOULD_YES : EFFECT_SHOULD_LEGACY;
}

u8 Effect_QueryShouldActivate(u16 cardId, u8 kind)
{
  return Effect_QueryShouldActivateAt(cardId, kind, NULL);
}

u8 Effect_HasManualTrap(u16 cardId)
{
  u16 i;

  if (cardId == CARD_NONE)
    return FALSE;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    if (sEffectRegistry[i].flags & EFFECT_FLAG_MANUAL_TRAP)
      return TRUE;
  }
  return FALSE;
}

/* The manual Trap rows of cardId (kind TRAP, ACTIVATE, EFFECT_FLAG_MANUAL_TRAP). zone is the Trap's backrow zone: it
 * sets the controller (ResolveController) and the face-up flip (EffectOp_RunScript). */
u8 Effect_TryActivateManualTrap(u16 cardId, struct DuelCard *zone)
{
  u16 i;
  u8 found = FALSE;
  u8 cancelled = FALSE;
  struct EffectCtx ctx;

  if (cardId == CARD_NONE)
    return EFFECT_DISPATCH_LEGACY;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];
    enum DuelActionResult result;

    if (e->kind != EFFECT_KIND_TRAP)
      continue;
    if (e->type != EFFECT_TYPE_ACTIVATE || e->code != EFFECT_CODE_ACTIVATE)
      continue;
    if (!(e->flags & EFFECT_FLAG_MANUAL_TRAP))
      continue;

    found = TRUE;
    InitCtxActivate(&ctx, cardId, EFFECT_KIND_TRAP, e);
    ctx.zone = zone;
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

u8 Effect_QueryManualTrap(u16 cardId, struct DuelCard *zone)
{
  u16 i;
  struct EffectCtx ctx;
  u8 found = FALSE;

  if (cardId == CARD_NONE)
    return EFFECT_SHOULD_NO;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];

    if (e->kind != EFFECT_KIND_TRAP)
      continue;
    if (e->type != EFFECT_TYPE_ACTIVATE)
      continue;
    if (!(e->flags & EFFECT_FLAG_MANUAL_TRAP))
      continue;

    found = TRUE;
    InitCtxActivate(&ctx, cardId, EFFECT_KIND_TRAP, e);
    ctx.zone = zone;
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
  u8 asked = FALSE;
  u8 accepted = TRUE;

  if ((e->flags & EFFECT_FLAG_OPT) && EffectOpt_IsUsed(EffectOptKey(e)))
    return;

  for (copy = 0; copy < EFFECT_PER_COPY_MAX; copy++) {
    InitCtxEvent(&ctx, e, ev);
    ctx.copyIndex = copy;
    if (e->condition == NULL || !e->condition(&ctx))
      break;
    if (!EffectPassesWhile(e, &ctx))
      continue;
    if (e->flags & EFFECT_FLAG_OPTIONAL) {
      /* Asked once, at the first copy that would run. A decline ends the whole row: no later copy is asked, nothing runs,
       * and OPT is not marked (ran stays FALSE). */
      if (!asked) {
        accepted = EffectOptionalAccepts(e, &ctx);
        asked = TRUE;
      }
      if (!accepted)
        return;
    }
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

/* RULE table (sEffectRuleRows, sorted by cardId at build time): binary search as CardIndexLowerBound. NULL if none. */
static const struct EffectRuleRow *RuleRowOfCard(u16 cardId)
{
  u16 lo = 0;
  u16 hi = EFFECT_RULE_ROW_COUNT;

  if (cardId == CARD_NONE)
    return NULL;

  while (lo < hi) {
    u16 mid = (u16)((lo + hi) / 2);

    if (sEffectRuleRows[mid].cardId < cardId)
      lo = (u16)(mid + 1);
    else
      hi = mid;
  }
  if (lo < EFFECT_RULE_ROW_COUNT && sEffectRuleRows[lo].cardId == cardId)
    return &sEffectRuleRows[lo];

  return NULL;
}

/* Equip table (sEffectEquipRows, sorted by cardId at build time, SK_EQUIP): binary search as RuleRowOfCard. NULL if none. */
const struct EffectEquipRow *Effect_EquipRowOfCard(u16 cardId)
{
  u16 lo = 0;
  u16 hi = EFFECT_EQUIP_ROW_COUNT;

  if (cardId == CARD_NONE)
    return NULL;

  while (lo < hi) {
    u16 mid = (u16)((lo + hi) / 2);

    if (sEffectEquipRows[mid].cardId < cardId)
      lo = (u16)(mid + 1);
    else
      hi = mid;
  }
  if (lo < EFFECT_EQUIP_ROW_COUNT && sEffectEquipRows[lo].cardId == cardId)
    return &sEffectEquipRows[lo];

  return NULL;
}

/* The EFFECT_RULE_* bits of the card's RULE row, whatever its "while" says (Effect_ZoneHasRule and Effect_CardHasRule
 * check the while). */
u64 Effect_CardRules(u16 cardId)
{
  const struct EffectRuleRow *row = RuleRowOfCard(cardId);

  return row != NULL ? row->rules : 0;
}

/* PG12: the param of the RULE row (the value the flags with a value read: ATK, TYPE_*, ATTRIBUTE_*). 0 for no row. */
u16 Effect_CardRuleParam(u16 cardId)
{
  const struct EffectRuleRow *row = RuleRowOfCard(cardId);

  return row != NULL ? row->param : 0;
}

u8 Effect_CardHasRule(u16 cardId, u64 rule)
{
  const struct EffectRuleRow *row = RuleRowOfCard(cardId);
  const struct DuelCard *zone;

  if (row == NULL || (row->rules & rule) == 0)
    return FALSE;
  if (row->whileCond == EFFECT_WHILE_ALWAYS)
    return TRUE;

  /* Card-wide, so the card's zone decides the while; a card not on the field has none to judge it by. */
  zone = FieldZoneOfCard(cardId);
  return zone != NULL && Effect_WhileHolds(row->whileCond, zone, ZoneTurnController(zone));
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
    /* PG36 (Blast Held by a Tribute): the window opens only for a Tribute Summoned attacker. */
    if ((e->flags & EFFECT_FLAG_ATTACKER_TRIBUTE) && !TributeMark_AttackerIsTributeSummoned())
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
    if ((e->flags & EFFECT_FLAG_ATTACKER_TRIBUTE) && !TributeMark_AttackerIsTributeSummoned())
      continue;

    InitCtxActivate(&ctx, cardId, EFFECT_KIND_TRAP, e);
    if (EffectRunPipeline(e, &ctx) == DUEL_ACTION_OK)
      ran = TRUE;
  }

  return ran;
}

u8 Effect_ZoneHasRule(const struct DuelCard *zone, u64 rule)
{
  const struct EffectRuleRow *row;

  if (EffectBind_ZoneHasRule(zone, rule))
    return TRUE;

  /* An Equip Spell (SK_EQUIP, its row in sEffectEquipRows) gives the monster it is equipped to its rules. */
  if (EffectEquip_ZoneHasRule(zone, rule))
    return TRUE;

  if (!EffectZone_IsFaceUpForEffects(zone))
    return FALSE;

  /* The card's own RULE bits, while its "while" holds for this zone (the owner side is read from the zone). */
  /* INF4: a face-up monster's own RULE bits are negated by Skill Drain (SkillDrainNegatesMonsterZone). */
  row = RuleRowOfCard(zone->id);
  if (row != NULL && (row->rules & rule) != 0
      && Effect_WhileHolds(row->whileCond, zone, ZoneTurnController(zone))
      && !SkillDrainNegatesMonsterZone(zone))
    return TRUE;

  /* PG30: a timed grant (SK_TIMED_GRANT, until the turn boundary) gives the controller's monsters its rule. */
  if (EffectTimedGrant_ZoneHasRule(zone, rule))
    return TRUE;

  /* A face-up Spell or Trap grant (sEffectGrantRows) gives the monster its rules. Walks the grant rows only. */
  return EffectGrant_ZoneHasRule(zone, rule);
}

u8 Effect_GlobalRuleLocks(u64 rule, u16 exceptCardId)
{
  u8 fixedRow;
  u8 col;

  /* PG21: a timed lock (SK_TIMED_LOCK, until the turn boundary) holds for either duelist; no card is exempt from it. */
  if (EffectTimedLocks_Has(rule))
    return TRUE;
  for (fixedRow = OPPONENT_BACKROW; fixedRow <= PLAYER_BACKROW; fixedRow++) {
    for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
      const struct DuelCard *zone = gFixedZones[fixedRow][col];
      const struct EffectRuleRow *row;

      if (zone == NULL || zone->id == CARD_NONE || zone->id == exceptCardId)
        continue;
      if (!EffectZone_IsFaceUpForEffects(zone))
        continue;
      row = RuleRowOfCard(zone->id);
      if (row != NULL && (row->rules & rule) != 0
          && Effect_WhileHolds(row->whileCond, zone, ZoneTurnController(zone))
          && !SkillDrainNegatesMonsterZone(zone))
        return TRUE;
    }
  }
  return FALSE;
}

u8 Effect_RowHasRule(u8 turnRow, u64 rule)
{
  u8 i;

  for (i = 0; i < MAX_ZONES_IN_ROW; i++) {
    if (Effect_ZoneHasRule(gTurnZones[turnRow][i], rule))
      return TRUE;
  }

  return FALSE;
}

/* ---- GY_IGNITION (a card in its owner's Graveyard) ---------------------------------------------------------------------
 * The rows are the EFFECT_CODE_GY_IGNITION rows of kind ACTIVATED (the manifest trigger GY_IGNITION). The position is the
 * fixed duelist's Graveyard index (0 = bottom), set on the context so ResolveController takes the owner's side. */

u8 Effect_HasGyIgnition(u16 cardId)
{
  u16 lo = 0;
  u16 hi = EFFECT_GY_IGNITION_ROW_COUNT;

  if (cardId == CARD_NONE)
    return FALSE;
  while (lo < hi) {
    u16 mid = (u16)((lo + hi) / 2);

    if (sEffectGyIgnitionRows[mid].cardId < cardId)
      lo = (u16)(mid + 1);
    else
      hi = mid;
  }
  return lo < EFFECT_GY_IGNITION_ROW_COUNT && sEffectGyIgnitionRows[lo].cardId == cardId;
}

/* TRUE if the Graveyard of fixedDuelist holds cardId at gyIndex (the copy the rows run for). */
static u8 GyIgnitionCopyIsAt(u16 cardId, u8 fixedDuelist, u8 gyIndex)
{
  if (fixedDuelist > DUEL_OPPONENT || !GraveyardExpand_IsEnabled())
    return FALSE;
  if (gyIndex >= GraveyardExpand_GetCount(fixedDuelist))
    return FALSE;
  return GraveyardExpand_GetCardAt(fixedDuelist, gyIndex) == cardId;
}

static void InitCtxGyIgnition(struct EffectCtx *ctx, u16 cardId, const struct Effect *e, u8 fixedDuelist, u8 gyIndex)
{
  InitCtxActivate(ctx, cardId, EFFECT_KIND_ACTIVATED, e);
  ctx->gyFixed = fixedDuelist;
  ctx->gyIndex = gyIndex;
}

u8 Effect_QueryGyIgnition(u16 cardId, u8 fixedDuelist, u8 gyIndex)
{
  u16 i;
  struct EffectCtx ctx;
  u8 found = FALSE;

  if (cardId == CARD_NONE)
    return EFFECT_SHOULD_NO;
  if (!GyIgnitionCopyIsAt(cardId, fixedDuelist, gyIndex))
    return EFFECT_SHOULD_NO;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];

    if (e->kind != EFFECT_KIND_ACTIVATED || e->type != EFFECT_TYPE_ACTIVATE || e->code != EFFECT_CODE_GY_IGNITION)
      continue;

    found = TRUE;
    InitCtxGyIgnition(&ctx, cardId, e, fixedDuelist, gyIndex);
    if (!EffectPassesCondition(e, &ctx))
      return EFFECT_SHOULD_NO;
  }

  return found ? EFFECT_SHOULD_YES : EFFECT_SHOULD_LEGACY;
}

u8 Effect_TryActivateGyIgnition(u16 cardId, u8 fixedDuelist, u8 gyIndex)
{
  u16 i;
  u8 ran = FALSE;
  u8 cancelled = FALSE;
  struct EffectCtx ctx;

  if (cardId == CARD_NONE)
    return EFFECT_DISPATCH_LEGACY;
  if (!GyIgnitionCopyIsAt(cardId, fixedDuelist, gyIndex))
    return EFFECT_DISPATCH_LEGACY;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];
    enum DuelActionResult result;

    if (e->kind != EFFECT_KIND_ACTIVATED || e->type != EFFECT_TYPE_ACTIVATE || e->code != EFFECT_CODE_GY_IGNITION)
      continue;

    InitCtxGyIgnition(&ctx, cardId, e, fixedDuelist, gyIndex);
    result = EffectRunPipeline(e, &ctx);
    if (result == DUEL_ACTION_OK || result == DUEL_ACTION_DUEL_OVER)
      ran = TRUE;
    if (result == DUEL_ACTION_CANCELLED)
      cancelled = TRUE;
    if (ran)
      break; /* one GY_IGNITION row per Graveyard copy: the card left the Graveyard */
  }

  if (ran)
    return EFFECT_DISPATCH_HANDLED;
  return cancelled ? EFFECT_DISPATCH_CANCELLED : EFFECT_DISPATCH_LEGACY;
}

/* ---- HAND_IGNITION (a card in its owner's hand) ------------------------------------------------------------------------
 * The rows are the EFFECT_CODE_HAND_IGNITION rows of kind ACTIVATED (the manifest trigger HAND_IGNITION). The position is the
 * hand zone of the active duelist (the card's DuelCard), set on the context as its zone, so ResolveController takes that zone
 * (it is not on the field, so the controller stays the active duelist, which is who plays from the hand). */

u8 Effect_HasHandIgnition(u16 cardId)
{
  u16 lo = 0;
  u16 hi = EFFECT_HAND_IGNITION_ROW_COUNT;

  if (cardId == CARD_NONE)
    return FALSE;
  while (lo < hi) {
    u16 mid = (u16)((lo + hi) / 2);

    if (sEffectHandIgnitionRows[mid].cardId < cardId)
      lo = (u16)(mid + 1);
    else
      hi = mid;
  }
  return lo < EFFECT_HAND_IGNITION_ROW_COUNT && sEffectHandIgnitionRows[lo].cardId == cardId;
}

/* TRUE if handZone is a card of the active duelist's hand (the zone holds cardId). */
static u8 HandZoneIsActiveHandCopy(u16 cardId, struct DuelCard *handZone)
{
  struct DuelCard **handRow = gTurnHands[ACTIVE_DUELIST];
  u8 count = IsSixCardHandEnabled() ? MAX_HAND_ZONES_SIX : MAX_ZONES_IN_ROW;
  u8 i;

  if (handZone == NULL || handZone->id != cardId)
    return FALSE;
  for (i = 0; i < count; i++) {
    if (SixCardHand_ZoneAtHandRow(handRow, i) == handZone)
      return TRUE;
  }
  return FALSE;
}

static void InitCtxHandIgnition(struct EffectCtx *ctx, u16 cardId, const struct Effect *e, struct DuelCard *handZone)
{
  InitCtxActivate(ctx, cardId, EFFECT_KIND_ACTIVATED, e);
  ctx->zone = handZone;
}

u8 Effect_QueryHandIgnition(u16 cardId, struct DuelCard *handZone)
{
  u16 i;
  struct EffectCtx ctx;
  u8 found = FALSE;

  if (cardId == CARD_NONE)
    return EFFECT_SHOULD_NO;
  if (!HandZoneIsActiveHandCopy(cardId, handZone))
    return EFFECT_SHOULD_NO;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];

    if (e->kind != EFFECT_KIND_ACTIVATED || e->type != EFFECT_TYPE_ACTIVATE || e->code != EFFECT_CODE_HAND_IGNITION)
      continue;

    found = TRUE;
    InitCtxHandIgnition(&ctx, cardId, e, handZone);
    if (!EffectPassesCondition(e, &ctx))
      return EFFECT_SHOULD_NO;
  }

  return found ? EFFECT_SHOULD_YES : EFFECT_SHOULD_LEGACY;
}

u8 Effect_TryActivateHandIgnition(u16 cardId, struct DuelCard *handZone)
{
  u16 i;
  u8 ran = FALSE;
  u8 cancelled = FALSE;
  struct EffectCtx ctx;

  if (cardId == CARD_NONE)
    return EFFECT_DISPATCH_LEGACY;
  if (!HandZoneIsActiveHandCopy(cardId, handZone))
    return EFFECT_DISPATCH_LEGACY;

  for (i = CardIndexLowerBound(cardId);
       i < EFFECT_REGISTRY_COUNT && sEffectRegistry[i].cardId == cardId; i++) {
    const struct Effect *e = &sEffectRegistry[i];
    enum DuelActionResult result;

    if (e->kind != EFFECT_KIND_ACTIVATED || e->type != EFFECT_TYPE_ACTIVATE || e->code != EFFECT_CODE_HAND_IGNITION)
      continue;

    InitCtxHandIgnition(&ctx, cardId, e, handZone);
    result = EffectRunPipeline(e, &ctx);
    if (result == DUEL_ACTION_OK || result == DUEL_ACTION_DUEL_OVER)
      ran = TRUE;
    if (result == DUEL_ACTION_CANCELLED)
      cancelled = TRUE;
    if (ran)
      break; /* one HAND_IGNITION row per hand card: the card left the hand */
  }

  if (ran)
    return EFFECT_DISPATCH_HANDLED;
  return cancelled ? EFFECT_DISPATCH_CANCELLED : EFFECT_DISPATCH_LEGACY;
}
