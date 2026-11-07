#include "global.h"
#include "constants/card_ids.h"
#include "duel.h"
#include "duel_helpers.h"
#include "effect.h"
#include "effect_battle_phase.h"
#include "effect_events.h"
#include "effect_unique.h"
#include "effect_name_lock.h"
#include "effect_scripts.h"
#include "effect_skeleton.h"
#include "effect_attack_target.h"
#include "effect_optional.h"
#include "summon_tribute.h"
#include "expanded_graveyard.h"
#include "world_suppression.h"
#include "tribute.h"
#include "gladiator_beast_battled.h"

extern u8 IsSkillDrainActiveOnField(void);

/* Trigger guards for trigger entries in tools/effect_scripts_manifest.json (generator templates).
 * Every guard is an EffectCheckFn. Rows are turn-relative (gTurnZones[ACTIVE_* / INACTIVE_*]).
 * The owner is ctx->effect->cardId. A guard that finds the owner sets ctx->zone so that
 * ResolveController (effect.c) picks the owner's duelist, and EffectOp_RunScript uses that zone.
 * A Spell row (kind SPELL) does not run while Imperial Order negates Spells, and a Field Spell row does not run while
 * World Suppression negates Field Spells (the same two helpers the legacy code uses). ACTIVATE rows are not here: the
 * activation itself is refused (Duel_IsCardActivationBlocked). Trap rows are not negated by either card.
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

/* The target gate of a trigger guard. The monster and Standby triggers (ON_SUMMON, ON_STANDBY, ON_END_PHASE,
 * ON_BATTLE_DESTROYS, ON_BATTLE_DAMAGE, ON_ANY_SPELL, ON_OPP_SUMMON, ON_OPP_ACTIVATE, ON_DESTROYED, ON_BATTLE_DESTROYED)
 * run EffectCond_SkeletonGate on the context the guard has built, so a row fires only when its steps have a target.
 * A row with EFFECT_FLAG_FIRES_WITHOUT_TARGET (manifest "fires_without_target") skips the gate and runs as it did before
 * the gate: its steps return NO_TARGET. Counts only. */
static u8 SkelTargetGate(struct EffectCtx *ctx)
{
  if (ctx->effect != NULL && (ctx->effect->flags & EFFECT_FLAG_FIRES_WITHOUT_TARGET))
    return TRUE;
  return EffectCond_SkeletonGate(ctx);
}

/* Trigger on the owner's own event: the event card is the owner, sitting in its zone (ON_DESTROYED, ON_BATTLE_DESTROYED). */
u8 EffectCond_SkelSelfEvent(struct EffectCtx *ctx)
{
  u16 owner = ctx->effect->cardId;

  if (owner == CARD_NONE || ctx->event == NULL)
    return FALSE;
  if ((GetTypeGroup(owner) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)) || IsWorldSuppressionNegatingFieldSpell(owner))
    return FALSE;
  /* Name lock: the event's controller (fixed duelist) cannot use this card's effects this turn. */
  if (NameLock_IsLocked(ctx->event->controller, owner))
    return FALSE;
  if (ctx->event->cardId != owner)
    return FALSE;
  if (ctx->event->zone == NULL || ctx->event->zone->id != owner)
    return FALSE;
  /* INF10 ("as_defender", Gravekeeper's Nobleman): the battle destroyed the owner as the defender (the opponent attacked it). */
  if (ctx->event->type == EFFECT_EVENT_ON_BATTLE_DESTROY) {
    const struct EffectScript *script = EffectScript_GetByIndex(ctx->effect->scriptIndex);

    if (script != NULL && (script->summonMode & EFFECT_EVENT_ROW_AS_DEFENDER)
        && (ctx->event->flags & EFFECT_EVENT_BATTLE_DESTROYED_AS_DEFENDER) == 0)
      return FALSE;
  }
  return SkelTargetGate(ctx);
}

/* ON_SENT_TO_GY for the owner's own send: the event names the owner. ctx->zone stays NULL: the owner is in the Graveyard (or
 * the Deck, for a mill) when the trigger runs, so its controller is the event's owner (ResolveController). The row's
 * summonMode byte carries the "from" bits and the "cause" bits (include/effect_scripts.h): a group the row names must hold one
 * of its bits in ev->flags. The target gate then runs, as the other monster triggers. */
/* ON_ADDED_TO_HAND_FROM_DECK (PG18, Watapon): the event names the owner, which a card effect just added from its owner's Deck to
 * its hand. The owner is in the hand, so there is no zone; the duelist is the event's fixed duelist (gyFixed, as the Graveyard
 * triggers do). The target gate then runs (the Special Summon needs a monster zone). */
u8 EffectCond_SkelAddedFromDeck(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev;
  u16 owner;

  if (ctx->effect == NULL || ctx->event == NULL)
    return FALSE;
  ev = ctx->event;
  owner = ctx->effect->cardId;
  if (ev->type != EFFECT_EVENT_ON_ADDED_FROM_DECK || owner == CARD_NONE || ev->cardId != owner)
    return FALSE;
  if (ev->controller > DUEL_OPPONENT)
    return FALSE;
  /* Name lock: the duelist (the event's controller) cannot use this card's effects this turn. */
  if (NameLock_IsLocked(ev->controller, owner))
    return FALSE;

  ctx->zone = NULL;
  ctx->gyFixed = ev->controller;
  ctx->gyIndex = 0xFF;
  return SkelTargetGate(ctx);
}

/* The "cause" group of an ON_SENT_TO_GY summonMode byte. Any bit of the group matches (a list of causes), except the DT7
 * pair DESTROYED_BY_EFFECT (EFFECT and DESTROY, 0x28): the send must be a destruction by a card effect, so both bits are
 * needed. A destruction by battle carries BATTLE and DESTROY, and an effect send that is not a destruction carries EFFECT only. */
static u8 SentByGroupHolds(u8 mode, u8 flags)
{
  u8 by = mode & EFFECT_EVENT_SENT_BY_MASK;

  if (by == 0)
    return TRUE;
  if ((by & (EFFECT_EVENT_SENT_BY_EFFECT | EFFECT_EVENT_SENT_BY_DESTROY)) == (EFFECT_EVENT_SENT_BY_EFFECT | EFFECT_EVENT_SENT_BY_DESTROY)
      && by == (EFFECT_EVENT_SENT_BY_EFFECT | EFFECT_EVENT_SENT_BY_DESTROY))
    return (flags & by) == by;
  return (flags & by) != 0;
}

u8 EffectCond_SkelSelfSentToGy(struct EffectCtx *ctx)
{
  const struct EffectScript *script;
  const struct EffectEvent *ev;
  u16 owner;
  u8 mode;

  if (ctx->effect == NULL || ctx->event == NULL)
    return FALSE;
  ev = ctx->event;
  owner = ctx->effect->cardId;
  if (ev->type != EFFECT_EVENT_ON_SENT_TO_GY || owner == CARD_NONE || ev->cardId != owner)
    return FALSE;
  if (ev->controller > DUEL_OPPONENT)
    return FALSE;
  if ((GetTypeGroup(owner) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)) || IsWorldSuppressionNegatingFieldSpell(owner))
    return FALSE;
  /* Name lock: the owner's duelist (the event's controller, fixed) cannot use this card's effects this turn. */
  if (NameLock_IsLocked(ev->controller, owner))
    return FALSE;

  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  if (script != NULL) {
    mode = script->summonMode;
    if ((mode & EFFECT_EVENT_SENT_FROM_MASK) && !(ev->flags & (mode & EFFECT_EVENT_SENT_FROM_MASK)))
      return FALSE;
    if (!SentByGroupHolds(mode, ev->flags))
      return FALSE;
    /* DT3 (Despair from the Dark, "cause": "OPP_EFFECT"): the send was made by the opposing duelist's effect. */
    if ((mode & EFFECT_EVENT_SENT_BY_OPPONENT) && !(ev->flags & EFFECT_EVENT_SENT_BY_OPPONENT))
      return FALSE;
    /* DT6 (Statue of the Wicked, "was_face_down"): the card was face-down on the field when it was sent. */
    if ((mode & EFFECT_SENT_WAS_FACE_DOWN_ROW) && !(ev->flags & EFFECT_EVENT_SENT_WAS_FACE_DOWN))
      return FALSE;
  }
  ctx->zone = NULL;
  return SkelTargetGate(ctx);
}

/* The summon_mode check of an ON_SUMMON / ON_OPP_SUMMON row: any one of the row's mode bits (0x1F) in ev.flags. A row with no
 * mode bits fires for any summon. */
static u8 SummonModeBitsMatch(const struct EffectScript *script, u8 flags)
{
  u8 mode = script->summonMode & EFFECT_SUMMON_MODE_MASK;

  return mode == 0 || (flags & mode) != 0;
}

/* summon_from (ON_SUMMON, SPECIAL only): the row's source bits (0xE0 of summonMode) must include the source the event carries
 * (ev.flags, EFFECT_SUMMON_FROM_*). A row with no source bits fires for any source. A TRIBUTE row keeps its tribute count in
 * the same bits, so it is not read here (the generator refuses summon_from with a tribute mode). An unknown source (0) matches
 * no row that names one. */
static u8 SummonFromMatches(const struct EffectScript *script, u8 flags)
{
  u8 from;

  if (script->summonMode & EFFECT_SUMMON_TRIBUTE)
    return TRUE;
  from = script->summonMode & EFFECT_SUMMON_FROM_MASK;
  return from == 0 || (flags & from) != 0;
}

/* ON_SUMMON "tributes" and "tributed_filter" (the generator needs summon_mode TRIBUTE for both): the tribute summon record
 * holds the exact tribute units (the 0xC0 bits, 0 = any count), and one recorded card id must match the row's filter
 * (eventFilter, 0 = none). EffectFilter_MatchCard takes no zone or run: the generator allows static card-data keys only.
 * The 0xC0 bits are read only for a TRIBUTE row (the same bits hold summon_from on a SPECIAL row). */
static u8 SummonTributeInfoMatches(const struct EffectScript *script)
{
  u8 tributes;
  u8 i;

  if ((script->summonMode & EFFECT_SUMMON_TRIBUTE) == 0)
    return TRUE;
  tributes = (script->summonMode & EFFECT_SUMMON_TRIBUTES_MASK) >> EFFECT_SUMMON_TRIBUTES_SHIFT;
  if (tributes != 0 && TributeSummonRecord_Count() != tributes)
    return FALSE;
  if (script->eventFilter == 0)
    return TRUE;
  for (i = 0; i < TRIBUTE_SUMMON_RECORD_MAX; i++) {
    if (EffectFilter_MatchCard(script->eventFilter, TributeSummonRecord_CardId(i), NULL, NULL))
      return TRUE;
  }
  return FALSE;
}

/* ON_SUMMON: as SelfEvent, and the summoned card must be face-up. A face-down Set does not fire its
 * summon effect (the summon emit sites also run for Sets). The summon_mode check, then the tribute checks (rows with
 * neither key behave as before). */
u8 EffectCond_SkelSelfSummoned(struct EffectCtx *ctx)
{
  const struct EffectScript *script;

  if (ctx->effect == NULL || ctx->effect->cardId == CARD_NONE || ctx->event == NULL)
    return FALSE;
  if ((GetTypeGroup(ctx->effect->cardId) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS))
      || IsWorldSuppressionNegatingFieldSpell(ctx->effect->cardId))
    return FALSE;
  /* Name lock: the event's controller (fixed duelist) cannot use this card's effects this turn. */
  if (NameLock_IsLocked(ctx->event->controller, ctx->effect->cardId))
    return FALSE;
  if (ctx->event->cardId != ctx->effect->cardId)
    return FALSE;
  if (ctx->event->zone == NULL || ctx->event->zone->id != ctx->effect->cardId)
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(ctx->event->zone))
    return FALSE;
  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  if (script != NULL && !SummonModeBitsMatch(script, ctx->event->flags))
    return FALSE;
  if (script != NULL && !SummonFromMatches(script, ctx->event->flags))
    return FALSE;
  if (script != NULL && !SummonTributeInfoMatches(script))
    return FALSE;
  return SkelTargetGate(ctx);
}

/* ON_TURN_STANDBY after WhoseTurn switched: the owner must belong to the duelist whose turn starts. An
 * Imperial Order on the field negates a Spell's effects, so its turn trigger does not run either, and a Field Spell's
 * does not run while World Suppression negates Field Spells. */
u8 EffectCond_SkelStandby(struct EffectCtx *ctx)
{
  struct DuelCard *zone = FaceUpOwnerOnSide(ctx->effect->cardId, ACTIVE_DUELIST_MONSTER_ROW,
                                            ACTIVE_DUELIST_BACKROW, ctx->copyIndex);

  if (zone == NULL || (GetTypeGroup(ctx->effect->cardId) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS))
      || IsWorldSuppressionNegatingFieldSpell(ctx->effect->cardId))
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

/* PG21 (ON_END_PHASE "turn": "BOTH", Ectoplasmer): a face-up copy of the owner in either backrow, at each End Phase (the copy's
 * controller is the card's own side). Imperial Order and World Suppression negate it as the others. Counts copies across both
 * backrows (ACTIVE first, then INACTIVE), so copyIndex is per copy as the per-copy row needs. */
static struct DuelCard *FaceUpOwnerAnySideBackrow(u16 cardId, u8 copyIndex)
{
  u8 skip = copyIndex;
  struct DuelCard *zone = FaceUpZoneOnRow(cardId, ACTIVE_DUELIST_BACKROW, &skip);

  if (zone == NULL)
    zone = FaceUpZoneOnRow(cardId, INACTIVE_DUELIST_BACKROW, &skip);
  return zone;
}

u8 EffectCond_SkelEndPhaseBoth(struct EffectCtx *ctx)
{
  struct DuelCard *zone = FaceUpOwnerAnySideBackrow(ctx->effect->cardId, ctx->copyIndex);

  if (zone == NULL || (GetTypeGroup(ctx->effect->cardId) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS))
      || IsWorldSuppressionNegatingFieldSpell(ctx->effect->cardId))
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

/* ON_TURN_STANDBY: the owner must belong to the duelist whose turn just ended (and not be negated, as above). */
u8 EffectCond_SkelEndPhase(struct EffectCtx *ctx)
{
  struct DuelCard *zone = FaceUpOwnerOnSide(ctx->effect->cardId, INACTIVE_DUELIST_MONSTER_ROW,
                                            INACTIVE_DUELIST_BACKROW, ctx->copyIndex);

  if (zone == NULL || (GetTypeGroup(ctx->effect->cardId) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS))
      || IsWorldSuppressionNegatingFieldSpell(ctx->effect->cardId))
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

static u8 OtherFixedDuelist(u8 fixedDuelist);
static u8 BackrowOfFixed(u8 fixedDuelist);

/* GY_STANDBY / GY_END_PHASE (ON_TURN_STANDBY, the turn boundary). The owner is in a Graveyard, not on the field, so the guard
 * counts the owner's Graveyard copies of one fixed duelist, bottom to top (GraveyardExpand_GetCardAt, index 0 = bottom). The
 * copyIndex-th copy is the one this run is for (per copy, RunPerCopyRow). The guard sets ctx->gyFixed / gyIndex, leaves
 * ctx->zone NULL (ResolveController reads gyFixed), and then runs the target gate.
 * The side: GY_STANDBY is the new turn player (the event's controller, a fixed duelist); GY_END_PHASE is the other one, the
 * player whose turn just ended. The Graveyard is not negated by Imperial Order or World Suppression (no field zone). */
static u8 GraveyardOwnerGuard(struct EffectCtx *ctx, u8 fixedDuelist)
{
  u16 owner = ctx->effect->cardId;
  u8 count = GraveyardExpand_GetCount(fixedDuelist);
  u8 skip = ctx->copyIndex;
  u8 i;

  for (i = 0; i < count; i++) {
    if (GraveyardExpand_GetCardAt(fixedDuelist, i) != owner)
      continue;
    if (skip == 0) {
      ctx->gyFixed = fixedDuelist;
      ctx->gyIndex = i;
      ctx->zone = NULL;
      return SkelTargetGate(ctx);
    }
    skip--;
  }
  return FALSE;
}

/* GY_STANDBY: the owner is in the Graveyard of the duelist whose turn starts (the event's controller). */
u8 EffectCond_SkelGyStandby(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  if (ctx->effect == NULL || ctx->effect->cardId == CARD_NONE || ev == NULL || ev->controller > DUEL_OPPONENT)
    return FALSE;
  return GraveyardOwnerGuard(ctx, ev->controller);
}

/* GY_END_PHASE: the owner is in the Graveyard of the duelist whose turn just ended (the other fixed duelist). */
u8 EffectCond_SkelGyEndPhase(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  if (ctx->effect == NULL || ctx->effect->cardId == CARD_NONE || ev == NULL || ev->controller > DUEL_OPPONENT)
    return FALSE;
  return GraveyardOwnerGuard(ctx, OtherFixedDuelist(ev->controller));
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
  if ((GetTypeGroup(ctx->effect->cardId) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS))
      || IsWorldSuppressionNegatingFieldSpell(ctx->effect->cardId))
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
  return SkelTargetGate(ctx);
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
  if ((GetTypeGroup(ctx->effect->cardId) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS))
      || IsWorldSuppressionNegatingFieldSpell(ctx->effect->cardId))
    return FALSE;

  ctx->zone = zone;
  return TRUE;
}

/* ---- monster events ----------------------------------------------------------------------
 * The owner is a monster (the generator refuses a Spell or Trap for these triggers), so Imperial Order and World
 * Suppression never negate them and their guards do not check either.
 * ON_ANY_SPELL, ON_BATTLE_DESTROYS, ON_BATTLE_DAMAGE and ON_OPP_SUMMON. The owner is a monster that must be face-up on the
 * field. The guards only count, so they are safe in the AI simulation. They never refuse for lack of targets (the steps
 * return NO_TARGET, as for the other triggers). */

static u8 OtherFixedDuelist(u8 fixedDuelist)
{
  return fixedDuelist == DUEL_PLAYER ? DUEL_OPPONENT : DUEL_PLAYER;
}

/* Turn-relative monster row of a fixed duelist. */
static u8 MonsterRowOfFixed(u8 fixedDuelist)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[fixedDuelist])
    return ACTIVE_DUELIST_MONSTER_ROW;
  return INACTIVE_DUELIST_MONSTER_ROW;
}

/* The copyIndex-th face-up copy of cardId on either monster row (the active duelist's row first). */
static struct DuelCard *FaceUpMonsterCopyAnySide(u16 cardId, u8 copyIndex)
{
  u8 skip = copyIndex;
  struct DuelCard *zone = FaceUpZoneOnRow(cardId, ACTIVE_DUELIST_MONSTER_ROW, &skip);

  if (zone == NULL)
    zone = FaceUpZoneOnRow(cardId, INACTIVE_DUELIST_MONSTER_ROW, &skip);
  return zone;
}

/* ON_ANY_SPELL: a Spell activation by either duelist (EFFECT_EVENT_ACTIVATE_SPELL). Every face-up copy fires (per copy). */
/* The row's event_filter (its script's eventFilter, 0 = any) against the event's card: the card the event names, in the zone it
 * was activated from (EffectFilter_MatchCardOwnedBy, as the other event filters). */
static u8 EventFilterMatchesRow(const struct EffectCtx *ctx)
{
  const struct EffectScript *script = ctx->effect != NULL ? EffectScript_GetByIndex(ctx->effect->scriptIndex) : NULL;

  if (script == NULL || script->eventFilter == 0)
    return TRUE;
  return EffectFilter_MatchCardOwnedBy(script->eventFilter, ctx->event->cardId, ctx->event->zone, ctx->effect->cardId);
}

/* PG44 (Pandemonium, ON_ANY_SENT_TO_GY): the face-up copy of the owner in either backrow (a Field Spell: one copy at a time). */
static struct DuelCard *FaceUpBackrowCopyAnySide(u16 cardId)
{
  u8 skip = 0;
  struct DuelCard *zone = FaceUpZoneOnRow(cardId, ACTIVE_DUELIST_BACKROW, &skip);

  if (zone == NULL)
    zone = FaceUpZoneOnRow(cardId, INACTIVE_DUELIST_BACKROW, &skip);
  return zone;
}

/* PG44 ON_ANY_SENT_TO_GY: a card left the field for the Graveyard (EFFECT_EVENT_ON_SENT_TO_GY, sent from the field). The row's
 * "from" and "cause" bits (summonMode) and its event_filter (the sent card) must match. The context zone is the zone the card left,
 * so the row's controller is the sent card's owner: the duelist the optional prompt is asked of (EVENT_OWNER). A copy never reacts
 * to its own leaving. Then the owner's face-up Field Spell copy and the skeleton gate. */
u8 EffectCond_SkelAnySentToGy(struct EffectCtx *ctx)
{
  const struct EffectScript *script;
  const struct EffectEvent *ev;
  struct DuelCard *zone;
  u8 mode;

  if (ctx->effect == NULL || ctx->event == NULL)
    return FALSE;
  ev = ctx->event;
  if (ev->type != EFFECT_EVENT_ON_SENT_TO_GY || ev->cardId == CARD_NONE || ev->controller > DUEL_OPPONENT)
    return FALSE;
  if (ev->cardId == ctx->effect->cardId || ev->zone == NULL || (ev->flags & EFFECT_EVENT_SENT_FROM_FIELD) == 0)
    return FALSE;
  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  if (script != NULL) {
    mode = script->summonMode;
    if ((mode & EFFECT_EVENT_SENT_FROM_MASK) && !(ev->flags & (mode & EFFECT_EVENT_SENT_FROM_MASK)))
      return FALSE;
    if (!SentByGroupHolds(mode, ev->flags))
      return FALSE;
    if ((mode & EFFECT_EVENT_SENT_BY_OPPONENT) && !(ev->flags & EFFECT_EVENT_SENT_BY_OPPONENT))
      return FALSE;
  }
  if (!EventFilterMatchesRow(ctx))
    return FALSE;
  if (FaceUpBackrowCopyAnySide(ctx->effect->cardId) == NULL)
    return FALSE;
  zone = ev->zone;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

u8 EffectCond_SkelAnySpell(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  struct DuelCard *zone;

  if (ev == NULL || ctx->effect == NULL || !(ev->flags & EFFECT_EVENT_ACTIVATE_SPELL))
    return FALSE;
  /* PG24 event_filter (Spirit of the Pot of Greed: card_id POT_OF_GREED): the activated card must match the row's filter. */
  if (!EventFilterMatchesRow(ctx))
    return FALSE;
  zone = FaceUpMonsterCopyAnySide(ctx->effect->cardId, ctx->copyIndex);
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

/* summonMode bit of an ON_BATTLE_DESTROYS row with "battle_position": "DEFENSE" (generator BATTLE_POSITION_ROW_BIT). */
#define BATTLE_POSITION_ROW_DEFENSE 0x01

/* TRUE when the row is a "battle_position": "DEFENSE" row (its EffectScript summonMode carries the bit). */
static u8 BattlePositionRowIsDefense(struct EffectCtx *ctx)
{
  const struct EffectScript *script = EffectScript_GetByIndex(ctx->effect->scriptIndex);

  return script != NULL && (script->summonMode & BATTLE_POSITION_ROW_DEFENSE) != 0;
}

/* ON_BATTLE_DESTROYS: the event names this card as the battle winner (ev->zone is its zone, ev->cardId its id). A row with
 * "battle_position": "DEFENSE" (PG21, Andro Sphinx) also needs the loser to have been in Defense Position (EFFECT_EVENT_BATTLE_LOSER_DEFENSE). */
u8 EffectCond_SkelBattleDestroys(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_BATTLE_DESTROYS || owner == CARD_NONE)
    return FALSE;
  if (ev->cardId != owner || ev->zone == NULL || ev->zone->id != owner)
    return FALSE;
  if (!(ev->flags & EFFECT_EVENT_BATTLE_LOSER_DEFENSE) && BattlePositionRowIsDefense(ctx))
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(ev->zone))
    return FALSE;
  ctx->zone = ev->zone;
  return SkelTargetGate(ctx);
}

/* GB1: the row's while is self_battled_this_turn, or GB2 self_summoned_by_gb_and_battled (the Gladiator Beast tag-out). Such a row needs no remembered kill: its
 * own while carries the battle condition. */
static u8 EndOfBattleRowIsBattled(const struct EffectCtx *ctx)
{
  const struct EffectScript *script;

  if (ctx->effect == NULL || ctx->effect->scriptIndex == EFFECT_SCRIPT_INDEX_NONE)
    return FALSE;
  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  return script != NULL && (Effect_WhileCondIsKind(script->whileCond, EFFECT_WHILE_BATTLED_THIS_TURN)
                            || Effect_WhileCondIsKind(script->whileCond, EFFECT_WHILE_SUMMONED_BY_GB_AND_BATTLED));
}

/* PG28 (Vampire Baby): ON_END_OF_BATTLE_PHASE. The turn duelist (the event's controller) has a remembered battle kill, and this card
 * is a face-up monster of that side. The kill is the one a Vampire Baby of that duelist set (EffectBattlePhase_RememberKill).
 * GB1: a row with while self_battled_this_turn (no remembered kill) is the Gladiator Beast tag-out; see EndOfBattleRowIsBattled. */
u8 EffectCond_SkelEndOfBattlePhase(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;
  struct DuelCard *zone;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_END_OF_BATTLE_PHASE || owner == CARD_NONE || ev->controller > DUEL_OPPONENT)
    return FALSE;
  if (!EndOfBattleRowIsBattled(ctx) && EffectBattlePhase_RememberedKill(ev->controller) == CARD_NONE)
    return FALSE;
  zone = FaceUpOwnerOnSide(owner, ACTIVE_DUELIST_MONSTER_ROW, ACTIVE_DUELIST_BACKROW, ctx->copyIndex);
  if (zone == NULL || !EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

/* summonMode bits of an ON_BATTLED row (generator BATTLED_ROW_BITS): the event's flags the row needs. */
#define BATTLED_ROW_SELF_ATTACKED    0x01 /* "self_attacked": this monster was the attacked one */
#define BATTLED_ROW_SELF_DEFENSE     0x02 /* "self_defense": this monster was in Defense Position at the battle */
#define BATTLED_ROW_OPP_NOT_DESTROYED 0x04 /* "opp_not_destroyed": the other monster survived the battle */
#define BATTLED_ROW_OPP_ATK_LT_SELF_DEF 0x08 /* "opp_atk_lt_self_def": the other monster's ATK is below this one's DEF */

/* ON_BATTLED (PG23): the event names the surviving monster (partnerRow / partnerCol, the owner): this card, face-up for effects,
 * and the event flags match the row's bits (BATTLED_ROW_*). The other monster is the event card (ev->cardId; ev->zone NULL when the
 * battle destroyed it), so a "target": "EVENT" step reads it. Then the target gate. ctx->zone is the monster. */
u8 EffectCond_SkelBattled(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  const struct EffectScript *script;
  struct DuelCard *zone;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;
  u8 bits;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_BATTLED || owner == CARD_NONE)
    return FALSE;
  zone = EffectEvent_BattledPartnerZone(ev);
  if (zone == NULL || zone->id != owner || !EffectZone_IsFaceUpForEffects(zone))
    return FALSE;

  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  bits = script != NULL ? script->summonMode : 0;
  if ((bits & BATTLED_ROW_SELF_ATTACKED) && !(ev->flags & EFFECT_EVENT_BATTLED_SELF_ATTACKED))
    return FALSE;
  if ((bits & BATTLED_ROW_SELF_DEFENSE) && !(ev->flags & EFFECT_EVENT_BATTLED_SELF_DEFENSE))
    return FALSE;
  if ((bits & BATTLED_ROW_OPP_NOT_DESTROYED) && (ev->flags & EFFECT_EVENT_BATTLED_OPP_DESTROYED))
    return FALSE;
  if ((bits & BATTLED_ROW_OPP_ATK_LT_SELF_DEF) && !(ev->flags & EFFECT_EVENT_BATTLED_OPP_ATK_LT_SELF_DEF))
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

/* ON_BATTLE_DAMAGE: the event names this card as the dealer (ev->zone is its zone). The damaged duelist is then the
 * opponent, which the event carries. */
u8 EffectCond_SkelBattleDamage(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_BATTLE_DAMAGE || owner == CARD_NONE)
    return FALSE;
  if (ev->cardId != owner || ev->zone == NULL || ev->zone->id != owner)
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(ev->zone))
    return FALSE;
  ctx->zone = ev->zone;
  return SkelTargetGate(ctx);
}

/* ON_FLIP: the event names this card (a Set turned face-up, EffectEvent_EmitFlipped), and it is face-up for effects now. Then
 * the target gate, as the other monster triggers. ctx->zone is the monster. */
/* PG24: TRUE when the ON_FLIP row is a "flip_summon" row (the generator stores FLIP_SUMMON_ROW_BIT in its summonMode byte). */
#define FLIP_SUMMON_ROW_BIT 0x01

static u8 FlipSummonRowNeedsFlipSummon(const struct EffectCtx *ctx)
{
  const struct EffectScript *script = ctx->effect != NULL ? EffectScript_GetByIndex(ctx->effect->scriptIndex) : NULL;

  return script != NULL && (script->summonMode & FLIP_SUMMON_ROW_BIT) != 0;
}

u8 EffectCond_SkelSelfFlipped(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_FLIP || owner == CARD_NONE)
    return FALSE;
  if (ev->cardId != owner || ev->zone == NULL || ev->zone->id != owner)
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(ev->zone))
    return FALSE;
  /* PG24 "flip_summon" (summonMode bit FLIP_SUMMON_ROW_BIT): only the player's own Flip Summon (EFFECT_EVENT_FLIP_SUMMON). */
  if (FlipSummonRowNeedsFlipSummon(ctx) && (ev->flags & EFFECT_EVENT_FLIP_SUMMON) == 0)
    return FALSE;
  ctx->zone = ev->zone;
  return SkelTargetGate(ctx);
}

/* ON_ATTACK_DECLARED: this card is the attack origin (EffectSkeleton_AttackOriginZone), face-up for effects. The event's
 * target must match the row's event_filter (a filter index; 0 = no filter). A direct attack has no target, so a row with a
 * filter never fires on it. Then the target gate. ctx->zone is the attacker. */
u8 EffectCond_SkelAttackDeclared(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  const struct EffectScript *script;
  struct DuelCard *zone;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_ATTACK_DECLARED || owner == CARD_NONE)
    return FALSE;
  zone = EffectSkeleton_AttackOriginZone();
  if (zone == NULL || zone->id != owner || !EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  if (script != NULL && script->eventFilter != 0
      && !EffectFilter_MatchCardOwnedBy(script->eventFilter, ev->cardId, ev->zone, owner))
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

/* INF20 (Lightsworn Barrier): a TRAP_ON_ATTACK row with an event_filter runs only when the attacked monster (the attack window's target,
 * EffectAttackTarget_Zone) matches the filter, as the trap's controller's monster. A direct attack has no target, so the row does not
 * fire. The row without a filter is the plain attack-window gate (EffectCond_SkeletonGate). */
u8 EffectCond_SkelTrapAttack(struct EffectCtx *ctx)
{
  const struct EffectScript *script = ctx->effect != NULL ? EffectScript_GetByIndex(ctx->effect->scriptIndex) : NULL;
  struct DuelCard *target = NULL;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;

  if (script != NULL && script->eventFilter != 0) {
    if (!EffectAttackTarget_Zone(&target))
      return FALSE;
    if (!EffectFilter_MatchCardOwnedBy(script->eventFilter, target->id, target, owner))
      return FALSE;
  }
  return EffectCond_SkeletonGate(ctx);
}

/* ON_ATTACKED: the event's defender is this card, face-up for effects. The event's timing flag (EFFECT_EVENT_ATTACK_AFTER_DAMAGE)
 * must match the row's (EFFECT_FLAG_ATTACK_AFTER_DAMAGE), so a row runs once per attack at its own timing. Then the target gate. */
u8 EffectCond_SkelAttacked(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;
  u8 rowAfter;
  u8 eventAfter;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_ATTACKED || owner == CARD_NONE)
    return FALSE;
  rowAfter = (ctx->effect->flags & EFFECT_FLAG_ATTACK_AFTER_DAMAGE) != 0;
  eventAfter = (ev->flags & EFFECT_EVENT_ATTACK_AFTER_DAMAGE) != 0;
  if (rowAfter != eventAfter)
    return FALSE;
  if (ev->cardId != owner || ev->zone == NULL || ev->zone->id != owner)
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(ev->zone))
    return FALSE;
  ctx->zone = ev->zone;
  return SkelTargetGate(ctx);
}

/* ON_OPP_SUMMON: EFFECT_EVENT_ON_SUMMON for a face-up monster whose controller is not the owner's. The owner is a face-up
 * copy on the other side (the copyIndex-th, per copy). The summoned monster must still hold the card the event named. */
u8 EffectCond_SkelOppSummon(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  const struct EffectScript *script;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;
  struct DuelCard *zone;
  u8 skip;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_SUMMON || owner == CARD_NONE || ev->controller > DUEL_OPPONENT)
    return FALSE;
  if (ev->cardId == CARD_NONE || ev->zone == NULL || ev->zone->id != ev->cardId)
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(ev->zone))
    return FALSE;
  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  if (script != NULL && !SummonModeBitsMatch(script, ev->flags))
    return FALSE;

  skip = ctx->copyIndex;
  zone = FaceUpZoneOnRow(owner, MonsterRowOfFixed(OtherFixedDuelist(ev->controller)), &skip);
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

/* ON_MY_SUMMON "tributes_min" (the legacy Precious Cards rule, kept): the summoned monster itself requires at least N tributes
 * (GetNumRequiredTributes, which Double Coston can lower), and the Tribute Summon paid at least N units. A Double Coston paid
 * for a dark monster adds its bonus unit (GetDoubleCostonDarkBonusPaid) on top of the record. */
static u8 TributesMinMatches(u16 summonCardId, u8 min)
{
  u8 paid = TributeSummonRecord_Count();

  if (GetNumRequiredTributes(summonCardId) < min)
    return FALSE;
  if (GetDoubleCostonDarkBonusPaid() > 0 && CardQualifiesForDoubleCostonDarkBonus(summonCardId))
    paid += GetDoubleCostonDarkBonusPaid();
  return paid >= min;
}

/* ON_MY_SUMMON (Spell or Trap rows, stays_on_field): EFFECT_EVENT_ON_SUMMON for a monster the owner's controller summons, while a
 * face-up copy of the owner is in that controller's backrow (the copyIndex-th, per copy). The summon_mode check, then the
 * tributes_min check (the 0xC0 bits: the tribute record must hold at least that many units; 0 = any), then the target gate.
 * The summoned monster must be face-up for effects, as for ON_OPP_SUMMON. */
u8 EffectCond_SkelMySummon(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  const struct EffectScript *script;
  u16 owner = ctx->effect != NULL ? ctx->effect->cardId : CARD_NONE;
  struct DuelCard *zone;
  u8 tributesMin;
  u8 skip;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_SUMMON || owner == CARD_NONE || ev->controller > DUEL_OPPONENT)
    return FALSE;
  if ((GetTypeGroup(owner) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)) || IsWorldSuppressionNegatingFieldSpell(owner))
    return FALSE;
  if (NameLock_IsLocked(ev->controller, owner))
    return FALSE;
  if (ev->cardId == CARD_NONE || ev->zone == NULL || ev->zone->id != ev->cardId)
    return FALSE;
  if (!EffectZone_IsFaceUpForEffects(ev->zone))
    return FALSE;
  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  if (script == NULL || !SummonModeBitsMatch(script, ev->flags))
    return FALSE;
  tributesMin = (script->summonMode & EFFECT_SUMMON_TRIBUTES_MASK) >> EFFECT_SUMMON_TRIBUTES_SHIFT;
  if (tributesMin != 0 && !TributesMinMatches(ev->cardId, tributesMin))
    return FALSE;

  skip = ctx->copyIndex;
  zone = FaceUpZoneOnRow(owner, BackrowOfFixed(ev->controller), &skip);
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

/* ---- trap events (TRAP_ON_*) ---------------------------------------------------------------
 * A trap event entry fires for its controller when the event happens, if the trap is in the controller's backrow and
 * is Set, or is face-up because it stays_on_field. A Set trap that fires is turned face-up by EffectOp_RunScript and,
 * unless it stays, goes to the graveyard (SK_DESTROY_SELF). A trap that Royal Decree or another lock blocks does not
 * fire (Duel_IsCardActivationBlocked). Unlike the monster guards, a trap event also runs the skeleton gate: a copy whose
 * steps have no target does not fire, so it is not used up (a flip-only entry has no steps and passes). */

/* Turn row of a duelist's backrow (the trap guards read the turn rows, as the other guards do). */
static u8 BackrowTurnRowOf(u8 fixedDuelist)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[fixedDuelist])
    return ACTIVE_DUELIST_BACKROW;
  return INACTIVE_DUELIST_BACKROW;
}

/* One backrow row's copy of owner, by the rules below. skip counts the matches to pass (see TrapEventCopy). exclude (may be
 * NULL) is a zone that is never a copy: a trap does not react to its own leaving (ON_SENT_TO_GY). */
static struct DuelCard *TrapCopyOnRow(u16 owner, u8 row, u8 stays, u8 faceUpOnly, u8 *skip,
                                      const struct DuelCard *exclude)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gTurnZones[row][col];

    if (zone == NULL || zone->id != owner || zone == exclude)
      continue;
    if (faceUpOnly) {
      if (!EffectZone_IsFaceUpForEffects(zone))
        continue;
    } else if (!stays) {
      if (!EffectZone_IsFaceUpForEffects(zone))
        return zone;
      continue;
    }
    if (*skip == 0)
      return zone;
    (*skip)--;
  }
  return NULL;
}

/* The copy of the owner (a trap) in one duelist's backrow that the event may resolve, or NULL.
 * faceUpOnly: a face-up copy only (TRAP_ON_MY_STANDBY). Otherwise:
 *  - a stays_on_field owner: the copyIndex-th copy on the row, Set or face-up. Its copies stay on the field, so
 *    copyIndex is stable across the per-copy loop (RunPerCopyRow).
 *  - any other owner: the first Set copy, whatever copyIndex is. Each such copy leaves the field when it resolves, so
 *    the next Set copy is then the first one. */
static struct DuelCard *TrapEventCopy(u16 owner, u8 fixedDuelist, u8 copyIndex, u8 faceUpOnly)
{
  u8 skip = copyIndex;

  /* The lock is the copy's own duelist's (fixedDuelist), not the turn player's: an opponent's Trap in the attack window is
   * checked against its controller (Mirage Dragon's OPP_NO_TRAPS_IN_BATTLE_PHASE). */
  if (owner == CARD_NONE || fixedDuelist > DUEL_OPPONENT || Duel_IsCardActivationBlockedFor(fixedDuelist, owner))
    return NULL;
  return TrapCopyOnRow(owner, BackrowTurnRowOf(fixedDuelist), Effect_CardStaysOnField(owner), faceUpOnly, &skip, NULL);
}

/* The copyIndex-th copy on either backrow (the active duelist's first), by the same rules, never exclude. */
static struct DuelCard *TrapEventCopyAnySideExcept(u16 owner, u8 copyIndex, const struct DuelCard *exclude)
{
  u8 skip = copyIndex;
  u8 stays;
  struct DuelCard *zone;

  if (owner == CARD_NONE)
    return NULL;
  stays = Effect_CardStaysOnField(owner);
  /* Each backrow's copies are checked against that row's own duelist (see TrapEventCopy). */
  if (!Duel_IsCardActivationBlockedFor(Duel_FixedDuelistForTurnDuelist(ACTIVE_DUELIST), owner))
    zone = TrapCopyOnRow(owner, ACTIVE_DUELIST_BACKROW, stays, FALSE, &skip, exclude);
  else
    zone = NULL;
  if (zone == NULL && !Duel_IsCardActivationBlockedFor(Duel_FixedDuelistForTurnDuelist(INACTIVE_DUELIST), owner))
    zone = TrapCopyOnRow(owner, INACTIVE_DUELIST_BACKROW, stays, FALSE, &skip, exclude);
  return zone;
}

/* TRAP_ON_ANY_SPELL: the copyIndex-th copy on either backrow (the active duelist's first), by the same rules. */
static struct DuelCard *TrapEventCopyAnySide(u16 owner, u8 copyIndex)
{
  return TrapEventCopyAnySideExcept(owner, copyIndex, NULL);
}

/* Sets ctx->zone to the trap copy on fixedDuelist's backrow and TRUE when the copy's steps have a target (the
 * skeleton gate, as ACTIVATE rows; a trap with no legal target is not used up). Otherwise FALSE. */
static u8 TrapEventFor(struct EffectCtx *ctx, u8 fixedDuelist, u8 faceUpOnly)
{
  struct DuelCard *zone;

  if (ctx->effect == NULL || fixedDuelist > DUEL_OPPONENT)
    return FALSE;
  zone = TrapEventCopy(ctx->effect->cardId, fixedDuelist, ctx->copyIndex, faceUpOnly);
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return EffectCond_SkeletonGate(ctx);
}

/* TRAP_ON_ANY_SPELL: ON_CARD_ACTIVATE for a Spell, by either duelist. The copy is on either backrow. */
u8 EffectCond_SkelTrapAnySpell(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  struct DuelCard *zone;

  if (ev == NULL || ctx->effect == NULL || !(ev->flags & EFFECT_EVENT_ACTIVATE_SPELL))
    return FALSE;
  zone = TrapEventCopyAnySide(ctx->effect->cardId, ctx->copyIndex);
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return EffectCond_SkeletonGate(ctx);
}

/* TRAP_ON_CARD_SENT_TO_GY: EFFECT_EVENT_ON_SENT_TO_GY. The copy may be on either backrow (as Skull Invitation was). The
 * sent card must match the row's event_filter (the script's eventFilter, 0 = any). A copy never reacts to its own
 * leaving: the zone the event names is not a copy. Then the skeleton gate, as the other trap events. */
u8 EffectCond_SkelTrapCardSentToGy(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  const struct EffectScript *script;
  struct DuelCard *zone;

  if (ev == NULL || ctx->effect == NULL || ev->type != EFFECT_EVENT_ON_SENT_TO_GY)
    return FALSE;
  if (ev->controller > DUEL_OPPONENT || ev->cardId == CARD_NONE)
    return FALSE;
  /* Their text says "sent from the field to the Graveyard": only a field send counts (a hand discard or a Deck mill does not). */
  if ((ev->flags & EFFECT_EVENT_SENT_FROM_FIELD) == 0)
    return FALSE;
  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  if (script == NULL || !EffectFilter_MatchCardOwnedBy(script->eventFilter, ev->cardId, ev->zone, ctx->effect->cardId))
    return FALSE;
  /* INF10 (Snake Whistle, Backfire): "cause": "DESTROYED" takes a destruction only (Duel_DestroyZone, a battle destroy), not a
   * tribute, a discard or a cost. */
  if ((script->summonMode & EFFECT_EVENT_SENT_TRAP_DESTROYED_ROW) && (ev->flags & EFFECT_EVENT_SENT_BY_DESTROY) == 0)
    return FALSE;
  if (script->summonMode & EFFECT_EVENT_SENT_TRAP_OWN_GY_ROW) {
    /* INF10 ("own_gy"): the copies of the sent card's own controller. A FACE_UP row (Backfire) reads only a face-up copy. */
    zone = TrapEventCopy(ctx->effect->cardId, ev->controller, ctx->copyIndex,
                         (ctx->effect->flags & EFFECT_FLAG_FACE_UP_COPY_ONLY) != 0);
  } else if (script->summonMode & EFFECT_EVENT_SENT_TO_OPP_GY_ROW) {
    /* PG30 (Coffin Seller, "to_opp_gy"): the send went to the Graveyard of the duelist the copy opposes. Only that backrow holds
     * the copies that count, so the copy index is taken on it alone. */
    zone = TrapEventCopy(ctx->effect->cardId, OtherFixedDuelist(ev->controller), ctx->copyIndex, FALSE);
  } else {
    zone = TrapEventCopyAnySideExcept(ctx->effect->cardId, ctx->copyIndex, ev->zone);
  }
  if (zone == NULL)
    return FALSE;
  /* INF11 ("copy": "SET", Snake Whistle): a Set copy only. A non-stays Trap's copy is already a Set copy; this keeps the flag honest. */
  if ((ctx->effect->flags & EFFECT_FLAG_SET_COPY_ONLY) && EffectZone_IsFaceUpForEffects(zone))
    return FALSE;
  ctx->zone = zone;
  return EffectCond_SkeletonGate(ctx);
}

/* PG30: the copyIndex-th Set (face-down) copy of owner on one backrow row (the copies that a "copy": "SET" row acts on). */
static struct DuelCard *TrapSetCopyOnRow(u16 owner, u8 row, u8 *skip)
{
  u8 col;

  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gTurnZones[row][col];

    if (zone == NULL || zone->id != owner || EffectZone_IsFaceUpForEffects(zone))
      continue;
    if (*skip == 0)
      return zone;
    (*skip)--;
  }
  return NULL;
}

/* TRAP_ON_OPP_TURN_START: ON_TURN_STANDBY, and the event's duelist (the one whose turn starts) is not the trap's. A row with
 * EFFECT_FLAG_SET_COPY_ONLY ("copy": "SET", PG30 Tornado Wall) runs for a Set copy only. */
u8 EffectCond_SkelTrapOppTurnStart(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  u8 fixedDuelist;
  u8 skip;
  struct DuelCard *zone;

  if (ev == NULL || ev->controller > DUEL_OPPONENT)
    return FALSE;
  if (ctx->effect == NULL || (ctx->effect->flags & EFFECT_FLAG_SET_COPY_ONLY) == 0)
    return TrapEventFor(ctx, OtherFixedDuelist(ev->controller), FALSE);

  fixedDuelist = OtherFixedDuelist(ev->controller);
  if (ctx->effect->cardId == CARD_NONE || Duel_IsCardActivationBlockedFor(fixedDuelist, ctx->effect->cardId))
    return FALSE;
  skip = ctx->copyIndex;
  zone = TrapSetCopyOnRow(ctx->effect->cardId, BackrowTurnRowOf(fixedDuelist), &skip);
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return EffectCond_SkeletonGate(ctx);
}

/* PG30 (Morale Boost): an Equip Spell was registered on or left its monster (EFFECT_EVENT_ON_EQUIP / _LEAVE). The event's card must be a
 * Spell (a Trap that equips, Tyrant Wing or Spark Blaster, is not an Equip Spell). Per copy: each face-up copy of the row's card on
 * either backrow, then the skeleton target gate (the steps have no target of their own). */
static u8 SpellEquipEventFor(struct EffectCtx *ctx, u8 eventId)
{
  const struct EffectEvent *ev = ctx->event;
  struct DuelCard *zone;

  if (ev == NULL || ctx->effect == NULL || ev->type != eventId)
    return FALSE;
  if (ev->cardId == CARD_NONE || GetTypeGroup(ev->cardId) != TYPE_GROUP_SPELL)
    return FALSE;
  zone = FaceUpOwnerAnySideBackrow(ctx->effect->cardId, ctx->copyIndex);
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

u8 EffectCond_SkelSpellEquip(struct EffectCtx *ctx)
{
  return SpellEquipEventFor(ctx, EFFECT_EVENT_ON_EQUIP);
}

u8 EffectCond_SkelSpellEquipLeave(struct EffectCtx *ctx)
{
  return SpellEquipEventFor(ctx, EFFECT_EVENT_ON_EQUIP_LEAVE);
}

/* TRAP_ON_MY_STANDBY: ON_TURN_STANDBY, and the trap's controller is the duelist whose turn starts. Face-up only. */
u8 EffectCond_SkelTrapMyStandby(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  if (ev == NULL || ev->controller > DUEL_OPPONENT)
    return FALSE;
  return TrapEventFor(ctx, ev->controller, TRUE);
}

/* TRAP_ON_MY_DISCARD (PG42, Forced Requisition): ON_DISCARD (EffectEvent_EmitDiscard) for a discard by the trap's own controller.
 * Per copy: a Set copy (the activation) and a face-up copy (stays_on_field, the continuing effect), like TRAP_ON_OPP_SPELL. The
 * opponent's discards name the other duelist, so they never run it: that is the recursion guard (the opponent's forced discard
 * does not retrigger the trap). */
u8 EffectCond_SkelTrapMyDiscard(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  if (ev == NULL || ev->type != EFFECT_EVENT_ON_DISCARD || ev->controller > DUEL_OPPONENT)
    return FALSE;
  return TrapEventFor(ctx, ev->controller, FALSE);
}

/* TRAP_ON_OPP_SPELL: ON_CARD_ACTIVATE for a Spell; the activating duelist is the opponent of the trap's controller. The row's
 * "event_filter" (PG31, Jar Robber: card_id POT_OF_GREED) picks the Spells: the activated card must match it. */
u8 EffectCond_SkelTrapOppSpell(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  const struct EffectScript *script;

  if (ev == NULL || !(ev->flags & EFFECT_EVENT_ACTIVATE_SPELL) || ev->controller > DUEL_OPPONENT)
    return FALSE;
  if (ctx->effect != NULL) {
    script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
    if (script != NULL && script->eventFilter != 0
        && !EffectFilter_MatchCardOwnedBy(script->eventFilter, ev->cardId, ev->zone, ctx->effect->cardId))
      return FALSE;
  }
  return TrapEventFor(ctx, OtherFixedDuelist(ev->controller), FALSE);
}

/* TRAP_ON_TRAP (PG31, Seven Tools of the Bandit): ON_CARD_ACTIVATE for a Trap (EFFECT_EVENT_ACTIVATE_TRAP, emitted by
 * ActivateSpellEffect when a Trap is activated), by the opponent of the trap's controller. The activation is negated by the
 * row's SK_NEGATE; the activated Trap is then destroyed by the activation path (spell_effect_hooks.c). */
u8 EffectCond_SkelTrapOppTrap(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  if (ev == NULL || !(ev->flags & EFFECT_EVENT_ACTIVATE_TRAP) || ev->controller > DUEL_OPPONENT)
    return FALSE;
  return TrapEventFor(ctx, OtherFixedDuelist(ev->controller), FALSE);
}

/* TRAP_ON_BATTLE_DAMAGE_DEALT: ON_BATTLE_DAMAGE; the damaged duelist is the opponent of the trap's controller, so the
 * dealing monster is the controller's. */
u8 EffectCond_SkelTrapBattleDamageDealt(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  if (ev == NULL || ev->controller > DUEL_OPPONENT)
    return FALSE;
  return TrapEventFor(ctx, OtherFixedDuelist(ev->controller), FALSE);
}

/* TRAP_ON_DIRECT_DAMAGE_TAKEN: ON_BATTLE_DAMAGE with the DIRECT flag; the damaged duelist is the trap's controller. */
u8 EffectCond_SkelTrapDirectDamageTaken(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  if (ev == NULL || !(ev->flags & EFFECT_EVENT_BATTLE_DIRECT) || ev->controller > DUEL_OPPONENT)
    return FALSE;
  return TrapEventFor(ctx, ev->controller, FALSE);
}

/* ---- draw triggers (TRAP_ON_OPP_DRAW, TRAP_ON_MY_DRAW; ON_DRAW, EffectEvent_EmitDraw) ----------------------------
 * One event per draw action; controller = the drawing duelist. The row's "copy" picks the copies it may run for: a SET row
 * (EFFECT_FLAG_SET_COPY_ONLY) only a Set copy, a FACE_UP row (EFFECT_FLAG_FACE_UP_COPY_ONLY) only a face-up copy. The generator
 * puts a FACE_UP row before a SET row of the same trigger, so a copy that the SET row turns face-up in this event is not counted
 * by the FACE_UP row. The latch (gDrawEventDepth, gDrawEventSourceCard) refuses at depth 2 or more, and for the trap's own run. */
static struct DuelCard *TrapDrawCopy(const struct Effect *e, u16 owner, u8 fixedDuelist, u8 copyIndex)
{
  u8 skip = copyIndex;
  u8 col;
  u8 row;

  if (owner == CARD_NONE || fixedDuelist > DUEL_OPPONENT || Duel_IsCardActivationBlockedFor(fixedDuelist, owner))
    return NULL;
  row = BackrowTurnRowOf(fixedDuelist);
  for (col = 0; col < MAX_ZONES_IN_ROW; col++) {
    struct DuelCard *zone = gTurnZones[row][col];
    u8 faceUp;

    if (zone == NULL || zone->id != owner)
      continue;
    faceUp = EffectZone_IsFaceUpForEffects(zone) ? TRUE : FALSE;
    if ((e->flags & EFFECT_FLAG_SET_COPY_ONLY) && faceUp)
      continue;
    if ((e->flags & EFFECT_FLAG_FACE_UP_COPY_ONLY) && !faceUp)
      continue;
    if (skip == 0)
      return zone;
    skip--;
  }
  return NULL;
}

/* The trap copy a draw row runs for (the copy's zone, and the latch), or NULL. The guard runs the skeleton gate on it. */
static struct DuelCard *TrapDrawZone(struct EffectCtx *ctx, u8 fixedDuelist)
{
  u16 owner = ctx->effect->cardId;

  if (gDrawEventDepth >= 2)
    return NULL;
  if (gDrawEventDepth > 0 && owner == gDrawEventSourceCard)
    return NULL;
  return TrapDrawCopy(ctx->effect, owner, fixedDuelist, ctx->copyIndex);
}

/* TRAP_ON_OPP_SUMMON (Soul Levy, summon_mode SPECIAL): EFFECT_EVENT_ON_SUMMON for a monster that the trap's opponent Special
 * Summons. One Special Summon action is one event for the row: the later monsters of a batch (EffectEvent_IsSummonBatchFollower)
 * do not run it. The copy is on the backrow of the summoner's opponent (Set or face-up, stays_on_field, the copy's own gate).
 * "You can only control 1": two copies of the card on that backrow run nothing. */
u8 EffectCond_SkelTrapOppSummon(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  const struct EffectScript *script;
  u16 owner;
  u8 fixedOwner;

  if (ev == NULL || ctx->effect == NULL || ev->type != EFFECT_EVENT_ON_SUMMON || ev->controller > DUEL_OPPONENT)
    return FALSE;
  if (ev->cardId == CARD_NONE || GetTypeGroup(ev->cardId) != TYPE_GROUP_MONSTER)
    return FALSE;
  if (EffectEvent_IsSummonBatchFollower())
    return FALSE;
  script = EffectScript_GetByIndex(ctx->effect->scriptIndex);
  if (script == NULL || !SummonModeBitsMatch(script, ev->flags))
    return FALSE;
  owner = ctx->effect->cardId;
  fixedOwner = OtherFixedDuelist(ev->controller);
  if (EffectUnique_IsUniqueOnField(owner) && EffectUnique_FixedBackrowCopies(fixedOwner, owner) > 1)
    return FALSE;
  return TrapEventFor(ctx, fixedOwner, FALSE);
}

/* TRAP_ON_OPP_DRAW: the opponent of the trap's controller drew outside a Draw Phase (the event has no DRAW_IN_DRAW_PHASE bit). */
u8 EffectCond_SkelTrapOppDraw(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  struct DuelCard *zone;

  if (ev == NULL || ctx->effect == NULL || ev->type != EFFECT_EVENT_ON_DRAW || ev->controller > DUEL_OPPONENT)
    return FALSE;
  if (ev->flags & EFFECT_EVENT_DRAW_IN_DRAW_PHASE)
    return FALSE;
  zone = TrapDrawZone(ctx, OtherFixedDuelist(ev->controller));
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return EffectCond_SkeletonGate(ctx);
}

/* TRAP_ON_OPP_DRAW with "normal_draw" (PG28, Drop Off): the opponent's Draw Phase normal draw (EFFECT_EVENT_DRAW_IN_DRAW_PHASE),
 * and the event names the drawn card (ev->cardId, its hand zone). A draw by an effect in that phase does not count. */
u8 EffectCond_SkelTrapOppNormalDraw(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  struct DuelCard *zone;

  if (ev == NULL || ctx->effect == NULL || ev->type != EFFECT_EVENT_ON_DRAW || ev->controller > DUEL_OPPONENT)
    return FALSE;
  if (!(ev->flags & EFFECT_EVENT_DRAW_IN_DRAW_PHASE) || ev->cardId == CARD_NONE)
    return FALSE;
  zone = TrapDrawZone(ctx, OtherFixedDuelist(ev->controller));
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return EffectCond_SkeletonGate(ctx);
}

/* TRAP_ON_MY_DRAW: the trap's controller drew, in any phase (the Draw Phase draw included). */
u8 EffectCond_SkelTrapMyDraw(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;
  struct DuelCard *zone;

  if (ev == NULL || ctx->effect == NULL || ev->type != EFFECT_EVENT_ON_DRAW || ev->controller > DUEL_OPPONENT)
    return FALSE;
  zone = TrapDrawZone(ctx, ev->controller);
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return EffectCond_SkeletonGate(ctx);
}

/* ---- LP triggers (ON_LP_GAIN, ON_EFFECT_DAMAGE) ----------------------------------------------
 * "who" (the generator picks the guard): the duelist whose LP changed, relative to the card's controller. SELF: the
 * controller's LP changed; OPP: the opponent's. So the card's side is the changed duelist (SELF) or the other one (OPP).
 * The card is a face-up monster or a face-up Spell/Trap on that side (per copy, copyIndex). A monster copy does not
 * fire while Skill Drain is up (it negates monsters' effects). The depth latch (gLpEventDepth, gLpEventSourceCard) refuses at depth 2 and for the card's own run. */
static u8 BackrowOfFixed(u8 fixedDuelist)
{
  if (gTurnDuelistBattleState[ACTIVE_DUELIST] == &gDuel.duelistbattleState[fixedDuelist])
    return ACTIVE_DUELIST_BACKROW;
  return INACTIVE_DUELIST_BACKROW;
}

/* The copyIndex-th face-up copy of the owner on the side of the card's controller (the monster row first, then the
 * backrow). A monster copy is refused while Skill Drain is up; an Imperial Order-negated Spell copy is refused. */
static struct DuelCard *LpTriggerZone(struct EffectCtx *ctx, u8 changedDuelist, u8 selfWho)
{
  u16 owner = ctx->effect->cardId;
  u8 side = selfWho ? changedDuelist : OtherFixedDuelist(changedDuelist);
  u8 skip = ctx->copyIndex;
  struct DuelCard *zone = FaceUpZoneOnRow(owner, MonsterRowOfFixed(side), &skip);

  if (zone != NULL)
    return IsSkillDrainActiveOnField() ? NULL : zone;

  zone = FaceUpZoneOnRow(owner, BackrowOfFixed(side), &skip);
  if (zone != NULL && (GetTypeGroup(owner) == TYPE_GROUP_SPELL && Effect_GlobalRuleActive(EFFECT_RULE_NEGATE_SPELL_EFFECTS)))
    return NULL;
  return zone;
}

static u8 LpTriggerCond(struct EffectCtx *ctx, u8 eventType, u8 selfWho)
{
  const struct EffectEvent *ev = ctx->event;
  struct DuelCard *zone;

  if (ev == NULL || ctx->effect == NULL || ev->type != eventType || ev->controller > DUEL_OPPONENT)
    return FALSE;
  /* The latch (gLpEventDepth, gLpEventSourceCard): two LP trigger runs deep at most, and never this card's own run. */
  if (gLpEventDepth >= 2)
    return FALSE;
  if (gLpEventDepth > 0 && ctx->effect->cardId == gLpEventSourceCard)
    return FALSE;
  if (eventType == EFFECT_EVENT_ON_LP_LOSS && !(ev->flags & EFFECT_EVENT_LP_EFFECT))
    return FALSE;
  zone = LpTriggerZone(ctx, ev->controller, selfWho);
  if (zone == NULL)
    return FALSE;
  ctx->zone = zone;
  return SkelTargetGate(ctx);
}

/* ON_LP_GAIN, who SELF / OPP: the event's gainer is the controller / the opponent. */
u8 EffectCond_SkelLpGainSelf(struct EffectCtx *ctx)
{
  return LpTriggerCond(ctx, EFFECT_EVENT_ON_LP_GAIN, TRUE);
}

u8 EffectCond_SkelLpGainOpp(struct EffectCtx *ctx)
{
  return LpTriggerCond(ctx, EFFECT_EVENT_ON_LP_GAIN, FALSE);
}

/* ON_EFFECT_DAMAGE, who SELF / OPP: the loser (by an effect, EFFECT_EVENT_LP_EFFECT) is the controller / the opponent. */
u8 EffectCond_SkelEffectDamageSelf(struct EffectCtx *ctx)
{
  return LpTriggerCond(ctx, EFFECT_EVENT_ON_LP_LOSS, TRUE);
}

u8 EffectCond_SkelEffectDamageOpp(struct EffectCtx *ctx)
{
  return LpTriggerCond(ctx, EFFECT_EVENT_ON_LP_LOSS, FALSE);
}

/* TRAP_ON_DAMAGE_TAKEN: ON_LP_LOSS (effect damage) or ON_BATTLE_DAMAGE (battle damage, which writes LP directly). The
 * damaged duelist (the event's controller, fixed) is the trap's controller. */
u8 EffectCond_SkelTrapDamageTaken(struct EffectCtx *ctx)
{
  const struct EffectEvent *ev = ctx->event;

  if (ev == NULL || ev->controller > DUEL_OPPONENT)
    return FALSE;
  return TrapEventFor(ctx, ev->controller, FALSE);
}

/* One branch of an SK_COIN (count steps from index "from"): TRUE when it has steps and each one has a target, checked in order
 * as the earlier branch steps leave the board. *outFreed is set when a step of the branch frees a monster zone. A branch
 * with no steps (tails 0) has no target. */
static u8 CoinBranchHasTargets(const struct EffectScript *script, const struct EffectRunCtx *run, u8 from, u8 count,
                               u8 monsterZoneFreed, u8 handFreedIn, u8 handAddedIn, u8 *outFreed, u8 *outHandFreed,
                               u8 *outHandAdded)
{
  u8 k;
  u8 freed = monsterZoneFreed;
  u8 handFreed = handFreedIn;
  u8 handAdded = handAddedIn;

  *outFreed = FALSE;
  *outHandFreed = FALSE;
  *outHandAdded = 0;
  if (count == 0 || (u16)from + count > script->stepCount)
    return FALSE;
  for (k = from; k < (u8)(from + count); k++) {
    if (!EffectSkeleton_StepHasTargetAfterHands(&script->steps[k], run, freed, handFreed, handAdded))
      return FALSE;
    if (EffectSkeleton_StepFreesMonsterZone(&script->steps[k], run))
      freed = TRUE;
    if (EffectSkeleton_StepFreesHand(&script->steps[k]))
      handFreed = TRUE;
    handAdded = (u8)(handAdded + EffectSkeleton_StepHandAddCount(&script->steps[k]));
  }
  *outFreed = freed && !monsterZoneFreed;
  *outHandFreed = handFreed && !handFreedIn;
  *outHandAdded = (u8)(handAdded - handAddedIn);
  return TRUE;
}

/* ACTIVATE / IGNITION: the script gate passes and every targeting step can find a target. An SK_COIN has two branches (the
 * heads steps, then the tails steps). The steps outside both must have targets, and at least one branch must have its
 * targets: a branch without a target does nothing if the coin lands on it. */
u8 EffectCond_SkeletonGate(struct EffectCtx *ctx)
{
  const struct EffectScript *script;
  struct EffectRunCtx run;
  u8 monsterZoneFreed = FALSE;
  u8 handFreed = FALSE;
  u8 handAdded = 0;
  u8 i;

  if (!EffectCond_ScriptGate(ctx))
    return FALSE;
  if (!Effect_ScriptRunFor(ctx, &script, &run))
    return FALSE;

  /* Each step is checked against the board as the earlier steps leave it: a monster the entry sends to the GY
   * (SK_SEND_SELF_TO_GY) frees its zone for a later SK_SPECIAL_SUMMON. */
  for (i = 0; i < script->stepCount; i++) {
    u8 headsFreed = FALSE;
    u8 tailsFreed = FALSE;
    u8 headsHandFreed = FALSE;
    u8 tailsHandFreed = FALSE;
    u8 headsHandAdded = 0;
    u8 tailsHandAdded = 0;
    u8 headsOk;
    u8 tailsOk;
    u8 heads;
    u8 tails;

    if (script->steps[i].op == EFFECT_SCRIPT_END)
      break;
    if (script->steps[i].op == EFFECT_SCRIPT_SK_COIN || script->steps[i].op == EFFECT_SCRIPT_SK_CHOICE) {
      /* a1 + 1 heads steps, then a0 tails steps (the runner's encoding). The generator checks they exist. An SK_CHOICE
       * (INF12) has the same two branches: its first branch is the heads one. The gate passes when either can. */
      heads = (u8)(script->steps[i].a1 + 1);
      tails = script->steps[i].a0;
      headsOk = CoinBranchHasTargets(script, &run, (u8)(i + 1), heads, monsterZoneFreed, handFreed, handAdded, &headsFreed,
                                     &headsHandFreed, &headsHandAdded);
      tailsOk = CoinBranchHasTargets(script, &run, (u8)(i + 1 + heads), tails, monsterZoneFreed, handFreed, handAdded,
                                     &tailsFreed, &tailsHandFreed, &tailsHandAdded);
      if (!headsOk && !tailsOk)
        return FALSE;
      /* A branch that can pass frees its zone for the steps after both branches (a tails-0 entry keeps the heads freeing). */
      if ((headsOk && headsFreed) || (tailsOk && tailsFreed))
        monsterZoneFreed = TRUE;
      if ((headsOk && headsHandFreed) || (tailsOk && tailsHandFreed))
        handFreed = TRUE;
      if (headsOk && headsHandAdded > 0 && headsHandAdded >= tailsHandAdded)
        handAdded = (u8)(handAdded + headsHandAdded);
      else if (tailsOk)
        handAdded = (u8)(handAdded + tailsHandAdded);
      i = (u8)(i + heads + tails);
      continue;
    }
    /* PG29: an optional step (SK_DESTROY "optional_step") does not need a target for the row to fire. */
    if (EffectStep_IsOptional(&script->steps[i]))
      continue;
    if (!EffectSkeleton_StepHasTargetAfterHands(&script->steps[i], &run, monsterZoneFreed, handFreed, handAdded))
      return FALSE;
    if (EffectSkeleton_StepFreesMonsterZone(&script->steps[i], &run))
      monsterZoneFreed = TRUE;
    if (EffectSkeleton_StepFreesHand(&script->steps[i]))
      handFreed = TRUE;
    handAdded = (u8)(handAdded + EffectSkeleton_StepHandAddCount(&script->steps[i]));
  }
  return TRUE;
}
